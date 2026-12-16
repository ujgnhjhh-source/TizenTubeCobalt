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


---

## استكمال التدقيق — 2026-12-16 (جلسة المتابعة)

### أولوية المستخدم الحالية
الأولوية العملية على جهاز TCL Google TV / Android 12:
1. ثبات مانع الإعلانات وعدم عودة الإعلانات بعد إعادة تشغيل التطبيق.
2. جودة فعلية صحيحة (عدم اختيار 1080p/4K ثم التشغيل بجودة أقل).
3. تقليل التقطيع والتجمّد والـ buffering.
4. تسريع الصور المصغرة والقوائم.
5. إصلاح مشاكل الشبكة وDNS وCDN دون إخفاء الأعطال الحقيقية.
6. الحفاظ على الواجهة الأصلية وعدم فرض إعدادات codec أو HDR أو الصوت على كل الأجهزة.

### فحص مباشر لملفات المصدر في الفرع الحالي

#### أمان #423
- تم فحص `cobalt/android/apk/app/src/main/java/dev/cobalt/coat/BaseStarboardBridge.java`.
- `installAppFromURL(String url)` ما زالت تفتح `new java.net.URL(url).openStream()` مباشرة، دون قصر البروتوكول على HTTPS، أو allowlist للمصدر، أو حد لحجم التنزيل، أو التحقق من SHA-256/توقيع APK. هذه ثغرة حقيقية في الكود الحالي وتحتاج إصلاحًا مصممًا مع مسار التحديث الفعلي قبل التنفيذ.
- تم فحص `cobalt/android/apk/app/src/main/java/dev/cobalt/dial/DIALServer.java`.
- التحقق من عنوان العميل المحلي يستخدم بالفعل `isLoopbackAddress()`, `isSiteLocalAddress()`, `isLinkLocalAddress()` وIPv6 ULA؛ لذلك إصلاح اعتبار كل 172.* شبكة خاصة موجود بالفعل في هذا الفرع.
- ما زال الرد يرسل `Access-Control-Allow-Origin: *`، وبيانات `mLastAdditionalData` تبقى مخزنة بعد POST وتعود في GET. لا تحذفها بعد أول GET دون فهم دورة DIAL لأن ذلك قد يكسر casting؛ يلزم اختبار بروتوكول DIAL أولًا.
- ملف `cobalt/shell/android/shell_apk/AndroidManifest.xml.jinja2` يضع `android:debuggable="true"` وprofileable، مع تعليق يقول إن القالب مخصص لغلاف التطوير. يجب التحقق من الـ manifest النهائي الذي يدخل APK الإنتاج قبل تغيير هذا السطر.
- `cobalt/android/BUILD.gn` يحتوي حاليًا على `debug.keystore` واسم/كلمة مرور مفتاح Android الافتراضي في هدف APK. لا تنشئ مفتاح توقيع خاصًا أو تغيّر طريقة التوقيع عشوائيًا؛ يلزم تصميم release signing وCI يحافظ على تحديثات التطبيق وعدم كسر التثبيت فوق النسخة الحالية.

#### الصوت والتقطيع #427
- `AudioTrackBridge.java` ما زال ينشئ المسار غير tunnel باستخدام نفس `sampleType`، ويكتب `float[]` مباشرة عند PCM_FLOAT.
- الاقتراح الوارد في #427 خاص بتقطيع صوت MediaTek + HDMI ARC/eARC، وليس إثباتًا لمشكلة في TCL المستخدم. لا تطبق تحويل PCM16 عالميًا؛ الأفضل لاحقًا إضافة خيار اختياري واختبارات لمزامنة A/V وPCM_FLOAT وPCM16 وtunnel mode.

#### جودة الفيديو والـ codecs
- `MediaCodecUtil.java` يحتوي بالفعل على VP9 allowlist حسب `Build.BRAND` و`Build.MODEL`. توجد علامة TCL ضمن قائمة العلامات، لكن لا يُسمح بكل موديلات TCL تلقائيًا؛ يلزم تطابق الموديل المحدد.
- موديل التلفزيون الدقيق غير مثبت في هذه الجلسة؛ لذلك لا تفرض VP9 أو AV1 ولا تعدّل HDR/BT.709 عالميًا. اختيار codec غير مناسب قد يزيد التقطيع أو يخفض الجودة بدل تحسينها.
- Reddit report عن اختيار 1080p ثم استمرار 480p يذكر تجربة اختيار codec صريح بدل Auto، لكنه حل تجريبي لحالة فردية وليس إصلاحًا عامًا. يجب فحص بيانات Stats for Nerds/codec الفعلي قبل أي تغيير.

