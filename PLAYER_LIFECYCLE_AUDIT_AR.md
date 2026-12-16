# تدقيق دورة حياة مشغلات الفيديو — 16 ديسمبر 2026

الفرع: `fix/bug-audit-baseline`

## النطاق

تتبّع إنشاء `WebMediaPlayer` وإدارته عند الخمول وإيقافه/تدميره، مع التركيز على الصفحات التي قد تحتوي فيديو رئيسيًا ومعاينات أو عناصر فيديو متعددة. هذا تدقيق للكود الموجود، وليس إثباتًا لسلوك جهاز TCL بعينه.

## النتائج المؤكدة

### 1) إنشاء المشغلات وعدّها

- `content/renderer/media/media_factory.cc` ينشئ `WebMediaPlayer` لكل طلب من عنصر الوسائط.
- قبل الإنشاء يفحص `delegate->web_media_player_count()`، والحد الافتراضي `kDefaultMaxWebMediaPlayers = 1000`. إذا تجاوز العدد الحد، يمنع الإنشاء ويرسل Intervention باسم `TooManyWebMediaPlayers`.
- هذا الحد حارس ضد التسرب/التكاثر غير الطبيعي، وليس سياسة لتقليل عدد مشغلات المعاينة في الاستخدام العادي.
- `MediaFactory` يحتفظ بـ `WebMediaPlayerBuilder` واحد لكل RenderFrame، موصوف في الترويسة بأنه يعمل كـ media resource cache. لا يكفي هذا وحده للاستنتاج أن كائنات المشغلات نفسها يعاد استخدامها؛ يلزم فحص `UrlIndex` وسلوك المورد قبل أي تغيير.

### 2) إدارة الخمول لا تعني تدمير المشغّل

- `RendererWebMediaPlayerDelegate` يضع المشغّل في قائمة الخامل عند `SetIdle(..., true)`، ويزيله عند عودته للنشاط.
- القيم الافتراضية: مهلة الخمول 15 ثانية، وفحص دوري كل 5 ثوانٍ.
- على الأجهزة المصنفة منخفضة الإمكانات، يصبح التنظيف أكثر حدة إذا زاد عدد المشغلات الخاملة عن 2؛ وعلى الأجهزة الأخرى العتبة 8. كما يصبح فوريًا عند بدء تشغيل فيديو جديد على جهاز منخفض الإمكانات.
- عند انتهاء المهلة، ينقل الـ delegate اللاعب إلى حالة stale ويستدعي `OnIdleTimeout()`. هذا لا يحذف `WebMediaPlayer` تلقائيًا.
- في `WebMediaPlayerImpl::OnIdleTimeout()`، يُلغى stale إذا كانت الصفحة ظاهرة وكان الفيديو هو المحتوى المرئي المسيطر أو في وضع fullscreen، وكذلك عند الحاجة إلى preroll. خلاف ذلك يعاد حساب حالة التشغيل.
- `SetSuspendState()` يستدعي `pipeline_controller_->Suspend()` عند طلب التعليق. إذن مسار الخمول قد يوقف الـ pipeline مع بقاء كائن المشغّل قائمًا، وليس بالضرورة أن يحرر كائن MediaCodec فورًا أو ينشئه من الصفر عند كل عودة.

### 3) التدمير الفعلي

- `HTMLMediaElement::ClearMediaPlayer()` ينهي المورد المرتبط، ثم يصفّر `web_media_player_` داخل `ClearMediaPlayerAndAudioSourceProviderClientWithoutLocking()`، ويوقف مؤقتات التحميل والتقدم.
- `HTMLMediaElement::ContextDestroyed()` يستدعي `ClearMediaPlayer()` صراحةً.
- عند تدمير `WebMediaPlayerImpl`، يبلّغ delegate عبر `PlayerGone()` ثم `RemoveObserver()`، ويوقف pipeline قبل إكمال تحرير الموارد على media thread.
- لذلك لا يوجد دليل من هذه الملفات على أن كل معاينة مخفية تُدمّر تلقائيًا؛ ذلك يعتمد على DOM/JavaScript الذي ينشئ عنصر الفيديو ويزيله أو يغيّر مصدره.

### 4) إشارات الرؤية والخلفية

- الـ delegate يرسل `OnPageHidden/Shown` و`OnFrameHidden/Shown` إلى اللاعبين. اللاعب يعيد حساب حالة التشغيل والتعليق عند هذه الإشارات.
- `HTMLVideoElement::RemovedFrom()` يحدّث متتبع الرؤية ويزيل حالة persistent، لكن هذا وحده لا يثبت أن عنصر الفيديو أو المشغّل دُمّر لحظيًا.
- يجب التمييز بين إخفاء عنصر CSS، وإزالته من DOM، وإخفاء الصفحة/الإطار؛ هذه حالات مختلفة في المحرك.

## ما لم يثبت بعد

- لم نعثر في هذه الجولة على كود واجهة التطبيق الذي ينشئ الفيديوهات المصغرة أو يزيلها؛ لذلك لا يمكن نسبة تعدد المشغلات إلى المعاينات تحديدًا.
- لم نثبت أن TCL يصنّف نفسه `IsLowEndDevice()` أو أي عتبة ذاكرة محددة.
- لم نثبت أن تعليق pipeline يحرر كل موارد decoder/surface في جميع المسارات؛ يلزم تتبع مسار `PipelineController::Suspend()` والـ Android decoder بعد ذلك.
- لم يُنفّذ أي تعديل C++/Java في هذه المرحلة، ولم يُجرَ build أو اختبار على التلفزيون.

## القرار الهندسي

1. لا نخفض `kDefaultMaxWebMediaPlayers` عشوائيًا؛ ذلك قد يكسر صفحات فيها عناصر وسائط مشروعة ولا يعالج سبب إنشاء العناصر.
2. لا نغيّر مهلة 15 ثانية أو العتبات 2/8 قبل معرفة تصنيف الجهاز وسلوك التطبيق؛ التنظيف الأكثر شدة قد يسبب إعادة preroll وتقطيعًا عند الرجوع إلى الفيديو.
3. لا نضيف آلية إيقاف عامة عند إخفاء الفيديو قبل التحقق من DOM؛ الفيديو المخفي قد يكون مطلوبًا للصوت أو Picture-in-Picture أو الانتقال السريع.
4. الخطوة التالية: تتبع `UrlIndex`، ومواضع استدعاء `SetIdle` وحالة `UpdatePlayState_ComputePlayState`، ثم الوصول إلى HTML/JavaScript الخاص بالتطبيق الذي ينشئ الفيديو الرئيسي والمعاينات. بعدها يمكن تحديد إصلاح صغير وآمن بدل تغيير سياسة المحرك كلها.

## الملفات التي تمت مراجعتها

- `content/renderer/media/media_factory.cc`
- `content/renderer/media/media_factory.h`
- `content/renderer/media/renderer_web_media_player_delegate.cc`
- `content/renderer/media/renderer_web_media_player_delegate.h`
- `content/renderer/media/media_interface_factory.cc`
- `third_party/blink/renderer/core/html/media/html_media_element.cc`
- `third_party/blink/renderer/core/html/media/html_video_element.cc`
- `third_party/blink/renderer/platform/media/web_media_player_builder.cc`
- `third_party/blink/renderer/platform/media/web_media_player_impl.cc`
- `third_party/blink/renderer/platform/media/web_media_player_impl.h`
- `content/renderer/media/cobalt/inspector_media_event_handler_stub.h` (وجود الملف مؤكد؛ لم يُحسم في هذا التدقيق أي مسار بناء يختاره)
