#pragma once

#include <Unison.h>
#include <memory>

namespace UTL {
    namespace APPS {

class MeasureHardware
{
    public:
        MeasureHardware();
        virtual ~MeasureHardware();

        MeasureHardware(const MeasureHardware& other) = default;
        MeasureHardware& operator=(const MeasureHardware& other) = default;

        virtual std::unique_ptr<MeasureHardware> Clone() = 0;
        
        virtual void Setup(const StringS &SetupName, const FloatM &Level, const FloatS &RfFrequency, const FloatS &SampleRate, const UnsignedS &NumberOfSamples) = 0;
        virtual void Measure() = 0;
        virtual void ReadData(FloatM1D &Data) = 0;
        
        virtual void Cleanup();
        
        void SetSetupName(const StringS &SetupName);

        void SetIfFrequency(const FloatS IfFreq);
        FloatS GetIfFrequency() const;

        void SetSampleRate(const FloatS SampleRate);
        FloatS GetSampleRate() const;

        void SetDecimation(const IntS Decimation);
        IntS GetDecimation() const;

        void SetMeasurePort(const PinM MeasurePort);
        PinM GetMeasurePort() const;
        
        void SetAverages(const UnsignedS &Averages);
        UnsignedS GetAverages();
        
        virtual FloatS GetCalFrequency(const FloatS userFrequency) = 0;
        
    private:

    
        FloatS m_ifFrequency;
        FloatS m_sampleRate;
        IntS m_decimation;
        PinM m_measurePort;
        UnsignedS m_averages;
        StringS m_setup;
        
        StringS m_type;
};


std::unique_ptr<MeasureHardware> MeasureFactory();
std::unique_ptr<MeasureHardware> MeasureFactory(const PinM &measurePin);

    }; //APPS
}; //UTL