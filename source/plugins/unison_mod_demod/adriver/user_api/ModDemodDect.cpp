// Copyright 2022 Cohu

#include "UTL_ModDemodDect.h"
#include "UTL_ModDemodPlotter.h"
#include "dect.h"
#include "dev/UnisonErrors.h"

namespace UTL {
namespace APPS {

ModDemodDect DECT;

class DectConfig::DectConfigImpl {
 public:
  DectConfigImpl()
      : FourierScaleFactor(BETA_1),
        SubcarrierScaleFactor(MU_1),
        Mcs(MCS_0),
        equalizerTraining(ALL_SYMBOLS),
        enableCfoCorrection(false),
        phaseTracking(true),
        magTracking(true),
        stfCoverSequence(true),
        dbg(0) {}

  DectFourierScaleFactor FourierScaleFactor;
  DectSubcarrierScaleFactor SubcarrierScaleFactor;
  DectEqualizationType equalizerTraining;
  DectMcs Mcs;
  BoolS enableCfoCorrection;
  BoolS phaseTracking;
  BoolS magTracking;
  IntS dbg;
  BoolS stfCoverSequence;
};

DectConfig::DectConfig()
    : m_impl(std::unique_ptr<DectConfigImpl>(new DectConfigImpl)) {}

DectConfig::~DectConfig() {}

DectConfig::DectConfig(const DectConfig &other)
    : m_impl(
          std::unique_ptr<DectConfigImpl>(new DectConfigImpl(*other.m_impl))) {}

DectConfig::DectConfig(DectConfig &&other) noexcept
    : m_impl(std::move(other.m_impl)) {}

DectConfig &DectConfig::operator=(const DectConfig &other) {
  m_impl.reset(new DectConfigImpl(*other.m_impl));
  return *this;
}

DectConfig &DectConfig::operator=(DectConfig &&other) noexcept {
  m_impl = std::move(other.m_impl);
  return *this;
}

void DectConfig::SignalSetFourierScaleFactor(
    const DectFourierScaleFactor &scaleFactor) {
  m_impl->FourierScaleFactor = scaleFactor;
}

void DectConfig::SignalSetSubcarrierScaleFactor(
    const DectSubcarrierScaleFactor &scaleFactor) {
  m_impl->SubcarrierScaleFactor = scaleFactor;
}

void DectConfig::SignalSetMcs(const DectMcs &Mcs) { m_impl->Mcs = Mcs; }

void DectConfig::DemodSetEqualizer(const DectEqualizationType &equalizer) {
  m_impl->equalizerTraining = equalizer;
}

void DectConfig::DemodEnableFrequencyCorrection(const BoolS &enable) {
  m_impl->enableCfoCorrection = enable;
}

void DectConfig::DemodEnablePhaseTracking(const BoolS &enable) {
  m_impl->phaseTracking = enable;
}

void DectConfig::DemodEnableMagTracking(const BoolS &enable) {
  m_impl->magTracking = enable;
}

void DectConfig::DemodEnableDbg(const IntS value) { m_impl->dbg = value; }

DectFourierScaleFactor DectConfig::SignalGetFourierScaleFactor() const {
  return m_impl->FourierScaleFactor;
}

DectSubcarrierScaleFactor DectConfig::SignalGetSubcarrierScaleFactor() const {
  return m_impl->SubcarrierScaleFactor;
}

DectMcs DectConfig::SignalGetMcs() const { return m_impl->Mcs; }

BoolS DectConfig::DemodIsFrequencyCorrectionEnabled() const {
  return m_impl->enableCfoCorrection;
}

BoolS DectConfig::DemodIsPhaseTrackingEnabled() const {
  return m_impl->phaseTracking;
}

BoolS DectConfig::DemodIsMagTrackingEnabled() const {
  return m_impl->magTracking;
}

DectEqualizationType DectConfig::DemodGetEqualizer() const {
  return m_impl->equalizerTraining;
}

IntS DectConfig::GetDebugValue() const { return m_impl->dbg;  }

void DectConfig::SignalSetStfCoverSequence(const BoolS &enable){m_impl->stfCoverSequence=enable;};

BoolS DectConfig::SignalGetStfCoverSequence() const{return m_impl->stfCoverSequence;};

class DectEvmData::DectEvmDataImpl {
 public:
  DectEvmDataImpl()
      : evm(999), evmDb(999), frequencyError(0), constellation() {}

