#pragma once
#include "MSVSDefs.h"

const int NUM_VERIFY_MEASURE_TEST_POINTS = 5;
const int NUM_VERIFY_MEASURE_SAMPLES = 1024;

const double PERCENT_OF_RANGE_LIMIT = 1.0;
const double PERCENT_OF_VALUE_LIMIT = 1.0;
const double RANGE_INVARIANT_OFFSET_MILIVOLTS = 5.0; 

const double PERCENT_OF_RANGE_NOISE_LIMIT = 0.5;
const double RANGE_INVARIANT_NOISE_VOLTS = 0.01;

BOOL CheckPmuConnection(int slot);
