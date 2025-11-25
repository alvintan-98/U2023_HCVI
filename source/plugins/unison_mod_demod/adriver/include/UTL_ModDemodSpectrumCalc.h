#pragma once

#include <Unison.h>
#include "UTL_ModDemodBaseCalc.h"
#include "UTL_ModDemodSpectrum.h"

namespace UTL {
    namespace APPS {
    
enum ACLR_CHANNEL
{
    UPPER_CHANNEL,
    LOWER_CHANNEL,
    DUAL_CHANNEL
};
typedef EnumS<ACLR_CHANNEL> AclrChannel;

enum MASK_TYPE
{
    ABSOLUTE_COMPARE,
    RELATIVE_COMPARE,
};
typedef EnumS<MASK_TYPE> MaskType;

enum MASK_REFERENCE
{
    BAND_POWER,
    PEAK_POWER,
};
typedef EnumS<MASK_REFERENCE> MaskReference;
    
/// @brief SpectrumCalc is a Calc class that computes the frequency spectrum of an RF capture and computes spectrum based measurements.
/*!
    Using the SpectrumCalc, a user can set up an spectrum calculation on captured time domain data and perform
    measurements on that data without explicitly reading back the capture samples.The calculation is started by passing 
    the object into the StartCalcs() api, and the results can be read back using the SpectrumResults object.
    The calculation is performed in background threads, and the user can read back the results immediately after
    running StartCalcs or at a later time in the program, allowing other tasks to be performed while the calculation runs.
    
    A Calc object behaves like a global accessor to a calculation setup defined by an RF pin and a name string. Any time
    the user creates a calc object with an identical pin/string combination, it is modifying the same calculation setup.
    After StartCalcs is called using the object, the results can accessed with the corresponding Results object defined 
    using the same pin/string combination used for the calculation setup.
*/

class SpectrumCalc final : public BaseCalc
{
    public:
    
        SpectrumCalc(const StringS &SetupName, const PinM &MeasurePin);
        
        /// @cond INTERNAL
        virtual ~SpectrumCalc();
        SpectrumCalc(const SpectrumCalc&) = delete;
        SpectrumCalc& operator=(SpectrumCalc&) = delete;
        SpectrumCalc(SpectrumCalc&& other) = delete;
        SpectrumCalc& operator=(SpectrumCalc&& a) = delete;
        /// @endcond
        
        /// @brief Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
        void SetOffsetSamples(const UnsignedM &OffsetSamples);
        
        /// @brief Returns the number of offset samples from the beginning of the capture to the start of the calc
        UnsignedM GetOffsetSamples() const;
        
        /// @brief Returns the number of measure samples used for calculation
        UnsignedS GetSamples() const;
        
        /// @brief Sets the number of expected captures to be processed by the calc.
        /// 
        /// Each capture will be treated as a separate calculation, with it's own set of
        /// results. The size of each capture will be determined by the number of samples
        /// set in the calc. This is designed to be used with the digitizer loop feature
        /// where a single RF measurement is started and the digitizer is triggered multiple
        /// times, taking a single capture each time, and saved as a continuous block of samples
        /// in memory. The most common use case is to set the number of of captures equal to the 
        /// number of digitizer loops in the measure setup, however they can be set independently,  
        /// allowing for flexibility in determining how the block of samples is processed.
        /// 
        /// This feature is only supported by certain results types, unsupported
        /// result types will run without error but give invalid data. Supported measurement
        /// types will be noted explicitly in the api description.
        void SetNumCaptures(const UnsignedS &NumCaptures);
        
        /// @brief Provides setup information for the spectrum creation
        /// 
        /// Provides the complex setup information which the backgrounded calc will use to compute the spectrum
        /// 
        /// @param [in] NumSamples Number of complex samples in capture
        /// @param [in] SampleRate    Sample rate in Hz of the complex capture time domain
        /// @param [in] rbw  Desired resolution bandwidth
        /// @param [in] CenterFrequency Center frequency of the spectrum, in Hz.  
        void ComplexSetup(  const IntS &NumSamples, 
                            const FloatS &SampleRate, 
                            const FloatS &rbw, 
                            const FloatS &CenterFrequency
                          );

