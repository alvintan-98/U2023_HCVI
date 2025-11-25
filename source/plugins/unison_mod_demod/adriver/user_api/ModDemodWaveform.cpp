///////////////////////////////////////////////////////////////////
// Name:          ModDemodWaveform.cpp
// Purpose:       Generic RF Waveform Class
// Author:        James Kondel
// Copyright:     (c) LTXC 2012
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Dec 7, 2012   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodWaveform.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "UTL_ModDemodPowerSpectrum.h"
#include "RfConfiguration.h"
#include <stdio.h>
#include <string>
#include <vector>


namespace UTL {
    namespace APPS {

BasicRfWaveform::BasicRfWaveform()
{

    bbSamples       = UTL_VOID;
    bbSampleRate    = UTL_VOID;
    bbPeakToAverage = UTL_VOID;
    bbBandwidth     = UTL_VOID;
    // bbDutyCycle=UTL_VOID;
    bbMarkerSample = 0;

    waveIdString = "";

    m_bbFrequencyOffset = 0.0;
}

//TODO: Should be virtual. Can't make that change until next major release
BasicRfWaveform::~BasicRfWaveform()
{
 
}

FloatM BasicRfWaveform::GetBaseBandPeakToAverage() const { return (bbPeakToAverage); }
FloatM BasicRfWaveform::GetBaseBandBandwidth() const { return (bbBandwidth); }
FloatM BasicRfWaveform::GetBaseBandPeriod() const { return (FloatM(bbSamples / bbSampleRate)); }
FloatS BasicRfWaveform::GetBaseBandPeriodMax() const
{

    FloatM periodz = GetBaseBandPeriod();

    FloatS maxPeriodz = periodz[*ActiveSites.Begin()];
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        if (periodz[*siterator] > maxPeriodz)
            maxPeriodz = periodz[*siterator];
    }

    return (maxPeriodz);
}
FloatS BasicRfWaveform::GetBaseBandMarkerTimeOffset() const
{
    FloatS tStep = 1.0 / bbSampleRate;
    return (bbMarkerSample * tStep);
}

void BasicRfWaveform::SetBaseBandArrays(const FloatM1D &iWaveArray, const FloatM1D &qWaveArray,
                                        const FloatS &waveSampleRate, const FloatS &bandwidth, const FloatS &bbPar)
{
    iArray              = iWaveArray;
    qArray              = qWaveArray;
    bbSamples           = iWaveArray.GetSize();
    bbSampleRate        = waveSampleRate;
    bbBandwidth         = bandwidth;
    bbPeakToAverage     = bbPar;
    m_bbFrequencyOffset = 0.0;
}

void BasicRfWaveform::ApplyBasebandCorrections(const FloatM quadraturePhaseDegrees, const FloatM gainImbalancedB,
                                               const FloatM iqTimeSkewSeconds)
{
    MD_MATH.QuadraturePhaseCorrection(iArray, qArray, quadraturePhaseDegrees);
    qArray *= MATH.Pow(10.0, gainImbalancedB / 20);
    MD_MATH.SkewIQ(iArray, qArray, bbSampleRate, iqTimeSkewSeconds);
}

int BasicRfWaveform::LoadFromFile(const StringS &waveId, const StringS &waveformFilePath)
{
    SitesContext cxt(LOADED_SITES_TYPE);

    int ret             = m_waveReader.LoadWaveformFile(waveId, waveformFilePath);
    *(this)             = m_waveReader.GetBasicWaveform(waveId);
    m_bbFrequencyOffset = 0.0;

    waveIdString = waveId;

    return (ret);
}

void BasicRfWaveform::ApplyBaseBandFrequencyOffset(const FloatS &carrierFrequencyOffset)
{
    if (iArray.GetSize() >= 2 && qArray.GetSize() >= 2)
    {

        if (MATH.Abs(carrierFrequencyOffset) > bbSampleRate / 2)
        {
            fprintf(stderr, "BasicRfWaveform::ApplyBaseBandFrequencyOffset: "
                            "WARNING-> carrierFrequencyOffset exceeds Nyquist\n");
        }

        FloatM1D cplx;
        MD_MATH.InterleaveComplex(iArray, qArray, cplx);
        MD_MATH.FrequencyCorrect(cplx, bbSampleRate, -carrierFrequencyOffset);
        MD_MATH.DeInterleaveComplex(cplx, iArray, qArray);
    }
}

void BasicRfWaveform::Plot(const StringS &plotIdString)
{

    StringS workspaceName = "BBWave-" + plotIdString;
    char    buff[1000];

    FloatS1D iArrays, qArrays, cplxArray;
    FloatS1D spectrum, spectrumShift;
    iArrays = iArray[(*(ActiveSites.Begin()))];
    qArrays = qArray[(*(ActiveSites.Begin()))];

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
    peakVal    = MATH.Max(envelope) + 1e-18;
    averageVal = MATH.RMS(envelope) + 1e-18;

    peakVal    = MATH.Log(peakVal) * 20.0;
    averageVal = MATH.Log(averageVal) * 20.0;

    FloatS    sampleRate    = bbSampleRate;             // GetBasebandSampleRate(waveIdString);
    FloatS    period        = bbSamples / bbSampleRate; // GetBasebandPeriod(waveIdString);
    FloatS    ff            = 1.0 / period;
    UnsignedS numSamples    = bbSamples;       // GetBasebandSamples(waveIdString);
    FloatS    peaktoaverage = bbPeakToAverage; // GetBasebandPeakToAverage(waveIdString);
    // FloatM peaktoaverageM = GetBaseBandPeakToAverage();
    // //GetBasebandPeakToAverage(waveIdString);
    // FloatS peaktoaverage  = peaktoaverageM[*ActiveSites.Begin()];
    // //GetBasebandPeakToAverage(waveIdString);

    // FloatS dutyCycle = MD_MATH.ComputeEnvelopeDutyCycle(envelope, sampleRate);
    // FloatS powerCorrection = MATH.Log(dutyCycle + 1e-18)*10.0;
    envelope = MATH.Log(envelope + 1e-18) * 20.0;

    FloatS   obw;
    FloatS1D results;
    MD_MATH.OccupiedBandwidthComplex(cplxArray, sampleRate, sampleRate, 99.0, results);
    //   results[0] = obw;
    //   results[1] = centroid_freq;
    //   results[2] = total_power;

    obw = results[0];

    /*
     *  Create HTML text for the numerical display
     */
    StringS htmlText;

    htmlText = "<html><head></head><body bgcolor=\"black\"><p>&nbsp;</p>";
    htmlText += "<table border=\"0\" cellspacing=\"2\" cellpadding=\"2\" "
                "align=\"left\"><caption>Summary</caption>";

    // Site column text
    htmlText += "<tbody><tr><td>&nbsp;</td><font color=\"yellow\">";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">BB Parameter</td>");
    htmlText += buff;

