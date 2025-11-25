#include "BluetoothExec.h"
#include "channelizer.h"

namespace UTL {
    namespace APPS {

        BluetoothExec::BluetoothExec(std::string calcIdString, const PinM &MeasurePin): GenericCalcBuffered(calcIdString, MeasurePin)
                    , m_execName(calcIdString)
                    , m_rsltBufferName(calcIdString + "_RESULT_MISC")
                    , m_BurstPowerResultBufferName(calcIdString + "_RESULT_BURSTPOWER")
                    , m_BurstPeakPowerResultBufferName(calcIdString + "_RESULT_BURSTPEAKPOWER")
                    , m_F0ResultBufferName(calcIdString + "_RESULT_F0")
                    , m_dFxAverageBufferName(calcIdString + "_RESULT_DFXAVERAGE")
                    , m_MaxDriftPer50usResultBufferName(calcIdString + "_RESULT_MAXDRIFTPER50US")
                    , m_MaxDriftFromPreambleResultBufferName(calcIdString + "_RESULT_MAXDRIFTFROMPREAMBLE")
                    , m_BurstDurationBufferName(calcIdString + "_RESULT_BURSTDURATION")
                    , m_BurstStartIndicesBufferName(calcIdString + "_RESULT_BURSTSTART")
                    , m_numSlotsBufferName(calcIdString + "_RESULT_NUMSLOTS")
                    , m_syncStartIndicesBufferName(calcIdString + "_RESULT_SYNCSTART")
                    , m_PduStartIndexResultBufferName(calcIdString + "_RESULT_PDUSTART")
                    , m_PacketTypeResultBufferName(calcIdString + "_RESULT_PACKETTYPE")
                    , m_PduLengthOctetsResultBufferName(calcIdString + "_RESULT_PDULENGTHMASK")
                    , m_disablePduLengthMaskBufferName(calcIdString + "_RESULT_DISABLEPDULENGTHMASK")
                    , m_validSyncBufferName(calcIdString + "_RESULT_VALIDSYNC")
                    , m_DemodSignalBufferName(calcIdString + "_RESULT_DEMODSIGNAL")
                    , m_DemodSignalDataStrucBufferName(calcIdString + "_RESULT_DEMODSIGNALDATASTRUCT")
                    , m_FxCcfBufferName	(calcIdString + "_RESULT_FXCCF")
                    , m_FxCcfDataStrucBufferName(calcIdString + "_RESULT_FXCCFDATASTRUC")
                    , m_dFxMaxValuesBufferName(calcIdString + "_RESULT_DFXMAXVALUES")
                    , m_dFxMaxValuesStrucBufferName(calcIdString + "_RESULT_DFXMAXVALUESDATASTRUCT")
                    , m_FnBufferName(calcIdString + "_RESULT_FN")
                    , m_FnDataStrucBufferName(calcIdString + "_RESULT_FNDATASTRUC")
                    , m_DriftPer50usBufferName(calcIdString + "_RESULT_DRIFTPER50US")
                    , m_DriftPer50usDataStrucBufferName(calcIdString + "_RESULT_DRIFTPER50USDATASTRUCT")
					, m_BurstNumCount(0)
                    , m_calcSItes(0)
                    , m_DemodSignalBufferSizeCount(0)
                    , m_FxccfBufferSizeCount(0)
                    , m_dFxMaxValuesBufferSizeCount(0)
                    , m_FnBufferSizeCount(0)
                    , m_driftPer50usBufferSizeCount(0)

        {
            //default options
        
            //Signal Description 
            m_signalSampleRate  = 0;
            m_symbolRateEnum    = BLUETOOTH_LE_1M;
            m_symbolRateValue   = 1e6;

            // Demodulation Specific Configuration
            m_demodDebug                            = 0;
            m_expectedNumComplexSamples             = 0;

            m_burstStartOffset = 0;
            m_numberOfBurstsToAnalyze = -1;
            m_disablePacketLengthMask = false;

            // Demodulation Results Settings
            m_enableDemodMeasuredTimeDomainResult         = false;
            
            m_calcSerialNumber = 0;
        };
        
        // Buffer names
        std::string BluetoothExec::GetBufferNameMeasuredTimeDomain()        const {return(CaptureName());};

        std::string BluetoothExec::GetRsltBufferName()                      const {return(m_rsltBufferName);};
        std::string BluetoothExec::GetBurstPowerBufferName()                const {return(m_BurstPowerResultBufferName);};
        std::string BluetoothExec::GetBurstPeakPowerBufferName()            const {return(m_BurstPeakPowerResultBufferName);};
        std::string BluetoothExec::GetF0BufferName()                        const {return(m_F0ResultBufferName);};
        std::string BluetoothExec::GetdFxAverageBufferName()                const {return(m_dFxAverageBufferName);};
        std::string BluetoothExec::GetMaxDriftPer50usBufferName()           const {return(m_MaxDriftPer50usResultBufferName);};
        std::string BluetoothExec::GetMaxDriftFromPreambleBufferName()      const {return(m_MaxDriftFromPreambleResultBufferName);};
        std::string BluetoothExec::GetBurstDurationBufferName()             const {return(m_BurstDurationBufferName);};
        std::string BluetoothExec::GetBurstStartIndicesBufferName()         const {return(m_BurstStartIndicesBufferName);};
        std::string BluetoothExec::GetNumSlotsBufferName()                  const {return(m_numSlotsBufferName);};
        std::string BluetoothExec::GetSyncStartIndicesBufferName()          const {return(m_syncStartIndicesBufferName);};
        std::string BluetoothExec::GetPduStartIndexBufferName()             const {return(m_PduStartIndexResultBufferName);};
        std::string BluetoothExec::GetPacketTypeBufferName()                const {return(m_PacketTypeResultBufferName);};
        std::string BluetoothExec::GetPduLengthOctetsBufferName()           const {return(m_PduLengthOctetsResultBufferName);};
        std::string BluetoothExec::GetDisablePduLengthMaskBufferName()      const {return(m_disablePduLengthMaskBufferName);};
        std::string BluetoothExec::GetValidSyncBufferName()                 const {return(m_validSyncBufferName);};
        std::string BluetoothExec::GetDemodSignalBufferName()               const {return(m_DemodSignalBufferName);};
        std::string BluetoothExec::GetDemodSignalDataStrucBufferName()      const {return(m_DemodSignalDataStrucBufferName);};
        std::string BluetoothExec::GetFxCcfBufferName()                     const {return(m_FxCcfBufferName);};
        std::string BluetoothExec::GetFxCcfDataStrucBufferName()            const {return(m_FxCcfDataStrucBufferName);};
        std::string BluetoothExec::GetdFxMaxValuesBufferName()              const {return(m_dFxMaxValuesBufferName);};
        std::string BluetoothExec::GetdFxMaxValuesDataStrucBufferName()     const {return(m_dFxMaxValuesStrucBufferName);};
        std::string BluetoothExec::GetFnBufferName()                        const {return(m_FnBufferName);};
        std::string BluetoothExec::GetFnDataStrucBufferName()               const {return(m_FnDataStrucBufferName);};
        std::string BluetoothExec::GetDriftPer50usBufferName()              const {return(m_DriftPer50usBufferName);};
        std::string BluetoothExec::GetDriftPer50usDataStrucBufferName()     const {return(m_DriftPer50usDataStrucBufferName);};
        
