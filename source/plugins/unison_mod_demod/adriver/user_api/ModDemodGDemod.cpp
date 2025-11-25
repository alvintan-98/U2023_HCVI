///////////////////////////////////////////////////////////////////
// Name:          ModDemodGDemod.cpp
// Purpose:       GDEMOD Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Sep 5, 2014   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodGDemod.h"
#include "FftwImpl.h"
#include "ModDemodGDemodData.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "UTL_ModDemodPowerSpectrum.h"
#include "g_demod.h"
#include <stdio.h>
#include <vector>

using namespace std;

namespace UTL {
    namespace APPS {

void *do_gdemod_demod(void *gdemod_data)
{
    gdemod_data_struct *data   = (gdemod_data_struct *)gdemod_data;
    GDemod_t            GDemod = (GDemod_t)data->demod_function;
    if (GDemod == NULL)
    {

        GDemodDbl(data->meas_ary, data->MSR_SZ, data->F_if, data->sample_rate, data->osr, data->i_ary, data->I_SZ,
                  data->q_ary, data->Q_SZ, data->filter, data->FILTER_SZ, data->spectrum, data->SPECTRUM_SZ,
                  data->results, data->constellation, data->CONSTELLATION_SZ, data->fftAlgo);
    }
    else
    {
        GDemod(data->meas_ary, data->MSR_SZ, data->F_if, data->sample_rate, data->osr, data->i_ary, data->I_SZ,
               data->q_ary, data->Q_SZ, data->filter, data->FILTER_SZ, data->spectrum, data->SPECTRUM_SZ, data->results,
               data->constellation, data->CONSTELLATION_SZ, data->fftAlgo);
    }
    return (NULL);
}

ModDemodGDemod::ModDemodGDemod()
    : m_pluginAccess(false)
{
}
ModDemodGDemod::~ModDemodGDemod() {}
IntS ModDemodGDemod::Evm(FloatM1D &measure_array, FloatM1D &i_ideal, FloatM1D &q_ideal, FloatM1D &spectrum,
                         FloatM1D &filter, const FloatS &sample_rate, const FloatS &f_if, const IntS &osr,
                         GDemodEvmData &evmResults, const BoolS &enablePlots, const StringS &plotTag)
{

    if (!m_pluginAccess.GetLibsLoaded())
    {
        m_pluginAccess.LoadLibraries();
    }

    void *lib_function = m_pluginAccess.GetLibFunction("GDemodDbl");
    if (!lib_function)
    {
    }

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginAccess.GetExecutionMode();
    //  if(mode == MODE_PARALLEL)
    //      threadit = true;

    int NumSites = ActiveSites.GetNumSites();

    vector<gdemod_data_struct> gdemod_data;
    vector<pthread_t>          demod_thread;
    vector<pthread_attr_t>     demod_thread_attrib;
    vector<int>                threadCreateReturnCodes;

    std::vector<wFft> Ffts(NumSites, wFft());

    double *not_needed = NULL;

    gdemod_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);
    threadCreateReturnCodes.resize(NumSites);

    // Some Error Checking
    if (i_ideal.GetSize() != q_ideal.GetSize())
    {
        fprintf(stderr, "ModDemodGDemod::Evm  ERROR i_ideal and q_ideal must have "
                        "the same dimensions\n");
        return (-1);
    }
    int measSize = measure_array.GetSize();
    int specSize = spectrum.GetSize();
    int filtSize = filter.GetSize();
    if ((measSize != specSize) || (measSize != filtSize) || (specSize != filtSize))
    {
        fprintf(stderr, "ModDemodGDemod::Evm ERROR measure_array, spectrum and "
                        "filter must have the same dimensions\n");
        return (-1);
    }

    if (measSize != i_ideal.GetSize() * osr)
    {
        fprintf(stderr,
                "ModDemodGDemod::Evm ERROR measure_array must be %u times "
                "the size of i_ideal or q_ideal size\n",
                osr.GetScalarValue());
        return (-1);
    }

