// Copyright 2022 Cohu

#pragma once

#include <string>

#include "CalcManager.h"
#include "FftwImpl.h"
#include "GenericCalcBuffered.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "data_buffer/DataBuffer.h"
#include "dect.h"
#include "math.h"

namespace UTL {
namespace APPS {

class DectExec : public GenericCalcBuffered {
 public:
  enum Dect_EVM_SCALAR_RESULTS {
    Dect_RMS_EVM_PCT = 0,  // EVM in percentage
    Dect_RMS_EVM_DB,       // EVM in DB
    Dect_FREQ_ERR,
    Dect_EXEC_TIME,
    Dect_PILOT_EVM_PCT,
    Dect_PILOT_EVM_DB,
    Dect_TOTAL_EVM_PCT,
    Dect_TOTAL_EVM_DB,
    Dect_RESULT_MAX
  };  // MAX number of results

  DectExec(std::string calcIdString, const PinM& MeasurePin);
  virtual ~DectExec() {}

  DectExec(const DectExec&) = delete;
  DectExec& operator=(DectExec&) = delete;
  DectExec(DectExec&& other) = delete;

  DectExec& operator=(DectExec&& a) = delete;

  void SetSaveAnalyzedTimeDomain(const bool value);
  void SetEnableEvmResults(const bool value);
  void SetEnableConstellation(bool value);
  void DemodSetExpectedNumComplexSamples(
      const unsigned expectedNumComplexSamples);

  void SetFourierScaleFactor(unsigned value);
  void SetSubcarrScaleFactor(unsigned value);
  void SetEqualization(dect::EqualizerTraining value);
  void SetMcs(unsigned value);
  void SetNumSlots(unsigned value);
  void SetDebug(int value);
  void EnableFrequencyCorrection(bool value);
  void EnablePhaseTracking(bool value);
  void EnableMagTracking(bool value);
  void EnableTrigger(bool value);
  void SetStfCoverSequence(bool values);

  // Gets for the DectExec variables

  bool GetEnableEvmResults() const;
  bool GetSaveAnalyzedTimeDomain() const;
  bool GetEnableConstellation() const;
  // GETS related to the buffer name
  std::string GetDemodStatusBuffName() const;
  std::string GetEvmResultsBuffName() const;
  std::string GetConstellationResultBuffName() const;
  std::string GetPilotConstellationBuffName() const;
  std::string GetExecName() const;
  std::string GetReferenceBuffName() const;
  std::string GetAnalyzedTimedomainDataBuffName() const;
  unsigned DemodGetExpectedNumComplexSamples() const;
  unsigned GetFourierScaleFactor() const;
  unsigned GetSubcarrScaleFactor() const;
  dect::EqualizerTraining GetEqualization() const;
  bool GetEnableTrigger() const;
  unsigned GetMcs() const;
  unsigned GetNumSlots() const;
  bool GetEnableFrequencyCorrection() const;
  bool GetEnablePhaseTracking() const;
  bool GetEnableMagTracking() const;
  int GetDebug() const;
  bool GetStfCoverSequence() const;

  // GETS related to the status of the demodulator
  bool GetDemodStatus() const;

  void Prepare() override;

  void UpdateCaptureParams() override;

  void userCode(LTXC::DataBuffer::BufferHandle& buff) override;

  void ClearCalcBuffers() override;

  void RemoveResultsDataBuffers() override;

 private:
  // variables related to the name of the buffer:
  std::string m_execName;  // name for the execution object
  std::string
      m_evmResultBufferName;  // name for the results buffer that stores the
                              // non-array based evm results (ie: rms evm
                              // percent, peak evm, peak evm symbol, etc)
  std::string m_demodStatus;  // name for the buffer that containts the exit
                              // status of the Dect demodulator
  std::string m_constellationResultBuffer;
  std::string m_pilotConstellationResultBuffer;

  // from DectDemodOptions
  bool m_enableConstellation;
  int m_debug;
  unsigned m_fourierScaleFactor;
  unsigned m_subCarrScaleFactor;
  dect::EqualizerTraining m_training;
  unsigned m_numAntenna = 1;
  unsigned m_numSlots;
  unsigned m_mcs;

  // demod options
  bool m_correctFreqError = false;
  bool m_correctTimingError = false;
  bool m_phaseTracking;
  bool m_magTracking;
  bool m_findNumSymbols = false;
  bool m_freeRun = false;
  bool m_stfCoverSequence;

  unsigned m_expectedNumComplexSamples;
};

}  // namespace APPS
}  // namespace UTL
