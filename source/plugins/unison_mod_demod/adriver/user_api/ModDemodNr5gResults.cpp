#include "UTL_ModDemodNr5gResults.h"
#include "UTL_ModDemodPlotter.h"
#include "ModDemodNr5gResultsImpl.h"
#include "CalcManager.h"
#include "dev/UnisonErrors.h"
#include "BufferedData.h"

namespace UTL {
    namespace APPS {
    
Nr5gResults::Nr5gResults(const StringS &SetupName, const PinM &MeasurePin) 
: BaseResults(std::move(std::unique_ptr<Nr5gResultsImpl>(new Nr5gResultsImpl(SetupName, MeasurePin))))
{}
 
Nr5gResults::~Nr5gResults()
{}


auto Nr5gResults::result() -> Nr5gResultsImpl*
{  return static_cast<Nr5gResultsImpl*>(BaseResults::result()); }

auto Nr5gResults::result() const -> Nr5gResultsImpl const*
{  return static_cast<Nr5gResultsImpl const*>(BaseResults::result()); }

BoolS Nr5gResults::WaitForResults(const FloatS &timeOutPeriod) const
{
    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GResults::WaitForResults->Warning: this API is obsolete and will be removed in a future OS release. Each of the result retrieval API's will wait automatically and so this API is no longer required", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
    const StringS localResultName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());
    UnsignedM resultSize(DATABUFF.WaitForData(localResultName, result()->setup()->CapturePin(), timeOutPeriod)); 
    
    if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(localResultName, result()->setup()->CapturePin()).AnyEqual(false))
        return(true);  // we timed out ! 
    return(false);
}  


FloatM Nr5gResults::DemodGetRmsEvmPercent() const
{
    FloatM res = 999.99;
    
    if (!result()->setup()->GetDemodStatus() || !result()->setup()->GetEnableEvmResults())
        return res;
        
    BoolS timedOut = result()->waitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut){
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GResults::DemodGetRmsEvmPercent()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
            return res;
    }
    
    const StringS localResultName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());
    FloatM1D datas;
    DATABUFF.Read(localResultName, result()->setup()->CapturePin(), datas);

    res = datas[Nr5gExec::NR5G_RMS_EVM_PCT];  //TODO: Check for size

       
    
    return(res);
}

FloatM Nr5gResults::DemodGetRmsEvmDb() const
{   FloatM res = 999.99;
    
    if (!result()->setup()->GetDemodStatus() || !result()->setup()->GetEnableEvmResults())
        return res;
    
    BoolS timedOut = result()->waitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GResults::GetRmsEvmDb()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
            return res;
    }
    
    const StringS localResultName = StringS((result()->setup()->GetEvmResultsBuffName()).c_str());
    FloatM1D datas;
    DATABUFF.Read(localResultName, result()->setup()->CapturePin(), datas);

    res = datas[Nr5gExec::NR5G_RMS_EVM_DB];  //TODO: Check for size

    return res;
}

// Return the EVM of the symbols in dB.
FloatM Nr5gResults::DemodGetDataEvm() const
{
    FloatM res = 999.99;
    if (!result()->setup()->GetDemodStatus() || !result()->setup()->GetEnableEvmResults())
        return res;
    BoolS timedOut = result()->waitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GResults::GetDataEvm()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
            return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[Nr5gExec::NR5G_DATA_EVM];  //TODO: Check for size

    return(res);
}

// Return DMRS EVM.
FloatM Nr5gResults::DemodGetDmrsEvm() const
{
    FloatM res = 999.99;
    if (!result()->setup()->GetDemodStatus() || !result()->setup()->GetEnableEvmResults())
        return res;
    BoolS timedOut = result()->waitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GResults::GetDmrsEvm()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
            return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[Nr5gExec::NR5G_DMRS_EVM];  //TODO: Check for size

    return(res);
}




