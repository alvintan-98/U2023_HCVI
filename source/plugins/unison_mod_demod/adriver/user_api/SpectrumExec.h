#pragma once

#include "data_buffer/DataBuffer.h"
#include "ModDemodSpectrumData.h"
#include "FftwImpl.h"
#include "cosmlib/thread_support/Mutex.h"
#include <vector>
#include <unordered_map>

#include "UTL_ModDemodPowerSpectrum.h"
#include "UTL_ModDemodSpectrumCalc.h" //Needed for channel struct

#include "CalcManager.h"
#include "GenericCalcBuffered.h"


namespace UTL {
namespace APPS {

    struct AclrInfo
    {
        double centerFrequency;
        AclrChannel channel;
        bool enabled;
    };

    //encapsulates the array pointer of buffer memory
    //and allows use of the std::algorithm functions
    template<typename T>
    class BufferView
    {
        public:
        BufferView(T* ptr, std::size_t length)
         :
         m_view{ptr}, 
         m_size{length},
         m_sliceStart{ptr},
         m_sliceStop{&ptr[length]} {};
        T& operator[](int i) { return m_view[i]; };
        T const& operator[](int i) const { return m_view[i]; }
        std::size_t size() { return m_size; };
        
        T* begin() { return m_view; };
        T* end() { return m_view + m_size; };
        T* sliceStart() { return m_sliceStart; } ;
        T* sliceStop() { return m_sliceStop; };
        int index(T* ptr) { return ptr - &m_view[0]; };
        
        void SliceRange(int start, int stop) 
        {
            m_sliceStart = &m_view[start];
            m_sliceStop = &m_view[stop+1];
        };
        
        void SliceRangePtr(T* start, T* stop)
        {
            m_sliceStart = start;
            m_sliceStop = stop+1;
        };
        
        private:
        T* m_view;
        std::size_t  m_size;
        T* m_sliceStart;
        T* m_sliceStop;
        
    };
    
    struct bandPowerSettings 
    {   
        std::string nameTag;
        int bufferOffset;
        int realBinStart;
        int realBinStop;
        int complexBinStart;
        int complexBinStop;
    };
    
    struct phaseNoiseSettings
    {
        int bufferOffset;
        int binStart;
        int binStop;
        int integrationBins;
    };
    
    struct peakSettings
    {
        int bufferOffset;
        double centerFreq;
        double bandwidth;
    };
    
    struct toneSettings
    {
        int bufferOffset;
        double frequency;
    };
    
    struct maskSettings
    {
        int bufferOffset = -1;
        double centerFreq;
        double bandwidth;
        double referencePwrBandwidth;
        double referenceFrequency;
    };
    
    
    enum class mask_type
    {
        absolute_compare,
        relative_compare,
        no_value
    };

    enum class mask_reference
    {
        band_power,
        peak_power
    };
    
    struct marginSettings
    {
        std::string nameTag;
        int bufferOffset;
        int binStart;
        int binStop;
    };
        
    
    struct imdResults
    {
        double FundamentalToneSpacing;   /// < FundamentalToneSpacing
        double FundamentalTone1PowerdBm; /// <  FundamentalTone1PowerdBm
        double FundamentalTone2PowerdBm; /// <  FundamentalTone2PowerdBm
        double FundamentalTone1Frequency; /// <  FundamentalTone1Frequency
        double FundamentalTone2Frequency; /// <  FundamentalTone2Frequency
        double Imd3Tone1PowerdBm; /// <  Imd3Tone1PowerdBm
        double Imd3Tone2PowerdBm; /// <  Imd3Tone2PowerdBm
        double Imd3Tone1Frequency; /// <  Imd3Tone1Frequency
        double Imd3Tone2Frequency; /// <  Imd3Tone2Frequency
        double Ip3Tone1; /// <  Ip3Tone1
        double Ip3Tone2; /// <  Ip3Tone2
      };
      
    
        

    class SpectrumExec : public GenericCalcBuffered
    {
        public:
            SpectrumExec(std::string name, const PinM &MeasurePin);
            virtual ~SpectrumExec(){/* std::cout << "Deleting Spectrum" << std::endl; */};
            
