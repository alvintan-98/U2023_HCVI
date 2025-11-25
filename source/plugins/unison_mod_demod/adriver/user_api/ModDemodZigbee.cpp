///////////////////////////////////////////////////////////////////
// Name:          ModDemodZigbee.cpp
// Purpose:       Zigbee Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2012
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Sep 11, 2012   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodZigbee.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "UTL_ModDemodWaveform.h"
#include "ModDemodZigbeeData.h"
#include "RfConfiguration.h"
#include "ZigBee.h"
#include <math.h>
#include <stdio.h>

#include "FftwImpl.h"


namespace UTL {
    namespace APPS {

/*
 *  Internal class used to hold debug arrays for plotting
 */

class ZigbeePlotData
{
  public:
    ZigbeePlotData(){};
    ~ZigbeePlotData(){};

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

    IntM symStart;
    IntM symStop;
    IntM Osr;
};

void *do_zigbee_demod(void *zigbee_data)
{
    zigbee_data_struct *data = (zigbee_data_struct *)zigbee_data;

    // ZigbeeOqpskDemod_t ZigbeeDemod = (ZigbeeOqpskDemod_t)data->demod_function;
    // if(ZigbeeDemod == NULL)
    // {
    ZigBeeDemod::ZigBeeOqpskDbl(data->in_array, data->IN_SZ, data->IF_freq, data->FS, data->FREQ_CORRECT,
                                data->AnalysisStartSymbol, data->AnalysisNumSymbols, data->out_data, data->OUT_SZ,
                                data->dbg_data, data->calcVersion, data->constellation, data->CON_SZ,
                                data->myDebugStruct, data->fftAlgo);

    // }else
    //{
    //   ZigbeeDemod(data->in_array, data->IN_SZ,  data->IF_freq,  data->FS,
    //   data->FREQ_CORRECT,
    //            data->out_data, data->OUT_SZ, data->dbg_data,
    //            data->constellation, data->CON_SZ,
    //           data->myDebugStruct, data->fftAlgo);
    // }
    return (NULL);
}

ModDemodZigbee::ModDemodZigbee()
    : m_pluginLibAccess(false)
{
    //    printf("Initializing Modulation Library for ZigBee\n");
}

ModDemodZigbee::~ModDemodZigbee() {}

IntS ModDemodZigbee::EvmV2(FloatM1D measArray, const FloatS ifFreq, const FloatS sampleRate, ZigbeeDemodOptions opts,
                           ZigbeeEvmData &evmDataStruct, const BoolS &enablePlots, const StringS &plotTag)
{

    void *lib_function = NULL;
    int   NumSites     = ActiveSites.GetNumSites();
    int   arySz        = measArray.GetSize();

    FloatM1D                   evmResults(4);
    vector<zigbee_data_struct> zigbee_data;
    vector<pthread_t>          demod_thread;
    vector<pthread_attr_t>     demod_thread_attrib;
    vector<int>                return_values;
    ZigbeePlotData             plotData;

    std::vector<wFft> zFfts(NumSites);
    for (size_t i = 0; i < NumSites; ++i)
    {
        wFft mfft;
        zFfts[i] = mfft;
    }

    double *not_needed = NULL;

    zigbee_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginLibAccess.GetExecutionMode();
    // if(mode == MODE_PARALLEL)
    //    threadit = true;

    // Check input array

    // Size the constellation array
    if (ifFreq == 0.0)
    {
        evmDataStruct.constellation.Resize(measArray.GetSize() / 4);
    }
    else
    {
        evmDataStruct.constellation.Resize(measArray.GetSize() / 2);
    }

    // Size the plot arrays
    if (enablePlots)
    {
        plotData.evmVsSymbol.Resize(arySz);
        plotData.cplxMeasured.Resize(arySz);
        plotData.syncSearchArray.Resize(arySz);
        plotData.magErrorVsSymbol.Resize(arySz);
        plotData.phaseErrorVsSymbol.Resize(arySz);
        plotData.decimatedCplxIdeal.Resize(arySz);
        plotData.decimatedCplxMeasured.Resize(arySz);
    }
    //////////////

    //////////
    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        zigbee_data[sitecount].IN_SZ         = measArray[*siterator].GetSize();
        zigbee_data[sitecount].OUT_SZ        = 4; // evmResults[*siterator].GetSize();
        zigbee_data[sitecount].CON_SZ        = evmDataStruct.constellation[*siterator].GetSize();
        zigbee_data[sitecount].in_array      = NULL;
        zigbee_data[sitecount].out_data      = NULL;
        zigbee_data[sitecount].constellation = NULL;
        zigbee_data[sitecount].myDebugStruct = NULL; // Preset this debug structure to NULL.  We'll allocate it below
                                                     // if the user enables debug plots.

        if (zigbee_data[sitecount].IN_SZ)
            measArray[*siterator].GetPointers(zigbee_data[sitecount].in_array, not_needed);

        if (zigbee_data[sitecount].OUT_SZ)
            evmResults[*siterator].GetPointers(zigbee_data[sitecount].out_data, not_needed);

        if (zigbee_data[sitecount].CON_SZ)
            evmDataStruct.constellation[*siterator].GetPointers(zigbee_data[sitecount].constellation, not_needed);

        zigbee_data[sitecount].dbg_data = NULL;
        zigbee_data[sitecount].FS       = sampleRate;
        zigbee_data[sitecount].IF_freq  = ifFreq;

        if (opts.FrequencyCorrection == ZIGBEE_FREQ_CORR_ON)
            zigbee_data[sitecount].FREQ_CORRECT = 1;
        else
            zigbee_data[sitecount].FREQ_CORRECT = 0;

        zigbee_data[sitecount].AnalysisStartSymbol = opts.AnalysisStartSymbol;
        zigbee_data[sitecount].AnalysisNumSymbols  = opts.AnalysisNumSymbols;

        zigbee_data[sitecount].calcVersion = 2;
        zigbee_data[sitecount].fftAlgo     = &zFfts[sitecount];

        /*
         *  DEBUG ARRAYS (for plotting)
         *  i.e.  The user wants a super-cool VSA-like display
         *  Create the necessary SVs and assign them to structure pointers
         */
        if (enablePlots)
        {
            int arySz = measArray.GetSize();

            zigbee_data[sitecount].myDebugStruct = new ZigbeeDebugData;
            plotData.cplxMeasured[*siterator].GetPointers(zigbee_data[sitecount].myDebugStruct->CplxMeasured,
                                                          not_needed);
            plotData.decimatedCplxMeasured[*siterator].GetPointers(
                zigbee_data[sitecount].myDebugStruct->decimatedCplxMeasured, not_needed);
            plotData.decimatedCplxIdeal[*siterator].GetPointers(
                zigbee_data[sitecount].myDebugStruct->decimatedCplxIdeal, not_needed);
            plotData.syncSearchArray[*siterator].GetPointers(zigbee_data[sitecount].myDebugStruct->syncSearchArray,
                                                             not_needed);
            plotData.evmVsSymbol[*siterator].GetPointers(zigbee_data[sitecount].myDebugStruct->evmVsSymbol, not_needed);
            plotData.magErrorVsSymbol[*siterator].GetPointers(zigbee_data[sitecount].myDebugStruct->magErrorVsSymbol,
                                                              not_needed);
            plotData.phaseErrorVsSymbol[*siterator].GetPointers(
                zigbee_data[sitecount].myDebugStruct->phaseErrorVsSymbol, not_needed);

            zigbee_data[sitecount].myDebugStruct->decimatedCplxIdealSize    = arySz;
            zigbee_data[sitecount].myDebugStruct->decimatedCplxMeasuredSize = arySz;
            zigbee_data[sitecount].myDebugStruct->CplxMeasuredSize          = arySz;
            zigbee_data[sitecount].myDebugStruct->syncSearchArraySize       = arySz;
            zigbee_data[sitecount].myDebugStruct->evmVsSymbolSize           = arySz;
            zigbee_data[sitecount].myDebugStruct->magErrorVsSymbolSize      = arySz;
            zigbee_data[sitecount].myDebugStruct->phaseErrorVsSymbolSize    = arySz;
        }

        zigbee_data[sitecount].demod_function = lib_function;
        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_zigbee_demod,
                                          &zigbee_data[sitecount]);
        }
        else
        {

            do_zigbee_demod(&zigbee_data[sitecount]);
        }
    }

    // Join site threads and copy data back into structure
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);

        evmDataStruct.evm[*siterator]       = zigbee_data[sitecount].out_data[0];
        evmDataStruct.offsetEvm[*siterator] = zigbee_data[sitecount].out_data[1];
        evmDataStruct.freqError[*siterator] = zigbee_data[sitecount].out_data[2];

        // Copy results into plot debug class
        if (enablePlots)
        {
            plotData.evmRmsPct[*siterator]       = zigbee_data[sitecount].myDebugStruct->evmRmsPct;
            plotData.offsetEvmRmsPct[*siterator] = zigbee_data[sitecount].myDebugStruct->offsetEvmRmsPct;
            plotData.frequencyError[*siterator]  = zigbee_data[sitecount].myDebugStruct->frequencyError;
            plotData.rmsMagError[*siterator]     = log10(zigbee_data[sitecount].myDebugStruct->rmsMagError) * 20.0;
            plotData.rmsPhaseError[*siterator]   = zigbee_data[sitecount].myDebugStruct->rmsPhaseError;
            plotData.IQGainImbalance[*siterator] = zigbee_data[sitecount].myDebugStruct->IQGainImbalance;
            plotData.IQOriginOffset[*siterator]  = zigbee_data[sitecount].myDebugStruct->IQOriginOffset;

            plotData.symStart[*siterator] = zigbee_data[sitecount].myDebugStruct->symStart;
            plotData.symStop[*siterator]  = zigbee_data[sitecount].myDebugStruct->symStop;
            plotData.Osr[*siterator]      = (int)MATH.Round(sampleRate / 2e6);
        }
    }
    // printf("Before plot\n");
    // Plot (if requested)
    if (enablePlots)
    {
        // Resize plot arrays to actual sizes
        plotData.decimatedCplxIdeal.Resize(zigbee_data[0].myDebugStruct->decimatedCplxIdealSize, SV_CONTENT_KEEP);
        plotData.decimatedCplxMeasured.Resize(zigbee_data[0].myDebugStruct->decimatedCplxMeasuredSize, SV_CONTENT_KEEP);
        plotData.evmVsSymbol.Resize(zigbee_data[0].myDebugStruct->evmVsSymbolSize, SV_CONTENT_KEEP);
        plotData.magErrorVsSymbol.Resize(zigbee_data[0].myDebugStruct->magErrorVsSymbolSize, SV_CONTENT_KEEP);
        plotData.phaseErrorVsSymbol.Resize(zigbee_data[0].myDebugStruct->phaseErrorVsSymbolSize, SV_CONTENT_KEEP);

        // Check if ifFreq was DC and set zeroIF boolean
        if (ifFreq == 0.0)
            plotData.zeroIF = true;
        else
            plotData.zeroIF = false;

        ModDemodZigbee::Plot(measArray, plotData, plotTag);

        for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
        {
            delete zigbee_data[sitecount].myDebugStruct;
        }
    }

    // printf("After plot\n");
    return (0);
}

