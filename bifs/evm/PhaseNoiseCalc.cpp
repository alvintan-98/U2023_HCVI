// ****************************** Unison ***************************************
// PhaseNoiseCalc.cpp
// Source for modulation testing bif functions
// ****************************** Unison ***************************************

#include "Unison.h"
#include <MtStack.h>
#include "vector"
#include "UnisonErrors.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include "internal/Evm.h"

/*
* Shows an error message in case of invalid  ReturnWhat parameter
*/

bool static checkParams(const IntS& ReturnWhat, SITE site)
{
    bool ret = true;
	if( ReturnWhat < 0 || ReturnWhat > 5)
	{	
		UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo( "ReturnWhat", ReturnWhat ) );
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, 
		            "PhaseNoiseCalc function - "
		            "ReturnWhat must be between 1 and 5 inclusive", 
		    	    site, values, __FILE__, __LINE__);
	    ret = false;
	}
    return ret;
}

/*
* PhaseNoiseCalc function computes the relative phase noise at offset frequencies (OffsetFreqArray)
* from the carrier measured frequency (FreqMsr). It also passes back the measured
* frequency of the IF carrier.
*
* UTL_EVM::PhaseNoiseCalc (single-site version)
*/
FloatS1D UTL_EVM::PhaseNoiseCalc(const FloatS1D& SigArray, const FloatS& SampleRate, FloatSRef FreqMsr, 
							 const FloatS& VideoBW, const FloatS1D& OffsetFreqArray, 
							 const BoolS& WindowOn, const IntS& ReturnWhat)
{
    UTL_TRACE_BIFS_SSITE();   
    
	if( !checkParams( ReturnWhat, NO_SITES ) )
		return FloatS1D();


	int sigArraySize = SigArray.GetSize();
	int offsFreqArraySize = OffsetFreqArray.GetSize();
	
	int outDataSize = 0;

	switch(ReturnWhat){
	case 1:
	case 2:
	    outDataSize = sigArraySize/2 +1; 
		break;
	case 3:
	    outDataSize = offsFreqArraySize;	    
	   break;
	case 4:
	    outDataSize = 2;	    
	   break;
	case 5:
	   outDataSize = sigArraySize; 
	   break;
	}

	FloatS1D OutData(outDataSize, 0);

	const double  *sigArrayFrom, *sigArrayTo, *offsetFreqFrom, *offsetFreqTo;
	double  *outDataFrom, *outDataTo;

   	if (UTL_SV_Helpers::GetPointers(SigArray, sigArrayFrom, sigArrayTo) && 
		UTL_SV_Helpers::GetPointers(OffsetFreqArray, offsetFreqFrom, offsetFreqTo) &&
		UTL_SV_Helpers::GetPointers(OutData, outDataFrom, outDataTo))
	{

		double freqMsr;
		LTXC::Evm::PhaseNoiseCalculation(sigArrayFrom, sigArraySize, SampleRate, &freqMsr, VideoBW, 
								 offsetFreqFrom, offsFreqArraySize, 
								 WindowOn, 
											ReturnWhat, 
											outDataFrom, 
											outDataSize);
		FreqMsr = freqMsr;

	}      

	return OutData;    
}

/*
* stack using helper function for multi-site PhaseNoiseCalc function
*/

static void phasenoisecalc_m (UTL_MT_StackS& stack)
{
	const double  *sigArrayFrom, *sigArrayTo, *offsetFreqFrom, *offsetFreqTo;
	double  *outDataFrom, *outDataTo;		
	
	stack.PopConstFloat (sigArrayFrom, sigArrayTo);
	int SampleRate = stack.PopConstFloatS();
	FloatS& FreqMsr = stack.PopFloatS ();
	FloatS VideoBW = stack.PopConstFloatS();
	stack.PopConstFloat (offsetFreqFrom, offsetFreqTo);
	bool WindowOn = stack.PopConstBoolS();
	int ReturnWhat = stack.PopConstIntS();
	stack.PopFloat (outDataFrom, outDataTo);

	double freqMsr;
	LTXC::Evm::PhaseNoiseCalculation(sigArrayFrom, sigArrayTo - sigArrayFrom, SampleRate, 
										&freqMsr, VideoBW, offsetFreqFrom, offsetFreqTo - offsetFreqFrom, 
								 WindowOn, ReturnWhat, outDataFrom, outDataTo - outDataFrom);

	FreqMsr = freqMsr;
	
}
//
// UTL_EVM::PhaseNoiseCalc (multi-site version)
//
FloatM1D UTL_EVM::PhaseNoiseCalc(const FloatM1D& SigArray, const FloatS& SampleRate, FloatSRef FreqMsr, 
							 const FloatS& VideoBW, const FloatM1D& OffsetFreqArray, 
							 const BoolS& WindowOn, const IntS& ReturnWhat)
{
    UTL_TRACE_BIFS_MSITE();   
    
	if( !checkParams( ReturnWhat, NO_SITES ) )
		return FloatS1D();


	int sigArraySize = SigArray.GetSize();
	int offsFreqArraySize = OffsetFreqArray.GetSize();
	
	int outDataSize = 0;

	switch(ReturnWhat){
	case 1:
	case 2:
	    outDataSize = sigArraySize/2 +1; 
		break;
	case 3:
	    outDataSize = offsFreqArraySize;	    
	   break;
	case 4:
	    outDataSize = 2;	    
	   break;
	case 5:
	   outDataSize = sigArraySize; 
	   break;
	}

	FloatM1D OutData(outDataSize, 0);

	UTL_MT_Stack stack;
	stack.Push (SigArray);
	stack.Push (SampleRate);
	stack.Push (FreqMsr);
	stack.Push (VideoBW);
	stack.Push (OffsetFreqArray);
	stack.Push (WindowOn);
	stack.Push (ReturnWhat);
	stack.Push (OutData);
	UTL_MT_Execute (phasenoisecalc_m, stack);
	
	return OutData;
}


