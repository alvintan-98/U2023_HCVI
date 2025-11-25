#include "WlanExec.h"
#include "channelizer.h"

namespace UTL {
    namespace APPS {

        WlanExec::WlanExec(std::string calcIdString, const PinM &MeasurePin): GenericCalcBuffered(calcIdString, MeasurePin)
                    , m_execName(calcIdString)
                    , m_refBufferName(calcIdString + "_REFARRAY")
                    , m_refPrecomputeBufferName(calcIdString + "_REFPRECOMPUTEARRAY")
                    , m_evmResultBufferName(calcIdString + "_RESULT_EVM")

                
                    , m_evmVsSymbolResultBufferName (calcIdString + "_RESULT_EVMVSSYMBOL")
                    , m_constellationResultBufferName (calcIdString + "_RESULT_CONSTELLATION")
                    , m_refConstellationResultBufferName (calcIdString + "_RESULT_REFCONSTELLATION")
                    , m_pilotMagVsSymbolResultBufferName (calcIdString + "_RESULT_PILOTMAGVSSYMBOL") 
                    , m_pilotPhaseVsSymbolResultBufferName (calcIdString + "_RESULT_PILOTPHASEVSSYMBOL") 
                    , m_channelMagResponseResultBufferName (calcIdString + "_RESULT_CHANNELMAGRESPONSE")
        {
            //default options
        
            //Signal Description 
            m_signalDataCyclicPrefixLength  = CP_1_4TH; 
            m_signalPpduFormat              = HE_SU; 
            m_signalLtfLength               = HE_LTF_4X;
            m_signalBandwidth               = BW_80;
            m_signalSampleRate              = 0;
            m_refSampleRate                 = 0;
            m_refArrayHash                  = UnsignedM(0);

            // Demodulation Specific Configuration
            m_demodEqualizerTraining                = LONG_TRAINING_ONLY;
            m_demodSynchronizationMode              = DOT11_FREE_RUN;
            m_enableDemodPhaseTracking              = true;
            m_enableDemodMagnitudeTracking          = false;
            m_enableDemodTimingTracking             = false;
            m_demodDebug                            = 0;
            m_expectedNumComplexSamples             = 0;
            m_demodPreComputeData                   = false;
            m_enableDemodResampler                  = false;
            m_spectrumMaskBandwidth                 = 240e6;
            m_userRequestedSpectrumMaskBandwidth    = 0;
            m_effectiveSpectrumMaskBandwidth        = 0;
            m_spectrumMaskNumberOfSamples           = 0;
            m_spectrumMaskSampleRate                = 0;
            m_spectrumMaskUsedRbw                   = 0;
            m_enableDemodEqualizerSmoothing         = false;
            m_equalizerSmoothingSetNumSubcarriers   = 13;

            // Demodulation Results Settings
            m_enableDemodConstellationResult              = false;
            m_enableDemodEvmVsSymbolResult                = false;
            m_enableDemodPilotMagVsSymbolResult           = false;
            m_enableDemodPilotPhaseVsSymbolResult         = false;
            m_enableDemodChannelMagResponseResult         = false;
            m_enableDemodMeasuredTimeDomainResult         = false;
            m_enableSpectrumMask                          = false;
            m_enableSpectrumMaskInternal                  = false;
            m_enableSpectrumForcedMaskInternal            = false;

            m_originalRefBufferName = m_refBufferName;
            m_originalRefPrecomputeBufferName = m_refPrecomputeBufferName;

        };
        
        // Buffer names
        std::string WlanExec::GetReferenceBuffName()                    const {return(m_refBufferName);};
        std::string WlanExec::GetReferencePrecomputeBuffName()          const {return(m_refPrecomputeBufferName);};
        std::string WlanExec::GetEvmResultsBuffName()                   const {return(m_evmResultBufferName);};
        std::string WlanExec::GetEvmVsSymbolBufferName()                const {return(m_evmVsSymbolResultBufferName);};
        std::string WlanExec::GetConstellationBufferName()              const {return(m_constellationResultBufferName);};
        std::string WlanExec::GetRefConstellationBufferName()           const {return(m_refConstellationResultBufferName);};
        std::string WlanExec::GetPilotMagVsSymbolBufferName()           const {return(m_pilotMagVsSymbolResultBufferName);}; 
        std::string WlanExec::GetPilotPhaseVsSymbolBufferName()         const {return(m_pilotPhaseVsSymbolResultBufferName);}; 
        std::string WlanExec::GetChannelMagResponseBufferName()         const {return(m_channelMagResponseResultBufferName);};
        std::string WlanExec::GetBufferNameMeasuredTimeDomain()         const {return(CaptureName());};
        std::string WlanExec::GetOriginalReferenceBuffName()            const {return(m_originalRefBufferName);};
        std::string WlanExec::GetOriginalReferencePrecomputeBuffName()  const {return(m_originalRefPrecomputeBufferName);};
        
        std::string WlanExec::GetExecName()             const {return(m_execName);};


        ///////////////////////////////////////////////
        //              Set functions                //
        ///////////////////////////////////////////////
        
