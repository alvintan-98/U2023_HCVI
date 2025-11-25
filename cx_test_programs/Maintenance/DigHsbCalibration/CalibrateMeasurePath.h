#pragma once
#include "MSVSDefs.h"

const float FORCE_LO_LIMIT = 80;
const float FORCE_HI_LIMIT = 100;

const int MEASURE_ARRAY_SIZE = 1000;

const double DIGHSB_PERCENT_OF_RANGE_LIMIT = 0.75;
const double DIGHSB_RANGE_INVARIANT_OFFSET_MILIVOLTS = 5.0; 

BOOL CheckPmuConnection(int slot);

