// Copyright Cohu 2023
#include "UTL_ModDemodPowerRFMeasurement.h"
#include "BaseRfMeasurementImpl.h"
#include "Internal_PowerMeasure.h"

namespace UTL
{
namespace APPS
{
    class HarmonicRFMeasurement::HarmonicRFMeasurementImpl : public BaseRfMeasurement::BaseRfMeasurementImpl
    {
        public:
            explicit HarmonicRFMeasurementImpl(const StringS &measurementIdString) 
            : BaseRfMeasurementImpl(measManager().GetObject<Internal_PowerMeasure>(std::string(measurementIdString)))
            {}

            inline Internal_PowerMeasure* setup() { return static_cast<Internal_PowerMeasure*>(BaseRfMeasurementImpl::setup()); }
            inline Internal_PowerMeasure const* setup() const { return static_cast<Internal_PowerMeasure const*>(BaseRfMeasurementImpl::setup()); }

            virtual ~HarmonicRFMeasurementImpl() = default;
            
    };



    auto HarmonicRFMeasurement::meas() -> HarmonicRFMeasurementImpl* 
    { return static_cast<HarmonicRFMeasurementImpl*>(BaseRfMeasurement::meas()); }

    auto HarmonicRFMeasurement::meas() const -> HarmonicRFMeasurementImpl const* 
    { return static_cast<HarmonicRFMeasurementImpl const*>(BaseRfMeasurement::meas());}

    HarmonicRFMeasurement::~HarmonicRFMeasurement() = default;

    HarmonicRFMeasurement::HarmonicRFMeasurement(const StringS &measurementIdString)
        :BaseRfMeasurement(std::unique_ptr<HarmonicRFMeasurementImpl>(new HarmonicRFMeasurementImpl(measurementIdString)))
    {


    }

    void HarmonicRFMeasurement::PlotResults(const PinM &pin)
    {
        meas()->setup()->PlotResults(pin);
    }

    std::ostream& operator<<(std::ostream& os, const HarmonicRFMeasurement& PowerMeasurement)
    {
        return os << *PowerMeasurement.meas()->setup();
    }

    void HarmonicRFMeasurement::Print() const
    {
        std::cout << *this << std::endl;
    }

    void HarmonicRFMeasurement::SetHarmonicNum(const UnsignedS& harmonic)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetHarmonicNum(harmonic);
    }

    void HarmonicRFMeasurement::SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &waveformInfo)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SignalDescribeFromWaveform(waveformInfo);
    }

    void HarmonicRFMeasurement::SignalDescribeFromType(RfModulation::InfoType type, const FloatM& bandwidth)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SignalDescribeFromType(type, bandwidth);
    }

    void HarmonicRFMeasurement::SignalDescribeFromType(RfModulation::InfoType type, const FloatM& bandwidth, const FloatM& centroid)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SignalDescribeFromType(type, bandwidth, centroid);
    }

    FloatM HarmonicRFMeasurement::GetSpectrumPower(const PinM& pin)
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetSpectrumPower(pin);
    }
} // namespace APPS
} // namespace UTL