// Copyright 2022 Cohu
#pragma once

#include <Unison.h>
#include "UTL_ModDemodEnums.h"
#include <memory>
namespace UTL {
namespace APPS {
namespace RfModulation {


/**
 * @brief A class to provide access to complex waveform data and other infomation associated with that data.
 * 
 * This class is meant to provide the main methods and functionality for modulated waveform management in an RF program. It provides a way to define
 * new waveforms with unique name tags that are saved globally and can be accessed at any time in the program by creating an RfWaveformInfo accessor object 
 * with the unique tag.
 * 
 * Waveforms are loaded from .urf files in normal usage, in special cases data can be loaded from IQ data directly using the object. Each waveform has a type associated with it.
 * For waveforms with a InfoType::BASIC type, all available information can be accessed using the RfWaveformInfo access methods. For other types, there are specific Info objects
 * that can be used to access the specific info associated with that standard by creating an Info object of that type.
 * 
 * The RfWaveformInfo class is meant to simplify user management of waveforms in the test program code. Usage should be as simple as loading each waveform once and saving the name string
 * for later usage. Then, in the test method where the waveform is needed, create an RfWaveformInfo object again with the right name string and you will be able to access the loaded data. A short
 * example is shown below.
 * 
 * \code {.cpp}
 * // Waveform loading code
 * StringS waveformName("myWaveform");
 * RfModulation::RfWaveformInfo rfWaveInfo(waveformName);
 *  
 * StringS waveformPath  = "path_to_waveform/wavefile.urf";
 * rfWaveInfo.LoadWaveform(waveformPath);
 * // ...
 * // ...
 * 
 * // Later in program, inside method where wave data needs to be used
 * StringS waveformName("myWaveform");
 * RfModulation::RfWaveformInfo rfWaveInfo(waveformName);
 * // ...
 * // ...
 * VSA.HW.SourceWaveform(SourcePin, frequency, level, rfWaveInfo, forceLoad);
 * \endcode
 * 
 * 
 */
class RfWaveformInfo {
   public:
   /**
    * @brief Construct a new Rf Waveform Info object to load and access waveform data. Once loaded, wave data is available globally throughout the program.
    * 
    * @param waveId unique string name to associate to this wave data.
    */
    explicit RfWaveformInfo(const StringS& waveId);

    /**
     * @brief Get the Wave Id which is the unique string associated with the data.
     * 
     * @return StringS 
     */
    StringS GetWaveId() const;

    /**
     * @brief Get the Waveform InfoType.
     * 
     * Each waveform may have one or more modulated carriers aggregated into a single baseband waveform. The InfoType of each
     * carrier can be accessed by specifying the carrier num. The first carrier is index 0 and the last is the (Number of total carriers - 1). 
     * 
     * @param CarrierNum carrier index to use.
     * @return InfoType 
     */
    InfoType GetWaveformInfo(const UnsignedS &CarrierNum) const;

    /**
     * @brief Get the Waveform InfoType of the first carrier (Index 0)
     * 
     * @return InfoType 
     */
    InfoType GetWaveformInfo() const;

    /**
     * @brief Get the Total number of carriers associated with this waveform
     * 
     * @return UnsignedS 
     */
    UnsignedS GetNumCarriers() const;

    /**
     * @brief Read back to determine if a waveform has been loaded and associated with the wave name
     * 
     * Be aware that reloading the waveform info with different data will not changed the flag, it can only be used
     * to determine if there is any wave data associated with the string name or not.
     * 
     * @return BoolS 
     */
    BoolS IsWaveformLoaded() const;

    /**
     * @brief Loads the data from a .urf file into program memory. The data will be associated to the string name used to create the Info object.
     * 
     * @param filepath complete file path of the .urf file.
     */
    void LoadWaveform(const StringS& filepath);

    /**
     * @brief Return the I array of the complex waveform data.
     * 
     * @return FloatM1D 
     */
    FloatM1D GetIArray() const;

    /**
     * @brief returns the Q array of the complex waveform data.
     * 
     * @return FloatM1D 
     */
    FloatM1D GetQArray() const;

