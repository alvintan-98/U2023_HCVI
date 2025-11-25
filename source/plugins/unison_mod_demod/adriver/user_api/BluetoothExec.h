#pragma once 

#include "data_buffer/DataBuffer.h"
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
#include "UTL_ModDemodBluetoothCalc.h"
#include "ModDemodBluetoothData.h"
#include "BluetoothLe.h"

#include <condition_variable>


namespace UTL {
    namespace APPS {

        class BluetoothExec: public GenericCalcBuffered
        {
            public:
            
                enum BLUETOOTH_SCALAR_RESULTS
                {
                    BLUETOOTH_OVERSAMPLING_RATIO,   //unsigned
                    BLUETOOTH_BURSTS_ANALYZED,      //int
                    BLUETOOTH_CALC_DONE            //bool
                };
            
            
                BluetoothExec(std::string calcIdString, const PinM &MeasurePin);
                virtual ~BluetoothExec(){};
                
                BluetoothExec(const BluetoothExec&)         = delete;
                BluetoothExec(BluetoothExec&& other)        = delete;
                BluetoothExec& operator=(BluetoothExec&)    = delete;
                BluetoothExec& operator=(BluetoothExec&& a) = delete;
                   

                ///////////////////////////////////////////////
                //               Buffer Names                //
                ///////////////////////////////////////////////          
                std::string GetBufferNameMeasuredTimeDomain()     const; 

                std::string GetRsltBufferName()                   const;
                std::string GetBurstPowerBufferName()             const;
                std::string GetBurstPeakPowerBufferName()         const;
                std::string GetF0BufferName()                     const;
                std::string GetdFxAverageBufferName()             const;
                std::string GetMaxDriftPer50usBufferName()        const;
                std::string GetMaxDriftFromPreambleBufferName()   const;
                std::string GetBurstDurationBufferName()          const;
                std::string GetBurstStartIndicesBufferName()      const;
                std::string GetNumSlotsBufferName()               const;
                std::string GetSyncStartIndicesBufferName()       const;
                std::string GetPduStartIndexBufferName()          const;
                std::string GetPacketTypeBufferName()             const;
                std::string GetPduLengthOctetsBufferName()        const;
                std::string GetDisablePduLengthMaskBufferName()   const;
                std::string GetValidSyncBufferName()              const;
                std::string GetDemodSignalBufferName()            const;
                std::string GetDemodSignalDataStrucBufferName()   const;
                std::string GetFxCcfBufferName()                  const;
                std::string GetFxCcfDataStrucBufferName()         const;
                std::string GetdFxMaxValuesBufferName()           const;
                std::string GetdFxMaxValuesDataStrucBufferName()  const;
                std::string GetFnBufferName()                     const;
                std::string GetFnDataStrucBufferName()            const;
                std::string GetDriftPer50usBufferName()           const;
                std::string GetDriftPer50usDataStrucBufferName()  const;
                
                std::string GetExecName()                         const;  

                ///////////////////////////////////////////////
                //              Set functions                //
                ///////////////////////////////////////////////
                
                //Set Signal Description 
                void SignalSetSampleRate        (const FloatS input);
                void SignalSetSymbolRate        (const BLUETOOTH_TYPE input);
                void setSymbolRateValue();

                void DemodSetBurstStartOffset       (const IntS input);
                void DemodSetNumBurstsToBeAnalyzed  (const IntS input);
                void DemodEnablePacketLengthPduMask (const BoolS input);
                

                //Set Demodulation Specific Configuration
                void DemodSetDebug                      (const int input);
                void DemodSetExpectedNumComplexSamples  (const unsigned input);
                
                //Set Demodulation Results Settings
                void DemodEnableMeasuredTimeDomainResult    (bool input);
                
                void DemodResetCalcSerialNumber();

                ///////////////////////////////////////////////
                //              Get functions                //
                ///////////////////////////////////////////////
                
                // GET -- Signal Description 
                double                SignalGetSampleRate()       const;
                BLUETOOTH_TYPE        SignalGetSymbolRateEnum()   const;
                double                SignalGetSymbolRateValue()  const;

