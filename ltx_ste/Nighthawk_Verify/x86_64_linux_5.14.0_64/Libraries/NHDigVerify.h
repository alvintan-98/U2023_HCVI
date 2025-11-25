#pragma once

#include <Unison.h>

TMResultM NHDigVerify( PinML digPins, StringS acAccSpecFile, StringS dcAccSpecFile, StringS spectrumSpecFile, IntS fileNum, IntS specNum, IntS fNum, IntS vNum, IntS oNum, BoolS EnablePlots);

bool NHDigAcAccuracy( PinML& digPins, PinML& awgPins, StringS& accSpecFileName, IntS& AcAccSpecFile, IntS& fNum, IntS& vNum, IntS& oNum, BoolS& EnablePlots, BoolS& relToFmin);

bool NHDigDcAccuracy(  PinML& digPins, PinML& awgPins, StringS& offSpecFileName, IntS& offSpecNum, IntS& fNum, IntS& vNum, IntS& oNum, BoolS& EnablePlots);

bool NHDigSpectrum(  PinML& digPins, PinML& awgPins, StringS& spectrumSpecFileName, IntS& spectrumSpecNum, IntS& fNum, IntS& vNum, IntS& oNum, BoolS& EnablePlots);

BoolS NHDigGetAwgPins(  PinML& digPins, PinML& awgPins );
