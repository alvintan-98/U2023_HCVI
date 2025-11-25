#pragma once
#include <memory>

#include <UTL_ModDemod.h>

#include "MeasureHardware.h"
#include "SourceHardware.h"
#include "SignalInfo.h"

namespace UTL {
    namespace APPS {
    


class RfSubsystem
{

public:
RfSubsystem( const RfBasebandSourceS &SourceType, const PinM MeasurePin, const CalOptions Options);
~RfSubsystem();

RfSubsystem(const RfSubsystem& other);
RfSubsystem& operator=(RfSubsystem const& other);

RfSubsystem(RfSubsystem&& other) = default;
RfSubsystem& operator=(RfSubsystem&& other) = default;


void SetMeasureHardware(const PinM &measurePin);

void SetSourcePin(const PinM &SourcePin);
PinM GetSourcePin() const;

void SetSourceSplitMode(const BoolS &IsSplit);
BoolS IsSplitModeEnabled() const;

void SetAwgFilter(const FloatS &AwgFilter);
FloatS GetAwgFilter() const;

void SetMeasurePin(const PinM &MeasurePin);
PinM GetMeasurePin() const;

void SetMeasureAverages(const UnsignedS &Averages);

void DeleteWaveform();

//set source to low level, delete source and measure
//setups and source waveform
void Cleanup();

UnsignedS GetSourceModuloRestriction();

//requires valid pin, split mode and awg filter settings for hardware
FloatS SetupLoopback (    FloatM1D &iArray, 
                        FloatM1D &qArray, 
                        const SignalInfo &info,
                        int debugInfo
                    );


void MeasureLoopback(FloatM1D &timeDomain);


private:
    std::unique_ptr<MeasureHardware> m_measure;
    std::unique_ptr<SourceHardware> m_source;
    CalOptions m_options;

};



    }; //APPS
}; //UTL