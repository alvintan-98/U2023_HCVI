#include "UTL_ModDemodWlanTxResults.h"
#include "ModDemodWlanTxResultsImpl.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "CalcManager.h"
#include "cosmlib/exception/Exceptions.h"

namespace UTL {
    namespace APPS {
    
WlanTxResults::WlanTxResults(const StringS &SetupName, const PinM &MeasurePin) 
: BaseResults(std::move(std::unique_ptr<WlanTxResultsImpl>(new WlanTxResultsImpl(SetupName, MeasurePin))))
{}
 
WlanTxResults::~WlanTxResults()
{}

auto WlanTxResults::result() -> WlanTxResultsImpl*
{  return static_cast<WlanTxResultsImpl*>(BaseResults::result()); }

auto WlanTxResults::result() const -> WlanTxResultsImpl const*
{  return static_cast<WlanTxResultsImpl const*>(BaseResults::result()); }


FloatM WlanTxResults::DemodGetRmsEvmPercent() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 999.99;
        return defaultRes;
    }

    FloatM res = 999.99;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));
    if(resultSize.AnyEqual(0))  
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::GetEvmResultsBuffName()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_RMS_EVM_PCT];   

    return(res);
}


FloatM WlanTxResults::DemodGetRmsEvmDb() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 999.99;
        return defaultRes;
    }

    FloatM res = 999.99;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));
    if(resultSize.AnyEqual(0))  
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::GetEvmResultsBuffName()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_RMS_EVM_DB];   

    return(res);
}


FloatM WlanTxResults::DemodGetPeakSymbolEvm() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 999.99;
        return defaultRes;
    }

    FloatM res = 999.99;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }
    
    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))  
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodResultsGetPeakSymbolEvm()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_PEAK_SYM_EVM];   

    return(res);
}


FloatM WlanTxResults::DemodGetPeakSymbolEvmDb() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 999.99;
        return defaultRes;
    }

    FloatM res = 999.99;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));
    if(resultSize.AnyEqual(0))  
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::GetEvmResultsBuffName()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_PEAK_SYM_EVM_DB];   

    return(res);
}


IntM WlanTxResults::DemodGetPeakSymbolEvmLoc() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        IntM defaultRes = -1;
        return defaultRes;
    }

    IntM res = -1;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());

    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))  
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodResultsGetPeakSymbolEvmLoc()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
        
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = UnsignedM(datas[WlanTxCalcExec::WLANTXCALC_PEAK_SYM_EVM_LOC]);   


    return(res);
}

IntM WlanTxResults::DemodGetSyncSampleLocation() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        IntM defaultRes = -1;
        return defaultRes;
    }

    IntM res = -1;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))  
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodResultsGetSyncSampleLocation()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
        
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = UnsignedM(datas[WlanTxCalcExec::WLANTXCALC_PEAK_SYNC_SAMPLE_LOC]);   
 

    return(res);
}


IntM WlanTxResults::DemodGetNumSymbolsTotal() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        IntM defaultRes = -1;
        return defaultRes;
    }

    IntM res = -1;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0)) 
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetNumSymbolsTotal()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
        
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = UnsignedM(datas[WlanTxCalcExec::WLANTXCALC_NUM_SYMS_TOTAL]);   
 
    return(res);
}

IntM WlanTxResults::DemodGetDetectedModMapping() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        IntM defaultRes = -1;
        return defaultRes;
    }

    IntM res = -1;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0)) 
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetDetectedModMapping()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
        
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = UnsignedM(datas[WlanTxCalcExec::WLANTXCALC_DETECTED_MODMAPPING]);   
 
    return(res);
}

IntM WlanTxResults::DemodGetNumSymbolsPreamble() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        IntM defaultRes = -1;
        return defaultRes;
    }

    IntM res = -1;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0)) 
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetNumSymbolsPreamble()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
        
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = UnsignedM(datas[WlanTxCalcExec::WLANTXCALC_NUM_SYMS_PREAMBLE]);   
 
    return(res);
}

IntM WlanTxResults::DemodGetNumSymbolsData() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        IntM defaultRes = -1;
        return defaultRes;
    }

    IntM res = -1;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0)) 
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetNumSymbolsData()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
        
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = UnsignedM(datas[WlanTxCalcExec::WLANTXCALC_RMS_SYMS_DATA]);   
 
    return(res);
}