                // GET -- Demodulation Specific Configuration
                int         DemodGetDebug()                         const;    
                unsigned    DemodGetExpectedNumComplexSamples()     const;
                int         DemodGetBurstStartOffset()              const;
                int         DemodGetNumBurstsToBeAnalyzed()         const;
                bool        DemodIsEnabledPacketLengthPduMask()     const;
                 
                // GET -- Demodulation Results Settings
                bool DemodIsEnabledMeasuredTimeDomainResult()   const;
                
                int DemodGetCalcSerialNumber() const;
                

                virtual void Prepare() override;
                
                virtual void UpdateCaptureParams() override;
                
                void CreateBuffer(StringS resultsBuffName, StringS resultsBuffAttType, StringS resultsBuffAttName);
                
                /* API to clear the data buffers that sit behind the respective calcs; does not remove the calc objects */
                void ClearCalcBuffers() override;

                void RemoveResultsDataBuffers() override;

                void userCode(LTXC::DataBuffer::BufferHandle &buff) override;

            private:
                std::string m_execName;                     //name of the execution object
                
                //Result buffer names
                std::string m_evmResultBufferName;          // name of the results buffer that stores the non-array based evm results (ie: rms evm percent, peak evm, peak evm symbol, etc)
                std::string m_captureName;
                
                std::string m_rsltBufferName;
                std::string m_BurstPowerResultBufferName;
                std::string m_BurstPeakPowerResultBufferName;
                std::string m_F0ResultBufferName;
                std::string m_dFxAverageBufferName;
                std::string m_MaxDriftPer50usResultBufferName;
                std::string m_MaxDriftFromPreambleResultBufferName;
                std::string m_BurstDurationBufferName;
                std::string m_BurstStartIndicesBufferName;
                std::string m_numSlotsBufferName;
                std::string m_syncStartIndicesBufferName;
                std::string m_PduStartIndexResultBufferName;
                std::string m_PacketTypeResultBufferName;
                std::string m_PduLengthOctetsResultBufferName;
                std::string m_disablePduLengthMaskBufferName;
                std::string m_validSyncBufferName;

                std::string m_DemodSignalBufferName;
                std::string m_DemodSignalDataStrucBufferName;
                std::string m_FxCcfBufferName	;
                std::string m_FxCcfDataStrucBufferName;
                std::string m_dFxMaxValuesBufferName;
                std::string m_dFxMaxValuesStrucBufferName;
                std::string m_FnBufferName;
                std::string m_FnDataStrucBufferName;
                std::string m_DriftPer50usBufferName;
                std::string m_DriftPer50usDataStrucBufferName;

                //Signal Description 
                double m_signalSampleRate;
                BLUETOOTH_TYPE m_symbolRateEnum;
                double m_symbolRateValue;
                
                // Demodulation Specific Configuration
                unsigned m_expectedNumComplexSamples;
                unsigned m_inputCaptureSamples;
                int  m_demodDebug;
                bool m_enableDemodulation;
                
                int m_burstStartOffset;
                int m_numberOfBurstsToAnalyze;
                bool m_disablePacketLengthMask;
                int m_burstsAnalyzed;
                
                // Demodulation Results Settings
                bool m_enableDemodMeasuredTimeDomainResult;

				void UpdateMaxNumBursts(const int numBursts, const int DemodSignalBufferSize, const int FxccfBufferSize, const int dFxMaxValuesBufferSize, const int FnBufferSize, const int driftPer50usBufferSize, bool init =false);
				int GetMaxNumBursts();
				bool WaitAllThreads();
                LTXC::Cosmos::Mutex m_BurstNumMutex;
                LTXC::Cosmos::Mutex m_BarrierMutex;
                LTXC::Cosmos::Mutex::WakeupCondition m_wakeUp;

				int8_t m_SiteCount;
				int m_BurstNumCount;
                int m_DemodSignalBufferSizeCount;
                int m_FxccfBufferSizeCount;
                int m_dFxMaxValuesBufferSizeCount;
                int m_FnBufferSizeCount;
                int m_driftPer50usBufferSizeCount;

                int GetMaxDemodSignalBufferSize();
                int GetMaxFxccfBufferSize();
                int GetMaxdFxMaxValuesBufferSize();
                int GetMaxFnBufferSize();
                int GetMaxdriftPer50usBufferSize();

                int m_calcSItes;

                int m_calcSerialNumber;

        }; //BluetoothExec

    } //APPS
} //UTL