            SpectrumExec(const SpectrumExec&) = delete;
            SpectrumExec& operator=(SpectrumExec&) = delete;
            SpectrumExec(SpectrumExec&& other) = delete;
            
            SpectrumExec& operator=(SpectrumExec&& a) = delete;
            
            virtual void userCode(LTXC::DataBuffer::BufferHandle &buff) override;
            
            virtual void Prepare() override;
            virtual void ClearCalcBuffers() override;
            virtual void RemoveResultsDataBuffers() override;
            virtual void UpdateCaptureParams() override;
            
            
            void ComplexSetup( const IntS &NumSamples, 
                   const FloatS &SampleRate, 
                   const FloatS &rbw, 
                   const FloatS &CenterFrequency, 
                   const FloatS percentOverlap=0.5,
                   const SpectrumDetectorMode &detectorMode = SPECTRUM_DET_AVG
                 );
                     
            void RealSetup( const IntS &NumSamples, 
                            const FloatS &SampleRate, 
                            const FloatS &rbw, 
                            const FloatS &StartFrequency, 
                            const FloatS &PercentOverlap=0.5,
                            const SpectrumDetectorMode &detectorMode = SPECTRUM_DET_AVG
                          );
                               
            void SetupBandMeasure( const StringS &MeasureTag, 
                                   const FloatS &CenterFrequency, 
                                   const FloatS &Bandwidth
                                 );
                                  
            void SetupAclrMeasure(  
                                   const StringS &ChannelTag,
                                   const FloatS &CenterFrequency,
                                   const FloatS &MainChannelBandwidth, 
                                   const FloatS &Offset, 
                                   const FloatS &Bandwidth
                                 );
                         
            void SetupAclrMeasure(  
                                   const StringS &ChannelTag,
                                   const FloatS &CenterFrequency,
                                   const FloatS &MainChannelBandwidth, 
                                   const FloatS &Offset, 
                                   const FloatS &Bandwidth,
                                   const AclrChannel &channel
                                 );
                                 
            void AddAclrChannel(
                                 const StringS &ChannelTag,
                                 const FloatS &Offset,
                                 const FloatS &Bandwidth
                               );
                       
                       
            void SetupIntegratedPhaseNoise(   const StringS &MeasureTag,
                                       const FloatS &carrierOffsetStartFrequency,
                                       const FloatS &carrierOffsetStopFrequency);
                                       
            void SetupPhaseNoise(const StringS &MeasureTag, 
                                const FloatS &CarrierOffset, 
                                const FloatS &Bandwidth);
                            
            void SetupPeakPower(const StringS &MeasureTag);
            
            void SetupPeakFrequency(const StringS &MeasureTag);
            
            void SetupPeakPower( const StringS &MeasureTag, 
                                 const FloatS &centerFreq, 
                                 const FloatS &bandwidth
                               );
            
            void SetupPeakFrequency( const StringS &MeasureTag, 
                                     const FloatS &centerFreq, 
                                     const FloatS &bandwidth
                                   );
            
            void SetupTonePower(const StringS &MeasureTag);
            
            void SetupToneFrequency(const StringS &MeasureTag);
            
            void SetupTonePower(const StringS &MeasureTag, const FloatS &frequency);
            
            void SetLinearMarker( const FloatM &startFreq, 
                                  const FloatM &startValuedBm, 
                                  const FloatM &stopFreq,
                                  const FloatM &stopValuedBm, 
                                  const BoolS &RelativeCompare=false
                                );
                                 
            void SetBandMarker( const FloatM &centerFreq, 
                                const FloatS &bandwidth, 
                                const FloatM &valuedBm, 
                                const BoolS &RelativeCompare=false
                              );
            
            void SetupMaskMargin( const StringS &MarginTag, 
                                  const FloatS &StartFreq, 
                                  const FloatS &StopFreq
                                );
            
            void SetupMaskMarginBand( const StringS &MarginTag, 
                                      const FloatS &centerFreq, 
                                      const FloatS &bandwidth
                                     );
            
            void SetMaskReference( const FloatS Frequency, 
                                   const FloatS Bandwidth, 
                                   const MaskReference &ReferenceType
                                 );
            
