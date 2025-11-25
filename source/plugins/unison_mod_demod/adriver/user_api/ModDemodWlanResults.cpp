#include "UTL_ModDemodWlanResults.h"
#include "ModDemodWlanResultsImpl.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "CalcManager.h"
#include "cosmlib/exception/Exceptions.h"

namespace UTL {
    namespace APPS {
    
WlanResults::WlanResults(const StringS &SetupName, const PinM &MeasurePin) 
: BaseResults(std::move(std::unique_ptr<WlanResultsImpl>(new WlanResultsImpl(SetupName, MeasurePin))))
{}
 
WlanResults::~WlanResults()
{}


auto WlanResults::result() -> WlanResultsImpl*
{  return static_cast<WlanResultsImpl*>(BaseResults::result()); }

auto WlanResults::result() const -> WlanResultsImpl const*
{  return static_cast<WlanResultsImpl const*>(BaseResults::result()); }

FloatM WlanResults::DemodGetRmsEvmPercent() const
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
    
    UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(), result()->setup()->DataTimeout())); //DISCUSS Should user specify a timeout?

    if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(resultsBufferName, result()->setup()->CapturePin()).AnyEqual(false)) //if(!(sz.AnyEqual(0)))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanResults::GetEvmResultsBuffName()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanExec::WLAN_RMS_EVM_PCT];  //TODO: Check for size
    
    

    return(res);
}


FloatM WlanResults::DemodGetRmsEvmDb() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 999.99;
        return defaultRes;
    }

    FloatM res = DemodGetRmsEvmPercent();
    
    if((res < 0) || (res > 999))
        res = 999.99;
    else
        res = 20.0*MATH.Log((res+1e-20)/100.0);

    return(res);
}


FloatM WlanResults::DemodGetPeakSymbolEvm() const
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

    if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(resultsBufferName, result()->setup()->CapturePin()).AnyEqual(false)) //if(!(sz.AnyEqual(0)))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanResults::DemodResultsGetPeakSymbolEvm()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
    
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = datas[WlanExec::WLAN_PEAK_SYM_EVM];  //TODO: Check for size

    return(res);
}


FloatM WlanResults::DemodGetPeakSymbolEvmDb() const
{
    if(!result()->setup()->IsCalcEnabled())
    {
        FloatM defaultRes = 999.99;
        return defaultRes;
    }

    FloatM res = DemodGetPeakSymbolEvm();

    if((res < 0) || (res > 999))
        res = 999.99;
    else
        res = 20.0*MATH.Log((res+1e-20)/100.0);

    return(res);
}


IntM WlanResults::DemodGetPeakSymbolEvmLoc() const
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

    if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(resultsBufferName, result()->setup()->CapturePin()).AnyEqual(false)) //if(!(sz.AnyEqual(0)))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanResults::DemodResultsGetPeakSymbolEvmLoc()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
        
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = UnsignedM(datas[WlanExec::WLAN_PEAK_SYM_EVM_LOC]);  //TODO: Check for size


    return(res);
}

IntM WlanResults::DemodGetSyncSampleLocation() const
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

    if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(resultsBufferName, result()->setup()->CapturePin()).AnyEqual(false)) //if(!(sz.AnyEqual(0)))
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanResults::DemodResultsGetSyncSampleLocation()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
        return res;
    }
        
    DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), datas);
    res = UnsignedM(datas[WlanExec::WLAN_PEAK_SYNC_SAMPLE_LOC]);  //TODO: Check for size
 

    return(res);
}


// void WlanResults::PlotMask()
// {
//     StringS plotTag = result()->setup()->CalcName().c_str();
//     result()->m_specResults.Plot(plotTag);
// }




void WlanResults::Print()
{
     std::cout << *this;
}