FloatM WlanTxResults::DemodGetRmsPilotEvmPercent() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 999.99;
        return defaultRes;
    }

    FloatM res = 999.99;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetRmsPilotEvmPercent()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_RMS_EVM_PILOT];   

    return(res);
}

FloatM WlanTxResults::DemodGetRmsPilotEvmDb() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 999.99;
        return defaultRes;
    }

    FloatM res = 999.99;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetRmsPilotEvmDb()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_RMS_EVM_PILOT_DB];   

    return(res);
}

FloatM WlanTxResults::DemodGetRmsDataEvmPercent() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 999.99;
        return defaultRes;
    }

    FloatM res = 999.99;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetRmsDataEvmPercent()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_RMS_EVM_DATA];   

    return(res);
}

FloatM WlanTxResults::DemodGetRmsDataEvmDb() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 999.99;
        return defaultRes;
    }

    FloatM res = 999.99;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetRmsDataEvmDb()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_RMS_EVM_DATA_DB];   

    return(res);
}

FloatM WlanTxResults::DemodGetFrequencyError() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 0.0;
        return defaultRes;
    }

    FloatM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetFrequencyError()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_FREQ_ERROR];   

    return(res);
}

FloatM WlanTxResults::DemodGetSymbolClockError() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 0.0;
        return defaultRes;
    }

    FloatM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetSymbolClockError()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_SYM_CLOCK_ERROR];   

    return(res);
}

FloatM WlanTxResults::DemodGetFrameSyncCorr() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 0.0;
        return defaultRes;
    }

    FloatM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetFrameSyncCorr()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_FRAME_SYNC_PERC];   

    return(res);
}

FloatM WlanTxResults::DemodGetIqSkew() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 0.0;
        return defaultRes;
    }

    FloatM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetQuadratureError()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_SKEW];   

    return(res);
}

FloatM WlanTxResults::DemodGetQuadratureError() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 0.0;
        return defaultRes;
    }

    FloatM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetQuadratureError()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_QUAD_ERROR];   

    return(res);
}

FloatM WlanTxResults::DemodGetGainImbalance() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 0.0;
        return defaultRes;
    }

    FloatM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetMagImbalance()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_MAG_IMBALANCE];   

    return(res);
}

FloatM WlanTxResults::DemodGetGainImbalanceDb() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 0.0;
        return defaultRes;
    }

    FloatM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetGainImbalanceDb()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_MAG_IMBALANCE_DB];   

    return(res);
}

FloatM WlanTxResults::DemodGetChannelPower() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 0.0;
        return defaultRes;
    }

    FloatM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetGainImbalanceDb()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_CHANNEL_PWR_DBM];   

    return(res);
}

FloatM WlanTxResults::DemodGetBurstStart() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        IntM defaultRes = 0.0;
        return defaultRes;
    }

    IntM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetBurstStart()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_BURST_START];   

    return(res);
}

FloatM WlanTxResults::DemodGetTimeDelay() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        IntM defaultRes = 0.0;
        return defaultRes;
    }

    FloatM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetBurstStart()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_TIME_DELAY];   

    return(res);
}

FloatM WlanTxResults::DemodGetDcOffsetRatio() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 0.0;
        return defaultRes;
    }

    FloatM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetBurstStart()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_IQ_OFFSET];   

    return(res);
}

FloatM WlanTxResults::DemodGetFrameStart() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        IntM defaultRes = 0.0;
        return defaultRes;
    }

    IntM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetFrameStart()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_FRAME_START];   

    return(res);
}

FloatM WlanTxResults::DemodGetFrameStop() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        IntM defaultRes = 0.0;
        return defaultRes;
    }

    IntM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetFrameStop()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_FRAME_STOP];   

    return(res);
}

FloatM WlanTxResults::DemodGetFrameDurationSamples() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        IntM defaultRes = 0.0;
        return defaultRes;
    }

    IntM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetFrameDurationSamples()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_FRAME_DURATION_SAMPLES];   

    return(res);
}

