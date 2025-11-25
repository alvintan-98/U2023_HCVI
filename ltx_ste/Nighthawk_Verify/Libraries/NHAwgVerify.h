#pragma once

#include <Unison.h>

TMResultM NHAwgVerify( PinML awgPins, StringS acSpecFileName, StringS dcSpecFileName, IntS fileNum, IntS specNum, IntS fNum, IntS vNum, IntS oNum, BoolS EnablePlots);

bool NHAwgAcAccuracy( PinML& awgPins, PinML& digPins, StringS& acSpecFileName, IntS specNum, IntS fNum, IntS vNum, IntS oNum, BoolS EnablePlots);

bool NHAwgDcAccuracy( PinML& awgPins, PinML& digPins, StringS& dcSpecFileName, IntS specNum, IntS fNum, IntS vNum, IntS oNum, BoolS EnablePlots);

BoolS NHAwgGetDigPins(  PinML &awgPins, PinML &digPins  );