FloatM1D Nr5gResults::DemodGetDataEvmVsSymbol() const
{
    FloatM1D tempArray;
    // get the name of the buffer we need to read data from
    std::string rname = result()->setup()->GetDataEvmVsSymbolBuffName();
    // retrieve the data from the buffer and save the size
    
    if (!result()->setup()->GetDemodStatus() || !result()->setup()->GetEnableEvmResults())
        return (tempArray);
    
    UnsignedM resultSize(DATABUFF.WaitForData(StringS(rname.c_str()), result()->setup()->CapturePin(), result()->setup()->DataTimeout())); 
    if(resultSize.AnyEqual(0)) //if ( DATABUFF.IsDataComplete(rname.c_str(), result()->setup()->CapturePin()).AnyEqual(false)) // data has not been added in the buffer and it timed out
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
        "Nr5GResults::DemodGetDataEvmVsSymbol()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", 
        result()->setup()->CapturePin(), NO_SITES, 
        StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return tempArray;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
            return tempArray;
    }

    
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), tempArray);
    
//    std::cout<<"Nr5gResults::DemodGetDataEvmVsSymbol size: " <<tempArray.GetSize()<<std::endl;
    
    return(tempArray); 
}

FloatM1D Nr5gResults::DemodGetDataEvmVsSlot() const
{
    FloatM1D tempArray;
    // get the name of the buffer we need to read data from
    std::string rname = result()->setup()->GetDataEvmVsSlotBuffName();
    // retrieve the data from the buffer and save the size
    
    if (!result()->setup()->GetDemodStatus() || !result()->setup()->GetEnableEvmResults())
        return (tempArray);
    
    UnsignedM resultSize(DATABUFF.WaitForData(StringS(rname.c_str()), result()->setup()->CapturePin(), result()->setup()->DataTimeout())); 
    if(resultSize.AnyEqual(0)) //if ( DATABUFF.IsDataComplete(rname.c_str(), result()->setup()->CapturePin()).AnyEqual(false)) // data has not been added in the buffer and it timed out
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
        "Nr5GResults::DemodGetDataEvmVsSlot()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", 
        result()->setup()->CapturePin(), NO_SITES, 
        StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return tempArray;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
            return tempArray;
    }

    
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), tempArray);
    
//    std::cout<<"Nr5gResults::DemodGetDataEvmVsSlot size: " <<tempArray.GetSize()<<std::endl;
    
    return(tempArray); 
}


FloatM1D Nr5gResults::DemodGetDmrsEvmVsSymbol() const
{
    FloatM1D tempArray;
    // get the name of the buffer we need to read data from
    std::string rname = result()->setup()->GetDmrsEvmVsSymbolBuffName();
    // retrieve the data from the buffer and save the size
    
    if (!result()->setup()->GetDemodStatus() || !result()->setup()->GetEnableEvmResults())
        return (tempArray);
    
    UnsignedM resultSize(DATABUFF.WaitForData(StringS(rname.c_str()), result()->setup()->CapturePin(), result()->setup()->DataTimeout())); 
    if(resultSize.AnyEqual(0)) //if ( DATABUFF.IsDataComplete(rname.c_str(), result()->setup()->CapturePin()).AnyEqual(false)) // data has not been added in the buffer and it timed out
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
        "Nr5GResults::DemodGetDmrsEvmVsSymbol()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", 
        result()->setup()->CapturePin(), NO_SITES, 
        StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return tempArray;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
            return tempArray;
    }

    
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), tempArray);
    
//    std::cout<<"Nr5gResults::DemodGetDmrsEvmVsSymbol  size: " <<tempArray.GetSize()<<std::endl;
    
    return(tempArray); 
}


