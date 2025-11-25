// Copyright 2022 Cohu

#include <string>

#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "UTL_ModDemodPowerSpectrum.h"
#include "UTL_ModDemodWaveform.h"
#include "UTL_ModDemodRfWaveformInfo.h"
#include "WaveformSupport.h"
#include "dev/UnisonErrors.h"

namespace UTL
{
    namespace APPS
    {
        namespace RfModulation
        {
            class RfWaveformInfo::RfWaveformInfoImpl
            {
            public:
                explicit RfWaveformInfoImpl(const StringS &waveId) : m_waveId(waveId) {}

                // Use this to access the specific get functions for this class
                BasicInfo *getInfoPtr() { return static_cast<BasicInfo *>(waveHandle()->GetBasicInfo()); }

                WaveConfig* waveHandle() { return GetDefaultWaveLibrary().GetConfig(static_cast<std::string>(m_waveId)); }

                StringS m_waveId;
            };

            RfWaveformInfo::RfWaveformInfo(const StringS &waveId)
                : m_info(std::unique_ptr<RfWaveformInfoImpl>(new RfWaveformInfoImpl(waveId)))
            {
            }



            RfWaveformInfo::~RfWaveformInfo() = default;

            RfWaveformInfo::RfWaveformInfo(RfWaveformInfo &&other) noexcept = default;
            RfWaveformInfo &RfWaveformInfo::operator=(RfWaveformInfo &&other) noexcept = default;

            void RfWaveformInfo::LoadWaveform(const StringS &filepath)
            {
                GetDefaultWaveLibrary().LoadConfig(static_cast<std::string>(m_info->m_waveId),
                                                   static_cast<std::string>(filepath));

                if (!m_info->waveHandle())
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::unable to load wave. Check input file", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                }
            }

            StringS RfWaveformInfo::GetWaveId() const { return m_info->m_waveId; }

            InfoType RfWaveformInfo::GetWaveformInfo(const UnsignedS &CarrierNum) const
            {
                if (!m_info->waveHandle())
                {          
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::No waveform exists", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                        
                    return InfoType::UNKNOWN;
                }

                unsigned carriers = m_info->waveHandle()->GetNumCarriers();
                if (carriers == 0)
                {
                    return InfoType::BASIC;
                }

                if (carriers < CarrierNum + 1)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Carrier Index is out of bounds. Check number of carriers in waveform", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);

                    return InfoType::BASIC;
                }

                return m_info->waveHandle()->GetType(static_cast<unsigned>(CarrierNum));
            }

            InfoType RfWaveformInfo::GetWaveformInfo() const
            {
                return GetWaveformInfo(0);
            }

            UnsignedS RfWaveformInfo::GetNumCarriers() const
            {
                if (!m_info->waveHandle())
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::No waveform exists", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                        
                    return 0;
                }

                unsigned carriers = m_info->waveHandle()->GetNumCarriers();
                if (carriers == 0)
                {
                    return 1;
                }

                return carriers;
            }
            
            BoolS RfWaveformInfo::IsWaveformLoaded() const
            {
                if (!m_info->waveHandle())
                    return false;

                return  true;
            }

            FloatS RfWaveformInfo::GetSampleRate() const
            {

                if (!m_info->waveHandle())
                {
                    return 0.0; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }

                return infoPtr->GetBasebandSampleRate();
            }

