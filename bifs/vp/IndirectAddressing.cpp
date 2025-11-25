// ****************************** Unison ***************************************
// IndirectAddressing.cpp
// Source for vector processor indirect addressing functions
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

/**
 * This procedure will select elements to be loaded into
 * Array3 from corresponding elements in Array1, based
 * on the value of elements in Array2. If the element of
 * Array2 is nonzero, then the corresponding element of
 * Array1 will be loaded into the next unloaded element of
 * Array3. If the value of the Array2 element is 0,
 * then Array3 will remain unchanged, and its pointer
 * un-incremented. Len is the number of elements of Array2
 * to search for nonzero  values.
*/

void UTL_VP::Compress(const IntS1D& Array1, const UnsignedS& Incr1,
					const IntS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Compress", NO_SITES ))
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
    	LTXC::Vp::Compress(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}
	
}

/*
*	single-site version of (unsigned) Compress function
*/

void UTL_VP::Compress(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Compress", NO_SITES ))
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
		
    	LTXC::Vp::Compress(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}
	
}
/*
*	single-site version of (double) Compress function
*/
void UTL_VP::Compress(const FloatS1D& Array1, const UnsignedS& Incr1,
					const FloatS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Compress", NO_SITES ))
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
    	LTXC::Vp::Compress(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
   	}
	
}



/*
* stack using helper function for multi-site (int) Compress function
*/

static void compress_im (UTL_MT_StackS &stack)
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
	
	
	LTXC::Vp::Compress(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (int) Compress function
*/

void UTL_VP::Compress(const IntM1D& Array1, const UnsignedS& Incr1,
					const IntM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Compress", NO_SITES ))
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
	UTL_MT_Execute (compress_im, stack);        		
}


/*
* stack using helper function for multi-site (unsigned int) Compress function
*/

static void compress_uim (UTL_MT_StackS &stack)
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
	
	
	LTXC::Vp::Compress(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (unsigned int) Compress function
*/

void UTL_VP::Compress(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Compress", NO_SITES ))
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
	UTL_MT_Execute (compress_uim, stack);        		
}

/*
* stack using helper function for multi-site (double) Compress function
*/

static void compress_dm (UTL_MT_StackS &stack)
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
	
	
	LTXC::Vp::Compress(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (double) Compress function
*/

void UTL_VP::Compress(const FloatM1D& Array1, const UnsignedS& Incr1,
					const FloatM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Incr3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int inArray2Size = Array2.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!LTXC::Vp::checkArithmFuncParams(inArray1Size, Incr1,
						 inArray2Size, Incr2,
						 outArraySize, Incr3, Len,
			"UTL_VP::Compress", NO_SITES ))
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
	UTL_MT_Execute (compress_dm, stack);        		
}



/////////////////////////////////////////////////////////////////
////////////////////// Gather  //////////////////////////////////
/////////////////////////////////////////////////////////////////

// Performes an indirect addressing or table lookup. Values of <Array1> 
// become index offsets to <table_array> for insertion into <Array2>.
// Array2[n] = table_array[Array1[n] + 1]
static void gather_uim(UTL_MT_StackS &stack)
{
	const unsigned int *arg1_from, *arg1_to;
	const unsigned int *arg2_from, *arg2_to;
	unsigned int *result_from, *result_to;

	stack.PopConstUnsigned(arg1_from, arg1_to);
	stack.PopConstUnsigned(arg2_from, arg2_to);
    const UnsignedS incr1 = stack.PopConstUnsignedS();
	stack.PopUnsigned(result_from, result_to);
    const UnsignedS incr2 = stack.PopConstUnsignedS();
    const UnsignedS len = stack.PopConstUnsignedS();

	int iIndex = LTXC::Vp::Gather(arg1_from, arg1_to - arg1_from, arg2_from, incr1, result_from, incr2, len);
	if (iIndex > -1)
	{
		UTL_ErrorValueList values;
		values.push_back( UTL_ErrorValueInfo("Index of table array", IntS(iIndex)) );
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
		"UTL_VP::Gather function - "
		"the array index attempted to go beyond the length of TableArray", UTL_VOID,
		stack.GetSite(), values, __FILE__, __LINE__);
	}
}

static void gather_im(UTL_MT_StackS &stack)
{
	const int *arg1_from, *arg1_to;
	const unsigned int *arg2_from, *arg2_to;
	int *result_from, *result_to;

	stack.PopConstInt(arg1_from, arg1_to);
	stack.PopConstUnsigned(arg2_from, arg2_to);
	const UnsignedS incr1 = stack.PopConstUnsignedS();
	stack.PopInt(result_from, result_to);
	const UnsignedS incr2 = stack.PopConstUnsignedS();
	const UnsignedS len = stack.PopConstUnsignedS();

	int iIndex = LTXC::Vp::Gather(arg1_from, arg1_to - arg1_from, arg2_from, incr1, result_from, incr2, len);
	if (iIndex > -1)
	{
		UTL_ErrorValueList values;
		values.push_back( UTL_ErrorValueInfo("Index of table array", IntS(iIndex)) );
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
		"UTL_VP::Gather function - "
		"the array index attempted to go beyond the length of TableArray", UTL_VOID,
		stack.GetSite(), values, __FILE__, __LINE__);
	}
}

static void gather_fm(UTL_MT_StackS &stack)
{
	const double *arg1_from, *arg1_to;
	const unsigned int *arg2_from, *arg2_to;
	double *result_from, *result_to;

	stack.PopConstFloat(arg1_from, arg1_to);
	stack.PopConstUnsigned(arg2_from, arg2_to);
	const UnsignedS incr1 = stack.PopConstUnsignedS();
	stack.PopFloat(result_from, result_to);
	const UnsignedS incr2 = stack.PopConstUnsignedS();
	const UnsignedS len = stack.PopConstUnsignedS();

	int iIndex = LTXC::Vp::Gather(arg1_from, arg1_to - arg1_from, arg2_from, incr1, result_from, incr2, len);
	if (iIndex > -1)
	{
		UTL_ErrorValueList values;
		values.push_back( UTL_ErrorValueInfo("Index of table array", IntS(iIndex)) );
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
		"UTL_VP::Gather function - "
		"the array index attempted to go beyond the length of TableArray", UTL_VOID,
		stack.GetSite(), values, __FILE__, __LINE__);
	}
}

