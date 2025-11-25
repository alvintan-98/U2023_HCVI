#include "UTL_ModDemodLteResults.h"
#include "UTL_ModDemodPlotter.h"
#include "ModDemodLteResultsImpl.h"
#include "CalcManager.h"
#include "dev/UnisonErrors.h"
#include "BufferedData.h"
#include <vector>

namespace UTL {
    namespace APPS {
    
LteResults::LteResults(const StringS &SetupName, const PinM &MeasurePin) 
: BaseResults(std::move(std::unique_ptr<LteResultsImpl>(new LteResultsImpl(SetupName, MeasurePin))))
{}
 
LteResults::~LteResults()
{}


auto LteResults::result() -> LteResultsImpl*
{  return static_cast<LteResultsImpl*>(BaseResults::result()); }

auto LteResults::result() const -> LteResultsImpl const*
{  return static_cast<LteResultsImpl const*>(BaseResults::result()); } 


FloatM LteResults::DemodGetRmsEvmPercent() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmPercent()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmPercent()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (!result()->setup()->GetDemodStatus())
        return res;    
    BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut){
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmPercent()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmPercent()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    const StringS localResultName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());
    FloatM1D datas;
    DATABUFF.Read(localResultName, result()->setup()->CapturePin(), datas);

    res = datas[LteExec::LTE_RMS_EVM_PCT];  //TODO: Check for size

       
    
    return(res);
}

FloatM LteResults::DemodGetRmsEvmDb() const
{   FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmDb()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmDb()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (!result()->setup()->GetDemodStatus())
        return res;
    
    BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmDb()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmDb()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);  
        return res;
    }
    
    const StringS localResultName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());
    FloatM1D datas;
    DATABUFF.Read(localResultName, result()->setup()->CapturePin(), datas);

    res = datas[LteExec::LTE_RMS_EVM_DB];  //TODO: Check for size

    return res;
}

// Return the EVM of the symbols in dB.
FloatM LteResults::DemodGetDataEvm() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetDataEvm()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetDataEvm()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (!result()->setup()->GetDemodStatus())
        return res;
    BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetDataEvm()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetDataEvm()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);  
        return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[LteExec::LTE_DATA_EVM];  //TODO: Check for size

    return(res);
}

// Return DMRS EVM.
FloatM LteResults::DemodGetIQOffset() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetIQOffset()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetIQOffset()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (!result()->setup()->GetDemodStatus())
        return res;
    BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetIQOffset()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetIQOffset()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[LteExec::LTE_IQ_OFFSET];  //TODO: Check for size

    return(res);
}

// Return Gain imbalance in dB.
FloatM LteResults::DemodGetGainImbalance() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetGainImbalance()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetGainImbalance()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (!result()->setup()->GetDemodStatus())
        return res;
    BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetGainImbalance()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetGainImbalance()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[LteExec::LTE_GAIN_IMBALANCE];  //TODO: Check for size

    return(res);
}

// Return Gain imbalance in dB.
FloatM LteResults::DemodGetQuadratureError() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetQuadratureError()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetQuadratureError()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (!result()->setup()->GetDemodStatus())
        return res;
    BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetQuadratureError()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetQuadratureError()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[LteExec::LTE_QUADRATURE_ERROR];  //TODO: Check for size

    return(res);
}

// Return Carrier frequency offset in Hz.
FloatM LteResults::DemodGetCarrierFrequencyOffset() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetCarrierFrequencyOffset()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }    
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetCarrierFrequencyOffset()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (!result()->setup()->GetDemodStatus())
        return res;
    BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetCarrierFrequencyOffset()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetCarrierFrequencyOffset()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[LteExec::LTE_FREQ_ERROR];  //TODO: Check for size

    return(res);
}

// Return Carrier frequency offset in Hz.
FloatM LteResults::DemodGetRmsMagError() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsMagError()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }      
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsMagError()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (!result()->setup()->GetDemodStatus())
        return res;
    BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsMagError()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsMagError()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[LteExec::LTE_MAG_ERROR];  //TODO: Check for size

    return(res);
}

// Return Carrier frequency offset in Hz.
FloatM LteResults::DemodGetRmsPhaseError() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsPhaseError()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsPhaseError()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (!result()->setup()->GetDemodStatus())
        return res;
    BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsPhaseError()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsPhaseError()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[LteExec::LTE_PHASE_ERROR];  //TODO: Check for size

    return(res);
}

// Return Maximum RMS Error Vector Magnitude in percent of data symbols only.
FloatM LteResults::DemodGetMaxDataEvm() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMaxDataEvm()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMaxDataEvm()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (!result()->setup()->GetDemodStatus())
        return res;
    BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMaxDataEvm()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMaxDataEvm()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[LteExec::LTE_MAX_DATA_EVM];  //TODO: Check for size

    return(res);
}