FloatM WlanTxResults::DemodGetFramePeriod() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 0.0;
        return defaultRes;
    }

    FloatM res = 0.0;
    FloatM1D datas;

    if(result()->setup()->IsWrongDeviceId()) {
        return res;
    }

    const StringS resultsBufferName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());                                        
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout()));

    if(resultSize.AnyEqual(0))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodGetFramePeriod()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanTxCalcExec::WLANTXCALC_FRAME_PERIOD];   

    return(res);
}

// void WlanTxResults::PlotMask()
// {
//     StringS plotTag = result()->setup()->CalcName().c_str();
//     result()->m_specResults.Plot(plotTag);
// }




void WlanTxResults::Print()
{
     std::cout << *this;
}

std::ostream& operator<<(std::ostream& os, const WlanTxResults& wlanEvmResult)
{
    if(!wlanEvmResult.result()->setup()->IsCalcEnabled())
    {
        os << "##############  Warning: Demod is not enabled! ##############"<<std::endl;
    }
    else
    {
        os << " ##############  WLAN-TX DEMOD CALC RESULTS  ############## "                      <<std::endl; 
        os << "WLAN-TX Calc name:: "           << wlanEvmResult.result()->setup()->CalcName()     <<std::endl;
        // os << "       Burst start [sample] = " << wlanEvmResult.DemodGetBurstStart()            <<std::endl;
        os << "         Frame start [sample] = " << wlanEvmResult.DemodGetFrameStart()            <<std::endl;
        os << "          Frame stop [sample] = " << wlanEvmResult.DemodGetFrameStop()             <<std::endl;
        os << "     Frame duration [samples] = " << wlanEvmResult.DemodGetFrameDurationSamples()  <<std::endl;
        os << "        Frame duration [secs] = " << wlanEvmResult.DemodGetFramePeriod()           <<std::endl;
        os << "               Frame sync [%] = " << wlanEvmResult.DemodGetFrameSyncCorr()*100     <<std::endl; 
        os << "  Sync peak location [sample] = " << wlanEvmResult.DemodGetSyncSampleLocation()    <<std::endl;
        os << "          Num symbols [total] = " << wlanEvmResult.DemodGetNumSymbolsTotal()       <<std::endl;
        os << "       Num symbols [preamble] = " << wlanEvmResult.DemodGetNumSymbolsPreamble()    <<std::endl;
        os << "           Num symbols [data] = " << wlanEvmResult.DemodGetNumSymbolsData()        <<std::endl;
        os<<"           Detected mod mapping = ";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            //MOD_UNKNOWN=-1, MOD_QBPSK [not used for data symbols], MOD_BPSK, MOD_QPSK, MOD_QAM16, MOD_QAM64, MOD_QAM256, MOD_QAM1024
            switch((IntS) wlanEvmResult.DemodGetDetectedModMapping()[*iter].GetScalarValue())
            {
                case 0:
                    os<<"QBPSK"     ; break;
                case 1:
                    os<<"BPSK"      ; break;
                case 2:
                    os<<"QPSK"      ; break;
                case 3:
                    os<<"16-QAM"    ; break;
                case 4:
                    os<<"64-QAM"    ; break;
                case 5:
                    os<<"256-QAM"   ; break;
                case 6:
                    os<<"1024-QAM"  ; break;
                default:
                    os<<"Unknown "  ; break;
            } 
            ++iter;
            if(!iter.End())
                os <<",  "; 
            --iter;
        }
        
        os << std::endl;
        os << "------------------------------------------------------------"                  <<std::endl; 
        os << "--------------------  Results Summary  ---------------------"                  <<std::endl; 
        os << "EVM Total ::"                                                                  <<std::endl; 
        os << "            [%] = "              << wlanEvmResult.DemodGetRmsEvmPercent()      <<std::endl; 
        os << "           [dB] = "              << wlanEvmResult.DemodGetRmsEvmDb()           <<std::endl; 
        os << "EVM Pilots :: "                                                                <<std::endl; 
        os << "            [%] = "              << wlanEvmResult.DemodGetRmsPilotEvmPercent() <<std::endl; 
        os << "           [dB] = "              << wlanEvmResult.DemodGetRmsPilotEvmDb()      <<std::endl;
        os << "EVM Data :: "                                                                  <<std::endl;
        os << "            [%] = "              << wlanEvmResult.DemodGetRmsDataEvmPercent()  <<std::endl; 
        os << "           [dB] = "              << wlanEvmResult.DemodGetRmsDataEvmDb()       <<std::endl;
        os << "EVM Data Peak RMS ::"                                                          <<std::endl;
        os << "            [%] = "              << wlanEvmResult.DemodGetPeakSymbolEvm()      <<std::endl;
        os << "           [dB] = "              << wlanEvmResult.DemodGetPeakSymbolEvmDb()    <<std::endl;
        os << "Peak EVM symbol = "              << wlanEvmResult.DemodGetPeakSymbolEvmLoc()   <<std::endl;
        os << "        Data power [dBm] = "     << wlanEvmResult.DemodGetChannelPower()       <<std::endl;
        os << "    Frequency error [Hz] = "     << wlanEvmResult.DemodGetFrequencyError()     <<std::endl; 
        os << "Symbol clock error [ppm] = "     << wlanEvmResult.DemodGetSymbolClockError()   <<std::endl; 
        os << "    EQ time delay [secs] = "     << wlanEvmResult.DemodGetTimeDelay()          <<std::endl; 
        os << "          IQ Offset [dB] = "     << wlanEvmResult.DemodGetDcOffsetRatio()      <<std::endl; 
        os << "            IQ Skew [ps] = "     << wlanEvmResult.DemodGetIqSkew() / (1e-12)   <<std::endl; 
        os << "     IQ Quadrature [deg] = "     << wlanEvmResult.DemodGetQuadratureError()    <<std::endl; 
        os << "     IQ Gain Imbalance ::"                                                     <<std::endl;
        os << "                    [dB] = "     << wlanEvmResult.DemodGetGainImbalanceDb()    <<std::endl; 
        os << "                [linear] = "     << wlanEvmResult.DemodGetGainImbalance()      <<std::endl; 
        os << "############  END WLAN-TX DEMOD CALC  RESULTS  ############# "                 <<std::endl; 
    }

    // if(wlanEvmResult.result()->setup()->SpectrumIsEnabledMask())
    // {
    //     os << " ##############  WLAN Spectrum Mask RESULTS  ############## "                <<std::endl; 
    //     os << "WLAN Calc name:: "          << wlanEvmResult.result()->setup()->CalcName()   <<std::endl;
    //     os << " -- Spectrum Mask Results -- "                                               <<std::endl; 
    //     os << "Spectrum mask [SITE:pass/fail] =  ";
        
    //     WlanTxResults &newWlanEvmResult = const_cast<WlanTxResults&>(wlanEvmResult);

    //     for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //     {
    //         os <<*iter<<": "; (BoolS) newWlanEvmResult.SpectrumGetMaskResult()[*iter].GetScalarValue() ? os << "Pass" : os << "Fail";
    //         os <<",  "; 
    //     }
    //     os << std::endl;
        
    //     // os << "Spectrum mask = ";        newWlanEvmResult.SpectrumGetMaskResult() ? os << " Pass" << std::endl : os << " Fail"<< std::endl;
    //     // os << "Spectrum mask pass/fail= "                     << newWlanEvmResult.SpectrumGetMaskResult()               <<std::endl;
        
    //     os << "Spectrum mask margin (dBm) = "                    << newWlanEvmResult.SpectrumGetMinMaskMargin()               <<std::endl; 
    //     os << "Spectrum mask margin Upper (dBm) = "              << newWlanEvmResult.SpectrumGetMaskMarginUpper()          <<std::endl; 
    //     os << "Spectrum mask margin Lower (dBm) = "              << newWlanEvmResult.SpectrumGetMaskMarginLower()          <<std::endl; 
    //     os << "Spectrum mask margin frequency loc (Hz) = "       << newWlanEvmResult.SpectrumGetMaskMarginFrequency()      <<std::endl; 
    //     os << "Spectrum mask margin frequency loc Upper (Hz) = " << newWlanEvmResult.SpectrumGetMinMaskMarginFrequencyUpper() <<std::endl; 
    //     os << "Spectrum mask margin frequency loc Lower (Hz) = " << newWlanEvmResult.SpectrumGetMinMaskMarginFrequencyLower() <<std::endl;
    //     os << "Spectrum mask effective bandwidth (Hz) = "        << newWlanEvmResult.result()->setup()->SpectrumGetEffectiveMaskBandwidth() <<std::endl;  
    //     os << " ############  END WLAN Spectrum Mask RESULTS  ############ "                          <<std::endl; 
    // }

    return os;
}