            void SetupIMD();
                          
    
            //results
            void GetResults(const StringS &ResultTag, FloatM &Result) const;
            void GetResults(const StringS &ResultTag, const UnsignedS &CaptureNum, FloatM &Result) const;
            
            FloatM GetAclrResult( const StringS &ChannelTag, const AclrChannel &channel) const;
            
            FloatM GetAclrAbsPower(const StringS &ChannelTag, const AclrChannel &channel) const;
            
            void GetPhaseNoiseResults(const StringS &ResultTag, FloatM &Result) const;
                              
            void GetAclrCenterChannelPower( FloatM &Result) const;
                              
            void GetSpectrum(FloatM1D &SpectrumArray) const;
            
            void GetMarkerArray(FloatM1D &markers) const;
            
            FloatM GetPeakPower(const StringS &MeasureTag) const;
            
            FloatM GetPeakFrequency(const StringS &MeasureTag) const;
            
            IntM GetPeakSegment(const StringS &MeasureTag) const;
        
            TonePowerResults GetToneResults(const StringS &MeasureTag) const;
            
            BoolM GetMask() const;
            
            FloatM GetMinMaskMargin(const StringS &MarginTag) const;

            FloatM GetMinMaskMarginFrequency(const StringS &MarginTag) const;
            
            ImdResults GetIMD() const;
            ImdResults GetIMD(const UnsignedS &CaptureNum) const;
    
            FloatS GetStartFrequency() const { return m_fStart; };
            FloatS GetRbw()             const { return m_rbw; };
            FloatS GetUserSetRbw()       const { return m_userSetRbw; };
            FloatS GetNumFrequencyBins() const { return m_fftLength; };
            
            ObwResults GetObw(const FloatS &percentPower=99.0);
            
            void Plot( const StringS &workspaceName, 
                       const StringS &plotName, 
                       const StringS &spectrumTraceName
                      );
            
            void   Plot(const StringS &plotTag) { 
            Plot(StringS(getName().c_str())+ "_" + plotTag, "Spectrum", ""); }
            
            void SetPlotBandwidth(const FloatS &bandwidth, const FloatS &centerFreq);
            
            void SetSpectralInversion(const BoolS &invertSpectrum);
            
            void ForceLoadMask(bool enabled) { m_forceLoadMask = enabled; };
            
            void SpectrumEnable(bool enable) { m_loadForExecution = enable; };
            
//            void SpectrumOptimizedEnable(bool enable) {  m_specOptimized = enable; };
//            bool GetSpectrumOptimizedEnable() {  return m_specOptimized; };
            
            //used instead of overload of << because we need to differentiate between setup output and results
            // used by SpectrumCalc operator<< and SpectrumResults operator<< 
            std::ostream& dumpSetup(std::ostream& os) const;
            std::ostream& dumpResults(std::ostream& os) const;
            
            
    private:
        std::string m_spectrumBufferName;
        std::string m_resultsBufferName;
        std::string m_maskMarkerBufferName;
        std::string m_powerMarkerBufferName;
        
        int m_spectrumBufferSize;
        int m_captureSize;
        int m_captureOffset;
        
        spectrum_data_struct m_spectrumData;
        wFft m_fftAlgorithm;
    
        std::vector<bandPowerSettings> m_powerSetups;
        std::unordered_map<std::string, phaseNoiseSettings> m_phaseNoiseSetups;
        std::unordered_map<std::string, peakSettings> m_peakSetups;
        std::unordered_map<std::string, toneSettings> m_toneSetups;
        maskSettings m_maskSetup;
        std::vector<marginSettings> m_marginSetups;
        
        int m_imdBufferOffset;
        
        double m_rbw;
        double m_userSetRbw;
        double m_startFreq;
        bool m_complex;
        
        int m_setupCounter;
        int m_markerCounter;
        int m_markerCounterCache; //used in plot to determine whether to readback marker array
                                  //can't use marker counter because the user can modify
                                  //after the calc is completed and the count would not match 
                                  //what is in the buffer
        
        bool m_bandPowerFlag;
        bool m_phaseNoiseIntegFlag;
        bool m_peaksFlag;
        bool m_toneFlag;
        bool m_maskFlag;
        bool m_imdFlag;
        
