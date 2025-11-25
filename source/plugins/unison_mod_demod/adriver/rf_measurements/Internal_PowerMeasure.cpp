// Copyright Cohu 2024
#include "Internal_PowerMeasure.h"

#include <algorithm>
#include <map>
#include <vector>

#include <boost/optional.hpp>

#include <Unison.h>
#include "UTL_ModDemodLteCalc.h"
#include "UTL_ModDemodLteResults.h"
#include "MeasurementSupport.h"
#include "dev/UnisonErrors.h"
#include "UTL_ModDemod.h"


constexpr bool MEAS_DEBUG_TAGS = false;
const char* HARMONIC_CALC_TAG = "Harm";
const char* HARMONIC_POW_TAG = "harm_pow";

namespace UTL
{
namespace APPS
{

    
    ///////////////////////////////////////////////////////////////////////////////////////////////
    // Power Measurement Functions
    ///////////////////////////////////////////////////////////////////////////////////////////////

    Internal_PowerMeasure::Internal_PowerMeasure(const std::string& measureName)
    : Internal_BaseMeasure(measureName),
      m_results(),
      m_signalBandwidth(0.0),
      m_signalOffset(0.0),
      m_measureBandwidth(0.0),
      m_signalType(RfModulation::InfoType::BASIC),
      m_simData()
    {
    }

    void Internal_PowerMeasure::InitializeDerived()
    {
        m_results = ResultsStorage<SpectrumResults>();
        m_signalBandwidth = 0.0;
        m_signalOffset = 0.0;
        m_measureBandwidth = 0.0;
        m_signalType = RfModulation::InfoType::BASIC;
        m_simData.Clear();
    }

    void Internal_PowerMeasure::SetHarmonicNum(const UnsignedS& harmonic)
    {
        m_harmonicNum = harmonic;
    }

    void Internal_PowerMeasure::SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &waveformInfo)
    {
        // TODO(lzakrajs) fill in all the other types
        m_signalType = waveformInfo.GetWaveformInfo();

        m_signalOffset = waveformInfo.GetCentroid()[*ActiveSites.Begin()];
        m_signalBandwidth = waveformInfo.GetBandwidth()[*ActiveSites.Begin()];
        m_signalPeriod = waveformInfo.GetPeriod()[*ActiveSites.Begin()];

        const double bwUncertainty = waveformInfo.GetSampleRate()/waveformInfo.GetSamples();
        m_signalBandwidth += bwUncertainty;
    }

    void Internal_PowerMeasure::SignalDescribeFromType(RfModulation::InfoType type, const FloatM& bandwidth)
    {
        SignalDescribeFromType(type, bandwidth, 0.0);
    }

    void Internal_PowerMeasure::SignalDescribeFromType(RfModulation::InfoType type, const FloatM& bandwidth, const FloatM& centroid)
    {
        m_signalType = type;
        m_signalBandwidth = bandwidth[*ActiveSites.Begin()];
        m_signalOffset = centroid[*ActiveSites.Begin()];
    }
        
    void Internal_PowerMeasure::Prepare()
    {
        // order is important here!
        // power time gate may be set in the preparePower
        // which is needed for the spectrum calc
        DetermineSamplingParameters();
        const auto valid = ValidateSetup();
        if(!valid)
            return;
        PreparePower();
        PrepareCalcs(); 
        PrepareHardware();

        RfSupportUtility::CreateSimData(m_sampleRate,m_signalPeriod,m_simData, m_simPower);
        m_state = MEASURE_STATE::PREPARED;
    }
    
    void Internal_PowerMeasure::Display()
    {
        StringS workspaceName = "RFMeasurement: "+ m_measurementId;
        GetGeneralDisplayTable(workspaceName).Display();
        GetDspDisplayTable(workspaceName).Display();  
        GetHarmDisplayTable(workspaceName).Display();
    }

