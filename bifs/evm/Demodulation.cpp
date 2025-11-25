// ****************************** Unison ***************************************
// Demodulation.cpp
// Source for Demodulation bif function
// ****************************** Unison ***************************************

#include "Unison.h"
#include <MtStack.h>
#include "list"
#include "bitset"
#include "VarSites.h"
#include "stdint.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include "internal/Evm.h"


//######################################################################
//###########    Local functions     ###################################
//######################################################################


/*
* stack using helper function for multi-site Demodulation80211b function
*/

static void demodulation80211b_m (UTL_MT_StackS& stack)
{
	const double *sigFrom, *sigTo;
	const double *filterFrom, *filterTo;	    
	double *conFrom = NULL, *conTo = NULL;
	double *evmFrom = NULL, *evmTo = NULL;
	unsigned int conSize = 0, evmSize = 0;
	
	
	stack.PopConstFloat (sigFrom, sigTo);
	stack.PopConstFloat (filterFrom, filterTo);
	const UnsignedS OverSample = stack.PopConstUnsignedS();
	int DataRate = stack.PopIntS();
	FloatS& EvmPk = stack.PopFloatS ();	
	int flag = stack.PopIntS();

	FloatS& EvmRms = stack.PopFloatS ();	

	if(flag & LTXC::Evm::EVM_PARAM)// get evm 
    {
    	stack.PopFloat (evmFrom, evmTo);
    	evmSize = evmTo - evmFrom;
    }
    if(flag & LTXC::Evm::CONS_PARAM) //get con
    {
    	stack.PopFloat (conFrom, conTo);
    	conSize = conTo - conFrom;
    }

		
	double evmRms;
	double evmPk;
	LTXC::Evm::Demodulation80211b(sigFrom,sigTo-sigFrom,filterFrom,filterTo-filterFrom,
		OverSample,DataRate,&evmPk,flag,&evmRms,conFrom,conSize,evmFrom,evmSize);

	if(flag & LTXC::Evm::RMS_PARAM)
		EvmRms = evmRms;
	EvmPk = evmPk;
}


FloatS UTL_EVM::Demodulation80211b(const FloatS1D& SigArray,const FloatS1D& FilterArray,
		const UnsignedS& OverSample,DataRateS DataRate)
{
	UTL_TRACE_BIFS_SSITE();
	double evmPk;
   	const double  *sigFrom, *sigTo, *filterFrom, *filterTo;
   	
   	if (UTL_SV_Helpers::GetPointers(SigArray, sigFrom, sigTo)
   	   	&& UTL_SV_Helpers::GetPointers(FilterArray, filterFrom, filterTo))
   	{
   		LTXC::Evm::Demodulation80211b(sigFrom,sigTo-sigFrom,filterFrom,filterTo-filterFrom,
   				OverSample,(int)DataRate,&evmPk);
   	}
   	return evmPk;
}


FloatS UTL_EVM::Demodulation80211b(const FloatS1D& SigArray,const FloatS1D& FilterArray,
		const UnsignedS& OverSample,DataRateS DataRate,
		FloatS1DRef ConArray)
{
	UTL_TRACE_BIFS_SSITE();
	double evmPk;
   	const double  *sigFrom, *sigTo, *filterFrom, *filterTo;
   	double *conFrom, *conTo;

   	int flag = LTXC::Evm::CONS_PARAM;
   	if (UTL_SV_Helpers::GetPointers(SigArray, sigFrom, sigTo)
   	   	&& UTL_SV_Helpers::GetPointers(FilterArray, filterFrom, filterTo)
   	   	&& UTL_SV_Helpers::GetPointers(ConArray, conFrom, conTo))
   	{
   	   	LTXC::Evm::Demodulation80211b(sigFrom,sigTo-sigFrom,filterFrom,filterTo-filterFrom,
   				OverSample,(int)DataRate,&evmPk,flag,NULL,conFrom,conTo-conFrom);
   	}
   	return evmPk;
}