    htmlText += "</font></tr>";

    // Sample rate
    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Sample Rate (MHz)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>", (sampleRate / 1e6).GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    // Samples
    htmlText += "<tr><td nowrap=\"nowrap\">Samples</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>", numSamples.GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    // Period
    htmlText += "<tr><td nowrap=\"nowrap\">Period (sec)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.9f</td>", period.GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    // FF
    htmlText += "<tr><td nowrap=\"nowrap\">Fourier Freq (Hz)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.6e</td>", ff.GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    // PAR
    htmlText += "<tr><td nowrap=\"nowrap\">PAR (dB)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>", peaktoaverage.GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    // OBW
    htmlText += "<tr><td nowrap=\"nowrap\">99% Power (MHz)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>", (obw / 1e6).GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    //    //DutyCycle
    //    htmlText += "<tr><td nowrap=\"nowrap\">Duty Cycle %</td>";
    //    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>",
    //    dutyCycle.GetScalarValue()*100.0);
    //    htmlText += buff;
    //    htmlText += "</tr>";
    //
    //
    //    //Power Correction
    //    htmlText += "<tr><td nowrap=\"nowrap\">Duty Cycle Correction dB</td>";
    //    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>",
    //    powerCorrection.GetScalarValue());
    //    htmlText += buff;
    //    htmlText += "</tr>";

    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";

    // Plot
    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black

    VSAPlotter::PlotConfiguration pconfig = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Label             = "dBc";
    pconfig.xaxisconfig.Label             = "Bin";

    VSAPlotter::PLOT.LockedLine(workspaceName, "Spectrum", "spectrum", spectrumShift, 0, 0, 35, 50, pconfig);

    pconfig.yaxisconfig.Label = "dBc";
    pconfig.xaxisconfig.Label = "Sample";
    VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope", "envelope", envelope, 36, 0, 34, 50, pconfig);
    VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope", "peak", peakVal, 36, 0, 34, 50, pconfig);
    VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope", "average", averageVal, 36, 0, 34, 50, pconfig);

    pconfig.yaxisconfig.Label = "";
    pconfig.xaxisconfig.Label = "Sample";
    VSAPlotter::PLOT.LockedLine(workspaceName, "I/Q", "I", iArray, 0, 50, 70, 50, pconfig);
    VSAPlotter::PLOT.LockedLine(workspaceName, "I/Q", "Q", qArray, 0, 50, 70, 50, pconfig);
    //    VSAPlotter::PLOT.LockedLine    (workspaceName, "Complex Measured",
    //    "qMeasured",            qArray,                          0, 50, 46, 50);
    //    VSAPlotter::PLOT.LockedLine    (workspaceName, "EVM vs Symbol",
    //    "evmVsSymbol",          plotData.evmVsSymbol*100,       47,  0, 23, 33);
    //    VSAPlotter::PLOT.LockedLine    (workspaceName, "Mag Error vs Symbol",
    //    "magErrorVsSymbol",     plotData.magErrorVsSymbol,      47, 33, 23, 33);
    //    VSAPlotter::PLOT.LockedLine    (workspaceName, "Phase Error vs
    //    Symbol","phaseErrorVsSymbol",   plotData.phaseErrorVsSymbol,    47, 66,
    //    23, 34);
    VSAPlotter::PLOT.LockedHTML(workspaceName, "Parameters", htmlText, 71, 0, 28, 100);
}

RfWaveform::RfWaveform()
{

    // printf("RfWaveform\n");
}
RfWaveform::~RfWaveform()
{

    // printf("~RfWaveform\n");
}

