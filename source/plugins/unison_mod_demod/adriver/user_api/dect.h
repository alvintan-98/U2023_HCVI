// Copyright 2022 Cohu
#pragma once

#include <algorithm>
#include <complex>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "../mod_calibration/span.h"
#include "UTL_ModDemodDect.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
namespace UTL {
namespace APPS {

enum Dect_DEMOD_ERRORS {
  DEMOD_OK = 0  // Demodulator finished without errors!
  ,
  DEMOD_ERROR_BAD_ALLOC,
  DEMOD_BAD_PARAMETER,
  DEMOD_BAD_ARRAY_SIZE,
  DEMOD_GENERIC_PROBLEM,
  DEMOD_NOT_ENABLED,
  DEMOD_TIMED_OUT,
  DEMOD_NO_SYNC,
  DEMOD_ERRORS_MAX
};  // MAX number of errors

namespace dect {
using const_complex_span = tcb::span<const std::complex<double>>;
using complex_vec = std::vector<std::complex<double>>;
using complex_span = tcb::span<std::complex<double>>;

struct QamSymbol;
using qam_vec = std::vector<QamSymbol>;
using SC_INDEX = int;
using DFT_INDEX = unsigned;

enum class ModType {
  MOD_BPSK,
  MOD_BPSK_PI,
  MOD_QPSK,
  MOD_16QAM,
  MOD_64QAM,
  MOD_256QAM
};
enum class EqualizerTraining { STF, STF_AND_DRS, ALL_SYMBOLS };

inline auto convert(const DectSubcarrierScaleFactor &factor) -> unsigned {
  switch (factor) {
    case MU_1:
      return 1;
    case MU_2:
      return 2;
    case MU_4:
      return 3;
    case MU_8:
      return 4;
  }
  return 1;
};

inline auto convertToScScale(const unsigned &factor)
    -> DectSubcarrierScaleFactor {
  switch (factor) {
    case 1:
      return MU_1;
    case 2:
      return MU_2;
    case 3:
      return MU_4;
    case 4:
      return MU_8;
  }
  return MU_1;
};

inline auto convert(const DectFourierScaleFactor &factor) -> unsigned {
  switch (factor) {
    case BETA_1:
      return 1;
    case BETA_2:
      return 2;
    case BETA_4:
      return 3;
    case BETA_8:
      return 4;
    case BETA_12:
      return 5;
    case BETA_16:
      return 6;
  }
  return 1;
};

inline auto convertToDftScale(const unsigned &factor)
    -> DectFourierScaleFactor {
  switch (factor) {
    case 1:
      return BETA_1;
    case 2:
      return BETA_2;
    case 3:
      return BETA_4;
    case 4:
      return BETA_8;
    case 5:
      return BETA_12;
    case 6:
      return BETA_16;
  }
  return BETA_1;
};

inline auto convertUnsignedToMcs(const unsigned &mcs) -> ModType {
  switch (mcs) {
    case (0):
      return ModType::MOD_BPSK_PI;
    case (1):
      return ModType::MOD_QPSK;
    case (2):
      return ModType::MOD_QPSK;
    case (3):
      return ModType::MOD_16QAM;
    case (4):
      return ModType::MOD_16QAM;
    case (5):
      return ModType::MOD_64QAM;
    case (6):
      return ModType::MOD_64QAM;
    case (7):
      return ModType::MOD_64QAM;
    case (8):
      return ModType::MOD_256QAM;
  }
  return ModType::MOD_BPSK;
};

inline auto convert(const DectEqualizationType &factor) -> EqualizerTraining {
  switch (factor) {
    case STF_ONLY:
      return EqualizerTraining::STF;
    case ALL_SYMBOLS:
      return EqualizerTraining::ALL_SYMBOLS;
    case STF_AND_DRS:
      return EqualizerTraining::STF_AND_DRS;
  }
  return EqualizerTraining::STF;
}

inline auto convert(const EqualizerTraining &factor) -> DectEqualizationType {
  switch (factor) {
    case EqualizerTraining::STF:
      return STF_ONLY;
    case EqualizerTraining::ALL_SYMBOLS:
      return ALL_SYMBOLS;
    case EqualizerTraining::STF_AND_DRS:
      return STF_AND_DRS;  
  }
  return STF_ONLY;
}

enum class Domain { time, freq };

std::vector<std::complex<double>> FFT(std::vector<std::complex<double>> &input);
std::vector<double> FFT(std::vector<double> &input);

std::vector<std::complex<double>> FFT(std::vector<std::complex<double>> &input,
                                      double scaleFactor);

std::vector<std::complex<double>> IFFT(
    std::vector<std::complex<double>> &input);
std::vector<double> IFFT(std::vector<double> &input);

double GetValidSampleRate(double sampleRate, unsigned fourierScaleFactor,
                          unsigned scScaleFactor);

class OfdmSymbol {
 public:
  OfdmSymbol(std::vector<std::complex<double>> &samples, Domain dataInType);
  OfdmSymbol(std::vector<std::complex<double>> &samples, Domain dataInType,
             double scaleFactor);

  size_t size();