// Single site
void UTL_VP::Gather(const UnsignedS1D& TableArray, const UnsignedS1D& Array1, 
					  const UnsignedS Incr1, UnsignedS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(TableArray.GetSize(), Array1.GetSize(), Array2.GetSize(), 1, Incr1, Incr2, Len, "UTL_VP::Gather", NO_SITES))
		return;

	const unsigned int *arg1_from, *arg1_to;
	const unsigned int *arg2_from, *arg2_to;
	unsigned int *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(TableArray, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array1, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array2, result_from, result_to))
	{
		int iIndex = LTXC::Vp::Gather(arg1_from, arg1_to - arg1_from, arg2_from, Incr1, result_from, Incr2, Len);
		if (iIndex > -1)
		{
			UTL_ErrorValueList values;
			values.push_back( UTL_ErrorValueInfo("Index of table array", IntS(iIndex)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			"UTL_VP::Gather function - "
			"the array index attempted to go beyond the length of TableArray", UTL_VOID,
			NO_SITES, values, __FILE__, __LINE__);
		}
	}
}

// Single site
void UTL_VP::Gather(const IntS1D& TableArray, const UnsignedS1D& Array1, 
					  const UnsignedS Incr1, IntS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(TableArray.GetSize(), Array1.GetSize(), Array2.GetSize(), 1, Incr1, Incr2, Len, "UTL_VP::Gather", NO_SITES))
		return;

	const int *arg1_from, *arg1_to;
	const unsigned int *arg2_from, *arg2_to;
	int *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(TableArray, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array1, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array2, result_from, result_to))
	{
		int iIndex = LTXC::Vp::Gather(arg1_from, arg1_to - arg1_from, arg2_from, Incr1, result_from, Incr2, Len);
		if (iIndex > -1)
		{
			UTL_ErrorValueList values;
			values.push_back( UTL_ErrorValueInfo("Index of table array", IntS(iIndex)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			"UTL_VP::Gather function - "
			"the array index attempted to go beyond the length of TableArray", UTL_VOID,
			NO_SITES, values, __FILE__, __LINE__);
		}
	}
}

// Single site
void UTL_VP::Gather(const FloatS1D& TableArray, const UnsignedS1D& Array1, 
					  const UnsignedS Incr1, FloatS1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_SSITE();

	if (!LTXC::Vp::checkFuncParams(TableArray.GetSize(), Array1.GetSize(), Array2.GetSize(), 1, Incr1, Incr2, Len, "UTL_VP::Gather", NO_SITES))
		return;

	const double *arg1_from, *arg1_to;
	const unsigned int *arg2_from, *arg2_to;
	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(TableArray, arg1_from, arg1_to) &&
		UTL_SV_Helpers::GetPointers(Array1, arg2_from, arg2_to) &&
		UTL_SV_Helpers::GetPointers(Array2, result_from, result_to))
	{
		int iIndex = LTXC::Vp::Gather(arg1_from, arg1_to - arg1_from, arg2_from, Incr1, result_from, Incr2, Len);
		if (iIndex > -1)
		{
			UTL_ErrorValueList values;
			values.push_back( UTL_ErrorValueInfo("Index of table array", IntS(iIndex)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			"UTL_VP::Gather function - "
			"the array index attempted to go beyond the length of TableArray", UTL_VOID,
			NO_SITES, values, __FILE__, __LINE__);
		}
	}
}

// Multi site
void UTL_VP::Gather(const UnsignedM1D& TableArray, const UnsignedM1D& Array1, 
					  const UnsignedS Incr1, UnsignedM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		if (!LTXC::Vp::checkFuncParams(TableArray.GetSize(), Array1.GetSize(), Array2.GetSize(), 1, 
							 Incr1, Incr2, Len, "UTL_VP::Gather", *si))
			return;
	}    
	UTL_MT_Stack stack;
	stack.Push (TableArray);
	stack.Push (Array1);
	stack.Push (Incr1);
	stack.Push (Array2);
	stack.Push (Incr2);
	stack.Push (Len);
	UTL_MT_Execute (gather_uim, stack);
}

// Multi site
void UTL_VP::Gather(const IntM1D& TableArray, const UnsignedM1D& Array1, 
					  const UnsignedS Incr1, IntM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		if (!LTXC::Vp::checkFuncParams(TableArray.GetSize(), Array1.GetSize(), Array2.GetSize(), 1, 
							 Incr1, Incr2, Len, "UTL_VP::Gather", *si))
			return;
	}    
	UTL_MT_Stack stack;
	stack.Push (TableArray);
	stack.Push (Array1);
	stack.Push (Incr1);
	stack.Push (Array2);
	stack.Push (Incr2);
	stack.Push (Len);
	UTL_MT_Execute (gather_im, stack);
}

// Multi site
void UTL_VP::Gather(const FloatM1D& TableArray, const UnsignedM1D& Array1, 
					  const UnsignedS Incr1, FloatM1DRef Array2, const UnsignedS Incr2, const UnsignedS Len)
{
	UTL_TRACE_BIFS_MSITE();
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		if (!LTXC::Vp::checkFuncParams(TableArray.GetSize(), Array1.GetSize(), Array2.GetSize(), 1, 
							 Incr1, Incr2, Len, "UTL_VP::Gather", *si))
			return;
	}    
	UTL_MT_Stack stack;
	stack.Push (TableArray);
	stack.Push (Array1);
	stack.Push (Incr1);
	stack.Push (Array2);
	stack.Push (Incr2);
	stack.Push (Len);
	UTL_MT_Execute (gather_fm, stack);
}

