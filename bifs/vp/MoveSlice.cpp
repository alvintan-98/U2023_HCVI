// ****************************** Unison ***************************************
// MoveSlice.cpp
// Source for array move and slice functions. 
// Originally called vector processor routines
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

namespace UTL {
  UTL_VP VP; // useless since all methods are static be still define for completeness
}

// reverses the order of array elements.  
// Parameters:
// v1  - pointer to begining of input/output array 
// i1  - increment index of input/output arrray
// len - number of elements
template <class T>
void reverse_tmpl( T *v1,const unsigned int i1, const unsigned int len)
{
    T tmp;
    T *v1e = v1;
    v1e += len*i1-1;
    unsigned int len_2 = len/2;
    
    for (unsigned int i = 0; i < len_2; i++)
    {
        tmp  = *v1;
        *v1  = *v1e;
        *v1e = tmp;
        
        v1  += i1;
        v1e -= i1;
    }
}

// copy elements from v1 array to v2 array.  
// Parameters:
// v1  - pointer to begining of input array 
// v2  - pointer to begining of output array 
// i1  - increment index of input arrray
// i2  - increment index of output arrray
// len - number of elements
template <class T>
void move_tmpl( const T *v1,const unsigned int i1,T *v2,const unsigned int i2, const unsigned int len)
{
    for (unsigned int i = 0; i < len; i++)
    {
        *v2  = *v1;
        v1  += i1;
        v2  += i2;
    }
}

// copy elements from v1 array to v2 array.  
// Parameters:
// v1  - pointer to begining of input array 
// v2  - pointer to begining of output array 
// i1  - increment index of input arrray
// i2  - increment index of output arrray
// s1  - start index of input arrray
// s2  - start index of output arrray
// len - number of elements
template <class T>
void pick_tmpl( const T *v1,const unsigned int s1,const unsigned int i1, 
		        T *v2,const unsigned int s2,const unsigned int i2, const unsigned int len)
{
	v1 += s1;
	v2 += s2;
    for (unsigned int i = 0; i < len; i++)
    {
        *v2  = *v1;
        v1  += i1;
        v2  += i2;
    }
}

// exchange elements in array v1 with elements in array v2.  
// Parameters:
// v1  - pointer to begining of input array 
// v2  - pointer to begining of output array 
// i1  - increment index of input arrray
// i2  - increment index of output arrray
// len - number of elements
template <class T>
void swap_tmpl(T *v1,const unsigned int i1,T *v2,const unsigned int i2, const unsigned int len)
{
    T tmp;
    for (unsigned int i = 0; i < len; i++)
    {
        tmp  = *v2;
        *v2  = *v1;
        *v1 = tmp;
        v1  += i1;
        v2  += i2;
    }
}


bool static checkPickParams(
		unsigned int inArrSize,	const UnsignedS& Start1,const UnsignedS& Incr1,
		unsigned int outArrSize,const UnsignedS& Start2,const UnsignedS& Incr2, 
		const UnsignedS& Len)
{
	UTL_ErrorValueList values;
    bool ret = true;
    const StringS funcName("UTL_VP::Pick");
    if (!LTXC::Vp::checkCommonParams(inArrSize,outArrSize,Incr1,Incr2,Len,funcName))
    	return false;
	if ( inArrSize <= Start1 + (Len - 1)*Incr1 )
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index",Start1 + (Len - 1)*Incr1) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array1 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( outArrSize <= (Len-1)*Incr2 + Start2  )
	{
	    values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(outArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index",  Start2 + (Len - 1)*Incr2) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array2 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    return false;
	}
	return ret;
}



bool static checkReverseParams(unsigned int inArrSize,const UnsignedS& Incr1, 
		const UnsignedS& Len)
{
	UTL_ErrorValueList values;
    bool ret = true;
    unsigned int lastIndex1 = 0;
   	lastIndex1 = Len*Incr1-1;
	if (inArrSize == 0)
	{	
	    values.push_back( UTL_ErrorValueInfo("Input Array size", IntS(inArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    "UTL_VP::Reverse function - "
	    "Input Array1 size cannot be zero", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
    if (Incr1 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr1", Incr1) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    "UTL_VP::Reverse function - "
	    "Incr1 must be greater of 0", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
    }    
    if (Len == 0 || Len%2)
    {	
	    values.push_back( UTL_ErrorValueInfo("Len", Len) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    "UTL_VP::Reverse function - "
	    "Len must be even number and greater than zero ", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
    }    
	if ( inArrSize <= lastIndex1 && Len > 0)
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex1)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    "UTL_VP::Reverse function - "
   	    "Array1 size must be greater of Last index value", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}

//
// stack using helper function for multi-site Reverse function with IntS parameters
//
static void reverse_int_m(UTL_MT_StackS &stack)
{
    int *inputFrom, *inputTo;
	stack.PopInt(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    reverse_tmpl(inputFrom,Incr1,Len);
}


//
// stack using helper function for multi-site Reverse function with UnsignedS parameters
//
static void reverse_unsigned_m(UTL_MT_StackS &stack)
{
    unsigned int *inputFrom, *inputTo;
	stack.PopUnsigned(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    reverse_tmpl(inputFrom,Incr1,Len);
}

//
// stack using helper function for multi-site Reverse function with FloatS parameters
//
static void reverse_float_m(UTL_MT_StackS &stack)
{
    double *inputFrom, *inputTo;
	stack.PopFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    reverse_tmpl(inputFrom,Incr1,Len);
}

/*
 *\brief  reverses the order of array elements.   
 *
 * This procedure reverses the order of elements in Array1.
 * The first elements value picks to the last elements value
 * and the last elements becomes the first elements
 * value and so on for Len number of elements.
 *
 *  Example:
 *  if  
 *  Array1 = 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0
 *
 *  then after the procedure
 *       Reverse(Array1,1,8)     
 *
 *  results array equates to:            
 *       Array1  = 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0
 */

void  UTL_VP::Reverse(IntS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();

	if (!checkReverseParams(inArraySize,Incr1,Len))
    {	
    	return;
    }
   	
    int *inputFrom, *inputTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) )
   	{
    	reverse_tmpl(inputFrom,Incr1,Len);
   	}
}

void UTL_VP::Reverse(IntM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
   	if (!checkReverseParams(inArraySize,Incr1,Len))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (reverse_int_m, stack);
}

void  UTL_VP::Reverse(UnsignedS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();

	if (!checkReverseParams(inArraySize,Incr1,Len))
    {	
    	return;
    }
   	
    unsigned int *inputFrom, *inputTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) )
   	{
    	reverse_tmpl(inputFrom,Incr1,Len);
   	}
}

void UTL_VP::Reverse(UnsignedM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
    if (!checkReverseParams(inArraySize,Incr1,Len))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (reverse_unsigned_m, stack);
}


void  UTL_VP::Reverse(FloatS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();

	if (!checkReverseParams(inArraySize,Incr1,Len))
    {	
    	return;
    }
   	
    double *inputFrom, *inputTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) )
   	{
    	reverse_tmpl(inputFrom,Incr1,Len);
   	}
}

void UTL_VP::Reverse(FloatM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
   	if (!checkReverseParams(inArraySize,Incr1,Len))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Len);
	UTL_MT_Execute (reverse_float_m, stack);
}


//*********************************************************
// UTL_VP::Move function
//*********************************************************



