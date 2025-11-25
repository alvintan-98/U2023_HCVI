// Copyright Cohu 2023
#pragma once

#include <string>
#include <iostream>
#include <map>

#include <Unison.h>
#include <UTL_ModDemodEnums.h>
#include <UTL_ModDemodRfWaveformInfo.h>
#include "MeasurementSupport.h"
#include "UTL_ModDemodHardware.h"

namespace UTL
{
namespace APPS
{
    constexpr double DEFAULT_FLOAT = -999;

    enum class InternalMeasureType
    {
        LTE,
        NR5G,
        HARMONIC
    };

    enum class OVERWRITE
    {
        FORCE, // set variable every time
        TRY // previously set value takes precedence over current write attempt
    };

    struct TimeGateSettings
    {
        // settings from user
        FloatM startTime;
        FloatS duration;
        bool setupFromUser; // used during prepare to auto set if user has not specified

        TimeGateSettings() :
        startTime(0.0),
        duration(0.0),
        setupFromUser(false)
        {}

        int SetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration, OVERWRITE type)
        {
            if(setupFromUser && (type == OVERWRITE::TRY))
            {
                return 0;
            }

            if(dataStartTime < 0 || dataDuration < 0)
            {
                startTime = 0.0;
                duration = 0.0;

                return -1;
            }

            startTime = dataStartTime;
            duration = dataDuration;

            if(type == OVERWRITE::FORCE)
            {
                setupFromUser = true;
            }

            return 0;
        }

        int SetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &startReference, const FloatM &stopReference)
        {
            FloatM1D burstStartSample = waveformInfo.GetBurstStartMarker();
            FloatM1D burstStopSample = waveformInfo.GetBurstStopMarker();

            // this catches older waveforms that don't have burst information
            if(burstStartSample.GetSize() < 1 || burstStopSample.GetSize() < 1)
            {
                startTime = 0.0;
                duration = 0.0;

                return -1;
            }
            // convert samples to seconds
            startTime = waveformInfo.GetBurstStartMarker()[0] / waveformInfo.GetSampleRate() + startReference;
            FloatM stopTime = waveformInfo.GetBurstStopMarker()[0] / waveformInfo.GetSampleRate() + stopReference;
            
            const auto period = waveformInfo.GetPeriod();
            double maxDuration = 0.0;
            for(SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                // constrain the start times to within the capture period
                if(startTime[*it] < 0.0) { startTime[*it] = 0.0; }
                if(startTime[*it] > period) { startTime[*it] = period[*it]; }

                if(stopTime[*it] < 0.0) { stopTime[*it] = 0.0; }
                if(stopTime[*it] > period) { stopTime[*it] = period[*it]; }
                
                auto durationS = stopTime[*it] - startTime[*it];
                // find the longest duration that is not longer than the capture period (minimum will be 0)
                if(durationS > period[*it]) { durationS = period[*it]; }
                if(durationS > maxDuration)
                {
                    maxDuration = durationS;
                }
            }

            duration = maxDuration;
            setupFromUser = true;

            return 0;
        }

        IntM computeStartSample(const FloatS& sampleRate, const IntS& decimation=1)
        {
            return MATH.Round(startTime * sampleRate) / decimation;
        }