  FloatM evm;
  FloatM evmDb;
  FloatM frequencyError;
  FloatM1D constellation;
  FloatM1D pilotConstellation;
  FloatM pilotEvm;
  FloatM pilotEvmDb;
  FloatM totalEvm;
  FloatM totalEvmDb;
};

DectEvmData::DectEvmData()
    : m_impl(std::unique_ptr<DectEvmDataImpl>(new DectEvmDataImpl)) {}

DectEvmData::~DectEvmData() {}

DectEvmData::DectEvmData(const DectEvmData &other)
    : m_impl(std::unique_ptr<DectEvmDataImpl>(
          new DectEvmDataImpl(*other.m_impl))) {}

DectEvmData::DectEvmData(DectEvmData &&other) noexcept
    : m_impl(std::move(other.m_impl)) {}

DectEvmData &DectEvmData::operator=(const DectEvmData &other) {
  m_impl.reset(new DectEvmDataImpl(*other.m_impl));
  return *this;
}

DectEvmData &DectEvmData::operator=(DectEvmData &&other) noexcept {
  m_impl = std::move(other.m_impl);
  return *this;
}

void DectEvmData::DemodSetRmsEvm(const FloatM &value) { m_impl->evm = value; }

void DectEvmData::DemodSetRmsEvmDb(const FloatM &value) { m_impl->evmDb = value; }

void DectEvmData::DemodSetFrequencyError(const FloatM &value) {
  m_impl->frequencyError = value;
}

void DectEvmData::DemodSetConstellation(const FloatM1D &value) {
  m_impl->constellation = value;
}


void DectEvmData::DemodSetPilotEvm(const FloatM &value)
{
    m_impl->pilotEvm = value;
}


void DectEvmData::DemodSetPilotEvmDb(const FloatM &value)
{
    m_impl->pilotEvmDb = value;
}

//! Return the EVM of the symbols in percent.
FloatM DectEvmData::DemodGetRmsEvm() const { return m_impl->evm; }

//! Return the EVM of the symbols in dB
FloatM DectEvmData::DemodGetRmsEvmDb() const { return m_impl->evmDb; }

//! Return the carrier frequency error in Hz
FloatM DectEvmData::DemodGetFrequencyError() const {
  return m_impl->frequencyError;
}

FloatM1D DectEvmData::DemodGetConstellation() const {
  return m_impl->constellation;
}

void DectEvmData::DemodSetPilotConstellation(const FloatM1D &value) {
  m_impl->pilotConstellation = value;
}

FloatM1D DectEvmData::DemodGetPilotConstellation() const {
  return m_impl->pilotConstellation;
}


FloatM DectEvmData::DemodGetPilotEvm() const
{
    return m_impl->pilotEvm;
}


FloatM DectEvmData::DemodGetPilotEvmDb() const
{
    return m_impl->pilotEvmDb;
}

void DectEvmData::DemodSetTotalEvm(const FloatM &value)
{
    m_impl->totalEvm = value;
}


void DectEvmData::DemodSetTotalEvmDb(const FloatM &value)
{
    m_impl->totalEvmDb = value;
}

FloatM DectEvmData::DemodGetTotalEvm() const
{
    return m_impl->totalEvm ;
}

FloatM DectEvmData::DemodGetTotalEvmDb() const
{
    return m_impl->totalEvmDb;
}

ModDemodDect::ModDemodDect() {}
ModDemodDect::~ModDemodDect() {}

void PrintMcs(const DectMcs &mcs)
{
  switch(mcs)
  {
    case (MCS_0):
      std::cout << "MCS_0";
      break;
    case (MCS_1):
      std::cout << "MCS_1";
      break;
    case (MCS_2):
      std::cout << "MCS_2";
      break;
    case (MCS_3):
      std::cout << "MCS_3";
      break;
    case (MCS_4):
      std::cout << "MCS_4";
      break;
    case (MCS_5):
      std::cout << "MCS_5";
      break;
    case (MCS_6):
      std::cout << "MCS_6";
      break;
    case (MCS_7):
      std::cout << "MCS_7";
      break;
    case (MCS_8):
      std::cout << "MCS_8";
      break;
    default:
      std::cout << "unknown";
      break;
  }
}

IntS ModDemodDect::Evm(const FloatM1D &measArray, const DectTrigger &TRIGGER,
                       const FloatS &sampleRate, const DectConfig &config,
                       DectEvmData &results, const BoolS &enablePlots,
                       const StringS &plotTag) {
  using namespace dect;
  unsigned dftFactor = 1;
  unsigned scFactor = 1;
  EqualizerTraining training = EqualizerTraining::STF;
  ModType mcs = ModType::MOD_16QAM;
  bool freeRun = (TRIGGER == DECT_FREE_RUN) ? true : false;

  switch (config.SignalGetFourierScaleFactor()) {
    case BETA_1:
      dftFactor = 1;
      break;

    case BETA_2:
      dftFactor = 2;
      break;

    case BETA_4:
      dftFactor = 3;
      break;

    case BETA_8:
      dftFactor = 4;
      break;

    case BETA_12:
      dftFactor = 5;
      break;

    case BETA_16:
      dftFactor = 6;
      break;

    default:
      dftFactor = 1;
      break;
  }

  switch (config.SignalGetSubcarrierScaleFactor()) {
    case MU_1:
      scFactor = 1;
      break;

    case MU_2:
      scFactor = 2;
      break;

    case MU_4:
      scFactor = 3;
      break;

    case MU_8:
      scFactor = 4;
      break;

    default:
      scFactor = 1;
      break;
  }
  switch (config.SignalGetMcs()) {
    case (MCS_0):
      mcs = ModType::MOD_BPSK_PI;
      break;
    case (MCS_1):
      mcs = ModType::MOD_QPSK;
      break;
    case (MCS_2):
      mcs = ModType::MOD_QPSK;
      break;
    case (MCS_3):
      mcs = ModType::MOD_16QAM;
      break;
    case (MCS_4):
      mcs = ModType::MOD_16QAM;
      break;
    case (MCS_5):
      mcs = ModType::MOD_64QAM;
      break;
    case (MCS_6):
      mcs = ModType::MOD_64QAM;
      break;
    case (MCS_7):
      mcs = ModType::MOD_64QAM;
      break;
    case (MCS_8):
      mcs = ModType::MOD_256QAM;
      break;
    default:
      mcs = ModType::MOD_BPSK;
      break;
  }

  training = convert(config.DemodGetEqualizer());

  if (measArray.GetSize() % 2 != 0) {
    std::cout << "Error only complex data is supported" << std::endl;
    return 0;
  }
  unsigned msrSize = measArray.GetSize();

  double goodRate = dect::GetValidSampleRate(sampleRate, dftFactor, scFactor);
  if (goodRate != sampleRate) {
    UTL_ErrorValueList errInfo = {{"Requested Rate", FloatS(sampleRate)},
                                  {"Closest Good Rate", FloatS(goodRate)}};
    UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                    "Dect Demod Error: Not a valid Sample Rate", NO_SITES,
                    errInfo, __FILE__, __LINE__);
  }