    void Internal_PowerMeasure::PrepareCalcs()
    {
        const StringS name = m_measurementId + HARMONIC_CALC_TAG;
        for(PinMLIter iter = m_Pins.Begin();!iter.End();++iter)
        {
            SpectrumCalc harm(name, *iter);
            harm.SpectrumEnable(true); // don't think there is a reason to turn it off?

            harm.ComplexSetup(m_powerTimeGate.computeTotalSamples(m_sampleRate), m_sampleRate, 10000, m_measureFrequency);
            harm.SetupBandMeasure(HARMONIC_POW_TAG, m_measureFrequency, m_measureBandwidth);
            harm.SetOffsetSamples(MATH.Round(m_powerTimeGate.computeStartSample(m_sampleRate)));
        }

        m_results.StoreResults(name, m_Pins);
        if (GetDataTimeout()>0)     // if the user set a data time out for the results, we set it
        {
            for(PinMLIter iter = m_Pins.Begin();!iter.End();++iter)
            {
                auto ptr = m_results.get(*iter);
                ptr->SetDataTimeOut(GetDataTimeout());
            }
        }
    }

    void Internal_PowerMeasure::StartCalcs()
    {

        // TODO(jkondel): This can be improved by re-implemeing the StartCalcs with a PinML interface
        for (PinMLIter iter = m_Pins.Begin(); !iter.End(); ++iter)
        {
            SpectrumCalc calcObj(m_measurementId + HARMONIC_CALC_TAG, *iter);

            VSA.HW.StartCalcs(calcObj, m_calibrationMode, m_simData);
        }
        
    }

