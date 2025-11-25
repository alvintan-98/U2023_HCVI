#pragma once

#include <Unison.h>
#include <iostream>
#include    <UTL_ModDemod.h>
//#include "DlogMod.h"
//#include "Routines.h"
#include "unit_test/LtxSutMacros.h"

enum calcSamplesType { low =0 , equal=1, high=2 };

TMResultM testStartCalcsFromArray();
TMResultM testStartCalcsFromArrayCalcOffsets();
TMResultM StartCalcsFromArraySetup(StringS waveformNameIn, calcSamplesType csType);