FloatM1D Nr5gResults::DemodGetDmrsEvmVsSlot() const
{
    FloatM1D tempArray;
    // get the name of the buffer we need to read data from
    std::string rname = result()->setup()->GetDmrsEvmVsSlotBuffName();
    // retrieve the data from the buffer and save the size
    
    if (!result()->setup()->GetDemodStatus() )
        return (tempArray);
    
    UnsignedM resultSize(DATABUFF.WaitForData(StringS(rname.c_str()), result()->setup()->CapturePin(), result()->setup()->DataTimeout())); 
    if(resultSize.AnyEqual(0)) //if ( DATABUFF.IsDataComplete(rname.c_str(), result()->setup()->CapturePin()).AnyEqual(false)) // data has not been added in the buffer and it timed out
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
        "Nr5GResults::DemodGetDmrsEvmVsSlot()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", 
        result()->setup()->CapturePin(), NO_SITES, 
        StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return tempArray;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
            return tempArray;
    }

    
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), tempArray);
    
//    std::cout<<"Nr5gResults::DemodGetDmrsEvmVsSlot size: " <<tempArray.GetSize()<<std::endl;
    
    return(tempArray); 
}



// Return the Execution time in ms. 
FloatM Nr5gResults::DemodGetExecutionTime() const
{
    FloatM res = -1.0;
    if (!result()->setup()->GetDemodStatus() || !result()->setup()->GetEnableEvmResults())
        return res;   
    BoolS timedOut = result()->waitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut){
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GResults::GetExecutionTime()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
            return res;
    }
    
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[Nr5gExec::NR5G_EXEC_TIME];  //TODO: Check for size

    
    return(res);
    

}

// Return the IQ Offset in dB.
FloatM Nr5gResults::DemodGetIQOffset() const
{
    FloatM res = 999.99;
    if (!result()->setup()->GetDemodStatus() || !result()->setup()->GetEnableEvmResults())
        return res;

    BoolS timedOut = result()->waitForResults(result()->setup()->DataTimeout()); //TODO: Should user specify a timeout?
    
    if(timedOut) {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GResults::GetIQOffset()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
            return res;
    }
        
    std::string rname = result()->setup()->GetEvmResultsBuffName();

    FloatM1D datas;
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

    res = datas[Nr5gExec::NR5G_IQ_OFFSET_DB];  //TODO: Check for size

    return(res);
    

}

// ************ returning arrays from the results ***************
FloatM1D Nr5gResults::DemodGetConstellation()
{
    FloatM1D tempArray;
    // get the name of the buffer we need to read data from
    std::string rname = result()->setup()->GetConstellationResultBuffName();
    // retrieve the data from the buffer and save the size
    
    if (!result()->setup()->GetDemodStatus())
        return (tempArray);
    
    UnsignedM resultSize(DATABUFF.WaitForData(StringS(rname.c_str()), result()->setup()->CapturePin(), result()->setup()->DataTimeout())); 
    if(resultSize.AnyEqual(0)) //if ( DATABUFF.IsDataComplete(rname.c_str(), result()->setup()->CapturePin()).AnyEqual(false)) // data has not been added in the buffer and it timed out
    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GResults::GetDemodConstellationResult()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return tempArray;
    }
    
    if(result()->setup()->IsWrongDeviceId()) {
            return tempArray;
    }

    
    DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), tempArray);
    
//    std::cout<<"Nr5gResults::GetDemodConstellationResult Constellation size: " <<tempArray.GetSize()<<std::endl;
    
    return(tempArray);                                                            
}

FloatM1D Nr5gResults::DemodGetMeasuredTimeDomain()
{
    FloatM1D tempArray(2,0);
    
    if ( result()->setup()->GetSaveAnalyzedTimeDomain())
    {
        if(result()->setup()->IsWrongDeviceId()) {
            return tempArray;
        }
    
        // get the name of the buffer we need to read data from
        std::string rname = result()->setup()->CaptureName();
        // retrieve the data from the buffer and save the size
    
        UnsignedM resultSize(DATABUFF.WaitForData(StringS(rname.c_str()), result()->setup()->CapturePin(), result()->setup()->DataTimeout())); //result()->setup()->DataTimeout()); result()->setup()->DataTimeout() is 1ms defult
        if(resultSize.AnyEqual(0)) //if (DATABUFF.IsDataComplete(rname.c_str(), result()->setup()->CapturePin()).AnyEqual(false)) // data has not been added in the buffer and it timed out
        {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GResults::GetDemodMeasuredArrayResult()->ERROR->Timeout while reading results. Attempt to read results before calculation has finished!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return tempArray;
        }
    
        // write the data from the buffer to the array
        DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), tempArray);
    }
    
    //std::cout<<"Nr5gResults::GetDemodMeasuredArrayResult msr size: " <<tempArray.GetSize()<<std::endl;
    
    return(tempArray);                                                            
}

