#include "WlanTxCalcExec.h"
#include "channelizer.h"

namespace UTL {
    namespace APPS {

        WlanTxCalcExec::WlanTxCalcExec(std::string calcIdString, const PinM &MeasurePin): GenericCalcBuffered(calcIdString, MeasurePin)
                    , m_execName(calcIdString)
                    , m_evmResultBufferName(calcIdString + "_RESULT_EVM")        
                    , m_evmVsSymbolResultBufferName (calcIdString + "_RESULT_EVMVSSYMBOL")
                    , m_constellationResultBufferName (calcIdString + "_RESULT_CONSTELLATION")
                    , m_refConstellationResultBufferName (calcIdString + "_RESULT_REFCONSTELLATION")
                    , m_pilotMagVsSymbolResultBufferName (calcIdString + "_RESULT_PILOTMAGVSSYMBOL") 
                    , m_pilotPhaseVsSymbolResultBufferName (calcIdString + "_RESULT_PILOTPHASEVSSYMBOL") 
                    , m_channelMagResponseResultBufferName (calcIdString + "_RESULT_CHANNELRESPONSEMAG")
                    , m_frameSpectrumResultBufferName (calcIdString + "_RESULT_FRAMESPECTRUM")
        {
            //default options
        
            //Signal Description 
            m_signalDataCyclicPrefixLength  = CP_1_4TH; 
            m_signalPpduFormat              = HE_SU; 
            m_signalLtfLength               = HE_LTF_4X;
            m_signalBandwidth               = BW_80;
            m_signalSampleRate              = 0;

            // Demodulation Specific Configuration
            m_expectedNumComplexSamples             = 0;
            m_enableDemodPhaseTracking              = true;
            m_enableDemodMagnitudeTracking          = false;
            m_enableDemodTimingTracking             = false;
            m_demodPreComputeData                   = false;
            m_enableDemodResampler                  = false;
            m_enableDemodEqualizerSmoothing         = false;
            m_equalizerSmoothingSetNumSubcarriers   = 13;
            m_demodDebug                            = 0;

            // Demodulation Results Settings
            m_enableDemodConstellationResult            = false;
            m_enableDemodEvmVsSymbolResult              = false;
            m_enableDemodPilotMagVsSymbolResult         = false;
            m_enableDemodPilotPhaseVsSymbolResult       = false;
            m_enableDemodChannelMagResponseResult       = false;
            m_enableDemodFrameSpectrumResult            = false;
            m_enableDemodMeasuredTimeDomainResult       = false;
            m_enableDemodTimeDelayResult                = false;
            m_enableDemodSymClockErrorResult            = false;
            m_enableDemodIqErrorsResult                 = false;

            m_cfoCorrection = true;
            m_pulseSearch   = true;
            m_spectralInversion = false;
            m_dataEqualizer     = false;
            m_signalMapping = MOD_UNKNOWN;
            m_symbolTimeOffsetPercent = -3.125;

            m_frameTypeAndBw = NON_HT_20; //not defined by the use (internal use only)
            
            //Mask params
            // m_spectrumMaskBandwidth                 = 240e6;
            // m_userRequestedSpectrumMaskBandwidth    = 0;
            // m_effectiveSpectrumMaskBandwidth        = 0;
            // m_spectrumMaskNumberOfSamples           = 0;
            // m_spectrumMaskSampleRate                = 0;
            // m_spectrumMaskUsedRbw                   = 0;
            // m_enableSpectrumMask                    = false;
            // m_enableSpectrumMaskInternal            = false;
            // m_enableSpectrumForcedMaskInternal      = false;
        };
        
        // Buffer names
        std::string WlanTxCalcExec::GetEvmResultsBuffName()                   const {return(m_evmResultBufferName);};
        std::string WlanTxCalcExec::GetEvmVsSymbolBufferName()                const {return(m_evmVsSymbolResultBufferName);};
        std::string WlanTxCalcExec::GetConstellationBufferName()              const {return(m_constellationResultBufferName);};
        std::string WlanTxCalcExec::GetRefConstellationBufferName()           const {return(m_refConstellationResultBufferName);};
        std::string WlanTxCalcExec::GetPilotMagVsSymbolBufferName()           const {return(m_pilotMagVsSymbolResultBufferName);}; 
        std::string WlanTxCalcExec::GetPilotPhaseVsSymbolBufferName()         const {return(m_pilotPhaseVsSymbolResultBufferName);}; 
        std::string WlanTxCalcExec::GetChannelMagResponseBufferName()         const {return(m_channelMagResponseResultBufferName);};
        std::string WlanTxCalcExec::GetFrameSpectrumBufferName()              const {return(m_frameSpectrumResultBufferName);};
        std::string WlanTxCalcExec::GetBufferNameMeasuredTimeDomain()         const {return(CaptureName());};
        
