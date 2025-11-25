///////////////////////////////////////////////////////////////////
// Name:          ModDemodSpectrum.cpp
// Purpose:       Spectral Analysis Class
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Nov 6, 2012   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodSpectrum.h"
#include "ModDemodSpectrumData.h"
#include "SpectralEstimation_DSP.h"
#include <stdio.h>
#include <vector>

#include "FftwImpl.h"

using namespace std;

namespace UTL {
    namespace APPS {

ModDemodSpectrum MD_SPECTRUM;

void *do_spectral_calc(void *spec_data)
{
    spectrum_data_struct *data        = (spectrum_data_struct *)spec_data;
    SpecEstCplx_t         SpecEstCplx = (SpecEstCplx_t)data->demod_function;

    if (data->in_ary && data->out_ary)
    {

        if (SpecEstCplx == NULL)
        {
            if (data->real)
            {
                SpectrumAverageDouble(data->in_ary, data->in_sz, data->time_size, data->overlap_n, data->vbw,
                                      data->out_ary, data->out_sz, data->detectorMode);
            }
            else
            {
                SpectrumAverageCplxDouble(data->in_ary, data->in_sz, data->time_size, data->overlap_n, data->vbw,
                                          data->out_ary, data->out_sz, data->detectorMode);
            }
        }
        else
        {
            SpecEstCplx(data->in_ary, data->in_sz, data->time_size, data->overlap_n, data->vbw, data->out_ary,
                        data->out_sz, data->detectorMode);
        }
    }
    return (NULL);
}
#if 1
void *do_spectral_calc_new(void *spec_data)
{
    spectrum_data_struct *data        = (spectrum_data_struct *)spec_data;
    SpecEstCplx_t         SpecEstCplx = (SpecEstCplx_t)data->demod_function;

    if (data->in_ary && data->out_ary)
    {

        if (SpecEstCplx == NULL)
        {
            if (data->real)
            {
                SpectrumAverageDouble(data->in_ary, data->in_sz, data->time_size, data->overlap_n, data->vbw,
                                      data->out_ary, data->out_sz, data->detectorMode, data->fftAlgorithm);
            }
            else
            {
                SpectrumAverageCplxDouble(data->in_ary, data->in_sz, data->time_size, data->overlap_n, data->vbw,
                                          data->out_ary, data->out_sz, data->detectorMode, data->fftAlgorithm);
            }
        }
    }
    return (NULL);
}
#endif

ModDemodSpectrum::ModDemodSpectrum()
    : ModDemodLib(false)
{
}
ModDemodSpectrum::~ModDemodSpectrum() {}
IntS ModDemodSpectrum::SpectrumCalcComplex(FloatM1D &capCplxArray, const UnsignedS &timeSizeCplx,
                                           const UnsignedS &overlapN, const UnsignedS &videoBwBins,
                                           FloatM1D &spectrumOut, const SpectrumDetectorMode &detectorMode)
{
    SpectrumCalcComplexNew(capCplxArray, timeSizeCplx, overlapN, videoBwBins, spectrumOut, detectorMode);
    return (0);

    if (!GetLibsLoaded())
    {
        LoadLibraries();
    }

    void *lib_function = NULL;

    // Look to see if there's one available to load dynamically, use this one to
    // override default
    lib_function = GetLibFunction("SpectrumAverageCplxDouble");
    // If lib_function=null do not override the default function, otherwise use
    // the version dynamically loaded
    if (!lib_function)
    {
        // fprintf(stderr, "ModDemodSpectrum: Calculation Function Not Found, using
        // default!\n");
    }

    int       NumSites     = ActiveSites.GetNumSites();
    int       arySz        = capCplxArray.GetSize();
    UnsignedS overlapNCplx = overlapN * 2; // overlap N must be complex

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    vector<spectrum_data_struct> spec_data;
    vector<pthread_t>            demod_thread;
    vector<pthread_attr_t>       demod_thread_attrib;

    double *not_needed = NULL;

    spec_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    if (spectrumOut.GetSize() < (timeSizeCplx / 2))
    {
        spectrumOut.Resize(timeSizeCplx / 2);
    }

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        spec_data[sitecount].in_ary  = NULL;
        spec_data[sitecount].out_ary = NULL;

        spec_data[sitecount].in_sz = capCplxArray[*siterator].GetSize();

        if (spec_data[sitecount].in_sz)
            capCplxArray[*siterator].GetPointers(spec_data[sitecount].in_ary, not_needed);

        if (spectrumOut[*siterator].GetSize())
            spectrumOut[*siterator].GetPointers(spec_data[sitecount].out_ary, not_needed);

        spec_data[sitecount].out_sz = spectrumOut[*siterator].GetSize();

        spec_data[sitecount].time_size    = timeSizeCplx;
        spec_data[sitecount].overlap_n    = overlapNCplx;
        spec_data[sitecount].vbw          = videoBwBins;
        spec_data[sitecount].real         = false;
        spec_data[sitecount].detectorMode = detectorMode;

        spec_data[sitecount].demod_function = lib_function;
        if (threadit)
        {

            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_spectral_calc,
                                          &spec_data[sitecount]);

            int retv = pthread_attr_destroy(&demod_thread_attrib[sitecount]);
            if (retv)
                fprintf(stderr, "Error destroying attributes\n");
        }
        else
        {

            do_spectral_calc(&spec_data[sitecount]);
        }
    }