/////////////////////////////////////////////////////////////////
////////////////////// Scatter  //////////////////////////////////
/////////////////////////////////////////////////////////////////

/*
* Shows an error message in case of invalid length and indices
*/
bool static checkScatterFuncParams(unsigned int inArray1Size, unsigned int Incr1, 
						 const UnsignedS1D& Array2, unsigned int Incr2,
						 unsigned int outArraySize, unsigned int Len, const StringS& funcName, SITE site)
{
	UTL_ErrorValueList values;
    bool ret = true;

	unsigned int indArraySize = Array2.GetSize();

    unsigned int lastIndex1 = (Len - 1)*Incr1;	
	unsigned int lastIndIndex = (Len - 1)*Incr2;	
	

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

    if (Len == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Len", UnsignedS(Len)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }
	else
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

		if ( indArraySize <= lastIndIndex  )
		{	
			values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(indArraySize)) );
			values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndIndex)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			funcName + " function - "
			"Last index value of the Array2 array must be less than size of Array2", UTL_VOID,
			site, values, __FILE__, __LINE__);
			ret = false;
			values.clear();
			// return, because checking below (outArraySize <= Array2[i]) will be fault.
			return ret;  
		}
                if (ret)
                {
                    unsigned int i = 0;
                    for( unsigned int k = 0; k < Len; k++, i += Incr2)
                    {
                            if( outArraySize <= Array2[i] )
                            {
                                    values.push_back( UTL_ErrorValueInfo("Array3 size", UnsignedS(outArraySize)) );
                                    values.push_back( UTL_ErrorValueInfo("Index", UnsignedS(Array2[i])) );				
                                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    funcName + " function - "
                                    "The index value from the Array2 must be less than size of Array3", UTL_VOID,
                                    site, values, __FILE__, __LINE__);
                                    ret = false;
                                    values.clear();				
                            }
                    }
                }
	}

	return ret;
}

/**
 * This routine uses an array of integers Array2 to assign
 * values form Array1 for insertion into Array3.
 * Array3[Array2[n]]=Array1
*/


void UTL_VP::Scatter(const IntS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Len)
{	
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkScatterFuncParams(inArray1Size, Incr1,
						 Array2, Incr2,
						 outArraySize, Len, "UTL_VP::Scatter", NO_SITES ))
    {	
    	return;
    }


    const  int *inputFrom1, *inputTo1;
	const unsigned int *indFrom, *indTo;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, indFrom, indTo) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::Scatter(inputFrom1,Incr1,indFrom,Incr2,outFrom,Len);
   	}
	
}

/*
*	single-site version of (unsigned) Scatter function
*/

void UTL_VP::Scatter(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkScatterFuncParams(inArray1Size, Incr1,
						 Array2, Incr2,
						 outArraySize, Len, "UTL_VP::Scatter", NO_SITES ))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom1, *inputTo1;
	const unsigned int *indFrom, *indTo;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, indFrom, indTo) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::Scatter(inputFrom1,Incr1,indFrom,Incr2,outFrom,Len);
   	}
	
}
/*
*	single-site version of (double) Scatter function
*/

void UTL_VP::Scatter(const FloatS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Len)
{	
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkScatterFuncParams(inArray1Size, Incr1,
						 Array2, Incr2,
						 outArraySize, Len, "UTL_VP::Scatter", NO_SITES ))
    {	
    	return;
    }
   	
    const double *inputFrom1, *inputTo1;
	const unsigned int *indFrom, *indTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, indFrom, indTo) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::Scatter(inputFrom1,Incr1,indFrom,Incr2,outFrom,Len);
   	}
	
}

/*
* stack using helper function for multi-site (int) Scatter function
*/

static void scatter_im (UTL_MT_StackS &stack)
{
	const int *inputFrom1, *inputTo1;
	const unsigned int *indFrom, *indTo;
	int *outputFrom, *outputTo;

	stack.PopConstInt (inputFrom1, inputTo1);
	stack.PopConstUnsigned (indFrom, indTo);
	stack.PopInt (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	

	LTXC::Vp::Scatter(inputFrom1, Incr1, indFrom, Incr2, outputFrom, Len);
		
}

/*
*	multi-site version of (int) Scatter function
*/

void UTL_VP::Scatter(const IntM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int outArraySize = Array3.GetSize();

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		if (!checkScatterFuncParams(inArray1Size, Incr1,
							 Array2[*si1], Incr2,
							 outArraySize, Len, "UTL_VP::Scatter", NO_SITES ))
		{	
			return;
		}

	}
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);	
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	
	UTL_MT_Execute (scatter_im, stack);        		
}

/*
* stack using helper function for multi-site (unsigned int) Scatter function
*/

static void scatter_uim (UTL_MT_StackS &stack)
{
	const unsigned int *inputFrom1, *inputTo1;
	const unsigned int *indFrom, *indTo;
	unsigned int *outputFrom, *outputTo;

	stack.PopConstUnsigned (inputFrom1, inputTo1);
	stack.PopConstUnsigned (indFrom, indTo);
	stack.PopUnsigned (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	

	LTXC::Vp::Scatter(inputFrom1, Incr1, indFrom, Incr2, outputFrom, Len);
		
}

/*
*	multi-site version of (unsigned int) Scatter function
*/

void UTL_VP::Scatter(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int outArraySize = Array3.GetSize();

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		if (!checkScatterFuncParams(inArray1Size, Incr1,
							 Array2[*si1], Incr2,
							 outArraySize, Len, "UTL_VP::Scatter", NO_SITES ))
		{	
			return;
		}

	}
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);	
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	
	UTL_MT_Execute (scatter_uim, stack);        		
}