    if (evmResults.constellation.GetSize() != (measure_array.GetSize() / osr) * 2)
    {
        evmResults.constellation.Resize((measure_array.GetSize() / osr) * 2);
    }

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {

        gdemod_data[sitecount].MSR_SZ           = measure_array[*siterator].GetSize();
        gdemod_data[sitecount].I_SZ             = i_ideal[*siterator].GetSize();
        gdemod_data[sitecount].Q_SZ             = q_ideal[*siterator].GetSize();
        gdemod_data[sitecount].FILTER_SZ        = filter[*siterator].GetSize();
        gdemod_data[sitecount].SPECTRUM_SZ      = spectrum[*siterator].GetSize();
        gdemod_data[sitecount].CONSTELLATION_SZ = evmResults.constellation[*siterator].GetSize();

        gdemod_data[sitecount].meas_ary      = NULL;
        gdemod_data[sitecount].i_ary         = NULL;
        gdemod_data[sitecount].q_ary         = NULL;
        gdemod_data[sitecount].filter        = NULL;
        gdemod_data[sitecount].spectrum      = NULL;
        gdemod_data[sitecount].constellation = NULL;

        if (gdemod_data[sitecount].MSR_SZ)
            measure_array[*siterator].GetPointers(gdemod_data[sitecount].meas_ary, not_needed);

        if (gdemod_data[sitecount].I_SZ)
            i_ideal[*siterator].GetPointers(gdemod_data[sitecount].i_ary, not_needed);

        if (gdemod_data[sitecount].Q_SZ)
            q_ideal[*siterator].GetPointers(gdemod_data[sitecount].q_ary, not_needed);

        if (gdemod_data[sitecount].FILTER_SZ)
            filter[*siterator].GetPointers(gdemod_data[sitecount].filter, not_needed);

        if (gdemod_data[sitecount].SPECTRUM_SZ)
            spectrum[*siterator].GetPointers(gdemod_data[sitecount].spectrum, not_needed);

        if (gdemod_data[sitecount].CONSTELLATION_SZ)
            evmResults.constellation[*siterator].GetPointers(gdemod_data[sitecount].constellation, not_needed);

        gdemod_data[sitecount].F_if        = f_if;
        gdemod_data[sitecount].sample_rate = sample_rate;
        gdemod_data[sitecount].osr         = osr;

        gdemod_data[sitecount].fftAlgo = &Ffts[sitecount];

        gdemod_data[sitecount].demod_function = lib_function;

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_gdemod_demod,
                                          &gdemod_data[sitecount]);
            threadCreateReturnCodes[sitecount] = return_codez;
            if (return_codez)
                fprintf(stderr, "ERROR: Failed to create GDEMOD thread!\n");

            int retv = pthread_attr_destroy(&demod_thread_attrib[sitecount]);
            if (retv)
                fprintf(stderr, "Error destroying attributes\n");
        }
        else
        {
            do_gdemod_demod(&gdemod_data[sitecount]);
            threadCreateReturnCodes[sitecount] = 1;
        }
    }

    //  if(evm_results.GetSize() != 2)
    //  {
    //      evm_results.Resize(2);
    //  }
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (threadCreateReturnCodes[sitecount] == 0)
        {
            pthread_join(demod_thread[sitecount], NULL);
        }

        // evm_results[*siterator][0] = wcdma_data[sitecount].results[0];
        // evm_results[*siterator][1] = wcdma_data[sitecount].results[1];

        evmResults.evm[*siterator]          = gdemod_data[sitecount].results[0];
        evmResults.originOffset[*siterator] = gdemod_data[sitecount].results[1];
    }

    if (enablePlots)
    {
        PlotDemod(evmResults, measure_array, sample_rate, plotTag);
    }

    return (0);
}
void ModDemodGDemod::PlotDemod(const GDemodEvmData &data, const FloatM1D &timeDomain, const FloatS &sampleRate,
                               const StringS &optionalPlotID)
{

    StringS workspaceName;
    char    buff[1000];

    if (optionalPlotID != "")
    {
        workspaceName = optionalPlotID + "GenericDemod";
    }
    else
    {
        workspaceName = "GenericDemod";
    }

    FloatM1D envelope;
    MD_MATH.Envelope(timeDomain, envelope);
    envelope += 1e-19;
    envelope = MATH.Log(envelope) * 20.0;

    FloatM1D        freqdomainshift;
    FloatM1D        timex(timeDomain);
    RfPowerSpectrum spectrum;
    spectrum.CreateFromRealTime(timex, sampleRate, 10e3, 0.0);

    freqdomainshift = spectrum.GetPowerSpectrumArray();
    freqdomainshift = CONV.VoltsTodBm(MATH.Sqrt(freqdomainshift / 2.0), 50.0);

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
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">RMS EVM (%)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.evm[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    // Origin Offset dB
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Origin "
                "Offset(dB)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.originOffset[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";

    // Plot
    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black

    VSAPlotter::PlotConfiguration pconfig = VSAPlotter::PLOT.GetConfigConstellation();
    pconfig.plotconfig.Title              = "";
    pconfig.plotconfig.SubTitle           = "";
    pconfig.dataconfig.Type               = PAIRS_LINE_PLOT;
    VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellationTransition", data.constellation, 0, 0, 20,
                              50, pconfig);
    pconfig.dataconfig.Type = PAIRS_PLUSES_PLOT;
    VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellationtransition", data.constellation, 0, 0, 20,
                              50, pconfig);

    pconfig                   = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Label = "dBc";
    pconfig.xaxisconfig.Label = "Bin";

    VSAPlotter::PLOT.LockedLine(workspaceName, "Frequency Domain", "freq domain", freqdomainshift, 21, 0, 25, 50,
                                pconfig);

    pconfig.yaxisconfig.Label = "dB";
    pconfig.xaxisconfig.Label = "Sample";

    VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope Measured", "envelope", envelope, 0, 50, 100, 50, pconfig);

    VSAPlotter::PLOT.LockedHTML(workspaceName, "Results", htmlText, 47, 0, 52, 50);
}

    }; // namespace APPS
};     // namespace UTL         