    if (threadit)
    {
        // Join site threads and copy data back into structure
        for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
        {
            pthread_join(demod_thread[sitecount], NULL);
        }
    }

    return (0);
}

IntS ModDemodSpectrum::SpectrumCalcComplexNew(FloatM1D &capCplxArray, const UnsignedS &timeSizeCplx,
                                              const UnsignedS &overlapN, const UnsignedS &videoBwBins,
                                              FloatM1D &spectrumOut, const SpectrumDetectorMode &detectorMode)
{

    void *lib_function = NULL;

    int       NumSites     = ActiveSites.GetNumSites();
    int       arySz        = capCplxArray.GetSize();
    UnsignedS overlapNCplx = overlapN * 2; // overlap N must be complex

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    vector<spectrum_data_struct> spec_data;
    vector<pthread_t>            demod_thread;
    vector<pthread_attr_t>       demod_thread_attrib;

    double *not_needed = NULL;

    spec_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);
    wFft fftAlgorith;

    if (spectrumOut.GetSize() < (timeSizeCplx / 2))
    {
        spectrumOut.Resize(timeSizeCplx / 2);
    }

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        spec_data[sitecount].in_ary  = NULL;
        spec_data[sitecount].out_ary = NULL;

        spec_data[sitecount].in_sz = capCplxArray[*siterator].GetSize();

        if (spec_data[sitecount].in_sz)
            capCplxArray[*siterator].GetPointers(spec_data[sitecount].in_ary, not_needed);

        if (spectrumOut[*siterator].GetSize())
            spectrumOut[*siterator].GetPointers(spec_data[sitecount].out_ary, not_needed);

        spec_data[sitecount].out_sz = spectrumOut[*siterator].GetSize();

        spec_data[sitecount].time_size    = timeSizeCplx;
        spec_data[sitecount].overlap_n    = overlapNCplx;
        spec_data[sitecount].vbw          = videoBwBins;
        spec_data[sitecount].real         = false;
        spec_data[sitecount].detectorMode = detectorMode;

        spec_data[sitecount].demod_function = lib_function;
        spec_data[sitecount].fftAlgorithm   = &fftAlgorith;

        if (threadit)
        {

            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount],
                                          do_spectral_calc_new, &spec_data[sitecount]);

            int retv = pthread_attr_destroy(&demod_thread_attrib[sitecount]);
            if (retv)
                fprintf(stderr, "Error destroying attributes\n");
        }
        else
        {

            do_spectral_calc_new(&spec_data[sitecount]);
        }
    }

    if (threadit)
    {
        // Join site threads and copy data back into structure
        for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
        {
            pthread_join(demod_thread[sitecount], NULL);
        }
    }

    return (0);
}

