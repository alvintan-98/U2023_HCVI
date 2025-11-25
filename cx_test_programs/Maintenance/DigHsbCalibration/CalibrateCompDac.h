#pragma once
#include "DigHsb/DigHsbBoard.h"
const double OFFSET_HI_LIMIT = 5.0;  //5% of range
const double OFFSET_LO_LIMIT = -5.0; //-5% of range

const int NUM_AVGS=50;

unsigned int NullifyCompDacOffset(int slot, int chan, DIGHSB_CONN_TYPE connect);

