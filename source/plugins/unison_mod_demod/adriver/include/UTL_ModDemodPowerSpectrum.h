/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodPowerSpectrum.h
//Purpose:       RF Power Spectrum
//Author:        James Kondel
//Copyright:     (c) LTXC 2013
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Mar 14, 2013   Created
/////////////////////////////////////////////////////////////////// 
#pragma once  
      
#ifndef _MOD_POWER_SPECTRUM_H_
#define _MOD_POWER_SPECTRUM_H_

#include "UTL_ModDemodSpectrum.h"

namespace UTL {
    namespace APPS {

        /// @brief Structure of ImdResults
        typedef struct
        {
            FloatM FundamentalToneSpacing;   /// < FundamentalToneSpacing
            FloatM FundamentalTone1PowerdBm; /// <  FundamentalTone1PowerdBm
            FloatM FundamentalTone2PowerdBm; /// <  FundamentalTone2PowerdBm
            FloatM FundamentalTone1Frequency; /// <  FundamentalTone1Frequency
            FloatM FundamentalTone2Frequency; /// <  FundamentalTone2Frequency
            FloatM Imd3Tone1PowerdBm; /// <  Imd3Tone1PowerdBm
            FloatM Imd3Tone2PowerdBm; /// <  Imd3Tone2PowerdBm
            FloatM Imd3Tone1Frequency; /// <  Imd3Tone1Frequency
            FloatM Imd3Tone2Frequency; /// <  Imd3Tone2Frequency
            FloatM Ip3Tone1; /// <  Ip3Tone1
            FloatM Ip3Tone2; /// <  Ip3Tone2
        
        
        }ImdResults;
        
        /// @brief Structure of occupied bandwidth results
        typedef struct
        {
            FloatM OccupiedBandwidth;   /// <Occupied bandwidth of the signal (Hz)
            FloatM CentroidFrequency;   /// <Centroid frequency of the signal (Hz)
            FloatM TotalPowerdBm;       /// <Total power of the signal (dBm)
            FloatM OccupiedPowerdBm;    /// <Power of the signal within the occupied bandwidth (dBm)
        
        }ObwResults;
        
        /// @brief Structure of Tone Power results
        typedef struct
        {
            FloatM TonePowerdBm;  /// <Power of the tone in dBm
            FloatM ToneFrequencyHz; /// <Interpolated frequency of the tone in Hz.
            FloatM ToneProbability; /// <Value which represents the probability of the signal being a single tone. Values >~0.5 mean that the signal is likely to be a CW tone. Values <<0.5 indicates that the signal may be noise or a modulated signal. 
            
        }TonePowerResults;
        
        enum RfPowerSpectrumCombineMode{RFSPECTRUM_AVERAGE, /**<Average Overlapping Spectra*/ RFSPECTRUM_MIN, /**<Use Minimum of overlapping spectra*/
                        RFSPECTRUM_MAX /**<Use Maximum of overlapping spectra*/};
         
        enum RfPowerSpectrumGateMode{RFSPECTRUM_GATE_COHERENT, /**<Coherent time gating*/ RFSPECTRUM_GATE_ASYNC, /**<Asynchronous time gating*/};
        enum RfPowerSpectrumGateTriggerMode{RFSPECTRUM_GATE_TRIG_EXTERNAL, RFSPECTRUM_GATE_TRIG_ENVELOPE_RELATIVE, RFSPECTRUM_GATE_TRIG_ENVELOPE_ABSOLUTE};
        
