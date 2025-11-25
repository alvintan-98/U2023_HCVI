#pragma once

#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
#include "data_buffer/DataBuffer.h"
#include "../include/UTL_ModDemodLtem.h"
#include "LtemDemodDsp.h"
#include "FftwImpl.h"

#include "CalcManager.h"
#include "GenericCalcBuffered.h"
#include "math.h"


namespace UTL {
    namespace APPS {
    
    class LteExec : public GenericCalcBuffered
    {
        public:
        
        enum LTE_EVM_SCALAR_RESULTS{
                     LTE_RMS_EVM_PCT = 0, // EVM in percentage 
                     LTE_RMS_EVM_DB,    // EVM in dB
                     LTE_DATA_EVM, // EVM of the data
                     LTE_IQ_OFFSET, // IQ Offset
                     LTE_GAIN_IMBALANCE, // Gain Imbalance
                     LTE_QUADRATURE_ERROR, // Quadrature Error
                     LTE_FREQ_ERROR, // Frequency Error
                     LTE_MAG_ERROR, // Magnitude Error
                     LTE_PHASE_ERROR,   // Phase Error
                     LTE_MAX_DATA_EVM,  // Max Data EVM
                     LTE_MAX_DATA_EVM_LOC, // Location(symbols number) at which max data EVM is observed
                     LTE_RMS_EVM_HI_WINDOW, // RMS EVM High Window
                     LTE_RMS_EVM_LO_WINDOW, // RMS EVM Low Window
                     LTE_MAG_ERR_HI_WINDOW, // Magnitude Error High Window
                     LTE_MAG_ERR_LO_WINDOW, // Magnitude Error Low Window
                     LTE_PHASE_ERR_HI_WINDOW,   // Phase Error High Window
                     LTE_PHASE_ERR_LO_WINDOW,   // Phase Error Low Window
                     LTE_EXEC_TIME,    
                     LTE_RESULT_MAX};  // MAX number of results
        
        enum LTE_DEMOD_ERRORS{
                       DEMOD_OK= 0// Demodulator finished without errors!  
                     , DEMOD_ERROR_BAD_ALLOC
                     , DEMOD_BAD_PARAMETER
                     , DEMOD_BAD_ARRAY_SIZE
                     , DEMOD_INSUFFICIENT_SAMPLES // Insufficient samples for demod
                     , DEMOD_GENERIC_PROBLEM
                     , DEMOD_NOT_ENABLED
                     , DEMOD_TIMED_OUT
                     , DEMOD_UPSAMPLE_NOT_SUPPORTED
                     , DEMOD_UPSAMPLE_FRAC_ARY_SZ
                     , DEMOD_EMPTY_MSR_ARY
                     , DEMOD_EMPTY_REF_ARY
                     , DEMOD_EMPTY_CONSTL_ARY
                     , DEMOD_ERRORS_MAX};  // MAX number of errors
        
        LteExec(std::string calcIdString, const PinM &MeasurePin);
        virtual ~LteExec(){};
        
        LteExec(const LteExec&) = delete;
        LteExec& operator=(LteExec&) = delete;
        LteExec(LteExec&& other) = delete;
        
        LteExec& operator=(LteExec&& a) = delete;
        
        void SetChannelBandwidth    (const LtemBandwidth  value)      ;
        void SetDebug               (const int value)                 ;
        void SetDemodSyncMode       (const LtemTrigger value)       ; 
        void SetCyclicPrefixType    (const LtemCpType value)         ;
        void SetLinkDirection (const LtemLinkDirection value)  ;
        void SetUdConfiguration (const LtemUdConfig value)     ;
        void SetFrameStructure (const LtemFrameStructure value);
        
        void SetCaptureCarrierFrequency (const double value);
        void SetEnableConstellation (const bool value)              ;
        
        void SetEnableDcOffsetCorrection(const bool value)          ;
        void SetEnableDataEqualizer(const bool value)               ;
        void SetEnableIqImbalanceCalc(const bool value)             ;
        void SetEnableCfoCorrection(const bool value)               ;
        void SetEnableEvmWindow(const bool value)                   ;
        void SetDebug(const bool value)                             ;
       