IntS ModDemodSpectrum::SpectrumCalcReal(FloatM1D &capArray, const UnsignedS timeSize, const UnsignedS overlapN,
                                        const UnsignedS videoBwBins, FloatM1D &spectrumOut,
                                        const SpectrumDetectorMode &detectorMode)
{
    return (SpectrumCalcRealNew(capArray, timeSize, overlapN, videoBwBins, spectrumOut, detectorMode));

    if (!GetLibsLoaded())
    {
        LoadLibraries();
    }

    void *lib_function = NULL;
    lib_function       = GetLibFunction("SpectrumAverageDouble");

    if (!lib_function)
    {
        // fprintf(stderr, "ModDemodSpectrum: Calculation Function Not Found! Using
        // Default\n");
    }

    int NumSites = ActiveSites.GetNumSites();
    int arySz    = capArray.GetSize();

    vector<spectrum_data_struct> spec_data;
    vector<pthread_t>            demod_thread;
    vector<pthread_attr_t>       demod_thread_attrib;

    double *not_needed = NULL;

    spec_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    if (spectrumOut.GetSize() < (timeSize / 2 + 1))
    {
        spectrumOut.Resize(timeSize / 2 + 1);
    }

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        spec_data[sitecount].in_sz = capArray[*siterator].GetSize();

        if (spec_data[sitecount].in_sz)
            capArray[*siterator].GetPointers(spec_data[sitecount].in_ary, not_needed);

        if (spectrumOut[*siterator].GetSize())
            spectrumOut[*siterator].GetPointers(spec_data[sitecount].out_ary, not_needed);

        spec_data[sitecount].out_sz = spectrumOut[*siterator].GetSize();

        spec_data[sitecount].time_size    = timeSize;
        spec_data[sitecount].overlap_n    = overlapN;
        spec_data[sitecount].vbw          = videoBwBins;
        spec_data[sitecount].real         = true;
        spec_data[sitecount].detectorMode = detectorMode;

        spec_data[sitecount].demod_function = lib_function;

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_spectral_calc,
                                          &spec_data[sitecount]);
        }
        else
        {

            do_spectral_calc(&spec_data[sitecount]);
        }
    }

    if (threadit)
    {
        // Join site threads and copy data back into structure
        for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
        {
            pthread_join(demod_thread[sitecount], NULL);
        }
    }

    return (0);
}

IntS ModDemodSpectrum::SpectrumCalcRealNew(FloatM1D &capArray, const UnsignedS timeSize, const UnsignedS overlapN,
                                           const UnsignedS videoBwBins, FloatM1D &spectrumOut,
                                           const SpectrumDetectorMode &detectorMode)
{

    void *lib_function = NULL;

    int NumSites = ActiveSites.GetNumSites();
    int arySz    = capArray.GetSize();

    vector<spectrum_data_struct> spec_data;
    vector<pthread_t>            demod_thread;
    vector<pthread_attr_t>       demod_thread_attrib;

    double *not_needed = NULL;

    spec_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    wFft fftAlgorith;

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    if (spectrumOut.GetSize() < (timeSize / 2 + 1))
    {
        spectrumOut.Resize(timeSize / 2 + 1);
    }

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        spec_data[sitecount].in_sz = capArray[*siterator].GetSize();

        if (spec_data[sitecount].in_sz)
            capArray[*siterator].GetPointers(spec_data[sitecount].in_ary, not_needed);

        if (spectrumOut[*siterator].GetSize())
            spectrumOut[*siterator].GetPointers(spec_data[sitecount].out_ary, not_needed);

        spec_data[sitecount].out_sz = spectrumOut[*siterator].GetSize();

        spec_data[sitecount].time_size    = timeSize;
        spec_data[sitecount].overlap_n    = overlapN;
        spec_data[sitecount].vbw          = videoBwBins;
        spec_data[sitecount].real         = true;
        spec_data[sitecount].detectorMode = detectorMode;

        spec_data[sitecount].demod_function = lib_function;

        spec_data[sitecount].fftAlgorithm = &fftAlgorith;

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount],
                                          do_spectral_calc_new, &spec_data[sitecount]);
        }
        else
        {

            do_spectral_calc_new(&spec_data[sitecount]);
        }
    }

    if (threadit)
    {
        // Join site threads and copy data back into structure
        for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
        {
            pthread_join(demod_thread[sitecount], NULL);
        }
    }

    return (0);
}

    }; // namespace APPS
};     // namespace UTL         
