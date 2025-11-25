// Copyright Cohu 2024
#pragma once

#include "Internal_Measurements.h"


namespace UTL
{
namespace APPS
{

 ///////////////////////////////////////////////////////////////////////////////////////////////
    // Power Measurement Class
    ///////////////////////////////////////////////////////////////////////////////////////////////

    class Internal_PowerMeasure : public Internal_BaseMeasure
    {
        public:
        explicit Internal_PowerMeasure(const std::string& measureName);
        
        InternalMeasureType getObjectType() override { return InternalMeasureType::HARMONIC; }
        static  InternalMeasureType getClassType()  { return InternalMeasureType::HARMONIC; }
        void InitializeDerived() override;
        void Prepare() override;
        void Display() override;
        void StartProcessing() override;
        void StartProcessing(const PinM& pin, const FloatS& sampleRate, const FloatM1D& timeDomain) override;
        void PlotResults(const PinM &pin) override;

        void SetHarmonicNum(const UnsignedS& harmonic);

        void SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &waveformInfo);
        void SignalDescribeFromType(RfModulation::InfoType type, const FloatM& bandwidth);
        void SignalDescribeFromType(RfModulation::InfoType type, const FloatM& bandwidth, const FloatM& centroid);

        void PrepareCalcs();
        void StartCalcs();

        FloatM GetSpectrumPower(const PinM& pin);

        friend std::ostream& operator<<(std::ostream& os, const Internal_PowerMeasure& meas);

        virtual ~Internal_PowerMeasure() = default;

        private:
        void DetermineSamplingParameters() override;
        bool ValidateSetup() override;
        bool isAnyMeasEnabled() override;

        RfSupportUtility::HtmlTable<3> GetHarmDisplayTable(const StringS workspaceName) const;

        void DetermineSamplingParameters(RfModulation::InfoType type);

        void DetermineSamplingParametersGeneric(double bandwidth, double centroid, int harm=1);
        void DetermineSamplingParametersLte(double bandwidth, double centroid, int harm=1);
        void DetermineSamplingParametersNr5g(double bandwidth, double centroid, int harm=1);

        ResultsStorage<SpectrumResults> m_results;

        double m_signalBandwidth;
        double m_signalOffset;
        
        double m_measureBandwidth;


        RfModulation::InfoType m_signalType;
        StringS m_waveformName;
        FloatM1D m_simData;
        
    };


} // namespace APPS
} // namespace UTL