  std::vector<std::complex<double>> samples() const;

 private:
  std::vector<std::complex<double>> m_data;
  double m_scaleFactor;
};

enum class SymbolType { STF, DRS, PCC, PDC };

struct QamSymbol {
  QamSymbol(ModType qamMcs, std::complex<double> qamValue, SymbolType symType)
      : mcs(qamMcs), value(qamValue),  type(symType) {}

  ModType mcs;
  std::complex<double> value;
  SymbolType type;
};

class Demodulator {
 public:
  Demodulator()
      : m_fourierScaleFactor(1),
        m_subCarrScaleFactor(1),
        m_numAntenna(1),
        m_sampleRate(0),
        m_numSymbols(0),
        m_numDataSymbols(0),
        m_mcs(ModType::MOD_BPSK_PI),
        m_correctFreqError(false),
        m_correctTimingError(false),
        m_training(EqualizerTraining::STF),
        m_freeRun(false),
        m_phaseTracking(true),
        m_magTracking(true),
        m_frequencyError(0),
        m_evmDb(999),
        m_evmPercent(999),
        m_drsEvmDb(999),
        m_drsEvmPercent(999),
        m_totalEvmPercent(999),
        m_totalEvmDb(999),
        m_constellation(),
        m_drsConstellation(),
        m_debug(0) ,
        m_rawInputDataSize(0),
        m_burstStartIdx(0),
        m_stfCoverSequence(true) {}

  void SetDftScaleFactor(unsigned scaleFactor) {
    m_fourierScaleFactor = scaleFactor;
  }
  void SetSubCarrierScaleFactor(unsigned scaleFactor) {
    m_subCarrScaleFactor = scaleFactor;
  }
  void SetSampleRate(double rate) { m_sampleRate = rate; }
  void SetNumSymbols(unsigned numSymbols) { m_numSymbols = numSymbols; }
  void EnableFreqCorrection(bool enable) { m_correctFreqError = enable; }
  void EnableTimingCorrection(bool enable) { m_correctTimingError = enable; }
  void EnablePhaseTracking(bool enable) { m_phaseTracking = enable; }
  void EnableMagTracking(bool enable) { m_magTracking = enable; }
  void EnableFreeRun(bool enable) { m_freeRun = enable; }
  void SetMcs(ModType mcs) { m_mcs = mcs; }
  void SetEqualization(EqualizerTraining trainingType) {
    m_training = trainingType;
  }
  void SetDebug(int debug) { m_debug = debug; }
  void SetStfCoverSequence(bool enable) { m_stfCoverSequence = enable; }
  Dect_DEMOD_ERRORS Demodulate(const_complex_span vecData);

  double GetEvmDb() { return m_evmDb; }
  double GetEvmPercent() { return m_evmPercent; }
  double GetPilotEvmDb() { return m_drsEvmDb; }
  double GetPilotEvmPercent() { return m_drsEvmPercent; }
  double GetTotalEvmDb() { return m_totalEvmDb; }
  double GetTotalEvmPercent() { return m_totalEvmPercent; }
  double GetFrequencyError() { return m_frequencyError; }
  double GetConstellationSize() { return m_constellation.size(); }
  double GetPilotConstellationSize() { return m_drsConstellation.size(); }
  void CopyConstellation(complex_span &constellationOut);
  void CopyDrsConstellation(complex_span &constellationOut);
  // this is here because buffer arrays expect doubles, not complex doubles
  // reinterpretation is done here internally
  void CopyConstellation(tcb::span<double> &constellationOut);
  void CopyDrsConstellation(tcb::span<double> &constellationOut);

  void detectBurstStart(const_complex_span &inputData);

 private:
  // signal characteristics
  unsigned m_fourierScaleFactor;
  unsigned m_subCarrScaleFactor;
  unsigned m_numAntenna;
  double m_sampleRate;
  unsigned m_numSymbols;
  unsigned m_numDataSymbols;
  ModType m_mcs;
  int m_rawInputDataSize;
  int m_burstStartIdx;
  bool m_stfCoverSequence;

  // demod options
  bool m_correctFreqError;
  bool m_correctTimingError;
  EqualizerTraining m_training;
  bool m_freeRun = false;
  bool m_phaseTracking;
  bool m_magTracking;

  // results
  double m_frequencyError;
  double m_evmDb;
  double m_evmPercent;
  double m_drsEvmDb;
  double m_drsEvmPercent;
  double m_totalEvmPercent;
  double m_totalEvmDb;
  complex_vec m_constellation;
  complex_vec m_drsConstellation;

  int m_debug = 0;
};

class DectFrameConfig {
 public:
  DectFrameConfig(const unsigned fourierScaleFactor, const unsigned dftLength,
                  const unsigned OSR, const unsigned numSymbols);

  complex_vec GetDrsSubcarriers(const unsigned symbol,
                                const complex_vec &subcarrier) const;
  complex_vec GetDataSubcarriers(const unsigned symbol,
                                 const complex_vec &subcarrier,
                                 std::vector<int> &dataScIndices) const;
  // qam_vec GetDataSubcarriers(const unsigned symbol, const ModType &pdcMcs,
  //                            const complex_vec &subcarrier,
  //                            std::vector<int> &dataScIndices) const;

