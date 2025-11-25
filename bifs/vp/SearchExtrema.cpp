// ****************************** Unison ***************************************
// SearchExtrema.cpp
// Source for vector processor search extrema functions
// ****************************** Unison ***************************************

#include <MtStack.h>
#include <math.h>
#include <complex>
#include "Checking.h"
#include "include/UTL_TracerExtensions.h"
#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "UnisonErrors.h"
#include "include/Profiler/ProfilerTimer.hxx"
#include "internal/Vp.h"
#include "internal/Vp.hxx"



/*
* Shows an error message in case of invalid length and sizes
*/

bool static checkFuncParams2(unsigned int inArray1Size, unsigned int Incr1, 
						 unsigned int inArray2Size, unsigned int Incr2,
						 unsigned int outArraySize, unsigned int Incr3, unsigned int Len,
		const StringS& funcName, SITE site)
{
	UTL_ErrorValueList values;
    bool ret = true;
    unsigned int lastIndex1 = (Len - 1)*Incr1;
	unsigned int lastIndex2 = (Len - 1)*Incr2;
	unsigned int lastIndex3 = (Len - 1)*Incr3;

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
    
    if (Len == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Len", UnsignedS(Len)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }else
	{
	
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
	}

	

	return ret;
}



/////////////////////////////////////////////////////////////////
///////////////////     Max    /////////////////////////////////
/////////////////////////////////////////////////////////////////

// The Max procedure returns scalar variable equal to the 
// largest value among the selected elements of <Array1>.

static void max_uim(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const unsigned int *arg_from, *arg_to;
	stack.PopConstUnsigned(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::Max(arg_from, Incr1, Len);
}

static void max_im(UTL_MT_StackS &stack)
{
    IntS& isc1 = stack.PopIntS();
	const int *arg_from, *arg_to;
	stack.PopConstInt(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::Max(arg_from, Incr1, Len);
}

static void max_fm(UTL_MT_StackS &stack)
{
    FloatS& isc1 = stack.PopFloatS();
	const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::Max(arg_from, Incr1, Len);
}

// Single site
UnsignedS UTL_VP::Max(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0, 0,Len, "UTL_VP::Max", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const unsigned int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::Max(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
IntS UTL_VP::Max(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::Max", NO_SITES))
		return 0;

	IntS sc1 = 0;
	const int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::Max(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
FloatS UTL_VP::Max(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::Max", NO_SITES))
		return 0;

	FloatS sc1 = 0;
	const double *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::Max(arg_from, Incr1, Len);
	}
	return sc1;
}

// Multi site
UnsignedM UTL_VP::Max(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::Max", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (max_uim, stack);
	return sc1;
}

// Multi site
IntM UTL_VP::Max(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	IntM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::Max", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (max_im, stack);
	return sc1;
}

// Multi site
FloatM UTL_VP::Max(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	FloatM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::Max", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (max_fm, stack);
	return sc1;
}

/////////////////////////////////////////////////////////////////
///////////////////     Min    /////////////////////////////////
/////////////////////////////////////////////////////////////////

// The Min procedure returns scalar variable equal to the 
// smallest value among the selected elements of <array 1>.

static void min_uim(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const unsigned int *arg_from, *arg_to;
	stack.PopConstUnsigned(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::Min(arg_from, Incr1, Len);
}

static void min_im(UTL_MT_StackS &stack)
{
    IntS& isc1 = stack.PopIntS();
	const int *arg_from, *arg_to;
	stack.PopConstInt(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::Min(arg_from, Incr1, Len);
}

static void min_fm(UTL_MT_StackS &stack)
{
    FloatS& isc1 = stack.PopFloatS();
	const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::Min(arg_from, Incr1, Len);
}

// Single site
UnsignedS UTL_VP::Min(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::Min", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const unsigned int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::Min(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
IntS UTL_VP::Min(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::Min", NO_SITES))
		return 0;

	IntS sc1 = 0;
	const int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::Min(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
FloatS UTL_VP::Min(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::Min", NO_SITES))
		return 0;

	FloatS sc1 = 0;
	const double *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::Min(arg_from, Incr1, Len);
	}
	return sc1;
}

// Multi site
UnsignedM UTL_VP::Min(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::Min", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (min_uim, stack);
	return sc1;
}

// Multi site
IntM UTL_VP::Min(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	IntM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::Min", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (min_im, stack);
	return sc1;
}

// Multi site
FloatM UTL_VP::Min(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	FloatM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::Min", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (min_fm, stack);
	return sc1;
}


/**
 * This procedure sets the designated elements of OuptputArray
 * array to the greater of the selected elements of Array1
 * or Array2 (element by element maximum).
 * 
*/

void UTL_VP::Max(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams2(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Max", NO_SITES ))
    {	
    	return;
    }
   	
    const  int *inputFrom1, *inputTo1;
	const  int *inputFrom2, *inputTo2;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::Max(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}
	
}
/*
*	single-site version of (unsigned) Max function
*/

void UTL_VP::Max(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams2(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Max", NO_SITES ))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom1, *inputTo1;
	const  unsigned int *inputFrom2, *inputTo2;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
		
    	LTXC::Vp::Max(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}
	
}

/*
*	single-site version of (double) Max function
*/

void UTL_VP::Max(const FloatS1D& Array1, const UnsignedS& Incr1,
					const FloatS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams2(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Max", NO_SITES ))
    {	
    	return;
    }
   	
    const double*inputFrom1, *inputTo1;
	const double*inputFrom2, *inputTo2;
    double*outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
		
    	LTXC::Vp::Max(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}	
}
/*
* stack using helper function for multi-site (int) Max function
*/

static void max_arri_m (UTL_MT_StackS& stack)
{
	const int *inputFrom1, *inputTo1;
	const int *inputFrom2, *inputTo2;
	int *outputFrom, *outputTo;

	stack.PopConstInt (inputFrom1, inputTo1);
	stack.PopConstInt (inputFrom2, inputTo2);
	stack.PopInt (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();	
	UnsignedS Incr3 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	


	LTXC::Vp::Max(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (int) Max function
*/

void UTL_VP::Max(const IntM1D& Array1, const UnsignedS& Incr1,
				   const IntM1D& Array2, const UnsignedS& Incr2,
				   IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();

	if (!checkFuncParams2(inArray1Size, Incr1,
		inArray2Size, Incr2,
		outArraySize, Incr3, Len,
		"UTL_VP::Max", NO_SITES ))
	{	
		return;
	}


	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (LenM);	
	UTL_MT_Execute (max_arri_m, stack);        		
}


/*
* stack using helper function for multi-site (unsigned int) Max function
*/

static void max_arrui_m (UTL_MT_StackS& stack)
{
	const unsigned int *inputFrom1, *inputTo1;
	const unsigned int *inputFrom2, *inputTo2;
	unsigned int *outputFrom, *outputTo;

	stack.PopConstUnsigned (inputFrom1, inputTo1);
	stack.PopConstUnsigned (inputFrom2, inputTo2);
	stack.PopUnsigned (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();	
	UnsignedS Incr3 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	


	LTXC::Vp::Max(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (unsigned int) Max function
*/

void UTL_VP::Max(const UnsignedM1D& Array1, const UnsignedS& Incr1,
				   const UnsignedM1D& Array2, const UnsignedS& Incr2,
				   UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();

	if (!checkFuncParams2(inArray1Size, Incr1,
		inArray2Size, Incr2,
		outArraySize, Incr3, Len,
		"UTL_VP::Max", NO_SITES ))
	{	
		return;
	}


	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (LenM);	
	UTL_MT_Execute (max_arrui_m, stack);        		
}

/*
* stack using helper function for multi-site (double) Max function
*/

static void max_arrf_m (UTL_MT_StackS& stack)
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
	UnsignedS Len = stack.PopUnsignedS ();	


	LTXC::Vp::Max(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (double) Max function
*/

void UTL_VP::Max(const FloatM1D& Array1, const UnsignedS& Incr1,
				   const FloatM1D& Array2, const UnsignedS& Incr2,
				   FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();

	if (!checkFuncParams2(inArray1Size, Incr1,
		inArray2Size, Incr2,
		outArraySize, Incr3, Len,
		"UTL_VP::Max", NO_SITES ))
	{	
		return;
	}


	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (LenM);	
	UTL_MT_Execute (max_arrf_m, stack);        		
}
/**
 * This procedure sets the designated elements of OuptputArray
 * array to the smaller of the selected elements of Array1
 * or Array2 (element by element maximum).
 * 
*/

void UTL_VP::Min(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams2(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Min", NO_SITES ))
    {	
    	return;
    }
   	
    const  int *inputFrom1, *inputTo1;
	const  int *inputFrom2, *inputTo2;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::Min(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}
	
}
/*
*	single-site version of (unsigned) Min function
*/

void UTL_VP::Min(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams2(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Min", NO_SITES ))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom1, *inputTo1;
	const  unsigned int *inputFrom2, *inputTo2;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
		
    	LTXC::Vp::Min(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}
	
}

/*
*	single-site version of (double) Min function
*/

void UTL_VP::Min(const FloatS1D& Array1, const UnsignedS& Incr1,
					const FloatS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams2(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Min", NO_SITES ))
    {	
    	return;
    }
   	
    const double*inputFrom1, *inputTo1;
	const double*inputFrom2, *inputTo2;
    double*outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
		
    	LTXC::Vp::Min(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}	
}

/*
* stack using helper function for multi-site (int) Min function
*/

static void min_arri_m (UTL_MT_StackS& stack)
{
	const int *inputFrom1, *inputTo1;
	const int *inputFrom2, *inputTo2;
	int *outputFrom, *outputTo;

	stack.PopConstInt (inputFrom1, inputTo1);
	stack.PopConstInt (inputFrom2, inputTo2);
	stack.PopInt (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();	
	UnsignedS Incr3 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::Min(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (int) Min function
*/

void UTL_VP::Min(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams2(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Min", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (LenM);	
	UTL_MT_Execute (min_arri_m, stack);        		
}


/*
* stack using helper function for multi-site (unsigned int) Min function
*/

static void min_arrui_m (UTL_MT_StackS& stack)
{
	const unsigned int *inputFrom1, *inputTo1;
	const unsigned int *inputFrom2, *inputTo2;
	unsigned int *outputFrom, *outputTo;

	stack.PopConstUnsigned (inputFrom1, inputTo1);
	stack.PopConstUnsigned (inputFrom2, inputTo2);
	stack.PopUnsigned (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();	
	UnsignedS Incr3 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::Min(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (unsigned int) Min function
*/

void UTL_VP::Min(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams2(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Min", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (LenM);	
	UTL_MT_Execute (min_arrui_m, stack);        		
}

/*
* stack using helper function for multi-site (double) Min function
*/

static void min_arrf_m (UTL_MT_StackS& stack)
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
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::Min(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (double) Min function
*/

void UTL_VP::Min(const FloatM1D& Array1, const UnsignedS& Incr1,
					const FloatM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkFuncParams2(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Min", NO_SITES ))
    {	
    	return;
    }
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM Incr3M(Incr3);
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);	
	stack.Push (Incr3M);	
	stack.Push (LenM);	
	UTL_MT_Execute (min_arrf_m, stack);        		
}




/////////////////////////////////////////////////////////////////
///////////////////     AbsMax    /////////////////////////////////
/////////////////////////////////////////////////////////////////

// The AbsMax procedure returns scalar variable equal to the 
// largest absolute value among the selected elements of <Array1>.

static void AbsMax_uim(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const unsigned int *arg_from, *arg_to;
	stack.PopConstUnsigned(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::AbsMax(arg_from, Incr1, Len);
}

static void AbsMax_im(UTL_MT_StackS &stack)
{
    IntS& isc1 = stack.PopIntS();
	const int *arg_from, *arg_to;
	stack.PopConstInt(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::AbsMax(arg_from, Incr1, Len);
}

static void AbsMax_fm(UTL_MT_StackS &stack)
{
    FloatS& isc1 = stack.PopFloatS();
	const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::AbsMax(arg_from, Incr1, Len);
}

// Single site
UnsignedS UTL_VP::AbsMax(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::AbsMax", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const unsigned int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::AbsMax(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
IntS UTL_VP::AbsMax(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::AbsMax", NO_SITES))
		return 0;

	IntS sc1 = 0;
	const int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::AbsMax(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
FloatS UTL_VP::AbsMax(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::AbsMax", NO_SITES))
		return 0;

	FloatS sc1 = 0;
	const double *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::AbsMax(arg_from, Incr1, Len);
	}
	return sc1;
}

// Multi site
UnsignedM UTL_VP::AbsMax(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::AbsMax", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (AbsMax_uim, stack);
	return sc1;
}

// Multi site
IntM UTL_VP::AbsMax(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	IntM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::AbsMax", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (AbsMax_im, stack);
	return sc1;
}

// Multi site
FloatM UTL_VP::AbsMax(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	FloatM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::AbsMax", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (AbsMax_fm, stack);
	return sc1;
}

/////////////////////////////////////////////////////////////////
///////////////////     AbsMin    /////////////////////////////////
/////////////////////////////////////////////////////////////////

// The AbsMin procedure returns scalar variable equal to the 
// smallest absolute value among the selected elements of <Array1>.

static void AbsMin_uim(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const unsigned int *arg_from, *arg_to;
	stack.PopConstUnsigned(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::AbsMin(arg_from, Incr1, Len);
}

static void AbsMin_im(UTL_MT_StackS &stack)
{
    IntS& isc1 = stack.PopIntS();
	const int *arg_from, *arg_to;
	stack.PopConstInt(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::AbsMin(arg_from, Incr1, Len);
}

static void AbsMin_fm(UTL_MT_StackS &stack)
{
    FloatS& isc1 = stack.PopFloatS();
	const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::AbsMin(arg_from, Incr1, Len);
}

// Single site
UnsignedS UTL_VP::AbsMin(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::AbsMin", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const unsigned int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::AbsMin(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
IntS UTL_VP::AbsMin(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::AbsMin", NO_SITES))
		return 0;

	IntS sc1 = 0;
	const int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::AbsMin(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
FloatS UTL_VP::AbsMin(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::AbsMin", NO_SITES))
		return 0;

	FloatS sc1 = 0;
	const double *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::AbsMin(arg_from, Incr1, Len);
	}
	return sc1;
}

// Multi site
UnsignedM UTL_VP::AbsMin(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::AbsMin", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (AbsMin_uim, stack);
	return sc1;
}

// Multi site
IntM UTL_VP::AbsMin(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	IntM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::AbsMin", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (AbsMin_im, stack);
	return sc1;
}

// Multi site
FloatM UTL_VP::AbsMin(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	FloatM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::AbsMin", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (AbsMin_fm, stack);
	return sc1;
}

/////////////////////////////////////////////////////////////////
///////////////////     IndexMax   /////////////////////////////////
/////////////////////////////////////////////////////////////////

// The IndexMax procedure returns scalar variable equal to the 
// array index of the largest element of <Array1>.

static void IndexMax_uim(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const unsigned int *arg_from, *arg_to;
	stack.PopConstUnsigned(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::IndexMax(arg_from, Incr1, Len);
}

static void IndexMax_im(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const int *arg_from, *arg_to;
	stack.PopConstInt(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::IndexMax(arg_from, Incr1, Len);
}

static void IndexMax_fm(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::IndexMax(arg_from, Incr1, Len);
}

// Single site
UnsignedS UTL_VP::IndexMax(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::IndexMax", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const unsigned int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::IndexMax(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
UnsignedS UTL_VP::IndexMax(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::IndexMax", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::IndexMax(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
UnsignedS UTL_VP::IndexMax(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::IndexMax", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const double *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::IndexMax(arg_from, Incr1, Len);
	}
	return sc1;
}

// Multi site
UnsignedM UTL_VP::IndexMax(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::IndexMax", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (IndexMax_uim, stack);
	return sc1;
}

// Multi site
UnsignedM UTL_VP::IndexMax(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::IndexMax", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (IndexMax_im, stack);
	return sc1;
}

// Multi site
UnsignedM UTL_VP::IndexMax(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::IndexMax", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (IndexMax_fm, stack);
	return sc1;
}

/////////////////////////////////////////////////////////////////
///////////////////     IndexMin   /////////////////////////////////
/////////////////////////////////////////////////////////////////

// The IndexMax procedure returns scalar variable equal to 
// the array index of the smallest element of <Array1>.

static void IndexMin_uim(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const unsigned int *arg_from, *arg_to;
	stack.PopConstUnsigned(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::IndexMin(arg_from, Incr1, Len);
}

static void IndexMin_im(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const int *arg_from, *arg_to;
	stack.PopConstInt(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::IndexMin(arg_from, Incr1, Len);
}

static void IndexMin_fm(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::IndexMin(arg_from, Incr1, Len);
}

// Single site
UnsignedS UTL_VP::IndexMin(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::IndexMin", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const unsigned int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::IndexMin(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
UnsignedS UTL_VP::IndexMin(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::IndexMin", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::IndexMin(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
UnsignedS UTL_VP::IndexMin(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::IndexMin", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const double *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::IndexMin(arg_from, Incr1, Len);
	}
	return sc1;
}

// Multi site
UnsignedM UTL_VP::IndexMin(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::IndexMin", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (IndexMin_uim, stack);
	return sc1;
}

// Multi site
UnsignedM UTL_VP::IndexMin(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::IndexMin", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (IndexMin_im, stack);
	return sc1;
}

// Multi site
UnsignedM UTL_VP::IndexMin(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::IndexMin", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (IndexMin_fm, stack);
	return sc1;
}

/////////////////////////////////////////////////////////////////
///////////////////     IndexAbsMax   /////////////////////////////////
/////////////////////////////////////////////////////////////////

// The IndexAbsMax procedure returns scalar variable equal to the array 
// index of the selected elements of <Array1> with the largest absolute value.

static void IndexAbsMax_uim(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const unsigned int *arg_from, *arg_to;
	stack.PopConstUnsigned(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::IndexAbsMax(arg_from, Incr1, Len);
}

static void IndexAbsMax_im(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const int *arg_from, *arg_to;
	stack.PopConstInt(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::IndexAbsMax(arg_from, Incr1, Len);
}

static void IndexAbsMax_fm(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::IndexAbsMax(arg_from, Incr1, Len);
}

// Single site
UnsignedS UTL_VP::IndexAbsMax(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::IndexAbsMax", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const unsigned int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::IndexAbsMax(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
UnsignedS UTL_VP::IndexAbsMax(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::IndexAbsMax", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::IndexAbsMax(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
UnsignedS UTL_VP::IndexAbsMax(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::IndexAbsMax", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const double *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::IndexAbsMax(arg_from, Incr1, Len);
	}
	return sc1;
}

// Multi site
UnsignedM UTL_VP::IndexAbsMax(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::IndexAbsMax", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (IndexAbsMax_uim, stack);
	return sc1;
}

// Multi site
UnsignedM UTL_VP::IndexAbsMax(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::IndexAbsMax", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (IndexAbsMax_im, stack);
	return sc1;
}

// Multi site
UnsignedM UTL_VP::IndexAbsMax(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::IndexAbsMax", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (IndexAbsMax_fm, stack);
	return sc1;
}

/////////////////////////////////////////////////////////////////
///////////////////     IndexAbsMin   /////////////////////////////////
/////////////////////////////////////////////////////////////////

// The IndexAbsMin procedure returns scalar variable equal to the array index 
// of the selected elements of <Array1> with the smallest absolute value.

static void IndexAbsMin_uim(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const unsigned int *arg_from, *arg_to;
	stack.PopConstUnsigned(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::IndexAbsMin(arg_from, Incr1, Len);
}

static void IndexAbsMin_im(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const int *arg_from, *arg_to;
	stack.PopConstInt(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::IndexAbsMin(arg_from, Incr1, Len);
}

static void IndexAbsMin_fm(UTL_MT_StackS &stack)
{
    UnsignedS& isc1 = stack.PopUnsignedS();
	const double *arg_from, *arg_to;
	stack.PopConstFloat(arg_from, arg_to);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();

	isc1 = LTXC::Vp::IndexAbsMin(arg_from, Incr1, Len);
}

// Single site
UnsignedS UTL_VP::IndexAbsMin(const UnsignedS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::IndexAbsMin", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const unsigned int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::IndexAbsMin(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
UnsignedS UTL_VP::IndexAbsMin(const IntS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::IndexAbsMin", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const int *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::IndexAbsMin(arg_from, Incr1, Len);
	}
	return sc1;
}

// Single site
UnsignedS UTL_VP::IndexAbsMin(const FloatS1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(Array1.GetSize(), -1,-1, Incr1, 0,0, Len, "UTL_VP::IndexAbsMin", NO_SITES))
		return 0;

	UnsignedS sc1 = 0;
	const double *arg_from, *arg_to;
	if (UTL_SV_Helpers::GetPointers(Array1, arg_from, arg_to))
	{
		sc1 = LTXC::Vp::IndexAbsMin(arg_from, Incr1, Len);
	}
	return sc1;
}

// Multi site
UnsignedM UTL_VP::IndexAbsMin(const UnsignedM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::IndexAbsMin", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (IndexAbsMin_uim, stack);
	return sc1;
}

// Multi site
UnsignedM UTL_VP::IndexAbsMin(const IntM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::IndexAbsMin", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (IndexAbsMin_im, stack);
	return sc1;
}

// Multi site
UnsignedM UTL_VP::IndexAbsMin(const FloatM1D& Array1, const UnsignedS Incr1, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	UnsignedM sc1(0);

	unsigned int inArraySize = Array1.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize, -1, -1, Incr1, 0, 0, Len, "UTL_VP::IndexAbsMin", NO_SITES))
		return sc1;

   	UTL_MT_Stack stack;
    stack.Push (sc1);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (IndexAbsMin_fm, stack);
	return sc1;
}


