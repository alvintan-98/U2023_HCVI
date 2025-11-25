// ****************************** Unison ***************************************
// SettlingTimeCalc.cpp
// Source for cals settling time of amplitude/frequance in arrray data. 
// ****************************** Unison ***************************************
#include "Unison.h"
#include <MtStack.h>
#include "UTL_TracerExtensions.h"
#include "Profiler/ProfilerTimer.hxx"
#include <math.h>
#include "internal/Math.h"
#include <complex>
#include "vector"
#include "UnisonErrors.h"

    
bool static checkSettlingTimeCalcParams(unsigned int inArrSize,
		const FloatS& SampleFreq,const UnsignedS& Smoothing,
		const FloatS& SettledPct,unsigned int outArrSize,SITE site)
{
	UTL_ErrorValueList values;
    bool ret = true;
    const StringS funcName("UTL_VP::SettlingTimeCalc");  
	if (inArrSize < 2)
	{	
	    values.push_back( UTL_ErrorValueInfo("DataArray size", IntS(inArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "DataArray size cannot be less than 2", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    values.clear();
	    ret = false;
	}
	else if (inArrSize % 2)
	{	
	    values.push_back( UTL_ErrorValueInfo("DataArray size", IntS(inArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "DataArray size cannot be odd", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    values.clear();
	    ret = false;
	}	
	if (outArrSize < 2)
	{	
	    values.push_back( UTL_ErrorValueInfo("OutputVsTime size", IntS(outArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "OutputVsTime array size cannot be less than 2", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    values.clear();
	    ret = false;
	}		
    if (SampleFreq <= 0 )
    {	
	    values.push_back( UTL_ErrorValueInfo("SampleFreq", SampleFreq) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "SampleFreq value must be greater of 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    values.clear();
	    ret = false;
    }    
    if (SettledPct < 0 || SettledPct > 100 )
    {	
	    values.push_back( UTL_ErrorValueInfo("SettledPct", SettledPct) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "SettledPct value must be between 0 and 100", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    values.clear();
	    ret = false;
    }    
	if ((Smoothing > 0) && (Smoothing > (outArrSize - 2)) )
	{
	    values.push_back( UTL_ErrorValueInfo("Smoothing", Smoothing) );
	    values.push_back( UTL_ErrorValueInfo("OutputVsTime array size", UnsignedS(outArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Smoothing value must be less or equal to value (OutputVsTime array size-2)", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    values.clear();
	    ret =  false;
	}
	if ( inArrSize != outArrSize )
	{	
	    values.push_back( UTL_ErrorValueInfo("DataArray size", UnsignedS(inArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("OutputVsTime array size", UnsignedS(outArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "OutputVsTime array size must be equal DataArray size", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}



FloatS UTL::UTL_MATH::SettlingTimeCalc(CalcTypeS CalcType,const FloatS1D& DataArray,const FloatS& SampleFreq,
		const UnsignedS& Smoothing,const FloatS& SettledPct,FloatS1DRef OutputVsTime)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
	unsigned int inArraySize = DataArray.GetSize();
	unsigned int outArraySize = OutputVsTime.GetSize();

	FloatS time(0);
	if (!checkSettlingTimeCalcParams(inArraySize,SampleFreq,Smoothing,SettledPct,outArraySize,NO_SITES))
    {	
    	return time;
    }
   	
    const double *inputFrom, *inputTo;
    double *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(DataArray, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(OutputVsTime, outFrom, outTo) )
   	{
    	time = LTXC::Math::SettlingTimeCalc((int)CalcType,inputFrom, inArraySize,SampleFreq,Smoothing,SettledPct,outFrom);
   	}
    return time;
}


//
// stack using helper function for multi-site SettlingTimeCalc function
//
static void SettlingTimeCacl_m(UTL_MT_StackS &stack)
{
    IntS CalcType = stack.PopIntS();
    const double *inputFrom, *inputTo;
	stack.PopConstFloat(inputFrom, inputTo);
    const FloatS SampleFreq = stack.PopConstFloatS();
    const UnsignedS Smoothing = stack.PopConstUnsignedS();
    const FloatS SettledPct = stack.PopConstFloatS();
    double  *outFrom, *outTo;
	stack.PopFloat(outFrom, outTo);
	FloatS& time = stack.PopFloatS ();	
 	// Call the actual algorithm to do the real work.
	time = LTXC::Math::SettlingTimeCalc(CalcType,inputFrom, inputTo-inputFrom,SampleFreq,Smoothing,SettledPct,outFrom);
}


FloatM UTL::UTL_MATH::SettlingTimeCalc(CalcTypeS CalcType,const FloatM1D& DataArray,const FloatM& SampleFreq,
		const UnsignedM& Smoothing,const FloatM& SettledPct,FloatM1DRef OutputVsTime)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inArraySize = DataArray.GetSize();
	unsigned int outArraySize = OutputVsTime.GetSize();
	FloatM time(0);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
    	if (!checkSettlingTimeCalcParams(inArraySize,SampleFreq[*si],Smoothing[*si],SettledPct[*si],outArraySize,*si))
    	{	
    		return time;
    	}
    }	
   	UTL_MT_Stack stack;
   	IntS CalcTypePush((int)CalcType);
    stack.Push (CalcTypePush);
    stack.Push (DataArray);
    stack.Push (SampleFreq);
    stack.Push (Smoothing);
    stack.Push (SettledPct);
    stack.Push (OutputVsTime);
    stack.Push (time);
	UTL_MT_Execute (SettlingTimeCacl_m, stack);
	return time;
}
