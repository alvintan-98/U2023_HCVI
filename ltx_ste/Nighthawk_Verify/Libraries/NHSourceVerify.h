#pragma once

#include <Unison.h>


TMResultS NHSourceVerify(PinML srcPins, StringS SrcSpecFile, IntS SpecNum, IntS RFNum, IntS LvlNum, BoolS EnablePlots);  

BoolS NHGetPairedPins( PinML &pins, PinML &pairedPins );

