#include "SpectrumExec.h"
#include "ModDemodSpectrumData.h"
#include "FftwImpl.h"
#include "SpectralEstimation_DSP.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"

#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "dev/UnisonErrors.h"

#include <algorithm>
#include <iomanip>
#include <numeric>
#include <string.h>

namespace UTL {
namespace APPS {

    using clock = LTXC::Cosmos::CpuTickTime;
    
    const char* ACLR_MAIN_TAG = "ACLR_MAIN_CHAN";
    const char* ACLR_UPPER_TAG = "_ACLR_UPPER_CHAN";
    const char* ACLR_LOWER_TAG = "_ACLR_LOWER_CHAN";

    const std::string SPECTRUM_TAG = "_SPECTRUM_ARRAY";
    const std::string RESULTS_TAG = "_RESULTS";
    const std::string MASK_TAG = "_MASK_ARRAY";
    const std::string MARKER_TAG = "_MARKER_ARRAY";
    
    const int BASIC_RESULT_SIZE = 1;
    const int PEAK_RESULT_SIZE  = 3;
    const int TONE_RESULT_SIZE  = 3;
    const int IMD_RESULT_SIZE  = 11;
    const int MARKER_RESULT_SIZE = 3;


    SpectrumExec::SpectrumExec(std::string name, const PinM &MeasurePin)
    : GenericCalcBuffered(name, MeasurePin),
    m_spectrumBufferName(name + SPECTRUM_TAG),
    m_resultsBufferName(name + RESULTS_TAG),
    m_maskMarkerBufferName(name + MASK_TAG),
    m_powerMarkerBufferName(name + MARKER_TAG),
    m_spectrumBufferSize(0),
    m_captureSize(0),
    m_captureOffset(0),
    m_spectrumData(),
    m_fftAlgorithm(),
    m_powerSetups(),
    m_phaseNoiseSetups(),
    m_peakSetups(),
    m_toneSetups(),
    m_maskSetup(),
    m_marginSetups(),
    m_imdBufferOffset(-1),
    m_rbw(0),
    m_userSetRbw(0),
    m_startFreq(0),
    m_complex(true),
    m_setupCounter(0),
    m_markerCounter(0),
    m_markerCounterCache(0),
    m_bandPowerFlag(false),
    m_phaseNoiseIntegFlag(false),
    m_peaksFlag(false),
    m_toneFlag(false),
    m_maskFlag(false),
    m_imdFlag(false),
    m_inverseFlag(false),
    m_writeMarkerArray(false),
    m_maskType(mask_type::no_value),
    m_maskRef(mask_reference::peak_power),
    m_aclrSetup({0, DUAL_CHANNEL, false}),
    m_PlotBandwidth(UTL_VOID),
    m_PlotCenterFreq(UTL_VOID),
    m_markerSpectrum(1, NAN),
    m_resultsBuffer(UTL_VOID),
    m_segments(),
    m_segmentCache(),
    m_fStart(0),
    m_fftLength(0),
    m_fftLengthCache(0),
    m_maskBuffWritten(false),
    m_maskEnabled(false),
    m_forceLoadMask(false),
    m_maskPlotAdjustment(false),
    m_loadForExecution(true),
    m_digLoops(1)
    {
        SitesContext cxt(LOADED_SITES_TYPE);
        StringS resultName = (GetSpectrumBufferName()).c_str();
        DATABUFF.Create(resultName, DATABUFF_DOUBLE_DATA);
    
        StringS resultsBufferName = (GetResultsBufferName()).c_str();
        DATABUFF.Create(resultsBufferName, DATABUFF_DOUBLE_DATA);
        DATABUFF.SetAttribute(resultsBufferName, "BuffType", "Results");
        
        DATABUFF.Create(GetMarkerBufferName().c_str(), DATABUFF_DOUBLE_DATA);
        
    }
        
    
    ////////////////////////////////////////////////////////////////////
    //Public Functions
    ////////////////////////////////////////////////////////////////////
        
    void SpectrumExec::Prepare()
    {
        CalcGuard();

        EnableCalc(m_loadForExecution);
        if(!m_loadForExecution)
            return;

        if(CalcSamples() == 0) {
                    UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "SpectrumCalc::Prepare->Spectrum has not been fully set up. Need to call ComplexSetup or RealSetup before starting calc", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                              __FILE__, __LINE__);
                              
        }
        
        LoadMask();
        m_fftLengthCache = m_fftLength;
    
        DATABUFF.ReenableExecution(GetSpectrumBufferName().c_str());
        if(isBandPowerSetup()) {
            DATABUFF.ReenableExecution(GetResultsBufferName().c_str());
        }
        
        
        m_digLoops = GetNumLoops();
    }
    
    void SpectrumExec::UpdateCaptureParams()
    {
        DATABUFF.AssignExecObject(CaptureName().c_str(), getName().c_str(), DATABUFF_PER_PIN);
        
        m_markerCounterCache = m_markerCounter; //this is so count is locked when calcs are started, used in plot function
    }
    
    void SpectrumExec::ClearCalcBuffers()
    {
        CalcGuard();
        StringS settingsBuffName = StringS (GetMarkerBufferName().c_str()); // NOTE: This is a 'settings' buffer
        DATABUFF.ReleaseStorage(settingsBuffName);
        if (DATABUFF.GetDataSize(settingsBuffName) != 0)
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, ("In SpectrumExec::ClearCalcBuffers(), settings buffer " + std::string(settingsBuffName) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(settingsBuffName))).c_str());

        RemoveResultsDataBuffers();
        // No other buffers to clear as no buffers created in SpectrumCalc class ModDemodSpectrumCalc.cpp and ModDemodSpectrumCalcImpl.h
    }

    void SpectrumExec::RemoveResultsDataBuffers()
    {
        CalcGuard();
        std::set<StringS> buffNames;

        StringS resName = StringS (GetSpectrumBufferName().c_str()); 
        DATABUFF.ReleaseStorage(resName);
        buffNames.insert(resName);

        resName = StringS (GetResultsBufferName().c_str()); 
        DATABUFF.ReleaseStorage(resName);
        buffNames.insert(resName);

        resName = StringS (GetPowerMarkersName().c_str());
        DATABUFF.ReleaseStorage(resName);
        buffNames.insert(resName);

        for (auto it = buffNames.begin(); it != buffNames.end(); ++it)
        {
            if (DATABUFF.GetDataSize(*it) != 0){
                std::string msg = "In SpectrumExec::RemoveResultsDataBuffers(), results buffer " + std::string(*it) + " not cleared, Size = " + std::to_string(DATABUFF.GetDataSize(*it));
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str()); //TODO: UTL_ReportError( UTL_ERR_GENERIC_WARNING, msg.c_str(), PIN, SITE, StringS(CalcName), __FILE__, __LINE__);
            }
        }
    }
    
    void SpectrumExec::ComplexSetup( const IntS &NumSamples, const FloatS &SampleRate, const FloatS &rbw, const FloatS &CenterFrequency, const FloatS percentOverlap, const SpectrumDetectorMode &detectorMode)
    {
        CalcGuard();
        SetCalcSamples(NumSamples);
        if(NumSamples == 0) {
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "SpectrumCalc::ComplexSetup->Number of Samples cannot be 0. Setting Samples to 256", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                              __FILE__, __LINE__);
                              
                    SetCalcSamples(256);
        }
        
    clock start;
        SetUserSetRbw(rbw);
        SetCalcFrequency(CenterFrequency);
        SetCalcSampleRate(SampleRate);       
        
        UnsignedS requiredSize = (unsigned)(SampleRate / rbw);
//        std::cout<< "SpectrumExec::ComplexSetup:: requiredSize : " << requiredSize << " CalcSamples(): " << CalcSamples() << std::endl;
        UnsignedS size, sizeCplx;
        if (requiredSize > CalcSamples())
            size = CalcSamples();
        else
            size = requiredSize;

 
        size = FftSizeManager::FindFFTSize(size, true);
