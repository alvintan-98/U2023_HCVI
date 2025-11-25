#include "RedDragonWdsp.h"

namespace UTL {
    namespace APPS {

const IntS AVERAGES = 510;

RedDragonWdsp::RedDragonWdsp():MeasureHardware()
{
    SetAverages(AVERAGES);
}

RedDragonWdsp::~RedDragonWdsp()
{
}

std::unique_ptr<MeasureHardware> RedDragonWdsp::Clone()
{
    return std::move(std::unique_ptr<MeasureHardware>(new RedDragonWdsp(*this)));
}

void RedDragonWdsp::Setup(const StringS &SetupName,
                                        const FloatM &Level,
                                        const FloatS &RfFrequency, 
                                        const FloatS &SampleRate, 
                                        const UnsignedS &NumberOfSamples)
{
    SetSetupName(SetupName);
    RF.DefineSetup      ( SetupName , GetMeasurePort() , RF_MEASURE );
    RF.ResolveSetup     ( SetupName );
    RF.SelectSetup      ( SetupName );        
    SetMeasurePort(GetMeasurePort());
    RF.DisconnectTrigger ( GetMeasurePort() , DSP_TRIGGER_ENVELOPE_DETECTOR );
    RF.DisconnectTrigger     ( GetMeasurePort() , DSP_TRIGGER_START );
    
    FloatS         digFilter    (900_MHz);
    FloatS         digFF        (SampleRate/NumberOfSamples);
    FloatS         ifFreq       = 250.123456789e6 + digFF/5;
    RFFilterTypeS  rfFilter     (RF_FILTER_LOW_PASS);
    DSPFilterTypeS dspFilter    (DSP_FILTER_LOW_PASS);
    FloatS         diplexFilter (400_MHz);
    FloatS         portModuleFilter(1_GHz);
    UnsignedS           averages     (GetAverages()); 
    FloatM         measureLevel (Level);
    
    RF.EnableTimeDomainCalibration(GetMeasurePort());
    
    RF.SetDigitizer     ( GetMeasurePort() ,SampleRate , NumberOfSamples  , DSPFilterTypeS ( dspFilter ) , digFilter , RF_HIGH_PRECISION , averages , RF_AVERAGE_UTP , 1 , ifFreq  , RF_IF_FREQUENCY , 0.0 , false , false );  
    RF.SetMeasureUser   ( GetMeasurePort() , RF_INCIDENT, measureLevel , RfFrequency  , -ifFreq , rfFilter, portModuleFilter, diplexFilter ,  RF_PERFORMANCE_HIGH_SNR);
    RF.Prepare();
    RF.SetTimeout(GetAverages()*(NumberOfSamples/SampleRate)*1.2);
    
}

void RedDragonWdsp::Measure()
{
    RF.StartMeasure     ( GetMeasurePort() );

    
    RF.Wait ( GetMeasurePort() );
}

void RedDragonWdsp::ReadData(FloatM1D &Data)
{
    RF.ReadTimeDomain   ( GetMeasurePort() , RF_DATA_RAW, Data , UTL_VOID );
}

FloatS RedDragonWdsp::GetCalFrequency(const FloatS userFrequency)
{
    //crappy hardware workaround spr 188059 avoiding cal at freqs 
    //with bad incident path
    if(userFrequency < 6.5e9 || userFrequency > 7.5e9) { return userFrequency; }
    else { return 6.5e9; }
}

    }; //APPS
}; //UTL