        void SetRefSampleRate       (const double value)            ;
        void SetRefLength           (const int refLength)           ;
        void SetRefArrayHash        (const UnsignedM refArrayHash)  ;
        void SetSubcarrierSpacing   (const LteSubcarrierSpacing value);
        
        void SetSaveAnalyzedTimeDomain(const bool value)            ;
       
        void SetEnableEvmResults    (const bool value)              ;
        void DemodSetExpectedNumComplexSamples(const unsigned expectedNumComplexSamples);
        
        void SetEnableDemodResampler(const bool value)              ;
        void SetResampleMode        (const LTE_RESAMPLE_MODE value) ;
        
        void SetEnableAclrEutra        (bool enable)                ;
        void SetEnableAclrUtra1        (bool enable)                ;
        void SetEnableAclrUtra2        (bool enable)                ;
        
        // SETS for the ACLR measurements
        void SetAclrSampleRate      (const double value);
        void SetAclrNumberOfSamples (const int value);
        void SetAclrCenterFreq      (const double value);
        void SetAclrOverlap         (const double value); 
        void SetAclrRBW             (const double value);
        void SetAclrUsedRBW         (const double value);          
        
        
        // Gets for the LteExec variables
        LtemBandwidth      GetChannelBandwidth() const         ;
        int                GetDebugFlag() const               ;
        LtemTrigger        GetDemodSyncMode() const            ; 
        LtemCpType         GetCyclicPrefixType() const         ;
        LtemLinkDirection  GetLinkDirection() const        ;
        LtemUdConfig       GetUdConfiguration() const      ;
        LtemFrameStructure GetFrameStructure() const      ;
        double              GetCaptureCarrierFrequency() const  ;
        bool                GetEnableConstellation() const      ;        
        bool                GetEnableDcOffsetCorrection() const ;
        bool                GetEnableDataEqualizer() const  ;
        bool                GetEnableIqImbalanceCalc() const ;
        bool                GetEnableCfoCorrection() const; 
        bool                GetEnableEvmWindow() const;
        bool                GetDebug() const;  
        bool                GetEnableEvmResults() const         ;
        double              GetRefSampleRate() const            ;
        int                 GetRefLength() const                ;
        UnsignedM           GetRefArrayHash() const             ;
        
        bool                GetSaveAnalyzedTimeDomain() const   ;
        // GETS related to the buffer name
        std::string         GetDemodStatusBuffName() const;
        std::string         GetEvmResultsBuffName() const;
        std::string         GetExecName() const;
        std::string         GetReferenceBuffName() const;
        std::string         GetConstellationResultBuffName() const;
        std::string         GetAnalyzedTimedomainDataBuffName() const;
        std::string         GetOriginalReferenceBuffName() const; 
        
        unsigned            DemodGetExpectedNumComplexSamples() const;
        LteSubcarrierSpacing GetSubcarrierSpacing() const;
        
        LTE_RESAMPLE_MODE   GetResampleMode() const;             
        bool                GetEnableDemodResampler() const     ;
        
        bool                GetEnableAnyAclr() const;
        bool                GetEnableAclrEutra() const;
        bool                GetEnableAclrUtra1() const;
        bool                GetEnableAclrUtra2() const;
        // Converters for the specific DSP values needed for the demodulator
        LTE_BANDWIDTH      ConvertChannelBwToDspVal(LTE_BANDWIDTH  value); // TODO: Check if LTE_CHANNEL_BANDWIDTH exists
        void                ResamplingRatio(const double &startSampleRate, const double &desiredSampleRate,
                                   unsigned &upsampleRatio, unsigned &downsampleRatio);
        void                IntFrac(const double &value, double &frac_val, int &int_val);
        
        // GETS related to the status of the demodulator
        bool                GetDemodStatus() const;
        
        // GETS for the ACLR measurements
        double              GetAclrSampleRate() const;
        int                 GetAclrNumberOfSamples() const;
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
            std::string m_evmResultBufferName; //name for the results buffer that stores the non-array based evm results (ie: rms evm percent, peak evm, peak evm symbol, etc)
            std::string m_constellationResultBuffer; //name for the constellation results buffer if calculated
            std::string m_analyzedTimedomainDataBuffer; // name for the analyzed time domain buffer that can be saved if m_saveAnalyzedTimeDomain is true. This is the exact time domain that the Demodulator performed analysis on. 
            std::string m_demodStatus; // name for the buffer that containts the exit status of the LTE demodulator 
            
