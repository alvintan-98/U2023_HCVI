// ****************************** Unison ***************************************
// BestFitFcts.cpp
// Source for best fit and linear regression math functions
// Steve Sibert, Colorado Springs    March 2009
// ****************************** Unison ***************************************

#include <MtStack.h>
#include "vector"
#include "UnisonErrors.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <math.h>

using namespace UTL;

//######################################################################
//#########  Linear Regression Core Routine  ###########################
//######################################################################

template <class T> 
void MathLinearRegressionCore(const T* pArray1, const T* pArray2,int nArraySize, T* pResults)
{
    double avg1 = 0.0;
    double avg2 = 0.0;
    double sum1 = 0.0;
    double sum2 = 0.0;
    double crossSum = 0.0;
    double square1Sum = 0.0;
    double len = 0.0;
    double slope = 0.0;
    double offset = 0.0;

    // Calculations.
    const T* pTemp1 = pArray1;
    const T* pTemp2 = pArray2;
    for (int i = 0; i < nArraySize; i++)
    {
    	double d1 = *pTemp1;
     	double d2 = *pTemp2;
        sum1 += d1;
        sum2 += d2;
        crossSum += (d1 * d2);
        square1Sum += (d1 * d1);

        pTemp1++;
        pTemp2++;
    }

    len = (double)nArraySize;    /* since we use this often */

    avg1 = sum1 / len;
    avg2 = sum2 / len;

    slope  = (crossSum - (sum1 * sum2/len)) / (square1Sum - (sum1 * sum1/len)); 
    offset  = avg2 - slope * avg1;

    //  Restore pArray1From  for the loop below.
    pTemp1 = pArray1;

    for (int i = 0; i < nArraySize; i++)
    {
        *pResults++ = (T)((double)*pTemp1 * slope + offset);
        pTemp1++;
    }

} 


//############################################################
//###########  Calculate Best Fit Slope Offset  ##############
//############################################################
template <class T> 
void CalculateBestFitSlopeOffset(const T* arrayFrom, int nArrayCount,T* resultsFrom)
{
    double len = 0.0;
    double initSlope = 0.0;
    double initOffset = 0.0;
    double cA = 0.0;
    double cB = 0.0;
    double sum = 0.0;
    double sumFactor = 0.0;
    double slope  = 0.0;
    double offset = 0.0;
    
    initSlope = (arrayFrom[nArrayCount - 1] - *arrayFrom) / (double)(nArrayCount - 1);
    initOffset = *arrayFrom;

    len = (double)nArrayCount;

    cA = (len * ( len + 1.0 ) * ( 2.0 * len + 1.0 )) / 6.0;
    cB = (len * ( len + 1.0 )) / 2.0;

    for (int i = 0; i < nArrayCount; i++)
    {
    	double temp = (double)arrayFrom[i] - ((double)i * initSlope + initOffset);
        sum += temp;
        sumFactor += (temp * (double)(i + 1));
    }

    slope  = (len * sumFactor - cB * sum) / (cA * len - cB * cB) + initSlope;
    offset  = (cA * sum - cB * sumFactor) / (cA * len - cB * cB) + initOffset - initSlope;

    for (int i = 0; i < nArrayCount; i++)
    {
        *resultsFrom++ = (T)(slope * (double)(i+1) + offset);
    }
} 

static bool checkLinearRegressionParams(int array1Size,int array2Size)
{
	bool ret = true;
    if (array1Size != array2Size)
    {
    	UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Array1 size",IntS(array1Size)));
        values.push_back( UTL_ErrorValueInfo("Array2 size",IntS(array2Size)));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::LinearRegression function - "
        "The sizes of the two input arrays are not equal", UTL_VOID,
        	NO_SITES, values, __FILE__, __LINE__);
        ret = false;
    }
    return ret;
}

// ############################################################################
// ### Linear Regression Single Site routines using MultiThreaded engine.  ####
// ############################################################################