IntS RfWaveform::LoadWaveformFile(const StringS &waveIdString, const StringS &filePathName)
{
    return (RF_CONFIG.Load(waveIdString, filePathName));
}
void  RfWaveform::DeleteWaveform(const StringS &waveIdString) { RF_CONFIG.DeleteConfig(waveIdString); }
BoolS RfWaveform::WaveformExists(const StringS &waveIdString)
{
    return (RF_CONFIG.DoesEntryExist(static_cast<std::string>(waveIdString)));
}
void RfWaveform::PrintWaveformParameters(const StringS &waveIdString)
{
    RF_CONFIG.DumpTags(static_cast<std::string>(waveIdString));
}
IntS RfWaveform::GetCplxReferenceArray(const StringS &waveIdString, FloatS1D &refArray)
{
    std::string         id = static_cast<std::string>(waveIdString);
    std::vector<double> data;
    unsigned long       sizez;

    bool cplxtag = RF_CONFIG.DoesTagExist(id, "RefWaveComplex");

    JAMES_DEBUG printf("Wave ID = %s      %i\n", id.c_str(), cplxtag);

    if (cplxtag)
    {

        int sts = RF_CONFIG.GetDblVectorPropertyValue(id, "RefWaveComplex", data);
        if (sts != 0)
        {
            fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference complex array\n");
            return (sts);
        }
        sizez = data.size();

        refArray.Resize((int)sizez, SV_CONTENT_LOSE);

        double *begin, *end;
        refArray.GetPointers(begin, end);

        for (unsigned i = 0; i < sizez; i++)
        {
            begin[i] = data.at(i);
        }
    }
    else // Check for separate I/Q files
    {

        if (RF_CONFIG.DoesTagExist(id, "RefWaveInPhase") && RF_CONFIG.DoesTagExist(id, "RefWaveQuadrature"))
        {
            int sts = RF_CONFIG.GetDblVectorPropertyValue(id, "RefWaveInPhase", data);
            if (sts != 0)
            {
                fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference complex array\n");
                return (sts);
            }
            sizez = data.size();

            refArray.Resize((int)sizez * 2, SV_CONTENT_LOSE);
            double *begin, *end;
            refArray.GetPointers(begin, end);
            unsigned j = 0;
            for (unsigned i = 0; i < sizez; i++, j += 2)
            {
                begin[j] = data.at(i);
            }
            data.clear();
            sts = RF_CONFIG.GetDblVectorPropertyValue(id, "RefWaveQuadrature", data);
            if (sts != 0)
            {
                fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference complex array\n");
                return (sts);
            }
            sizez = data.size();

            if (sizez != data.size())
            {
                fprintf(stderr, "RfWaveform ERROR:: I and Q reference arrays are of "
                                "different dimensions!\n");
                return (-1);
            }

            refArray.GetPointers(begin, end);
            j = 1;
            for (unsigned i = 0; i < sizez; i++, j += 2)
            {
                begin[j] = data.at(i);
            }
        }
        else
        {

            fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference array for wave ID %s\n", id.c_str());
            return (-1);
        }
    }

    return (0);
}
IntS RfWaveform::GetReferenceArray(const StringS &waveIdString, FloatS1D &refArray)
{
    std::string         id = static_cast<std::string>(waveIdString);
    std::vector<double> data;
    unsigned long       sizez;

    bool tag = RF_CONFIG.DoesTagExist(id, "RefWaveReal");

    JAMES_DEBUG printf("Wave ID = %s      %i\n", id.c_str(), tag);

    if (tag)
    {

        int sts = RF_CONFIG.GetDblVectorPropertyValue(id, "RefWaveReal", data);
        if (sts != 0)
        {
            fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference complex array\n");
            return (sts);
        }
        sizez = data.size();

        refArray.Resize((int)sizez, SV_CONTENT_LOSE);

        double *begin, *end;
        refArray.GetPointers(begin, end);

        for (unsigned i = 0; i < sizez; i++)
        {
            begin[i] = data.at(i);
        }
    }
    else
    {
        fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference array for wave ID %s\n", id.c_str());
        return (-1);
    }

    return (0);
}
IntS RfWaveform::GetFilterFreqResponse(const StringS &waveIdString, FloatS1D &filterArray)
{

    std::string         id = static_cast<std::string>(waveIdString);
    std::vector<double> data;
    unsigned long       sizez;

    bool tag = RF_CONFIG.DoesTagExist(id, "FilterWaveFreqResponseReal");

    JAMES_DEBUG printf("Wave ID = %s      %i\n", id.c_str(), tag);

    if (tag)
    {

        int sts = RF_CONFIG.GetDblVectorPropertyValue(id, "FilterWaveFreqResponseReal", data);
        if (sts != 0)
        {
            fprintf(stderr, "RfWaveform ERROR:: Unable to Get reference complex array\n");
            return (sts);
        }
        sizez = data.size();

        filterArray.Resize((int)sizez, SV_CONTENT_LOSE);

        double *begin, *end;
        filterArray.GetPointers(begin, end);

        for (unsigned i = 0; i < sizez; i++)
        {
            begin[i] = data.at(i);
        }
    }
    else
    {
        fprintf(stderr,
                "RfWaveform ERROR:: Unable to Get "
                "FilterWaveFreqResponseReal for wave ID %s\n",
                id.c_str());
        return (-1);
    }

    return (0);
}
IntS RfWaveform::GetIdealQChips(const StringS &waveIdString, FloatS1D &qChips)
{
    std::string         id = static_cast<std::string>(waveIdString);
    std::vector<double> data;
    unsigned long       sizez;

    bool tag = RF_CONFIG.DoesTagExist(id, "RawChipQuadrature");

    JAMES_DEBUG printf("Wave ID = %s      %i\n", id.c_str(), tag);

    if (tag)
    {

        int sts = RF_CONFIG.GetDblVectorPropertyValue(id, "RawChipQuadrature", data);
        if (sts != 0)
        {
            fprintf(stderr, "RfWaveform ERROR:: Unable to Get RawChipQuadrature array\n");
            return (sts);
        }
        sizez = data.size();

        qChips.Resize((int)sizez, SV_CONTENT_LOSE);

        double *begin, *end;
        qChips.GetPointers(begin, end);

        for (unsigned i = 0; i < sizez; i++)
        {
            begin[i] = data.at(i);
        }
    }
    else
    {
        fprintf(stderr, "RfWaveform ERROR:: Unable to Get RawChipQuadrature for wave ID %s\n", id.c_str());
        return (-1);
    }

    return (0);
}

IntS RfWaveform::GetIdealIChips(const StringS &waveIdString, FloatS1D &iChips)
{
    std::string         id = static_cast<std::string>(waveIdString);
    std::vector<double> data;
    unsigned long       sizez;

    bool tag = RF_CONFIG.DoesTagExist(id, "RawChipInPhase");

    JAMES_DEBUG printf("Wave ID = %s      %i\n", id.c_str(), tag);

    if (tag)
    {

        int sts = RF_CONFIG.GetDblVectorPropertyValue(id, "RawChipInPhase", data);
        if (sts != 0)
        {
            fprintf(stderr, "RfWaveform ERROR:: Unable to Get RawChipInPhase array\n");
            return (sts);
        }
        sizez = data.size();

        iChips.Resize((int)sizez, SV_CONTENT_LOSE);

        double *begin, *end;
        iChips.GetPointers(begin, end);

        for (unsigned i = 0; i < sizez; i++)
        {
            begin[i] = data.at(i);
        }
    }
    else
    {
        fprintf(stderr, "RfWaveform ERROR:: Unable to Get RawChipInPhase for wave ID %s\n", id.c_str());
        return (-1);
    }

    return (0);
}

