// *************************************************************************************
//  Module      : mySearchRoutines.h
//  Description : classes that use the Digital and Dtmu API search methods
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************
#include "mySearchRoutines.h"
using namespace std;
namespace LTXCapps
{
    EdgeSearch::EdgeSearch(EnumS<DIGITAL_SEARCH_ALGORITHM> DigitalSearchAlgorithm, IntS DebugLevel, StringS PatternName, 
            PinML Drive_pins, PinML Test_pins, FloatM Target_value, Parameter spec_parameter, FloatS MinValue, FloatS MaxValue, 
            FloatS FailCountTolerance, FloatS MaxRes=1.0ps, IntS NumSteps=1, IntS TargetFailCount=1)
    {
        DrivePins = Drive_pins;
        TestPins = Test_pins;
        TargetValue = Target_value;
        SpecParameter = spec_parameter;
        DebugOn = 0;
        DebugLevel1=1;
        DebugLevel2=2;
        if (DebugLevel>=0 && DebugLevel<=2) DebugOn = DebugLevel;
        IntS num_test_pins = TestPins.GetNumPins();
        NumSearchSteps.Resize(num_test_pins);
        FinalFailCount.Resize(num_test_pins);
        MeasuredResults.Resize(num_test_pins);
        TransitionFound.Resize(num_test_pins);
        TransitionFound = false;
        PinMLIter test_pins = TestPins.Begin(); 
        PinMLIter drive_pins; 
        if (DrivePins.ValidGroup()) 
            drive_pins = DrivePins.Begin();
        else
            drive_pins = TestPins.Begin();
        for (test_pins.Begin(); !test_pins.End(); ++test_pins) SpecPins += *test_pins;
        for (drive_pins.Begin(); !drive_pins.End(); ++drive_pins) SpecPins += *drive_pins;
        switch(DigitalSearchAlgorithm)
        {
            case DIGITAL_SEARCH_LINEAR_LINEAR:
            case DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL:
            case DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS:
            case DIGITAL_SEARCH_LINEAR:
            {
                break;
            }
            case DIGITAL_SEARCH_BINARY_LINEAR:
            case DIGITAL_SEARCH_BINARY:
            {
                DoBinarySearch(PatternName,MaxRes,NumSteps,MinValue,MaxValue,TargetFailCount,FailCountTolerance);
                break;
            }
            default: {break;}
        }
        DebugLevel1 = 1;
    }
    void EdgeSearch::DoBinarySearch(StringS PatternName, FloatS MaxRes, IntS NumSteps, FloatS MinValue, 
        FloatS MaxValue, IntS TargetFailCount, FloatS FailCountTolerance)
    {
        IntS num_test_pins = TestPins.GetNumPins(), num_spec_pins = SpecPins.GetNumPins(),
             StepCount, i, j, MasterStepCount;
        IntS1D StepCountArray(num_test_pins);
        BoolM FirstPatternResult;
        BoolM1D PatternResult(num_test_pins);
        BoolS1D PreviousPatternResult(num_test_pins);
        FloatM1D new_value(num_spec_pins);
        FloatS Span, StepValue, LastValue, CurrentValue, InterpolateValue, Direction=1;
        FloatS1D StepValueArray(num_spec_pins), LastValueArray(num_spec_pins), DirectionArray(num_spec_pins), SpanArray(num_spec_pins);
        BoolS AllDone;
        UnsignedM1D PatternPinsResult(num_spec_pins);
        UnsignedS1D FailCount(num_spec_pins), LastFailCount(num_spec_pins);
        PinM CurrentTestPin;
        DIGITAL.SetupSearch(SpecPins,SpecParameter,MinValue,MaxValue,PatternName);
        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
        for(site_iter.Begin(); !site_iter.End(); ++site_iter) 
        {
            SITE current_site = site_iter.GetValue();
            BoolS JustStarted=true, UseInterpolatedValue=false;
            AllDone = false;
            RunTime.SetActiveSites(current_site);
            PinML local_spec_pins = SpecPins;  //might try to pull pins out as the transition is found for further optimization
            //DIGITAL.SetupSearch(local_spec_pins,SpecParameter,MinValue,MaxValue,PatternName);
            //bunch of initialization for parameters used to determine transition 
            CurrentValue = MinValue;
            new_value = FloatM(CurrentValue);
            LastValue = CurrentValue;
            LastValueArray = LastValue;
            StepValue = MATH.Abs((MaxValue-MinValue)/16*7);
            Span = StepValue;
            StepValueArray = StepValue;
            SpanArray = Span;
            StepCount = 0;
            MasterStepCount = 0;
            StepCountArray = StepCount;
            Direction = 1;
            DirectionArray = Direction;
            RWBoolS1DIter transition_found = TransitionFound[current_site].Begin(); //size of num_test_pins
            RWBoolS1DIter pattern_result = PatternResult[current_site].Begin();
            RWBoolS1DIter previous_pattern_result = PreviousPatternResult.Begin();
            RWFloatS1DIter new_value_iter = new_value[current_site].Begin();
            RWFloatS1DIter step_value_iter = StepValueArray.Begin();
            RWFloatS1DIter direction_iter = DirectionArray.Begin();
            RWFloatS1DIter span_iter = SpanArray.Begin();
            RWFloatS1DIter last_value_iter = LastValueArray.Begin();
            RWFloatS1DIter measured_results = MeasuredResults[current_site].Begin();
            RWIntS1DIter step_count_iter = StepCountArray.Begin();
            RWIntS1DIter num_search_steps = NumSearchSteps[current_site].Begin();
            RWUnsignedS1DIter fail_count = FailCount.Begin();
            RWUnsignedS1DIter last_fail_count = LastFailCount.Begin();
            RWUnsignedS1DIter final_fail_count = FinalFailCount[current_site].Begin();
            PinMLIter test_pin_iter = local_spec_pins.Begin(); // first half of SpecPins is the test_pins
            // conditional looping for finding edge placement
            while (!AllDone && MasterStepCount < 256) //really, NumSteps at max of 256 is more than sufficient
            {
                //execute search step & determine pattern result
                PatternPinsResult = DoExecuteSearchStep(local_spec_pins,PatternName,new_value,TargetFailCount,FailCount,PatternResult,current_site);
                if (JustStarted)
                {
                    PreviousPatternResult = PatternResult[current_site]; //initialize PreviousPatternResult
                    LastFailCount = FailCount;
                }
                //determine if transition requirements are met
                transition_found.Begin();
                pattern_result.Begin();
                previous_pattern_result.Begin();
                new_value_iter.Begin();
                step_value_iter.Begin();
                direction_iter.Begin();
                span_iter.Begin();
                last_value_iter.Begin();
                measured_results.Begin();
                step_count_iter.Begin();
                num_search_steps.Begin();
                fail_count.Begin();
                final_fail_count.Begin();
                test_pin_iter.Begin();
                for (IntS i=0; i<num_test_pins; ++i,++transition_found,++fail_count,++test_pin_iter,++new_value_iter,++pattern_result,
                    ++previous_pattern_result,++step_value_iter,++step_count_iter,++direction_iter,++span_iter,++last_value_iter,
                    ++measured_results,++final_fail_count,++last_fail_count,++num_search_steps)
                {
                    if (!*transition_found && *step_count_iter<NumSteps) 
                    {
                        UseInterpolatedValue=false;
                        CurrentValue = *new_value_iter;
                        LastValue = *last_value_iter;
                        Direction = *direction_iter;
                        StepValue = *step_value_iter;
                        StepCount = *step_count_iter;
                        CurrentTestPin = *test_pin_iter;
                        if ( false && (*last_fail_count - TargetFailCount)*(*fail_count-TargetFailCount) < 0 && StepCount>1)
                        {
                            InterpolateValue = (CurrentValue+LastValue)/2;
                            if (MATH.Abs(InterpolateValue - TargetValue[current_site])<=100.0ps )
                            {
                                UseInterpolatedValue=true;
                            }
                        }
                        *transition_found = (*fail_count == TargetFailCount || MATH.Abs(StepValue)<MaxRes || 
                            (*fail_count>=FailCountTolerance*TargetFailCount && *fail_count<=(1+1-FailCountTolerance)*TargetFailCount) || 
                            UseInterpolatedValue ) && StepCount>1;
                        if (*transition_found) //do we meet the transition requirements
                        {
                            *measured_results = UseInterpolatedValue ? InterpolateValue : CurrentValue;
                            *num_search_steps = StepCount;
                            *final_fail_count = *fail_count;
                            if (DebugOn >= DebugLevel1 )
                            {
                                cout << "Pin: " << CurrentTestPin.GetName() <<" :NewValue: " << CurrentValue <<" :StepValue: " << StepValue
                                  << " :StepCount: " << StepCount-1 << " :DeltaFromTarget: " << CurrentValue-TargetValue[current_site] 
                                  << " :FinalFailCount: " << *fail_count << " :Count-FailVsTarget: " << *fail_count-TargetFailCount; 
                                if (UseInterpolatedValue)
                                    cout << "  :InterpolatedValue: " << InterpolateValue;
                                cout << endl;
                            }
                        }
                        else //determine next search step values
                        {
                            if (DebugOn == DebugLevel2)
                                cout << "Pin: " << CurrentTestPin << " :NewValue: "<< CurrentValue 
                                  << " :StepValue: " << StepValue*Direction<< " :StepCount: "<<StepCount
                                  << " :Span: " << Span << " :PatternResult: " << *pattern_result 
                                  << " :FailCount: " << *fail_count << " :Count-FailVsTarget: " << *fail_count-TargetFailCount << endl;
                            if (BoolS(*pattern_result)^BoolS(*previous_pattern_result)) //went from a Pass to Fail, or Fail to a Pass, need to change direction
                            {
                                if(DebugOn == DebugLevel2)
                                    cout << "          Pin: " << CurrentTestPin.GetName() << " :Interpolate: " << (CurrentValue+LastValue)/2. << endl;
                                Direction *= -1;
                            }
                            if (*previous_pattern_result != *pattern_result) 
                            {
                                StepValue = StepValue/16*7;
                                Span = StepValue*19/16;
                            }
                            else 
                            {
                                if (StepCount>0)
                                {
                                    if ((CurrentValue < MaxValue) && (CurrentValue > MinValue))
                                        StepValue = Span;
                                    else
                                    {
                                        StepCount = NumSteps;
                                        *step_count_iter = StepCount;
                                        continue;
                                    }
                                }
                            }
                            *span_iter = Span;
                            *last_value_iter = CurrentValue;
                            CurrentValue += StepValue*Direction;
                            if (CurrentValue > MaxValue)
                                CurrentValue = MaxValue;
                            if (CurrentValue < MinValue)
                                CurrentValue = MinValue;
                            //are we still in bounds?
                            //CurrentValue = (CurrentValue <= MaxValue && CurrentValue >= MinValue) ? CurrentValue : MATH.Abs((MaxValue-MinValue)/2);
                            *new_value_iter = CurrentValue;
                            *previous_pattern_result = *pattern_result;
                            *last_fail_count = *fail_count;
                            *step_value_iter = StepValue;
                            *step_count_iter = ++StepCount;
                            *direction_iter = Direction;
                        } // else we have not found a transition yet, (inside loop)
                    } //if !transition_found, then we'll determine the next set of iterative parameters for that pin.
                    if (TransitionFound[current_site]==true) //all transitions found 
                    {
                        AllDone  = true;
                        break;  //we can quit the for loop now and move onto the next site
                    }
                } //for loop for checking and calculating the search parameters on the test_pins.
                // if we have drive pins, we need to reset those to corresponding test_pins. i.e. If test_pin[0] value is 6.75ns, then drive_pin[0]
                // would need to be set to value 6.75ns.  
                if (num_spec_pins>num_test_pins) // we have both test and drive pins in the SpecPins group
                {
                    RWFloatS1DIter drive_value_iter = new_value[current_site].Begin();
                    for (IntS j=0;j<num_test_pins;++j,++drive_value_iter) 
                    new_value_iter.Begin();
                    for (IntS j=0;j<num_test_pins;++j,++new_value_iter,++drive_value_iter) *drive_value_iter = *new_value_iter;
                }
                JustStarted=false;
                ++MasterStepCount;
                if (StepCountArray == NumSteps) MasterStepCount = NumSteps;
            } //end of while loop for !AllDone
            //check to see if transistion found for all test pins
            if (!AllDone && DebugOn==0)
            {
                transition_found.Begin();
                step_value_iter.Begin();
                step_count_iter.Begin();
                measured_results.Begin();
                test_pin_iter.Begin();
                for (IntS i=0; !transition_found.End(); ++transition_found,++step_value_iter,++step_count_iter,++measured_results,++test_pin_iter)
                {
                    if (!*transition_found)
                    {
                        CurrentTestPin = *test_pin_iter;
                        StepValue = *step_value_iter;
                        StepCount = *step_count_iter;
                        CurrentValue = DIGITAL.GetInvalidFloatValue();
                        cout << "MB_NoTransitionFound: Pin: " << CurrentTestPin.GetName() <<"    NewValue: " << *measured_results <<"  StepValue: " << StepValue
                          << "   StepCount: " << StepCount << endl;
                        *measured_results = CurrentValue; //force to NAN
                    }
                }
            }
            //DIGITAL.RestoreSearchParam();
        } //end of outer site loop 
        RunTime.SetActiveSites(SavedSites);
        DIGITAL.RestoreSearchParam();

    }
    UnsignedM1D EdgeSearch::DoExecuteSearchStep(PinML SpecPins, StringS PatternName, FloatM1D new_value, 
        IntS TargetFailCount, UnsignedS1D &FailCount, BoolM1D &PatternResult, SITE current_site)
    {
        UnsignedM1D PatternPinsResult(SpecPins.GetNumPins());
        PatternPinsResult = DIGITAL.ExecuteSearchStep(PatternName,new_value);
        FailCount = PatternPinsResult[current_site];
        RWBoolS1DIter pattern_result = PatternResult[current_site].Begin();
        RWUnsignedS1DIter pattern_pins_result = PatternPinsResult[current_site].Begin();
        if (TargetFailCount == 0) 
        {
            for (IntS i=0; !pattern_result.End(); ++i,++pattern_result,++pattern_pins_result)
                *pattern_result = *pattern_pins_result == 0 ? true : false;
        }
        else
        {
            for (IntS i=0; !pattern_result.End(); ++i,++pattern_result,++pattern_pins_result)
                *pattern_result = *pattern_pins_result <= TargetFailCount ? true : false;
        }
        return (PatternPinsResult);
    }
    BoolM EdgeSearch::TestPatternReturnAsBool(StringS PatternName, BoolS EnableDlog=true, EnumM<TM_RESULT> SimulatedResult=TM_PASS)
    {
        TMResultM TestResult = DIGITAL.TestPattern(PatternName,EnableDlog,SimulatedResult);
        BoolM BoolResult=false;
        SiteIter site_iter = ActiveSites.Begin();
        for (site_iter.Begin(); !site_iter.End(); ++site_iter)
        {
        SITE current_site = site_iter.GetValue();
            if (TestResult[current_site] == TM_PASS) BoolResult[current_site] = true;
        }
    return BoolResult;    
    }
}
