#include "IqModCalibration.h"
#include "CoreAlgorithm.h"
#include <memory>

namespace UTL {
    namespace APPS {

bool IsActive(int input, debugType option)
{
    if ( (input & static_cast<int>(option)) == static_cast<int>(option) ) 
    {
        return true;
    }else{
            return false;
    }
};


IqModCalibration::IqModCalibration()
: m_algorithm(std::move(std::unique_ptr<CorrectionAlgorithm>(new CoreAlgorithm))),
 m_sourceType(SYSTEM_AWG),
 m_errorValue(0.0),
 m_debug(0)
{
}

IqModCalibration::~IqModCalibration()
{
}

void IqModCalibration::SetBasebandHardware(RfBasebandSourceS sourceType)
{
    m_sourceType = sourceType;
}

RfBasebandSourceS IqModCalibration::GetBasebandHardware()
{
    return m_sourceType;
}


IqModCalibration::IqModCalibration(const IqModCalibration& other)
: m_algorithm(other.m_algorithm->Clone()),
  m_sourceType(other.m_sourceType),
  m_errorValue(other.m_errorValue),
  m_debug(other.m_debug)
{
    
}

IqModCalibration& IqModCalibration::operator=(IqModCalibration const& other)
{
    m_algorithm = other.m_algorithm->Clone();
    m_sourceType = other.m_sourceType;
    m_errorValue = other.m_errorValue;
    m_debug = other.m_debug;
    
    return *this;
}

FloatM IqModCalibration::ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray,  SignalInfo &waveData, const FloatS &awgFilter, const PinM &RfSourcePin, const BoolS &splitMode,  CalOptions opts, int debug)
{
    RfSubsystem rfSystem(m_sourceType, RfSourcePin, opts);
    
    //source side params
    rfSystem.SetSourcePin(RfSourcePin);
    rfSystem.SetSourceSplitMode(splitMode);
    rfSystem.SetAwgFilter(awgFilter);

    //setup measure to use source pin
    rfSystem.SetMeasurePin(RfSourcePin); 

    return m_algorithm->CorrectWaveform(rfSystem, iArray, qArray, waveData, debug);
}

void IqModCalibration::ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin, const BoolS &splitMode , const StringS &waveName, const CalOptions &opts )
{
    //don't run through cal unless simImpairments flag is true
    //simulated cal will change the array, not what most customers
    //expect in simulation. Sim cal is mostly for unit test purposes
    BoolS testerSim = SYS.TesterSimulated();
    if(testerSim && !IsActive(m_debug, debugType::simImpairments))
        return;
    
    if(iArray.GetSize() == 0 || qArray.GetSize() == 0){
        m_errorValue = -1;
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "IQ Calibration Error::iqcal one of input arrays has size 0.", 
                             RfSourcePin, 
                             NO_SITES, 
                             StringS("IQ_Calibration"), 
                              __FILE__, __LINE__);
        return;
    }
    
    StringS sourceSetupCache = RF.GetCurrentSetup(RF_SETUP_SRC);
    StringS measureSetupCache = RF.GetCurrentSetup(RF_SETUP_MSR);
    
    auto resetSetups = [&sourceSetupCache, &measureSetupCache]() {
        if(sourceSetupCache != UTL_VOID)
            RF.SelectSetup(sourceSetupCache);
            
        if(measureSetupCache != UTL_VOID)
            RF.SelectSetup(measureSetupCache);
    };
        
    StringS name = waveName;
    
    if( GetBasebandHardware() == SYSTEM_AWG )
        name = waveName + "_SWG";
    else
        name = waveName + "_AWG";
    
    
    CalFileIO iqFiles(RfSourcePin, name, splitMode, RfFrequency[*ActiveSites.Begin()], awgFilter, opts);
    
    if(!testerSim && iqFiles.DoesFileExist() && !IsActive(m_debug, debugType::forceCal)){
        iqFiles.ReadFile(iArray, qArray);
        m_errorValue = -1;
        resetSetups();
        return;
    }

#ifdef TD_CORRECT_DEBUG
    std::cout<< "IqModCalibration::ApplyCorrection:: sampleRate= " << sampleRate << std::endl;
    std::cout<< "IqModCalibration::ApplyCorrection:: iArray size= " << iArray.GetSize() << std::endl;
#endif
    SignalInfo waveData;
    waveData.CalculateSignalParams(iArray, qArray, sampleRate, name);
#ifdef TD_CORRECT_DEBUG    
    std::cout<< "Wave Data information after Calculate Signal Param:   "<<std::endl;
    std::cout<< "IqModCalibration::ApplyCorrection::OccBW:  " << waveData.OccupiedBandwidth() << std::endl;
    std::cout<< "IqModCalibration::ApplyCorrection::SampleRate:  " <<  waveData.SampleRate() <<std::endl;
    std::cout<< "IqModCalibration::ApplyCorrection::StartFreqOcc:  " <<  waveData.StartFreqOccupied() <<std::endl;
    std::cout<< "IqModCalibration::ApplyCorrection::StopFreqOcc: " <<  waveData.StopFreqOccupied() << std::endl;
#endif
    if(waveData.OccupiedBandwidth() < 10_kHz){
        m_errorValue = -1;
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "IQ Calibration Error::iqcal signal bw less than 10 kHz is not supported.", 
                             RfSourcePin, 
                             NO_SITES, 
                             StringS("IQ_Calibration"), 
                              __FILE__, __LINE__);
        return;
    }
    waveData.SetRfFrequency(RfFrequency[*ActiveSites.Begin()]);
    
    FloatM1D origI = iArray;
    FloatM1D origQ = qArray;

    
    FloatM error = ApplyCorrection(iArray, qArray, waveData , awgFilter, RfSourcePin, splitMode, opts, m_debug);
    
    FloatM1D errorArrayI = origI - iArray;
    FloatM1D errorArrayQ = origQ - qArray;
    
    if(!testerSim){
        iqFiles.WriteFile(errorArrayI, errorArrayQ, error);
    }
    m_errorValue = error*100.0; //make percentage
    
    resetSetups();
}


FloatM1D AddChannelImpairments(FloatM1D &iArray, FloatM1D qArray, const FloatS &SampleRate)
{
    VSA.Math.QuadraturePhaseCorrection(iArray, qArray, 3.0);
    VSA.Math.SkewIQ(iArray, qArray, SampleRate, 400_ps);
    VSA.Math.TimeDelay(iArray, SampleRate, 50.234_us);
    VSA.Math.TimeDelay(qArray, SampleRate, 50.234_us);
    
    FloatM1D impairedData;
    VSA.Math.InterleaveComplex(iArray, qArray, impairedData);
    
    FloatM1D noise(impairedData.GetSize());
    VSA.Math.GaussianNoise(0, 0.002, noise);
    impairedData += noise;
    return impairedData;
}

    }; //APPS
}; //UTL
