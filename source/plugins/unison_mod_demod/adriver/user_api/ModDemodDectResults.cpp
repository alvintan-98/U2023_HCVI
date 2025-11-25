// Copyright 2022 Cohu

#include "UTL_ModDemodDectResults.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "UTL_ModDemodPowerSpectrum.h"
#include "BufferedData.h"
#include "CalcManager.h"
#include "ModDemodDectResultsImpl.h"
#include "dev/UnisonErrors.h"

namespace UTL {
namespace APPS {

DectResults::DectResults(const StringS& SetupName, const PinM& MeasurePin)
    : BaseResults(std::move(std::unique_ptr<DectResultsImpl>(
          new DectResultsImpl(SetupName, MeasurePin)))) {}

DectResults::~DectResults() {}

auto DectResults::result() -> DectResultsImpl* {
  return static_cast<DectResultsImpl*>(BaseResults::result());
}

auto DectResults::result() const -> DectResultsImpl const* {
  return static_cast<DectResultsImpl const*>(BaseResults::result());
}



// Return the EVM of the symbols in dB.
FloatM DectResults::DemodGetRmsEvm() const 
{
  return result()->GetEvm(DectExec::Dect_RMS_EVM_PCT);
}

FloatM DectResults::DemodGetRmsEvmDb() const 
{
  return result()->GetEvm(DectExec::Dect_RMS_EVM_DB);
}

FloatM DectResults::DemodGetPilotEvm() const 
{
    return result()->GetEvm(DectExec::Dect_PILOT_EVM_PCT);
}

FloatM DectResults::DemodGetPilotEvmDb() const 
{
  return result()->GetEvm(DectExec::Dect_PILOT_EVM_DB);
}

FloatM DectResults::DemodGetTotalEvm() const 
{
    return result()->GetEvm(DectExec::Dect_TOTAL_EVM_PCT);
}

FloatM DectResults::DemodGetTotalEvmDb() const 
{
  return result()->GetEvm(DectExec::Dect_TOTAL_EVM_DB);
}

FloatM DectResults::DemodGetFrequencyError() const {
  FloatM res = 999.99;
  if (!result()->setup()->GetDemodStatus()) return res;
  BoolS timedOut =
      result()->WaitForResults(result()->setup()->DataTimeout());

  if (timedOut) {
    UTL_ReportError(
        UTL_ERR_GENERIC_WARNING,
        "DectResults::GetEvm()->ERROR->Timeout while reading results. Attempt "
        "to read results before calculation has finished!",
        result()->setup()->CapturePin(), NO_SITES,
        StringS((result()->setup()->CalcName()).c_str()), __FILE__, __LINE__);
    return res;
  }

  if (result()->setup()->IsWrongDeviceId()) {
    return res;
  }

  std::string rname = result()->setup()->GetEvmResultsBuffName();

  FloatM1D datas;
  DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(), datas);

  res = datas[DectExec::Dect_FREQ_ERR];

  return (res);
}

FloatM1D DectResults::DemodGetMeasuredTimeDomain() const {
  FloatM1D tempArray;
  // get the name of the buffer we need to read data from
  std::string rname = result()->setup()->CaptureName();
  // retrieve the data from the buffer and save the size

  if (!result()->setup()->GetDemodStatus()) return tempArray;

  UnsignedM resultSize(DATABUFF.WaitForData(
      StringS(rname.c_str()), result()->setup()->CapturePin(),
      result()->setup()->DataTimeout()));  // result()->setup()->DataTimeout());
                                           // result()->setup()->DataTimeout() is
                                           // 1ms defult
  if (resultSize.AnyEqual(0)) {
    UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                    "DectResults::GetDemodMeasuredArrayResult()->ERROR->"
                    "Timeout while reading results. Attempt to read results "
                    "before calculation has finished!",
                    result()->setup()->CapturePin(), NO_SITES,
                    StringS((result()->setup()->CalcName()).c_str()), __FILE__,
                    __LINE__);
    return tempArray;
  }

  if (result()->setup()->IsWrongDeviceId()) {
    return tempArray;
  }