        std::string WlanTxCalcExec::GetExecName()  const {return(m_execName);};


        ///////////////////////////////////////////////
        //              Set functions                //
        ///////////////////////////////////////////////
        
        //Set Signal Description 
        void WlanTxCalcExec::SignalSetDataCyclicPrefix(const DOT11AX_CYCLIC_PREFIX_INTERVAL dataCyclicPrefixLength)     {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_signalDataCyclicPrefixLength = dataCyclicPrefixLength;};
        void WlanTxCalcExec::SignalSetPpduFormat(const DOT11AX_PPDU_FORMAT ppduFormat)                                  {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_signalPpduFormat = ppduFormat;};
        void WlanTxCalcExec::SignalSetLtfLegnth(const DOT11AX_HE_LTF_LENGTH ltfLength)                                  {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_signalLtfLength = ltfLength;};
        void WlanTxCalcExec::SignalSetBandwidth(const DOT11AX_SIGNAL_BANDWIDTH signalBandwidth)                         {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_signalBandwidth = signalBandwidth; };
        void WlanTxCalcExec::SignalSetSampleRate(const FloatS captureSampleRate)                                        {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_signalSampleRate = captureSampleRate;};
        void WlanTxCalcExec::SignalSetModMapping(const DOT11_MAPPING setit)                                             {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_signalMapping = setit;};

        //Set Demodulation Specific Configuration
        void WlanTxCalcExec::DemodSetPhaseTracking(const bool enable)                                         {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodPhaseTracking = enable;};
        void WlanTxCalcExec::DemodSetMagTracking(const bool enable)                                           {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodMagnitudeTracking = enable;};
        void WlanTxCalcExec::DemodSetTimingTracking(const bool enable)                                        {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodTimingTracking = enable;};
        void WlanTxCalcExec::DemodSetDebug(const int debugLevel)                                              {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_demodDebug = debugLevel;};
        void WlanTxCalcExec::DemodSetExpectedNumComplexSamples(const unsigned expectedNumComplexSamples)      {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_expectedNumComplexSamples = expectedNumComplexSamples;};
        void WlanTxCalcExec::DemodEnableEqualizerSmoothing(const bool enable)                                 {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodEqualizerSmoothing = enable;};
        void WlanTxCalcExec::DemodSetEqualizerSmoothingWindowSize(const int value)                            {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_equalizerSmoothingSetNumSubcarriers = value;};
        void WlanTxCalcExec::DemodSetCfoCorrection(const bool setit)                                          {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_cfoCorrection = setit;};
        void WlanTxCalcExec::DemodSetPulseSearch(const bool setit)                                            {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_pulseSearch = setit;};
        void WlanTxCalcExec::DemodSetSpectralInversion(const bool setit)                                      {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_spectralInversion = setit;};
        void WlanTxCalcExec::DemodSetDataEqualizer(const bool setit)                                          {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_dataEqualizer = setit;};
        void WlanTxCalcExec::DemodSetSymbolTimeOffsetPercent(const double setit)                              {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_symbolTimeOffsetPercent = setit;};
        // void WlanTxCalcExec::SpectrumSetMaskBandwidth(const FloatS value)                                   {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_spectrumMaskBandwidth = value; m_userRequestedSpectrumMaskBandwidth = value;};
        // void WlanTxCalcExec::SpectrumSetEffectiveMaskBandwidth(const FloatS value)                          {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_effectiveSpectrumMaskBandwidth = value;};
        // void WlanTxCalcExec::SpectrumSetMaskNumberOfSamples(const unsigned value)                           {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_spectrumMaskNumberOfSamples = value;};
        // void WlanTxCalcExec::SpectrumSetMaskSampleRate(const FloatS value)                                  {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_spectrumMaskSampleRate      = value;};
        // void WlanTxCalcExec::SpectrumSetMaskUsedRbw(const FloatS value)                                     {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_spectrumMaskUsedRbw      = value;};