// Return Symbol number at which maximum EVM occurs.
FloatM LteResults::DemodGetMaxDataEvmLocation() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMaxDataEvmLocation()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMaxDataEvmLocation()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (!result()->setup()->GetDemodStatus())
        return res;
    BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMaxDataEvmLocation()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMaxDataEvmLocation()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[LteExec::LTE_MAX_DATA_EVM_LOC];  //TODO: Check for size

    return(res);
}

// Return Overall RMS EVM in percent measured at the beginning of the 3GPP EVM timing window.
FloatM LteResults::DemodGetRmsEvmHiWindow() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmHiWindow()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmHiWindow()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (result()->setup()->GetEnableEvmWindow())
    {
        if (!result()->setup()->GetDemodStatus())
            return res;
        BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
        
        if(timedOut) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmHiWindow()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return res;
        }
        
        if(result()->setup()->IsWrongDeviceId()) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmHiWindow()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return res;
        }
        
        std::string rname = result()->setup()->GetEvmResultsBuffName();
    
        FloatM1D datas;
        DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);
    
        res = datas[LteExec::LTE_RMS_EVM_HI_WINDOW];  //TODO: Check for size
    }
    else
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmHiWindow()->ERROR->EVM Window Results are not enabled. Use DemodEnableEvmWindow() to enable EVM window results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;        
    }

    return(res);
}


// Return Overall RMS EVM in percent measured at the beginning of the 3GPP EVM timing window.
FloatM LteResults::DemodGetRmsEvmLoWindow() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmLoWindow()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmLoWindow()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (result()->setup()->GetEnableEvmWindow())
    {
        if (!result()->setup()->GetDemodStatus())
            return res;
        BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
        
        if(timedOut) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmLoWindow()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return res;
        }
        
        if(result()->setup()->IsWrongDeviceId()) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmLoWindow()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
                return res;
        }
        
        std::string rname = result()->setup()->GetEvmResultsBuffName();
    
        FloatM1D datas;
        DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);
    
        res = datas[LteExec::LTE_RMS_EVM_LO_WINDOW];  //TODO: Check for size
    }
    else
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetRmsEvmLoWindow()->ERROR->EVM Window Results are not enabled. Use DemodEnableEvmWindow() to enable EVM window results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;        
    }
    
    return(res);
}

// RMS magnitude error in degrees measured at the beginning of the 3GPP evm window.
FloatM LteResults::DemodGetMagErrorHiWindow() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMagErrorHiWindow()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMagErrorHiWindow()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (result()->setup()->GetEnableEvmWindow())
    {
        if (!result()->setup()->GetDemodStatus())
            return res;
        BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
        
        if(timedOut) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMagErrorHiWindow()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return res;
        }
        
        if(result()->setup()->IsWrongDeviceId()) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMagErrorHiWindow()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return res;
        }
        
        std::string rname = result()->setup()->GetEvmResultsBuffName();
    
        FloatM1D datas;
        DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);
    
        res = datas[LteExec::LTE_MAG_ERR_HI_WINDOW];  //TODO: Check for size
    }
    else
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMagErrorHiWindow()->ERROR->EVM Window Results are not enabled. Use DemodEnableEvmWindow() to enable EVM window results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;        
    }
    
    return(res);
}

// RMS magnitude error in degrees measured at the end of the 3GPP evm window.
FloatM LteResults::DemodGetMagErrorLoWindow() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMagErrorLoWindow()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMagErrorLoWindow()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (result()->setup()->GetEnableEvmWindow())
    {
        if (!result()->setup()->GetDemodStatus())
            return res;
        BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
        
        if(timedOut) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMagErrorLoWindow()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return res;
        }
        
        if(result()->setup()->IsWrongDeviceId()) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMagErrorLoWindow()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return res;
        }
        
        std::string rname = result()->setup()->GetEvmResultsBuffName();
    
        FloatM1D datas;
        DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);
    
        res = datas[LteExec::LTE_MAG_ERR_LO_WINDOW];  //TODO: Check for size
    }
    else
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMagErrorLoWindow()->ERROR->EVM Window Results are not enabled. Use DemodEnableEvmWindow() to enable EVM window results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;        
    }
    
    return(res);
}

// RMS phase error in degrees measured at the beginning of the 3GPP evm window.
FloatM LteResults::DemodGetPhaseErrorHiWindow() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetPhaseErrorHiWindow()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetPhaseErrorHiWindow()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (result()->setup()->GetEnableEvmWindow())
    {
        if (!result()->setup()->GetDemodStatus())
            return res;
        BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
        
        if(timedOut) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetPhaseErrorHiWindow()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return res;
        }
        
        if(result()->setup()->IsWrongDeviceId()) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetPhaseErrorHiWindow()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return res;
        }
        
        std::string rname = result()->setup()->GetEvmResultsBuffName();
    
        FloatM1D datas;
        DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);
    
        res = datas[LteExec::LTE_PHASE_ERR_HI_WINDOW];  //TODO: Check for size
    }
    else
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetPhaseErrorHiWindow()->ERROR->EVM Window Results are not enabled. Use DemodEnableEvmWindow() to enable EVM window results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;        
    }
    
    return(res);
}