        bool m_inverseFlag;
        
        bool m_writeMarkerArray;
        
        mask_type m_maskType;
        mask_reference m_maskRef;
                
                
        struct maskSegment
        {
            IntM startBin;
            FloatM startValue;
            IntM stopBin;
            FloatM stopValue;
        };
    
        //136 bytes
        AclrInfo m_aclrSetup;
    
        //64 bytes
        FloatS m_PlotBandwidth;
        FloatS m_PlotCenterFreq;
        FloatM1D m_markerSpectrum;
        FloatM1D m_resultsBuffer;
        
        //24 bytes
        std::vector<maskSegment> m_segments;
        std::vector<maskSegment> m_segmentCache;
        
        //8 bytes
        double  m_fStart;
        //double  m_rbw;
        
        //4 bytes
        int     m_fftLength;
        int     m_fftLengthCache;
       // mask_type m_maskType;
        
        //1 byte
        //bool    m_complex;
        bool    m_maskBuffWritten;
        bool    m_maskEnabled;
        bool    m_forceLoadMask;
        bool   m_maskPlotAdjustment;
        
        bool m_loadForExecution;
        
        unsigned m_digLoops;

//        bool m_specOptimized;
    

        std::string GetSpectrumBufferName() const;
        std::string GetResultsBufferName() const;
        std::string GetMarkerBufferName() const;
        std::string GetPowerMarkersName() const;
                
        int GetBandPowerPosition(std::string bandPowerTag) const;
        int GetPhaseNoisePosition(std::string measureTag) const;
        int GetPeakPosition(std::string measureTag) const;
        int GetTonePosition(std::string measureTag) const;
        int GetMaskMarginPosition(std::string measureTag) const;
        int GetMaskMarginFrequencyPosition(std::string measureTag) const;
        int GetMaskPosition() const;
        int GetImdPosition()const;
        
        void ClearMeasurements();
        
        void SetSpectrumBufferSize(int bufferSize);
        
        void SetCaptureOffsetSamples(int offset) { LTXC::Cosmos::Mutex::Lock lock(m_mu); m_captureOffset =  offset; }
        
        void SetExpectedCaptureSize(int captureSize) { LTXC::Cosmos::Mutex::Lock lock(m_mu); m_captureSize = captureSize; };
        
        bool isBandPowerSetup() const { return m_bandPowerFlag; };
        
        void SetupSpectrum( unsigned timeSizeCplx,
                            unsigned overlapN, 
                            unsigned videoBwBins,
                            int detectorMode,
                            double rbw,
                            double fStart
                           );
                                                 
        void SetupBandMeasurement( std::string setupName, 
                                   int realBinStart, 
                                   int realBinStop, 
                                   int complexBinStart, 
                                   int complexBinStop
                                 );
                                  
        void SetupIntegratedPhaseMeasurement( std::string setupName, 
                                              int binStart, 
                                              int binStop
                                            );
                                            
        void SetupPhaseMeasurement( std::string setupName, 
                                    int offsetBin, 
                                    int integrationBins
                                  );
                                          
        void SetupPeakMeasurement( std::string setupName, 
                                   double centerFrequency, 
                                   double bandwidth
                                 );
                                 
        void SetupToneMeasurement(std::string setupName, double frequency);
        
        void SetupMarkerMask( double centerFreq, 
                              double bandwidth, 
                              mask_type type
                            );
        
        void SetupMarkerReference( double frequency, 
                                   double bandwidth, 
                                   mask_reference ref
                                 );
        
        void SetupMargin( std::string setupName, 
                          int start, 
                          int stop
                        );
        
        void SetupImd();
        
        void SetInverseSpectrum(bool invert) { LTXC::Cosmos::Mutex::Lock lock(m_mu); m_inverseFlag = invert; };
        
        void SetComplex(bool complexFlag) { LTXC::Cosmos::Mutex::Lock lock(m_mu); m_complex = complexFlag; };
        
        void SetRbw(double rbw) { LTXC::Cosmos::Mutex::Lock lock(m_mu); m_rbw = rbw; };
        void SetUserSetRbw(double rbw) { LTXC::Cosmos::Mutex::Lock lock(m_mu); m_userSetRbw = rbw; };
        