//
// stack using helper function for multi-site Move function with IntS parameters
//
static void move_int_m(UTL_MT_StackS &stack)
{
    const int *inputFrom, *inputTo;
	stack.PopConstInt(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    move_tmpl(inputFrom,Incr1,outFrom,Incr2,Len);
}

//
// stack using helper function for multi-site Move function with UnsignedS parameters
//
static void move_unsigned_m(UTL_MT_StackS &stack)
{
    const unsigned int *inputFrom, *inputTo;
	stack.PopConstUnsigned(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    unsigned int  *outFrom, *outTo;
	stack.PopUnsigned(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    move_tmpl(inputFrom,Incr1,outFrom,Incr2,Len);
}


//
// stack using helper function for multi-site Move function with FloatS parameters
//
static void move_double_m(UTL_MT_StackS &stack)
{
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    move_tmpl(inputFrom,Incr1,outFrom,Incr2,Len);
}


void UTL_VP::Move(const IntS1D& Array1,const UnsignedS& Incr1, IntS1DRef Array2, const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::Move"))
    {	
    	return;
    }
   	
    const int *inputFrom, *inputTo;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	move_tmpl(inputFrom,Incr1,outFrom,Incr2,Len);
   	}
}

void UTL_VP::Move(const UnsignedS1D& Array1,const UnsignedS& Incr1, UnsignedS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::Move"))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom, *inputTo;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	move_tmpl(inputFrom,Incr1,outFrom,Incr2,Len);
   	}
	
}


void UTL_VP::Move(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::Move"))
    {	
    	return;
    }
   	
    const double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	move_tmpl(inputFrom,Incr1,outFrom,Incr2,Len);
   	}
}

void UTL_VP::Move(const IntM1D& Array1,const UnsignedS& Incr1,
		IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,
    			"UTL_VP::Move"))
    		return;
   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (move_int_m, stack);
}

void UTL_VP::Move(const UnsignedM1D& Array1,const UnsignedS& Incr1,
		UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,
    			"UTL_VP::Move"))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (move_unsigned_m, stack);
}

void UTL_VP::Move(const FloatM1D& Array1,const UnsignedS& Incr1,
		FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,
    			"UTL_VP::Move"))
    		return;
   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (move_double_m, stack);
}


//*********************************************************
// UTL_VP::Pick function
//*********************************************************


//
// stack using helper function for multi-site Pick function with IntS parameters
//
static void pick_int_m(UTL_MT_StackS &stack)
{
    const int *inputFrom, *inputTo;
	stack.PopConstInt(inputFrom, inputTo);
    const UnsignedS Start1 = stack.PopConstUnsignedS();
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    pick_tmpl(inputFrom,Start1,Incr1,outFrom,Start2,Incr2,Len);
}

//
// stack using helper function for multi-site Pick function with UnsignedS parameters
//
static void pick_unsigned_m(UTL_MT_StackS &stack)
{
    const unsigned int *inputFrom, *inputTo;
	stack.PopConstUnsigned(inputFrom, inputTo);
    const UnsignedS Start1 = stack.PopConstUnsignedS();
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    unsigned int  *outFrom, *outTo;
	stack.PopUnsigned(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    pick_tmpl(inputFrom,Start1,Incr1,outFrom,Start2,Incr2,Len);
}


//
// stack using helper function for multi-site Pick function with FloatS parameters
//
static void pick_double_m(UTL_MT_StackS &stack)
{
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Start1 = stack.PopConstUnsignedS();
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    pick_tmpl(inputFrom,Start1,Incr1,outFrom,Start2,Incr2,Len);
}


void UTL_VP::Pick(const IntS1D& Array1, const UnsignedS& Start1, const UnsignedS& Incr1,
		IntS1DRef Array2, const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkPickParams(inArraySize,Start1,Incr1,outArraySize,Start2,Incr2,Len))
    {	
    	return;
    }
   	
    const int *inputFrom, *inputTo;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	pick_tmpl(inputFrom,Start1,Incr1,outFrom,Start2,Incr2,Len);
   	}
}

void UTL_VP::Pick(const UnsignedS1D& Array1, const UnsignedS& Start1, const UnsignedS& Incr1, 
		UnsignedS1DRef Array2,const UnsignedS& Start2, const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkPickParams(inArraySize,Start1,Incr1,outArraySize,Start2,Incr2,Len))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom, *inputTo;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	pick_tmpl(inputFrom,Start1,Incr1,outFrom,Start2,Incr2,Len);
   	}
	
}


void UTL_VP::Pick(const FloatS1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
		FloatS1DRef Array2,const UnsignedS& Start2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkPickParams(inArraySize,Start1,Incr1,outArraySize,Start2,Incr2,Len))
    {	
    	return;
    }
   	
    const double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	pick_tmpl(inputFrom,Start1,Incr1,outFrom,Start2,Incr2,Len);
   	}
}

void UTL_VP::Pick(const IntM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
		IntM1DRef Array2,const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!checkPickParams(inArraySize,Start1,Incr1,outArraySize,Start2,Incr2,Len))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Start1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Start2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (pick_int_m, stack);
}

void UTL_VP::Pick(const UnsignedM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
		UnsignedM1DRef Array2, const UnsignedS& Start2,const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!checkPickParams(inArraySize,Start1,Incr1,outArraySize,Start2,Incr2,Len))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Start1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Start2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (pick_unsigned_m, stack);
}

void UTL_VP::Pick(const FloatM1D& Array1,const UnsignedS& Start1,const UnsignedS& Incr1,
		FloatM1DRef Array2,const UnsignedS& Start2,const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!checkPickParams(inArraySize,Start1,Incr1,outArraySize,Start2,Incr2,Len))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Start1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Start2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (pick_double_m, stack);
}

//*********************************************************
// UTL_VP::PickElements function
//*********************************************************
bool static checkPickElementsParams(
		unsigned int inArrSize,	const UnsignedS& Start1,const IntS& Incr1,
		unsigned int outArrSize,const UnsignedS& Start2,const IntS& Incr2, 
		const UnsignedS& Len,const UnsignedS& WrapAt)
{
	UTL_ErrorValueList values;
    bool ret = true;
    const StringS funcName("UTL_VP::PickElements");
    if (inArrSize == 0)
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", IntS(inArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                   funcName + " function - "
                   "Array1 size cannot be zero", UTL_VOID,
                   NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if (outArrSize == 0)
	{
	    values.push_back( UTL_ErrorValueInfo("Array2 size", IntS(outArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                   funcName + " function - "
                   "Array2 size cannot be zero", UTL_VOID,
                   NO_SITES, values, __FILE__, __LINE__);
        ret = false;
    }
    if (Len == 0)
    {
        values.push_back( UTL_ErrorValueInfo("Len", Len) );
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                   funcName + " function - "
                   "Len must be greater of 0", UTL_VOID,
                   NO_SITES, values, __FILE__, __LINE__);
        ret = false;
    }    
    if (ret == false)
        return ret;
	if ( Start1 >= inArrSize )
	{	
	    values.push_back( UTL_ErrorValueInfo("Start1",Start1) );
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                   funcName + " function - "
                   "Start1 index must be less of Array1 size", UTL_VOID,
                   NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( WrapAt >= inArrSize )
	{	
	    values.push_back( UTL_ErrorValueInfo("WrapAt", WrapAt) );
	    values.push_back( UTL_ErrorValueInfo("Array1 size",UnsignedS(inArrSize) ) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                   funcName + " function - "
                   "WrapAt index must be less of Array1 size", UTL_VOID,
                   NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( Incr2 >=0) 
	{
        if (outArrSize <= (Len-1)*Incr2 + Start2 )
        {
            values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(outArrSize)) );
            values.push_back( UTL_ErrorValueInfo("Last index",  Start2 + (Len - 1)*Incr2) );
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                   funcName + " function - "
                   "Array2 size must be greater of Last index: Start2 + (Len - 1)*Incr2", UTL_VOID,
                   NO_SITES, values, __FILE__, __LINE__);
            ret = false;
        }
	}
	else 
	{
        if ( ( Start2 + (Len-1)*Incr2 ) < 0  )
        {
            values.push_back( UTL_ErrorValueInfo("Last index",  Start2 + (Len - 1)*Incr2) );
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                   funcName + " function - "
                   "Last index: Start2 + (Len-1)*Incr2 has negative value", UTL_VOID,
                   NO_SITES, values, __FILE__, __LINE__);
        }
	    ret = false;
	}
	return ret;
}

