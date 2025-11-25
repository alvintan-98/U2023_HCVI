///////////////////////////////////////////////////////////////////
// Name:          ModDemodDot11.cpp
// Purpose:       802.11a/g/n Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Aug 30, 2011   Created
// 1.1           Sep 29, 2011   Added check for zero size before grabbing array
// pointers
// 1.2           Oct 3, 2011    Added the deshuffle calls
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodBQpsk.h"
#include "ModDemodBQpskData.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include <math.h>
#include <stdio.h>
#include <vector>

#include "demod_BQPSK.h"

#include "FftwImpl.h"

using namespace std;

namespace UTL {
    namespace APPS {
/*
 *  Internal class used to hold debug arrays for plotting
 */

class BqpskPlotData
{
  public:
    BqpskPlotData(){};
    ~BqpskPlotData(){};

    FloatM1D decimatedCplxMeasured;
    FloatM1D cplxMeasured;
    FloatM1D decimatedCplxIdeal;
    FloatM1D syncSearchArray;
    FloatM1D evmVsSymbol;
    FloatM1D magErrorVsSymbol;
    FloatM1D phaseErrorVsSymbol;
    FloatM   evmRmsPct;
    FloatM   offsetEvmRmsPct;
    FloatM   frequencyError;
    FloatM   IQGainImbalance;
    FloatM   IQOriginOffset;
    FloatM   rmsPhaseError;
    FloatM   rmsMagError;
    BoolS    zeroIF;
};

void *do_bqpsk_demod(void *bqpsk_data)
{
    bqpsk_data_struct *data       = (bqpsk_data_struct *)bqpsk_data;
    BQpskDemod_t       BQpskDemod = (BQpskDemod_t)data->demod_function;

    if (BQpskDemod == NULL)
    {
        DemodBqpskDbl(data->carrier_sig, data->sig_len, data->filter_taps, data->fil_len, data->data_rate,
                      data->oversampling, data->data_complex, data->data, data->freq_correction, data->burst_detect,
                      data->bypass_filter, data->fftAlgo);
    }
    else
    {

        BQpskDemod(data->carrier_sig, data->sig_len, data->filter_taps, data->fil_len, data->data_rate,
                   data->oversampling, data->data_complex, data->data, data->freq_correction, data->burst_detect,
                   data->bypass_filter, data->fftAlgo);
    }

    return (NULL);
}

ModDemodBQpsk::ModDemodBQpsk()
    : m_pluginAccess(false)
{
}

ModDemodBQpsk::~ModDemodBQpsk() {}

/*
 * Demodulate signal and compute evm
 */
IntS ModDemodBQpsk::BQpskDemod(FloatM1D &measArray, FloatS1D &filterArray, const BqpskModType MOD_TYPE,
                               const FloatS sample_rate, const UnsignedS oversamplingRatio,
                               const BqpskDataTypeS DATA_TYPE, const BqpskFreqCorrectionS FREQ_CORR,
                               BqpskEvmData &evmResults, const BoolS &enablePlots, const StringS &plotTag)
{

    if (!m_pluginAccess.GetLibsLoaded())
    {
        m_pluginAccess.LoadLibraries();
    }

    void *lib_function = NULL;
    lib_function       = m_pluginAccess.GetLibFunction("DemodBqpskDbl");

    if (!lib_function)
    {
        // fprintf(stderr, "ModDemodBQpsk: ERROR Demodulation Function Not
        // Found!\n");
        // return(-1);
    }

    int NumSites = ActiveSites.GetNumSites();
    int arySz    = measArray.GetSize();

    if (oversamplingRatio < 2)
    {
        fprintf(stderr, "ModDemodBQpsk::BQpskDemod -> OversamplingRatio must be "
                        "greater than 2\n");
        return -1;
    }

    vector<bqpsk_data_struct> bqpsk_data;
    vector<pthread_t>         demod_thread;
    vector<pthread_attr_t>    demod_thread_attrib;
    vector<BqpskData>         bqpsk_debug_results;
    BqpskPlotData             plotData;

    std::vector<wFft> Ffts(NumSites, wFft());

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    double *not_needed = NULL;

    bqpsk_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);
    bqpsk_debug_results.resize(NumSites);