  // Todo: work to support other config options
  if (dftFactor != 1 || scFactor != 1) {
    UTL_ErrorValueList errInfo = {{"Dft Factor", FloatS(dftFactor)},
                                  {"Subcarrier Factor", FloatS(scFactor)}};
    UTL_ReportError(
        UTL_ERR_GENERIC_WARNING,
        "Dect Demod Error: Signal configuration not supported at this time",
        NO_SITES, errInfo, __FILE__, __LINE__);
  }

  if ((config.GetDebugValue() & int(1))) {
    std::cout << "///////////////////// Dect Demod Params ///////////////////"
              << std::endl;
    std::cout << "MCS = ";
    PrintMcs(config.SignalGetMcs());
    std::cout << std::endl;
    std::cout << "Fourier Scale = " << dftFactor << std::endl;
    std::cout << "Subcarrier Scale = " << scFactor << std::endl;
    std::cout << "Equalization = " << static_cast<int>(training) << std::endl;
  }

  unsigned maxConstellationSize = 0;
  unsigned maxPilotConstellationSize = 0;

  int NumSites = ActiveSites.GetNumSites();
  std::vector<std::unique_ptr<Demodulator>> dectDemods;
  int sitecount = 0;
  SiteIter si;

  FloatM evm;
  FloatM evmDb;
  FloatM pilotEvm;
  FloatM pilotEvmDb;
  FloatM totalEvm;
  FloatM totalEvmDb;
  FloatM frequencyError;
  FloatM1D constellation;
  FloatM1D pilotConstellation;

