// Copyright Cohu 2023

 
//#include "TestProg.hxx"
#include <algorithm>
#include <fstream>

#include "Unison.h"
#include "UTL_ModDemodLteRfMeasurement.h"
#include "UTL_ModDemodBaseRfMeasurement.h"
#include "BaseRfMeasurementImpl.h"
#include "dev/UnisonErrors.h"
#include "UTL_ModDemodModulatedWaveformInfo.h"
#include "UTL_ModDemodLteCalc.h"
#include "MeasurementSupport.h"
#include "UTL_ModDemodHardware.h"
#include "Internal_BaseMeasure.h"
#include "Internal_LteMeasure.h"

#include "UTL_ModDemod.h"


//#include "MeasurementDriver.h"

#include "dev/UnisonDriver.h"

//#include <RunTimeData.hxx>



namespace UTL {
namespace APPS {

class LteRFMeasurement::LteRFMeasurementImpl : public BaseRfMeasurement::BaseRfMeasurementImpl
{
    public:
        explicit LteRFMeasurementImpl(const StringS &measurementIdString) 
        : BaseRfMeasurementImpl(measManager().GetObject<Internal_LteMeasure>(std::string(measurementIdString)))
        {}

        inline Internal_LteMeasure* setup() { return static_cast<Internal_LteMeasure*>(BaseRfMeasurementImpl::setup()); }
        inline Internal_LteMeasure const* setup() const { return static_cast<Internal_LteMeasure const*>(BaseRfMeasurementImpl::setup()); }

        virtual ~LteRFMeasurementImpl() = default;
        
};

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////

auto LteRFMeasurement::meas() -> LteRFMeasurementImpl* 
{ return static_cast<LteRFMeasurementImpl*>(BaseRfMeasurement::meas()); }

auto LteRFMeasurement::meas() const -> LteRFMeasurementImpl const* 
{ return static_cast<LteRFMeasurementImpl const*>(BaseRfMeasurement::meas());}

LteRFMeasurement::LteRFMeasurement(const StringS &measurementIdString)
    :BaseRfMeasurement(std::unique_ptr<LteRFMeasurementImpl>(new LteRFMeasurementImpl(measurementIdString)))
{


}

LteRFMeasurement::~LteRFMeasurement() = default;

std::ostream& operator<<(std::ostream& os, const LteRFMeasurement& LteMeasurement)
{
    return os << *LteMeasurement.meas()->setup();
}
  
void LteRFMeasurement::Print() const
{
    Profiler p(__PRETTY_FUNCTION__);

    std::cout<<*this<<std::endl;
}




///////////////////////////////////////////////////////////
//Signal Description
///////////////////////////////////////////////////////////
void LteRFMeasurement::SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &waveformInfo)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalDescribeFromWaveform(waveformInfo);
}
            
void LteRFMeasurement::SignalLoadReferenceData(const RfModulation::RfWaveformInfo &waveformInfo)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalLoadReferenceData(waveformInfo);
}

void LteRFMeasurement::SignalLoadReferenceData(const FloatM1D &refArray, const FloatS &refSampleRate, const BoolS &forceReload)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalLoadReferenceData(refArray, refSampleRate, forceReload);
}
        
void LteRFMeasurement::SignalSetChannelBandwidth(const LTE_BANDWIDTH& bandwidth)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetChannelBandwidth(bandwidth);
}

void LteRFMeasurement::SignalSetCyclicPrefixType(const LTE_CP_TYPE& cpType)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetCyclicPrefixType(cpType);
}

void LteRFMeasurement::SignalSetLinkDirection(const LTE_LINK_DIRECTION& linkDirection)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetLinkDirection(linkDirection);
}

void LteRFMeasurement::SignalSetFrameType(const LTE_FRAME_STRUCTURE& frameType)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetFrameType(frameType);
}

void LteRFMeasurement::SignalSetUplinkDownlinkConfiguration(const LTE_UD_CONFIG& udConfig)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->SignalSetUplinkDownlinkConfiguration(udConfig);
}

LTE_BANDWIDTH LteRFMeasurement::GetSignalBandwidth() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalBandwidth();
}