IntS ModDemodZigbee::Evm(FloatM1D measArray, const FloatS ifFreq, const FloatS sampleRate,
                         const ZigBeeFreqCorrectionS FREQ_CORR, ZigbeeEvmData &evmDataStruct, const BoolS &enablePlots,
                         const StringS &plotTag)
{
    // if(!m_pluginLibAccess.GetLibsLoaded())
    //{
    // m_pluginLibAccess.LoadLibraries();
    //}

    // void *lib_function = NULL;
    // lib_function = m_pluginLibAccess.GetLibFunction("ZigBeeOqpskDbl");

    // if(!lib_function)
    //{
    ////fprintf(stderr, "ZigbeeEVM: Warning Demodulation Function Not Found!\n");

    //}

    int NumSites = ActiveSites.GetNumSites();
    int arySz    = measArray.GetSize();

    FloatM1D                   evmResults(4);
    vector<zigbee_data_struct> zigbee_data;
    vector<pthread_t>          demod_thread;
    vector<pthread_attr_t>     demod_thread_attrib;
    vector<int>                return_values;
    ZigbeePlotData             plotData;

    std::vector<wFft> zFfts(NumSites);
    for (size_t i = 0; i < NumSites; ++i)
    {
        wFft ft;
        zFfts[i] = ft;
    }

    double *not_needed = NULL;

    zigbee_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginLibAccess.GetExecutionMode();
    // if(mode == MODE_PARALLEL)
    //    threadit = true;

    // Check input array

    // Size the constellation array
    if (ifFreq == 0.0)
    {
        evmDataStruct.constellation.Resize(measArray.GetSize() / 4);
    }
    else
    {
        evmDataStruct.constellation.Resize(measArray.GetSize() / 2);
    }

    // Size the plot arrays
    if (enablePlots)
    {
        plotData.evmVsSymbol.Resize(arySz);
        plotData.cplxMeasured.Resize(arySz);
        plotData.syncSearchArray.Resize(arySz);
        plotData.magErrorVsSymbol.Resize(arySz);
        plotData.phaseErrorVsSymbol.Resize(arySz);
        plotData.decimatedCplxIdeal.Resize(arySz);
        plotData.decimatedCplxMeasured.Resize(arySz);
    }
    //////////////

    //////////
    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        zigbee_data[sitecount].IN_SZ         = measArray[*siterator].GetSize();
        zigbee_data[sitecount].OUT_SZ        = 4; // evmResults[*siterator].GetSize();
        zigbee_data[sitecount].CON_SZ        = evmDataStruct.constellation[*siterator].GetSize();
        zigbee_data[sitecount].in_array      = NULL;
        zigbee_data[sitecount].out_data      = NULL;
        zigbee_data[sitecount].constellation = NULL;
        zigbee_data[sitecount].myDebugStruct = NULL; // Preset this debug structure to NULL.  We'll allocate it below
                                                     // if the user enables debug plots.

        if (zigbee_data[sitecount].IN_SZ)
            measArray[*siterator].GetPointers(zigbee_data[sitecount].in_array, not_needed);

        if (zigbee_data[sitecount].OUT_SZ)
            evmResults[*siterator].GetPointers(zigbee_data[sitecount].out_data, not_needed);

        if (zigbee_data[sitecount].CON_SZ)
            evmDataStruct.constellation[*siterator].GetPointers(zigbee_data[sitecount].constellation, not_needed);

        zigbee_data[sitecount].dbg_data = NULL;
        zigbee_data[sitecount].FS       = sampleRate;
        zigbee_data[sitecount].IF_freq  = ifFreq;

        if (FREQ_CORR == ZIGBEE_FREQ_CORR_ON)
            zigbee_data[sitecount].FREQ_CORRECT = 1;
        else
            zigbee_data[sitecount].FREQ_CORRECT = 0;

        zigbee_data[sitecount].AnalysisStartSymbol = -1;
        zigbee_data[sitecount].AnalysisNumSymbols  = -1;

        zigbee_data[sitecount].calcVersion = 1;
        zigbee_data[sitecount].fftAlgo     = &zFfts[sitecount];
        /*
         *  DEBUG ARRAYS (for plotting)
         *  i.e.  The user wants a super-cool VSA-like display
         *  Create the necessary SVs and assign them to structure pointers
         */
        if (enablePlots)
        {
            int arySz = measArray.GetSize();

            zigbee_data[sitecount].myDebugStruct = new ZigbeeDebugData;
            plotData.cplxMeasured[*siterator].GetPointers(zigbee_data[sitecount].myDebugStruct->CplxMeasured,
                                                          not_needed);
            plotData.decimatedCplxMeasured[*siterator].GetPointers(
                zigbee_data[sitecount].myDebugStruct->decimatedCplxMeasured, not_needed);
            plotData.decimatedCplxIdeal[*siterator].GetPointers(
                zigbee_data[sitecount].myDebugStruct->decimatedCplxIdeal, not_needed);
            plotData.syncSearchArray[*siterator].GetPointers(zigbee_data[sitecount].myDebugStruct->syncSearchArray,
                                                             not_needed);
            plotData.evmVsSymbol[*siterator].GetPointers(zigbee_data[sitecount].myDebugStruct->evmVsSymbol, not_needed);
            plotData.magErrorVsSymbol[*siterator].GetPointers(zigbee_data[sitecount].myDebugStruct->magErrorVsSymbol,
                                                              not_needed);
            plotData.phaseErrorVsSymbol[*siterator].GetPointers(
                zigbee_data[sitecount].myDebugStruct->phaseErrorVsSymbol, not_needed);

            zigbee_data[sitecount].myDebugStruct->decimatedCplxIdealSize    = arySz;
            zigbee_data[sitecount].myDebugStruct->decimatedCplxMeasuredSize = arySz;
            zigbee_data[sitecount].myDebugStruct->CplxMeasuredSize          = arySz;
            zigbee_data[sitecount].myDebugStruct->syncSearchArraySize       = arySz;
            zigbee_data[sitecount].myDebugStruct->evmVsSymbolSize           = arySz;
            zigbee_data[sitecount].myDebugStruct->magErrorVsSymbolSize      = arySz;
            zigbee_data[sitecount].myDebugStruct->phaseErrorVsSymbolSize    = arySz;
        }

        // zigbee_data[sitecount].demod_function = lib_function;
        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_zigbee_demod,
                                          &zigbee_data[sitecount]);
        }
        else
        {

            do_zigbee_demod(&zigbee_data[sitecount]);
        }
    }

    // Join site threads and copy data back into structure
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);

        evmDataStruct.evm[*siterator]       = zigbee_data[sitecount].out_data[0];
        evmDataStruct.offsetEvm[*siterator] = zigbee_data[sitecount].out_data[1];
        evmDataStruct.freqError[*siterator] = zigbee_data[sitecount].out_data[2];

        // Copy results into plot debug class
        if (enablePlots)
        {
            plotData.evmRmsPct[*siterator]       = zigbee_data[sitecount].myDebugStruct->evmRmsPct;
            plotData.offsetEvmRmsPct[*siterator] = zigbee_data[sitecount].myDebugStruct->offsetEvmRmsPct;
            plotData.frequencyError[*siterator]  = zigbee_data[sitecount].myDebugStruct->frequencyError;
            plotData.rmsMagError[*siterator]     = log10(zigbee_data[sitecount].myDebugStruct->rmsMagError) * 20.0;
            plotData.rmsPhaseError[*siterator]   = zigbee_data[sitecount].myDebugStruct->rmsPhaseError;
            plotData.IQGainImbalance[*siterator] = zigbee_data[sitecount].myDebugStruct->IQGainImbalance;
            plotData.IQOriginOffset[*siterator]  = zigbee_data[sitecount].myDebugStruct->IQOriginOffset;
        }
    }
    // printf("Before plot\n");
    // Plot (if requested)
    if (enablePlots)
    {
        // Resize plot arrays to actual sizes
        plotData.decimatedCplxIdeal.Resize(zigbee_data[0].myDebugStruct->decimatedCplxIdealSize, SV_CONTENT_KEEP);
        plotData.decimatedCplxMeasured.Resize(zigbee_data[0].myDebugStruct->decimatedCplxMeasuredSize, SV_CONTENT_KEEP);
        plotData.evmVsSymbol.Resize(zigbee_data[0].myDebugStruct->evmVsSymbolSize, SV_CONTENT_KEEP);
        plotData.magErrorVsSymbol.Resize(zigbee_data[0].myDebugStruct->magErrorVsSymbolSize, SV_CONTENT_KEEP);
        plotData.phaseErrorVsSymbol.Resize(zigbee_data[0].myDebugStruct->phaseErrorVsSymbolSize, SV_CONTENT_KEEP);

        // Check if ifFreq was DC and set zeroIF boolean
        if (ifFreq == 0.0)
            plotData.zeroIF = true;
        else
            plotData.zeroIF = false;

        ModDemodZigbee::Plot(measArray, plotData, plotTag);

        for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
        {
            delete zigbee_data[sitecount].myDebugStruct;
        }
    }

    // printf("After plot\n");
    return (0);
}