FloatS UTL_EVM::Demodulation80211b(const FloatS1D& SigArray,const FloatS1D& FilterArray,
		const UnsignedS& OverSample,DataRateS DataRate,
		FloatSRef EvmRms)
{
	UTL_TRACE_BIFS_SSITE();
	double evmPk;
   	const double  *sigFrom, *sigTo, *filterFrom, *filterTo;
   	double evmRms;
   	
   	int flag = LTXC::Evm::RMS_PARAM;
   	if (UTL_SV_Helpers::GetPointers(SigArray, sigFrom, sigTo)
   	   	&& UTL_SV_Helpers::GetPointers(FilterArray, filterFrom, filterTo))
   	{
   		LTXC::Evm::Demodulation80211b(sigFrom,sigTo-sigFrom,filterFrom,filterTo-filterFrom,
   				OverSample,(int)DataRate,&evmPk,flag,&evmRms);
   	}
   	EvmRms = evmRms;   	
   	return evmPk;
}

FloatS UTL_EVM::Demodulation80211b(const FloatS1D& SigArray,const FloatS1D& FilterArray,
		const UnsignedS& OverSample,DataRateS DataRate,
		FloatSRef EvmRms,FloatS1DRef EvmArray)
{
	UTL_TRACE_BIFS_SSITE();
	double evmPk;
   	const double  *sigFrom, *sigTo, *filterFrom, *filterTo;
   	double evmRms;
   	double *evmFrom, *evmTo;
   	
   	int flag = LTXC::Evm::RMS_PARAM | LTXC::Evm::EVM_PARAM;
   	if (UTL_SV_Helpers::GetPointers(SigArray, sigFrom, sigTo)
   	   	&& UTL_SV_Helpers::GetPointers(FilterArray, filterFrom, filterTo)
   	   	&& UTL_SV_Helpers::GetPointers(EvmArray, evmFrom, evmTo))
   	{
   	   	LTXC::Evm::Demodulation80211b(sigFrom,sigTo-sigFrom,filterFrom,filterTo-filterFrom,
   				OverSample,(int)DataRate,&evmPk,flag,&evmRms,NULL,0,evmFrom,evmTo-evmFrom);
   	}
   	EvmRms = evmRms;   	
   	return evmPk;
}

FloatS UTL_EVM::Demodulation80211b(const FloatS1D& SigArray,const FloatS1D& FilterArray,
		const UnsignedS& OverSample,DataRateS DataRate,
		FloatS1DRef ConArray,FloatSRef EvmRms,FloatS1DRef EvmArray)
{
	UTL_TRACE_BIFS_SSITE();
	double evmPk;
   	const double  *sigFrom, *sigTo, *filterFrom, *filterTo;
   	double evmRms;
   	double *conFrom, *conTo;
   	double *evmFrom, *evmTo;

   	int flag = LTXC::Evm::CONS_PARAM | LTXC::Evm::RMS_PARAM | LTXC::Evm::EVM_PARAM;
   	if (UTL_SV_Helpers::GetPointers(SigArray, sigFrom, sigTo)
   	   	&& UTL_SV_Helpers::GetPointers(FilterArray, filterFrom, filterTo)
   	   	&& UTL_SV_Helpers::GetPointers(ConArray, conFrom, conTo)
   	   	&& UTL_SV_Helpers::GetPointers(EvmArray, evmFrom, evmTo))
   	{
   	   	LTXC::Evm::Demodulation80211b(sigFrom,sigTo-sigFrom,filterFrom,filterTo-filterFrom,
   				OverSample,(int)DataRate,&evmPk,flag,&evmRms,conFrom,conTo-conFrom,evmFrom,evmTo-evmFrom);
   	}
   	EvmRms = evmRms;   	
   	return evmPk;
}


//*************************************************
// Multisite versions of Demodulation function 
//*************************************************

FloatM UTL_EVM::Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM EvmPk;
    FloatM EvmRms;
    IntS Data_Rate ((int)DataRate);
    IntS Flag = 0;

   	UTL_MT_Stack stack;
    stack.Push (SigArray);
    stack.Push (FilterArray);
    stack.Push (OverSample);
    stack.Push (Data_Rate);
    stack.Push (EvmPk);
    stack.Push (Flag);
	stack.Push (EvmRms);
	UTL_MT_Execute (demodulation80211b_m, stack);
   	return EvmPk;
}


FloatM UTL_EVM::Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatM1DRef ConArray)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM EvmPk;
    FloatM EvmRms;
   	IntS Data_Rate ((int)DataRate);
   	IntS Flag = LTXC::Evm::CONS_PARAM;

	UTL_MT_Stack stack;
	stack.Push (SigArray);
	stack.Push (FilterArray);
	stack.Push (OverSample);
	stack.Push (Data_Rate);
	stack.Push (EvmPk);
	stack.Push (Flag);
	stack.Push (EvmRms);
	stack.Push (ConArray);
	UTL_MT_Execute (demodulation80211b_m, stack);
	
	return EvmPk;
}


