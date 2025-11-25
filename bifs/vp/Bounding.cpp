// ****************************** Unison ***************************************
// Bounding.cpp
// Source for vector processor arrray bounding functions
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

/*
* Shows an error message if not all elements of Array2 positive
*/
template < class T, class U >
bool checkPositParams( const T* pAr, unsigned int size, const StringS& funcName, SITE site)
{
	UTL_ErrorValueList values;
    bool ret = true;

	for( unsigned int i = 0; i < size; i++, ++pAr)
	{
		if(*pAr < 0)
		{
			values.push_back( UTL_ErrorValueInfo("Array2 element", U(*pAr)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			funcName + " function - "
			"All elements of Array2 shoould be positive", UTL_VOID,
			site, values, __FILE__, __LINE__);
			ret = false;
			break;
		}
	}
	return ret;
        
}

/**
* This procedure sets designated elements of OuptputArray to
* the smaller of the absolute values of the selected element of Array1
* or Array2, with the sign of the element of Array1.
* The procedures output is the input Array1 limited to the bipolar
* bounds specified in Array1.
*/

void UTL_VP::Bound(const IntS1D& Array1, const UnsignedS& Incr1,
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
		"UTL_VP::Bound", NO_SITES ))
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
		if( !checkPositParams<int, IntS>(inputFrom2, inArray2Size, "UTL_VP::Bound", NO_SITES) )
			return;

		LTXC::Vp::Bound(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
	}
}

/*
*	single-site version of (double) Bound function
*/
void UTL_VP::Bound(const FloatS1D& Array1, const UnsignedS& Incr1,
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
		"UTL_VP::Bound", NO_SITES ))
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
		if( !checkPositParams<double, FloatS>(inputFrom2, inArray2Size, "UTL_VP::Bound", NO_SITES) )
			return;

		LTXC::Vp::Bound(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
	}	
}
/*
* stack using helper function for multi-site (int) Bound function
*/

static void bnd_im (UTL_MT_StackS &stack)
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


	LTXC::Vp::Bound(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (int) Bound function
*/

void UTL_VP::Bound(const IntM1D& Array1, const UnsignedS& Incr1,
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
							   "UTL_VP::Bound", NO_SITES ) ) 
	{
		return;
	}
	const int *inputFrom2,*inputTo2;
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		UTL_SV_Helpers::GetPointers(Array2[*si1], inputFrom2, inputTo2);
		if( !checkPositParams<int, IntS>(inputFrom2, inputTo2 - inputFrom2, "UTL_VP::Bound", *si1) )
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

	UTL_MT_Execute (bnd_im, stack);        		
}

/*
* stack using helper function for multi-site (double) Bound function
*/

static void bnd_dm (UTL_MT_StackS &stack)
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

	LTXC::Vp::Bound(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (double) Bound function
*/

void UTL_VP::Bound(const FloatM1D& Array1, const UnsignedS& Incr1,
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
							   "UTL_VP::Bound", NO_SITES )  ) 
	{
		return;
	}
	const double *inputFrom2,*inputTo2;
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		UTL_SV_Helpers::GetPointers(Array2[*si1], inputFrom2, inputTo2);
		if( !checkPositParams<double, FloatS>(inputFrom2, inputTo2 - inputFrom2, "UTL_VP::Bound", *si1) )
			return;
	}