IntS RfWaveform::GetBasebandArrays(const StringS &waveIdString, FloatS1D &iArray, FloatS1D &qArray)
{
    std::string         id = static_cast<std::string>(waveIdString);
    std::vector<double> data;
    unsigned long       sizez;

    bool itag    = RF_CONFIG.DoesTagExist(id, "BBSourceWaveInPhase");
    bool qtag    = RF_CONFIG.DoesTagExist(id, "BBSourceWaveQuadrature");
    bool cplxtag = RF_CONFIG.DoesTagExist(id, "BBSourceWaveComplex");

    JAMES_DEBUG printf("Wave ID = %s    %i   %i    %i\n", id.c_str(), itag, qtag, cplxtag);

    if (cplxtag) // cplx data has priority
    {

        // Do I/Q
        int sts = RF_CONFIG.GetDblVectorPropertyValue(id, "BBSourceWaveComplex", data);
        if (sts != 0)
        {
            fprintf(stderr, "RfWaveform ERROR:: Unable to Get baseband complex array\n");
            return (sts);
        }
        sizez = data.size();

        iArray.Resize((int)sizez / 2, SV_CONTENT_LOSE);
        qArray.Resize((int)sizez / 2, SV_CONTENT_LOSE);
        double *ibegin, *end;
        double *qbegin;
        iArray.GetPointers(ibegin, end);
        qArray.GetPointers(qbegin, end);
        for (unsigned i = 0, j = 0; j < sizez / 2; i += 2, j++)
        {
            ibegin[j] = data.at(i);
            qbegin[j] = data.at(i + 1);
        }
    }
    else
    {
        if (itag && qtag)
        {

            // Do I
            int sts = RF_CONFIG.GetDblVectorPropertyValue(id, "BBSourceWaveInPhase", data);
            if (sts != 0)
            {
                fprintf(stderr, "RfWaveform ERROR:: Unable to Get baseband I array\n");
                return (sts);
            }
            sizez = data.size();

            iArray.Resize((int)sizez, SV_CONTENT_LOSE);
            for (unsigned i = 0; i < sizez; i++)
            {
                iArray[i] = data.at(i);
            }

            // Do Q
            sts = RF_CONFIG.GetDblVectorPropertyValue(id, "BBSourceWaveQuadrature", data);
            if (sts != 0)
            {
                fprintf(stderr, "RfWaveform ERROR:: Unable to Get baseband Q array\n");
                return (sts);
            }
            sizez = data.size();
            qArray.Resize((int)sizez, SV_CONTENT_LOSE);
            for (unsigned i = 0; i < sizez; i++)
            {
                qArray[i] = data.at(i);
            }
        }
        else
        {
            fprintf(stderr, "RfWaveform ERROR:: Unable to Get baseband arrays for wave ID %s\n", id.c_str());
            return (-1);
        }
    }

    // Normalize I and Q
    MD_MATH.NormalizeToRss(iArray, qArray);

    return (0);
}

FloatS RfWaveform::GetBasebandPeakToAverage(const StringS &waveIdString)
{
    std::string id     = static_cast<std::string>(waveIdString);
    bool        partag = RF_CONFIG.DoesTagExist(id, "BBSourcePeakToAverage");

    // If the waveform has a par specified in it, use it
    if (partag)
    {
        double par;
        int    status = RF_CONFIG.GetScalarPropertyValue(id, "BBSourcePeakToAverage", par);
        if (status == 0)
            return (par);
        // otherwise, something went wrong with getting th par, keep on going and
        // try to get it from the waveform
    }

    FloatS1D iArray;
    FloatS1D qArray;

    IntS sts = GetBasebandArrays(waveIdString, iArray, qArray);
    if (sts != 0)
    {
        fprintf(stderr, "RfWaveform ERROR:: Unable to calculate peak to average for ID %s\n", id.c_str());
        fprintf(stderr, "                    baseband waveforms are missing!!!\n");
        return (0.0);
    }

    FloatS par;
    MD_MATH.PeakToAverage(iArray, qArray, par);
    return (par);
}
FloatS RfWaveform::GetBasebandSampleRate(const StringS &waveIdString)
{
    std::string id = static_cast<std::string>(waveIdString);
    double      sampleRate;
    int         sts = RF_CONFIG.GetScalarPropertyValue(id, "BBSourceSampleRate", sampleRate);
    if (sts != 0)
    {
        fprintf(stderr, "RfWaveform ERROR:: Unable to retrieve sample rate for ID %s\n", id.c_str());
        return (0.0);
    }
    return (sampleRate);
}
UnsignedS RfWaveform::GetBasebandMarkerLocation(const StringS &waveIdString)
{

    std::string id        = static_cast<std::string>(waveIdString);
    unsigned    markerloc = 0;

    bool tag = RF_CONFIG.DoesTagExist(id, "BBSourceMarkerSample");
    if (RF_CONFIG.DoesTagExist(id, "BBSourceMarkerSample"))
    {

        int sts = RF_CONFIG.GetScalarPropertyValue(id, "BBSourceMarkerSample", markerloc);
    }

    // printf("MarkerLoc = %u\n", markerloc);
    return (markerloc);
}

FloatS RfWaveform::GetIdealChipRate(const StringS &waveIdString)
{

    std::string id = static_cast<std::string>(waveIdString);
    double      sampleRate;
    int         sts = RF_CONFIG.GetScalarPropertyValue(id, "RawChipSampleRate", sampleRate);
    if (sts != 0)
    {
        fprintf(stderr, "RfWaveform ERROR:: Unable to retrieve RawChipSampleRate for ID %s\n", id.c_str());
        return (0.0);
    }
    return (sampleRate);
}

