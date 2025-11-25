#pragma once
#include <memory>

#include <UTL_ModDemod.h>

#include "CorrectionAlgorithm.h"
#include "SignalInfo.h"
#include "RfSubsystem.h"
#include "CalFileIO.h"
#include "dev/UnisonErrors.h"

namespace UTL {
    namespace APPS {
    
enum class debugType {
    forceCal         = 1,
    collectLogs      = 2,
    enablePrintouts  = 4,
    disableIteration = 8,
    simImpairments   = 16,
    forceFrequency   = 32
    };
    

    

//checks if the right bit is set to enable each option
bool IsActive(int input, debugType option);

    
class IqModCalibration
{

public:
IqModCalibration();
~IqModCalibration();


IqModCalibration(const IqModCalibration& other);
IqModCalibration& operator=(IqModCalibration const& other);

IqModCalibration(IqModCalibration&& other) = default;
IqModCalibration& operator=(IqModCalibration&& other) = default;

void SetBasebandHardware(RfBasebandSourceS sourceType);
RfBasebandSourceS GetBasebandHardware();

FloatM ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray,  SignalInfo &waveData, const FloatS &awgFilter, const PinM &RfSourcePin, const BoolS &splitMode,  CalOptions opts, int debug=0);

void ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin, const BoolS &splitMode , const StringS &waveName, const CalOptions &opts );

void SetErrorValue(const FloatM &error) { m_errorValue = error; }
FloatM GetErrorValue() { return m_errorValue; }

void SetDebug(int dbg) { m_debug = dbg; }
int GetDebug() { return m_debug; }

private:
std::unique_ptr<CorrectionAlgorithm> m_algorithm;
RfBasebandSourceS m_sourceType;

FloatM m_errorValue;
int m_debug;

};

//free function for unit test support, simulates channel impairments
//typical for a tester measurement
FloatM1D AddChannelImpairments(FloatM1D &iArray, FloatM1D qArray, const FloatS &SampleRate);

    }; //APPS
}; //UTL