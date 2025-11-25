// ****************************** Unison ***************************************
// TypeCast.cpp
// Source for array typecast, round,truncate functions. 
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


static const int FRACT_DOUBLE_MAX_BITS = 32;
static const int FRACT_MIN_BITS = 4;
static const int FRACT_FLOAT_MAX_BITS = 20;


bool static checkBitsParam(const UnsignedS& Bits,const StringS& funcName)
{
	UTL_ErrorValueList values;
    bool ret = true;
    if( Bits < FRACT_MIN_BITS || Bits > FRACT_DOUBLE_MAX_BITS)
	{	
        values.push_back (UTL_ErrorValueInfo("Bits", Bits));
        values.push_back (UTL_ErrorValueInfo("Min constraint", FloatS(FRACT_MIN_BITS)));
        values.push_back (UTL_ErrorValueInfo("Max constraint", FloatS(FRACT_DOUBLE_MAX_BITS)));
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Value out of range", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
    return ret;
}


//-------------------------------------------------
// Fraction to float vector processing function
//-------------------------------------------------
void UTL_VP::FractionalToFloat(const IntS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2, 
		                         const UnsignedS& Len,const UnsignedS& Bits)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::FractionalToFloat")
		   || !checkBitsParam(Bits,"UTL_VP::FractionalToFloat"))
    {	
    	return;
    }
   	
    const int *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::FractionalToFloat(inputFrom,Incr1,outFrom,Incr2,Len,Bits);
   	}
}


//
// stack using helper function for multi-site FractionalToFloat function with FloatS parameters
//
static void fractionaltofloatInt_m(UTL_MT_StackS &stack)
{
    const int *inputFrom, *inputTo;
	stack.PopConstInt(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
    const UnsignedS Bits = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    LTXC::Vp::FractionalToFloat(inputFrom,Incr1,outFrom,Incr2,Len,Bits);
}



void UTL_VP::FractionalToFloat(const IntM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,
					const UnsignedS& Len,const UnsignedS& Bits)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::FractionalToFloat")
			|| !checkBitsParam(Bits,"UTL_VP::FractionalToFloat"))
    {	
    	return;
    }

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
    stack.Push (Bits);
	UTL_MT_Execute (fractionaltofloatInt_m, stack);
}

void UTL_VP::FractionalToFloat(const UnsignedS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,
								 const UnsignedS& Len,const UnsignedS& Bits)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::FractionalToFloat")
			|| !checkBitsParam(Bits,"UTL_VP::FractionalToFloat"))
    {	
    	return;
    }
   	
    const unsigned int *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::FractionalToFloat(inputFrom,Incr1,outFrom,Incr2,Len,Bits);
   	}
}

//
// stack using helper function for multi-site FractionalToFloat function with FloatS parameters
//
static void fractionaltofloatUInt_m(UTL_MT_StackS &stack)
{
    const unsigned int *inputFrom, *inputTo;
	stack.PopConstUnsigned(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
    const UnsignedS Bits = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    LTXC::Vp::FractionalToFloat(inputFrom,Incr1,outFrom,Incr2,Len,Bits);
}


void UTL_VP::FractionalToFloat(const UnsignedM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,
								 const UnsignedS& Len,const UnsignedS& Bits)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::FractionalToFloat")
			|| !checkBitsParam(Bits,"UTL_VP::FractionalToFloat"))
    {	
    	return;
    }

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
    stack.Push (Bits);
	UTL_MT_Execute (fractionaltofloatUInt_m, stack);
}


//-------------------------------------------------
// Float to Fractional vector processing function
//-------------------------------------------------


void UTL_VP::FloatToFractional(const FloatS1D& Array1,const UnsignedS& Incr1,IntS1DRef Array2,const UnsignedS& Incr2, 
		                         const UnsignedS& Len,const UnsignedS& Bits)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::FloatToFractional")
		   || !checkBitsParam(Bits,"UTL_VP::FloatToFractional"))
    {	
    	return;
    }
   	
    const double *inputFrom, *inputTo;
    int *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::FloatToFractional(inputFrom,Incr1,outFrom,Incr2,Len,Bits);
   	}
	
}


//
// stack using helper function for multi-site FloatToFractional function with FloatS parameters
//
static void floattofractionInt_m(UTL_MT_StackS &stack)
{
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    int  *outFrom, *outTo;
	stack.PopInt(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
    const UnsignedS Bits = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    LTXC::Vp::FloatToFractional(inputFrom,Incr1,outFrom,Incr2,Len,Bits);
}


void UTL_VP::FloatToFractional(const FloatM1D& Array1,const UnsignedS& Incr1,IntM1DRef Array2,const UnsignedS& Incr2, 
		                         const UnsignedS& Len,const UnsignedS& Bits)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::FloatToFractional")
			|| !checkBitsParam(Bits,"UTL_VP::FloatToFractional"))
    {	
    	return;
    }

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
    stack.Push (Bits);
	UTL_MT_Execute (floattofractionInt_m, stack);
}


//----------------------------------------
//Vector Processing Round function
//----------------------------------------

void UTL_VP::Round(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::Round"))
    {	
    	return;
    }
   	
    const double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::Round(inputFrom,Incr1,outFrom,Incr2,Len);
   	}
}

//
// stack using helper function for multi-site Round function 
//
static void round_m(UTL_MT_StackS &stack)
{
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    LTXC::Vp::Round(inputFrom,Incr1,outFrom,Incr2,Len);
}


void UTL_VP::Round(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::Round"))
    {	
    	return;
    }

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (round_m, stack);
}

//----------------------------------------
//Vector Processing LegacyRound function
//----------------------------------------

void UTL_VP::LegacyRound(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::LegacyRound"))
    {	
    	return;
    }
   	
    const double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::LegacyRound(inputFrom,Incr1,outFrom,Incr2,Len);
   	}
}

//
// stack using helper function for multi-site LegacyRound function 
//
static void legacyround_m(UTL_MT_StackS &stack)
{
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    LTXC::Vp::LegacyRound(inputFrom,Incr1,outFrom,Incr2,Len);
}


void UTL_VP::LegacyRound(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::LegacyRound"))
    {	
    	return;
    }

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (legacyround_m, stack);
}


//----------------------------------------
//Vector Processing Truncate function
//----------------------------------------

void UTL_VP::Truncate(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::Truncate"))
    {	
    	return;
    }
   	
    const double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::Truncate(inputFrom,Incr1,outFrom,Incr2,Len);
   	}
}

//
// stack using helper function for multi-site Round function 
//
static void truncate_m(UTL_MT_StackS &stack)
{
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    LTXC::Vp::Truncate(inputFrom,Incr1,outFrom,Incr2,Len);
}


void UTL_VP::Truncate(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (!LTXC::Vp::checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,"UTL_VP::Truncate"))
    {	
    	return;
    }

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (truncate_m, stack);
}

