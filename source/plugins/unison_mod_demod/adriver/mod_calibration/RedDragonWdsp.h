#pragma once

#include "MeasureHardware.h"

namespace UTL {
    namespace APPS {

class RedDragonWdsp: public MeasureHardware
{
    public:
        RedDragonWdsp();
        ~RedDragonWdsp();

        virtual std::unique_ptr<MeasureHardware> Clone() override;
        
        virtual void Setup(const StringS &SetupName, const FloatM &Level, const FloatS &RfFrequency, const FloatS &SampleRate, const UnsignedS &NumberOfSamples) override;
        virtual void Measure() override;
        virtual void ReadData(FloatM1D &Data) override;
        
        virtual FloatS GetCalFrequency(const FloatS userFrequency);
};

    }; //APPS
}; //UTL