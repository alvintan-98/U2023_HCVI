// ****************************** Unison ***************************************
// Correlation.cpp
// Source for correlation and convolution math functions
// ****************************** Unison ***************************************

#include "Unison.h"
#include <MtStack.h>
#include "vector"
#include "UnisonErrors.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include "internal/Math.h"
#include <complex>

/*
* Shows an error message in case of different dims of arrays
*/
static bool msgCorrelation(int array1Size, int array2Size, SITE site)
{	
	bool ret = true;

	UTL_ErrorValueList  value_list;
	if ( array1Size != array2Size )
	{		
		value_list.push_back (UTL_ErrorValueInfo("Array1 size", IntS(array1Size)));
		value_list.push_back (UTL_ErrorValueInfo("Array2 size", IntS(array2Size)));
		ret = false;
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
						 "UTL_MATH::Correlation function - "
						 "The lengths of the input arrays are not equal", 
						  UTL_VOID, site, value_list, __FILE__, __LINE__);	
	}

	return ret;
}

/*
* Shows an error message in case of bad denominator
*/
static bool msgCorrelationDen(FloatS den, const StringS& fName, SITE site)
{	
	bool ret = true;

	if ( den <= 0 )
	{		
		UTL_ErrorValueList  value_list;
		value_list.push_back (UTL_ErrorValueInfo("Denominator", den));		
		ret = false;
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
						 fName + " function - "
						 "Denominator of the correlation formula must be greater than zero", 
						  UTL_VOID, site, value_list, __FILE__, __LINE__);	
	}

	return ret;
}

/*
*	Calculates the correlation of two FloatS1D arrays and returns a FloatS value
*/
FloatS UTL_MATH::Correlation(const FloatS1D& InputArray1, const FloatS1D& InputArray2)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

    int array1Size = InputArray1.GetSize();
	int array2Size = InputArray2.GetSize();

	if (!msgCorrelation(array1Size, array2Size, NO_SITES))
	{
		return 0;
	}

	double 				result = 0;
	const double       *array1From, *array1To;
	const double       *array2From, *array2To;

   	if( UTL_SV_Helpers::GetPointers(InputArray1, array1From, array1To) &&
	    UTL_SV_Helpers::GetPointers(InputArray2, array2From, array2To) )
    {
		double den = LTXC::Math::Pearson(array1Size, array1From, array2From, result);
	
		if ( !msgCorrelationDen(den, "UTL_MATH::Correlation", NO_SITES))
		{
			return 0;
		}
	}

	return result;
}
/*
* stack using helper function for multi-site Correlation function
*/

static void correlation_m (UTL_MT_StackS& stack)
{
	const double *value_a1_from, *value_a1_to;
	const double *value_a2_from, *value_a2_to;	    

	stack.PopConstFloat (value_a1_from, value_a1_to);
	stack.PopConstFloat (value_a2_from, value_a2_to);
	FloatS& resultS = stack.PopFloatS ();	
	int n = value_a1_to - value_a1_from;

	double result = 0;
	double den = LTXC::Math::Pearson(n, value_a1_from, value_a2_from, result);	

	if ( !msgCorrelationDen(den, "UTL_MATH::Correlation", stack.GetSite()))
	{
		resultS = 0;
		return;
	}

	resultS = result;
}
/*
*	Calculates the correlation of two FloatM1D arrays and returns a FloatM value
*/

FloatM UTL_MATH::Correlation(const FloatM1D& InputArray1, const FloatM1D& InputArray2)
{
	UTL_TRACE_BIFS_MSITE();

    int array1Size = InputArray1.GetSize();
	int array2Size = InputArray2.GetSize();

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (!msgCorrelation(array1Size, array2Size, *si1)){
			return FloatM(0);
		}
	}

	FloatM result;

	UTL_MT_Stack stack;	
	stack.Push (InputArray1);
	stack.Push (InputArray2);
	stack.Push (result);	
	UTL_MT_Execute (correlation_m, stack);        	
	return result;		
}





