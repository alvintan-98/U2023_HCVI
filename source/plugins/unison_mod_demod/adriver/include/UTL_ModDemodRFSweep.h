// Copyright 2022 Cohu
#pragma once

#include <memory>

#include <Unison.h>
#include "UTL_ModDemodEnums.h"
#include "UTL_ModDemodRfWaveformInfo.h"
#include "UTL_ModDemodHardware.h"

namespace UTL {
    namespace APPS {

/**
 * @brief Class which provides cw and modulated power measurements using either an envelope or a spectrum measurement with specified bandwidth
 * The user can set up sweeps with any number of points, in any order, and the Measurement will sort the points for optimal speed, setting up the 
 * RF hardware correctly for each measurement.
 * 
 */
class RfPowerSweep {
    public:
    
    /**
     * @brief Construct a new Rf Power Sweep object. 
     * 
     * Every RfPowerSweep setup is a global setup stored internally that can be accessed by 
     * the RfPowerSweep object. The sweepName is the id for the setup. Each unique id is tied to a unique sweep setup. If the RfPowerSweep
     * constructor is called with an name that does not exist in the program, a new power sweep setup is created and used. If the name already has
     * an existing setup, the constructor will retrieve and use that setup, and calls from the existing object will modify that setup.
     * 
     * @param sweepName The string identifier for an RfPowerSweep setup
     */
    explicit RfPowerSweep(const StringS &sweepName);

    /**
     * @brief Set the Source Pin to be used for the RF source in the sweep
     * 
     * @param sourcePin pin for the source
     */
    void SetSourcePin(const PinM &sourcePin);

    /**
     * @brief Get the Source Pin used for the sweep
     * 
     * @return PinM 
     */
    PinM GetSourcePin() const;

    /**
     * @brief Set the Measure Pins used for the measure in the sweep
     * 
     * @param measurePins Pins used for the sweep
     */
    void SetMeasurePins(const PinML &measurePins);

    /**
     * @brief Get the Measure Pins used for the sweep
     * 
     * @return PinML 
     */
    PinML GetMeasurePins() const;

    /**
     * @brief Set the Source WaveformInfo object
     * 
     * The RfWaveformInfo object is used to set the IQ data for the modulated source in the sweep.
     * The waveform info type is extracted and used to set the digitial capture parameters such as 
     * sample rate, ADC converter rate and decimation. The Waveform Info data is only used if the 
     * Source type is set to MODULATED
     * 
     * @param waveInfo waveInfo used for a modulated sweep
     */
    void SetSourceWaveform(const RfModulation::RfWaveformInfo &waveInfo);


    /**
     * @brief Set the Sync Trigger setup for the sweep
     * 
     * The sync setup is used by the sweep to connect the required triggers to the RF Pins.
     * The user is responsible for making the system sync ref connections or connections to other instruments such as the
     * digital or VI before the sweep is started. The sync trigger settings apply when the trigger mode is TRIGGER_BUS, otherwise the
     * sweep will use an internal software trigger for each measure point. Trigger type must be the same for source and measure.
     * 
     * @param syncRef The name of the sync ref
     * @param edge Edge type used for the trigger
     * @param delaySeconds The trigger delay between the trigger event and the start of the signal capture. Can be positive or negative
     */
    void SetSyncTrigger(const StringS &syncRef,const DSPTriggerEventS &edge,  const FloatS &delaySeconds);

    /**
     * @brief Set the Source Mode of the sweep
     * 
     * The sweep can use a modulated waveform sourced from the AWG, or a CW using the RF generator with no modulation.
     * The default setting of a new sweep is RfSourceMode::CW. If RfSourceMode::MODULATED is chosen, a valid waveform must be given using UTL::APPS::RfPowerSweep::SetSourceWaveform(const RfModulation::RfWaveformInfo &waveInfo)
     * 
     * @param mode source mode to be used for the sweep
     */
    void SetSourceMode(RfSourceMode mode);