        std::string BluetoothExec::GetExecName()             const {return(m_execName);};


        ///////////////////////////////////////////////
        //              Set functions                //
        ///////////////////////////////////////////////
        
        //Set Signal Description 
        void BluetoothExec::SignalSetSampleRate(const FloatS captureSampleRate)   {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_signalSampleRate = captureSampleRate;};
        void BluetoothExec::SignalSetSymbolRate(const BLUETOOTH_TYPE symbolRate)  {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_symbolRateEnum = symbolRate; setSymbolRateValue();};

        //Set Demodulation Specific Configuration
        void BluetoothExec::DemodSetDebug(const int debugLevel)                                             {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_demodDebug = debugLevel;};
        void BluetoothExec::DemodSetExpectedNumComplexSamples(const unsigned expectedNumComplexSamples)     {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_expectedNumComplexSamples = expectedNumComplexSamples;};

        void BluetoothExec::DemodSetBurstStartOffset(const IntS input)          {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_burstStartOffset = input;};
        void BluetoothExec::DemodSetNumBurstsToBeAnalyzed(const IntS input)     {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_numberOfBurstsToAnalyze = input;};
        void BluetoothExec::DemodEnablePacketLengthPduMask(const BoolS input)   {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_disablePacketLengthMask = !input;}; //negating bc internal demod variable is a disable true/false
        
        //Set Demodulation Results Settings
        void BluetoothExec::DemodEnableMeasuredTimeDomainResult(bool setFlagBool)      {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodMeasuredTimeDomainResult = setFlagBool;};
        
        void BluetoothExec::setSymbolRateValue()
        {
            m_symbolRateValue = 1e6;
            if (m_symbolRateEnum == BLUETOOTH_LE_2M)
                m_symbolRateValue = 2e6;
        }

        void BluetoothExec::DemodResetCalcSerialNumber()   {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_calcSerialNumber = 0;};
        

        ///////////////////////////////////////////////
        //              Get functions                //
        ///////////////////////////////////////////////
        
        // GET -- Signal Description 
        double                          BluetoothExec::SignalGetSampleRate()         const {return(m_signalSampleRate);};
        BLUETOOTH_TYPE                  BluetoothExec::SignalGetSymbolRateEnum()     const {return(m_symbolRateEnum);};
        double                          BluetoothExec::SignalGetSymbolRateValue()    const {return(m_symbolRateValue);};

        // GET -- Demodulation Specific Configuration
        int       BluetoothExec::DemodGetDebug()                         const {return(m_demodDebug);};    
        unsigned  BluetoothExec::DemodGetExpectedNumComplexSamples()     const {return(m_expectedNumComplexSamples);};

        int     BluetoothExec::DemodGetBurstStartOffset()           const {return(m_burstStartOffset);};
        int     BluetoothExec::DemodGetNumBurstsToBeAnalyzed()      const {return(m_numberOfBurstsToAnalyze);};
        bool    BluetoothExec::DemodIsEnabledPacketLengthPduMask()  const {return(m_disablePacketLengthMask);};
         
        // GET -- Demodulation Results Settings 
        bool BluetoothExec::DemodIsEnabledMeasuredTimeDomainResult()    const {return(m_enableDemodMeasuredTimeDomainResult);}; 
        
        int BluetoothExec::DemodGetCalcSerialNumber()             const {return(m_calcSerialNumber);};