    /**
     * @brief Get the Occupied bandwidth of the complex wave data. 
     * 
     * The occupied bandwidth does not take into account centroid frequency. For example, for a 5 MHz wide waveform
     * with a 10 MHz frequency offset from 0 Hz, the GetBandwidth will return 5 MHz. This should be taken into account 
     * when determining bandwidth settings needed for capture.
     * 
     * @return FloatM 
     */
    FloatM GetBandwidth() const;

    /**
     * @brief Get the Centroid of the waveform.
     * 
     * @return FloatM centroid frequency referenced to 0 Hz.
     */
    FloatM GetCentroid() const;

    /**
     * @brief Get the AWG Single Channel Bandwith of the signal. This is equivalent to (Abs(Centroid) + OccupiedBandwidth / 2)
     * 
     * @return FloatM 
     */
    FloatM GetAwgChannelBandwidth() const;

    /**
     * @brief Get the baseband sample rate of the signal. 
     * 
     * @return FloatS 
     */
    FloatS GetSampleRate() const;

    /**
     * @brief Get the total number of complex samples in the waveform.
     * 
     * @return UnsignedS 
     */
    UnsignedS GetSamples() const;

    /**
     * @brief Get the Peak To Average of the the waveform.
     * 
     * @return FloatM 
     */
    FloatM GetPeakToAverage() const;

    /**
     * @brief Get the Period of the waveform.
     * 
     * @return FloatM 
     */
    FloatM GetPeriod() const;

    /**
     * @brief Get the Burst Start Markers.
     * 
     * Returns the complex sample index of the burst start in the waveform. If the waveform has multiple bursts the method can return an array of start indices.
     * 
     * @return UnsignedM1D 
     */
    UnsignedM1D GetBurstStartMarker() const;

    /**
     * @brief Get the Burst Stop Markers
     * 
     * Returns the complex sample index of the burst stop in the waveform. If the waveform has multiple bursts the method can return an array of stop indices.
     * 
     * @return UnsignedM1D 
     */
    UnsignedM1D GetBurstStopMarker() const;

    /**
     * @brief Plot the baseband waveform info.
     * 
     * @param plotIdString 
     */
    void Plot(const StringS &plotIdString) const;

    /**
     * @brief Plot the baseband waveform info.
     * 
     */
    void Plot() const;

    /**
     * @brief Load the baseband waveform data into program memory directly from IQ waveform data.
     * 
     * @param iWaveArray the array of the I data.
     * @param qWaveArray the array of the Q data.
     * @param waveSampleRate the baseband sample rate of the array.
     * @param bandwidth The occupied bandwidth of the array.
     * @param bbPar The baseband peak to average.
     */
    void SetBaseBandArrays(const FloatM1D &iWaveArray, const FloatM1D &qWaveArray,
                                        const FloatS &waveSampleRate, const FloatM &bandwidth, const FloatM &bbPar);

    /**
     * @brief Load the baseband waveform data into program memory directly from IQ waveform data.
     * 
     * @param iWaveArray the array of the I data.
     * @param qWaveArray the array of the Q data.
     * @param waveSampleRate the baseband sample rate of the array.
     * @param bandwidth The occupied bandwidth of the array.
     * @param bbPar The baseband peak to average.
     * @param centroid The centroid frequency of the array.
     */
    void SetBaseBandArrays(const FloatM1D &iWaveArray, const FloatM1D &qWaveArray,
                                        const FloatS &waveSampleRate, const FloatM &bandwidth, const FloatM &bbPar, const FloatM &centroid);

/// @cond INTERNAL
    ~RfWaveformInfo();
    RfWaveformInfo(const RfWaveformInfo& other) = delete;
    RfWaveformInfo& operator=(RfWaveformInfo const& other) = delete;

    RfWaveformInfo(RfWaveformInfo&& other) noexcept;
    RfWaveformInfo& operator=(RfWaveformInfo&& other) noexcept;

   private:
    class RfWaveformInfoImpl;
    std::unique_ptr<RfWaveformInfoImpl> m_info;
/// @endcond
};

}  // namespace RfModulation
}  // namespace APPS
}  // namespace UTL
