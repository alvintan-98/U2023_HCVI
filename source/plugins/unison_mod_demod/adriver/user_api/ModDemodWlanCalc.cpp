#include "UTL_ModDemodWlanCalc.h"
#include "ModDemodBaseCalcImpl.h"
#include "ModDemodWlanCalcImpl.h"
#include "BufferedData.h"

namespace UTL {
    namespace APPS {
    
    
WlanCalc::WlanCalc(const StringS &SetupName, const PinM &MeasurePin) 
: BaseCalc(std::move(std::unique_ptr<WlanCalcImpl>(new WlanCalcImpl(SetupName, MeasurePin))))
{
}

WlanCalc::~WlanCalc()
{}

auto WlanCalc::calc() -> WlanCalcImpl*
{  return static_cast<WlanCalcImpl*>(BaseCalc::calc()); }

auto WlanCalc::calc() const -> WlanCalcImpl const*
{  return static_cast<WlanCalcImpl const*>(BaseCalc::calc()); }
    

void WlanCalc::Initialize()
{
    //Signal Description 
    SignalSetDataCyclicPrefix(CP_1_4TH);
    SignalSetPpduFormat(HE_SU);
    SignalSetLtfLegnth(HE_LTF_4X);
    SignalSetBandwidth(BW_80);
    SignalSetSampleRate(100e6);
    calc()->setup()->SignalSetRefSampleRate(0);
    calc()->setup()->SignalSetRefLength(0);

    // Demodulation Specific Configuration
    DemodSetEqualizerTraining(LONG_TRAINING_ONLY);
    DemodSetSynchronizationMode(DOT11_FREE_RUN);
    DemodSetPhaseTracking(true);
    DemodSetMagTracking(false);
    DemodSetTimingTracking(false);
    DemodSetDebug(0);
    calc()->setup()->EnableCalc(true);
    calc()->setup()->DemodSetExpectedNumComplexSamples(0);
    calc()->setup()->DemodSetPreComputeData(false);
    DemodEnableEqualizerSmoothing(false);

    // Demodulation Results Settings
    DemodEnableConstellationResult(false);
    DemodEnableEvmVsSymbolResult(false);
    DemodEnablePilotMagVsSymbolResult(false);
    DemodEnablePilotPhaseVsSymbolResult(false);
    DemodEnableChannelMagResponseResult(false);
    DemodEnableMeasuredTimeDomainResult(false);
    SpectrumEnableMask(false);
    calc()->setup()->SpectrumEnableMaskInternal(false);
    calc()->setup()->SpectrumEnableForcedMaskInternal(false);
}



//***********************************
//Signal Description 
//***********************************
void WlanCalc::SignalSetDataCyclicPrefix(const DOT11AX_CYCLIC_PREFIX_INTERVAL dataCyclicPrefixLength)
{
    calc()->setup()->SignalSetDataCyclicPrefix(dataCyclicPrefixLength);
}

void WlanCalc::SignalSetPpduFormat(const DOT11AX_PPDU_FORMAT ppduFormat)
{
    calc()->setup()->SignalSetPpduFormat(ppduFormat);
}

void WlanCalc::SignalSetLtfLegnth(const DOT11AX_HE_LTF_LENGTH ltfLength)
{
    calc()->setup()->SignalSetLtfLegnth(ltfLength);
}

void WlanCalc::SignalSetBandwidth(const DOT11AX_SIGNAL_BANDWIDTH signalBandwidth)
{
    calc()->setup()->SignalSetBandwidth(signalBandwidth);
}

void WlanCalc::SignalDescribeFromWaveform(const Dot11AxWaveformData &waveformData)
{
    calc()->setup()->SignalSetDataCyclicPrefix(waveformData.cyclicPrefix);
    calc()->setup()->SignalSetPpduFormat(waveformData.ppduFormat);
    calc()->setup()->SignalSetLtfLegnth(waveformData.heLtfLength);
    calc()->setup()->SignalSetBandwidth(waveformData.signalBandwidth);
}

void WlanCalc::SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &rfWaveInfo)
{
    RfModulation::WlanWaveformInfo wlanWfmInfo(rfWaveInfo);
    calc()->setup()->SignalSetDataCyclicPrefix(wlanWfmInfo.GetCyclicPrefix());
    calc()->setup()->SignalSetPpduFormat(wlanWfmInfo.GetPpduFormat());
    calc()->setup()->SignalSetLtfLegnth(wlanWfmInfo.GetLtfLength());
    calc()->setup()->SignalSetBandwidth(wlanWfmInfo.GetChannelBandwidth());
}

void WlanCalc::SignalSetSampleRate(const FloatS captureSampleRate)
{
    calc()->setup()->SignalSetSampleRate(captureSampleRate);
    calc()->setup()->SetCalcSampleRate(captureSampleRate);
    
    //JPK
    calc()->setup()->SpectrumSetMaskSampleRate(captureSampleRate);
}

//************************************
//Demodulation Specific Configuration
//************************************
// void WlanCalc::SetDemodSamplingParameters(const FloatS sampleRate, const FloatM timeOffset, const FloatS period) // PENDING IMPLEMENTATION
// {
//     printf("WlanCalc::SetDemodSamplingParameters ERROR -- This API has not been implemented!");
// }

// void WlanCalc::SetDemodResamplingMode(const DEMOD_RESAMPLING_MODE resampleMode)                                  // PENDING IMPLEMENTATION
// {
//     printf("WlanCalc::SetDemodResamplingMode ERROR -- This API has not been implemented!");
// }

// void WlanCalc::SetEqualizationMode(const DOT11_EQUALIZATION_MODE eqMode)                                         // PENDING IMPLEMENTATION
// {
//     printf("WlanCalc::SetEqualizationMode ERROR -- This API has not been implemented!");
// }

void WlanCalc::DemodSetEqualizerTraining(const DOT11_EQUALIZER_TRAINING equalizerTraining)
{ 
    calc()->setup()->DemodSetEqualizerTraining(equalizerTraining);
}

void WlanCalc::DemodSetSynchronizationMode(const DOT11_TRIGGER syncMode)
{
    calc()->setup()->DemodSetSynchronizationMode(syncMode);
}

void WlanCalc::DemodSetPhaseTracking(const BoolS enable)
{
   calc()->setup()->DemodSetPhaseTracking(enable);
}

void WlanCalc::DemodSetMagTracking(const BoolS enable)
{
    calc()->setup()->DemodSetMagTracking(enable);
}

void WlanCalc::DemodSetTimingTracking(const BoolS enable)
{
    calc()->setup()->DemodSetTimingTracking(enable);
}

void WlanCalc::DemodLoadReferenceData(const FloatM1D &refArray, const FloatS refSampleRate, const BoolS forceReload)
{
    if(forceReload)
    {
        calc()->setup()->ClearCalcReferenceBuffers();
        calc()->setup()->SignalSetRefLength(refArray.GetSize());
        calc()->setup()->SignalSetRefSampleRate(refSampleRate);
        calc()->setup()->DemodSetPreComputeData(false);

        StringS refBuffer = StringS(calc()->setup()->GetOriginalReferenceBuffName().c_str());
        
        if(!DATABUFF.IsInContext(refBuffer))
        {
            DATABUFF.Create(refBuffer, DATABUFF_DOUBLE_DATA);  
        }
        else
        {
            DATABUFF.ReleaseStorage(refBuffer); //release previous data
        }
        SitesContext cxt(LOADED_SITES_TYPE); //if the user loads the reference with some sites disabled. Next run around the data wont be there. 
        DATABUFF.Write(refBuffer, calc()->setup()->CapturePin(), refArray);
        
        //If we are going to reload the reference data using this API, there is no precompute option
        //so we need to release any previously computed and stored pre-compute data
        DATABUFF.ReleaseStorage(calc()->setup()->GetOriginalReferencePrecomputeBuffName().c_str());
        
        //setup()->buffersSizes[refBuffer] = DATABUFF.GetDataSize(refBuffer);
    }
}

 

void WlanCalc::DemodLoadReferenceData(const Dot11AxWaveformData &waveformData, const BoolS forceReload)
{
    //This loads the reference time domain array in to the buffer
    //this time domain reference is the minimum required for demodulation
    //We also precompute some of the demod data from the reference data. 
    DemodLoadReferenceData(waveformData.refArray, waveformData.refSampleRate,  forceReload);
    if (forceReload) 
    {
        calc()->DemodLoadReferencePrecomputeData(waveformData); 

        // calc()->setup()->DemodSetWaveformDataPtr(waveformData);
    }
      
}

void WlanCalc::DemodLoadReferenceData(const RfModulation::RfWaveformInfo &rfWaveInfo)
{
    TimeStamper::Stamp(calc()->setup()->CalcName()+"_DemodLoadReferenceData_WlanWaveformInfoInit_Begin_");
    RfModulation::WlanWaveformInfo wlanWfmInfo(rfWaveInfo);
    TimeStamper::Stamp(calc()->setup()->CalcName()+"_DemodLoadReferenceData_WlanWaveformInfoInit_End_DATABUFF_Begin_");

    if ( calc()->setup()->SignalGetRefArrayHash().AnyLess(wlanWfmInfo.GetRefArrayHash()) ||
         calc()->setup()->SignalGetRefArrayHash().AnyGreater(wlanWfmInfo.GetRefArrayHash()) ) // If no hash match is found in any of the sites
    {
        calc()->setup()->SignalSetRefArrayHash(wlanWfmInfo.GetRefArrayHash());
        
        calc()->setup()->ClearCalcReferenceBuffers();
    
        // set the reference sample rate      
        calc()->setup()->SignalSetRefLength(wlanWfmInfo.GetRefArray().GetSize());
        calc()->setup()->SignalSetRefSampleRate(wlanWfmInfo.GetRefSampleRate());
        
        // save the reference array to a buffer
        StringS refBuffer   = StringS(calc()->setup()->GetOriginalReferenceBuffName().c_str());
            
        if (!DATABUFF.IsInContext(refBuffer))
        {
            DATABUFF.Create(refBuffer, DATABUFF_DOUBLE_DATA);
        }
        else
        {
            DATABUFF.ReleaseStorage(refBuffer);
        }
    
        SitesContext cxt(LOADED_SITES_TYPE); //if the user loads the reference with some sites disabled. Next run around the data wont be there.       
        
        DATABUFF.Write(refBuffer, calc()->setup()->CapturePin() , wlanWfmInfo.GetRefArray());   
    }
    
    TimeStamper::Stamp(calc()->setup()->CalcName()+"_DemodLoadReferenceData_DATABUFF_END_");

    
} 


void WlanCalc::DemodSetDebug(const int debugLevel)
{
    calc()->setup()->DemodSetDebug(debugLevel);
}

void WlanCalc::DemodEnable(const BoolS enable)
{
    calc()->setup()->EnableCalc(enable);
}

//Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
void WlanCalc::DemodSetOffsetSamples(const UnsignedM &OffsetSamples) 
{
    calc()->setup()->SetOffsetSamples(OffsetSamples);
}
//Returns the number of offset samples from the beginning of the capture to the start of the calc
UnsignedM WlanCalc::DemodGetOffsetSamples()
{
    return calc()->setup()->CalcOffsetSamples();
}

//Sets the number of measure samples used for calculation
void WlanCalc::DemodSetCalcSamples(const UnsignedS &CalcSamples)
{
    calc()->setup()->SetCalcSamples(CalcSamples);
}
//Returns the number of measure samples used for calculation
UnsignedS WlanCalc::DemodGetCalcSamples()
{
    return calc()->setup()->CalcSamples();
}

void WlanCalc::DemodEnableEqualizerSmoothing(const BoolS enable)
{
    calc()->setup()->DemodEnableEqualizerSmoothing(enable);
}

void WlanCalc::DemodSetEqualizerSmoothingWindowSize(IntS numSubcarriers)
{
    if(DemodIsEnabledEqualizerSmoothing())
    {
        // ensure odd number of subcarriers
        if(!(numSubcarriers % 2))
            numSubcarriers -= 1;
        // ensure min number of subcarriers (upper limit is restricted by Demod)
        if(numSubcarriers < 3)
            numSubcarriers = 3;
        calc()->setup()->DemodSetEqualizerSmoothingWindowSize(numSubcarriers);
    }  
}

//**********************************************************
// Demodulation Results Settings
//**********************************************************
//Enable API's
void WlanCalc::DemodEnableConstellationResult(const BoolS enable)
{
    calc()->setup()->DemodEnableConstellationResult(enable);
}

void WlanCalc::DemodEnableEvmVsSymbolResult(const BoolS enable)
{
    calc()->setup()->DemodEnableEvmVsSymbolResult(enable);
}

void WlanCalc::DemodEnablePilotMagVsSymbolResult(const BoolS enable)
{
    calc()->setup()->DemodEnablePilotMagVsSymbolResult(enable);
}

void WlanCalc::DemodEnablePilotPhaseVsSymbolResult(const BoolS enable)
{
    calc()->setup()->DemodEnablePilotPhaseVsSymbolResult(enable);
}

void WlanCalc::DemodEnableChannelMagResponseResult(const BoolS enable)
{
    calc()->setup()->DemodEnableChannelMagResponseResult(enable);
}

// void WlanCalc::DemodEnableResultsPowerVsSymbol(const BoolS enable)                                                       // PENDING IMPLEMENTATION
// {
//     std::cout<<"WlanCalc::EnableDemodPowerVsSymbolResult ERROR -- This API has not been implemented!"<<std::endl;
// }

void WlanCalc::DemodEnableMeasuredTimeDomainResult(const BoolS enable)
{
    calc()->setup()->DemodEnableMeasuredTimeDomainResult(enable);
}

void WlanCalc::SpectrumEnableMask(const BoolS enable)
{
    calc()->setup()->SpectrumEnableMask(enable);
    calc()->setup()->SpectrumEnableMaskInternal(enable);
}

void WlanCalc::SpectrumSetMaskBandwidth(const FloatS value)
{
    calc()->setup()->SpectrumSetMaskBandwidth(value);
}


////////////////////////////////////////////
///////////// --- GET API's --- ////////////
////////////////////////////////////////////

//**********************************************************
// -- GET -- Demodulation Specific Configuration
//**********************************************************
DOT11AX_CYCLIC_PREFIX_INTERVAL WlanCalc::SignalGetDataCyclicPrefix() const
{ 
    return(calc()->setup()->SignalGetDataCyclicPrefix());
}

DOT11AX_PPDU_FORMAT WlanCalc::SignalGetPpduFormat() const
{ 
    return(calc()->setup()->SignalGetPpduFormat());
}

DOT11AX_HE_LTF_LENGTH WlanCalc::SignalGetLtfLegnth() const
{ 
    return(calc()->setup()->SignalGetLtfLegnth());
}

DOT11AX_SIGNAL_BANDWIDTH WlanCalc::SignalGetBandwidth() const
{ 
    return(calc()->setup()->SignalGetBandwidth());
}

FloatS WlanCalc::SignalGetSampleRate() const
{ 
    return(calc()->setup()->SignalGetSampleRate());
}

FloatS WlanCalc::SignalGetRefSampleRate() const
{ 
    return(calc()->setup()->SignalGetRefSampleRate());
}

FloatS WlanCalc::SignalGetRefLength() const
{ 
    return(calc()->setup()->SignalGetRefLength());
}


//**********************************************************
// -- GET -- Demodulation Specific Configuration
//**********************************************************
 
DOT11_EQUALIZER_TRAINING WlanCalc::DemodGetEqualizerTraining() const
{
    return(calc()->setup()->DemodGetEqualizerTraining());
}

DOT11_TRIGGER WlanCalc::DemodGetSynchronizationMode() const
{
    return(calc()->setup()->DemodGetSynchronizationMode());
}

BoolS WlanCalc::DemodGetPhaseTracking() const
{
    return(calc()->setup()->DemodGetPhaseTracking());
}

BoolS WlanCalc::DemodGetMagTracking() const
{
    return(calc()->setup()->DemodGetMagTracking());
}

BoolS WlanCalc::DemodGetTimingTracking() const
{
    return(calc()->setup()->DemodGetTimingTracking());
}

int WlanCalc::DemodGetDebug() const
{
    return(calc()->setup()->DemodGetDebug());
}

BoolS WlanCalc::DemodIsEnabledDemodulation() const
{
    return(calc()->setup()->IsCalcEnabled());
}

BoolS WlanCalc::DemodIsEnabledEqualizerSmoothing() const
{
    return(calc()->setup()->DemodIsEnabledEqualizerSmoothing());
}

IntS WlanCalc::DemodGetEqualizerSmoothingWindowSize() const
{
    return(calc()->setup()->DemodGetEqualizerSmoothingWindowSize());
}

//**********************************************************
// -- GET -- Demodulation Results Settings
//**********************************************************
BoolS WlanCalc::DemodIsEnabledConstellationResult() const
{
    return(calc()->setup()->DemodIsEnabledConstellationResult());
}

BoolS WlanCalc::DemodIsEnabledEvmVsSymbolResult() const
{
    return(calc()->setup()->DemodIsEnabledEvmVsSymbolResult());
}

BoolS WlanCalc::DemodIsEnabledPilotMagVsSymbolResult() const
{
    return(calc()->setup()->DemodIsEnabledPilotMagVsSymbolResult());
}

BoolS WlanCalc::DemodIsEnabledPilotPhaseVsSymbolResult() const
{
    return(calc()->setup()->DemodIsEnabledPilotPhaseVsSymbolResult());
}

BoolS WlanCalc::DemodIsEnabledChannelMagResponseResult() const
{
    return(calc()->setup()->DemodIsEnabledChannelMagResponseResult());
}

// void WlanCalc::DemodIsEnabledResultsPowerVsSymbol() const                                                       // PENDING IMPLEMENTATION
// {
//     std::cout<<"WlanCalc::EnableDemoGPowerVsSymbolResult ERROR -- This API has not been implemented!"<<std::endl;
// }

BoolS WlanCalc::DemodIsEnabledMeasuredTimeDomainResult() const
{
    return(calc()->setup()->DemodIsEnabledMeasuredTimeDomainResult());
}

BoolS WlanCalc::SpectrumIsEnabledMask() const
{
    return(calc()->setup()->SpectrumIsEnabledMask());
}

FloatS WlanCalc::SpectrumGetMaskBandwidth() const
{
    return(calc()->setup()->SpectrumGetMaskBandwidth());
}

FloatS WlanCalc::SpectrumStandardMaskBandwidth()
{
    return(calc()->setup()->SpectrumStandardMaskBandwidth());
}

//Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
void WlanCalc::SpectrumMaskSetOffsetSamples(const UnsignedM &OffsetSamples)
{
    calc()->m_specCalc.SetOffsetSamples(OffsetSamples);
}

//Returns the number of offset samples from the beginning of the capture to the start of the calc
UnsignedM WlanCalc::SpectrumMaskGetOffsetSamples() const
{
    return calc()->m_specCalc.GetOffsetSamples();
}

//Sets the number of measure samples used for calculation
void WlanCalc::SpectrumMaskSetCalcSamples(const UnsignedS &CalcSamples)
{
    calc()->setup()->SpectrumSetMaskNumberOfSamples(CalcSamples);
}

//Returns the number of measure samples used for calculation
UnsignedS WlanCalc::SpectrumMaskGetCalcSamples() const
{
    return calc()->setup()->SpectrumGetMaskNumberOfSamples();
}


void WlanCalc::Print()
{
     std::cout << *this;
}

std::ostream& operator<<(std::ostream& os, const WlanCalc& wlanc)
{
    os<<" ##############  WLAN CALC DEBUG  ############## "                 <<std::endl; 
    os << " Calc name:: "            << wlanc.calc()->setup()->CalcName()   <<std::endl;
    os << "Analysis Samples   :  "<< wlanc.calc()->setup()->CalcSamples()<< std::endl;
    os << "Analysis Offset    :  "<< wlanc.calc()->setup()->CalcOffsetSamples()<<std::endl; 
    os<<" -- Signal Description -- "                                        <<std::endl; 
    switch(wlanc.SignalGetDataCyclicPrefix()) //DOT11AX_CYCLIC_PREFIX_INTERVAL{CP_1_16TH, CP_1_8TH, CP_1_4TH};
    {
        case CP_1_16TH:
            os<<"Signal data cyclic prefix length = 1/16th"      <<std::endl; break;
        case CP_1_8TH:
            os<<"Signal data cyclic prefix length = 1/8th"       <<std::endl; break;
        case CP_1_4TH:
            os<<"Signal data cyclic prefix length = 1/4th"       <<std::endl; break;
        default:
            os<<"Signal data cyclic prefix length -- Unknown "   <<std::endl; break;
    }

    switch(wlanc.SignalGetPpduFormat()) //DOT11AX_PPDU_FORMAT{NON_HT, HT_MM, HT_GF, VHT, HE_SU, HE_MU, HE_EXT_SU, HE_TRIG, EHT_BETA, EHT_BETA2};
    {
        case NON_HT:
            os<<"Signal PPDU format = Legacy"           <<std::endl; break;
        case HT_MM:
            os<<"Signal PPDU format = HT Mixed Mode"    <<std::endl; break;
        case HT_GF:
            os<<"Signal PPDU format = HT Greefield"     <<std::endl; break;
        case VHT:
            os<<"Signal PPDU format = VHT"              <<std::endl; break;
        case HE_SU:
            os<<"Signal PPDU format = HE-SU"            <<std::endl; break;
        case HE_MU:
            os<<"Signal PPDU format = HE-MU"            <<std::endl; break;
        case HE_EXT_SU:
            os<<"Signal PPDU format = HE-EXT-SU"        <<std::endl; break;
        case HE_TRIG:
            os<<"Signal PPDU format = HE Triggered"     <<std::endl; break;
        case EHT_BETA:
            os<<"Signal PPDU format = EHT-BETA"         <<std::endl; break;
        case EHT_BETA2:
            os<<"Signal PPDU format = EHT-BETA2"        <<std::endl; break;
        case EHT_BETA3:
            os<<"Signal PPDU format = EHT-BETA3"        <<std::endl; break;
        default:
            os<<"Signal PPDU format -- Unknown "        <<std::endl; break;
    }

    switch(wlanc.SignalGetLtfLegnth()) //DOT11AX_HE_LTF_LENGTH{HE_LTF_1X, HE_LTF_2X, HE_LTF_4X};
    {
        case HE_LTF_1X:
            os<<"Signal LTF length = 1x"        <<std::endl; break;
        case HE_LTF_2X:
            os<<"Signal LTF length = 2x"        <<std::endl; break;
        case HE_LTF_4X:
            os<<"Signal LTF length = 4x"        <<std::endl; break;
        default:
            os<<"Signal LTF length -- Unknown " <<std::endl; break;
    }

    switch(wlanc.SignalGetBandwidth()) //DOT11AX_SIGNAL_BANDWIDTH{BW_20, BW_40, BW_80, BW_160, BW_320};
    {
        case BW_20:
            os<<"Signal bandwidth = 20 MHz"       <<std::endl; break;
        case BW_40:
            os<<"Signal bandwidth = 40 MHz"       <<std::endl; break;
        case BW_80:
            os<<"Signal bandwidth = 80 MHz"       <<std::endl; break;
        case BW_160:
            os<<"Signal bandwidth = 160 MHz"      <<std::endl; break;
        case BW_320:
            os<<"Signal bandwidth = 320 MHz"      <<std::endl; break;
        default:
            os<<"Signal bandwidth -- Unknown "    <<std::endl; break;
    }
    os<<"Signal sample rate = "                        <<wlanc.SignalGetSampleRate()     <<std::endl; 
    os<<"Reference signal sample rate = "              <<wlanc.SignalGetRefSampleRate()  <<std::endl;
    if(wlanc.SignalGetRefSampleRate() == 0)
        os<<"     *****WARNING, reference data is not set!****"                          <<std::endl;
    os <<"Reference signal length (samples) = "        <<wlanc.SignalGetRefLength()      <<std::endl;
    if(wlanc.SignalGetRefLength() == 0)
        os<<"     *****WARNING, reference data length is not set!****"                   <<std::endl;


    os<<" -- Demodulation Specific Configuration -- "  <<std::endl; ; 
    switch(wlanc.DemodGetEqualizerTraining()) //DOT11_EQUALIZER_TRAINING {LONG_TRAINING_ONLY, LONG_TRAINING_AND_DATA};
    {
        case LONG_TRAINING_ONLY:
            os<<"Demod equalizer training mode = LONG TRAINING ONLY"        <<std::endl; break;
        case LONG_TRAINING_AND_DATA:
            os<<"Demod equalizer training mode = LONG TRAINING AND DATA"    <<std::endl; break;
        case LONG_TRAINING_PPDU:
            os<<"Demod equalizer training mode = LONG TRAINING PPDU"        <<std::endl; break;
        default:
            os<<"Demod equalizer training mode -- Unknown "                 <<std::endl; break;
    }

    switch(wlanc.DemodGetSynchronizationMode()) //DOT11_TRIGGER {DOT11_FREE_RUN, DOT11_TRIGGERED, DOT11_TRIGGERED_BURST};
    {
        case DOT11_FREE_RUN:
            os<<"Demod synchronization mode = FREE RUN"         <<std::endl; break;
        case DOT11_TRIGGERED:
            os<<"Demod synchronization mode = TRIGGERED"        <<std::endl; break;
        case DOT11_TRIGGERED_BURST:
            os<<"Demod synchronization mode = TRIGGERED BURST"  <<std::endl; break;
        default:
            os<<"Demod synchronization mode -- Unknown "        <<std::endl; break;
    }
    os<<"Demod phase tracking = ";        wlanc.DemodGetPhaseTracking()                 ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"Demod magnitude tracking = ";    wlanc.DemodGetMagTracking()                   ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl; 
    os<<"Demod timing tracking = ";       wlanc.DemodGetTimingTracking()                ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"Demod equalizer smoother = ";    wlanc.DemodIsEnabledEqualizerSmoothing()      ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    if(wlanc.DemodIsEnabledEqualizerSmoothing())
    {
        os<<"Demod equalizer smoother window size requested = "<<wlanc.DemodGetEqualizerSmoothingWindowSize() <<std::endl;
    }
    os<<"Demod status: ";                 wlanc.DemodIsEnabledDemodulation()            ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;

    os<<" -- Demodulation Results Settings -- " <<std::endl;  
    os<<"Demod constellation = ";            wlanc.DemodIsEnabledConstellationResult()        ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl; 
    os<<"Demod EVM Vs Symbol = ";            wlanc.DemodIsEnabledEvmVsSymbolResult()          ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;  
    os<<"Demod pilot mag Vs symbol = ";      wlanc.DemodIsEnabledPilotMagVsSymbolResult()     ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"Demod pilot phase Vs symbol = ";    wlanc.DemodIsEnabledPilotPhaseVsSymbolResult()   ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"Demod channel mag response = ";     wlanc.DemodIsEnabledChannelMagResponseResult()   ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    os<<"Demod time domain = ";              wlanc.DemodIsEnabledMeasuredTimeDomainResult()   ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    
    os<<" -- Spectrum Mask Settings -- " <<std::endl;
    os<<"Spectrum Mask status: ";  wlanc.SpectrumIsEnabledMask()  ? os << " Enabled" << std::endl : os << " Disabled"<< std::endl;
    if(wlanc.SpectrumIsEnabledMask())
    {
        os<<"Spectrum mask bandwidth requested = " <<wlanc.SpectrumGetMaskBandwidth();
        
        if(wlanc.calc()->setup()->SpectrumGetUserRequestedMaskBandwidth() == 0)
        {
            os<<" Warning! Not set by user. Please check the mask results for the effective mask bandwidth value used."  <<std::endl;   
        }
        else
        {
            os<<std::endl;
        }
        
        os<<"Spectrum mask samples        = "       <<wlanc.SpectrumMaskGetCalcSamples()   <<std::endl;
        os<<"Spectrum mask offset samples = "       <<wlanc.SpectrumMaskGetOffsetSamples() <<std::endl;
        os<<"Spectrum mask used rbw       = "       <<wlanc.calc()->setup()->SpectrumGetMaskUsedRbw() <<std::endl;
    }

    os<<" ############  END WLAN CALC DEBUG  ############ " <<std::endl;
    return os;
} // operator<<


    } // APPS
} // UTL