//	if( !checkPositParams<double, FloatS>(inputFrom2, inputTo2 - inputFrom2, "UTL_VP::Bound", stack.GetSite()) )
//		return;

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

	UTL_MT_Execute (bnd_dm, stack);        		
}
/**
* This procedure sets designated elements of OuptputArray to
* the larger of the absolute values of the selected element of Array1
* or Array2, with the sign of the element of Array1.
* The procedures output is the input Array1 limited to the
* outside of the bipolar bounds specified in Array1.
*/
void UTL_VP::InverseBound(const IntS1D& Array1, const UnsignedS& Incr1,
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
							   "UTL_VP::InverseBound", NO_SITES ) ) 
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
		if( !checkPositParams<int, IntS>(inputFrom2, inArray2Size, "UTL_VP::Bound", NO_SITES) )
			return;

		LTXC::Vp::InverseBound(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
	}

}
/*
*	single-site version of (double) InverseBound function
*/
void UTL_VP::InverseBound(const FloatS1D& Array1, const UnsignedS& Incr1,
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
							   "UTL_VP::iBound", NO_SITES ) ) 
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

		if( !checkPositParams<double, FloatS>(inputFrom2, inArray2Size, "UTL_VP::Bound", NO_SITES) )
			return;

		LTXC::Vp::InverseBound(inputFrom1,Incr1,inputFrom2,Incr2,outFrom,Incr3,Len);
	}	
}
/*
* stack using helper function for multi-site (int) InverseBound function
*/

static void ibnd_im (UTL_MT_StackS &stack)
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

	LTXC::Vp::InverseBound(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (int) InverseBound function
*/

void UTL_VP::InverseBound(const IntM1D& Array1, const UnsignedS& Incr1,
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
							   "UTL_VP::InverseBound", NO_SITES )) 
	{
		return;
	}

	const int *inputFrom2,*inputTo2;
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		UTL_SV_Helpers::GetPointers(Array2[*si1], inputFrom2, inputTo2);
		if( !checkPositParams<int, IntS>(inputFrom2, inputTo2 - inputFrom2, "UTL_VP::InverseBound", *si1) )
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

	UTL_MT_Execute (ibnd_im, stack);        		
}


/*
* stack using helper function for multi-site (double) InverseBound function
*/

static void ibnd_dm (UTL_MT_StackS &stack)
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



	LTXC::Vp::InverseBound(inputFrom1,Incr1,inputFrom2,Incr2,outputFrom,Incr3,Len);
}

/*
*	multi-site version of (double) Bound function
*/

void UTL_VP::InverseBound(const FloatM1D& Array1, const UnsignedS& Incr1,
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
							   "UTL_VP::InverseBound", NO_SITES ) ) 
	{
		return;
	}
	const double *inputFrom2,*inputTo2;
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		UTL_SV_Helpers::GetPointers(Array2[*si1], inputFrom2, inputTo2);
		if( !checkPositParams<double, FloatS>(inputFrom2, inputTo2 - inputFrom2, "UTL_VP::InverseBound", *si1) )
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

	UTL_MT_Execute (ibnd_dm, stack);        		
}

/*
* Shows an error message in case of invalid length and indices
*/
bool static check2FuncParams(unsigned int inArray1Size, unsigned int Incr1, 
						 unsigned int outArraySize, unsigned int Incr2, unsigned int Len,
		const StringS& funcName, SITE site)
{
	UTL_ErrorValueList values;
    bool ret = true;
    unsigned int lastIndex1 = (Len - 1)*Incr1;
	unsigned int lastIndex2 = (Len - 1)*Incr2;	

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

	
		
		if ( outArraySize <= lastIndex2 )
		{	
			values.push_back( UTL_ErrorValueInfo("outArraySize size", UnsignedS(outArraySize)) );
			values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex2)) );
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


/**
 * This procedure sets the designated slots of OuptputArray
 * array to the selected value of Array1, lower-bounded by
 * the value of scl.
 **/

void UTL_VP::SMax(const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,					
					      IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!check2FuncParams(inArraySize, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::SMax", NO_SITES ))
    {	
    	return;
    }
   	
    const  int *inputFrom, *inputTo;	
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 		 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::SMax(Scl, inputFrom,Incr1,outFrom,Incr2,Len);
   	}
	
}

/*
*	single-site version of (unsigned) SMax function
*/

void UTL_VP::SMax(const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,					
					      UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!check2FuncParams(inArraySize, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::SMax", NO_SITES ))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom, *inputTo;	
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 		 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::SMax(Scl, inputFrom,Incr1,outFrom,Incr2,Len);
   	}
	
}

