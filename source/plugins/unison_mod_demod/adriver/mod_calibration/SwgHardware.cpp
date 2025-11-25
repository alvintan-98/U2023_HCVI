#include "SwgHardware.h"

namespace UTL {
    namespace APPS {

std::unique_ptr<SourceHardware> SwgHardware::Clone()
{
    return std::move(std::unique_ptr<SourceHardware>(new SwgHardware(*this)));
}

void SwgHardware::Setup(const CalOptions &Options, 
                                    const FloatM &SourceLevel,
                                    const FloatS &RfFrequency, 
                                    const FloatS &SourceSampleRate, 
                                    FloatM1D &iArray, 
                                    FloatM1D &qArray)
{
    SetFrequency(RfFrequency);
    SetSetupName(Options.setupName);
    
    if(Options.diag == false){
        if(IsSplitModeEnabled())
            RF.DefineSetup  ( Options.setupName , GetSourcePort() , RF_SOURCE_MOD , RF_GEN_SPLIT);
        else
            RF.DefineSetup  ( Options.setupName , GetSourcePort() , RF_SOURCE_MOD , RF_GEN_PER_PORT );
    }
    
    RF.ResolveSetup     ( Options.setupName );
    RF.SelectSetup      ( Options.setupName );        
    RF.DisconnectTrigger     ( GetSourcePort() , DSP_TRIGGER_START , RF_MODULATION_I_Q , RF_TONE_1);
    
    SetSourcePort(GetSourcePort());
    
    // shouldn't need a different waveform name per waveform since we are definining and loading every cal run.
    StringS IDString = "MDM_IQ_CAL_WAVEFORM"; 
    SetWaveformName(IDString);
    RF.DefineWaveform   ( IDString , GetSourcePort() , SourceSampleRate , GetFilterFreq() , RF_SAMPLING_AUTO , RF_MODULATION_I_Q , RF_TONE_1 );
    RF.LoadWaveform     ( IDString , iArray , qArray , RF_TONE_1 );
    RF.EnableModulation ( GetSourcePort() );
    RF.SetSource        ( GetSourcePort() , SourceLevel , RfFrequency , RF_PERFORMANCE_HIGH_SNR );
    RF.SelectWaveform   ( IDString , GetSourcePort() , RF_MODULATION_I_Q, RF_TONE_1);
    RF.Prepare();
    RF.ConnectAWG       ( GetSourcePort() , RF_MODULATION_I_Q, RF_TONE_1 );
}

void SwgHardware::StartSource()
{
    RF.StartAWG         ( GetSourcePort() , RF_MODULATION_I_Q, RF_TONE_1);
    TIME.Wait(2_ms);
}

UnsignedS SwgHardware::GetModuloRestriction()
{
    //swg has modulo 8 restriction for real inputs (complex waveforms use real I and real Q waveform)
    return 8;
}


std::unique_ptr<SourceHardware> ExtAwgHardware::Clone()
{
    return std::move(std::unique_ptr<SourceHardware>(new ExtAwgHardware(*this)));
}

void ExtAwgHardware::Setup(const CalOptions &Options, 
                                    const FloatM &SourceLevel,
                                    const FloatS &RfFrequency, 
                                    const FloatS &SourceSampleRate, 
                                    FloatM1D &iArray, 
                                    FloatM1D &qArray)
{
    SetFrequency(RfFrequency);
    SetSetupName(Options.setupName);
    
    if(Options.diag == false){
        if(IsSplitModeEnabled())
            RF.DefineSetup  ( Options.setupName , GetSourcePort() , RF_SOURCE_MOD , RF_GEN_SPLIT_EXTERNAL);
        else
            RF.DefineSetup  ( Options.setupName , GetSourcePort() , RF_SOURCE_MOD , RF_EXTERNAL );
    }
    
    RF.ResolveSetup     ( Options.setupName );
    RF.SelectSetup      ( Options.setupName );        
    RF.DisconnectTrigger     ( GetSourcePort() , DSP_TRIGGER_START , RF_MODULATION_I_Q , RF_TONE_1);

    SetSourcePort(GetSourcePort());
    
    StringS IDString = Options.setupName + "_WAVEFORM";
    SetWaveformName(IDString);
    RF.DefineWaveform   ( IDString , GetSourcePort() , SourceSampleRate , GetFilterFreq() , RF_SAMPLING_AUTO , RF_MODULATION_I_Q , RF_TONE_1 );
    RF.LoadWaveform     ( IDString , iArray , qArray , RF_TONE_1 );
    RF.EnableModulation ( GetSourcePort() );
    RF.SetSource        ( GetSourcePort() , SourceLevel , RfFrequency , RF_PERFORMANCE_HIGH_SNR );
    RF.SelectWaveform   ( IDString , GetSourcePort() , RF_MODULATION_I_Q, RF_TONE_1);
    RF.Prepare();
    RF.ConnectAWG       ( GetSourcePort() , RF_MODULATION_I_Q, RF_TONE_1 );
}

void ExtAwgHardware::StartSource()
{
    RF.StartAWG         ( GetSourcePort() , RF_MODULATION_I_Q, RF_TONE_1);
    TIME.Wait(2_ms);
}

UnsignedS ExtAwgHardware::GetModuloRestriction()
{
    return 4;
}

    }; //APPS
}; //UTL