/**
 *  @file UTL_ModDemodDect.h
 * @brief DECT Demodulation Libary
 */

/////////////////////////////////////////////////////////////////// 
// Name:          ModDemodDect.h
// Purpose:       DECT Uplink/Downlink Demodulation DSP library
// Author:        Luke Zakrajsek
// Copyright:     (c) LTXC 2022
/////////////////////////////////////////////////////////////////// 

#pragma once

#ifndef _MOD_DEMOD_DECT_H_
#define _MOD_DEMOD_DECT_H_

#include <memory>

#include "UTL_ModDemodHardware.h"
#include "UTL_ModDemodLib.h"
#include "Unison.h"

namespace UTL {
namespace APPS {

/** 
 * @brief Defines the triggering used while capturing the signal
 */
enum DECT_TRIGGER {
  DECT_FREE_RUN,  
                  
  DECT_TRIGGERED  
};
typedef EnumS<DECT_TRIGGER> DectTrigger;

/**
 *  @brief Dect Fourier transform scaling factor from DECT 2020 standard
 */
enum DECT_FOURIER_SCALE_FACTOR {
  BETA_1,
  BETA_2,
  BETA_4,
  BETA_8,
  BETA_12,
  BETA_16
};
typedef EnumS<DECT_FOURIER_SCALE_FACTOR> DectFourierScaleFactor;

/**
*  @brief Dect Modulation Coding Scheme from DECT 2020 standard
*/
enum DECT_MCS {
  MCS_0,
  MCS_1,
  MCS_2,
  MCS_3,
  MCS_4,
  MCS_5,
  MCS_6,
  MCS_7,
  MCS_8
};
typedef EnumS<DECT_MCS> DectMcs;

/**
 *  @brief Dect subcarrier scaling factor from DECT 2020 standard
 */
enum DECT_SUBCARRIER_SCALE_FACTOR { MU_1, MU_2, MU_4, MU_8 };
typedef EnumS<DECT_SUBCARRIER_SCALE_FACTOR> DectSubcarrierScaleFactor;

/**
 *  @brief Option for which symbols are used to compute channel equalization
 */
enum DECT_EQUALIZATION_TYPE { STF_ONLY, ALL_SYMBOLS, STF_AND_DRS };
typedef EnumS<DECT_EQUALIZATION_TYPE> DectEqualizationType;

/**
 * @class DectConfig
 * @brief Class for storing and manipulating DECT configuration parameters
 */
class DectConfig {
 public:
  /**
   * @brief Default constructor for DectConfig
   */
  DectConfig();

  /**
   * @brief Destructor for DectConfig
   */
  ~DectConfig();

  /**
   * @brief Set the Fourier scale factor for the DectConfig
   * @param scaleFactor The new Fourier scale factor to set
   */
  void SignalSetFourierScaleFactor(const DectFourierScaleFactor &scaleFactor);

  /**
   * @brief Set the subcarrier scale factor for the DectConfig
   * @param scaleFactor The new subcarrier scale factor to set
   */
  void SignalSetSubcarrierScaleFactor(
      const DectSubcarrierScaleFactor &scaleFactor);

  /**
   * @brief Set the MCS value for the DectConfig
   * @param Mcs The new MCS value to set
   */
  void SignalSetMcs(const DectMcs &Mcs);

  /**
   * @brief Set the equalization type for the DectConfig
   * @param equalizer The new equalization type to set
   */
  void DemodSetEqualizer(const DectEqualizationType &equalizer);

  /**
   * @brief Enable or disable frequency correction for the DectConfig
   * @param enable True to enable frequency correction, false to disable
   */
  void DemodEnableFrequencyCorrection(const BoolS &enable);

  /**
   * @brief Enable or disable phase tracking for the DectConfig
   * @param enable True to enable phase tracking, false to disable
   */
  void DemodEnablePhaseTracking(const BoolS &enable);

  /**
   * @brief Enable or disable magnitude tracking for the DectConfig
   * @param enable True to enable magnitude tracking, false to disable
   */
  void DemodEnableMagTracking(const BoolS &enable);

  /**
   * @brief Enable or disable debugging for the DectConfig
   * @param value True to enable debugging, false to disable
   */
  void DemodEnableDbg(const IntS value);

  /**
   * @brief Get the Fourier scale factor for the DectConfig
   * @return The Fourier scale factor
   */
  DectFourierScaleFactor SignalGetFourierScaleFactor() const;

  /**
   * @brief Get the subcarrier scale factor for the DectConfig
   * @return The subcarrier scale factor
   */
  DectSubcarrierScaleFactor SignalGetSubcarrierScaleFactor() const;

  /**
   * @brief Get the MCS value for the DectConfig
   * @return The MCS value
   */
  DectMcs SignalGetMcs() const;

  /**
   * @brief Check if frequency correction is enabled for the DectConfig
   * @return True if frequency correction is enabled, false otherwise
   */
  BoolS DemodIsFrequencyCorrectionEnabled() const;

  /**
   * @brief Check if phase tracking is enabled for the DectConfig
   * @return True if phase tracking is enabled, false otherwise
   */
  BoolS DemodIsPhaseTrackingEnabled() const;

  /**
   * @brief Check if mag tracking is enabled for the DectConfig
   * @return True if mag tracking is enabled, false otherwise
   */
  BoolS DemodIsMagTrackingEnabled() const;

  /**
   * @brief Check the symbols used for equalization
   * @return The equalization type
   */
  DectEqualizationType DemodGetEqualizer() const;

  /**
   * @brief Check if debug is enabled for the DectConfig
   * @return 1 if debug is enabled, 0 otherwise
   */
  IntS GetDebugValue() const;