    /**
     * @brief Get the Source Mode used for the measure. See UTL::APPS::RfSourceMode for more info.
     * 
     * @return RfSourceMode 
     */
    RfSourceMode GetSourceMode() const;

    /**
     * @brief Set the Source Split Mode
     * 
     * @param splitEnabled split mode enabled/disabled for the sweep
     */
    void  SetSourceSplitMode(const BoolS &splitEnabled);

    /**
     * @brief Returns whether split mode is set for the source hardware.
     * 
     * @return BoolS 
     */
    BoolS IsSplitModeEnabled() const;

    /**
     * @brief Set the Baseband Hardware for modulated sweep
     * 
     * @param option AWG type to be used for modulated sweep. Default is SYSTEM_AWG
     */
    void SetBasebandHardware(const RfBasebandSourceS &option);

    /**
     * @brief Get the Baseband AWG used for the Sweep. See UTL::APPS::RfBasebandSourceS for more info.
     * 
     * @return RfBasebandSourceS 
     */
    RfBasebandSourceS GetBasebandHardware() const;

    /**
     * @brief Set the Ranging mode for the source.
     * See UTL::APPS::RfRangingMode for more info.
     * 
     * @param mode 
     */
    void  SetSourceRangingMode(const RfRangingMode &mode);

    /**
     * @brief Get the Source Ranging Mode object
     * 
     * @return RfRangingMode
     */
    RfRangingMode GetSourceRangingMode() const;

    /**
     * @brief Set the Trigger Mode for sweep.
     * 
     * An RfPowerSweep can be triggered by a user trigger connection that can use the system trigger bus, or by
     * an internal software trigger handled within the sweep. If the trigger bus is used, the user must set the sync trigger type
     * so the sweep can connect the RF pins. The user is responsible for handling the sync ref connection and the trigger connection
     * to other instrument types, as well as the trigger generation. If the software trigger is used, the RfPowerSweep will initiate a trigger
     * when StartNextPoint is called, with no sync setup needed.
     * 
     * @param mode mode to be used for sweep. Default is MeasureTriggerMode::TRIGGER_SOFTWARE
     */
    void SetTriggerMode(const MeasureTriggerMode mode);

    /**
     * @brief Get the Measure Trigger mode of the object
     * 
     * @return MeasureTriggerMode 
     */
    MeasureTriggerMode GetTriggerMode() const;

    /**
     * @brief Destroy the Rf Power Sweep object. No need to explicitly call.
     * 
     */
    ~RfPowerSweep();

    /**
     * @brief Add a measure point to the sweep.
     * 
     * Each measure point must be given a unique string tag, along with the requested measure parameters. The point Id will be used
     * when retrieving the results in order to correctly identify measured power. Depending on the sweep mode, measure points can be rearranged to 
     * optimize hardware setup and measure time. If the point Id already exists for the sweep, it will be
     * overridden with the requested parameters. At this time duration and averages must be the same for every point in the sweep.
     * 
     * @param pointId unique id tag for the requested measure point
     * @param sourceLevel source level used for the measure point
     * @param measureLevel measure level used for the reference point
     * @param sourceFrequency source frequency used for the measure point
     * @param measureFrequency measure frequency used for the measure point
     * @param duration duration capture for this point
     * @param averages number of dynamic range enhancement averages used for point
     */
    void AddMeasurePoint(   const StringS &pointId, 
                            const FloatS &sourceLevel, 
                            const FloatS &measureLevel, 
                            const FloatS &sourceFrequency, 
                            const FloatS &measureFrequency, 
                            const FloatS &duration,
                            const UnsignedS &averages  );