// RMS phase error in degrees measured at the end of the 3GPP evm window.
FloatM LteResults::DemodGetPhaseErrorLoWindow() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->IsCalcEnabled())
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetPhaseErrorLoWindow()->ERROR->Calc is not enabled. Use DemodEnable() to enable LTE Calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if ( !result()->setup()->GetEnableEvmResults() )
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetPhaseErrorLoWindow()->ERROR->EVM Results are not enabled. Use DemodEnableEvmResult() to enable EVM results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if (result()->setup()->GetEnableEvmWindow())
    {
        if (!result()->setup()->GetDemodStatus())
            return res;
        BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
        
        if(timedOut) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetPhaseErrorLoWindow()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return res;
        }
        
        if(result()->setup()->IsWrongDeviceId()) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetPhaseErrorLoWindow()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return res;
        }
        
        std::string rname = result()->setup()->GetEvmResultsBuffName();
    
        FloatM1D datas;
        DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);
    
        res = datas[LteExec::LTE_PHASE_ERR_LO_WINDOW];  //TODO: Check for size
    }
    else
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetPhaseErrorLoWindow()->ERROR->EVM Window Results are not enabled. Use DemodEnableEvmWindow() to enable EVM window results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;        
    }
    
    return(res);
}

// Return the Execution time in ms. 
FloatM LteResults::DemodGetExecutionTime() const
{
    FloatM res = -1.0;
    if (!result()->setup()->GetDemodStatus())
        return res;
    BoolS timedOut = result()->WaitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut){
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::GetExecutionTime()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
            return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[LteExec::LTE_EXEC_TIME];  //TODO: Check for size

    
    return(res);
    

}

// ************ returning arrays from the results ***************
FloatM1D LteResults::DemodGetConstellation()
{
    FloatM1D tempArray;
    // get the name of the buffer we need to read data from
    std::string rname = result()->setup()->GetConstellationResultBuffName();
    // retrieve the data from the buffer and save the size
    
    if (!result()->setup()->GetDemodStatus())
        return (tempArray);
    
    UnsignedM resultSize(DATABUFF.WaitForData(StringS(rname.c_str()), result()->setup()->CapturePin(), result()->setup()->DataTimeout())); 
    if(resultSize.AnyEqual(0)) //if ( DATABUFF.IsDataComplete(rname.c_str(), result()->setup()->CapturePin()).AnyEqual(false)) // data has not been added in the buffer and it timed out
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetConstellation()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return tempArray;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetConstellation()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return tempArray;
    }

    
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), tempArray);
    
//    std::cout<<"LteResults::GetDemodConstellationResult Constellation size: " <<tempArray.GetSize()<<std::endl;
    
    return(tempArray);                                                            
}

FloatM1D LteResults::DemodGetMeasuredTimeDomain()
{
    FloatM1D tempArray(2,0);
    // get the name of the buffer we need to read data from
    std::string rname = result()->setup()->CaptureName();
    
    
    if ( result()->setup()->GetSaveAnalyzedTimeDomain() && result()->setup()->IsCalcEnabled() )
    {
        // retrieve the data from the buffer and save the size
    
        UnsignedM resultSize(DATABUFF.WaitForData(StringS(rname.c_str()), result()->setup()->CapturePin(), result()->setup()->DataTimeout())); //result()->setup()->DataTimeout()); result()->setup()->DataTimeout() is 1ms defult
        if(resultSize.AnyEqual(0)) //if (DATABUFF.IsDataComplete(rname.c_str(), result()->setup()->CapturePin()).AnyEqual(false)) // data has not been added in the buffer and it timed out
        {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMeasuredTimeDomain()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return tempArray;
        }
    
        if(result()->setup()->IsWrongDeviceId()) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::DemodGetMeasuredTimeDomain()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
        // write the data from the buffer to the array
        DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), tempArray);

    
        //std::cout<<"LteResults::GetDemodMeasuredArrayResult msr size: " <<tempArray.GetSize()<<std::endl;
    }
    return(tempArray);                                                            
}

