//
// Copyright (C) LTX Corporation, Westwood, MA 2004
//               ALL RIGHTS RESERVED
//
// Author: Alexei Goriainov
// Module: EVm_PatternLoad.h
// Created: Apr 21, 2004
// Description:
//‘
// History:
//    04-21-2004  agoriain  Initial version

#ifndef EVM_PATTERNLOAD_H
#define EVM_PATTERNLOAD_H

#include "EVm_Include.h"

MSD_FX1_ETIC_API(MSD_STATUS EVm_PatternDump(const char* patternName, const char* fileName, const int flags));
MSD_FX1_ETIC_API(MSD_STATUS msd_patterns_clear());

class FXPatternLoadData;

#endif //EVM_PATTERNLOAD_H