#### الشبكة ومانع الإعلانات
- وثائق المشروع تقول إن أجهزة Google TV تحتاج الوصول إلى `cdn.jsdelivr.net` حتى يعمل تحميل مكونات TizenTube؛ عدم الوصول قد يسبب رجوع الإعلانات أو فشل بعض المزايا.
- بلاغ #408 يطلب إخفاء إشعار فشل JSDelivr، لكن إخفاء الإشعار ليس إصلاحًا للشبكة. إن أضيف الخيار لاحقًا، يبقى retry/التسجيل التشخيصي قائمًا ويكون الإشعار مفعّلًا افتراضيًا.
- نقاش Reddit حول عودة الإعلانات بعد تحديث Google TV/WebView يذكر أن إعادة التثبيت نجحت عند بعض المستخدمين فقط؛ لا تعتبرها إصلاحًا جذريًا.
- من المهم تتبع مكان userscript وحقن مانع الإعلانات: قد يكون جزءًا من حزمة TizenTube الخارجية المحملة عبر CDN وليس ضمن ملفات Cobalt التي تم فحصها حتى الآن. لا تُنشئ نسخة محلية أو fallback قبل تحديد الإصدار ومصدر السكربت والتحقق من سلامته.

#### مشاكل واجهة المشغل
- #430 بلاغ حديث من TCL Android 11 عن معاينات الصفوف 11+ التي تستبدل الفيديو الجاري. يلزم فحص كود الواجهة/التعامل مع preview lifecycle، ثم اختبار الريموت والتنقل أثناء تشغيل الفيديو.
- #422 و#416 ما زالا يحتاجان فحص منطق أزرار المشغل وإعدادات الإظهار/الإخفاء، وليس مجرد تغيير CSS.

### حالة التنفيذ والقيود
- تم فحص ملفات المصدر الفعلية أعلاه، ولم يتم تعديل كود التطبيق في هذه الجلسة.
- لا توجد نتيجة build أو اختبار على تلفزيون TCL؛ لا تدّعِ أن الجودة أو التقطيع أو مانع الإعلانات قد تم إصلاحها.
- لا تطبق workarounds خاصة بجهاز Xiaomi/Vestel/Sony أو صندوق AOSP على كل الأجهزة.
- الخطوة التالية: تحديد مكان userscript/CDN داخل المشروع أو مصدره الخارجي، مراجعة دورة تحديث APK وDIAL، ثم إعداد إصلاحات صغيرة منفصلة مع اختبارات قبل commit. أعطِ الأولوية لمانع الإعلانات/تحميل السكربت وجودة الفيديو والتقطيع، مع إصلاحات الأمان عالية الخطورة بالتوازي.

### مصادر إضافية
- https://github.com/reisxd/TizenTubeCobalt/issues/430
- https://github.com/reisxd/TizenTubeCobalt/issues/423
- https://github.com/reisxd/TizenTubeCobalt/issues/427
- https://github.com/reisxd/TizenTubeCobalt/issues/408
- https://github.com/reisxd/TizenTube/issues/796
- https://github.com/reisxd/TizenTube/issues/795
- https://github.com/reisxd/TizenTube/issues/793
- https://www.reddit.com/r/TizenTube/comments/1x5nz5e/tizentube_cobalt_video_quality_issue/
- https://www.reddit.com/r/TizenTube/comments/1ublzo5/if_in_doubt_reinstall/
- https://tizentube.app/


### تصحيح مهم بعد مقارنة الفرع مع main
مقارنة `fix/bug-audit-baseline` مع `main` في مستودع المستخدم أظهرت أن الفرع متقدم بأربعة commits، ويتضمن بالفعل تعديلين في كود التطبيق سابقين لهذه الجلسة، وليس مجرد ملف التوثيق:
- `cobalt/android/apk/app/src/main/java/dev/cobalt/coat/NetworkStatus.java`: يتحقق الآن من `NET_CAPABILITY_INTERNET` و`NET_CAPABILITY_VALIDATED` بدل اعتبار وجود Wi‑Fi/شبكة فقط دليلًا على الإنترنت، ويعيد فحص الشبكة الافتراضية عند تبدلها. هذا تحسين فعلي في اكتشاف الاتصال، لكنه لا يصلح DNS أو CDN أو buffering بذاته.
- `cobalt/android/apk/app/src/main/java/dev/cobalt/dial/DIALServer.java`: يضيف فحص عنوان العميل المحلي ويرفض طلبات DIAL القادمة من خارج الشبكة المحلية. هذا تحسين أمني موجود بالفعل في فرع العمل.
- هذه التعديلات كانت موجودة قبل commit التوثيق `332d196...`؛ لم أقم أنا بإعادة كتابتها في جلسة المتابعة. لم يتم تشغيل build أو اختبارات جهاز لها بعد.
- لذلك حالة العمل الصحيحة: يوجد تعديلان برمجيان سابقان في الفرع، وتم توثيق تدقيق إضافي في هذه الجلسة، لكن لم تُنفذ بعد إصلاحات مانع الإعلانات/جودة الفيديو/التقطيع.
