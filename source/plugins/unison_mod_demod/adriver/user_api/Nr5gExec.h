#pragma once

#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
#include "data_buffer/DataBuffer.h"
#include "../include/UTL_ModDemod5GNR.h"
#include "NR5GDemodDsp.h"
#include "FftwImpl.h"

#include "CalcManager.h"
#include "GenericCalcBuffered.h"
#include "math.h"


namespace UTL {
    namespace APPS {
    
    class Nr5gExec : public GenericCalcBuffered
    {
        public:
        
        enum NR5G_EVM_SCALAR_RESULTS{
                     NR5G_RMS_EVM_PCT= 0,// EVM in percentage 
                     NR5G_RMS_EVM_DB,   // EVM in DB
                     NR5G_DATA_EVM,     // EVM of the data
                     NR5G_DMRS_EVM,     // DMRS EVM
                     NR5G_IQ_OFFSET_DB, // the IQ Offset
                     NR5G_EXEC_TIME,    
                     NR5G_RESULT_MAX};  // MAX number of results
        
        enum NR5G_DEMOD_ERRORS{
                       DEMOD_OK= 0// Demodulator finished without errors!  
                     , DEMOD_ERROR_BAD_ALLOC
                     , DEMOD_BAD_PARAMETER
                     , DEMOD_BAD_ARRAY_SIZE
                     , DEMOD_GENERIC_PROBLEM
                     , DEMOD_NOT_ENABLED
                     , DEMOD_TIMED_OUT
                     , DEMOD_UPSAMPLE_NOT_SUPPORTED
                     , DEMOD_UPSAMPLE_FRAC_ARY_SZ
                     , DEMOD_ERRORS_MAX};  // MAX number of errors
        
        Nr5gExec(std::string calcIdString, const PinM &MeasurePin);
        virtual ~Nr5gExec(){};
        
        Nr5gExec(const Nr5gExec&) = delete;
        Nr5gExec& operator=(Nr5gExec&) = delete;
        Nr5gExec(Nr5gExec&& other) = delete;
        
        Nr5gExec& operator=(Nr5gExec&& a) = delete;
        