  /**
   * @brief Enables/disables the STF Cover Sequence (enabled by default)
   */
  void SignalSetStfCoverSequence(const BoolS &enable) ;

    /**
   * @brief Check if STF Coverage sequence is used for demodulation
   * @return 1 if STF Coverage sequence is enabled (default), 0 otherwise
   */
  BoolS SignalGetStfCoverSequence() const;

  DectConfig(const DectConfig &other);
  DectConfig(DectConfig &&other) noexcept;
  DectConfig &operator=(const DectConfig &other);
  DectConfig &operator=(DectConfig &&other) noexcept;

 private:
  class DectConfigImpl;
  std::unique_ptr<DectConfigImpl> m_impl;
};

/**
 * @class DectEvmData
 *
 * @brief A class for storing and accessing data related to error vector
 * magnitude (EVM).
 *
 * This class provides an interface for setting and getting EVM data. The data
 * is stored in a private member variable.
 */
class DectEvmData {
 public:
  /**
   * @brief Constructs a new DectEvmData object.
   */
  DectEvmData();

  /**
   * @brief Destroys the DectEvmData object.
   */
  ~DectEvmData();

  /**
   * @brief Sets the EVM value.
   * @param value The EVM value to set.
   */
  void DemodSetRmsEvm(const FloatM &value);

  /**
   * @brief Sets the EVM value in dB.
   * @param value The EVM value in dB to set.
   */
  void DemodSetRmsEvmDb(const FloatM &value);

  /**
   * @brief Sets the frequency error value.
   * @param value The frequency error value to set.
   */
  void DemodSetFrequencyError(const FloatM &value);

  /**
   * @brief Sets the constellation value.
   * @param value The constellation value to set.
   */
  void DemodSetConstellation(const FloatM1D &value);

  /**
   * @brief Returns the EVM value of the data symbols in Percent.
   * @return The EVM value.
   */
  FloatM DemodGetRmsEvm() const;

  /**
   * @brief Returns the EVM value of the data symbols in dB.
   * @return The EVM value in dB.
   */
  FloatM DemodGetRmsEvmDb() const;

  /**
   * @brief Returns the frequency error value.
   * @return The frequency error value.
   */
  FloatM DemodGetFrequencyError() const;

  /**
   * @brief Returns the constellation value.
   * @return The constellation value.
   */
  FloatM1D DemodGetConstellation() const;

  DectEvmData(const DectEvmData &other);
  DectEvmData(DectEvmData &&other) noexcept;
  DectEvmData &operator=(const DectEvmData &other);
  DectEvmData &operator=(DectEvmData &&other) noexcept;

  /**
   * @brief Set the total Evm value
   * @param value Evm value to set.
  */
  void DemodSetTotalEvm(const FloatM &value);

  /**
   * @brief Set the total Evm value in Db
   * @param value Evm value to set.
  */
  void DemodSetTotalEvmDb(const FloatM &value);

  /**
   * @brief Returns the total EVM value including the pilot and data symbols.
   * @return The EVM value.
   */
  FloatM DemodGetTotalEvm() const;

    /**
   * @brief Returns the total EVM value including the pilot and data symbols in dB.
   * @return The EVM value in dB.
   */
  FloatM DemodGetTotalEvmDb() const;

  /**
   * @brief Sets the EVM value.
   * @param value The EVM value to set.
   */
  void DemodSetPilotEvm(const FloatM &value);

  /**
   * @brief Sets the EVM value in dB.
   * @param value The EVM value in dB to set.
   */
  void DemodSetPilotEvmDb(const FloatM &value);

  /**
   * @brief Returns the EVM value of the pilot symbols.
   * @return The EVM value.
   */
  FloatM DemodGetPilotEvm() const;

    /**
   * @brief Returns the EVM value of the pilot symbols in dB.
   * @return The EVM value in dB.
   */
  FloatM DemodGetPilotEvmDb() const;

  /**
   * @brief Sets the pilot constellation array.
   * @param value The constellation array to set.
   */
  void DemodSetPilotConstellation(const FloatM1D &value);

  /**
   * @brief Returns the pilot constellation array.
   * @return The constellation symbol array.
   */
  FloatM1D DemodGetPilotConstellation() const;

 private:
  class DectEvmDataImpl;
  std::unique_ptr<DectEvmDataImpl> m_impl;
};

/**
 *  @brief Dect Source/Measure HW extension object
 */
class ModDemodDect : public ModDemodHw {
 public:
  ModDemodDect();
  ~ModDemodDect();

  /**
  * @brief Dect Uplink EVM Calculation
  * @param [in]  measArray Float array of captured data from the digitizer.
  * @param [in]  TRIGGER Defines the trigger mode of the measurement.
  * @param [in]  sampleRate Parameter which defines the waveform sample rate.
  * @param [in]  config Config of the dect waveform
  * @param [out] results Parameter which returns the DectEvmData structure
  * containing rms EVM in percent along with the measured constellation which
  * is used for debug.
  * @param [in]  enablePlots Enable debug plots to the DataAnalysis tool
  * @param [in]  plotTag Optional text tag to use when plotting to the
  * DataAnalysis tool
  */
  IntS Evm(const FloatM1D &measArray, const DectTrigger &TRIGGER,
           const FloatS &sampleRate, const DectConfig &config,
           DectEvmData &results, const BoolS &enablePlots = false,
           const StringS &plotTag = "");

  void PlotDemod(const DectEvmData &data, const FloatM1D &timeDomain,
                 const FloatS &sampleRate, const StringS &optionalPlotID = "");
};

extern ModDemodDect DECT;
};  // namespace APPS
};  // namespace UTL

#endif