        /// @brief Provides setup information for the spectrum creation
        /// 
        /// Provides the complex setup information which the backgrounded calc will use to compute the spectrum
        /// 
        /// @param [in] NumSamples Number of complex samples in capture
        /// @param [in] SampleRate    Sample rate in Hz of the complex capture time domain
        /// @param [in] rbw  Desired resolution bandwidth
        /// @param [in] CenterFrequency Center frequency of the spectrum, in Hz. 
        /// @param [in] PercentOverlap Percentage of consecutive time slices to overlap.
        /// @param [in] detectorMode Mode of spectrum analysis can use the average or peak of fft's                        
        void ComplexSetup(  const IntS &NumSamples, 
                            const FloatS &SampleRate, 
                            const FloatS &rbw, 
                            const FloatS &CenterFrequency,
                            const FloatS &PercentOverlap,
                            const SpectrumDetectorMode &detectorMode
                          );
                          
        /// @brief Provides setup information for the spectrum creation
        /// 
        /// Provides the real setup information which the backgrounded calc will use to compute the spectrum
        /// 
        /// @param [in] NumSamples Number of samples in capture
        /// @param [in] SampleRate    Sample rate in Hz of the complex capture time domain
        /// @param [in] rbw  Desired resolution bandwidth
        /// @param [in] StartFrequency Center frequency of the spectrum, in Hz.                                   
        void RealSetup( const IntS &NumSamples, 
                    const FloatS &SampleRate, 
                    const FloatS &rbw, 
                    const FloatS &StartFrequency
                  );
        
        /// @brief Provides setup information for the spectrum creation
        /// 
        /// Provides the real setup information which the backgrounded calc will use to compute the spectrum
        /// 
        /// @param [in] NumSamples Number of samples in capture
        /// @param [in] SampleRate    Sample rate in Hz of the complex capture time domain
        /// @param [in] rbw  Desired resolution bandwidth
        /// @param [in] StartFrequency Center frequency of the spectrum, in Hz. 
        /// @param [in] PercentOverlap Percentage of consecutive time slices to overlap.
        /// @param [in] detectorMode Mode of spectrum analysis can use the average or peak of fft's  
        void RealSetup( const IntS &NumSamples, 
                    const FloatS &SampleRate, 
                    const FloatS &rbw, 
                    const FloatS &StartFrequency,
                    const FloatS &PercentOverlap,
                    const SpectrumDetectorMode &detectorMode
                  );
        /// @brief Sets up measurment of total power of the spectrum integrated over the specified bandwidth and centered at the specified centerFreq 
        /// 
        /// This measurement is supported with single or multi calc setups. See SetNumCaptures() for more info.
        ///   
        /// @param [in] MeasureTag tag used to retrieve results after calculation
        /// @param [in] CenterFrequency Center frequency used for the measure
        /// @param [in] Bandwidth Bandwidth for integrating the power             
        void SetupBandMeasure( const StringS &MeasureTag, 
                               const FloatS &CenterFrequency, 
                               const FloatS &Bandwidth
                             );
        /// @brief Sets up an aclr measurement with band power measurements of user defined center channel and side channels
        /// 
        /// This api sets up an aclr measurement with three channels: a center channel, and an upper and lower channel with specified 
        /// bandwidth and offset from the center channel. Additional channels can be added with the AddAclrChannel api. All side channel 
        /// powers are measured relative to the center channel.
        /// 
        /// @param [in] ChannelTag tag used to retrieve results after calculation
        /// @param [in] CenterFrequency center frequency of the main reference channel measurement
        /// @param [in] MainChannelBandwidth integration bandwidth of main reference channel measurement
        /// @param [in] Offset frequency offset of upper and lower side channels from the center frequency
        /// @param [in] Bandwidth integration bandwidth of upper and lower side channels                             
        void SetupAclrMeasure(const StringS &ChannelTag,
                           const FloatS &CenterFrequency,
                           const FloatS &MainChannelBandwidth, 
                           const FloatS &Offset, 
                           const FloatS &Bandwidth
                         );
        /// @brief Sets up an aclr measurement with band power measurements of user defined center channel and side channels
        /// 
        /// This api sets up an aclr measurement with at least two channels: a center channel, and an upper channel, a lower channel, or both, with specified 
        /// bandwidth and offset from the center channel. Additional channels can be added with the AddAclrChannel api. All side channel 
        /// powers are measured relative to the center channel.
        /// 
        /// @param [in] ChannelTag tag used to retrieve results after calculation
        /// @param [in] CenterFrequency center frequency of the main reference channel measurement
        /// @param [in] MainChannelBandwidth integration bandwidth of main reference channel measurement
        /// @param [in] Offset frequency offset of side channels from the center frequency
        /// @param [in] Bandwidth integration bandwidth of side channels
        /// @param [in] Channel can choose to measure upper channel only, lower channel only, or both  
        void SetupAclrMeasure(  const StringS &ChannelTag,
                           const FloatS &CenterFrequency,
                           const FloatS &MainChannelBandwidth, 
                           const FloatS &Offset, 
                           const FloatS &Bandwidth,
                           const AclrChannel &Channel
                         );
        /// @brief attaches an additional channel measurement to an existing aclr setup. Channel mode will match what is used in aclr setup                
        /// @param [in] ChannelTag tag used to retrieve results after calculation
        /// @param [in] Offset frequency offset of side channels from the center frequency
        /// @param [in] Bandwidth integration bandwidth of side channels
        void AddAclrChannel(const StringS &ChannelTag,
                         const FloatS &Offset,
                         const FloatS &Bandwidth
                       );
                       