        //Set Demodulation Results Settings
        void WlanTxCalcExec::DemodEnableConstellationResult(bool setFlagBool)           {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodConstellationResult = setFlagBool;};
        void WlanTxCalcExec::DemodEnableEvmVsSymbolResult(bool setFlagBool)             {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodEvmVsSymbolResult = setFlagBool;};
        void WlanTxCalcExec::DemodEnablePilotMagVsSymbolResult(bool setFlagBool)        {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodPilotMagVsSymbolResult = setFlagBool;};
        void WlanTxCalcExec::DemodEnablePilotPhaseVsSymbolResult(bool setFlagBool)      {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodPilotPhaseVsSymbolResult = setFlagBool;};
        void WlanTxCalcExec::DemodEnableChannelMagResponseResult(bool setFlagBool)      {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodChannelMagResponseResult = setFlagBool;};
        void WlanTxCalcExec::DemodEnableFrameSpectrumeResult(bool setFlagBool)          {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodFrameSpectrumResult = setFlagBool;};
        void WlanTxCalcExec::DemodEnableMeasuredTimeDomainResult(bool setFlagBool)      {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodMeasuredTimeDomainResult = setFlagBool;};
        void WlanTxCalcExec::DemodEnableTimeDelayResult(bool setFlagBool)               {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodTimeDelayResult = setFlagBool;};
        void WlanTxCalcExec::DemodEnableSymClockErrorResult(bool setFlagBool)           {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodSymClockErrorResult = setFlagBool;};
        void WlanTxCalcExec::DemodEnableIqErrorsResult(bool setFlagBool)                {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodIqErrorsResult = setFlagBool;};
        // void WlanTxCalcExec::SpectrumEnableMask(const bool setFlagBool)                {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableSpectrumMask = setFlagBool;};
        // void WlanTxCalcExec::SpectrumEnableMaskInternal(const bool setFlagBool)        {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableSpectrumMaskInternal = setFlagBool;};
        // void WlanTxCalcExec::SpectrumEnableForcedMaskInternal(const bool setFlagBool)  {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableSpectrumForcedMaskInternal = setFlagBool;};
        
        void WlanTxCalcExec::DemodSetFrameTypeAndBw(DOT11AX_PPDU_FORMAT frameType, DOT11AX_SIGNAL_BANDWIDTH bw)
        {
            DOT11_FORMAT frameTypeAndBw = NON_HT_20;
            
            if(frameType == HT_MM)
            {
                frameTypeAndBw = bw == BW_20 ? HT_20 : HT_40;
            }
            else if(frameType == HT_GF)
            {
                frameTypeAndBw = bw == BW_20 ? HT_GF_20 : HT_GF_40;
            }
            else if(frameType == VHT)
            {
                if(bw==BW_20)
                    frameTypeAndBw = VHT_20;
                else if(bw==BW_40)
                    frameTypeAndBw = VHT_40;
                else if(bw==BW_80)
                    frameTypeAndBw = VHT_80;
                else if(bw==BW_160)
                    frameTypeAndBw = VHT_160;
            }
            else if(frameType == HE_SU)
            {
                if(bw==BW_20)
                    frameTypeAndBw = HESU_20;
                else if(bw==BW_40)
                    frameTypeAndBw = HESU_40;
                else if(bw==BW_80)
                    frameTypeAndBw = HESU_80;
                else if(bw==BW_160)
                    frameTypeAndBw = HESU_160;
            }            
            m_frameTypeAndBw = frameTypeAndBw;
        };

        ///////////////////////////////////////////////
        //              Get functions                //
        ///////////////////////////////////////////////
        
        // GET -- Signal Description 
        double                          WlanTxCalcExec::SignalGetSampleRate()         const {return(m_signalSampleRate);};
        DOT11AX_PPDU_FORMAT             WlanTxCalcExec::SignalGetPpduFormat()         const {return(m_signalPpduFormat);}; 
        DOT11AX_SIGNAL_BANDWIDTH        WlanTxCalcExec::SignalGetBandwidth()          const {return(m_signalBandwidth);}; 
        DOT11AX_CYCLIC_PREFIX_INTERVAL  WlanTxCalcExec::SignalGetDataCyclicPrefix()   const {return(m_signalDataCyclicPrefixLength);}; 
        DOT11AX_HE_LTF_LENGTH           WlanTxCalcExec::SignalGetLtfLegnth()          const {return(m_signalLtfLength);}; 
        DOT11_MAPPING                   WlanTxCalcExec::SignalGetModMapping()         const {return(m_signalMapping);}; 

