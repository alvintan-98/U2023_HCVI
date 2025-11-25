#pragma once 
#include "data_buffer/DataBuffer.h"
#include "UTL_ModDemodDot11AX.h"
#include "UTL_ModDemodWlanTxEnums.h"
#include "UTL_ModDemodLib.h"
#include "UTL_ModDemodHardware.h"
#include "databuff/apps/DATABUFF.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/time/CpuTickTime.h"
#include "dev/UTL_ModelSupport.h"
#include "FftwImpl.h"
#include "CalcManager.h"
#include "GenericCalcBuffered.h"
#include "WlanIotFrameParams.h"
#include "WlanIotDsp.h"

namespace UTL {
    namespace APPS {

        class WlanTxCalcExec: public GenericCalcBuffered
        {
            public:
            
                enum WLANTXCALC_EVM_SCALAR_RESULTS
                {
                    WLANTXCALC_RMS_EVM_PCT= 0, 
                    WLANTXCALC_RMS_EVM_DB,
                    WLANTXCALC_PEAK_SYM_EVM, 
                    WLANTXCALC_PEAK_SYM_EVM_DB, 
                    WLANTXCALC_PEAK_SYM_EVM_LOC, 
                    WLANTXCALC_PEAK_SYNC_SAMPLE_LOC,
                    WLANTXCALC_NUM_SYMS_TOTAL,
                    WLANTXCALC_NUM_SYMS_PREAMBLE,
                    WLANTXCALC_RMS_SYMS_DATA,
                    WLANTXCALC_RMS_EVM_PILOT,
                    WLANTXCALC_RMS_EVM_PILOT_DB,
                    WLANTXCALC_RMS_EVM_DATA,
                    WLANTXCALC_RMS_EVM_DATA_DB,
                    WLANTXCALC_FREQ_ERROR,
                    WLANTXCALC_SYM_CLOCK_ERROR,
                    WLANTXCALC_FRAME_SYNC_PERC,
                    WLANTXCALC_SKEW,
                    WLANTXCALC_QUAD_ERROR,
                    WLANTXCALC_MAG_IMBALANCE,
                    WLANTXCALC_MAG_IMBALANCE_DB,
                    WLANTXCALC_BURST_START,
                    WLANTXCALC_FRAME_START,
                    WLANTXCALC_FRAME_STOP,
                    WLANTXCALC_FRAME_DURATION_SAMPLES,
                    WLANTXCALC_FRAME_PERIOD,
                    WLANTXCALC_DETECTED_MODMAPPING,
                    WLANTXCALC_TIME_DELAY,
                    WLANTXCALC_IQ_OFFSET,
                    WLANTXCALC_CHANNEL_PWR_DBM,

                    WLANTXCALC_EXEC_TIME //please, keep this as last element in this enum list.
                };
            
                WlanTxCalcExec(std::string calcIdString, const PinM &MeasurePin);
                virtual ~WlanTxCalcExec(){};
                
                WlanTxCalcExec(const WlanTxCalcExec&)         = delete;
                WlanTxCalcExec(WlanTxCalcExec&& other)        = delete;
                WlanTxCalcExec& operator=(WlanTxCalcExec&)    = delete;
                WlanTxCalcExec& operator=(WlanTxCalcExec&& a) = delete;

                ///////////////////////////////////////////////
                //               Buffer Names                //
                ///////////////////////////////////////////////
                std::string GetEvmResultsBuffName()             const;               
                std::string GetEvmVsSymbolBufferName()          const;            
                std::string GetRefConstellationBufferName()     const;       
                std::string GetConstellationBufferName()        const;          
                std::string GetPilotMagVsSymbolBufferName()     const;       
                std::string GetPilotPhaseVsSymbolBufferName()   const;     
                std::string GetChannelMagResponseBufferName()   const;        
                std::string GetFrameSpectrumBufferName()        const;     
                std::string GetBufferNameMeasuredTimeDomain()   const;
    
                std::string GetExecName()                       const;  
                
                ///////////////////////////////////////////////
                //              Set functions                //
                ///////////////////////////////////////////////
                
                //Set Signal Description 
                void SignalSetDataCyclicPrefix  (const DOT11AX_CYCLIC_PREFIX_INTERVAL input);
                void SignalSetPpduFormat        (const DOT11AX_PPDU_FORMAT input);
                void SignalSetLtfLegnth         (const DOT11AX_HE_LTF_LENGTH input);
                void SignalSetBandwidth         (const DOT11AX_SIGNAL_BANDWIDTH input);
                void SignalSetSampleRate        (const FloatS input);
                void SignalSetRefLength         (const FloatS input);
                void SignalSetRefArrayHash      (const UnsignedM refArrayHash);
                void SignalSetModMapping                     (const DOT11_MAPPING setit);      

