#ifndef _SOURCE_H_
#define _SOURCE_H_

TMResultM LogDmmId();
TMResultM VerifyAwgSupplies();
TMResultM CalibrateAwgAdc();
TMResultM CalibrateAwg();
TMResultM CalibrateAwgCorrection();
TMResultM CalibrateModulatorDcNull(BoolS reducedFreq, BoolS cellularFreq);
TMResultM CalibrateModErrors(BoolS reducedFreq, BoolS cellularFreq);
TMResultM CalibrateRMSDetector();
TMResultM CalibrateSource(BoolS reducedFreq, BoolS cellularFreq);
TMResultM CalibrateDsa3V2();
TMResultM CalibrateDsa3(BoolS reducedFreq, BoolS cellularFreq);
TMResultM CalibrateDsa3V3();
TMResultM CalibrateLjc();
TMResultM CalibrateSourceFilterDelta();

TMResultM DebugModErrors( );




#endif
