// Copyright Cohu 2024
#pragma once

#include "Internal_Measurements.h"

namespace UTL
{
namespace APPS
{

class Internal_LteMeasure : public Internal_BaseMeasure
    {
        public:
        explicit Internal_LteMeasure(const std::string& measureName);
        
        InternalMeasureType getObjectType() override { return InternalMeasureType::LTE; }
        static  InternalMeasureType getClassType()  { return InternalMeasureType::LTE; }
        void InitializeDerived() override;
        void Prepare() override;
        void Display() override;
        void StartProcessing() override;
        void StartProcessing(const PinM& pin,  const FloatS& sampleRate, const FloatM1D& timeDomain) override;
        void PlotResults(const PinM &pin) override;

        double GetEnvelopeTrigFilter() override;

        friend std::ostream& operator<<(std::ostream& os, const Internal_LteMeasure& meas);

        virtual ~Internal_LteMeasure();

        // TODO(lzakrajs) should these functions be put in a "generic demod" parent class
        // benefits, code reuse between classes. downsides - another level of indirection, boilerplate, possibly performance hit
        void SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &waveformInfo);
        void EnableEVMResult(const BoolS& enableEvm);
        void SignalLoadReferenceData(const RfModulation::RfWaveformInfo &waveformInfo);
        void SignalLoadReferenceData(const FloatM1D &refArray, const FloatS &refSampleRate, const BoolS &forceReload);
        void DemodSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration);
        