// copy elements from v1 array to v2 array with wraping at index wrapAtInd.
// Parameters:
// v1  - pointer to begining of input array 
// v2  - pointer to begining of output array 
// i1  - increment index of input arrray
// i2  - increment index of output arrray
// s1  - start index of input arrray
// s2  - start index of output arrray
// len - number of elements
// wrapAtInd - wraping at index of input array

template <class T>
void pickElem_tmpl( const T *v1,const unsigned int s1,const int i1, unsigned int wrapAtInd,
		        T *v2,const unsigned int s2,const int i2, const unsigned int len)
{
	const T *v1begin = v1; 
	v1 += s1;
	v2 += s2;
    int s1Ind = s1;
    // Initialize wrapAt indices (Unision indice start with '0').
    int wrapAt  =  wrapAtInd + 1;
    for (unsigned int i = 0; i < len; i++)
    {
        *v2  = *v1;
        v1 += i1;
        s1Ind += i1;
        if ( i1 >= 0 )
        {
            if ( s1Ind >=  wrapAt)
            {
                s1Ind %= wrapAt;
                v1 = v1begin + s1Ind; 
            }
        }
        else
        {
            if ( s1Ind < 0)
            {
                s1Ind = (s1Ind % wrapAt) + wrapAt;
                v1 = v1begin + s1Ind;
            }
        }
        v2  += i2;
    }
}


//
// stack using helper function for multi-site PickElements function with IntS parameters
//
static void pickElem_int_m(UTL_MT_StackS &stack)
{
    const int *inputFrom, *inputTo;
	stack.PopConstInt(inputFrom, inputTo);
    const UnsignedS Start1 = stack.PopConstUnsignedS();
    const IntS Incr1 = stack.PopConstIntS();
    const UnsignedS WrapAt = stack.PopConstUnsignedS();
    int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const IntS Incr2 = stack.PopConstIntS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    pickElem_tmpl(inputFrom,Start1,Incr1,WrapAt,outFrom,Start2,Incr2,Len);
}

//
// stack using helper function for multi-site PickElements function with UnsignedS parameters
//
static void pickElem_unsigned_m(UTL_MT_StackS &stack)
{
    const unsigned int *inputFrom, *inputTo;
	stack.PopConstUnsigned(inputFrom, inputTo);
    const UnsignedS Start1 = stack.PopConstUnsignedS();
    const IntS Incr1 = stack.PopConstIntS();
    const UnsignedS WrapAt = stack.PopConstUnsignedS();
    unsigned int  *outFrom, *outTo;
	stack.PopUnsigned(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const IntS Incr2 = stack.PopConstIntS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    pickElem_tmpl(inputFrom,Start1,Incr1,WrapAt,outFrom,Start2,Incr2,Len);
}


//
// stack using helper function for multi-site PickElements function with FloatS parameters
//
static void pickElem_double_m(UTL_MT_StackS &stack)
{
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Start1 = stack.PopConstUnsignedS();
    const IntS Incr1 = stack.PopConstIntS();
    const UnsignedS WrapAt = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const IntS Incr2 = stack.PopConstIntS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    pickElem_tmpl(inputFrom,Start1,Incr1,WrapAt,outFrom,Start2,Incr2,Len);
}


void UTL_VP::PickElements(const FloatS1D& Array1, const UnsignedS& Start1, const IntS& Incr1,const UnsignedS& WrapAt,
		FloatS1DRef Array2, const UnsignedS& Start2, const IntS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkPickElementsParams(inArraySize,Start1,Incr1,outArraySize,Start2,Incr2,Len,WrapAt))
    {	
    	return;
    }
   	
    const double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	pickElem_tmpl(inputFrom,Start1,Incr1,WrapAt,outFrom,Start2,Incr2,Len);
   	}
}

void UTL_VP::PickElements(const IntS1D& Array1, const UnsignedS& Start1, const IntS& Incr1,const UnsignedS& WrapAt,
		IntS1DRef Array2, const UnsignedS& Start2, const IntS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkPickElementsParams(inArraySize,Start1,Incr1,outArraySize,Start2,Incr2,Len,WrapAt))
    {	
    	return;
    }
   	
    const int *inputFrom, *inputTo;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	pickElem_tmpl(inputFrom,Start1,Incr1,WrapAt,outFrom,Start2,Incr2,Len);
   	}
}

void UTL_VP::PickElements(const UnsignedS1D& Array1, const UnsignedS& Start1, const IntS& Incr1,const UnsignedS& WrapAt,
                          UnsignedS1DRef Array2, const UnsignedS& Start2, const IntS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkPickElementsParams(inArraySize,Start1,Incr1,outArraySize,Start2,Incr2,Len,WrapAt))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom, *inputTo;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	pickElem_tmpl(inputFrom,Start1,Incr1,WrapAt,outFrom,Start2,Incr2,Len);
   	}
}

void UTL_VP::PickElements(const IntM1D& Array1,const UnsignedS& Start1,const IntS& Incr1,const UnsignedS& WrapAt,
                          IntM1DRef Array2,const UnsignedS& Start2, const IntS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!checkPickElementsParams(inArraySize,Start1,Incr1,outArraySize,Start2,Incr2,Len,WrapAt))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Start1);
    stack.Push (Incr1);
    stack.Push (WrapAt);
    stack.Push (Array2);
    stack.Push (Start2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (pickElem_int_m, stack);
}

void UTL_VP::PickElements(const UnsignedM1D& Array1,const UnsignedS& Start1,const IntS& Incr1,const UnsignedS& WrapAt,
                          UnsignedM1DRef Array2, const UnsignedS& Start2,const IntS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!checkPickElementsParams(inArraySize,Start1,Incr1,outArraySize,Start2,Incr2,Len,WrapAt))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Start1);
    stack.Push (Incr1);
    stack.Push (WrapAt);
    stack.Push (Array2);
    stack.Push (Start2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (pickElem_unsigned_m, stack);
}

void UTL_VP::PickElements(const FloatM1D& Array1,const UnsignedS& Start1,const IntS& Incr1,const UnsignedS& WrapAt,
                          FloatM1DRef Array2,const UnsignedS& Start2,const IntS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!checkPickElementsParams(inArraySize,Start1,Incr1,outArraySize,Start2,Incr2,Len,WrapAt))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Start1);
    stack.Push (Incr1);
    stack.Push (WrapAt);
    stack.Push (Array2);
    stack.Push (Start2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (pickElem_double_m, stack);
}