FloatM UTL_EVM::Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatMRef EvmRms)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM EvmPk;
   	IntS Data_Rate ((int)DataRate);
   	IntS Flag = LTXC::Evm::RMS_PARAM;

	UTL_MT_Stack stack;
	stack.Push (SigArray);
	stack.Push (FilterArray);
	stack.Push (OverSample);
	stack.Push (Data_Rate);
	stack.Push (EvmPk);
	stack.Push (Flag);
	stack.Push (EvmRms);
	UTL_MT_Execute (demodulation80211b_m, stack);
	
	return EvmPk;

}


FloatM UTL_EVM::Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatMRef EvmRms, FloatM1DRef EvmArray)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM EvmPk;
   	IntS Data_Rate ((int)DataRate);
   	IntS Flag =  LTXC::Evm::RMS_PARAM | LTXC::Evm::EVM_PARAM;

	UTL_MT_Stack stack;
	stack.Push (SigArray);
	stack.Push (FilterArray);
	stack.Push (OverSample);
	stack.Push (Data_Rate);
	stack.Push (EvmPk);
	stack.Push (Flag);
	stack.Push (EvmRms);
	stack.Push (EvmArray);
	UTL_MT_Execute (demodulation80211b_m, stack);
	
	return EvmPk;
	
}


FloatM UTL_EVM::Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray, const UnsignedM& OverSample, DataRateS DataRate, FloatM1DRef ConArray, FloatMRef EvmRms, FloatM1DRef EvmArray)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM EvmPk;
   	IntS Data_Rate ((int)DataRate);
   	IntS Flag = LTXC::Evm::CONS_PARAM | LTXC::Evm::RMS_PARAM | LTXC::Evm::EVM_PARAM;

	UTL_MT_Stack stack;
	stack.Push (SigArray);
	stack.Push (FilterArray);
	stack.Push (OverSample);
	stack.Push (Data_Rate);
	stack.Push (EvmPk);
	stack.Push (Flag);
	stack.Push (EvmRms);
	stack.Push (EvmArray);
	stack.Push (ConArray);
	UTL_MT_Execute (demodulation80211b_m, stack);
	
	return EvmPk;
	
}

/////////////////////////////////////////////////
////
//// New 80211b demodulation BIFs with frequency correction
//// SPR 134423
/////////////////////////////////////////////////

static void demodulation80211b_freqcorr_m (UTL_MT_StackS& stack)
{
	const double *sigFrom, *sigTo;
	const double *filterFrom, *filterTo;
	double *conFrom = NULL, *conTo = NULL;
	double *evmFrom = NULL, *evmTo = NULL;
	unsigned int conSize = 0, evmSize = 0;
    double  *resultsFrom, *resultsTo;
	
	
	stack.PopConstFloat (sigFrom, sigTo);
	stack.PopConstFloat (filterFrom, filterTo);
	const UnsignedS OverSample = stack.PopConstUnsignedS();
	int DataRate = stack.PopIntS();

    stack.PopFloat (resultsFrom, resultsTo);

    IntS& CalcConstalElems = stack.PopIntS();

    int flag = stack.PopIntS();
    

    if(flag & LTXC::Evm::EVM_PARAM)// get evm 
    {
    	stack.PopFloat (evmFrom, evmTo);
    	evmSize = evmTo - evmFrom;
    }
    if(flag & LTXC::Evm::CONS_PARAM) //get con
    {
    	stack.PopFloat (conFrom, conTo);
    	conSize = conTo - conFrom;
    }
    
	const BoolS FreqCorrOn = stack.PopConstBoolS();

    int  calcConstalElems;

	LTXC::Evm::Demodulation80211b(sigFrom,sigTo-sigFrom,filterFrom,filterTo-filterFrom,
                                  OverSample,DataRate,
                                  resultsFrom,
                                  FreqCorrOn,
                                  &calcConstalElems,
                                  flag,
                                  conFrom,conSize,evmFrom,evmSize);
    
    CalcConstalElems = calcConstalElems;
}


