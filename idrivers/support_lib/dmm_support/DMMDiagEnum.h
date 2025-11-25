#pragma once

///////////////////////////////////////////////////////
//
//      DMM DIAG Enum DRIVER
//      Additional APIs unique to diags.
//
///////////////////////////////////////////////////////
#include "dmm/diag/DMMDiag.h"

namespace DMM_Enum {

enum eMode {Volt,Curr,Res,FRes};
enum eRrng {tenOhm,fiftyOhm,hundredOhm,oneKOhm,tenKOhm,hundredKOhm,oneMOhm,tenMOhm,hundredMOhm,defaultOhm};
enum eIrng {hundredNanoAmp,oneMicroAmp,tenMicroAmp,hundredMicroAmp,oneMiliAmp,tenMiliAmp,hundredMiliAmp,oneAmp,threeAmp,defaultAmp};
enum eVrng {hundredMiliVolt,oneVolt,tenVolt,hundredVolt,thousandVolt,defaultVolt};
enum ePort {port0 = 0, port1 = 1};
enum eAutoZero { AUTO_ZERO_OFF, AUTO_ZERO_ONCE, AUTO_ZERO_ON };

const int MaxLen = 256;
const int MaxSample = 1024;
const int MaxDelay = 3600;    // delay in second
const double DMM_NO_VALUE = -112345.0;

} // namespace DMM_Enum