  // write the data from the buffer to the array
  DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(),
                tempArray);

  // std::cout<<"DectResults::GetDemodMeasuredArrayResult msr size: "
  // <<tempArray.GetSize()<<std::endl;

  return (tempArray);
}

FloatM1D DectResults::DemodGetConstellation() const {
  FloatM1D tempArray;
  // get the name of the buffer we need to read data from
  std::string rname = result()->setup()->GetConstellationResultBuffName();
  // retrieve the data from the buffer and save the size

  if (!result()->setup()->GetDemodStatus()) return (tempArray);

  UnsignedM resultSize(DATABUFF.WaitForData(StringS(rname.c_str()),
                                            result()->setup()->CapturePin(),
                                            result()->setup()->DataTimeout()));
  if (resultSize.AnyEqual(0)) {
    UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                    "DectResults::GetDemodConstellationResult()->ERROR->"
                    "Timeout while reading results. Attempt to read results "
                    "before calculation has finished!",
                    result()->setup()->CapturePin(), NO_SITES,
                    StringS((result()->setup()->CalcName()).c_str()), __FILE__,
                    __LINE__);
    return tempArray;
  }

  if (result()->setup()->IsWrongDeviceId()) {
    return tempArray;
  }

  DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(),
                tempArray);

  //    std::cout<<"Nr5gResults::GetDemodConstellationResult Constellation size:
  //    " <<tempArray.GetSize()<<std::endl;

  return (tempArray);
}

FloatM1D DectResults::DemodGetPilotConstellation() const {
  FloatM1D tempArray;
  // get the name of the buffer we need to read data from
  std::string rname = result()->setup()->GetPilotConstellationBuffName();
  // retrieve the data from the buffer and save the size

  if (!result()->setup()->GetDemodStatus()) return (tempArray);

  UnsignedM resultSize(DATABUFF.WaitForData(StringS(rname.c_str()),
                                            result()->setup()->CapturePin(),
                                            result()->setup()->DataTimeout()));
  if (resultSize.AnyEqual(0)) {
    UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                    "DectResults::GetDemodPilotConstellationResult()->ERROR->"
                    "Timeout while reading results. Attempt to read results "
                    "before calculation has finished!",
                    result()->setup()->CapturePin(), NO_SITES,
                    StringS((result()->setup()->CalcName()).c_str()), __FILE__,
                    __LINE__);
    return tempArray;
  }

  if (result()->setup()->IsWrongDeviceId()) {
    return tempArray;
  }

  DATABUFF.Read(StringS(rname.c_str()), result()->setup()->CapturePin(),
                tempArray);


  return (tempArray);
}

void DectResults::Print() const { std::cout << *this; }

std::ostream& operator<<(std::ostream& os, const DectResults& DectEvmResult) {
  os << "######### BEGIN: Dect EVM results: #########" << std::endl;
  os << "Dect Calc name       : " << DectEvmResult.result()->setup()->CalcName()
     << std::endl;
  os << "Dect PIN             : "
     << DectEvmResult.result()->setup()->CapturePin() << std::endl;
  os << "#########   END: Dect EVM results: #########" << std::endl;
  return os;
}