void ModDemodZigbee::PreambleSearch(const FloatS1D &cplx_in, const FloatS &sample_rate, FloatS &pctCorrelation,
                                    UnsignedS &PreambleStartSample, FloatS1D &correlArray, UnsignedS N_UTPs)
{

    UnsignedS N_CPLX   = cplx_in.GetSize();
    UnsignedS N        = N_CPLX / 2;
    FloatS    FF       = sample_rate / (FloatS((unsigned)N));
    UnsignedS OSR      = UnsignedS((unsigned)(sample_rate / 2e6));
    FloatS    pi       = MATH.Rad(FloatS(180.0));
    FloatS    TIMESTEP = 1.0 / sample_rate;

#define TIMING_SYMBOLS 32 // Preamble Bits
#define SPREADING_RATIO 32
#define HALF_CHIP_TIME 500e-9

    UnsignedS PREAMBLE_N = ((TIMING_SYMBOLS / 4) * SPREADING_RATIO * OSR);

    const double chip_i[128] = {
        1, -1, 1, -1, 1, -1, -1, 1, -1, -1, -1, 1, -1, 1, 1, 1, 1, -1, 1, -1, 1, -1, -1, 1, -1, -1, -1, 1, -1, 1, 1, 1,
        1, -1, 1, -1, 1, -1, -1, 1, -1, -1, -1, 1, -1, 1, 1, 1, 1, -1, 1, -1, 1, -1, -1, 1, -1, -1, -1, 1, -1, 1, 1, 1,
        1, -1, 1, -1, 1, -1, -1, 1, -1, -1, -1, 1, -1, 1, 1, 1, 1, -1, 1, -1, 1, -1, -1, 1, -1, -1, -1, 1, -1, 1, 1, 1,
        1, -1, 1, -1, 1, -1, -1, 1, -1, -1, -1, 1, -1, 1, 1, 1, 1, -1, 1, -1, 1, -1, -1, 1, -1, -1, -1, 1, -1, 1, 1, 1};
    const double chip_q[128] = {
        1, 1, -1, 1, 1, -1, -1, 1, 1, 1, -1, -1, -1, -1, 1, -1, 1, 1, -1, 1, 1, -1, -1, 1, 1, 1, -1, -1, -1, -1, 1, -1,
        1, 1, -1, 1, 1, -1, -1, 1, 1, 1, -1, -1, -1, -1, 1, -1, 1, 1, -1, 1, 1, -1, -1, 1, 1, 1, -1, -1, -1, -1, 1, -1,
        1, 1, -1, 1, 1, -1, -1, 1, 1, 1, -1, -1, -1, -1, 1, -1, 1, 1, -1, 1, 1, -1, -1, 1, 1, 1, -1, -1, -1, -1, 1, -1,
        1, 1, -1, 1, 1, -1, -1, 1, 1, 1, -1, -1, -1, -1, 1, -1, 1, 1, -1, 1, 1, -1, -1, 1, 1, 1, -1, -1, -1, -1, 1, -1};

    // Half sine impulse
    //-----------------------------
    int       i;
    UnsignedS FILTER_N = OSR * 2;
    FloatS1D  HalfSineImpulse(FILTER_N);
    MD_MATH.HalfSineFilter(sample_rate, OSR * 2, HalfSineImpulse);

    // VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "HalfSine",
    // "HalfSineImpulse", HalfSineImpulse);

    // Build up i and q preamble sequences
    //----------------------------------------------------
    FloatS1D i_ref(N, 0);
    FloatS1D q_shift(N, 0);
    FloatS1D q_ref(N, 0);

    FloatS1D i_cap(N, 0);
    FloatS1D q_cap(N, 0);
    int      j = 0;
    int      k = 0;
    for (i = 0; i < 128; i++)
    {
        for (k = 0; k < FILTER_N; k++)
        {
            i_ref[k + j]   = HalfSineImpulse[k] * FloatS(chip_i[i]);
            q_shift[k + j] = HalfSineImpulse[k] * FloatS(chip_q[i]);
        }
        j = j + FILTER_N;
    }

    // Shift Q 1/2 Chip
    j = FILTER_N / 2;
    for (i = 0; i < PREAMBLE_N; i++)
    {
        q_ref[j] = q_shift[i];
        j++;
        if (j == PREAMBLE_N)
            j = 0;
    }

    // VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "IQREF", "iref",
    // i_ref.Slice(0,PREAMBLE_N-1) );
    // VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "IQREF", "qref",
    // q_ref.Slice(0,PREAMBLE_N-1) );

    //  calc reference and captured phase profile
    //---------------------------------------------
    MD_MATH.DeInterleaveComplex(cplx_in, i_cap, q_cap);

    FloatS1D capPhase(N), capPhaseUn(N), capPhaseUnDiff(N);
    FloatS1D refPhase(N), refPhaseUn(N), refPhaseUnDiff(N);

    //    VP.ATan2(i_cap, 1, q_cap, 1, capPhase, 1, N); //These parameters are
    //    reversed from cadence!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!1
    capPhase = MATH.ATan2(q_cap, i_cap);
    VP.PhaseUnwrapRad(pi, capPhase, 1, capPhaseUn, 1, N);

    MD_MATH.Differentiate(capPhaseUn, capPhaseUnDiff);
    capPhaseUnDiff[N - 1] = 0.0;

    refPhase = MATH.ATan2(q_ref, i_ref);
    // VP.ATan2(i_ref, 1, q_ref, 1, refPhase, 1, N); //ATan2 has some issues!!!!!
    VP.PhaseUnwrapRad(pi, refPhase, 1, refPhaseUn, 1, N);

    for (i = 0; i < PREAMBLE_N; i++)
        refPhaseUn[i] = refPhaseUn[i + (int)(((500e-9) / TIMESTEP)) - 1];

    // Hold last phase
    for (i = PREAMBLE_N - 1 - (int)(((500e-9) / TIMESTEP)); i < N; i++)
    {
        refPhaseUn[i] = refPhaseUn[PREAMBLE_N - 1 - (int)(((500e-9) / TIMESTEP))];
    }
    // VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "UnwrapPhase", "capPhaseUn",
    // capPhaseUn);
    // VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "UnwrapPhase", "refPhaseUn",
    // refPhaseUn);

    // Differentiate phase to create sequence for the correlator
    for (i = 0; i < N - 1; i++)
    {
        refPhaseUnDiff[i] = refPhaseUn[i + 1] - refPhaseUn[i];
    }

    // Differentiate(refPhaseUn, refPhaseUnDiff);
    refPhaseUnDiff[N - 1] = 0.0;

    VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "PhaseSeq", "refPhase", refPhaseUnDiff);
    VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "PhaseSeq", "capPhase", capPhaseUnDiff);

    // correlate capture with reference
    //------------------------------------------------------------
    FloatS1D fd(N);
    FloatS1D fds(N);
    FloatS1D fdsn(N);
    FloatS1D fdsm(N);
    FloatS1D env(N / 2);

    // Compute ref
    fd  = MATH.FFT(refPhaseUnDiff);
    fds = fd;

    fdsn = fds;
    VP.Neg(fds.Slice(1, N - 1), 2, fdsn.Slice(1, N - 1), 2, N / 2);
    fdsm = MATH.ComplexMultiply(fd, fdsn);
    fdsm = MATH.Abs(MATH.InverseFFT(fdsm));

    FloatS MaxCorrelation = fdsm[0];

    fd  = MATH.FFT(capPhaseUnDiff);
    fds = MATH.FFT(refPhaseUnDiff);

    fdsn = fds;
    VP.Neg(fds.Slice(1, N - 1), 2, fdsn.Slice(1, N - 1), 2, N / 2);
    fdsm        = MATH.ComplexMultiply(fd, fdsn);
    correlArray = MATH.Abs(MATH.InverseFFT(fdsm));

    // calc correlation percent and start index
    //-------------------------------------------
    FloatS1D extremes(4);
    //    extremes    = MATH.Xtrm(correlArray);
    extremes = MATH.Xtrm(correlArray.Slice(0, N / N_UTPs - 1));
    // std::cout
    //    <<" N = " << N
    //    <<" N/N_UTPs = " << N/N_UTPs
    //    <<" extremes = " <<extremes
    //<<std::endl;

    pctCorrelation = extremes[0] / MaxCorrelation;
    pctCorrelation *= 100.0;
    if (pctCorrelation > 100.0)
        pctCorrelation = 100.0;

    PreambleStartSample = UnsignedS((unsigned)extremes[1]);

    correlArray = correlArray * (100. / MaxCorrelation); // scale correl array for 100%

    VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "PreambleCorrel", "correlArray", correlArray);

    FloatS1D refPhaseUnDiffPreamble(PREAMBLE_N);
    FloatS1D capPhaseUnDiffPreamble(PREAMBLE_N);

    refPhaseUnDiffPreamble = refPhaseUnDiff.Slice(0, PREAMBLE_N - 1);

    UnsignedS availableSZ = capPhaseUnDiff.GetSize() - PreambleStartSample;
    //    UnsignedS   availableSZ  = capPhaseUnDiff.GetSize() -
    //    PreambleStartSample;

    FloatS1D refPhaseUn1(N, 0.0);

    if (availableSZ > PREAMBLE_N)
    {
        capPhaseUnDiffPreamble = capPhaseUnDiff.Slice(PreambleStartSample + 0, PreambleStartSample + PREAMBLE_N - 1);
        //                                    refPhaseUn1.Slice
        //                                    (PreambleStartSample+0,
        //                                    PreambleStartSample+PREAMBLE_N-1 ) =
        //                                    10.0;//  refPhaseUn.Slice (0,
        //                                    PREAMBLE_N-1 )  ;
        //                                    refPhaseUn1 =   refPhaseUn.Slice (0,
        //                                    PREAMBLE_N-1 )  ;

        for (i = 0; i < PREAMBLE_N - 1; i++)
        {
            refPhaseUn1[PreambleStartSample + i] = refPhaseUn[i] + capPhaseUn[PreambleStartSample];
        }
    }
    else
    {
        capPhaseUnDiffPreamble = capPhaseUnDiff.Slice(PreambleStartSample + 0, PreambleStartSample + availableSZ - 1);
        for (i = 0; i < availableSZ - 1; i++)
        {
            refPhaseUn1[PreambleStartSample + i] = refPhaseUn[i] + capPhaseUn[PreambleStartSample];
        }
    }

    VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "UnwrapPhase", "capPhaseUn", capPhaseUn);
    // VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "UnwrapPhase", "refPhaseUn",
    // refPhaseUn);
    VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "UnwrapPhase", "refPhaseUn1", refPhaseUn1);

    VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "PhaseSeqPreamble", "refPhase", refPhaseUnDiffPreamble);
    VSAPlotter::PLOT.TimeArray("ZigbeeSyncSearch", "PhaseSeqPreamble", "capPhase", capPhaseUnDiffPreamble);

    correlArray = capPhaseUn; // return this instead TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT
}