/*
* Shows an error message when the following is not true
*1. array1Size <= array2Size
*
*2. if Start < 0 or End < 0 
*	then -array2Size + 1<= Start <= End <= array2Size
*
*3. if Start >=0 and End >= 0
*	then Start <= End <= array2Size
* 
*/
static bool msgCorrelated(int array1Size, int array2Size, int start, int end, 
						  const StringS& fName, SITE site)
{	
	bool ret = true;

	UTL_ErrorValueList  value_list;
	if ( array1Size > array2Size )
	{
		value_list.push_back (UTL_ErrorValueInfo("InputArray1 size", IntS(array1Size)));
		value_list.push_back (UTL_ErrorValueInfo("InputArray2 size", IntS(array2Size)));
		ret = false;
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
						 fName + " function - "
						 "The size of the InputArray1 must be less than or equal "
						 "to the size of InputArray2",
						  UTL_VOID, site, value_list, __FILE__, __LINE__);	
	}

	if ( start > end )
	{
		value_list.clear();
		value_list.push_back (UTL_ErrorValueInfo("Start index", IntS(start)));
		value_list.push_back (UTL_ErrorValueInfo("End index", IntS(end)));
		
		ret = false;
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
					 fName + " function - "
					 "The indices must satisfy the relation: "
					 " Start <= End",
					  UTL_VOID, site, value_list, __FILE__, __LINE__);	
	}
	else{
	
		if ( end > 0 && end > array2Size ) 		 
		{				
			value_list.clear();			
			value_list.push_back (UTL_ErrorValueInfo("End index", IntS(end)));
			value_list.push_back (UTL_ErrorValueInfo("InputArray2 size", IntS(array2Size)));
			ret = false;
			UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
						 fName + " function - "
						 "The End index must satisfy the relation: "
						 "End <= (size of InputArray2)",						 
						  UTL_VOID, site, value_list, __FILE__, __LINE__);	
	
		}
	
		if ( start < 0 &&  -array2Size + 1 > start) 		 
		{				
			value_list.clear();
			value_list.push_back (UTL_ErrorValueInfo("Start index", IntS(start)));			
			value_list.push_back (UTL_ErrorValueInfo("InputArray2 size", IntS(array2Size)));
			ret = false;
			UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
						 fName + " function - "
						 "The Start indiex must satisfy the relation: "
						 "-(size of InputArray2) + 1<= Start",						 
						  UTL_VOID, site, value_list, __FILE__, __LINE__);	
	
		}
	}

	return ret;
}

/*
*	UTL_MATH::Correlated
*	Calculates normalized correlation on a periodic signal.
* 	InputArray1, InputArray2 - input arrays
*	Sequentally correlates  A and B[j] arrays, and result puts in result[j]
*   for j = 0..(End - Start - 1)
*	n - length of A(InputArray1) array
*	A    = (InputArray1[0],..,InputArray1[n-1])
*	B[j] = (InputArray2[j],..,InputArray2[j+n-1])
*	 
*/

//	UTL_MATH::Correlated (single-site version)
FloatS1D UTL_MATH::Correlated(const FloatS1D& InputArray1, const FloatS1D& InputArray2, 
							 const IntS& Start, const IntS& End)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

    int array1Size = InputArray1.GetSize();
	int array2Size = InputArray2.GetSize();

	if (!msgCorrelated(array1Size, array2Size, Start, End, "UTL_MATH::Correlated", NO_SITES))
	{
		return FloatS1D();
	}	

	int resultSize = End - Start;
	if(resultSize == 0)
		return FloatS1D();

	FloatS1D result(resultSize, 0);

	
	const double *array1From, *array1To;
	const double *array2From, *array2To;
	double       *resultFrom, *resultTo;


   	if( UTL_SV_Helpers::GetPointers(InputArray1, array1From, array1To) &&
		UTL_SV_Helpers::GetPointers(InputArray2, array2From, array2To) &&
		UTL_SV_Helpers::GetPointers(result, resultFrom, resultTo) )
	{		
		
		double den = LTXC::Math::PearsonN( array1From, array1To, array2From, array2To, 
										   resultFrom, resultTo, Start, true);		

		if ( !msgCorrelationDen(den, "UTL_MATH::Correlated", NO_SITES)){
			return FloatS1D();
		}
	}


	return result;
}

/*
* stack using helper function for multi-site Correlated function
*/

static void correlated_m (UTL_MT_StackS& stack)
{
	const double *array1From, *array1To;
	const double *array2From, *array2To;
	double       *resultFrom, *resultTo;

	stack.PopConstFloat (array1From, array1To);
	stack.PopConstFloat (array2From, array2To);
	stack.PopFloat (resultFrom, resultTo);
	const IntS Start = stack.PopConstIntS ();	
	FloatS &denominator = stack.PopFloatS();
			
	denominator = LTXC::Math::PearsonN( array1From, array1To, array2From, array2To, 
									   resultFrom, resultTo, Start, true);
}