    /**
     * @brief Add a measure point to the sweep.
     * 
     * Each measure point must be given a unique string tag, along with the requested measure parameters. The point Id will be used
     * when retrieving the results in order to correctly identify measured power. Depending on the sweep mode, measure points can be rearranged to 
     * optimize hardware setup and measure time. If the point Id already exists for the sweep, it will be
     * overridden with the requested parameters. At this time duration and averages must be the same for every point in the sweep.
     * 
     * @param pointId unique id tag for the requested measure point
     * @param sourceLevel source level used for the measure point
     * @param measureLevel measure level used for the reference point
     * @param sourceFrequency source frequency used for the measure point
     * @param measureFrequency measure frequency used for the measure point
     * @param duration duration capture for this point
     * @param averages number of dynamic range enhancement averages used for point
     */
    void AddMeasurePoint(   const StringS &pointId, 
                            const FloatM &sourceLevel, 
                            const FloatM &measureLevel, 
                            const FloatS &sourceFrequency, 
                            const FloatS &measureFrequency, 
                            const FloatS &duration,
                            const UnsignedS &averages  );

    /**
     * @brief Add a measure point to the sweep.
     * 
     * Each measure point must be given a unique string tag, along with the requested measure parameters. The point Id will be used
     * when retrieving the results in order to correctly identify measured power. Depending on the sweep mode, measure points can be rearranged to 
     * optimize hardware setup and measure time. The user can determine how the points are sorted by grouping them into groups with an unsigned id.
     * During optimization this group number will be used first for sorting points, then the RF frequency will be used within a group.
     * If the point Id already exists for the sweep, it will be overridden with the requested parameters. At this time duration and averages 
     * must be the same for every point in the sweep.
     * 
     * @param pointId unique id tag for the requested measure point
     * @param userGroup user defined group used to sort measure points
     * @param sourceLevel source level used for the measure point
     * @param measureLevel measure level used for the reference point
     * @param sourceFrequency source frequency used for the measure point
     * @param measureFrequency measure frequency used for the measure point
     * @param duration duration capture for this point
     * @param averages number of dynamic range enhancement averages used for point
     */
    void AddMeasurePoint(   const StringS   &pointId, 
                            const UnsignedS &userGroup,
                            const FloatS    &sourceLevel, 
                            const FloatS    &measureLevel, 
                            const FloatS    &sourceFrequency, 
                            const FloatS    &measureFrequency, 
                            const FloatS    &duration,
                            const UnsignedS &averages  );

    /**
     * @brief Add a measure point to the sweep.
     * 
     * Each measure point must be given a unique string tag, along with the requested measure parameters. The point Id will be used
     * when retrieving the results in order to correctly identify measured power. Depending on the sweep mode, measure points can be rearranged to 
     * optimize hardware setup and measure time. The user can determine how the points are sorted by grouping them into groups with an unsigned id.
     * During optimization this group number will be used first for sorting points, then the RF frequency will be used within a group.
     * If the point Id already exists for the sweep, it will be overridden with the requested parameters. At this time duration and averages 
     * must be the same for every point in the sweep.
     * 
     * @param pointId unique id tag for the requested measure point
     * @param userGroup user defined group used to sort measure points
     * @param sourceLevel source level used for the measure point
     * @param measureLevel measure level used for the reference point
     * @param sourceFrequency source frequency used for the measure point
     * @param measureFrequency measure frequency used for the measure point
     * @param duration duration capture for this point
     * @param averages number of dynamic range enhancement averages used for point
     */
    void AddMeasurePoint(   const StringS   &pointId, 
                            const UnsignedS &userGroup,
                            const FloatM    &sourceLevel, 
                            const FloatM    &measureLevel, 
                            const FloatS    &sourceFrequency, 
                            const FloatS    &measureFrequency, 
                            const FloatS    &duration,
                            const UnsignedS &averages  );

    /**
     * @brief Calculate all sweep settings and prepare the hardware for the measure sweep
     * 
     * Calculates all the sweep settings for the hardware including digitizer settings, AWG and RF front 
     * end settings for source and measure. Reorders and groups measure points for optimal hardware performance if
     * needed. After Prepare is called settings should be loaded and sweep is ready to start.
     * 
     */
    void Prepare();

