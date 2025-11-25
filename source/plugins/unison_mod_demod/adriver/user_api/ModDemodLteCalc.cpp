#include "UTL_ModDemodLteCalc.h"
#include "ModDemodBaseCalcImpl.h"
#include "ModDemodLteCalcImpl.h"
#include "BufferedData.h"

#include <boost/functional/hash.hpp>

namespace UTL {
    namespace APPS {

// constructor    
LteCalc::LteCalc(const StringS &CalcName, const  PinM &MeasurePin)
: BaseCalc(std::move(std::unique_ptr<LteCalcImpl>(new LteCalcImpl(CalcName, MeasurePin))))
{}

// destructor
LteCalc::~LteCalc()
{}



void LteCalc::Initialize()
{ // setting defaults, similar to the constructor of the NR5GExec

//      Signal Description 
//***********************************
SignalSetChannelBandwidth(LTE_BW_20MHZ);
SignalSetCyclicPrefixType(LTE_NCP);
SignalSetLinkDirection(LTE_UPLINK);
SignalSetUdConfiguration(LTE_TDD_UD_CONFIG_1);
SignalSetFrameStructure(LTE_FRAME_FDD);
SignalSetSubcarrierSpacing(LTE_SUBCARRIER_SPACING_15kHz);

//        Demodulation Specific Configuration
//****************************************************
DemodEnableDcOffsetCorrection(false);
DemodEnableDataEqualizer(true);
DemodEnableIqImbalanceCalc(false);
DemodEnableCfoCorrection(false);
DemodEnableEvmWindow(false);
DemodSetDebugFlag(false);
DemodSetSyncMode(LTE_FREE_RUN);
calc()->setup()->EnableCalc(true);
DemodEnableConstellationResult(false);
DemodEnableTimeDomainResult(false);
DemodEnableEvmResult(true); 

DemodSetOffsetSamples(0);           //Initialize num samples and offset back to zero (initial state)
DemodSetCalcSamples(0); 

//        ACLR Specific Configuration
//****************************************************
AclrEnable(false);
AclrSetOffsetSamples(calc()->setup()->CalcOffsetSamples());
AclrSetCalcSamples(calc()->setup()->CalcSamples());

   
}

//***********************************
//      Signal Description 
//***********************************

void LteCalc::SignalSetChannelBandwidth(const LtemBandwidth  &value)
{    calc()->setup()->SetChannelBandwidth(value);   }

void LteCalc::SignalSetCyclicPrefixType(const LtemCpType &value)
{    calc()->setup()->SetCyclicPrefixType(value);  }

void LteCalc::SignalSetLinkDirection(const LtemLinkDirection &value)
{    calc()->setup()->SetLinkDirection(value);   }

void LteCalc::SignalSetUdConfiguration(const LtemUdConfig &value)
{    calc()->setup()->SetUdConfiguration(value);    }

void LteCalc::SignalSetFrameStructure(const LtemFrameStructure &value)
{    calc()->setup()->SetFrameStructure(value);    }

void LteCalc::SignalSetSubcarrierSpacing(const LteSubcarrierSpacing value)
{    calc()->setup()->SetSubcarrierSpacing(value);    }

//***************************************************************


//****************************************************
//        Demodulation Specific Configuration
//****************************************************
//void SetDemodResamplingMode(const DEMOD_RESAMPLING_MODE resampleMode); //!RESAMPLE_REFERENCE, RESAMPLE_CAPTURE_IDEAL, RESAMPLE_CAPTURE_DOWNSAMPLE_ONLY


void LteCalc::DemodLoadReferenceData(const FloatM1D &refArray, const FloatS &refSampleRate, const BoolS &forceReload)
{
    if ( forceReload)
    {
        calc()->setup()->ClearCalcReferenceBuffers();
        // set the refference sample rate
        calc()->setup()->SetRefSampleRate(refSampleRate);
        calc()->setup()->SetRefLength(refArray.GetSize());
        
        // save the refference array to a buffer
        //StringS refBuffer   = StringS(calc()->setup()->GetReferenceBuffName().c_str());
        StringS refBuffer   = StringS(calc()->setup()->GetOriginalReferenceBuffName().c_str());
    
    //    std::cout<< "DemodLoadReferenceData :: refBufferSize: " << refArray.GetSize() <<std::endl;
    //    std::cout<< "DemodLoadReferenceData :: ref buffer name:" << refBuffer <<std::endl;
    
       if (!DATABUFF.IsInContext(refBuffer))
       {
            DATABUFF.Create(refBuffer, DATABUFF_DOUBLE_DATA);
       }
       else
       {
            DATABUFF.ReleaseStorage(refBuffer);
       }
        //if ( forceReload)
        //{
        SitesContext cxt(LOADED_SITES_TYPE); //if the user loads the reference with some sites disabled. Next run around the data wont be there. 
        //DATABUFF.Create(refBuffer, DATABUFF_DOUBLE_DATA);
        DATABUFF.Write(refBuffer, calc()->setup()->CapturePin() , refArray);     // We need to have a pin associated. It won't work if we try to write it as a S1D with no PIN 
    //        std::cout << "Pin used for reference " << GetPin() << std::endl; 
           
    }
    
}

void LteCalc::DemodLoadReferenceData(const LteWaveformData &waveform, const BoolS &forceReload)
{    
    DemodLoadReferenceData(waveform.refArray, waveform.refSampleRate, forceReload); 
}

void LteCalc::DemodLoadReferenceData(const LtemWaveformData &waveform, const BoolS &forceReload)
{    
    DemodLoadReferenceData(waveform.refArray, waveform.refSampleRate, forceReload); 
}
 
void LteCalc::DemodLoadReferenceData(const RfModulation::RfWaveformInfo &rfWaveInfo)
{
    TimeStamper::Stamp(calc()->setup()->CalcName()+"_DemodLoadReferenceData_LteWaveformInfoInit_Begin_");
    RfModulation::LteWaveformInfo lteWfmInfo(rfWaveInfo);
    TimeStamper::Stamp(calc()->setup()->CalcName()+"_DemodLoadReferenceData_LteWaveformInfoInit_End_DATABUFF_Begin_");
    
    if ( calc()->setup()->GetRefArrayHash().AnyLess(lteWfmInfo.GetRefArrayHash()) ||
         calc()->setup()->GetRefArrayHash().AnyGreater(lteWfmInfo.GetRefArrayHash()) ) // If no hash match is found in any of the sites
    {   
        //std::cout << "HASH NO MATCH!!! ; stored hash = "<< calc()->setup()->GetRefArrayHash() << ", new hash = " << lteWfmInfo.GetRefArrayHash()<< std::endl;
        calc()->setup()->SetRefArrayHash(lteWfmInfo.GetRefArrayHash());
        
        calc()->setup()->ClearCalcReferenceBuffers();
    
        // set the reference sample rate      
        calc()->setup()->SetRefSampleRate(lteWfmInfo.GetRefSampleRate());
        calc()->setup()->SetRefLength(lteWfmInfo.GetRefArray().GetSize());
        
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
        
        DATABUFF.Write(refBuffer, calc()->setup()->CapturePin() , lteWfmInfo.GetRefArray());   
    }
    //else {std::cout << "HASH MATCH! ; stored hash = "<< calc()->setup()->GetRefArrayHash() << ", new hash = " << lteWfmInfo.GetRefArrayHash() << std::endl;}
    
    TimeStamper::Stamp(calc()->setup()->CalcName()+"_DemodLoadReferenceData_DATABUFF_END_");
} 
 

void LteCalc::DemodEnableDcOffsetCorrection(const BoolS &value)
{   calc()->setup()->SetEnableDcOffsetCorrection(value);     }

void LteCalc::DemodEnableDataEqualizer(const BoolS &value)
{   calc()->setup()->SetEnableDataEqualizer(value);     }

void LteCalc::DemodEnableIqImbalanceCalc(const BoolS &value)
{   calc()->setup()->SetEnableIqImbalanceCalc(value);     }

void LteCalc::DemodEnableCfoCorrection(const BoolS &value)
{   calc()->setup()->SetEnableCfoCorrection(value);     }

void LteCalc::DemodEnableEvmWindow(const BoolS &value)
{   calc()->setup()->SetEnableEvmWindow(value);     }

void LteCalc::DemodSetDebugFlag(const BoolS &debugLevel)
{   calc()->setup()->SetDebug(debugLevel);   }

void LteCalc::DemodSetSyncMode(const LtemTrigger &value)
{   calc()->setup()->SetDemodSyncMode(value);    }

void LteCalc::DemodSetResamplingMode(const LteResampleMode &mode)
{   calc()->setup()->SetResampleMode(mode);     }
	
LteResampleMode LteCalc::DemodGetResamplingMode() const
{   return calc()->setup()->GetResampleMode(); }


void LteCalc::SignalDescribeFromWaveform(const LteWaveformData &waveformData)
{   SignalSetChannelBandwidth(waveformData.channelBandwidth);
    SignalSetCyclicPrefixType(waveformData.cyclicPrefixType);
    SignalSetLinkDirection(waveformData.linkDirection);
    SignalSetUdConfiguration(waveformData.udConfig);
    SignalSetFrameStructure(waveformData.frameStructure);
}

void LteCalc::SignalDescribeFromWaveform(const LtemWaveformData &waveformData)
{   SignalSetChannelBandwidth(waveformData.channelBandwidth);
    SignalSetCyclicPrefixType(waveformData.cyclicPrefixType);
    SignalSetLinkDirection(waveformData.linkDirection);
    SignalSetUdConfiguration(waveformData.udConfig);
    SignalSetFrameStructure(waveformData.frameStructure);
}

void LteCalc::SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &rfWaveInfo)
{
    RfModulation::LteWaveformInfo lteWfmInfo(rfWaveInfo); 
    SignalSetChannelBandwidth(lteWfmInfo.GetChannelBandwidth());
    SignalSetCyclicPrefixType(lteWfmInfo.GetCpType());
    SignalSetLinkDirection(lteWfmInfo.GetLinkDirection());
    SignalSetUdConfiguration(lteWfmInfo.GetUdConfig());
    SignalSetFrameStructure(lteWfmInfo.GetFrameStructure());
    SignalSetSubcarrierSpacing(lteWfmInfo.GetSubcarrierSpacing());
}

void LteCalc::SignalSetSampleRate(const FloatS &captureSampleRate)
{   calc()->setup()->SetCalcSampleRate(captureSampleRate);
    calc()->setup()->SetAclrSampleRate(captureSampleRate);    
}

//Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
void LteCalc::DemodSetOffsetSamples(const UnsignedM &OffsetSamples)
{
    calc()->setup()->SetOffsetSamples(OffsetSamples);
}
//Returns the number of offset samples from the beginning of the capture to the start of the calc
UnsignedM LteCalc::DemodGetOffsetSamples()
{
    return calc()->setup()->CalcOffsetSamples();
}

//Sets the number of measure samples used for calculation
void LteCalc::DemodSetCalcSamples(const UnsignedS &CalcSamples)
{
    calc()->setup()->SetCalcSamples(CalcSamples);
}
//Returns the number of measure samples used for calculation
UnsignedS LteCalc::DemodGetCalcSamples()
{
    //*this.calc()->setup()->CalcSamples();
    return calc()->setup()->CalcSamples();
}

void LteCalc::DemodEnableSpectrumOptimization(const BoolS enableSpectrumOptimized)
{   calc()->setup()->SetSpectrumOptimizedEnable(enableSpectrumOptimized);    }

BoolS LteCalc::DemodIsSpectrumOptimizationEnabled() const
{   return calc()->setup()->GetSpectrumOptimizedEnable();    }

//*****************************************
// Aclr Specific settings
//******************************************
//! Enable/Disable the ACLR calculation for the LTE Demodulator
void LteCalc::AclrEnable(const BoolS &value)
{
    calc()->setup()->SetEnableAclrEutra(value);
    calc()->setup()->SetEnableAclrUtra1(value);
    calc()->setup()->SetEnableAclrUtra2(value);
}

void LteCalc::AclrEnableEUTRA(const BoolS &value)
{
    calc()->setup()->SetEnableAclrEutra(value);
}

void LteCalc::AclrEnableUTRA1(const BoolS &value)
{
    calc()->setup()->SetEnableAclrUtra1(value);
}

void LteCalc::AclrEnableUTRA2(const BoolS &value)
{
    calc()->setup()->SetEnableAclrUtra2(value);
}

BoolS LteCalc::AclrIsEUTRAEnabled() const
{
    return calc()->setup()->GetEnableAclrEutra();
}

BoolS LteCalc::AclrIsUTRA1Enabled() const
{
    return calc()->setup()->GetEnableAclrUtra1();
}

BoolS LteCalc::AclrIsUTRA2Enabled() const
{
    return calc()->setup()->GetEnableAclrUtra2();
}

//Sets the number of measure samples used for calculation
void LteCalc::AclrSetCalcSamples(const UnsignedS &CalcSamples)
{
    calc()->setup()->SetAclrNumberOfSamples(CalcSamples);
      
}     
//Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
void LteCalc::AclrSetOffsetSamples(const UnsignedM &aclrOffsetSamples)
{   
     calc()->m_specCalc.SetOffsetSamples(aclrOffsetSamples);   
}

// ACLR Getters
BoolS LteCalc::AclrIsEnabled() const
{
    return calc()->setup()->GetEnableAnyAclr();
}
//Returns the number of measure samples used for calculation
UnsignedS LteCalc::AclrGetCalcSamples() const
{
    //return calc()->m_specCalc.GetSamples();
    return calc()->setup()->GetAclrNumberOfSamples();
}
//Returns the number of offset samples from the beginning of the capture to the start of the calc
UnsignedM LteCalc::AclrGetOffsetSamples() const
{
    return calc()->m_specCalc.GetOffsetSamples();
}


//*************************************GET FUNCTIONS***********************************************
LtemBandwidth      LteCalc::SignalGetChannelBandwidth() const
{   return calc()->setup()->GetChannelBandwidth();   }

LtemCpType         LteCalc::SignalGetCyclicPrefixType() const
{   return calc()->setup()->GetCyclicPrefixType();     }

LtemLinkDirection  LteCalc::SignalGetLinkDirection() const
{   return calc()->setup()->GetLinkDirection();  }

LtemUdConfig       LteCalc::SignalGetUdConfiguration() const
{   return calc()->setup()->GetUdConfiguration();   }

LtemFrameStructure LteCalc::SignalGetFrameStructure() const
{   return calc()->setup()->GetFrameStructure();   }

LtemTrigger LteCalc::DemodGetSyncMode() const 
{   return calc()->setup()->GetDemodSyncMode();   }

bool LteCalc::DemodIsEnabledDcOffsetCorrection() const 
{   return calc()->setup()->GetEnableDcOffsetCorrection();  }

bool LteCalc::DemodIsEnabledDataEqualizer() const 
{   return calc()->setup()->GetEnableDataEqualizer();   }

bool LteCalc::DemodIsEnabledIqImbalanceCalc() const 
{   return calc()->setup()->GetEnableIqImbalanceCalc();     }

bool LteCalc::DemodIsEnabledCfoCorrection() const 
{   return calc()->setup()->GetEnableCfoCorrection();   }

bool LteCalc::DemodIsEnabledEvmWindow() const 
{   return calc()->setup()->GetEnableEvmWindow();   }


FloatS  LteCalc::SignalGetSampleRate() const
{   return calc()->setup()->SampleRate();   }

LteSubcarrierSpacing  LteCalc::SignalGetSubcarrierSpacing() const
{   return calc()->setup()->GetSubcarrierSpacing();   }
    
auto LteCalc::calc() -> LteCalcImpl*
{  return static_cast<LteCalcImpl*>(BaseCalc::calc()); }

auto LteCalc::calc() const -> LteCalcImpl const*
{  return static_cast<LteCalcImpl const*>(BaseCalc::calc()); }




//**********************************************************
// Demodulation Results Settings
//**********************************************************
// The following methods are used to specify which results the demod should calculate
void LteCalc::DemodEnableConstellationResult(BoolS value)
{   calc()->setup()->SetEnableConstellation(value);  }

void LteCalc::DemodEnable(const BoolS value)
{   calc()->setup()->EnableCalc(value); }

void LteCalc::DemodEnableTimeDomainResult(BoolS value)
{   calc()->setup()->SetSaveAnalyzedTimeDomain(value);  }

void LteCalc::DemodEnableEvmResult(BoolS value)
{   calc()->setup()->SetEnableEvmResults(value);  }

BoolS LteCalc::DemodIsConstellationResultEnabled()
{   return calc()->setup()->GetEnableConstellation();}
BoolS LteCalc::DemodIsEnabled()
{   return calc()->setup()->IsCalcEnabled();   }
BoolS LteCalc::DemodIsTimeDomainResultEnabled()
{   return calc()->setup()->GetSaveAnalyzedTimeDomain();}
BoolS LteCalc::DemodIsEvmResultEnabled()
{   return calc()->setup()->GetEnableEvmResults();}
// other methods: 
void LteCalc::Print()
{
    std::cout<< *this;
}

std::ostream& operator<<(std::ostream& os, const LteCalc& lteCalc)
{
    os << "======== BEGIN: Signal and Demodulator settings: =============="<<std::endl;
    os << "*********    Signal Settings: ********* " <<std::endl;

    os << "LTE calc name                   :  "<< lteCalc.calc()->setup()->CalcName()  << std::endl;
    os << "Pin                             :  "<< lteCalc.calc()->setup()->CapturePin()<< std::endl;
    os << "Channel Bandwidth               :  "; 
    switch (lteCalc.SignalGetChannelBandwidth())
    {
        /*
        case (LTE_BW_UNDEFINED):
            os << "Undefined" << std::endl;
            break;
        */
        case (LTE_BW_1p4MHZ):
            os << "1.4 MHz " << std::endl;
            break;
        case (LTE_BW_1p6MHZ):
            os << "1.6 MHz " << std::endl;
            break;
        case (LTE_BW_3MHZ):
            os << "3 MHz " << std::endl;
            break;
        case (LTE_BW_3p2MHZ):
            os << "3.2 MHz " << std::endl;
            break;
        case (LTE_BW_5MHZ):
            os << "5 MHz " << std::endl;
            break;
        case (LTE_BW_10MHZ):
            os << "10 MHz " << std::endl;
            break;
        case (LTE_BW_15MHZ):
            os << "15 MHz " << std::endl;
            break;
        case (LTE_BW_20MHZ):
            os << "20 MHz " << std::endl;
            break;
        default:
            os << " NOT SET " <<std::endl;
            break;
    }
    os << "Cyclic Prefix                   :  "; 
    switch(lteCalc.SignalGetCyclicPrefixType())
    {   case (LTE_NCP):
            os << "Normal Cyclic Prefix" <<std::endl;
            break;
        case (LTE_ECP):
            os << "Extended Cyclic Prefix" <<std::endl;
            break;
        default:
            os << " NOT SET " << std::endl;
            break;
    }
    os << "Link direction                  :  ";
    switch (lteCalc.SignalGetLinkDirection())
    {
        case (LTE_UPLINK):
            os << "Uplink" <<std::endl;
            break;
        case (LTE_DOWNLINK):
            os << "Downlink" <<std::endl;
            break;
        default: 
            std::cout<< "  NOT SET  " <<std::endl;
            break;
    }
    os << "Uplink/Downlink configuration   :  ";
    switch (lteCalc.SignalGetUdConfiguration())
    {
        case (LTE_TDD_UD_CONFIG_0):
            os << "TDD UD Config 0" <<std::endl;
            break;
        case (LTE_TDD_UD_CONFIG_1):
            os << "TDD UD Config 1" <<std::endl;
            break;
        case (LTE_TDD_UD_CONFIG_2):
            os << "TDD UD Config 2" <<std::endl;
            break;
        case (LTE_TDD_UD_CONFIG_3):
            os << "TDD UD Config 3" <<std::endl;
            break;
        case (LTE_TDD_UD_CONFIG_4):
            os << "TDD UD Config 4" <<std::endl;
            break;
        case (LTE_TDD_UD_CONFIG_5):
            os << "TDD UD Config 5" <<std::endl;
            break;
        case (LTE_TDD_UD_CONFIG_6):
            os << "TDD UD Config 6" <<std::endl;
            break;
        case (LTE_TDD_UD_CONFIG_NONE):
            os << "FDD mode" <<std::endl;
            break;
        default: 
            std::cout<< "  NOT SET / FDD mode " <<std::endl;
            break;
    }
    os << "Frame Structure                 :  ";
    switch (lteCalc.SignalGetFrameStructure())
    {
        case (LTE_FRAME_FDD):
            os << "FDD frame structure" <<std::endl;
            break;
        case (LTE_FRAME_TDD):
            os << "TDD frame structure" <<std::endl;
            break;
        default: 
            std::cout<< "  NOT SET / Undefined " <<std::endl;
            break;        
    }
    
    os << "*********    Demodulator Settings: ********* " <<std::endl;
    os << "Demodulator is        :  ";
    if (lteCalc.calc()->setup()->IsCalcEnabled())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "Analysis Samples      :  "<< lteCalc.calc()->setup()->CalcSamples() << std::endl; 
    os << "Analysis Offset       :  "<< lteCalc.calc()->setup()->CalcOffsetSamples()<<std::endl;
    os << "Sample rate           :  ";
    if (lteCalc.SignalGetSampleRate()>0)
    {   os << lteCalc.SignalGetSampleRate() <<std::endl;
    }
    else
    {   os << "Warning !!! NOT SET. Use SignalSetSampleRate() to set it!" << std::endl;
    }
    os << "Reference sample rate :  ";
    if (lteCalc.calc()->setup()->GetRefSampleRate() >0)
    {   os << lteCalc.calc()->setup()->GetRefSampleRate() << std::endl;
    }
    else
    {   std::cout<< "Warning !!! NOT SET. Use DemodLoadReferenceData() to set it!" << std::endl;
    }
    os << "Dc Offset Correction  :  ";
    if (lteCalc.DemodIsEnabledDcOffsetCorrection())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "Data Equalizer        :  ";
    if (lteCalc.DemodIsEnabledDataEqualizer())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "IQ Imbalance Calc     :  ";
    if (lteCalc.DemodIsEnabledIqImbalanceCalc())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "Center Frequency Offset Correction :  ";
    if (lteCalc.DemodIsEnabledCfoCorrection())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "EVM Window            :  ";
    if (lteCalc.DemodIsEnabledEvmWindow())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "Spectrum Optimization :  ";
    if (lteCalc.DemodIsSpectrumOptimizationEnabled())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "Synchronization Mode  :  ";
    switch (lteCalc.DemodGetSyncMode())
    {   case (LTE_FREE_RUN):
            {   os << "LTE_FREE_RUN" <<std::endl;
                break;
            }
        case (LTE_TRIGGERED):
            {   os << "LTE_TRIGGERED" <<std::endl;
                break;
            }
        default:
            {   os << "NOT SET ! ! !" <<std::endl;
                break;
            }
    }
    os << "Subcarrier spacing    :  ";
    if(lteCalc.calc()->setup()->GetSubcarrierSpacing() == LTE_SUBCARRIER_SPACING_15kHz)
        os<< "15 kHz" << std::endl;
    else if(lteCalc.calc()->setup()->GetSubcarrierSpacing() == LTE_SUBCARRIER_SPACING_3p75kHz)
        os<< "3.75 kHz" << std::endl;

    os << "Debug flag is         :  "<< lteCalc.calc()->setup()->GetDebugFlag() << std::endl;;
    
    
    os << "*********    Results Settings: ********** "<< std::endl;
    os << "Constellation Result  :  "; 
    if (lteCalc.calc()->setup()->GetEnableConstellation())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "EVM Result            :  ";
    if (lteCalc.calc()->setup()->GetEnableEvmResults())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "Analyzed Time Domain  :  ";
    if (lteCalc.calc()->setup()->GetSaveAnalyzedTimeDomain())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    
    
    
    os << "*********    ACLR Settings: ********** "<< std::endl;
    os << "ACLR                  :  ";
    if (lteCalc.calc()->setup()->GetEnableAnyAclr())
    {   os<< "Enabled"<< std::endl;   }
    else
    {   os<< "Disabled" <<std::endl;    }// GetSpectrumCenterFreq
    if(lteCalc.calc()->setup()->GetEnableAnyAclr()) {
        os << "Analysis Samples      :  "<< lteCalc.AclrGetCalcSamples() << std::endl;
        os << "Analysis Offset       :  "<< lteCalc.AclrGetOffsetSamples() <<std::endl;
        LteChannelSettings setup = lteCalc.calc()->GetAclrSettings();
        os << "ACLR RBW              :  "<< lteCalc.calc()->setup()->GetAclrRBW() <<std::endl;        
        os << "ACLR Center Channel Bandwidth = " << setup.centerBandwidth << std::endl;
        if(lteCalc.calc()->setup()->GetEnableAclrEutra()) 
        { 
            os << "ACLR Eutra  : Offset =  " << setup.eutraOffset <<   " Bandwidth = " << setup.eutraBandwidth << std::endl; 
        }
        if(lteCalc.calc()->setup()->GetEnableAclrUtra1())
        {
            os << "ACLR Utra 1 : Offset =  " << setup.utra_1_offset << " Bandwidth = " << setup.utra_1_bandwidth << std::endl;
        }
        if(lteCalc.calc()->setup()->GetEnableAclrUtra2())
        {
            os << "ACLR Utra 2 : Offset =  " << setup.utra_2_offset << " Bandwidth = " << setup.utra_2_bandwidth << std::endl;        
        }
    }
    os << "======== END: Signal and Demodulator settings  ================="<<std::endl;
    
    return os;
}


    } // APPS
}   // UTL