LTE_CP_TYPE LteRFMeasurement::GetSignalCyclicPrefixType() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalCyclicPrefixType();
}

LTE_LINK_DIRECTION LteRFMeasurement::GetSignalLinkDirection() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalLinkDirection();
}

LTE_FRAME_STRUCTURE LteRFMeasurement::GetSignalFrameType() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalFrameType();
}

LTE_UD_CONFIG LteRFMeasurement::GetSignalUplinkDownlinkConfiguration() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetSignalUplinkDownlinkConfiguration();
}
        
/////////////////////////////////
//Demodulation Configuration
/////////////////////////////////
void LteRFMeasurement::DemodSetSyncMode(const LTE_SYNC_MODE &syncMode)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetSyncMode(syncMode);
}

void LteRFMeasurement::DemodSetDataEqualizer(const LTE_EQ_MODE& eqMode)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetDataEqualizer(eqMode);
}

void LteRFMeasurement::DemodSetCFOCorrection(const LTE_CFO_MODE& cfoMode)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetCFOCorrection(cfoMode);
}

void LteRFMeasurement::DemodSetEvmWindow(const LTE_EVM_WINDOW& windowMode)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetEvmWindow(windowMode);
}

void LteRFMeasurement::DemodSetResamplingMode(const ResamplingMode& resampMode)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetResamplingMode(resampMode);
}
        
void LteRFMeasurement::DemodSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration)
{

    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetTimeGate(dataStartTime, dataDuration);
}

void LteRFMeasurement::DemodSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetTimeGate(waveformInfo);
}

void LteRFMeasurement::DemodSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetTimeGate(waveformInfo, gateStartOffset, gateStopOffset);
}

void LteRFMeasurement::DemodSetDcOffsetCorrection(const LTE_DC_CORRECTION& dcCorr)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->DemodSetDcOffsetCorrection(dcCorr);
}

FloatM LteRFMeasurement::GetDemodGateStart() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodGateStart();
}

FloatS LteRFMeasurement::GetDemodGateDuration() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodGateDuration();
}

LTE_SYNC_MODE LteRFMeasurement::GetDemodSyncMode() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodSyncMode();
}

LTE_EQ_MODE LteRFMeasurement::GetDemodDataEqualizer() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodDataEqualizer();
}

LTE_CFO_MODE LteRFMeasurement::GetDemodCFOCorrection() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodCFOCorrection();
}

LTE_EVM_WINDOW LteRFMeasurement::GetDemodEvmWindow() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodEvmWindow();
}

ResamplingMode LteRFMeasurement::GetDemodResamplingMode() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodResamplingMode();
}

LTE_DC_CORRECTION LteRFMeasurement::GetDemodDcOffsetCorrection() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodDcOffsetCorrection();
}

BoolS LteRFMeasurement::GetDemodIqImbalanceEnabled() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodIqImbalanceEnabled();
}
 
        
////////////////////////////////////
//ACLR Configuration
///////////////////////////////////
void LteRFMeasurement::ACLRSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->ACLRSetTimeGate(dataStartTime, dataDuration);
}

void LteRFMeasurement::ACLRSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->ACLRSetTimeGate(waveformInfo);
}

void LteRFMeasurement::ACLRSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->ACLRSetTimeGate(waveformInfo, gateStartOffset, gateStopOffset);
}
        

/////////////////////////////////
//Results Control
/////////////////////////////////

void LteRFMeasurement::EnableAclrEUTRAResult(const BoolS& enableEUTRA)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->EnableAclrEUTRAResult(enableEUTRA);
}

void LteRFMeasurement::EnableAclrUTRA1Result(const BoolS& enableUTRA1)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->EnableAclrUTRA1Result(enableUTRA1);
}

void LteRFMeasurement::EnableAclrUTRA2Result(const BoolS& enableUTRA2)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->EnableAclrUTRA2Result(enableUTRA2);
}

    
void LteRFMeasurement::EnableEVMResult(const BoolS& enableEvm)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->EnableEVMResult(enableEvm);
}