    /**
     * @brief Clear measure points for sweep.
     * 
     */
    void ClearMeasurePoints();

    /**
     * @brief Clear all user bandpower measurement setups
     * 
     */
    void ClearBandMeasurements();

    /**
     * @brief Start next measure point in the sweep.
     * 
     * This call will setup the hardware for the next point in the sweep. If the source type is CW, 
     * the generator will start sourcing at the frequency and level for the next point. 
     * 
     * If the trigger type is TRIGGER_BUS, the digitizer and AWG will be armed and ready for the trigger event.
     * Otherwise the source and measure will be triggered internally and the capture will already be started when 
     * call returns. An optional wait time allows a wait to be added between the source setup and measure capture start.
     * 
     * @param wait optional wait time between source setup and measure start.
     */
    void StartNextPoint(const FloatS &wait=0.0);

    /**
     * @brief Get the Next Point 
     * 
     * Retrieves the point Id of the point that will be setup next time StartNextPoint is called.
     * Can be used to determine what the next measure point will be if other user actions need to be
     * performed prior to the capture, for example switching a CBIT to connect a path on a DUT board.
     * 
     * If there are not more points in the sweep, it will return UTL_VOID
     * 
     * This call will NOT advance the current sweep point. For example, calling GetNextSweepPoint() in a loop
     * without calling StartNextPoint will return the same point tag for every iteration of loop. To access all the points
     * in advance see ReadMeasurePoints().
     * 
     * @return StringS id of the next point to be setup
     */
    StringS GetNextPoint();

    /**
     * @brief Read the measure tags of the points to be used in the sweep
     * 
     * This api will read back the tags of the measure points in the sweep. If called after Prepare(), the tags will be returned 
     * in the order in which they will be run in the sweep. If called before Prepare(), tags will be returned in the order given by
     * the user.
     * 
     * @param tags 
     */
    void ReadMeasurePoints(StringS1D& tags) const;


    /**
     * @brief Get the number of points in the sweep
     * 
     * @return int number of sweep points
     */
    int GetSize();
    
    
    /**
     * @brief Starts processing of sweep measurements
     * 
     *This command starts the processing of the sweep measurements as a background processing task.
     *Should be called after all measurements in the sweep have been completed.
     *
     */
    void StartProcessing();

    /**
     * @brief Set the requested Resolution bandwidth for a spectrum measurement.
     * 
     * NOTE::Needs to be called before Prepare()
     * 
     * @param rbw requested resolution bandwidth
     */
    void SpectrumSetRbw(const FloatS &rbw);

    /**
     * @brief Get the Spectrum Rbw used if the measure type is SPECTRUM
     * 
     * @return FloatS 
     */
    FloatS GetSpectrumRbw() const;

    /**
     * @brief Setup a band measurement for a spectrum power type measurement
     * 
     * Setups up a band measurement for the spectrum measurement. Multiple measurements can be 
     * setup with different bandwidths, so a MeasureTag string is needed to identify the band measurement
     * during results retrieval. The sweep will measure power using the spectrum at each requested bandwidth, centered
     * around the requested Rf Frequency for each sweep point. Only applys if the Sweep measure mode type is MeasurePower::SPECTRUM
     * 
     * @param MeasureTag unique Id for bandwidth measurement
     * @param Bandwidth requested bandwidth to measure power
     */
    void SetupBandMeasure(const StringS &MeasureTag, const FloatS &Bandwidth);

    /**
     * @brief Set the processing type used to measure power
     * 
     * Power of each sweep point can be requested using the envelope of the signal 
     * or the spectrum with a valid band power setup. 
     * 
     * @param powerType power type to use for measurement. Default is MeasurePower::ENVELOPE
     */
    void SetMeasureType(const MeasurePower &powerType);

    /**
     * @brief Get the Measure Type used for the power calculation of the sweep. See UTL::APPS::MeasurePower for info.
     * 
     * @return MeasurePower 
     */
    MeasurePower GetMeasureType() const;