                //Set Demodulation Specific Configuration
                void DemodSetPhaseTracking                  (const bool input);
                void DemodSetMagTracking                    (const bool input);
                void DemodSetTimingTracking                 (const bool input);
                void DemodSetDebug                          (const int input);
                void DemodSetExpectedNumComplexSamples      (const unsigned input);
                void DemodEnableEqualizerSmoothing          (const bool enable);
                void DemodSetEqualizerSmoothingWindowSize   (const int numSubcarriers);
                void DemodSetCfoCorrection                  (const bool setit);
                void DemodSetPulseSearch                    (const bool setit);
                void DemodSetSpectralInversion              (const bool setit);
                void DemodSetFrameTypeAndBw                 (DOT11AX_PPDU_FORMAT frameType, DOT11AX_SIGNAL_BANDWIDTH bw);    
                void DemodSetDataEqualizer                  (const bool setit);
                void DemodSetSymbolTimeOffsetPercent        (const double setit);
                // void SpectrumSetMaskBandwidth           (const FloatS value);
                // void SpectrumSetEffectiveMaskBandwidth  (const FloatS value);
                // void SpectrumSetMaskNumberOfSamples     (const unsigned value);
                // void SpectrumSetMaskSampleRate          (const FloatS value);
                // void SpectrumSetMaskUsedRbw             (const FloatS value);
                
                //Set Demodulation Results Settings
                void DemodEnableConstellationResult         (bool input);
                void DemodEnableEvmVsSymbolResult           (bool input);
                void DemodEnablePilotMagVsSymbolResult      (bool input);
                void DemodEnablePilotPhaseVsSymbolResult    (bool input);
                void DemodEnableChannelResponseCplxResult   (bool input); 
                void DemodEnableChannelMagResponseResult    (bool input);
                void DemodEnableChannelPhaseResponseResult  (bool input);
                void DemodEnableFrameSpectrumeResult        (bool input);
                void DemodEnableMeasuredTimeDomainResult    (bool input);
                
                void DemodEnableTimeDelayResult     (bool input);
                void DemodEnableSymClockErrorResult (bool input);
                void DemodEnableIqErrorsResult      (bool input);
                // void SpectrumEnableMask                     (const bool input);
                // void SpectrumEnableMaskInternal             (const bool input);
                // void SpectrumEnableForcedMaskInternal       (const bool input);

                ///////////////////////////////////////////////
                //              Get functions                //
                ///////////////////////////////////////////////
                
                // GET -- Signal Description 
                DOT11AX_CYCLIC_PREFIX_INTERVAL  SignalGetDataCyclicPrefix() const; 
                DOT11AX_PPDU_FORMAT             SignalGetPpduFormat()       const; 
                DOT11AX_HE_LTF_LENGTH           SignalGetLtfLegnth()        const; 
                DOT11AX_SIGNAL_BANDWIDTH        SignalGetBandwidth()        const; 
                double                          SignalGetSampleRate()       const;
                DOT11_MAPPING                   SignalGetModMapping()       const;

                // GET -- Demodulation Specific Configuration
                bool     DemodGetPhaseTracking()                 const; 
                bool     DemodGetMagTracking()                   const; 
                bool     DemodGetTimingTracking()                const;
                int      DemodGetDebug()                         const;    
                unsigned DemodGetExpectedNumComplexSamples()     const;
                bool     DemodIsEnabledEqualizerSmoothing()      const;
                int      DemodGetEqualizerSmoothingWindowSize()  const;
                bool     DemodGetDataEqualizer() const;
                bool     DemodGetCfoCorrection() const;
                bool     DemodGetPulseSearch() const;
                bool     DemodGetSpectralInversion() const;
                double   DemodGetSymbolTimeOffsetPercent() const;
                // double                      SpectrumGetMaskBandwidth()              const;
                // double                      SpectrumGetUserRequestedMaskBandwidth() const;
                // double                      SpectrumGetEffectiveMaskBandwidth()     const;
                // unsigned                    SpectrumGetMaskNumberOfSamples()        const;
                // double                      SpectrumGetMaskSampleRate()             const;
                // double                      SpectrumGetMaskUsedRbw()                const;
                 