        /// @brief Sets up integrated phase noise measurement normalized to Degrees RMS. 
        /// 
        /// This method assumes a single tone in the captured spectrum. The algorithm locates this tone in the spectrum
        /// and calculates the tone frequency using an interpolation technique. Once the carrier frequency is known the 
        /// noise power is integrated starting at carrierOffsetStartFrequency and ending at carrierOffsetStopFrequency. These 
        /// two frequencies are offset frequencies relative to the measured fundamental tone frequency. The integrated noise
        /// power is then converted to RMS phase noise and is returned in degrees. 
        /// 
        /// @param [in] MeasureTag tag used to retrieve results after calculation
        /// @param [in] carrierOffsetStartFrequency Frequency relative to the fundamental tone frequency at which the integration of noise power begins. Value is specified in Hz.
        /// @param [in] carrierOffsetStopFrequency Frequency relative to the fundamental tone frequency at which the integration of noise power ends. Value is specified in Hz.                       
        void SetupIntegratedPhaseNoise( const StringS &MeasureTag,
                                         const FloatS &carrierOffsetStartFrequency,
                                         const FloatS &carrierOffsetStopFrequency
                                       );

        /// @brief Sets up measurement of the spot phase noise normalized to units of dBc/Hz
        /// 
        /// This method assumes a single tone in the captured spectrum. The algorithm locates this tone in the
        /// frequency space and calculates the tone frequency using an interpolation technique. Once the carrier
        /// frequency is known, the power is measured at the specified carrierOffsetFrequency. CarrierOffsetFrequency
        /// is the frequency relative to the fundamental tone frequency at which the noise power is measured.
        /// User specifies the integration bandwidth by passing a bandwidth
        /// to the bandwidth argument. 
        /// 
        /// @param [in] MeasureTag tag used to retrieve results after calculation
        /// @param [in] CarrierOffset Frequency relative to the fundamental tone frequency at which the noise power is measured. Value shall be provided in Hz. 
        /// @param [in] Bandwidth Optional integration bandwidth parameter. A value of UTL_VOID will set the integration bandwidth to the RBW of the spectrum, otherwise this parameter may be used for setting the integration bandwidth of the noise power measurement. Value shall be provided in Hz.                                 
        void SetupPhaseNoise(const StringS &MeasureTag, 
                              const FloatS &CarrierOffset, 
                              const FloatS &Bandwidth);

         /// @brief Sets up measurement of the spot phase noise normalized to units of dBc/Hz
        /// 
        /// This method assumes a single tone in the captured spectrum. The algorithm locates this tone in the
        /// frequency space and calculates the tone frequency using an interpolation technique. Once the carrier
        /// frequency is known, the power is measured at the specified carrierOffsetFrequency. CarrierOffsetFrequency
        /// is the frequency relative to the fundamental tone frequency at which the noise power is measured.
        /// By default the noise power is integrated over the resolution bandwidth of the spectrum. 
        /// 
        /// @param [in] MeasureTag tag used to retrieve results after calculation
        /// @param [in] CarrierOffset Frequency relative to the fundamental tone frequency at which the noise power is measured. Value shall be provided in Hz.                      
        void SetupPhaseNoise(const StringS &MeasureTag, 
                              const FloatS &CarrierOffset);

        /// @brief Sets up measurement to find peak value in the spectrum
        /// 
        /// @param [in] MeasureTag tag used to retrieve results after calculation                      
        void SetupPeakPower(const StringS &MeasureTag);

        /// @brief Sets up measurement to find the frequency of the peak value in the spectrum
        /// 
        /// This method returns the frequency of the peak spectral component in the spectrum
        /// Please note that this frequency will be quantized to the RBW of the spectrum.
        /// For a more accurate measure of a tone frequency, please consider the SetupToneFrequency() method. 
        /// 
        /// @param [in] MeasureTag tag used to retrieve results after calculation
        void SetupPeakFrequency(const StringS &MeasureTag);

