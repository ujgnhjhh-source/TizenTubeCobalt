# تقرير التدقيق ونقطة الاستكمال — TizenTube Cobalt

آخر تحديث: 2026-12-16
المستودع: https://github.com/ujgnhjhh-source/TizenTubeCobalt
المصدر الأصلي: https://github.com/reisxd/TizenTubeCobalt
الفرع المخصص للعمل: fix/bug-audit-baseline
الفرع الافتراضي: main

## هدف المستخدم والقيود
- الجهاز المستهدف للاختبار: TCL Google TV، Android 12.
- الحفاظ على واجهة التطبيق الأصلية وتخطيطها وألوانها؛ لا إعادة تصميم ولا تغيير ألوان من عبارة صوتية غير واضحة.
- إصلاح المشاكل الحقيقية وتحسين الاستقرار والأداء والتوافق، مع عدم إدخال تغييرات تجريبية واسعة بلا اختبارات.
- المستخدم يريد استكمال العمل في محادثة جديدة من هذه النقطة دون إعادة التدقيق من الصفر.

## حالة المستودع
- تأكد الوصول إلى المستودع العام، وصلاحيات GitHub الحالية تعرض push/admin.
- الفرع fix/bug-audit-baseline موجود، ورأسه عند c91f033dcf2305d5ef8ee1ab17d2748b2ecb7952.
- شجرة المصدر كبيرة جدًا (نحو 57,538 مدخلًا؛ مشروع Cobalt/Chromium)، وليست مجرد واجهة تطبيق صغيرة.
- لا توجد إصلاحات كود منفذة حتى الآن. هذا الملف نقطة حفظ للتدقيق فقط.
- لا تخلط هذا المشروع مع GODZILLA-DUB.

## بلاغات GitHub التي تمت مراجعتها (مستودع reisxd/TizenTubeCobalt)
1. #423 — أمان: userscript بعيد غير مثبت الإصدار، سياسة CSP مستثناة على نطاق واسع، InstallAppFromURL يقبل روابط غير مقيدة ولا يتحقق من التوقيع/الهاش، APK release قابل للتصحيح وموقع بمفتاح debug، DIAL/CORS والتعامل مع عناوين 172.*، وغياب بناء إصدار قابل لإعادة الإنتاج. أولوية أمنية عالية؛ يجب فحص كل نقطة على الكود الفعلي قبل تعديلها.
2. #428 — تجمد/وميض شاشة سوداء على صندوق AOSP Yugos AM8 Pro (Android 8K)، مع طلب 8K. ليس إثباتًا أن TCL Android 12 يعاني المشكلة نفسها.
3. #427 — طقطقة صوت MediaTek + HDMI eARC، اقتراح تحويل PCM float إلى PCM16 في AudioTrackBridge. بلاغ جهاز Xiaomi Android 14؛ لا تطبق التحويل عالميًا دون قياس واختبارات صوت ومزامنة.
4. #425 — بقاء إضاءة خلفية HDR عند 100 بعد الخروج من HDR، جهاز Vestel Android TV 11؛ طلب تعطيل HDR مع الاحتفاظ بـ4K. يتطلب اختبار دورة حياة HDR على الجهاز المستهدف.
5. #424 — تحسين seek للريموتات البطيئة.
6. #422 — اختفاء زر السرعة وظهور Super Thanks رغم إعدادات الإظهار/الإخفاء.
7. #421 — نسخ احتياطي واستعادة الإعدادات.
8. #416 — تعذر التنقل في واجهة مشغل الفيديو، باستثناء الإيقاف المؤقت.
9. #402 — صبغة حمراء لفيديو VP9 SDR بدقة 4K على Android MediaCodec؛ تجربة BT.709 نجحت على جهاز واحد لكنها غير جاهزة للإدراج كما هي.
10. #397 — تجمد الفيديو أحيانًا مع استمرار الصوت على Chromecast Google TV HD.
11. #396 — تأخر الصور المصغرة وفتح الإعدادات بعد الخروج من الفيديو على Chromecast Google TV HD.

