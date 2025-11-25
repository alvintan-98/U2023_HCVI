//Verify File functions
#pragma once

#include "../../Kestrel/KestrelLibs/kestrel_IO.h"







TMResultM VerifyEBandSources(UnsignedS port = 0,FloatS startLevel = -15,FloatS stopLevel  = -15, FloatS stepSize = -1);
TMResultM VerifyEBandMeasure(UnsignedS srcPort = 0,UnsignedS msrPort = 0,FloatS startLevel = 10,FloatS stopLevel=-40,FloatS stepSize = -5,    BoolS ApplyCableCalFactor_SRC = false,BoolS ApplyCableCalFactor_MEAS = false,BoolS ApplyDUTCalFactor_SRC = false,BoolS ApplyDUTCalFactor_MEAS = false, FloatS MsrLevel = -30.0, BoolS plotData = false, StringS DataFileNote = "");

TMResultM VerifyQBandSources(void);
TMResultM VerifyQBandMeasure(FloatS startLevel = 10,FloatS stopLevel=-40,FloatS stepSize = -5, BoolS ApplyCableCalFactor_SRC = false, BoolS ApplyCableCalFactor_MEAS = false, FloatS MsrLevel = -30.0, BoolS plotData = false , StringS DataFileNote = "");

TMResultM VerifyHMMLB();

TMResultM VerifyEBandContacter(UnsignedS srcPort,UnsignedS msrPort,FloatS startLevel,FloatS stopLevel, FloatS stepSize, BoolS plotData);
















