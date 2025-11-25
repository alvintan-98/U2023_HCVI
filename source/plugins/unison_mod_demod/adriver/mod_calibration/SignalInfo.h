#pragma once

#include <Unison.h>

namespace UTL {
    namespace APPS {

class SignalInfo
{

public:
SignalInfo();
~SignalInfo();


SignalInfo(const SignalInfo& other) = default;
SignalInfo& operator=(SignalInfo const& other) = default;

SignalInfo(SignalInfo&& other) = default;
SignalInfo& operator=(SignalInfo&& other) = default;

void CalculateSignalParams(   const FloatM1D &iArray, 
                                const FloatM1D &qArray, 
                                const FloatS &SampleRate, 
                                const StringS &WaveName
                            );

void SetRfFrequency(const FloatS &Frequency);
void SetRfLevel(const FloatM &Level);

FloatS SampleRate() const { return m_sampleRate; };
FloatS OccupiedBandwidth() const { return m_occupiedBandwidth; };
FloatS StartFreqOccupied() const { return m_startFreqOccupied; };
FloatS StopFreqOccupied() const { return m_stopFreqOccupied; };
FloatS RfFrequency() const { return m_rfFrequency; };
FloatM RfLevel() const { return m_level; };
StringS WaveName() const { return m_waveName; };


private:
    FloatS m_sampleRate;
    FloatS m_occupiedBandwidth;
    FloatS m_startFreqOccupied;
    FloatS m_stopFreqOccupied;
    FloatS m_rfFrequency;
    FloatM m_level;
    StringS m_waveName;


};

    }; //APPS
}; //UTL