    /**
     * @brief Option to optimize the ordering of measure points for best hardware setup time
     * 
     * If measure points are optimized, the user requested points are ordered and grouped based on
     * RF measure frequency in ordered to minimize measure setup times. 
     * 
     * @param optimizeEnable optimize measure points for fastest hardware execution. Default is true
     */
    void OptimizeMeasurePoints(const BoolS &optimizeEnable);

    /**
     * @brief Cleanup after the sweep is finished. 
     * 
     * The default cleanup will disconnect triggers from the RF pins, set the source to -120 dBm
     * and terminate the source port.
    */
    void Cleanup();

    /**
     * @brief Cleanup after the sweep is finished. 
     * 
     * The options allow the user to choose whether to disconnect triggers from the RF pins, and whether to set the source to -120 dBm
     * and terminate the source port.
     * 
     * @param DisconnectTriggers Disconnects triggers from measure setup if true
     * @param TerminateSource Terminates source port and sets to low level if true
     */
    void Cleanup(const BoolS &DisconnectTriggers, const BoolS &TerminateSource);

    /**
     * @brief Get the Power measured for a point in the sweep
     * 
     * Retrieves the power measured for the point specified by the pointId. The result is an array of FloatM1D, one FloatM for each measure Pin in the measure setup.
     * This version of GetPower is only valid if measure type used was ENVELOPE
     * 
     * If the requested pointId does not exist in the sweep it will return UTL_VOID
     * 
     * @param pointId unique id used for the measure setup
     * @return FloatM1D results array, with one entry per measure pin
     */
    FloatM1D GetPower(const StringS &pointId) const;

    /**
     * @brief Get the Power measured for a point in the sweep
     * 
     * Retrieves the power measured for the point specified by the pointId, using the band measure tag MeasureTag. The result is an array of FloatM1D, one FloatM for each measure Pin in the measure setup. This version of GetPower is only valid if measure type used was SPECTRUM.
     * 
     * If the requested pointId does not exist in the sweep it will return UTL_VOID
     * 
     * @param pointId unique id used for the measure setup
     * @param MeasureTag MeasureTag used to create the bandpower setup
     * @return FloatM1D FloatM1D results array, with one entry per measure pin
     */
    FloatM1D GetPower(const StringS &pointId, const StringS &MeasureTag) const;

    /**
     * @brief Read the powers measure in a sweep into an array
     * 
     * This is a more performant version of GetPower which reads all the powers measured in a sweep into an array. The user must provide an StringS1D which the unique tags from the measure Points will be read, this allows the user to match the measure point to the correct power value in the powers array. This api only works if measure power is type ENVELOPE
     * 
     * @param capturePin pin for the associated measurement
     * @param powerTags array with unique measure point id's
     * @param powers powers measured associated with the powerTags
     */
    void ReadPower(const PinM &capturePin, StringS1D &powerTags, FloatM1D &powers) const;

    /**
     * @brief Prints out all the settings of the sweep. best run after Prepare() for accurate settings
     * 
     * @param os 
     * @param sweep 
     * @return std::ostream& 
     */
    friend std::ostream& operator<<(std::ostream& os, const RfPowerSweep &sweep);
    
    /**
     * @brief Prints out all the settings of the sweep. best run after Prepare() for accurate settings
     * 
     */
    void Print() const;

    /// @cond INTERNAL
    RfPowerSweep(const RfPowerSweep& other) = delete;
    RfPowerSweep& operator=(RfPowerSweep const& other) = delete;
    RfPowerSweep(RfPowerSweep&& other) noexcept;
    RfPowerSweep& operator=(RfPowerSweep&& other) noexcept;

    private:
    class RfPowerSweepImpl;
    std::unique_ptr<RfPowerSweepImpl> m_impl;
    /// @endcond
};

    } // namespace APPS
} // namespace UTL