/*
*	single-site version of (double) SMax function
*/

void UTL_VP::SMax(const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,					
					      FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!check2FuncParams(inArraySize, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::SMax", NO_SITES ))
    {	
    	return;
    }
   	
    const double *inputFrom, *inputTo;	
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 		 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::SMax(Scl, inputFrom,Incr1,outFrom,Incr2,Len);
   	}
	
}
/*
* stack using helper function for multi-site (int) SMax function
*/

static void smax_im (UTL_MT_StackS &stack)
{
	const int *inputFrom, *inputTo;	
	int *outputFrom, *outputTo;

	IntS Scl = stack.PopIntS ();		
	stack.PopConstInt (inputFrom, inputTo);	
	stack.PopInt (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();			
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::SMax(Scl,inputFrom, Incr1, outputFrom, Incr2, Len);
}

/*
*	multi-site version of (int) SMax function
*/

void UTL_VP::SMax(const IntS& Scl, const IntM1D& Array1, const UnsignedS& Incr1,					
					      IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!check2FuncParams(inArraySize, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::SMax", NO_SITES ))
    {	
    	return;
    }
   	    
	IntM SclM(Scl);
	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM LenM(Len);

	UTL_MT_Stack stack;	
	stack.Push (SclM);	
	stack.Push (Array1);	
	stack.Push (Array2);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	

	UTL_MT_Execute (smax_im, stack);        		
}

/*
* stack using helper function for multi-site (unsigned int) SMax function
*/

static void smax_uim (UTL_MT_StackS &stack)
{
	const unsigned int *inputFrom, *inputTo;	
	unsigned int *outputFrom, *outputTo;

	UnsignedS Scl = stack.PopUnsignedS ();		
	stack.PopConstUnsigned (inputFrom, inputTo);	
	stack.PopUnsigned (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();			
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::SMax(Scl,inputFrom, Incr1, outputFrom, Incr2, Len);
}

/*
*	multi-site version of (unsigned int) SMax function
*/

void UTL_VP::SMax(const UnsignedS& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,					
					      UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!check2FuncParams(inArraySize, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::SMax", NO_SITES ))
    {	
    	return;
    }
   	    
	UnsignedM SclM(Scl);
	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM LenM(Len);

	UTL_MT_Stack stack;	
	stack.Push (SclM);	
	stack.Push (Array1);	
	stack.Push (Array2);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	

	UTL_MT_Execute (smax_uim, stack);        		
}
/*
* stack using helper function for multi-site (double) SMax function
*/

static void smax_dm (UTL_MT_StackS &stack)
{
	const double *inputFrom, *inputTo;	
	double *outputFrom, *outputTo;

	FloatS Scl = stack.PopFloatS ();		
	stack.PopConstFloat (inputFrom, inputTo);	
	stack.PopFloat (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();			
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::SMax(Scl,inputFrom, Incr1, outputFrom, Incr2, Len);
}

/*
*	multi-site version of (double) SMax function
*/

void UTL_VP::SMax(const FloatS& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,					
					      FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!check2FuncParams(inArraySize, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::SMax", NO_SITES ))
    {	
    	return;
    }
   	    
	FloatM SclM(Scl);
	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM LenM(Len);

	UTL_MT_Stack stack;	
	stack.Push (SclM);	
	stack.Push (Array1);	
	stack.Push (Array2);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	

	UTL_MT_Execute (smax_dm, stack);        		
}
/**
 * This procedure sets the designated slots of OuptputArray
 * array to the selected value of Array1, upper-bounded by
 * the value of scl.
 **/

void UTL_VP::SMin(const IntS& Scl, const IntS1D& Array1, const UnsignedS& Incr1,					
					      IntS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!check2FuncParams(inArraySize, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::SMin", NO_SITES ))
    {	
    	return;
    }
   	
    const  int *inputFrom, *inputTo;	
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 		 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::SMin(Scl, inputFrom,Incr1,outFrom,Incr2,Len);
   	}
	
}

/*
*	single-site version of (unsigned) SMin function
*/
void UTL_VP::SMin(const UnsignedS& Scl, const UnsignedS1D& Array1, const UnsignedS& Incr1,					
					      UnsignedS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!check2FuncParams(inArraySize, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::SMin", NO_SITES ))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom, *inputTo;	
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 		 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::SMin(Scl, inputFrom,Incr1,outFrom,Incr2,Len);
   	}
	
}
/*
*	single-site version of (double) SMax function
*/
void UTL_VP::SMin(const FloatS& Scl, const FloatS1D& Array1, const UnsignedS& Incr1,					
					      FloatS1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!check2FuncParams(inArraySize, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::SMin", NO_SITES ))
    {	
    	return;
    }
   	
    const double *inputFrom, *inputTo;	
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 		 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::SMin(Scl, inputFrom,Incr1,outFrom,Incr2,Len);
   	}
	
}
/*
* stack using helper function for multi-site (int) SMin function
*/

static void smin_im (UTL_MT_StackS &stack)
{
	const int *inputFrom, *inputTo;	
	int *outputFrom, *outputTo;

	IntS Scl = stack.PopIntS ();		
	stack.PopConstInt (inputFrom, inputTo);	
	stack.PopInt (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();			
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::SMin(Scl,inputFrom, Incr1, outputFrom, Incr2, Len);
}

/*
*	multi-site version of (int) SMin function
*/

void UTL_VP::SMin(const IntS& Scl, const IntM1D& Array1, const UnsignedS& Incr1,					
					      IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!check2FuncParams(inArraySize, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::SMin", NO_SITES ))
    {	
    	return;
    }
   	    
	IntM SclM(Scl);
	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM LenM(Len);

	UTL_MT_Stack stack;	
	stack.Push (SclM);	
	stack.Push (Array1);	
	stack.Push (Array2);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	

	UTL_MT_Execute (smin_im, stack);        		
}

/*
* stack using helper function for multi-site (unsigned int) SMin function
*/

static void smin_uim (UTL_MT_StackS &stack)
{
	const unsigned int *inputFrom, *inputTo;	
	unsigned int *outputFrom, *outputTo;

	UnsignedS Scl = stack.PopUnsignedS ();		
	stack.PopConstUnsigned (inputFrom, inputTo);	
	stack.PopUnsigned (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();			
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::SMin(Scl,inputFrom, Incr1, outputFrom, Incr2, Len);
}

/*
*	multi-site version of (unsigned int) SMin function
*/

void UTL_VP::SMin(const UnsignedS& Scl, const UnsignedM1D& Array1, const UnsignedS& Incr1,					
					      UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!check2FuncParams(inArraySize, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::SMin", NO_SITES ))
    {	
    	return;
    }
   	    
	UnsignedM SclM(Scl);
	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM LenM(Len);

	UTL_MT_Stack stack;	
	stack.Push (SclM);	
	stack.Push (Array1);	
	stack.Push (Array2);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	

	UTL_MT_Execute (smin_uim, stack);        		
}
/*
* stack using helper function for multi-site (double) SMin function
*/

static void smin_dm (UTL_MT_StackS &stack)
{
	const double *inputFrom, *inputTo;	
	double *outputFrom, *outputTo;

	FloatS Scl = stack.PopFloatS ();		
	stack.PopConstFloat (inputFrom, inputTo);	
	stack.PopFloat (outputFrom, outputTo);
	UnsignedS Incr1 = stack.PopUnsignedS ();	
	UnsignedS Incr2 = stack.PopUnsignedS ();			
	UnsignedS Len = stack.PopUnsignedS ();	
	
	
	LTXC::Vp::SMin(Scl,inputFrom, Incr1, outputFrom, Incr2, Len);
}

/*
*	multi-site version of (double) SMin function
*/

void UTL_VP::SMin(const FloatS& Scl, const FloatM1D& Array1, const UnsignedS& Incr1,					
					      FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();

	unsigned int inArraySize = Array1.GetSize();	
	unsigned int outArraySize = Array2.GetSize();
	
	if (!check2FuncParams(inArraySize, Incr1,						 
						 outArraySize, Incr2, Len,
			"UTL_VP::SMin", NO_SITES ))
    {	
    	return;
    }
   	    
	FloatM SclM(Scl);
	UnsignedM Incr1M(Incr1);
	UnsignedM Incr2M(Incr2);
	UnsignedM LenM(Len);

	UTL_MT_Stack stack;	
	stack.Push (SclM);	
	stack.Push (Array1);	
	stack.Push (Array2);
	stack.Push (Incr1M);	
	stack.Push (Incr2M);		
	stack.Push (LenM);	

	UTL_MT_Execute (smin_dm, stack);        		
}

/////////////////////////////////////////////////
// Clip function
/////////////////////////////////////////////////

// bounds the value of the selected elements of input array and puts the results 
// into output array
// Parameters:
// limit - limit value
// v1  - pointer to begining of input array 
// i1  - increment of input arrray
// v2  - pointer to begining of output array
// i2  - increment of output array 
// len - number of elements
template <class T> 
void clip_tmpl(const T limit,const T *v1,const unsigned int i1,
               T *v2, const unsigned int i2, const unsigned int len)
{      
    T      pos_val, neg_val, tmp;
    pos_val = ( T ) fabs((double) limit);
    neg_val = -pos_val;
    
    for (unsigned int i = 0; i < len; i++)
    {
        tmp = *v1;
        if (tmp > pos_val)
            *v2 = pos_val;
        else if (tmp < neg_val)
            *v2 = neg_val;
        else
            *v2 = tmp;
  
        v1 += i1;
        v2 += i2;
    }
}

//
// stack using helper function for multi-site Clip function with IntS parameters
//
static void clip_int_m(UTL_MT_StackS &stack)
{
    const int limit = stack.PopConstIntS();
    const int *inputFrom, *inputTo;
	stack.PopConstInt(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    clip_tmpl(limit,inputFrom,Incr1,outFrom,Incr2,Len);
}

//
// stack using helper function for multi-site Clip function with FloatS parameters
//
static void clip_float_m(UTL_MT_StackS &stack)
{
    const double limit = stack.PopConstFloatS();
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    clip_tmpl(limit,inputFrom,Incr1,outFrom,Incr2,Len);
}


/**
*\ brief bounds the value of the selected elements of Array1 to the size of Limit
*   and puts the results into Array2.
*
*  The sign of the bounded array remains the same as before the operation
*  elements remains the same as before the operation.
*  Array elements with absolute values less than the value of
*  Limit are left unchanged.
*  Parameters Limit, Array1, Array2 must all be of IntS of FloatS type
*   
*/


void  UTL_VP::Clip(const IntS& Limit,const IntS1D& Array1,const UnsignedS& Incr1,
		IntS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::Clip"))
    {	
    	return;
    }
   	
    const int *inputFrom, *inputTo;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	clip_tmpl(int(Limit),inputFrom,Incr1,outFrom,Incr2,Len);
   	}
}

void  UTL_VP::Clip(const FloatS& Limit,const FloatS1D& Array1,const UnsignedS& Incr1,
		FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();


	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::Clip"))
    {	
    	return;
    }
   	
    const  double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	clip_tmpl(double(Limit),inputFrom,Incr1,outFrom,Incr2,Len);
   	}
}


void UTL_VP::Clip(const IntM& Limit,const IntM1D& Array1,const UnsignedS& Incr1,
		IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,
    			"UTL_VP::Clip"))
   		return;

   	UTL_MT_Stack stack;
    stack.Push (Limit);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);

	UTL_MT_Execute (clip_int_m, stack);
}



void UTL_VP::Clip(const FloatM& Limit,const FloatM1D& Array1,const UnsignedS& Incr1,
		FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,
    			"UTL_VP::Clip"))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Limit);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);

	UTL_MT_Execute (clip_float_m, stack);
}


