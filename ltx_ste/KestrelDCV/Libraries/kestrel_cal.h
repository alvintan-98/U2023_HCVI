//Cal File functions
#pragma once

#include "../../Kestrel/KestrelLibs/kestrel_IO.h"






TMResultM  CalibrateEBandSourcesLevels(UnsignedS port =0);

TMResultM CalibrateEBandSources(UnsignedS port =0);
TMResultM CalibrateEBandMeasure(UnsignedS port = 0);

TMResultM CalibrateQBandSource(void);
TMResultM CalibrateQBandMeasure(void);




