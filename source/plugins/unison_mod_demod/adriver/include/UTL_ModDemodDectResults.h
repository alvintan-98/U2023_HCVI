#pragma once
#include <Unison.h>

#include <ostream>

#include "UTL_ModDemodBaseResults.h"

namespace UTL {
namespace APPS {

/** @brief Dect results object.
* DectResults is a RF results object that contains the results for the Dect
* Demodulation. See the Detailed Description section in UTL::APPS::DectCalc for
* a code Dect using this results object.
*/
class DectResults final : public BaseResults {
 public:
  DectResults(const StringS& SetupName, const PinM& MeasurePin);
  virtual ~DectResults();

  DectResults(const DectResults&) = delete;
  DectResults& operator=(DectResults&) = delete;
  DectResults(DectResults&& other) = delete;

  DectResults& operator=(DectResults&& a) = delete;

  friend std::ostream& operator<<(std::ostream& os,
                                  const DectResults& DectResult);

  /**
   * @brief Returns the EVM value of the data symbols in Percent.
   * @return The EVM value.
   */
  FloatM DemodGetRmsEvm() const;

  /**
   * @brief Returns the EVM value of the data symbols in dB.
   * @return The EVM value.
   */
  FloatM DemodGetRmsEvmDb() const;

  //! Return the carrier frequency error in Hz
  FloatM DemodGetFrequencyError() const;

  /**
  * @brief Retrieves the Time Domain array of the captured signal.
  * Returns the Time Domain array of the captured signal in a complex way,
  * with I and Q parts interleaved IF the Measured Time Domain is enabled in
  * the Dect calculation object using
  * UTL::APPS::DectCalc::DemodEnableTimeDomainResult().
  */
  FloatM1D DemodGetMeasuredTimeDomain() const;

  FloatM1D DemodGetConstellation() const;

  //! @brief Plots the arrays enabled in the Dect calculation object.
  /*!  Prints in the DataAnalysis tab the EVM in dB and % if the EVM measurement
     was enabled in the Dect calculation object using
     UTL::APPS::DectCalc::DemodEnableEvmResult().

      Plots in the DataAnalysis tab
      <ul>
          <li> the constellation - if it was enabled in the Dect calculation
     object using UTL::APPS::DectCalc::DemodEnableConstellationResult() <li> the
     envelope and spectrum - if the Measured Time Domain is enabled in the Dect
     calculation object using UTL::APPS::DectCalc::DemodEnableTimeDomainResult()
      </ul>

  */
  void Plot(const StringS& optionalPlotID = "");

  //! Prints the results of the EVM calculation
  void Print() const;

  /**
   * @brief Returns the total EVM value including the pilot and data symbols in Percent.
   * @return The EVM value.
   */
  FloatM DemodGetTotalEvm() const;

    /**
   * @brief Returns the total EVM value including the pilot and data symbols in dB.
   * @return The EVM value in dB.
   */
  FloatM DemodGetTotalEvmDb() const;

  /**
   * @brief Get Calculated Evm of pilot symbols in demodulated waveform in Percent
   * 
   * @return FloatM 
   */
  FloatM DemodGetPilotEvm() const;

  /**
   * @brief Get Calculated Evm of pilot symbols in demodulated waveform in dB
   * 
   * @return FloatM 
   */
  FloatM DemodGetPilotEvmDb() const;

  /**
   * @brief Retrieves the QAM constellation values for the pilot symbols in the demodulated waveform.
   * 
   * @return FloatM1D 
   */
  FloatM1D DemodGetPilotConstellation() const;

 private:
  class DectResultsImpl;

  auto result() -> DectResultsImpl*;
  auto result() const -> DectResultsImpl const*;
};

}  // namespace APPS
}  // namespace UTL
