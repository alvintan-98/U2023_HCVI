//################################################################################
//  Module      : CommonStatistics.cpp
//  Description : Customized method for utilizing statistical analysis functions
//                for parametric type measurements, such as the method outputsearch.cpp
//
//  Copyright (C) LTX-Credence Corporation 2007-2012.  All rights reserved.
// Created 4/2/2012:
//################################################################################
#include "CommonStatistics.h"

using namespace std;
using namespace LTXC;
namespace LTXCapps
{
/* ***************************************************************************** */
// Global variables, such as number of bins for histogram, the min and max expected 
// result values, etc...

static UnsignedS SPC_NUM_BINS = 256;
static FloatS SPC_BIN_VALUE = 12.5e-12;
static FloatS SPC_MAX_BIN_VALUE=((SPC_NUM_BINS / 2) * SPC_BIN_VALUE);
static FloatS SPC_MIN_BIN_VALUE=(SPC_MAX_BIN_VALUE * -1);
#define MAX_TESTER_PINS_ARRAYSIZE 2048
//  SPC Specs - Drive +/- 200pS; Compare +/- 200pS; Dut Bd +/- 15pS
static FloatM SPC_MAX_VALUE = SPC_MAX_BIN_VALUE; //4000e-12; //400e-12;
static FloatM SPC_MIN_VALUE = -SPC_MAX_VALUE; //-4000e-12; //-400e-12;
static vector<dbase_values> dbase_vector;
dbase_values CurrentDbase;
// Routines to change histogram parameters, such as the number of bins, bin size, etc.
void ChangeSpcHistogramParameters(UnsignedS NumBins=256, FloatS BinValue=12.5e-12, FloatS MaxBinValue=1.6e-9, FloatS MinBinValue=-1.6e-9)
{
    SPC_NUM_BINS = NumBins;
    SPC_BIN_VALUE = BinValue;
    SPC_MAX_BIN_VALUE = MaxBinValue;
    SPC_MAX_VALUE = SPC_MAX_BIN_VALUE;
    SPC_MIN_BIN_VALUE = MinBinValue;
    SPC_MIN_VALUE = SPC_MIN_BIN_VALUE;
}
void dbase_values::Init()
{
    GlobalCount = 0;
    GlobalSumOfValuesSquared = GlobalSumOfValues = GlobalMean = GlobalStandardDeviation = 0.0;
    HistogramArray.Resize(SPC_NUM_BINS);
    HistogramArray=0.0;
    GlobalHistogramArray.Resize(SPC_NUM_BINS);
    GlobalHistogramArray=0.0;
    GlobalMin = 8000.0e-12;
    GlobalMax = -8000.0e-12;
    CountAtLastCalc = -1;
}
void dbase_values::AddToCount(BoolM do_enable, IntM a_count)
{
    SiteIter site_iter = ActiveSites.Begin();
    
    for(site_iter.Begin(); !site_iter.End(); ++site_iter) {
        SITE current_site = site_iter.GetValue();
        if (do_enable[current_site])
        {
            GlobalCount[current_site] += a_count[current_site];
        }
    }
}
void dbase_values::CalcStats(FloatM1D results_array)
{
    FloatM1D ResultsArray = results_array;
    Count = ResultsArray.GetSize();
    CountAtLastCalc = Count;
    SumOfValues = MATH.Sum(ResultsArray);
    SumOfValuesSquared = MATH.SumOfSquares(ResultsArray);
    GlobalSumOfValues += SumOfValues;
    GlobalSumOfValuesSquared += SumOfValuesSquared;
    Mean = SumOfValues/ Count;
    FloatM1D Results = MATH.Xtrm(ResultsArray);
    Min = Results[2];
    Max = Results[0];
    if (Min < GlobalMin) GlobalMin = Min;
    if (Max > GlobalMax) GlobalMax = Max;
    StandardDeviation = CalcStandardDeviation(Count,SumOfValues,SumOfValuesSquared);
    Cpk = CalcCpk(USL,LSL,Mean,StandardDeviation);
    HistogramArray = 0.0; 
    VP.Histogram(SPC_MAX_VALUE,SPC_MIN_VALUE,ResultsArray,1,HistogramArray,SPC_NUM_BINS,ResultsArray.GetSize());
    VP.Histogram(SPC_MAX_VALUE,SPC_MIN_VALUE,ResultsArray,1,GlobalHistogramArray,SPC_NUM_BINS,ResultsArray.GetSize());
}
void dbase_values::CalcStats(SITE current_site, FloatS1D results_array)
{
    FloatS1D ResultsArray = results_array;
    Count[current_site] = ResultsArray.GetSize();
    CountAtLastCalc[current_site] = Count[current_site];
    SumOfValues[current_site] = MATH.Sum(ResultsArray);
    SumOfValuesSquared[current_site] = MATH.SumOfSquares(ResultsArray);
    GlobalSumOfValues[current_site] += SumOfValues[current_site];
    GlobalSumOfValuesSquared[current_site] += SumOfValuesSquared[current_site];
    Mean[current_site] = SumOfValues[current_site]/ Count[current_site];
    FloatS1D Results = MATH.Xtrm(ResultsArray);
    Min[current_site] = Results[2];
    Max[current_site] = Results[0];
    if (Min[current_site] < GlobalMin[current_site]) GlobalMin[current_site] = Min[current_site];
    if (Max[current_site] > GlobalMax[current_site]) GlobalMax[current_site] = Max[current_site];
    StandardDeviation[current_site] = CalcStandardDeviation(Count[current_site],SumOfValues[current_site],
        SumOfValuesSquared[current_site]);
    Cpk[current_site] = CalcCpk(USL[current_site],LSL[current_site],Mean[current_site],StandardDeviation[current_site]);
    HistogramArray[current_site] = 0.0; 
    VP.Histogram(SPC_MAX_VALUE[current_site],SPC_MIN_VALUE[current_site],ResultsArray,1,HistogramArray[current_site],
        SPC_NUM_BINS,Count[current_site]);
    //row_histogram_array[current_site] = local_histogram_array;
    VP.Histogram(SPC_MAX_VALUE[current_site],SPC_MIN_VALUE[current_site],ResultsArray,1,GlobalHistogramArray[current_site],
        SPC_NUM_BINS, Count[current_site]);
}
FloatM dbase_values::CalcCpk(FloatM USL, FloatM LSL, FloatM Mean, FloatM StdDev)
{
    FloatM1D CpArray(2);
    CpArray.SetValue(0, (Mean-LSL)/(StdDev*3.0)); // Cpl
    CpArray.SetValue(1, (USL-Mean)/(StdDev*3.0)); // Cph
    return MATH.Min(CpArray);
}
FloatS dbase_values::CalcCpk(FloatS USL, FloatS LSL, FloatS Mean, FloatS StdDev)
{
    FloatS1D CpArray;
    CpArray.Resize(2);
    CpArray[0] = (Mean-LSL)/(StdDev*3.0); // Cpl
    CpArray[1]=(USL-Mean)/(StdDev*3.0); // Cph
    return MATH.Min(CpArray);
}
FloatM dbase_values::CalcStandardDeviation (IntM count, FloatM sum_of_values, FloatM sum_of_values_squared)
{
    FloatM temp = ((count * sum_of_values_squared) - (sum_of_values * sum_of_values)) / 
        (count * (count - 1));
    if (temp < 0.0) temp *= -1.0;
    return(MATH.Sqrt (temp));
}
FloatS dbase_values::CalcStandardDeviation (IntS count, FloatS sum_of_values, FloatS sum_of_values_squared)
{
    FloatS temp = ((count * sum_of_values_squared) - (sum_of_values * sum_of_values)) / 
        (count * (count - 1));
    if (temp < 0.0) temp *= -1.0;
    return(MATH.Sqrt (temp));
}
void dbase_values::Update(dbase_values &other)
{
    GlobalCount += other.GlobalCount;
}

TMFAMILY_CLASS(LTXCapps::SpcAnalysis)
SpcAnalysis *SpcAnalysis::ParamPtr;
BoolS SpcAnalysis::AllocateDataBaseVectorContainer = true;
SpcAnalysis::~SpcAnalysis() 
{ 
    if (!dbase_vector.empty()) dbase_vector.erase(dbase_vector.begin(),dbase_vector.end()); 
    //cout << "Destructor" << endl;
}
SpcAnalysis::SpcAnalysis() 
{
    StringS text_field,GlobalRow,LocalRow;
    GlobalRow = "GlobalRow";
    LocalRow = "LocalRow";
    //cout << "Constructor" << endl;

    AddInputParameter(DataBaseIndex,"DataBaseIndex","0");
    SetParameterAttribute("DataBaseIndex","parameter-group",GlobalRow);
    text_field = "Fixed index of vector array that holds data base values for this instance";
    SetParameterAttribute("DataBaseIndex","tooltip",text_field);
    text_field = "This index is used to reference the data base values calculated for this ";
    text_field += "instance of the method.  The default is 0.  The max number of indexes is ";
    text_field += " capped at 64, which is defined in the header file as MaxDataBaseVectorIndex.";
    SetParameterAttribute("DataBaseIndex","description",text_field);
    AddInputParameter(ResetToZero,"ResetToZero","TRUE");
    SetParameterAttribute("ResetToZero","parameter-group",GlobalRow);
    AddOutputParameter(Mean,"Mean");
    SetParameterAttribute("Mean","parameter-group",GlobalRow);
    AddOutputParameter(Min,"Min");
    SetParameterAttribute("Min","parameter-group",GlobalRow);
    AddOutputParameter(Max,"Max");
    SetParameterAttribute("Max","parameter-group",GlobalRow);
    AddOutputParameter(StandardDeviation,"StandardDeviation");
    SetParameterAttribute("StandardDeviation","parameter-group",GlobalRow);
    AddOutputParameter(Spread,"Spread");
    SetParameterAttribute("Spread","parameter-group",GlobalRow);
    AddOutputParameter(Cpk,"Cpk");
    SetParameterAttribute("Cpk","parameter-group",GlobalRow);
    AddOutputParameter(TotalCount,"TotalCount");
    SetParameterAttribute("TotalCount","parameter-group",GlobalRow);
    AddOutputParameter(CountAtLastCalc,"CountAtLastCalc");
    SetParameterAttribute("CountAtLastCalc","parameter-group",GlobalRow);
    AddOutputParameter(HistogramArray,"HistogramArray");
    SetParameterAttribute("HistogramArray","parameter-group",GlobalRow);
    AddInputParameter(RowEnable,"RowEnable","TRUE");
    AddInputParameter(USL,"USL");
    SetParameterAttribute("USL","parameter-group",GlobalRow);
    text_field = "Upper Specification Limit, for calculating Cpk";
    SetParameterAttribute("USL","tooltip",text_field);
    AddInputParameter(LSL,"LSL");
    SetParameterAttribute("LSL","parameter-group",GlobalRow);
    text_field = "Lower Specification Limit, for calculating Cpk";
    SetParameterAttribute("LSL","tooltip",text_field);
    SetParameterAttribute("RowEnable","parameter-group",LocalRow);
    AddInputParameter(RowComment,"RowComment");
    SetParameterAttribute("RowComment","parameter-group",LocalRow);
    AddInputParameter(MeasuredResultsArray,"MeasuredResultsArray");
    SetParameterAttribute("MeasuredResultsArray","parameter-group",LocalRow);
    AddOutputParameter(RowMean,"RowMean");
    SetParameterAttribute("RowMean","parameter-group",LocalRow);
    AddOutputParameter(RowMin,"RowMin");
    SetParameterAttribute("RowMin","parameter-group",LocalRow);
    AddOutputParameter(RowMax,"RowMax");
    SetParameterAttribute("RowMax","parameter-group",LocalRow);
    AddOutputParameter(RowStandardDeviation,"RowStandardDeviation");
    SetParameterAttribute("RowStandardDeviation","parameter-group",LocalRow);
    AddOutputParameter(RowSpread,"RowSpread");
    SetParameterAttribute("RowSpread","parameter-group",LocalRow);
    AddOutputParameter(RowCpk,"RowCpk");
    SetParameterAttribute("RowCpk","parameter-group",LocalRow);
    AddOutputParameter(RowCount,"RowCount");
    SetParameterAttribute("RowCount","parameter-group",LocalRow);
    AddOutputParameter(RowHistogramArray,"RowHistogramArray");
    SetParameterAttribute("RowHistogramArray","parameter-group",LocalRow);
}
TM_RETURN SpcAnalysis::Execute()
{
    TMResultM local_result = TM_NOTEST;
    TMResultM test_result = TM_NOTEST;
    
    {//execute context
        SetParamPtr();
        local_result = SpcAnalysis::ExecuteRows();
    test_result = DLOG.AccumulateResults(test_result,local_result);
    }
    SetResult(test_result);
return TM_HAS_VALUE;
}
TMResultM SpcAnalysis::ExecuteRows()
{
    FloatM RowSumOfValuesSquared, RowSumOfValues;

    CurrentDbase = dbase_vector.at(ParamPtr->DataBaseIndex); // in the first instance of this method, in Initialize, the dbase_vector gets allocated.
    if (ParamPtr->ResetToZero)
    {
        CurrentDbase.Init();
	CurrentDbase.USL = ParamPtr->USL;
	CurrentDbase.LSL = ParamPtr->LSL;
        CurrentDbase.DbaseVectorIndex = ParamPtr->DataBaseIndex; // sanity check, verify we're working with the right index in the vector
    }

    RArrayOfFloatM1DIter measured_results_array = ParamPtr->MeasuredResultsArray.Begin();
    RWArrayOfIntMIter row_count = ParamPtr->RowCount.Begin();
    RWArrayOfFloatMIter row_mean = ParamPtr->RowMean.Begin();
    RWArrayOfFloatMIter row_min = ParamPtr->RowMin.Begin();
    RWArrayOfFloatMIter row_max = ParamPtr->RowMax.Begin();
    RWArrayOfFloatMIter row_standard_deviation = ParamPtr->RowStandardDeviation.Begin();
    RWArrayOfFloatMIter row_spread = ParamPtr->RowSpread.Begin();
    RWArrayOfFloatMIter row_cpk = ParamPtr->RowCpk.Begin();
    RWArrayOfFloatM1DIter row_histogram_array = ParamPtr->RowHistogramArray.Begin();
    RArrayOfBoolMIter row_enable = ParamPtr->RowEnable.Begin();
    RArrayOfStringSIter row_comment = ParamPtr->RowComment.Begin();
    // for loop to go thru each row within the block
    for(IntS row=0; row != ParamPtr->RowEnable.GetSize(); 
      ++row, ++measured_results_array, ++row_mean, ++row_min, ++row_max, ++row_comment,
      ++row_standard_deviation, ++row_spread, ++row_cpk, ++row_count, ++row_histogram_array, ++row_enable)
    {
        TallyStats(*measured_results_array, *row_count, *row_mean, *row_min, *row_max, 
            *row_standard_deviation, *row_spread, *row_cpk, *row_histogram_array, *row_enable);
        CurrentDbase.AddToCount(*row_enable,*row_count);
    }
    ParamPtr->TotalCount = CurrentDbase.GlobalCount;
    ParamPtr->StandardDeviation=CurrentDbase.CalcStandardDeviation(CurrentDbase.GlobalCount,
        CurrentDbase.GlobalSumOfValues,CurrentDbase.GlobalSumOfValuesSquared);
    ParamPtr->Mean = CurrentDbase.GlobalSumOfValues/CurrentDbase.GlobalCount;
    ParamPtr->Min = CurrentDbase.GlobalMin;
    ParamPtr->Max = CurrentDbase.GlobalMax;
    ParamPtr->Spread = CurrentDbase.GlobalMax - CurrentDbase.GlobalMin;
    ParamPtr->Cpk = CurrentDbase.CalcCpk(ParamPtr->USL,ParamPtr->LSL,ParamPtr->Mean,ParamPtr->StandardDeviation);
    ParamPtr->HistogramArray = CurrentDbase.GlobalHistogramArray;

    dbase_vector.at(ParamPtr->DataBaseIndex) = CurrentDbase;  //Update results for current dbase_vector index
    return(TM_PASS);
}
void SpcAnalysis::TallyStats(FloatM1D measured_results_array, IntM &row_count, FloatM
    &row_mean, FloatM &row_min, FloatM &row_max, FloatM &row_standard_deviation, 
    FloatM &row_spread, FloatM &row_cpk, FloatM1D &row_histogram_array, BoolM row_enable)
{
    row_histogram_array.Resize(SPC_NUM_BINS);
    FloatM RowSumOfValuesSquared, RowSumOfValues;
    SiteIter site_iter = ActiveSites.Begin();
    
    for(site_iter.Begin(); !site_iter.End(); ++site_iter) {
        SITE current_site = site_iter.GetValue();
        if (row_enable[current_site])
        {
            CurrentDbase.CalcStats(current_site, measured_results_array[current_site]);
            ParamPtr->CountAtLastCalc[current_site] = CurrentDbase.CountAtLastCalc[current_site];
            row_count[current_site] = CurrentDbase.Count[current_site];
            row_mean[current_site] = CurrentDbase.Mean[current_site];
            row_min[current_site] = CurrentDbase.Min[current_site];
            row_max[current_site] = CurrentDbase.Max[current_site];
            row_histogram_array[current_site] = CurrentDbase.HistogramArray[current_site];
            row_standard_deviation[current_site] = CurrentDbase.StandardDeviation[current_site];
	    row_cpk[current_site] = CurrentDbase.Cpk[current_site];
            row_spread[current_site] = row_max[current_site] - row_min[current_site];
        }
    }

}
BoolM SpcAnalysis:: Initialize ()
{
    //cout << "SpcAnalysis: Initialize"<< endl;
    if (AllocateDataBaseVectorContainer) //initialize vector, create MaxDataBaseVectorIndex number of elements in the array
    {
        for (UnsignedS i=0;i<MaxDataBaseVectorIndex;++i) 
        {
            dbase_values A_Dbase;
            dbase_vector.push_back(A_Dbase);
            dbase_vector.at(i).Init();
        }
        AllocateDataBaseVectorContainer = false;
    }
    return(true);
}
BoolM SpcAnalysis::ParamCheck()
{
    BoolM param_check_status(true);
    return(param_check_status);
}
}

