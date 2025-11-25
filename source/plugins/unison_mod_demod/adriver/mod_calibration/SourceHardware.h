#pragma once

#include <Unison.h>
#include <UTL_ModDemod.h>

namespace UTL {
    namespace APPS {

struct CalOptions
{
    bool diag;
    StringS setupName;
};

class SourceHardware
{
    public:
        SourceHardware(){};
        virtual ~SourceHardware(){};

        SourceHardware(const SourceHardware& other) = default;
        SourceHardware& operator=(const SourceHardware& other) = default;

        virtual std::unique_ptr<SourceHardware> Clone() = 0;
        
        virtual void Setup(const CalOptions &Options, 
                                    const FloatM &SourcelLevel,
                                    const FloatS &RfFrequency, 
                                    const FloatS &SourceSampleRate, 
                                    FloatM1D &iArray, 
                                    FloatM1D &qArray) = 0; //TODO split this into setup rf and load waveform
        virtual void StartSource() = 0;
        
        virtual void Cleanup();
        
        void SetSetupName(const StringS &SetupName);
        
        void SetFrequency(const FloatS &Frequency);
        
        void SetSourcePort(const PinM &SourcePort);
        PinM GetSourcePort() const;

        void SetSplitMode(const BoolS &EnableSplitMode);
        BoolS IsSplitModeEnabled() const;

        void SetFilterFreq(const FloatS &FilterFreq);
        FloatS GetFilterFreq() const;

        void SetWaveformName(const StringS &wavename);
        void DeleteWaveform() const;

        virtual UnsignedS GetModuloRestriction() = 0;


    private:
        PinM m_sourcePort;
        BoolS m_splitModeEnabled;
        FloatS m_filterFreq;
        StringS m_waveName;
        StringS m_setup;
        FloatS m_frequency;

};

std::unique_ptr<SourceHardware> SourceFactory(RfBasebandSourceS bbSource);

    }; //APPS
}; //UTL