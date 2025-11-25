#include "wrappers.h"
#include "mySearchRoutines.h"

using namespace std;
namespace LTXCapps
{
// string related functions
    static map<StringS,FloatS> UnitScaleMap;
    StringS FloatToString(FloatS A_num, StringS Units="")
    {
        static BoolS PopulateUnitScaleMap = true;
        if (PopulateUnitScaleMap)
        {
            UnitScaleMap["f"] = 1e-15;
            UnitScaleMap["p"] = 1e-12;
            UnitScaleMap["n"] = 1e-9;
            UnitScaleMap["u"] = 1e-6;
            UnitScaleMap["m"] = 1e-3;
            UnitScaleMap["G"] = 1e9;
            UnitScaleMap["M"] = 1e6;
            UnitScaleMap["K"] = 1e3;
            UnitScaleMap[""] = 1;
            PopulateUnitScaleMap = false;
        }
        if (Units == UTL_VOID || Units.Length() == 0 ) Units = "";
        FloatS UnitLessNum = A_num/UnitScaleMap[Units.Substring(0,1)];
        StringS A_string = CONV.FloatToString(UnitLessNum)+Units;
        return A_string;
    }
    IntS mFloatToString(ArrayOfFloatS A_num, ArrayOfStringS Units, ArrayOfStringS &OutString)
    {
        IntS i, NumRows = Units.GetSize();
        RArrayOfFloatSIter a_num = A_num.Begin();
        RArrayOfStringSIter units = Units.Begin();
        RWArrayOfStringSIter out_string = OutString.Begin();
        for(i=0;i<NumRows;++i,++a_num,++units,++out_string)
        {
            StringS temp_string = FloatToString(*a_num,*units);
        *out_string = temp_string;
        }
    return(NumRows);
    }
    void PrintHistogram(IntS NumBins, FloatS BinValue, FloatS MinBinValue, FloatS MaxBinValue, 
        IntS PercentIncr, IntS BinIncr, FloatM1D HistogramArray, StringS Title, BoolS IsScalar=false)
    {
        IntS i,j,k,ChkForZero,CheckValue,PlotOffSet;
        SiteIter site_iter = ActiveSites.Begin();
        for (site_iter.Begin(); !site_iter.End(); ++site_iter )
        {
            SITE current_site = site_iter.GetValue();
            if (IsScalar) cout << Title << endl;
            else cout << Title << " for Site: " << current_site << endl;
            FloatM1D m_site_array = HistogramArray;
            FloatS1D site_array = m_site_array[current_site];
            IntS NumElements = site_array.GetSize();
            FloatS MaxValue = MATH.Max(site_array);
            FloatS MaxPercentage = PercentIncr*(MATH.Truncate(MaxValue/PercentIncr)+1);
            for (j=int(MaxPercentage); j>-PercentIncr; j-=PercentIncr)
            {
                cout << setw(6) << j << " : ";  // this gives us an offset for the actual plot.
                PlotOffSet = 6+3;
                for (i=0; i<NumElements; ++i)
                {
                    CheckValue = int(site_array[i]);
                    if ( CheckValue >= j)
                    {
                        if (CheckValue > 0)
                            cout << "*";
                        else
                            cout << "+";
                    }
                    else
                        cout << " ";
                }
                cout << endl;
            }
            cout << setw(PlotOffSet) << " ";
            for (k=0; k<=NumBins; k+=BinIncr)
                cout << setw(BinIncr) << "|"; 
            cout << endl;
            cout << setw(PlotOffSet) << " ";
            for (k=0; k<=NumBins; ++k)
            {
                ChkForZero = k%BinIncr;
                if ( ChkForZero == 0) 
                    cout << left << setw(BinIncr) << MinBinValue + k*BinValue;
            }
            cout << endl;
            if (IsScalar) break;
        }
    }
    void mPrintHistogram(IntS NumBins, FloatS BinValue, FloatS MinBinValue, FloatS MaxBinValue, 
        IntS PercentIncr, IntS BinIncr, ArrayOfBoolS RowEnable, ArrayOfFloatM1D HistogramArray, 
        ArrayOfStringS Title, ArrayOfBoolS IsScalar)
    {
        IntS NumRows = Title.GetSize();
        IntS i;
        RArrayOfStringSIter title = Title.Begin();
        RArrayOfFloatM1DIter histogram_array = HistogramArray.Begin();
        RArrayOfBoolSIter row_enable = RowEnable.Begin();
        RArrayOfBoolSIter is_scalar = IsScalar.Begin();
        for (i=0; i<NumRows; ++i, ++row_enable, ++histogram_array, ++title, ++is_scalar)
        {
            if (*row_enable && *row_enable != UTL_VOID)
                PrintHistogram(NumBins,BinValue,MinBinValue,MaxBinValue,PercentIncr,BinIncr,
                    *histogram_array,*title, *is_scalar);
        }
    }
    BoolS MyPrint(StringS A_String, BasicVar Variable, StringS Delimeter, BoolS DoEndLine, BoolS PrintBySite = false)
    {
        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
        if (Delimeter == UTL_VOID) Delimeter = "";
        if (Variable.GetType() == SV_TYPE_NONE || Variable == UTL_VOID) cout << A_String << Delimeter;
        else 
        {
            cout << A_String;
            StringM VarString = Variable.GetType() == SV_FLOAT ?CONV.FloatToString(Variable.GetFloatM()) :CONV.IntToString(Variable.GetIntM()) ;
            SITE current_site = site_iter.GetValue();
            if (!PrintBySite) cout << VarString[current_site] << Delimeter;
            else
            {
                for (site_iter.Begin(); !site_iter.End(); ++site_iter) 
                {
                    SITE current_site = site_iter.GetValue();
                    cout << VarString[current_site] << Delimeter;
                }
            }
        }
        if (DoEndLine) cout << endl;
        return DoEndLine;
    }
    IntS mMyPrint(ArrayOfStringS A_String, ArrayOfFloatM Variable, ArrayOfStringS Delimeter, 
        ArrayOfBoolS DoEndLine, ArrayOfBoolS PrintBySite)
    {
        IntS i, NumRows = A_String.GetSize();
        RArrayOfStringSIter a_string = A_String.Begin();
        RArrayOfFloatMIter variable = Variable.Begin();
        RArrayOfStringSIter delimeter = Delimeter.Begin();
        RArrayOfBoolSIter do_end_line = DoEndLine.Begin();
        RArrayOfBoolSIter print_by_site = PrintBySite.Begin();
        for (i=0;i<NumRows;++i,++a_string,++variable,++delimeter,++do_end_line,++print_by_site)
        {
            MyPrint(*a_string,BasicVar(*variable),*delimeter, *do_end_line, *print_by_site);
        }
    return(NumRows);
    }
    IntS FindString(StringS MainString, StringS SubString)
    {
        IntS Position = MainString.Find(SubString);
        return Position;
    }
    StringSL StringArray(StringS Delimiter, StringS DelimitedString)
    {
        IntS i=0, index=0, LengthOfString = DelimitedString.Length();
        BoolS FoundOne=false;
        StringSL ArrayString;
        while (i<LengthOfString && index > -1)
        {
            index = DelimitedString.Find(Delimiter,i);
            if (index == -1)
            {
                if (FoundOne) ArrayString += DelimitedString.Substring(i,LengthOfString-i);
                else ArrayString += "No Delimiter Found";
                i = LengthOfString;
            }
            else
            {
                ArrayString += DelimitedString.Substring(i,index-i);
                i = index+1;
                FoundOne = true;
            }
        }
        return (ArrayString);
    }
// test related functions
    TMResultM fAccumulateResults(TMResultM &test_result, TMResultM new_result)
    {
            // accumulates non-passing site results from new_result into passing sites in test_result
            SiteIter site_iter = ActiveSites.Begin();
        
            for(site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (test_result[site_iter.GetValue()] == TM_PASS || test_result[site_iter.GetValue()] == TM_NOTEST) {
                    switch (new_result[site_iter.GetValue()]) {
                        case TM_PASS:
                        case TM_FAIL:
                        case TM_PARAM_FAIL:
                        case TM_NOTEST:
                        case TM_REPAIRABLE: 
                        case TM_TIMEOUT: { test_result[site_iter.GetValue()] = new_result[site_iter.GetValue()]; break; }
                        default: { break; }
                    }
                }
            }
        return test_result;
    }
    TMResultM TestValue(PinML Pins, FloatM1D ValueTested, FloatM LowLimit, 
                FloatM HighLimit, StringS Units, StringS Comment, StringS FailBin,
                IntS MinorID, BoolS DLOGEnable)
    {
        TMResultM test_result=TM_NOTEST;
        
                if (Pins.GetNumPins() > 0 && DLOGEnable)
                {
                    if (FailBin.Length() == 0) 
                        FailBin = UTL_VOID;
                    test_result = DLOG.Value(Pins, ValueTested, FloatM1D(Pins.GetNumPins(),LowLimit), 
                             FloatM1D(Pins.GetNumPins(),HighLimit),
                             Units, Comment, FailBin, UTL_VOID,
                             MinorID, UTL_VOID, DLOGEnable); 
                }
        return test_result;
    }
    TMResultM mTestValue(ArrayOfEnumM<TM_RESULT> &TestResults, ArrayOfPinML Pins,
                 ArrayOfFloatM1D ValueTested, ArrayOfFloatM LowLimit,
                 ArrayOfFloatM HighLimit, ArrayOfStringS Units, ArrayOfStringS Comment,
                 ArrayOfStringS FailBin, ArrayOfIntS MinorID, ArrayOfBoolS DLOGEnable)
    {
        TMResultM row_result=TM_NOTEST;
        TMResultM CumulativeResult=TM_NOTEST;
        IntS i, num_rows = ValueTested.GetSize();
        TestResults.Resize(num_rows);
        TestResults = TM_NOTEST;
        PinML row_pins;
        FloatM1D row_value;
        
        RWArrayOfStringSIter fb = FailBin.Begin();
        RArrayOfStringSIter u=Units.Begin(), c=Comment.Begin();
        RArrayOfFloatM1DIter val=ValueTested.Begin();
        RArrayOfFloatMIter ll=LowLimit.Begin(), hl=HighLimit.Begin();
        RArrayOfIntSIter m_id=MinorID.Begin();
        RArrayOfBoolSIter dlog=DLOGEnable.Begin();
        RArrayOfPinMLIter p=Pins.Begin();
        RWArrayOfEnumMIter<TM_RESULT> test_results = TestResults.Begin();
        for(i=0;i<num_rows;++i,++fb,++val,++u,++c,++ll,++hl,++m_id,++dlog,++p,++test_results)
        {
             row_value = *val;
             row_pins = *p;
             if (row_value.GetSize() == row_pins.GetNumPins())
             {
                 row_result=TestValue(*p,*val,*ll,*hl,*u,*c,*fb,*m_id,*dlog);
                 *test_results = row_result;
                 CumulativeResult = fAccumulateResults(CumulativeResult, row_result);
             }
        }
        
    return CumulativeResult;
    }
    FloatM1D FasterEdgeSearch(DigitalSearchStatusM &SearchStatus, DigitalSearchAlgorithmS SearchAlgorithm, 
        StringS PatternName, PinML DrivePins, PinML TestPins, Axis SearchAxis, FloatM MinValue, FloatM MaxValue, IntS NumSteps = 1)
    {
        //setup axis parameters
        SearchAxis.SetStartValue(MinValue);
        SearchAxis.SetStopValue(MaxValue);
        SearchAxis.SetNumberOfSteps(NumSteps);
        //create pin filter for axis and search routine
        SearchAxis.SavePinFilter();
        PinMLIter test_pins = TestPins.Begin(); 
        PinMLIter drive_pins; 
        if (DrivePins.ValidGroup()) 
            drive_pins = DrivePins.Begin();
        else
            drive_pins = TestPins.Begin();
        PinML SpecPins;
        for (test_pins.Begin(); !test_pins.End(); ++test_pins) SpecPins += *test_pins;
        for (drive_pins.Begin(); !drive_pins.End(); ++drive_pins) SpecPins += *drive_pins;
        SearchAxis.ChangePinFilter(SpecPins);
        // execute search and pull test_pins measurements out
        IntS num_test_pins = TestPins.GetNumPins(), num_spec_pins = SpecPins.GetNumPins(), i;
        if (num_spec_pins > 0 )
            SearchStatus = DIGITAL.ExecuteSearch (SpecPins, SearchAxis, PatternName, SearchAlgorithm); 
        SearchAxis.RestorePinFilter();
        FloatM1D SpecPinMeasurements(num_spec_pins), TestPinMeasurements(num_test_pins), SimulatedPinResults(num_spec_pins);
        if (num_spec_pins == 0)
            return(TestPinMeasurements);
        DIGITAL.ReadSearchResult(SpecPinMeasurements,SimulatedPinResults);
        SiteIter site_iter = ActiveSites.Begin();
        for (site_iter.Begin();!site_iter.End();++site_iter)
        {
            SITE current_site = site_iter.GetValue();
            RWFloatS1DIter spec_pin_measurements = SpecPinMeasurements[current_site].Begin();
            RWFloatS1DIter test_pin_measurements = TestPinMeasurements[current_site].Begin();
            for(i=0;i<num_test_pins;++i, ++spec_pin_measurements, ++test_pin_measurements)
                *test_pin_measurements = *spec_pin_measurements;
        }
        return(TestPinMeasurements);
    }
    void mFasterEdgeSearch(ArrayOfBoolS RowEnable, ArrayOfEnumS<DIGITAL_SEARCH_ALGORITHM> SearchAlgorithm, 
        ArrayOfStringS PatternName, ArrayOfPinML DrivePins, 
        ArrayOfPinML TestPins, ArrayOfStringS SearchAxisName, ArrayOfFloatM MinValue, ArrayOfFloatM MaxValue, 
        ArrayOfIntS NumSteps, ArrayOfFloatM1D &TestPinMeasurements, ArrayOfEnumM<DIGITAL_SEARCH_STATUS> &SearchStatus)
    {
        IntS i, num_rows = NumSteps.GetSize();
        SearchStatus.Resize(num_rows);
        RArrayOfBoolSIter row_enable = RowEnable.Begin();
        RWArrayOfStringSIter search_axis_name= SearchAxisName.Begin();
        RArrayOfStringSIter pattern_name = PatternName.Begin();
        RArrayOfPinMLIter drive_pins = DrivePins.Begin();
        RArrayOfPinMLIter test_pins = TestPins.Begin();
        RArrayOfFloatMIter min_value = MinValue.Begin();
        RArrayOfFloatMIter max_value = MaxValue.Begin();
        RArrayOfIntSIter num_steps = NumSteps.Begin();
        RWArrayOfFloatM1DIter test_pin_measurements = TestPinMeasurements.Begin();
        RArrayOfEnumSIter<DIGITAL_SEARCH_ALGORITHM> search_algorithm = SearchAlgorithm.Begin();
        RWArrayOfEnumMIter<DIGITAL_SEARCH_STATUS> search_status = SearchStatus.Begin();
        for(i=0;i<num_rows;++i,++row_enable,++search_axis_name,++search_algorithm,++pattern_name,++drive_pins,++test_pins,
            ++min_value, ++max_value, ++num_steps, ++search_status, ++test_pin_measurements)
        {
            if (*row_enable)
                *test_pin_measurements = FasterEdgeSearch(*search_status, *search_algorithm, *pattern_name, *drive_pins, 
                    *test_pins, Axis(*search_axis_name), *min_value, *max_value, *num_steps);
        }
    }
    FloatM1D myBinaryEdgeSearch(IntS RunTimeLevel, StringS PatternName, PinML DrivePins, PinML TestPins, FloatM TargetValue, Parameter SpecParameter, FloatS MinValue, FloatS MaxValue, IntM1D &NumSearchSteps, UnsignedM1D &FinalFailCount, FloatS FailCountTolerance=0.8, FloatS MaxRes=1.0ps, IntS NumSteps=1, IntS TargetFailCount=0)
    {
        IntS RunTimeOn = 0, RunTimeLevel1=1, RunTimeLevel2=2;
        UnsignedS1D FailCount;
        if (RunTimeLevel>=0 && RunTimeLevel<=2) RunTimeOn = RunTimeLevel;
        PinMLIter test_pins = TestPins.Begin(); 
        PinMLIter drive_pins; 
        if (DrivePins.ValidGroup()) 
            drive_pins = DrivePins.Begin();
        else
            drive_pins = TestPins.Begin();
        PinML PinPairs, SpecPins;
        for (test_pins.Begin(); !test_pins.End(); ++test_pins) SpecPins += *test_pins;
        for (drive_pins.Begin(); !drive_pins.End(); ++drive_pins) SpecPins += *drive_pins;
        PinM CurrentTestPin;
        IntS num_test_pins = TestPins.GetNumPins(), num_spec_pins = SpecPins.GetNumPins(), StepCount, i, j;
        NumSearchSteps.Resize(num_test_pins);
        FinalFailCount.Resize(num_test_pins);
        FloatS Span, StepValue, LastValue, CurrentValue, Direction=1;
        FloatM1D new_value(num_spec_pins), MeasuredResults(num_test_pins);
        BoolM FirstPatternResult, PatternResult, TransistionFound;
        BoolS PreviousPatternResult;
        UnsignedM1D PatternPinsResult(num_spec_pins);
        FirstPatternResult = TestPatternReturnAsBool(PatternName,false,TM_PASS);
        //DIGITAL.SetupSearch(SpecPins, SpecParameter, MinValue, MaxValue,PatternName);
        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
        for(site_iter.Begin(); !site_iter.End(); ++site_iter) 
        {
            SITE current_site = site_iter.GetValue();
            RWIntS1DIter num_search_steps = NumSearchSteps[current_site].Begin();
            RWUnsignedS1DIter fail_count = FinalFailCount[current_site].Begin();
            RWFloatS1DIter measured_results = MeasuredResults[current_site].Begin();
            RunTime.SetActiveSites(current_site);
            test_pins.Begin();
            drive_pins.Begin();
            for (i=0;i<num_test_pins;++i,++test_pins,++drive_pins, ++num_search_steps, ++measured_results, ++fail_count)
            {
                CurrentTestPin = *test_pins;
                PinPairs = *test_pins+*drive_pins;
                //PatternResult = TestPatternReturnAsBool(PatternName,false,TM_PASS);
                PreviousPatternResult = FirstPatternResult[current_site];
                DIGITAL.SetupSearch(PinPairs, SpecParameter, MinValue, MaxValue,PatternName);
                CurrentValue = MinValue; 
                new_value = FloatM(CurrentValue);
                LastValue = CurrentValue;
                StepValue = MATH.Abs((MaxValue-MinValue)/16*7);
                Span = StepValue; //(MaxValue-MinValue)/2; 
                StepCount = 0;
                Direction = 1;
                TransistionFound[current_site] = false;
                while(!TransistionFound[current_site] && StepCount < NumSteps)
                {
                    PatternPinsResult = DIGITAL.ExecuteSearchStep(PatternName,new_value);
                    FailCount = PatternPinsResult[current_site];
                    //PatternResult = PatternPinsResult[current_site][0] == 0 ? true : false;
                    PatternResult = PatternPinsResult[current_site][0] <= TargetFailCount ? true : false;
                    if (StepCount == 0) PreviousPatternResult = PatternResult[current_site];
                    if (FailCount[0] == TargetFailCount || MATH.Abs(StepValue) < MaxRes || 
                       (FailCount[0]>=FailCountTolerance*TargetFailCount && FailCount[0]<=(1+1-FailCountTolerance)*TargetFailCount))
                    {
                        TransistionFound[current_site] = true;
                        if (RunTimeOn >= RunTimeLevel1 )
                            cout << "Pin: " << CurrentTestPin.GetName() <<"    NewValue: " << CurrentValue <<"  StepValue: " << StepValue
                              << "   StepCount: " << StepCount-1 << "   DeltaFromTarget: " << CurrentValue-TargetValue[current_site] << "    FinalFailCount: " << FailCount[0] << endl;
                    }
                    else
                    {
                        if (RunTimeOn == RunTimeLevel2 )
                            cout << "NewValue: "<<new_value[current_site][0]<<"  StepValue: " << StepValue*Direction<< "   StepCount: "<<StepCount
                              <<"    Span: " << Span << "    PatternResult: " << PatternResult 
                              << "    FailCount: " << FailCount[0] << endl;
                        if (PatternResult[current_site]^PreviousPatternResult)
                        {
                            Direction *= -1;
                        }
                        if (PreviousPatternResult != PatternResult[current_site]) 
                        {
                            StepValue = StepValue/16*7;
                            Span = StepValue*19/16;
                        }
                        else 
                        {
                            if (StepCount>0)
                            {
                                if ((CurrentValue+Span)<=MaxValue && (CurrentValue-Span)>=MinValue ) 
                                    StepValue = Span;
                                else break;
                            }
                        }
                        LastValue = CurrentValue;
                        CurrentValue += StepValue*Direction;
                        CurrentValue = (CurrentValue <= MaxValue && CurrentValue >= MinValue) ? CurrentValue : MATH.Abs((MaxValue-MinValue)/2);
                        new_value = FloatM(CurrentValue);
                        PreviousPatternResult = PatternResult[current_site];
                        ++StepCount;
                    }
                }
                if (!TransistionFound[current_site])
                {
                    CurrentValue = DIGITAL.GetInvalidFloatValue();
                    cout << "NoTransitionFound: Pin: " << CurrentTestPin.GetName() <<"    NewValue: " << CurrentValue <<"  StepValue: " << StepValue
                      << "   StepCount: " << StepCount << "   DeltaFromTarget: " << CurrentValue-TargetValue[current_site] << endl;
                }
                *num_search_steps = StepCount;
                *fail_count = FailCount[0];
                *measured_results = CurrentValue;
                DIGITAL.RestoreSearchParam();
            }
        }
        RunTime.SetActiveSites(SavedSites);
        DIGITAL.RestoreSearchParam();
    return(MeasuredResults);
    }
    void mBinaryEdgeSearch(IntS RunTimeLevel, ArrayOfBoolS RowEnable, ArrayOfStringS SpecParameterName, 
        ArrayOfStringS PatternName, ArrayOfPinML DrivePins, ArrayOfPinML TestPins, ArrayOfFloatM TargetValue,
        ArrayOfFloatS MinValue, ArrayOfFloatS MaxValue, ArrayOfIntS NumSteps, ArrayOfIntS TargetFailCount, ArrayOfFloatM1D &MeasuredResults,
        ArrayOfIntM1D &NumSearchSteps, ArrayOfUnsignedM1D &FinalFailCount, FloatS FailCountTolerance=0.8, FloatS MaxRes=1.0ps)
    {
        IntS i, num_rows = NumSteps.GetSize();
        RArrayOfBoolSIter row_enable = RowEnable.Begin();
        RWArrayOfStringSIter spec_parameter_name = SpecParameterName.Begin();
        RArrayOfStringSIter pattern_name = PatternName.Begin();
        RArrayOfPinMLIter drive_pins = DrivePins.Begin();
        RArrayOfPinMLIter test_pins = TestPins.Begin();
        RArrayOfFloatMIter target_value = TargetValue.Begin();
        RArrayOfFloatSIter min_value = MinValue.Begin();
        RArrayOfFloatSIter max_value = MaxValue.Begin();
        RArrayOfIntSIter num_steps = NumSteps.Begin();
        RArrayOfIntSIter target_fail_count = TargetFailCount.Begin();
        RWArrayOfFloatM1DIter measured_results = MeasuredResults.Begin();
        RWArrayOfIntM1DIter num_search_steps = NumSearchSteps.Begin();
        RWArrayOfUnsignedM1DIter final_fail_count = FinalFailCount.Begin();
        for(i=0;i<num_rows;++i,++row_enable,++spec_parameter_name,++pattern_name,++drive_pins,++test_pins,++target_value,
            ++min_value, ++max_value, ++num_steps, ++measured_results, ++num_search_steps, ++target_fail_count, ++final_fail_count)
        {
            if (*row_enable) 
            {
                if (true) //faster method, takes all pins for the step search
                {
                    EdgeSearch ES(DIGITAL_SEARCH_BINARY,RunTimeLevel, *pattern_name, *drive_pins, *test_pins, *target_value, 
                        Parameter(*spec_parameter_name), *min_value, *max_value, FailCountTolerance, MaxRes, *num_steps, *target_fail_count);
                    *measured_results = ES.MeasuredResults;
                    *num_search_steps = ES.NumSearchSteps;
                    *final_fail_count = ES.FinalFailCount;
                }
                else //slower method, takes the pins 1 pair at a time, where a pair is a test pin and possible corresponding drive pin
                {
                    *measured_results = myBinaryEdgeSearch(RunTimeLevel, *pattern_name,*drive_pins,*test_pins,*target_value,
                      Parameter(*spec_parameter_name), *min_value, *max_value, *num_search_steps, *final_fail_count, 
                      FailCountTolerance, MaxRes, *num_steps, *target_fail_count);
                }
            }
        }
    }
    FloatM1D myMarginSearch(IntS RunTimeLevel, BoolS PrintOut, StringS PatternName, PinML TestPins, PinML DrivePins, Parameter SpecParameter, FloatM TargetValue, FloatS StartValue, FloatS StopValue, IntS NumSteps, EnumM1D<TM_RESULT> &StepResultsArray, FloatM &GrossResults, FloatM1D &PerPinMeasurements)
    {
        EnumM<TM_RESULT> PatternTestResult;
        IntS RunTimeOn = 0, RunTimeLevel1=1, RunTimeLevel2=2;
        if (RunTimeLevel>=0 && RunTimeLevel<=2) RunTimeOn = RunTimeLevel;
        PinMLIter test_pins = TestPins.Begin();
        PinMLIter drive_pins;
            drive_pins = DrivePins.GetNumPins()>0 ? DrivePins.Begin() : TestPins.Begin();
        PinML PinPairs, SpecPins;
        SpecPins = DrivePins.GetNumPins()>0 ? TestPins+DrivePins : TestPins;
        PinM CurrentTestPin;
        IntS num_test_pins = TestPins.GetNumPins(), num_spec_pins = SpecPins.GetNumPins(), StepCount=0, BinIncr=8, ii, i, j;
        PerPinMeasurements.Resize(num_test_pins);
        FloatM1D new_value(num_spec_pins), MeasuredResults(NumSteps);
        UnsignedM1D PatternPinsResult(num_spec_pins);
        BoolM FirstPatternResult, PatternResult, PreviousPatternResult;
        BoolS TransistionFound=false;
        FloatS StepSize = (StopValue-StartValue)/NumSteps, CurrentValue, LastValue;
        StepResultsArray.Resize(NumSteps + 1);
        DIGITAL.SetupSearch(SpecPins, SpecParameter, StartValue, StopValue, PatternName);
        new_value = FloatM(StartValue);
        for (ii = 0; ii <= NumSteps; ++ii) 
        {
            PatternPinsResult = DIGITAL.ExecuteSearchStep(PatternName,new_value);
            PatternTestResult = MATH.Max(PatternPinsResult.Slice(0,num_test_pins-1))==0?TM_PASS:TM_FAIL;
            StepResultsArray.SetValue(ii,PatternTestResult);
            new_value = FloatM(StepSize*ii+StartValue);
            if (RunTimeOn == RunTimeLevel2)
                cout << "Step: " << ii << "    PatternResult: " << PatternTestResult << endl;
        }
        DIGITAL.RestoreSearchParam();
        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
        if (NumSteps>64) BinIncr = NumSteps/8;
        for(site_iter.Begin(); !site_iter.End(); ++site_iter) 
        {
            SITE current_site = site_iter.GetValue();
            RunTime.SetActiveSites(current_site);
            RWEnumS1DIter<TM_RESULT> step_results_array = StepResultsArray[current_site].Begin();
            RWFloatS1DIter measured_results = MeasuredResults[current_site].Begin();
            FloatS PrevResult = *step_results_array == TM_PASS ? 1.0 : 0.0;
            StringS Ascale,Aplot,Athreshold;
            if (PrintOut) //print time scale
            {
                for(i=0;i<=NumSteps; ++i)
                {
                    CurrentValue = StartValue+i*StepSize;
                    if (i%BinIncr == 0) cout << left << setw(BinIncr) << CurrentValue;
                }
                cout << endl;
            }
            for (i = 0; i <= NumSteps; ++i, ++step_results_array, ++measured_results)
            {
                *measured_results = *step_results_array == TM_PASS ? 1.0 : 0.0;
                if (PrintOut)
                {
                    Ascale += i==0 || i%BinIncr == 0 ? "|" : " ";
                    Aplot += *measured_results==1.0?"*":"_";
                }
                if (*measured_results != PrevResult) 
                {
                    GrossResults[current_site] = StartValue + i*StepSize;
                    if(PrintOut)
                        Athreshold = "Threshold: "+CONV.FloatToString(GrossResults[current_site])+ "    i: "+ CONV.IntToString(IntS(i)) 
                            + "    StepSize: " + CONV.FloatToString(StepSize) + "    StartValue: " + CONV.FloatToString(StartValue);
                }
                PrevResult = *measured_results;
            }
            if (PrintOut) cout<<Ascale<<endl<<Aplot<<endl<<Athreshold<<endl;
            // do per pin....
            test_pins.Begin();
            drive_pins.Begin();
            for (i=0;i<num_test_pins;++test_pins,++drive_pins,++i)
            {
                CurrentTestPin = *test_pins;
                PinPairs = *test_pins+*drive_pins;
                TransistionFound = false;
                DIGITAL.SetupSearch(PinPairs, SpecParameter, StartValue, StopValue, PatternName);
                CurrentValue = StartValue; 
                new_value = FloatM(CurrentValue);
                LastValue = CurrentValue;
                StepCount = 0;
                while(!TransistionFound && StepCount<NumSteps)
                {
                    CurrentValue = StartValue+StepCount*StepSize;
                    new_value = FloatM(CurrentValue);
                    PatternPinsResult = DIGITAL.ExecuteSearchStep(PatternName,new_value);
                    PatternResult = PatternPinsResult[current_site][0] == 0 ? true : false;
                    if (PatternResult[current_site] ^ FirstPatternResult[current_site])
                    {
                        TransistionFound = true;
                        if (RunTimeOn >= RunTimeLevel1 )
                            cout << "Pin: " << CurrentTestPin.GetName() <<"    FirstTransistion: " << CurrentValue << "   StepCount: " 
                              << StepCount-1 << "   DeltaFromTarget: " << CurrentValue-TargetValue[current_site] << endl;
                    }
                    else
                    {
                        if (RunTimeOn == RunTimeLevel2 )
                            cout << "CurrentValue: " << CurrentValue << "    StepSize: " << StepSize 
                              << "   StepCount: "<<StepCount << "    PatternResult: " << PatternResult << endl;
                        ++StepCount;
                    }
                }
                if (!TransistionFound)
                {
                    cout << "No Transistion Found for pin, " << *test_pins << endl;
                    CurrentValue = DIGITAL.GetInvalidFloatValue();
                }
                PerPinMeasurements[current_site][i] = CurrentValue;
                DIGITAL.RestoreSearchParam();
            }
        }
        RunTime.SetActiveSites(SavedSites);
        DIGITAL.RestoreSearchParam();
    return(MeasuredResults);
    }
// tester related functions
    StringS SitesActive()
    {
        StringS Astring;
        IntS TotalNumSites = ActiveSites.GetNumSites(), i=0;
        for(SiteIter site_iter=ActiveSites.Begin();!site_iter.End();++site_iter,++i)
            Astring += CONV.IntToString(IntS(site_iter.GetValue()))+(i==(TotalNumSites-1)?"":", ");
        return (Astring);
    }
    void PrintActiveSites()
    {
        SiteIter site_iter = ActiveSites.Begin();
        cout << "Active Sites: ";
        for (site_iter.Begin(); !site_iter.End();++site_iter) cout << site_iter.GetValue() << " : ";
        cout << endl;
    }
    void DeactivateSites(IntS StartSite, IntS StopSite)
    {
        Sites SitesToKeepActive = ActiveSites;
        SiteIter site_iter = SitesToKeepActive.Begin();
        IntS i=1;
        for (site_iter.Begin(); !site_iter.End(); ++i,++site_iter) 
        {
            IntS current_site = site_iter.GetValue();
            if (current_site >= StartSite && current_site <=StopSite) 
                SitesToKeepActive -= site_iter.GetValue();
        }
        RunTime.SetActiveSites(SitesToKeepActive);
    }
    BoolS InventoryUnitPresent(StringS InstrumentName, PinML Pins)
    {
        UnsignedSL Channels;
        Channels += GetPinResourceChannel(Pins);
        
        return SYS.InventoryUnitPresent(InstrumentName,Channels);
    }
    BoolS ConnectedToTester()
    {
        return RunTime.ConnectedToTester();
    }
    IntS NumPins(PinML Pins)
    {
        return(Pins.GetNumPins());
    }
    PinML SlicePinList(PinML Pins, IntS StartIndex, IntS StopIndex)
    {
        PinML SlicedPinList, DiscardedPins;
        PinMLIter pins = Pins.Begin();
        IntS i, num_pins = StopIndex+1-StartIndex;
        for (i=0;i<StartIndex;++pins,++i) { DiscardedPins += *pins; } 
        for (i=0; i<num_pins;++pins,++i)
        {
            SlicedPinList += *pins;
        }
        return(SlicedPinList);
    }
    IntS GetPinResourceChannel(PinML Pins)
    {
        StringS ResourceName = GetWholePinName(Pins);
        StringS StringNum;
        IntS channel_number=0, break_here=-1, decimal_place=1;
        IntS NumChars = ResourceName.Length();
        // ascii characters 0-9 are 48-57, work backwards off ResourceName to pull out substring
        // of channel number, then convert from ascii to integer
        for( IntS i = NumChars-1; i>-1; --i)
        {
            if (int(ResourceName[i])<48 || int(ResourceName[i])>57)
            {
                break_here = i;
                break;
            }
            else channel_number += (int(ResourceName[i])-48)*decimal_place;
            decimal_place *=10;
        }
        if (break_here>-1) StringNum = ResourceName.Substring(break_here+1,NumChars-break_here-1);
        else StringNum = ResourceName; //probably a digital channel
        return channel_number;
    }
    StringS GetWholePinName(PinML Pins)
    {
    // Return the whole resource name, as listed in the adapterboard object
        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
        SITE current_site = site_iter.GetValue();// GetValue returns the current SITE;
        StringS ResourceName = Pins[0].GetChannelName(current_site);
        // cout << "ResourceName: " << ResourceName << endl; 
        return ResourceName;
        
    }
    void mGetPinResourceName(ArrayOfPinML Pins, ArrayOfStringS &PinResourceName)
    {
        IntS i, num_rows = PinResourceName.GetSize();
        RArrayOfPinMLIter p = Pins.Begin();
        RWArrayOfStringSIter pin_resource_name = PinResourceName.Begin();
        for (i=0; i<num_rows; ++i, ++p, ++pin_resource_name)
        {
            *pin_resource_name = GetPinResourceName(*p);
        }
    }
    StringS GetPinResourceName(PinML Pins)
    {
        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
        SITE current_site = site_iter.GetValue();// GetValue returns the current SITE;
        StringS TesterChannelName = Pins[0].GetChannelName(current_site);
        StringS StringNum, ResourceName;
        IntS channel_number=0, break_here=-1, decimal_place=1;
        IntS NumChars = TesterChannelName.Length();
        // ascii characters 0-9 are 48-57, work backwards off TesterChannelName to pull out substring
        // of channel number, then convert from ascii to integer
        for( IntS i = NumChars-1; i>-1; --i)
        {
            if (int(TesterChannelName[i])<48 || int(TesterChannelName[i])>57)
            {
                break_here = i;
                break;
            }
            else channel_number += (int(TesterChannelName[i])-48)*decimal_place;
            decimal_place *=10;
        }
        if (break_here>-1) 
        {
            StringNum = TesterChannelName.Substring(break_here+1,NumChars-break_here-1);
            ResourceName = TesterChannelName.Substring(0,break_here+1);
        }
        else 
        {
            StringNum = TesterChannelName; //probably a digital channel
            ResourceName = SYS.GetTestHeadType();
        }
        // cout << "ResourceName: " << ResourceName << endl; 
        return ResourceName;
        
    }
    TMResultM TestPattern(StringS PatternName, BoolS EnableDlog=true, EnumM<TM_RESULT> SimulatedResult=TM_PASS)
    {
        return(DIGITAL.TestPattern(PatternName,EnableDlog,SimulatedResult));
    }
    BoolM TestPatternReturnAsBool(StringS PatternName, BoolS EnableDlog=true, EnumM<TM_RESULT> SimulatedResult=TM_PASS)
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
    void ExecutePattern(StringS PatternName)
    {
        DIGITAL.ExecutePattern(PatternName);
    }
    void StartPattern(StringS PatternName)
    {
        DIGITAL.StartPattern(PatternName);
    }
    void SetPatternFlag(EnumS<DIGITAL_FLAG> PatternFlag, BoolM FlagState)
    {
        DIGITAL.SetFlag(PatternFlag, FlagState);
    }
    void SetPowerSupply(PinML pins, FloatM value, FloatM range)
    {
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.SetMeasureIRange(pins, 1.0);
        VI.SetClampsI(pins, 1.0);
        VI.ForceV(pins, value, range);
        TIME.Wait(5e-3);
    }
    void SetDigitalLevels(PinML pins, FloatM vil, FloatM vih, FloatM vol, FloatM voh, FloatM vref)
    {
        DIGITAL.SetVihVil(pins, vih, vil);
        DIGITAL.SetVohVol(pins, voh, vol);
        DIGITAL.SetVref(pins, vref);
    }
    void SetDriversLow(PinML pins)
    {
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
    }
    void RestoreDrivers(PinML pins)
    {
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
    }
    void ConnectDigitalPins(PinML Pins)
    {
        DIGITAL.Connect(Pins,DIGITAL_DCL_TO_DUT);
    }
    void DisconPins(PinML pins)
    {
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    SYSPowerStateM1D ReadDUTPowerStatus(PinML Pins)
    {
        return SYS.ReadDUTPowerStatus(Pins);
    }
// RunTime related functions
    BoolS RegisterBreakPointName(StringS BreakPointName, BoolS BeenDeclared)
    {
        if (!BeenDeclared)
        {
            RunTime.RegisterBreakpoint(BreakPointName);
            return true;
        }
        return false;
    }
    void BreakOn(StringS BreakPointName, StringS UserComment)
    {
        RunTime.Breakpoint(BreakPointName,UserComment);
    }
    StringS WhereAmI()
    {
        StringS Astring;
        FloatS f_value = CONV.StringToFloat(RunTime.GetMajorIdString());
        IntS int_value = f_value;
        IO.Print(Astring, "%30s|%30s| %10d | %12d",
            RunTime.GetActiveTest().GetName(), 
            RunTime.GetActiveTestBlockName(), 
            RunTime.GetActiveTestBlockIndex(), 
            int_value);
        //cout << Astring << endl;
        return(Astring);
    }
// object related functions
    void SetSpecMeasureValue(Parameter SpecParameter, BasicVar SpecParameterValue)
    {
        SpecParameter.SetMeasureValue(SpecParameterValue);
    }
    void SetSpecValue(Parameter SpecParameter, EnumS<PARAM_MASK_TYPE> ParamMask, FloatM SpecParameterValue)
    {
        Spec SpecParent = SpecParameter.GetSpec();
        int SpecIndex = SpecParameter.GetSpecIndex();
        SpecCategoryInfo SpecCategory = SpecParent.GetActiveCategory();
        int SpecCategoryIndex = SpecCategory.Value;
        Mask ActiveMask = SpecParent.GetActiveMask();
        int ParamIndex = ActiveMask.FindParameter(SpecParameter);
        ParamMaskTypeS SpecParameterMaskType = ActiveMask.GetMask(ParamIndex);
        Expression SpecExpression = SpecParameter.GetExpression(SpecCategoryIndex,ParamMask);
        FloatM CurrentParameterValue = SpecExpression.GetFloatValue();
        cout << "Parameter: SpecIndex: "<<SpecIndex<<", CategoryIndex: "<<SpecCategoryIndex<<
        ", From GetMask() MaskType: "<<SpecParameterMaskType<<", Actual MaskType: "<<ParamMask<<
        ", Current Value: "<<CurrentParameterValue<<endl;
        SiteIter site_iter = ActiveSites.Begin();
        for(site_iter.Begin(); !site_iter.End(); ++site_iter) 
        {
            SITE current_site = site_iter.GetValue();
            SpecParameter.SetParameterValue(SpecCategoryIndex,ParamMask,CONV.FloatToString(SpecParameterValue[current_site]));
        }
    }
} // end of LTXCapps namespace