    void Internal_PowerMeasure::StartProcessing()
    {
        if(m_state == MEASURE_STATE::STARTED)
        {
            m_state = MEASURE_STATE::DONE;
            BoolM1D captureTimeout = RF.Wait(m_Pins);

            // If user calls WaitForCapture they can retrieve and handle timeouts without error. 
            // Otherwise we can assume they are not expecting a timeout so we can throw an error if we catch it internally
            if (captureTimeout.AnyEqual(true))
            {
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "HarmonicRFMeasurement::StartProcessing:: Measurement Timed Out!", UTL_VOID, NO_SITES, m_measurementId, __FILE__, __LINE__);
            }
            
        }
        if(m_state != MEASURE_STATE::DONE)
        {
                UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "HarmonicRFMeasurement::StartProcessing::ERROR::The capture has not been started. Please be sure to call StartMeasurement before calling StartProcessing", UTL_VOID, NO_SITES, m_measurementId,  __FILE__, __LINE__);
        }
        
        m_state = MEASURE_STATE::PROCESSING;
    
        CheckOverrange();
        StartCalcs();
        StartProcessingPower();
    }

    void Internal_PowerMeasure::PlotResults(const PinM &pin)
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return;
        
        return ptr->Plot();
    }

    std::ostream& operator<<(std::ostream& os, const Internal_PowerMeasure& meas)
    {
        StringS workspaceName = "RFMeasurement: "+ meas.m_measurementId;
        os << meas.GetGeneralDisplayTable(workspaceName);
        os << meas.GetDspDisplayTable(workspaceName);  
        os << meas.GetHarmDisplayTable(workspaceName);

        return os;
    }

    RfSupportUtility::HtmlTable<3> Internal_PowerMeasure::GetHarmDisplayTable(const StringS workspaceName) const
    {
        RfSupportUtility::HtmlTable<3> table(workspaceName, "Harmonic", "Harmonic Settings", {"", "Value", "Unit"});
        table.AddRow({"Fundamental Frequency", CONV.FloatToString(m_centerFrequency*1e-6), "MHz"});
        table.AddRow({"Fundamental Bandwidth", CONV.FloatToString(m_signalBandwidth*1e-6), "MHz"});
        table.AddRow({"Signal Offset", CONV.FloatToString(m_signalOffset*1e-6), "MHz"});
        table.AddRow({"Harmonic", CONV.IntToString(m_harmonicNum), ""});
        table.AddRow({"Measure Frequency", CONV.FloatToString((m_measureFrequency*m_harmonicNum)*1e-6), "MHz"});
        table.AddRow({"Measure Bandwidth", CONV.FloatToString(m_measureBandwidth*1e-6), "MHz"});
        

        return table;
    }

    void Internal_PowerMeasure::DetermineSamplingParameters()
    {
        switch (m_signalType)
        {
        case RfModulation::InfoType::LTE:
            DetermineSamplingParametersLte(m_signalBandwidth, m_signalOffset, m_harmonicNum);
            break;
        
        case RfModulation::InfoType::NR5G:
            DetermineSamplingParametersNr5g(m_signalBandwidth, m_signalOffset, m_harmonicNum);
            break;
        
        default:
            DetermineSamplingParametersGeneric(m_signalBandwidth, m_signalOffset, m_harmonicNum);
            break;
        }
    }

    void Internal_PowerMeasure::DetermineSamplingParametersLte(double bandwidth, double centroid, int harm)
    {
        // use half of rb bandwidth so we can snap to the middle of odd or even
        // numbers of rb allocations, if odd centroid will be in the middle of an rb, 
        // if even centroid will be in between 2 rbs
        const int rbGridNum = round(abs(centroid)/90e3);
        centroid = (centroid > 0.0) ? rbGridNum * 90e3 : -rbGridNum * 90e3;
        m_measureFrequency = m_centerFrequency + centroid;
        
        RfMeasureConstants::LteChannelBandwidth chanBw = RfMeasureConstants::LteChannelBandwidth::MHz1p4; // set the min at 1.4 MHz
        if(bandwidth > 1.4e6) { chanBw = RfMeasureConstants::LteChannelBandwidth::MHz3; }
        if(bandwidth > 3e6) { chanBw = RfMeasureConstants::LteChannelBandwidth::MHz5; }
        if(bandwidth > 5e6) { chanBw = RfMeasureConstants::LteChannelBandwidth::MHz10; }
        if(bandwidth > 10e6) { chanBw = RfMeasureConstants::LteChannelBandwidth::MHz15; }
        if(bandwidth > 15e6) { chanBw = RfMeasureConstants::LteChannelBandwidth::MHz20; }

        const int harmIndex(m_harmonicNum - 1);
        const int chanIndex(static_cast<int>(chanBw));
        m_decimation = RfMeasureConstants::LtePowMsrDecimation1966p08[harmIndex][chanIndex];
        m_converterRate = RfMeasureConstants::LTE_CONV_CLK_WDSP;
        m_sampleRate = m_converterRate / m_decimation;
        m_numSamples = static_cast<int>(round(m_signalPeriod * m_sampleRate));

        m_measureBandwidth = RfMeasureConstants::LteBandwidths[chanIndex]*harm;
    }
    
    void Internal_PowerMeasure::DetermineSamplingParametersNr5g(double bandwidth, double centroid, int harm)
    {
        // use half of rb bandwidth so we can snap to the middle of odd or even
        // numbers of rb allocations, if odd centroid will be in the middle of an rb, 
        // if even centroid will be in between 2 rbs
        double halfRbLength;
        const int rbGridNum = round(abs(centroid)/90e3);
        centroid = (centroid > 0.0) ? rbGridNum * 90e3 : -rbGridNum * 90e3;
        m_measureFrequency = m_centerFrequency + centroid;
        
        RfMeasureConstants:: Nr5GFR1ChannelBandwidth chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz5; // set the min at 5MHz
        if (bandwidth > 5e6)    {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz10; };
        if (bandwidth > 10e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz15; };
        if (bandwidth > 15e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz20; };
        if (bandwidth > 20e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz25; };
        if (bandwidth > 25e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz30; };
        if (bandwidth > 30e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz35; };
        if (bandwidth > 35e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz40; };
        if (bandwidth > 40e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz45; };
        if (bandwidth > 45e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz50; };
        if (bandwidth > 50e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz60; };
        if (bandwidth > 60e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz70; };
        if (bandwidth > 70e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz80; };
        if (bandwidth > 80e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz90; };
        if (bandwidth > 90e6)   {chanBw = RfMeasureConstants::Nr5GFR1ChannelBandwidth::MHz100; };

        const int harmIndex(m_harmonicNum - 1);
        const int chanIndex(static_cast<int>(chanBw));
        m_decimation = RfMeasureConstants::Nr5GFR1Decimation1966p08[harmIndex][chanIndex];
        m_converterRate = RfMeasureConstants::NR5G_CONV_CLK_WDSP;
        m_sampleRate = m_converterRate / m_decimation;
        m_numSamples = static_cast<int>(round(m_signalPeriod * m_sampleRate));

        m_measureBandwidth = RfMeasureConstants::Nr5gFr1Bandwidths[chanIndex]*harm;
    }

    void Internal_PowerMeasure::DetermineSamplingParametersGeneric(double bandwidth, double centroid, int harm)
    {
        m_converterRate = RfMeasureConstants::DEFAULT_CONV_CLK_WDSP;
        const int harmIndex(harm - 1);

        const auto rateIndex = RfSupportUtility::GetValidSampleRate(bandwidth, RfMeasureConstants::GenericPowSampleRatesWdsp);
        if(rateIndex)
            m_decimation = RfMeasureConstants::GenericPowDecimationWdsp[harmIndex][*rateIndex];
        else
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "HarmonicRFMeasurement::ValidateSetup::Error::Could not find a sample rate to measure the requested bandwidth!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);

        m_sampleRate = m_converterRate / m_decimation;
        m_numSamples = static_cast<int>(round(m_signalPeriod * m_sampleRate));
        m_measureBandwidth = bandwidth * harm;
        m_measureFrequency = m_centerFrequency + centroid;;
    }

    bool Internal_PowerMeasure::ValidateSetup()
    {
        int status = true;
        if(m_Pins == UTL_VOID)
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "HarmonicRFMeasurement::ValidateSetup::Error::The pins have not been set!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);

            status = false;
        }

        if(m_signalPeriod == 0)
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "HarmonicRFMeasurement::ValidateSetup::Error::Capture Period cannot be 0!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);

            status = false;
        }

        if((m_harmonicNum < 1 || m_harmonicNum > 5))
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "HarmonicRFMeasurement::ValidateSetup::Error::Power number requested is not supported!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
            status = false;
        }

        return status;
    }

    void Internal_PowerMeasure::StartProcessing(const PinM& pin, const FloatS& sampleRate, const FloatM1D& timeDomain)
    {
        m_state = MEASURE_STATE::PROCESSING;

        FloatM1D localTimeDomain = timeDomain;

        if(sampleRate != m_sampleRate)
        {
            Channelizer myChan(sampleRate, true, 0.0);
            myChan.AddChannel(0.0, m_sampleRate, m_sampleRate);
            myChan.Channelize(localTimeDomain);
            myChan.RetrieveTimeDomain(0, localTimeDomain);
            localTimeDomain/=localTimeDomain.GetSize();
        }

        const StringS name = m_measurementId + HARMONIC_CALC_TAG;
        SpectrumCalc calcObj(name, pin);
        VSA.HW.StartCalcs(calcObj, timeDomain, m_sampleRate, true);
    }

    FloatM Internal_PowerMeasure::GetSpectrumPower(const PinM& pin)
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
           return DEFAULT_FLOAT;

        return ptr->GetBandPower(HARMONIC_POW_TAG);
    }
    
    bool Internal_PowerMeasure::isAnyMeasEnabled()
    {
        return true;
    }
    

    
} // namespace APPS
} // namespace UTL