//	UTL_MATH::Correlated (multi-site version)
FloatM1D UTL_MATH::Correlated(const FloatM1D& InputArray1, const FloatM1D& InputArray2, 
							 const IntS& Start, const IntS& End)
{
	UTL_TRACE_BIFS_MSITE();

    int array1Size = InputArray1.GetSize();
	int array2Size = InputArray2.GetSize();
		
	for( SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (!msgCorrelated(array1Size, array2Size, Start, End, "UTL_MATH::Correlated", *si1))
		{			
			return FloatM1D(0);
		}					
	}

	int resultSize = End - Start;
	if(resultSize == 0)
		return FloatM1D();

	FloatM1D result(resultSize, 0);	
	FloatM denominator(0);

	UTL_MT_Stack stack;	
	stack.Push(InputArray1);
	stack.Push(InputArray2);
	stack.Push(result);	
	stack.Push(Start);	
	stack.Push(denominator);	
	UTL_MT_Execute (correlated_m, stack);     

	bool error = false;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (!msgCorrelationDen(denominator[*si1], "UTL_MATH::Correlated", *si1))
			error = true;
	}			

	if (error)
		return FloatM1D(0);
	else
		return result;		
}







/*
*	UTL_MATH::CorrelatedOpen
*	Calculates normalized correlation on a non-periodic signal.
* 	InputArray1, InputArray2 - input arrays
*	Sequentally correlates  A and B[j] arrays, and result puts in result[j]
*   for j = 0..(End - Start - 1)
*	n - length of A(InputArray1) array
*	A    = (InputArray1[0],..,InputArray1[n-1])
*	B[j] = (InputArray2[j],..,InputArray2[j+n-1])
*	 
*/

//	UTL_MATH::CorrelatedOpen (single-site version)
FloatS1D UTL_MATH::CorrelatedOpen(const FloatS1D& InputArray1, const FloatS1D& InputArray2, 
							 const IntS& Start, const IntS& End)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

    int array1Size = InputArray1.GetSize();
	int array2Size = InputArray2.GetSize();

	if (!msgCorrelated(array1Size, array2Size, Start, End, "UTL_MATH::CorrelatedOpen", NO_SITES))
	{
		return FloatS1D();
	}	

	int resultSize = End - Start;
	if(resultSize == 0)
		return FloatS1D();

	FloatS1D result(resultSize, 0);

	
	const double *array1From, *array1To;
	const double *array2From, *array2To;
	double       *resultFrom, *resultTo;

   	if( UTL_SV_Helpers::GetPointers(InputArray1, array1From, array1To) &&
		UTL_SV_Helpers::GetPointers(InputArray2, array2From, array2To) &&
		UTL_SV_Helpers::GetPointers(result, resultFrom, resultTo) )
	{

		double den = LTXC::Math::PearsonN( array1From, array1To, array2From, array2To, 
										   resultFrom, resultTo, Start, false);

		if ( !msgCorrelationDen(den, "UTL_MATH::CorrelatedOpen", NO_SITES)){
			return FloatS1D();
		}
	}


	return result;
}

/*
* stack using helper function for multi-site CorrelatedOpen function
*/

static void correlatedOpen_m (UTL_MT_StackS& stack)
{
	const double *array1From, *array1To;
	const double *array2From, *array2To;
	double       *resultFrom, *resultTo;

	stack.PopConstFloat (array1From, array1To);
	stack.PopConstFloat (array2From, array2To);
	stack.PopFloat (resultFrom, resultTo);
	const IntS Start = stack.PopConstIntS ();	
	FloatS &denominator = stack.PopFloatS();	

	denominator = LTXC::Math::PearsonN(array1From, array1To, array2From, array2To, 
									   resultFrom, resultTo, Start, false);
}