std::ostream& operator<<(std::ostream& os, const WlanResults& wlanEvmResult)
{
    if(!wlanEvmResult.result()->setup()->IsCalcEnabled())
    {
        os << "##############  Warning: Demod is not enabled! ##############"<<std::endl;
    }
    else
    {
        os << " ##############  WLAN EVM RESULTS  ############## "                          <<std::endl; 
        os << "WLAN Calc name:: "          << wlanEvmResult.result()->setup()->CalcName()   <<std::endl;
        os << " -- EVM Results -- "                                                         <<std::endl; 
        os << "Evm RMS (%) = "             << wlanEvmResult.DemodGetRmsEvmPercent()         <<std::endl; 
        os << "Evm RMS (dB) = "            << wlanEvmResult.DemodGetRmsEvmDb()              <<std::endl; 
        os << "Evm RMS peak (%) = "        << wlanEvmResult.DemodGetPeakSymbolEvm()         <<std::endl;
        os << "Evm RMS peak (dB) = "       << wlanEvmResult.DemodGetPeakSymbolEvmDb()       <<std::endl;
        os << "Evm RMS peak location = "   << wlanEvmResult.DemodGetPeakSymbolEvmLoc()      <<std::endl;
        os << "Sync peak location = "      << wlanEvmResult.DemodGetSyncSampleLocation()    <<std::endl;
        os << " ############  END WLAN EVM RESULTS  ############ "                          <<std::endl; 
    }

    if(wlanEvmResult.result()->setup()->SpectrumIsEnabledMask())
    {
        os << " ##############  WLAN Spectrum Mask RESULTS  ############## "                <<std::endl; 
        os << "WLAN Calc name:: "          << wlanEvmResult.result()->setup()->CalcName()   <<std::endl;
        os << " -- Spectrum Mask Results -- "                                               <<std::endl; 
        os << "Spectrum mask [SITE:pass/fail] =  ";
        
        WlanResults &newWlanEvmResult = const_cast<WlanResults&>(wlanEvmResult);

        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            os <<*iter<<": "; (BoolS) newWlanEvmResult.SpectrumGetMaskResult()[*iter].GetScalarValue() ? os << "Pass" : os << "Fail";
            os <<",  "; 
        }
        os << std::endl;
        
        // os << "Spectrum mask = ";        newWlanEvmResult.SpectrumGetMaskResult() ? os << " Pass" << std::endl : os << " Fail"<< std::endl;
        // os << "Spectrum mask pass/fail= "                     << newWlanEvmResult.SpectrumGetMaskResult()               <<std::endl;
        
        os << "Spectrum mask margin (dBm) = "                    << newWlanEvmResult.SpectrumGetMinMaskMargin()               <<std::endl; 
        os << "Spectrum mask margin Upper (dBm) = "              << newWlanEvmResult.SpectrumGetMaskMarginUpper()          <<std::endl; 
        os << "Spectrum mask margin Lower (dBm) = "              << newWlanEvmResult.SpectrumGetMaskMarginLower()          <<std::endl; 
        os << "Spectrum mask margin frequency loc (Hz) = "       << newWlanEvmResult.SpectrumGetMaskMarginFrequency()      <<std::endl; 
        os << "Spectrum mask margin frequency loc Upper (Hz) = " << newWlanEvmResult.SpectrumGetMinMaskMarginFrequencyUpper() <<std::endl; 
        os << "Spectrum mask margin frequency loc Lower (Hz) = " << newWlanEvmResult.SpectrumGetMinMaskMarginFrequencyLower() <<std::endl;
        os << "Spectrum mask effective bandwidth (Hz) = "        << newWlanEvmResult.result()->setup()->SpectrumGetEffectiveMaskBandwidth() <<std::endl;  
        os << " ############  END WLAN Spectrum Mask RESULTS  ############ "                          <<std::endl; 
    }

    return os;
}


FloatM1D WlanResults::DemodGetEvmVsSymbol() const
{
    FloatM1D tempArray(1,0);
    if(result()->setup()->DemodIsEnabledEvmVsSymbolResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetEvmVsSymbolBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(resultsBufferName, result()->setup()->CapturePin()).AnyEqual(false)) //if(!(sz.AnyEqual(0)))
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanResults::DemodResultsGetEvmVsSymbol()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    }
 

    return(tempArray);
}


FloatM1D WlanResults::DemodGetConstellation() const
{
    FloatM1D tempArray(2,0);
    if(result()->setup()->DemodIsEnabledConstellationResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
    
        const StringS resultsBufferName = StringS((result()->setup()->GetConstellationBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(resultsBufferName, result()->setup()->CapturePin()).AnyEqual(false)) //if(!(sz.AnyEqual(0)))
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanResults::DemodResultsGetConstellation()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
            
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    }
 

    return(tempArray);
}

FloatM1D WlanResults::DemodGetRefConstellation() const
{
    FloatM1D tempArray(2,0);
    if(result()->setup()->DemodIsEnabledConstellationResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetRefConstellationBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(resultsBufferName, result()->setup()->CapturePin()).AnyEqual(false)) //if(!(sz.AnyEqual(0)))
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanResults::DemodResultsGetRefConstellation()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    }
 

    return(tempArray);
}