  for (si = ActiveSites.Begin(), sitecount = 0; !si.End(); ++si, ++sitecount) {
    dectDemods.push_back(std::unique_ptr<Demodulator>(new Demodulator));

    const double *start;
    const double *end;
    measArray[*si].GetPointers(start, end);

    const_complex_span bufferView(
        reinterpret_cast<const std::complex<double> *>(start), msrSize / 2);

    dectDemods[sitecount]->SetDftScaleFactor(dftFactor);
    // dectDemods[sitecount]->SetNumSymbols(config.NumSlots*10); //todo check if
    // every config is 10 symbols per slot
    dectDemods[sitecount]->SetSampleRate(sampleRate);
    dectDemods[sitecount]->SetSubCarrierScaleFactor(scFactor);
    dectDemods[sitecount]->SetMcs(mcs);
    dectDemods[sitecount]->SetEqualization(training);
    dectDemods[sitecount]->EnableFreqCorrection(config.DemodIsFrequencyCorrectionEnabled());
    dectDemods[sitecount]->EnableFreeRun(freeRun);
    dectDemods[sitecount]->EnablePhaseTracking(config.DemodIsPhaseTrackingEnabled());
    dectDemods[sitecount]->EnableMagTracking(config.DemodIsMagTrackingEnabled());
    dectDemods[sitecount]->SetDebug(config.GetDebugValue());
    dectDemods[sitecount]->SetStfCoverSequence(config.SignalGetStfCoverSequence());

    dectDemods[sitecount]->Demodulate(bufferView);

    evm[*si] = dectDemods[sitecount]->GetEvmPercent();
    evmDb[*si] = dectDemods[sitecount]->GetEvmDb();
    pilotEvm[*si] = dectDemods[sitecount]->GetPilotEvmPercent();
    pilotEvmDb[*si] = dectDemods[sitecount]->GetPilotEvmDb();
    totalEvm[*si] = dectDemods[sitecount]->GetTotalEvmPercent();
    totalEvmDb[*si] = dectDemods[sitecount]->GetTotalEvmDb();
    frequencyError[*si] = dectDemods[sitecount]->GetFrequencyError();

    // all size should have same size constellation
    // but we will do this just in case
    auto constellationSize = dectDemods[sitecount]->GetConstellationSize();
    if (constellationSize > maxConstellationSize) {
      maxConstellationSize = constellationSize;
    }

    auto pilotConstellationSize = dectDemods[sitecount]->GetPilotConstellationSize();
    if (pilotConstellationSize > maxPilotConstellationSize) {
      maxPilotConstellationSize = pilotConstellationSize;
    }
  }
  // X2 constellationSize is complex
  constellation.Resize(maxConstellationSize * 2);

  for (si = ActiveSites.Begin(), sitecount = 0; !si.End(); ++si, ++sitecount) {
    double *start;
    double *end;
    constellation[*si].GetPointers(start, end);

    complex_span constellationView(
        reinterpret_cast<std::complex<double> *>(start), maxConstellationSize);
    dectDemods[sitecount]->CopyConstellation(constellationView);
  }

  pilotConstellation.Resize(maxPilotConstellationSize * 2);
  for (si = ActiveSites.Begin(), sitecount = 0; !si.End(); ++si, ++sitecount) {
    double *start;
    double *end;
    pilotConstellation[*si].GetPointers(start, end);

    complex_span constellationView(
        reinterpret_cast<std::complex<double> *>(start), maxPilotConstellationSize);
    dectDemods[sitecount]->CopyDrsConstellation(constellationView);
  }
  results.DemodSetRmsEvm(evm);
  results.DemodSetRmsEvmDb(evmDb);
  results.DemodSetPilotEvm(pilotEvm);
  results.DemodSetPilotEvmDb(pilotEvmDb);
  results.DemodSetTotalEvm(totalEvm);
  results.DemodSetTotalEvmDb(totalEvmDb);
  results.DemodSetFrequencyError(frequencyError);
  results.DemodSetConstellation(constellation);
  results.DemodSetPilotConstellation(pilotConstellation);

