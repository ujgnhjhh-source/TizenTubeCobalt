# تدقيق مسار العرض والإطارات — TizenTube Cobalt

التاريخ: 2026-12-16
المستودع: https://github.com/ujgnhjhh-source/TizenTubeCobalt
الفرع: fix/bug-audit-baseline
مرتبط بالتقرير: DECODER_AUDIT_NOTES_AR.md

## الملفات التي تمت مراجعتها

- `media/renderers/video_renderer_impl.cc`
- `media/gpu/android/media_codec_video_decoder.cc`
- `media/gpu/android/android_video_surface_chooser.cc`
- `media/base/video_frame.cc`
- `media/renderers/paint_canvas_video_renderer.cc`
- `media/base/video_frame_pool.cc`

## نتائج مؤكدة من الكود

### 1. لدينا أصلًا عدادات dropped/decoded frames

في `VideoRendererImpl::UpdateStats_Locked()`:
- يسجل `stats_.video_frames_dropped` عبر TRACE event باسم `VideoFramesDropped`.
- يرسل `PipelineStatistics` إلى العميل.
- يصفر عدادات decoded/dropped بعد إرسال التحديث.
- يرسل متوسط مدة الإطار واستهلاك ذاكرة الفيديو.

وفي `OnFrameDropped()` يتم إعلام `VideoRendererAlgorithm` بأن آخر إطار تم إسقاطه.

**النتيجة:** لا ينبغي إضافة عداد ثانٍ مكرر أو اختراع نظام FPS جديد قبل معرفة كيف يعرض التطبيق أصلًا `PipelineStatistics`. القياسات الأساسية موجودة في طبقة renderer.

### 2. يوجد فصل فعلي بين فك الترميز والعرض

- `MediaCodecVideoDecoder::PumpCodec()` يكرر `QueueInput()` و`DequeueOutput()` ما دام هناك عمل.
- `VideoRendererImpl::Render()` يختار الإطار الذي سيُعرض وفق مواعيد العرض وخوارزمية الطابور.
- لذلك قد يحدث التقطيع بعد نجاح decoder، مثل تأخر وصول الإطار أو إسقاطه في renderer أو مشكلة في سطح العرض.

**النتيجة:** قياس decoder وحده لن يحدد كل أسباب التقطيع. يجب مقارنة decoded frames وdropped frames وbuffering ووقت العرض.

### 3. اختيار Surface وOverlay له حالات انتقال حساسة

في `OnSurfaceChosen()`:
- اختيار Overlay ينشئ `CodecSurfaceBundle`.
- عدم اختيار Overlay يستخدم `texture_owner_bundle_`.
- أثناء التهيئة يبدأ إنشاء codec بعد اختيار السطح.

في `OnSurfaceDestroyed()` و`TransitionToTargetSurface()`:
- قد يتحول decoder إلى surface بديل.
- إذا فشل `SetSurface()` يدخل decoder حالة خطأ.
- عند secure codec وفقدان السطح قد يُحرر codec وينتظر سطحًا آمنًا.

**النتيجة:** تبديل السطح احتمال يستحق الاختبار عند ظهور شاشة سوداء/وميض/توقف بعد الانتقال أو تغيير وضع العرض. لا يوجد دليل من قراءة الكود وحدها أنه سبب المشكلة على TCL.

### 4. توجد بالفعل إشارات تشخيصية

- TRACE لأحداث تهيئة renderer وعرض الإطار.
- TRACE لعمليات MediaCodec وتدميره واختيار السطح.
- MediaLog يسجل اسم codec وهل هو software، ومعلومات buffering وبعض حالات الفشل.

**النتيجة:** الخطوة الأذكى ليست إضافة logging عشوائي، بل تتبع مسار هذه الإشارات إلى واجهة/سجل يمكن جمعه من نسخة التطبيق.

### 5. ملف AndroidVideoSurfaceChooser الفعلي

الملف `android_video_surface_chooser.cc` الذي فُحص يحتوي فقط على تعريفات constructor/destructor لحالة chooser؛ منطق الاختيار الفعلي موزع في ملفات أخرى، لذلك لا يصح إجراء تعديل فيه اعتمادًا على اسمه فقط.

## قرارات التنفيذ

- لم يتم تعديل ملفات C++ أو Java.
- لم يتم تغيير أولوية codecs أو إجبار Overlay/Texture.
- لم يتم تغيير HDR أو color space.
- لم يتم تشغيل build أو اختبارات.
- لا ندعي أن التقطيع تم إصلاحه.

## الاستنتاج الحالي

لدينا بالفعل إحصاءات dropped frames وdecoded frames وbuffering وTRACE في المحرك. الفجوة التي يجب تحديدها الآن هي: هل هذه الإحصاءات متاحة في التطبيق للمستخدم أو سجل التشخيص؟ إذا لم تكن متاحة، فالأولوية بناء شاشة/سجل تشخيصي خفيف يربطها بالمقطع والدقة والـcodec والسطح المستخدم، بدل تغيير decoder blind.

