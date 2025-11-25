#include "UTL_ModDemodWlanTxCalc.h"
#include "ModDemodBaseCalcImpl.h"
#include "ModDemodWlanTxCalcImpl.h"
#include "BufferedData.h"

namespace UTL {
    namespace APPS {
    
WlanTxCalc::WlanTxCalc(const StringS &SetupName, const PinM &MeasurePin) 
: BaseCalc(std::move(std::unique_ptr<WlanTxCalcImpl>(new WlanTxCalcImpl(SetupName, MeasurePin))))
{}

WlanTxCalc::~WlanTxCalc(){}

auto WlanTxCalc::calc() -> WlanTxCalcImpl*
{  return static_cast<WlanTxCalcImpl*>(BaseCalc::calc()); }

auto WlanTxCalc::calc() const -> WlanTxCalcImpl const*
{  return static_cast<WlanTxCalcImpl const*>(BaseCalc::calc()); }
    

void WlanTxCalc::Initialize()
{
    //Signal Description 
    SignalSetDataCyclicPrefix(CP_1_4TH);
    SignalSetPpduFormat(HE_SU);
    SignalSetLtfLegnth(HE_LTF_4X);
    SignalSetBandwidth(BW_80);
    SignalSetSampleRate(100e6);
    SignalSetModMapping(MOD_UNKNOWN);

    // Demodulation Specific Configuration
    calc()->setup()->EnableCalc(true);
    DemodSetPhaseTracking(true);
    DemodSetCfoCorrection(true);
    DemodSetPulseSearch(true);

    DemodSetDataEqualizer(false);
    DemodSetMagTracking(false);
    DemodSetTimingTracking(false);
    DemodEnableEqualizerSmoothing(false);
    DemodSetSpectralInversion(false);
    DemodSetSymbolTimeOffsetPercent(-3.125);
    DemodSetDebug(0);

    // Demodulation Results Settings
    DemodEnableConstellationResult(false);
    DemodEnableEvmVsSymbolResult(false);
    DemodEnablePilotMagVsSymbolResult(false);
    DemodEnablePilotPhaseVsSymbolResult(false);
    DemodEnableChannelMagResponseResult(false);
    DemodEnableMeasuredTimeDomainResult(false);
    DemodEnableFrameSpectrumeResult(false);
    DemodEnableTimeDelayResult(false);
    DemodEnableSymClockErrorResult(false);
    DemodEnableIqErrorsResult(false);

    // SpectrumEnableMask(false);
    // calc()->setup()->SpectrumEnableMaskInternal(false);
    // calc()->setup()->SpectrumEnableForcedMaskInternal(false);
}


//***********************************
//Signal Description 
//***********************************
void WlanTxCalc::SignalSetDataCyclicPrefix(const DOT11AX_CYCLIC_PREFIX_INTERVAL dataCyclicPrefixLength)
{
    calc()->setup()->SignalSetDataCyclicPrefix(dataCyclicPrefixLength);
}

void WlanTxCalc::SignalSetPpduFormat(const DOT11AX_PPDU_FORMAT ppduFormat)
{
    calc()->setup()->SignalSetPpduFormat(ppduFormat);
}

void WlanTxCalc::SignalSetLtfLegnth(const DOT11AX_HE_LTF_LENGTH ltfLength)
{
    calc()->setup()->SignalSetLtfLegnth(ltfLength);
}

void WlanTxCalc::SignalSetBandwidth(const DOT11AX_SIGNAL_BANDWIDTH signalBandwidth)
{
    calc()->setup()->SignalSetBandwidth(signalBandwidth);
}

void WlanTxCalc::SignalDescribeFromWaveform(const Dot11AxWaveformData &waveformData)
{
    calc()->setup()->SignalSetDataCyclicPrefix(waveformData.cyclicPrefix);
    calc()->setup()->SignalSetPpduFormat(waveformData.ppduFormat);
    calc()->setup()->SignalSetLtfLegnth(waveformData.heLtfLength);
    calc()->setup()->SignalSetBandwidth(waveformData.signalBandwidth);
}

void WlanTxCalc::SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &rfWaveInfo)
{
    RfModulation::WlanWaveformInfo wlanWfmInfo(rfWaveInfo);
    calc()->setup()->SignalSetDataCyclicPrefix(wlanWfmInfo.GetCyclicPrefix());
    calc()->setup()->SignalSetPpduFormat(wlanWfmInfo.GetPpduFormat());
    calc()->setup()->SignalSetLtfLegnth(wlanWfmInfo.GetLtfLength());
    calc()->setup()->SignalSetBandwidth(wlanWfmInfo.GetChannelBandwidth());
}

void WlanTxCalc::SignalSetSampleRate(const FloatS captureSampleRate)
{
    calc()->setup()->SignalSetSampleRate(captureSampleRate);
    calc()->setup()->SetCalcSampleRate(captureSampleRate);
    // calc()->setup()->SpectrumSetMaskSampleRate(captureSampleRate);
}

void WlanTxCalc::SignalSetModMapping(const DOT11_MAPPING setit)
{
    calc()->setup()->SignalSetModMapping(setit);
}

//************************************
//Demodulation Specific Configuration
//***********************************z
void WlanTxCalc::DemodSetDataEqualizer(const BoolS enable)
{ 
    calc()->setup()->DemodSetDataEqualizer(enable);
}

void WlanTxCalc::DemodSetPhaseTracking(const BoolS enable)
{
   calc()->setup()->DemodSetPhaseTracking(enable);
}

void WlanTxCalc::DemodSetMagTracking(const BoolS enable)
{
    calc()->setup()->DemodSetMagTracking(enable);
}

void WlanTxCalc::DemodSetTimingTracking(const BoolS enable)
{
    calc()->setup()->DemodSetTimingTracking(enable);
}

void WlanTxCalc::DemodSetCfoCorrection(const BoolS enable)
{
    calc()->setup()->DemodSetCfoCorrection(enable);
}
void WlanTxCalc::DemodSetPulseSearch(const BoolS enable)
{
    calc()->setup()->DemodSetPulseSearch(enable);
}
void WlanTxCalc::DemodSetSpectralInversion(const BoolS enable)
{
    calc()->setup()->DemodSetSpectralInversion(enable);
}
void WlanTxCalc::DemodSetSymbolTimeOffsetPercent(const FloatS setit)
{
    calc()->setup()->DemodSetSymbolTimeOffsetPercent(setit);
}
void WlanTxCalc::DemodSetDebug(const int debugLevel)
{
    calc()->setup()->DemodSetDebug(debugLevel);
}

void WlanTxCalc::DemodEnable(const BoolS enable)
{
    calc()->setup()->EnableCalc(enable);
}

//Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
void WlanTxCalc::DemodSetOffsetSamples(const UnsignedM &OffsetSamples) 
{
    calc()->setup()->SetOffsetSamples(OffsetSamples);
}

//Returns the number of offset samples from the beginning of the capture to the start of the calc
UnsignedM WlanTxCalc::DemodGetOffsetSamples()
{
    return calc()->setup()->CalcOffsetSamples();
}

//Sets the number of measure samples used for calculation
void WlanTxCalc::DemodSetCalcSamples(const UnsignedS &CalcSamples)
{
    calc()->setup()->SetCalcSamples(CalcSamples);
}

//Returns the number of measure samples used for calculation
UnsignedS WlanTxCalc::DemodGetCalcSamples()
{
    return calc()->setup()->CalcSamples();
}

void WlanTxCalc::DemodEnableEqualizerSmoothing(const BoolS enable)
{
    calc()->setup()->DemodEnableEqualizerSmoothing(enable);
}

void WlanTxCalc::DemodSetEqualizerSmoothingWindowSize(IntS numSubcarriers)
{
    if(DemodIsEnabledEqualizerSmoothing())
    {
        calc()->setup()->DemodSetEqualizerSmoothingWindowSize(numSubcarriers);
    }  
}

//**********************************************************
// Demodulation Results Settings
//**********************************************************
//Enable API's
void WlanTxCalc::DemodEnableConstellationResult(const BoolS enable)
{
    calc()->setup()->DemodEnableConstellationResult(enable);
}

void WlanTxCalc::DemodEnableEvmVsSymbolResult(const BoolS enable)
{
    calc()->setup()->DemodEnableEvmVsSymbolResult(enable);
}

void WlanTxCalc::DemodEnablePilotMagVsSymbolResult(const BoolS enable)
{
    calc()->setup()->DemodEnablePilotMagVsSymbolResult(enable);
}

void WlanTxCalc::DemodEnablePilotPhaseVsSymbolResult(const BoolS enable)
{
    calc()->setup()->DemodEnablePilotPhaseVsSymbolResult(enable);
}

void WlanTxCalc::DemodEnableChannelMagResponseResult(const BoolS enable)
{
    calc()->setup()->DemodEnableChannelMagResponseResult(enable);
}

void WlanTxCalc::DemodEnableMeasuredTimeDomainResult(const BoolS enable)
{
    calc()->setup()->DemodEnableMeasuredTimeDomainResult(enable);
}

void WlanTxCalc::DemodEnableTimeDelayResult(const BoolS enable)
{
    calc()->setup()->DemodEnableTimeDelayResult(enable);
}
void WlanTxCalc::DemodEnableSymClockErrorResult(const BoolS enable)
{
    calc()->setup()->DemodEnableSymClockErrorResult(enable);
}
void WlanTxCalc::DemodEnableIqErrorsResult(const BoolS enable)
{
    calc()->setup()->DemodEnableIqErrorsResult(enable);
}
void WlanTxCalc::DemodEnableFrameSpectrumeResult(const BoolS enable)
{
    calc()->setup()->DemodEnableFrameSpectrumeResult(enable);
}

// void WlanTxCalc::SpectrumEnableMask(const BoolS enable)
// {
//     calc()->setup()->SpectrumEnableMask(enable);
//     calc()->setup()->SpectrumEnableMaskInternal(enable);
// }

// void WlanTxCalc::SpectrumSetMaskBandwidth(const FloatS value)
// {
//     calc()->setup()->SpectrumSetMaskBandwidth(value);
// }


////////////////////////////////////////////
///////////// --- GET API's --- ////////////
////////////////////////////////////////////

//**********************************************************
// -- GET -- Demodulation Specific Configuration
//**********************************************************
DOT11AX_CYCLIC_PREFIX_INTERVAL WlanTxCalc::SignalGetDataCyclicPrefix() const
{ 
    return(calc()->setup()->SignalGetDataCyclicPrefix());
}

DOT11AX_PPDU_FORMAT WlanTxCalc::SignalGetPpduFormat() const
{ 
    return(calc()->setup()->SignalGetPpduFormat());
}

DOT11AX_HE_LTF_LENGTH WlanTxCalc::SignalGetLtfLegnth() const
{ 
    return(calc()->setup()->SignalGetLtfLegnth());
}

DOT11AX_SIGNAL_BANDWIDTH WlanTxCalc::SignalGetBandwidth() const
{ 
    return(calc()->setup()->SignalGetBandwidth());
}

FloatS WlanTxCalc::SignalGetSampleRate() const
{ 
    return(calc()->setup()->SignalGetSampleRate());
}

DOT11_MAPPING WlanTxCalc::SignalGetModMapping() const
{ 
    return(calc()->setup()->SignalGetModMapping());
}

//**********************************************************
// -- GET -- Demodulation Specific Configuration
//**********************************************************

BoolS WlanTxCalc::DemodGetPhaseTracking() const
{
    return(calc()->setup()->DemodGetPhaseTracking());
}

BoolS WlanTxCalc::DemodGetMagTracking() const
{
    return(calc()->setup()->DemodGetMagTracking());
}

BoolS WlanTxCalc::DemodGetTimingTracking() const
{
    return(calc()->setup()->DemodGetTimingTracking());
}

int WlanTxCalc::DemodGetDebug() const
{
    return(calc()->setup()->DemodGetDebug());
}

BoolS WlanTxCalc::DemodIsEnabledDemodulation() const
{
    return(calc()->setup()->IsCalcEnabled());
}

BoolS WlanTxCalc::DemodIsEnabledEqualizerSmoothing() const
{
    return(calc()->setup()->DemodIsEnabledEqualizerSmoothing());
}

IntS WlanTxCalc::DemodGetEqualizerSmoothingWindowSize() const
{
    return(calc()->setup()->DemodGetEqualizerSmoothingWindowSize());
}

BoolS WlanTxCalc::DemodGetDataEqualizer()const
{
    return(calc()->setup()->DemodGetDataEqualizer());
}

BoolS WlanTxCalc::DemodGetCfoCorrection()const
{
    return(calc()->setup()->DemodGetCfoCorrection());
}
BoolS WlanTxCalc::DemodGetPulseSearch()const
{
    return(calc()->setup()->DemodGetPulseSearch());
}
BoolS WlanTxCalc::DemodGetSpectralInversion()const
{
    return(calc()->setup()->DemodGetSpectralInversion());
}

//**********************************************************
// -- GET -- Demodulation Results Settings
//**********************************************************
BoolS WlanTxCalc::DemodIsEnabledConstellationResult() const
{
    return(calc()->setup()->DemodIsEnabledConstellationResult());
}

BoolS WlanTxCalc::DemodIsEnabledEvmVsSymbolResult() const
{
    return(calc()->setup()->DemodIsEnabledEvmVsSymbolResult());
}

BoolS WlanTxCalc::DemodIsEnabledPilotMagVsSymbolResult() const
{
    return(calc()->setup()->DemodIsEnabledPilotMagVsSymbolResult());
}

BoolS WlanTxCalc::DemodIsEnabledPilotPhaseVsSymbolResult() const
{
    return(calc()->setup()->DemodIsEnabledPilotPhaseVsSymbolResult());
}

BoolS WlanTxCalc::DemodIsEnabledChannelMagResponseResult() const
{
    return(calc()->setup()->DemodIsEnabledChannelMagResponseResult());
}

BoolS WlanTxCalc::DemodIsEnabledMeasuredTimeDomainResult() const
{
    return(calc()->setup()->DemodIsEnabledMeasuredTimeDomainResult());
}
FloatS WlanTxCalc::DemodGetSymbolTimeOffsetPercent() const
{
    return(calc()->setup()->DemodGetSymbolTimeOffsetPercent());
}

// BoolS WlanTxCalc::SpectrumIsEnabledMask() const
// {
//     return(calc()->setup()->SpectrumIsEnabledMask());
// }

// FloatS WlanTxCalc::SpectrumGetMaskBandwidth() const
// {
//     return(calc()->setup()->SpectrumGetMaskBandwidth());
// }

// FloatS WlanTxCalc::SpectrumStandardMaskBandwidth()
// {
//     return(calc()->setup()->SpectrumStandardMaskBandwidth());
// }

// //Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
// void WlanTxCalc::SpectrumMaskSetOffsetSamples(const UnsignedM &OffsetSamples)
// {
//     calc()->m_specCalc.SetOffsetSamples(OffsetSamples);
// }

// //Returns the number of offset samples from the beginning of the capture to the start of the calc
// UnsignedM WlanTxCalc::SpectrumMaskGetOffsetSamples() const
// {
//     return calc()->m_specCalc.GetOffsetSamples();
// }

// //Sets the number of measure samples used for calculation
// void WlanTxCalc::SpectrumMaskSetCalcSamples(const UnsignedS &CalcSamples)
// {
//     calc()->setup()->SpectrumSetMaskNumberOfSamples(CalcSamples);
// }

// //Returns the number of measure samples used for calculation
// UnsignedS WlanTxCalc::SpectrumMaskGetCalcSamples() const
// {
//     return calc()->setup()->SpectrumGetMaskNumberOfSamples();
// }

BoolS WlanTxCalc::DemodIsEnabledTimeDelayResult() const
{
    return(calc()->setup()->DemodIsEnabledTimeDelayResult());
}
BoolS WlanTxCalc::DemodIsEnabledSymClockErrorResult() const
{
    return(calc()->setup()->DemodIsEnabledSymClockErrorResult());
}
BoolS WlanTxCalc::DemodIsEnabledIqErrorsResult() const
{
    return(calc()->setup()->DemodIsEnabledIqErrorsResult());
}

void WlanTxCalc::Print()
{
     std::cout << *this;
}

std::ostream& operator<<(std::ostream& os, const WlanTxCalc& wlanc)
{
    os<<" ##############  WLAN-TX DEMOD CALC DEBUG  ############## "                 <<std::endl; 
    os << "Calc name:: "            << wlanc.calc()->setup()->CalcName()   <<std::endl;
    os << "Analysis Samples   :  "  << wlanc.calc()->setup()->CalcSamples()<< std::endl;
    os << "Analysis Offset    :  "  << wlanc.calc()->setup()->CalcOffsetSamples()<<std::endl; 
    os<<" -------------------------------- "  <<std::endl;
    os<<" ------ Signal Description ------ "  <<std::endl; 
    switch(wlanc.SignalGetDataCyclicPrefix())
    {
        case CP_1_16TH:
            os<<"Data cyclic prefix = 1/16th (0.8us)"      <<std::endl; break;
        case CP_1_8TH:
            os<<"Data cyclic prefix = 1/8th (1.6us)"       <<std::endl; break;
        case CP_1_4TH:
            os<<"Data cyclic prefix = 1/4th (3.2us)"       <<std::endl; break;
        default:
            os<<"Data cyclic prefix = Unknown "   <<std::endl; break;
    }

    switch(wlanc.SignalGetPpduFormat())
    {
        case NON_HT:
            os<<"       PPDU format = Legacy"           <<std::endl; break;
        case HT_MM:
            os<<"       PPDU format = HT Mixed Mode"    <<std::endl; break;
        case HT_GF:
            os<<"       PPDU format = HT Greefield"     <<std::endl; break;
        case VHT:
            os<<"       PPDU format = VHT"              <<std::endl; break;
        case HE_SU:
            os<<"       PPDU format = HE-SU"            <<std::endl; break;
        case HE_MU:
            os<<"       PPDU format = HE-MU"            <<std::endl; break;
        case HE_EXT_SU:
            os<<"       PPDU format = HE-EXT-SU"        <<std::endl; break;
        case HE_TRIG:
            os<<"       PPDU format = HE Triggered"     <<std::endl; break;
        case EHT_BETA:
            os<<"       PPDU format = EHT-BETA"         <<std::endl; break;
        case EHT_BETA2:
            os<<"       PPDU format = EHT-BETA2"        <<std::endl; break;
        case EHT_BETA3:
            os<<"       PPDU format = EHT-BETA3"        <<std::endl; break;
        default:
            os<<"       PPDU format = Unknown "        <<std::endl; break;
    }
    if(wlanc.SignalGetPpduFormat() > VHT){
        switch(wlanc.SignalGetLtfLegnth())
        {
            case HE_LTF_1X:
                os<<"        LTF length = 1x"        <<std::endl; break;
            case HE_LTF_2X:
                os<<"        LTF length = 2x"        <<std::endl; break;
            case HE_LTF_4X:
                os<<"        LTF length = 4x"        <<std::endl; break;
            default:
                os<<"        LTF length = Unknown " <<std::endl; break;
        }
    }

    switch(wlanc.SignalGetBandwidth())
    {
        case BW_20:
            os<<"         Bandwidth = 20 MHz"       <<std::endl; break;
        case BW_40:
            os<<"         Bandwidth = 40 MHz"       <<std::endl; break;
        case BW_80:
            os<<"         Bandwidth = 80 MHz"       <<std::endl; break;
        case BW_160:
            os<<"         Bandwidth = 160 MHz"      <<std::endl; break;
        case BW_320:
            os<<"         Bandwidth = 320 MHz"      <<std::endl; break;
        default:
            os<<"         Bandwidth = Unknown "    <<std::endl; break;
    }
    os<<" Sample rate [sps] = "  <<wlanc.SignalGetSampleRate() / (double)1e6 <<"M"<< std::endl;  

    switch(wlanc.SignalGetModMapping())
    {
        case MOD_QBPSK:
            os<<"Modulation mapping = QBPSK"      <<std::endl; break;
        case MOD_BPSK:
            os<<"Modulation mapping = BPSK"      <<std::endl; break;
        case MOD_QPSK:
            os<<"Modulation mapping = QPSK"      <<std::endl; break;
        case MOD_QAM16:
            os<<"Modulation mapping = 16-QAM"    <<std::endl; break;
        case MOD_QAM64:
            os<<"Modulation mapping = 64-QAM"    <<std::endl; break;
        case MOD_QAM256:
            os<<"Modulation mapping = 256-QAM"   <<std::endl; break;
        case MOD_QAM1024:
            os<<"Modulation mapping = 1024-QAM"  <<std::endl; break;
        default:
            os<<"Modulation mapping = Unknown " <<std::endl; break;
    }

    os<<" -------------------------------- "  <<std::endl;
    os<<" -- Demodulation Configuration -- "  <<std::endl; 
    os<<"     Demod status  = ";    wlanc.DemodIsEnabledDemodulation()            ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"    Phase tracking = ";    wlanc.DemodGetPhaseTracking()             ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"Magnitude tracking = ";    wlanc.DemodGetMagTracking()               ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl; 
    os<<"   Timing tracking = ";    wlanc.DemodGetTimingTracking()            ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"      Pulse search = ";    wlanc.DemodGetPulseSearch()               ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"    CFO correction = ";    wlanc.DemodGetCfoCorrection()             ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"Spectral inversion = ";    wlanc.DemodGetSpectralInversion()         ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"           Data EQ = ";    wlanc.DemodGetDataEqualizer()             ? os << " Enabled (Preamble + Data)" << std::endl : os << " Disabled (Preamble only)"<< std::endl;
    os<<"       EQ smoother = ";    wlanc.DemodIsEnabledEqualizerSmoothing()  ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
        
    if(wlanc.DemodIsEnabledEqualizerSmoothing())
    {
        os<<"EQ smoother window size = "<<wlanc.DemodGetEqualizerSmoothingWindowSize() <<std::endl;
    }
    os<<" Symbol Time Offset [%] = ";  wlanc.DemodGetSymbolTimeOffsetPercent() < 0 ? os << wlanc.DemodGetSymbolTimeOffsetPercent() * (-1.0) << std::endl : os << wlanc.DemodGetSymbolTimeOffsetPercent() << std::endl;

    os<<" -------------------------------- "  <<std::endl;
    os<<" ------- Results Settings ------- " <<std::endl;  
    os<<"         Constellation = ";   wlanc.DemodIsEnabledConstellationResult()        ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl; 
    os<<"        EVM vs. symbol = ";   wlanc.DemodIsEnabledEvmVsSymbolResult()          ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;  
    os<<"  Pilot mag vs. symbol = ";   wlanc.DemodIsEnabledPilotMagVsSymbolResult()     ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"Pilot phase vs. symbol = ";   wlanc.DemodIsEnabledPilotPhaseVsSymbolResult()   ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"  Channel mag response = ";   wlanc.DemodIsEnabledChannelMagResponseResult()   ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"           Time domain = ";   wlanc.DemodIsEnabledMeasuredTimeDomainResult()   ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"            Time delay = ";   wlanc.DemodIsEnabledTimeDelayResult()            ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"    Symbol clock error = ";   wlanc.DemodIsEnabledSymClockErrorResult()        ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"             IQ errors = ";   wlanc.DemodIsEnabledIqErrorsResult()             ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    
    // os<<" -- Spectrum Mask Settings -- " <<std::endl;
    // os<<"Spectrum Mask status: ";  wlanc.SpectrumIsEnabledMask()  ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    // if(wlanc.SpectrumIsEnabledMask())
    // {
    //     os<<"Spectrum mask bandwidth requested = " <<wlanc.SpectrumGetMaskBandwidth();
        
    //     if(wlanc.calc()->setup()->SpectrumGetUserRequestedMaskBandwidth() == 0)
    //     {
    //         os<<" Warning! Not set by user. Please check the mask results for the effective mask bandwidth value used."  <<std::endl;   
    //     }
    //     else
    //     {
    //         os<<std::endl;
    //     }
        
    //     os<<"Spectrum mask samples        = "       <<wlanc.SpectrumMaskGetCalcSamples()   <<std::endl;
    //     os<<"Spectrum mask offset samples = "       <<wlanc.SpectrumMaskGetOffsetSamples() <<std::endl;
    //     os<<"Spectrum mask used rbw       = "       <<wlanc.calc()->setup()->SpectrumGetMaskUsedRbw() <<std::endl;
    // }

    os<<" ############  END WLAN-TX DEMOD CALC DEBUG  ############ " <<std::endl;
    return os;
} // operator<<


    } // APPS
} // UTL