FloatM LteResults::GetAclrResult(const LteAclrChannelType &ChannelType, const AclrChannel &Channel) 
{
    auto reportErr = [this](StringS message) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::GetAclrResult()->ERROR->ACLR Calculations are not enabled for " + message +" . Please enable correct ACLR calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return -999.0;
    };
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::GetAclrResult()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return -999.0;
    }
    
    switch( ChannelType )
    {
        case LTE_ACLR_UTRA_1:
            if(!result()->setup()->GetEnableAclrUtra1() )
            {
                return reportErr("Aclr UTRA 1");
            }
            return result()->m_specResults.GetAclrResult(LTE_UTRA_1_TAG, Channel);
            
        case LTE_ACLR_UTRA_2:
            if(!result()->setup()->GetEnableAclrUtra2() )
            {
                return reportErr("Aclr UTRA 2");
            }
            return result()->m_specResults.GetAclrResult(LTE_UTRA_2_TAG, Channel);
            
        case LTE_ACLR_EUTRA:
            if(!result()->setup()->GetEnableAclrEutra() )
            {
                return reportErr("Aclr EUTRA");
            }
            return result()->m_specResults.GetAclrResult(LTE_EUTRA_TAG, Channel);
            
        default:
            return -999.0;
    }
}

FloatM LteResults::GetAclrResultAbs(const LteAclrChannelType &ChannelType, const AclrChannel &Channel) 
{
    auto reportErr = [this](StringS message) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::GetAclrResultAbs()->ERROR->ACLR Calculations are not enabled for " + message +" . Please enable correct ACLR calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return -999.0;
    };
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::GetAclrResultAbs()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return -999.0;
    }
    
    switch( ChannelType )
    {
        case LTE_ACLR_UTRA_1:
            if(!result()->setup()->GetEnableAclrUtra1() )
            {
                return reportErr("Aclr UTRA 1");
            }
            return result()->m_specResults.GetAclrResultAbs(LTE_UTRA_1_TAG, Channel);
        
        case LTE_ACLR_UTRA_2:
            if(!result()->setup()->GetEnableAclrUtra2() )
            {
                return reportErr("Aclr UTRA 2");
            }
            return result()->m_specResults.GetAclrResultAbs(LTE_UTRA_2_TAG, Channel);
            
        case LTE_ACLR_EUTRA:
            if(!result()->setup()->GetEnableAclrEutra() )
            {
                return reportErr("Aclr EUTRA");
            }
            return result()->m_specResults.GetAclrResultAbs(LTE_EUTRA_TAG, Channel);
            
        default:
            return -999.0;
    }
    
}

FloatM LteResults::GetAclrCenterChannelPower() 
{
    if(!result()->setup()->GetEnableAnyAclr()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::GetAclrCenterChannelPower()->ERROR->ACLR Calculations are not enabled. Use AclrEnable() to enable ACLR calculations!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return -999.0;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::GetAclrCenterChannelPower()->ERROR->Wrong device ID!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return -999.0;
    }
    
    return result()->m_specResults.GetAclrCenterChannelPower();
}



void LteResults::Print()
{    std::cout << *this; 
}