/*
 *  INTERNAL USE - Plotting function called by the EVM method
 */
void ModDemodZigbee::Plot(const FloatM1D &timeArray, const ZigbeePlotData &plotData, const StringS &optionalPlotID)
{
    StringS workspaceName;
    char    buff[1000];

    if (optionalPlotID != "")
    {
        workspaceName = "Zigbee EVM" + optionalPlotID;
    }
    else
    {
        workspaceName = "Zigbee EVM";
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
        freqDomain = MATH.ComplexPowerFFT(freqDomain) + 0.0001e-12;
        MD_MATH.FftShift(freqDomain, freqDomainShift);
    }
    else
    {
        hanningWindow.Resize(timeArray.GetSize());
        hanningWindow = MATH.HannWindow(hanningWindow.GetSize());
        freqDomain    = hanningWindow;
        freqDomain *= timeArray;
        freqDomain      = MATH.PowerFFT(freqDomain) + 0.0001e-12;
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

    // Offset EVM
    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Offset EVM (rms)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f%%</td>", plotData.offsetEvmRmsPct[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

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

        FloatM1D measInterval(qArray.GetSize(), NAN);

        IntS sta = 0, sto = 0;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {

            if (plotData.symStart[*siterator] < measInterval.GetSize() &&
                plotData.symStop[*siterator] < measInterval.GetSize() && plotData.symStart[*siterator] >= 0 &&
                plotData.symStop[*siterator] >= 0)
            {
                sta = plotData.symStart[*siterator] * plotData.Osr[*siterator];
                sto = plotData.symStop[*siterator] * plotData.Osr[*siterator];

                if (sta > sto)
                {
                    sta = plotData.symStop[*siterator] * plotData.Osr[*siterator];
                    sto = plotData.symStart[*siterator] * plotData.Osr[*siterator];
                }
                measInterval[*siterator].Slice(sta, sto) = MATH.Min(qArray[*siterator]) * 1.1;
            }
        }

        if (sta != sto)
        {
            pconfig                 = VSAPlotter::PLOT.GetConfigLine();
            pconfig.dataconfig.Type = LINE_SCATTER_PLOT;
            VSAPlotter::PLOT.LockedLine(workspaceName, "Complex Measured", "MeasureInterval", measInterval, 0, 50, 46,
                                        50, pconfig);
        }

        VSAPlotter::PLOT.LockedLine(workspaceName, "EVM vs Symbol", "evmVsSymbol", plotData.evmVsSymbol * 100, 47, 0,
                                    23, 33);
        VSAPlotter::PLOT.LockedLine(workspaceName, "Mag Error vs Symbol", "magErrorVsSymbol", plotData.magErrorVsSymbol,
                                    47, 33, 23, 33);
        VSAPlotter::PLOT.LockedLine(workspaceName, "Phase Error vs Symbol", "phaseErrorVsSymbol",
                                    plotData.phaseErrorVsSymbol, 47, 66, 23, 34);
        VSAPlotter::PLOT.LockedHTML(workspaceName, "Results", htmlText, 71, 0, 28, 100);
    }
}