bool static checkDemodulationParams(unsigned int sigArrSize,
                                    unsigned int filterArrSize,
                                    const UnsignedS& OverSample,
                                    SITE site)
{
	UTL_ErrorValueList values;
    bool ret = true;
	if (sigArrSize < filterArrSize)
	{	
	    values.push_back( UTL_ErrorValueInfo("Signal array size", IntS(sigArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Filter array size", IntS(filterArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "UTL_EVM::Demodulation80211b function - "
                        "Filter array shouldn't be longer than siganl array", UTL_VOID,
                         NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
    if(!(filterArrSize % 2))
	{
	    values.push_back( UTL_ErrorValueInfo("Filter array size", IntS(filterArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "UTL_EVM::Demodulation80211b function - "
                        "Filter array must be odd in length", UTL_VOID,
                         NO_SITES, values, __FILE__, __LINE__);
        ret = false;
    }
    if (sigArrSize/OverSample > MAX_SYMBOLS)
    {
        values.push_back( UTL_ErrorValueInfo("Signal array size", IntS(sigArrSize)) );
        values.push_back( UTL_ErrorValueInfo("Oversample", OverSample) );
        values.push_back( UTL_ErrorValueInfo("Max symbols", UnsignedS(MAX_SYMBOLS)) );
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    "UTL_EVM::Demodulation80211b function - "
                    "Signal array is too large! sigArrSize/OverSample should be less than max symbols", UTL_VOID,
                    site, values, __FILE__, __LINE__);
        ret = false;
    }
	return ret;
}

static void warnMsg(int calcConstalElems, unsigned int constArrSize)
{
    if ((unsigned)calcConstalElems > constArrSize)
    {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("ConstArrSize", UnsignedS(constArrSize)) );
        values.push_back( UTL_ErrorValueInfo("CalcConstalElems", IntS(calcConstalElems)) );
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                         "UTL_EVM::Demodulation80211b function:\n"
                         "Constellation array is too small\n"
                         "Constellation array should be size of CalcConstalElems\n"
                         "Returning ConstArrSize elements only",
                         UTL_VOID, NO_SITES, values, __FILE__, __LINE__);
    }
}

FloatS1D UTL_EVM::Demodulation80211b(const FloatS1D& SigArray,const FloatS1D& FilterArray,
                                   const UnsignedS& OverSample,DataRateS DataRate,
                                   const BoolS& FreqCorrOn)
{
    UTL_TRACE_BIFS_SSITE();
    
    FloatS1D Results(3,0);
    double  *resultsFrom, *resultsTo;
    const double  *sigFrom, *sigTo, *filterFrom, *filterTo;
    int  calcConstalElems;
    if (!checkDemodulationParams(SigArray.GetSize(),FilterArray.GetSize(),OverSample,NO_SITES))
    {
        return Results;
    }

   	if (UTL_SV_Helpers::GetPointers(SigArray, sigFrom, sigTo)
   	   	&& UTL_SV_Helpers::GetPointers(FilterArray, filterFrom, filterTo)
        && UTL_SV_Helpers::GetPointers(Results, resultsFrom, resultsTo))
   	{
   		LTXC::Evm::Demodulation80211b(sigFrom,sigTo-sigFrom,filterFrom,filterTo-filterFrom,
                                      OverSample,(int)DataRate,
                                      resultsFrom,
                                      FreqCorrOn,
                                      &calcConstalElems);
   	}

    return Results;
}


FloatS1D UTL_EVM::Demodulation80211bCon(const FloatS1D& SigArray,const FloatS1D& FilterArray,
                                   const UnsignedS& OverSample,DataRateS DataRate,
                                   FloatS1DRef ConArray,
                                   const BoolS& FreqCorrOn)
{
    UTL_TRACE_BIFS_SSITE();
    
    FloatS1D Results(3,0);
    double  *resultsFrom, *resultsTo;
    const double  *sigFrom, *sigTo, *filterFrom, *filterTo;
    double *conFrom, *conTo;
    int  calcConstalElems;
    if (!checkDemodulationParams(SigArray.GetSize(),FilterArray.GetSize(),OverSample,NO_SITES))
    {
        return Results;
    }
    
    int flag = LTXC::Evm::CONS_PARAM;
    if (UTL_SV_Helpers::GetPointers(SigArray, sigFrom, sigTo)
        && UTL_SV_Helpers::GetPointers(FilterArray, filterFrom, filterTo)
        && UTL_SV_Helpers::GetPointers(ConArray, conFrom, conTo)
        && UTL_SV_Helpers::GetPointers(Results, resultsFrom, resultsTo))
    {
        LTXC::Evm::Demodulation80211b(sigFrom,sigTo-sigFrom,filterFrom,filterTo-filterFrom,
                                      OverSample,(int)DataRate,
                                      resultsFrom,
                                      FreqCorrOn,
                                      &calcConstalElems,
                                      flag,conFrom,conTo-conFrom);
    }
    warnMsg(calcConstalElems, ConArray.GetSize() );
    return Results;
}


FloatS1D UTL_EVM::Demodulation80211bEvm(const FloatS1D& SigArray,const FloatS1D& FilterArray,
                                   const UnsignedS& OverSample,DataRateS DataRate,
                                   FloatS1DRef EvmArray,
                                   const BoolS& FreqCorrOn)
{
    UTL_TRACE_BIFS_SSITE();
    
    FloatS1D Results(3,0);
    double  *resultsFrom, *resultsTo;
    const double  *sigFrom, *sigTo, *filterFrom, *filterTo;
    double *evmFrom, *evmTo;
    int  calcConstalElems;
    if (!checkDemodulationParams(SigArray.GetSize(),FilterArray.GetSize(),OverSample,NO_SITES))
    {
        return Results;
    }

    int flag = LTXC::Evm::EVM_PARAM;
    if (UTL_SV_Helpers::GetPointers(SigArray, sigFrom, sigTo)
        && UTL_SV_Helpers::GetPointers(FilterArray, filterFrom, filterTo)
        && UTL_SV_Helpers::GetPointers(EvmArray, evmFrom, evmTo)
        && UTL_SV_Helpers::GetPointers(Results, resultsFrom, resultsTo))
    {
        LTXC::Evm::Demodulation80211b(sigFrom,sigTo-sigFrom,filterFrom,filterTo-filterFrom,
                                      OverSample,(int)DataRate,
                                      resultsFrom,
                                      FreqCorrOn,
                                      &calcConstalElems,
                                      flag,
                                      NULL,0,evmFrom,evmTo-evmFrom);
    }
    return Results;
}

FloatS1D UTL_EVM::Demodulation80211bConEvm(const FloatS1D& SigArray,const FloatS1D& FilterArray,
                                   const UnsignedS& OverSample,DataRateS DataRate,
                                   FloatS1DRef ConArray,
                                   FloatS1DRef EvmArray,
                                   const BoolS& FreqCorrOn)
{
    UTL_TRACE_BIFS_SSITE();

    FloatS1D Results(3,0);
    double  *resultsFrom, *resultsTo;
    const double  *sigFrom, *sigTo, *filterFrom, *filterTo;
    double *conFrom, *conTo;
    double *evmFrom, *evmTo;
    int  calcConstalElems;
    if (!checkDemodulationParams(SigArray.GetSize(),FilterArray.GetSize(),OverSample,NO_SITES))
    {
        return Results;
    }

    int flag = LTXC::Evm::CONS_PARAM | LTXC::Evm::EVM_PARAM;
    if (UTL_SV_Helpers::GetPointers(SigArray, sigFrom, sigTo)
        && UTL_SV_Helpers::GetPointers(FilterArray, filterFrom, filterTo)
        && UTL_SV_Helpers::GetPointers(ConArray, conFrom, conTo)
        && UTL_SV_Helpers::GetPointers(EvmArray, evmFrom, evmTo)
        && UTL_SV_Helpers::GetPointers(Results, resultsFrom, resultsTo))
    {
        LTXC::Evm::Demodulation80211b(sigFrom,sigTo-sigFrom,filterFrom,filterTo-filterFrom,
                                      OverSample,(int)DataRate,
                                      resultsFrom,
                                      FreqCorrOn,
                                      &calcConstalElems,
                                      flag,
                                      conFrom,conTo-conFrom,evmFrom,evmTo-evmFrom);
    }
    warnMsg(calcConstalElems, ConArray.GetSize() );
    return Results;
}


//*************************************************
// Multisite versions of Demodulation function 
//*************************************************

FloatM1D UTL_EVM::Demodulation80211b(const FloatM1D& SigArray, const FloatM1D& FilterArray,
                                   const UnsignedM& OverSample, DataRateS DataRate,
                                   const BoolM& FreqCorrOn)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results(3,0);
    IntS Data_Rate ((int)DataRate);
    IntS Flag = 0;
    IntS  CalcConstalElems;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        if (!checkDemodulationParams(SigArray.GetSize(),FilterArray.GetSize(),OverSample[*si],*si))
        {
            return Results;
        }
    }
    
    UTL_MT_Stack stack;
    stack.Push (SigArray);
    stack.Push (FilterArray);
    stack.Push (OverSample);
    stack.Push (Data_Rate);
    stack.Push (Results);
    stack.Push (CalcConstalElems);
    stack.Push (Flag);
    stack.Push (FreqCorrOn);
    UTL_MT_Execute (demodulation80211b_freqcorr_m, stack);
    return Results;
}


FloatM1D UTL_EVM::Demodulation80211bCon(const FloatM1D& SigArray, const FloatM1D& FilterArray, 
                                   const UnsignedM& OverSample, DataRateS DataRate,
                                   FloatM1DRef ConArray,
                                   const BoolM& FreqCorrOn)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results(3,0);
    IntS Data_Rate ((int)DataRate);
    IntS Flag = LTXC::Evm::CONS_PARAM;
    IntS  CalcConstalElems;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        if (!checkDemodulationParams(SigArray.GetSize(),FilterArray.GetSize(),OverSample[*si],*si))
        {
            return Results;
        }
    }
    UTL_MT_Stack stack;
    stack.Push (SigArray);
    stack.Push (FilterArray);
    stack.Push (OverSample);
    stack.Push (Data_Rate);
    stack.Push (Results);
    stack.Push (CalcConstalElems);
    stack.Push (Flag);
    stack.Push (ConArray);
    stack.Push (FreqCorrOn);
    UTL_MT_Execute (demodulation80211b_freqcorr_m, stack);
    warnMsg(CalcConstalElems, ConArray.GetSize() );
    return Results;
}