  qam_vec ExtractDectSymbols( const unsigned symbol, 
                          const ModType &pdcMcs, 
                          const complex_vec &subcarrier) const;

  void SortSubcarriers( const unsigned symbol, 
                        const qam_vec& inputSymbol, 
                        qam_vec& dataSymbols, 
                        qam_vec &drsSymbols
                      ) const;

  std::complex<double> DrsRef(unsigned symbol, unsigned subcarrier) const;

  bool isDrsSymbol(unsigned symbol) const;
  bool isPccSymbol(unsigned symbol) const;

  unsigned FourierScaleFactor() const { return m_fourierScaleFactor; }
  unsigned DftLength() const { return m_dftLength; }
  unsigned NumAntennas() const { return m_numAntennas; }
  unsigned OccupiedSubcarriers() const { return m_occupiedSubcarriers; }
  unsigned NumSymbols() const { return m_numSymbols; }
  unsigned NumDataSymbols() const { return m_numSymbols - 2; }
  unsigned SymbolLength() const { return m_symbolLength; }
  unsigned CpLength() const { return m_cpLength; }

  const std::vector<unsigned> &GetDrsScIndices(unsigned symbol) const;
  const std::vector<unsigned> &GetPccScIndices(unsigned symbol) const;

 private:
  unsigned m_fourierScaleFactor;
  unsigned m_dftLength;
  unsigned m_overSampleRatio;
  unsigned m_numAntennas;
  unsigned m_occupiedSubcarriers;
  unsigned m_numSymbols;
  unsigned m_cpLength;
  unsigned m_symbolLength;

  std::map<unsigned, complex_vec> m_drs;
  std::vector<unsigned> m_drsSymbols;
  std::map<unsigned, std::vector<unsigned>> m_drsScMap;
  std::map<unsigned, std::vector<unsigned>> m_pccScMap;
};

std::vector<double> ModulationSymbolAxisGenerator(const ModType &modType);
double ModTypeToScale(const ModType &modType);

class Detector {
 public:
  Detector(const ModType &mcs) {
    m_mcs = mcs;
    ModulationGridGenerator(mcs, m_iAxis, m_qAxis);
  }

  std::complex<double> detect(const std::complex<double> &inputSymbol) const;

 private:
  std::vector<double> m_iAxis;
  std::vector<double> m_qAxis;
  ModType m_mcs;

  void ModulationGridGenerator(const ModType &modType,
                               std::vector<double> &iAxis,
                               std::vector<double> &qAxis) {
    iAxis = ModulationSymbolAxisGenerator(modType);
    if (modType == ModType::MOD_BPSK) {
      qAxis = {0};
    } else {
      qAxis = iAxis;
    }
  }

  std::vector<double> ModulationSymbolAxisGenerator(const ModType &modType) {
    // MOD_PI2_BPSK, MOD_BPSK, MOD_QPSK, MOD_16QAM, MOD_64QAM, MOD_256QAM
    double scale = ModTypeToScale(modType);
    int numAxisSymbols(1);
    double maxValue(1);

    switch (modType) {
      case (ModType::MOD_BPSK):
        numAxisSymbols = 2;
        maxValue = 1.0 * scale;
        break;
      case (ModType::MOD_QPSK):
        numAxisSymbols = 2;
        maxValue = 1.0 * scale;
        break;
      case (ModType::MOD_16QAM):
        numAxisSymbols = 4;
        maxValue = 3.0 * scale;
        break;
      case (ModType::MOD_64QAM):
        numAxisSymbols = 8;
        maxValue = 7.0 * scale;
        break;
      case (ModType::MOD_256QAM):
        numAxisSymbols = 16;
        maxValue = 15.0 * scale;
        break;
      default:

        break;
    }

    std::vector<double> axisValues;
    double spacing = (2.0 * maxValue) / (numAxisSymbols - 1);

    for (int i = 0; i < numAxisSymbols; ++i) {
      axisValues.push_back(-maxValue + spacing * i);
    }

    return (axisValues);
  }
};

class TimingCorrector {
 public:
  void MeasureTimingError(const DectFrameConfig &frame,
                          const std::vector<complex_vec> &subcarrierList);
  void CorrectTimingError(const DectFrameConfig &frame,
                          std::vector<complex_vec> &subcarrierList) const;
  double GetAveragePhaseSlope() const;

 private:
  std::vector<double> m_phaseSlope;
  double m_slopeOfSlopes = 0.0;

  double measurePhaseSlope(unsigned symbolNum, const DectFrameConfig &frame,
                           const complex_vec &subcarriers);

  bool initialized = false;
};

class Timer {
 public:
  void StartTime();
  void GetTimer(std::string tag);
  double StopTimer();
  void PrintTimes();

 private:
  std::vector<std::pair<std::string, double>> m_times;
  LTXC::Cosmos::CpuTickTime m_ticker;
};

};  // namespace dect

}  // namespace APPS
}  // namespace UTL
