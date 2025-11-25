#pragma once

#include <Unison.h>
#include "UTL_ModDemodPowerSpectrum.h"
#include "UTL_ModDemodSpectrumCalc.h"
#include "UTL_ModDemodBaseResults.h"
namespace UTL {
    namespace APPS {
    
/// @brief SpectrumResults is a Results class that retrieves the results computed by a SpectrumCalc Setup.
class SpectrumResults : public BaseResults
{
    public:
    
        SpectrumResults(const StringS &SetupName, const PinM &MeasurePin);
        
        /// @cond INTERNAL
        virtual ~SpectrumResults();
    
        SpectrumResults(const SpectrumResults&) = delete;
        SpectrumResults& operator=(SpectrumResults&) = delete;
        SpectrumResults(SpectrumResults&& other) = delete;
        SpectrumResults& operator=(SpectrumResults&& a) = delete;
        /// @endcond
        
        /// @brief retrieves the band power in dBm of the band measurement specified by the Measure tag
        /// 
        /// This measurement is supported with single or multi calc setups. See SetNumCaptures() for more info.
        /// 
        FloatM GetBandPower(const StringS &ResultTag);
        FloatM GetBandPower(const StringS &ResultTag, const UnsignedS &CaptureNum);
        
        /// @brief Retrieves the phase noise of the measurement specified by the measure tag
        /// 
        /// If the measurement was setup using SetupIntegratedPhaseNoise(), the result is returned in degrees. 
        /// For other phase noise setups the result will be in dBc/Hz
        FloatM GetPhaseNoiseResults(const StringS &ResultTag);
        
        /// @brief Returns the array of the measured spectrum
        void ReadSpectrum(FloatM1D &SpectrumArray);
        
        /// @brief Returns the marker array setup by the limit lines which was used for the mask
        void ReadMarkerArray(FloatM1D &markers);
        
        /// @brief Returns the relative power in dBc of the specified channel in the aclr measurement
        /// 
        /// if channel is UPPER_CHANNEL or LOWER_CHANNEL, results for that channel will be used.
        /// if DUAL_CHANNEL is chosen the result returned will be the one for the whichever channel
        /// has worse performance (a smaller relative difference)
        FloatM GetAclrResult( const StringS &ChannelTag, 
                         const AclrChannel &channel
                      ) ;
                      
        /// @brief Returns the absolute power in dBm of the specified channel in the aclr measurement
        /// 
        /// if channel is UPPER_CHANNEL or LOWER_CHANNEL, results for that channel will be used.
        /// if DUAL_CHANNEL is chosen the result returned will be the one for the whichever channel
        /// has worse performance (a higher absolute power)
        FloatM GetAclrResultAbs( const StringS &ChannelTag, 
                         const AclrChannel &channel
                      ) ;

        /// @brief retrieves the measured power of the center channel in the aclr measurement in dB              
        FloatM GetAclrCenterChannelPower() ;
        
        /// @brief retrieves the measured peak frequency from the measurement specified by the setup using MeasureTag
        FloatM GetPeakPower(const StringS &MeasureTag);
        
        /// @brief retrieves the measure peak frequency from the measurement specified by the setup using MeasureTag
        FloatM GetPeakFrequency(const StringS &MeasureTag);
        
        /// @brief Returns the FFT segment index where the peak power was found
        /// 
        /// This result is only supported in SPECTRUM_DET_PEAK_HOLD mode. Can be used to process a capture 
        /// containing multiple separate time segments to find which time segment produces the peak power.
        /// Users should be careful to set the Overlap percentage to 0% and properly specify the rbw so
        /// that each time segment is processed as an independent FFT calculation.
        IntM GetPeakSegment(const StringS &MeasureTag);
        
        /// @brief Will return true if the spectrum does not exceed the limit lines for any range in which a margin test is specified, will return false otherwise
        BoolM GetMaskResult();
        
        /// @brief Returns the minimum margin in dB between the limit lines and the spectrum for the Margin Test setup by the MarginTag
        /// 
        /// if the the spectrum exceeds the mask set up by the limit lin, the minimum margin returned will be negative
        FloatM GetMinMaskMargin(const StringS &MarginTag);
        
        /// @brief Returns the minimum margin frequency location in Hz between the limit lines and the spectrum for the Margin Test setup by the MarginTag
        FloatM GetMinMaskMarginFrequency(const StringS &MarginTag);
        
        /// @brief Returns an ImdResults structure with the intermodulation results from the measurement. The IMD measurement must have been setup before the measure
        ImdResults GetIMD();
        
        /// @brief Returns an ImdResults structure with the intermodulation results from the measurement, using the specified capture number.
        /// 
        /// This measurement is supported with single or multi calc setups. See SetNumCaptures() for more info.
        ///  
        /// The IMD measurement must have been setup before the measure
        ImdResults GetIMD(const UnsignedS &CaptureNum);
        
        /// @brief retrieves a TonePowerResults structure with results of the measure setup by the MeasureTag
        TonePowerResults GetToneResults(const StringS &MeasureTag);
        
        /// @brief Retrieves the occupied bandwidth of the spectrum which holds the specified percentPower of the spectrum. This calculation does not run in the background
        ObwResults GetObw(const FloatS &percentPower);
        
        /// @brief Retrieves the occupied bandwidth of the spectrum which holds 99 percent power of the spectrum. This calculation does not run in the background
        ObwResults GetObw();
        
        /// @brief Plots the measured spectrum and results of any band power measurements and mask setup
        void Plot(const StringS &plotTag= "");
        
        /// @brief Plots the measured spectrum and results of any band power measurements and mask setup
        void Plot(const StringS &workspaceName, const StringS &plotName, const StringS &spectrumTraceName);
        
        /// @brief Sets bandwidth for the plotter
        void SetPlotBandwidth(const FloatS &bandwidth, const FloatS &centerFreq);
        
        /// @brief prints details about the spectrum results
        void Print() const;
        
        friend std::ostream& operator<<(std::ostream& os, const SpectrumResults& spec);
    
    /// @cond INTERNAL
    private:
        class SpectrumResultsImpl;
        
        auto result() -> SpectrumResultsImpl*;
        auto result() const -> SpectrumResultsImpl const*; 
    /// @endcond 
};
    } //APPS
} //UTL