        // defaults are set to make sure we get full burst and have at least as many samples as the reference array
        void DemodSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset=-10e-6, const FloatM &gateStopOffset=10e-6);

        void EnableConstellationResult(const BoolS& value);
        void EnableTimeDomainResult(const BoolS& value);

        BoolS GetDemodEnabled() const { return m_measEvm; }
        FloatM GetDemodGateStart() const { return m_demodTimeGate.startTime; }
        FloatS GetDemodGateDuration() const { return m_demodTimeGate.duration; }

        void SignalSetChannelBandwidth(const LTE_BANDWIDTH bandwidth);
        void SignalSetCyclicPrefixType(const LTE_CP_TYPE cpType);
        void SignalSetLinkDirection(const LTE_LINK_DIRECTION linkDirection);
        void SignalSetFrameType(const LTE_FRAME_STRUCTURE frameType);
        void SignalSetUplinkDownlinkConfiguration(const LTE_UD_CONFIG udConfig);

        LTE_BANDWIDTH GetSignalBandwidth() const { return m_channelBandwidth; }
        LTE_CP_TYPE GetSignalCyclicPrefixType() const { return m_cpType; }
        LTE_LINK_DIRECTION GetSignalLinkDirection() const { return m_linkDirection; }
        LTE_FRAME_STRUCTURE GetSignalFrameType() const { return m_frameType; }
        LTE_UD_CONFIG GetSignalUplinkDownlinkConfiguration() const { return m_udConfig; }

        void DemodSetSyncMode(const LTE_SYNC_MODE &syncMode);
        void DemodSetDataEqualizer(const LTE_EQ_MODE eqMode);
        void DemodSetCFOCorrection(const LTE_CFO_MODE cfoMode);
        void DemodSetEvmWindow(const LTE_EVM_WINDOW windowMode);
        void DemodSetResamplingMode(const ResamplingMode resampMode);
        void DemodSetDcOffsetCorrection(const LTE_DC_CORRECTION dcCorr);
        void EnableIqImbalanceResult(const BoolS& enableIQimbalance);

        LTE_SYNC_MODE GetDemodSyncMode() const { return m_syncMode; }
        LTE_EQ_MODE GetDemodDataEqualizer() const { return m_eqMode; }
        LTE_CFO_MODE GetDemodCFOCorrection() const { return m_cfoMode; }
        LTE_EVM_WINDOW GetDemodEvmWindow() const { return m_windowMode; }
        ResamplingMode GetDemodResamplingMode() const { return m_resampMode; }
        LTE_DC_CORRECTION GetDemodDcOffsetCorrection() const { return m_dcOffset; }
        BoolS GetDemodIqImbalanceEnabled() const  { return (m_iqImbalance == LTE_IQ_IMBALANCE_CALC::IQ_IMBALANCE_ON) ? true: false; }

        void ACLRSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration);
        void ACLRSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset=0.0, const FloatM &gateStopOffset=0.0);
        void EnableAclrEUTRAResult(const BoolS& enableEUTRA);
        void EnableAclrUTRA1Result(const BoolS& enableUTRA1);
        void EnableAclrUTRA2Result(const BoolS& enableUTRA2);

        FloatM GetACLRGateStart() const { return m_aclrTimeGate.startTime; }
        FloatS GetACLRGateDuration() const { return m_aclrTimeGate.duration; }

        BoolS ReadDataEvm(const PinM &pin, FloatM &result);

        FloatM GetRmsEvmPercent(const PinM &pin) const;
        FloatM GetRmsEvmDb(const PinM &pin) const;
        FloatM GetDataEvm(const PinM &pin)         const;
        FloatM GetIQOffset(const PinM &pin)        const;
        FloatM GetGainImbalance(const PinM &pin)   const;
        FloatM GetQuadratureError(const PinM &pin)   const;     
        FloatM GetCarrierFrequencyOffset(const PinM &pin)   const;  
        FloatM GetRmsMagError(const PinM &pin)   const;         
        FloatM GetRmsPhaseError(const PinM &pin)   const;      
        FloatM GetMaxDataEvm(const PinM &pin)   const;    
        FloatM GetMaxDataEvmLocation(const PinM &pin)   const;   
        FloatM GetRmsEvmHiWindow(const PinM &pin)   const;
        FloatM GetRmsEvmLoWindow(const PinM &pin)   const;
        FloatM GetMagErrorHiWindow(const PinM &pin)   const;
        FloatM GetMagErrorLoWindow(const PinM &pin)   const;    
        FloatM GetPhaseErrorHiWindow(const PinM &pin)   const;
        FloatM GetPhaseErrorLoWindow(const PinM &pin)   const;
        FloatM GetExecutionTime(const PinM &pin)   const;
        FloatM1D GetConstellation(const PinM &pin);
        FloatM1D GetMeasuredTimeDomain(const PinM &pin);
        FloatM GetAclrResult(const PinM &pin, const LteAclrChannelType &ChannelType, const AclrChannel &Channel);
        FloatM GetAclrResultAbs(const PinM &pin, const LteAclrChannelType &ChannelType, const AclrChannel &Channel);
        FloatM GetAclrCenterChannelPower(const PinM &pin);
        FloatM GetExecutionTime(const PinM &pin);

        private:
        ResultsStorage<LteResults> m_results;
        FloatM1D m_simData;
        boost::optional<StringS> m_waveformName;  //will be used for reference data in prepare
        
        LTE_BANDWIDTH m_channelBandwidth;
        LTE_CP_TYPE m_cpType;
        LTE_LINK_DIRECTION m_linkDirection;
        LTE_FRAME_STRUCTURE m_frameType;
        LTE_UD_CONFIG m_udConfig;
        
        
        LTE_SYNC_MODE m_syncMode;
        LTE_EQ_MODE m_eqMode;
        LTE_CFO_MODE m_cfoMode;
        LTE_EVM_WINDOW m_windowMode;
        ResamplingMode m_resampMode;
        LTE_DC_CORRECTION m_dcOffset;
        LTE_IQ_IMBALANCE_CALC m_iqImbalance;

        /////////////////////////////////////////////
        // Time Gating for the various measurements
        /////////////////////////////////////////////
        TimeGateSettings m_demodTimeGate;
        TimeGateSettings m_aclrTimeGate;

        ////////////////////////////////
        //Measurement EnableDisable
        ////////////////////////////////
        bool m_measEvm;
        bool m_measEutra;
        bool m_measUtra1;
        bool m_measUtra2;
        bool m_measUTRATDD1;
        bool m_measUTRATDD2;
        bool m_measUTRAFDD1;
        bool m_measUTRAFDD2;

        bool m_enableTime;
        bool m_enableConstellation;

        FloatS m_refSampleRate;
        FloatM1D m_refArrayCache;

        RfSupportUtility::HtmlTable<3> GetSignalDisplayTable(const StringS workspaceName) const;
        RfSupportUtility::HtmlTable<3> GetDemodDisplayTable(const StringS workspaceName) const;

        LTE_RESAMPLE_MODE ConvResampleModes(ResamplingMode mode);
        
        int LteBandwidthToTableIndex(const LTE_BANDWIDTH bandwidth);

        StringS ToString(const LTE_FRAME_STRUCTURE type) const;
        StringS ToString(const LTE_CP_TYPE type) const;
        StringS ToString(const LTE_LINK_DIRECTION direction)const; 
        StringS ToString(const LTE_UD_CONFIG udc)const;     
        void ToString(const LTE_BANDWIDTH bandwidth,StringS &bwString, StringS &unitString)const;
        StringS ToString(const LTE_SYNC_MODE& type)const;
        StringS ToString(const LTE_EQ_MODE& type)const;
        StringS ToString(const LTE_EVM_WINDOW& type)const;
        StringS ToString(const ResamplingMode& type)const;
        StringS ToString(const LTE_CFO_MODE& type)const;
        StringS ToString(const LTE_DC_CORRECTION& type)const;
        StringS ToString(const LTE_IQ_IMBALANCE_CALC& type)const;
 
        void DetermineSamplingParameters() override;

        bool ValidateSetup() override;
        
        bool isAnyMeasEnabled() override;

        void PrepareAclr();

        void PrepareDemodulation();

        void StartCalcs();

        void PrepareCalcs();
        
    };

} // namespace APPS
} // namespace UTL    