// LinearRegression Single Site int routine
static void LinearRegression_int_ss( UTL_MT_StackS& stack)
{
    const int* pArray1From = NULL;
    const int* pArray1To = NULL;

    const int* pArray2From = NULL;
    const int* pArray2To = NULL;

    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;

    // Get the parameter data from the MT stack.
    stack.PopConstInt(pArray1From, pArray1To);
    stack.PopConstInt(pArray2From, pArray2To);
    stack.PopInt(pResultsFrom, pResultsTo);
    MathLinearRegressionCore( pArray1From, pArray2From, pArray1To - pArray1From, pResultsFrom );

}  

// LinearRegression Single Site unsigned routine
static void LinearRegression_unsigned_ss( UTL_MT_StackS& stack)
{
    const unsigned* pArray1From = NULL;
    const unsigned* pArray1To = NULL;

    const unsigned* pArray2From = NULL;
    const unsigned* pArray2To = NULL;

    unsigned* pResultsFrom = NULL;
    unsigned* pResultsTo = NULL;

    // Get the parameter data from the MT stack.
    stack.PopConstUnsigned(pArray1From, pArray1To);
    stack.PopConstUnsigned(pArray2From, pArray2To);
    stack.PopUnsigned(pResultsFrom, pResultsTo);
    MathLinearRegressionCore( pArray1From, pArray2From, pArray1To - pArray1From, pResultsFrom );

}  

// LinearRegression Single Site unsigned routine
static void LinearRegression_float_ss( UTL_MT_StackS& stack)
{
    const double* pArray1From = NULL;
    const double* pArray1To = NULL;

    const double* pArray2From = NULL;
    const double* pArray2To = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    // Get the parameter data from the MT stack.
    stack.PopConstFloat(pArray1From, pArray1To);
    stack.PopConstFloat(pArray2From, pArray2To);
    stack.PopFloat(pResultsFrom, pResultsTo);

    MathLinearRegressionCore( pArray1From, pArray2From, pArray1To - pArray1From, pResultsFrom );
    
}  



// ############################################################################
// ###### BestFitLine Single Site routines using MultiThreaded engine.  #######
// ############################################################################

// BestFitline Single Site int routine
static void BestFitLine_int_ss(UTL_MT_StackS& stack)
{
    const int* pArrayFrom = NULL;
    const int* pArrayTo = NULL;
    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;

    stack.PopConstInt(pArrayFrom, pArrayTo);
    stack.PopInt(pResultsFrom, pResultsTo);
    
    CalculateBestFitSlopeOffset(pArrayFrom, pArrayTo - pArrayFrom, pResultsFrom);

}  

// BestFitline Single Site unsigned routine
static void BestFitLine_unsigned_ss( UTL_MT_StackS& stack )
{
    const unsigned* pArrayFrom = NULL;
    const unsigned* pArrayTo = NULL;
    unsigned* pResultsFrom = NULL;
    unsigned* pResultsTo = NULL;

    stack.PopConstUnsigned(pArrayFrom, pArrayTo);
    stack.PopUnsigned(pResultsFrom, pResultsTo);

    CalculateBestFitSlopeOffset(pArrayFrom, pArrayTo - pArrayFrom, pResultsFrom);

}  

// BestFitline Single Site float routine
static void BestFitLine_float_ss( UTL_MT_StackS& stack)
{
    const double* pArrayFrom = NULL;
    const double* pArrayTo = NULL;
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    stack.PopConstFloat(pArrayFrom, pArrayTo);
    stack.PopFloat(pResultsFrom, pResultsTo);

    CalculateBestFitSlopeOffset(pArrayFrom, pArrayTo - pArrayFrom, pResultsFrom);

}  