void DectResults::Plot(const StringS& optionalPlotID) {
  // IF the DEMODULATOR exit status is not DEMOD_OK error out. This will test
  // for enableDemod.
  if (!result()->setup()->GetDemodStatus()) return;

  StringS workspaceName;
  char buff[1000];

  if (optionalPlotID != "") {
    workspaceName = optionalPlotID + "Dect DEMOD";
  } else {
    workspaceName =
        "Dect DEMOD " + StringS(result()->setup()->CalcName().c_str());
    //        workspaceName = "Dect DEMOD" +
    //        StringS(result()->setup()->CalcName().c_str());
  }

  FloatM1D envelope;
  FloatM1D timeDomain;
  IntM sizeTimeDomain;
  FloatM1D freqdomainshift;
  //    FloatM1D    timex(timeDomain);
  FloatS sampleRate = result()->setup()->SampleRate();
  RfPowerSpectrum spectrum;

  timeDomain = DemodGetMeasuredTimeDomain();
  sizeTimeDomain = timeDomain.GetSize();
  if (sizeTimeDomain.AnyEqual(0)) {
    envelope.SetValue(0, 0);
    envelope.SetValue(1, 0);
    envelope.SetValue(2, 0);
    envelope.SetValue(3, 0);
    freqdomainshift.SetValue(0, 0);
    freqdomainshift.SetValue(1, 0);
    freqdomainshift.SetValue(2, 0);
    freqdomainshift.SetValue(3, 0);
  } else {
    MD_MATH.Envelope(timeDomain, envelope);
    envelope += 1e-19;
    envelope = MATH.Log(envelope) * 20.0;
    // making the spectrum
    spectrum.CreateFromCplxTime(timeDomain, sampleRate, 10e3, 0.0);
    freqdomainshift = spectrum.GetPowerSpectrumArray();
    freqdomainshift =
        CONV.VoltsTodBm(MATH.Sqrt(freqdomainshift / 2.0) + 1e-20, 50.0);
  }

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

  // Data EVM (rms)
  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">DATA RMS EVM (%)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
             DemodGetRmsEvm()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">DATA RMS EVM (dB)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
             DemodGetRmsEvmDb()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">PILOT RMS EVM (%)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
             DemodGetPilotEvm()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">PILOT RMS EVM (dB)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
             DemodGetPilotEvmDb()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">TOTAL RMS EVM (%)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
             DemodGetTotalEvm()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  htmlText +=
      "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">TOTAL RMS EVM (dB)</td>";
  for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
    snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.2f</td>",
             DemodGetTotalEvmDb()[*iter].GetScalarValue());
    htmlText += buff;
  }
  htmlText += "</tr></font>";

  htmlText += "</tr>";
  htmlText += "</font></tbody></table></body></html>";

  // Plot
  VSAPlotter::PLOT.SetGlobalBackgroundColor(16);  // Black
  VSAPlotter::PlotConfiguration pconfig;

  // Constellation plot
  pconfig = VSAPlotter::PLOT.GetConfigConstellation();
  pconfig.plotconfig.Title = "";
  pconfig.plotconfig.SubTitle = "";
  pconfig.dataconfig.Type = PAIRS_PLUSES_PLOT;
  if (result()->setup()->GetEnableConstellation()) {
    VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellation",
                              DemodGetConstellation(), 0, 0, 20, 50, pconfig);
    
    VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "pilot constellation",
                              DemodGetPilotConstellation(), 0, 0, 20, 50, pconfig);
  } else {
    pconfig.plotconfig.Title =
        "Constellation must be enabled in DectCalc for display";
    pconfig.plotconfig.SubTitle = "Constellation Disabled";
    FloatM1D const_Arry_temp(2);
    VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellation",
                              const_Arry_temp, 0, 0, 20, 50, pconfig);
  }

  pconfig = VSAPlotter::PLOT.GetConfigLine();
  pconfig.yaxisconfig.Label = "dB";
  pconfig.xaxisconfig.Label = "Sample";
  VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope Measured", "envelope",
                              envelope, 0, 50, 100, 50, pconfig);

  // plot bar over time domain section that was actually used for analysis
  UnsignedM offset = result()->setup()->BufferOffset();  // complex
  UnsignedM calcSamples =
      result()->setup()->DemodGetExpectedNumComplexSamples();  // complex
  FloatM peakValue = MATH.Max(envelope);
  FloatM1D analyzedSamples(envelope.GetSize(), NAN);

  analyzedSamples.Slice(offset, offset + calcSamples - 1) =
      peakValue + MATH.Abs(peakValue * 0.2);
  VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope Measured",
                              "Samples Analyzed", analyzedSamples, 0, 50, 46,
                              50, pconfig);

  // plotting the spectrum
  pconfig = VSAPlotter::PLOT.GetConfigLine();
  pconfig.yaxisconfig.Label = "dBc";
  pconfig.xaxisconfig.Label = "Bin";
  VSAPlotter::PLOT.LockedLine(workspaceName, "Frequency Domain", "freq domain",
                              freqdomainshift, 21, 0, 25, 50, pconfig);

  VSAPlotter::PLOT.LockedHTML(workspaceName, "Results", htmlText, 47, 0, 52,
                              50);
}
}  // namespace APPS
}  // namespace UTL