    // Size the constellation array
    if (DATA_TYPE == BQPSK_DATA_REAL)
    {
        evmResults.constellation.Resize((measArray.GetSize() / oversamplingRatio) * 2);
    }
    else
    {
        evmResults.constellation.Resize(measArray.GetSize() / 2);
    }

    // Size the plot arrays
    if (enablePlots)
    {
        plotData.evmVsSymbol.Resize(arySz);
        plotData.cplxMeasured.Resize(arySz);
        plotData.magErrorVsSymbol.Resize(arySz);
        plotData.phaseErrorVsSymbol.Resize(arySz);
        plotData.decimatedCplxIdeal.Resize(arySz);
        plotData.decimatedCplxMeasured.Resize(arySz);
    }

    //////////
    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        bqpsk_data[sitecount].sig_len = measArray[*siterator].GetSize();
        bqpsk_data[sitecount].fil_len = filterArray.GetSize();

        if (bqpsk_data[sitecount].fil_len > 0)
            bqpsk_data[sitecount].bypass_filter = false;

        bqpsk_data[sitecount].carrier_sig = NULL;
        bqpsk_data[sitecount].filter_taps = NULL;

        bqpsk_data[sitecount].oversampling = oversamplingRatio;

        if (DATA_TYPE == BQPSK_DATA_REAL)
            bqpsk_data[sitecount].data_complex = 0;
        else
            bqpsk_data[sitecount].data_complex = 1;

        bqpsk_data[sitecount].burst_detect = 0;

        if (MOD_TYPE == MOD_TYPE_BPSK)
            bqpsk_data[sitecount].data_rate = 1;
        else
            bqpsk_data[sitecount].data_rate = 2; // QPSK

        if (FREQ_CORR == BQPSK_FREQ_CORR_ON)
            bqpsk_data[sitecount].freq_correction = 2;
        else
            bqpsk_data[sitecount].freq_correction = 1;

        // For now no pretty plots, just null these guys out

        bqpsk_debug_results[sitecount].decimatedCplxMeasured = NULL;
        bqpsk_debug_results[sitecount].CplxMeasured          = NULL;
        bqpsk_debug_results[sitecount].decimatedCplxIdeal    = NULL;
        bqpsk_debug_results[sitecount].evmVsSymbol           = NULL;
        bqpsk_debug_results[sitecount].magErrorVsSymbol      = NULL;
        bqpsk_debug_results[sitecount].phaseErrorVsSymbol    = NULL;

        bqpsk_debug_results[sitecount].decimatedCplxMeasuredSize = 0;
        bqpsk_debug_results[sitecount].CplxMeasuredSize          = 0;
        bqpsk_debug_results[sitecount].decimatedCplxIdealSize    = 0;
        bqpsk_debug_results[sitecount].evmVsSymbolSize           = 0;
        bqpsk_debug_results[sitecount].magErrorVsSymbolSize      = 0;
        bqpsk_debug_results[sitecount].phaseErrorVsSymbolSize    = 0;

        if (evmResults.constellation[*siterator].GetSize())
        {

            evmResults.constellation[*siterator].GetPointers(bqpsk_debug_results[sitecount].decimatedCplxMeasured,
                                                             not_needed);
            bqpsk_debug_results[sitecount].decimatedCplxMeasuredSize = evmResults.constellation[*siterator].GetSize();
        }

        bqpsk_data[sitecount].data = &bqpsk_debug_results[sitecount];
        /*
         *  DEBUG ARRAYS (for plotting)
         *  i.e.  The user wants a super-cool VSA-like display
         *  Create the necessary SVs and assign them to structure pointers
         */
        if (enablePlots)
        {
            int arySz = measArray.GetSize();

            plotData.cplxMeasured[*siterator].GetPointers(bqpsk_data[sitecount].data->CplxMeasured, not_needed);
            plotData.decimatedCplxMeasured[*siterator].GetPointers(bqpsk_data[sitecount].data->decimatedCplxMeasured,
                                                                   not_needed);
            plotData.decimatedCplxIdeal[*siterator].GetPointers(bqpsk_data[sitecount].data->decimatedCplxIdeal,
                                                                not_needed);
            plotData.evmVsSymbol[*siterator].GetPointers(bqpsk_data[sitecount].data->evmVsSymbol, not_needed);
            plotData.magErrorVsSymbol[*siterator].GetPointers(bqpsk_data[sitecount].data->magErrorVsSymbol, not_needed);
            plotData.phaseErrorVsSymbol[*siterator].GetPointers(bqpsk_data[sitecount].data->phaseErrorVsSymbol,
                                                                not_needed);

            bqpsk_data[sitecount].data->decimatedCplxIdealSize    = arySz;
            bqpsk_data[sitecount].data->decimatedCplxMeasuredSize = arySz;
            bqpsk_data[sitecount].data->CplxMeasuredSize          = arySz;
            bqpsk_data[sitecount].data->evmVsSymbolSize           = arySz;
            bqpsk_data[sitecount].data->magErrorVsSymbolSize      = arySz;
            bqpsk_data[sitecount].data->phaseErrorVsSymbolSize    = arySz;
        }

