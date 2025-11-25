// *************************************************************************************
//  Module      : mySearchRoutines.h
//  Description : classes that use the Digital and Dtmu API search methods
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************
#ifndef MYSEARCHROUTINES_H
#define MYSEARCHROUTINES_H

#include <Unison.h>

namespace LTXCapps
{
    class EdgeSearch
    {
    public:
        EdgeSearch(EnumS<DIGITAL_SEARCH_ALGORITHM> DigitalSearchAlgorithm, IntS DebugLevel, StringS PatternName, PinML DrivePins, PinML TestPins, 
            FloatM TargetValue, Parameter SpecParameter, FloatS MinValue, FloatS MaxValue, 
            FloatS FailCountTolerance, FloatS MaxRes, IntS NumSteps, IntS TargetFailCount);
        EdgeSearch() {};
        virtual ~EdgeSearch() {};
        IntM1D NumSearchSteps;
        UnsignedM1D FinalFailCount;
        BoolM1D TransitionFound;
        FloatM1D MeasuredResults;
        PinML DrivePins;
        PinML TestPins;
        PinML SpecPins;
        FloatM TargetValue;
        Parameter SpecParameter;
        IntS DebugOn, DebugLevel1, DebugLevel2;
    private:
        void DoBinarySearch(StringS PatternName, FloatS MaxRes, IntS NumSteps, FloatS MinValue, 
            FloatS MaxValue, IntS TargetFailCount, FloatS FailCountTolerance);
        UnsignedM1D DoExecuteSearchStep(PinML SpecPins, StringS PatternName, FloatM1D new_value, 
            IntS TargetFailCount, UnsignedS1D &FailCount, BoolM1D &PatternResult, SITE current_site);
        BoolM TestPatternReturnAsBool(StringS PatternName, BoolS EnableDlog, EnumM<TM_RESULT> SimulatedResult);
    };
}
#endif