        void WriteMarkerArray(bool writeMarkers) { LTXC::Cosmos::Mutex::Lock lock(m_mu); m_writeMarkerArray = writeMarkers; };
    
        void SetMaskType(const mask_type type);
        
        FloatM GetResult(int index) const;
    
        void LoadMask();
        
        void DoSpectrum(
                        const double *timeData, 
                        double *spectrumData, 
                        double *resultsData,
                        double *powerMarkerData,
                        double *markerArray);
                    
        //low level pointer math functions operating on the spectrum array buffer
        double GetBandPowerComplex(int startBinReal, 
                                    int stopBinReal, 
                                    int startBinComplex, 
                                    int stopBinComplex, 
                                    BufferView<double> &spectrum
                                  ) const;
        
        double GetIntegratedPhaseNoiseReal( double startBin, 
                                            double stopBin, 
                                            BufferView<double> &spectrum
                                          ) const;
        
        double GetIntegratedPhaseNoise( double startBin, 
                                        double stopBin, 
                                        BufferView<double> &spectrum
                                      ) const;
        
        double GetPhaseNoiseReal( double offsetBin, 
                                  int integrationBins, 
                                  BufferView<double> &spectrum
                                ) const;
        
        double GetPhaseNoise( double offsetBin, 
                              int integrationBins, 
                              BufferView<double> &spectrum
                            ) const;
        
        void GetPeakPowerAndFreq( double centerFreq, 
                                  double bandwidth, 
                                  BufferView<double> &spectrum,
                                  BufferView<int> &maxHoldLocations, 
                                  double &peakPower, 
                                  double &peakFreq,
                                  int &peakSegment
                                ) const;
                    
        void GetPeakPowerAndFreqReal( double centerFreq, 
                                      double bandwidth, 
                                      BufferView<double> &spectrum, 
                                      BufferView<int> &maxHoldLocations,
                                      double &peakPower, 
                                      double &peakFreq,
                                      int &peakSegment
                                    ) const;
        
        void GetTonePower( double frequency, 
                           BufferView<double> &spectrum, 
                           double &powerDbm, 
                           double &freqTone, 
                           double &toneProbability
                         ) const;
        
        void GetTonePowerReal( double frequency, 
                               BufferView<double> &spectrum, 
                               double &powerDbm, 
                               double &freqTone, 
                               double &toneProbability
                             ) const;
        
        bool MaskTest( const double frequency, 
                       const double bandwidth, 
                       BufferView<double> &spectrum,
                       BufferView<double> &mask, 
                       double *resultsBuff
                     ) const;
                    
        bool MaskTestReal( const double frequency, 
                           const double bandwidth, 
                           BufferView<double> &spectrum,
                           BufferView<double> &mask,
                           double *resultsBuff
                         ) const;
                         
        double findMaskReference(double bandwidth, 
                                 double frequency,
                                 BufferView<double> &spectrum
                                 ) const; 
        
        void complexFftShift( const double *inputArray, 
                              double *shiftedArray, 
                              int arraySize
                            ) const;
                            
        void complexFftShift(BufferView<double> &input, 
                            BufferView<double> &output
                            ) const;
                            
        void complexFftShift(BufferView<int> &input, 
                            BufferView<int> &output
                            ) const;
        
        void WriteMarkerBand( double value, 
                              int startBinReal, 
                              int stopBinReal, 
                              int startBinComplex, 
                              int stopBinComplex, 
                              BufferView<double> &marker
                           ) const;
                    
        void WriteMarkerBand( int startBinReal, 
                              int stopBinReal, 
                              int startBinComplex, 
                              int stopBinComplex, 
                              int &plotStart, 
                              int &plotStop, 
                              const int inSize) const;
        
        void CalculateIMD(BufferView<double> &spectrum, imdResults &results) const;
        
        void CalculateIMDReal(BufferView<double> &spectrum, imdResults &results) const;
        
        void InverseArray(double *inArray, int inSize) const;
                
        void ApplyFilterLinearApprox(double *spectrumData) const;

        double ComputePolynomialValue(double &value) const;
    };
    
}
}