//######################################################################
//###########    Linear Regression          ############################
//######################################################################
IntS1D UTL_MATH::LinearRegression ( const IntS1D& Array1, const IntS1D& Array2)
{
    
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    int array1Size = Array1.GetSize();
    // Check the sizes of the input arrays
    if (!checkLinearRegressionParams(array1Size,Array2.GetSize()))
    {
        return IntS1D(0);
    }

    IntS1D results( array1Size );

    // Get the pointers to the input arrays.
    const int* pArray1From = NULL;
    const int* pArray1To = NULL;
    const int* pArray2From = NULL;
    const int* pArray2To = NULL;
    int*  pResultsFrom = NULL;
    int*  pResultsTo = NULL;

    if (UTL_SV_Helpers::GetPointers(Array1, pArray1From, pArray1To)
         && UTL_SV_Helpers::GetPointers(Array2, pArray2From, pArray2To)
         &&  UTL_SV_Helpers::GetPointers(results, pResultsFrom, pResultsTo))
    {
        MathLinearRegressionCore( pArray1From, pArray2From, array1Size, pResultsFrom );
    }

    return results;

} 

UnsignedS1D UTL_MATH::LinearRegression(const UnsignedS1D& Array1,const UnsignedS1D& Array2)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    int array1Size = Array1.GetSize();
    // Check the sizes of the input arrays
    if (!checkLinearRegressionParams(array1Size,Array2.GetSize()))
    {
        return UnsignedS1D(0);
    }

    UnsignedS1D results( array1Size );

    // Get the pointers to the input arrays.
    const unsigned* pArray1From = NULL;
    const unsigned* pArray1To = NULL;
    const unsigned* pArray2From = NULL;
    const unsigned* pArray2To = NULL;
    unsigned*  pResultsFrom = NULL;
    unsigned*  pResultsTo = NULL;

    if (UTL_SV_Helpers::GetPointers(Array1, pArray1From, pArray1To)
         && UTL_SV_Helpers::GetPointers(Array2, pArray2From, pArray2To)
         &&  UTL_SV_Helpers::GetPointers(results, pResultsFrom, pResultsTo))
    {
        MathLinearRegressionCore( pArray1From, pArray2From, array1Size, pResultsFrom );
    }
    return results;

} 


FloatS1D UTL_MATH::LinearRegression( const FloatS1D& Array1,const FloatS1D& Array2)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    int array1Size = Array1.GetSize();
    // Check the sizes of the input arrays
    if (!checkLinearRegressionParams(array1Size,Array2.GetSize()))
    {
        return FloatS1D(0);
    }
    // Now that the input parameters have been validated, resize the results array
    // to match the input.
    FloatS1D results( array1Size );
    // Get the pointers to the input arrays.
    const double* pArray1From = NULL;
    const double* pArray1To = NULL;
    const double* pArray2From = NULL;
    const double* pArray2To = NULL;
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    if (UTL_SV_Helpers::GetPointers(Array1, pArray1From, pArray1To)
         && UTL_SV_Helpers::GetPointers(Array2, pArray2From, pArray2To)
         &&  UTL_SV_Helpers::GetPointers(results, pResultsFrom, pResultsTo))
    {
        MathLinearRegressionCore( pArray1From, pArray2From, array1Size, pResultsFrom );
    }
    return results;

} 



IntM1D UTL_MATH::LinearRegression(const IntM1D& Array1, const IntM1D& Array2)
{
	UTL_TRACE_BIFS_MSITE();
    if (!checkLinearRegressionParams(Array1.GetSize(),Array2.GetSize()))
    	return IntM1D(0);
    
    IntM1D Results(Array1.GetSize(),0);
    UTL_MT_Stack stack;
    stack.Push(Array1);
    stack.Push(Array2);
    stack.Push(Results);
    UTL_MT_Execute(LinearRegression_int_ss, stack);

    return Results; 
} 


UnsignedM1D UTL_MATH::LinearRegression(const UnsignedM1D& Array1,const UnsignedM1D& Array2)
{
	UTL_TRACE_BIFS_MSITE();
    if (!checkLinearRegressionParams(Array1.GetSize(),Array2.GetSize()))
    	return UnsignedM1D(0);

    UnsignedM1D Results(Array1.GetSize(),0 );
    UTL_MT_Stack stack;
    stack.Push(Array1);
    stack.Push(Array2);
    stack.Push(Results);
    UTL_MT_Execute(LinearRegression_unsigned_ss, stack);

    return Results; 

} // LinearRegression UnsignedM1D


