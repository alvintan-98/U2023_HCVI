// *************************************************************************************
//  Module      : wrappers.h
//  Description : define prototypes of functions from various source code
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef WRAPPERS_H
#define WRAPPERS_H

#include <Unison.h>
#include <iostream>
#include <iomanip>
#include <map>
#include <string>
#include "myEnums.h"

// prototypes for wrapper functions to access LTXCapps::Profiler class
void SnapBlanketProfiler(StringS Comment, StringS PostComment);
void StartBlanketProfiler(BoolS DoPrint, StringS CommentForHeader);
void StopBlanketProfiler(StringS Comment, StringS PostComment);
FloatS GrabBlanketProfilerLastTime();

namespace LTXCapps
{
    IntS GetPinResourceChannel(PinML Pins);
    StringS GetPinResourceName(PinML Pins);
    StringS GetWholePinName(PinML Pins);
    StringS WhereAmI();
    StringSL StringArray(StringS Delimiter, StringS DelimitedString);
    void PrintHistogram(IntS NumBins, FloatS BinValue, FloatS MinBinValue, FloatS MaxBinValue, IntS PercentIncr, IntS BinIncr, FloatM1D HistogramArray, StringS Title, BoolS IsScalar);
    BoolM TestPatternReturnAsBool(StringS PatternName, BoolS EnableDlog, EnumM<TM_RESULT> SimulatedResult);
}

#endif