        void SetChannelBandwidth    (const NR5G_BANDWIDTH  value)   ;
        void SetDebug               (const int value)               ;
        void SetDemodSyncMode       (const NR5G_SYNC_MODE value)    ;
        void SetDmrsAddPos          (const int value)               ;
        void SetDmrsConfiguration   (const NR5G_DMRS_CONFIG value)  ;            
        void SetDmrsDuration        (const NR5G_DMRS_DURATION value);
        void SetDmrsPosition        (const NR5G_DMRS_TYPEA_POS value);
        void SetEnableConstellation (const bool value)              ;
        void SetEnableDcOffsetCorrection(const bool value)          ;
        void SetFrequencyRange      (const NR5G_FREQ_RANGE value)   ;
        void SetNumerology          (const NR5G_NUMEROLOGY value)   ;
        void SetPuschMappingType    (const NR5G_PUSCH_MAPPING_TYPE value);
        void SetRefSampleRate       (const double value)            ;
        void SetRefArrayHash        (const UnsignedM refArrayHash)  ;
        void SetSaveAnalyzedTimeDomain(const bool value)            ;
        void SetTransformPrecodingEnabled(const bool value)         ; 
        void SetEnableEvmResults    (const bool value)              ;
        void SetEnablePrecompute    (const bool value)              ;
        void DemodSetExpectedNumComplexSamples(const unsigned expectedNumComplexSamples);
        void SetEnableAclrNr        (bool enable)                   ;
        void SetEnableAclrUTRA1     (bool enable)                   ;
        void SetEnableAclrUTRA2     (bool enable)                   ;
        void SetEnableDemodResampler(const bool value)              ;
        void SetResampleMode        (const NR5G_RESAMPLE_MODE value);
        void SetOriginalRefSampleRate(const double value);
        // SETS for the ACLR measurements
        void SetAclrSampleRate      (const double value);
        void SetAclrNumberOfSamples (const double value);
        void SetAclrCenterFreq      (const double value);
        void SetAclrOverlap         (const double value); 
        void SetAclrRBW             (const double value);
        void SetAclrUsedRBW         (const double value);  
       
        
        // Gets for the Nr5GExec variables
        NR5G_BANDWIDTH      GetChannelBandwidth() const         ;
        int                 GetDebugFlag() const                ;
        NR5G_SYNC_MODE      GetDemodSyncMode() const            ;
        int                 GetDmrsAddPos() const               ;
        NR5G_DMRS_CONFIG    GetDmrsConfiguration() const        ;
        NR5G_DMRS_DURATION  GetDmrsDuration() const             ;
        NR5G_DMRS_TYPEA_POS GetDmrsPosition() const             ;
        bool                GetEnableConstellation() const      ;        
        bool                GetEnableDcOffsetCorrection() const ;
        bool                GetEnableEvmResults() const         ;
        bool                GetEnablePrecompute() const         ;
        NR5G_FREQ_RANGE     GetFrequencyRange() const           ;
        NR5G_NUMEROLOGY     GetNumerology() const               ;
        NR5G_PUSCH_MAPPING_TYPE GetPuschMappingType() const     ;
        double              GetRefSampleRate() const            ;
        UnsignedM           GetRefArrayHash() const             ;
        NR5G_RESAMPLE_MODE  GetResampleMode() const             ;
        bool                GetSaveAnalyzedTimeDomain() const   ;
        bool                GetTransformPrecodingEnabled() const; 
        bool                GetEnableDemodResampler() const     ;
        double              GetOriginalRefSampleRate() const    ;
        // GETS related to the buffer name
        std::string         GetDemodStatusBuffName() const;
        std::string         GetEvmResultsBuffName() const;
        std::string         GetExecName() const;
        std::string         GetReferenceBuffName() const;
        std::string         GetRefPrecomputeBuffName() const;
        std::string         GetConstellationResultBuffName() const;
        std::string         GetAnalyzedTimedomainDataBuffName() const;
        std::string         GetOriginalReferenceBuffName()              const;                
        std::string         GetOriginalReferencePrecomputeBuffName()    const;     
        std::string         GetDataEvmVsSymbolBuffName() const;        
        std::string         GetDataEvmVsSlotBuffName() const;
        std::string         GetDmrsEvmVsSymbolBuffName() const;
        std::string         GetDmrsEvmVsSlotBuffName() const; 
        
        unsigned            DemodGetExpectedNumComplexSamples() const;
        bool                GetEnableAclrAny()      const;
        bool                GetEnableAclrNr()       const;
        bool                GetEnableAclrUTRA1()    const;
        bool                GetEnableAclrUTRA2()    const;
        // Converters for the specific DSP values needed for the demodulator
        NR_NUMEROLOGY       ConvertNumerologyToDspVal(NR5G_NUMEROLOGY value);
        NR_CHANNEL_BW       ConvertChannelBwToDspVal(NR5G_BANDWIDTH  value);
        NR_FREQUENCY_RANGE  ConvertFreqRangeToDspValue(NR5G_FREQ_RANGE value);
        void                ResamplingRatio(const double &startSampleRate, const double &desiredSampleRate,
                                   unsigned &upsampleRatio, unsigned &downsampleRatio);
        void                IntFrac(const double &value, double &frac_val, int &int_val);
        
        // GETS related to the status of the demodulator
        bool                GetDemodStatus() const;
        
        // GETS for the ACLR measurements
        double              GetAclrSampleRate() const;
        double              GetAclrNumberOfSamples() const;
        double              GetAclrCenterFreq() const;
        double              GetAclrOverlap() const; 
        double              GetAclrRBW() const;
        double              GetAclrUsedRBW() const;   
 
       
       
       std::vector<double> GetSampleRateSuggestions(const double minBandwidthRequired);
        
        virtual void Prepare() override;
        
        virtual void UpdateCaptureParams() override;
        
        void userCode(LTXC::DataBuffer::BufferHandle &buff) override ;

        void ClearCalcBuffers() override;
        void ClearCalcReferenceBuffers();

        void RemoveResultsDataBuffers() override;
        