## بلاغات إضافية رُصدت في GitHub بتاريخ التدقيق
- #430: صفوف الفيديو 11+ أسفل المشغل قد تستبدل الفيديو الجاري بعد معاينة تلقائية، بينما يبقى العنوان القديم.
- #429: PR مفتوح لإصلاح عرض SDR/HDR بملء الشاشة على Sony BRAVIA 4K VH2؛ تغيير خاص بجهاز، لا يُدمج تلقائيًا.
- #423: أهم بند أمني يستحق التدقيق.
- #422/#416: مشاكل إعدادات المشغل والتنقل تستحق اختبارًا على الريموت.

## ملاحظات Reddit والسياق السابق
- بلاغ إعلانات مفاجئة بعد إعادة تشغيل التلفزيون؛ الردود تقترح إعادة تشغيل التطبيق/التلفزيون أو تحديث الإصدار، لكن الحل غير مضمون.
- من النقاش السابق للمستخدم: خيار 480p/Codec Auto، تكرار عناصر Subscriptions عند الترتيب الأبجدي، وإعلانات/اقتراحات غير مرغوبة. يجب تحديد هل مصدرها TizenTube userscript أو YouTube نفسه أو إعدادات الحساب قبل تعديلها.
- توجد بلاغات أخرى عن thumbnails/CDN وظهور رسائل JSDelivr؛ لا تخفِ أخطاء الشبكة التي يحتاجها التشخيص دون بديل واضح.

## ما يجب فعله تاليًا
1. افحص فروق fork مع upstream وتأكد من حالة الفرع والالتزامات قبل أي كتابة.
2. حدّد مواضع كود Android/Cobalt الخاصة فعليًا بالمشروع: AudioTrackBridge، MediaCodecBridge، CSP، InstallAppFromURL، DIAL، إعداد release/debug، وحقن userscript.
3. راجع PRs/التغييرات الحديثة ذات الصلة upstream، ولا تعِد تنفيذ إصلاح موجود بالفعل.
4. أنشئ مصفوفة: البلاغ، سبب الجذر المثبت/غير المثبت، هل ينطبق على TCL Android 12، الحل الآمن، الاختبارات.
5. ابدأ بالإصلاحات الآمنة المحدودة ذات تغطية اختبارية؛ لا تطبق workarounds خاصة بأجهزة Sony/Vestel/Xiaomi على كل الأجهزة.
6. اختبر build/debug وrelease، التثبيت والتشغيل، الفيديو SDR/HDR، ألوان VP9، الصوت، التنقل بالريموت، seek، الصور المصغرة، الإعدادات، وحماية بيانات تسجيل الدخول.
7. سجّل كل تعديل وcommit ونتيجة اختبار في هذا الملف، وحدّثه قبل إيقاف العمل.

## مصادر التدقيق
- https://github.com/reisxd/TizenTubeCobalt/issues
- https://github.com/reisxd/TizenTubeCobalt/issues/423
- https://github.com/reisxd/TizenTubeCobalt/issues/427
- https://github.com/reisxd/TizenTubeCobalt/issues/425
- https://github.com/reisxd/TizenTubeCobalt/issues/424
- https://github.com/reisxd/TizenTubeCobalt/issues/422
- https://github.com/reisxd/TizenTubeCobalt/issues/421
- https://github.com/reisxd/TizenTubeCobalt/issues/416
- https://github.com/reisxd/TizenTubeCobalt/issues/402
- https://github.com/reisxd/TizenTubeCobalt/issues/397
- https://github.com/reisxd/TizenTubeCobalt/issues/396
- https://www.reddit.com/r/TizenTube/
- https://www.tizentubecobalt.com/changelog/

## تعليمات الاستكمال في محادثة جديدة
اقرأ هذا الملف أولًا من الفرع fix/bug-audit-baseline، ثم تحقق من حالة GitHub الحالية قبل تعديل أي شيء. لا تبدأ من الصفر، ولا تدّعِ أن إصلاحًا نُفّذ ما لم يوجد commit واختبار موثق.