FloatM Nr5gResults::GetAclrResult(const Nr5gAclrChannelType &ChannelType, const AclrChannel &Channel) 
{
    if(!result()->setup()->GetEnableAclrAny()) {
        return -999.0;
    }
    
result()->m_specResults.SetDataTimeOut(result()->setup()->DataTimeout());
    
    switch( ChannelType )
    {
        case NR5G_ACLR_UTRA_1:
            return result()->m_specResults.GetAclrResult(NR5G_UTRA_1_TAG, Channel);
            
        case NR5G_ACLR_UTRA_2:
            return result()->m_specResults.GetAclrResult(NR5G_UTRA_2_TAG, Channel);
            
        case NR5G_ACLR_EUTRA:
            return result()->m_specResults.GetAclrResult(NR5G_EUTRA_TAG, Channel);
            
        default:
            return -999.0;
    }
}

FloatM Nr5gResults::GetAclrResultAbs(const Nr5gAclrChannelType &ChannelType, const AclrChannel &Channel) 
{
    if(!result()->setup()->GetEnableAclrAny()) {
        return -999.0;
    }
    
result()->m_specResults.SetDataTimeOut(result()->setup()->DataTimeout());

    switch( ChannelType )
    {
        case NR5G_ACLR_UTRA_1:
            return result()->m_specResults.GetAclrResultAbs(NR5G_UTRA_1_TAG, Channel);
            
        case NR5G_ACLR_UTRA_2:
            return result()->m_specResults.GetAclrResultAbs(NR5G_UTRA_2_TAG, Channel);
            
        case NR5G_ACLR_EUTRA:
            return result()->m_specResults.GetAclrResultAbs(NR5G_EUTRA_TAG, Channel);
            
        default:
            return -999.0;
    }
}

FloatM Nr5gResults::GetAclrCenterChannelPower() 
{
    if(!result()->setup()->GetEnableAclrAny()) {
        return -999.0;
    }
result()->m_specResults.SetDataTimeOut(result()->setup()->DataTimeout());

    
    return result()->m_specResults.GetAclrCenterChannelPower();
}



void Nr5gResults::Print()
{    std::cout << *this; 
}

