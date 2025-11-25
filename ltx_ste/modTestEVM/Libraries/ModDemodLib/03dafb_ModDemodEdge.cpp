///////////////////////////////////////////////////////////////////
//Name:          ModDemodEdgecpp
//Purpose:       Edge Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Sep 30, 2011   Created
///////////////////////////////////////////////////////////////////

#include "ModDemodEdge.h"
#include "ModDemodEdgeData.h"
#include "edge_demod.h"
#include <vector>
#include <stdio.h>

using namespace std;

//ModDemodEdge EDGE;

void *do_edge_demod( void *edge_data)
{
    edge_data_struct *data = (edge_data_struct *)edge_data;
    EDGEDemod_t EDGEDemod = (EDGEDemod_t)data->demod_function;
    
    if(EDGEDemod == NULL)
    {
    
         EdgeDemodScaledDbl(data->meas_ary, data->MSR_SZ, data->F_if, data->sample_rate, data->osr, data->i_ary, data->I_SZ, data->q_ary, data->Q_SZ, data->filter, data->FILTER_SZ, data->spectrum, data->SPECTRUM_SZ, data->results, data->constellation, data->CONSTELLATION_SZ);

    }else
    {  
        EDGEDemod(data->meas_ary, data->MSR_SZ, data->F_if, data->sample_rate, data->osr, data->i_ary, data->I_SZ, data->q_ary, data->Q_SZ, data->filter, data->FILTER_SZ, data->spectrum, data->SPECTRUM_SZ, data->results, data->constellation, data->CONSTELLATION_SZ);
    }


    return(NULL);
}

ModDemodEdge::ModDemodEdge():m_pluginLibAccess(false)
{
//    printf("Initializing Modulation Library for EDGE\n");
}

ModDemodEdge::~ModDemodEdge()
{
}

EdgeWaveformData ModDemodEdge::GetWaveformData(const StringS &urfTag)
{
    SitesContext cxt(LOADED_SITES_TYPE);
    EdgeWaveformData data;
   
    static_cast<BasicRfWaveform&>(data) = m_waveformCacheAccess.GetBasicWaveform(urfTag);
 
    FloatS1D   filter, ichip, qchip, ref;

    m_waveformCacheAccess.GetFilterFreqResponse(urfTag, filter);
    m_waveformCacheAccess.GetReferenceArray(urfTag, ref);
    
    m_waveformCacheAccess.GetIdealIChips(urfTag, ichip);
    m_waveformCacheAccess.GetIdealQChips(urfTag, qchip);
  
    
    data.refSpectrum = ref;
    data.filter = filter;
    data.iIdeal = ichip;
    data.qIdeal = qchip;
    data.chipRate = m_waveformCacheAccess.GetIdealChipRate(urfTag);
    data.refSampleRate = m_waveformCacheAccess.GetReferenceSampleRate(urfTag);
    
   
   
    data.sliceSize = data.refSpectrum.GetSize();
    
     data.refOversamplingRatio = data.sliceSize/data.iIdeal.GetSize();
    
    return(data);

}


IntS ModDemodEdge::Evm(FloatM1D &measureArray, EdgeWaveformData &referenceWaveData, EdgeEvmData &evmResults)
{

return(Evm(measureArray, referenceWaveData.iIdeal, referenceWaveData.qIdeal,referenceWaveData.refSpectrum, referenceWaveData.filter, referenceWaveData.refSampleRate, referenceWaveData.refSampleRate/4,referenceWaveData.refOversamplingRatio, evmResults));





}