            FloatM1D RfWaveformInfo::GetIArray() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatS1D(0.0); // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatS1D(0.0);
                }

                return infoPtr->GetIArray();
            }

            FloatM1D RfWaveformInfo::GetQArray() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatS1D(0.0); // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatS1D(0.0);
                }

                return infoPtr->GetQArray();
            }

            FloatM RfWaveformInfo::GetBandwidth() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }
                return infoPtr->GetBasebandBandwidth();
            }

            FloatM RfWaveformInfo::GetCentroid() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }
                return infoPtr->GetCentroid();
            }

            FloatM RfWaveformInfo::GetAwgChannelBandwidth() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }
                return infoPtr->GetSingleChannelBandwidth();
            }

            UnsignedS RfWaveformInfo::GetSamples() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }
                return infoPtr->GetBasebandSamples();
            }

            FloatM RfWaveformInfo::GetPeakToAverage() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }
                return infoPtr->GetPeakToAverage();
            }

            FloatM RfWaveformInfo::GetPeriod() const
            {
                if (!m_info->waveHandle())
                {
                    return 0.0; // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return 0.0;
                }
                return infoPtr->GetPeriod();
            }

            UnsignedM1D RfWaveformInfo::GetBurstStartMarker() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0); // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }
                return infoPtr->GetBurstStart();
            }

            UnsignedM1D RfWaveformInfo::GetBurstStopMarker() const
            {
                if (!m_info->waveHandle())
                {
                    return FloatM1D(0.0); // TODO(lzakrajs) change return if no waveform loaded?
                }

                auto infoPtr = m_info->getInfoPtr();
                if (infoPtr == nullptr)
                {
                    return FloatM1D(0.0);
                }
                return infoPtr->GetBurstStop();
            }

            void RfWaveformInfo::SetBaseBandArrays(const FloatM1D &iWaveArray, const FloatM1D &qWaveArray,
                                                   const FloatS &waveSampleRate, const FloatM &bandwidth, const FloatM &bbPar, const FloatM &centroid)
            {
                auto userInfo = WaveInfoFactory(InfoType::BASIC);
                m_info->waveHandle()->SetBasicInfo(userInfo);

                auto infoPtr = m_info->getInfoPtr();
                // should never be null since we just created it above
                if (infoPtr == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Failed to set baseband info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                    return;
                }

                infoPtr->SetIArray(iWaveArray);
                infoPtr->SetQArray(qWaveArray);
                infoPtr->SetBasebandSampleRate(waveSampleRate);
                infoPtr->SetBasebandBandwidth(bandwidth);
                infoPtr->SetBasebandSamples(iWaveArray.GetSize());
                infoPtr->SetPeakToAverage(bbPar);
                infoPtr->SetCentroid(centroid);
                infoPtr->SetSingleChannelBandwidth((bandwidth / 2) + MATH.Abs(centroid));
                
                if (waveSampleRate != 0)
                {
                    infoPtr->SetPeriod(iWaveArray.GetSize() / waveSampleRate);
                }
                else
                {
                    infoPtr->SetPeriod(0);
                }
            }

            void RfWaveformInfo::SetBaseBandArrays(const FloatM1D &iWaveArray, const FloatM1D &qWaveArray,
                                                   const FloatS &waveSampleRate, const FloatM &bandwidth, const FloatM &bbPar)
            {
                auto userInfo = WaveInfoFactory(InfoType::BASIC);
                m_info->waveHandle()->SetBasicInfo(userInfo);

                auto infoPtr = m_info->getInfoPtr();
                // should never be null since we just created it above
                if (infoPtr == nullptr)
                {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Error::Failed to set baseband info", NO_SITES,
                        m_info->m_waveId, __FILE__, __LINE__);
                        
                    return;
                }

                infoPtr->SetIArray(iWaveArray);
                infoPtr->SetQArray(qWaveArray);
                infoPtr->SetBasebandSampleRate(waveSampleRate);
                infoPtr->SetBasebandBandwidth(bandwidth);
                infoPtr->SetBasebandSamples(iWaveArray.GetSize());
                infoPtr->SetPeakToAverage(bbPar);
                infoPtr->SetCentroid(0.0);
                infoPtr->SetSingleChannelBandwidth((bandwidth / 2));
                
                if (waveSampleRate != 0)
                {
                    infoPtr->SetPeriod(iWaveArray.GetSize() / waveSampleRate);
                }
                else
                {
                    infoPtr->SetPeriod(0);
                }
            }

            void RfWaveformInfo::Plot() const
            {
                Plot("");
            }

            void RfWaveformInfo::Plot(const StringS &plotIdString) const
            {
                StringS workspaceName = "BBWave-" + plotIdString;
                char buff[1000];

                FloatS1D iArrays, qArrays, cplxArray;
                FloatS1D spectrum, spectrumShift;
                iArrays = GetIArray()[*(ActiveSites.Begin())];
                qArrays = GetQArray()[*(ActiveSites.Begin())];

                // Build up the spectrum
                MD_MATH.InterleaveComplex(iArrays, qArrays, cplxArray);
                spectrum = MATH.Log(MATH.ComplexPowerFFT(cplxArray) + 1e-18) * 10;
                MD_MATH.FftShift(spectrum, spectrumShift);
                spectrumShift -= MATH.Max(spectrumShift);

                // Build up an envelope
                FloatS1D envelope, peakVal, averageVal;
                MD_MATH.Envelope(cplxArray, envelope);

                peakVal.Resize(envelope.GetSize(), SV_CONTENT_LOSE);
                averageVal.Resize(envelope.GetSize(), SV_CONTENT_LOSE);
                peakVal = MATH.Max(envelope) + 1e-18;
                averageVal = MATH.RMS(envelope) + 1e-18;

                peakVal = MATH.Log(peakVal) * 20.0;
                averageVal = MATH.Log(averageVal) * 20.0;

                FloatS sampleRate = GetSampleRate();
                FloatM period = GetPeriod();
                FloatM ff = 1.0 / period;
                UnsignedS numSamples = GetSamples();
                FloatM peaktoaverage = GetPeakToAverage();

                envelope = MATH.Log(envelope + 1e-18) * 20.0;

                FloatS obw;
                FloatS1D results;
                MD_MATH.OccupiedBandwidthComplex(cplxArray, sampleRate, sampleRate, 99.0, results);

                obw = results[0];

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
                snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">BB Parameter</td>");
                htmlText += buff;

                htmlText += "</font></tr>";

                // Sample rate
                htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Sample Rate (MHz)</td>";
                snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.4f</td>", (sampleRate / 1e6).GetScalarValue());
                htmlText += buff;
                htmlText += "</tr>";

                // Samples
                htmlText += "<tr><td nowrap=\"nowrap\">Samples</td>";
                snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%u</td>", numSamples.GetScalarValue());
                htmlText += buff;
                htmlText += "</tr>";

                // Period
                htmlText += "<tr><td nowrap=\"nowrap\">Period (sec)</td>";
                snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.9f</td>", period.GetScalarValue());
                htmlText += buff;
                htmlText += "</tr>";

                // FF
                htmlText += "<tr><td nowrap=\"nowrap\">Fourier Freq (Hz)</td>";
                snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.6e</td>", ff.GetScalarValue());
                htmlText += buff;
                htmlText += "</tr>";

                // PAR
                htmlText += "<tr><td nowrap=\"nowrap\">PAR (dB)</td>";
                snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.4f</td>", peaktoaverage.GetScalarValue());
                htmlText += buff;
                htmlText += "</tr>";

                // OBW
                htmlText += "<tr><td nowrap=\"nowrap\">99% Power (MHz)</td>";
                snprintf(buff, sizeof(buff), "<td nowrap=\"nowrap\">%5.4f</td>", (obw / 1e6).GetScalarValue());
                htmlText += buff;
                htmlText += "</tr>";

                htmlText += "</tr>";
                htmlText += "</font></tbody></table></body></html>";

                // Plot
                VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black

                VSAPlotter::PlotConfiguration pconfig = VSAPlotter::PLOT.GetConfigLine();
                pconfig.yaxisconfig.Label = "dBc";
                pconfig.xaxisconfig.Label = "Bin";

                VSAPlotter::PLOT.LockedLine(workspaceName, "Spectrum", "spectrum", spectrumShift, 0, 0, 35, 50, pconfig);

                pconfig.yaxisconfig.Label = "dBc";
                pconfig.xaxisconfig.Label = "Sample";
                VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope", "envelope", envelope, 36, 0, 34, 50, pconfig);
                VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope", "peak", peakVal, 36, 0, 34, 50, pconfig);
                VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope", "average", averageVal, 36, 0, 34, 50, pconfig);

                pconfig.yaxisconfig.Label = "";
                pconfig.xaxisconfig.Label = "Sample";
                VSAPlotter::PLOT.LockedLine(workspaceName, "I/Q", "I", GetIArray(), 0, 50, 70, 50, pconfig);
                VSAPlotter::PLOT.LockedLine(workspaceName, "I/Q", "Q", GetQArray(), 0, 50, 70, 50, pconfig);

                VSAPlotter::PLOT.LockedHTML(workspaceName, "Parameters", htmlText, 71, 0, 28, 100);
            }

        } // namespace RfModulation
    }     // namespace APPS
} // namespace UTL