FloatM1D UTL_MATH::LinearRegression(const FloatM1D& Array1,const FloatM1D& Array2)
{
	UTL_TRACE_BIFS_MSITE();
    if (!checkLinearRegressionParams(Array1.GetSize(),Array2.GetSize()))
    	return FloatM1D(0);

    FloatM1D Results(Array1.GetSize(),0.0);
    UTL_MT_Stack stack;
    stack.Push(Array1);
    stack.Push(Array2);
    stack.Push(Results);
    UTL_MT_Execute(LinearRegression_float_ss, stack);

    return Results; 

} 

//############################################################
//###########    Best Fit Line    ############################
//############################################################
IntS1D UTL_MATH::BestFitLine( const IntS1D& Array)
{

	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    IntS1D Results( Array.GetSize(), 0 );
    const int* pArrayFrom = NULL;
    const int* pArrayTo = NULL;
    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;
    
    if (UTL_SV_Helpers::GetPointers(Array, pArrayFrom, pArrayTo) 
       &&  UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo))
    {
        CalculateBestFitSlopeOffset(pArrayFrom, pResultsTo - pResultsFrom, pResultsFrom);
    }

    return Results;  // Still zero'd out from initial declaration above.

} 

UnsignedS1D UTL_MATH::BestFitLine( const UnsignedS1D& Array )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    UnsignedS1D Results( Array.GetSize(), 0 );

    const unsigned* pArrayFrom = NULL;
    const unsigned* pArrayTo = NULL;
    unsigned* pResultsFrom = NULL;
    unsigned* pResultsTo = NULL;
    if (UTL_SV_Helpers::GetPointers(Array, pArrayFrom, pArrayTo) 
       &&  UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo))
    {
        CalculateBestFitSlopeOffset(pArrayFrom, pResultsTo - pResultsFrom, pResultsFrom);
    }
    return(Results); 

} 


FloatS1D UTL_MATH::BestFitLine(const FloatS1D& Array)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    FloatS1D Results( Array.GetSize(), 0 );

    const double* pArrayFrom = NULL;
    const double* pArrayTo = NULL;
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;
    if (UTL_SV_Helpers::GetPointers(Array, pArrayFrom, pArrayTo) 
       &&  UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo))
    {
        CalculateBestFitSlopeOffset(pArrayFrom, pResultsTo - pResultsFrom, pResultsFrom);
    }
    return Results; 

} 


IntM1D UTL_MATH::BestFitLine(const IntM1D& Array)
{
	UTL_TRACE_BIFS_MSITE();
    IntM1D Results( Array.GetSize(), 0 );

    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(Results);
    UTL_MT_Execute(BestFitLine_int_ss, stack);

    return Results; 

} 


UnsignedM1D UTL_MATH::BestFitLine(const UnsignedM1D& Array)
{
	UTL_TRACE_BIFS_MSITE();
    UnsignedM1D Results( Array.GetSize(), 0 );

    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(Results);
    UTL_MT_Execute(BestFitLine_unsigned_ss, stack);
    return Results; 

} 


FloatM1D UTL_MATH::BestFitLine(const FloatM1D& Array)
{
	UTL_TRACE_BIFS_MSITE();
    FloatM1D Results( Array.GetSize(), 0.0 );

    UTL_MT_Stack stack;
    stack.Push(Array);
    stack.Push(Results);
    UTL_MT_Execute(BestFitLine_float_ss, stack);
    return Results; 

} 


//############################################################
//###########    Best Fit Sine    ############################
//############################################################