            // from LteDemodConfiguration
            LtemBandwidth          m_channelBandwidth;
            LtemCpType             m_cyclicPrefixType;            
            LtemLinkDirection     m_linkDirection;
            LtemUdConfig          m_udConfig;
            LtemFrameStructure    m_frameStructure;

            LtemTrigger     m_demodTrigger; ///<Specifies the triggering of the demodulator used for capturing the signal. Default is free running trigger   
            
            LTE_RESAMPLE_MODE     m_resampleMode; ///<Specified the resampling mode. Default is LTE_RESAMPLE_NONE.
            
            LteSubcarrierSpacing m_subcarrierSpacing;

            double          m_fif;          ///<Specifies carrier frequency of the digitized capture waveform; Refer F_IF in UTL_ModDemodLtem.h>

            // from LteDemodOptions
            bool            m_enableDcOffsetCorrection; ///< When set true the demodulator will compensate for any I/Q offset present in the signal. The I/Q offset is compensated per-slot. This feature is useful for testing transceivers or modulators, where the carrier leakage of the DUT may impact the EVM at subcarriers near DC. Default is false. 
            bool            m_enableDataEqualizer; ///< Sets the equalizer mode of the demodulator. If true the demodulator will compute the equalizer frequency response using the DMRS and data subcarriers. If set false the equalizer response will be computed using the DMRS subcarriers only. This option applies to LTE uplink demodulation only. Default is false. 
            bool            m_enableIqImbalanceCalc; ///< When set true the demodulator will run additional calculations to determine the gain imbalance and quadrature phase error of the signal being measured.
            bool            m_enableCfoCorrection; ///< When true the demodulator will perform for carrier frequency offset correction
            bool            m_enableEvmWindow;  ///< Set true to enable the 3GPP EVM window.
            bool            m_debug;
            
            // Results
            bool            m_enableConstellation;      ///<Enables calculation of the constellation during the demod calculation. This is disabled by default. The constellation will be available in the LteEvmData results struct.
            bool            m_enableEvmResults;         ///<Enables calculation of the EVM results during the demod calculation. This is enabled by default. 
            bool            m_saveAnalyzedTimeDomain;
            
            
            unsigned m_expectedNumComplexSamples;
            bool     m_enableDemodResampler; ///< Set true to enable the resampling.
            
            // ACLR settings
            bool    m_enableEutra;
            bool    m_enableUtra1;
            bool    m_enableUtra2;
            int     m_aclrNumberOfSamples;
            double  m_aclrCenterFreq;       //<Specifies the center frequency of the RfPowerSpectrum. Default is 0Hz.
            int     m_aclrOffsetSamples;    //<Specifies the offsetSamples for the ACLR calculations. 
            double  m_aclrOverlap;          //<Specifies the overlap of the RfPowerSpectrum calculation. Default is 0.5. 
            double  m_aclrRBW;              //<Specifies the desired RBW of the RfPowerSpectrum. Default is 100KHz.
            double  m_aclrUsedRBW;          //<Specifies the actually used RBW of the RfPowerSpectrum used for the ACLR calculations.
            double  m_aclrSampleRate;
            
            
            // added on top of the previous properties
            double  m_refSampleRate;
            double  m_refLength;
            UnsignedM m_refArrayHash;

            double m_subcarrierSpacingValue;
            double m_slotTimeDuration;
            int m_Nfft20M;
            int m_cpSizeFirst;
            int m_cpSizeElse;
            
            std::map<int, double> m_refWaveBuffersAvailable = {};

            std::string m_originalRefBufferName;
            
            BoolS ResampleReference(FloatM1D &cplxReferenceIn, const FloatS &refSampleRateIn, const LtemCpType &cpType,
                                     const LtemBandwidth &bandwidth, const FloatS &desiredFs, FloatM1D &complexRefOut);
            
            FloatS GetBaseSampleRate(const LtemBandwidth &bandwidth);
            
            UnsignedS GetFFTSize(const LtemBandwidth &bandwidth);
        
    };
    
    } //APPS
} //UTL