std::ostream& operator<<(std::ostream& os, const Nr5gResults& nr5gEvmResult)
//std::ostream& operator<<(std::ostream& os, const WlanResults& wlanEvmResult)
{
    if ( nr5gEvmResult.result()->setup()->GetEnableEvmResults() && nr5gEvmResult.result()->setup()->IsCalcEnabled())
    {
        os << "######### BEGIN: NR5G EVM results: #########" << std::endl;
        os << "Nr5G Calc name       : " << nr5gEvmResult.result()->setup()->CalcName()     <<std::endl;
        os << "Nr5G PIN             : " << nr5gEvmResult.result()->setup()->CapturePin()   <<std::endl;
        os << "EVM (%)              : " << nr5gEvmResult.DemodGetRmsEvmPercent() << std::endl;
        os << "EVM (dB)             : " << nr5gEvmResult.DemodGetRmsEvmDb() << std::endl;
        os << "Data EVM (%)         : " << nr5gEvmResult.DemodGetDataEvm()  << std::endl;
        os << "Execution time (ms)  : " << nr5gEvmResult.DemodGetExecutionTime()  << std::endl;
        if (nr5gEvmResult.result()->setup()->GetEnableDcOffsetCorrection())
        {   os << "IQOffset (dB)        : " << nr5gEvmResult.DemodGetIQOffset() <<std::endl;    }
        os << "#########   END: NR5G EVM results: #########" << std::endl;
    
    }
    if ( nr5gEvmResult.result()->setup()->GetEnableAclrAny() )
    {
 
    Nr5gResults *rp = const_cast<Nr5gResults *> (&nr5gEvmResult);
    
    os << "######### BEGIN: NR5G ACLR results: #########" << std::endl;
    os << "ACLR EUTRA  Upper Channel(dB) : " << rp->result()->m_specResults.GetAclrResult(NR5G_EUTRA_TAG, UPPER_CHANNEL) << std::endl;
    os << "ACLR EUTRA  Lower Channel(dB) : " << rp->result()->m_specResults.GetAclrResult(NR5G_EUTRA_TAG, LOWER_CHANNEL) << std::endl;
    os << "ACLR UTRA1  Upper Channel(dB) : " << rp->result()->m_specResults.GetAclrResult(NR5G_UTRA_1_TAG, UPPER_CHANNEL) << std::endl;
    os << "ACLR UTRA1  Lower Channel(dB) : " << rp->result()->m_specResults.GetAclrResult(NR5G_UTRA_1_TAG,LOWER_CHANNEL) << std::endl;
    os << "ACLR UTRA2  Upper Channel(dB) : " << rp->result()->m_specResults.GetAclrResult(NR5G_UTRA_2_TAG, UPPER_CHANNEL) << std::endl;
    os << "ACLR UTRA2  Lower Channel(dB) : " << rp->result()->m_specResults.GetAclrResult(NR5G_UTRA_2_TAG, LOWER_CHANNEL) << std::endl;  
    if (nr5gEvmResult.result()->setup()->GetAclrUsedRBW() == 0)
    { 
        os << "ACLR actual RBW (Hz)      : " << nr5gEvmResult.result()->setup()->GetAclrRBW() << std::endl;
    }
    else 
    {
        os << "ACLR actual RBW (Hz)      : " << nr5gEvmResult.result()->setup()->GetAclrUsedRBW() << std::endl;
    }
    os << "ACLR requested RBW (Hz)   : " << nr5gEvmResult.result()->setup()->GetAclrRBW() << std::endl;
    os << "#########   END: NR5G ACLR results: #########" << std::endl;
    }
    if ( ( !nr5gEvmResult.result()->setup()->GetEnableEvmResults() ) && ( !nr5gEvmResult.result()->setup()->GetEnableAclrAny() ) )		
    {		
    os << "Warning!  Nr5G EVM and/or ACLR calculations were not enabled! Use DemodEnableEvmResult() and/or AclrEnable() to enable them! " <<std::endl;		
    }    
    return os;
}


