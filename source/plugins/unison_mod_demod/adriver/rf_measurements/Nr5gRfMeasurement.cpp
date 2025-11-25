// Copyright Cohu 2023

 
//#include "TestProg.hxx"
#include <algorithm>
#include <fstream>

#include "Unison.h"
#include "UTL_ModDemodNr5gRfMeasurement.h"
#include "UTL_ModDemodBaseRfMeasurement.h"
#include "BaseRfMeasurementImpl.h"
#include "dev/UnisonErrors.h"
#include "UTL_ModDemodModulatedWaveformInfo.h"
#include "UTL_ModDemodNr5gCalc.h"
#include "MeasurementSupport.h"
#include "UTL_ModDemodHardware.h"
#include "Internal_BaseMeasure.h"
#include "Internal_Nr5gMeasure.h"

#include "UTL_ModDemod.h"


//#include "MeasurementDriver.h"

#include "dev/UnisonDriver.h"

//#include <RunTimeData.hxx>



namespace UTL {
namespace APPS {

//std::map<std::string, size_t> globPowerRunIdNr5g;
//std::map<std::string, FloatM> globPowerResultsNr5g;

class Nr5gRFMeasurement::Nr5gRFMeasurementImpl : public BaseRfMeasurement::BaseRfMeasurementImpl
{
    public:
        explicit Nr5gRFMeasurementImpl(const StringS &measurementIdString) 
        : BaseRfMeasurementImpl(measManager().GetObject<Internal_Nr5gMeasure>(std::string(measurementIdString)))
        {}

        inline Internal_Nr5gMeasure* setup() { return static_cast<Internal_Nr5gMeasure*>(BaseRfMeasurementImpl::setup()); }
        inline Internal_Nr5gMeasure const* setup() const { return static_cast<Internal_Nr5gMeasure const*>(BaseRfMeasurementImpl::setup()); }

        virtual ~Nr5gRFMeasurementImpl() = default;
        
};

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////


auto Nr5gRFMeasurement::meas() -> Nr5gRFMeasurementImpl* 
{ return static_cast<Nr5gRFMeasurementImpl*>(BaseRfMeasurement::meas()); }

auto Nr5gRFMeasurement::meas() const -> Nr5gRFMeasurementImpl const* 
{ return static_cast<Nr5gRFMeasurementImpl const*>(BaseRfMeasurement::meas());}

Nr5gRFMeasurement::Nr5gRFMeasurement(const StringS &measurementIdString)
    :BaseRfMeasurement(std::unique_ptr<Nr5gRFMeasurementImpl>(new Nr5gRFMeasurementImpl(measurementIdString)))
{


}

Nr5gRFMeasurement::~Nr5gRFMeasurement() = default;

std::ostream& operator<<(std::ostream& os, const Nr5gRFMeasurement& Nr5gMeasurement)
{
    return os << *Nr5gMeasurement.meas()->setup();
}
  
void Nr5gRFMeasurement::Print()
{
    Profiler p(__PRETTY_FUNCTION__);

    std::cout<<*this<<std::endl;
}

void Nr5gRFMeasurement::Display()
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->Display();
}

BoolS Nr5gRFMeasurement::GetDemodEnabled() const
{  
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodEnabled();
}

BoolS Nr5gRFMeasurement::GetAclrNrEnabled() const
{  
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodAclrNrEnabled();
}

BoolS Nr5gRFMeasurement::GetAclrUTRA1Enabled() const
{  
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodAclrUTRA1Enabled();
}

BoolS Nr5gRFMeasurement::GetAclrUTRA2Enabled() const
{  
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodAclrUTRA2Enabled();
}

///////////////////////////////////////////////////////////
//Signal Description
///////////////////////////////////////////////////////////

void Nr5gRFMeasurement::SignalDescribeFromWaveform(RfModulation::RfWaveformInfo &waveformInfo)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalDescribeFromWaveform(waveformInfo);
}

void Nr5gRFMeasurement::SignalLoadReferenceData(RfModulation::RfWaveformInfo &waveformInfo)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalLoadReferenceData(waveformInfo);
}
        