/*
* stack using helper function for multi-site (double) Scatter function
*/

static void scatter_dm (UTL_MT_StackS &stack)
{
	const double *inputFrom1, *inputTo1;
	const unsigned int *indFrom, *indTo;
	double *outputFrom, *outputTo;

	stack.PopConstFloat (inputFrom1, inputTo1);
	stack.PopConstUnsigned (indFrom, indTo);
	stack.PopFloat (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	

	LTXC::Vp::Scatter(inputFrom1, Incr1, indFrom, Incr2, outputFrom, Len);
		
}

/*
*	multi-site version of (double) Scatter function
*/

void UTL_VP::Scatter(const FloatM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int outArraySize = Array3.GetSize();

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		if (!checkScatterFuncParams(inArray1Size, Incr1,
							 Array2[*si1], Incr2,
							 outArraySize, Len, "UTL_VP::Scatter", NO_SITES ))
		{	
			return;
		}

	}
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);	
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	
	UTL_MT_Execute (scatter_dm, stack);        		
}


/**
 * This routine uses an array of integers Array2 to assign
 * values form Array1 for insertion into Array3.
 * Array3[Array2[n]]=Array1
*/

void UTL_VP::ScatteredAdd(const IntS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      IntS1DRef Array3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkScatterFuncParams(inArray1Size, Incr1,
						 Array2, Incr2,
						 outArraySize, Len, "UTL_VP::ScatteredAdd", NO_SITES ))
    {	
    	return;
    }
   	
    const  int *inputFrom1, *inputTo1;
	const unsigned int *indFrom, *indTo;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, indFrom, indTo) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::ScatteredAdd(inputFrom1,Incr1,indFrom,Incr2,outFrom,Len);
   	}
	
}

/*
*	single-site version of (unsigned) ScatteredAdd function
*/

void UTL_VP::ScatteredAdd(const UnsignedS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      UnsignedS1DRef Array3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkScatterFuncParams(inArray1Size, Incr1,
						 Array2, Incr2,
						 outArraySize, Len, "UTL_VP::ScatteredAdd", NO_SITES ))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom1, *inputTo1;
	const unsigned int *indFrom, *indTo;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, indFrom, indTo) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::ScatteredAdd(inputFrom1,Incr1,indFrom,Incr2,outFrom,Len);
   	}
	
}
/*
*	single-site version of (double) ScatteredAdd function
*/
void UTL_VP::ScatteredAdd(const FloatS1D& Array1, const UnsignedS& Incr1,
					const UnsignedS1D& Array2, const UnsignedS& Incr2, 
					      FloatS1DRef Array3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArray1Size = Array1.GetSize();
	unsigned int outArraySize = Array3.GetSize();
	
	if (!checkScatterFuncParams(inArray1Size, Incr1,
						 Array2, Incr2,
						 outArraySize, Len, "UTL_VP::ScatteredAdd", NO_SITES ))
    {	
    	return;
    }
   	
    const double *inputFrom1, *inputTo1;
	const unsigned int *indFrom, *indTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
		 UTL_SV_Helpers::GetPointers(Array2, indFrom, indTo) && 
   	   UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::ScatteredAdd(inputFrom1,Incr1,indFrom,Incr2,outFrom,Len);
   	}
	
}

/*
* stack using helper function for multi-site (int) ScatteredAdd function
*/

static void scattered_add_im (UTL_MT_StackS &stack)
{
	const int *inputFrom1, *inputTo1;
	const unsigned int *indFrom, *indTo;
	int *outputFrom, *outputTo;

	stack.PopConstInt (inputFrom1, inputTo1);
	stack.PopConstUnsigned (indFrom, indTo);
	stack.PopInt (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	

	LTXC::Vp::ScatteredAdd(inputFrom1, Incr1, indFrom, Incr2, outputFrom, Len);
		
}

/*
*	multi-site version of (int) ScatteredAdd function
*/

void UTL_VP::ScatteredAdd(const IntM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      IntM1DRef Array3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int outArraySize = Array3.GetSize();

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		if (!checkScatterFuncParams(inArray1Size, Incr1,
							 Array2[*si1], Incr2,
							 outArraySize, Len, "UTL_VP::ScatteredAdd", NO_SITES ))
		{	
			return;
		}

	}
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);	
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	
	UTL_MT_Execute (scattered_add_im, stack);        		
}

/*
* stack using helper function for multi-site (unsigned int) ScatteredAdd function
*/

static void scattered_add_uim (UTL_MT_StackS &stack)
{
	const unsigned int *inputFrom1, *inputTo1;
	const unsigned int *indFrom, *indTo;
	unsigned int *outputFrom, *outputTo;

	stack.PopConstUnsigned (inputFrom1, inputTo1);
	stack.PopConstUnsigned (indFrom, indTo);
	stack.PopUnsigned (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	

	LTXC::Vp::ScatteredAdd(inputFrom1, Incr1, indFrom, Incr2, outputFrom, Len);
		
}

/*
*	multi-site version of (unsigned int) ScatteredAdd function
*/

void UTL_VP::ScatteredAdd(const UnsignedM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      UnsignedM1DRef Array3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int outArraySize = Array3.GetSize();

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		if (!checkScatterFuncParams(inArray1Size, Incr1,
							 Array2[*si1], Incr2,
							 outArraySize, Len, "UTL_VP::ScatteredAdd", NO_SITES ))
		{	
			return;
		}

	}
   	    

	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);	
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	
	UTL_MT_Execute (scattered_add_uim, stack);        		
}

/*
* stack using helper function for multi-site (double) ScatteredAdd function
*/