        if (bqpsk_data[sitecount].sig_len)
            measArray[*siterator].GetPointers(bqpsk_data[sitecount].carrier_sig, not_needed);

        if (bqpsk_data[sitecount].fil_len)
            filterArray.GetPointers(bqpsk_data[sitecount].filter_taps, not_needed);

        bqpsk_data[sitecount].fftAlgo = &Ffts[sitecount];

        bqpsk_data[sitecount].demod_function = lib_function;
        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_bqpsk_demod,
                                          &bqpsk_data[sitecount]);
        }
        else
        {

            do_bqpsk_demod(&bqpsk_data[sitecount]);
        }
    }

    // Join site threads and copy data back into structure
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);

        evmResults.evm[*siterator]           = bqpsk_debug_results[sitecount].evmRmsPct;
        evmResults.freqError[*siterator]     = bqpsk_debug_results[sitecount].frequencyError;
        evmResults.GainImbalance[*siterator] = bqpsk_debug_results[sitecount].IQGainImbalance;
        evmResults.OriginOffset[*siterator]  = bqpsk_debug_results[sitecount].IQOriginOffset;
        evmResults.PhaseError[*siterator]    = bqpsk_debug_results[sitecount].rmsPhaseError;
        evmResults.MagError[*siterator]      = bqpsk_debug_results[sitecount].rmsMagError;

        // Copy results into plot debug class
        if (enablePlots)
        {
            plotData.evmRmsPct[*siterator] = bqpsk_data[sitecount].data->evmRmsPct;

            if (DATA_TYPE == BQPSK_DATA_REAL)
                plotData.frequencyError[*siterator] =
                    (bqpsk_data[sitecount].data->frequencyError * (sample_rate / arySz)) - (sample_rate / 4.0);
            else
                plotData.frequencyError[*siterator] =
                    bqpsk_data[sitecount].data->frequencyError * (sample_rate / (arySz / 2.0));

            //  plotData.frequencyError[*siterator]  =
            //  bqpsk_data[sitecount].data->frequencyError;
            plotData.rmsMagError[*siterator]     = log10(bqpsk_data[sitecount].data->rmsMagError) * 20.0;
            plotData.rmsPhaseError[*siterator]   = bqpsk_data[sitecount].data->rmsPhaseError;
            plotData.IQGainImbalance[*siterator] = bqpsk_data[sitecount].data->IQGainImbalance;
            plotData.IQOriginOffset[*siterator]  = bqpsk_data[sitecount].data->IQOriginOffset;
        }

        // printf(" EVM RESULTS = %f\n",
        // evmResults.evm[*siterator].GetScalarValue());
        // printf(" Size = %u\n", evmResults.constellation[*siterator].GetSize());
        // printf(" Size = %u\n",
        // bqpsk_debug_results[sitecount].decimatedCplxMeasuredSize);
        // printf(" Evm Vs Symbol Size = %u\n",
        // bqpsk_debug_results[sitecount].evmVsSymbolSize);
        //  evmDataStruct.offsetEvm[*siterator] =
        //  zigbee_data[sitecount].out_data[1];
        // evmDataStruct.freqError[*siterator] = zigbee_data[sitecount].out_data[2];
    }

    // VSAPlotter::PLOT.Constellation("Test", "Test2", "constel",
    // evmResults.constellation);

    // Plot (if requested)
    if (enablePlots)
    {
        // Resize plot arrays to actual sizes
        plotData.decimatedCplxIdeal.Resize(bqpsk_data[0].data->decimatedCplxIdealSize, SV_CONTENT_KEEP);
        plotData.decimatedCplxMeasured.Resize(bqpsk_data[0].data->decimatedCplxMeasuredSize, SV_CONTENT_KEEP);
        plotData.evmVsSymbol.Resize(bqpsk_data[0].data->evmVsSymbolSize, SV_CONTENT_KEEP);
        plotData.magErrorVsSymbol.Resize(bqpsk_data[0].data->magErrorVsSymbolSize, SV_CONTENT_KEEP);
        plotData.phaseErrorVsSymbol.Resize(bqpsk_data[0].data->phaseErrorVsSymbolSize, SV_CONTENT_KEEP);

        // Check if ifFreq was DC and set zeroIF boolean
        plotData.zeroIF = true;
        if (DATA_TYPE == BQPSK_DATA_REAL)
            plotData.zeroIF = false;

        ModDemodBQpsk::Plot(measArray, plotData, plotTag);
    }

    return (0);
}

