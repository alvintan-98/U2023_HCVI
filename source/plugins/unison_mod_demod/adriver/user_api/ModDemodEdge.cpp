///////////////////////////////////////////////////////////////////
// Name:          ModDemodEdgecpp
// Purpose:       Edge Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Sep 30, 2011   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodEdge.h"
#include "ModDemodEdgeData.h"
#include "edge_demod.h"
#include <stdio.h>
#include <vector>

#include "FftwImpl.h"

using namespace std;

namespace UTL {
    namespace APPS {

// ModDemodEdge EDGE;

int EdgeWaveformData::LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath)
{
    SitesContext cxt(LOADED_SITES_TYPE);
    int          ret = m_waveReader.LoadWaveformFile(waveIdString, waveformFilePath);

    static_cast<BasicRfWaveform &>(*(this)) = m_waveReader.GetBasicWaveform(waveIdString);

    FloatS1D filterloc, ichip, qchip, ref;

    m_waveReader.GetFilterFreqResponse(waveIdString, filterloc);
    m_waveReader.GetReferenceArray(waveIdString, ref);

    m_waveReader.GetIdealIChips(waveIdString, ichip);
    m_waveReader.GetIdealQChips(waveIdString, qchip);

    refSpectrum   = ref;
    filter        = filterloc;
    iIdeal        = ichip;
    qIdeal        = qchip;
    chipRate      = m_waveReader.GetIdealChipRate(waveIdString);
    refSampleRate = m_waveReader.GetReferenceSampleRate(waveIdString);

    sliceSize = refSpectrum.GetSize();

    refOversamplingRatio = sliceSize / iIdeal.GetSize();

    return (ret);
}

void *do_edge_demod(void *edge_data)
{
    edge_data_struct *data      = (edge_data_struct *)edge_data;
    EDGEDemod_t       EDGEDemod = (EDGEDemod_t)data->demod_function;

    EdgeDemod::EdgeDemodScaledDbl(data->meas_ary, data->MSR_SZ, data->F_if, data->sample_rate, data->osr, data->i_ary,
                                  data->I_SZ, data->q_ary, data->Q_SZ, data->filter, data->FILTER_SZ, data->spectrum,
                                  data->SPECTRUM_SZ, data->results, data->constellation, data->CONSTELLATION_SZ,
                                  data->fftAlgo, data->extendedresults);

    return (NULL);
}

void *do_edge_sworfs(void *sworfs_data)
{
    sworfs_data_struct *data      = (sworfs_data_struct *)sworfs_data;

    EdgeDemod::EdgeSworfs(data->measArray, data->MSR_SZ, data->filterFftArray, data->FILTER_SZ, data->freqOffsetArray, data->FREQOFFSET_SZ, 
                data->F_if, data->sample_rate, data->osr, data->numFreqs, data->fftAlgo, data->results, data->RESULTS_SZ);

    return (NULL);
}

ModDemodEdge::ModDemodEdge()
    : m_pluginLibAccess(false)
{
    //    printf("Initializing Modulation Library for EDGE\n");
}

ModDemodEdge::~ModDemodEdge() {}

EdgeWaveformData ModDemodEdge::GetWaveformData(const StringS &urfTag)
{
    SitesContext     cxt(LOADED_SITES_TYPE);
    EdgeWaveformData data;

    static_cast<BasicRfWaveform &>(data) = m_waveformCacheAccess.GetBasicWaveform(urfTag);

    FloatS1D filter, ichip, qchip, ref;

    m_waveformCacheAccess.GetFilterFreqResponse(urfTag, filter);
    m_waveformCacheAccess.GetReferenceArray(urfTag, ref);

    m_waveformCacheAccess.GetIdealIChips(urfTag, ichip);
    m_waveformCacheAccess.GetIdealQChips(urfTag, qchip);

    data.refSpectrum   = ref;
    data.filter        = filter;
    data.iIdeal        = ichip;
    data.qIdeal        = qchip;
    data.chipRate      = m_waveformCacheAccess.GetIdealChipRate(urfTag);
    data.refSampleRate = m_waveformCacheAccess.GetReferenceSampleRate(urfTag);

    data.sliceSize = data.refSpectrum.GetSize();

    data.refOversamplingRatio = data.sliceSize / data.iIdeal.GetSize();

    return (data);
}

IntS ModDemodEdge::Evm(FloatM1D &measureArray, EdgeWaveformData &referenceWaveData, EdgeEvmData &evmResults)
{

    return (Evm(measureArray, referenceWaveData.iIdeal, referenceWaveData.qIdeal, referenceWaveData.refSpectrum,
                referenceWaveData.filter, referenceWaveData.refSampleRate, referenceWaveData.refSampleRate / 4,
                referenceWaveData.refOversamplingRatio, evmResults));
}

IntS ModDemodEdge::Evm(FloatM1D &measArray, FloatM1D &i_ideal, FloatM1D &q_ideal, FloatM1D &spectrum, FloatM1D &filter,
                       FloatS sampleRate, FloatS ifFreq, IntS osr, EdgeEvmData &evmResults)
{
    if (!m_pluginLibAccess.GetLibsLoaded())
    {
        m_pluginLibAccess.LoadLibraries();
    }

    void *lib_function = m_pluginLibAccess.GetLibFunction("EdgeDemodScaledDbl");
    if (!lib_function)
    {
        //  fprintf(stderr, "EdgeEVM: ERROR Demodulation Function Not Found!\n");
        // return(-1);
        lib_function = NULL; // should already be
    }

    int NumSites = ActiveSites.GetNumSites();

    vector<edge_data_struct> edge_data;
    vector<pthread_t>        demod_thread;
    vector<pthread_attr_t>   demod_thread_attrib;

    std::vector<wFft> Ffts(NumSites, wFft());

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginLibAccess.GetExecutionMode();
    // if(mode == MODE_PARALLEL)
    //    threadit = true;

    double *not_needed = NULL;

    edge_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    // Some Error Checking
    if (i_ideal.GetSize() != q_ideal.GetSize())
    {
        fprintf(stderr, "ModDemodEdge::Evm  ERROR i_ideal and q_ideal must have "
                        "the same dimensions\n");
        return (-1);
    }
    int measSize = measArray.GetSize();
    int specSize = spectrum.GetSize();
    int filtSize = filter.GetSize();
    if ((measSize != specSize) || (measSize != filtSize) || (specSize != filtSize))
    {
        fprintf(stderr, "ModDemodEdge::Evm ERROR measArray, spectrum and filter "
                        "must have the same dimensions\n");
        return (-1);
    }

    if (evmResults.constellation.GetSize() != (measArray.GetSize() / osr) * 2)
    {
        evmResults.constellation.Resize((measArray.GetSize() / osr) * 2);
    }

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        edge_data[sitecount].MSR_SZ           = measArray[*siterator].GetSize();
        edge_data[sitecount].I_SZ             = i_ideal[*siterator].GetSize();
        edge_data[sitecount].Q_SZ             = q_ideal[*siterator].GetSize();
        edge_data[sitecount].FILTER_SZ        = filter[*siterator].GetSize();
        edge_data[sitecount].SPECTRUM_SZ      = spectrum[*siterator].GetSize();
        edge_data[sitecount].CONSTELLATION_SZ = evmResults.constellation[*siterator].GetSize();
        edge_data[sitecount].meas_ary         = NULL;
        edge_data[sitecount].i_ary            = NULL;
        edge_data[sitecount].q_ary            = NULL;
        edge_data[sitecount].filter           = NULL;
        edge_data[sitecount].spectrum         = NULL;
        edge_data[sitecount].constellation    = NULL;
        edge_data[sitecount].extendedresults = false;

        // Get pointers
        if (edge_data[sitecount].MSR_SZ)
            measArray[*siterator].GetPointers(edge_data[sitecount].meas_ary, not_needed);

        if (edge_data[sitecount].I_SZ)
            i_ideal[*siterator].GetPointers(edge_data[sitecount].i_ary, not_needed);

        if (edge_data[sitecount].Q_SZ)
            q_ideal[*siterator].GetPointers(edge_data[sitecount].q_ary, not_needed);

        if (edge_data[sitecount].FILTER_SZ)
            filter[*siterator].GetPointers(edge_data[sitecount].filter, not_needed);

        if (edge_data[sitecount].SPECTRUM_SZ)
            spectrum[*siterator].GetPointers(edge_data[sitecount].spectrum, not_needed);

        if (edge_data[sitecount].CONSTELLATION_SZ)
            evmResults.constellation[*siterator].GetPointers(edge_data[sitecount].constellation, not_needed);

        edge_data[sitecount].F_if           = ifFreq;
        edge_data[sitecount].sample_rate    = sampleRate;
        edge_data[sitecount].osr            = osr;
        edge_data[sitecount].demod_function = lib_function;

        edge_data[sitecount].fftAlgo = &Ffts[sitecount];

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_edge_demod,
                                          &edge_data[sitecount]);
        }
        else
        {
            do_edge_demod(&edge_data[sitecount]);
        }
    }

    //    if(evm_results.GetSize() != 2)
    //    {
    //        evm_results.Resize(2);
    //    }

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);
        evmResults.evm[*siterator]          = edge_data[sitecount].results[0];
        evmResults.originOffset[*siterator] = edge_data[sitecount].results[1];
    }
    return (0);
}