        IntS computeTotalSamples(const FloatS& sampleRate, const IntS& decimation=1)
        {
            return MATH.Round(duration*sampleRate) / decimation;
        }

    };

    class Internal_BaseMeasure
    {
        public:
        explicit Internal_BaseMeasure(const std::string& measureName);

        virtual ~Internal_BaseMeasure() = default;

        virtual InternalMeasureType getObjectType() = 0;

        virtual StringS GetName() { return m_measurementId; }
        
        virtual void Initialize() final;
        virtual void InitializeDerived() = 0;

        virtual void Prepare() = 0;
        virtual void Display();

        friend std::ostream& operator<<(std::ostream& os, const Internal_BaseMeasure& meas);

        virtual void StartProcessing() = 0;
        virtual void StartProcessing(const PinM& pin,  const FloatS& sampleRate, const FloatM1D& timeDomain) = 0;
        virtual void StartMeasurement();
        virtual BoolM1D WaitForCapture();
        virtual void SetCenterFrequency(const FloatS &centerFrequencyHz);
        virtual void SetPins(const PinML &pins);
        virtual void SetCalibrationMode(const RF_DATA_MODE& calibrationMode, const BoolS& enableIFEqualization);
        virtual void SetReferenceLevel(const FloatM &refLevelDbm, const RF_PERFORMANCE& performanceMode);
        virtual void SetReferenceLevel(const FloatM &refLevelDbm);
        virtual void SetDynamicRangeEnhancement(const IntS &numAvgs);
        virtual void SignalSetPeriod(const FloatS& signalPeriod);
        virtual void SetSiteMode(const SiteContextTypeS &mode) { m_siteMode = mode; }
        virtual void SetCaptureTimeout(const FloatS& timeout) { m_timeout = timeout; }
        virtual void SetDataTimeout(const FloatS& timeout) { m_dataTimeout = timeout; }
        virtual void SetSpectrumOptimization(const BoolS& enableSpectrumOptimization) { m_enableSpecOptimization = enableSpectrumOptimization; }

        virtual FloatS         GetCenterFrequency() const { return m_centerFrequency; }
        virtual PinML          GetPins()            const { return m_Pins; }
        virtual RF_DATA_MODE   GetCalibrationMode() const { return m_calibrationMode; }
        virtual BoolS          GetIFEqualizationEnabled()   const { return m_enableFIR; }
        virtual FloatM         GetRefLevel()        const { return m_refLevel; }
        virtual RF_PERFORMANCE GetPerformanceMode() const { return m_performanceMode; }
        virtual IntS           GetDynamicRangeEnhancement() const { return m_NumAvgsUTP; }
        virtual FloatS         GetSignalPeriod()    const { return m_signalPeriod; }
        virtual SiteContextTypeS GetSiteMode() const { return m_siteMode; }
        virtual FloatS          GetCaptureTimeout() const;
        virtual FloatS         GetDataTimeout()     const { return m_dataTimeout;}
        virtual BoolS           GetSpectrumOptimizationEnabled() const {return m_enableSpecOptimization; }
        

        /////////////////////////////////////////////////////////
        //Trigger Control
        //////////////////////////////////////////////////////////
        virtual void SetTriggerMode(const MeasureTriggerMode mode);

        virtual void SetSyncBusTrigger(const StringS &syncRef, const DSPTriggerEventS& whichEdge, FloatS& delaySeconds);
        virtual void SetEnvelopeTrigger(const FloatS &dBmThreshold, const DSPTriggerEventS& whichEdge, FloatS& delaySeconds);

        virtual void PowerSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration);
        virtual void PowerSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset=0.0, const FloatM &gateStopOffset=0.0);

        virtual MeasureTriggerMode GetTriggerMode()       const { return m_triggerMode; }
        virtual FloatM             GetPowerGateStart() const { return m_powerTimeGate.startTime; }
        virtual FloatS             GetPowerGateDuration() const { return m_powerTimeGate.duration; }

        virtual void EnablePowerResult(const BoolS& enablePower);
        virtual void EnableOverrangeResult(const BoolS& enableOverrange);
        virtual FloatM GetEnvelopePower(const PinM& pin);

        virtual BoolS GetPowerEnabled()     const { return m_measPower; }
        virtual BoolS GetOverrangeEnabled() const { return m_checkOverrange; }
        
        
        
        
        virtual void PlotResults(const PinM &pin) = 0;

        virtual void Cleanup(const BoolS &DisconnectTriggers=true, const BoolS &TerminatePort=true);

        protected:
        virtual double GetEnvelopeTrigFilter() { return (m_sampleRate ==0) ? 0 : 1.0/static_cast<double>(m_sampleRate); }
        virtual void PreparePower();
        virtual void PrepareHardware();
        virtual void CheckOverrange();
        virtual void StartProcessingPower();
        RfSupportUtility::HtmlTable<3> GetGeneralDisplayTable(const StringS& workspaceName) const;
        RfSupportUtility::HtmlTable<3> GetDspDisplayTable(const StringS& workspaceName) const;
        virtual bool ValidateSetup() = 0;
        virtual void DetermineSamplingParameters() = 0;
        virtual bool isAnyMeasEnabled() = 0;

        enum class MEASURE_STATE{INIT, NEEDS_PREPARE, PREPARED, STARTED, DONE, PROCESSING};

        StringS m_measurementId;
        FloatM m_deviceSerialNum;
        //FloatM1D m_powerResults;
        std::map<std::string, FloatM> m_powerResults;
        FloatS m_centerFrequency;
        PinML m_Pins;    
        FloatM m_refLevel;
        RF_PERFORMANCE m_performanceMode;
        RF_DATA_MODE m_calibrationMode;
        BoolS m_enableFIR;
        
        IntS m_NumAvgsUTP;
        MeasureTriggerMode m_triggerMode;
        StringS m_syncRef;    
        DSPTriggerEventS m_triggerEdge;
        FloatS m_triggerDelaySeconds;
        FloatS m_triggerdBmThreshold;
             
        FloatS m_signalPeriod;
        SiteContextTypeS m_siteMode;
        FloatS m_timeout;
        FloatS m_dataTimeout;

        TimeGateSettings m_powerTimeGate;
        bool    m_measPower;

        double m_sampleRate;
        int    m_decimation;
        double m_converterRate;
        int    m_numSamples;
        int    m_powerDecimation; //Additional decimation for Envelope power;

        double m_measureFrequency;
        int m_harmonicNum;

        FloatM m_simPower;
        MEASURE_STATE m_state;
        bool m_checkOverrange;
        bool m_enableSpecOptimization;
        
    };

    AccessManager<Internal_BaseMeasure>& measManager(); 

} // namespace APPS
} // namespace UTL