void LteRFMeasurement::EnableConstellationResult(const BoolS& value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->EnableConstellationResult(value);
}

void LteRFMeasurement::EnableTimeDomainResult(const BoolS& value)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->EnableTimeDomainResult(value);
}

void LteRFMeasurement::EnableIqImbalanceResult(const BoolS& enableIQimbalance)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->EnableIqImbalanceResult(enableIQimbalance);
}

FloatM LteRFMeasurement::GetACLRGateStart() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetACLRGateStart();
}

FloatS LteRFMeasurement::GetACLRGateDuration() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetACLRGateDuration();
}

BoolS LteRFMeasurement::GetDemodEnabled() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDemodEnabled();
}
///////////////////////////////
//Results Readback
//////////////////////////////

void LteRFMeasurement::PlotResults(const PinM &pin)
{
    Profiler p(__PRETTY_FUNCTION__);
    meas()->setup()->PlotResults(pin);
}

FloatM LteRFMeasurement::GetRmsEvmPercent(const PinM &pin) const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetRmsEvmPercent(pin);
}

FloatM LteRFMeasurement::GetRmsEvmDb(const PinM &pin) const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetRmsEvmDb(pin);
}

FloatM LteRFMeasurement::GetDataEvm(const PinM &pin)         const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetDataEvm(pin);
}

FloatM LteRFMeasurement::GetIQOffset(const PinM &pin)        const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetIQOffset(pin);
}

FloatM LteRFMeasurement::GetGainImbalance(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetGainImbalance(pin);
}

FloatM LteRFMeasurement::GetQuadratureError(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetQuadratureError(pin);
} 

FloatM LteRFMeasurement::GetCarrierFrequencyOffset(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetCarrierFrequencyOffset(pin);
}

FloatM LteRFMeasurement::GetRmsMagError(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetRmsMagError(pin);
}        

FloatM LteRFMeasurement::GetRmsPhaseError(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetRmsPhaseError(pin);
}   

FloatM LteRFMeasurement::GetMaxDataEvm(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetMaxDataEvm(pin);
}

FloatM LteRFMeasurement::GetMaxDataEvmLocation(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetMaxDataEvmLocation(pin);
}  

FloatM LteRFMeasurement::GetRmsEvmHiWindow(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetRmsEvmHiWindow(pin);
}

FloatM LteRFMeasurement::GetRmsEvmLoWindow(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetRmsEvmLoWindow(pin);
}

FloatM LteRFMeasurement::GetMagErrorHiWindow(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetMagErrorHiWindow(pin);
}

FloatM LteRFMeasurement::GetMagErrorLoWindow(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetMagErrorLoWindow(pin);
} 

FloatM LteRFMeasurement::GetPhaseErrorHiWindow(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetPhaseErrorHiWindow(pin);
}

FloatM LteRFMeasurement::GetPhaseErrorLoWindow(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetPhaseErrorLoWindow(pin);
}

FloatM LteRFMeasurement::GetExecutionTime(const PinM &pin)   const
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetExecutionTime(pin);
}

FloatM1D LteRFMeasurement::GetConstellation(const PinM &pin)
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetConstellation(pin);
}

FloatM1D LteRFMeasurement::GetMeasuredTimeDomain(const PinM &pin)
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetMeasuredTimeDomain(pin);
}

FloatM LteRFMeasurement::GetAclrResult(const PinM &pin, const LteAclrChannelType &ChannelType, const AclrChannel &Channel)
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetAclrResult(pin, ChannelType, Channel);
}

FloatM LteRFMeasurement::GetAclrResultAbs(const PinM &pin, const LteAclrChannelType &ChannelType, const AclrChannel &Channel)
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetAclrResultAbs(pin, ChannelType, Channel);
}
        
FloatM LteRFMeasurement::GetAclrCenterChannelPower(const PinM &pin)
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetAclrCenterChannelPower(pin);
}

FloatM LteRFMeasurement::GetExecutionTime(const PinM &pin)
{
    Profiler p(__PRETTY_FUNCTION__);
    return meas()->setup()->GetExecutionTime(pin);
}
    
    
} // namespace APPS
} // namespace UTL