        //Set Signal Description 
        void WlanExec::SignalSetDataCyclicPrefix(const DOT11AX_CYCLIC_PREFIX_INTERVAL dataCyclicPrefixLength)     {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_signalDataCyclicPrefixLength = dataCyclicPrefixLength;};
        void WlanExec::SignalSetPpduFormat(const DOT11AX_PPDU_FORMAT ppduFormat)                                  {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_signalPpduFormat = ppduFormat;};
        void WlanExec::SignalSetLtfLegnth(const DOT11AX_HE_LTF_LENGTH ltfLength)                                  {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_signalLtfLength = ltfLength;};
        void WlanExec::SignalSetBandwidth(const DOT11AX_SIGNAL_BANDWIDTH signalBandwidth)                         {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_signalBandwidth = signalBandwidth; };
        void WlanExec::SignalSetSampleRate(const FloatS captureSampleRate)                                        {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_signalSampleRate = captureSampleRate;};
        void WlanExec::SignalSetRefSampleRate(const FloatS refSampleRate)                                         {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_refSampleRate = refSampleRate;};
        void WlanExec::SignalSetRefLength(const FloatS refLength)                                                 {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_refLength = refLength;};
        void WlanExec::SignalSetRefArrayHash(const UnsignedM value)                                               {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_refArrayHash = value;};


        //Set Demodulation Specific Configuration
        void WlanExec::DemodSetEqualizerTraining(const DOT11_EQUALIZER_TRAINING equalizerTraining)    {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_demodEqualizerTraining = equalizerTraining;};
        void WlanExec::DemodSetSynchronizationMode(const DOT11_TRIGGER syncMode)                      {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_demodSynchronizationMode = syncMode;};
        void WlanExec::DemodSetPhaseTracking(const bool enable)                                       {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodPhaseTracking = enable;};
        void WlanExec::DemodSetMagTracking(const bool enable)                                         {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodMagnitudeTracking = enable;};
        void WlanExec::DemodSetTimingTracking(const bool enable)                                      {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodTimingTracking = enable;};
        void WlanExec::DemodSetDebug(const int debugLevel)                                            {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_demodDebug = debugLevel;};
        void WlanExec::DemodSetExpectedNumComplexSamples(const unsigned expectedNumComplexSamples)    {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_expectedNumComplexSamples = expectedNumComplexSamples;};
        void WlanExec::DemodSetPreComputeData(const bool enable)                                      {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_demodPreComputeData = enable;};
        void WlanExec::DemodEnableResampler(const bool enable)                                        {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodResampler = enable;};
        void WlanExec::SpectrumSetMaskBandwidth(const FloatS value)                                   {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_spectrumMaskBandwidth = value; m_userRequestedSpectrumMaskBandwidth = value;};
        void WlanExec::SpectrumSetEffectiveMaskBandwidth(const FloatS value)                          {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_effectiveSpectrumMaskBandwidth = value;};
        void WlanExec::SpectrumSetMaskNumberOfSamples(const unsigned value)                           {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_spectrumMaskNumberOfSamples = value;};
        void WlanExec::SpectrumSetMaskSampleRate(const FloatS value)                                  {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_spectrumMaskSampleRate      = value;};
        void WlanExec::SpectrumSetMaskUsedRbw(const FloatS value)                                     {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_spectrumMaskUsedRbw      = value;};
        void WlanExec::DemodEnableEqualizerSmoothing(const bool enable)                               {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodEqualizerSmoothing = enable;};
        void WlanExec::DemodSetEqualizerSmoothingWindowSize(const int value)                          {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_equalizerSmoothingSetNumSubcarriers = value;};

        //Set Demodulation Results Settings
        void WlanExec::DemodEnableConstellationResult(bool setFlagBool)          {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodConstellationResult = setFlagBool;};
        void WlanExec::DemodEnableEvmVsSymbolResult(bool setFlagBool)            {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodEvmVsSymbolResult = setFlagBool;};
        void WlanExec::DemodEnablePilotMagVsSymbolResult(bool setFlagBool)       {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodPilotMagVsSymbolResult = setFlagBool;};
        void WlanExec::DemodEnablePilotPhaseVsSymbolResult(bool setFlagBool)     {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodPilotPhaseVsSymbolResult = setFlagBool;};
        void WlanExec::DemodEnableChannelMagResponseResult(bool setFlagBool)     {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodChannelMagResponseResult = setFlagBool;};
        void WlanExec::DemodEnableMeasuredTimeDomainResult(bool setFlagBool)     {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableDemodMeasuredTimeDomainResult = setFlagBool;};
        void WlanExec::SpectrumEnableMask(const bool setFlagBool)                {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableSpectrumMask = setFlagBool;};
        void WlanExec::SpectrumEnableMaskInternal(const bool setFlagBool)        {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableSpectrumMaskInternal = setFlagBool;};
        void WlanExec::SpectrumEnableForcedMaskInternal(const bool setFlagBool)  {CalcGuard(); LTXC::Cosmos::Mutex::Lock lock(m_mu); m_enableSpectrumForcedMaskInternal = setFlagBool;};

        ///////////////////////////////////////////////
        //              Get functions                //
        ///////////////////////////////////////////////
        