        /// @brief Sets up measurement to find peak value in the spectrum within the specified bandwidth centered at the centerfreq
        /// 
        /// @param [in] MeasureTag tag used to retrieve results after calculation 
        /// @param [in] centerFreq search is centered around this frequency
        /// @param [in] bandwidth search is performed within this bandwidth 
        void SetupPeakPower( const StringS &MeasureTag, 
                              const FloatS &centerFreq, 
                              const FloatS &bandwidth
                             );

        /// @brief Sets up measurement to find the frequency of the peak value in the spectrum within the specified bandwidth
        /// 
        /// This method returns the frequency of the peak spectral component in the spectrum within the specified bandwidth. 
        /// Please note that this frequency will be quantized to the RBW of the spectrum.
        /// For a more accurate measure of a tone frequency, please consider the SetupToneFrequency() method. 
        /// 
        /// @param [in] MeasureTag tag used to retrieve results after calculation 
        /// @param [in] centerFreq search is centered around this frequency
        /// @param [in] bandwidth search is performed within this bandwidth                     
        void SetupPeakFrequency( const StringS &MeasureTag, 
                                 const FloatS &centerFreq, 
                                 const FloatS &bandwidth
                               );
        
        /// @brief Locates a single tone in the spectrum and calculates the total power of this tone. 
        /// 
        /// @param [in] MeasureTag tag used to retrieve results after calculation
        void SetupTonePower(const StringS &MeasureTag);
        
        /// @brief Locates a single tone in the spectrum and calculates the frequency of this tone. 
        /// 
        /// @param [in] MeasureTag tag used to retrieve results after calculation
        void SetupToneFrequency(const StringS &MeasureTag);
        
        /// @brief Locates a single tone in the spectrum and calculates the total power of this tone. 
        /// 
        /// @param [in] MeasureTag tag used to retrieve results after calculation
        /// @param [in] frequency frequency of tone to find power of
        void SetupTonePower(const StringS &MeasureTag, const FloatS &frequency);
        
        /// @brief Sets a limit line to be used in a mask test with an absolute value compare method
        /// 
        /// The absolute compare method will build the comparison mask with the absolute dBm values 
        /// provided. The absolute value limit api's are not compatible with the relative value api's
        /// Only one mode can be used in a single SpectrumCalc measurement.
        /// 
        /// @param [in] startFreq the start frequency of the limit line
        /// @param [in] startValuedBm the absolute start value in dBm of the limit line
        /// @param [in] stopFreq stop frequency of the limit line
        /// @param [in] stopValuedBm the absolute stop value in dBm of the limit line
        void SetAbsoluteLimit(   const FloatM &startFreq, 
                                const FloatM &startValuedBm, 
                                const FloatM &stopFreq,
                                const FloatM &stopValuedBm
                             );
        /// @brief Sets a limit line to be used in a mask test with an absolute value compare method
        /// 
        /// The absolute compare method will build the comparison mask with the absolute dBm values 
        /// provided. The absolute value limit api's are not compatible with the relative value api's
        /// Only one mode can be used in a single SpectrumCalc measurement.
        /// 
        /// @param [in] centerFreq the limit line is centered around this center frequency
        /// @param [in] bandwidth the bandwidth of the limit line
        /// @param [in] valuedBm the absolute value of the limit line in dBm                    
        void SetAbsoluteLimit(  const FloatM &centerFreq, 
                             const FloatS &bandwidth, 
                             const FloatM &valuedBm
                           );

        /// @brief Sets a limit line to be used in a mask test with an relative value compare method
        /// 
        /// The relative compare method will build the comparison mask with the relative values 
        /// provided. During the calculation the relative limit lines will be adjusted based on
        /// a reference measurement so that the limit lines are offset from the reference by the 
        /// values specified by the user. The relative value limit api's are not compatible with
        /// the absolute value api's. Only one mode can be used in a single SpectrumCalc measurement.
        /// 
        /// @param [in] centerFreq the limit line is centered around this center frequency
        /// @param [in] bandwidth the bandwidth of the limit line
        /// @param [in] valuedB the relative value of the limit line in dB                    
        void SetRelativeLimit(const FloatM &centerFreq, 
                             const FloatS &bandwidth, 
                             const FloatM &valuedB
                           );