//        size = MD_MATH.FindFftSize(size);
//        std::cout<< "SpectrumExec::ComplexSetup:: size: "<< size << std::endl;
        sizeCplx = size * 2;
    
    
        FloatS percentOverlapToUse = percentOverlap;
        if (percentOverlap > 1.0 || percentOverlap < 0.0)
        {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "Spectrum::ComplexSetup->Invalid percentOverlap. Valid range is 0 to 1.0. Using 0.5 default", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                              __FILE__, __LINE__);
                              
            percentOverlapToUse = 0.5;
        }
    
        SetRbw(SampleRate / FloatS((double)size));
        
        
        m_fStart = CenterFrequency - (m_rbw * size / 2);
        m_fftLength = size;
    
        unsigned OverlapN = (int)MATH.Round(((double)sizeCplx * (1 - percentOverlapToUse))); // /10;  //50Z% 10 for 90 cp
        if (OverlapN % 2)
            --OverlapN;
            
            
        //OverlapN = OverlapN*2; //this is legacy bug, fixing will be test time hit
        unsigned vbwBins = 1;
        //int detectorMode = 0; //set to average mode 
    clock setparams;    
        ClearMeasurements();
        m_segments.clear();
        m_maskEnabled = false;
        
        SetSpectrumBufferSize(sizeCplx/2);
        SetupSpectrum(sizeCplx, OverlapN, vbwBins, detectorMode, m_rbw, m_fStart);
        SetExpectedCaptureSize(int(CalcSamples())*2);
        SetComplex(true);
    
    clock setExec;
        StringS resultName = (GetSpectrumBufferName()).c_str();
    
        DATABUFF.SetAttribute(resultName, "BuffType", "Plot");
        DATABUFF.SetAttribute(resultName, "PLOT_START", CONV.FloatToString(m_fStart));
        DATABUFF.SetAttribute(resultName, "PLOT_STEP", CONV.FloatToString(m_rbw));
        
    clock setattributes;
    
    
    //std::cout << "Set Params = " << setparams.time(start) << std::endl;
    //std::cout <<"Set Exec Params = " << setExec.time(setparams) <<std::endl;
    //std::cout <<"Set Attributes = " << setattributes.time(setExec) << std::endl;
    //std::cout << "Total Complex setup = " << setattributes.time(start) << std::endl;
    
    }
    
    void SpectrumExec::RealSetup(const IntS &NumSamples, const FloatS &SampleRate, const FloatS &rbw, const FloatS &StartFrequency, const FloatS &PercentOverlap, const SpectrumDetectorMode &detectorMode)
    {
        CalcGuard();
        
        SetCalcSamples(NumSamples);
        if(NumSamples == 0) {
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "SpectrumCalc::RealSetup->Number of Samples is less than minimum capture size. Setting Samples to 256", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                              __FILE__, __LINE__);
                              
                    SetCalcSamples(256);
        }
        
        SetCalcFrequency(StartFrequency);
        SetCalcSampleRate(SampleRate);
        
        SetUserSetRbw(rbw);
        UnsignedS requiredSize = (unsigned)(SampleRate / rbw);
        UnsignedS size;
        if (requiredSize > CalcSamples())
            size = CalcSamples();
        else
            size = requiredSize;
    
        size = FftSizeManager::FindFFTSize(size, true);
    
        FloatS percentOverlapToUse = PercentOverlap;
        if (PercentOverlap > 1.0 || PercentOverlap < 0.0)
        {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "Spectrum::RealSetup->Invalid percentOverlap. Valid range is 0 to 1.0. Using 0.5 default", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                              __FILE__, __LINE__);
                              
            percentOverlapToUse = 0.5;
        }
    
        SetRbw(SampleRate / FloatS((double)size));
        m_fStart = StartFrequency;
        
        m_fftLength = size/2 + 1;;
    
        unsigned OverlapN = (int)MATH.Round(((double)size * (1 - percentOverlapToUse)));
        unsigned vbwBins = 1;
        //int detectorMode = 0;
    
        ClearMeasurements();
        m_segments.clear();
        m_maskEnabled = false;
    
        SetSpectrumBufferSize(m_fftLength);
        SetupSpectrum(size, OverlapN, vbwBins, detectorMode, m_rbw, m_fStart);
        SetExpectedCaptureSize(int(CalcSamples()));
        SetComplex(false);
    
    
        StringS resultName = (GetSpectrumBufferName()).c_str();
    
        DATABUFF.SetAttribute(resultName, "BuffType", "Plot");
        DATABUFF.SetAttribute(resultName, "PLOT_START", CONV.FloatToString(m_fStart));
        DATABUFF.SetAttribute(resultName, "PLOT_STEP", CONV.FloatToString(m_rbw));
        
    
    }
    
    
    void SpectrumExec::SetupBandMeasure(const StringS &MeasureTag, const FloatS &CenterFrequency, const FloatS &Bandwidth)
    {   
        CalcGuard();
        bool isNewMeasure = !isBandPowerSetup();
        int   sumBins = MATH.Round(double(Bandwidth) / m_rbw);
        int   centerB = MATH.Round((double(CenterFrequency) - m_fStart) / m_rbw);
        int   start   = centerB - (sumBins / 2);
        int   stop    = centerB + (sumBins / 2);
        
        if (stop >= m_fftLength || start >= m_fftLength){
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "Spectrum::SetBandPower -> ERROR: requestedfrequency is outside of the captured bandwidth", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                              __FILE__, __LINE__);
            
    
            stop  = m_fftLength - 1;
            start = m_fftLength - 1;
        }
    
        if (stop >= m_fftLength)
            stop = m_fftLength - 1;
        if (start > m_fftLength)
            start = m_fftLength - 1;
    
        if (start < 0)
            start = 0;
        if (stop < 0)
            stop = 0;
    
        if (stop < start){
            int tmp   = stop;
            stop  = start;
            start = tmp;
        }
    
        int realBinStart;
        int realBinStop;
        int complexBinStart;
        int complexBinStop;
        
        if(m_complex){
            if( (start < m_fftLength/2) && (stop >= m_fftLength/2)){
                realBinStart = 0;
                realBinStop = stop - m_fftLength/2;
                complexBinStart = start + m_fftLength/2;
                complexBinStop = m_fftLength-1;
            }
            else if( stop < m_fftLength/2 ){
                realBinStart = -1;
                realBinStop  = -1;
                complexBinStart = start + m_fftLength/2;
                complexBinStop = stop + m_fftLength/2;
            }
            else if( start >= m_fftLength/2){
                realBinStart = start - m_fftLength/2;
                realBinStop = stop - m_fftLength/2;
                complexBinStart = -1;
                complexBinStop  = -1;
            }
            SetupBandMeasurement(std::string(MeasureTag), realBinStart, realBinStop, complexBinStart, complexBinStop);
        }
        else {
            realBinStart = start;
            realBinStop = stop;
            complexBinStart = -1;
            complexBinStop = -1;
            
            SetupBandMeasurement(std::string(MeasureTag), realBinStart, realBinStop, complexBinStart, complexBinStop);
        }
        
        
    }
    
    void SpectrumExec::SetupAclrMeasure(const StringS &ChannelTag, const FloatS &CenterFrequency, const FloatS &MainChannelBandwidth, const FloatS &Offset, const FloatS &Bandwidth, const AclrChannel &channel)
    {
        CalcGuard();
        
        m_aclrSetup = { CenterFrequency, channel, true };
        this->SetupBandMeasure(ACLR_MAIN_TAG, CenterFrequency, MainChannelBandwidth);
        if(channel == UPPER_CHANNEL || channel == DUAL_CHANNEL)
            this->SetupBandMeasure(ChannelTag + ACLR_UPPER_TAG, CenterFrequency + Offset, Bandwidth);
        if(channel == LOWER_CHANNEL || channel == DUAL_CHANNEL)
            this->SetupBandMeasure(ChannelTag + ACLR_LOWER_TAG, CenterFrequency - Offset, Bandwidth);
    }
    
    void SpectrumExec::SetupAclrMeasure(const StringS &ChannelTag, const FloatS &CenterFrequency, const FloatS &MainChannelBandwidth, const FloatS &Offset, const FloatS &Bandwidth)
    {
        SetupAclrMeasure(ChannelTag, CenterFrequency, MainChannelBandwidth, Offset, Bandwidth, DUAL_CHANNEL);
    }
    
    
    void SpectrumExec::AddAclrChannel(const StringS &ChannelTag, const FloatS &Offset, const FloatS &Bandwidth)
    {
        CalcGuard();
        
        if( m_aclrSetup.enabled ){
            AclrInfo info = m_aclrSetup;
            if(info.channel == UPPER_CHANNEL || info.channel == DUAL_CHANNEL)
                this->SetupBandMeasure(ChannelTag + ACLR_UPPER_TAG, info.centerFrequency + Offset, Bandwidth);
            if(info.channel == LOWER_CHANNEL || info.channel == DUAL_CHANNEL)
                this->SetupBandMeasure(ChannelTag + ACLR_LOWER_TAG, info.centerFrequency - Offset, Bandwidth);
        }
        else
            std::cout << "Error::No Aclr setup Exists." << std::endl;
    }
    
    void SpectrumExec::SetupIntegratedPhaseNoise(const StringS &MeasureTag, const FloatS &carrierOffsetStartFrequency, const FloatS &carrierOffsetStopFrequency)
    {
        CalcGuard();
        //Check whether measurement exists
        FloatS startf = carrierOffsetStartFrequency;
        FloatS stopf  = carrierOffsetStopFrequency;
        if (carrierOffsetStopFrequency < carrierOffsetStartFrequency)
        {
            stopf  = carrierOffsetStartFrequency;
            startf = carrierOffsetStopFrequency;
        }
    
        //hand parameters down to spectrum
        int startBin = MATH.Round(startf/m_rbw);
        int stopBin = MATH.Round(stopf/m_rbw);
        SetupIntegratedPhaseMeasurement(std::string(MeasureTag), startBin, stopBin);
        
    }
    
    void SpectrumExec::SetupPhaseNoise(const StringS &MeasureTag, const FloatS &CarrierOffset, const FloatS &Bandwidth)
    {
        CalcGuard();
        //hand parameters down to spectrum
        int integrateBins;
        if(Bandwidth == UTL_VOID)
            integrateBins = 0;
        else
            integrateBins = MATH.Round(Bandwidth/m_rbw);
        int offsetBin = MATH.Abs(MATH.Round(CarrierOffset/m_rbw));
          
        SetupPhaseMeasurement(std::string(MeasureTag), offsetBin, integrateBins);
    }
    
    void SpectrumExec::SetupPeakPower(const StringS &MeasureTag)
    {
        CalcGuard();
        SetupPeakMeasurement(std::string(MeasureTag), nan(""),nan(""));
    }
    
    void SpectrumExec::SetupPeakFrequency(const StringS &MeasureTag)
    {
        CalcGuard();
        SetupPeakMeasurement(std::string(MeasureTag), nan(""),nan(""));
    }
    
    void SpectrumExec::SetupPeakPower(const StringS &MeasureTag, const FloatS &centerFreq, const FloatS &bandwidth)
    {
        CalcGuard();
        SetupPeakMeasurement(std::string(MeasureTag), centerFreq, bandwidth);
    }
    
    void SpectrumExec::SetupPeakFrequency(const StringS &MeasureTag, const FloatS &centerFreq, const FloatS &bandwidth)
    {
        CalcGuard();
        SetupPeakMeasurement(std::string(MeasureTag), centerFreq, bandwidth);
    }
    
    void SpectrumExec::SetupTonePower(const StringS &MeasureTag)
    {
        CalcGuard();
        SetupToneMeasurement(std::string(MeasureTag), nan(""));
    }
    
    void SpectrumExec::SetupToneFrequency(const StringS &MeasureTag)
    {
        CalcGuard();
        SetupToneMeasurement(std::string(MeasureTag), nan(""));
    }
    
    void SpectrumExec::SetupTonePower(const StringS &MeasureTag, const FloatS &frequency)
    {
        CalcGuard();
        SetupToneMeasurement(std::string(MeasureTag), frequency);
    }
    
    FloatM SpectrumExec::GetResult(int index) const
    {
        StringS localResultName = GetResultsBufferName().c_str();
        
        if(!IsCalcEnabled()) {
         return -999;
        }
        
        if(IsWrongDeviceId()) {
            return -999;
        }
        
        UnsignedM resultSize(DATABUFF.WaitForData(localResultName, CapturePin(), DataTimeout()));
        FloatM1D resultsBuffer(resultSize[*ActiveSites.Begin()], -999);
        
        
        if(resultSize.AnyEqual(0)) { //if(DATABUFF.IsDataComplete(localResultName, CapturePin()).AnyEqual(false)) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "Spectrum::Measurement timed out while waiting for results", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                              __FILE__, __LINE__);
            return -999;
        }
        
        DATABUFF.Read(localResultName, CapturePin(), resultsBuffer);
        return resultsBuffer[index];
    }
    
        
    void SpectrumExec::GetResults(const StringS &ResultTag, FloatM &Result) const
    {
        GetResults(ResultTag, 0, Result);
    }
    
    void SpectrumExec::GetResults(const StringS &ResultTag, const UnsignedS &CaptureNum, FloatM &Result) const
    {
        int position = GetBandPowerPosition(std::string(ResultTag));
        if(position < 0)
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                            "Spectrum::The measurement setup for the requested Band Power result does not exist", 
                            CapturePin(), 
                            NO_SITES, 
                            StringS(CalcName().c_str()), 
                            ResultTag, 
                            __FILE__, __LINE__); 
                            
        if(CaptureNum > (m_digLoops - 1)){
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                            "Spectrum::Requested capture index is greater than number of captures in setup.", 
                            CapturePin(), 
                            NO_SITES, 
                            StringS(CalcName().c_str()), 
                            ResultTag, 
                            __FILE__, __LINE__); 
                            }
        Result = GetResult(position+(m_setupCounter*CaptureNum));
    }
    
    void SpectrumExec::GetPhaseNoiseResults(const StringS &ResultTag, FloatM &Result) const
    {
        int position = GetPhaseNoisePosition(std::string(ResultTag));
        if(position < 0) {
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "Spectrum::The measurement setup for the requested margin test does not exist", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                             ResultTag, 
                             __FILE__, __LINE__);
         }
        Result = GetResult(position);
    }
    
    FloatM SpectrumExec::GetAclrResult( const StringS &ChannelTag, const AclrChannel &channel) const
    {
        int position = GetBandPowerPosition(std::string(ACLR_MAIN_TAG));
        if(position < 0)
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                            "Spectrum::The measurement setup for the requested ACLR results does not exist", 
                            CapturePin(), 
                            NO_SITES, 
                            StringS(CalcName().c_str()), 
                            ChannelTag, 
                            __FILE__, __LINE__);
        
        FloatM mainChan = GetResult(position);
        FloatM sideChan = GetAclrAbsPower(ChannelTag, channel);
        
        return (sideChan - mainChan);    
    }
    
    FloatM SpectrumExec::GetAclrAbsPower(const StringS &ChannelTag, const AclrChannel &channel) const
    {
        //check for valid setup
        int positionUpper = GetBandPowerPosition(std::string(ChannelTag) + ACLR_UPPER_TAG);
        int positionLower = GetBandPowerPosition(std::string(ChannelTag) + ACLR_LOWER_TAG);
        if(positionUpper < 0 && positionLower < 0)
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                            "Spectrum::The measurement setup for the requested ACLR channel does not exist", 
                            CapturePin(), 
                            NO_SITES, 
                            StringS(CalcName().c_str()), 
                            ChannelTag, 
                            __FILE__, __LINE__);
                            
        AclrInfo info = m_aclrSetup;
        
        FloatM lowChan(0), uppChan(0);
        if(info.channel == DUAL_CHANNEL){
            uppChan = GetResult(positionUpper);
            lowChan = GetResult(positionLower);
        }
        
        else if(info.channel == UPPER_CHANNEL){
            uppChan = GetResult(positionUpper);
        }
        else if(info.channel == LOWER_CHANNEL){
            lowChan = GetResult(positionLower);
        }
        
        //new if/else statement return correct channel
        if(channel == UPPER_CHANNEL && info.channel == UPPER_CHANNEL){
            return uppChan;
        }
        else if(channel == LOWER_CHANNEL && info.channel == LOWER_CHANNEL){
            return lowChan;
        }
        
        else if(info.channel == DUAL_CHANNEL){
        
            if(channel == UPPER_CHANNEL) {
                return uppChan;
            }  
            else if(channel == LOWER_CHANNEL) {
                return lowChan;
            }
            else {
                 FloatM highestChanPower(0.0);
                 for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                 { 
                     highestChanPower[*si] = (lowChan[*si] > uppChan[*si]) ? lowChan[*si] : uppChan[*si];
                 }
                 return highestChanPower;
            }
        }
        
        else {
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                            "Spectrum::The channel request for the ACLR results does not match the channel settings used in the Aclr setup", 
                            CapturePin(), 
                            NO_SITES, 
                            StringS(CalcName().c_str()), 
                            ChannelTag, 
                            __FILE__, __LINE__);
            return -1;
        }
                            
    }
    
    void SpectrumExec::GetAclrCenterChannelPower(FloatM &Result) const
    {
        int position = GetBandPowerPosition(ACLR_MAIN_TAG);
        if(position < 0)
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "Spectrum::The measurement setup for the requested ACLR result does not exist", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                             StringS(ACLR_MAIN_TAG), 
                             __FILE__, __LINE__);
                             
        Result = GetResult(position);
    }
    
    void SpectrumExec::GetSpectrum(FloatM1D &SpectrumArray) const
    {
        StringS localResultName = GetSpectrumBufferName().c_str();
        if(!IsCalcEnabled()) {
            return;
        }
        UnsignedM resultSize(DATABUFF.WaitForData(localResultName, CapturePin(), DataTimeout()));
        SpectrumArray.Resize(resultSize[*ActiveSites.Begin()], -999, SV_CONTENT_LOSE);
        

        
        if(resultSize.AnyEqual(0)) { //if(DATABUFF.IsDataComplete(localResultName, CapturePin()).AnyEqual(false)) {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                                 "Spectrum::Measurement timed out while waiting for results", 
                                 CapturePin(), 
                                 NO_SITES, 
                                 StringS(CalcName().c_str()),  
                                 __FILE__, __LINE__);
                return;
        }
        
        if(IsWrongDeviceId()) {
            return;
        }
        
        DATABUFF.Read(localResultName, CapturePin(), SpectrumArray);
    }
    
    void SpectrumExec::GetMarkerArray(FloatM1D &markers) const
    {
        StringS localResultName = GetMarkerBufferName().c_str();
        if(!IsCalcEnabled()) {
            return;
        }
        
        if(IsWrongDeviceId()) {
            return;
        }
        
        UnsignedM resultSize(DATABUFF.WaitForData(localResultName, CapturePin(), DataTimeout()));
        markers.Resize(resultSize[*ActiveSites.Begin()], -999, SV_CONTENT_LOSE);
        

        if(resultSize.AnyEqual(0)) { //if(DATABUFF.IsDataComplete(localResultName, CapturePin()).AnyEqual(false)) {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                                 "Spectrum::Measurement timed out while waiting for results", 
                                 CapturePin(), 
                                 NO_SITES, 
                                 StringS(CalcName().c_str()),  
                                 __FILE__, __LINE__);
                return;
            }
            

        
        DATABUFF.Read(localResultName, CapturePin(), markers);
    }
    
    FloatM SpectrumExec::GetPeakPower(const StringS &MeasureTag) const
    {
        int position = GetPeakPosition(std::string(MeasureTag));
        if(position < 0)
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "Spectrum::The measurement setup for the requested peak power does not exist", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                             MeasureTag, 
                             __FILE__, __LINE__);
    
        return GetResult(position);
    }
    
    FloatM SpectrumExec::GetPeakFrequency(const StringS &MeasureTag) const
    {
        int position = GetPeakPosition(std::string(MeasureTag));
        if(position < 0)
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "Spectrum::The measurement setup for the requested peak frequency does not exist", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                             MeasureTag, 
                             __FILE__, __LINE__);
    
        return GetResult(position+1);
    }
    
    IntM SpectrumExec::GetPeakSegment(const StringS &MeasureTag) const
    {
        if(!m_complex || (m_spectrumData.detectorMode != 1)){
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                                 "Spectrum::Peak Segment is only supported with complex capture and SPECTRUM_DET_PEAK_HOLD mode.", 
                                 CapturePin(), 
                                 NO_SITES, 
                                 StringS(CalcName().c_str()), 
                                 MeasureTag, 
                                 __FILE__, __LINE__);
        }
        
        int position = GetPeakPosition(std::string(MeasureTag));
        if(position < 0)
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "Spectrum::The measurement setup for the requested peak segment does not exist", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                             MeasureTag, 
                             __FILE__, __LINE__);
    
        return IntM(GetResult(position+2));
    }
    
    TonePowerResults SpectrumExec::GetToneResults(const StringS &MeasureTag) const
    {
        int position = GetTonePosition(std::string(MeasureTag));
        if(position < 0)
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "Spectrum::The measurement setup for the requested tone results does not exist", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                             MeasureTag, 
                             __FILE__, __LINE__);
    
        TonePowerResults toneResults;
        toneResults.TonePowerdBm = GetResult(position);
        toneResults.ToneFrequencyHz = GetResult(position+1);
        toneResults.ToneProbability = GetResult(position+2);
        return toneResults;
    }
    
    void SpectrumExec::SetMaskType(const mask_type type)
    {
        CalcGuard();
        if( m_maskType == mask_type::no_value ) {
                m_maskType = type;
        }
        else if ( m_maskType != type ) { 
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "Spectrum::Unable to determine Mask Type. Check to make sure type and limits are set correctly", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                             __FILE__, __LINE__);
        }
          
    }
    
    void SpectrumExec::SetMaskReference(const FloatS Frequency, const FloatS Bandwidth, const MaskReference &ReferenceType)
    {
        if(ReferenceType == BAND_POWER)
            SetupMarkerReference(double(Frequency), double(Bandwidth), mask_reference::band_power);
        else
            SetupMarkerReference(double(Frequency), double(Bandwidth), mask_reference::peak_power);
    }
    
    
    void SpectrumExec::SetLinearMarker(const FloatM &startFreq, const FloatM &startValuedBm, const FloatM &stopFreq,
                                          const FloatM &stopValuedBm, const BoolS &RelativeCompare)
    {
        CalcGuard();
        m_maskEnabled = true;
        IntM startBin = MATH.Round((startFreq - m_fStart) / m_rbw);
        IntM stopBin  = MATH.Round((stopFreq - m_fStart) / m_rbw);
    
        FloatM startVal = startValuedBm;
        FloatM stopVal  = stopValuedBm;
        
        maskSegment newSegment;
        SiteIter si;
        for (si = ActiveSites.Begin(); !si.End(); ++si)
        {
            if (stopBin[*si] >= m_fftLength)
                stopBin[*si] = m_fftLength - 1;
        
            if (startBin[*si] >= m_fftLength)
                startBin[*si] = m_fftLength - 1;
            if (startBin[*si] < 0)
                startBin[*si] = 0;
            if (stopBin[*si] < 0)
                stopBin[*si] = 0;
        
            if (stopBin[*si] < startBin[*si])
            {
                IntS   temp = stopBin[*si];
                FloatS val  = stopVal[*si];
        
                stopBin[*si] = startBin[*si];
                stopVal[*si] = startVal[*si];
        
                startBin[*si] = temp;
                startVal[*si] = val;
            }
            if (stopBin[*si] >= m_fftLength)
                stopBin[*si] = m_fftLength - 1;
            if (startBin[*si] < 0)
                startBin[*si] = 0;
    
            newSegment.startBin[*si] = startBin[*si];
            newSegment.startValue[*si] = startVal[*si];
            newSegment.stopBin[*si] = stopBin[*si];
            newSegment.stopValue[*si] = stopVal[*si];
                
        }
        
        m_segments.push_back(newSegment);
        
        if(RelativeCompare){
            SetMaskType(mask_type::relative_compare);
        }
        else {
            SetMaskType(mask_type::absolute_compare);
        }
        
    }
    
    void SpectrumExec::SetBandMarker(const FloatM &centerFreq, const FloatS &bandwidth, const FloatM &valuedBm, const BoolS &RelativeCompare)
    {
        CalcGuard();
        m_maskEnabled = true;
        IntM sumBins = FloatM(MATH.Round(bandwidth / m_rbw));
        IntM centerB = MATH.Round((centerFreq - m_fStart) / m_rbw);
        IntM start   = centerB - (sumBins / 2);
        IntM stop    = centerB + (sumBins / 2);
    
        if (stop >= m_fftLength)
            stop = m_fftLength - 1;
        if (start < 0)
            start = 0;
    
        maskSegment newSegment;
        newSegment.startBin = start;
        newSegment.startValue = valuedBm;
        newSegment.stopBin = stop;
        newSegment.stopValue = valuedBm;
        m_segments.push_back(newSegment);
        
        if(RelativeCompare){
            SetMaskType(mask_type::relative_compare);
        }
        else {
            SetMaskType(mask_type::absolute_compare);
        }
    
    }
    
    void SpectrumExec::SetupMaskMarginBand(const StringS &MarginTag, const FloatS &centerFreq, const FloatS &bandwidth)
    {
        CalcGuard();
            IntS sumBins  = MATH.Round(bandwidth / m_rbw);
            IntS centerB  = round((centerFreq - m_fStart) / m_rbw);
            IntS startBin = centerB - (sumBins / 2);
            IntS stopBin  = centerB + (sumBins / 2);
            
            if(stopBin >= m_fftLength)
                stopBin = m_fftLength -1;
            if(startBin < 0)
                startBin = 0;
                
            SetupMargin(std::string(MarginTag), int(startBin), int(stopBin));

            // std::cout<<"centerFreq "<<centerFreq<<" bandwidth "<<bandwidth<<std::endl;
            // std::cout<<"m_fStart "<<m_fStart<<" centerB "<<centerB<<" startBin "<<startBin<<" stopBin "<<stopBin<<std::endl;
    }
    
    void SpectrumExec::LoadMask()
    {
        CalcGuard();
        //we want to at least reload the mask if the number of samples in the fft will be different
        //if the length doesn't change the mask could still be different but we won't know to reload
        //but at least we won't try to index out of bounds
        if(m_fftLength != m_fftLengthCache) { 
            m_maskBuffWritten = false;
        }
        
        if(m_maskEnabled) {
        
            //check segment list against cache to determine if reload is needed
            if(m_segments.size() != m_segmentCache.size()){
                m_maskBuffWritten = false;
            }
            else {
                std::vector<maskSegment> loadedSegments = m_segmentCache;
                
                
                
                auto findMatch = [](maskSegment &pattern, std::vector<maskSegment> &segmentList){ 
                
                    auto nearly_equal = [](double a, double b)
                    {
                      if (a == b) return true;
                    
                      auto diff = std::abs(a-b);
                        
                      return ( diff < std::numeric_limits<double>::epsilon() );
                    };
                
                    for(std::vector<maskSegment>::iterator it= segmentList.begin(); it != segmentList.end(); ++it){
                    
                        bool segmentEqual = true;
                        for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si){
                            
                            auto isThisSiteEqual = nearly_equal(pattern.startBin[*si],   (*it).startBin[*si])   &&
                                                   nearly_equal(pattern.startValue[*si], (*it).startValue[*si]) &&
                                                   nearly_equal(pattern.stopBin[*si],    (*it).stopBin[*si])    &&
                                                   nearly_equal(pattern.stopValue[*si], (*it).stopValue[*si]);
                                
                            if( !isThisSiteEqual )
                                    segmentEqual = false;
                                
                        }
                        
                        if(segmentEqual)
                            return it;

                    }
                    
                    return segmentList.end();
                };
                
                for( std::vector<maskSegment>::iterator it= m_segments.begin(); it != m_segments.end(); ++it){
                    auto match = findMatch(*it, loadedSegments);
                    if(match != loadedSegments.end()){
                        loadedSegments.erase(match);
                    }
                    else {
                        m_maskBuffWritten = false; //if there is no match then the user changed or added a segment
                                                   //and the mask should be reloaded
                        break;
                    }
                 }
                 
                 if(loadedSegments.size() != 0){ //if there are still segments in the cache that haven't been removed
                                                 // then mask the mask has been changed and needs reload
                    m_maskBuffWritten = false;
                 }
            }
        
        
            if(!m_maskBuffWritten) {

                m_markerSpectrum.Resize(m_fftLength, NAN, SV_CONTENT_LOSE);
                StringS markerBuff = GetMarkerBufferName().c_str();
                /////
                for( std::vector<maskSegment>::iterator it= m_segments.begin(); it != m_segments.end(); ++it) {
                        IntM startBin = (*it).startBin;
                    FloatM startVal = (*it).startValue;
                    IntM stopBin = (*it).stopBin;
                    FloatM stopVal = (*it).stopValue;
                            FloatM1D mask(m_fftLength);
                for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                {   
            
                    
            
                    if (stopBin[*si] == startBin[*si])
                    {
                        mask[*si][stopBin[*si]] = startVal[*si];
                    }
                    else
                    {
                
                        mask[*si].Slice(startBin[*si], stopBin[*si]) = MATH.GenerateRamp(
                            stopBin[*si] - startBin[*si] + 1, startVal[*si], stopVal[*si]);
                    }
                
                    // TIME.StartTimer();
                    if(m_maskType == mask_type::relative_compare){
                        mask[*si] = CONV.dBToPowerRatio(mask[*si]);
                    }
                    else {
                        mask[*si] = CONV.dBmToVolts(mask[*si] + 1e-19, 50.0); // THIS THING IS SLOWWWWWWWWWWWWWWWWWWW
                        mask[*si] *= MATH.Sqrt(FloatS(2.0));
                        mask[*si] *= mask[*si];
                    }
                    
                
                    m_markerSpectrum[*si].Slice((int)startBin[*si], (int)stopBin[*si]) =
                        mask[*si].Slice(startBin[*si], stopBin[*si]);
                }
                }
                //////
        
                DATABUFF.Create(markerBuff, DATABUFF_DOUBLE_DATA);
                DATABUFF.Write(markerBuff,CapturePin() , m_markerSpectrum);
                DATABUFF.SetAttribute(markerBuff, "BuffType", "MaskArray");
                
                m_segmentCache = m_segments;
            }
        if(m_maskType == mask_type::no_value)
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "Spectrum::Unable to determine Mask Type. Check to make sure type and limits are set correctly", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                             __FILE__, __LINE__);
    
        SetupMarkerMask(0.0, 0.0, m_maskType);
        if(m_maskType == mask_type::relative_compare)
            m_maskPlotAdjustment = true;
        else
            m_maskPlotAdjustment = false;
         
         if(!m_forceLoadMask) {
            m_maskBuffWritten = true;
         }
         else {
            m_maskBuffWritten = false;
         }   
            
        }
    }
    
    void SpectrumExec::SetupMaskMargin(const StringS &MarginTag, const FloatS &StartFreq, const FloatS &StopFreq)
    {
        CalcGuard();
        IntS startBin = MATH.Round((StartFreq - m_fStart)/m_rbw);
        IntS stopBin = MATH.Round((StopFreq - m_fStart)/m_rbw);
        
        if (stopBin >= m_fftLength)
            stopBin = m_fftLength - 1;
        if (startBin < 0)
            startBin = 0;
            
        if (stopBin < startBin){
            IntS   temp = stopBin;
            stopBin = startBin;
            startBin = temp;
        }
        
        if (stopBin >= m_fftLength)
            stopBin = m_fftLength - 1;
        if (startBin < 0)
            startBin = 0;
            
        SetupMargin(std::string(MarginTag), int(startBin), int(stopBin));
    }
    
    FloatM SpectrumExec::GetMinMaskMargin(const StringS &MarginTag) const
    {
        int position = GetMaskMarginPosition(std::string(MarginTag));
        
        if(position < 0) {
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "Spectrum::The measurement setup for the requested margin test does not exist", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                             MarginTag, 
                             __FILE__, __LINE__);
             return -999;
         }
         
         //GetResult has this check but PowerRatioToDB will not handle a negative number
         if(!IsCalcEnabled()) {
            return -999;
        }
    
        FloatM res = GetResult(position);
        for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        {  
            if(res[*si] < 0)
            {
                res[*si] = -999;
            }
            else
            {
                res[*si] = CONV.PowerRatioTodB(res[*si]);
            }
        }
        return res;
    }

    FloatM SpectrumExec::GetMinMaskMarginFrequency(const StringS &MarginTag) const
    {
        int position = GetMaskMarginFrequencyPosition(std::string(MarginTag));
        
        if(position < 0) {
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "Spectrum::The measurement setup for the requested margin test does not exist", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                             MarginTag, 
                             __FILE__, __LINE__);
             return -999;
         }
         
         //GetResult has this check but PowerRatioToDB will not handle a negative number
         if(!IsCalcEnabled()) {
            return -999;
        }
    
        return GetResult(position);
    }
    
    void SpectrumExec::SetupIMD()
    {
        CalcGuard();
        SetupImd();
    }
    
    ObwResults SpectrumExec::GetObw(const FloatS &percentPower)
    {
        FloatM1D spectrum(1, 0);
            spectrum = 1;
        this->GetSpectrum(spectrum);
        if(m_complex){
            FloatM1D tempSpectrum = spectrum;
            MD_MATH.FftShift(tempSpectrum, spectrum);
        }
    
        ObwResults results;
    
        FloatM    totalPower   = MATH.Sum(spectrum);
        UnsignedS spectrumSize = spectrum.GetSize();
    
        FloatM    pct_pwr = (((100.0 - percentPower) / 2.0) / 100.0) * totalPower;
        //FloatM    pct_pwr = (((100.0 - 99.0) / 2.0) / 100.0) * 1.0;
        UnsignedS i(0);
        UnsignedM lower_bin(0), upper_bin(0);
    
        upper_bin        = spectrumSize;
        lower_bin        = 0;
        FloatS sum_power = 0.0;
    
        FloatM   forwardSum = 0.0;
        FloatM   reverseSum = 0.0;
        int      j(0), k(0);
    
        for (int i = 0, j = spectrumSize - 1, k = 0; i < spectrumSize; ++i, --j, ++k)
        {
            forwardSum += spectrum[k];
            reverseSum += spectrum[j];
    
            for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
            
                if (forwardSum[*siterator] >= pct_pwr[*siterator] && upper_bin[*siterator] == spectrumSize)
                    upper_bin[*siterator] = k;
    
                if (reverseSum[*siterator] >= pct_pwr[*siterator] && lower_bin[*siterator] == 0)
                    lower_bin[*siterator] = j;
            }
        }
    
        FloatM lower_freq, upper_freq, obw, centroid_freq;
        FloatM occupiedPower;
    
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if (upper_bin[*siterator] < lower_bin[*siterator])
            {
                unsigned bn           = upper_bin[*siterator];
                upper_bin[*siterator] = lower_bin[*siterator];
                lower_bin[*siterator] = bn;
            }
            occupiedPower[*siterator] =
                MATH.Sum(spectrum[*siterator].Slice(lower_bin[*siterator], upper_bin[*siterator]));
        }
    
        lower_freq = lower_bin * m_rbw + m_fStart;
        upper_freq = upper_bin * m_rbw + m_fStart;
        obw        = upper_freq - lower_freq;
    
        centroid_freq = ((upper_freq - lower_freq) / 2.0) + lower_freq;
    
        results.OccupiedBandwidth = obw;
        results.CentroidFrequency = centroid_freq;
        results.TotalPowerdBm     = CONV.VoltsTodBm(MATH.Sqrt(totalPower / 2.0), 50.0);
        results.OccupiedPowerdBm  = CONV.VoltsTodBm(MATH.Sqrt(occupiedPower / 2.0), 50.0);
    
        return (results);
    } 
    
    BoolM SpectrumExec::GetMask() const
    {
        int position = GetMaskPosition();
        if(position < 0)
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "Spectrum::The measurement setup for the requested mask does not exist", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()),  
                             __FILE__, __LINE__);
    
        BoolM maskPass(false);
        FloatM results = GetResult(position);
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator){
            maskPass[*siterator] = ((results[*siterator] > 0) ? true : false);
        }
        return maskPass;
    }
    
    ImdResults SpectrumExec::GetIMD() const
    {
        return GetIMD(0);
    }
    
    ImdResults SpectrumExec::GetIMD(const UnsignedS &CaptureNum) const
    {
        int position = GetImdPosition();
        if(position < 0)
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "Spectrum::The measurement setup for the requested IMD calc does not exist", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()),  
                             __FILE__, __LINE__);
                             
        if(CaptureNum > (m_digLoops - 1)){
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                            "Spectrum::Requested capture index is greater than number of captures in setup.", 
                            CapturePin(), 
                            NO_SITES, 
                            StringS(CalcName().c_str()), 
                            __FILE__, __LINE__); 
                            }
        
        ImdResults imdResults;
        
        position += (m_setupCounter*CaptureNum);
        imdResults.FundamentalToneSpacing = GetResult(position);
        imdResults.FundamentalTone1PowerdBm = GetResult(position+1);
        imdResults.FundamentalTone2PowerdBm = GetResult(position+2);
        imdResults.FundamentalTone1Frequency = GetResult(position+3);
        imdResults.FundamentalTone2Frequency = GetResult(position+4);
        imdResults.Imd3Tone1PowerdBm = GetResult(position+5);
        imdResults.Imd3Tone2PowerdBm = GetResult(position+6);
        imdResults.Imd3Tone1Frequency = GetResult(position+7);
        imdResults.Imd3Tone2Frequency = GetResult(position+8);
        imdResults.Ip3Tone1 = GetResult(position+9);
        imdResults.Ip3Tone2 = GetResult(position+10);
    
        return imdResults;
    }
    
    void SpectrumExec::SetPlotBandwidth(const FloatS &bandwidth, const FloatS &centerFreq)
    {
        m_PlotBandwidth = bandwidth;
        m_PlotCenterFreq = centerFreq;
    }
    
    void SpectrumExec::Plot(const StringS &workspaceName, const StringS &plotName, const StringS &spectrumTraceName)
    {
        // NOTE: ClearPlot was tried but it did not remove the marks from previous runs. Might be a Unison bug.
        if(!IsCalcEnabled()) {
            VSAPlotter::PlotConfiguration debugConf = VSAPlotter::PLOT.GetConfigLine();
            debugConf.plotconfig.Title = "Spectrum Disabled";
            debugConf.plotconfig.SubTitle = "Spectrum Calc must be enabled for display";
            VSAPlotter::PLOT.LockedLine(workspaceName, plotName, spectrumTraceName + "sig",
                                       FloatM1D(1,NAN), 0, 0, 100, 50, debugConf);
            VSAPlotter::PLOT.LockedLine(workspaceName, "Time Domain", "Captured Time",
                                       FloatM1D(1,NAN), 0, 50, 100, 50);
            return;
        }
        
        if(IsWrongDeviceId()) {
            return;
        }
        
        FloatM1D spectrum(0);
        this->GetSpectrum(spectrum);
        if(m_complex){
            FloatM1D tempSpectrum = spectrum;
            MD_MATH.FftShift(tempSpectrum, spectrum);
        }
        
        if(m_maskEnabled && (GetMaskPosition() > 0)){
            this->GetMarkerArray(m_markerSpectrum);
        }
        else {
                    m_markerSpectrum.Resize(m_fftLength);
            m_markerSpectrum = NAN;
            }
    
        VSAPlotter::PlotConfiguration conf = VSAPlotter::PLOT.GetConfigLine();
        conf.yaxisconfig.Label             = "dBm";
        conf.xaxisconfig.Multiplier        = m_rbw / 1e6;
        conf.xaxisconfig.Offset            = m_fStart / 1e6;
        conf.xaxisconfig.TotalTicks        = 20;
        conf.xaxisconfig.NumMajorTicks     = 5;
        conf.xaxisconfig.Label             = "MHz";
        //  conf.xaxisconfig.Width = 10;
        conf.plotconfig.Persistence = 10;
    
        FloatM1D powerPlot = CONV.VoltsTodBm(MATH.Sqrt(spectrum / 2.0) + 1e-19, 50.0);
    
        SiteIter siterator;
        int      mkrSize  = m_markerSpectrum.GetSize();
        bool     plotMark = false;
        for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
    
            double *pt, *nc;
            if (mkrSize > 0)
            {
                m_markerSpectrum[*siterator].GetPointers(pt, nc);
                for (int i = 0; i < mkrSize; i++)
                {
                    if (!std::isnan(pt[i]))
                    {
                        plotMark = true;
                        break;
                    }
                }
            }
        }
        
        if(m_maskPlotAdjustment){
            StringS localResultName = GetResultsBufferName().c_str();
            UnsignedM resultSize(DATABUFF.WaitForData(localResultName, CapturePin(), DataTimeout()));
            
            int position = GetMaskPosition();
            if(position < 0)
                UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                                 "Spectrum::The measurement setup for the requested mask does not exist", 
                                 CapturePin(), 
                                 NO_SITES, 
                                 StringS(CalcName().c_str()),  
                                 __FILE__, __LINE__);
                                 
            FloatM1D results(resultSize[*ActiveSites.Begin()], -999);
    
            if(resultSize.AnyEqual(0)) { //if(DATABUFF.IsDataComplete(localResultName, CapturePin()).AnyEqual(false)) {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                                 "Spectrum::Measurement timed out while waiting for results", 
                                 CapturePin(), 
                                 NO_SITES, 
                                 StringS(CalcName().c_str()),  
                                 __FILE__, __LINE__);
            }
                
            DATABUFF.Read(localResultName, CapturePin(), results);
            FloatM referencePower = results[position+1];
    
            m_markerSpectrum = m_markerSpectrum*referencePower;
        }
    
        FloatM1D markerPlot = CONV.VoltsTodBm(MATH.Sqrt(m_markerSpectrum / 2.0) + 1e-19, 50.0);
    
        int slicestart, slicestop;
        if (m_PlotBandwidth == UTL_VOID)
        {
            slicestart = 0;
            slicestop  = m_fftLength - 1;
        }
        else
        {
            int centerBin = spectrum.GetSize() / 2;
            int sumBins   = (MATH.Round(m_PlotBandwidth / m_rbw)) / 2; // Num bins of each side of center
            if (m_PlotCenterFreq != UTL_VOID)
            {
                centerBin = MATH.Round((m_PlotCenterFreq - m_fStart) / m_rbw);
            }
    
            slicestart = centerBin - sumBins;
            slicestop  = centerBin + sumBins;
    
            if (slicestart > slicestop)
            {
                int temp   = slicestop;
                slicestop  = slicestart;
                slicestart = temp;
            }
    
            if (slicestop >= spectrum.GetSize())
                slicestop = spectrum.GetSize() - 1;
            if (slicestart >= spectrum.GetSize())
                slicestart = spectrum.GetSize() - 1;
    
            if (slicestart < 0)
                slicestart = 0;
            if (slicestop < 0)
                slicestop = 0;
    
            if (slicestart == slicestop)
            {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                             "Spectrum::Plot->WARNING::Attempting to plot zero bandwidth. Setting to max bandwidth!", 
                             CapturePin(), 
                             NO_SITES, 
                             StringS(CalcName().c_str()), 
                              __FILE__, __LINE__);
                              
                slicestart = 0;
                slicestop  = spectrum.GetSize() - 1;
            }
    
            // check this one more time
            if (slicestart > slicestop)
            {
                int temp   = slicestop;
                slicestop  = slicestart;
                slicestart = temp;
            }
    
            FloatS startf = m_fStart + (slicestart * m_rbw);
    
            conf.xaxisconfig.Offset = startf / 1e6;
        }
    
        VSAPlotter::PLOT.LockedLine(workspaceName, plotName, spectrumTraceName + "sig",
                                   powerPlot.Slice(slicestart, slicestop), 0, 0, 100, 50, conf);
        if (plotMark)
            VSAPlotter::PLOT.LockedLine(workspaceName, plotName, spectrumTraceName + "mark",
                                       markerPlot.Slice(slicestart, slicestop), 0, 0, 100, 50, conf);
                                       
        //plot new band power markers so they don't trample each other
        if(m_markerCounterCache > 0){
            StringS powMarkerName = GetPowerMarkersName().c_str();
            UnsignedM markerSize(DATABUFF.WaitForData(powMarkerName, CapturePin(), DataTimeout()));
            DATABUFF.SetAttribute(powMarkerName, "BuffType", "MarkerArray");
            FloatM1D markerList(markerSize[*ActiveSites.Begin()], -999);
            
            if(markerSize.AnyEqual(0)) { //DATABUFF.IsDataComplete(powMarkerName, CapturePin()).AnyEqual(false)) {
                    UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                                     "Spectrum::Measurement timed out while waiting for results", 
                                     CapturePin(), 
                                     NO_SITES, 
                                     StringS(CalcName().c_str()),  
                                     __FILE__, __LINE__);
            }
            DATABUFF.Read(powMarkerName, CapturePin(), markerList);

            if(markerList.GetSize() > 1){
                IntS markCounter = 1;
                //this will be SLOW because we are initializing a whole new array
                //for every power marker but it is a plot function so doesn't matter
                //and it allows us to easily plot every band 
                for(int i = 0; i < markerList.GetSize(); i = i+3){
                    FloatM1D singleMarkerArray(powerPlot.GetSize(), NAN);
                    //markerList should be populated with "startbin, stopbin, powerInDb" 
                    //for every power marker, hence the magic number 3
                    singleMarkerArray.Slice(markerList[i], markerList[i+1]) = markerList[i+2];
                    VSAPlotter::PLOT.LockedLine(workspaceName, plotName, spectrumTraceName + "power mark" + CONV.IntToString(markCounter),
                                           singleMarkerArray.Slice(slicestart, slicestop), 0, 0, 100, 50, conf);
                    ++markCounter;
                }
            }
        }
        
        FloatM1D capturedTimeDomain;
        UnsignedM resultSize(DATABUFF.WaitForData(CaptureName().c_str(), CapturePin(), DataTimeout()));
        if(resultSize.AnyEqual(0)) { //if(DATABUFF.IsDataComplete(CaptureName().c_str(), CapturePin()).AnyEqual(false)) {
                UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                                 "Spectrum::Plot->Measurement timed out while waiting for Time Domain", 
                                 CapturePin(), 
                                 NO_SITES, 
                                 StringS(CalcName().c_str()),  
                                 __FILE__, __LINE__);
        }
        

        DATABUFF.Read(CaptureName().c_str(), CapturePin(), capturedTimeDomain);
        
        //add line to show which samples the calc was run on
        // time domain could include more samples needed for other calcs
        UnsignedM offset = BufferOffset();
        if(m_complex) { offset = offset*2; }
        
        UnsignedM calcSamples = m_captureSize;
        
        FloatM peakValue = MATH.Max(capturedTimeDomain);
        FloatM1D analyzedSamples(capturedTimeDomain.GetSize(), NAN);

        analyzedSamples.Slice(offset, offset + calcSamples-1) = peakValue + MATH.Abs(peakValue*0.2);
        
        VSAPlotter::PLOT.LockedLine(workspaceName, "Time Domain", "Captured Time",
                                       capturedTimeDomain, 0, 50, 100, 50);
        VSAPlotter::PLOT.LockedLine(workspaceName, "Time Domain", "Samples Analyzed",
                                       analyzedSamples, 0, 50, 100, 50);
        
    }

    void SpectrumExec::SetSpectralInversion(const BoolS &invertSpectrum)
    {
        CalcGuard();
        SetInverseSpectrum(bool(invertSpectrum));
    }
    
    //std::ostream& operator<<(std::ostream& os, const SpectrumExec& spec)
     std::ostream& SpectrumExec::dumpSetup(std::ostream& os) const
    {
        os <<" ##############  Spectrum CALC DEBUG  ############## " <<std::endl;
        os << "Name: " << CalcName() << std::endl;
        os << "Setup Type: ";
        if (m_complex) { 
            os << "Complex " << std::endl;
            os << "Number of Analysis Samples: " << m_captureSize/2 << std::endl;
             }
        else { 
            os << "Real " << std::endl; 
            os << "Number of Analysis Samples: " << m_captureSize << std::endl;
        }
        os << "Analysis Offset    :  "<< CalcOffsetSamples()<<std::endl;
        
        
        
        os << "RF Frequency: " << m_startFreq << std::endl;
        os << "Resolution Bandwidth Set by User         : " << m_userSetRbw << std::endl;
        os << "Resolution Bandwidth Used in Calculations: " << m_rbw << std::endl;
        os << "Spectrum Size: " << m_spectrumBufferSize << std::endl;
        
        if(m_bandPowerFlag)
        {
            for( auto i : m_powerSetups)
            {
                os << "Band Power Setup: " << i.nameTag << std::endl;
                double startFreq(0);
                double stopFreq(0);
                if(i.complexBinStart >= 0)
                {
                    startFreq = (i.complexBinStart - m_spectrumBufferSize/2)*m_rbw  + m_startFreq;
                }
                else
                {
                    if(m_complex)
                        startFreq = (i.realBinStart + m_spectrumBufferSize/2)*m_rbw + m_startFreq;
                    else
                        startFreq = i.realBinStart*m_rbw + m_startFreq;
                }
                
                if(i.realBinStop >= 0)
                {
                    if(m_complex)
                        stopFreq = i.realBinStop*m_rbw + (m_spectrumBufferSize/2)*m_rbw + m_startFreq;
                    else
                        stopFreq = i.realBinStop*m_rbw + m_startFreq;
                }
                else
                {
                    stopFreq = (i.complexBinStop - m_spectrumBufferSize/2)*m_rbw + m_startFreq;
                }
                
                os << "    Band Center Frequency: " << (stopFreq - startFreq)/2 + m_startFreq << std::endl;
                os << "    Bandwidth: " << stopFreq - startFreq << std::endl;
                
            }
         }
         
         if(m_phaseNoiseIntegFlag)
         {
            for(auto i : m_phaseNoiseSetups)
            {
                os << "Phase Noise Setup: " << i.first << std::endl;
                if(i.second.binStop >= 0)
                {
                    os << "    Integration Bandwidth: " << (i.second.binStop - i.second.binStart)*m_rbw << std::endl;
                    os << "    Start Freq: " << (i.second.binStart)*m_rbw << std::endl;
                    os << "    Stop Freq: " << (i.second.binStop)*m_rbw << std::endl;
                }
                else
                {
                    os << "    Carrier Offset: " << i.second.binStart*m_rbw << std::endl;
                    
                    if(i.second.integrationBins > 0)
                        os << "    Bandwidth: " << i.second.integrationBins*m_rbw << std::endl;
                }
            }
         }
         
         if(m_peaksFlag)
         {
            for(auto i : m_peakSetups)
            {
                os << "Peak Setup: " << i.first << std::endl;
            }
         }
         
         if(m_toneFlag)
         {
            for(auto i : m_toneSetups)
            {
                os << "Tone Setup: " << i.first << std::endl;
            }
         }
         
         
         if(m_maskEnabled)
         {
            os << "Mask Enabled " << std::endl;
            if(m_maskType == mask_type::absolute_compare)
                os << "    Mask Type: Absolute Comparison" << std::endl;
            if(m_maskType == mask_type::relative_compare)
                os << "    Mask Type: Relative Comparison" << std::endl;
            
            for(auto i : m_segments)
            {
                os << "    Mask Segment: " << std::endl;
                os << "        Start: " << std::endl;
                os << "            Freq: " << i.startBin*m_rbw  + m_startFreq<< std::endl;
                os << "            Value: " << i.startValue << std::endl;
                os << "        Stop: " << std::endl;
                os << "            Freq: " << i.stopBin*m_rbw + m_startFreq << std::endl;
                os << "            Value: " << i.stopValue << std::endl;
            }
         }
         
         if(m_imdFlag)
            os << "IMD Measure Enabled" << std::endl;
         
         os <<" ################################################### ";
//        
        return os;
    }
    
    std::ostream& SpectrumExec::dumpResults(std::ostream& os) const
    {
        os <<" ##############  Spectrum RESULTS DEBUG  ############## " <<std::endl;
        os << "Name: " << CalcName() << std::endl;
        
        if(m_bandPowerFlag)
        {
            for( auto i : m_powerSetups)
            {
                os << "Band Power Setup: " << i.nameTag << std::endl;
                FloatM power;
                GetResults(i.nameTag.c_str(), power);
                os << "    Power = " << power << std::endl;
            }
         }
         
         if(m_phaseNoiseIntegFlag)
         {
            for(auto i : m_phaseNoiseSetups)
            {
                os << "Phase Noise Setup: " << i.first << std::endl;
                FloatM phaseNoise;
                GetPhaseNoiseResults(i.first.c_str(), phaseNoise);
                os << "    Phase Noise = " << phaseNoise << std::endl;
            }
         }
         
         if(m_peaksFlag)
         {
            for(auto i : m_peakSetups)
            {
                os << "Peak Setup: " << i.first << std::endl;
                os << "    Peak Power = " << GetPeakPower(i.first.c_str()) << std::endl;
                os << "    Peak Frequency = " << GetPeakFrequency(i.first.c_str()) << std::endl;
            }
         }
         
         if(m_toneFlag)
         {
            for(auto i : m_toneSetups)
            {
                os << "Tone Setup: " << i.first << std::endl;
                TonePowerResults tones = GetToneResults(i.first.c_str());
                os << "    Tone Frequency = " << tones.ToneFrequencyHz << std::endl;
                os << "    Tone Power = " << tones.TonePowerdBm << std::endl;
                os << "    Tone Probability = " << tones.ToneProbability << std::endl;
            }
         }
         
         
         if(m_maskEnabled)
         {
            os << "Mask Results: " << std::endl;
            os << "    Passed All Margins? : " << GetMask() << std::endl;
            for(auto i : m_marginSetups) 
            {
                os << "Margin: " << i.nameTag << std::endl;
                os << "    Minimum Margin = " << GetMinMaskMargin(i.nameTag.c_str()) << std::endl;
            }
         }
         
         if(m_imdFlag)
         {
            ImdResults imd = GetIMD();
            os << "IMD Results: " << std::endl;
            os << "    Fundamental Tone 1 Freq = " << imd.FundamentalTone1Frequency << std::endl;
            os << "    Fundamental Tone 1 Power =" << imd.FundamentalTone1PowerdBm << std::endl;
            os << "    Fundamental Tone 2 Freq = " << imd.FundamentalTone2Frequency << std::endl;
            os << "    Fundamental Tone 2 Power = " << imd.FundamentalTone2PowerdBm << std::endl;
            os << "    Fundamental Tone Spacing = " << imd.FundamentalToneSpacing << std::endl;
            os << "    IMD3 Tone 1 Freq = " << imd.Imd3Tone1Frequency << std::endl;
            os << "    IMD3 Tone 1 Power = " << imd.Imd3Tone1PowerdBm << std::endl;
            os << "    IMD3 Tone 2 Freq = " << imd.Imd3Tone2Frequency << std::endl;
            os << "    IMD3 Tone 2 Power = " << imd.Imd3Tone2PowerdBm << std::endl;
            os << "    IMD Ip3 Tone 1 = " << imd.Ip3Tone1 << std::endl;
            os << "    IMD Ip3 Tone 2  = " << imd.Ip3Tone2 << std::endl;
         }
         
         os <<" ################################################### ";
//        
        return os;
    }
    
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Private Functions
    // No Unison BIFFs or variables below here
    // all code needs to be thread safe
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    void SpectrumExec::userCode(LTXC::DataBuffer::BufferHandle &buff)
    {
        //std::cout << "Starting Spectrum Measure code" << std::endl;
        if(!IsCalcEnabled()) {

            // NOTE:  ReleaseGuard() must be the last call before return!
            ReleaseGuard(buff);

            return;
        }
    TimeStamper::Stamp(CalcName()+"_Begin_"+std::to_string(buff.getPinId().getUniqueId()));

        
        LTXC::Cosmos::CpuTickTime startTick;
        
        LTXC::DataBuffer::BufferHandle spectrumBuf(LTXC::DataBuffer::get().getDataBuffer(m_spectrumBufferName.c_str(), buff.getPinId(), true, LTXC::DataBuffer::DblData));
        LTXC::DataBuffer::BufferHandle resultsBuf(LTXC::DataBuffer::get().getDataBuffer(m_resultsBufferName.c_str(), buff.getPinId(), true, LTXC::DataBuffer::DblData));
        
        double *markerArray(nullptr);
        LTXC::DataBuffer::BufferHandle markerBuf(LTXC::DataBuffer::get().getDataBuffer(m_maskMarkerBufferName.c_str(), buff.getPinId(), true, LTXC::DataBuffer::DblData));
        LTXC::DataBuffer::BufferHandle powerMarkerBuf(LTXC::DataBuffer::get().getDataBuffer(m_powerMarkerBufferName.c_str(), buff.getPinId(), true, LTXC::DataBuffer::DblData));
        powerMarkerBuf.setArraySize(m_markerCounter, 1);
        
       
        
        spectrumBuf.setArraySize(m_spectrumBufferSize, 1);
        resultsBuf.setArraySize(m_setupCounter*m_digLoops, 1);

        double *spectrumData(spectrumBuf.getDblArray());
        double const * dataPtr(0);
        unsigned dataSize(buff.waitForCompletion(10000));

        if(!dataPtr) dataPtr = buff.getConstDblArray();
        
        //this should be an unsigned array but that throws an error...
        LTXC::DataBuffer::BufferHandle offsetBuff(LTXC::DataBuffer::get().getDataBuffer(OffsetName().c_str(), buff.getPinId(), false, LTXC::DataBuffer::DblData ));
        auto const *offsetArray = offsetBuff.getConstDblArray();
        
        auto offset = static_cast<int>(offsetArray[0]);
        if(m_complex) { offset = offset*2; }
        
        if(dataSize < (m_captureSize + offset)){
            std::cerr << "Error::Buffered Spectrum Calc->Captured Samples does not equal NumberSamples. Check Measure Setup." << std::endl;
            std::cerr << "Captured Samples = " << dataSize << " Expected Samples = " << m_captureSize << std::endl;
            TimeStamper::Stamp(CalcName()+"_ExitError_"+std::to_string(buff.getPinId().getUniqueId()));
            std::string capName = CaptureName(); //need to create a local variable because once the guard is released
                                                 //the CaptureName variable could be deleted, then valgrind does
                                                 // not like when you try to access the memory
            spectrumBuf.setDataComplete(false);
            resultsBuf.setDataComplete(false);

            // NOTE:  ReleaseGuard() must be the last call before return (COSMOS_USER_THROW() acts as a return but does not show up as a popup to the user)
            ReleaseGuard(buff);
        

            COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "Buffered Power Spectrum:: Captured Samples does not equal NumberSamples. Check Measure Setup", "Name="+capName);
            
        }
        else {
            double *resultsData(resultsBuf.getDblArray());
            double *powerMarkerData(powerMarkerBuf.getDblArray());
            if(!markerArray) markerArray = markerBuf.getDblArray();
            
            for(unsigned loop = 0; loop < m_digLoops; ++loop){
                DoSpectrum(dataPtr+offset+(loop*m_captureSize), spectrumData, resultsData+(loop*m_setupCounter), powerMarkerData, markerArray);
            }


        powerMarkerBuf.setDataComplete(true);
        spectrumBuf.setDataComplete(true);
        resultsBuf.setDataComplete(true);

        //std::cout << "Ending Spectrum Measure code" << std::endl;
        
        
        }// else
        
        
        
    LTXC::Cosmos::CpuTickTime stopTick; 
            TimeStamper::Stamp(CalcName()+"_End_"+std::to_string(buff.getPinId().getUniqueId()));

        // NOTE:  ReleaseGuard() must be the last call before return!
        ReleaseGuard(buff);
    }
    
    void SpectrumExec::DoSpectrum( 
                        const double *timeData, 
                        double *spectrumData, 
                        double *resultsData,
                        double *powerMarkerData,
                        double *markerArray)
    {
        std::vector<int> maxHoldSegments(m_spectrumBufferSize);

        if(m_complex){ 
            UTL::APPS::SpectrumAverageBuff(timeData, 
                                   m_captureSize,
                                   m_spectrumData.time_size, 
                                   m_spectrumData.overlap_n, 
                                   m_spectrumData.vbw, 
                                   spectrumData, 
                                   m_spectrumBufferSize, 
                                   maxHoldSegments.data(),
                                   m_spectrumData.detectorMode,
                                   m_spectrumData.fftAlgorithm);
            if (GetSpectrumOptimizedEnable())
            {
                ApplyFilterLinearApprox(spectrumData);
            }
        }
        else {
            UTL::APPS::SpectrumAverageRealBuff(timeData, 
                                   m_captureSize,
                                   m_spectrumData.time_size, 
                                   m_spectrumData.overlap_n, 
                                   m_spectrumData.vbw, 
                                   spectrumData, 
                                   m_spectrumBufferSize, 
                                   m_spectrumData.detectorMode,
                                   m_spectrumData.fftAlgorithm);
        }
        
        if(m_inverseFlag)
            InverseArray(spectrumData, m_spectrumBufferSize);

        BufferView<double> spectrum(spectrumData, m_spectrumBufferSize);
        BufferView<int> maxSegments(maxHoldSegments.data(), m_spectrumBufferSize);
        
        int markerIndex = 0;
        if(m_bandPowerFlag){
            for(std::vector<bandPowerSettings>::iterator it = m_powerSetups.begin(); it != m_powerSetups.end(); ++it){
                double power = GetBandPowerComplex((*it).realBinStart,
                                               (*it).realBinStop,
                                               (*it).complexBinStart, 
                                               (*it).complexBinStop,
                                               spectrum);
                                               
                 resultsData[(*it).bufferOffset] = power;
                 

                  int startBin, stopBin;
                  this->WriteMarkerBand((*it).realBinStart, 
                                        (*it).realBinStop,
                                        (*it).complexBinStart,
                                        (*it).complexBinStop,
                                        startBin,
                                        stopBin, 
                                        m_spectrumBufferSize);
                  if(true){                      
                 powerMarkerData[markerIndex++] = double(startBin);
                 powerMarkerData[markerIndex++] = double(stopBin);
                 powerMarkerData[markerIndex++] = power;
                 }
             }
         }
         
        if(m_phaseNoiseIntegFlag){
            for(std::unordered_map<std::string, phaseNoiseSettings>::iterator it = m_phaseNoiseSetups.begin(); it != m_phaseNoiseSetups.end(); ++it){
                double phaseNoise = 0.0;
                if(it->second.integrationBins == -1){
                     phaseNoise = GetIntegratedPhaseNoise(it->second.binStart,
                                                                         it->second.binStop, 
                                                                         spectrum);
                }
                else {
                    phaseNoise = GetPhaseNoise(it->second.binStart,
                                                                it->second.integrationBins,
                                                                spectrum);
                }
                resultsData[it->second.bufferOffset] = phaseNoise;
            }
        }
        
        if(m_peaksFlag){
            for(std::unordered_map<std::string, peakSettings>::iterator it = m_peakSetups.begin(); it != m_peakSetups.end(); ++it){
                double peakPower = 0.0;
                double peakFrequency = 0.0;
                int    peakSegment = 0;
                GetPeakPowerAndFreq(it->second.centerFreq, 
                                                it->second.bandwidth, 
                                                spectrum, 
                                                maxSegments,
                                                peakPower, 
                                                peakFrequency,
                                                peakSegment);
                resultsData[it->second.bufferOffset] = peakPower;
                resultsData[it->second.bufferOffset+1] = peakFrequency;
                resultsData[it->second.bufferOffset+2] = peakSegment;
            }
        }
        
        if(m_toneFlag){
            for(std::unordered_map<std::string, toneSettings>::iterator it = m_toneSetups.begin(); it != m_toneSetups.end(); ++it){
                double tonePower = 0.0;
                double toneFrequency = 0.0;
                double toneProbability = 0.0;
                GetTonePower(it->second.frequency,  
                                                spectrum, 
                                                tonePower, 
                                                toneFrequency, 
                                                toneProbability);
                resultsData[it->second.bufferOffset] = tonePower;
                resultsData[it->second.bufferOffset+1] = toneFrequency;
                resultsData[it->second.bufferOffset+2] = toneProbability;
            }
        }    
        
        if(m_maskFlag){

            BufferView<double> mask(markerArray, m_spectrumBufferSize);
            
            bool maskResult = MaskTest(m_maskSetup.centerFreq, 
                                                    m_maskSetup.bandwidth,
                                                    spectrum,
                                                    mask, 
                                                    resultsData);
             resultsData[m_maskSetup.bufferOffset] = double(maskResult);
        }
        
        if(m_imdFlag){
            imdResults imd;
            CalculateIMD(spectrum, imd);
           
            resultsData[m_imdBufferOffset] = imd.FundamentalToneSpacing;
            resultsData[m_imdBufferOffset+1] = imd.FundamentalTone1PowerdBm;
            resultsData[m_imdBufferOffset+2] = imd.FundamentalTone2PowerdBm;
            resultsData[m_imdBufferOffset+3] = imd.FundamentalTone1Frequency;
            resultsData[m_imdBufferOffset+4] = imd.FundamentalTone2Frequency;
            resultsData[m_imdBufferOffset+5] = imd.Imd3Tone1PowerdBm;
            resultsData[m_imdBufferOffset+6] = imd.Imd3Tone2PowerdBm;
            resultsData[m_imdBufferOffset+7] = imd.Imd3Tone1Frequency;
            resultsData[m_imdBufferOffset+8] = imd.Imd3Tone2Frequency;
            resultsData[m_imdBufferOffset+9] = imd.Ip3Tone1;
            resultsData[m_imdBufferOffset+10] = imd.Ip3Tone2;
            
        }
    }
    
    std::string SpectrumExec::GetSpectrumBufferName() const
    {
        return m_spectrumBufferName;
    }
    
    void SpectrumExec::SetSpectrumBufferSize(int bufferSize)
    {
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        m_spectrumBufferSize = bufferSize;
    }
    
    std::string SpectrumExec::GetResultsBufferName() const
    {
        return m_resultsBufferName;
    }
    
    
    std::string SpectrumExec::GetMarkerBufferName() const
    {
        return m_maskMarkerBufferName;
    }
    
    std::string SpectrumExec::GetPowerMarkersName() const
    {
        return m_powerMarkerBufferName;
    }
    
    int SpectrumExec::GetBandPowerPosition(std::string bandPowerTag) const
    {
        for(int i = 0; i < m_powerSetups.size(); ++i){
            if(bandPowerTag == m_powerSetups[i].nameTag)
                return m_powerSetups[i].bufferOffset;
         }
         
         std::cerr << "Error no measurement found" << std::endl;
         return -1;
    }
    
    int SpectrumExec::GetPhaseNoisePosition(std::string measureTag) const
    {
        if(m_phaseNoiseSetups.count(measureTag)){
             return m_phaseNoiseSetups.at(measureTag).bufferOffset;
         }
         
         std::cerr << "Error no measurement found" << std::endl;
         return -1;
    }
    
    int SpectrumExec::GetPeakPosition(std::string measureTag) const
    {
        if(m_peakSetups.count(measureTag)){
             return m_peakSetups.at(measureTag).bufferOffset;
         }
         
         std::cerr << "Error no measurement found" << std::endl;
         return -1;
    }
    
    
    int SpectrumExec::GetTonePosition(std::string measureTag) const
    {
        if(m_toneSetups.count(measureTag)){
             return m_toneSetups.at(measureTag).bufferOffset;
         }
         
         std::cerr << "Error no measurement found" << std::endl;
         return -1;
    }
    
    int SpectrumExec::GetMaskPosition() const
    {
         if(!(m_maskSetup.bufferOffset < 0))
            return m_maskSetup.bufferOffset;
         std::cerr << "Error no measurement found" << std::endl;
         return -1;
    }
    
    int SpectrumExec::GetImdPosition() const
    {
         if(m_imdBufferOffset >= 0)
            return m_imdBufferOffset;
         std::cerr << "Error no measurement found" << std::endl;
         return -1;
    }
    
    int SpectrumExec::GetMaskMarginPosition(std::string measureTag) const
    {
         for(int i = 0; i < m_marginSetups.size(); ++i){
            if(measureTag == m_marginSetups[i].nameTag)
                return m_marginSetups[i].bufferOffset;
         }
         
         std::cerr << "Error no measurement found" << std::endl;
         return -1;
    }

    int SpectrumExec::GetMaskMarginFrequencyPosition(std::string measureTag) const
    {
         for(int i = 0; i < m_marginSetups.size(); ++i){
            if(measureTag == m_marginSetups[i].nameTag)
                return m_marginSetups[i].bufferOffset+1;
         }
         
         std::cerr << "Error no measurement found" << std::endl;
         return -1;
    }
    
    void SpectrumExec::ClearMeasurements()
    {
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        
        m_powerSetups.clear();
        m_phaseNoiseSetups.clear();
        m_peakSetups.clear();
        m_toneSetups.clear();
        m_maskSetup = {};
        m_marginSetups.clear();
        
        m_imdBufferOffset = -1;
        m_setupCounter = 0;
        m_markerCounter = 0;
        
        m_bandPowerFlag = false;
        m_phaseNoiseIntegFlag = false;
        m_peaksFlag = false;
        m_toneFlag = false;
        m_maskFlag = false;
        m_imdFlag = false;
        
        m_inverseFlag = false;
        m_writeMarkerArray = false;
        
        m_maskType = mask_type::no_value;
        m_maskRef = mask_reference::peak_power;
    }
    
    void SpectrumExec::SetupSpectrum(unsigned timeSizeCplx,
                       unsigned overlapN, 
                       unsigned videoBwBins,
                       int detectorMode,
                       double rbw,
                       double fStart)
    {
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        m_spectrumData.in_ary = nullptr;
        m_spectrumData.out_ary = nullptr;
        m_spectrumData.time_size = timeSizeCplx;
        m_spectrumData.overlap_n = overlapN;
        m_spectrumData.vbw = videoBwBins;
        m_spectrumData.real = false;
        m_spectrumData.detectorMode = detectorMode;
        m_spectrumData.fftAlgorithm =&m_fftAlgorithm;
        
        m_rbw = rbw;
        m_startFreq = fStart;
    }
    
    void SpectrumExec::SetupBandMeasurement(std::string setupName, int realBinStart, int realBinStop, int complexBinStart, int complexBinStop)
    {   
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        int bufferPosition;
        bool foundSetup = false;
        std::vector<bandPowerSettings>::iterator setupLocation;
        for(std::vector<bandPowerSettings>::iterator it=m_powerSetups.begin(); it != m_powerSetups.end(); ++it){
            if((*it).nameTag == setupName){
                foundSetup = true;
                setupLocation = it;
                bufferPosition = (*it).bufferOffset;
            }
                
        }
        
        
        if(foundSetup){
            bandPowerSettings newSettings {setupName, bufferPosition, realBinStart, realBinStop, complexBinStart, complexBinStop};
            (*setupLocation) =  newSettings;
        }
        else {
            bandPowerSettings newSettings {setupName, m_setupCounter, realBinStart, realBinStop, complexBinStart, complexBinStop};     
            m_powerSetups.push_back(newSettings);
            m_setupCounter += BASIC_RESULT_SIZE;
            m_markerCounter += MARKER_RESULT_SIZE;
        }
        m_bandPowerFlag = true;
    }
    
    void SpectrumExec::SetupIntegratedPhaseMeasurement(std::string setupName, int binStart, int binStop)
    {
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        if(m_phaseNoiseSetups.count(setupName)){
            m_phaseNoiseSetups[setupName].binStart = binStart;
            m_phaseNoiseSetups[setupName].binStop  = binStop;
        }
        else { 
            m_phaseNoiseSetups.insert({setupName, {m_setupCounter, binStart, binStop, -1}});
            m_setupCounter += BASIC_RESULT_SIZE;
            //m_markerCounter += 3;
        }
        
        m_phaseNoiseIntegFlag = true;
            
    }
    
    void SpectrumExec::SetupPhaseMeasurement(std::string setupName, int offsetBin, int integrationBins)
    {
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        if(m_phaseNoiseSetups.count(setupName)){
            m_phaseNoiseSetups[setupName].binStart = offsetBin;
            m_phaseNoiseSetups[setupName].integrationBins  = integrationBins;
        }
        else { 
            m_phaseNoiseSetups.insert({setupName, {m_setupCounter, offsetBin, -1, integrationBins}});
            m_setupCounter += BASIC_RESULT_SIZE;
            //m_markerCounter += 3;
        }
        
        m_phaseNoiseIntegFlag = true;
            
    }
    
    void SpectrumExec::SetupPeakMeasurement(std::string setupName, double centerFrequency, double bandwidth)
    {
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        if(m_peakSetups.count(setupName)){
            m_peakSetups[setupName].centerFreq = centerFrequency;
            m_peakSetups[setupName].bandwidth  = bandwidth;
        }
        else { 
            m_peakSetups.insert({setupName, {m_setupCounter, centerFrequency, bandwidth}});
            m_setupCounter += PEAK_RESULT_SIZE;
           // m_markerCounter += 3;
        }
        
        m_peaksFlag = true;
    }
    
    void SpectrumExec::SetupToneMeasurement(std::string setupName, double frequency)
    {
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        if(m_toneSetups.count(setupName)){
            m_toneSetups[setupName].frequency = frequency;
        }
        else { 
            m_toneSetups.insert({setupName, {m_setupCounter, frequency}});
            m_setupCounter += TONE_RESULT_SIZE;
            //m_markerCounter += 3;
        }
        
        m_toneFlag = true;
    }
    
    void SpectrumExec::SetupMarkerMask(double centerFreq, double bandwidth, mask_type type)
    {
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        
        if(m_maskSetup.bufferOffset < 0){
            m_maskSetup.bufferOffset = m_setupCounter;
            m_setupCounter += BASIC_RESULT_SIZE+1; //+1 space for reference power
        }
        
        m_maskSetup.centerFreq = centerFreq;
        m_maskSetup.bandwidth = bandwidth;
        
        m_maskType = type;
        
        m_maskFlag = true;
    }
    
    void SpectrumExec::SetupMargin(std::string setupName, int start, int stop)
    {   
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        
        int bufferPosition(0);
        bool foundSetup = false;
        std::vector<marginSettings>::iterator setupLocation;
        for(std::vector<marginSettings>::iterator it=m_marginSetups.begin(); it != m_marginSetups.end(); ++it){
            if((*it).nameTag == setupName){
                foundSetup = true;
                setupLocation = it;
                bufferPosition = (*it).bufferOffset;
            }
                
        }
        
        
        if(foundSetup){
            marginSettings newSettings {setupName, bufferPosition, start, stop};
            (*setupLocation) =  newSettings;
        }
        else {
            marginSettings newSettings {setupName, m_setupCounter, start, stop};     
            m_marginSetups.push_back(newSettings);
            m_setupCounter += BASIC_RESULT_SIZE+1;
        }
    }
    
    void SpectrumExec::SetupMarkerReference( double frequency, double bandwidth, mask_reference ref)
    {
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        
        m_maskSetup.referenceFrequency = frequency;
        m_maskSetup.referencePwrBandwidth = bandwidth;
        m_maskRef = ref;
    }
    
    void SpectrumExec::SetupImd()
    {
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        
        if(m_imdBufferOffset < 0){
            m_imdBufferOffset = m_setupCounter;
            m_setupCounter += IMD_RESULT_SIZE;
           // m_markerCounter += 3;
        }
        
        m_imdFlag = true;
    }
    
    
    
    double SpectrumExec::GetBandPowerComplex(int startBinReal, int stopBinReal, int startBinComplex, int stopBinComplex, BufferView<double> &spectrum) const
    {
        auto sum = 0.0;
        
        if(startBinReal >= 0 && stopBinReal >= 0){
            spectrum.SliceRange(startBinReal, stopBinReal);
            sum = std::accumulate(spectrum.sliceStart(), spectrum.sliceStop(), sum);
        }
    
        if(startBinComplex >= 0 && stopBinComplex >= 0){
            spectrum.SliceRange(startBinComplex, stopBinComplex);
            sum = std::accumulate(spectrum.sliceStart(), spectrum.sliceStop(), sum);
        }
        
        return 10*log10((sum+1e-19)*10); //volts to dBm with 50ohm ref
    }
    
    void SpectrumExec::complexFftShift(const double *inputArray, double *shiftedArray, int arraySize) const
    {
        const double *inPtr = nullptr;
        double *outPtr = nullptr;
        
        for(inPtr = &inputArray[0], outPtr = &shiftedArray[arraySize/2] ; inPtr <= &inputArray[arraySize/2-1]; inPtr++, outPtr++){
            *outPtr = *inPtr;
        }
        for(inPtr = &inputArray[arraySize/2], outPtr = &shiftedArray[0] ; inPtr <= &inputArray[arraySize-1]; inPtr++, outPtr++){
            *outPtr = *inPtr;
        }
            
    }

    
    void SpectrumExec::complexFftShift(BufferView<double> &input, BufferView<double> &output) const
    {
        input.SliceRange(0, input.size()/2);
        std::rotate_copy(input.begin(), input.sliceStop()-1, input.end(), output.begin());
    }
    
    void SpectrumExec::complexFftShift(BufferView<int> &input, BufferView<int> &output) const
    {
        input.SliceRange(0, input.size()/2);
        std::rotate_copy(input.begin(), input.sliceStop()-1, input.end(), output.begin());
    }
    
    
    double SpectrumExec::GetIntegratedPhaseNoise(double startBin, double stopBin, BufferView<double> &spectrum) const
    {
        if(m_complex){
        
            std::vector<double> realSpectrum(spectrum.size());
            BufferView<double> realSpectrumView(realSpectrum.data(), spectrum.size());
            complexFftShift(spectrum, realSpectrumView);
            
            return GetIntegratedPhaseNoiseReal(startBin, stopBin, realSpectrumView);     
        }
        else
            return GetIntegratedPhaseNoiseReal(startBin, stopBin, spectrum);
            
    }
    
    double SpectrumExec::GetIntegratedPhaseNoiseReal(double startBin, double stopBin, BufferView<double> &spectrum) const
    {   
        //find spectrum max bin
        int offset = 2;
        
        spectrum.SliceRange(offset, spectrum.size()-1 - offset);
        auto maxValueLocationPtr = std::max_element(spectrum.sliceStart(), spectrum.sliceStop());
        auto maxValue = *maxValueLocationPtr;

        spectrum.SliceRangePtr(maxValueLocationPtr-offset, maxValueLocationPtr+offset);
        auto peakSum = std::accumulate(spectrum.sliceStart(), spectrum.sliceStop(), 0.0);
         
        auto magBefore = sqrt(*(maxValueLocationPtr-1));
        auto magAt     = sqrt(*maxValueLocationPtr);
        auto magAfter  = sqrt(*(maxValueLocationPtr+1)); 
        
        //find parabolic peak location
        auto peakLocation = (magAfter - magBefore) / (2* (2*magAt - magAfter - magBefore));
        
        //round to nearest bin
        auto binMax = spectrum.index(maxValueLocationPtr);
        auto fractionalBinStart = binMax + peakLocation + startBin;
        auto fractionalBinStop = binMax + peakLocation + stopBin;
        auto measureBinStart = round(fractionalBinStart);
        auto measureBinStop = round(fractionalBinStop);
        
        //check upper and lower bounds on bins and adjust if needed
        if (measureBinStop >= spectrum.size() || measureBinStart >= spectrum.size())
        {
            fprintf(stderr, "RfPowerSpectrum::GetIntegratedPhaseNoise -> ERROR: "
                            "requested frequency is outside of the captured "
                            "bandwidth\n");
    
            // return(0.0);
        }
    
        if (measureBinStop >= spectrum.size())
            measureBinStop = spectrum.size() - 1;
    
        if (measureBinStart >= spectrum.size())
            measureBinStart = spectrum.size() - 1;
    
        if (measureBinStart < 0)
            measureBinStart = 0;
    
        if (measureBinStop < 0)
            measureBinStop = 0;
    
        if (measureBinStop < measureBinStart)
        {
            int tmp            = measureBinStop;
            measureBinStop  = measureBinStart;
            measureBinStart = tmp;
        }
        
        //sum the bin range
        spectrum.SliceRange(measureBinStart, measureBinStop);
        auto phaseNoiseSum = std::accumulate(spectrum.sliceStart(), spectrum.sliceStop(), 0.0);
        
        //convert answer to degrees
        return sqrt(2 * (phaseNoiseSum/peakSum))*(180.0/M_PI);
    }
    
    
    double SpectrumExec::GetPhaseNoise(double offsetBin, int integrationBins, BufferView<double> &spectrum) const
    {
        double phaseNoise = 0.0;
        if(m_complex){

            std::vector<double> realSpectrum(spectrum.size());
            BufferView<double> realSpectrumView(realSpectrum.data(), spectrum.size());
            complexFftShift(spectrum, realSpectrumView);
            
            phaseNoise = GetPhaseNoiseReal(offsetBin, integrationBins, realSpectrumView);
        }
        else
            phaseNoise = GetPhaseNoiseReal(offsetBin, integrationBins, spectrum);
            
        return phaseNoise;
    }
    
    double SpectrumExec::GetPhaseNoiseReal(double offsetBin, int integrationBins, BufferView<double> &spectrum) const
    {
        //find spectrum max bin
        int offset = 2;

        spectrum.SliceRange(offset, spectrum.size() - 1 - offset);
        auto maxValueLocationPtr = std::max_element(spectrum.sliceStart(), spectrum.sliceStop());
        
        spectrum.SliceRangePtr(maxValueLocationPtr - offset, maxValueLocationPtr + offset);
        auto peakSum = std::accumulate(spectrum.sliceStart(), spectrum.sliceStop(), 0.0);
        auto powerPeak = 10*log10(peakSum*10+1e-19);
         
        auto magBefore = sqrt(*(maxValueLocationPtr-1));
        auto magAt     = sqrt(*maxValueLocationPtr);
        auto magAfter  = sqrt(*(maxValueLocationPtr+1)); 
        
        //find parabolic peak location
        auto peakLocation = (magAfter - magBefore) / (2* (2*magAt - magAfter - magBefore));
        auto binMax = spectrum.index(maxValueLocationPtr);
        auto fractionalBin = binMax + peakLocation + offsetBin;
        auto measureBin = round(fractionalBin);

        auto powerDbm = -180.0d;
        if(integrationBins == 0){
            powerDbm = 10*log10((spectrum[measureBin]*10)+1e-19);
            integrationBins = 1;
            }
        else {
            auto   start   = measureBin - (integrationBins / 2);
            auto   stop    = measureBin + (integrationBins / 2);
            
            if (stop >= spectrum.size() || start >= spectrum.size()){
                    fprintf(stderr, "RfPowerSpectrum::GetBandPower -> ERROR: requested "
                                    "frequency is outside of the captured bandwidth\n");
        
                stop  = spectrum.size() - 1;
                start = spectrum.size() - 1;
            }
        
            if (stop >= spectrum.size())
                stop = spectrum.size() - 1;
            if (start > spectrum.size())
                start = spectrum.size() - 1;
        
            if (start < 0)
                start = 0;
            if (stop < 0)
                stop = 0;
        
            if (stop < start){
                int tmp   = stop;
                stop  = start;
                start = tmp;
            }
            
            powerDbm = GetBandPowerComplex(start, stop, -1, -1, spectrum);

         }
         
         auto bandPower = pow(10, powerDbm/10) / pow(10, powerPeak/10);

         auto phaseNoise = 10.0*log10(bandPower + 1e-19) - 10.0*log10(m_rbw*integrationBins + 1e-19);

         return phaseNoise;
    }
    
    
    void SpectrumExec::GetPeakPowerAndFreq(double centerFreq, double bandwidth, BufferView<double> &spectrum, BufferView<int> &maxHoldLocations, double &peakPower, double &peakFreq, int &peakSegment) const
    {
        if(m_complex){
            std::vector<double> realSpectrum(spectrum.size());
            BufferView<double> realSpectrumView(realSpectrum.data(), spectrum.size());
            complexFftShift(spectrum, realSpectrumView);
            
            std::vector<int> realMaxHold(maxHoldLocations.size());
            BufferView<int> realMaxHoldView(realMaxHold.data(), realMaxHold.size());
            complexFftShift(maxHoldLocations, realMaxHoldView);
            
            GetPeakPowerAndFreqReal(centerFreq, bandwidth, realSpectrumView, realMaxHoldView, peakPower, peakFreq, peakSegment);
        }
        else
            GetPeakPowerAndFreqReal(centerFreq, bandwidth, spectrum, maxHoldLocations, peakPower, peakFreq, peakSegment);
            
    }
    
    void SpectrumExec::GetPeakPowerAndFreqReal(double centerFreq, double bandwidth, BufferView<double> &spectrum, BufferView<int> &maxHoldLocations, double &peakPower, double &peakFreq, int &peakSegment) const
    {    
        
        if(!(std::isnan(centerFreq) && std::isnan(bandwidth))){
            int sumBins = round(bandwidth / m_rbw);
            int centerB = round((centerFreq - m_startFreq) / m_rbw);
            auto startBin   = centerB - (sumBins / 2);
            auto stopBin    = centerB + (sumBins / 2);
        
            if (stopBin >= spectrum.size())
                stopBin = spectrum.size() - 1;
            if (startBin > spectrum.size())
                startBin = spectrum.size() - 1;
        
            if (startBin < 0)
                startBin = 0;
            if (stopBin < 0)
                stopBin = 0;
        
            if (stopBin < startBin){
                int tmp   = stopBin;
                stopBin  = startBin;
                startBin = tmp;
            }
            spectrum.SliceRange(startBin, stopBin); 
        }
        else {
            spectrum.SliceRangePtr(spectrum.begin(), spectrum.end()-1);
        }
        
        auto maxValueLocationPtr = std::max_element(spectrum.sliceStart(), spectrum.sliceStop());
        int peakBin = spectrum.index(maxValueLocationPtr);
        auto maxValue = *maxValueLocationPtr;
        
        if(m_complex && m_spectrumData.detectorMode){
            peakSegment = maxHoldLocations[peakBin];
        }
        
        peakFreq = m_startFreq + m_rbw*peakBin;
        peakPower = 10*log10((maxValue*10)+1e-19);
        
    }
    
    
    void SpectrumExec::GetTonePower(double frequency, BufferView<double> &spectrum, double &powerDbm, double &freqTone, double &toneProbability) const
    {
        if(m_complex){
            std::vector<double> realSpectrum(spectrum.size());
            BufferView<double> realSpectrumView(realSpectrum.data(), spectrum.size());
            complexFftShift(spectrum, realSpectrumView);
            
            GetTonePowerReal(frequency, realSpectrumView, powerDbm, freqTone, toneProbability);
        }
        else
            GetTonePowerReal(frequency, spectrum, powerDbm, freqTone, toneProbability);
    }
    
    void SpectrumExec::GetTonePowerReal(double frequency, BufferView<double> &spectrum, double &powerDbm, double &freqTone, double &toneProbability) const
    {   
        double *maxValueLocationPtr = nullptr;
        
        int offset = 2;
        if(!std::isnan(frequency)){
            int toneB  = round((frequency - m_startFreq) / m_rbw);
            
            int idx    = toneB;
            int startBin  = idx - offset;
            int stopBin   = idx + offset;
        
            if (startBin < 0)
            {
                startBin = 0;
                stopBin  = 1;
                fprintf(stderr, "GetTOnePower ERROR. Index exceeds array!\n");
            }
            if (stopBin >= spectrum.size())
            {
                stopBin = spectrum.size() - 1;
                startBin = spectrum.size() - 2;
                fprintf(stderr, "GetTOnePower ERROR. Index exceeds array!\n");
            }

            maxValueLocationPtr = &spectrum[toneB];   
            spectrum.SliceRange(startBin, stopBin);
        }
        else {
            maxValueLocationPtr = std::max_element(spectrum.begin(), spectrum.end());
            spectrum.SliceRangePtr(maxValueLocationPtr - offset, maxValueLocationPtr + offset);
            
        }
         
        double peakSum = std::accumulate(spectrum.sliceStart(), spectrum.sliceStop(), 0.0);
         
        double magBefore = sqrt(*(maxValueLocationPtr-1));
        double magAt     = sqrt(*maxValueLocationPtr);
        double magAfter  = sqrt(*(maxValueLocationPtr+1)); 
        
        powerDbm = 10*log10(peakSum*10+1e-19);
        //find parabolic peak location
        double peakLocation = (magAfter - magBefore) / (2* (2*magAt - magAfter - magBefore));
        freqTone = m_startFreq + (spectrum.index(maxValueLocationPtr)+peakLocation)*m_rbw;
    
        double parabolicCurvature = 0.5 * (magBefore - 2 * magAt + magAfter);
        toneProbability = ((-parabolicCurvature) / sqrt(peakSum)) * 2.449;
    }
    
    bool SpectrumExec::MaskTest(const double frequency, const double bandwidth, BufferView<double> &spectrum, BufferView<double> &mask, double * resultsBuff) const
    {
        bool maskResult = false;
        if(m_complex){
            std::vector<double> realSpectrum(spectrum.size());
            BufferView<double> realSpectrumView(realSpectrum.data(), spectrum.size());
            complexFftShift(spectrum, realSpectrumView);
            
            maskResult = MaskTestReal(frequency, bandwidth, realSpectrumView, mask, resultsBuff);
        }
        else
            maskResult = MaskTestReal(frequency, bandwidth, spectrum, mask, resultsBuff);
            
        return maskResult;
    }
    
    bool SpectrumExec::MaskTestReal(const double frequency, const double bandwidth, BufferView<double> &spectrum, BufferView<double> &mask, double *resultsBuff) const
    {           
        double reference(1.0);
        if( m_maskType == mask_type::relative_compare ){
            reference = findMaskReference(m_maskSetup.referencePwrBandwidth, m_maskSetup.referenceFrequency, spectrum);
            
        }

        const double * tempPtr = nullptr;
        double * maskPtr = nullptr;
        bool passTest(true);
         
         for(std::vector<marginSettings>::const_iterator it=m_marginSetups.begin(); it != m_marginSetups.end(); ++it){
            int start = (*it).binStart;
            int stop = (*it).binStop;
            double minimum = std::numeric_limits<double>::max();

            int minBin = 0;
            int currentBin = start;
            double minBinFrequency = 0.0;

            for(tempPtr = &spectrum[start], maskPtr = &mask[start]; tempPtr <= &spectrum[stop]; tempPtr++, maskPtr++){
                if(!std::isnan(*maskPtr)){
                    double absMask = *maskPtr*reference;
                    //double difference = absMask - *tempPtr;
                    double difference = absMask / *tempPtr;
                    
                    if (difference < minimum){
                        minimum = difference;
                        minBin = currentBin;
                    }
                }
                currentBin++;
            }
            resultsBuff[(*it).bufferOffset] = minimum;
            

            minBinFrequency = (minBin*m_rbw) + m_startFreq;
            resultsBuff[(*it).bufferOffset+1] = minBinFrequency;

            // std::cout<<"start "<<start<<" stop "<<stop<<" minBin "<<minBin<<" minBinFrequency "<<minBinFrequency<<std::endl;
            
            if(minimum < 1)
                passTest = false;
         }
         
         resultsBuff[m_maskSetup.bufferOffset+1] = reference;
         
        return passTest;  
    }
    
    //needs to return reference in V_p^2, not dB
    double SpectrumExec::findMaskReference(double bandwidth, double frequency, BufferView<double> &spectrum) const
    {   
        int sumBins  = round(bandwidth / m_rbw);
        int centerB  = round((frequency - m_startFreq) / m_rbw);
        int startBin = centerB - (sumBins / 2);
        int stopBin  = centerB + (sumBins / 2);
        
        if(stopBin >= spectrum.size())
            stopBin = spectrum.size() -1;
        if(startBin < 0)
            startBin = 0;
        
        if(m_maskRef == mask_reference::band_power) {

            double refDB = GetBandPowerComplex(startBin, stopBin, -1, -1, spectrum); //assuming spectrum is real here
           
            double temp_result = sqrt(50 * 0.001)*pow(10.0, (refDB / 20.0));
            return 2.0*temp_result*temp_result;
        }
        
        spectrum.SliceRange(startBin, stopBin);
        double refVSquaredPeak =  *std::max_element(spectrum.sliceStart(), spectrum.sliceStop());
        return refVSquaredPeak;
    }
    
    
    void SpectrumExec::WriteMarkerBand(double value, int startBinReal, int stopBinReal, int startBinComplex, int stopBinComplex, BufferView<double> &marker) const
    {
        int start;
        int stop;
        
        if(m_complex){
             if(  (startBinReal >= 0) && (stopBinReal >= 0) && (startBinComplex >= 0) && (stopBinComplex >= 0) ){
                start = startBinComplex - marker.size()/2;
                stop = stopBinReal + marker.size()/2;
             }
             else if( (startBinReal < 0) && (stopBinReal < 0) ){
                start = startBinComplex - marker.size()/2;
                stop = stopBinComplex - marker.size()/2;
             }
             else {
                start = startBinReal + marker.size()/2;
                stop = stopBinReal + marker.size()/2;
             }
        }
        else {
            start = startBinReal;
            stop = stopBinReal;
        }
        
        marker.SliceRange(start, stop);
        
        double temp_result = (sqrt(50 * 0.001))*pow(10.0, (value / 20.0));
        double plotValue = 2.0*temp_result*temp_result;
        std::fill(marker.sliceStart(), marker.sliceStop(), plotValue);
        

    }
    
    void SpectrumExec::WriteMarkerBand(int startBinReal, int stopBinReal, int startBinComplex, int stopBinComplex, int &plotStart, int &plotStop, const int inSize) const
    {
        int start;
        int stop;
        
        if(m_complex){
             if(  (startBinReal >= 0) && (stopBinReal >= 0) && (startBinComplex >= 0) && (stopBinComplex >= 0) ){
                start = startBinComplex - inSize/2;
                stop = stopBinReal + inSize/2;
             }
             else if( (startBinReal < 0) && (stopBinReal < 0) ){
                start = startBinComplex - inSize/2;
                stop = stopBinComplex - inSize/2;
             }
             else {
                start = startBinReal + inSize/2;
                stop = stopBinReal + inSize/2;
             }
        }
        else {
            start = startBinReal;
            stop = stopBinReal;
        }
        
        plotStart = start;
        plotStop = stop;
    }
    
    void SpectrumExec::CalculateIMD(BufferView<double> &spectrum, imdResults &results) const
    {
        if(m_complex){
            std::vector<double> realSpectrum(spectrum.size());
            BufferView<double> realSpectrumView(realSpectrum.data(), spectrum.size());
            complexFftShift(spectrum, realSpectrumView);
            
            CalculateIMDReal(realSpectrumView, results);
        }
        else
            CalculateIMDReal(spectrum, results);
            
    }
    
    void SpectrumExec::CalculateIMDReal(BufferView<double> &spectrum, imdResults &results) const
    {
        double bandwidth = m_rbw*spectrum.size();
        double oneThird(1.0f/3.0f);
        double twoThirds(2.0/3.0f); 

        double startFreqSearch = bandwidth*oneThird;
        double stopFreqSearch = bandwidth*twoThirds;
        
        int startBinSearch = std::round(startFreqSearch/m_rbw);
        int stopBinSearch = std::round(stopFreqSearch/m_rbw);
        
        int offset = 2;
        //find spectrum max bin
        
        
        spectrum.SliceRange(startBinSearch, stopBinSearch);
        double *maxValueLocationPtr = std::max_element(spectrum.sliceStart(), spectrum.sliceStop());
        
        //find power of max bin
        spectrum.SliceRangePtr(maxValueLocationPtr - offset, maxValueLocationPtr + offset);
        double peakSum = std::accumulate(spectrum.sliceStart(), spectrum.sliceStop(), 0.0);
        double powerPeak = 10*log10(peakSum*10+1e-19);
    
        double magBefore = sqrt(*(maxValueLocationPtr-1));
        double magAt     = sqrt(*maxValueLocationPtr);
        double magAfter  = sqrt(*(maxValueLocationPtr+1)); 
        
        double peakLocation = (magAfter - magBefore) / (2* (2*magAt - magAfter - magBefore));
        int peakBin = spectrum.index(maxValueLocationPtr);
        double peakFreq = m_startFreq + m_rbw*(peakBin+peakLocation);
    
        // Get the next tone

        
        spectrum.SliceRangePtr(&spectrum[startBinSearch], maxValueLocationPtr - offset);
        auto lowerMaxPtr = std::max_element(spectrum.sliceStart(), spectrum.sliceStop());
        auto lowerMaxValue = *lowerMaxPtr; 
        

        
        spectrum.SliceRangePtr(maxValueLocationPtr + offset, &spectrum[stopBinSearch]);
        auto upperMaxPtr = std::max_element(spectrum.sliceStart(), spectrum.sliceStop());
        auto upperMaxValue = *upperMaxPtr; 
        
        
        if(upperMaxValue > lowerMaxValue){

            maxValueLocationPtr = upperMaxPtr;
        }
        else {

            maxValueLocationPtr = lowerMaxPtr;
        }
        
        spectrum.SliceRangePtr(maxValueLocationPtr - offset, maxValueLocationPtr + offset);
        double peakSum2 = std::accumulate(spectrum.sliceStart(), spectrum.sliceStop(), 0.0);
         double powerPeak2 = 10*log10(peakSum2*10+1e-19);
    
        magBefore = sqrt(*(maxValueLocationPtr-1));
        magAt     = sqrt(*maxValueLocationPtr);
        magAfter  = sqrt(*(maxValueLocationPtr+1)); 
        
        double peakLocation2 = (magAfter - magBefore) / (2* (2*magAt - magAfter - magBefore));
        int peakBin2 = spectrum.index(maxValueLocationPtr);
        double peakFreq2 = m_startFreq + m_rbw*(peakBin2+peakLocation2);
     
        double toneSpacing = fabs(peakFreq - peakFreq2);

        double toneUpper = double(2.0) * peakFreq2 - peakFreq;
        double toneLower = double(2.0) * peakFreq - peakFreq2;
    
        double toneProbabilityNotUsed;
        double freqToneNotUsed;
        double powerUpper;
        double powerLower;
        
        GetTonePowerReal(toneUpper, spectrum, powerUpper, freqToneNotUsed, toneProbabilityNotUsed);
        GetTonePowerReal(toneLower, spectrum, powerLower, freqToneNotUsed, toneProbabilityNotUsed);
    
        results.FundamentalToneSpacing    = toneSpacing;
        results.FundamentalTone1PowerdBm  = powerPeak;
        results.FundamentalTone2PowerdBm  = powerPeak2;
        results.FundamentalTone1Frequency = peakFreq;
        results.FundamentalTone2Frequency = peakFreq2;
    
        results.Imd3Tone1PowerdBm = powerLower;
        results.Imd3Tone2PowerdBm = powerUpper;
        
        results.Imd3Tone1Frequency = toneLower;
        results.Imd3Tone2Frequency = toneUpper;
    
        results.Ip3Tone1 = powerPeak2 + ((powerPeak2 - powerLower) / 2);
        results.Ip3Tone2 = powerPeak + ((powerPeak - powerUpper) / 2);
    }
    
    void SpectrumExec::InverseArray(double *inArray, int inSize) const
    {
        double *startPtr = &inArray[0];
        double *stopPtr = &inArray[inSize/2-1];
        double *firstHalfPtr = nullptr;
        double *secondHalfPtr = nullptr;
        
        for(firstHalfPtr = startPtr, secondHalfPtr = &inArray[inSize-1]; firstHalfPtr <= stopPtr; firstHalfPtr++, secondHalfPtr--){
            double switchPlaceHolder = *secondHalfPtr;
            *secondHalfPtr = *firstHalfPtr;
            *firstHalfPtr = switchPlaceHolder;
        }
    }

    void SpectrumExec::ApplyFilterLinearApprox(double *spectrumData) const
    {
        std::vector<double> freqCoef = {0.413, 0.5};    // for polynomial from Mean(FPGA+HB1) filter, 0.413 is where the approx and evaluation cross value. 

        double sampleR = SampleRate();
        double nyquistRate = sampleR / 2;
        double rbw = m_rbw;

        int startFreqBin   = round( freqCoef[0] * SampleRate() / m_rbw ); 
        int stopFreqBin    = round( freqCoef[1] * SampleRate() / m_rbw );
        int polLength = stopFreqBin - startFreqBin;

        int binCounter = 0;
        double *ptrSpectrum = &spectrumData[0];
        double frqX = 0.0;
        for(int i = 0; i<=( stopFreqBin + polLength ) ; i++)
        {
            // adjusting the positive frequencies
            if ( (i>= startFreqBin) && (i<stopFreqBin) )
            {
                frqX = i*m_rbw/(sampleR/2);
                *ptrSpectrum = (*ptrSpectrum) / (ComputePolynomialValue(frqX));
            }
            // adjusting the negative frequencies
            if ( i>=stopFreqBin )
            {
                frqX = (m_spectrumBufferSize-i)*m_rbw / (sampleR/2) ;
                *ptrSpectrum = (*ptrSpectrum) / (ComputePolynomialValue(frqX));
            }
            ptrSpectrum ++;
        }

    }

double SpectrumExec::ComputePolynomialValue(double &value) const
{
    // these are saved as returned from the MATLAB polyfit: in descending powers: coefPol[0] p^(n) + coefPol[1] p^(n-1) + ... +
    std::vector<double>     coefPol     = {-96.8433, 239.3816, -197.1636, 55.1095};         // Approximation of the Mean of the filters (The FPGA decimation filter and the HB1 filter)

    double pVal = 0.0;
    double powerVal = 1.0;

    for (int i=coefPol.size();i>0; i--)
    { 
        pVal = pVal + coefPol[i-1]*powerVal;
        powerVal*=value;
    }

    return pVal*pVal; 
}

}
}