FloatS RfWaveform::GetReferenceSampleRate(const StringS &waveIdString)
{

    std::string id = static_cast<std::string>(waveIdString);
    double      sampleRate;
    int         sts = RF_CONFIG.GetScalarPropertyValue(id, "RefWaveSampleRate", sampleRate);
    JAMES_DEBUG printf("Status = %i\n", sts);
    if (sts != 0)
    {
        fprintf(stderr, "RfWaveform ERROR:: Unable to retrieve sample rate for ID %s\n", id.c_str());
        return (0.0);
    }
    return (sampleRate);
}
FloatS RfWaveform::GetBasebandBandwidth(const StringS &waveIdString)
{
    FloatS1D iArray, qArray, cplx;
    GetBasebandArrays(waveIdString, iArray, qArray);
    MD_MATH.InterleaveComplex(iArray, qArray, cplx);
    FloatS   sampleRate = GetBasebandSampleRate(waveIdString);
    FloatS1D bwresults;
    MD_MATH.OccupiedBandwidthComplex(cplx, sampleRate, sampleRate, 99.0, bwresults);
    FloatS obw      = bwresults[0];
    FloatS centroid = bwresults[1];
    // printf("bw = \n");centroid.Print();
    return (centroid + (obw / 2));
}
BasicRfWaveform RfWaveform::GetBasicWaveform(const StringS &waveIdString)
{
    SitesContext    cxt(LOADED_SITES_TYPE);
    BasicRfWaveform wave;
    wave.waveIdString = waveIdString;
    FloatS1D i, q;
    GetBasebandArrays(waveIdString, i, q);

    wave.iArray          = i;
    wave.qArray          = q;
    wave.bbPeakToAverage = GetBasebandPeakToAverage(waveIdString);
    wave.bbSampleRate    = GetBasebandSampleRate(waveIdString);
    wave.bbSamples       = GetBasebandSamples(waveIdString);
    wave.bbBandwidth     = GetBasebandBandwidth(waveIdString);
    wave.bbMarkerSample  = GetBasebandMarkerLocation(waveIdString);

    return (wave);
}
void RfWaveform::SetBasebandSamples(const StringS &waveIdString, const UnsignedS &Samples)
{
    // First see if the NumSamplesTag exists
    std::string id         = static_cast<std::string>(waveIdString);
    unsigned    numSamples = 0;
    int         sts        = RF_CONFIG.SetScalarPropertyValue(id, "BBSourceNumSamples", static_cast<unsigned>(Samples));
}
void RfWaveform::SetBasebandPeriod(const StringS &waveIdString, const FloatS &PeriodSeconds)
{
    FloatS    sampleRate = GetBasebandSampleRate(waveIdString);
    UnsignedS samples    = static_cast<unsigned>(MATH.Round(sampleRate * PeriodSeconds));
    SetBasebandSamples(waveIdString, samples);
}
UnsignedS RfWaveform::GetBasebandSamples(const StringS &waveIdString)
{
    // First see if the NumSamplesTag exists
    std::string id         = static_cast<std::string>(waveIdString);
    unsigned    numSamples = 0;
    int         sts        = RF_CONFIG.GetScalarPropertyValue(id, "BBSourceNumSamples", numSamples);

    if (sts != 0)
    {
        // Ok, NumSamples tag doesnt exist. Lets get it from the waveform itself
        unsigned long       nelm    = 0;
        bool                itag    = RF_CONFIG.DoesTagExist(id, "BBSourceWaveInPhase");
        bool                qtag    = RF_CONFIG.DoesTagExist(id, "BBSourceWaveQuadrature");
        bool                cplxtag = RF_CONFIG.DoesTagExist(id, "BBSourceWaveComplex");
        std::vector<double> data;
        if (cplxtag) // cplx data has priority
        {
            RF_CONFIG.GetDblVectorPropertyValue(id, "BBSourceWaveComplex", data);
            nelm = data.size();
        }
        else
        {
            if (itag && qtag)
            {
                RF_CONFIG.GetDblVectorPropertyValue(id, "BBSourceWaveInPhase", data);
                nelm = data.size();
            }
            else
            {
                fprintf(stderr, "RfWaveform ERROR:: Unable to Get Num samples for wave ID %s\n", id.c_str());
            }
        }

        numSamples = nelm;
        if (RF_CONFIG.DoesEntryExist(id))
            sts = RF_CONFIG.SetScalarPropertyValue(id, "BBSourceNumSamples",
                                                   (unsigned)nelm); // Then add it now that we know what it is
    }

    return (numSamples);
}
FloatS RfWaveform::GetBasebandFourierFreq(const StringS &waveIdString)
{
    FloatS    sampleRate = GetBasebandSampleRate(waveIdString);
    UnsignedS numSamples = GetBasebandSamples(waveIdString);

    if (numSamples != 0)
    {
        return (sampleRate / (double)numSamples);
    }
    std::string id = static_cast<std::string>(waveIdString);
    fprintf(stderr,
            "RfWaveform ERROR:: Unable to calculate Fourier Freq for "
            "wave ID %s. Num samples is zero.\n",
            id.c_str());
    return (0.0);
}

FloatS RfWaveform::GetBasebandPeriod(const StringS &waveIdString)
{
    return (1.0 / GetBasebandFourierFreq(waveIdString));
}
BoolS RfWaveform::DoesParameterExist(const StringS &waveIdString, const StringS &parameterName)
{
    return (RF_CONFIG.DoesTagExist(static_cast<std::string>(waveIdString), static_cast<std::string>(parameterName)));
}

UnsignedS RfWaveform::GetUnsignedParameter(const StringS &waveIdString, const StringS &parameterName)
{
    unsigned    value = 0;
    std::string id    = static_cast<std::string>(waveIdString);
    std::string tag   = static_cast<std::string>(parameterName);

    int sts = RF_CONFIG.GetScalarPropertyValue(id, tag, (value));

    return (value);
}
FloatS RfWaveform::GetFloatParameter(const StringS &waveIdString, const StringS &parameterName)
{
    double      value = 0;
    std::string id    = static_cast<std::string>(waveIdString);
    std::string tag   = static_cast<std::string>(parameterName);

    int sts = RF_CONFIG.GetScalarPropertyValue(id, tag, (value));

    return (value);
}