static void scattered_add_dm (UTL_MT_StackS &stack)
{
	const double *inputFrom1, *inputTo1;
	const unsigned int *indFrom, *indTo;
	double *outputFrom, *outputTo;

	stack.PopConstFloat (inputFrom1, inputTo1);
	stack.PopConstUnsigned (indFrom, indTo);
	stack.PopFloat (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();		
	UnsignedS Len = stack.PopUnsignedS ();	

	LTXC::Vp::ScatteredAdd(inputFrom1, Incr1, indFrom, Incr2, outputFrom, Len);
		
}

/*
*	multi-site version of (double) ScatteredAdd function
*/

void UTL_VP::ScatteredAdd(const FloatM1D& Array1, const UnsignedS& Incr1,
					const UnsignedM1D& Array2, const UnsignedS& Incr2,
					      FloatM1DRef Array3, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArray1Size = Array1.GetSize();
	unsigned int outArraySize = Array3.GetSize();

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{	
		if (!checkScatterFuncParams(inArray1Size, Incr1,
							 Array2[*si1], Incr2,
							 outArraySize, Len, "UTL_VP::ScatteredAdd", NO_SITES ))
		{	
			return;
		}

	}
	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);	
	UnsignedM LenM(Len);
	UTL_MT_Stack stack;	
	stack.Push (Array1);
	stack.Push (Array2);
	stack.Push (Array3);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	
	UTL_MT_Execute (scattered_add_dm, stack);        		
}


//----------------------------------------
//Vector Processing Index function
//----------------------------------------

bool static check3_ArrayParams(
		unsigned int ArrSize1,unsigned int ArrSize2,
		unsigned int ArrSize3,const UnsignedS& Incr2,const UnsignedS& Incr3,
		const UnsignedS& Len,const StringS& funcName)
{
	UTL_ErrorValueList values;
    bool ret = true;
    for (int i = 0; i < 6; i++)
    {
    	StringS  st;
    	bool fail = false;
    	if (i == 0 && !ArrSize1)
    	  {  st = "Array1 size"; fail = true;}
    	else if (i == 1 && !ArrSize2)
    	  {  st = "Array2 size"; fail = true;}
    	else if (i == 2 && !ArrSize3)
    	  {  st = "Array3 size"; fail = true;}
    	else if (i == 3 && !Incr2)
    	  {  st = "Incr2 size"; fail = true;}
    	else if (i == 4 && !Incr3)
    	  {  st = "Incr3 size"; fail = true;}
    	else if (i == 5 && !Len)
    	  {  st = "Len size"; fail = true;}
    	if (fail)
    	{
    	    values.push_back( UTL_ErrorValueInfo(st, UnsignedS(0)) );
    	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
    	    funcName + " function - "
    	    + st + " cannot be zero", UTL_VOID,
    	    NO_SITES, values, __FILE__, __LINE__);
    	    ret = false;
    	}
    }
    if (ret == false)
    	return false;

   	UnsignedS lastIndex2 = (Len - 1)*Incr2;
   	UnsignedS lastIndex3 = (Len - 1)*Incr3;
	if ( ArrSize2 <= lastIndex2)
	{
	    values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(ArrSize2)) );
	    values.push_back( UTL_ErrorValueInfo("Lastindex2",  lastIndex2) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array2 size must be greater of Lastindex2 value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( ArrSize3 <= lastIndex3)
	{
	    values.push_back( UTL_ErrorValueInfo("Array3 size", UnsignedS(ArrSize3)) );
	    values.push_back( UTL_ErrorValueInfo("Lastindex3",  lastIndex3) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array3 size must be greater of Lastindex3 value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}

void static showIndexMsg(int err)
{
	if (err != 0)
	{
		UTL_ErrorValueList values;
		values.push_back( UTL_ErrorValueInfo("Index of Array2", IntS(err)) );
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
		"UTL_VP::Index function - "
		"Array2 index attempted to go beyond the length of Array1", UTL_VOID,
		NO_SITES, values, __FILE__, __LINE__);
	}
}

void UTL_VP::Index(const FloatS1D& Array1,const FloatS1D& Array2,const UnsignedS& Incr2,
		FloatS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();

	if (!check3_ArrayParams(ArraySize1,ArraySize2,ArraySize3,Incr2,Incr3,Len,"UTL_VP::Index"))
    {	
    	return;
    }
   	
    const double *inputFrom1, *inputTo1;
    const double *inputFrom2, *inputTo2;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
         UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	     UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	int err = LTXC::Vp::Index(inputFrom1,inputTo1-inputFrom1,inputFrom2,Incr2,outFrom,Incr3,Len);
    	showIndexMsg(err);
   	}
}


//
// stack using helper function for multi-site Merge function 
//
static void index_f_m(UTL_MT_StackS &stack)
{
    const double *inputFrom1, *inputTo1;
	stack.PopConstFloat(inputFrom1, inputTo1);
    const double *inputFrom2, *inputTo2;
	stack.PopConstFloat(inputFrom2, inputTo2);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	int err = LTXC::Vp::Index(inputFrom1,inputTo1-inputFrom1,inputFrom2,Incr2,outFrom,Incr3,Len);
	showIndexMsg(err);
}



void UTL_VP::Index(const FloatM1D& Array1,const FloatM1D& Array2,const UnsignedS& Incr2,
		FloatM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();
	if (!check3_ArrayParams(ArraySize1,ArraySize2,ArraySize3,Incr2,Incr3,Len,"UTL_VP::Index"))
    {	
    	return;
    }

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Array3);
    stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (index_f_m, stack);
}