//*********************************************************
// UTL_VP::PickSegments function
//*********************************************************
bool static checkPickSegmentsParams(
		unsigned int inArrSize,	const UnsignedS& Start1,const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
		unsigned int outArrSize,const UnsignedS& Start2,const UnsignedS& SegSpacing2, 
		const UnsignedS& NumSegments)
{
	UTL_ErrorValueList values;
    bool ret = true;
    const StringS funcName("UTL_VP::PickSegments");
   	if (inArrSize == 0)
   	{	
   	    values.push_back( UTL_ErrorValueInfo("Array1 size", IntS(inArrSize)) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "Input Array1 size cannot be zero", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
   	}
   	if (outArrSize == 0)
   	{	
   	    values.push_back( UTL_ErrorValueInfo("Array2 size", IntS(outArrSize)) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "Output Array2 size cannot be zero", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
   	}
    if (SegLen == 0)
    {	
   	    values.push_back( UTL_ErrorValueInfo("SegLen", SegLen) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "SegLen must be greater of 0", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
    }    
    if (NumSegments == 0)
    {	
  	    values.push_back( UTL_ErrorValueInfo("NumSegments", NumSegments) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "NumSegments must be greater of 0", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
    }    
   	// make sure we don't try to inc beyond the input array 
    UnsignedS LastIndex = Start1 + (SegSpacing1 * (NumSegments-1)) + (SegLen * NumSegments) -1;
   	if ( LastIndex >= inArrSize) 
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index",LastIndex));
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array1 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
   	// make sure we don't try to inc beyond the output array 
    LastIndex = Start2 + (SegSpacing2 * (NumSegments-1)) + (SegLen * NumSegments) -1;
   	if ( LastIndex >= outArrSize ) 
	{
	    values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(outArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index", LastIndex ));
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array2 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}

// copy segments from v1 to v2 array with spacing beetwen segments.
// 
// Parameters:
// pVin  - pointer to begining of input array 
// s1  - start index of input arrray
// seg_len - number of elements in the segment
// seg_space1  - number of elements to skip between segments in input arrray
// pVout  - pointer to begining of output array 
// seg_space2  - number of elements to skip between segments in output arrray
// s2  - start index of output arrray
// seg_num  - number of segments
template <class T>
void pickSegments_tmpl( const T *pVin,const unsigned int s1,const unsigned int seg_len, unsigned int seg_space1,
		        T *pVout,const unsigned int s2,const unsigned int seg_space2, const unsigned int seg_num)
{
    pVin += s1;
    pVout += s2;
	for (unsigned int i = 0; i < seg_num; i++)	
	{      
	    for (unsigned int j = 0; j < seg_len; j++, pVin++, pVout++)
	    {	
	    	*pVout = *pVin;
	    }
	    pVin  += seg_space1;
	    pVout += seg_space2;
    }    
}

//
// stack using helper function for multi-site PickSegments function with IntS parameters
//
static void pickSegments_int_m(UTL_MT_StackS &stack)
{
    const int *inputFrom, *inputTo;
	stack.PopConstInt(inputFrom, inputTo);
    const UnsignedS Start1 = stack.PopConstUnsignedS();
    const UnsignedS SegLen = stack.PopConstUnsignedS();
    const UnsignedS SegSpacing1 = stack.PopConstUnsignedS();
    int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const UnsignedS SegSpacing2 = stack.PopConstUnsignedS();
    const UnsignedS NumSegments = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	pickSegments_tmpl(inputFrom,Start1,SegLen,SegSpacing1,outFrom,Start2,SegSpacing2,NumSegments);
}

//
// stack using helper function for multi-site PickSegments function with UnsignedS parameters
//
static void pickSegments_unsigned_m(UTL_MT_StackS &stack)
{
    const unsigned int *inputFrom, *inputTo;
	stack.PopConstUnsigned(inputFrom, inputTo);
    const UnsignedS Start1 = stack.PopConstUnsignedS();
    const UnsignedS SegLen = stack.PopConstUnsignedS();
    const UnsignedS SegSpacing1 = stack.PopConstUnsignedS();
    unsigned int  *outFrom, *outTo;
	stack.PopUnsigned(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const UnsignedS SegSpacing2 = stack.PopConstUnsignedS();
    const UnsignedS NumSegments = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	pickSegments_tmpl(inputFrom,Start1,SegLen,SegSpacing1,outFrom,Start2,SegSpacing2,NumSegments);
}


//
// stack using helper function for multi-site PickSegments function with FloatS parameters
//
static void pickSegments_double_m(UTL_MT_StackS &stack)
{
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Start1 = stack.PopConstUnsignedS();
    const UnsignedS SegLen = stack.PopConstUnsignedS();
    const UnsignedS SegSpacing1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const UnsignedS SegSpacing2 = stack.PopConstUnsignedS();
    const UnsignedS NumSegments = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	pickSegments_tmpl(inputFrom,Start1,SegLen,SegSpacing1,outFrom,Start2,SegSpacing2,NumSegments);
}




void UTL_VP::PickSegments(const FloatS1D& Array1, const UnsignedS& Start1, const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
		FloatS1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegSpacing2, const UnsignedS& NumSegments)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkPickSegmentsParams(inArraySize,Start1,SegLen,SegSpacing1,outArraySize,Start2,SegSpacing2,NumSegments))
    {	
    	return;
    }
   	
    const double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	pickSegments_tmpl(inputFrom,Start1,SegLen,SegSpacing1,outFrom,Start2,SegSpacing2,NumSegments);
   	}
}

void UTL_VP::PickSegments(const IntS1D& Array1, const UnsignedS& Start1, const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
		IntS1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegSpacing2, const UnsignedS& NumSegments)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkPickSegmentsParams(inArraySize,Start1,SegLen,SegSpacing1,outArraySize,Start2,SegSpacing2,NumSegments))
    {	
    	return;
    }
   	
    const int *inputFrom, *inputTo;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	pickSegments_tmpl(inputFrom,Start1,SegLen,SegSpacing1,outFrom,Start2,SegSpacing2,NumSegments);
   	}
}

void UTL_VP::PickSegments(const UnsignedS1D& Array1, const UnsignedS& Start1, const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
		UnsignedS1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegSpacing2, const UnsignedS& NumSegments)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkPickSegmentsParams(inArraySize,Start1,SegLen,SegSpacing1,outArraySize,Start2,SegSpacing2,NumSegments))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom, *inputTo;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	pickSegments_tmpl(inputFrom,Start1,SegLen,SegSpacing1,outFrom,Start2,SegSpacing2,NumSegments);
   	}
}

void UTL_VP::PickSegments(const FloatM1D& Array1, const UnsignedS& Start1, const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
		FloatM1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegSpacing2, const UnsignedS& NumSegments)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!checkPickSegmentsParams(inArraySize,Start1,SegLen,SegSpacing1,outArraySize,Start2,SegSpacing2,NumSegments))
    	return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Start1);
    stack.Push (SegLen);
    stack.Push (SegSpacing1);
    stack.Push (Array2);
    stack.Push (Start2);
    stack.Push (SegSpacing2);
    stack.Push (NumSegments);
	UTL_MT_Execute (pickSegments_double_m, stack);
}