void ModDemodZigbee::EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                                     const FloatS &capturePeriodSeconds, RfTriggerSource &trigger)
{
    FloatS    SampleRate = 16e6;
    UnsignedS Samples    = (unsigned)(SampleRate * capturePeriodSeconds);
    FloatS    IfFreq     = 16e6;

    MeasureSetup(measurePin, measureLevel, measureFrequency, -IfFreq, SampleRate, Samples, 1, 65e6, 65e6, IfFreq,
                 trigger);
}
IntS ModDemodZigbee::GetEvm(const ZigBeeFreqCorrectionS FREQ_CORR, ZigbeeEvmData &evmDataStruct,
                            const BoolS &enablePlots, const StringS &plotTag)
{

    return (Evm(GetMeasureTimeDomain(), 0.0, 16e6, FREQ_CORR, evmDataStruct, enablePlots, plotTag));
}
FloatM ModDemodZigbee::GetChannelPower(const FloatM &RfFreq, const BoolS &enablePlots, const StringS &plotTag)
{

    RfPowerSpectrum spectrum = GetMeasurePowerSpectrum();
    FloatM          power    = spectrum.GetBandPower(RfFreq, 2.4e6);
    if (enablePlots)
    {
        spectrum.Plot(); // Todo add optional plot ta
    }
    return (power);
}

ZigbeeWaveformData ModDemodZigbee::GetWaveformData(const StringS &urfTag)
{
    ZigbeeWaveformData data;
    static_cast<BasicRfWaveform &>(data) = m_waveAccess.GetBasicWaveform(urfTag);
    return (data);
}

    }; // namespace APPS
};     // namespace UTL         