        private:
            // variables related to the name of the buffer:
            std::string m_execName;  //name for the execution object
            std::string m_refBufferName; //name for the reference time domain array set by the user
            std::string m_refPrecomputeBufferName; // name for the buffer that holds the precomputed fft of the reference array
            std::string m_evmResultBufferName; //name for the results buffer that stores the non-array based evm results (ie: rms evm percent, peak evm, peak evm symbol, etc)
            std::string m_constellationResultBuffer; //name for the constellation results buffer if calculated
            std::string m_analyzedTimedomainDataBuffer; // name for the analyzed time domain buffer that can be saved if m_saveAnalyzedTimeDomain is true. This is the exact time domain that the Demodulator performed analysis on. 
            std::string m_demodStatus; // name for the buffer that containts the exit status of the NR5G demodulator 
            
            // variables for name buffer for result arrays
            std::string m_dataEvmVsSymbolResultBufferName;
            std::string m_dataEvmVsSlotResultBufferName;
            std::string m_dmrsEvmVsSymbolResultBufferName;
            std::string m_dmrsEvmVsSlotResultBufferName;
            
            // from NR5GDemodConfiguration
            NR5G_BANDWIDTH          m_channelBandwidth;
            int                     m_dmrsAddPos;
            NR5G_DMRS_CONFIG        m_dmrsConfiguration;            
            NR5G_DMRS_DURATION      m_dmrsDuration;
            NR5G_DMRS_TYPEA_POS     m_dmrsPosition;
            NR5G_FREQ_RANGE         m_frequencyRange;
            NR5G_NUMEROLOGY         m_numerology;
            NR5G_PUSCH_MAPPING_TYPE m_puschMappingType;
            bool                    m_transformPrecodingEnabled; 
            
            NR5G_RESAMPLE_MODE      m_resampleMode;

            // from NR5GDemodOptions
            NR5G_SYNC_MODE  m_demodSyncMode; ///<Specifies the synchronization mode of the demodulator. Default is free running sycnchronization   
            bool            m_enableDcOffsetCorrection; ///< When set true the demodulator will compensate for any I/Q offset present in the signal. The I/Q offset is compensated per-slot. This feature is useful for testing transceivers or modulators, where the carrier leakage of the DUT may impact the EVM at subcarriers near DC. Default is false. 
            bool            m_enableConstellation;      ///<Enables calculation of the constellation during the demod calculation. This is disabled by default. The constellation will be available in the NR5GEvmData results struct.
            bool            m_enableEvmResults;         ///<Enables calculation of the EVM results during the demod calculation. This is enabled by default. 
            bool            m_enablePrecompute;
            bool            m_saveAnalyzedTimeDomain;
            bool            m_enableDemodResampler;     // enable the resampler of the reference array to enable different sample rates in the demodulator

            int             m_debug;
            
            unsigned m_expectedNumComplexSamples;
            
            // ACLR settings
            bool    m_enableAclrNr;
            bool    m_enableAclrUTRA1;
            bool    m_enableAclrUTRA2;
            double  m_aclrNumberOfSamples;
            double  m_aclrCenterFreq;       //<Specifies the center frequency of the RfPowerSpectrum. Default is 0Hz.
            int     m_aclrOffsetSamples;    //<Specifies the offsetSamples for the ACLR calculations. 
            double  m_aclrOverlap;          //<Specifies the overlap of the RfPowerSpectrum calculation. Default is 0.5. 
            double  m_aclrRBW;              //<Specifies the desired RBW of the RfPowerSpectrum. Default is 100KHz.
            double  m_aclrUsedRBW;          //<Specifies the actually used RBW of the RfPowerSpectrum used for the ACLR calculations.
            double  m_aclrSampleRate;
            
            
            // added on top of the previous properties
            double          m_refSampleRate;
            UnsignedM       m_refArrayHash;
            
            // added for the reference resampler
//            std::vector<double> m_refWaveBuffersAvailable = {};
std::map<int, double> m_refWaveBuffersAvailableMap = {};

            std::string m_originalRefBufferName;
            std::string m_originalRefPrecomputeBufferName;
            double      m_originalRefSampleRate;
            
            // copy a vector of double to an array referenced by the start address
            void CopyStdVector(double *copyIntoArray, const int &arraySize, const std::vector<double>& copyFromVector);
            
    };
    
    } //APPS
} //UTL