void UTL_VP::PickSegments(const IntM1D& Array1, const UnsignedS& Start1, const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
		IntM1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegSpacing2, const UnsignedS& NumSegments)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!checkPickSegmentsParams(inArraySize,Start1,SegLen,SegSpacing1,outArraySize,Start2,SegSpacing2,NumSegments))
    	return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Start1);
    stack.Push (SegLen);
    stack.Push (SegSpacing1);
    stack.Push (Array2);
    stack.Push (Start2);
    stack.Push (SegSpacing2);
    stack.Push (NumSegments);
	UTL_MT_Execute (pickSegments_int_m, stack);
}


void UTL_VP::PickSegments(const UnsignedM1D& Array1, const UnsignedS& Start1, const UnsignedS& SegLen,const UnsignedS& SegSpacing1,
		UnsignedM1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegSpacing2, const UnsignedS& NumSegments)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!checkPickSegmentsParams(inArraySize,Start1,SegLen,SegSpacing1,outArraySize,Start2,SegSpacing2,NumSegments))
    	return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Start1);
    stack.Push (SegLen);
    stack.Push (SegSpacing1);
    stack.Push (Array2);
    stack.Push (Start2);
    stack.Push (SegSpacing2);
    stack.Push (NumSegments);
	UTL_MT_Execute (pickSegments_unsigned_m, stack);
}


//*********************************************************
// UTL_VP::ExpandSegments function
//*********************************************************
bool static checkExpandSegmentsParams(
		unsigned int inArrSize,	const UnsignedS& Start1,const UnsignedS& Incr1,
		unsigned int outArrSize,const UnsignedS& Start2,const UnsignedS& SegLen,const UnsignedS& SegSpacing, 
		const UnsignedS& NumSegments)
{
	UTL_ErrorValueList values;
    bool ret = true;
    const StringS funcName("UTL_VP::ExpandSegments");
   	if (inArrSize == 0)
   	{	
   	    values.push_back( UTL_ErrorValueInfo("Array1 size", IntS(inArrSize)) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "Input Array1 size cannot be zero", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
   	}
   	if (outArrSize == 0)
   	{	
   	    values.push_back( UTL_ErrorValueInfo("Array2 size", IntS(outArrSize)) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "Output Array2 size cannot be zero", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
   	}
    if (SegLen == 0)
    {	
   	    values.push_back( UTL_ErrorValueInfo("SegLen", SegLen) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "SegLen must be greater of 0", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
    }    
    if (Incr1 == 0)
    {	
   	    values.push_back( UTL_ErrorValueInfo("Incr1", Incr1) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "Incr1 must be greater of 0", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
    }    
    if (NumSegments == 0)
    {	
  	    values.push_back( UTL_ErrorValueInfo("NumSegments", NumSegments) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "NumSegments must be greater of 0", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
    }    
   	// make sure we don't try to inc beyond the input array 
    UnsignedS LastIndex = Start1 + (NumSegments - 1)*Incr1;
   	if ( LastIndex >= inArrSize) 
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index",LastIndex));
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array1 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
   	// make sure we don't try to inc beyond the output array 
    LastIndex = Start2 + (SegSpacing * (NumSegments-1)) + (SegLen * NumSegments) - 1; 
   	if ( LastIndex >= outArrSize ) 
	{
	    values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(outArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index", LastIndex));
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array2 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}

// expands selected elements of the input array v1 into segments of 
// elements of length seg_len, spaced seg_space in the output array
// Parameters:
// pVin  - pointer to begining of input array 
// s1  - start index of input arrray
// i1  - increment index of input arrray
// pVout  - pointer to begining of output array 
// seg_len - number of elements in the segment
// seg_space  - number of elements to skip between segments in output arrray
// s2  - start index of output arrray
// seg_num  - number of segments
template <class T>
void expandSegments_tmpl( const T *pVin,const unsigned int s1,unsigned int i1,
		        T *pVout,const unsigned int s2,const unsigned int seg_len, const unsigned int seg_space, const unsigned int seg_num)
{
    pVin  += s1;
    pVout += s2;
	for (unsigned int i = 0; i < seg_num; i++, pVin+= i1, pVout+= seg_space)	
	{      
	    for (unsigned int j = 0; j < seg_len; j++, pVout++)
	    {	
	    	*pVout = *pVin;
	    }
   }
}

//
// stack using helper function for multi-site ExpandSegments function with IntS parameters
//
static void expandSegments_int_m(UTL_MT_StackS &stack)
{
    const int *inputFrom, *inputTo;
	stack.PopConstInt(inputFrom, inputTo);
    const UnsignedS Start1 = stack.PopConstUnsignedS();
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const UnsignedS SegLen = stack.PopConstUnsignedS();
    const UnsignedS SegSpacing = stack.PopConstUnsignedS();
    const UnsignedS NumSegments = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	expandSegments_tmpl(inputFrom,Start1,Incr1,outFrom,Start2,SegLen,SegSpacing,NumSegments);
}

//
// stack using helper function for multi-site ExpandSegments function with UnsignedS parameters
//
static void expandSegments_unsigned_m(UTL_MT_StackS &stack)
{
    const unsigned int *inputFrom, *inputTo;
	stack.PopConstUnsigned(inputFrom, inputTo);
    const UnsignedS Start1 = stack.PopConstUnsignedS();
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    unsigned int  *outFrom, *outTo;
	stack.PopUnsigned(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const UnsignedS SegLen = stack.PopConstUnsignedS();
    const UnsignedS SegSpacing = stack.PopConstUnsignedS();
    const UnsignedS NumSegments = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	expandSegments_tmpl(inputFrom,Start1,Incr1,outFrom,Start2,SegLen,SegSpacing,NumSegments);
}

//
// stack using helper function for multi-site ExpandSegments function with FloatS parameters
//
static void expandSegments_double_m(UTL_MT_StackS &stack)
{
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Start1 = stack.PopConstUnsignedS();
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const UnsignedS SegLen = stack.PopConstUnsignedS();
    const UnsignedS SegSpacing = stack.PopConstUnsignedS();
    const UnsignedS NumSegments = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	expandSegments_tmpl(inputFrom,Start1,Incr1,outFrom,Start2,SegLen,SegSpacing,NumSegments);
}

void UTL_VP::ExpandSegments(const FloatS1D& Array1, const UnsignedS& Start1,const UnsignedS& Incr1,
				FloatS1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkExpandSegmentsParams(inArraySize,Start1,Incr1,outArraySize,Start2,SegLen,SegSpacing,NumSegments))
    	return;
   	
    const double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	expandSegments_tmpl(inputFrom,Start1,Incr1,outFrom,Start2,SegLen,SegSpacing,NumSegments);
   	}
}

void UTL_VP::ExpandSegments(const IntS1D& Array1, const UnsignedS& Start1,const UnsignedS& Incr1,
				IntS1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkExpandSegmentsParams(inArraySize,Start1,Incr1,outArraySize,Start2,SegLen,SegSpacing,NumSegments))
    	return;
   	
    const int *inputFrom, *inputTo;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	expandSegments_tmpl(inputFrom,Start1,Incr1,outFrom,Start2,SegLen,SegSpacing,NumSegments);
   	}
}

void UTL_VP::ExpandSegments(const UnsignedS1D& Array1, const UnsignedS& Start1,const UnsignedS& Incr1,
			UnsignedS1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkExpandSegmentsParams(inArraySize,Start1,Incr1,outArraySize,Start2,SegLen,SegSpacing,NumSegments))
    	return;
   	
    const unsigned int *inputFrom, *inputTo;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	expandSegments_tmpl(inputFrom,Start1,Incr1,outFrom,Start2,SegLen,SegSpacing,NumSegments);
   	}
}



void UTL_VP::ExpandSegments(const FloatM1D& Array1, const UnsignedS& Start1,const UnsignedS& Incr1,
			FloatM1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!checkExpandSegmentsParams(inArraySize,Start1,Incr1,outArraySize,Start2,SegLen,SegSpacing,NumSegments))
    	return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Start1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Start2);
    stack.Push (SegLen);
    stack.Push (SegSpacing);
    stack.Push (NumSegments);
	UTL_MT_Execute (expandSegments_double_m, stack);
}