FloatM1D WlanTxResults::DemodGetEvmVsSymbol() const
{
    FloatM1D tempArray(1,0);
    if(result()->setup()->DemodIsEnabledEvmVsSymbolResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetEvmVsSymbolBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0))  
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodResultsGetEvmVsSymbol()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    }
 

    return(tempArray);
}


FloatM1D WlanTxResults::DemodGetConstellation() const
{
    FloatM1D tempArray(2,0);
    if(result()->setup()->DemodIsEnabledConstellationResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
    
        const StringS resultsBufferName = StringS((result()->setup()->GetConstellationBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0))  
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodResultsGetConstellation()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
            
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    }
 

    return(tempArray);
}

FloatM1D WlanTxResults::DemodGetRefConstellation() const
{
    FloatM1D tempArray(2,0);
    if(result()->setup()->DemodIsEnabledConstellationResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetRefConstellationBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0))  
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodResultsGetRefConstellation()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    }
 

    return(tempArray);
}


FloatM1D WlanTxResults::DemodGetPilotMagVsSymbol() const
{
    FloatM1D tempArray(1,0);
    if(result()->setup()->DemodIsEnabledPilotMagVsSymbolResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetPilotMagVsSymbolBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0))  
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodResultsGetPilotMagVsSymbol()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    }
 

    return(tempArray);
}


