// Copyright Cohu 2023
#include <memory>

#include "UTL_ModDemodBaseRfMeasurement.h"
#include "BaseRfMeasurementImpl.h"
#include "Internal_BaseMeasure.h"

namespace UTL 
{
namespace APPS 
{

    BaseRfMeasurement::~BaseRfMeasurement() = default;

    BaseRfMeasurement::BaseRfMeasurement(std::unique_ptr<BaseRfMeasurementImpl> impl)
    : m_impl(std::move(impl))
    {
    }

    void BaseRfMeasurement::Initialize()
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->Initialize();
    }

    void BaseRfMeasurement::Display()
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->Display();
    }

    void BaseRfMeasurement::Prepare()
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->Prepare();
    }

    void BaseRfMeasurement::StartMeasurement()
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->StartMeasurement();
    }

    BoolM1D BaseRfMeasurement::WaitForCapture()
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->WaitForCapture();
    }

    void BaseRfMeasurement::StartProcessing()
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->StartProcessing();
    }

    void BaseRfMeasurement::StartProcessing(const PinM& pin,  const FloatS& sampleRate, const FloatM1D& timeDomain)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->StartProcessing(pin, sampleRate, timeDomain);
    }

    
    void BaseRfMeasurement::SetCenterFrequency(const FloatS &centerFrequencyHz)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetCenterFrequency(centerFrequencyHz);
    }
    
    void BaseRfMeasurement::SetPins(const PinML &pins)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetPins(pins);
    }
    
    void BaseRfMeasurement::SetCalibrationMode(const RF_DATA_MODE calibrationMode, const BoolS enableIFEqualization)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetCalibrationMode(calibrationMode, enableIFEqualization);
    }
    
    void BaseRfMeasurement::SetReferenceLevel(const FloatM &refLevelDbm, const RF_PERFORMANCE performanceMode)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetReferenceLevel(refLevelDbm, performanceMode);
    }

    void BaseRfMeasurement::SetReferenceLevel(const FloatM &refLevelDbm)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetReferenceLevel(refLevelDbm);
    }
    
    void BaseRfMeasurement::SetDynamicRangeEnhancement(const IntS &numAvgs)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetDynamicRangeEnhancement(numAvgs);
    }

    FloatS BaseRfMeasurement::GetCenterFrequency() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetCenterFrequency();
    }
    
    PinML BaseRfMeasurement::GetPins()            const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetPins();
    }
    
    RF_DATA_MODE BaseRfMeasurement::GetCalibrationMode() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetCalibrationMode();
    }

    BoolS BaseRfMeasurement::GetIFEqualizationEnabled()   const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetIFEqualizationEnabled();
    }

    FloatM BaseRfMeasurement::GetRefLevel()        const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetRefLevel();
    }

    RF_PERFORMANCE BaseRfMeasurement::GetPerformanceMode() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetPerformanceMode();
    }

    IntS BaseRfMeasurement::GetDynamicRangeEnhancement() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetDynamicRangeEnhancement();
    }
        
    FloatS BaseRfMeasurement::GetSignalPeriod()    const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetSignalPeriod();
    }

    //#if 0
    /////////////////////////////////////////////////////////
    //Trigger Control
    //////////////////////////////////////////////////////////
    void BaseRfMeasurement::SetTriggerMode(const MeasureTriggerMode mode)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetTriggerMode(mode);
    }

    void BaseRfMeasurement::SetSyncBusTrigger(const StringS &syncRef, const DSPTriggerEventS whichEdge, FloatS delaySeconds)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetSyncBusTrigger(syncRef, whichEdge, delaySeconds);
    }

    void BaseRfMeasurement::SetEnvelopeTrigger(const FloatS &dBmThreshold, const DSPTriggerEventS whichEdge, FloatS delaySeconds)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetEnvelopeTrigger(dBmThreshold, whichEdge, delaySeconds);
    }

    MeasureTriggerMode BaseRfMeasurement::GetTriggerMode()       const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetTriggerMode();
    }

    void BaseRfMeasurement::SignalSetPeriod(const FloatS signalPeriod)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SignalSetPeriod(signalPeriod);
    }

    void BaseRfMeasurement::SetSiteMode(const SiteContextTypeS &mode)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetSiteMode(mode);
    }

    SiteContextTypeS BaseRfMeasurement::GetSiteMode() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetSiteMode();
    }

    void BaseRfMeasurement::SetCaptureTimeout(const FloatS& timeout)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetCaptureTimeout(timeout);
    }

    FloatS BaseRfMeasurement::GetCaptureTimeout() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetCaptureTimeout();
    }

    void BaseRfMeasurement::SetDataTimeout(const FloatS& timeout)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetDataTimeout(timeout);
        
    }

    FloatS BaseRfMeasurement::GetDataTimeout() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetDataTimeout();
    }


    void BaseRfMeasurement::PowerSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->PowerSetTimeGate(dataStartTime, dataDuration);
    }

    void BaseRfMeasurement::PowerSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->PowerSetTimeGate(waveformInfo);
    }
    
    void BaseRfMeasurement::PowerSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->PowerSetTimeGate(waveformInfo, gateStartOffset, gateStopOffset);
    }
        

    void BaseRfMeasurement::EnablePowerResult(const BoolS enablePower)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->EnablePowerResult(enablePower);
    }


    void BaseRfMeasurement::EnableOverrangeResult(const BoolS enableOverrange)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->EnableOverrangeResult(enableOverrange);
    }

    FloatM BaseRfMeasurement::GetPowerGateStart() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetPowerGateStart();
    }
    
    FloatS BaseRfMeasurement::GetPowerGateDuration() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetPowerGateDuration();
    }
    
    BoolS  BaseRfMeasurement::GetPowerEnabled()     const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetPowerEnabled();
    }
    
    BoolS  BaseRfMeasurement::GetOverrangeEnabled() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetOverrangeEnabled();
    }

    FloatM BaseRfMeasurement::GetEnvelopePower(const PinM& pin)
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetEnvelopePower(pin);
    }

    void BaseRfMeasurement::Cleanup()
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->Cleanup();
    }

    void BaseRfMeasurement::Cleanup(const BoolS &DisconnectTriggers, const BoolS &TerminatePort)
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->Cleanup(DisconnectTriggers, TerminatePort);
    }
    
    void BaseRfMeasurement::EnableSpectrumOptimization(const BoolS enableSpectrumOptimization)
    {
        Profiler p(__PRETTY_FUNCTION__);
        meas()->setup()->SetSpectrumOptimization(enableSpectrumOptimization);
    }
        
    BoolS BaseRfMeasurement::GetSpectrumOptimizationEnabled() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return meas()->setup()->GetSpectrumOptimizationEnabled();
    }
} // namespace APPS
} // namespace UTL