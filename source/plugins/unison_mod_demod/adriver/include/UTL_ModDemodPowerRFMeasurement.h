#pragma once

#include <Unison.h>
#include "UTL_ModDemodBaseRfMeasurement.h"
#include "UTL_ModDemodRfWaveformInfo.h"

namespace UTL
{
namespace APPS
{

    class HarmonicRFMeasurement : public BaseRfMeasurement
    {
        public:
        
    
            explicit HarmonicRFMeasurement(const StringS &measurementIdString);
            
            virtual ~HarmonicRFMeasurement();
            HarmonicRFMeasurement(const HarmonicRFMeasurement&) = delete;
            HarmonicRFMeasurement& operator=(HarmonicRFMeasurement&) = delete;
            HarmonicRFMeasurement(HarmonicRFMeasurement&& other) = delete;
            HarmonicRFMeasurement& operator=(HarmonicRFMeasurement&& other) = delete;
        
            friend std::ostream& operator<<(std::ostream& os, const HarmonicRFMeasurement& HarmonicMeasurement);

            void Print() const;

            void PlotResults(const PinM &pin);

            void SetHarmonicNum(const UnsignedS& harmonic);

            void SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &waveformInfo);
            void SignalDescribeFromType(const RfModulation::InfoType type, const FloatM& bandwidth);
            void SignalDescribeFromType(const RfModulation::InfoType type, const FloatM& bandwidth, const FloatM& centroid);
            

            FloatM GetSpectrumPower(const PinM& pin);
    
        private:
            class HarmonicRFMeasurementImpl;
            auto meas() -> HarmonicRFMeasurementImpl*;
            auto meas() const -> HarmonicRFMeasurementImpl const*;
    };
} // namespace APPS
} // namespace UTL