//	UTL_MATH::CorrelatedOpen (multi-site version)
FloatM1D UTL_MATH::CorrelatedOpen(const FloatM1D& InputArray1, const FloatM1D& InputArray2, 
							 const IntS& Start, const IntS& End)
{
	UTL_TRACE_BIFS_MSITE();

    int array1Size = InputArray1.GetSize();
	int array2Size = InputArray2.GetSize();	
	
	for( SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (!msgCorrelated(array1Size, array2Size, Start, End, "UTL_MATH::CorrelatedOpen", *si1))
		{			
			return FloatM1D(0);
		}
	}	

	int resultSize = End - Start;
	if(resultSize == 0)
		return FloatM1D();

	FloatM1D result(resultSize, 0);	
	FloatM denominator(0);

	UTL_MT_Stack stack;	
	stack.Push(InputArray1);
	stack.Push(InputArray2);
	stack.Push(result);	
	stack.Push(Start);	
	stack.Push(denominator);	
	UTL_MT_Execute(correlatedOpen_m, stack);     

	bool error = false;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (!msgCorrelationDen(denominator[*si1], "UTL_MATH::CorrelatedOpen", *si1))
			error = true;
	}			

	if (error)
		return FloatM1D(0);
	else
		return result;		
}


/*
* Shows an error message if lengths of arrays don't meet requirements 
*/
static bool msgFilter(int timeDomainSize, int filterSize, const StringS& fName, SITE site)
{	
	bool ret = true;
	
	if ( timeDomainSize < filterSize - 1 )
	{		
		UTL_ErrorValueList  value_list;
		value_list.push_back (UTL_ErrorValueInfo("TimeDomain size", IntS(timeDomainSize)));
		value_list.push_back (UTL_ErrorValueInfo("Filter size", IntS(filterSize)));
		ret = false;
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
						 fName + " function - "
						 "The length of the Filter array minus one is greater than "
						 "the length of the TimeDomain", 
						  UTL_VOID, site, value_list, __FILE__, __LINE__);	
	}

	return ret;
}


/*
* UTL_MATH::FirFilter
* Returns the value of TimeDomain filtered through Filter as a digital 
* convolutionar filter. The function assumes that TimeDomain is one cycle of a periodic signal.
* The result contains the same number of values as TimeDomain.
*
* UTL_MATH::FirFilter (single-site version)
*/
FloatS1D UTL_MATH::FirFilter(const FloatS1D& TimeDomain, const FloatS1D& Filter)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

    int timeDomainSize = TimeDomain.GetSize();
	int filterSize = Filter.GetSize();
	
	if (!msgFilter(timeDomainSize, filterSize, "UTL_MATH::FirFilter", NO_SITES))
	{
		return FloatS1D();
	}

	FloatS1D Result(timeDomainSize, 0);	
		
	const double       *signalFrom, *signalTo;
	const double       *filterFrom, *filterTo;
	double 			   *resultFrom, *resultTo;

   	if( UTL_SV_Helpers::GetPointers(TimeDomain, signalFrom, signalTo) &&
	    UTL_SV_Helpers::GetPointers(Filter, filterFrom, filterTo) &&
		UTL_SV_Helpers::GetPointers(Result, resultFrom, resultTo) )
    {		
		LTXC::Math::Convolution(signalFrom, signalTo, filterFrom, filterTo, resultFrom, resultTo, false);		
	}

	return Result;
}


/*
* stack using helper function for multi-site FirFilter function
*/

static void firFilter_m (UTL_MT_StackS& stack)
{
	const double       *signalFrom, *signalTo;
	const double       *filterFrom, *filterTo;
	double 			   *resultFrom, *resultTo;

	stack.PopConstFloat (signalFrom, signalTo);
	stack.PopConstFloat (filterFrom, filterTo);
	stack.PopFloat (resultFrom, resultTo);
	
	LTXC::Math::Convolution(signalFrom, signalTo, filterFrom, filterTo, resultFrom, resultTo, false);
}