FloatM1D WlanResults::DemodGetPilotMagVsSymbol() const
{
    FloatM1D tempArray(1,0);
    if(result()->setup()->DemodIsEnabledPilotMagVsSymbolResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetPilotMagVsSymbolBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(resultsBufferName, result()->setup()->CapturePin()).AnyEqual(false)) //if(!(sz.AnyEqual(0)))
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanResults::DemodResultsGetPilotMagVsSymbol()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    }
 

    return(tempArray);
}


FloatM1D WlanResults::DemodGetPilotPhaseVsSymbol() const
{
    FloatM1D tempArray(1,0);
    if(result()->setup()->DemodIsEnabledPilotPhaseVsSymbolResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetPilotPhaseVsSymbolBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(resultsBufferName, result()->setup()->CapturePin()).AnyEqual(false)) //if(!(sz.AnyEqual(0)))
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanResults::DemodResultsGetPilotPhaseVsSymbol()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
        
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    }
 
    return(tempArray);
}


FloatM1D WlanResults::DemodGetChannelMagResponse() const
{
    FloatM1D tempArray(1,0);
    if(result()->setup()->DemodIsEnabledChannelMagResponseResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetChannelMagResponseBufferName()).c_str());
        
        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(resultsBufferName, result()->setup()->CapturePin()).AnyEqual(false)) //if(!(sz.AnyEqual(0)))
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanResults::DemodResultsGetChannelMagResponse()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
            
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
    } 

    return(tempArray); //still require fftshift and envelope
}

FloatM1D WlanResults::DemodGetMeasuredTimeDomain() const
{
    FloatM1D tempArray(2,0);
    if(result()->setup()->DemodIsEnabledMeasuredTimeDomainResult() && result()->setup()->IsCalcEnabled())
    {
        if(result()->setup()->IsWrongDeviceId()) {
                return tempArray;
        }
        
        const StringS resultsBufferName = StringS((result()->setup()->GetBufferNameMeasuredTimeDomain()).c_str());

        UnsignedM resultSize(DATABUFF.WaitForData(resultsBufferName, result()->setup()->CapturePin(),result()->setup()->DataTimeout()));

        if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(resultsBufferName, result()->setup()->CapturePin()).AnyEqual(false)) //if(!(sz.AnyEqual(0)))
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "WlanResults::DemodResultsGetMeasuredTimeDomain()->ERROR->Timeout while reading results!", result()->setup()->CapturePin(), NO_SITES, StringS( (result()->setup()->CalcName()).c_str()),  __FILE__, __LINE__);
            return tempArray;
        }
            
        DATABUFF.Read(resultsBufferName, result()->setup()->CapturePin(), tempArray);
        
    }

    return(tempArray);
}


/*
 *  INTERNAL USE - Plotting function called by the EVM method
 */
void WlanResults::Plot()
{
    this->Plot(StringS(result()->setup()->CalcName().c_str()));
}