        /// @brief Spectral measurement object
        class RfPowerSpectrum   
        {
        public:
            RfPowerSpectrum();
            ~RfPowerSpectrum();
                
          
            void SetTimeGate(const FloatS &gatePeriodSeconds,  const RfPowerSpectrumGateMode &mode = RFSPECTRUM_GATE_ASYNC, const FloatS &gateOffsetSeconds = 0.0);
            void SetTimeGateTrigger(const RfPowerSpectrumGateTriggerMode &triggerMode, const FloatS &filterPeriodSeconds, const FloatS &triggerThresholddBm);
                
                
            void CreateFromCplxPowerSpectrum(FloatM1D &complexPowerSpectrum, const FloatS &rbw, const FloatS &centerFreq, const FloatS &enbwScaleFactor = 1.0);   
            void CreateFromCplxSpectrum(FloatM1D &complexSpectrum, const FloatS &rbw, const FloatS &centerFreq, const FloatS &enbwScaleFactor = 1.0);  
                
                
                
                
            /// @brief Provides the complex time domain information from which the spectrum will be created
            /// 
            /// The RfPowerSpectrum class will take the time domain information provided to this api and compute the spectrum directly
            /// 
            /// @param [in] complexTimeDomain Complex time domain array
            /// @param [in] sampleRate    Sample rate in Hz of the complex time domain array
            /// @param [in] rbw  Desired resolution bandwidth
            /// @param [in] centerFreq Center frequency of the spectrum, in Hz. 
            /// @param [in] percentOverlap Percentage of consecutive time slices to overlap. Default is 50% overlap (0.5)
            /// @param [in] detectorMode Optional
            void CreateFromCplxTime(FloatM1D &complexTimeDomain, const FloatS &sampleRate, const FloatS &rbw, const FloatS &centerFreq, const FloatS &percentOverlap = 0.5, const SpectrumDetectorMode &detectorMode = SPECTRUM_DET_AVG);
                
            /// @brief Provides the real time domain information from which the spectrum will be created
            /// 
            /// The RfPowerSpectrum class will take the time domain information provided to this api and compute the spectrum directly
            /// 
            /// @param [in] realTimeDomain Real time domain array
            /// @param [in] sampleRate Sample rate in Hz of the input time domain array
            /// @param [in] rbw  Desired resolution bandwidth
            /// @param [in] startFreq Starting frequency of the spectrum, in Hz. For RF measurements this would be the absolute value of the RF LO offset frequency.
            /// @param [in] percentOverlap Percentage of consecutive time slices to overlap. Default is 50% overlap (0.5)
            /// @param [in] detectorMode Optional
            void CreateFromRealTime(FloatM1D &realTimeDomain, const FloatS &sampleRate, const FloatS &rbw, const FloatS &startFreq, const FloatS &percentOverlap = 0.5, const SpectrumDetectorMode &detectorMode = SPECTRUM_DET_AVG);
                
                
            /// @brief Enable or disable spectral inversion.
            /// 
            /// Enable or disable spectral inversion. Useful when measuring RF spectra and the measure instrument inverts the spectrum (such as when using a High-side lo)
            /// 
            /// @param [in] invertSpectrum TRUE=Invert the spectrum, FALSE=Leave spectrum as-is
            void SetSpectralInversion(const BoolS &invertSpectrum);
            
                
            /// @brief Plot the spectrum object to the data analysis tool. 
            /// 
            /// Plot the spectrum to the data analysis tool. This api will plot both the spectrum and any markers that have been set. 
            /// 
            /// @param [in] plotTag Optional string to name the plot workspace in the data analysis tool
            /// 
            virtual void Plot(const StringS &plotTag= "");
                
            /// @brief Plot the spectrum object to an arbitrary workspace and plot in the data analysis tool. 
            /// 
            /// Plot the spectrum to an arbitrary workspace and plot in the data analysis tool. This api will plot both the spectrum and any markers that have been set. 
            /// 
            /// @param [in] workspaceName Data Analysis tool workspace tag
            /// @param [in] plotName Data Analysis tool plot tag
            /// @param [in] spectrumTraceName Data Analysis tool tag for the spectrum and marker traces
            /// 
            virtual void Plot(const StringS &workspaceName, const StringS &plotName, const StringS &spectrumTraceName = "");
                
            /// @brief Returns the effective resolution bandwidth utilized in the spectral analysis
            FloatS GetRbw() const {return(m_rbw);};
            