FloatM1D UTL_EVM::Demodulation80211bEvm(const FloatM1D& SigArray, const FloatM1D& FilterArray, 
                                   const UnsignedM& OverSample, DataRateS DataRate,
                                   FloatM1DRef EvmArray,
                                   const BoolM& FreqCorrOn)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results(3,0);
    IntS Data_Rate ((int)DataRate);
    IntS Flag =  LTXC::Evm::EVM_PARAM;
    IntS  CalcConstalElems;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        if (!checkDemodulationParams(SigArray.GetSize(),FilterArray.GetSize(),OverSample[*si],*si))
        {
            return Results;
        }
    }
    
    UTL_MT_Stack stack;
    stack.Push (SigArray);
    stack.Push (FilterArray);
    stack.Push (OverSample);
    stack.Push (Data_Rate);
    stack.Push (Results);
    stack.Push (CalcConstalElems);
    stack.Push (Flag);
    stack.Push (EvmArray);
    stack.Push (FreqCorrOn);
    UTL_MT_Execute (demodulation80211b_freqcorr_m, stack);
    
    return Results;
}


FloatM1D UTL_EVM::Demodulation80211bConEvm(const FloatM1D& SigArray, const FloatM1D& FilterArray,
                                   const UnsignedM& OverSample, DataRateS DataRate,
                                   FloatM1DRef ConArray, FloatM1DRef EvmArray,
                                   const BoolM& FreqCorrOn)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results(3,0);
    IntS Data_Rate ((int)DataRate);
    IntS Flag = LTXC::Evm::CONS_PARAM | LTXC::Evm::EVM_PARAM;
    IntS  CalcConstalElems;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        if (!checkDemodulationParams(SigArray.GetSize(),FilterArray.GetSize(),OverSample[*si],*si))
        {
            return Results;
        }
    }
    UTL_MT_Stack stack;
    stack.Push (SigArray);
    stack.Push (FilterArray);
    stack.Push (OverSample);
    stack.Push (Data_Rate);
    stack.Push (Results);
    stack.Push (CalcConstalElems);
    stack.Push (Flag);
    stack.Push (EvmArray);
    stack.Push (ConArray);
    stack.Push (FreqCorrOn);
    UTL_MT_Execute (demodulation80211b_freqcorr_m, stack);

    warnMsg(CalcConstalElems, ConArray.GetSize() );

    return Results;
}