void UTL_VP::ExpandSegments(const IntM1D& Array1, const UnsignedS& Start1,const UnsignedS& Incr1,
		IntM1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!checkExpandSegmentsParams(inArraySize,Start1,Incr1,outArraySize,Start2,SegLen,SegSpacing,NumSegments))
    	return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Start1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Start2);
    stack.Push (SegLen);
    stack.Push (SegSpacing);
    stack.Push (NumSegments);
	UTL_MT_Execute (expandSegments_int_m, stack);
}

void UTL_VP::ExpandSegments(const UnsignedM1D& Array1, const UnsignedS& Start1,const UnsignedS& Incr1,
		UnsignedM1DRef Array2, const UnsignedS& Start2, const UnsignedS& SegLen, const UnsignedS& SegSpacing, const UnsignedS& NumSegments)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!checkExpandSegmentsParams(inArraySize,Start1,Incr1,outArraySize,Start2,SegLen,SegSpacing,NumSegments))
    	return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Start1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Start2);
    stack.Push (SegLen);
    stack.Push (SegSpacing);
    stack.Push (NumSegments);
	UTL_MT_Execute (expandSegments_unsigned_m, stack);
}

//*********************************************************
// UTL_VP::Histogram function
//*********************************************************

bool static checkHistogramParams(unsigned int inArrSize,const UnsignedS& Incr1,
		unsigned int outArrSize,const UnsignedS& BinCount,const UnsignedS& Len)
{
	UTL_ErrorValueList values;
    bool ret = true;
    const StringS funcName("UTL_VP::Histogram");
   	if (inArrSize == 0)
   	{	
   	    values.push_back( UTL_ErrorValueInfo("Array1 size", IntS(inArrSize)) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "Input Array1 size cannot be zero", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
   	}
   	if (outArrSize == 0)
   	{	
   	    values.push_back( UTL_ErrorValueInfo("Array2 size", IntS(outArrSize)) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "Output Array2 size cannot be zero", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
   	}
    if (Len == 0)
    {	
   	    values.push_back( UTL_ErrorValueInfo("Len", Len) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "Len must be greater of 0", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
    }    
    if (Incr1 == 0)
    {	
   	    values.push_back( UTL_ErrorValueInfo("Incr1", Incr1) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "Incr1 must be greater of 0", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
    }    
    if (BinCount == 0)
    {	
   	    values.push_back( UTL_ErrorValueInfo("BinCount", BinCount) );
   	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
   	    funcName + " function - "
   	    "BinCount must be greater of 0", UTL_VOID,
   	    NO_SITES, values, __FILE__, __LINE__);
   	    ret = false;
    }    
   	// make sure we don't try to inc beyond the input array 
    UnsignedS LastIndex = (Len - 1)*Incr1;
   	if ( LastIndex >= inArrSize) 
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index",LastIndex));
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array1 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
   	if ( BinCount > outArrSize ) 
	{
	    values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(outArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("BinCount", BinCount));
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array2 size must be greater or equal to BinCount value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}

bool static checkHistogramMinMax(const FloatS& Max,const FloatS& Min,SITE site)
{
	UTL_ErrorValueList values;
    bool ret = true;
    const StringS funcName("UTL_VP::Histogram");
   	if ( Min >= Max ) 
	{
	    values.push_back( UTL_ErrorValueInfo("Max", Max ));
	    values.push_back( UTL_ErrorValueInfo("Min", Min));
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Max value  must be greater of Min value", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}

// histogram 
// Parameters:
// max - max value;
// min - min value;
// pVin  - pointer to begining of input array 
// i1  - increment index of input arrray
// pVout  - pointer to begining of output array 
// bin_cnt  - dest length
// len  - number of elements to proceed
// if "max>min" and "Vout size >= bin_cnt", idx will never be out of boudary of Vout array
// it is checked in the checkHistogramParam function
template <class T>
void histogram_tmpl(const T max, const T min,const T *pVin,const unsigned int i1,
		        T *pVout,const unsigned int bin_cnt,const unsigned int len)
{
    T      tmp;
    unsigned int idx;
    
    tmp = ( T ) bin_cnt / (max - min);

    for (unsigned int i = 0; i < len; i++, pVin+=i1)
    {
        if (*pVin < min)
            idx = 0;
        else if (*pVin < max)
            idx = (unsigned int) ((*pVin - min) * tmp);
        else
            idx = bin_cnt - 1;
        pVout[idx] = pVout[idx] + ( T ) 1;
    }
}

//
// stack using helper function for multi-site Histogram function with FloatS parameters
//
static void histogram_double_m(UTL_MT_StackS &stack)
{
    const FloatS Max = stack.PopConstFloatS();
    const FloatS Min = stack.PopConstFloatS();
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS BinCount = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	histogram_tmpl((double)Max,(double)Min,inputFrom,Incr1,outFrom,BinCount,Len);
}

//
// stack using helper function for multi-site Histogram function with IntS parameters
//
static void histogram_int_m(UTL_MT_StackS &stack)
{
    const IntS Max = stack.PopConstIntS();
    const IntS Min = stack.PopConstIntS();
    const int *inputFrom, *inputTo;
	stack.PopConstInt(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
    const UnsignedS BinCount = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	histogram_tmpl((int)Max,(int)Min,inputFrom,Incr1,outFrom,BinCount,Len);
}


//
// stack using helper function for multi-site Histogram function with UnsignedS parameters
//
static void histogram_unsigned_m(UTL_MT_StackS &stack)
{
    const UnsignedS Max = stack.PopConstUnsignedS();
    const UnsignedS Min = stack.PopConstUnsignedS();
    const unsigned int *inputFrom, *inputTo;
	stack.PopConstUnsigned(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    unsigned int  *outFrom, *outTo;
	stack.PopUnsigned(outFrom, outTo);
    const UnsignedS BinCount = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
	histogram_tmpl((unsigned int)Max,(unsigned int)Min,inputFrom,Incr1,outFrom,BinCount,Len);
}



void UTL_VP::Histogram(const FloatS& Max,const FloatS& Min,const FloatS1D& Array1,const UnsignedS& Incr1,
				FloatS1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkHistogramParams(inArraySize,Incr1,outArraySize,BinCount,Len)
		||  !checkHistogramMinMax(Max,Min,NO_SITES))
    	return;

	const double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	histogram_tmpl((double)Max,(double)Min,inputFrom,Incr1,outFrom,BinCount,Len);
   	}
}

void UTL_VP::Histogram(const IntS& Max,const IntS& Min,const IntS1D& Array1,const UnsignedS& Incr1,
				IntS1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkHistogramParams(inArraySize,Incr1,outArraySize,BinCount,Len)
		||  !checkHistogramMinMax(Max,Min,NO_SITES))
    	return;

	const int *inputFrom, *inputTo;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	histogram_tmpl((int)Max,(int)Min,inputFrom,Incr1,outFrom,BinCount,Len);
   	}
}

void UTL_VP::Histogram(const UnsignedS& Max,const UnsignedS& Min,const UnsignedS1D& Array1,const UnsignedS& Incr1,
				UnsignedS1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkHistogramParams(inArraySize,Incr1,outArraySize,BinCount,Len)
		||  !checkHistogramMinMax(Max,Min,NO_SITES))
    	return;

	const unsigned int *inputFrom, *inputTo;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	histogram_tmpl((unsigned int)Max,(unsigned int)Min,inputFrom,Incr1,outFrom,BinCount,Len);
   	}
}

void UTL_VP::Histogram(const FloatM& Max,const FloatM& Min,const FloatM1D& Array1,const UnsignedS& Incr1,
				FloatM1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	bool check = true;
	if (!checkHistogramParams(inArraySize,Incr1,outArraySize,BinCount,Len))
        check = false;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	 if (!checkHistogramMinMax(Max[*si1],Min[*si1],*si1))
             check = false;
    if (!check)
    	return;
   	UTL_MT_Stack stack;
    stack.Push (Max);
    stack.Push (Min);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (BinCount);
    stack.Push (Len);
	UTL_MT_Execute (histogram_double_m, stack);
}

void UTL_VP::Histogram(const IntM& Max,const IntM& Min,const IntM1D& Array1,const UnsignedS& Incr1,
				IntM1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	bool check = true;
	if (!checkHistogramParams(inArraySize,Incr1,outArraySize,BinCount,Len))
        check = false;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	 if (!checkHistogramMinMax(Max[*si1],Min[*si1],*si1))
             check = false;
    if (!check)
    	return;
   	UTL_MT_Stack stack;
    stack.Push (Max);
    stack.Push (Min);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (BinCount);
    stack.Push (Len);
	UTL_MT_Execute (histogram_int_m, stack);
}

void UTL_VP::Histogram(const UnsignedM& Max,const UnsignedM& Min,const UnsignedM1D& Array1,const UnsignedS& Incr1,
				UnsignedM1DRef Array2,const UnsignedS& BinCount,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	bool check = true;
	if (!checkHistogramParams(inArraySize,Incr1,outArraySize,BinCount,Len))
        check = false;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	 if (!checkHistogramMinMax(Max[*si1],Min[*si1],*si1))
             check = false;
    if (!check)
    	return;
   	UTL_MT_Stack stack;
    stack.Push (Max);
    stack.Push (Min);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (BinCount);
    stack.Push (Len);
	UTL_MT_Execute (histogram_unsigned_m, stack);
}


//*********************************************************
// UTL_VP::Swap function
//*********************************************************

//
// stack using helper function for multi-site Swap function with IntS parameters
//
static void swap_int_m(UTL_MT_StackS &stack)
{
    int *inputFrom, *inputTo;
	stack.PopInt(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    swap_tmpl(inputFrom,Incr1,outFrom,Incr2,Len);
}

//
// stack using helper function for multi-site Swap function with UnsignedS parameters
//
static void swap_unsigned_m(UTL_MT_StackS &stack)
{
    unsigned int *inputFrom, *inputTo;
	stack.PopUnsigned(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    unsigned int  *outFrom, *outTo;
	stack.PopUnsigned(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    swap_tmpl(inputFrom,Incr1,outFrom,Incr2,Len);
}

//
// stack using helper function for multi-site Swap function with FloatS parameters
//
static void swap_double_m(UTL_MT_StackS &stack)
{
    double *inputFrom, *inputTo;
	stack.PopFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    swap_tmpl(inputFrom,Incr1,outFrom,Incr2,Len);
}


void UTL_VP::Swap(IntS1DRef Array1,const UnsignedS& Incr1, IntS1DRef Array2, const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::Swap"))
    {	
    	return;
    }
   	
    int *inputFrom, *inputTo;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	swap_tmpl(inputFrom,Incr1,outFrom,Incr2,Len);
   	}
}

void UTL_VP::Swap(UnsignedS1DRef Array1,const UnsignedS& Incr1, UnsignedS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::Swap"))
    {	
    	return;
    }
   	
    unsigned int *inputFrom, *inputTo;
    unsigned int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	swap_tmpl(inputFrom,Incr1,outFrom,Incr2,Len);
   	}
	
}


void UTL_VP::Swap(FloatS1DRef Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::Swap"))
    {	
    	return;
    }
   	
    double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	swap_tmpl(inputFrom,Incr1,outFrom,Incr2,Len);
   	}
}

void UTL_VP::Swap(IntM1DRef Array1,const UnsignedS& Incr1,
		IntM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,
    			"UTL_VP::Swap"))
    		return;
   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (swap_int_m, stack);
}

