/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#ifdef DEBUG
#define SPEEDFACTOR 10.0
#else
#define SPEEDFACTOR 1.0
#endif


extern "C" TESTAPP_API void MeasureStepBus1(void);
extern "C" TESTAPP_API void MeasureStepBus2(void);
extern "C" TESTAPP_API void MeasureVCPlusPlus (void);
extern "C" TESTAPP_API void MeasureTester (void);
extern "C" TESTAPP_API void MeasureSba    (void);
extern "C" TESTAPP_API void MeasureVi     (void);
extern "C" TESTAPP_API void MeasurePpvi   (void);
extern "C" TESTAPP_API void MeasureAwg    (void);
extern "C" TESTAPP_API void MeasureDig    (void);
extern "C" TESTAPP_API void MeasureRf16   (void);
extern "C" TESTAPP_API void MeasureDdp    (void);
extern "C" TESTAPP_API void MeasureMath   (void);
