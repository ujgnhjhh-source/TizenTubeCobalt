# متابعة تشخيص بلاغ معاينات الفيديو #430 — 2026-12-16

المستودع: `ujgnhjhh-source/TizenTubeCobalt`
الفرع: `fix/bug-audit-baseline`
رأس الفرع الذي بدأت منه هذه الجولة: `900f0bf2d47479f25376b8a8acc3aebf7130ebb7`
النطاق: متابعة الخطوة المحددة في `ISSUE_430_BLINK_TRACE_AR.md` فقط، دون إعادة التدقيق العام أو تغيير التصميم.

## نتائج تتبع ResetCache والمؤقت

تمت إعادة قراءة:
- `third_party/blink/renderer/core/html/media/html_video_element.cc`
- `third_party/blink/renderer/core/html/media/html_video_element.h`
- `third_party/blink/renderer/core/html/media/html_video_element_test.cc`

نتائج مؤكدة من المصدر:
1. `cache_deleting_timer_` مربوط بالدالة `HTMLVideoElement::ResetCache`، والتأخير هو 3 ثوانٍ.
2. موضع تشغيل المؤقت الذي ظهر في الملف هو `CreateImage()` بعد إنشاء/استخدام `CanvasResourceProvider`.
3. `ResetCache()` ينفذ `resource_provider_.reset()` فقط. لا يستدعي `pause()`، ولا يحرر `WebMediaPlayer`، ولا يغير مصدر الفيديو أو fullscreen.
4. لذلك هذا المؤقت خاص بموارد رسم/لقطات الفيديو المستخدمة في مسار الصور/Canvas، وليس دليلًا على أنه يوقف معاينة بطاقة أو يحرر المشغل الأساسي. لا نعدل هذا المؤقت لعلاج #430.

## نتائج تتبع fullscreen وpersistent state

1. `DidEnterFullscreen()` يحدّث ظهور عناصر التحكم، وقد يخرج من Picture-in-Picture في حالة محددة، ثم يخطر WebMediaPlayer عبر `EnteredFullscreen()` و`OnDisplayTypeChanged()`.
2. `DidExitFullscreen()` يخطر WebMediaPlayer عبر `ExitedFullscreen()` و`OnDisplayTypeChanged()`. ويستدعي `pause()` فقط إذا كانت ميزة `VideoAutoFullscreenEnabled` مفعلة والعنصر لا يحمل `playsinline`.
3. `RemovedFrom()` يستدعي `SetPersistentState(false)` بعد إزالة العنصر من DOM. هذا لا يثبت تحرير WebMediaPlayer فورًا.
4. `SetPersistentState()` يمرر الحالة إلى WebMediaPlayer إذا كان موجودًا؛ والـinternal state مرتبط بسلوك auto-PiP/persistent video، وليس آلية عامة لإيقاف كل فيديو مخفي.
5. لا نضيف pause أو fullscreen policy على مستوى Blink؛ قد يؤثر ذلك على الفيديو الأساسي وPiP والفيديوهات المضمنة الصحيحة، ولم يثبت أن هذا هو سبب البلاغ.

## الاختبارات الحالية ذات الصلة

في `html_video_element_test.cc` توجد تغطية لـ:
- `EffectivelyFullscreen_DisplayType`
- `AutoPIPExitPIPTest`
- إعادة إرفاق عنصر فيديو بعد إزالته
- تغيّر display type في Picture-in-Picture

لم يظهر في الملف اختبار يعيد إنتاج حالة بطاقة اقتراح ثانوية في الصفوف 11+ تستبدل الفيديو الجاري. الاختبارات الحالية لا تثبت سبب #430 ولا تكفي لتبرير تغيير Blink.

## القرار والخطوة التالية

- أُغلقت فرضية أن `cache_deleting_timer_` هو سبب استبدال الفيديو؛ وظيفته تحرير Canvas resource provider فقط.
- لا تعديل كود في هذه الجولة؛ لا يوجد root cause مثبت بعد.
- الخطوة التالية الوحيدة: تتبع الجهة التي تنشئ معاينات الصفوف 11+ في واجهة TizenTube 2.0.3، والتحقق هل تستخدم عنصر فيديو/مشغلًا ثانيًا وهل تستدعي fullscreen أو تغيّر مصدر المشغل الأساسي. يجب فحص مصدر النسخة المثبتة `@foxreis/tizentube@1.15.2` ومطابقة البصمة قبل تعديلها.
- لا تعمم إيقاف الفيديوهات المخفية، ولا تغيّر fullscreen أو PiP، ولا تنشئ workaround في Blink بلا اختبار يعيد إنتاج البلاغ.

## حدود التحقق

- تمت مراجعة المصدر والاختبارات نصيًا من الفرع الحالي.
- لم يتم تشغيل Blink unit tests أو build أو APK build.
- لم يتم الاختبار على TCL Google TV / Android 12.
- هذه نتيجة تتبع محفوظة وليست إصلاحًا نهائيًا لبلاغ #430.