        // GET -- Signal Description 
        DOT11AX_CYCLIC_PREFIX_INTERVAL  WlanExec::SignalGetDataCyclicPrefix()   const {return(m_signalDataCyclicPrefixLength);}; 
        DOT11AX_PPDU_FORMAT             WlanExec::SignalGetPpduFormat()         const {return(m_signalPpduFormat);}; 
        DOT11AX_HE_LTF_LENGTH           WlanExec::SignalGetLtfLegnth()          const {return(m_signalLtfLength);}; 
        DOT11AX_SIGNAL_BANDWIDTH        WlanExec::SignalGetBandwidth()          const {return(m_signalBandwidth);}; 
        double                          WlanExec::SignalGetSampleRate()         const {return(m_signalSampleRate);};
        double                          WlanExec::SignalGetRefSampleRate()      const {return(m_refSampleRate);}; 
        double                          WlanExec::SignalGetRefLength()          const {return(m_refLength);};
        UnsignedM                       WlanExec::SignalGetRefArrayHash()       const {return m_refArrayHash;};

        // GET -- Demodulation Specific Configuration
        DOT11_EQUALIZER_TRAINING    WlanExec::DemodGetEqualizerTraining()             const {return(m_demodEqualizerTraining);}; 
        DOT11_TRIGGER               WlanExec::DemodGetSynchronizationMode()           const {return(m_demodSynchronizationMode);}; 
        bool                        WlanExec::DemodGetPhaseTracking()                 const {return(m_enableDemodPhaseTracking);}; 
        bool                        WlanExec::DemodGetMagTracking()                   const {return(m_enableDemodMagnitudeTracking);}; 
        bool                        WlanExec::DemodGetTimingTracking()                const {return(m_enableDemodTimingTracking);};
        int                         WlanExec::DemodGetDebug()                         const {return(m_demodDebug);};    
        unsigned                    WlanExec::DemodGetExpectedNumComplexSamples()     const {return(m_expectedNumComplexSamples);};
        bool                        WlanExec::DemodIsEnabledResampler()               const {return(m_enableDemodResampler);};
        double                      WlanExec::SpectrumGetMaskBandwidth()              const {return{m_spectrumMaskBandwidth};}; 
        double                      WlanExec::SpectrumGetUserRequestedMaskBandwidth() const {return{m_userRequestedSpectrumMaskBandwidth};};
        double                      WlanExec::SpectrumGetEffectiveMaskBandwidth()     const {return{m_effectiveSpectrumMaskBandwidth};};
        unsigned                    WlanExec::SpectrumGetMaskNumberOfSamples()        const {return{m_spectrumMaskNumberOfSamples};};
        double                      WlanExec::SpectrumGetMaskSampleRate()             const {return{m_spectrumMaskSampleRate};};
        double                      WlanExec::SpectrumGetMaskUsedRbw()                const {return{m_spectrumMaskUsedRbw};};
        bool                        WlanExec::DemodIsEnabledEqualizerSmoothing()      const {return{m_enableDemodEqualizerSmoothing};};
        int                         WlanExec::DemodGetEqualizerSmoothingWindowSize()  const {return{m_equalizerSmoothingSetNumSubcarriers};};
         
        // GET -- Demodulation Results Settings
        bool WlanExec::DemodIsEnabledConstellationResult()      const {return(m_enableDemodConstellationResult);}; 
        bool WlanExec::DemodIsEnabledEvmVsSymbolResult()        const {return(m_enableDemodEvmVsSymbolResult);}; 
        bool WlanExec::DemodIsEnabledPilotMagVsSymbolResult()   const {return(m_enableDemodPilotMagVsSymbolResult);}; 
        bool WlanExec::DemodIsEnabledPilotPhaseVsSymbolResult() const {return(m_enableDemodPilotPhaseVsSymbolResult);}; 
        bool WlanExec::DemodIsEnabledChannelMagResponseResult() const {return(m_enableDemodChannelMagResponseResult);}; 
        bool WlanExec::DemodIsEnabledMeasuredTimeDomainResult() const {return(m_enableDemodMeasuredTimeDomainResult);}; 
        bool WlanExec::SpectrumIsEnabledMask()                  const {return(m_enableSpectrumMask);};
        bool WlanExec::SpectrumIsEnabledMaskInternal()          const {return(m_enableSpectrumMaskInternal);};
        bool WlanExec::SpectrumIsEnabledForcedMaskInternal()    const {return(m_enableSpectrumForcedMaskInternal);};
        
        double WlanExec::SpectrumStandardMaskBandwidth(const DOT11AX_SIGNAL_BANDWIDTH bw)
        {
            double signalMaskBandwidth = 0;

            //Signal Mask bandwidth values defined by the IEEE Standard (draft) Section 22
            switch(bw)
            {
                case(BW_20):
                    signalMaskBandwidth = 60e6;
                    break;
                case(BW_40):
                    signalMaskBandwidth = 120e6;
                    break;
                case(BW_80):
                    signalMaskBandwidth = 240e6;
                    break;
                case(BW_160):
                    signalMaskBandwidth = 480e6;
                    break;
                case(BW_320):
                    signalMaskBandwidth = 960e6;
                    break;
            }
            return signalMaskBandwidth;
        }

