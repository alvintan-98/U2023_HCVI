// Copyright Cohu 2023
#pragma once

#include "Internal_Measurements.h"

namespace UTL
{
namespace APPS
{

 class Internal_Nr5gMeasure : public Internal_BaseMeasure
    {
        public:
        explicit Internal_Nr5gMeasure(const std::string& measureName);
        
        InternalMeasureType getObjectType() override { return InternalMeasureType::NR5G; }
        static  InternalMeasureType getClassType()  { return InternalMeasureType::NR5G; }
        void    InitializeDerived() override;
        void    Prepare() override;
        void    Display() override;
        void    StartProcessing() override;
        void    StartProcessing(const PinM& pin,  const FloatS& sampleRate, const FloatM1D& timeDomain) override;
        void    PlotResults(const PinM &pin) override;
        
        double  GetEnvelopeTrigFilter() override;

        friend  std::ostream& operator<<(std::ostream& os, const Internal_Nr5gMeasure& meas);

        virtual ~Internal_Nr5gMeasure();

        // TODO(lzakrajs) should these functions be put in a "generic demod" parent class
        // benefits, code reuse between classes. downsides - another level of indirection, boilerplate, possibly performance hit
        void    SignalDescribeFromWaveform (const RfModulation::RfWaveformInfo &waveformInfo);
        void    EnableEVMResult            (const BoolS enableEvm);
        void    SignalLoadReferenceData    (const RfModulation::RfWaveformInfo &waveformInfo);
        void    SignalLoadReferenceData    (const FloatM1D &refArray, const FloatS &refSampleRate, const BoolS &forceReload);
        
        void    DemodSetTimeGate            (const FloatM &dataStartTime, const FloatS &dataDuration);
        void    DemodSetTimeGate            (const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &startReference=-10e-6, const FloatM &stopReference=10e-6);

        BoolS                       GetDemodEnabled()                       const;
        FloatM                      GetDemodGateStart()                     const;
        FloatS                      GetDemodGateDuration()                  const;

        void    SignalSetChannelBandwidth  (const NR5G_BANDWIDTH           bandwidth);
        void    SignalSetDmrsAddPos        (const IntS                     value);
        void    SignalSetDmrsConfiguration (const NR5G_DMRS_CONFIG         &value);  
        void    SignalSetDmrsDuration      (const NR5G_DMRS_DURATION       &value);
        void    SignalSetDmrsPosition      (const NR5G_DMRS_TYPEA_POS      &value);
        void    SignalSetFrequencyRange    (const NR5G_FREQ_RANGE          &value);
        void    SignalSetNumerology        (const NR5G_NUMEROLOGY          &value);
        void    SignalSetPuschMappingType  (const NR5G_PUSCH_MAPPING_TYPE  &value);
        void    SignalSetTransformPrecoding(const NR5G_TRANSFORM_PRECODING &value); 
        
        NR5G_BANDWIDTH              GetSignalChannelBandwidth()             const;
        IntS                        GetSignalDmrsAddPos()                   const;
        NR5G_DMRS_CONFIG            GetSignalDmrsConfiguration()            const;
        NR5G_DMRS_DURATION          GetSignalDmrsDuration()                 const;
        NR5G_DMRS_TYPEA_POS         GetSignalDmrsPosition()                 const;
        NR5G_FREQ_RANGE             GetSignalFrequencyRange()               const;
        NR5G_NUMEROLOGY             GetSignalNumerology()                   const;
        NR5G_PUSCH_MAPPING_TYPE     GetSignalPuschMappingType()             const;
        NR5G_TRANSFORM_PRECODING    GetSignalTransformPrecoding()           const;
        
        ///////////////////////////////
        //Demodulation Configuration
        ///////////////////////////////

        void    DemodSetDcOffsetCorrection (const NR5G_DC_CORRECTION &value);
        void    DemodSetResamplingMode     (const ResamplingMode &mode);
        void    DemodSetSyncMode           (const NR5G_SYNC_MODE &value);
        void    DemodSetDebugFlag          (const IntS &value);

        NR5G_DC_CORRECTION          GetDemodDcOffsetCorrection()            const;
        ResamplingMode              GetDemodResamplingMode()                const;
        NR5G_SYNC_MODE              GetDemodSyncMode()                      const;
        IntS                        GetDemodDebugFlag()                     const;
        

        //////////////////////////////////
        //ACLR Configuration
        /////////////////////////////////
        void    ACLRSetTimeGate    (const FloatM &dataStartTime, const FloatS &dataDuration);
        void    ACLRSetTimeGate    (const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &startReference=0.0, const FloatM &stopReference=0.0);
        FloatM                      GetACLRGateStart()                      const;
        FloatS                      GetACLRGateDuration()                   const;
        BoolS                       GetDemodAclrNrEnabled()                 const;
        BoolS                       GetDemodAclrUTRA1Enabled()              const;
        BoolS                       GetDemodAclrUTRA2Enabled()              const;
        
        ///////////////////////////////
        //Results Control
        ///////////////////////////////

        void    EnableAclrNrResult     (const BoolS &enableAclrNr);
        void    EnableAclrUTRA1Result  (const BoolS &enableAclrUTRA1);
        void    EnableAclrUTRA2Result  (const BoolS &enableAclrUTRA2);
        