void UTL_VP::Index(const IntS1D& Array1,const FloatS1D& Array2,const UnsignedS& Incr2,
		IntS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();

	if (!check3_ArrayParams(ArraySize1,ArraySize2,ArraySize3,Incr2,Incr3,Len,"UTL_VP::Index"))
    {	
    	return;
    }
   	
    const int *inputFrom1, *inputTo1;
    const double *inputFrom2, *inputTo2;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
         UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	     UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	int err = LTXC::Vp::Index(inputFrom1,inputTo1-inputFrom1,inputFrom2,Incr2,outFrom,Incr3,Len);
    	showIndexMsg(err);
   	}
}

//
// stack using helper function for multi-site Merge function 
//
static void index_i_m(UTL_MT_StackS &stack)
{
    const int *inputFrom1, *inputTo1;
	stack.PopConstInt(inputFrom1, inputTo1);
    const double *inputFrom2, *inputTo2;
	stack.PopConstFloat(inputFrom2, inputTo2);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	int err = LTXC::Vp::Index(inputFrom1,inputTo1-inputFrom1,inputFrom2,Incr2,outFrom,Incr3,Len);
	showIndexMsg(err);
}


void UTL_VP::Index(const IntM1D& Array1,const FloatM1D& Array2,const UnsignedS& Incr2,
		IntM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();
	if (!check3_ArrayParams(ArraySize1,ArraySize2,ArraySize3,Incr2,Incr3,Len,"UTL_VP::Index"))
    {	
    	return;
    }

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Array3);
    stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (index_i_m, stack);

}

void UTL_VP::Index(const UnsignedS1D& Array1,const FloatS1D& Array2,const UnsignedS& Incr2,
		UnsignedS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();

	if (!check3_ArrayParams(ArraySize1,ArraySize2,ArraySize3,Incr2,Incr3,Len,"UTL_VP::Index"))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom1, *inputTo1;
    const double *inputFrom2, *inputTo2;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
         UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	     UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	int err = LTXC::Vp::Index(inputFrom1,inputTo1-inputFrom1,inputFrom2,Incr2,outFrom,Incr3,Len);
    	showIndexMsg(err);
   	}
}

//
// stack using helper function for multi-site Merge function 
//
static void index_u_m(UTL_MT_StackS &stack)
{
    const unsigned int *inputFrom1, *inputTo1;
	stack.PopConstUnsigned(inputFrom1, inputTo1);
    const double *inputFrom2, *inputTo2;
	stack.PopConstFloat(inputFrom2, inputTo2);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    unsigned int  *outFrom, *outTo;
	stack.PopUnsigned(outFrom, outTo);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	int err = LTXC::Vp::Index(inputFrom1,inputTo1-inputFrom1,inputFrom2,Incr2,outFrom,Incr3,Len);
	showIndexMsg(err);
}


void UTL_VP::Index(const UnsignedM1D& Array1,const FloatM1D& Array2,const UnsignedS& Incr2,
		UnsignedM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();
	if (!check3_ArrayParams(ArraySize1,ArraySize2,ArraySize3,Incr2,Incr3,Len,"UTL_VP::Index"))
    {	
    	return;
    }

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Array3);
    stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (index_u_m, stack);
}




//----------------------------------------
//Vector Processing Merge function
//----------------------------------------