        double WlanExec::SpectrumStandardMaskBandwidth()
        {
            return(SpectrumStandardMaskBandwidth(SignalGetBandwidth()));
        }


        void WlanExec::Prepare()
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

        
        void WlanExec::UpdateCaptureParams()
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
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "WlanExec::UpdateCaptureParams()->ERROR->Invalid signal sample rate!", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
            }
            if(!(SignalGetRefSampleRate() > 0))
            {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "WlanExec::UpdateCaptureParams()->ERROR->Invalid reference signal sample rate!", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
            }
            if(!(DemodGetExpectedNumComplexSamples() > 0))
            {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "WlanExec::UpdateCaptureParams()->ERROR->Invalid expected number of samples to be captured! Please check the digitizer settings.", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
            }


            if(std::abs(SignalGetSampleRate() - SignalGetRefSampleRate()) > std::numeric_limits<double>::epsilon())
            {
                this->DemodEnableResampler(true);

                double inputSampleRate  = SignalGetRefSampleRate();
                double outputSampleRate = SignalGetSampleRate();

                for (auto it = m_refWaveBuffersAvailableMap.cbegin(); it != m_refWaveBuffersAvailableMap.cend() /* */; /* */)
                {
                    if( (std::abs(it->second - SignalGetSampleRate()) <= std::numeric_limits<double>::epsilon()) && (DATABUFF.IsInContext(StringS((m_originalRefBufferName+"_"+(std::to_string(it->first)).c_str()).c_str() )) )   )
                    {
                        this->DemodEnableResampler(false);
                        m_refBufferName = m_originalRefBufferName+"_"+(std::to_string(it->first)).c_str();
                        if(m_demodPreComputeData && DATABUFF.IsInContext(StringS((m_originalRefPrecomputeBufferName+"_"+(std::to_string(it->first)).c_str()).c_str() )))
                            m_refPrecomputeBufferName = m_originalRefPrecomputeBufferName+"_"+(std::to_string(it->first)).c_str();
                        break;
                    }
                    else if(!m_refWaveBuffersAvailableMap.empty() && !DATABUFF.IsInContext(StringS((m_originalRefBufferName+"_"+(std::to_string(it->first)).c_str()).c_str() )))
                    {
                        m_refWaveBuffersAvailableMap.erase(it++); 
                    }
                    else
                    {
                        ++it;
                    }
                }

                //Resample Reference waveform
                if(DemodIsEnabledResampler())
                {
                    TimeStamper::Stamp(CalcName()+"_Resampler_Begin_");

                    int mapKey = 0;
                    if(!m_refWaveBuffersAvailableMap.empty())
                    {
                        mapKey = (m_refWaveBuffersAvailableMap.end())->first;
                        m_refWaveBuffersAvailableMap[mapKey] = SignalGetSampleRate();
                    }
                    else
                    {
                        m_refWaveBuffersAvailableMap.insert({0,SignalGetSampleRate()});
                        mapKey = 0;
                    }

                    m_refBufferName = m_originalRefBufferName+"_"+(std::to_string(mapKey)).c_str();
                    if(m_demodPreComputeData)
                    {
                        m_refPrecomputeBufferName = m_originalRefPrecomputeBufferName+"_"+(std::to_string(mapKey)).c_str();
                    }
                    
                    double resamplingRatio = SignalGetSampleRate()/SignalGetRefSampleRate();
                    
                    int newStartIndex = 0;
                    int newStopIndex = 0;
                    int outputFftSize = 0;
                    int outputFftSizeTimes2 = 0;
                    int inputFftSizeTimes2 = 0;
                    int minFftSize = 0;
                    
                    FloatM1D tempFftOutputArray;

                    Dot11axFrameConfig *inputFrameConfig = Dot11axFrameConfigFact::GetConfig(SignalGetPpduFormat(), SignalGetBandwidth());
                    if(inputFrameConfig == NULL)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to resample precomputed data! Missing WLAN frame information.", CapturePin(), NO_SITES, StringS( (CalcName()).c_str()),  __FILE__, __LINE__);
                    }
                    inputFrameConfig->SetDataCpType(SignalGetDataCyclicPrefix());
                    inputFrameConfig->SetLtfLength(SignalGetLtfLegnth());
                    inputFrameConfig->SetSamplingParams(inputSampleRate, SignalGetRefLength()/2);
                    inputFrameConfig->BuildSymbolIndices();
                    std::vector<SymbolParams> *inputFrameParams = inputFrameConfig->GetSymbolIndicesPtr();
                    int newStartIndexTimeDomain = 0;
                    int newStopIndexTimeDomain = 0;
                    int newCpSizeTimeDomainTimes2 = 0;
                    int newCpStartTimeDomain = 0;
                    FloatM1D fft;
                    size_t startIndex;
                    size_t stopIndex;
                    size_t numSymbols = inputFrameParams->size();

                    //checking for unsupported sample rates
                    for(int t=0; t<(int)numSymbols; t++)
                    {
                        if(std::fmod((*inputFrameParams)[t].fftSize*resamplingRatio, 1.0) > std::numeric_limits<double>::epsilon())
                        {
                            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "WlanExec::UpdateCaptureParams()-> ERROR-> Cannot resample reference time domain! Please check the digitizer sample rate.", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
                            delete inputFrameConfig;
                            return;
                        }

                        if(std::fmod((*inputFrameParams)[t].cpSize*resamplingRatio, 1.0) > std::numeric_limits<double>::epsilon())
                        {
                            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "WlanExec::UpdateCaptureParams()-> ERROR-> Cannot resample reference time domain! Please check the digitizer sample rate.", CapturePin(), NO_SITES, StringS((CalcName()).c_str()),  __FILE__, __LINE__);
                            delete inputFrameConfig;
                            return;
                        }
                    }
                