std::ostream& operator<<(std::ostream& os, const LteResults& lteEvmResult)
{
    std::vector<StringS> WarningMessages;
    
    if (lteEvmResult.result()->setup()->IsCalcEnabled())
    {
        if (!lteEvmResult.result()->setup()->GetEnableEvmResults())
        {
            //os << "Warning!  LTE EVM calculations were not enabled! \n No results to print! Use DemodEnableEvmResult() to enable them! " <<std::endl;
            //WarningMessages.push_back("Warning!  LTE EVM calculations were not enabled! \n No results to print! Use DemodEnableEvmResult() to enable them! ");    
        }
        else
        {
            os << "######### BEGIN: LTE EVM results: #########" << std::endl;
            os << "LTE Calc name            : " << lteEvmResult.result()->setup()->CalcName()     <<std::endl;
            os << "LTE PIN                  : " << lteEvmResult.result()->setup()->CapturePin()   <<std::endl;
            os << "EVM (%)                  : " << lteEvmResult.DemodGetRmsEvmPercent() << std::endl;
            os << "EVM (dB)                 : " << lteEvmResult.DemodGetRmsEvmDb() << std::endl;
            os << "Data EVM (%)             : " << lteEvmResult.DemodGetDataEvm()  << std::endl;   
            os << "Execution time (ms)      : " << lteEvmResult.DemodGetExecutionTime()  << std::endl;

            if (lteEvmResult.result()->setup()->GetEnableIqImbalanceCalc())
            {
                if (lteEvmResult.result()->setup()->GetEnableDcOffsetCorrection())
                {
                    os << "IQ Offset (dB)           : " << lteEvmResult.DemodGetIQOffset()  << std::endl;
                }
            os << "Gain Imbalance (dB)      : " << lteEvmResult.DemodGetGainImbalance()  << std::endl;
            os << "Quadrature Error (deg)   : " << lteEvmResult.DemodGetQuadratureError()  << std::endl;
            }
            os << "Carrier Freq Offset (Hz)       : " << lteEvmResult.DemodGetCarrierFrequencyOffset()  << std::endl;
            os << "RMS Constl. Mag Error (deg)    : " << lteEvmResult.DemodGetRmsMagError()  << std::endl;
            os << "RMS Constl. Phase Error (deg)  : " << lteEvmResult.DemodGetRmsPhaseError()  << std::endl;
            os << "Max RMS EVM data   (%)         : " << lteEvmResult.DemodGetMaxDataEvm()  << std::endl;
            os << "Max RMS EVM data loc (symbol#) : " << lteEvmResult.DemodGetMaxDataEvmLocation()  << std::endl;
            
            /*
            if (!lteEvmResult.result()->setup()->GetEnableDcOffsetCorrection())
                WarningMessages.push_back("Warning!  LTE EVM DC Offset Correction calculations were not enabled! \n Use SetEnableDcOffsetCorrection() to enable it! ");
            if (!lteEvmResult.result()->setup()->GetEnableDataEqualizer())
                WarningMessages.push_back("Warning!  LTE EVM Data Equalizer calculations were not enabled! \n Use SetEnableDataEqualizer() to enable it! ");
            if (!lteEvmResult.result()->setup()->GetEnableIqImbalanceCalc())
                WarningMessages.push_back("Warning!  LTE EVM IQ Imbalance calculations were not enabled! \n Use SetEnableIqImbalanceCalc() to enable it! ");
            if (!lteEvmResult.result()->setup()->GetEnableCfoCorrection())
                WarningMessages.push_back("Warning!  LTE EVM Center Frequency Offset calculations were not enabled! \n Use SetEnableCfoCorrection() to enable it! ");        
            */
            
            if (lteEvmResult.result()->setup()->GetEnableEvmWindow())
            {
               os << "************ EVM Window Results ************ "  << std::endl;
               os << "RMS Evm Window Hi (%)           : " << lteEvmResult.DemodGetRmsEvmHiWindow()  << std::endl; 
               os << "RMS Evm Window Lo (%)           : " << lteEvmResult.DemodGetRmsEvmLoWindow()  << std::endl;
               os << "RMS Mag Error Window Hi (dB)    : " << lteEvmResult.DemodGetMagErrorHiWindow()  << std::endl;
               os << "RMS Mag Error Window Lo (dB)    : " << lteEvmResult.DemodGetMagErrorLoWindow()  << std::endl;
               os << "RMS Phase Error Window Hi (deg) : " << lteEvmResult.DemodGetPhaseErrorHiWindow()  << std::endl;
               os << "RMS Phase Error Window Lo (deg) : " << lteEvmResult.DemodGetPhaseErrorLoWindow()  << std::endl;
               os << "******** End of EVM Window Results ********* "  << std::endl;
            }
            else
            {
               //os << "Warning!  LTE EVM Window calculations were not enabled! Use DemodEnableEvmWindow() to enable them! " <<std::endl;
               //WarningMessages.push_back("Warning!  LTE EVM Window calculations were not enabled! Use DemodEnableEvmWindow() to enable them! ");
            }
            os << "#########   END: LTE EVM results: #########" << std::endl;
        }
        
        if (lteEvmResult.result()->setup()->GetEnableAnyAclr())
        {
        
            LteResults *rp = const_cast<LteResults *> (&lteEvmResult);
        
            os << "######### BEGIN: LTE ACLR results: #########" << std::endl;
            if(lteEvmResult.result()->setup()->GetEnableAclrEutra())
            {
                os << "ACLR EUTRA  Upper Channel : " << rp->GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL) << std::endl;
                os << "ACLR EUTRA  Lower Channel : " << rp->GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL) << std::endl;
            }
            if(lteEvmResult.result()->setup()->GetEnableAclrUtra1())
            {
                os << "ACLR UTRA1  Upper Channel : " << rp->GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL) << std::endl;
                os << "ACLR UTRA1  Lower Channel : " << rp->GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL) << std::endl;
            }
            if (lteEvmResult.result()->setup()->GetEnableAclrUtra2() && (lteEvmResult.result()->setup()->GetChannelBandwidth() != LTE_BW_1p4MHZ) && (lteEvmResult.result()->setup()->GetChannelBandwidth() != LTE_BW_3MHZ))
            {
                os << "ACLR UTRA2  Upper Channel : " << rp->GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL) << std::endl;
                os << "ACLR UTRA2  Lower Channel : " << rp->GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL) << std::endl;
            }
            os << "ACLR actual RBW (Hz)      : " << lteEvmResult.result()->setup()->GetAclrUsedRBW() << std::endl;
            os << "ACLR requested RBW (Hz)   : " << lteEvmResult.result()->setup()->GetAclrRBW() << std::endl;
            os << "#########   END: LTE ACLR results: #########" << std::endl;
        }
        else
        {
           //os << "Warning!  LTE ACLR calculations were not enabled! Use AclrEnable() to enable them! " <<std::endl;
           //WarningMessages.push_back("Warning!  LTE ACLR calculations were not enabled! Use AclrEnable() to enable them! ");
        }
    }
        
    // Display warning messages if all results enabled flags that are not set to true
    if (WarningMessages.size() > 0)
    {
        os << std::endl;
        for (auto wMsg: WarningMessages)
        {
            os << wMsg << std::endl;
        }
    }

    
    return os;
}