/*
* UTL_MATH::FirFilter (multi-site version)
*/
FloatM1D UTL_MATH::FirFilter(const FloatM1D& TimeDomain, const FloatM1D& Filter)
{
	UTL_TRACE_BIFS_MSITE();

    int timeDomainSize = TimeDomain.GetSize();
	int filterSize = Filter.GetSize();

	for( SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		if (!msgFilter(timeDomainSize, filterSize, "UTL_MATH::FirFilter", *si1))
		{
			return FloatM1D();
		}
	}

	FloatM1D Result(timeDomainSize, 0);	

	UTL_MT_Stack stack;	
	stack.Push (TimeDomain);
	stack.Push (Filter);
	stack.Push (Result);		
	UTL_MT_Execute (firFilter_m, stack);     	

	return Result;
}
/*
* UTL_MATH::FirFilterOpen 
* Returns the value of TimeDomain filtered through Filter as a digital 
* convolutionar filter.The function assumes that TimeDomain is a pulse train 
* surrounded by zero-amplitude signal. The result contains the same number 
* of values as TimeDomain.
*
* UTL_MATH::FirFilterOpen (single-site version)
*/
FloatS1D UTL_MATH::FirFilterOpen(const FloatS1D& TimeDomain, const FloatS1D& Filter)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

    int timeDomainSize = TimeDomain.GetSize();
	int filterSize = Filter.GetSize();

	if (!msgFilter(timeDomainSize, filterSize, "UTL_MATH::FirFilterOpen", NO_SITES))
	{
		return FloatS1D();
	}

	FloatS1D Result(timeDomainSize + filterSize - 1, 0);	
		
	const double       *signalFrom, *signalTo;
	const double       *filterFrom, *filterTo;
	double 			   *resultFrom, *resultTo;

   	if( UTL_SV_Helpers::GetPointers(TimeDomain, signalFrom, signalTo) &&
	    UTL_SV_Helpers::GetPointers(Filter, filterFrom, filterTo) &&
		UTL_SV_Helpers::GetPointers(Result, resultFrom, resultTo) )
    {
		LTXC::Math::Convolution(signalFrom, signalTo, filterFrom, filterTo, 
								resultFrom, resultTo, true);
	}

	return Result;
}
/*
* stack using helper function for multi-site FirFilterOpen function
*/

static void firFilterOpen_m (UTL_MT_StackS& stack)
{
	const double       *signalFrom, *signalTo;
	const double       *filterFrom, *filterTo;
	double 			   *resultFrom, *resultTo;

	stack.PopConstFloat (signalFrom, signalTo);
	stack.PopConstFloat (filterFrom, filterTo);
	stack.PopFloat (resultFrom, resultTo);
    
	LTXC::Math::Convolution(signalFrom, signalTo, filterFrom, filterTo, 
							resultFrom, resultTo, true);

}

/*
* UTL_MATH::FirFilterOpen (multi-site version)
*/
FloatM1D UTL_MATH::FirFilterOpen(const FloatM1D& TimeDomain, const FloatM1D& Filter)
{
	UTL_TRACE_BIFS_MSITE();

    int timeDomainSize = TimeDomain.GetSize();
	int filterSize = Filter.GetSize();

	for( SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		if (!msgFilter(timeDomainSize, filterSize, "UTL_MATH::FirFilterOpen", *si1))
		{
			return FloatM1D();
		}
	}

	FloatM1D Result(timeDomainSize + filterSize - 1, 0);	

	UTL_MT_Stack stack;	
	stack.Push (TimeDomain);
	stack.Push (Filter);
	stack.Push (Result);		
	UTL_MT_Execute (firFilterOpen_m, stack);     	

	return Result;
}


/*
* UTL_MATH::Cpcm
* Returns the value of TimeDomain filtered through a digital filter
* approximating the C-message weighting plus PCM response. 
* The function is valid only for an 8kHz sampling rate. 
* The result contains the same number of values as TimeDomain.
*/

const double d_CPCM_filt[] =
    {
     0.003536,  0.005757,  0.001588, -0.001037, -0.001310,  0.000406,
    -0.005459,  0.004647,  0.000406,  0.007847,  0.004445, -0.004238,
    -0.004238, -0.015000, -0.069166, -0.076617, -0.067742, -0.222212, 
     0.437869,  0.438273, -0.219183, -0.074809, -0.077333, -0.070771,
    -0.011204, -0.004470,  0.004970,  0.007847,  0.000851,  0.004970, 
    -0.005459,  0.000992, -0.001189, -0.001037,  0.002587,  0.005485
    };

unsigned int D_CPCM_FILT_LEN = (sizeof (d_CPCM_filt) / sizeof (double));

/*
* UTL_MATH::Cpcm (single-site version)
*/

FloatS1D UTL_MATH::Cpcm(const FloatS1D& TimeDomain )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
		
	int timeDomainSize = TimeDomain.GetSize();		
	FloatS1D Result(timeDomainSize, 0);	
		
	const double       *signalFrom, *signalTo;
	const double       *filterFrom, *filterTo;
	double 			   *resultFrom, *resultTo;
	
	filterFrom = d_CPCM_filt;
	filterTo = d_CPCM_filt + D_CPCM_FILT_LEN;	

  	if( UTL_SV_Helpers::GetPointers(TimeDomain, signalFrom, signalTo) &&
		UTL_SV_Helpers::GetPointers(Result, resultFrom, resultTo) )
    {		
		LTXC::Math::Convolution(signalFrom, signalTo, filterFrom, filterTo, resultFrom, resultTo, false);		
	}

	return Result;	
}

