#pragma once 

#include "data_buffer/DataBuffer.h"
#include "UTL_ModDemodDot11AX.h"
#include "UTL_ModDemodDot11Ofdm.h"
#include "UTL_ModDemodLib.h"
#include "UTL_ModDemodHardware.h"
#include "databuff/apps/DATABUFF.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/time/CpuTickTime.h"
#include "dev/UTL_ModelSupport.h"
#include "Dot11axFrameConfig.h"
#include "Dot11axDemodDsp.h"
#include "FftwImpl.h"
#include "CalcManager.h"
#include "GenericCalcBuffered.h"


namespace UTL {
    namespace APPS {

        class WlanExec: public GenericCalcBuffered
        {
            public:
            
                enum WLAN_EVM_SCALAR_RESULTS
                {
                    WLAN_RMS_EVM_PCT= 0, 
                    WLAN_RMS_EVM_DB, 
                    WLAN_EXEC_TIME, 
                    WLAN_RESULT_MAX, 
                    WLAN_PEAK_SYM_EVM, 
                    WLAN_PEAK_SYM_EVM_DB, 
                    WLAN_PEAK_SYM_EVM_LOC, 
                    WLAN_PEAK_SYNC_SAMPLE_LOC
                };
            
            
                WlanExec(std::string calcIdString, const PinM &MeasurePin);
                virtual ~WlanExec(){};
                
                WlanExec(const WlanExec&)         = delete;
                WlanExec(WlanExec&& other)        = delete;
                WlanExec& operator=(WlanExec&)    = delete;
                WlanExec& operator=(WlanExec&& a) = delete;
                   

                ///////////////////////////////////////////////
                //               Buffer Names                //
                ///////////////////////////////////////////////
                
                std::string GetReferenceBuffName()              const;                
                std::string GetReferencePrecomputeBuffName()    const;      
                std::string GetEvmResultsBuffName()             const;               
                std::string GetEvmVsSymbolBufferName()          const;            
                std::string GetConstellationBufferName()        const;          
                std::string GetRefConstellationBufferName()     const;       
                std::string GetPilotMagVsSymbolBufferName()     const;       
                std::string GetPilotPhaseVsSymbolBufferName()   const;     
                std::string GetChannelMagResponseBufferName()   const;     
                std::string GetBufferNameMeasuredTimeDomain()   const;
                std::string GetOriginalReferenceBuffName()              const;                
                std::string GetOriginalReferencePrecomputeBuffName()    const;     
                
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
                void SignalSetRefSampleRate     (const FloatS input);
                void SignalSetRefLength         (const FloatS input);
                void SignalSetRefArrayHash      (const UnsignedM refArrayHash);

                //Set Demodulation Specific Configuration
                void DemodSetEqualizerTraining          (const DOT11_EQUALIZER_TRAINING input);
                void DemodSetSynchronizationMode        (const DOT11_TRIGGER input);
                void DemodSetPhaseTracking              (const bool input);
                void DemodSetMagTracking                (const bool input);
                void DemodSetTimingTracking             (const bool input);
                void DemodSetDebug                      (const int input);
                void DemodSetExpectedNumComplexSamples  (const unsigned input);
                void DemodSetPreComputeData             (const bool input);
                void DemodEnableResampler               (const bool input);
                void SpectrumSetMaskBandwidth           (const FloatS value);
                void SpectrumSetEffectiveMaskBandwidth  (const FloatS value);
                void SpectrumSetMaskNumberOfSamples     (const unsigned value);
                void SpectrumSetMaskSampleRate          (const FloatS value);
                void SpectrumSetMaskUsedRbw             (const FloatS value);
                void DemodEnableEqualizerSmoothing        (const bool enable);
                void DemodSetEqualizerSmoothingWindowSize (const int numSubcarriers);
                
                //Set Demodulation Results Settings
                void DemodEnableConstellationResult         (bool input);
                void DemodEnableEvmVsSymbolResult           (bool input);
                void DemodEnablePilotMagVsSymbolResult      (bool input);
                void DemodEnablePilotPhaseVsSymbolResult    (bool input);
                void DemodEnableChannelMagResponseResult    (bool input);
                void DemodEnableMeasuredTimeDomainResult    (bool input);
                void SpectrumEnableMask                     (const bool input);
                void SpectrumEnableMaskInternal             (const bool input);
                void SpectrumEnableForcedMaskInternal       (const bool input);

                ///////////////////////////////////////////////
                //              Get functions                //
                ///////////////////////////////////////////////
                
                // GET -- Signal Description 
                DOT11AX_CYCLIC_PREFIX_INTERVAL  SignalGetDataCyclicPrefix() const; 
                DOT11AX_PPDU_FORMAT             SignalGetPpduFormat()       const; 
                DOT11AX_HE_LTF_LENGTH           SignalGetLtfLegnth()        const; 
                DOT11AX_SIGNAL_BANDWIDTH        SignalGetBandwidth()        const; 
                double                          SignalGetSampleRate()       const;
                double                          SignalGetRefSampleRate()    const; 
                double                          SignalGetRefLength()        const;
                UnsignedM                       SignalGetRefArrayHash()     const;