IntS ModDemodEdge::Evm(FloatM1D &measureArray, EdgeWaveformData &referenceWaveData, FloatM1D &evmResults, FloatM1D &constellation)
{

 return (Evm(measureArray, referenceWaveData.iIdeal, referenceWaveData.qIdeal, referenceWaveData.refSpectrum,
                referenceWaveData.filter, referenceWaveData.refSampleRate, referenceWaveData.refSampleRate / 4,
                referenceWaveData.refOversamplingRatio, evmResults, constellation));


}

IntS ModDemodEdge::Evm (FloatM1D &measArray, FloatM1D &iIdeal, FloatM1D &qIdeal, FloatM1D &spectrum, FloatM1D &filter, FloatS sampleRate, FloatS ifFreq, IntS osr , FloatM1D &evmResults, FloatM1D &constellation)
{

   
    void *lib_function = NULL;
 
    int NumSites = ActiveSites.GetNumSites();

    vector<edge_data_struct> edge_data;
    vector<pthread_t>        demod_thread;
    vector<pthread_attr_t>   demod_thread_attrib;

    std::vector<wFft> Ffts(NumSites, wFft());

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginLibAccess.GetExecutionMode();
    // if(mode == MODE_PARALLEL)
    //    threadit = true;

    double *not_needed = NULL;

    edge_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    // Some Error Checking
    if (iIdeal.GetSize() != qIdeal.GetSize())
    {
        fprintf(stderr, "ModDemodEdge::Evm  ERROR i_ideal and q_ideal must have "
                        "the same dimensions\n");
        return (-1);
    }
    int measSize = measArray.GetSize();
    int specSize = spectrum.GetSize();
    int filtSize = filter.GetSize();
    if ((measSize != specSize) || (measSize != filtSize) || (specSize != filtSize))
    {
        printf("measArray.GetSize() %i spectrum.GetSize() %i filter.GetSize() %i \n", (int)measArray.GetSize(), (int)spectrum.GetSize(), filter.GetSize() );
        fprintf(stderr, "ModDemodEdge::Evm ERROR measArray, spectrum and filter "
                        "must have the same dimensions\n");
        return (-1);
    }

    if (constellation.GetSize() != (measArray.GetSize() / osr) * 2)
    {
        constellation.Resize((measArray.GetSize() / osr) * 2);
    }

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        edge_data[sitecount].MSR_SZ           = measArray[*siterator].GetSize();
        edge_data[sitecount].I_SZ             = iIdeal[*siterator].GetSize();
        edge_data[sitecount].Q_SZ             = qIdeal[*siterator].GetSize();
        edge_data[sitecount].FILTER_SZ        = filter[*siterator].GetSize();
        edge_data[sitecount].SPECTRUM_SZ      = spectrum[*siterator].GetSize();
        edge_data[sitecount].CONSTELLATION_SZ = constellation[*siterator].GetSize();
        edge_data[sitecount].meas_ary         = NULL;
        edge_data[sitecount].i_ary            = NULL;
        edge_data[sitecount].q_ary            = NULL;
        edge_data[sitecount].filter           = NULL;
        edge_data[sitecount].spectrum         = NULL;
        edge_data[sitecount].constellation    = NULL;
        edge_data[sitecount].extendedresults = true;

        // Get pointers
        if (edge_data[sitecount].MSR_SZ)
            measArray[*siterator].GetPointers(edge_data[sitecount].meas_ary, not_needed);

        if (edge_data[sitecount].I_SZ)
            iIdeal[*siterator].GetPointers(edge_data[sitecount].i_ary, not_needed);

        if (edge_data[sitecount].Q_SZ)
            qIdeal[*siterator].GetPointers(edge_data[sitecount].q_ary, not_needed);

        if (edge_data[sitecount].FILTER_SZ)
            filter[*siterator].GetPointers(edge_data[sitecount].filter, not_needed);

        if (edge_data[sitecount].SPECTRUM_SZ)
            spectrum[*siterator].GetPointers(edge_data[sitecount].spectrum, not_needed);

        if (edge_data[sitecount].CONSTELLATION_SZ)
            constellation[*siterator].GetPointers(edge_data[sitecount].constellation, not_needed);

        edge_data[sitecount].F_if           = ifFreq;
        edge_data[sitecount].sample_rate    = sampleRate;
        edge_data[sitecount].osr            = osr;
        edge_data[sitecount].demod_function = lib_function;

        edge_data[sitecount].fftAlgo = &Ffts[sitecount];

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_edge_demod,
                                          &edge_data[sitecount]);
        }
        else
        {
            do_edge_demod(&edge_data[sitecount]);
        }
    }

    //    if(evm_results.GetSize() != 2)
    //    {
    //        evm_results.Resize(2);
    //    }

    if(evmResults.GetSize()<7)
    {
        evmResults.Resize(7);
    
    }

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);
        evmResults[*siterator][0] = edge_data[sitecount].results[0];       //rmsEvm
        evmResults[*siterator][1] = edge_data[sitecount].results[1];    //originOffset
        evmResults[*siterator][2] = edge_data[sitecount].results[2];    //IQPhase Error degrees
        evmResults[*siterator][3] = edge_data[sitecount].results[3];    //magError dB
        evmResults[*siterator][4] = edge_data[sitecount].results[4];    //I/Q Mag Imbalance dB
        evmResults[*siterator][5] = edge_data[sitecount].results[5];    //evm 95Pctile percent
        evmResults[*siterator][6] = edge_data[sitecount].results[6];    //evm peak

        
    }
    return (0);


}