void Nr5gResults::Plot(const StringS &optionalPlotID)
{
// from : ModDemod5GNR::PlotDemod
// (const NR5GEvmData &data, const FloatM1D &timeDomain, const FloatS &sampleRate, const StringS &optionalPlotID)
//    if (! result()->setup()->GetEnableDemod() )
//    {   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5GResults::Plot()->ERROR->Warning! Nr5G Demod was not enabled! \n No results to plot! Use DemodEnable() to enable them! \n" , result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
//        return;     
//    }

    if(!result()->setup()->IsCalcEnabled())
        return;
    
    // IF the DEMODULATOR exit status is not DEMOD_OK error out. This will test for enableDemod. 
    if (!result()->setup()->GetDemodStatus())
        return;
        
            
    StringS workspaceName;
    char    buff[1000];

    if (optionalPlotID != "")
    {   workspaceName = optionalPlotID + "5G NR DEMOD";
    }
    else
    {   workspaceName = "5G NR DEMOD " + StringS(result()->setup()->CalcName().c_str());
//        workspaceName = "5G NR DEMOD" + StringS(result()->setup()->CalcName().c_str());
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

    // DMRS EVM (rms)
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">DMRS RMS EVM (%)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", DemodGetDmrsEvm()[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    // IQ offset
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
    {   pconfig.plotconfig.Title              = "Constellation must be enabled in Nr5gCalc for display";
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
        pconfig                     = VSAPlotter::PLOT.GetConfigLine();
        pconfig.yaxisconfig.Label   = "dB";
        pconfig.xaxisconfig.Label   = "Sample";
        pconfig.plotconfig.Title    = "Time Domain must be enabled in Nr5gCalc for displaying the envelope";
        pconfig.plotconfig.SubTitle = "Envelope Disabled";
        VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope Measured", "envelope", UTL_VOID, 0, 50, 100, 50, pconfig);
        
        // plotting the spectrum
        pconfig                   = VSAPlotter::PLOT.GetConfigLine();
        pconfig.yaxisconfig.Label = "dBc";
        pconfig.xaxisconfig.Label = "Bin"; 
        pconfig.plotconfig.Title    = "Time Domain must be enabled in Nr5gCalc for displaying the spectrum";
        pconfig.plotconfig.SubTitle = "Frequency Domain Disabled";
        VSAPlotter::PLOT.LockedLine(workspaceName, "Frequency Domain", "freq domain", UTL_VOID, 21, 0, 25, 50,
                                    pconfig);
    }
    
    
    FloatM1D dataEvmVsSlot, dataEvmVsSymbol;
    FloatM1D dmrsEvmVsSlot, dmrsEvmVsSymbol;
    dataEvmVsSlot = this->DemodGetDataEvmVsSlot();
    dataEvmVsSymbol = this->DemodGetDataEvmVsSymbol();
    dmrsEvmVsSlot = this->DemodGetDmrsEvmVsSlot();
    dmrsEvmVsSymbol = this->DemodGetDmrsEvmVsSymbol();
    // plotting data EVM vs symbol
    pconfig                   = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Label = "Data RMS EVM (%)";
    pconfig.xaxisconfig.Label = "Symbol"; 
    VSAPlotter::PLOT.LockedLine(workspaceName, "Data EVM vs Symbol", "dataEvmVsSymbol", dataEvmVsSymbol, 47, 0, 20, 12,
                                    pconfig);
    // plotting data EVM vs slot
    pconfig                   = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Label = "Data RMS EVM (%)";
    pconfig.xaxisconfig.Label = "Slot"; 
    VSAPlotter::PLOT.LockedLine(workspaceName, "Data EVM vs Slot", "dataEvmVsSlot", dataEvmVsSlot, 47, 13, 20, 11,
                                    pconfig);
    // plotting the spectrum
    pconfig                   = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Label = "Dmrs RMS EVM (%)";
    pconfig.xaxisconfig.Label = "Symbol"; 
    VSAPlotter::PLOT.LockedLine(workspaceName, "DMRS EVM vs Symbol", "dmrsEvmVsSymbol", dmrsEvmVsSymbol, 47, 25, 20, 12,
                                    pconfig);
    // plotting the spectrum
    pconfig                   = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Label = "Dmrs RMS EVM (%)";
    pconfig.xaxisconfig.Label = "Slot"; 
    VSAPlotter::PLOT.LockedLine(workspaceName, "DMRS EVM vs Slot", "dmrsEvmVsSlot", dmrsEvmVsSlot, 47, 38, 20, 11,
                                    pconfig);  

    VSAPlotter::PLOT.LockedHTML(workspaceName, "Results", htmlText, 68, 0, 31, 50);

    
}

void Nr5gResults::PlotAclrResults()
{
    PlotAclrResults("");
}
void Nr5gResults::PlotAclrResults(const StringS &optionalPlotID)
{
    if(!result()->setup()->GetEnableAclrAny()) {
        return ;
    }
result()->m_specResults.SetDataTimeOut(result()->setup()->DataTimeout());

    result()->m_specResults.Plot(optionalPlotID);
}


}
}