void WlanResults::Plot(StringS workspaceName)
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
        pconfig.plotconfig.SubTitle           = "Constellation must be enabled in WlanCalc for display";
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
        pconfig.plotconfig.SubTitle           = "EVM vs Symbol must be enabled in WlanCalc for display";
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
        pconfig.plotconfig.SubTitle           = "TimeDomain must be enabled in WlanCalc for display";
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
        pconfig.plotconfig.SubTitle           = "Pilot Phase vs Symbol must be enabled in WlanCalc for display";
        pconfig.plotconfig.Title              = "Pilot Phase vs Symbol Disabled";
    
    }
    VSAPlotter::PLOT.LockedLine(workspaceName, "Pilot Phase vs Symbol", "pilotPhase", DemodGetPilotPhaseVsSymbol(), 47, 33, 23, 33, pconfig);

    
    //Pilot Mag Vs Symbol
    pconfig.yaxisconfig.Label = "Mag";
    pconfig.plotconfig.SubTitle           = "";
    pconfig.plotconfig.Title   = "";
    if(!(result()->setup()->DemodIsEnabledPilotMagVsSymbolResult())){
        pconfig.plotconfig.SubTitle           = "Pilot Mag vs Symbol must be enabled in WlanCalc for display";
        pconfig.plotconfig.Title              = "Pilot Mag vs Symbol Disabled";
    
    }
    VSAPlotter::PLOT.LockedLine(workspaceName, "Pilot Mag vs Symbol", "pilotMag", DemodGetPilotMagVsSymbol(), 47, 66, 23, 34, pconfig);
    
    
    double fs = result()->setup()->SignalGetSampleRate();
    FloatS rfFreq = result()->setup()->RfFrequency();
    RfPowerSpectrum spec;
    FloatM1D spectrArray(1, 0);
    
    if(result()->setup()->DemodIsEnabledMeasuredTimeDomainResult())
    {
        spec.CreateFromCplxTime(timeDomain, fs, 100_KHz, rfFreq);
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
        pconfig.plotconfig.SubTitle           = "TimeDomain must be enabled in WlanCalc for display";
        pconfig.plotconfig.Title              = "Spectrum is Disabled";
    
    }

    VSAPlotter::PLOT.LockedLine(workspaceName, "Frequency Domain", "freq domain", spectrArray, 21, 0, 25, 50,
                                pconfig);
    
    
    
    
    VSAPlotter::PLOT.LockedHTML(workspaceName, "Results", htmlText, 71, 0, 28, 100);

    
}// Plot()



    BoolM WlanResults::SpectrumGetMaskResult()
    {
        BoolM res = false;
        if(result()->setup()->IsWrongDeviceId()) {
            return res;
        }

        if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
        {
            // result()->m_specResults.SetDataTimeOut(GetDataTimeout());

            res = result()->m_specResults.GetMaskResult();
        }
        
        return(res);
    }

    FloatM WlanResults::SpectrumGetMaskMarginLower()
    {
        FloatM res = -999.99;
        if(result()->setup()->IsWrongDeviceId()) {
            return res;
        }

        if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
        {
            res = result()->m_specResults.GetMinMaskMargin(DOT11_SPEC_MARGIN_LOWER_ADJACENT); //DOT11_SPEC_MARGIN_LOWER
        }

        return(res); 
    }

    FloatM WlanResults::SpectrumGetMaskMarginUpper()
    {
        FloatM res = -999.99;
        if(result()->setup()->IsWrongDeviceId()) {
            return res;
        }

        if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
        {
            res = result()->m_specResults.GetMinMaskMargin(DOT11_SPEC_MARGIN_UPPER_ADJACENT); //DOT11_SPEC_MARGIN_UPPER
        }

        return(res);
    }


    FloatM WlanResults::SpectrumGetMinMaskMargin()
    {
        FloatM res = -999.99;
        if(result()->setup()->IsWrongDeviceId()) {
            return res;
        }

        FloatM tempResLower;
        FloatM tempResUpper;
        if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
        {
            tempResLower = SpectrumGetMaskMarginLower();
            tempResUpper = SpectrumGetMaskMarginUpper();
            if(tempResLower < tempResUpper)
                res = tempResLower;
            else
                res = tempResUpper;
        }

        return(res); 
    }


    FloatM WlanResults::SpectrumGetMinMaskMarginFrequencyLower()
    {
        FloatM res = -999.99;
        if(result()->setup()->IsWrongDeviceId()) {
            return res;
        }

        if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
        {
            res = result()->m_specResults.GetMinMaskMarginFrequency(DOT11_SPEC_MARGIN_LOWER_ADJACENT);
        }

        return(res); 
    }

    FloatM WlanResults::SpectrumGetMinMaskMarginFrequencyUpper()
    {
        FloatM res = -999.99;
        if(result()->setup()->IsWrongDeviceId()) {
            return res;
        }

        if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
        {
            res = result()->m_specResults.GetMinMaskMarginFrequency(DOT11_SPEC_MARGIN_UPPER_ADJACENT);
        }

        return(res);
    }

    FloatM WlanResults::SpectrumGetMaskMarginFrequency()
    {
        FloatM res = -999.99;
        if(result()->setup()->IsWrongDeviceId()) {
            return res;
        }

        FloatM tempResLower;
        FloatM tempResUpper;
        if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
        {
            tempResLower = SpectrumGetMaskMarginLower();
            tempResUpper = SpectrumGetMaskMarginUpper();
            if(tempResLower < tempResUpper)
                res = SpectrumGetMinMaskMarginFrequencyLower();
            else
                res = SpectrumGetMinMaskMarginFrequencyUpper();
        }

        return(res); 
    }

    void WlanResults::SpectrumPlotMask()
    {
        if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
        {
            this->SpectrumPlotMask(StringS(result()->setup()->CalcName().c_str()));   
        }
    }

    void WlanResults::SpectrumPlotMask(const StringS &plotTag)
    {
        if(result()->setup()->SpectrumIsEnabledMask()  && result()->setup()->SpectrumIsEnabledMaskInternal())
        {
            result()->m_specResults.Plot(plotTag);   
        }
    }

    void WlanResults::SetDataTimeOut(const FloatS &timeout) //non-virtual override
    {
        BaseResults::SetDataTimeOut(timeout);
        result()->m_specResults.SetDataTimeOut(GetDataTimeout());
    }
    
} // APPS
} // UTL