#pragma once

#include <Unison.h>


TMResultS NHMeasureVerify( PinML msrPins, StringS MeasSpecFile, IntS SpecNum, IntS RFNum, IntS LvlNum, IntS IfNum, BoolS EnablePlots);

BoolS NHGetPins( PinML &msrPins, PinML &srcPins );

FloatS CallBack_GetGenToRFPinCalfactor(PinML &measPin);