                // GET -- Demodulation Results Settings
                bool DemodIsEnabledConstellationResult()            const; 
                bool DemodIsEnabledEvmVsSymbolResult()              const; 
                bool DemodIsEnabledPilotMagVsSymbolResult()         const; 
                bool DemodIsEnabledPilotPhaseVsSymbolResult()       const; 
                bool DemodIsEnabledChannelResponseCplxResult()      const; 
                bool DemodIsEnabledChannelMagResponseResult()       const; 
                bool DemodIsEnabledChannelPhaseResponseResult()     const; 
                bool DemodIsEnabledFrameSpectrumResponseResult()    const; 
                bool DemodIsEnabledMeasuredTimeDomainResult()       const;
                bool DemodIsEnabledTimeDelayResult()                const;
                bool DemodIsEnabledSymClockErrorResult()            const;
                bool DemodIsEnabledIqErrorsResult()                 const;
                // bool SpectrumIsEnabledMask()                    const; 
                // bool SpectrumIsEnabledMaskInternal()            const;
                // bool SpectrumIsEnabledForcedMaskInternal()      const;

                DOT11_FORMAT  DemodGetFrameTypeAndBw() const;

                virtual void Prepare() override;
                
                virtual void UpdateCaptureParams() override;
                
                void CreateBuffer(StringS resultsBuffName, StringS resultsBuffAttType, StringS resultsBuffAttName);
                
                /* API to clear the data buffers that sit behind the respective calcs; does not remove the calc objects */
                void ClearCalcBuffers() override;

                void ClearCalcReferenceBuffers();

                void RemoveResultsDataBuffers() override;

                void userCode(LTXC::DataBuffer::BufferHandle &buff) override;

                // double SpectrumStandardMaskBandwidth(const DOT11AX_SIGNAL_BANDWIDTH bw);
                // double SpectrumStandardMaskBandwidth();


            private:
                std::string m_execName;                     //name of the execution object
                
                //Result buffer names
                std::string m_evmResultBufferName;                  // name of the results buffer that stores the non-array based evm results (ie: rms evm percent, peak evm, peak evm symbol, etc)
                std::string m_evmVsSymbolResultBufferName;          // EVM Vs. Symbol
                std::string m_constellationResultBufferName;        // Constellation measurement
                std::string m_refConstellationResultBufferName;     // Ref Constellation
                std::string m_pilotMagVsSymbolResultBufferName;     // PilotMag Vs. Symbol
                std::string m_pilotPhaseVsSymbolResultBufferName;   // PilotPhase Vs. Symbol
                std::string m_channelMagResponseResultBufferName;   // Channel Mag Response
                std::string m_frameSpectrumResultBufferName;        // Frame Spectrum
                std::string m_captureName;

                //Signal Description 
                DOT11AX_CYCLIC_PREFIX_INTERVAL m_signalDataCyclicPrefixLength;
                DOT11AX_PPDU_FORMAT m_signalPpduFormat;
                DOT11AX_HE_LTF_LENGTH m_signalLtfLength;
                DOT11AX_SIGNAL_BANDWIDTH m_signalBandwidth;
                double m_signalSampleRate;

                // Demodulation Specific Configuration
                unsigned m_expectedNumComplexSamples;
                unsigned m_inputCaptureSamples;
                double m_symbolTimeOffsetPercent;
                int  m_demodDebug;
                bool m_enableDemodPhaseTracking;
                bool m_enableDemodMagnitudeTracking;
                bool m_enableDemodTimingTracking;
                bool m_enableDemodulation;
                bool m_demodPreComputeData;
                bool m_enableDemodResampler;
                bool m_cfoCorrection;
                bool m_pulseSearch;
                bool m_spectralInversion;
                bool m_dataEqualizer;
                DOT11_MAPPING m_signalMapping;
                DOT11_FORMAT m_frameTypeAndBw;
                bool m_enableDemodEqualizerSmoothing;
                int m_equalizerSmoothingSetNumSubcarriers;
                // FloatS m_spectrumMaskBandwidth;
                // FloatS m_userRequestedSpectrumMaskBandwidth;
                // FloatS m_effectiveSpectrumMaskBandwidth;
                // unsigned m_spectrumMaskNumberOfSamples;
                // double   m_spectrumMaskSampleRate;
                // double   m_spectrumMaskUsedRbw;
                
                // Demodulation Results Settings
                bool m_enableDemodConstellationResult;
                bool m_enableDemodEvmVsSymbolResult;
                bool m_enableDemodPilotMagVsSymbolResult;
                bool m_enableDemodPilotPhaseVsSymbolResult;
                bool m_enableDemodChannelMagResponseResult;
                bool m_enableDemodFrameSpectrumResult;
                bool m_enableDemodMeasuredTimeDomainResult;
                bool m_enableDemodTimeDelayResult;
                bool m_enableDemodSymClockErrorResult;
                bool m_enableDemodIqErrorsResult;
                // bool m_enableSpectrumMask;
                // bool m_enableSpectrumMaskInternal;
                // bool m_enableSpectrumForcedMaskInternal;

                const Dot11AxWaveformData* m_waveformDataPtr;

        }; //WlanTxCalcExec

    } //APPS
} //UTL
