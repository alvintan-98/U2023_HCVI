#pragma once

#include "UTL_ModDemodBaseCalc.h"
#include "UTL_ModDemodDect.h"

namespace UTL {
namespace APPS {

/// @brief DectCalc Here is an Dect of a calc.

class DectCalc final : public BaseCalc {
 public:
  DectCalc(const StringS &CalcName, const PinM &MeasurePin);
  virtual ~DectCalc();

  DectCalc(const DectCalc &) = delete;
  DectCalc &operator=(DectCalc &) = delete;
  DectCalc(DectCalc &&other) = delete;

  DectCalc &operator=(DectCalc &&a) = delete;

  /// @brief Prints object properties information
  /// Prints out object information using std::cout.
  friend std::ostream &operator<<(std::ostream &os, const DectCalc &DectCalc);

  /// @brief Prints the Dect calculation setup to the dataviewer.
  void Print();

  /**
   * @brief Specify the sample rate of the signal as acquired by the digitizer.
   * @param captureSampleRate sample rate of the capture
   */
  void SignalSetSampleRate(const FloatS &captureSampleRate);

  /**
   * @brief Set the Fourier scale factor for the signal
   * @param scaleFactor The new Fourier scale factor to set
   */
  void SignalSetFourierScaleFactor(const DectFourierScaleFactor &scaleFactor);

  /**
   * @brief Set the subcarrier scale factor for the signal
   * @param scaleFactor The new subcarrier scale factor to set
   */
  void SignalSetSubcarrierScaleFactor(
      const DectSubcarrierScaleFactor &scaleFactor);

  /**
   * @brief Set the MCS value for the signal
   * @param Mcs The new MCS value to set
   */
  void SignalSetMcs(const DectMcs &Mcs);

  /**
   * @brief Get the Sample Rate for the signal
   * @return The Sample Rate of the signal
   */
  FloatS SignalGetSampleRate() const;

  /**
   * @brief Get the Fourier scale factor for the signal
   * @return The Fourier scale factor
   */
  DectFourierScaleFactor SignalGetFourierScaleFactor() const;

  /**
   * @brief Get the subcarrier scale factor for the signal
   * @return The subcarrier scale factor
   */
  DectSubcarrierScaleFactor SignalGetSubcarrierScaleFactor() const;

  /**
   * @brief Get the MCS value for the DectConfig
   * @return The MCS value
   */
  DectMcs SignalGetMcs() const;

  //***************************************************************

  // ************************************
  // Demodulation Specific Configuration
  // ************************************
  // The following methods are used to configure demodulation
  // These parameters are ignored if demodulation is disabled

  /**
   * @brief Sets the number of offset samples from the beginning of the capture
   * to the start of the data used for calculation
   * @param OffsetSamples number of offset samples
   */
  void DemodSetOffsetSamples(const UnsignedM &OffsetSamples);

  /**
   * @brief Returns the number of offset samples from the beginning of the
   * capture to the start of the calc
   * @return number of offset samples
   */
  UnsignedM DemodGetOffsetSamples();

  /**
   * @brief Sets the number of measure samples used for calculation
   */
  void DemodSetCalcSamples(const UnsignedS &CalcSamples);

  /**
   * @brief Returns the number of measure samples used for calculation
   */
  UnsignedS DemodGetCalcSamples();

  /**
   * @brief Set the trigger mode for the demod
   * @param trigger The trigger mode to set
   */
  void DemodSetTriggerMode(const DectTrigger &trigger);

  /**
   * @brief Returns the trigger type used for the demod
   * @return trigger type
   */
  DectTrigger DemodGetTriggerMode() const;

  /**
   * @brief Set the equalization type for the demod
   * @param equalizer The new equalization type to set
   */
  void DemodSetEqualizer(const DectEqualizationType &equalizer);

  /**
   * @brief Check the symbols used for equalization
   * @return The equalization type
   */
  DectEqualizationType DemodGetEqualizer() const;

  /**
   * @brief Enable or disable frequency correction for the demod
   * @param enable True to enable frequency correction, false to disable
   */
  void DemodEnableFrequencyCorrection(const BoolS &enable);

  /**
   * @brief Check the symbols used for equalization
   * @return The equalization type
   */
  BoolS DemodIsFrequencyCorrectionEnabled() const;

  /**
   * @brief Enable or disable phase tracking for the demod
   * @param enable True to enable phase tracking, false to disable
   */
  void DemodEnablePhaseTracking(const BoolS &enable);

  /**
   * @brief Check if phase tracking is enabled for the demod
   * @return True if phase tracking is enabled, false otherwise
   */
  BoolS DemodIsPhaseTrackingEnabled() const;

  /**
   * @brief Enable or disable magnitude tracking for the demod
   * @param enable True to enable magnitude tracking, false to disable
   */
  void DemodEnableMagTracking(const BoolS &enable);

  /**
   * @brief Check if mag tracking is enabled for the demod
   * @return True if mag tracking is enabled, false otherwise
   */
  BoolS DemodIsMagTrackingEnabled() const;

  //**********************************************************
  // Demodulation Results Settings
  //**********************************************************
  // The following methods are used to specify which results the demod should
  // calculate

  /**
   * @brief Enable/Disable the Dect demodulator
   * @note Demodulation requires a full signal description.
   * @param value enable or disable demodulator
   */
  void DemodEnable(const BoolS value);

  /**
   * @brief Enable/Disable the retrieval of the analyzed time domain.
   * @note when enabled, this might slow down the runtime of the demodulator.
   * @param value enable or disable constellation retrieval
   */
  void DemodEnableConstellation(const BoolS value);

  /**
   * @brief Enable or disable debugging for the demod
   * @param value 1 to enable debugging, 0 to disable
   */
  void DemodEnableDbg(const IntS value);

  /**
   * @brief Check if debug is enabled for the demod
   * @return 1 if debug is enabled, 0 otherwise
   */
  IntS DemodGetDebugValue();

  /**
   * @brief Returns TRUE or FALSE if the constellation was set to be saved or
   * not.
   * @return true if enabled false if disabled
   */
  BoolS DemodIsConstellationEnabled();

  /**
   * @brief Enables/disables the STF Cover Sequence (enabled by default)
  */
  void SignalSetStfCoverSequence(const BoolS &enable) ;

  /**
   * @brief Check if STF Coverage sequence is used for demodulation
   * @return 1 if STF Coverage sequence is enabled (default), 0 otherwise
  */
  BoolS SignalGetStfCoverSequence() const;

 private:
  class DectCalcImpl;
  auto calc() -> DectCalcImpl *;
  auto calc() const -> DectCalcImpl const *;
};

}  // namespace APPS
}  // namespace UTL
