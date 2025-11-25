///////////////////////////////////////////////////////////////////
// Name:          ModDemodNsd.cpp
// Purpose:       Noise Spectral Density DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Nov 30, 2011    Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodNsd.h"
#include "ModDemodNsdData.h"
#include <stdio.h>
#include <vector>

using namespace std;

namespace UTL {
    namespace APPS {

// ModDemodNsd NSD;

void *do_nsd_calc(void *nsd_data)
{
    nsd_data_struct *data    = (nsd_data_struct *)nsd_data;
    NSD_t            NSDCalc = (NSD_t)data->demod_function;
    NSDCalc(data->time_ch1, data->time_ch2, data->in_size, data->correlations, data->sample_rate, data->vbw,
            data->window_on, data->dsb_ssb, data->return_what, data->return_array, data->return_sz);

    return (NULL);
}

ModDemodNsd::ModDemodNsd()
{
    //    printf("Initializing Modulation Library for Noise Spectral Density\n");
}

ModDemodNsd::~ModDemodNsd() {}

IntS ModDemodNsd::NsdCplx(FloatM1D time1_array, FloatM1D time2_array, UnsignedS correlations, FloatS sample_rate,
                          FloatS vbw, BoolS window_on, BoolS single_sideband, NsdReturnType return_what,
                          FloatM1D &return_array)
{
    if (!GetLibsLoaded())
    {
        LoadLibraries();
    }

    void *lib_function = GetLibFunction("NSD_cplx");

    if (!lib_function)
    {
        fprintf(stderr, "NSD Calculation: ERROR Calculation Function Not Found!\n");
        return (-1);
    }

    int NumSites = ActiveSites.GetNumSites();

    vector<nsd_data_struct> nsd_data;
    vector<pthread_t>       demod_thread;
    vector<pthread_attr_t>  demod_thread_attrib;

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    double *not_needed = NULL;

    nsd_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        // double *time_ch1
        // double *time_ch2
        // double *return_array

        //  unsigned long in_size;

        //  unsigned long return_sz;

        if (time1_array[*siterator].GetSize() != time2_array[*siterator].GetSize())
        {
            fprintf(stderr, "NSD::ERROR Time1 and Time2 Arrays must be of the same length!!\n");
            return (-1);
        }

        nsd_data[sitecount].in_size      = time1_array[*siterator].GetSize();
        nsd_data[sitecount].return_sz    = return_array[*siterator].GetSize();
        nsd_data[sitecount].time_ch1     = NULL;
        nsd_data[sitecount].time_ch2     = NULL;
        nsd_data[sitecount].return_array = NULL;

        if (time1_array[*siterator].GetSize())
            time1_array[*siterator].GetPointers(nsd_data[sitecount].time_ch1, not_needed);

        if (time2_array[*siterator].GetSize())
            time2_array[*siterator].GetPointers(nsd_data[sitecount].time_ch2, not_needed);

        if (nsd_data[sitecount].return_sz)
            return_array[*siterator].GetPointers(nsd_data[sitecount].return_array, not_needed);

        nsd_data[sitecount].correlations = (unsigned long)correlations;
        nsd_data[sitecount].sample_rate  = (double)sample_rate;
        nsd_data[sitecount].vbw          = (double)vbw;

        if (window_on)
            nsd_data[sitecount].window_on = 1;
        else
            nsd_data[sitecount].window_on = 0;

        if (single_sideband)
            nsd_data[sitecount].dsb_ssb = 1;
        else
            nsd_data[sitecount].dsb_ssb = 0;

        nsd_data[sitecount].return_what    = (unsigned long)return_what;
        nsd_data[sitecount].demod_function = lib_function;

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_nsd_calc,
                                          &nsd_data[sitecount]);
        }
        else
        {
            do_nsd_calc(&nsd_data[sitecount]);
        }
    }

    if (threadit)
    {
        for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
        {
            pthread_join(demod_thread[sitecount], NULL);
        }
    }

    return (0);
}

    }; // namespace APPS
};     // namespace UTL         
