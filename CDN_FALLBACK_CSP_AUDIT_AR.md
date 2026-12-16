# تدقيق محاولة CDN الاحتياطية وسياسة CSP — 2026-12-16

الفرع: `fix/bug-audit-baseline`
نقطة البداية التي تمت مراجعتها: `b535974e1ead87542cac044090ca06078482f7d2`
الملفات:
- `third_party/blink/renderer/core/dom/document.cc`
- `third_party/blink/renderer/core/frame/csp/content_security_policy.cc`

## النتيجة

لم يُثبت أن محاولة UNPKG الاحتياطية تعمل. توجد عقبتان واضحتان في التصميم الحالي تستلزمان إصلاحًا قبل اعتبار fallback صالحًا:

1. **معالج الخطأ inline:** يضع `document.cc` نص JavaScript في الخاصية `onerror` عبر `kOnerrorAttr`. يمر تنفيذ معالجات الأحداث inline عبر فحص CSP من نوع `InlineType::kScriptAttribute` في `ContentSecurityPolicy::AllowInline`. استثناءات TizenTube الموجودة في `AllowFromSource` تخص تحميل موارد خارجية ولا تمنح إذنًا لمعالجات الأحداث inline. لذلك، إذا كانت سياسة YouTube تفرض `script-src-attr` أو تمنع inline script attributes، فلن يعمل المعالج. لا ينبغي تخفيف CSP بإضافة `unsafe-inline`؛ نحتاج آلية native/event listener لا تعتمد على inline JavaScript.

2. **مضيف UNPKG غير موجود في استثناء ScriptSrcElem:** في `content_security_policy.cc`، المضيف الوحيد المعرّف كـTizenTube script host هو `cdn.jsdelivr.net`. لا يتضمن الاستثناء `unpkg.com`. لذلك لا يحصل طلب fallback إلى UNPKG على استثناء CSP الحالي، وقد تمنعه سياسة الصفحة. يجب إضافة المضيف الاحتياطي ضمن استثناء ScriptSrcElem المقيد بأصل YouTube HTTPS، وبالمنفذ 443 فقط، بعد حل آلية الخطأ الآمنة.

## ما لم يتغير

- لم يتم تعديل أي كود في هذه الجولة.
- لم يتم تخفيف CSP أو إضافة `unsafe-inline`.
- لم يتم تغيير رابط JSDelivr أو قيمة SRI.
- لا يوجد build أو unit test أو اختبار على TCL Google TV.

## خطة الإصلاح الآمنة

1. إيجاد نمط Blink native موثوق لتسجيل listener لحدث `error` على عنصر script، ثم تبديل `src` إلى عنوان UNPKG المثبت عند فشل JSDelivr. يجب منع حلقة retry، والإبقاء على SRI نفسه.
2. إضافة `unpkg.com` إلى قائمة script hosts فقط داخل استثناء YouTube HTTPS الحالي، مع إبقاء قيود الأصل والمنفذ.
3. إضافة اختبارات CSP تغطي:
   - السماح بتحميل JSDelivr وUNPKG من صفحة YouTube HTTPS فقط.
   - رفضهما من أصل آخر، أو عبر HTTP، أو منفذ غير 443.
   - عدم السماح بمعالجات الأحداث inline أو تخفيف `script-src-attr`.
4. اختبار سلوك fallback عند فشل المصدر الأول، ونجاح المصدر الثاني، وفشل المصدرين، وفشل SRI.
5. تشغيل format/build/tests قبل اعتبار الإصلاح ناجحًا، ثم اختبار APK على TCL Android 12.

## الحالة

هذه الجولة اكتشفت عيبًا تصميميًا محتملًا قويًا في fallback الحالي، لكنها **ليست إصلاحًا**. لا تدّعِ أن fallback يعمل حتى تنفذ الخطوات والاختبارات أعلاه.


## استكمال فحص آلية listener الأصلية

- تأكد أن `HTMLScriptElement` يرث من `HTMLElement`، وبالتالي من `EventTarget`، وأن `EventTarget` يوفّر overload أصليًا لـ`addEventListener(const AtomicString&, EventListener*, bool)`.
- يوجد في Blink أساس مخصص للمستمعات المكتوبة بـC++ عبر `NativeEventListener`، مع `Invoke(ExecutionContext*, Event*)` وGarbage Collection tracing.
- هذا يثبت أن مسار native listener قابل للتصميم دون inline handler، لكنه لا يعني أن listener قد نُفّذ أو اختُبر. يجب أن يحتفظ listener بعنصر script بطريقة آمنة، ويتعامل مع المحاولة الأولى والثانية دون حلقة، ويعرض التنبيه بعد فشل الثانية فقط.
- لم يتغير الكود في هذا الاستكمال. نقطة التقدم محفوظة؛ الخطوة التالية هي تنفيذ listener صغير واختبار CSP مع إضافة UNPKG إلى استثناء ScriptSrcElem المقيد.