FloatM1D WlanTxResults::DemodGetPilotPhaseVsSymbol() const
{
    FloatM1D tempArray(1,0);
    if(result()->setup()->DemodIsEnabledPilotPhaseVsSymbolResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetPilotPhaseVsSymbolBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0))  
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodResultsGetPilotPhaseVsSymbol()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    }
 
    return(tempArray);
}

FloatM1D WlanTxResults::DemodGetChannelMagResponse() const
{
    FloatM1D tempArray(1,0);
    if(result()->setup()->DemodIsEnabledChannelMagResponseResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetChannelMagResponseBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0))  
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodResultsGetChannelMagResponse()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
            
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    } 

    return(tempArray); //still require fftshift and envelope
}

FloatM1D WlanTxResults::DemodGetMeasuredTimeDomain() const
{
    FloatM1D tempArray(2,0);
    if(result()->setup()->DemodIsEnabledMeasuredTimeDomainResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetBufferNameMeasuredTimeDomain()).c_str());

        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0))  
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodResultsGetMeasuredTimeDomain()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
            
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
        
    }

    return(tempArray);
}

FloatM1D WlanTxResults::DemodGetFrameSpectrum() const
{
    FloatM1D tempArray(2,0);
    if(result()->setup()->DemodIsEnabledFrameSpectrumResponseResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetFrameSpectrumBufferName()).c_str());

        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0))
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanTxResults::DemodIsEnabledFrameSpectrumResponseResult()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
            
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
        
    }

    return(tempArray);
}


/*
 *  INTERNAL USE - Plotting function called by the EVM method
 */
void WlanTxResults::Plot()
{
    this->Plot(StringS(result()->setup()->CalcName().c_str()));
}

