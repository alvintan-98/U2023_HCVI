// ****************************** Unison ***************************************
// Integration.cpp
// Source for array integration functions. 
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

enum eVpFuncType {TRAPEZ_FUNC, SIMPSONS_FUNC};


static void msgSameArray(const StringS& funcName )
{
	UTL_ErrorValueList values;
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
    funcName + " function - "
    "Array1 and Array2 cannot be the same arrays", UTL_VOID,
    NO_SITES, values, __FILE__, __LINE__);
}


static bool checkFuncParams(unsigned int inArrSize,unsigned int outArrSize,
		const UnsignedS& Incr1,const UnsignedS& Incr2, const UnsignedS& Len,
		const StringS& funcName,eVpFuncType type)
{
	UTL_ErrorValueList values;
    bool ret = true;
    unsigned int lastIndex1 = 0;
    
    if (!LTXC::Vp::checkCommonParams(inArrSize,outArrSize,Incr1,Incr2,Len,funcName))
      return false;
    
    if (Len > 0)
    {	
        if (type == TRAPEZ_FUNC)
        	lastIndex1 = Len*Incr1;
        else if (type == SIMPSONS_FUNC)  
            lastIndex1 = Len*2*Incr1;
    }
	if ( inArrSize <= lastIndex1 )
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex1)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array1 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( outArrSize <= (Len-1)*Incr2)
	{
	    values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(outArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index",  (Len-1)*Incr2) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array2 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}


//
// stack using helper function for multi-site Trapezoidal function
//
static void trapezoidal_m(UTL_MT_StackS &stack)
{
    const double step = stack.PopConstFloatS();
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    LTXC::Vp::Trapezoidal(step,inputFrom,Incr1,outFrom,Incr2,Len);
}


//
// stack using helper function for multi-site Trapezoidal function
//
static void simpsons_m(UTL_MT_StackS &stack)
{
    const double step = stack.PopConstFloatS();
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm to do the real work.
    LTXC::Vp::Simpsons(step,inputFrom,Incr1,outFrom,Incr2,Len);
}



void UTL_VP::Trapezoidal(const FloatS& IntegrationStep,const FloatS1D& Array1,const UnsignedS& Incr1,
				FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (UTL_SV_Helpers::GetPointer(Array1) == UTL_SV_Helpers::GetPointer(Array2))
	{	
		msgSameArray("UTL_VP::Trapezoidal");
		return;
	}	
	if (!checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,
			"UTL_VP::Trapezoidal",TRAPEZ_FUNC))
    {	
    	return;
    }
   	
    const  double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::Trapezoidal(double(IntegrationStep),inputFrom,Incr1,outFrom,Incr2,Len);
   	}
	
}

void UTL_VP::Trapezoidal(const FloatM& IntegrationStep,const FloatM1D& Array1,const UnsignedS& Incr1,
				FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (UTL_SV_Helpers::GetPointer(Array1) == UTL_SV_Helpers::GetPointer(Array2))
	{	
		msgSameArray("UTL_VP::Trapezoidal");
		return;
	}	
   	if (!checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,
    			"UTL_VP::Trapezoidal",TRAPEZ_FUNC))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (IntegrationStep);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (trapezoidal_m, stack);
}


/**
 * This procedure performs a Simpson's rule integration. It integrates 
 * the values in Array1, using integration step size IntegrationStep,
 * and puts the result into Array2. 
 * The output vector is assumed to start at zero, and the simpsons
 * rule is used to form the first integration. 
 * IntegrationStep,Array1 and Array2 must all be of type FloatS.
 * Note: Array1 and Array2 may not be the same array.
 *  
*/


void UTL_VP::Simpsons(const FloatS& IntegrationStep,const FloatS1D& Array1,const UnsignedS& Incr1,
				FloatS1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (UTL_SV_Helpers::GetPointer(Array1) == UTL_SV_Helpers::GetPointer(Array2))
	{	
		msgSameArray("UTL_VP::Simpsons");
		return;
	}	
	if (!checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,
			"UTL_VP::Simpsons",SIMPSONS_FUNC))
    {	
    	return;
    }
   	
    const  double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(Array1, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(Array2, outFrom, outTo) )
   	{
    	LTXC::Vp::Simpsons(double(IntegrationStep),inputFrom,Incr1,outFrom,Incr2,Len);
   	}
	
}

void UTL_VP::Simpsons(const FloatM& IntegrationStep,const FloatM1D& Array1,const UnsignedS& Incr1,
				FloatM1DRef Array2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = Array1.GetSize();
	unsigned int outArraySize = Array2.GetSize();
	if (UTL_SV_Helpers::GetPointer(Array1) == UTL_SV_Helpers::GetPointer(Array2))
	{	
		msgSameArray("UTL_VP::Simpsons");
		return;
	}	
   	if (!checkFuncParams(inArraySize,outArraySize,Incr1,Incr2,Len,
    			"UTL_VP::Simpsons",SIMPSONS_FUNC))
    		return;

   	UTL_MT_Stack stack;
    stack.Push (IntegrationStep);
    stack.Push (Array1);
    stack.Push (Incr1);
    stack.Push (Array2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (simpsons_m, stack);
}