            /// @brief Returns the equivalent noise resolution bandwidth utilized in the spectral analysis
            FloatS GetEnbw();
                
            /// @brief Returns the total power of the spectrum integrated over the specified bandwidth and centered at the specified centerFreq
            FloatM GetBandPower(const FloatM &centerFreq, const FloatS &bandwidth);
                
            /// @brief Returns the maximum power value found in the spectrum
            FloatM GetPeakPower();
            
            /// @brief Returns the frequency of the peak value in the spectrum
            /// 
            /// This method returns the frequency of the peak spectral component in the spectrum. 
            /// Please note that this frequency will be quantized to the RBW of the spectrum.
            /// For a more accurate measure of a tone frequency, please consider the GetToneFrequency() method.
            FloatM GetPeakFrequency();
            
            /// @brief Returns the maximum power value found within the specified bandwidth cantered at the specified centerFreq
            FloatM GetPeakPower(const FloatM &centerFreq, const FloatS &bandwidth);
                
            /// @brief Returns the frequency of the peak value in the spectrum within the specified bandwidth
            /// 
            /// This method returns the frequency of the peak spectral component in the spectrum within the specified bandwidth. 
            /// Please note that this frequency will be quantized to the RBW of the spectrum.
            /// For a more accurate measure of a tone frequency, please consider the GetToneFrequency() method.
            FloatM GetPeakFrequency(const FloatM &centerFreq, const FloatS &bandwidth);
                
            /// @brief Locates a single tone in the spectrum and returns the total power of this tone. 
            FloatM GetTonePower();
                
            /// @brief Locates the highest power single tone in the spectrum and returns the total power of this tone along with the tone frequency. For signals with more than one tone present, only the largest tone will be returned. The highest power tone must be separated from other signals in the spectrum by at least 4xRBW. The API should not be used with modulated or multitone signals with contiguous tone allocation.
            /// 
            /// Locates the highest power single tone in the spectrum and returns the total power of this tone along with the tone frequency. For signals with more than one tone present, only the largest tone will be returned. The highest power tone must be separated from other signals in the spectrum by at least 4xRBW. The API should not be used with modulated or multitone signals with contiguous tone allocation.
            /// 
            /// See also GetPeakFrequency()
            TonePowerResults GetToneFrequency();
                
            /// @brief Returns the total power of a single tone located at the specified frequency
            FloatM GetTonePower(const FloatM &frequency);
            
            /// @brief Returns the spot phase noise normalized to units of dBc/Hz
            /// 
            /// This method assumes a single tone in the captured spectrum. The algorithm locates this tone in the
            /// frequency space and calculates the tone frequency using an interpolation technique. Once the carrier
            /// frequency is known, the power is measured at the specified carrierOffsetFrequency. CarrierOffsetFrequency
            /// is the frequency relative to the fundamental tone frequency at which the noise power is measured.
            /// By default the noise power is integrated over the resolution bandwidth of the spectrum. However, the
            /// option also exists to specify the integration bandwidth by passing a bandwidth other than UTL_VOID 
            /// to the bandwidth argument. 
            /// 
            /// @param [in] carrierOffsetFrequency Frequency relative to the fundamental tone frequency at which the noise power is measured. Value shall be provided in Hz. 
            /// @param [in] bandwidth Optional integration bandwidth parameter. A value of UTL_VOID will set the integration bandwidth to the RBW of the spectrum, otherwise this parameter may be used for setting the integration bandwidth of the noise power measurement. Value shall be provided in Hz.  
            /// 
            /// @return Spot phase noise at carrierOffsetFrequency measured over bandwidth provided in dBc/Hz
            FloatM GetPhaseNoise(const FloatS &carrierOffsetFrequency, const FloatS &bandwidth=UTL_VOID);
                