void Nr5gRFMeasurement::SignalSetChannelBandwidth(const NR5G_BANDWIDTH &bandwidth)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetChannelBandwidth(bandwidth);
}

void Nr5gRFMeasurement::SignalSetDmrsAddPos        (const IntS                     &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetDmrsAddPos(value);
}

void Nr5gRFMeasurement::SignalSetDmrsConfiguration (const NR5G_DMRS_CONFIG         &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetDmrsConfiguration(value);
}
  
void Nr5gRFMeasurement::SignalSetDmrsDuration      (const NR5G_DMRS_DURATION       &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetDmrsDuration(value);
}

void Nr5gRFMeasurement::SignalSetDmrsPosition      (const NR5G_DMRS_TYPEA_POS      &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetDmrsPosition(value);
}

void Nr5gRFMeasurement::SignalSetFrequencyRange    (const NR5G_FREQ_RANGE          &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetFrequencyRange(value);
}

void Nr5gRFMeasurement::SignalSetNumerology        (const NR5G_NUMEROLOGY          &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetNumerology(value);
}

void Nr5gRFMeasurement::SignalSetPuschMappingType  (const NR5G_PUSCH_MAPPING_TYPE  &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetPuschMappingType(value);
    
}

void Nr5gRFMeasurement::SignalSetTransformPrecoding(const NR5G_TRANSFORM_PRECODING  &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetTransformPrecoding(value);
}


NR5G_BANDWIDTH              Nr5gRFMeasurement::GetSignalChannelBandwidth()             const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalChannelBandwidth();
}

IntS                        Nr5gRFMeasurement::GetSignalDmrsAddPos()                   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalDmrsAddPos();
}

NR5G_DMRS_CONFIG            Nr5gRFMeasurement::GetSignalDmrsConfiguration()            const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalDmrsConfiguration();
}

NR5G_DMRS_DURATION          Nr5gRFMeasurement::GetSignalDmrsDuration()                 const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalDmrsDuration();
}

NR5G_DMRS_TYPEA_POS         Nr5gRFMeasurement::GetSignalDmrsPosition()                 const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalDmrsPosition();
}

NR5G_FREQ_RANGE             Nr5gRFMeasurement::GetSignalFrequencyRange()               const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalFrequencyRange();
}

NR5G_NUMEROLOGY             Nr5gRFMeasurement::GetSignalNumerology()                   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalNumerology();
}
NR5G_PUSCH_MAPPING_TYPE     Nr5gRFMeasurement::GetSignalPuschMappingType()             const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalPuschMappingType();
}

NR5G_TRANSFORM_PRECODING    Nr5gRFMeasurement::GetSignalTransformPrecoding()    const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalTransformPrecoding();
}

void Nr5gRFMeasurement::DemodSetDcOffsetCorrection (const NR5G_DC_CORRECTION &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetDcOffsetCorrection(value);
}
void Nr5gRFMeasurement::DemodSetResamplingMode     (const ResamplingMode &mode)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetResamplingMode(mode);
}
void Nr5gRFMeasurement::DemodSetSyncMode           (const NR5G_SYNC_MODE &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetSyncMode(value);
}
void Nr5gRFMeasurement::DemodSetDebugFlag          (const IntS &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetDebugFlag(value);
}

NR5G_DC_CORRECTION  Nr5gRFMeasurement::GetDemodDcOffsetCorrection()    const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodDcOffsetCorrection();
}
ResamplingMode  Nr5gRFMeasurement::GetDemodResamplingMode()        const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodResamplingMode();
}
NR5G_SYNC_MODE      Nr5gRFMeasurement::GetDemodSyncMode()              const

{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodSyncMode();
}
IntS                Nr5gRFMeasurement::GetDemodDebugFlag()             const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodDebugFlag();
}

void Nr5gRFMeasurement::DemodSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration)
{

    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetTimeGate(dataStartTime, dataDuration);
}

void Nr5gRFMeasurement::DemodSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetTimeGate(waveformInfo);
}

void Nr5gRFMeasurement::DemodSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetTimeGate(waveformInfo, gateStartOffset, gateStopOffset);
}