        // GET -- Demodulation Specific Configuration
        bool     WlanTxCalcExec::DemodGetPhaseTracking()                 const {return(m_enableDemodPhaseTracking);}; 
        bool     WlanTxCalcExec::DemodGetMagTracking()                   const {return(m_enableDemodMagnitudeTracking);}; 
        bool     WlanTxCalcExec::DemodGetTimingTracking()                const {return(m_enableDemodTimingTracking);};
        int      WlanTxCalcExec::DemodGetDebug()                         const {return(m_demodDebug);};    
        unsigned WlanTxCalcExec::DemodGetExpectedNumComplexSamples()     const {return(m_expectedNumComplexSamples);};
        bool     WlanTxCalcExec::DemodIsEnabledEqualizerSmoothing()      const {return{m_enableDemodEqualizerSmoothing};};
        int      WlanTxCalcExec::DemodGetEqualizerSmoothingWindowSize()  const {return{m_equalizerSmoothingSetNumSubcarriers};};
        bool     WlanTxCalcExec::DemodGetDataEqualizer() const {return{m_dataEqualizer};};
        bool     WlanTxCalcExec::DemodGetCfoCorrection() const {return{m_cfoCorrection};};
        bool     WlanTxCalcExec::DemodGetPulseSearch() const {return{m_pulseSearch};};
        bool     WlanTxCalcExec::DemodGetSpectralInversion() const {return{m_spectralInversion};};
        double   WlanTxCalcExec::DemodGetSymbolTimeOffsetPercent() const {return{m_symbolTimeOffsetPercent};};
        // double                      WlanTxCalcExec::SpectrumGetMaskBandwidth()              const {return{m_spectrumMaskBandwidth};}; 
        // double                      WlanTxCalcExec::SpectrumGetUserRequestedMaskBandwidth() const {return{m_userRequestedSpectrumMaskBandwidth};};
        // double                      WlanTxCalcExec::SpectrumGetEffectiveMaskBandwidth()     const {return{m_effectiveSpectrumMaskBandwidth};};
        // unsigned                    WlanTxCalcExec::SpectrumGetMaskNumberOfSamples()        const {return{m_spectrumMaskNumberOfSamples};};
        // double                      WlanTxCalcExec::SpectrumGetMaskSampleRate()             const {return{m_spectrumMaskSampleRate};};
        // double                      WlanTxCalcExec::SpectrumGetMaskUsedRbw()                const {return{m_spectrumMaskUsedRbw};};
         
        // GET -- Demodulation Results Settings
        bool WlanTxCalcExec::DemodIsEnabledConstellationResult()         const {return(m_enableDemodConstellationResult);}; 
        bool WlanTxCalcExec::DemodIsEnabledEvmVsSymbolResult()           const {return(m_enableDemodEvmVsSymbolResult);}; 
        bool WlanTxCalcExec::DemodIsEnabledPilotMagVsSymbolResult()      const {return(m_enableDemodPilotMagVsSymbolResult);}; 
        bool WlanTxCalcExec::DemodIsEnabledPilotPhaseVsSymbolResult()    const {return(m_enableDemodPilotPhaseVsSymbolResult);}; 
        bool WlanTxCalcExec::DemodIsEnabledChannelMagResponseResult()    const {return(m_enableDemodChannelMagResponseResult);}; 
        bool WlanTxCalcExec::DemodIsEnabledFrameSpectrumResponseResult() const {return(m_enableDemodFrameSpectrumResult);}; 
        bool WlanTxCalcExec::DemodIsEnabledMeasuredTimeDomainResult()    const {return(m_enableDemodMeasuredTimeDomainResult);}; 
        bool WlanTxCalcExec::DemodIsEnabledTimeDelayResult()    const {return(m_enableDemodTimeDelayResult);}; 
        bool WlanTxCalcExec::DemodIsEnabledSymClockErrorResult()    const {return(m_enableDemodSymClockErrorResult);}; 
        bool WlanTxCalcExec::DemodIsEnabledIqErrorsResult()    const {return(m_enableDemodIqErrorsResult);}; 
        // bool WlanTxCalcExec::SpectrumIsEnabledMask()                  const {return(m_enableSpectrumMask);};
        // bool WlanTxCalcExec::SpectrumIsEnabledMaskInternal()          const {return(m_enableSpectrumMaskInternal);};
        // bool WlanTxCalcExec::SpectrumIsEnabledForcedMaskInternal()    const {return(m_enableSpectrumForcedMaskInternal);};

        
        DOT11_FORMAT  WlanTxCalcExec::DemodGetFrameTypeAndBw() const {return(m_frameTypeAndBw);};
        