            /// @brief Returns the integrated phase noise normalized to Degrees RMS. 
            /// 
            /// This method assumes a single tone in the captured spectrum. The algorithm locates this tone in the spectrum
            /// and calculates the tone frequency using an interpolation technique. Once the carrier frequency is known the 
            /// noise power is integrated starting at carrierOffsetStartFrequency and ending at carrierOffsetStopFrequency. These 
            /// two frequencies are offset frequencies relative to the measured fundamental tone frequency. The integrated noise
            /// power is then converted to RMS phase noise and is returned in degrees. 
            /// 
            /// @param [in] carrierOffsetStartFrequency Frequency relative to the fundamental tone frequency at which the integration of noise power begins. Value is specified in Hz.
            /// @param [in] carrierOffsetStopFrequency Frequency relative to the fundamental tone frequency at which the integration of noise power ends. Value is specified in Hz.
            FloatM GetIntegratedPhaseNoise(const FloatS &carrierOffsetStartFrequency, const FloatS &carrierOffsetStopFrequency);
                
            /// @brief Calculates the intermodulation distortion of a two tone signal
            ImdResults GetIMD();
                
            /// @brief Computes the Occupied bandwidth of the spectrum
            ObwResults GetObw(const FloatS &percentPower = 99.0);
                
            /// @brief Returns the starting frequency of the spectrum
            FloatS GetStartFrequency() const {return(m_fStart);};
                
            /// @brief Returns the number of frequency bins in the spectrum
            UnsignedS GetNumFrequencyBins() const {return(m_PowerSpectrum.GetSize());};
                
            /// @brief Returns the spectrum array. 
            /// 
            /// Returns the spectrum array. Scaling is equivalent to a PowerFFT
            FloatM1D GetPowerSpectrumArray() const;
                
            /// @brief Returns the marker array
            FloatM1D GetMarkerArray();
                
            /// @brief Sets a band marker centered at the specified centerFreq, spanning the specified bandwidth and set to a value of valuedBm. 
            void SetBandMarker(const FloatM &centerFreq, const FloatS &bandwidth, const FloatM &valuedBm);
                
            /// @brief Draws a linear marker starting at startFreq and startValuedBm and stopping at stopFreq and stopValuedBm
            void SetLinearMarker(const FloatM &startFreq, const FloatM &startValuedBm, const FloatM &stopFreq, const FloatM &stopValuedBm);
            
            /// @brief Compares the spectrum array to the marker array. The returned Bool is set FALSE if any portion of the spectrum within the specified bandwidth/centerFreq is greater than the marker array.
            BoolM MarkerMask(const FloatM &centerFreq, const FloatS &bandwidth);
                
            /// @brief Sets the signal bandwidth used when plotting the spectrum and marker arrays. 
            void SetPlotBandwidth(const FloatS &bandwidth, const FloatS &centerFreq = UTL_VOID);
                
                
                
            //New Debuggin
            void Combine( const RfPowerSpectrum &spectrumToCombine, const RfPowerSpectrumCombineMode &mode = RFSPECTRUM_AVERAGE);
               
               
        protected:
            FloatM1D m_PowerSpectrum;
            FloatM1D m_MarkerSpectrum;
        private:
                //FloatM1D m_PowerSpectrum;
            FloatS m_rbw;   //bin resolution of spectrum
            FloatS m_fStart;    //start frequency of spectrum
            FloatS m_enbw;
                
            FloatS m_PlotBandwidth;
            FloatS m_PlotCenterFreq;
                
            BoolS m_complex;
            BoolS m_spectralInvert;
                
            //   FloatM1D m_MarkerSpectrum;
            
            FloatS m_gatePeriodSeconds;
            FloatS m_gateOffsetSeconds;
            RfPowerSpectrumGateMode m_spectrumGateMode;
                
            RfPowerSpectrumGateTriggerMode m_triggerMode;
            FloatS m_filterPeriodSeconds;
            FloatS m_triggerThresholddBm;
                
            void applyTimeGate(FloatM1D &TimeDomain, const FloatS &sampleRate, const BoolS &isComplex, FloatM1D &timeOut);
            void InvertSpectra();
        };
    }; // namespace APPS
};     // namespace UTL

#endif