/*
* stack using helper function for multi-site Cpcm function
*/

static void cpcm_m (UTL_MT_StackS& stack)
{
	const double       *signalFrom, *signalTo;
	const double       *filterFrom, *filterTo;
	double 			   *resultFrom, *resultTo;

	stack.PopConstFloat (signalFrom, signalTo);
	stack.PopFloat (resultFrom, resultTo);

	filterFrom = d_CPCM_filt;
	filterTo = d_CPCM_filt + D_CPCM_FILT_LEN;

	LTXC::Math::Convolution(signalFrom, signalTo, filterFrom, filterTo, resultFrom, resultTo, false);

}

/*
* UTL_MATH::Cpcm (multi-site version)
*/
FloatM1D UTL_MATH::Cpcm(const FloatM1D& TimeDomain)
{
	UTL_TRACE_BIFS_MSITE();

    int timeDomainSize = TimeDomain.GetSize();	

	FloatM1D Result(timeDomainSize, 0);	

	UTL_MT_Stack stack;	
	stack.Push (TimeDomain);
	stack.Push (Result);		
	UTL_MT_Execute (cpcm_m, stack);     	

	return Result;
}

/*
* UTL_MATH::Ppcm
* Returns the value of TimeDomain filtered through a digital filter
* approximating Psophometric weighting plus PCM response. 
* The function is valid only for an 8kHz sampling rate. 
* The result contains the same number of values as TimeDomain.
*/


const double d_PPCM_filt[] =
    {
     0.014085,  0.006692,  0.005272,  0.002256, -0.000321, -0.006631,
    -0.002372, -0.007357,  0.000365, -0.005158, -0.001924, -0.021737,
    -0.042505, -0.067184, -0.112970, -0.066976, -0.129639,  0.436405, 
     0.436415, -0.129639, -0.066976, -0.112970, -0.067184, -0.042495,
    -0.021737, -0.001924, -0.005934,  0.000345, -0.007755, -0.002500, 
    -0.006631, -0.000341,  0.002236,  0.005232,  0.006472,  0.015085
    };

unsigned int D_PPCM_FILT_LEN = (sizeof (d_PPCM_filt) / sizeof (double));

/*
* UTL_MATH::Ppcm (single-site version)
*/

FloatS1D UTL_MATH::Ppcm(const FloatS1D& TimeDomain )
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

	int timeDomainSize = TimeDomain.GetSize();
	FloatS1D Result(timeDomainSize, 0);	

	const double       *signalFrom, *signalTo;
	const double       *filterFrom, *filterTo;
	double 			   *resultFrom, *resultTo;

	filterFrom = d_PPCM_filt;
	filterTo = d_PPCM_filt + D_PPCM_FILT_LEN;	

	if( UTL_SV_Helpers::GetPointers(TimeDomain, signalFrom, signalTo) &&
		UTL_SV_Helpers::GetPointers(Result, resultFrom, resultTo) )
	{		
		LTXC::Math::Convolution(signalFrom, signalTo, filterFrom, filterTo, resultFrom, resultTo, false);		
	}
		
	return  Result;		
}

/*
* stack using helper function for multi-site Ppcm function
*/

static void ppcm_m (UTL_MT_StackS& stack)
{
	const double       *signalFrom, *signalTo;
	const double       *filterFrom, *filterTo;
	double 			   *resultFrom, *resultTo;

	stack.PopConstFloat (signalFrom, signalTo);
	stack.PopFloat (resultFrom, resultTo);

	filterFrom = d_PPCM_filt;
	filterTo = d_PPCM_filt + D_PPCM_FILT_LEN;
    
	LTXC::Math::Convolution(signalFrom, signalTo, filterFrom, filterTo, resultFrom, resultTo, false);
}

/*
* UTL_MATH::Ppcm (multi-site version)
*/
FloatM1D UTL_MATH::Ppcm(const FloatM1D& TimeDomain)
{
	UTL_TRACE_BIFS_MSITE();

    int timeDomainSize = TimeDomain.GetSize();	

	FloatM1D Result(timeDomainSize, 0);	

	UTL_MT_Stack stack;	
	stack.Push (TimeDomain);
	stack.Push (Result);		
	UTL_MT_Execute (ppcm_m, stack);     	

	return Result;
}
