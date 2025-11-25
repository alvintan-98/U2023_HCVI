// ****************************** Unison ***************************************
// FFT.cpp
// Source for array FFT and inverse FFT functions. 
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
#include "cosmos/math/Math.h"


bool static checkFFTParams(unsigned int inArrSize,	unsigned int outArrSize, 
		const UnsignedS& Incr1,const UnsignedS& Incr2, 
		const UnsignedS& Len)
{
	UTL_ErrorValueList values;
    bool ret = true;
    const StringS funcName("UTL_VP::FFT");
    if (!LTXC::Vp::checkCommonParams(inArrSize,outArrSize,Incr1,Incr2,Len,funcName))
    	return false;
	unsigned int len = Len;
	if (len & (len -1)) 	// Len is not a power of 2
	{	
	    values.push_back( UTL_ErrorValueInfo("Len", Len) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len parameter is not a power of 2", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if (Len > 1048576) 	// 2^20
	{	
	    values.push_back( UTL_ErrorValueInfo("Len", Len) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len parameter is more than 2^20", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( inArrSize <= (Len - 1)*Incr1 )
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index", (Len - 1)*Incr1) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array1 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( outArrSize <=  (Len*Incr2 + 1))
	{
	    values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(outArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index",  (Len*Incr2 + 1)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array2 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}



bool static checkInverseFFTParams(unsigned int inArrSize,	unsigned int outArrSize, 
		const UnsignedS& Incr1,const UnsignedS& Incr2, 
		const UnsignedS& Len)
{
	UTL_ErrorValueList values;
    bool ret = true;
    const StringS funcName("UTL_VP::InverseFFT");
    if (!LTXC::Vp::checkCommonParams(inArrSize,outArrSize,Incr1,Incr2,Len,funcName))
    	return false;
	unsigned int len = Len;
	if (len & (len -1)) 	// Len is not a power of 2
	{	
	    values.push_back( UTL_ErrorValueInfo("Len", Len) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len parameter is not a power of 2", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if (Len > 1048576) 	// 2^20
	{	
	    values.push_back( UTL_ErrorValueInfo("Len", Len) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len parameter is more than 2^20", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( inArrSize <= (Len*Incr1 + 1) )
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index", Len*Incr1 + 1) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array1 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( outArrSize <=  (Len - 1)*Incr2)
	{
	    values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(outArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index",  (Len - 1)*Incr2) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array2 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}



//*********************************************************
// UTL_VP::FFT function
//*********************************************************
void UTL_VP::FFT(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkFFTParams(inArraySize,outArraySize,Incr1,Incr2,Len))
    {	
    	return;
    }
    
    const double *inputFrom, *inputTo;
    double  *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Cosmos::Math::Fft(inputFrom,Incr1,outFrom,Incr2,Len);
   	}
}
//
// stack using helper function for multi-site FFT function with FloatS parameters
//
static void sfft_m(UTL_MT_StackS &stack)
{
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    LTXC::Cosmos::Math::Fft(inputFrom,Incr1,outFrom,Incr2,Len);
}


void UTL_VP::FFT(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!checkFFTParams(inArraySize,outArraySize,Incr1,Incr2,Len))
    		return;

    UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (sfft_m, stack);
}

//*********************************************************
// UTL_VP::InverseFFT function
//*********************************************************

void UTL_VP::InverseFFT(const FloatS1D& Array1,const UnsignedS& Incr1,FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();

	if (!checkInverseFFTParams(inArraySize,outArraySize,Incr1,Incr2,Len))
    {	
    	return;
    }
   	
    const double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Cosmos::Math::InverseFft(inputFrom,Incr1,outFrom,Incr2,Len);
   	}
}


//
// stack using helper function for multi-site InverseFFT function with FloatS parameters
//
static void sift_m(UTL_MT_StackS &stack)
{
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    LTXC::Cosmos::Math::InverseFft(inputFrom,Incr1,outFrom,Incr2,Len);
}


void UTL_VP::InverseFFT(const FloatM1D& Array1,const UnsignedS& Incr1,FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
   	if (!checkInverseFFTParams(inArraySize,outArraySize,Incr1,Incr2,Len))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (sift_m, stack);
}
