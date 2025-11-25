// ****************************** Unison ***************************************
// ConvCorr.cpp
// Source for array routines for digital filtering, 
// integer array arithmetic routines, 
// array bounding routines. 
// 
// Originally called vector processor routines
// ****************************** Unison ***************************************

#include "Unison.h"
#include <MtStack.h>
#include "vector"
#include "UnisonErrors.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <math.h>
#include <complex>
#include "internal/Vp.h"


/*
* Shows an error message in case of invalid lengths and sizes
*/
		
bool static checkFuncParams(unsigned int inArray1Size, unsigned int Incr1, unsigned int Len1,
						 unsigned int inArray2Size, unsigned int Incr2, unsigned int Len2,
						 unsigned int outArraySize, unsigned int Incr3, unsigned int Len3,
		const StringS& funcName, SITE site)
{
	UTL_ErrorValueList values;
    bool ret = true;
    unsigned int lastIndex1 = (Len1 - 1)*Incr1;
	unsigned int lastIndex2 = (Len2 - 1)*Incr2;
	unsigned int lastIndex3 = (Len3 - 1)*Incr3;

    
    if (Incr1 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr1", UnsignedS(Incr1)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr1 must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }    
    if (Incr2 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr2", UnsignedS(Incr2)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr2 must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }    
	if (Incr3 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr3", UnsignedS(Incr3)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr3 must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }    

    if (Len1 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Len1", UnsignedS(Len1)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len1 must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }else
		if ( inArray1Size <= lastIndex1  )
		{	
			values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArray1Size)) );
			values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex1)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			funcName + " function - "
			"Last index value of the first array must be less than size of Array1", UTL_VOID,
			site, values, __FILE__, __LINE__);
			ret = false;
			values.clear();
		}

	if (Len2 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Len2", UnsignedS(Len2)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len2 must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }else
		if ( inArray2Size <= lastIndex2  )
		{	
			values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(inArray2Size)) );
			values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex2)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			funcName + " function - "
			"Last index value of the second array must be less than size of Array2", UTL_VOID,
			site, values, __FILE__, __LINE__);
			ret = false;
			values.clear();
		}


	if (Len3 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Len3", UnsignedS(Len3)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len3 must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }else
	if ( outArraySize <= lastIndex3 )
		{	
			values.push_back( UTL_ErrorValueInfo("outArraySize size", UnsignedS(outArraySize)) );
			values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex3)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			funcName + " function - "
			"Last index value of output array must be less than size of outArraySize", UTL_VOID,
			site, values, __FILE__, __LINE__);
			ret = false;
			values.clear();
		}    


	if ( Len1 != Len2 + Len3 - 1)
	{
		values.push_back( UTL_ErrorValueInfo("Len1", UnsignedS(Len1)) );
		values.push_back( UTL_ErrorValueInfo("Len2", UnsignedS(Len2)) );
		values.push_back( UTL_ErrorValueInfo("Len3", UnsignedS(Len3)) );
		
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
		funcName + " function - "
		"Len1 must be equal to sum of Len2 and Len3 minus one", UTL_VOID,
		site, values, __FILE__, __LINE__);
		return false;
		values.clear();
	}


	return ret;
}


/**
 * This procedure performs convolution between Array1 and
 * Array2 and places the result in OuptputArray.
 * Note: The three arrays involved are permitted to have
 * different length, where lengths must satisfy the requirement
 * Len1 = Len2 + Len3 -1
 *  
*/
void UTL_VP::Convolution(const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len1,
					const FloatS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len2,
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams(inArray1Size, Incr1, Len1,
						 inArray2Size, Incr2, Len2,
						 outArraySize, Incr3, Len3,
			"UTL_VP::Convolution", NO_SITES ))
    {	
    	return;
    }
   	
    const  double *inputFrom1, *inputTo1;
	const  double *inputFrom2, *inputTo2;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::Convolution(inputFrom1,Incr1,inputFrom2,Incr2,Len2,outFrom,Incr3,Len3);
   	}
	
}

/*
* stack using helper function for multi-site Convolution function
*/

static void conv_m (UTL_MT_StackS &stack)
{
	const double *inputFrom1, *inputTo1;
	const double *inputFrom2, *inputTo2;
	double *outputFrom, *outputTo;

	stack.PopConstFloat (inputFrom1, inputTo1);
	stack.PopConstFloat (inputFrom2, inputTo2);
	stack.PopFloat (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();	
	UnsignedS Incr3 = stack.PopUnsignedS ();	
	UnsignedS Len2 = stack.PopUnsignedS ();	
	UnsignedS Len3 = stack.PopUnsignedS ();	
	
	LTXC::Vp::Convolution(inputFrom1,Incr1,inputFrom2,Incr2,Len2,outputFrom,Incr3,Len3);
}
/*
*	Calculates the convolution of FloatM1D arrays
*/

void UTL_VP::Convolution(const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len1,
					const FloatM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams(inArray1Size, Incr1, Len1,
						 inArray2Size, Incr2, Len2,
						 outArraySize, Incr3, Len3,
			"UTL_VP::Convolution", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM Len2M(Len2);
	UnsignedM Len3M(Len3);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (Len2M);	
	stack.Push (Len3M);	
	UTL_MT_Execute (conv_m, stack);        		
}

/**
 * This procedure performs correlation between Array1 and
 * Array2 and places the result in OuptputArray.
 * Note: The three arrays involved are permitted to have
 * different length, where lengths must satisfy the requirement
 * Len1 = Len2 + Len3 -1
 *  
*/
void UTL_VP::Correlation(const FloatS1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len1,
					const FloatS1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len2,
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams(inArray1Size, Incr1, Len1,
						 inArray2Size, Incr2, Len2,
						 outArraySize, Incr3, Len3,
			"UTL_VP::Correlation", NO_SITES ))
    {	
    	return;
    }
   	
    const  double *inputFrom1, *inputTo1;
	const  double *inputFrom2, *inputTo2;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::Correlation(inputFrom1,Incr1,inputFrom2,Incr2,Len2,outFrom,Incr3,Len3);
   	}
	
}


/*
* stack using helper function for multi-site Correlation function
*/

static void corr_m (UTL_MT_StackS &stack)
{
	const double *inputFrom1, *inputTo1;
	const double *inputFrom2, *inputTo2;
	double *outputFrom, *outputTo;

	stack.PopConstFloat (inputFrom1, inputTo1);
	stack.PopConstFloat (inputFrom2, inputTo2);
	stack.PopFloat (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();	
	UnsignedS Incr3 = stack.PopUnsignedS ();	
	UnsignedS Len2 = stack.PopUnsignedS ();	
	UnsignedS Len3 = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::Correlation(inputFrom1,Incr1,inputFrom2,Incr2,Len2,outputFrom,Incr3,Len3);
}
/*
*	Calculates the correlation of two FloatM1D arrays and returns a FloatM value
*/

void UTL_VP::Correlation(const FloatM1D& Array1, const UnsignedS& Incr1, const UnsignedS& Len1,
					const FloatM1D& Array2, const UnsignedS& Incr2, const UnsignedS& Len2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len3)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams(inArray1Size, Incr1, Len1,
						 inArray2Size, Incr2, Len2,
						 outArraySize, Incr3, Len3,
			"UTL_VP::Correlation", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM Len2M(Len2);
	UnsignedM Len3M(Len3);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (Len2M);	
	stack.Push (Len3M);	
	UTL_MT_Execute (corr_m, stack);        		
}