//////////////////////////////////
//ACLR Configuration
/////////////////////////////////
void Nr5gRFMeasurement::ACLRSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->ACLRSetTimeGate(dataStartTime, dataDuration);
}

void Nr5gRFMeasurement::ACLRSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->ACLRSetTimeGate(waveformInfo);
}

void Nr5gRFMeasurement::ACLRSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->ACLRSetTimeGate(waveformInfo, gateStartOffset, gateStopOffset);
}
    

FloatM Nr5gRFMeasurement::GetACLRGateStart() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetACLRGateStart();
}
FloatS Nr5gRFMeasurement::GetACLRGateDuration() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetACLRGateDuration();
}
        
void Nr5gRFMeasurement::EnableAclrNrResult(const BoolS &enableAclrNr)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->EnableAclrNrResult(enableAclrNr);
}

void Nr5gRFMeasurement::EnableAclrUTRA1Result(const BoolS &enableUTRA1)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->EnableAclrUTRA1Result(enableUTRA1);
}

void Nr5gRFMeasurement::EnableAclrUTRA2Result(const BoolS &enableUTRA2)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->EnableAclrUTRA2Result(enableUTRA2);
}

//////////////////////////////////////////////////////////////////////////
////////////////// NR5G results APIs /////////////////////////////////////
//////////////////////////////////////////////////////////////////////////    
void Nr5gRFMeasurement::EnableEVMResult(const BoolS &enableEvm)
{  
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->EnableEVMResult(enableEvm);
}
void Nr5gRFMeasurement::EnableConstellationResult(const BoolS &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    // if we want to just get the Constellation array, we need to enable the EVM for the constellation to be calculated.
    meas()->setup()->EnableConstellationResult(value);
}

void Nr5gRFMeasurement::EnableTimeDomainResult(const BoolS &value)
{
    Profiler p(__PRETTY_FUNCTION__);
    // if we want to just get the measured time domain array, we need to enable the EVM for the time domain to be calculated.
    meas()->setup()->EnableTimeDomainResult(value);
}
BoolS Nr5gRFMeasurement::GetConstellationResultEnabled() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetConstellationResultEnabled();
}

BoolS Nr5gRFMeasurement::GetTimeDomainResultEnabled() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetTimeDomainResultEnabled();
}

FloatM Nr5gRFMeasurement::GetDataEvm(const PinM &pin) const
{  
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodDataEvm(pin);
}
FloatM Nr5gRFMeasurement::GetDmrsEvm(const PinM &pin) const
{  
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodDmrsEvm(pin);
}

FloatM Nr5gRFMeasurement::GetExecutionTime(const PinM &pin) const
{  
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodExecutionTime(pin);
}
FloatM Nr5gRFMeasurement::GetIQOffset(const PinM &pin) const
{  
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodIQOffset(pin);
}
FloatM Nr5gRFMeasurement::GetRmsEvmDb(const PinM &pin) const
{  
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodRmsEvmDb(pin);
}
FloatM Nr5gRFMeasurement::GetRmsEvmPercent(const PinM &pin) const
{  
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodRmsEvmPercent(pin);
}

FloatM1D Nr5gRFMeasurement::GetConstellation(const PinM &pin)
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodConstellation(pin);
}

FloatM1D Nr5gRFMeasurement::GetMeasuredTimeDomain(const PinM &pin)
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodMeasuredTimeDomain(pin);
} 

FloatM Nr5gRFMeasurement::GetAclrResult(const PinM &pin, const Nr5gAclrChannelType &ChannelType, const AclrChannel &Channel) 
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetAclrResult(pin, ChannelType, Channel);
}

FloatM Nr5gRFMeasurement::GetAclrAbsResult(const PinM &pin, const Nr5gAclrChannelType &ChannelType, const AclrChannel &Channel) 
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetAclrResultAbs(pin, ChannelType, Channel);
}

FloatM Nr5gRFMeasurement::GetAclrCenterChannelPower(const PinM &pin)
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetAclrCenterChannelPower(pin);
}


void Nr5gRFMeasurement::PlotResults(const PinM &pin)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->PlotResults(pin);
}


} // namespace APPS
} // namespace UTL