        void    EnableConstellationResult(const BoolS &enableConstellationResult);
        void    EnableTimeDomainResult  (const BoolS &enableTimeDomainResult);
        
        BoolS                       GetConstellationResultEnabled()         const;
        BoolS                       GetTimeDomainResultEnabled()            const;
    
// //        //void EnableHarmonicPowerResult(const BoolS enableHarmonic);

        ///////////////////////////////
        //Results Readback
        //////////////////////////////
        FloatM                      GetDemodDataEvm      (const PinM &pin)   const;
        FloatM                      GetDemodDmrsEvm      (const PinM &pin)   const;
        FloatM                      GetDemodExecutionTime(const PinM &pin)   const;
        FloatM                      GetDemodIQOffset     (const PinM &pin)   const;
        FloatM                      GetDemodRmsEvmDb     (const PinM &pin)   const;
        FloatM                      GetDemodRmsEvmPercent(const PinM &pin)   const;
        
        FloatM1D                    GetDemodConstellation       (const PinM &pin);
        FloatM1D                    GetDemodMeasuredTimeDomain  (const PinM &pin);
        FloatM                      GetAclrResult               (const PinM &pin, const Nr5gAclrChannelType &ChannelType, const AclrChannel &Channel) ;
        FloatM                      GetAclrResultAbs            (const PinM &pin, const Nr5gAclrChannelType &ChannelType, const AclrChannel &Channel) ;
        FloatM                      GetAclrCenterChannelPower   (const PinM &pin) ;
    
        private:
        ResultsStorage<Nr5gResults> m_results;   // results stored for the measurement
        FloatM1D                m_simData;
        boost::optional<StringS>m_waveformName;  //will be used for reference data in prepare

        // from NR5GDemodConfiguration
        NR5G_BANDWIDTH          m_channelBandwidth;
        IntS                    m_dmrsAddPos;
        NR5G_DMRS_CONFIG        m_dmrsConfiguration;            
        NR5G_DMRS_DURATION      m_dmrsDuration;
        NR5G_DMRS_TYPEA_POS     m_dmrsPosition;
        NR5G_FREQ_RANGE         m_frequencyRange;
        NR5G_NUMEROLOGY         m_numerology;
        NR5G_PUSCH_MAPPING_TYPE m_puschMappingType;
        NR5G_TRANSFORM_PRECODING m_transformPrecoding; 
        
        NR5G_DC_CORRECTION      m_dcCorrection;
        ResamplingMode          m_resampleMode;
        NR5G_SYNC_MODE          m_syncMode;
        IntS                    m_debugFlag;
        
        
        
        /////////////////////////////////////////////
        // Time Gating for the various measurements
        /////////////////////////////////////////////
//        FloatM                  m_demodStartTime;
//        FloatS                  m_demodDuration;
//        
//        FloatM                  m_aclrStartTime;
//        FloatS                  m_aclrDuration;
        TimeGateSettings        m_demodTimeGate;
        TimeGateSettings        m_aclrTimeGate;

        ////////////////////////////////
        //Measurement EnableDisable
        ////////////////////////////////
        bool                    m_measEvm;
        bool                    m_measNrAclr;
        bool                    m_measUTRA1;
        bool                    m_measUTRA2;

        bool                    m_enableTimeDomain;
        bool                    m_enableConstellation;
        
        FloatS                  m_refSampleRate;
        FloatM1D                m_refArrayCache;

        
        RfSupportUtility::HtmlTable<3> GetSignalDisplayTable(const StringS workspaceName) const; // generate the tables for the Data Analysis tool.
        RfSupportUtility::HtmlTable<3> GetDemodDisplayTable(const StringS workspaceName) const;  // generate the tables for the Data Analysis tool.

        NR5G_RESAMPLE_MODE ConvResampleModes(ResamplingMode mode);
        
        int Nr5gBandwidthToTableIndex(const NR5G_BANDWIDTH bandwidth);
        
        void DetermineSamplingParameters() override;

        bool ValidateSetup() override;
        
        bool isAnyMeasEnabled() override;

        void PrepareAclr();

        void PrepareDemodulation();

        void StartCalcs();

        void PrepareCalcs();
        
        // to string functions
        StringS ToString(const NR5G_DMRS_CONFIG     value)      const;
        StringS ToString(const NR5G_DMRS_DURATION   value)      const;
        StringS ToString(const NR5G_DMRS_TYPEA_POS  value)      const; 
        StringS ToString(const NR5G_FREQ_RANGE      value)      const;     
        void    ToString(const NR5G_BANDWIDTH bandwidth,StringS &bwString, StringS &unitString)const;
        StringS ToString(const NR5G_NUMEROLOGY&     value)      const;
        StringS ToString(const NR5G_TRANSFORM_PRECODING& mode)  const;
        StringS ToString(const NR5G_PUSCH_MAPPING_TYPE& type)   const;
        StringS ToString(const NR5G_DC_CORRECTION&  mode)       const;
        StringS ToString(const ResamplingMode&      mode)       const;          //Corina:  is this right? 
        StringS ToString(const NR5G_SYNC_MODE&      mode)       const;
        

    }; // Internal_Nr5gMeasure

} // namespace APPS
} // namespace UTL    