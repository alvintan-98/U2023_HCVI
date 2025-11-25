#include "UTL_ModDemodNr5gCalc.h"
#include "ModDemodBaseCalcImpl.h"
#include "ModDemodNr5gCalcImpl.h"
#include "BufferedData.h"

namespace UTL {
    namespace APPS {

// constructor    
Nr5gCalc::Nr5gCalc(const StringS &CalcName, const  PinM &MeasurePin)
: BaseCalc(std::move(std::unique_ptr<Nr5gCalcImpl>(new Nr5gCalcImpl(CalcName, MeasurePin))))
{}

// destructor
Nr5gCalc::~Nr5gCalc()
{}



void Nr5gCalc::Initialize()
{ // setting defaults, similar to the constructor of the NR5GExec

//      Signal Description 
//***********************************
SignalSetChannelBandwidth(NR5G_BW_100MHZ);
SignalSetDmrsAddPos(1);
SignalSetDmrsConfiguration(NR5G_DMRS_CONFIG_TYPE1);
SignalSetDmrsDuration(NR5G_DMRS_SINGLE_SYMBOL);
SignalSetDmrsPosition(NR5G_DMRS_POS2);
SignalSetFrequencyRange(NR5G_FR1);
SignalSetNumerology(NR5G_30KHZ_SCS);
SignalSetPuschMappingType(NR5G_PUSCH_TYPEA);
SignalSetTransformPrecodingEnabled(true);

//        Demodulation Specific Configuration
//****************************************************
DemodSetDcOffsetCorrection(false);
DemodSetDebugFlag(0);
DemodSetSyncMode(NR5G_FREE_RUN);
calc()->setup()->EnableCalc(true);
DemodEnableConstellationResult(false);
DemodEnableTimeDomainResult(false);
DemodEnableEvmResult(true); 
calc()->setup()->SetEnablePrecompute(false);  

DemodSetOffsetSamples(0);           //Initialize num samples and offset back to zero (initial state)
DemodSetCalcSamples(0); 


//      ACLR Configuration
//***************************************************
AclrSetCalcSamples(0);
AclrSetOffsetSamples(0);
AclrEnable(false);

}

//***********************************
//      Signal Description 
//***********************************

void Nr5gCalc::SignalSetChannelBandwidth(const NR5GBandwidth  &value)
{ calc()->setup()->SetChannelBandwidth(value);   }

void Nr5gCalc::SignalSetDmrsAddPos(const IntS value)
{    calc()->setup()->SetDmrsAddPos(value);  }

void Nr5gCalc::SignalSetDmrsConfiguration(const NR5GDmrsConfig &value)
{    calc()->setup()->SetDmrsConfiguration(value);   }

void Nr5gCalc::SignalSetDmrsDuration(const NR5GDmrsDuration &value)
{    calc()->setup()->SetDmrsDuration(value);    }

void Nr5gCalc::SignalSetDmrsPosition(const NR5GDmrsPosition &value)
{    calc()->setup()->SetDmrsPosition(value);    }

void Nr5gCalc::SignalSetFrequencyRange(const NR5GFreqRange &value)
{    calc()->setup()->SetFrequencyRange(value);  }

void Nr5gCalc::SignalSetNumerology(const NR5GNumerology &value)
{    calc()->setup()->SetNumerology(value);  }

void Nr5gCalc::SignalSetPuschMappingType(const NR5GPuschMapping &value)
{    calc()->setup()->SetPuschMappingType(value);    }

void Nr5gCalc::SignalSetTransformPrecodingEnabled(const BoolS &value)
{    calc()->setup()->SetTransformPrecodingEnabled(value);   }

//***************************************************************


//****************************************************
//        Demodulation Specific Configuration
//****************************************************
//void SetDemodResamplingMode(const DEMOD_RESAMPLING_MODE resampleMode); //!RESAMPLE_REFERENCE, RESAMPLE_CAPTURE_IDEAL, RESAMPLE_CAPTURE_DOWNSAMPLE_ONLY


void Nr5gCalc::DemodLoadReferenceData(const FloatM1D &refArray, const FloatS &refSampleRate, const BoolS &forceReload)
{   
    if(forceReload)
    {
        calc()->setup()->ClearCalcReferenceBuffers();
        calc()->setup()->SetRefSampleRate(refSampleRate);
        calc()->setup()->SetOriginalRefSampleRate(refSampleRate);
        calc()->setup()->SetEnablePrecompute(false);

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

void Nr5gCalc::DemodLoadReferenceData(const NR5GWaveformData &waveform, const BoolS &forceReload)
{    

    DemodLoadReferenceData(waveform.refArray, waveform.refSampleRate, forceReload); 
    if(forceReload)
    {
        calc()->setup()->SetEnablePrecompute(true);
        calc()->PrecomputeDemodData(waveform, forceReload);
    }

}

void Nr5gCalc::DemodLoadReferenceData(const RfModulation::RfWaveformInfo &rfWaveInfo)
{
    TimeStamper::Stamp(calc()->setup()->CalcName()+"_DemodLoadReferenceData_NR5GWaveformInfoInit_Begin_");
    RfModulation::Nr5gWaveformInfo nr5gWfmInfo(rfWaveInfo);
    TimeStamper::Stamp(calc()->setup()->CalcName()+"_DemodLoadReferenceData_NR5GWaveformInfoInit_End_DATABUFF_Begin_");
    
    if ( calc()->setup()->GetRefArrayHash().AnyLess(nr5gWfmInfo.GetRefArrayHash()) ||
         calc()->setup()->GetRefArrayHash().AnyGreater(nr5gWfmInfo.GetRefArrayHash()) ) // If no hash match is found in any of the sites
    {
        calc()->setup()->SetRefArrayHash(nr5gWfmInfo.GetRefArrayHash());
        
        calc()->setup()->ClearCalcReferenceBuffers();
    
        // set the reference sample rate      
        calc()->setup()->SetRefSampleRate(nr5gWfmInfo.GetRefSampleRate());
        calc()->setup()->SetOriginalRefSampleRate(nr5gWfmInfo.GetRefSampleRate());
        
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
               
        DATABUFF.Write(refBuffer, calc()->setup()->CapturePin() , nr5gWfmInfo.GetRefArray());   
    }
    
    TimeStamper::Stamp(calc()->setup()->CalcName()+"_DemodLoadReferenceData_DATABUFF_END_");

    
} 
 

 
 

void Nr5gCalc::DemodSetDcOffsetCorrection(const BoolS &value)
{   calc()->setup()->SetEnableDcOffsetCorrection(value);     }

void Nr5gCalc::DemodSetDebugFlag(const IntS &debugLevel)
{   calc()->setup()->SetDebug(debugLevel);   }

void Nr5gCalc::DemodSetSyncMode(const NR5GSyncMode &value)
{   calc()->setup()->SetDemodSyncMode(value);    }

void Nr5gCalc::DemodSetResamplingMode(const NR5GResampleMode &mode)
{   calc()->setup()->SetResampleMode(mode);     }

NR5GResampleMode Nr5gCalc::DemodGetResamplingMode() const
{   return calc()->setup()->GetResampleMode(); }

void Nr5gCalc::SignalDescribeFromWaveform(const NR5GWaveformData &waveformData)
{   SignalSetChannelBandwidth(waveformData.channelBandwidth);
    SignalSetDmrsAddPos(waveformData.dmrsAddPos);
    SignalSetDmrsConfiguration(waveformData.dmrsConfiguration);
    SignalSetDmrsDuration(waveformData.dmrsDuration);
    SignalSetDmrsPosition(waveformData.dmrsPosition);
    SignalSetFrequencyRange(waveformData.frequencyRange);
    SignalSetNumerology(waveformData.numerology);
    SignalSetPuschMappingType(waveformData.puschMappingType);
    SignalSetTransformPrecodingEnabled(waveformData.transformPrecodingEnabled);
}

void Nr5gCalc::SignalDescribeFromWaveform(const NR5GWaveformDataPc &waveformData)
{   SignalSetChannelBandwidth(waveformData.channelBandwidth);
    SignalSetDmrsAddPos(waveformData.dmrsAddPos);
    SignalSetDmrsConfiguration(waveformData.dmrsConfiguration);
    SignalSetDmrsDuration(waveformData.dmrsDuration);
    SignalSetDmrsPosition(waveformData.dmrsPosition);
    SignalSetFrequencyRange(waveformData.frequencyRange);
    SignalSetNumerology(waveformData.numerology);
    SignalSetPuschMappingType(waveformData.puschMappingType);
    SignalSetTransformPrecodingEnabled(waveformData.transformPrecodingEnabled);
}

void Nr5gCalc::SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &rfWaveInfo)
{   
    RfModulation::Nr5gWaveformInfo nr5gWfmInfo(rfWaveInfo);
    SignalSetChannelBandwidth(nr5gWfmInfo.GetChannelBandwidth());
    SignalSetDmrsAddPos(nr5gWfmInfo.GetDmrsAddPosition());
    SignalSetDmrsConfiguration(nr5gWfmInfo.GetDmrsConfiguration());
    SignalSetDmrsDuration(nr5gWfmInfo.GetDmrsDuration());
    SignalSetDmrsPosition(nr5gWfmInfo.GetDmrsPosition());
    SignalSetFrequencyRange(nr5gWfmInfo.GetFrequencyRange());
    SignalSetNumerology(nr5gWfmInfo.GetNumerology());
    SignalSetPuschMappingType(nr5gWfmInfo.GetPuschType());
    SignalSetTransformPrecodingEnabled(nr5gWfmInfo.GetTransformPrecoding());
}

void Nr5gCalc::SignalSetSampleRate(const FloatS &captureSampleRate)
{   calc()->setup()->SetCalcSampleRate(captureSampleRate);   
    calc()->setup()->SetAclrSampleRate(captureSampleRate); 
}

//Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
void Nr5gCalc::DemodSetOffsetSamples(const UnsignedM &OffsetSamples)
{
    calc()->setup()->SetOffsetSamples(OffsetSamples);
}
//Returns the number of offset samples from the beginning of the capture to the start of the calc
UnsignedM Nr5gCalc::DemodGetOffsetSamples()
{
    return calc()->setup()->CalcOffsetSamples();
}

//Sets the number of measure samples used for calculation
void Nr5gCalc::DemodSetCalcSamples(const UnsignedS &CalcSamples)
{
    calc()->setup()->SetCalcSamples(CalcSamples);
}
//Returns the number of measure samples used for calculation
UnsignedS Nr5gCalc::DemodGetCalcSamples()
{
    return calc()->setup()->CalcSamples();
}



//*****************************************
// Aclr Specific settings GETS and SETS
//******************************************    
//! Enable/Disable the ACLR calculation for the Nr5g Demodulator
void Nr5gCalc::AclrEnable(const BoolS &value)
{   calc()->setup()->SetEnableAclrNr(value);
    calc()->setup()->SetEnableAclrUTRA1(value);
    calc()->setup()->SetEnableAclrUTRA2(value);
}

void Nr5gCalc::AclrEnableNr(const BoolS &value)
{
    calc()->setup()->SetEnableAclrNr(value);
}

void Nr5gCalc::AclrEnableUTRA1(const BoolS &value)
{
    calc()->setup()->SetEnableAclrUTRA1(value);
}

void Nr5gCalc::AclrEnableUTRA2(const BoolS &value)
{
    calc()->setup()->SetEnableAclrUTRA2(value);
}

//! Sets the number of measure samples used for the ACLR calculation
void Nr5gCalc::AclrSetCalcSamples(const UnsignedS &CalcSamples)
{    calc()->setup()->SetAclrNumberOfSamples(CalcSamples);               
}        
        
//Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
void Nr5gCalc::AclrSetOffsetSamples(const UnsignedM &aclrOffsetSamples)
{   
     calc()->m_specCalc.SetOffsetSamples(aclrOffsetSamples);
}
        
// //! Sets the overlap bandwidth used for ACLR calculation
//void Nr5gCalc::AclrSetOverlap(const FloatS &aclrOverlap)
//{    calc()->setup()->SetAclrOverlap(aclrOverlap);                  }
        
        
// *******************************  GET functions for ACLR:  ****************************************
BoolS Nr5gCalc::AclrIsEnabled() const
{    return calc()->setup()->GetEnableAclrAny();
}

BoolS Nr5gCalc::AclrNrIsEnabled() const
{    return calc()->setup()->GetEnableAclrNr();                       
}

BoolS Nr5gCalc::AclrUTRA1IsEnabled() const
{    return calc()->setup()->GetEnableAclrUTRA1();                       
}

BoolS Nr5gCalc::AclrUTRA2IsEnabled() const
{    return calc()->setup()->GetEnableAclrUTRA2();                       
}
        
//! Returns the number of measure samples used for the ACLR for calculation
UnsignedS Nr5gCalc::AclrGetCalcSamples() const
{    return calc()->setup()->GetAclrNumberOfSamples();              
}
        
//! Returns the number of offset samples from the beginning of the capture to the start of the calc
UnsignedM Nr5gCalc::AclrGetOffsetSamples()  const
{   
    return calc()->m_specCalc.GetOffsetSamples();
}
        
//FloatS Nr5gCalc::AclrGetOverlap()  const
//{    return calc()->setup()->GetAclrOverlap();                      }


//*************************************GET FUNCTIONS***********************************************
NR5GBandwidth      Nr5gCalc::SignalGetChannelBandwidth() const
{   return calc()->setup()->GetChannelBandwidth();   }

IntS                Nr5gCalc::SignalGetDmrsAddPos() const
{   return calc()->setup()->GetDmrsAddPos();     }

NR5GDmrsConfig    Nr5gCalc::SignalGetDmrsConfiguration() const
{   return calc()->setup()->GetDmrsConfiguration();  }

NR5GDmrsDuration  Nr5gCalc::SignalGetDmrsDuration() const
{   return calc()->setup()->GetDmrsDuration();   }

NR5GDmrsPosition Nr5gCalc::SignalGetDmrsPosition() const
{   return calc()->setup()->GetDmrsPosition();   }

NR5GFreqRange     Nr5gCalc::SignalGetFrequencyRange() const
{   return calc()->setup()->GetFrequencyRange(); }

NR5GNumerology     Nr5gCalc::SignalGetNumerology() const
{   return calc()->setup()->GetNumerology();     }

NR5GPuschMapping Nr5gCalc::SignalGetPuschMappingType() const
{   return calc()->setup()->GetPuschMappingType();   }

BoolS               Nr5gCalc::SignalGetTransformPrecodingEnabled() const
{   return calc()->setup()->GetTransformPrecodingEnabled();  }

FloatS              Nr5gCalc::SignalGetSampleRate() const
{   return calc()->setup()->SampleRate();   }
    
auto Nr5gCalc::calc() -> Nr5gCalcImpl*
{  return static_cast<Nr5gCalcImpl*>(BaseCalc::calc()); }

auto Nr5gCalc::calc() const -> Nr5gCalcImpl const*
{  return static_cast<Nr5gCalcImpl const*>(BaseCalc::calc()); }


//**********************************************************
// Demodulation Results Settings
//**********************************************************
// The following methods are used to specify which results the demod should calculate
void Nr5gCalc::DemodEnableConstellationResult(BoolS value)
{   calc()->setup()->SetEnableConstellation(value);  }

void Nr5gCalc::DemodEnable(const BoolS value)
{   calc()->setup()->EnableCalc(value); }

void Nr5gCalc::DemodEnableTimeDomainResult(BoolS value)
{   calc()->setup()->SetSaveAnalyzedTimeDomain(value);  }

void Nr5gCalc::DemodEnableEvmResult(BoolS value)
{   calc()->setup()->SetEnableEvmResults(value);  }

void Nr5gCalc::DemodEnableSpectrumOptimization(const BoolS enableSpectrumOptimized)
{   calc()->setup()->SetSpectrumOptimizedEnable(enableSpectrumOptimized);    }

BoolS Nr5gCalc::DemodIsConstellationResultEnabled()
{   return calc()->setup()->GetEnableConstellation();}
BoolS Nr5gCalc::DemodIsEnabled()
{   return calc()->setup()->IsCalcEnabled();   }
BoolS Nr5gCalc::DemodIsTimeDomainResultEnabled()
{   return calc()->setup()->GetSaveAnalyzedTimeDomain();}
BoolS Nr5gCalc::DemodIsEvmResultEnabled()
{   return calc()->setup()->GetEnableEvmResults();}
BoolS Nr5gCalc::DemodIsSpectrumOptimizationEnabled() const
{   return calc()->setup()->GetSpectrumOptimizedEnable();    }


// other methods: 
void Nr5gCalc::Print()
{
    std::cout<< *this;
}

std::ostream& operator<<(std::ostream& os, const Nr5gCalc& nr5gCalc)
{
    os << "======== BEGIN: Signal and Demodulator settings: =============="<<std::endl;
    os << "*********    Signal Settings: ********* " <<std::endl;
    os << "Nr5G calc name           :  "<< nr5gCalc.calc()->setup()->CalcName()  << std::endl;
    os << "Pin                      :  "<< nr5gCalc.calc()->setup()->CapturePin()<< std::endl;
    os << "Analysis Samples         :  "<< nr5gCalc.calc()->setup()->CalcSamples()<< std::endl;
    os << "Analysis Offset          :  "<< nr5gCalc.calc()->setup()->CalcOffsetSamples()<<std::endl;
    os << "Channel Bandwidth        :  "; 
    switch (nr5gCalc.SignalGetChannelBandwidth())
    {
        case (NR5G_BW_5MHZ):
            os << "5 MHz " << std::endl;
            break;
        case (NR5G_BW_10MHZ):
            os << "10 MHz " << std::endl;
            break;
        case (NR5G_BW_15MHZ):
            os << "15 MHz " << std::endl;
            break;
        case (NR5G_BW_20MHZ):
            os << "20 MHz " << std::endl;
            break;
        case (NR5G_BW_25MHZ):
            os << "25 MHz " << std::endl;
            break;
        case (NR5G_BW_30MHZ):
            os << "30 MHz " << std::endl;
            break;
        case (NR5G_BW_35MHZ):
            os << "35 MHz " << std::endl;
            break;
        case (NR5G_BW_40MHZ):
            os << "40 MHz " << std::endl;
            break;
        case (NR5G_BW_45MHZ):
            os << "45 MHz " << std::endl;
            break;
        case (NR5G_BW_50MHZ):
            os << "50 MHz " << std::endl;
            break;
        case (NR5G_BW_60MHZ):
            os << "60 MHz " << std::endl;
            break;
        case (NR5G_BW_70MHZ):
            os << "70 MHz " << std::endl;
            break;
        case (NR5G_BW_80MHZ):
            os << "80 MHz " << std::endl;
            break;
        case (NR5G_BW_90MHZ):
            os << "90 MHz " << std::endl;
            break;
        case (NR5G_BW_100MHZ):
            os << "100 MHz " << std::endl;
            break;
        case (NR5G_BW_200MHZ):
            os << "200 MHz " << std::endl;
            break;
        case (NR5G_BW_400MHZ):
            os << "400 MHz " << std::endl;
            break;
        default:
            os << " NOT SET " <<std::endl;
            break;
    }
    os << "Dmrs Add Pos             :  "<< nr5gCalc.SignalGetDmrsAddPos() << std::endl;
    os << "Dmrs Configuration       :  "; 
    switch(nr5gCalc.SignalGetDmrsConfiguration())
    {   case (NR5G_DMRS_CONFIG_TYPE1):
            os << "Type 1" <<std::endl;
            break;
        case (NR5G_DMRS_CONFIG_TYPE2):
            os << "Type 2" <<std::endl;
            break;
        default:
            os << " NOT SET " << std::endl;
            break;
    }
    os << "Dmrs Duration            :  ";
    switch (nr5gCalc.SignalGetDmrsDuration())
    {
        case (NR5G_DMRS_SINGLE_SYMBOL):
            os << "Single symbol DMRS length" <<std::endl;
            break;
        case (NR5G_DMRS_DUAL_SYMBOL):
            os << "Dual symbol DMRS length" <<std::endl;
            break;
        default: 
            std::cout<< "  NOT SET  " <<std::endl;
            break;
    }
    os << "Dmrs Position            :  ";
    switch (nr5gCalc.SignalGetDmrsAddPos())
    {
        case (NR5G_DMRS_POS2):
            os << "2 for DMRS " <<std::endl;
            break;
        case (NR5G_DMRS_POS3):
            os << "3 for DMRS " <<std::endl;
            break;
        default:
            os << " NOT SET " <<std::endl;
            break;
    }
    os << "Frequency Range          :  ";
    switch (nr5gCalc.SignalGetFrequencyRange())
    {
        case (NR5G_FR1):
            os << "Sub 6GHz " <<std::endl;
            break;
        case (NR5G_FR2):
            os << "Above 6GHz " <<std::endl;
            break;
        default:
            os << " NOT SET " <<std::endl;
            break;
    }
    os << "Numerology               :  ";
    switch (nr5gCalc.SignalGetNumerology())
    {
        case (NR5G_15KHZ_SCS):
            os << "Mu = 0, 15kHz subcarrier spacing " <<std::endl;
            break;
        case (NR5G_30KHZ_SCS):
            os << "Mu = 1, 30kHz subcarrier spacing " <<std::endl;
            break;
        case (NR5G_60KHZNCP_SCS):
            os << "Mu = 2 with Normal Cyclic Prefix, 60kHz subcarrier spacing " <<std::endl;
            break;
        case (NR5G_60KHZECP_SCS):
            os << "Mu = 2 with Extended Cyclic Prefix, 60kHz subcarrier spacing " <<std::endl;
            break;
        case (NR5G_120KHZ_SCS):
            os << "Mu = 3, 120kHz subcarrier spacing " <<std::endl;
            break;
        case (NR5G_240KHZ_SCS):
            os << "Mu = 4, 240kHz subcarrier spacing " <<std::endl;
            break;     ///< 
        default:
            os << "NOT  SET " << std::endl;
            break;
    }
    os << "Pusch Mapping Type       :  ";
    switch(nr5gCalc.SignalGetPuschMappingType())
    {
        case (NR5G_PUSCH_TYPEA):
            os << "Type A " <<std::endl;
            break;
        case (NR5G_PUSCH_TYPEB):
            os << "Type B " <<std::endl;
            break;
        default:
            os << "NOT SET " <<std::endl; 
            break;
    }
    os << "Transform Precoding      :  ";
    if (nr5gCalc.calc()->setup()->GetTransformPrecodingEnabled())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "*********    Demodulator Settings: ********* " <<std::endl;
    os << "Demodulator is           :  ";
    if (nr5gCalc.calc()->setup()->IsCalcEnabled())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "Sample rate(Hz)          :  ";
    if (nr5gCalc.SignalGetSampleRate()>0)
    {   os << nr5gCalc.SignalGetSampleRate() <<std::endl;
    }
    else
    {   os << "Warning !!! NOT SET. Use SignalSetSampleRate() to set it!" << std::endl;
    }
    if (nr5gCalc.calc()->setup()->GetEnableEvmResults() )
    {
        os << "Reference sample rate(Hz):  ";        
        if ( nr5gCalc.calc()->setup()->GetRefSampleRate() > 0 )
        {   os << nr5gCalc.calc()->setup()->GetRefSampleRate() << std::endl;
        }
        else 
        {   std::cout<< "Warning !!! NOT SET. Use DemodLoadReferenceData() to set it!" << std::endl;
        }   
    } 
    os << "Precompute is            :  ";
    if (nr5gCalc.calc()->setup()->GetEnablePrecompute())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "Dc Offset Correction     :  ";
    if (nr5gCalc.calc()->setup()->GetEnableDcOffsetCorrection())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "Synchronization Mode     :  ";
    switch (nr5gCalc.calc()->setup()->GetDemodSyncMode())
    {   case (NR5G_FREE_RUN):
            {   os << "NR5G_FREE_RUN" <<std::endl;
                break;
            }
        case (NR5G_TRIGGERED):
            {   os << "NR5G_TRIGGERED" <<std::endl;
                break;
            }
        case (NR5G_TRIGGERED_BURST):
            {   os << "NR5G_TRIGGERED_BURST" <<std::endl;
                break;
            }
        default:
            {   os << "NOT SET ! ! !" <<std::endl;
                break;
            }
    }
    os << "Spectrum Optimization    :  ";
    if (nr5gCalc.DemodIsSpectrumOptimizationEnabled())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "Resampler Mode           :  ";
    switch (nr5gCalc.DemodGetResamplingMode())
    {
        case (NR5G_RESAMPLE_REF):
            {   os << "NR5G_RESAMPLE_REF" <<std::endl;
                break;
            }
        case (NR5G_DOWNSAMPLE_ONLY):
            {   os << "NR5G_DOWNSAMPLE_ONLY" <<std::endl;
                break;
            }
        default: 
            {   os << "NOT SET " <<std::endl;
                break;
            }
    } 
    os << "Debug flag is            :  "<< nr5gCalc.calc()->setup()->GetDebugFlag() << std::endl;
    
    
    os << "*********    Results Settings: ********** "<< std::endl;
    os << "Constellation Result     :  "; 
    if (nr5gCalc.calc()->setup()->GetEnableConstellation())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "EVM Result               :  ";
    if (nr5gCalc.calc()->setup()->GetEnableEvmResults())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    os << "Analyzed Time Domain     :  ";
    if (nr5gCalc.calc()->setup()->GetSaveAnalyzedTimeDomain())
    {   os<< "Enabled" <<std::endl;}
    else
    {   os<< "Disabled" <<std::endl;}
    
    
    
    os << "*********    ACLR Settings: ********** "<< std::endl;
    os <<     "ACLR NR                  :  ";
    if (nr5gCalc.calc()->setup()->GetEnableAclrNr())
    {   os<< "Enabled"<< std::endl;   }
    else
    {   os<< "Disabled" <<std::endl;    }
    os <<     "ACLR UTRA1               :  ";
    if (nr5gCalc.calc()->setup()->GetEnableAclrUTRA1())
    {   os<< "Enabled"<< std::endl;   }
    else
    {   os<< "Disabled" <<std::endl;    }
    os <<     "ACLR UTRA2               :  ";
    if (nr5gCalc.calc()->setup()->GetEnableAclrUTRA2())
    {   os<< "Enabled"<< std::endl;   }
    else
    {   os<< "Disabled" <<std::endl;    }
    if(nr5gCalc.calc()->setup()->GetEnableAclrAny()) {
        os << "Analysis Samples         :  "<< nr5gCalc.AclrGetCalcSamples() << std::endl;
        os << "Analysis Offset          :  "<< nr5gCalc.AclrGetOffsetSamples() <<std::endl;
        Nr5gChannelSettings setup = nr5gCalc.calc()->GetAclrSettings();
        os << "ACLR RBW (Hz)            :  "<< nr5gCalc.calc()->setup()->GetAclrRBW() <<std::endl;
        os << "ACLR Center Channel Bandwidth(Hz) = " << setup.centerBandwidth << std::endl;
        if (nr5gCalc.calc()->setup()->GetEnableAclrNr())
        os << "ACLR NR     : Offset(Hz) =  " << setup.eutraOffset <<   " Bandwidth(Hz) = " << setup.eutraBandwidth << std::endl;
        if (nr5gCalc.calc()->setup()->GetEnableAclrUTRA1())
        os << "ACLR Utra 1 : Offset(Hz) =  " << setup.utra_1_offset << " Bandwidth(Hz) = " << setup.utra_1_bandwidth << std::endl;
        if (nr5gCalc.calc()->setup()->GetEnableAclrUTRA2())
        os << "ACLR Utra 2 : Offset(Hz) =  " << setup.utra_2_offset << " Bandwidth(Hz) = " << setup.utra_2_bandwidth << std::endl;
        
    }
    os << "======== END: Signal and Demodulator settings  ================="<<std::endl;
    
    return os;
}


    } // APPS
}   // UTL