void UTL_VP::Swap(UnsignedM1DRef Array1,const UnsignedS& Incr1,
		UnsignedM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,
    			"UTL_VP::Swap"))
    		return;
   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (swap_unsigned_m, stack);
}

void UTL_VP::Swap(FloatM1DRef Array1,const UnsignedS& Incr1,
		FloatM1DRef Array2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,
    			"UTL_VP::Swap"))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (swap_double_m, stack);
}

// Checking parameters for VP.GenerateRamp and VP.Set functions 
bool static check1_ArrayParams(
	unsigned int ArrSize1,const UnsignedS& Incr1,
	const UnsignedS& Len,const StringS& funcName)
{
	UTL_ErrorValueList values;
    bool ret = true;
    for (int i = 0; i < 3; i++)
    {
    	StringS  st;
    	bool fail = false;
    	if (i == 0 && !ArrSize1)
		{  st = "Array1 size"; fail = true;}
    	else if (i == 1 && !Incr1)
		{  st = "Incr1 size"; fail = true;}
    	else if (i == 2 && !Len)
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
	if ( ArrSize1 <= lastIndex1)
	{
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(ArrSize1)) );
	    values.push_back( UTL_ErrorValueInfo("Lastindex1",  lastIndex1) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
						funcName + " function - "
							"Array1 size must be greater of Lastindex1 value", UTL_VOID,
						NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}


//----------------------------------------
//Vector Processing Ramp function
//----------------------------------------

//
// stack using helper functions for multi-site Ramp function 
//
static void generateramp_f_m(UTL_MT_StackS &stack)
{
	const FloatS Offset = stack.PopConstFloatS();
	const FloatS Gain = stack.PopConstFloatS();
	double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
	const UnsignedS Incr1 = stack.PopConstUnsignedS();
	const UnsignedS Len = stack.PopConstUnsignedS();
	LTXC::Vp::GenerateRamp(Offset,Gain,outFrom,Incr1,Len);
}

static void generateramp_i_m(UTL_MT_StackS &stack)
{
	const IntS Offset = stack.PopConstIntS();
	const IntS Gain = stack.PopConstIntS();
	int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
	const UnsignedS Incr1 = stack.PopConstUnsignedS();
	const UnsignedS Len = stack.PopConstUnsignedS();
	LTXC::Vp::GenerateRamp(Offset,Gain,outFrom,Incr1,Len);
}

static void generateramp_u_m(UTL_MT_StackS &stack)
{
	const UnsignedS Offset = stack.PopConstUnsignedS();
	const UnsignedS Gain = stack.PopConstUnsignedS();
	unsigned int  *outFrom, *outTo;
	stack.PopUnsigned(outFrom, outTo);
	const UnsignedS Incr1 = stack.PopConstUnsignedS();
	const UnsignedS Len = stack.PopConstUnsignedS();
	LTXC::Vp::GenerateRamp(Offset,Gain,outFrom,Incr1,Len);
}

void UTL_VP::GenerateRamp(const FloatS& Offset,const FloatS& Gain,FloatS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	
	if (!check1_ArrayParams(ArraySize1,Incr1,Len,"UTL_VP::GenerateRamp"))
	{
		return;
	}
	
	double *outFrom, *outTo;
	if ( UTL_SV_Helpers::GetPointers(Array1, outFrom, outTo) )
	{
		LTXC::Vp::GenerateRamp(Offset,Gain,outFrom,Incr1,Len);
	}
}

void UTL_VP::GenerateRamp(const FloatM& Offset,const FloatM& Gain,FloatM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	if (!check1_ArrayParams(ArraySize1,Incr1,Len,"UTL_VP::GenerateRamp"))
	{	
		return;
	}
	
	UTL_MT_Stack stack;
	stack.Push (Offset);
	stack.Push (Gain);
	stack.Push (Array1);
	stack.Push (Incr1);
	stack.Push (Len);
	UTL_MT_Execute (generateramp_f_m, stack);
}

void UTL_VP::GenerateRamp(const IntS& Offset,const IntS& Gain,IntS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	
	if (!check1_ArrayParams(ArraySize1,Incr1,Len,"UTL_VP::GenerateRamp"))
	{	
		return;
	}
	
	int *outFrom, *outTo;
	if ( UTL_SV_Helpers::GetPointers(Array1, outFrom, outTo) )
	{
		LTXC::Vp::GenerateRamp(Offset,Gain,outFrom,Incr1,Len);
	}
}

void UTL_VP::GenerateRamp(const IntM& Offset,const IntM& Gain,IntM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	if (!check1_ArrayParams(ArraySize1,Incr1,Len,"UTL_VP::GenerateRamp"))
	{	
		return;
	}
	
	UTL_MT_Stack stack;
	stack.Push (Offset);
	stack.Push (Gain);
	stack.Push (Array1);
	stack.Push (Incr1);
	stack.Push (Len);
	UTL_MT_Execute (generateramp_i_m, stack);
}

void UTL_VP::GenerateRamp(const UnsignedS& Offset,const UnsignedS& Gain,UnsignedS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	
	if (!check1_ArrayParams(ArraySize1,Incr1,Len,"UTL_VP::GenerateRamp"))
	{	
		return;
	}
	
	unsigned int *outFrom, *outTo;
	if ( UTL_SV_Helpers::GetPointers(Array1, outFrom, outTo) )
	{
		LTXC::Vp::GenerateRamp(Offset,Gain,outFrom,Incr1,Len);
	}
	
}

void UTL_VP::GenerateRamp(const UnsignedM& Offset,const UnsignedM& Gain,UnsignedM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	if (!check1_ArrayParams(ArraySize1,Incr1,Len,"UTL_VP::GenerateRamp"))
	{	
		return;
	}
	
	UTL_MT_Stack stack;
	stack.Push (Offset);
	stack.Push (Gain);
	stack.Push (Array1);
	stack.Push (Incr1);
	stack.Push (Len);
	UTL_MT_Execute (generateramp_u_m, stack);
}

//----------------------------------------
//Vector Processing Set function
//----------------------------------------

//
// stack using helper function for multi-site Set function 
//
static void set_f_m(UTL_MT_StackS &stack)
{
	const FloatS Value = stack.PopConstFloatS();
	double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
	const UnsignedS Incr1 = stack.PopConstUnsignedS();
	const UnsignedS Len = stack.PopConstUnsignedS();
	LTXC::Vp::Set(Value,outFrom,Incr1,Len);
}

static void set_i_m(UTL_MT_StackS &stack)
{
	const IntS Value = stack.PopConstIntS();
	int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
	const UnsignedS Incr1 = stack.PopConstUnsignedS();
	const UnsignedS Len = stack.PopConstUnsignedS();
	LTXC::Vp::Set(Value,outFrom,Incr1,Len);
}

static void set_u_m(UTL_MT_StackS &stack)
{
	const UnsignedS Value = stack.PopConstUnsignedS();
	unsigned int  *outFrom, *outTo;
	stack.PopUnsigned(outFrom, outTo);
	const UnsignedS Incr1 = stack.PopConstUnsignedS();
	const UnsignedS Len = stack.PopConstUnsignedS();
	LTXC::Vp::Set(Value,outFrom,Incr1,Len);
}

void UTL_VP::Set(const FloatS& Value,FloatS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();

	if (!check1_ArrayParams(ArraySize1,Incr1,Len,"UTL_VP::Set"))
	{	
		return;
	}
		
	double *outFrom, *outTo;
	if ( UTL_SV_Helpers::GetPointers(Array1, outFrom, outTo) )
	{
		LTXC::Vp::Set(Value,outFrom,Incr1,Len);
	}
}

void UTL_VP::Set(const FloatM& Value,FloatM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	if (!check1_ArrayParams(ArraySize1,Incr1,Len,"UTL_VP::Set"))
	{	
		return;
	}

	UTL_MT_Stack stack;
	stack.Push (Value);
	stack.Push (Array1);
	stack.Push (Incr1);
	stack.Push (Len);
	UTL_MT_Execute (set_f_m, stack);

}

void UTL_VP::Set(const IntS& Value,IntS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();

	if (!check1_ArrayParams(ArraySize1,Incr1,Len,"UTL_VP::Set"))
	{	
		return;
	}
		
	int *outFrom, *outTo;
	if ( UTL_SV_Helpers::GetPointers(Array1, outFrom, outTo) )
	{
		LTXC::Vp::Set(Value,outFrom,Incr1,Len);
	}
}

void UTL_VP::Set(const IntM& Value,IntM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	if (!check1_ArrayParams(ArraySize1,Incr1,Len,"UTL_VP::Set"))
	{	
		return;
	}

	UTL_MT_Stack stack;
	stack.Push (Value);
	stack.Push (Array1);
	stack.Push (Incr1);
	stack.Push (Len);
	UTL_MT_Execute (set_i_m, stack);
}

void UTL_VP::Set(const UnsignedS& Value,UnsignedS1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int ArraySize1 = Array1.GetSize();

	if (!check1_ArrayParams(ArraySize1,Incr1,Len,"UTL_VP::Set"))
	{	
		return;
	}
		
	unsigned int *outFrom, *outTo;
	if ( UTL_SV_Helpers::GetPointers(Array1, outFrom, outTo) )
	{
		LTXC::Vp::Set(Value,outFrom,Incr1,Len);
	}

}

void UTL_VP::Set(const UnsignedM& Value,UnsignedM1DRef Array1,const UnsignedS& Incr1,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int ArraySize1 = Array1.GetSize();
	if (!check1_ArrayParams(ArraySize1,Incr1,Len,"UTL_VP::Set"))
	{	
		return;
	}

	UTL_MT_Stack stack;
	stack.Push (Value);
	stack.Push (Array1);
	stack.Push (Incr1);
	stack.Push (Len);
	UTL_MT_Execute (set_u_m, stack);
}