void RfWaveform::RegisterFloatParameterType(const StringS &parameterName)
{
    std::string tag = static_cast<std::string>(parameterName);

    if (RF_CONFIG.ExistsPropertyTag(tag))
    {
        fprintf(stderr, "Error: Parameter Already Exists!\n");
        return;
    }

    RF_CONFIG.AddPropertyTag(tag, RF_FLOAT);
}

void RfWaveform::RegisterUnsignedParameterType(const StringS &parameterName)
{
    std::string tag = static_cast<std::string>(parameterName);

    if (RF_CONFIG.ExistsPropertyTag(tag))
    {
        fprintf(stderr, "Error: Parameter Already Exists!\n");
        return;
    }

    RF_CONFIG.AddPropertyTag(tag, RF_UNSIGNED);
}

void RfWaveform::RegisterBooleanParameterType(const StringS &parameterName)
{
    std::string tag = static_cast<std::string>(parameterName);

    if (RF_CONFIG.ExistsPropertyTag(tag))
    {
        fprintf(stderr, "Error: Parameter Already Exists!\n");
        return;
    }

    RF_CONFIG.AddPropertyTag(tag, RF_BOOL);
}
void RfWaveform::RegisterStringParameterType(const StringS &parameterName)
{
    std::string tag = static_cast<std::string>(parameterName);

    if (RF_CONFIG.ExistsPropertyTag(tag))
    {
        fprintf(stderr, "Error: Parameter Already Exists!\n");
        return;
    }

    RF_CONFIG.AddPropertyTag(tag, RF_STRING);
}
void RfWaveform::RegisterIntParameterType(const StringS &parameterName)
{
    std::string tag = static_cast<std::string>(parameterName);

    if (RF_CONFIG.ExistsPropertyTag(tag))
    {
        fprintf(stderr, "Error: Parameter Already Exists!\n");
        return;
    }

    RF_CONFIG.AddPropertyTag(tag, RF_INT);
}
void RfWaveform::RegisterFloatArrayParameterType(const StringS &parameterName)
{
    std::string tag = static_cast<std::string>(parameterName);

    if (RF_CONFIG.ExistsPropertyTag(tag))
    {
        fprintf(stderr, "Error: Parameter Already Exists!\n");
        return;
    }

    RF_CONFIG.AddPropertyTag(tag, RF_FLOAT_ARRAY);
}

void RfWaveform::PlotRfWaveform(const StringS &waveIdString)
{

    // TODO:: Check if GetBasebandArrays returns error status and abort
    StringS workspaceName = "BBWave-" + waveIdString;
    char    buff[1000];

    FloatS1D iArray, qArray, cplxArray;
    FloatS1D spectrum, spectrumShift;
    GetBasebandArrays(waveIdString, iArray, qArray);

    // Build up the spectrum
    MD_MATH.InterleaveComplex(iArray, qArray, cplxArray);
    spectrum = MATH.Log(MATH.ComplexPowerFFT(cplxArray) + 1e-18) * 10;
    MD_MATH.FftShift(spectrum, spectrumShift);
    spectrumShift -= MATH.Max(spectrumShift);

    // Build up an envelope
    FloatS1D envelope, peakVal, averageVal;
    MD_MATH.Envelope(cplxArray, envelope);

    peakVal.Resize(envelope.GetSize(), SV_CONTENT_LOSE);
    averageVal.Resize(envelope.GetSize(), SV_CONTENT_LOSE);
    peakVal    = MATH.Max(envelope) + 1e-18;
    averageVal = MATH.RMS(envelope) + 1e-18;

    peakVal    = MATH.Log(peakVal) * 20.0;
    averageVal = MATH.Log(averageVal) * 20.0;

    FloatS    sampleRate    = GetBasebandSampleRate(waveIdString);
    FloatS    period        = GetBasebandPeriod(waveIdString);
    FloatS    ff            = 1.0 / period;
    UnsignedS numSamples    = GetBasebandSamples(waveIdString);
    FloatS    peaktoaverage = GetBasebandPeakToAverage(waveIdString);

    // FloatS dutyCycle = MD_MATH.ComputeEnvelopeDutyCycle(envelope, sampleRate);
    // FloatS powerCorrection = MATH.Log(dutyCycle + 1e-18)*10.0;
    envelope = MATH.Log(envelope + 1e-18) * 20.0;

    FloatS   obw;
    FloatS1D results;
    MD_MATH.OccupiedBandwidthComplex(cplxArray, sampleRate, sampleRate, 99.0, results);
    //   results[0] = obw;
    //   results[1] = centroid_freq;
    //   results[2] = total_power;

    obw = results[0];

    /*
     *  Create HTML text for the numerical display
     */
    StringS htmlText;

    htmlText = "<html><head></head><body bgcolor=\"black\"><p>&nbsp;</p>";
    htmlText += "<table border=\"0\" cellspacing=\"2\" cellpadding=\"2\" "
                "align=\"left\"><caption>Summary</caption>";

    // Site column text
    htmlText += "<tbody><tr><td>&nbsp;</td><font color=\"yellow\">";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">BB Parameter</td>");
    htmlText += buff;

    htmlText += "</font></tr>";

    // Sample rate
    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Sample Rate (MHz)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>", (sampleRate / 1e6).GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    // Samples
    htmlText += "<tr><td nowrap=\"nowrap\">Samples</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>", numSamples.GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    // Period
    htmlText += "<tr><td nowrap=\"nowrap\">Period (sec)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.9f</td>", period.GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    // FF
    htmlText += "<tr><td nowrap=\"nowrap\">Fourier Freq (Hz)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.6e</td>", ff.GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    // PAR
    htmlText += "<tr><td nowrap=\"nowrap\">PAR (dB)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>", peaktoaverage.GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    // OBW
    htmlText += "<tr><td nowrap=\"nowrap\">99% Power (MHz)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>", (obw / 1e6).GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    //    //DutyCycle
    //    htmlText += "<tr><td nowrap=\"nowrap\">Duty Cycle %</td>";
    //    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>",
    //    dutyCycle.GetScalarValue()*100.0);
    //    htmlText += buff;
    //    htmlText += "</tr>";
    //
    //
    //    //Power Correction
    //    htmlText += "<tr><td nowrap=\"nowrap\">Duty Cycle Correction dB</td>";
    //    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>",
    //    powerCorrection.GetScalarValue());
    //    htmlText += buff;
    //    htmlText += "</tr>";

    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";

    // Plot
    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black

    VSAPlotter::PlotConfiguration pconfig = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Label             = "dBc";
    pconfig.xaxisconfig.Label             = "Bin";

    VSAPlotter::PLOT.LockedLine(workspaceName, "Spectrum", "spectrum", spectrumShift, 0, 0, 35, 50, pconfig);

    pconfig.yaxisconfig.Label = "dBc";
    pconfig.xaxisconfig.Label = "Sample";
    VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope", "envelope", envelope, 36, 0, 34, 50, pconfig);
    VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope", "peak", peakVal, 36, 0, 34, 50, pconfig);
    VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope", "average", averageVal, 36, 0, 34, 50, pconfig);

    pconfig.yaxisconfig.Label = "";
    pconfig.xaxisconfig.Label = "Sample";
    VSAPlotter::PLOT.LockedLine(workspaceName, "I/Q", "I", iArray, 0, 50, 70, 50, pconfig);
    VSAPlotter::PLOT.LockedLine(workspaceName, "I/Q", "Q", qArray, 0, 50, 70, 50, pconfig);
    //    VSAPlotter::PLOT.LockedLine    (workspaceName, "Complex Measured",
    //    "qMeasured",            qArray,                          0, 50, 46, 50);
    //    VSAPlotter::PLOT.LockedLine    (workspaceName, "EVM vs Symbol",
    //    "evmVsSymbol",          plotData.evmVsSymbol*100,       47,  0, 23, 33);
    //    VSAPlotter::PLOT.LockedLine    (workspaceName, "Mag Error vs Symbol",
    //    "magErrorVsSymbol",     plotData.magErrorVsSymbol,      47, 33, 23, 33);
    //    VSAPlotter::PLOT.LockedLine    (workspaceName, "Phase Error vs
    //    Symbol","phaseErrorVsSymbol",   plotData.phaseErrorVsSymbol,    47, 66,
    //    23, 34);
    VSAPlotter::PLOT.LockedHTML(workspaceName, "Parameters", htmlText, 71, 0, 28, 100);
}