IntS ModDemodEdge::Evm (FloatM1D &measArray, FloatM1D &i_ideal, FloatM1D &q_ideal, FloatM1D &spectrum, FloatM1D &filter, FloatS sampleRate, FloatS ifFreq, IntS osr, EdgeEvmData &evmResults)
{
    if(!m_pluginLibAccess.GetLibsLoaded())
    {
        m_pluginLibAccess.LoadLibraries();
    }

    void *lib_function = m_pluginLibAccess.GetLibFunction("EdgeDemodScaledDbl");
    if(!lib_function)
    {
      //  fprintf(stderr, "EdgeEVM: ERROR Demodulation Function Not Found!\n");
       // return(-1);
       lib_function = NULL; //should already be
    }
 
    int NumSites = ActiveSites.GetNumSites();

    vector<edge_data_struct> edge_data;
    vector<pthread_t>demod_thread;
    vector<pthread_attr_t>demod_thread_attrib;
    
    bool threadit = false;
    DEMOD_EXECUTE_MODE mode = m_pluginLibAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    double *not_needed=NULL;

    edge_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);
    
    
    //Some Error Checking
    if(i_ideal.GetSize()!=q_ideal.GetSize())
    {
        fprintf(stderr, "ModDemodEdge::Evm  ERROR i_ideal and q_ideal must have the same dimensions\n");
        return(-1);
    }
    int measSize = measArray.GetSize();
    int specSize = spectrum.GetSize();
    int filtSize = filter.GetSize();
    if((measSize!=specSize)||(measSize!=filtSize)||(specSize!=filtSize))
    {
        fprintf(stderr, "ModDemodEdge::Evm ERROR measArray, spectrum and filter must have the same dimensions\n");
        return(-1);
    
    }
    
    if(evmResults.constellation.GetSize() != (measArray.GetSize()/osr)*2)
    {
        evmResults.constellation.Resize((measArray.GetSize()/osr)*2);
    } 

    double h;
    SiteIter siterator;
    int sitecount;
    int return_codez=0;
    for(siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        edge_data[sitecount].MSR_SZ         = measArray[*siterator].GetSize();
        edge_data[sitecount].I_SZ           = i_ideal[*siterator].GetSize();
        edge_data[sitecount].Q_SZ           = q_ideal[*siterator].GetSize();
        edge_data[sitecount].FILTER_SZ      = filter[*siterator].GetSize();
        edge_data[sitecount].SPECTRUM_SZ    = spectrum[*siterator].GetSize();   
        edge_data[sitecount].CONSTELLATION_SZ = evmResults.constellation[*siterator].GetSize();
        edge_data[sitecount].meas_ary       = NULL;
        edge_data[sitecount].i_ary          = NULL;
        edge_data[sitecount].q_ary          = NULL; 
        edge_data[sitecount].filter         = NULL; 
        edge_data[sitecount].spectrum       = NULL;
        edge_data[sitecount].constellation  = NULL;
        
        // Get pointers
        if(edge_data[sitecount].MSR_SZ)
            measArray[*siterator].GetPointers(edge_data[sitecount].meas_ary, not_needed);
  
        if(edge_data[sitecount].I_SZ )
            i_ideal[*siterator].GetPointers(edge_data[sitecount].i_ary, not_needed);
        
        if(edge_data[sitecount].Q_SZ  )
            q_ideal[*siterator].GetPointers(edge_data[sitecount].q_ary, not_needed);
            
        if(edge_data[sitecount].FILTER_SZ  )
            filter[*siterator].GetPointers(edge_data[sitecount].filter, not_needed);
            
        if(edge_data[sitecount].SPECTRUM_SZ   )
            spectrum[*siterator].GetPointers(edge_data[sitecount].spectrum, not_needed);
            
        if(edge_data[sitecount].CONSTELLATION_SZ  )
            evmResults.constellation[*siterator].GetPointers(edge_data[sitecount].constellation, not_needed);
            
        edge_data[sitecount].F_if           = ifFreq;
        edge_data[sitecount].sample_rate    = sampleRate;
        edge_data[sitecount].osr            = osr;
        edge_data[sitecount].demod_function = lib_function;
        
        if(threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount] , PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_edge_demod, &edge_data[sitecount]);
        }else
        {
            do_edge_demod(&edge_data[sitecount]);
        }
    }

//    if(evm_results.GetSize() != 2)
//    {
//        evm_results.Resize(2);
//    }

    for(siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if(threadit)pthread_join(demod_thread[sitecount], NULL);
        evmResults.evm[*siterator] = edge_data[sitecount].results[0];
        evmResults.originOffset[*siterator] = edge_data[sitecount].results[1];
    }
    return(0);
}