        void BluetoothExec::Prepare()
        {
            CalcGuard(); 
            //Create the results buffer 
            //NOTE: the data type used by DATABUFF.Create() must match that used in BufferHandle, otherwise a new buffer will be created and there might be helgrind issues (thread race conditions!)
            StringS resultsBuffName;

            resultsBuffName = StringS (this->GetRsltBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetBurstPowerBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetBurstPeakPowerBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetF0BufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetdFxAverageBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetMaxDriftPer50usBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetMaxDriftFromPreambleBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetBurstDurationBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetBurstStartIndicesBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetNumSlotsBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetSyncStartIndicesBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetPduStartIndexBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetPacketTypeBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetPduLengthOctetsBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetValidSyncBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetDemodSignalBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");
            resultsBuffName = StringS (this->GetDemodSignalDataStrucBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetFxCcfBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");
            resultsBuffName = StringS (this->GetFxCcfDataStrucBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetdFxMaxValuesBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");
            resultsBuffName = StringS (this->GetdFxMaxValuesDataStrucBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetFnBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");
            resultsBuffName = StringS (this->GetFnDataStrucBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

            resultsBuffName = StringS (this->GetDriftPer50usBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");
            resultsBuffName = StringS (this->GetDriftPer50usDataStrucBufferName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");

        }// Prepare()

        
        void BluetoothExec::UpdateCaptureParams()
        {
            if(CalcSamples() > 0)
            {
                DemodSetExpectedNumComplexSamples(CalcSamples()); 
                // std::cout<<"CalcSamples() "<<CalcSamples()<<std::endl;
            }
            else
            {
                DemodSetExpectedNumComplexSamples(CaptureSamples()); 
                // std::cout<<"CaptureSamples() "<<CaptureSamples()<<std::endl;
            }

            if(SampleRate() > 0)
            {
                SignalSetSampleRate(SampleRate()); //user defined
            }
            else
            {
                SignalSetSampleRate(CaptureSampleRate()); //hw defined
            }
                
            DATABUFF.AssignExecObject(CaptureName().c_str(), getName().c_str(), DATABUFF_PER_PIN);

            if(!IsCalcEnabled()) {
                return;
             }

            if(!(SignalGetSampleRate() > 0))
            {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "BluetoothExec::UpdateCaptureParams()->ERROR->Invalid signal sample rate!", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
            }
            if(!(DemodGetExpectedNumComplexSamples() > 0))
            {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "BluetoothExec::UpdateCaptureParams()->ERROR->Invalid expected number of samples to be captured! Please check the digitizer settings.", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
            }

            m_calcSItes = GetActiveCalcSites().GetNumSites();

            UpdateMaxNumBursts(0, 0, 0, 0, 0, 0, true);

            m_inputCaptureSamples = m_expectedNumComplexSamples*2; 

            m_calcSerialNumber++; //used to sync calc and results objects, see BluetoothResults::BluetoothResultsImpl::checkCalcSync()


        }// UpdateCaptureParams()

        void BluetoothExec::UpdateMaxNumBursts(const int numBursts, const int numDemodSignalBufferSize, const int numFxccfBufferSize, const int numdFxMaxValuesBufferSize, const int numFnBufferSize, const int numdriftPer50usBufferSize, bool init)
        {
            LTXC::Cosmos::Mutex::Lock lock(m_BarrierMutex);
            if(numBursts > m_BurstNumCount)
                m_BurstNumCount = numBursts;
            if(numDemodSignalBufferSize > m_DemodSignalBufferSizeCount)
                m_DemodSignalBufferSizeCount = numDemodSignalBufferSize;
            if(numFxccfBufferSize > m_FxccfBufferSizeCount)
                m_FxccfBufferSizeCount = numFxccfBufferSize;
            if(numdFxMaxValuesBufferSize > m_dFxMaxValuesBufferSizeCount)
                m_dFxMaxValuesBufferSizeCount = numdFxMaxValuesBufferSize;
            if(numFnBufferSize > m_FnBufferSizeCount)
                m_FnBufferSizeCount = numFnBufferSize;
            if(numdriftPer50usBufferSize > m_driftPer50usBufferSizeCount)
                m_driftPer50usBufferSizeCount = numdriftPer50usBufferSize;
            if(init)
            {   
                m_SiteCount = 0;
                m_BurstNumCount = 0;
                m_DemodSignalBufferSizeCount = 0;
                m_FxccfBufferSizeCount = 0;
                m_dFxMaxValuesBufferSizeCount = 0;
                m_FnBufferSizeCount = 0;
                m_driftPer50usBufferSizeCount = 0;
            }
            else if(m_SiteCount>=m_calcSItes-1)
            {
                m_wakeUp.broadcast(); //wakeup waiting threads
                m_SiteCount++;
            }
            else
            {
                m_SiteCount++;
            }
        }

        bool BluetoothExec::WaitAllThreads()
        {
            bool timedOut = false;
            LTXC::Cosmos::MicroSecDelay timeOut(50000000);
            
            LTXC::Cosmos::Mutex::Lock lock(m_BarrierMutex);

            if(m_SiteCount<m_calcSItes)
            {
                while(true) 
                {
                    if(m_SiteCount == m_calcSItes)
                        break;
                    if(timeOut.isDone())
                    {
                        timedOut = true;
                        break;
                    }
                    m_wakeUp.wait(m_BarrierMutex, timeOut); 
                }
            }
            lock.unlock();
            return timedOut;
        }


        int BluetoothExec::GetMaxNumBursts()
        {
            LTXC::Cosmos::Mutex::Lock lock(m_BurstNumMutex);
            return(m_BurstNumCount);
        }
        int BluetoothExec::GetMaxDemodSignalBufferSize()
        {
            LTXC::Cosmos::Mutex::Lock lock(m_BurstNumMutex);
            return(m_DemodSignalBufferSizeCount);
        }
        int BluetoothExec::GetMaxFxccfBufferSize()
        {
            LTXC::Cosmos::Mutex::Lock lock(m_BurstNumMutex);
            return(m_FxccfBufferSizeCount);
        }
        int BluetoothExec::GetMaxdFxMaxValuesBufferSize()
        {
            LTXC::Cosmos::Mutex::Lock lock(m_BurstNumMutex);
            return(m_dFxMaxValuesBufferSizeCount);
        }
        int BluetoothExec::GetMaxFnBufferSize()
        {
            LTXC::Cosmos::Mutex::Lock lock(m_BurstNumMutex);
            return(m_FnBufferSizeCount);
        }
        int BluetoothExec::GetMaxdriftPer50usBufferSize()
        {
            LTXC::Cosmos::Mutex::Lock lock(m_BurstNumMutex);
            return(m_driftPer50usBufferSizeCount);
        }
  			  

        void BluetoothExec::CreateBuffer(StringS resultsBuffName, StringS resultsBuffAttType, StringS resultsBuffAttName)
        {
            if(!DATABUFF.IsInContext(resultsBuffName))
            {
                //std::cout<<"not in CONTEXT (New run)" << std::endl;
                DATABUFF.Create(resultsBuffName, DATABUFF_DOUBLE_DATA); 
                DATABUFF.SetAttribute(resultsBuffName, resultsBuffAttType, resultsBuffAttName);
                DATABUFF.ReenableExecution(resultsBuffName);
            }
            else
            {
                //std::cout<<"IN CONTEXT (buffer already exists)" << std::endl;
                DATABUFF.ReleaseStorage(resultsBuffName);
            }
        }

        /* API to clear the data buffers that sit behind the respective calcs; does not remove the calc objects */
        void BluetoothExec::ClearCalcBuffers()
        {
            CalcGuard();
            RemoveResultsDataBuffers();
        }

        void BluetoothExec::RemoveResultsDataBuffers()
        {
            CalcGuard();
            std::set<StringS> buffNames;
            StringS resName = StringS (GetRsltBufferName().c_str());
            
            buffNames.insert(resName);

            resName = StringS (GetBurstPowerBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetBurstPeakPowerBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetF0BufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetdFxAverageBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetMaxDriftPer50usBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetMaxDriftFromPreambleBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetBurstDurationBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetBurstStartIndicesBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetNumSlotsBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetSyncStartIndicesBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetPduStartIndexBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetPacketTypeBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetPduLengthOctetsBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetValidSyncBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetDemodSignalBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetDemodSignalDataStrucBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetFxCcfBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetFxCcfDataStrucBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetdFxMaxValuesBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetdFxMaxValuesDataStrucBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetFnBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetFnDataStrucBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetDriftPer50usBufferName().c_str());
            
            buffNames.insert(resName);
            resName = StringS (GetDriftPer50usDataStrucBufferName().c_str());
            
            buffNames.insert(resName);

            for (auto it = buffNames.begin(); it != buffNames.end(); ++it)
            {
                DATABUFF.ReleaseStorage(*it);

                if (DATABUFF.GetDataSize(*it) != 0){
                    std::string msg = "In BluetoothExec::RemoveResultsDataBuffers() results buffer " + std::string(*it) + " not cleared for, Size = " + std::to_string(DATABUFF.GetDataSize(*it));
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str());
                    }
            }
        }// RemoveResultsDataBuffers()


        /////////////////////////////////////////////////////////////////////////////////////////////
        ////                   User Code --- Thread-safe execution only                          ////
        /////////////////////////////////////////////////////////////////////////////////////////////
        void BluetoothExec::userCode(LTXC::DataBuffer::BufferHandle &buff)
        {
            if(!IsCalcEnabled()) {
                UpdateMaxNumBursts(0, 0, 0, 0, 0, 0); //make sure we bump up site counter to prevent threads from being locked up. This MUST be done at any exit point inside Exec that happens before a call to WaitAllThreads().
                // NOTE:  ReleaseGuard() must be the last call before return!
                ReleaseGuard(buff);
                return;
            }

            int uId = buff.getPinId().getUniqueId();

            TimeStamper::Stamp(CalcName()+"_Begin_"+std::to_string(uId));
  
            LTXC::Cosmos::CpuTickTime startTick;
            
            const bool backgroundedCalcBool = true;
            
            const double *cptr = buff.getConstDblArray();

            LTXC::DataBuffer::BufferHandle offsetBuff(LTXC::DataBuffer::get().getDataBuffer(OffsetName().c_str(), buff.getPinId(), false, LTXC::DataBuffer::DblData ));
            auto const *offsetArray = offsetBuff.getConstDblArray();
            auto offset = static_cast<int>(offsetArray[0]) * 2; //x2 because sample is complex
            cptr = cptr + offset;

           
            // Setup Demod //
            wFft                fftAlgorithm;
            
            
            TimeStamper::Stamp("      "+CalcName()+"_ProcessStart_"+std::to_string(uId));
            int blah = buff.waitForCompletion(1000);
            if(blah == 0)
            {
                UpdateMaxNumBursts(0, 0, 0, 0, 0, 0); //make sure we bump up site counter to prevent threads from being locked up. This MUST be done at any exit point inside Exec that happens before a call to WaitAllThreads().
                // NOTE:  ReleaseGuard() must be the last call before return (COSMOS_USER_THROW() acts as a return but does not show up as a popup to the user)
                ReleaseGuard(buff);
                COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "BluetoothExec:userCode()->ERROR->Data timeout.", "");
            }
            TimeStamper::Stamp("      "+CalcName()+"_DataIsReady_StartingCalc_"+std::to_string(uId)); 
            
            unsigned dataSizeRetrieved(buff.waitForAvailable(m_inputCaptureSamples, 10));
            
            std::vector<BtBurst> BurstsOut;
            // TimeStamper::Stamp(CalcName()+"_Start_BtBurstDetectionDecimate_"+std::to_string(uId));

            try{
                BtBurstDetectionDecimate(cptr, m_inputCaptureSamples, m_signalSampleRate, BurstsOut);
                // TimeStamper::Stamp(CalcName()+"_Stop_BtBurstDetectionDecimate_"+std::to_string(uId)); 
            }
            catch(...)
            {
               std::cout<<"ERROR ---->>>>>>>> BtBurstDetectionDecimate()"<<std::endl;
            }

            int minburst = m_burstStartOffset;
            int maxburst = m_numberOfBurstsToAnalyze;

            if (minburst >= BurstsOut.size())
                minburst = 0;

            if (maxburst < 0)
                maxburst = BurstsOut.size() - 1;
            else
                maxburst = minburst + m_numberOfBurstsToAnalyze - 1;

            if (maxburst >= BurstsOut.size())
                maxburst = BurstsOut.size() - 1;

            std::vector<BtLeData> demodData;
            demodData.resize(BurstsOut.size()); // Going to measure all the bursts

            
            int originalFilterSize;
            unsigned osr = (unsigned)round(m_signalSampleRate/m_symbolRateValue);

            const std::vector< std::complex<double> > hFilterFftDummy = {std::complex<double>(0.0,0.0)};
            const std::vector< std::complex<double> > hFilterFft = BurstsOut.size() > 0 ? BtLeDesignFilterBackgrounded(originalFilterSize, m_symbolRateValue, m_signalSampleRate, &fftAlgorithm) : hFilterFftDummy;


            bool bluetoothCalcDonePerBurst = false;
            bool bluetoothCalcDone = false;
            int burstsAnalyzed = 0;

            int actualNumBurstsAnalyzed = 0;
            int DemodSignalBufferSize = 0;
            int FxccfBufferSize = 0;
            int dFxMaxValuesBufferSize = 0;
            int FnBufferSize = 0;
            int driftPer50usBufferSize = 0;
            std::vector<int> activeBurstID(1,0);
            if(maxburst-minburst+1>0)
                activeBurstID.resize(maxburst-minburst+1, 0);

            for (int i = minburst; i <= maxburst; i++)
            {
                demodData[i - minburst].burstStartIndex      = BurstsOut[i].startIndex;
                demodData[i - minburst].dFxAverage           = 0.0;
                demodData[i - minburst].maxDriftPer50us      = 0.0;
                demodData[i - minburst].maxDriftFromPreamble = 0.0;
                demodData[i - minburst].disablePduLengthMask = m_disablePacketLengthMask;
                demodData[i - minburst].symbolRate           = m_symbolRateValue;

                // printf("BluetoothExec::userCode>>>>  i: %i burstTime.size(): %i duration %f numSlots %i startIndex %i stopIndex %i busrtLength %i symbolRate %f minburst %i maxburst %i demodData.size() %i\n", i, (int)BurstsOut[i].burstTime.size(), (double)BurstsOut[i].duration, (int)BurstsOut[i].numSlots, (int)BurstsOut[i].startIndex, (int)BurstsOut[i].stopIndex, (int)BurstsOut[i].stopIndex-(int)BurstsOut[i].startIndex, (double)m_symbolRateValue, (int)minburst, (int)maxburst, (int)demodData.size());
                // TimeStamper::Stamp(CalcName()+"burstID: "+std::to_string(i)+"_Start_BtLeBurstDemodulation_"+std::to_string(uId));
                bluetoothCalcDonePerBurst = false;
                if(BurstsOut[i].burstTime.size() !=0 && BurstsOut[i].duration!=0)
                {
                                BtLeBurstDemodulation(BurstsOut[i].burstTime, m_signalSampleRate, BurstsOut[i].duration, BurstsOut[i].numSlots,
                                                    demodData[i - minburst], &fftAlgorithm, backgroundedCalcBool, hFilterFft, originalFilterSize, bluetoothCalcDonePerBurst);
                }
                // TimeStamper::Stamp(CalcName()+"burstID: "+std::to_string(i)+"_Stop_BtLeBurstDemodulation_"+std::to_string(uId));
                demodData[burstsAnalyzed].burstStartIndex = BurstsOut[i].startIndex;

                if(bluetoothCalcDonePerBurst)
                {   
                    bluetoothCalcDone = true;
                    activeBurstID[actualNumBurstsAnalyzed] = i - minburst;
                    actualNumBurstsAnalyzed++;
                    DemodSignalBufferSize += demodData[i - minburst].demodfsk.size();
                    FxccfBufferSize += demodData[i - minburst].Fxccf.size();
                    dFxMaxValuesBufferSize += demodData[i - minburst].dFxMaxValues.size();
                    FnBufferSize += demodData[i - minburst].Fn.size();
                    driftPer50usBufferSize += demodData[i - minburst].driftPer50us.size();
                }

                burstsAnalyzed++;
            }
            bool waitForThreadsTimeout = false;
            UpdateMaxNumBursts(actualNumBurstsAnalyzed, DemodSignalBufferSize, FxccfBufferSize, dFxMaxValuesBufferSize, FnBufferSize, driftPer50usBufferSize);
            burstsAnalyzed =		actualNumBurstsAnalyzed;	
            // TimeStamper::Stamp("      "+CalcName()+"_BtLeBurstDemodulation_"+std::to_string(uId));
           
            waitForThreadsTimeout = WaitAllThreads();

            if(waitForThreadsTimeout)
            {
                ReleaseGuard(buff);
                return;
            }

            // std::cout<<"PerSite...! actualNumBurstsAnalyzed = "<< actualNumBurstsAnalyzed  <<std::endl;
            // std::cout<<"PerSite...! DemodSignalBufferSize = "<< DemodSignalBufferSize  <<std::endl;
            // std::cout<<"PerSite...! FxccfBufferSize = "<< FxccfBufferSize  <<std::endl;
            // std::cout<<"PerSite...! dFxMaxValuesBufferSize = "<< dFxMaxValuesBufferSize  <<std::endl;
            // std::cout<<"PerSite...! FnBufferSize = "<< FnBufferSize  <<std::endl;
            // std::cout<<"PerSite...! driftPer50usBufferSize! = "<< driftPer50usBufferSize  <<std::endl;

            int nburst = GetMaxNumBursts() ;      
            int MaxDemodSignalBufferSize = GetMaxDemodSignalBufferSize();
            int MaxFxccfBufferSize = GetMaxFxccfBufferSize();
            int MaxdFxMaxValuesBufferSize = GetMaxdFxMaxValuesBufferSize();
            int MaxFnBufferSize = GetMaxFnBufferSize();
            int MaxdriftPer50usBufferSize = GetMaxdriftPer50usBufferSize();
            // std::cout<<"Max expected Bursts Analyzed! = "<< GetMaxNumBursts()  <<std::endl;
            // std::cout<<"MaxDemodSignalBufferSize! = "<< GetMaxDemodSignalBufferSize()  <<std::endl;
            // std::cout<<"MaxFxccfBufferSize! = "<< GetMaxFxccfBufferSize()  <<std::endl;
            // std::cout<<"MaxdFxMaxValuesBufferSize! = "<< GetMaxdFxMaxValuesBufferSize()  <<std::endl;
            // std::cout<<"MaxFnBufferSize! = "<< GetMaxFnBufferSize()  <<std::endl;
            // std::cout<<"MaxdriftPer50usBufferSize! = "<< GetMaxdriftPer50usBufferSize()  <<std::endl;

            ///////////////////////////////////////////////
            //                  Results                  //
            ///////////////////////////////////////////////
            int tmpTotalSize = 0;
            int tmpIndex = 0;
            bool packetType1 = false;
            bool packetType2 = false;
            int bnum = 0;

            
            if(bluetoothCalcDone)
            {
                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_rsltBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(BLUETOOTH_CALC_DONE+1,1);
                double *rsltDataPtr(rsltBuffer.getDblArray());
                rsltDataPtr[BLUETOOTH_OVERSAMPLING_RATIO] = (unsigned)MATH.Round(m_signalSampleRate / m_symbolRateValue);
                rsltDataPtr[BLUETOOTH_BURSTS_ANALYZED] = burstsAnalyzed;
                rsltDataPtr[BLUETOOTH_CALC_DONE] = bluetoothCalcDone;
                rsltBuffer.setDataComplete(true);
                // printf("Results... OSR %f numBursts %i sampleRate %f symbolRate %f\n", (double)rsltDataPtr[BLUETOOTH_OVERSAMPLING_RATIO], (int)rsltDataPtr[BLUETOOTH_BURSTS_ANALYZED], (double)rsltDataPtr[BLUETOOTH_SAMPLE_RATE], (double)rsltDataPtr[BLUETOOTH_SYMBOL_RATE]);
                
                LTXC::DataBuffer::BufferHandle BurstPowerBuffer( LTXC::DataBuffer::get().getDataBuffer(m_BurstPowerResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                BurstPowerBuffer.setArraySize(nburst,1);
                double *BurstPowerDataPtr(BurstPowerBuffer.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++) 
                {
                    bnum = activeBurstID[i];
                    BurstPowerDataPtr[i] = demodData[bnum].burstPower;
                    // printf("    burstID %i BurstPowerDataPtr %f\n", (int)bnum, (double)BurstPowerDataPtr[bnum]);
                    // printf("  i %i  burstID %i BurstPowerDataPtr %f\n", i, (int)bnum, (double)BurstPowerDataPtr[i]);
                }
                BurstPowerBuffer.setDataComplete(true);
                
                LTXC::DataBuffer::BufferHandle BurstPeakPowerBuffer( LTXC::DataBuffer::get().getDataBuffer(m_BurstPeakPowerResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                BurstPeakPowerBuffer.setArraySize(nburst,1);
                double *BurstPeakPowerDataPtr(BurstPeakPowerBuffer.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++) 
                {
                    bnum = activeBurstID[i];
                    BurstPeakPowerDataPtr[i] = demodData[bnum].burstPeakPower; 
                    // printf("    . burstID %i BurstPeakPowerDataPtr %f\n", (int)bnum, (double)BurstPeakPowerDataPtr[bnum]);
                    // printf("  i %i  burstID %i BurstPeakPowerDataPtr %f\n", i, (int)bnum, (double)BurstPeakPowerDataPtr[i]);
                }
                BurstPeakPowerBuffer.setDataComplete(true);
            
                LTXC::DataBuffer::BufferHandle F0Buffer( LTXC::DataBuffer::get().getDataBuffer(m_F0ResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                F0Buffer.setArraySize(nburst,1);
                double *F0BufferDataPtr(F0Buffer.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++) 
                {
                    bnum = activeBurstID[i];
                    F0BufferDataPtr[i] = demodData[bnum].f0;
                    // printf("    .. burstID %i F0BufferDataPtr %f\n", (int)bnum, (double)F0BufferDataPtr[bnum]);
                }
                F0Buffer.setDataComplete(true);

                LTXC::DataBuffer::BufferHandle BurstDurationBuffer( LTXC::DataBuffer::get().getDataBuffer(m_BurstDurationBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                BurstDurationBuffer.setArraySize(nburst,1);
                double *BurstDurationDataPtr(BurstDurationBuffer.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++) 
                {
                    bnum = activeBurstID[i];
                    BurstDurationDataPtr[i] = demodData[bnum].burstDuration;
                    // printf("    ...... burstID %i BurstDurationDataPtr %f\n", (int)bnum, (double)BurstDurationDataPtr[bnum]);
                }
                BurstDurationBuffer.setDataComplete(true);

                LTXC::DataBuffer::BufferHandle BurstStartIndicesBuffer( LTXC::DataBuffer::get().getDataBuffer(m_BurstStartIndicesBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                BurstStartIndicesBuffer.setArraySize(nburst,1);
                double *BurstStartIndicesDataPtr(BurstStartIndicesBuffer.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++) 
                {
                    bnum = activeBurstID[i];
                    BurstStartIndicesDataPtr[i] = demodData[bnum].burstStartIndex;
                    // printf("    ....... burstID %i BurstStartIndicesDataPtr %f\n", (int)bnum, (double)BurstStartIndicesDataPtr[bnum]);
                }
                BurstStartIndicesBuffer.setDataComplete(true);

                LTXC::DataBuffer::BufferHandle numSlotsBuffer( LTXC::DataBuffer::get().getDataBuffer(m_numSlotsBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                numSlotsBuffer.setArraySize(nburst,1);
                double *numSlotsDataPtr(numSlotsBuffer.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++) 
                {
                    bnum = activeBurstID[i];
                    numSlotsDataPtr[i] = demodData[bnum].numSlots;
                    // printf("    ........ burstID %i numSlotsDataPtr %f\n", (int)bnum, (double)numSlotsDataPtr[bnum]);
                }
                numSlotsBuffer.setDataComplete(true);

                LTXC::DataBuffer::BufferHandle syncStartIndicesBuffer( LTXC::DataBuffer::get().getDataBuffer(m_syncStartIndicesBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                syncStartIndicesBuffer.setArraySize(nburst,1);
                double *syncStartIndicesDataPtr(syncStartIndicesBuffer.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++)
                {
                    bnum = activeBurstID[i];
                    syncStartIndicesDataPtr[i] = demodData[bnum].preambleStartIndex;
                    // printf("    ......... burstID %i syncStartIndicesDataPtr %f\n", (int)bnum, (double)syncStartIndicesDataPtr[bnum]);
                }
                syncStartIndicesBuffer.setDataComplete(true);

                LTXC::DataBuffer::BufferHandle PduStartIndexBuffer( LTXC::DataBuffer::get().getDataBuffer(m_PduStartIndexResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                PduStartIndexBuffer.setArraySize(nburst,1);
                double *PduStartIndexBufferDataPtr(PduStartIndexBuffer.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++)
                {
                    bnum = activeBurstID[i];
                    PduStartIndexBufferDataPtr[i] = demodData[bnum].pduStartIndex;
                    // printf("    .......... burstID %i PduStartIndexBufferDataPtr %f\n", (int)bnum, (double)PduStartIndexBufferDataPtr[bnum]);
                }
                PduStartIndexBuffer.setDataComplete(true);

                LTXC::DataBuffer::BufferHandle PacketTypeBuffer( LTXC::DataBuffer::get().getDataBuffer(m_PacketTypeResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                PacketTypeBuffer.setArraySize(nburst,1);
                double *PacketTypeDataPtr(PacketTypeBuffer.getDblArray());
                packetType1 = false;
                packetType2 = false;
                for (int i = 0; i < burstsAnalyzed; i++) 
                {
                    bnum = activeBurstID[i];
                    PacketTypeDataPtr[i] = demodData[bnum].pduType;
                    if(demodData[bnum].pduType == 1) //0x0F
                        packetType1 = true;
                    else if(demodData[bnum].pduType == 2) //0xAA
                        packetType2 = true;
                }
                PacketTypeBuffer.setDataComplete(true);

                LTXC::DataBuffer::BufferHandle PduLengthOctetsBuffer( LTXC::DataBuffer::get().getDataBuffer(m_PduLengthOctetsResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                PduLengthOctetsBuffer.setArraySize(nburst,1);
                double *PduLengthOctetsBufferDataPtr(PduLengthOctetsBuffer.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++) 
                {
                    bnum = activeBurstID[i];
                    PduLengthOctetsBufferDataPtr[i] = demodData[bnum].pduLengthOctets;
                    // printf("    ............ burstID %i PduLengthOctetsBufferDataPtr %f\n", (int)bnum, (double)PduLengthOctetsBufferDataPtr[bnum]);
                }
                PduLengthOctetsBuffer.setDataComplete(true);

                LTXC::DataBuffer::BufferHandle validSyncBufferName( LTXC::DataBuffer::get().getDataBuffer(m_validSyncBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                validSyncBufferName.setArraySize(nburst,1);
                double *validSyncDataPtr(validSyncBufferName.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++) 
                {
                    bnum = activeBurstID[i];
                    validSyncDataPtr[i] = demodData[bnum].validSync;
                    // printf("    .............. burstID %i validSyncDataPtr %f\n", (int)bnum, (double)validSyncDataPtr[bnum]);
                }
                validSyncBufferName.setDataComplete(true);

                LTXC::DataBuffer::BufferHandle DemodSignalBufferDataStruc( LTXC::DataBuffer::get().getDataBuffer(m_DemodSignalDataStrucBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData));    
                DemodSignalBufferDataStruc.setArraySize(nburst,1);
                double *DemodSignalDataStrucDataPtr(DemodSignalBufferDataStruc.getDblArray());
                // FLATTENED OUT !!!!!!!!!!!!!!!!!!!!
                LTXC::DataBuffer::BufferHandle DemodSignalBuffer( LTXC::DataBuffer::get().getDataBuffer(m_DemodSignalBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                
                DemodSignalBuffer.setArraySize(MaxDemodSignalBufferSize,1);
                double *DemodSignalDataPtr(DemodSignalBuffer.getDblArray());
                tmpIndex = 0;
                for (int j = 0; j < burstsAnalyzed; j++) 
                {
                    bnum = activeBurstID[j];
                    DemodSignalDataStrucDataPtr[j] = (double)demodData[bnum].demodfsk.size();
                    for (int i = 0; i < demodData[bnum].demodfsk.size(); i++)
                    {
                        DemodSignalDataPtr[tmpIndex] = demodData[bnum].demodfsk[i];
                        tmpIndex++;
                    }
                }
                DemodSignalBuffer.setDataComplete(true);
                DemodSignalBufferDataStruc.setDataComplete(true);
            }
            else
            {
                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_rsltBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(BLUETOOTH_CALC_DONE+1,1);
                double *rsltDataPtr(rsltBuffer.getDblArray());
                rsltDataPtr[BLUETOOTH_OVERSAMPLING_RATIO] = (unsigned)MATH.Round(m_signalSampleRate / m_symbolRateValue);
                rsltDataPtr[BLUETOOTH_BURSTS_ANALYZED] = 0;
                rsltDataPtr[BLUETOOTH_CALC_DONE] = false;
                rsltBuffer.setDataComplete(true);

                LTXC::DataBuffer::BufferHandle BurstPowerBuffer( LTXC::DataBuffer::get().getDataBuffer(m_BurstPowerResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle BurstPeakPowerBuffer( LTXC::DataBuffer::get().getDataBuffer(m_BurstPeakPowerResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle F0Buffer( LTXC::DataBuffer::get().getDataBuffer(m_F0ResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle BurstDurationBuffer( LTXC::DataBuffer::get().getDataBuffer(m_BurstDurationBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle BurstStartIndicesBuffer( LTXC::DataBuffer::get().getDataBuffer(m_BurstStartIndicesBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle numSlotsBuffer( LTXC::DataBuffer::get().getDataBuffer(m_numSlotsBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle syncStartIndicesBuffer( LTXC::DataBuffer::get().getDataBuffer(m_syncStartIndicesBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData));
                LTXC::DataBuffer::BufferHandle PduStartIndexBuffer( LTXC::DataBuffer::get().getDataBuffer(m_PduStartIndexResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData));
                LTXC::DataBuffer::BufferHandle PacketTypeBuffer( LTXC::DataBuffer::get().getDataBuffer(m_PacketTypeResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle PduLengthOctetsBuffer( LTXC::DataBuffer::get().getDataBuffer(m_PduLengthOctetsResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData));
                LTXC::DataBuffer::BufferHandle validSyncBufferName( LTXC::DataBuffer::get().getDataBuffer(m_validSyncBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle DemodSignalBufferDataStruc( LTXC::DataBuffer::get().getDataBuffer(m_DemodSignalDataStrucBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle DemodSignalBuffer( LTXC::DataBuffer::get().getDataBuffer(m_DemodSignalBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 

                BurstPowerBuffer.setDataComplete(true);
                BurstPeakPowerBuffer.setDataComplete(true);
                F0Buffer.setDataComplete(true);
                BurstDurationBuffer.setDataComplete(true);
                BurstStartIndicesBuffer.setDataComplete(true);
                numSlotsBuffer.setDataComplete(true);
                syncStartIndicesBuffer.setDataComplete(true);
                PduStartIndexBuffer.setDataComplete(true);
                PacketTypeBuffer.setDataComplete(true);
                PduLengthOctetsBuffer.setDataComplete(true);
                validSyncBufferName.setDataComplete(true);
                DemodSignalBufferDataStruc.setDataComplete(true);
                DemodSignalBuffer.setDataComplete(true);
            }


            // // Modulation Characteristics // //

            if(bluetoothCalcDone && (packetType1 || packetType2))
            {
                LTXC::DataBuffer::BufferHandle dFxAverageBuffer( LTXC::DataBuffer::get().getDataBuffer(m_dFxAverageBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                dFxAverageBuffer.setArraySize(nburst,1);
                double *dFxAverageDataPtr(dFxAverageBuffer.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++)
                {
                    bnum = activeBurstID[i];
                    dFxAverageDataPtr[i] = demodData[bnum].dFxAverage;
                    // printf("    ... burstID %i dFxAverageDataPtr %f\n", (int)bnum, (double)dFxAverageDataPtr[bnum]);
                }
                dFxAverageBuffer.setDataComplete(true);


                LTXC::DataBuffer::BufferHandle FxCcfBufferDataStruc( LTXC::DataBuffer::get().getDataBuffer(m_FxCcfDataStrucBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                FxCcfBufferDataStruc.setArraySize(nburst,1);

                LTXC::DataBuffer::BufferHandle FxCcfBuffer( LTXC::DataBuffer::get().getDataBuffer(m_FxCcfBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                FxCcfBuffer.setArraySize(nburst,0);

                double *FxCcfDataStrucDataPtr(FxCcfBufferDataStruc.getDblArray());
                // FLATTENED OUT !!!!!!!!!!!!!!!!!!!!
                FxCcfBuffer.setArraySize(MaxFxccfBufferSize,1);
                double *FxCcfDataPtr(FxCcfBuffer.getDblArray());
                tmpIndex = 0;
                for (int j = 0; j < burstsAnalyzed; j++)
                {
                    bnum = activeBurstID[j];
                    FxCcfDataStrucDataPtr[j] = (double)demodData[bnum].Fxccf.size();
                    for (int i = 0; i < demodData[bnum].Fxccf.size(); i++)
                    {
                        FxCcfDataPtr[tmpIndex] = demodData[bnum].Fxccf[i];
                        tmpIndex++;
                    }
                }
                FxCcfBuffer.setDataComplete(true);
                FxCcfBufferDataStruc.setDataComplete(true);

                LTXC::DataBuffer::BufferHandle dFxMaxValuesBufferDataStruc( LTXC::DataBuffer::get().getDataBuffer(m_dFxMaxValuesStrucBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                dFxMaxValuesBufferDataStruc.setArraySize(nburst,1);
                LTXC::DataBuffer::BufferHandle dFxMaxValuesBuffer( LTXC::DataBuffer::get().getDataBuffer(m_dFxMaxValuesBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData));
                double *dFxMaxValuesDataStrucDataPtr(dFxMaxValuesBufferDataStruc.getDblArray());
                // FLATTENED OUT !!!!!!!!!!!!!!!!!!!!
                dFxMaxValuesBuffer.setArraySize(MaxdFxMaxValuesBufferSize,0);
                double *dFxMaxValuesDataPtr(dFxMaxValuesBuffer.getDblArray());
                tmpIndex = 0;
                for (int j = 0; j < burstsAnalyzed; j++)
                {
                    bnum = activeBurstID[j];
                    dFxMaxValuesDataStrucDataPtr[j] = (double)demodData[bnum].dFxMaxValues.size();
                    for (int i = 0; i < demodData[bnum].dFxMaxValues.size(); i++)
                    {
                        dFxMaxValuesDataPtr[tmpIndex] = demodData[bnum].dFxMaxValues[i];
                        tmpIndex++;
                    }
                }
                dFxMaxValuesBuffer.setDataComplete(true);
                dFxMaxValuesBufferDataStruc.setDataComplete(true);
            }
            else
            {
                LTXC::DataBuffer::BufferHandle dFxAverageBuffer( LTXC::DataBuffer::get().getDataBuffer(m_dFxAverageBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle FxCcfBufferDataStruc( LTXC::DataBuffer::get().getDataBuffer(m_FxCcfDataStrucBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle FxCcfBuffer( LTXC::DataBuffer::get().getDataBuffer(m_FxCcfBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle dFxMaxValuesBufferDataStruc( LTXC::DataBuffer::get().getDataBuffer(m_dFxMaxValuesStrucBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle dFxMaxValuesBuffer( LTXC::DataBuffer::get().getDataBuffer(m_dFxMaxValuesBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData));
                
                dFxAverageBuffer.setDataComplete(true);
                FxCcfBufferDataStruc.setDataComplete(true);
                FxCcfBuffer.setDataComplete(true);
                dFxMaxValuesBufferDataStruc.setDataComplete(true);
                dFxMaxValuesBuffer.setDataComplete(true);
            }
            

            // // Drift // //

            if(bluetoothCalcDone && packetType2)
            {
                LTXC::DataBuffer::BufferHandle MaxDriftPer50usBuffer( LTXC::DataBuffer::get().getDataBuffer(m_MaxDriftPer50usResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                MaxDriftPer50usBuffer.setArraySize(nburst,1);

                double *MaxDriftPer50usDataPtr(MaxDriftPer50usBuffer.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++) 
                {
                    bnum = activeBurstID[i];
                    MaxDriftPer50usDataPtr[i] = demodData[bnum].maxDriftPer50us;
                }
                MaxDriftPer50usBuffer.setDataComplete(true);            


                LTXC::DataBuffer::BufferHandle MaxDriftFromPreambleBuffer( LTXC::DataBuffer::get().getDataBuffer(m_MaxDriftFromPreambleResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                MaxDriftFromPreambleBuffer.setArraySize(nburst,1);
                double *MaxDriftFromPreambleDataPtr(MaxDriftFromPreambleBuffer.getDblArray());
                for (int i = 0; i < burstsAnalyzed; i++)
                {
                    bnum = activeBurstID[i];
                    MaxDriftFromPreambleDataPtr[i] = demodData[bnum].maxDriftFromPreamble;
                }
                MaxDriftFromPreambleBuffer.setDataComplete(true);


                LTXC::DataBuffer::BufferHandle FnBufferDataStruc( LTXC::DataBuffer::get().getDataBuffer(m_FnDataStrucBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                FnBufferDataStruc.setArraySize(nburst,1);
                LTXC::DataBuffer::BufferHandle FnBuffer( LTXC::DataBuffer::get().getDataBuffer(m_FnBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                FnBuffer.setArraySize(nburst,0);
                double *FnDataStrucDataPtr(FnBufferDataStruc.getDblArray());
                // FLATTENED OUT !!!!!!!!!!!!!!!!!!!!
                FnBuffer.setArraySize(MaxFnBufferSize,1);
                double *FnDataPtr(FnBuffer.getDblArray());
                tmpIndex = 0;
                int sizeFn = 0;
                for (int j = 0; j < burstsAnalyzed; j++)
                {
                    bnum = activeBurstID[j];
                    sizeFn = demodData[bnum].Fn.size();
                    FnDataStrucDataPtr[j] = (double)sizeFn;
                    for (int i = 0; i < sizeFn; i++)
                    {
                        FnDataPtr[tmpIndex] = demodData[bnum].Fn[i];
                        tmpIndex++;
                    }
                }
                FnBuffer.setDataComplete(true);
                FnBufferDataStruc.setDataComplete(true);


                LTXC::DataBuffer::BufferHandle DriftPer50usBufferDataStruc( LTXC::DataBuffer::get().getDataBuffer(m_DriftPer50usDataStrucBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                DriftPer50usBufferDataStruc.setArraySize(nburst,1);
                LTXC::DataBuffer::BufferHandle DriftPer50usBuffer( LTXC::DataBuffer::get().getDataBuffer(m_DriftPer50usBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                DriftPer50usBuffer.setArraySize(nburst,0);
                double *DriftPer50usDataStrucDataPtr(DriftPer50usBufferDataStruc.getDblArray());
                // FLATTENED OUT !!!!!!!!!!!!!!!!!!!!
                DriftPer50usBuffer.setArraySize(MaxdriftPer50usBufferSize,1);
                double *DriftPer50usDataPtr(DriftPer50usBuffer.getDblArray());
                tmpIndex = 0;
                int sizeDriftPer50us = 0;
                for (int j = 0; j < burstsAnalyzed; j++)
                {
                    bnum = activeBurstID[j];
                    sizeDriftPer50us = demodData[bnum].driftPer50us.size();
                    DriftPer50usDataStrucDataPtr[j] = (double)sizeDriftPer50us;
                    for (int i = 0; i < sizeDriftPer50us; i++)
                    {
                        DriftPer50usDataPtr[tmpIndex] = demodData[bnum].driftPer50us[i];
                        tmpIndex++;
                    }
                }
                DriftPer50usBuffer.setDataComplete(true);
                DriftPer50usBufferDataStruc.setDataComplete(true);

            }
            else
            {
                LTXC::DataBuffer::BufferHandle FnBufferDataStruc( LTXC::DataBuffer::get().getDataBuffer(m_FnDataStrucBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle FnBuffer( LTXC::DataBuffer::get().getDataBuffer(m_FnBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle MaxDriftPer50usBuffer( LTXC::DataBuffer::get().getDataBuffer(m_MaxDriftPer50usResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle MaxDriftFromPreambleBuffer( LTXC::DataBuffer::get().getDataBuffer(m_MaxDriftFromPreambleResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle DriftPer50usBufferDataStruc( LTXC::DataBuffer::get().getDataBuffer(m_DriftPer50usDataStrucBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                LTXC::DataBuffer::BufferHandle DriftPer50usBuffer( LTXC::DataBuffer::get().getDataBuffer(m_DriftPer50usBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                
                FnBufferDataStruc.setDataComplete(true);
                FnBuffer.setDataComplete(true);
                MaxDriftPer50usBuffer.setDataComplete(true);    
                MaxDriftFromPreambleBuffer.setDataComplete(true);
                DriftPer50usBufferDataStruc.setDataComplete(true);
                DriftPer50usBuffer.setDataComplete(true);
            }
            
            TimeStamper::Stamp(CalcName()+"_End_"+std::to_string(uId));
        
            // NOTE:  ReleaseGuard() must be the last call before return!
            ReleaseGuard(buff);
        }; //userCode
    } //APPS
} //UTL