        // double WlanTxCalcExec::SpectrumStandardMaskBandwidth(const DOT11AX_SIGNAL_BANDWIDTH bw)
        // {
        //     double signalMaskBandwidth = 0;

        //     //Signal Mask bandwidth values defined by the IEEE Standard (draft) Section 22
        //     switch(bw)
        //     {
        //         case(BW_20):
        //             signalMaskBandwidth = 60e6;
        //             break;
        //         case(BW_40):
        //             signalMaskBandwidth = 120e6;
        //             break;
        //         case(BW_80):
        //             signalMaskBandwidth = 240e6;
        //             break;
        //         case(BW_160):
        //             signalMaskBandwidth = 480e6;
        //             break;
        //         case(BW_320):
        //             signalMaskBandwidth = 960e6;
        //             break;
        //     }
        //     return signalMaskBandwidth;
        // }

        // double WlanTxCalcExec::SpectrumStandardMaskBandwidth()
        // {
        //     return(SpectrumStandardMaskBandwidth(SignalGetBandwidth()));
        // }

        void WlanTxCalcExec::Prepare()
        {
            CalcGuard(); 
            //Create the results buffer 
            //NOTE: the data type used by DATABUFF.Create() must match that used in BufferHandle, otherwise a new buffer will be created and there might be helgrind issues (thread race conditions!)
            StringS resultsBuffName;

            resultsBuffName = StringS (this->GetEvmResultsBuffName().c_str()); 
            CreateBuffer(resultsBuffName, "BuffType", "HTML");
            
            resultsBuffName = StringS (this->GetEvmVsSymbolBufferName().c_str());
            CreateBuffer(resultsBuffName, "BuffType", "Plot");
            
            resultsBuffName = StringS (this->GetConstellationBufferName().c_str());
            CreateBuffer(resultsBuffName, "BuffType", "Plot");
            resultsBuffName = StringS (this->GetRefConstellationBufferName().c_str());
            CreateBuffer(resultsBuffName, "BuffType", "Plot");
            
            resultsBuffName = StringS (this->GetPilotMagVsSymbolBufferName().c_str());
            CreateBuffer(resultsBuffName, "BuffType", "Plot");
            
            resultsBuffName = StringS (this->GetPilotPhaseVsSymbolBufferName().c_str());
            CreateBuffer(resultsBuffName, "BuffType", "Plot");
            
            resultsBuffName = StringS (this->GetChannelMagResponseBufferName().c_str());
            CreateBuffer(resultsBuffName, "BuffType", "Plot");
            
        }// Prepare()

        void WlanTxCalcExec::UpdateCaptureParams()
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
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "WlanTxCalcExec::UpdateCaptureParams()->ERROR->Invalid signal sample rate!", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
            }
            