                    Dot11axFrameConfig *outputFrameConfig = Dot11axFrameConfigFact::GetConfig(SignalGetPpduFormat(), SignalGetBandwidth());
                    if(outputFrameConfig == NULL)
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to resample reference time domain data! Missing WLAN frame information.", CapturePin(), NO_SITES, StringS( (CalcName()).c_str()),  __FILE__, __LINE__);
                    }

                    int resampledRefTimeDomainSize = ceil(SignalGetRefLength()*resamplingRatio);

                    outputFrameConfig->SetDataCpType(SignalGetDataCyclicPrefix());
                    outputFrameConfig->SetLtfLength(SignalGetLtfLegnth());
                    outputFrameConfig->SetSamplingParams(SignalGetSampleRate(), resampledRefTimeDomainSize);
                    outputFrameConfig->BuildSymbolIndices();
                    std::vector<SymbolParams> *outputFrameParams = outputFrameConfig->GetSymbolIndicesPtr();
                    FloatM1D iFft;
                    
                    FloatM1D demodPrecomputeData;
                    if(m_demodPreComputeData)
                    {
                        demodPrecomputeData.Resize(resampledRefTimeDomainSize, 0);
                    }

                    FloatM1D demodResampledRefTimeDomain;
                    demodResampledRefTimeDomain.Resize(resampledRefTimeDomainSize, 0);

                    std::vector<SymbolParams> *minFftFrameParams;
                    if(inputSampleRate > outputSampleRate)
                    {
                        minFftFrameParams = outputFrameParams; //down
                    }
                    else
                    {
                        minFftFrameParams = inputFrameParams; //up
                    }

                    // Reference buffer
                    SitesContext cxt(LOADED_SITES_TYPE); //if the user loads the reference with some sites disabled. Next run around the data wont be there. 
                    FloatM1D refArray;
                    const StringS refBufferName = StringS((GetOriginalReferenceBuffName()).c_str()); 
                    DATABUFF.Read(refBufferName, CapturePin(), refArray);


                    for(size_t i = 0;i<numSymbols; ++i)
                    {
                        minFftSize          = (*minFftFrameParams)[i].fftSize;   
                        outputFftSize       = (*outputFrameParams)[i].fftSize;
                        inputFftSizeTimes2  = (*inputFrameParams)[i].fftSize;
                        inputFftSizeTimes2 += inputFftSizeTimes2;   
                        outputFftSizeTimes2 = outputFftSize + outputFftSize;
                        
                        tempFftOutputArray.Resize(2, 0);
                        tempFftOutputArray.Resize(outputFftSizeTimes2, 0);

                        fft = MATH.ComplexFFT(refArray.Slice((*inputFrameParams)[i].startIndex, (*inputFrameParams)[i].stopIndex));
                        
                        VP.Pick(fft,0,1, tempFftOutputArray,0,1, (minFftSize+2)); //positive halfband
                        
                        VP.Pick(fft,(inputFftSizeTimes2-minFftSize+2),1, tempFftOutputArray,(outputFftSizeTimes2-minFftSize+2),1, (minFftSize-2)); //negative halfband
                        
                        iFft = MATH.InverseComplexFFT(tempFftOutputArray);
                        
                        newCpSizeTimeDomainTimes2 = (*outputFrameParams)[i].cpSize + (*outputFrameParams)[i].cpSize;
                        newStartIndexTimeDomain = newStopIndexTimeDomain+newCpSizeTimeDomainTimes2;
                        newStopIndexTimeDomain  = newStartIndexTimeDomain + ((outputFftSizeTimes2-2)) + 1;
                
                        VP.Pick(iFft,0,1,  demodResampledRefTimeDomain,newStartIndexTimeDomain,1,  outputFftSizeTimes2);
                        VP.Pick(iFft,(outputFftSizeTimes2-newCpSizeTimeDomainTimes2),1,  demodResampledRefTimeDomain,newCpStartTimeDomain,1,  newCpSizeTimeDomainTimes2);

                        //Precomputed resampled data
                        if(m_demodPreComputeData)
                        {
                            VP.Pick(tempFftOutputArray,0,1,  demodPrecomputeData,newStartIndexTimeDomain,1,  outputFftSizeTimes2);
                        }
                         
                        newCpStartTimeDomain = newStopIndexTimeDomain+1;
                        newStopIndexTimeDomain++;

                    } // for loop over numSymbols
                    delete inputFrameConfig;
                    delete outputFrameConfig;
                    TimeStamper::Stamp(CalcName()+"_Resampler_End_writtingBuffers_Start_");

                    //Ref time domain
                    StringS refTimeDomainBuffer;
                    refTimeDomainBuffer = StringS(GetReferenceBuffName().c_str());
                    if(!DATABUFF.IsInContext(refTimeDomainBuffer))
                    {
                        DATABUFF.Create(refTimeDomainBuffer, DATABUFF_DOUBLE_DATA);
                    } 
                    else
                    {
                        DATABUFF.ReleaseStorage(refTimeDomainBuffer); //release
                    }
                    DATABUFF.Write(refTimeDomainBuffer, CapturePin(), demodResampledRefTimeDomain);//write again

                    //Precomputed Ref
                    if(m_demodPreComputeData)
                    {
                        StringS preComputedRefBuffer;
                        preComputedRefBuffer = StringS(GetReferencePrecomputeBuffName().c_str());
                        if(!DATABUFF.IsInContext(preComputedRefBuffer))
                        {
                            DATABUFF.Create(preComputedRefBuffer, DATABUFF_DOUBLE_DATA);
                        } 
                        else
                        {
                            DATABUFF.ReleaseStorage(preComputedRefBuffer); //release
                        }
                        DATABUFF.Write(preComputedRefBuffer, CapturePin(), demodPrecomputeData);//write again
                    }

                    TimeStamper::Stamp(CalcName()+"_Resampler_writtingBuffers_end_");
                }// resampler
            }// different sample rates
            else
            {
                m_refBufferName = m_originalRefBufferName;
                m_refPrecomputeBufferName = m_originalRefPrecomputeBufferName;
            }


        }// UpdateCaptureParams()



        void WlanExec::CreateBuffer(StringS resultsBuffName, StringS resultsBuffAttType, StringS resultsBuffAttName)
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
        void WlanExec::ClearCalcBuffers()
        {
            CalcGuard();
            RemoveResultsDataBuffers();

            ClearCalcReferenceBuffers();
        }

        void WlanExec::ClearCalcReferenceBuffers()
        {
            StringS refPreCompBuffer = StringS(GetReferencePrecomputeBuffName().c_str());
            DATABUFF.ReleaseStorage(refPreCompBuffer);
            if (DATABUFF.GetDataSize(refPreCompBuffer) != 0)
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("In WlanExec::ClearCalcBuffers(), refPreCompBuffer " + std::string(refPreCompBuffer) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(refPreCompBuffer))).c_str());
        
            StringS refBuffer = StringS(GetReferenceBuffName().c_str()); // Clear buffers created in WlanCalc::LoadDemodReferenceData in ModDemodWlanCalc.cpp
            DATABUFF.ReleaseStorage(refBuffer);
            if (DATABUFF.GetDataSize(refBuffer) != 0)
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("In WlanExec::ClearCalcBuffers(), refBuffer " + std::string(refBuffer) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(refBuffer))).c_str());
        
            // clearing resampled buffers, if any at any time a reference waveform is 'force' loaded 
            StringS resampledRefBufferName;
            StringS resampledRefPrecomputeBufferName;
            if(m_refWaveBuffersAvailableMap.size()>0)
            {
                for(int i=0; i<m_refWaveBuffersAvailableMap.size(); i++)
                {
                    resampledRefBufferName = StringS((m_originalRefBufferName+"_"+(std::to_string(i)).c_str()).c_str() );
                    DATABUFF.ReleaseStorage(resampledRefBufferName);
                    if (DATABUFF.GetDataSize(resampledRefBufferName) != 0)
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("In WlanExec::ClearCalcBuffers(), resampledRefBufferName " + std::string(resampledRefBufferName) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(resampledRefBufferName))).c_str());
                    
                    resampledRefPrecomputeBufferName = StringS((m_originalRefPrecomputeBufferName+"_"+(std::to_string(i)).c_str()).c_str() );
                    DATABUFF.ReleaseStorage(resampledRefPrecomputeBufferName);
                    if (DATABUFF.GetDataSize(resampledRefPrecomputeBufferName) != 0)
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("In WlanExec::ClearCalcBuffers(), resampledRefPrecomputeBufferName " + std::string(resampledRefPrecomputeBufferName) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(resampledRefPrecomputeBufferName))).c_str());
                }
            }
        }

        void WlanExec::RemoveResultsDataBuffers()
        {
            CalcGuard();
            std::set<StringS> buffNames;
            StringS resName = StringS (GetEvmResultsBuffName().c_str()); // TODO: Check if results buffers need to be deleted?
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
                    std::string msg = "In WlanExec::RemoveResultsDataBuffers() results buffer " + std::string(*it) + " not cleared for, Size = " + std::to_string(DATABUFF.GetDataSize(*it));
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str()); //TODO: UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str(), PIN, SITE, StringS(CalcName), __FILE__, __LINE__);
                    }
            }

        }// RemoveResultsDataBuffers()


        /////////////////////////////////////////////////////////////////////////////////////////////
        ////                   User Code --- Thread-safe execution only                          ////
        /////////////////////////////////////////////////////////////////////////////////////////////
        void WlanExec::userCode(LTXC::DataBuffer::BufferHandle &buff)
        {
            if(!IsCalcEnabled()) {
                // NOTE:  ReleaseGuard() must be the last call before return!
                ReleaseGuard(buff);
                return;
             }

            int uId = buff.getPinId().getUniqueId();

            TimeStamper::Stamp(CalcName()+"_Begin_"+std::to_string(uId));
  
  
            // // Remove after transfer time debug ////REMOVE
            LTXC::Cosmos::CpuTickTime startTick;
            
            const double *cptr = buff.getConstDblArray();
            
            LTXC::DataBuffer::BufferHandle offsetBuff(LTXC::DataBuffer::get().getDataBuffer(OffsetName().c_str(), buff.getPinId(), false, LTXC::DataBuffer::DblData ));
            auto const *offsetArray = offsetBuff.getConstDblArray();
            auto offset = static_cast<int>(offsetArray[0]) * 2; //x2 because sample is complex
            cptr = cptr + offset; 
            
            // Reference buffer
            LTXC::DataBuffer::BufferHandle refBuffer( LTXC::DataBuffer::get().getDataBuffer(m_refBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
            const double *ref_ary = refBuffer.getConstDblArray(); 
            unsigned ref_sz = refBuffer.getArraySize();
            
            // Precomputed Reference data symbols buffer
            LTXC::DataBuffer::BufferHandle refPrecomputeBuffer( LTXC::DataBuffer::get().getDataBuffer(m_refPrecomputeBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
            const double *ref_cache_aryConst = refPrecomputeBuffer.getConstDblArray();

            m_inputCaptureSamples = m_expectedNumComplexSamples*2; 
            
            // Setup Demod //
            wFft                zFfttt;
            Dot11axDemodulator  Demodulator(&zFfttt);
            Demodulator.SetParams(  cptr,                   
                                    m_inputCaptureSamples, 
                                    ref_ary, 
                                    ref_sz, 
                                    ref_cache_aryConst,                                       
                                    m_enableDemodPhaseTracking,
                                    m_enableDemodMagnitudeTracking, 
                                    m_enableDemodTimingTracking, 
                                    m_signalSampleRate,                  
                                    m_demodEqualizerTraining, 
                                    m_demodSynchronizationMode,
                                    uId,                                                                                                       
                                    m_demodDebug,
                                    6, // threading logic (default is 1 thread/evm calc)
                                    m_enableDemodEqualizerSmoothing,
                                    m_equalizerSmoothingSetNumSubcarriers,
                                    m_enableDemodPilotMagVsSymbolResult); 
            
            Demodulator.SetFrameParams( m_signalBandwidth,
                                        m_signalPpduFormat,
                                        m_signalDataCyclicPrefixLength, 
                                        m_signalLtfLength
                                        );
            
            Demodulator.SetSaveConstellation(m_enableDemodConstellationResult);

            if(m_demodPreComputeData && ref_cache_aryConst)
                Demodulator.SetRefSymbolData(ref_cache_aryConst, (int)refPrecomputeBuffer.getArraySize());

            // //// --- ::Early data usage procedure:: --- ////

            // //// --- Setup demodulator (initialize, allocate memory, etc...)
            Demodulator.SetupCalcUsingNamedBuffer();
            const int expectedPreambleSamples = Demodulator.GetExpectedNumPreambleComplexSamples(); //internally, if in FREE RUN, return number of all samples
            const int expectedDataSymbolsSamples = Demodulator.GetExpectedNumDataComplexSamples();
            TimeStamper::Stamp("      "+CalcName()+"_ProcessStart_"+std::to_string(uId));

            
            //Early Data --->>>>>>
            if(m_demodEqualizerTraining == LONG_TRAINING_AND_DATA || m_demodSynchronizationMode <= 1) // m_demodSynchronizationMode :: 0 --> DOT11N_FREE_RUN // 1 --> DOT11N_TRIGGERED
            {
                int blah = buff.waitForCompletion(1000); //we need to wait for all the data before starting calculation!!!
                if(blah == 0)
                {
                    // NOTE:  ReleaseGuard() must be the last call before return (COSMOS_USER_THROW() acts as a return but does not show up as a popup to the user)
                    ReleaseGuard(buff);
                    COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "WlanExec:userCode()->ERROR->Data timeout.", "");
                }
                TimeStamper::Stamp("      "+CalcName()+"_transferData_done_StartingCalc_"+std::to_string(uId)); 
                Demodulator.DemodulatePreambleUsingNamedBuffer();
                TimeStamper::Stamp("      "+CalcName()+"_PreambleProcessed_"+std::to_string(uId));
                Demodulator.DemodulateDataSymbolsUsingNamedBuffer();
                TimeStamper::Stamp("      "+CalcName()+"_DataProcessed_"+std::to_string(uId));
            }
            else
            {
                //Early data procedure :: Only available for DOT11N_TRIGGERED_BURST // LONG_TRAINING_ONLY // LONG_TRAINING_PPDU
                
                //always do preamble only once... for now!
                unsigned dataSizeRetrieved = buff.waitForAvailable(expectedPreambleSamples, 10);
                TimeStamper::Stamp("      "+CalcName()+"_received_expectedPreambleSamples_"+std::to_string(uId));
                Demodulator.DemodulatePreambleUsingNamedBuffer();
                TimeStamper::Stamp("      "+CalcName()+"_PreambleProcessed_"+std::to_string(uId));

                //one shot data symbol processing
                dataSizeRetrieved = buff.waitForAvailable(expectedPreambleSamples+expectedDataSymbolsSamples, 10);
                TimeStamper::Stamp("      "+CalcName()+"_received__DataSymbols_"+std::to_string(uId));
                Demodulator.DemodulateDataSymbolsUsingNamedBuffer();
                TimeStamper::Stamp("      "+CalcName()+"_DataSymbols_Processed_"+std::to_string(uId));
            }

            ///////////////////////////////////////////////
            //                  Results                  //
            ///////////////////////////////////////////////
            
            // EVM result values
            LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_evmResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
            rsltBuffer.setArraySize(WLAN_PEAK_SYNC_SAMPLE_LOC+1,1);
            double *rsltDat(rsltBuffer.getDblArray());
           
            rsltDat[WLAN_RMS_EVM_PCT]           = Demodulator.GetEvmResult(); 
            rsltDat[WLAN_RMS_EVM_DB]            = Demodulator.GetEvmResult(true); 
            rsltDat[WLAN_PEAK_SYM_EVM]          = Demodulator.GetPeakSymbolEvm();
            rsltDat[WLAN_PEAK_SYM_EVM_DB]       = Demodulator.GetPeakSymbolEvm(true);
            rsltDat[WLAN_PEAK_SYM_EVM_LOC]      = Demodulator.GetPeakEvmSymbol();
            rsltDat[WLAN_PEAK_SYNC_SAMPLE_LOC]  = Demodulator.GetSyncSampleLocation();
            
            //Exec time in milliseconds
            LTXC::Cosmos::CpuTickTime stopTick;
            rsltDat[WLAN_EXEC_TIME] = LTXC::Cosmos::SecondsValue(stopTick.time(startTick))*1000;            
            rsltBuffer.setDataComplete(true);


            //// Optional result captures ////
            int maxSymbolSize     = 0;
            int maxConstSize     = 0;
            int maxNumTones     = 0;
 

            //EVM Vs Symbol
            if(m_enableDemodEvmVsSymbolResult)
            {
                if (Demodulator.GetNumSymbolsAnalyzed() > 0)
                    maxSymbolSize = Demodulator.GetNumSymbolsAnalyzed();

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_evmVsSymbolResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(maxSymbolSize,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyEvmVsSymbol(rsltDat, maxSymbolSize);

                rsltBuffer.setDataComplete(true);
            }


            if(m_enableDemodConstellationResult)
            {
                if (Demodulator.GetNumSymbolsAnalyzed() > 0)
                    maxConstSize = Demodulator.GetConstellationSize();

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_constellationResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(maxConstSize,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyConstellationMsr(rsltDat, maxConstSize);
                
                rsltBuffer.setDataComplete(true);
            }

             if(m_enableDemodConstellationResult)
            {
                if (Demodulator.GetNumSymbolsAnalyzed() > 0)
                    maxConstSize = Demodulator.GetConstellationSize();

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_refConstellationResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(maxConstSize,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyConstellationRef(rsltDat, maxConstSize);
                
                rsltBuffer.setDataComplete(true);
            }

            if(m_enableDemodPilotMagVsSymbolResult)
            {
                if (Demodulator.GetNumSymbolsAnalyzed() > 0)
                    maxSymbolSize = Demodulator.GetNumSymbolsAnalyzed();

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_pilotMagVsSymbolResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(maxSymbolSize,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyPilotMagVsSymbol(rsltDat, maxSymbolSize);
                
                rsltBuffer.setDataComplete(true);
            }

            if(m_enableDemodPilotPhaseVsSymbolResult)
            {
                if (Demodulator.GetNumSymbolsAnalyzed() > 0)
                    maxSymbolSize = Demodulator.GetNumSymbolsAnalyzed();

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_pilotPhaseVsSymbolResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(maxSymbolSize,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyPilotPhaseVsSymbol(rsltDat, maxSymbolSize);
                
                rsltBuffer.setDataComplete(true);
            }


            if(m_enableDemodChannelMagResponseResult)
            {
                if (Demodulator.GetNumSymbolsAnalyzed() > 0)
                    maxNumTones = (Demodulator.GetNumTones());

                LTXC::DataBuffer::BufferHandle rsltBuffer( LTXC::DataBuffer::get().getDataBuffer(m_channelMagResponseResultBufferName.c_str(),buff.getPinId(), true, LTXC::DataBuffer::DblData)); 
                rsltBuffer.setArraySize(maxNumTones+maxNumTones,1);
                double *rsltDat(rsltBuffer.getDblArray());

                Demodulator.CopyChannelResponseCplx(rsltDat, maxNumTones+maxNumTones);

                rsltBuffer.setDataComplete(true);
            }
            
            TimeStamper::Stamp(CalcName()+"_End_"+std::to_string(uId));
        
            // NOTE:  ReleaseGuard() must be the last call before return!
            ReleaseGuard(buff);
        }; //userCode

    } //APPS
} //UTL
