#ifndef COMMONSTATISTICS_H
#define COMMONSTATISTICS_H

#include <Unison.h>
#include <CoreFamily.h>
#include <iostream>
#include <vector>

using namespace LTXC;

namespace LTXCapps
{
//################################################################################
// Support functions or structures.....
struct dbase_values {
    IntS DbaseVectorIndex;
    IntM Count;
    IntM CountAtLastCalc;
    FloatM SumOfValuesSquared;
    FloatM SumOfValues;
    FloatM USL;
    FloatM LSL;
    FloatM1D HistogramArray;
    FloatM1D ResultsArray;
    FloatM Min;
    FloatM Max;
    FloatM Mean;
    FloatM StandardDeviation;
    FloatM Cpk;
    IntM GlobalCount;
    FloatM GlobalSumOfValuesSquared;		//Used in the cals of Standard Deviation
    FloatM GlobalSumOfValues;          	//Used in the cals of Standard Deviation and Mean
    FloatM1D GlobalHistogramArray;
    FloatM GlobalMin;
    FloatM GlobalMax;
    FloatM GlobalMean;
    FloatM GlobalStandardDeviation;
    FloatM GlobalCpk;
    void AddToCount(BoolM do_enable, IntM a_count);
    void Init();
    void CalcStats(FloatM1D results_array);
    void CalcStats(SITE current_site, FloatS1D results_array);
    FloatM CalcStandardDeviation (IntM count, FloatM sum_of_values, FloatM sum_of_values_squared);
    FloatS CalcStandardDeviation(IntS count, FloatS sum_of_values, FloatS sum_of_values_squared);
    FloatM CalcCpk(FloatM USL, FloatM LSL, FloatM Mean, FloatM StdDev);
    FloatS CalcCpk(FloatS USL, FloatS LSL, FloatS Mean, FloatS StdDev);
    void Update(dbase_values &other);
};
//################################################################################
// Database variable
static UnsignedS MaxDataBaseVectorIndex = 64;

class SpcAnalysis : public CoreFamily 
{
    public:
    SpcAnalysis();
    //virtual ~SpcAnalysis() { if (!dbase_vector.empty()) dbase_vector.erase(dbase_vector.begin(),dbase_vector.end()); }
    ~SpcAnalysis();

    // method entry points
    TM_RETURN        Execute();
    BoolM            ParamCheck();
    BoolM            Initialize();

    protected:
    ArrayOfFloatM1D MeasuredResultsArray;
    ArrayOfBoolM RowEnable;
    ArrayOfStringS RowComment;
    FloatM USL;                         //Upper Specification Limit
    FloatM LSL;                         //Lower Specification Limit
    FloatM Mean;                 	//Average value
    FloatM Min;                  	//Minimum Value
    FloatM Max;                  	//Maximum value measured
    FloatM StandardDeviation;
    FloatM Cpk;
    FloatM Spread;
    IntM TotalCount;
    IntM CountAtLastCalc;
    FloatM1D HistogramArray;
    ArrayOfFloatM RowMean;
    ArrayOfFloatM RowMin;
    ArrayOfFloatM RowMax;
    ArrayOfFloatM RowStandardDeviation;
    ArrayOfFloatM RowCpk;
    ArrayOfFloatM RowSpread;
    ArrayOfIntM RowCount;
    ArrayOfFloatM1D RowHistogramArray;
    BoolS ResetToZero;
    IntS DataBaseIndex;

    private:
    static SpcAnalysis *ParamPtr;
    void SetParamPtr() { ParamPtr = this; }
    static TMResultM ExecuteRows();
    static void TallyStats(FloatM1D measured_results_array, IntM &row_count, FloatM
        &row_mean, FloatM &row_min, FloatM &row_max, FloatM &row_standard_deviation, 
        FloatM &row_spread, FloatM &row_cpk, FloatM1D &row_histogram_array, BoolM row_enable);
    static BoolS AllocateDataBaseVectorContainer;
};

} // end of namespace, LTXCapps
#endif