void WlanTxResults::Plot(StringS workspaceName)
{
    if(!result()->setup()->IsCalcEnabled())
        return;

    workspaceName = "Wi-Fi Demod " + workspaceName;
    char    buff[1000];

    /*
     *  Create HTML text for the numerical display
     */
    StringS htmlText;

    // htmlText = "<html><head></head><body bgcolor=\"black\"><p>&nbsp;</p>";
    htmlText = "<html><head></head><body bgcolor=\"black\">";
    htmlText += "<font color=\"#FFFDC1\"><h4 style=\"color:white;\">Summary</h4></font>";
    htmlText += "<table border=\"0\" cellspacing=\"2\" cellpadding=\"2\" "
                "align=\"left\">";
                // "align=\"left\"><caption>Summary</caption>";

    // Site column text
    htmlText += "<tbody><tr><td>&nbsp;</td><font color=\"yellow\">";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">Site %d&nbsp;&nbsp;&nbsp;&nbsp;</td>", iter.GetValue());
        htmlText += buff;
    }
    htmlText += "</font></tr>";
    
    // EVM (RMS)
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">RMS EVM (%)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetRmsEvmPercent()[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";
    htmlText += "<font color=\"white\">";

    // EVM (RMS) dB
    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">RMS EVM (dB)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetRmsEvmDb()[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

    // EVM (RMS) Pk
    htmlText += "<tr><td nowrap=\"nowrap\">RMS EVM Pk (%)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetPeakSymbolEvm()[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

    // EVM (RMS) Pk dB
    htmlText += "<tr><td nowrap=\"nowrap\">RMS EVM Pk (dB)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetPeakSymbolEvmDb()[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

    // EVM (RMS) Pk location
    htmlText += "<tr><td nowrap=\"nowrap\">RMS EVM Pk location (Symbol)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%i</td>", DemodGetPeakSymbolEvmLoc()[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

    // Sync Location
    htmlText += "<tr><td nowrap=\"nowrap\">Sync Location (Sample)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%i</td>", DemodGetSyncSampleLocation()[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";
    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";

    // Plot
    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black
    VSAPlotter::PlotConfiguration pconfig;

    //Constellation
    pconfig = VSAPlotter::PLOT.GetConfigConstellation();
    pconfig.plotconfig.Title  = ""; 
    pconfig.plotconfig.SubTitle                = "";
    if(!(result()->setup()->DemodIsEnabledConstellationResult())){
        pconfig.plotconfig.SubTitle           = "Constellation must be enabled in WlanTxCalc for display";
        pconfig.plotconfig.Title              = "Constellation Disabled";
    }
   
    
    pconfig.dataconfig.Type               = PAIRS_PLUSES_PLOT;
    VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellation", DemodGetConstellation(), 0, 0, 20, 50, pconfig);
    pconfig.dataconfig.Type = PAIRS_CIRCLES_PLOT;
    VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellation ideal", DemodGetRefConstellation(), 0, 0, 20, 50, pconfig);
    
    //EVM Vs Symbol
    UnsignedS numsymbols = DemodGetEvmVsSymbol().GetSize();
    FloatM1D rmsEvmLine(numsymbols, DemodGetRmsEvmPercent());
    pconfig                   = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Min   = 0.0;
    pconfig.yaxisconfig.Max   = 3.0;
    pconfig.yaxisconfig.Mode  = PLOT_NO_AUTO_SCALE;
    pconfig.yaxisconfig.Label = "EVM %";
    pconfig.xaxisconfig.Label = "Symbol";
    if(!(result()->setup()->DemodIsEnabledEvmVsSymbolResult())){
        pconfig.plotconfig.SubTitle           = "EVM vs Symbol must be enabled in WlanTxCalc for display";
        pconfig.plotconfig.Title              = "EVM vs Symbol Disabled";
    
    }
    VSAPlotter::PLOT.LockedLine(workspaceName, "EVM vs Symbol", "evmVsSymbol", DemodGetEvmVsSymbol(), 47, 0, 23, 33, pconfig);
    VSAPlotter::PLOT.LockedLine(workspaceName, "EVM vs Symbol", "evmRms", rmsEvmLine, 47, 0, 23, 33, pconfig);
    

    pconfig                   = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Mode  = PLOT_SCALE_ON_FIRST;
    
    //Measured Time Domain
    pconfig.yaxisconfig.Label = " ";
    pconfig.plotconfig.SubTitle           = "";
    pconfig.plotconfig.Title   = "";
    FloatM1D envelope(1, 0);
    FloatM1D timeDomain = DemodGetMeasuredTimeDomain();
    if(timeDomain.GetSize()>1)  //need 2 elements for the envelope
    {
        MD_MATH.Envelope(timeDomain, envelope);
        envelope = 20.0*MATH.Log(envelope+1e-20);
    }
    
    if(!result()->setup()->DemodIsEnabledMeasuredTimeDomainResult())
    {
        pconfig.plotconfig.SubTitle           = "TimeDomain must be enabled in WlanTxCalc for display";
        pconfig.plotconfig.Title              = "Envelope is Disabled";
    
    }

    VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope Measured", "envelope", envelope, 0, 50, 46, 50, pconfig);
    
    if(result()->setup()->DemodIsEnabledMeasuredTimeDomainResult()) 
    {
        FloatM1D analyzedSamples(envelope.GetSize(), NAN);

        if(!(result()->setup()->IsWrongDeviceId())) 
        {
            //plot bar over time domain section that was actually used for analysis
            UnsignedM offset = result()->setup()->BufferOffset(); //complex
            UnsignedM calcSamples = result()->setup()->DemodGetExpectedNumComplexSamples();
            FloatM peakValue = MATH.Max(envelope);
            analyzedSamples.Slice(offset, offset + calcSamples-1) = peakValue + MATH.Abs(peakValue*0.2);
        }

        VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope Measured", "Samples Analyzed", analyzedSamples, 0, 50, 46, 50, pconfig);
    }


    //Pilot Phase Vs Symbol
    pconfig.yaxisconfig.Label = "Deg";
    pconfig.plotconfig.SubTitle           = "";
    pconfig.plotconfig.Title   = "";
    if(!(result()->setup()->DemodIsEnabledPilotPhaseVsSymbolResult())){
        pconfig.plotconfig.SubTitle           = "Pilot Phase vs Symbol must be enabled in WlanTxCalc for display";
        pconfig.plotconfig.Title              = "Pilot Phase vs Symbol Disabled";
    
    }
    VSAPlotter::PLOT.LockedLine(workspaceName, "Pilot Phase vs Symbol", "pilotPhase", DemodGetPilotPhaseVsSymbol(), 47, 33, 23, 33, pconfig);

    
    //Pilot Mag Vs Symbol
    pconfig.yaxisconfig.Label = "Mag";
    pconfig.plotconfig.SubTitle           = "";
    pconfig.plotconfig.Title   = "";
    if(!(result()->setup()->DemodIsEnabledPilotMagVsSymbolResult())){
        pconfig.plotconfig.SubTitle           = "Pilot Mag vs Symbol must be enabled in WlanTxCalc for display";
        pconfig.plotconfig.Title              = "Pilot Mag vs Symbol Disabled";
    
    }
    VSAPlotter::PLOT.LockedLine(workspaceName, "Pilot Mag vs Symbol", "pilotMag", DemodGetPilotMagVsSymbol(), 47, 66, 23, 34, pconfig);
    
    
    double fs = result()->setup()->SignalGetSampleRate();
    FloatS rfFreq = result()->setup()->RfFrequency();
    RfPowerSpectrum spec;
    FloatM1D spectrArray(1, 0);
    
    if(result()->setup()->DemodIsEnabledMeasuredTimeDomainResult())
    {
        spec.CreateFromCplxTime(timeDomain, fs, 100e3, rfFreq);
        spectrArray = spec.GetPowerSpectrumArray();   
    }
 
    spectrArray = CONV.VoltsTodBm(MATH.Sqrt(spectrArray/2.0) +1e-20, 50.0);
    FloatS rbw = spec.GetRbw();
    FloatS fstart = spec.GetStartFrequency();
    
    pconfig                   = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Label             = "dBm";
    pconfig.xaxisconfig.Multiplier        = rbw / 1e6;
    pconfig.xaxisconfig.Offset            = fstart/ 1e6;
    pconfig.xaxisconfig.TotalTicks        = 10;
    pconfig.xaxisconfig.NumMajorTicks     = 10;
    pconfig.xaxisconfig.Label             = "MHz";
    
    if(!result()->setup()->DemodIsEnabledMeasuredTimeDomainResult())
    {
        pconfig.plotconfig.SubTitle           = "TimeDomain must be enabled in WlanTxCalc for display";
        pconfig.plotconfig.Title              = "Spectrum is Disabled";
    
    }

    VSAPlotter::PLOT.LockedLine(workspaceName, "Frequency Domain", "freq domain", spectrArray, 21, 0, 25, 50,
                                pconfig);
    
    
    
    
    VSAPlotter::PLOT.LockedHTML(workspaceName, "Results", htmlText, 71, 0, 28, 100);

    
}// Plot()



// BoolM WlanTxResults::SpectrumGetMaskResult()
// {
//     BoolM res = false;
//     if(result()->setup()->IsWrongDeviceId()) {
//         return res;
//     }

//     if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
//     {
//         // result()->m_specResults.SetDataTimeOut(GetDataTimeout());

//         res = result()->m_specResults.GetMaskResult();
//     }
    
//     return(res);
// }

// FloatM WlanTxResults::SpectrumGetMaskMarginLower()
// {
//     FloatM res = -999.99;
//     if(result()->setup()->IsWrongDeviceId()) {
//         return res;
//     }

//     if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
//     {
//         res = result()->m_specResults.GetMinMaskMargin(DOT11_SPEC_MARGIN_LOWER_ADJACENT); //DOT11_SPEC_MARGIN_LOWER
//     }

//     return(res); 
// }

// FloatM WlanTxResults::SpectrumGetMaskMarginUpper()
// {
//     FloatM res = -999.99;
//     if(result()->setup()->IsWrongDeviceId()) {
//         return res;
//     }

//     if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
//     {
//         res = result()->m_specResults.GetMinMaskMargin(DOT11_SPEC_MARGIN_UPPER_ADJACENT); //DOT11_SPEC_MARGIN_UPPER
//     }

//     return(res);
// }


// FloatM WlanTxResults::SpectrumGetMinMaskMargin()
// {
//     FloatM res = -999.99;
//     if(result()->setup()->IsWrongDeviceId()) {
//         return res;
//     }

//     FloatM tempResLower;
//     FloatM tempResUpper;
//     if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
//     {
//         tempResLower = SpectrumGetMaskMarginLower();
//         tempResUpper = SpectrumGetMaskMarginUpper();
//         if(tempResLower < tempResUpper)
//             res = tempResLower;
//         else
//             res = tempResUpper;
//     }

//     return(res); 
// }


// FloatM WlanTxResults::SpectrumGetMinMaskMarginFrequencyLower()
// {
//     FloatM res = -999.99;
//     if(result()->setup()->IsWrongDeviceId()) {
//         return res;
//     }

//     if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
//     {
//         res = result()->m_specResults.GetMinMaskMarginFrequency(DOT11_SPEC_MARGIN_LOWER_ADJACENT);
//     }

//     return(res); 
// }

// FloatM WlanTxResults::SpectrumGetMinMaskMarginFrequencyUpper()
// {
//     FloatM res = -999.99;
//     if(result()->setup()->IsWrongDeviceId()) {
//         return res;
//     }

//     if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
//     {
//         res = result()->m_specResults.GetMinMaskMarginFrequency(DOT11_SPEC_MARGIN_UPPER_ADJACENT);
//     }

//     return(res);
// }

// FloatM WlanTxResults::SpectrumGetMaskMarginFrequency()
// {
//     FloatM res = -999.99;
//     if(result()->setup()->IsWrongDeviceId()) {
//         return res;
//     }

//     FloatM tempResLower;
//     FloatM tempResUpper;
//     if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
//     {
//         tempResLower = SpectrumGetMaskMarginLower();
//         tempResUpper = SpectrumGetMaskMarginUpper();
//         if(tempResLower < tempResUpper)
//             res = SpectrumGetMinMaskMarginFrequencyLower();
//         else
//             res = SpectrumGetMinMaskMarginFrequencyUpper();
//     }

//     return(res); 
// }

// void WlanTxResults::SpectrumPlotMask()
// {
//     if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
//     {
//         this->SpectrumPlotMask(StringS(result()->setup()->CalcName().c_str()));   
//     }
// }

// void WlanTxResults::SpectrumPlotMask(const StringS &plotTag)
// {
//     if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
//     {
//         result()->m_specResults.Plot(plotTag);   
//     }
// }

void WlanTxResults::SetDataTimeOut(const FloatS &timeout) //non-virtual override
{
    BaseResults::SetDataTimeOut(timeout);
}
    
} // APPS
} // UTL