## الخطوة التالية

1. تتبع مستهلك `PipelineStatistics` وموضع عرضها/تسجيلها في التطبيق.
2. تتبع `MediaLog` وواجهة chrome://media-internals أو أي بديل مدمج في نسخة Cobalt لمعرفة ما يمكن جمعه على TCL.
3. فحص دورة حياة player عند تبديل الفيديو والصفحات المصغرة/المعاينة، وتحديد هل تنشأ أكثر من جلسة decoder أو تتكرر تهيئة MediaCodec بلا حاجة.
4. بعد تحديد الفجوة، إضافة instrumentation صغير قابل للتعطيل، ثم build واختبار لاحقًا وفق خطة المستخدم.


## متابعة تتبع مسار السجلات

تم فحص `media/base/media_log.h` و`media/base/media_log.cc`:
- يعرّف MediaLog نفسه كواجهة تسجيل لمكونات الوسائط إلى `chrome://media-internals`.
- `AddEvent()` يبني سجل أحداث منظّمًا ثم يمرره إلى تنفيذ MediaLog.
- هذا يؤكد أن أحداث MediaLog التي رأيناها في renderer/decoder مصممة لتصل إلى مسار media-internals إذا كان تنفيذ المتصفح موصولًا في هذا البناء.

تعذر جلب بعض ملفات طبقة content/chrome المتوقعة من المسارات الشائعة (404)، لذلك لم أؤكد بعد هل صفحة `chrome://media-internals` متاحة في نسخة Cobalt/TV أو إن كانت واجهة التطبيق تعرض PipelineStatistics. لا نفترض توفرها حتى نفحص wiring الفعلي.

**قرار:** لا نضيف لوحة تشخيص جديدة قبل التأكد من صفحة/مسار السجلات الموجود أصلًا. الخطوة التالية تحديد ملفات التنفيذ الموجودة فعليًا في هذا الفرع ثم تتبع ربط WebMediaPlayer وMediaLog بها.


## متابعة ربط MediaLog وواجهة التشخيص — 2026-12-16

### ما تم تأكيده من المصدر
- `content/browser/renderer_host/render_process_host_impl.cc` يمرر `CreateMediaLogRecordHost()` إلى `MediaInternals::CreateMediaLogRecords()`؛ أي أن قناة MediaLog من عملية renderer إلى browser موصولة فعليًا في هذا الفرع.
- `content/browser/media/media_internals.cc` ينشئ `MediaInternalLogRecordsImpl`، ويمرر الأحداث إلى `MediaInternals::OnMediaEvents()`، كما يحتفظ بالأحداث التاريخية ويرسل تحديثاتها للمشتركين.
- `content/browser/media/media_internals_handler.cc` يسجل رسالة WebUI باسم `getEverything`، ويحقن تحديثات JavaScript في الإطار الرئيسي بعد اكتمال تحميل الصفحة.
- `content/browser/media/media_internals_proxy.cc` يربط واجهة الصفحة بـ`MediaInternals::GetInstance()` ويطلب السجلات التاريخية.
- `content/browser/media/media_internals_ui.cc` ينشئ مورد WebUI على المضيف `kChromeUIMediaInternalsHost` ويضيف موارد الواجهة، و`content/browser/BUILD.gn` يدرج ملفات MediaInternals الأساسية وملفات UI/handler/proxy ضمن مصادر البناء.

### ما لم يُحسم
- وجود ملفات التنفيذ وإدراجها في `content/browser/BUILD.gn` لا يثبت وحده أن مسار `chrome://media-internals` مسجل ومتاح من واجهة Cobalt النهائية على Android TV؛ لم يُحسم تسجيل WebUI host في إعدادات المتصفح الخاصة بهذا البناء.
- لم يُختبر فتح الصفحة على TCL، ولم يتم build. لذلك لا نطلب من المستخدم الاعتماد عليها بعد.

### الاستنتاج والخطوة التالية
- لم تعد الفجوة في نقل MediaLog من renderer إلى browser؛ هذا المسار موجود. الفجوة هي إثبات إتاحة صفحة WebUI في بناء Cobalt/Android، أو تحديد مسار تشخيص موجود بديلًا.
- الخطوة التالية هي تتبع تسجيل `kChromeUIMediaInternalsHost` وتهيئة WebUI في Starboard/Cobalt Android، ثم تحديد ما إذا كان يمكن الوصول إلى صفحة التشخيص دون إضافة واجهة جديدة.
- لا حاجة لإضافة عدادات dropped frames جديدة الآن؛ نستخدم PipelineStatistics وMediaLog الموجودين إذا ثبتت إمكانية قراءتهما.