/////////////////////////////////////////////////////////
// FM Wave
/////////////////////////////////////////////////////////
FmStereoWaveformData::FmStereoWaveformData()
{
    m_ToneFrequency    = 1e3;
    m_Mode             = FM_MONO;
    m_TotalDeviationHz = 75e3;
    m_Tau              = 75e-6;
    m_PilotDevPct      = 0.1;

    m_SampleRate = 1.024e6 * 1;
    m_PilotFreq  = 19e3;

    m_Normalization                   = true;
    m_NormalizationReferenceFrequency = 15e3;
}
FmStereoWaveformData::~FmStereoWaveformData() {}
void FmStereoWaveformData::SetNormalization(const BoolS & normalizeDeviationToPeak,
                                            const FloatS &normalizationReferenceFrequency)
{
    m_Normalization                   = normalizeDeviationToPeak;
    m_NormalizationReferenceFrequency = normalizationReferenceFrequency;
}

void FmStereoWaveformData::ConfigureWaveform(const FloatS &audioToneFrequency, const FM_MODULATION_MODE &modMode,
                                             const FloatS &totalDeviationHz, const FloatS &pilotPercentDeviaton,
                                             const FloatS &preEmphasisTau, const FloatS &sampleRate)
{

    m_ToneFrequency    = audioToneFrequency;
    m_Mode             = modMode;
    m_TotalDeviationHz = totalDeviationHz;
    m_Tau              = preEmphasisTau;
    m_PilotDevPct      = pilotPercentDeviaton;

    m_SampleRate = sampleRate;
}
void FmStereoWaveformData::Generate()
{
    bool debugit = false;
    // Minimum resolution is 10Hz.
    UnsignedS1D primz;
    UnsignedS1D primz2;
    MD_MATH.PrimeFactorization(MATH.Round(m_PilotFreq / 10), primz);
    MD_MATH.PrimeFactorization(MATH.Round(m_ToneFrequency / 10), primz2);

    for (int i = 0; i < primz.GetSize(); i++)
    {
        for (int x = 0; x < primz2.GetSize(); x++)
        {
            if (primz[i] == primz2[x])
            {
                primz2[x] = 1;
                primz[i]  = 1;
            }
        }
    }

    UnsignedS ffScale = MD_MATH.Product(primz2);
    FloatS    FF      = MATH.Round(m_ToneFrequency / 10) / ffScale;
    FF *= 10.0;
    FF /= 9;

    if (m_SampleRate == UTL_VOID)
    {
        m_SampleRate = 1.024e6 * 1;
    }

    UnsignedS numSamples = MATH.Round(m_SampleRate / FF);
    numSamples           = MD_MATH.FindFftSize(numSamples, true);
    m_SampleRate         = FF * numSamples;

    FloatS ToneFreq  = MATH.Round(m_ToneFrequency / FF) * FF;
    FloatS pilotFreq = MATH.Round(m_PilotFreq / FF) * FF;

    IntS toneBin  = MD_MATH.BinNumberReal(ToneFreq, m_SampleRate, numSamples);
    IntS pilotBin = MD_MATH.BinNumberReal(pilotFreq, m_SampleRate, numSamples);

    if (debugit)
    {
        printf("Sample Rate = ");
        m_SampleRate.Print();
        printf("Tone Freq = ");
        ToneFreq.Print();
        printf("Pilot Freq = ");
        pilotFreq.Print();

        toneBin.Print();
        pilotBin.Print();
    }

    FloatS rightScale = 1.0;
    FloatS leftScale  = 1.0;
    FloatS pilotScale = 1.0;

    if (m_Mode == FM_LEFT_EQ_NEG_RIGHT)
        rightScale = -1.0;

    if (m_Mode == FM_LEFT_ONLY)
    {
        rightScale = 0.0;
        leftScale  = 2.0;
    }
    if (m_Mode == FM_RIGHT_ONLY)
    {
        leftScale  = 0.0;
        rightScale = 2.0;
    }
    if (m_Mode == FM_MONO)
    {
        pilotScale    = 0.0;
        m_PilotDevPct = 0.0;
    }

    FloatS1D LeftTone     = MATH.SineBin(numSamples, FloatS(1.0), toneBin) * leftScale;
    FloatS1D RightTone    = MATH.SineBin(numSamples, FloatS(1.0), toneBin) * rightScale;
    FloatS1D PilotTone19K = MATH.SineBin(numSamples, FloatS(1.0), pilotBin) * pilotScale;
    FloatS1D PilotTone38K = MATH.SineBin(numSamples, FloatS(1.0), pilotBin * 2) * pilotScale;

    if (debugit)
    {
        VSAPlotter::PLOT.BasicLine("FmGen", "TonesAndPilots", "lt", LeftTone);
        VSAPlotter::PLOT.BasicLine("FmGen", "TonesAndPilots", "rt", RightTone);
        VSAPlotter::PLOT.BasicLine("FmGen", "TonesAndPilots", "pt19", PilotTone19K);
        VSAPlotter::PLOT.BasicLine("FmGen", "TonesAndPilots", "pt38", PilotTone38K);
    }

    FloatS1D LeftPlusRightTone  = (LeftTone + RightTone) / 2.0;
    FloatS1D LeftMinusRightTone = (LeftTone - RightTone) / 2.0;

    LeftPlusRightTone  = MATH.FFT(LeftPlusRightTone);
    LeftMinusRightTone = MATH.FFT(LeftMinusRightTone);

    double F = 0;

    for (int i = 0; i < LeftPlusRightTone.GetSize() / 2; i++)
    {
        FloatS preEmphScale = std::abs(std::complex<double>(1, 2 * M_PI * F * m_Tau)) /
                              std::abs(std::complex<double>(1, 2 * M_PI * m_NormalizationReferenceFrequency * m_Tau));

        //  printf("   %f      %f  %f  ", F, composite[i*2],composite[i*2+1] );
        // (20.0*MATH.Log(preEmphScale)).Print();

        LeftPlusRightTone[i * 2]     = LeftPlusRightTone[i * 2] * preEmphScale;
        LeftPlusRightTone[i * 2 + 1] = LeftPlusRightTone[i * 2 + 1] * preEmphScale;

        LeftMinusRightTone[i * 2]     = LeftMinusRightTone[i * 2] * preEmphScale;
        LeftMinusRightTone[i * 2 + 1] = LeftMinusRightTone[i * 2 + 1] * preEmphScale;

        F += FF;
    }

    LeftPlusRightTone  = MATH.InverseFFT(LeftPlusRightTone);
    LeftMinusRightTone = MATH.InverseFFT(LeftMinusRightTone);

    FloatS1D modulated38K = LeftMinusRightTone * PilotTone38K;

    if (debugit)
    {
        VSAPlotter::PLOT.BasicLine("FmGen", "LeftPlusRightTone", "LeftPlusRightTone", LeftPlusRightTone);
        VSAPlotter::PLOT.BasicLine("FmGen", "LeftPlusRightTone", "LeftMinusRightTone", LeftMinusRightTone);
        VSAPlotter::PLOT.BasicLine("FmGen", "LeftPlusRightTone", "modulated38K", modulated38K);
    }

    FloatS   pctAvailable = (1 - m_PilotDevPct) / 2;
    FloatS1D composite    = (LeftPlusRightTone * pctAvailable) + (modulated38K * (pctAvailable));

    if (debugit)
    {
        FloatS1D spec = 10.0 * MATH.Log(MATH.PowerFFT(composite) + 1e-18);
        VSAPlotter::PLOT.BasicLine("sadf", "Asd", "sdf", spec);
    }

    composite += (PilotTone19K * m_PilotDevPct);

    if (m_Normalization)
        composite /= MATH.Max(MATH.Abs(composite));

    if (debugit)
        VSAPlotter::PLOT.BasicLine("Composite", "caomp", "ccp", composite);

    FloatS1D integrated;
    MD_MATH.Integrate(composite, integrated);
    integrated = integrated / m_SampleRate * 2.0 * MATH.Rad(FloatS(180.0)) * m_TotalDeviationHz;

    FloatS1D cplx;
    FloatS1D ia, qa;
    MD_MATH.CosSin(integrated, cplx);
    MD_MATH.DeInterleaveComplex(cplx, ia, qa);

    RfPowerSpectrum spec;
    FloatM1D        cplxm = cplx;
    spec.CreateFromCplxTime(cplxm, m_SampleRate, 1e3, 0.0);

    ObwResults res = spec.GetObw(99.0);

    if (debugit)
        spec.Plot("FM MPX");

    FloatS bw = res.OccupiedBandwidth[*ActiveSites.Begin()];

    SetBaseBandArrays(ia, qa, m_SampleRate, bw, 0.0);

    if (debugit)
    {
        VSAPlotter::PLOT.BasicLine("FmGen2", "TonesAndPilots", "l+R", LeftPlusRightTone);
        VSAPlotter::PLOT.BasicLine("FmGen2", "TonesAndPilots2", "l-R", LeftMinusRightTone);
        VSAPlotter::PLOT.BasicLine("FmGen2", "TonesAndPilots3", "mod", modulated38K);
    }
}

    }; // namespace APPS
};     // namespace UTL         