IntS ModDemodEdge::Sworfs (const FloatM1D &measArray, const FloatM1D &filterFft, FloatS ifFreq, FloatS sampleRate, IntS osr, IntS numFreqs, const FloatM1D &freqOffsetArray, FloatM1D &sworfsResults){
    if(ifFreq == 0 || sampleRate == 0 || osr == 0 || numFreqs == 0){
        fprintf(stderr, "ModDemodEdge::SWORFS ERROR Input IF frequency, sample rate, OSR, number of frequecies in frequency list cannot be zero. Please verify input parameters! \n");
        return (-1);
    }
    void *lib_function = NULL;
    double *not_needed = NULL;
    const double *not_neededConst = NULL;
 
    int NumSites = ActiveSites.GetNumSites();

    vector<sworfs_data_struct> sworfs_data;
    vector<pthread_t>          demod_thread;
    vector<pthread_attr_t>     demod_thread_attrib;

    std::vector<wFft> Ffts(NumSites, wFft());

    bool threadit = false;
    DEMOD_EXECUTE_MODE mode = m_pluginLibAccess.GetExecutionMode();
    // if(mode == MODE_PARALLEL) //do not delete this
    //    threadit = true;

    //Making data structures multisite
    sworfs_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    int measSize = measArray.GetSize();
    int filterFftSize = filterFft.GetSize();
    if( (measSize != filterFftSize) ){
        fprintf(stderr, "ModDemodEdge::SWORFS ERROR measArray, spectrum and filter must have the same dimensions\n");
        return (-1);
    }

    if((int)freqOffsetArray.GetSize() /3 != numFreqs)
        return(1);
    sworfsResults.Resize(freqOffsetArray.GetSize() /3, -999.99);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount){
        sworfs_data[sitecount].MSR_SZ           = measArray[*siterator].GetSize();
        sworfs_data[sitecount].FILTER_SZ        = filterFft[*siterator].GetSize();
        sworfs_data[sitecount].FREQOFFSET_SZ    = freqOffsetArray[*siterator].GetSize();
        sworfs_data[sitecount].RESULTS_SZ       = sworfsResults[*siterator].GetSize();
        sworfs_data[sitecount].measArray        = NULL;
        sworfs_data[sitecount].filterFftArray   = NULL;
        sworfs_data[sitecount].freqOffsetArray  = NULL;
        sworfs_data[sitecount].results          = NULL;

        // Get pointers
        if (sworfs_data[sitecount].MSR_SZ)
            measArray[*siterator].GetPointers(sworfs_data[sitecount].measArray, not_neededConst);

        if (sworfs_data[sitecount].FILTER_SZ)
            filterFft[*siterator].GetPointers(sworfs_data[sitecount].filterFftArray, not_neededConst);
        
        if (sworfs_data[sitecount].FREQOFFSET_SZ)
            freqOffsetArray[*siterator].GetPointers(sworfs_data[sitecount].freqOffsetArray, not_neededConst);
        
        if (sworfs_data[sitecount].RESULTS_SZ)
            sworfsResults[*siterator].GetPointers(sworfs_data[sitecount].results, not_needed);
        
        sworfs_data[sitecount].F_if           = ifFreq;
        sworfs_data[sitecount].sample_rate    = sampleRate;
        sworfs_data[sitecount].osr            = osr;
        sworfs_data[sitecount].numFreqs       = numFreqs;
        sworfs_data[sitecount].fftAlgo        = &Ffts[sitecount];

        if (threadit){
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_edge_sworfs,
                                          &sworfs_data[sitecount]);
        }else{
            do_edge_sworfs(&sworfs_data[sitecount]);
        }
    }

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount){
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);

        if((int)sworfs_data[sitecount].RESULTS_SZ == (int)sworfsResults.GetSize()){
            for(int i=0; i<sworfsResults.GetSize(); i++){
                sworfsResults[*siterator][i] = sworfs_data[sitecount].results[i];    
            }
        }
    }

    return (0);
} //ModDemodEdge::Sworfs