bool static checkMergeParams(
		unsigned int ArrSize1,unsigned int ArrSize2,
		unsigned int ArrSize3,unsigned int ArrSize4,
		const UnsignedS& Incr1,const UnsignedS& Incr2,const UnsignedS& Incr3,
		const UnsignedS& Incr4,const UnsignedS& Len)
{
	UTL_ErrorValueList values;
    bool ret = true;
    const StringS funcName("UTL_VP::Merge");

    for (int i = 0; i < 9; i++)
    {
    	StringS  st;
    	bool fail = false;
    	if (i == 0 && !ArrSize1)
    	  {  st = "Array1 size"; fail = true;}
    	else if (i == 1 && !ArrSize2)
    	  {  st = "Array2 size"; fail = true;}
    	else if (i == 2 && !ArrSize3)
    	  {  st = "Array3 size"; fail = true;}
    	else if (i == 3 && !ArrSize4)
    	  {  st = "Array4 size"; fail = true;}
    	else if (i == 4 && !Incr1)
    	  {  st = "Incr1 size"; fail = true;}
    	else if (i == 5 && !Incr2)
    	  {  st = "Incr2 size"; fail = true;}
    	else if (i == 6 && !Incr3)
    	  {  st = "Incr3 size"; fail = true;}
    	else if (i == 7 && !Incr4)
    	  {  st = "Incr4 size"; fail = true;}
    	else if (i == 8 && !Len)
    	  {  st = "Len size"; fail = true;}
    	if (fail)
    	{
    	    values.push_back( UTL_ErrorValueInfo(st, UnsignedS(0)) );
    	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
    	    funcName + " function - "
    	    + st + " cannot be zero", UTL_VOID,
    	    NO_SITES, values, __FILE__, __LINE__);
    	    ret = false;
    	}
    }
    if (ret == false)
    	return false;

   	UnsignedS lastIndex1 = (Len - 1)*Incr1;
   	UnsignedS lastIndex2 = (Len - 1)*Incr2;
   	UnsignedS lastIndex3 = (Len - 1)*Incr3;
   	UnsignedS lastIndex4 = (Len - 1)*Incr4;
	if ( ArrSize1 <= lastIndex1 )
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(ArrSize1)) );
	    values.push_back( UTL_ErrorValueInfo("Lastindex1", UnsignedS(lastIndex1)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array1 size must be greater of Lastindex1 value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( ArrSize2 <= lastIndex2)
	{
	    values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(ArrSize2)) );
	    values.push_back( UTL_ErrorValueInfo("Lastindex2",  lastIndex2) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array2 size must be greater of Lastindex2 value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( ArrSize3 <= lastIndex3)
	{
	    values.push_back( UTL_ErrorValueInfo("Array3 size", UnsignedS(ArrSize3)) );
	    values.push_back( UTL_ErrorValueInfo("Lastindex3",  lastIndex3) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array3 size must be greater of Lastindex3 value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( ArrSize4 <= lastIndex4)
	{
	    values.push_back( UTL_ErrorValueInfo("Array4 size", UnsignedS(ArrSize4)) );
	    values.push_back( UTL_ErrorValueInfo("Lastindex4",  lastIndex4) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array4 size must be greater of Lastindex4 value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}


void UTL_VP::Merge(const FloatS1D& Array1,const UnsignedS& Incr1,const FloatS1D& Array2,const UnsignedS& Incr2,
		const FloatS1D& Array3,const UnsignedS& Incr3,FloatS1DRef Array4,const UnsignedS& Incr4,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();
	unsigned int ArraySize4 = Array4.GetSize();

	if (!checkMergeParams(ArraySize1,ArraySize2,ArraySize3,ArraySize4,Incr1,Incr2,Incr3,Incr4,Len))
    {	
    	return;
    }
   	
    const double *inputFrom1, *inputTo1;
    const double *inputFrom2, *inputTo2;
    const double *inputFrom3, *inputTo3;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
         UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
    	 UTL_SV_Helpers::GetPointers(Array3, inputFrom3, inputTo3) && 
   	     UTL_SV_Helpers::GetPointers(Array4, outFrom, outTo) )
   	{
    	LTXC::Vp::Merge(inputFrom1,Incr1,inputFrom2,Incr2,inputFrom3,Incr3,outFrom,Incr4,Len);
   	}
}

void UTL_VP::Merge(const IntS1D& Array1,const UnsignedS& Incr1,const IntS1D& Array2,const UnsignedS& Incr2,
		const IntS1D& Array3,const UnsignedS& Incr3,IntS1DRef Array4,const UnsignedS& Incr4,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();
	unsigned int ArraySize4 = Array4.GetSize();

	if (!checkMergeParams(ArraySize1,ArraySize2,ArraySize3,ArraySize4,Incr1,Incr2,Incr3,Incr4,Len))
    {	
    	return;
    }
   	
    const int *inputFrom1, *inputTo1;
    const int *inputFrom2, *inputTo2;
    const int *inputFrom3, *inputTo3;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
         UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
    	 UTL_SV_Helpers::GetPointers(Array3, inputFrom3, inputTo3) && 
   	     UTL_SV_Helpers::GetPointers(Array4, outFrom, outTo) )
   	{
    	LTXC::Vp::Merge(inputFrom1,Incr1,inputFrom2,Incr2,inputFrom3,Incr3,outFrom,Incr4,Len);
   	}
}

//
// stack using helper function for multi-site Merge function 
//
static void merge_f_m(UTL_MT_StackS &stack)
{
    const double *inputFrom1, *inputTo1;
	stack.PopConstFloat(inputFrom1, inputTo1);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const double *inputFrom2, *inputTo2;
	stack.PopConstFloat(inputFrom2, inputTo2);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const double *inputFrom3, *inputTo3;
	stack.PopConstFloat(inputFrom3, inputTo3);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr4 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	LTXC::Vp::Merge(inputFrom1,Incr1,inputFrom2,Incr2,inputFrom3,Incr3,outFrom,Incr4,Len);
}


void UTL_VP::Merge(const FloatM1D& Array1,const UnsignedS& Incr1,const FloatM1D& Array2,const UnsignedS& Incr2,
		const FloatM1D& Array3,const UnsignedS& Incr3,FloatM1DRef Array4,const UnsignedS& Incr4,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();
	unsigned int ArraySize4 = Array4.GetSize();
	if (!checkMergeParams(ArraySize1,ArraySize2,ArraySize3,ArraySize4,Incr1,Incr2,Incr3,Incr4,Len))
    {	
    	return;
    }

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Array3);
    stack.Push (Incr3);
    stack.Push (Array4);
    stack.Push (Incr4);
    stack.Push (Len);
	UTL_MT_Execute (merge_f_m, stack);
}

static void merge_i_m(UTL_MT_StackS &stack)
{
    const int *inputFrom1, *inputTo1;
	stack.PopConstInt(inputFrom1, inputTo1);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const int *inputFrom2, *inputTo2;
	stack.PopConstInt(inputFrom2, inputTo2);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const int *inputFrom3, *inputTo3;
	stack.PopConstInt(inputFrom3, inputTo3);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
    const UnsignedS Incr4 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	LTXC::Vp::Merge(inputFrom1,Incr1,inputFrom2,Incr2,inputFrom3,Incr3,outFrom,Incr4,Len);
}

void UTL_VP::Merge(const IntM1D& Array1,const UnsignedS& Incr1,const IntM1D& Array2,const UnsignedS& Incr2,
		const IntM1D& Array3,const UnsignedS& Incr3,IntM1DRef Array4,const UnsignedS& Incr4,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();
	unsigned int ArraySize4 = Array4.GetSize();
	if (!checkMergeParams(ArraySize1,ArraySize2,ArraySize3,ArraySize4,Incr1,Incr2,Incr3,Incr4,Len))
    {	
    	return;
    }

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Array3);
    stack.Push (Incr3);
    stack.Push (Array4);
    stack.Push (Incr4);
    stack.Push (Len);
	UTL_MT_Execute (merge_i_m, stack);
}


//----------------------------------------
//Vector Processing TableLookup function
//----------------------------------------
void UTL_VP::TableLookup(const FloatS1D& Array1,const FloatS1D& Array2,const FloatS& Gain,const FloatS& Offset,const UnsignedS& Incr2,
		FloatS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();

	if (!check3_ArrayParams(ArraySize1,ArraySize2,ArraySize3,Incr2,Incr3,Len,"UTL_VP::TableLookup"))
    {	
    	return;
    }
   	
    const double *inputFrom1, *inputTo1;
    const double *inputFrom2, *inputTo2;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
         UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	     UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::TableLookup(inputFrom1,inputTo1-inputFrom1,inputFrom2,Gain,Offset,Incr2,outFrom,Incr3,Len);
   	}
}