                // GET -- Demodulation Specific Configuration
                DOT11_EQUALIZER_TRAINING    DemodGetEqualizerTraining()             const; 
                DOT11_TRIGGER               DemodGetSynchronizationMode()           const; 
                bool                        DemodGetPhaseTracking()                 const; 
                bool                        DemodGetMagTracking()                   const; 
                bool                        DemodGetTimingTracking()                const;
                int                         DemodGetDebug()                         const;    
                unsigned                    DemodGetExpectedNumComplexSamples()     const;
                bool                        DemodIsEnabledResampler()               const;
                double                      SpectrumGetMaskBandwidth()              const;
                double                      SpectrumGetUserRequestedMaskBandwidth() const;
                double                      SpectrumGetEffectiveMaskBandwidth()     const;
                unsigned                    SpectrumGetMaskNumberOfSamples()        const;
                double                      SpectrumGetMaskSampleRate()             const;
                double                      SpectrumGetMaskUsedRbw()                const;
                bool                        DemodIsEnabledEqualizerSmoothing()      const;
                int                         DemodGetEqualizerSmoothingWindowSize()  const;
                 
                // GET -- Demodulation Results Settings
                bool DemodIsEnabledConstellationResult()        const; 
                bool DemodIsEnabledEvmVsSymbolResult()          const; 
                bool DemodIsEnabledPilotMagVsSymbolResult()     const; 
                bool DemodIsEnabledPilotPhaseVsSymbolResult()   const; 
                bool DemodIsEnabledChannelMagResponseResult()   const; 
                bool DemodIsEnabledMeasuredTimeDomainResult()   const;
                bool SpectrumIsEnabledMask()                    const; 
                bool SpectrumIsEnabledMaskInternal()            const;
                bool SpectrumIsEnabledForcedMaskInternal()      const;

                virtual void Prepare() override;
                
                virtual void UpdateCaptureParams() override;
                
                void CreateBuffer(StringS resultsBuffName, StringS resultsBuffAttType, StringS resultsBuffAttName);
                
                /* API to clear the data buffers that sit behind the respective calcs; does not remove the calc objects */
                void ClearCalcBuffers() override;

                void ClearCalcReferenceBuffers();

                void RemoveResultsDataBuffers() override;

                void userCode(LTXC::DataBuffer::BufferHandle &buff) override;

                
                double SpectrumStandardMaskBandwidth(const DOT11AX_SIGNAL_BANDWIDTH bw);
                double SpectrumStandardMaskBandwidth();


            private:
                std::string m_execName;                     //name of the execution object
                std::string m_refBufferName;                //name of the reference time domain array set by the user
                std::string m_refPrecomputeBufferName;      //name of the reference Precomputed fft array of reference data symbols
                
                //Result buffer names
                std::string m_evmResultBufferName;                  // name of the results buffer that stores the non-array based evm results (ie: rms evm percent, peak evm, peak evm symbol, etc)
                std::string m_evmVsSymbolResultBufferName;          // EVM Vs. Symbol
                std::string m_constellationResultBufferName;        // Constellation measurement
                std::string m_refConstellationResultBufferName;     // Ref Constellation
                std::string m_pilotMagVsSymbolResultBufferName;     // PilotMag Vs. Symbol
                std::string m_pilotPhaseVsSymbolResultBufferName;   // PilotPhase Vs. Symbol
                std::string m_channelMagResponseResultBufferName;   // Channel Mag Response
                std::string m_captureName;

                //Signal Description 
                DOT11AX_CYCLIC_PREFIX_INTERVAL m_signalDataCyclicPrefixLength;
                DOT11AX_PPDU_FORMAT m_signalPpduFormat;
                DOT11AX_HE_LTF_LENGTH m_signalLtfLength;
                DOT11AX_SIGNAL_BANDWIDTH m_signalBandwidth;
                double m_signalSampleRate;
                double m_refSampleRate;
                double m_refLength;
                UnsignedM m_refArrayHash;

                // Demodulation Specific Configuration
                DOT11_EQUALIZER_TRAINING m_demodEqualizerTraining;
                DOT11_TRIGGER m_demodSynchronizationMode;
                unsigned m_expectedNumComplexSamples;
                unsigned m_inputCaptureSamples;
                int  m_demodDebug;
                bool m_enableDemodPhaseTracking;
                bool m_enableDemodMagnitudeTracking;
                bool m_enableDemodTimingTracking;
                bool m_enableDemodulation;
                bool m_demodPreComputeData;
                bool m_enableDemodResampler;
                FloatS m_spectrumMaskBandwidth;
                FloatS m_userRequestedSpectrumMaskBandwidth;
                FloatS m_effectiveSpectrumMaskBandwidth;
                unsigned m_spectrumMaskNumberOfSamples;
                double   m_spectrumMaskSampleRate;
                double   m_spectrumMaskUsedRbw;
                bool m_enableDemodEqualizerSmoothing;
                int m_equalizerSmoothingSetNumSubcarriers;
                
                // Demodulation Results Settings
                bool m_enableDemodConstellationResult;
                bool m_enableDemodEvmVsSymbolResult;
                bool m_enableDemodPilotMagVsSymbolResult;
                bool m_enableDemodPilotPhaseVsSymbolResult;
                bool m_enableDemodChannelMagResponseResult;
                bool m_enableDemodMeasuredTimeDomainResult;
                bool m_enableSpectrumMask;
                bool m_enableSpectrumMaskInternal;
                bool m_enableSpectrumForcedMaskInternal;


                const Dot11AxWaveformData* m_waveformDataPtr;

                std::map<int, double> m_refWaveBuffersAvailableMap;

                std::string m_originalRefBufferName;
                std::string m_originalRefPrecomputeBufferName;


        }; //WlanExec

    } //APPS
} //UTL