  if (enablePlots) {
    PlotDemod(results, measArray, sampleRate, plotTag);
  }

  return 0;
}

void ModDemodDect::PlotDemod(const DectEvmData &data,
                             const FloatM1D &timeDomain,
                             const FloatS &sampleRate,
                             const StringS &optionalPlotID) {
  StringS workspaceName;
  char buff[1000];

  if (optionalPlotID != "") {
    workspaceName = optionalPlotID + "DECT DEMOD";
  } else {
    workspaceName = "DECT DEMOD";
  }

  FloatM1D envelope;
  MD_MATH.Envelope(timeDomain, envelope);
  envelope += 1e-19;
  envelope = MATH.Log(envelope) * 20.0;

  FloatM1D freqdomainshift;
  FloatM1D timex(timeDomain);
  RfPowerSpectrum spectrum;
  spectrum.CreateFromCplxTime(timex, sampleRate, 10e3, 0.0);

  freqdomainshift = spectrum.GetPowerSpectrumArray();
  freqdomainshift = CONV.VoltsTodBm(MATH.Sqrt(freqdomainshift / 2.0), 50.0);

  /*
   *  Create HTML text for the numerical display
   */
  StringS htmlText;

  htmlText = "<html><head></head><body bgcolor=\"black\"><p>&nbsp;</p>";
  htmlText +=
      "<table border=\"0\" cellspacing=\"2\" cellpadding=\"2\" "
      "align=\"left\"><caption>Summary</caption>";

  // Site column text
  htmlText += "<tbody><tr><td>&nbsp;</td><font color=\"yellow\">";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff),
             "<td nowrap=\"nowrap\">Site %d&nbsp;&nbsp;&nbsp;&nbsp;</td>",
             iter.GetValue());
    htmlText += buff;
  }
  htmlText += "</font></tr>";

  // EVM (rms)
  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">RMS EVM (%)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
             data.DemodGetRmsEvm()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  // Data EVM (rms)
  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">RMS EVM (dB)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
             data.DemodGetRmsEvmDb()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">PILOT RMS EVM (%)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
             data.DemodGetPilotEvm()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">PILOT RMS EVM (dB)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
             data.DemodGetPilotEvmDb()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">TOTAL RMS EVM (%)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
             data.DemodGetTotalEvm()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">TOTAL RMS EVM (dB)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
             data.DemodGetTotalEvmDb()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  // Freq Error
  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Freq Error (Hz)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    if (data.DemodGetFrequencyError()[*iter] == 99999.9)
      snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">N/A</td>");
    else
      snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
               data.DemodGetFrequencyError()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  // Dummy spacer
  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">------------</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">-----</td>");
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  htmlText += "</tr>";
  htmlText += "</font></tbody></table></body></html>";

  // Plot
  VSAPlotter::PLOT.SetGlobalBackgroundColor(16);  // Black

  VSAPlotter::PlotConfiguration pconfig =
      VSAPlotter::PLOT.GetConfigConstellation();
  pconfig.plotconfig.Title = "";
  pconfig.plotconfig.SubTitle = "";
  pconfig.dataconfig.Type = PAIRS_PLUSES_PLOT;
  VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellation",
                            data.DemodGetConstellation(), 0, 0, 20, 50,
                            pconfig);

  VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "pilot constellation",
                            data.DemodGetPilotConstellation(), 0, 0, 20, 50,
                            pconfig);

  pconfig = VSAPlotter::PLOT.GetConfigLine();
  pconfig.yaxisconfig.Label = "dBc";
  pconfig.xaxisconfig.Label = "Bin";

  VSAPlotter::PLOT.LockedLine(workspaceName, "Frequency Domain", "freq domain",
                              freqdomainshift, 21, 0, 25, 50, pconfig);

  pconfig.yaxisconfig.Label = "dB";
  pconfig.xaxisconfig.Label = "Sample";

  VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope Measured", "envelope",
                              envelope, 0, 50, 100, 50, pconfig);

  VSAPlotter::PLOT.LockedHTML(workspaceName, "Results", htmlText, 47, 0, 52,
                              50);
}
}  // namespace APPS
}  // namespace UTL
