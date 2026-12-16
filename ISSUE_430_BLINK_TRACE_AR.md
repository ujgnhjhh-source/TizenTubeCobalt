# متابعة تشخيص معاينات الفيديو — 2026-12-16

الفرع: `fix/bug-audit-baseline`
نقطة البداية: `c23678e99ef3349b13bb988052815b45aa4beb1a`
النطاق: بلاغ upstream رقم 430 على TizenTube Cobalt 2.0.3، حيث تبدأ معاينة بعض بطاقات الاقتراحات المتأخرة ثم تبدو كأنها تستبدل الفيديو الأساسي.

## فحص Blink الإضافي

تمت قراءة الملفات الحالية من الفرع:
- `third_party/blink/renderer/core/html/media/html_video_element.cc`
- `third_party/blink/renderer/core/html/media/html_video_element.h`
- `third_party/blink/renderer/core/html/media/html_media_element.cc`

نتائج مؤكدة:
1. `HTMLVideoElement::RemovedFrom()` يستدعي `HTMLMediaElement::RemovedFrom()`، ويفصل كاشف fullscreen، ويحدّث متتبع الرؤية، ثم يضبط `SetPersistentState(false)`. إزالة العنصر من DOM ليست بحد ذاتها دليلًا على تحرير المشغّل فورًا.
2. `HTMLVideoElement::ContextDestroyed()` يصل إلى `HTMLMediaElement::ContextDestroyed()`؛ أما الإزالة العادية من DOM فلها مسار منفصل.
3. `DidEnterFullscreen()` يخطر WebMediaPlayer عبر `EnteredFullscreen()` و`OnDisplayTypeChanged()`. و`DidExitFullscreen()` يخطره بالخروج ويحدّث نوع العرض؛ وفي حالة ميزة auto-fullscreen قد يوقف الفيديو إذا لم توجد خاصية `playsinline`.
4. يوجد مؤقت `cache_deleting_timer_` بدلالة `HTMLVideoElement::ResetCache` وتأخير ثابت `kTemporaryResourceDeletionDelay = 3 seconds`. وجود المؤقت لا يكفي وحده لاستنتاج أنه يحرر WebMediaPlayer؛ يجب تتبع مواضع تشغيله وResetCache قبل ربطه بالمشكلة.
5. الملف يتضمن تتبعًا للرؤية وحالة persistent؛ لذلك يجب عدم مساواة CSS-hidden وDOM-removed وpage-hidden وfullscreen. لكل منها مسار مختلف.

## الاستنتاج

حتى الآن لا يوجد دليل يثبت أن تغيير سياسة fullscreen أو إيقاف كل فيديو مخفي سيصلح البلاغ. بل إن تغيير هذه السياسات على مستوى Blink قد يؤثر في الفيديو الأساسي وPicture-in-Picture وعناصر الفيديو المشروعة. الاحتمال الأقوى الذي يجب اختباره أولًا هو أن عنصر معاينة ثانوي يبدأ التشغيل ثم يطلب مسار عرض/fullscreen أو يغيّر حالة العرض بطريقة تجعل الفيديو الأساسي يبدو مستبدلًا؛ هذا احتمال تشخيصي وليس سببًا مثبتًا.

## الخطوة التالية المحددة

- تتبع مواضع `cache_deleting_timer_` و`ResetCache()` و`SetPersistentState()` في `html_video_element.cc`.
- تتبع استدعاءات `DidEnterFullscreen()` و`DidExitFullscreen()` إلى عميل embedder في Android/Starboard، مع التمييز بين fullscreen الفعلي وinline.
- مراجعة اختبارات Blink الحالية الخاصة بـ video fullscreen وplaysinline قبل اقتراح أي تعديل.
- لا تُعدّل سلوك المحرك حتى يظهر اختبار يعيد إنتاج انتقال المعاينة إلى الفيديو الأساسي.

## حالة التنفيذ

- فحص إضافي للكود اكتمل.
- لم يتم تعديل C++ أو Java أو واجهة التطبيق في هذه الجولة.
- لم يتم build أو unit tests أو اختبار على تلفزيون TCL.
- هذه نقطة حفظ تشخيصية؛ لا تدّعي أن المشكلة أُصلحت.