        /// @brief Sets a limit line to be used in a mask test with an relative value compare method
        /// 
        /// The relative compare method will build the comparison mask with the relative values 
        /// provided. During the calculation the relative limit lines will be adjusted based on
        /// a reference measurement so that the limit lines are offset from the reference by the 
        /// values specified by the user. The relative value limit api's are not compatible with
        /// the absolute value api's. Only one mode can be used in a single SpectrumCalc measurement.
        /// 
        /// @param [in] startFreq the start frequency of the limit line
        /// @param [in] startValuedB the relative start value in dB of the limit line
        /// @param [in] stopFreq stop frequency of the limit line
        /// @param [in] stopValuedB the relative stop value in dB of the limit line                        
        void SetRelativeLimit(const FloatM &startFreq, 
                                const FloatM &startValuedB, 
                                const FloatM &stopFreq,
                                const FloatM &stopValuedB);
                                
        /// @brief Sets the frequency range over which the reference will be measured. Required for relative compare
        /// 
        /// Relative mask comparison supports reference types: peak and band power.
        /// peak power will search for the peak spectrum value within the reference range and 
        /// set the limit line for the measurement using the provided offsets relative to this peak.
        /// Band power will measure the power integrated over the frequency range and adjust the lines
        /// relative to the total band power.
        /// 
        /// @param [in] centerFreq the center frequency for the reference measurement
        /// @param [in] Bandwidth the bandwidth of the reference measurement
        /// @param [in] RefType specifies whether the limit lines are adjusted relative to peak or band power                    
        void SetReferenceBandwidth(const FloatS &centerFreq, 
                             const FloatS &Bandwidth, 
                             const MaskReference &RefType
                             );

        /// @brief Sets up a margin test with the current mask setup over the specified freq range
        /// 
        /// the margin test will compare the mask defined by the limit lines to the spectrum in the
        /// requested frequency range. It will save the smallest difference as the result
        /// @param MarginTag tag so user can get the result when the measure is complete
        /// @param StartFreq start frequency of the measured range for the margin
        /// @param StopFreq stop frequency of the measured range for the margin                    
        void SetupMaskMargin(const StringS &MarginTag, const FloatS &StartFreq, const FloatS &StopFreq);
                             
        
        /// @brief Sets up a margin test with the current mask setup over the specified freq range
        /// 
        /// the margin test will compare the mask defined by the limit lines to the spectrum in the
        /// requested frequency range. It will save the smallest difference as the result
        /// @param MarginTag tag so user can get the result when the measure is complete
        /// @param centerFreq center frequency of the measured range for the margin
        /// @param bandwidth bandwidth of the measured range for the margin
        void SetupMaskMarginBand(const StringS &MarginTag, const FloatS &centerFreq, const FloatS &bandwidth);
        
        /// @brief forces the calculation to reload the mask into the memory
        /// 
        /// In default operation the mask comparison array is only built and loaded into memory
        /// The first time a uniquely named spectrum is created. The user can force mask array to be
        /// rebuilt and reloaded each time the calc is run.
        void ForceLoadMask(const BoolS Enable);
        
        /// @brief enables the calculation of the intermodulation distortion products from the spectrum
        /// 
        /// This measurement is supported with single or multi calc setups. See SetNumCaptures() for more info.
        /// 
        void SetupIMD();
        
        /// @brief signals the measured spectrum is inverted and the spectrum should be flipped for measurements
        void SetSpectralInversion(const BoolS &invertSpectrum);
        
        /// @brief returns Start frquency of spectrum
        FloatS GetStartFrequency();

        /// @brief returns resolution bandwidth used for calculation
        FloatS GetRbw();

        /// @brief returns number of frequency bins in spectrum
        FloatS GetNumFrequencyBins();
        
        /// @brief enable or disable execution of the spectrum
        void SpectrumEnable(const BoolS &EnableSpectrum);
        
        /// @brief returns if spectrum is enabled or disabled
        BoolS IsSpectrumEnabled();

        /// @brief enable of disable the spectrum optimization
        /// 
        /// Spectrum optimization will process the spectrum array and compensate for the rolloff of the decimation filters. The optimization is done to the bins of the spectrum that fall in the 80% to 100% rolloff area (towards the margins) 
        void EnableSpectrumOptimization(const BoolS &EnableSpectrumOptimization);
        
        /// @brief returns if the spectrum is running in optimized mode or not. The optimized spectrum will use a smaller sampling rate.
        /// 
        /// @return BoolS true if enabled, false if disabled.
        BoolS IsSpectrumOptimizationEnabled();

        /// @brief prints details about the spectrum setup
        void Print() const;
                             
        friend std::ostream& operator<<(std::ostream& os, const SpectrumCalc& spec);
       

        /// @cond INTERNAL
    protected:
        class SpectrumCalcImpl;
        
    private:
        auto calc() -> SpectrumCalcImpl*;
        auto calc() const -> SpectrumCalcImpl const *;
        
        /// @endcond
};
    } //APPS
} //UTL