template <typename T>
void best_fit_sine(const T* wave, const T Ft, const T Fs, const unsigned int N, T* results)
{
	T ang = Ft / Fs * 2.0 * M_PI;
	T _cosi, _sini;
	T sum_wave = 0.0, sum_wave_cos = 0.0, sum_wave_sin = 0.0;
	T sum_cos = 0.0, sum_sin = 0.0, sum_cos_sin = 0.0, sum_cos2 = 0.0, sum_sin2 = 0.0;
	for (unsigned int i = 0 ; i < N ; i++)
	{
		T fi = ang * i;
		sum_wave += wave[i];
		_cosi = cos(fi);
		sum_cos += _cosi;
		sum_wave_cos += (wave[i] * _cosi);
		_sini = sin(fi);
		sum_sin += _sini;
		sum_wave_sin += (wave[i] * _sini);
		sum_cos_sin += (_cosi * _sini);
		sum_cos2 += (_cosi * _cosi);
		sum_sin2 += (_sini * _sini);
	}
	T avg_cos = sum_cos / N;
	T avg_sin = sum_sin / N;
	T avg_wave = sum_wave / N;
	T an = (sum_wave_cos - avg_wave * sum_cos) / (sum_cos_sin - avg_sin * sum_cos) - (sum_wave_sin - avg_wave * sum_sin) / (sum_sin2 - avg_sin * sum_sin);
	T ad = (sum_cos2 - avg_cos * sum_cos) / (sum_cos_sin - avg_sin * sum_cos) - (sum_cos_sin - avg_cos * sum_sin) / (sum_sin2 - avg_sin * sum_sin);
	T an_ad = an / ad;
	T bn = (sum_wave_cos - avg_wave * sum_cos) / (sum_cos2 - avg_cos * sum_cos) - (sum_wave_sin - avg_wave * sum_sin) / (sum_cos_sin - avg_cos * sum_sin);
	T bd = (sum_cos_sin - avg_sin * sum_cos) / (sum_cos2 - avg_cos * sum_cos) - (sum_sin2 - avg_sin * sum_sin) / (sum_cos_sin - avg_cos * sum_sin);
	T bn_bd = bn / bd;
	*results++ = sqrt(an_ad * an_ad + bn_bd * bn_bd);
	*results++ = atan2(an_ad, bn_bd);
	*results++ = avg_wave - an_ad * avg_cos - bn_bd * avg_sin;
}

FloatS1D UTL_MATH::BestFitSine(const FloatS1D& Array, const FloatS& Ft, const FloatS& Fs, const UnsignedS& N)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
	FloatS1D Results(3, 0);

	const double* pArrayFrom = NULL;
	const double* pArrayTo = NULL;
	double* pResultsFrom = NULL;
	double* pResultsTo = NULL;
	if (UTL_SV_Helpers::GetPointers(Array, pArrayFrom, pArrayTo) && UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo))
		best_fit_sine(pArrayFrom, (double)Ft, (double)Fs, (unsigned int)N, pResultsFrom);
	return Results; 
} 

static void BestFitSine_float_ss(UTL_MT_StackS& stack)
{
	const double* pArrayFrom = NULL;
	const double* pArrayTo = NULL;
	stack.PopConstFloat(pArrayFrom, pArrayTo);
	const double Ft = stack.PopConstFloatS();
	const double Fs = stack.PopConstFloatS();
	const unsigned int N = stack.PopConstUnsignedS();
	double* pResultsFrom = NULL;
	double* pResultsTo = NULL;
	stack.PopFloat(pResultsFrom, pResultsTo);

	best_fit_sine(pArrayFrom, Ft, Fs, N, pResultsFrom);
}  

FloatM1D UTL_MATH::BestFitSine(const FloatM1D& Array, const FloatM& Ft, const FloatM& Fs, const UnsignedM& N)
{
	UTL_TRACE_BIFS_MSITE();
	FloatM1D Results(3, 0.0);

	UTL_MT_Stack stack;
	stack.Push(Array);
	stack.Push(Ft);
	stack.Push(Fs);
	stack.Push(N);
	stack.Push(Results);
	UTL_MT_Execute(BestFitSine_float_ss, stack);
	return Results; 
} 