/*
 *  INTERNAL USE - Plotting function called by the EVM method
 */
void ModDemodBQpsk::Plot(const FloatM1D &timeArray, const BqpskPlotData &plotData, const StringS &optionalPlotID)
{
    StringS workspaceName;
    char    buff[1000];

    if (optionalPlotID != "")
    {
        workspaceName = optionalPlotID + "BQPSK DEMOD";
    }
    else
    {
        workspaceName = "BQPSK DEMOD";
    }

    // Create frequency domain data
    FloatM1D freqDomain(timeArray.GetSize());
    FloatM1D freqDomainShift(timeArray.GetSize());
    FloatS1D hanningWindow;
    if (plotData.zeroIF)
    {
        hanningWindow.Resize(timeArray.GetSize() / 2);
        hanningWindow = MATH.HannWindow(hanningWindow.GetSize());
        freqDomain    = MATH.UpSample(hanningWindow, 2, UP_SAMPLE_ZERO_ORDER_HOLD);
        freqDomain *= timeArray;
        freqDomain = MATH.ComplexPowerFFT(freqDomain) + 1e-12;
        MD_MATH.FftShift(freqDomain, freqDomainShift);
    }
    else
    {
        hanningWindow.Resize(timeArray.GetSize());
        hanningWindow = MATH.HannWindow(hanningWindow.GetSize());
        freqDomain    = hanningWindow;
        freqDomain *= timeArray;
        freqDomain      = MATH.PowerFFT(freqDomain) + 1e-12;
        freqDomainShift = freqDomain;
    }
    freqDomainShift = CONV.VoltsTodBm(MATH.Sqrt(freqDomainShift / 2.0), FloatM(50.0));
    freqDomainShift -= MATH.Max(freqDomainShift); // dBc

    // De-interleave complex
    FloatM1D iArray(plotData.cplxMeasured.GetSize() / 2);
    FloatM1D qArray(plotData.cplxMeasured.GetSize() / 2);
    FloatM1D iSampArray(plotData.cplxMeasured.GetSize() / 2, 0.0);
    FloatM1D qSampArray(plotData.cplxMeasured.GetSize() / 2, 0.0);

    MD_MATH.DeInterleaveComplex(plotData.cplxMeasured, iArray, qArray);

    /*
     *  Create HTML text for the numerical display
     */
    StringS htmlText;

    htmlText = "<html><head></head><body bgcolor=\"black\"><p>&nbsp;</p>";
    htmlText += "<table border=\"0\" cellspacing=\"2\" cellpadding=\"2\" "
                "align=\"left\"><caption>Summary</caption>";

    // Site column text
    htmlText += "<tbody><tr><td>&nbsp;</td><font color=\"yellow\">";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">Site %d&nbsp;&nbsp;&nbsp;&nbsp;</td>", iter.GetValue());
        htmlText += buff;
    }
    htmlText += "</font></tr>";

    // EVM (rms)
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">EVM (rms)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f%%</td>", plotData.evmRmsPct[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";
    htmlText += "<font color=\"white\">";
    //    // Offset EVM
    //    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Offset EVM
    //    (rms)</td>";
    //    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //    {
    //        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f%</td>",
    //        plotData.offsetEvmRmsPct[*iter].GetScalarValue());
    //        htmlText += buff;
    //    }
    //    htmlText += "</tr>";

    // Frequency Error
    htmlText += "<tr><td nowrap=\"nowrap\">Frequency Error</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.1fHz</td>", plotData.frequencyError[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

    // IQ Gain Imbalance
    htmlText += "<tr><td nowrap=\"nowrap\">IQ Gain imbalance &nbsp;&nbsp;&nbsp;</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2fdB</td>", plotData.IQGainImbalance[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

    // IQ Origin offset
    htmlText += "<tr><td nowrap=\"nowrap\">IQ Origin offset</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.1fdB</td>", plotData.IQOriginOffset[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

    // Mag error (rms)
    htmlText += "<tr><td nowrap=\"nowrap\">Mag error (rms)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.1fdB</td>", plotData.rmsMagError[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

    // Phase error (rms)
    htmlText += "<tr><td nowrap=\"nowrap\">Phase error</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.1fdeg</td>", plotData.rmsPhaseError[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";

    // Plot
    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black
    if (false)
    {
        VSAPlotter::PLOT.BasicLine(workspaceName, "Time Domain", "time domain", timeArray);
        VSAPlotter::PLOT.BasicLine(workspaceName, "Frequency Domain", "freq domain", freqDomainShift);
        VSAPlotter::PLOT.BasicLine(workspaceName, "EVM vs Symbol", "evmVsSymbol", plotData.evmVsSymbol * 100);
        VSAPlotter::PLOT.BasicLine(workspaceName, "Mag Error vs Symbol", "magErrorVsSymbol", plotData.magErrorVsSymbol);
        VSAPlotter::PLOT.Constellation(workspaceName, "Constellation", "constellation", plotData.decimatedCplxMeasured);
        VSAPlotter::PLOT.Constellation(workspaceName, "Constellation", "constellation ideal",
                                       plotData.decimatedCplxIdeal);
        VSAPlotter::PLOT.BasicLine(workspaceName, "Phase Error vs Symbol", "phaseErrorVsSymbol",
                                   plotData.phaseErrorVsSymbol);
        VSAPlotter::PLOT.BasicLine(workspaceName, "Complex Measured", "iMeasured", iArray);
        VSAPlotter::PLOT.BasicLine(workspaceName, "Complex Measured", "qMeasured", qArray);
        VSAPlotter::PLOT.Text(workspaceName, "Results", htmlText);
    }
    else
    {
        VSAPlotter::PlotConfiguration pconfig = VSAPlotter::PLOT.GetConfigConstellation();
        //    pconfig.dataconfig.Type = PAIRS_LINE_PLOT;
        //    VSAPlotter::PLOT.LockedXY      (workspaceName, "Constellation",
        //    "trajectory",           plotData.cplxMeasured,           0,  0, 20,
        //    50, pconfig);
        pconfig.dataconfig.Type = PAIRS_PLUSES_PLOT;
        VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellation", plotData.decimatedCplxMeasured, 0, 0,
                                  20, 50, pconfig);
        pconfig.dataconfig.Type = PAIRS_CIRCLES_PLOT;
        VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellation ideal", plotData.decimatedCplxIdeal, 0,
                                  0, 20, 50, pconfig);
        VSAPlotter::PLOT.LockedLine(workspaceName, "Frequency Domain", "freq domain", freqDomainShift, 21, 0, 25, 50);
        VSAPlotter::PLOT.LockedLine(workspaceName, "Complex Measured", "iMeasured", iArray, 0, 50, 46, 50);
        VSAPlotter::PLOT.LockedLine(workspaceName, "Complex Measured", "qMeasured", qArray, 0, 50, 46, 50);
        VSAPlotter::PLOT.LockedLine(workspaceName, "EVM vs Symbol", "evmVsSymbol", plotData.evmVsSymbol * 100, 47, 0,
                                    23, 33);
        VSAPlotter::PLOT.LockedLine(workspaceName, "Mag Error vs Symbol", "magErrorVsSymbol", plotData.magErrorVsSymbol,
                                    47, 33, 23, 33);
        VSAPlotter::PLOT.LockedLine(workspaceName, "Phase Error vs Symbol", "phaseErrorVsSymbol",
                                    plotData.phaseErrorVsSymbol, 47, 66, 23, 34);
        VSAPlotter::PLOT.LockedHTML(workspaceName, "Results", htmlText, 71, 0, 28, 100);
    }
}

    }; // namespace APPS
};     // namespace UTL         
