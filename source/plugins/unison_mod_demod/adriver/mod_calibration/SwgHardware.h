#pragma once

#include "SourceHardware.h"

namespace UTL {
    namespace APPS {

class SwgHardware: public SourceHardware
{
        public:
            SwgHardware():SourceHardware(){};
        virtual ~SwgHardware(){};

        virtual std::unique_ptr<SourceHardware> Clone() override;
        
        virtual void Setup(const CalOptions &Options, 
                                    const FloatM &SourceLevel,
                                    const FloatS &RfFrequency, 
                                    const FloatS &SourceSampleRate, 
                                    FloatM1D &iArray, 
                                    FloatM1D &qArray) override;

        virtual void StartSource() override;

        virtual UnsignedS GetModuloRestriction() override;
};

class ExtAwgHardware: public SourceHardware
{
        public:
            ExtAwgHardware():SourceHardware(){};
        virtual ~ExtAwgHardware(){};

        virtual std::unique_ptr<SourceHardware> Clone() override;
        
        virtual void Setup(const CalOptions &Options, 
                                    const FloatM &SourceLevel,
                                    const FloatS &RfFrequency, 
                                    const FloatS &SourceSampleRate, 
                                    FloatM1D &iArray, 
                                    FloatM1D &qArray) override;

        virtual void StartSource() override;

        virtual UnsignedS GetModuloRestriction() override;
};

    }; //APPS
}; //UTL