void LteResults::Plot(const StringS &optionalPlotID)
{
// from : ModDemodLte::PlotDemod
// (const LteEvmData &data, const FloatM1D &timeDomain, const FloatS &sampleRate, const StringS &optionalPlotID)
//    if (! result()->setup()->GetEnableDemod() )
//    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteResults::Plot()->ERROR->Warning! LTE Demod was not enabled! \n No results to plot! Use DemodEnable() to enable them! \n" , result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
//        return;     
//    }
    
    // IF the DEMODULATOR exit status is not DEMOD_OK error out. This will test for enableDemod. 
    if (!result()->setup()->GetDemodStatus())
        return;
        
            
    StringS workspaceName;
    char    buff[1000];

    if (optionalPlotID != "")
    {   workspaceName = optionalPlotID + "LTE DEMOD";
    }
    else
    {   workspaceName = "LTE DEMOD " + StringS(result()->setup()->CalcName().c_str());
//        workspaceName = "LTE DEMOD" + StringS(result()->setup()->CalcName().c_str());
    }

    FloatM1D    envelope;
    FloatM1D    timeDomain;
    IntM        sizeTimeDomain;
    FloatM1D    freqdomainshift;
//    FloatM1D    timex(timeDomain);
    FloatS      sampleRate = result()->setup()->SampleRate();
    RfPowerSpectrum spectrum;
    
    if (result()->setup()->GetSaveAnalyzedTimeDomain() )
    {
        timeDomain      = DemodGetMeasuredTimeDomain();
        sizeTimeDomain  = timeDomain.GetSize();
        if (sizeTimeDomain.AnyEqual(0))
        {   envelope.SetValue(0, 0);
            envelope.SetValue(1, 0);
            envelope.SetValue(2, 0);
            envelope.SetValue(3, 0);
            freqdomainshift.SetValue(0,0);
            freqdomainshift.SetValue(1,0);
            freqdomainshift.SetValue(2,0);
            freqdomainshift.SetValue(3,0);
        }
        else
        {   MD_MATH.Envelope(timeDomain, envelope);
            envelope += 1e-19;
            envelope = MATH.Log(envelope) * 20.0;
            // making the spectrum 
            spectrum.CreateFromCplxTime(timeDomain, sampleRate, 10e3, 0.0);
            freqdomainshift = spectrum.GetPowerSpectrumArray();
            freqdomainshift = CONV.VoltsTodBm(MATH.Sqrt(freqdomainshift / 2.0)+1e-20, 50.0);
        }
    }

    /*
     *  Create HTML text for the numerical display
     */
    StringS htmlText;

    htmlText = "<html><head></head><body bgcolor=\"black\"><p>&nbsp;</p>";
    htmlText += "<table border=\"0\" cellspacing=\"2\" cellpadding=\"2\" "
                "align=\"left\"><caption>Summary</caption>";

    // Site column text
    htmlText += "<tbody><tr><td>&nbsp;</td><font color=\"yellow\">";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">Site %d&nbsp;&nbsp;&nbsp;&nbsp;</td>", iter.GetValue());
        htmlText += buff;
    }
    htmlText += "</font></tr>";

    if (result()->setup()->GetEnableEvmResults() && result()->setup()->IsCalcEnabled())
    {        
        // EVM (rms)
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">RMS EVM (%)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetRmsEvmPercent()[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
    
        // Data EVM (rms)
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">DATA RMS EVM (%)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetDataEvm()[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
        
        // Data EVM (rms) Peak
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">DATA RMS EVM Pk (%)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f @ sym %zu</td>", DemodGetMaxDataEvm()[*iter].GetScalarValue(),
                 (size_t)DemodGetMaxDataEvmLocation()[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
        
        if (result()->setup()->GetEnableIqImbalanceCalc())
        {
            // IQ offset
            //if (result()->setup()->GetEnableDcOffsetCorrection())
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">IQ Offset (dB)</td>";
            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                if (DemodGetIQOffset()[*iter] == 999.9)
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
                else
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetIQOffset()[*iter].GetScalarValue());
                htmlText += buff;
            }
            htmlText += "</tr></font>";
            
            // Gain Imbalance in dB
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">IQ Gain Imbalance (dB)</td>";
            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                if (DemodGetGainImbalance()[*iter] == 999.9)
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
                else
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetGainImbalance()[*iter].GetScalarValue());
                htmlText += buff;
            }
            htmlText += "</tr></font>";
        
            // Quadrature Error in Deg
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">IQ Quad Error (Deg)</td>";
            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                if (DemodGetQuadratureError()[*iter] == 999.9)
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
                else
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetQuadratureError()[*iter].GetScalarValue());
                htmlText += buff;
            }
            htmlText += "</tr></font>";
        }
        
        // Carrier Frequency Offset in Hz / Freq Error in Hz
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Freq Error (Hz)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            if (DemodGetCarrierFrequencyOffset()[*iter] == 999.9)
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
            else
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetCarrierFrequencyOffset()[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
        
        // RMS constellation phase error in degrees / Phase Error in degrees
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Phase Error (Deg)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            if (DemodGetRmsPhaseError()[*iter] == 999.9)
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
            else
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetRmsPhaseError()[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
        
        // RMS constellation magnitude error in percentage(%)
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Mag Error (%)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            if (DemodGetRmsMagError()[*iter] == 999.9)
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
            else
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetRmsMagError()[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
        
        if (result()->setup()->GetEnableEvmWindow())
        {    
            // Return Overall RMS EVM in percent measured at the beginning of the 3GPP EVM timing window.
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">RMS EVM Hi (%)</td>";
            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                if (DemodGetRmsEvmHiWindow()[*iter] == 999.9)
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
                else
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetRmsEvmHiWindow()[*iter].GetScalarValue());
                htmlText += buff;
            }
            htmlText += "</tr></font>";
            
            // Return Overall RMS EVM in percent measured at the end of the 3GPP EVM timing window. / Evm Lo
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">RMS EVM Lo (%)</td>";
            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                if (DemodGetRmsEvmLoWindow()[*iter] == 999.9)
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
                else
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetRmsEvmLoWindow()[*iter].GetScalarValue());
                htmlText += buff;
            }
            htmlText += "</tr></font>"; 
            
            // RMS phase error in degrees measured at the beginning of the 3GPP evm window.
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Phase Error Hi (Deg)</td>";
            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                if (DemodGetPhaseErrorHiWindow()[*iter] == 999.9)
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
                else
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetPhaseErrorHiWindow()[*iter].GetScalarValue());
                htmlText += buff;
            }
            htmlText += "</tr></font>";  
            
            // RMS phase error in degrees measured at the end of the 3GPP evm window.
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Phase Error Lo (Deg)</td>";
            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                if (DemodGetPhaseErrorLoWindow()[*iter] == 999.9)
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
                else
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetPhaseErrorLoWindow()[*iter].GetScalarValue());
                htmlText += buff;
            }
            htmlText += "</tr></font>";
            
            // RMS magnitude error in % measured at the beginning of the 3GPP evm window.
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Mag Error Hi (%)</td>";
            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                if (DemodGetMagErrorHiWindow()[*iter] == 999.9)
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
                else
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetMagErrorHiWindow()[*iter].GetScalarValue());
                htmlText += buff;
            }
            htmlText += "</tr></font>";
            
            // RMS magnitude error in % measured at the end of the 3GPP evm window.
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Mag Error Lo (%)</td>";
            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                if (DemodGetMagErrorLoWindow()[*iter] == 999.9)
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
                else
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetMagErrorLoWindow()[*iter].GetScalarValue());
                htmlText += buff;
            }
            htmlText += "</tr></font>"; 
         
            
            
            //htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">------------ End EVM Window Results ------------</td>";
            //htmlText += "</tr></font>";
                     
        }
    }
    
    if (0) //result()->setup()->GetEnableAclr()
    {        
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">ACLR EUTRA  Upper Channel</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            if (GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL)[*iter] == 999.9)
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
            else
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL)[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
        
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">ACLR EUTRA  Lower Channel</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            if (GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL)[*iter] == 999.9)
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
            else
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL)[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
        
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">ACLR UTRA1  Upper Channel</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            if (GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL)[*iter] == 999.9)
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
            else
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL)[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
        
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">ACLR UTRA1  Lower Channel</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            if (GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL)[*iter] == 999.9)
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
            else
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL)[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
        
        if (result()->setup()->GetChannelBandwidth() != LTE_BW_1p4MHZ && result()->setup()->GetChannelBandwidth() != LTE_BW_3MHZ)
        {
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">ACLR UTRA2  Upper Channel</td>";
            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                if (GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL)[*iter] == 999.9)
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
                else
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL)[*iter].GetScalarValue());
                htmlText += buff;
            }
            htmlText += "</tr></font>";
            
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">ACLR UTRA2  Lower Channel</td>";
            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                if (GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL)[*iter] == 999.9)
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
                else
                    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL)[*iter].GetScalarValue());
                htmlText += buff;
            }
            htmlText += "</tr></font>";
        }
        
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">ACLR actual RBW (Hz)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {

            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", result()->setup()->GetAclrUsedRBW());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
        
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">ACLR requested RBW (Hz)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {

            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", result()->setup()->GetAclrRBW());
            htmlText += buff;
        }
        htmlText += "</tr></font>";        
        
        //htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">------------- End ACLR Results -------------</td>";
        //htmlText += "</tr></font>";
        
    }
    
    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";

    // Plot
    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black
    VSAPlotter::PlotConfiguration pconfig;
    
    
    // Constellation plot
    pconfig = VSAPlotter::PLOT.GetConfigConstellation();
    pconfig.plotconfig.Title              = "";
    pconfig.plotconfig.SubTitle           = "";
    pconfig.dataconfig.Type               = PAIRS_PLUSES_PLOT;
    if ( result()->setup()->GetEnableConstellation() )
    {   
        VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellation", DemodGetConstellation(), 0, 0, 20, 50,
                              pconfig);
    }
    else
    {   pconfig.plotconfig.Title              = "Constellation must be enabled in LteCalc for display";
        pconfig.plotconfig.SubTitle           = "Constellation Disabled";
        FloatM1D const_Arry_temp(2);
        VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellation", const_Arry_temp, 0, 0, 20, 50,
                              pconfig);
    }
    
    // TO DO: update with the data from the spectrum buffer 
    
    
       
    if (result()->setup()->GetSaveAnalyzedTimeDomain())
    {   // plotting the envelope
        pconfig                     = VSAPlotter::PLOT.GetConfigLine();
        pconfig.yaxisconfig.Label   = "dB";
        pconfig.xaxisconfig.Label   = "Sample";
        VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope Measured", "envelope", envelope, 0, 50, 100, 50, pconfig);
        
        //plot bar over time domain section that was actually used for analysis
        UnsignedM offset = result()->setup()->BufferOffset(); //complex
        UnsignedM calcSamples = result()->setup()->DemodGetExpectedNumComplexSamples(); //complex
        FloatM peakValue = MATH.Max(envelope);
        FloatM1D analyzedSamples(envelope.GetSize(), NAN);

        analyzedSamples.Slice(offset, offset + calcSamples-1) = peakValue + MATH.Abs(peakValue*0.2);
        VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope Measured", "Samples Analyzed", analyzedSamples, 0, 50, 46, 50, pconfig);
        
        // plotting the spectrum
        pconfig                   = VSAPlotter::PLOT.GetConfigLine();
        pconfig.yaxisconfig.Label = "dBc";
        pconfig.xaxisconfig.Label = "Bin"; 
        VSAPlotter::PLOT.LockedLine(workspaceName, "Frequency Domain", "freq domain", freqdomainshift, 21, 0, 25, 50,
                                    pconfig);
    }else
    {   // plotting the envelope
        VSAPlotter::PLOT.ClearPlot(workspaceName, "Envelope Measured");
        pconfig                     = VSAPlotter::PLOT.GetConfigLine();
        pconfig.yaxisconfig.Label   = "dB";
        pconfig.xaxisconfig.Label   = "Sample";
        pconfig.plotconfig.Title    = "Time Domain must be enabled in LteCalc for displaying the envelope";
        pconfig.plotconfig.SubTitle = "Envelope Disabled";
        FloatM1D emptySamples(1); // NOTE: Because using UTL_VOID retains old plot despite calling ClearPlot in the beginning
        VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope Measured", "envelope", emptySamples, 0, 50, 100, 50, pconfig);
        
        // plotting the spectrum
        VSAPlotter::PLOT.ClearPlot(workspaceName, "Frequency Domain");
        pconfig                   = VSAPlotter::PLOT.GetConfigLine();
        pconfig.yaxisconfig.Label = "dBc";
        pconfig.xaxisconfig.Label = "Bin"; 
        pconfig.plotconfig.Title    = "Time Domain must be enabled in LteCalc for displaying the spectrum";
        pconfig.plotconfig.SubTitle = "Frequency Domain Disabled";
        FloatM1D emptyFreqDomainShift(1);
        VSAPlotter::PLOT.LockedLine(workspaceName, "Frequency Domain", "freq domain", emptyFreqDomainShift, 21, 0, 25, 50, pconfig);
    }
    
    StringS aclrPlotID("ACLR");
    if (result()->setup()->GetEnableAnyAclr())
    {
        PlotAclrResults(aclrPlotID);
    }
    else
    {
        //Delete any existing ACLR workspace if it exists 
        //StringS specCalcName = result()->m_specResults.getName(); // spec name cannot be 
        //StringS aclrWorkspaceName = StringS(specCalcName.c_str())+ "_" + aclrPlotID;       
        //VSAPlotter::PLOT.ClearPlot(aclrWorkspaceName, "Spectrum");
        //VSAPlotter::PLOT.ClearPlot(aclrWorkspaceName, "Time Domain");       
        //VSAPlotter::PLOT.DeleteWorkspace(aclrWorkspaceName);
    }
    
    VSAPlotter::PLOT.LockedHTML(workspaceName, "Results", htmlText, 47, 0, 52, 50);

    
}

void LteResults::PlotAclrResults(const StringS &optionalPlotID)
{
    if(!result()->setup()->GetEnableAnyAclr()) {
        return ;
    }
    result()->m_specResults.Plot(optionalPlotID);
}


}
}