            if(!(DemodGetExpectedNumComplexSamples() > 0))
            {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "WlanTxCalcExec::UpdateCaptureParams()->ERROR->Invalid expected number of samples to be captured! Please check the digitizer settings.", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
            }
        }// UpdateCaptureParams()

        void WlanTxCalcExec::CreateBuffer(StringS resultsBuffName, StringS resultsBuffAttType, StringS resultsBuffAttName)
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
        void WlanTxCalcExec::ClearCalcBuffers()
        {
            CalcGuard();
            RemoveResultsDataBuffers();
        }

        void WlanTxCalcExec::RemoveResultsDataBuffers()
        {
            CalcGuard();
            std::set<StringS> buffNames;
            StringS resName = StringS (GetEvmResultsBuffName().c_str());
            DATABUFF.ReleaseStorage(resName);
            buffNames.insert(resName);

            resName = StringS (GetEvmVsSymbolBufferName().c_str());
            DATABUFF.ReleaseStorage(resName);
            buffNames.insert(resName);

            resName = StringS (GetConstellationBufferName().c_str());
            DATABUFF.ReleaseStorage(resName);
            buffNames.insert(resName);

            resName = StringS (GetRefConstellationBufferName().c_str());
            DATABUFF.ReleaseStorage(resName);
            buffNames.insert(resName);

            resName = StringS (GetPilotMagVsSymbolBufferName().c_str());
            DATABUFF.ReleaseStorage(resName);
            buffNames.insert(resName);

            resName = StringS (GetPilotPhaseVsSymbolBufferName().c_str());
            DATABUFF.ReleaseStorage(resName);
            buffNames.insert(resName);

            resName = StringS (GetChannelMagResponseBufferName().c_str());
            DATABUFF.ReleaseStorage(resName);
            buffNames.insert(resName);

            for (auto it = buffNames.begin(); it != buffNames.end(); ++it)
            {
                if (DATABUFF.GetDataSize(*it) != 0){
                    std::string msg = "In WlanTxCalcExec::RemoveResultsDataBuffers() results buffer " + std::string(*it) + " not cleared for, Size = " + std::to_string(DATABUFF.GetDataSize(*it));
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str());
                    }
            }

        }// RemoveResultsDataBuffers()


        /////////////////////////////////////////////////////////////////////////////////////////////
        ////                   User Code --- Thread-safe execution only                          ////
        /////////////////////////////////////////////////////////////////////////////////////////////
        void WlanTxCalcExec::userCode(LTXC::DataBuffer::BufferHandle &buff)
        {
            if(!IsCalcEnabled()) {
                // NOTE:  ReleaseGuard() must be the last call before return!
                ReleaseGuard(buff);
                return;
            }

            ///////////////////////////////////////////////
            //                Input Buffers              //
            ///////////////////////////////////////////////
            int uId = buff.getPinId().getUniqueId();

            TimeStamper::Stamp(CalcName()+"_Begin_"+std::to_string(uId));
            LTXC::Cosmos::CpuTickTime startTick;
            
            const double *cptr = buff.getConstDblArray(); 
            if(cptr == nullptr)
            {
                // NOTE:  ReleaseGuard() must be the last call before return!
                ReleaseGuard(buff);
                return;
            }
            
            LTXC::DataBuffer::BufferHandle offsetBuff(LTXC::DataBuffer::get().getDataBuffer(OffsetName().c_str(), buff.getPinId(), false, LTXC::DataBuffer::DblData ));
            auto const *offsetArray = offsetBuff.getConstDblArray();
            auto offset = static_cast<int>(offsetArray[0]) * 2; //x2 because sample is complex
            cptr = cptr + offset; 

            m_inputCaptureSamples = m_expectedNumComplexSamples + m_expectedNumComplexSamples; 

            ///////////////////////////////////////////////
            //                  Setup                  //
            ///////////////////////////////////////////////
            DemodSetFrameTypeAndBw(m_signalPpduFormat, m_signalBandwidth);
            Dot11Settings *settingsCalc = Dot11Settings::prepareSettingsWlanIot(DemodGetFrameTypeAndBw()); 
            if(settingsCalc == nullptr)
            {
                // NOTE:  ReleaseGuard() must be the last call before return!
                ReleaseGuard(buff);
                return;
            }
            settingsCalc->setSampleRate(m_signalSampleRate);
            settingsCalc->setAmplitudeTracking(m_enableDemodMagnitudeTracking);
            settingsCalc->setPhaseTracking(m_enableDemodPhaseTracking);
            settingsCalc->setTimingTracking(m_enableDemodTimingTracking);
            settingsCalc->setCpSize(m_signalDataCyclicPrefixLength);
            settingsCalc->setLtfLength(m_signalLtfLength);
            settingsCalc->enableEqualizerSmoothing(m_enableDemodEqualizerSmoothing);
            settingsCalc->setEqualizerSmoothingWindowSize(m_equalizerSmoothingSetNumSubcarriers);
            settingsCalc->setDataEqualizer(m_dataEqualizer);
            settingsCalc->setSpectralInversion(m_spectralInversion);             
            settingsCalc->setFrequencyCorrection(m_cfoCorrection); 
            settingsCalc->setPulseSearch(m_pulseSearch);           
            settingsCalc->setDataMapping(m_signalMapping);               
            settingsCalc->setUniqueCalcId("_ID_"+std::to_string(uId));               
            settingsCalc->setDebugLevel(m_demodDebug);    
            settingsCalc->setIsEnabledConstellationResult(m_enableDemodConstellationResult);
            settingsCalc->setIsEnabledFrameSpectrumResponseResult(m_enableDemodFrameSpectrumResult);
            settingsCalc->setIsEnabledComputeTimeDelayResult(m_enableDemodTimeDelayResult);
            settingsCalc->setIsEnabledComputeSymClockErrorResult(m_enableDemodSymClockErrorResult);
            settingsCalc->setIsEnabledComputeIqErrorsResult(m_enableDemodIqErrorsResult);
            settingsCalc->setIsEnabledEvmVsSymbolResult(m_enableDemodEvmVsSymbolResult);
            settingsCalc->setIsEnabledPilotMagVsSymbolResult(m_enableDemodPilotMagVsSymbolResult);
            settingsCalc->setIsEnabledPilotPhaseVsSymbolResult(m_enableDemodPilotPhaseVsSymbolResult);
            settingsCalc->setIsEnabledChannelMagResponseResult(m_enableDemodChannelMagResponseResult);    
            settingsCalc->setSymbolTimeOffsetPercent(m_symbolTimeOffsetPercent);    

            ///////////////////////////////////////////////
            //                  Calculation              //
            ///////////////////////////////////////////////
            int blah = buff.waitForCompletion(1000); //we need to wait for all the data before starting calculation!!!
            if(blah == 0)
            {
                // NOTE:  ReleaseGuard() must be the last call before return (COSMOS_USER_THROW() acts as a return but does not show up as a popup to the user)
                ReleaseGuard(buff);
                COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "WlanTxCalcExec:userCode()->ERROR->Data timeout.", "");
            }
            TimeStamper::Stamp("      "+CalcName()+"_transferData_done_"+std::to_string(uId)); 
            
            wFft mFft;
            Dot11Dsp Demodulator(&mFft, settingsCalc);
            
            TimeStamper::Stamp("      "+CalcName()+"_RunCalcStart_"+std::to_string(uId));
            Demodulator.SetTimeDomain(cptr, m_inputCaptureSamples, m_signalSampleRate);
            Demodulator.RunCalc();
            TimeStamper::Stamp("      "+CalcName()+"_RunCalcStop_"+std::to_string(uId));
            
            ///////////////////////////////////////////////
            //                  Results                  //
            ///////////////////////////////////////////////
            
            // EVM result values
            LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_evmResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
            rsltBuffer.setArraySize(WLANTXCALC_EXEC_TIME+1,1);
            double *rsltDat(rsltBuffer.getDblArray());
           
            rsltDat[WLANTXCALC_RMS_EVM_PCT]             = Demodulator.GetEvm(); 
            rsltDat[WLANTXCALC_RMS_EVM_DB]              = Demodulator.GetEvmDb(); 
            rsltDat[WLANTXCALC_PEAK_SYM_EVM]            = Demodulator.GetPeakSymbolEvm();
            rsltDat[WLANTXCALC_PEAK_SYM_EVM_DB]         = Demodulator.GetPeakSymbolEvmDb();
            rsltDat[WLANTXCALC_PEAK_SYM_EVM_LOC]        = Demodulator.GetPeakEvmSymbol();
            rsltDat[WLANTXCALC_PEAK_SYNC_SAMPLE_LOC]    = Demodulator.GetSyncIndex() + Demodulator.GetSymbolTimeOffsetSamplesPreamble();
            rsltDat[WLANTXCALC_NUM_SYMS_TOTAL]          = Demodulator.GetNumSymbolsTotal(); 
            rsltDat[WLANTXCALC_NUM_SYMS_PREAMBLE]       = Demodulator.GetNumSymbolsPreamble(); 
            rsltDat[WLANTXCALC_RMS_SYMS_DATA]           = Demodulator.GetNumSymbolsData(); 
            rsltDat[WLANTXCALC_RMS_EVM_PILOT]           = Demodulator.GetPilotEvm(); 
            rsltDat[WLANTXCALC_RMS_EVM_PILOT_DB]        = Demodulator.GetPilotEvmDb(); 
            rsltDat[WLANTXCALC_RMS_EVM_DATA]            = Demodulator.GetDataEvm(); 
            rsltDat[WLANTXCALC_RMS_EVM_DATA_DB]         = Demodulator.GetDataEvmDb(); 
            rsltDat[WLANTXCALC_FREQ_ERROR]              = Demodulator.GetFrequencyError(); 
            rsltDat[WLANTXCALC_SYM_CLOCK_ERROR]         = Demodulator.GetSymClockError(); 
            rsltDat[WLANTXCALC_FRAME_SYNC_PERC]         = Demodulator.GetSyncCorrelation(); 
            rsltDat[WLANTXCALC_SKEW]                    = Demodulator.GetIqSkew(); 
            rsltDat[WLANTXCALC_QUAD_ERROR]              = Demodulator.GetQuadratureError(); 
            rsltDat[WLANTXCALC_MAG_IMBALANCE]           = Demodulator.GetMagImbalance(); 
            rsltDat[WLANTXCALC_MAG_IMBALANCE_DB]        = Demodulator.GetMagImbalancedB(); 
            rsltDat[WLANTXCALC_BURST_START]             = Demodulator.GetBurstStart(); 
            rsltDat[WLANTXCALC_FRAME_START]             = Demodulator.GetFrameStart(); 
            rsltDat[WLANTXCALC_FRAME_STOP]              = Demodulator.GetFrameStop(); 
            rsltDat[WLANTXCALC_FRAME_DURATION_SAMPLES]  = Demodulator.GetFrameDurationSamples(); 
            rsltDat[WLANTXCALC_FRAME_PERIOD]            = Demodulator.GetFramePeriod(); 
            rsltDat[WLANTXCALC_DETECTED_MODMAPPING]     = Demodulator.GetDetectedModMapping(); 
            rsltDat[WLANTXCALC_TIME_DELAY]              = Demodulator.GetEqStartTime();         
            rsltDat[WLANTXCALC_IQ_OFFSET]               = Demodulator.GetDcOffsetRatio();         
            rsltDat[WLANTXCALC_CHANNEL_PWR_DBM]         = Demodulator.GetChannelPower();         

            //Exec time in milliseconds
            LTXC::Cosmos::CpuTickTime stopTick;
            rsltDat[WLANTXCALC_EXEC_TIME] = LTXC::Cosmos::SecondsValue(stopTick.time(startTick))*1000;            
            rsltBuffer.setDataComplete(true);

            //// Optional result captures ////
            int maxSymbolSize = 0;
            int maxConstSize  = 0;
            int numTones   = 0; 

            //EVM Vs Symbol
            if(m_enableDemodEvmVsSymbolResult)
            {
                if(Demodulator.GetNumSymbolsData())
                    maxSymbolSize = Demodulator.GetNumSymbolsData();

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_evmVsSymbolResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(maxSymbolSize,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyEvmVsSymbol(rsltDat, maxSymbolSize);

                rsltBuffer.setDataComplete(true);
            }

            if(m_enableDemodConstellationResult)
            {
                if(Demodulator.GetNumSymbolsData())
                    maxConstSize = Demodulator.GetConstellationSize();

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_constellationResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(maxConstSize,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyConstellationMsr(rsltDat, maxConstSize);
                
                rsltBuffer.setDataComplete(true);
            }

            if(m_enableDemodConstellationResult)
            {
                if(Demodulator.GetNumSymbolsData())
                    maxConstSize = Demodulator.GetConstellationSize();

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_refConstellationResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(maxConstSize,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyConstellationRef(rsltDat, maxConstSize);
                
                rsltBuffer.setDataComplete(true);
            }

            if(m_enableDemodPilotMagVsSymbolResult)
            {
                if(Demodulator.GetNumSymbolsData())
                    maxSymbolSize = Demodulator.GetNumSymbolsData();

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_pilotMagVsSymbolResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(maxSymbolSize,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyPilotMagVsSymbol(rsltDat, maxSymbolSize);
                
                rsltBuffer.setDataComplete(true);
            }

            if(m_enableDemodPilotPhaseVsSymbolResult)
            {
                if(Demodulator.GetNumSymbolsData())
                    maxSymbolSize = Demodulator.GetNumSymbolsData();

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_pilotPhaseVsSymbolResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(maxSymbolSize,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyPilotPhaseVsSymbol(rsltDat, maxSymbolSize);
                
                rsltBuffer.setDataComplete(true);
            }

            if(m_enableDemodChannelMagResponseResult)
            {
                if(Demodulator.GetNumSymbolsData())
                    numTones = Demodulator.GetNumTones();

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_channelMagResponseResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(numTones,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyChannelMagResponse(rsltDat, numTones);

                rsltBuffer.setDataComplete(true);
            }
            
            if(m_enableDemodFrameSpectrumResult)
            {
                int spectrumFftSize = Demodulator.GetFrameSpectrumFftSize();

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_frameSpectrumResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(spectrumFftSize,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyFrameSpectrum(rsltDat, spectrumFftSize);

                rsltBuffer.setDataComplete(true);
            }
            
            delete settingsCalc;

            //// --- Calculation is done! --- ////
            TimeStamper::Stamp(CalcName()+"_End_"+std::to_string(uId));
        
            // NOTE:  ReleaseGuard() must be the last call before return!
            ReleaseGuard(buff);
        }; //userCode

    } //APPS
} //UTL