IntS ModDemodEdge::Sworfs (const FloatM1D &measArray, FloatS sampleRate, const FloatS1D &freqOffsetArrayInput, FloatS sworfsResBw, FloatS sworfsVideoBw, FloatM1D &sworfsResults){
    if(sampleRate == 0 || sworfsResBw == 0 || sworfsVideoBw == 0){
        fprintf(stderr, "ModDemodEdge::SWORFS ERROR Input sample rate, filter resolution bandwidth, video bandwidth cannot be zero. Please verify input parameters! \n");
        return (-1);
    }
    int numFreqs = freqOffsetArrayInput.GetSize();

    //Build freqOffsetArray with triplet [freqOffset, resBw, videoBw] to comply with legacy Sworfs code
    FloatS1D freqOffsetArray(numFreqs * 3);
    for(int i=0; i<numFreqs; i++){
        freqOffsetArray[(i * 3)]     = freqOffsetArrayInput[i];
        freqOffsetArray[(i * 3) + 1] = sworfsResBw;
        freqOffsetArray[(i * 3) + 2] = sworfsVideoBw;
    }
    FloatM1D freqOffsetArrayInputUsed = freqOffsetArray;

    //Design filter 
    unsigned measArraySize = measArray.GetSize();
    float *tempFilter = NULL;
    tempFilter = new float[measArraySize];
    
    //Measurement filter is designed for half of the bandwidth defined by the standard
    float F_3db_baseband = sworfsResBw/2.0; 
    int filterOrder = 7;
    int whichFilter = 1;
    int filterStatus = EdgeDemod::Orfs_msr_filter(tempFilter, measArraySize, F_3db_baseband, filterOrder, sampleRate, whichFilter);
    
    FloatS1D tempFilterNew(measArraySize);
    for(long unsigned i = 0; i<measArraySize; i++){
        tempFilterNew[i] = tempFilter[i];
    }
    FloatM1D filterFftArray =  tempFilterNew;

    float ifFreq = sampleRate/4.0;

    int osr = 32;
    int result = Sworfs (measArray, filterFftArray, ifFreq, sampleRate, osr, numFreqs, freqOffsetArrayInputUsed, sworfsResults);
 
    delete [] tempFilter;
    
    return(result);
} //ModDemodEdge::Sworfs

IntS ModDemodEdge::Sworfs (const FloatM1D &measArray, FloatS sampleRate, FloatM1D &sworfsResults){
    if(sampleRate == 0){
        fprintf(stderr, "ModDemodEdge::SWORFS ERROR Input sample rate cannot be zero. Please verify input parameters! \n");
        return (-1);
    }

    //Params defined by standard 3GPP TS45.005 Setion 4.2.2.1 Table 4.2-4a
    FloatS1D freqOffsetArrayInput(7);
    freqOffsetArrayInput[0] = -600e3;
    freqOffsetArrayInput[1] = -400e3;
    freqOffsetArrayInput[2] = -200e3;
    freqOffsetArrayInput[3] = 0.0;
    freqOffsetArrayInput[4] = 200e3;
    freqOffsetArrayInput[5] = 400e3;
    freqOffsetArrayInput[6] = 600e3;

    FloatS resBw = 30e3;
    FloatS videoBw = 100e3;
    
    int result = Sworfs(measArray, sampleRate, freqOffsetArrayInput, resBw, videoBw, sworfsResults);
    
    return(result);
} //ModDemodEdge::Sworfs









    }; // namespace APPS
};     // namespace UTL         