//
// stack using helper function for multi-site Merge function 
//
static void tablelookup_f_m(UTL_MT_StackS &stack)
{
    const double *inputFrom1, *inputTo1;
	stack.PopConstFloat(inputFrom1, inputTo1);
    const double *inputFrom2, *inputTo2;
	stack.PopConstFloat(inputFrom2, inputTo2);
    const FloatS Gain = stack.PopConstFloatS();
    const FloatS Offset = stack.PopConstFloatS();
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	LTXC::Vp::TableLookup(inputFrom1,inputTo1-inputFrom1,inputFrom2,Gain,Offset,Incr2,outFrom,Incr3,Len);
}


void UTL_VP::TableLookup(const FloatM1D& Array1,const FloatM1D& Array2,const FloatS& Gain,const FloatS& Offset,const UnsignedS& Incr2,
		FloatM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();
	if (!check3_ArrayParams(ArraySize1,ArraySize2,ArraySize3,Incr2,Incr3,Len,"UTL_VP::TableLookup"))
    {	
    	return;
    }
   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Array2);
    stack.Push (Gain);
    stack.Push (Offset);
    stack.Push (Incr2);
    stack.Push (Array3);
    stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (tablelookup_f_m, stack);
}

void UTL_VP::TableLookup(const IntS1D& Array1,const IntS1D& Array2,const IntS& Gain,const IntS& Offset,const UnsignedS& Incr2,
		IntS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();

	if (!check3_ArrayParams(ArraySize1,ArraySize2,ArraySize3,Incr2,Incr3,Len,"UTL_VP::TableLookup"))
    {	
    	return;
    }
   	
    const int *inputFrom1, *inputTo1;
    const int *inputFrom2, *inputTo2;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
         UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	     UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::TableLookup(inputFrom1,inputTo1-inputFrom1,inputFrom2,Gain,Offset,Incr2,outFrom,Incr3,Len);
   	}
	
}


static void tablelookup_i_m(UTL_MT_StackS &stack)
{
    const int *inputFrom1, *inputTo1;
	stack.PopConstInt(inputFrom1, inputTo1);
    const int *inputFrom2, *inputTo2;
	stack.PopConstInt(inputFrom2, inputTo2);
    const IntS Gain = stack.PopConstIntS();
    const IntS Offset = stack.PopConstIntS();
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	LTXC::Vp::TableLookup(inputFrom1,inputTo1-inputFrom1,inputFrom2,Gain,Offset,Incr2,outFrom,Incr3,Len);
}


void UTL_VP::TableLookup(const IntM1D& Array1,const IntM1D& Array2,const IntS& Gain,const IntS& Offset,const UnsignedS& Incr2,
		IntM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();
	if (!check3_ArrayParams(ArraySize1,ArraySize2,ArraySize3,Incr2,Incr3,Len,"UTL_VP::TableLookup"))
    {	
    	return;
    }
   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Array2);
    stack.Push (Gain);
    stack.Push (Offset);
    stack.Push (Incr2);
    stack.Push (Array3);
    stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (tablelookup_i_m, stack);
}

void UTL_VP::TableLookup(const UnsignedS1D& Array1,const UnsignedS1D& Array2,const UnsignedS& Gain,const UnsignedS& Offset,const UnsignedS& Incr2,
		UnsignedS1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();

	if (!check3_ArrayParams(ArraySize1,ArraySize2,ArraySize3,Incr2,Incr3,Len,"UTL_VP::TableLookup"))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom1, *inputTo1;
    const unsigned int *inputFrom2, *inputTo2;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom1, inputTo1) && 
         UTL_SV_Helpers::GetPointers(Array2, inputFrom2, inputTo2) && 
   	     UTL_SV_Helpers::GetPointers(Array3, outFrom, outTo) )
   	{
    	LTXC::Vp::TableLookup(inputFrom1,inputTo1-inputFrom1,inputFrom2,Gain,Offset,Incr2,outFrom,Incr3,Len);
   	}
	
}

static void tablelookup_u_m(UTL_MT_StackS &stack)
{
    const unsigned int *inputFrom1, *inputTo1;
	stack.PopConstUnsigned(inputFrom1, inputTo1);
    const unsigned int *inputFrom2, *inputTo2;
	stack.PopConstUnsigned(inputFrom2, inputTo2);
    const UnsignedS Gain = stack.PopConstUnsignedS();
    const UnsignedS Offset = stack.PopConstUnsignedS();
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    unsigned int  *outFrom, *outTo;
	stack.PopUnsigned(outFrom, outTo);
    const UnsignedS Incr3 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	LTXC::Vp::TableLookup(inputFrom1,inputTo1-inputFrom1,inputFrom2,Gain,Offset,Incr2,outFrom,Incr3,Len);
}


void UTL_VP::TableLookup(const UnsignedM1D& Array1,const UnsignedM1D& Array2,const UnsignedS& Gain,const UnsignedS& Offset,const UnsignedS& Incr2,
		UnsignedM1DRef Array3,const UnsignedS& Incr3,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	unsigned int ArraySize2 = Array2.GetSize();
	unsigned int ArraySize3 = Array3.GetSize();
	if (!check3_ArrayParams(ArraySize1,ArraySize2,ArraySize3,Incr2,Incr3,Len,"UTL_VP::TableLookup"))
    {	
    	return;
    }
   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Array2);
    stack.Push (Gain);
    stack.Push (Offset);
    stack.Push (Incr2);
    stack.Push (Array3);
    stack.Push (Incr3);
    stack.Push (Len);
	UTL_MT_Execute (tablelookup_u_m, stack);
}

