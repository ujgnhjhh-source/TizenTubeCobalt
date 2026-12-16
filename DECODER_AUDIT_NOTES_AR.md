# ملاحظات تدقيق Decoder — TizenTube Cobalt

التاريخ: 2026-12-16
المستودع: https://github.com/ujgnhjhh-source/TizenTubeCobalt
الفرع: fix/bug-audit-baseline
الغرض: متابعة التدقيق بعد مقارنة MeeTube TV وFlow-Tube، دون تعديل كود التشغيل أو إجراء build.

## فحص جديد لآلية اختيار Decoder في Cobalt

### الملفات التي تمت قراءتها من فرع العمل
- `media/gpu/android/media_codec_video_decoder.cc`
- `media/gpu/android/codec_allocator.cc`
- `media/base/android/java/src/org/chromium/media/MediaCodecUtil.java`
- `media/base/android/media_codec_bridge_impl.cc`

### النتائج المثبتة من الكود

1. `SelectMediaCodec()` في `media_codec_video_decoder.cc`:
   - يطابق الـdecoder مع codec وprofile وlevel وحجم coded frame ومتطلبات secure codec.
   - يمر على قائمة decoder info بالترتيب؛ أول Hardware decoder مطابق يتم اختياره مباشرة.
   - يحتفظ بأول Software decoder مطابق كخيار احتياطي، ولا يختاره إلا إذا لم يُعثر على Hardware decoder، وضمن شروط السماح بالـsoftware decoder.
   - هذا ليس قياسًا لقدرة decoder على تشغيل 4K/60 أو معدل الإطارات الفعلي؛ المطابقة الحالية تعتمد على profile/level وحدود coded size.

2. `GenerateSupportedConfigs()`:
   - ينشئ supported configs من decoder info cache.
   - يستخدم profile وcoded_size_min وcoded_size_max، ولا يظهر في هذا المسار تقييم الأداء الفعلي لكل دقة/FPS.
   - لا ينبغي اعتبار إعلان دعم codec أو حجم معين ضمانًا أن الجهاز سيشغله بسلاسة.

3. `MediaCodecUtil.java`:
   - يصنف software codecs عبر API الحديثة وأسماء codecs المعروفة.
   - يجمع profile levels من MediaCodec capabilities.
   - لا يوجد استدعاء لـ `getSupportedPerformancePoints()` في الملف الذي فُحص.
   - غياب Performance Points ليس دليلًا وحده على خلل؛ بعض OEMs لا تعلنها بدقة أو لا توفرها.

4. `CodecAllocator`:
   - لديه آلية لاكتشاف تعليق عمليات إنشاء/تحرير MediaCodec وتحويل بعض الطلبات المستقبلية إلى software task runner.
   - هذه آلية للتعامل مع تعليق allocator، وليست fallback عامًا مضمونًا عند فشل decoder initialization أو انخفاض FPS أثناء التشغيل.

5. `media_codec_bridge_impl.cc`:
   - يستمر هذا المسار في تمرير معلومات MediaCodec وبيانات الفيديو/الألوان؛ لا يوجد من هذا الفحص وحده دليل يبرر تغيير HDR أو color space على كل الأجهزة.

## المقارنة العملية مع MeeTube TV

- MeeTube TV يراقب decoder initialization ووقت أول frame وdropped frames وbuffering، ويستخدم قدرات decoder وقياس الأداء لاختيار المسار.
- Cobalt يملك بالفعل بنية MediaCodec أصلية واختيار hardware/software وطبقات Surface/Overlay؛ لذلك لا ننقل ExoPlayer أو SurfaceView الخاص بـMeeTube.
- أفضل فكرة تستحق التكييف هي تحسين الرصد والقياس، ثم استخدام الأداء الفعلي لتجنب اختيار مسار غير مناسب، مع إبقاء مسار Cobalt الأصلي.
- لا نضيف شرطًا يعتمد على `getSupportedPerformancePoints()` وحده، ولا نرفض decoder إذا كانت بيانات OEM ناقصة.

## قرارات هذه النقطة

- لم يتم تعديل أي ملف كود.
- لم يتم تشغيل build أو اختبارات؛ وهذا يوافق توجيه المستخدم بتأجيل البناء والاختبار إلى ما بعد اكتمال التعديلات.
- لا نغيّر codec priority أو VP9/AV1 أو HDR/SDR بشكل عام دون بيانات من التلفزيون المستهدف.
- لا نعتبر هذه النتائج إصلاحًا للتقطيع؛ إنها تحديد لموضع مناسب لمتابعة التدقيق.

## الخطوة التالية

1. تتبع تسجيل metrics الحالية في `MediaCodecVideoDecoder` وطبقات renderer/compositor لمعرفة ما إذا كانت لدينا قياسات decoder init وfirst frame وdropped frames.
2. فحص دورة حياة Surface/Overlay بالتوازي مع بلاغ معاينة الصفوف #430، لتحديد هل التقطيع/استبدال الفيديو من decoder أم من العرض.
3. عند ظهور فجوة قياس حقيقية، إضافة logging/metrics محدود أولًا قبل تغيير اختيار decoder.
4. تسجيل كل تعديل كـcommit صغير، مع عدم الادعاء بنجاح إصلاح قبل وجود اختبار.
