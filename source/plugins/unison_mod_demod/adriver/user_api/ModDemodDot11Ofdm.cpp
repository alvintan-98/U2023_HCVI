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

#include "UTL_ModDemodDot11Ofdm.h"
#include "Dot11n_DSP.h"
#include "ModDemodDot11OfdmData.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "RfConfiguration.h"
#include <stdio.h>
#include <vector>

#include "Dot11DemodDsp.h"
#include "FftwImpl.h"
#include "ModDemodCalcRunner.h"

using namespace std;

namespace UTL {
    namespace APPS {

int Dot11OfdmWaveformData::LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath)
{
    SitesContext cxt(LOADED_SITES_TYPE);
    int          ret = m_waveReader.LoadWaveformFile(waveIdString, waveformFilePath);

    (*this).waveIdString = waveIdString;

    FloatS1D iTemp, qTemp;
    m_waveReader.GetBasebandArrays(waveIdString, iTemp, qTemp);
    bbSamples = m_waveReader.GetBasebandSamples(waveIdString);

    // If the baseband samples is specified greater than the stored size, pad the
    // waveform out
    // this is the case for various duty cycles
    if (bbSamples != 0 && bbSamples > iTemp.GetSize())
    {
        iTemp.Resize(bbSamples, SV_CONTENT_KEEP);
        qTemp.Resize(bbSamples, SV_CONTENT_KEEP);
    }
    iArray          = iTemp;
    qArray          = qTemp;
    bbSampleRate    = m_waveReader.GetBasebandSampleRate(waveIdString);
    bbPeakToAverage = m_waveReader.GetBasebandPeakToAverage(waveIdString);
    bbBandwidth     = m_waveReader.GetBasebandBandwidth(waveIdString);
    m_waveReader.GetCplxReferenceArray(waveIdString, iTemp);

    refArray      = iTemp;
    refSampleRate = m_waveReader.GetReferenceSampleRate(waveIdString);

    (*this).channelType = CHAN_UNDEFINED;
    unsigned value;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "Dot11ChannelType"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "Dot11ChannelType", value);
        (*this).channelType = (Dot11ChannelType)value;
    }

    return (ret);
}

/*
 *  Internal class used to hold debug arrays for plotting
 */
class OfdmPlotData
{
  public:
    OfdmPlotData(){};
    ~OfdmPlotData(){};
        
    FloatM1D CplxIdeal;
    FloatM1D CplxMeasured;
    FloatM1D constellationIdeal;
    FloatM1D constellationMeasured;
    FloatM1D evmVsSymbol;
    FloatM1D pilotMagVsSymbol;
    FloatM1D pilotPhaseVsSymbol;
    FloatM1D hfCfft;
        
    UnsignedM numSd;
        
    FloatM sampleRateUsed;
    FloatM evmRmsPct;
    FloatM evmRmsDb;
        
    FloatM evmRmsPeakPct;
    FloatM evmRmsPeakDb;
        
    BoolM ampTrack;
    BoolM phaseTrack;
    BoolM triggered;
        
    UnsignedM syncWindow;
    UnsignedM syncLoc;
        
    UnsignedM NumTrainingSymbols;
        
    Dot11ChannelType channelType;
    FloatS           sampleRate;
};

// ModDemodDot11 DOT11;

// void *do_dot11_demod(void *dot11_data)
//{
//    dot11_data_struct *data = (dot11_data_struct *)dot11_data;
//    DOT11nDemod_t DOT11nDemod = (DOT11nDemod_t)data->demod_function;
//    if(DOT11nDemod == NULL)
//    {
//       Dot11nDemodDbl (data->msr_ary, data->msr_sz, data->ref_ary,
//       data->ref_sz, data->channel_type, data->amp_track, data->F_if,
//       data->FS, data->equalizer_training, data->trigger, &data->result[0],
//       data->const_ary, data->const_sz, data->debug_switch, data->odata);
//    }else
//    {
//        DOT11nDemod(data->msr_ary, data->msr_sz, data->ref_ary, data->ref_sz,
//        data->channel_type, data->amp_track, data->F_if, data->FS,
//        data->equalizer_training, data->trigger, &data->result[0],
//        data->const_ary, data->const_sz, data->debug_switch, data->odata);
//    }
//    return(NULL);
//}

void *do_deshuffle(void *deshuffle_data)
{
    deshuffle_data_struct *data      = (deshuffle_data_struct *)deshuffle_data;
    Deshuffle_t            Deshuffle = (Deshuffle_t)data->demod_function;
    if (Deshuffle == NULL)
    {
        DeshuffleDbl(data->msr_ary, data->msr_sz, data->bin_stride, data->fftAlgo);
    }
    else
    {
        Deshuffle(data->msr_ary, data->msr_sz, data->bin_stride, data->fftAlgo);
    }
    return (NULL);
}

void *do_deshufflecplx(void *deshufflecplx_data)
{
    deshufflecplx_data_struct *data      = (deshufflecplx_data_struct *)deshufflecplx_data;
    DeshuffleCplx_t            Deshuffle = (DeshuffleCplx_t)data->demod_function;
    if (Deshuffle == NULL)
    {
        DeshuffleToCplxDbl(data->msr_ary, data->msr_sz, data->cplx_ary, data->cplx_sz, data->if_bin, data->bin_stride,
                           data->fftAlgo);
    }
    else
    {
        Deshuffle(data->msr_ary, data->msr_sz, data->cplx_ary, data->cplx_sz, data->if_bin, data->bin_stride,
                  data->fftAlgo);
    }
    return (NULL);
}

void *do_deshufflecplx2(void *deshufflecplx_data)
{
    deshufflecplx_data_struct *data      = (deshufflecplx_data_struct *)deshufflecplx_data;
    DeshuffleCplx_t            Deshuffle = (DeshuffleCplx_t)data->demod_function;

    if (Deshuffle == NULL)
    {

        DeshuffleToCplxDbl2(data->msr_ary, data->msr_sz, data->cplx_ary, data->cplx_sz, data->if_bin, data->bin_stride,
                            data->fftAlgo);
    }
    else
    {
        Deshuffle(data->msr_ary, data->msr_sz, data->cplx_ary, data->cplx_sz, data->if_bin, data->bin_stride,
                  data->fftAlgo);
    }
    return (NULL);
}

ModDemodDot11Ofdm::ModDemodDot11Ofdm()
    : m_pluginAccess(false)
{
    RegisterRfWaveParameters();
}

ModDemodDot11Ofdm::~ModDemodDot11Ofdm() {}
Dot11OfdmWaveformData ModDemodDot11Ofdm::GetWaveformData(const StringS &waveIdString)
{
    SitesContext          cxt(LOADED_SITES_TYPE);
    Dot11OfdmWaveformData data;
    FloatS1D              iTemp, qTemp;
    m_waveAccess.GetBasebandArrays(waveIdString, iTemp, qTemp);
    data.bbSamples = m_waveAccess.GetBasebandSamples(waveIdString);

    data.waveIdString = waveIdString;

    // If the baseband samples is specified greater than the stored size, pad the
    // waveform out
    // this is the case for various duty cycles
    if (data.bbSamples != 0 && data.bbSamples > iTemp.GetSize())
    {
        iTemp.Resize(data.bbSamples, SV_CONTENT_KEEP);
        qTemp.Resize(data.bbSamples, SV_CONTENT_KEEP);
    }
    data.iArray          = iTemp;
    data.qArray          = qTemp;
    data.bbSampleRate    = m_waveAccess.GetBasebandSampleRate(waveIdString);
    data.bbPeakToAverage = m_waveAccess.GetBasebandPeakToAverage(waveIdString);
    data.bbBandwidth     = m_waveAccess.GetBasebandBandwidth(waveIdString);
    m_waveAccess.GetCplxReferenceArray(waveIdString, iTemp);

    data.refArray      = iTemp;
    data.refSampleRate = m_waveAccess.GetReferenceSampleRate(waveIdString);

    data.channelType = CHAN_UNDEFINED;
    unsigned value;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "Dot11ChannelType"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "Dot11ChannelType", value);
        data.channelType = (Dot11ChannelType)value;
    }

    return (data);
}

/*
 * Calculate EVM With Data analysis display
 */
IntS ModDemodDot11Ofdm::OfdmDemod(FloatM1D &measArray, FloatM1D &refArray, const Dot11ChannelType CHAN_TYPE,
                                  const Dot11PilotTracking PILOT_TRACK, const FloatS ifFreq, const FloatS sampleRate,
                                  const Dot11EqualizerTraining EQ_TRAIN, const Dot11Trigger TRIGGER,
                                  OfdmEvmData &evm_results, const BoolS &enablePlots, const StringS &plotTag)
{

    void *lib_function = NULL;
    int   NumSites     = ActiveSites.GetNumSites();

    if (measArray.GetSize() < refArray.GetSize())
    {
        fprintf(stderr, "Dot11OfdmEVM:: ERROR Size of measArray should not be "
                        "smaller than the size of refArray!\n");
        return (-1);
    }

    // vector<dot11_data_struct> dot11_data;
    vector<pthread_t>      demod_thread;
    vector<pthread_attr_t> demod_thread_attrib;

    std::vector<demodCalcDataStruct> calcdata;
    std::vector<Dot11Demodulator>    Demodulators;
    std::vector<wFft>                dot11Ffts;

    dot11Ffts.reserve(NumSites);
    Demodulators.reserve(NumSites);

    for (int i = 0; i < NumSites; i++)
    {
        wFft xFft;
        dot11Ffts.push_back(xFft);
    }

    vector<OfdmData> debug_data;
    OfdmPlotData     plotData;

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    UnsignedS sizeToUse;
    // Size the plot arrays
    //    if (enablePlots)
    //    {
    //         sizeToUse = measArray.GetSize();
    //         plotData.CplxMeasured.Resize(sizeToUse);
    //         plotData.CplxIdeal.Resize(refArray.GetSize());
    //         plotData.constellationMeasured.Resize(sizeToUse);
    //         plotData.constellationIdeal.Resize(sizeToUse);
    //         plotData.evmVsSymbol.Resize(sizeToUse);
    //         plotData.pilotPhaseVsSymbol.Resize(sizeToUse);
    //         plotData.pilotMagVsSymbol.Resize(sizeToUse);
    ////         plotData.longTrainingIdeal.Resize(sizeToUse);
    //  //       plotData.longTrainingMeas.Resize(sizeToUse);
    //    }

    /// TTTTTTTTTTTTT
    //  FloatM1D constel(measArray.GetSize());

    double *not_needed = NULL;

    calcdata.resize(NumSites);
    // dot11_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);
    debug_data.resize(NumSites);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;

    int     msr_sz, ref_sz;    //, const_sz;
    double *msr_ary, *ref_ary; //, *const_ary;

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {

        Demodulators.push_back(Dot11Demodulator(&dot11Ffts[sitecount])); // this was pre-allocated with reserve above

        msr_sz = measArray[*siterator].GetSize();
        ref_sz = refArray[*siterator].GetSize();

        msr_ary = NULL;
        ref_ary = NULL;

        if (msr_sz)
            measArray[*siterator].GetPointers(msr_ary, not_needed);

        if (ref_sz)
            refArray[*siterator].GetPointers(ref_ary, not_needed);

        Demodulators[sitecount].SetParams(msr_ary, msr_sz, ref_ary, ref_sz, CHAN_TYPE, PILOT_TRACK, ifFreq, sampleRate,
                                          EQ_TRAIN, TRIGGER); //, const_ary, const_sz);
        calcdata[sitecount].demod = &Demodulators[sitecount];

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            //  return_codez = pthread_create(&demod_thread[sitecount],
            //  &demod_thread_attrib[sitecount], do_dot11_demod,
            //  &dot11_data[sitecount]);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_calc,
                                          &calcdata[sitecount]);
        }
        else
        {
            //   do_dot11_demod( &dot11_data[sitecount]);
            Demodulators[sitecount].RunCalc();
        }
        // printf("call\n");
    }

    int maxConstSize      = 0;
    int maxSymbolSize     = 0;
    int maxTimeDomainSize = 0;
    int maxNumTones       = 0;

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);

        // printf("join\n");
        // evm_results[*siterator][0] = dot11_data[sitecount].result[0];
        // evm_results[*siterator][1] = dot11_data[sitecount].result[1];
        evm_results.evm[*siterator]   = Demodulators[sitecount].GetEvmResult();
        evm_results.evmdB[*siterator] = Demodulators[sitecount].GetEvmResult(true);

        evm_results.peakSymbolEvm[*siterator]         = Demodulators[sitecount].GetPeakSymbolEvm();
        evm_results.peakSymbolEvmdB[*siterator]       = Demodulators[sitecount].GetPeakSymbolEvm(true);
        evm_results.peakSymbolEvmLocation[*siterator] = Demodulators[sitecount].GetPeakEvmSymbol();

        if (Demodulators[sitecount].GetConstellationSize() > maxConstSize)
            maxConstSize = Demodulators[sitecount].GetConstellationSize();

        if (enablePlots || evm_results.enableEvmVsSymbol)
        {
            if (Demodulators[sitecount].GetNumSymbolsAnalyzed() > maxSymbolSize)
                maxSymbolSize = Demodulators[sitecount].GetNumSymbolsAnalyzed();
        }

        if (enablePlots)
        {
            if (Demodulators[sitecount].GetNumSymbolsAnalyzed() > maxSymbolSize)
                maxSymbolSize = Demodulators[sitecount].GetNumSymbolsAnalyzed();

            if (Demodulators[sitecount].GetMeasureTimeDomainSize() > maxTimeDomainSize)
                maxTimeDomainSize = Demodulators[sitecount].GetMeasureTimeDomainSize();

            if (Demodulators[sitecount].GetCfftSize() > maxNumTones)
                maxNumTones = Demodulators[sitecount].GetNumTones();
        }
    }

    // resizing of plot data
    if (enablePlots)
    {
        plotData.constellationIdeal.Resize(maxConstSize, SV_CONTENT_LOSE);
        plotData.evmVsSymbol.Resize(maxSymbolSize, SV_CONTENT_LOSE);
        plotData.pilotMagVsSymbol.Resize(maxSymbolSize, SV_CONTENT_LOSE);
        plotData.pilotPhaseVsSymbol.Resize(maxSymbolSize, SV_CONTENT_LOSE);
        plotData.CplxMeasured.Resize(maxTimeDomainSize, SV_CONTENT_LOSE);
        plotData.CplxIdeal.Resize(maxTimeDomainSize, SV_CONTENT_LOSE);
        plotData.hfCfft.Resize(maxNumTones * 2, SV_CONTENT_LOSE);
    }

    if (evm_results.enableEvmVsSymbol)
    {
        evm_results.evmVsSymbol.Resize(maxSymbolSize, SV_CONTENT_LOSE);
    }
    if (evm_results.enableConstellation)
    {
        evm_results.constellation.Resize(maxConstSize, SV_CONTENT_LOSE);
    }

    double *cnst;
    double *blah;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (evm_results.enableConstellation)
        {
            evm_results.constellation[*siterator].GetPointers(cnst, blah);
            Demodulators[sitecount].CopyConstellationMsr(cnst, maxConstSize);
        }
        if (evm_results.enableEvmVsSymbol)
        {
            evm_results.evmVsSymbol[*siterator].GetPointers(cnst, blah);
            Demodulators[sitecount].CopyEvmVsSymbol(cnst, maxConstSize);
        }

        // copying of plot data
        if (enablePlots)
        {
            plotData.constellationIdeal[*siterator].GetPointers(cnst, blah);
            Demodulators[sitecount].CopyConstellationRef(cnst, maxConstSize);

            plotData.evmVsSymbol[*siterator].GetPointers(cnst, blah);
            Demodulators[sitecount].CopyEvmVsSymbol(cnst, maxSymbolSize);

            plotData.pilotMagVsSymbol[*siterator].GetPointers(cnst, blah);
            Demodulators[sitecount].CopyPilotMagVsSymbol(cnst, maxSymbolSize);

            plotData.pilotPhaseVsSymbol[*siterator].GetPointers(cnst, blah);
            Demodulators[sitecount].CopyPilotPhaseVsSymbol(cnst, maxSymbolSize);

            plotData.CplxMeasured[*siterator].GetPointers(cnst, blah);
            Demodulators[sitecount].CopyMeasureTimeDomain(cnst, maxTimeDomainSize);

            plotData.CplxIdeal[*siterator].GetPointers(cnst, blah);
            Demodulators[sitecount].CopyReferenceTimeDomain(cnst, maxTimeDomainSize);

            plotData.hfCfft[*siterator].GetPointers(cnst, blah);
            Demodulators[sitecount].CopyChannelResponseCplx(cnst, maxNumTones * 2);

            plotData.numSd[*siterator]   = Demodulators[sitecount].GetNumSd();
            plotData.syncLoc[*siterator] = Demodulators[sitecount].GetSyncSampleLocation();
        }
    }

    if (enablePlots)
    {
        plotData.constellationMeasured = evm_results.constellation;
        plotData.evmRmsPct             = evm_results.evm;
        plotData.evmRmsDb              = evm_results.evmdB;

        plotData.evmRmsPeakPct = evm_results.peakSymbolEvm;
        plotData.evmRmsPeakDb  = evm_results.peakSymbolEvmdB;

        Plot(plotData, plotTag);
    }

    return (0);
}

IntS ModDemodDot11Ofdm::Deshuffle(FloatM1D &measArray, const UnsignedS stride)
{
    //    if(!m_pluginAccess.GetLibsLoaded())
    //    {
    //        m_pluginAccess.LoadLibraries();
    //    }

    void *lib_function = NULL;
    //    lib_function = m_pluginAccess.GetLibFunction("DeshuffleDbl");
    //
    //    if(!lib_function)
    //    {
    //        //fprintf(stderr, "Deshuffle: ERROR Function Not Found!\n");
    //        //return(-1);
    //    }

    int NumSites = ActiveSites.GetNumSites();

    vector<deshuffle_data_struct> deshuffle_data;
    vector<pthread_t>             demod_thread;
    vector<pthread_attr_t>        demod_thread_attrib;

    std::vector<wFft> dot11Ffts(NumSites, wFft());

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    threadit = false; // force serial execution for this one. FFT implementation
                      // is not thread safe. Not planning on re-implementing this
                      // because its use will be minimized or eliminated with
                      // hummingbird

    double *not_needed = NULL;

    deshuffle_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        deshuffle_data[sitecount].msr_sz  = measArray[*siterator].GetSize();
        deshuffle_data[sitecount].msr_ary = NULL;

        if (deshuffle_data[sitecount].msr_sz)
            measArray[*siterator].GetPointers(deshuffle_data[sitecount].msr_ary, not_needed);

        deshuffle_data[sitecount].fftAlgo = &dot11Ffts[sitecount];

        deshuffle_data[sitecount].bin_stride     = stride;
        deshuffle_data[sitecount].demod_function = lib_function;

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_deshuffle,
                                          &deshuffle_data[sitecount]);
        }
        else
        {
            do_deshuffle(&deshuffle_data[sitecount]);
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

IntS ModDemodDot11Ofdm::DeshuffleToComplex(FloatM1D &measArray, FloatM1D &complexArrayOut, const UnsignedS ifBin,
                                           const UnsignedS stride)
{
    //    if(!m_pluginAccess.GetLibsLoaded())
    //    {
    //        m_pluginAccess.LoadLibraries();
    //    }

    void *lib_function = NULL;
    //    lib_function = m_pluginAccess.GetLibFunction("DeshuffleToCplxDbl");
    //
    //    if(!lib_function)
    //    {
    //        //fprintf(stderr, "DeshuffleToCplxDbl: ERROR Function Not
    //        Found!\n");
    //        //return(-1);
    //    }

    int NumSites = ActiveSites.GetNumSites();

    vector<deshufflecplx_data_struct> deshuffle_data;
    vector<pthread_t>                 demod_thread;
    vector<pthread_attr_t>            demod_thread_attrib;
    std::vector<wFft>                 dot11Ffts(NumSites, wFft());

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    threadit = false; // force serial execution for this one. FFT implementation
                      // is not thread safe. Not planning on re-implementing this
                      // because its use will be minimized or eliminated with
                      // hummingbird

    double *not_needed = NULL;

    deshuffle_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        deshuffle_data[sitecount].msr_sz   = measArray[*siterator].GetSize();
        deshuffle_data[sitecount].msr_ary  = NULL;
        deshuffle_data[sitecount].cplx_sz  = complexArrayOut[*siterator].GetSize();
        deshuffle_data[sitecount].cplx_ary = NULL;

        if (deshuffle_data[sitecount].msr_sz)
            measArray[*siterator].GetPointers(deshuffle_data[sitecount].msr_ary, not_needed);

        if (deshuffle_data[sitecount].cplx_sz)
            complexArrayOut[*siterator].GetPointers(deshuffle_data[sitecount].cplx_ary, not_needed);

        deshuffle_data[sitecount].bin_stride     = stride;
        deshuffle_data[sitecount].if_bin         = ifBin;
        deshuffle_data[sitecount].demod_function = lib_function;

        deshuffle_data[sitecount].fftAlgo = &dot11Ffts[sitecount];

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_deshufflecplx,
                                          &deshuffle_data[sitecount]);
        }
        else
        {
            do_deshufflecplx(&deshuffle_data[sitecount]);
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
IntS ModDemodDot11Ofdm::DeshuffleToComplex2(FloatM1D &measArray, FloatM1D &complexArrayOut, const UnsignedS ifBin,
                                            const UnsignedS stride)
{
    //    if(!m_pluginAccess.GetLibsLoaded())
    //    {
    //        m_pluginAccess.LoadLibraries();
    //    }
    // printf("sadfasdfsa\n");
    void *lib_function = NULL;
    //  lib_function = m_pluginAccess.GetLibFunction("DeshuffleToCplxDbl2");
    //  lib_function = m_pluginAccess.GetLibFunction("DeshuffleToCplxDbl");

    //    if(!lib_function)
    //    {
    //        //fprintf(stderr, "DeshuffleToCplxDbl: ERROR Function Not
    //        Found!\n");
    //        //return(-1);
    //    }

    int NumSites = ActiveSites.GetNumSites();

    vector<deshufflecplx_data_struct> deshuffle_data;
    vector<pthread_t>                 demod_thread;
    vector<pthread_attr_t>            demod_thread_attrib;

    std::vector<wFft> dot11Ffts(NumSites, wFft());

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    threadit = false; // force serial execution for this one. FFT implementation
                      // is not thread safe. Not planning on re-implementing this
                      // because its use will be minimized or eliminated with
                      // hummingbird

    double *not_needed = NULL;

    deshuffle_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        deshuffle_data[sitecount].msr_sz   = measArray[*siterator].GetSize();
        deshuffle_data[sitecount].msr_ary  = NULL;
        deshuffle_data[sitecount].cplx_sz  = complexArrayOut[*siterator].GetSize();
        deshuffle_data[sitecount].cplx_ary = NULL;

        if (deshuffle_data[sitecount].msr_sz)
            measArray[*siterator].GetPointers(deshuffle_data[sitecount].msr_ary, not_needed);

        if (deshuffle_data[sitecount].cplx_sz)
            complexArrayOut[*siterator].GetPointers(deshuffle_data[sitecount].cplx_ary, not_needed);

        deshuffle_data[sitecount].bin_stride     = stride;
        deshuffle_data[sitecount].if_bin         = ifBin;
        deshuffle_data[sitecount].demod_function = lib_function;
        deshuffle_data[sitecount].fftAlgo        = &dot11Ffts[sitecount];

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_deshufflecplx,
                                          &deshuffle_data[sitecount]);
        }
        else
        {
            do_deshufflecplx(&deshuffle_data[sitecount]);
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

/*
 *  INTERNAL USE - Plotting function called by the EVM method
 */
void ModDemodDot11Ofdm::Plot(const OfdmPlotData &plotData, const StringS &optionalPlotID)
{
    StringS workspaceName;
    char    buff[1000];

    if (optionalPlotID != "")
    {
        workspaceName = optionalPlotID + "802.11 Ofdm DEMOD";
    }
    else
    {
        workspaceName = "802.11 Ofdm DEMOD";
    }

    FloatM1D envelope((plotData.CplxMeasured.GetSize()) / 2);
    MD_MATH.Envelope(plotData.CplxMeasured, envelope);
    envelope += 1e-19;
    envelope = MATH.Log(envelope) * 20.0;

    FloatM1D freqdomain((plotData.CplxMeasured.GetSize()) / 2);
    FloatM1D freqdomainshift((plotData.CplxMeasured.GetSize()) / 2);
    freqdomain = MATH.ComplexPowerFFT(plotData.CplxMeasured) + 1e-19;
    freqdomain = MATH.Log(freqdomain) * 10.0;
    freqdomain -= MATH.Max(freqdomain);
    MD_MATH.FftShift(freqdomain, freqdomainshift);

    UnsignedS numsymbols = plotData.evmVsSymbol.GetSize();
    FloatM1D  rmsEvmLine(numsymbols, plotData.evmRmsPct);

    //  VSAPlotter::PLOT.BasicLine("testering", "hfcfft", "hfcfft",
    //  plotData.hfCfft);

    FloatM1D phaze;
    FloatM1D mag;
    FloatM1D ramp;
    FloatM1D hf;

    MD_MATH.FftShift(plotData.hfCfft, hf);
    MD_MATH.PhaseProfile(hf, PHASE_DEG, phaze);

    UnsignedM numBins = phaze.GetSize() / 2;

    FloatM1D line =
        MATH.BestFitLine(phaze.Slice(phaze.GetSize() / 2 - numBins, phaze.GetSize() / 2 - numBins + numBins - 3));
    FloatM offset = line[0];
    FloatM slope  = line[1] - line[0];
    offset        = line[0] - (slope * (phaze.GetSize() / 2 - numBins));

    ramp.Resize(phaze.GetSize());
    VP.GenerateRamp(offset, slope, ramp, 1, phaze.GetSize());
    phaze -= ramp;

    FloatM avg1 = phaze[phaze.GetSize() / 2 - 1]; // MATH.Average(phaze.Slice(0, phaze.GetSize()/2-1));
    FloatM avg2 = phaze[phaze.GetSize() / 2];     // MATH.Average(phaze.Slice(phaze.GetSize()/2,
                                                  // phaze.GetSize()-1));
    FloatM delta = avg2 - avg1;
    phaze.Slice(phaze.GetSize() / 2, phaze.GetSize() - 1) -= delta;

    MD_MATH.Envelope(hf, mag);

    // VSAPlotter::PLOT.BasicLine(workspaceName, "phases", "hfcfftd", phaze);
    // VSAPlotter::PLOT.BasicLine("testering", "mag", "hfcfft",
    // 20.0*MATH.Log(mag+1e-19));

#if 1
    FloatM1D ccdfCurve;
    FloatM1D i, q;
    MD_MATH.DeInterleaveComplex(plotData.CplxMeasured, i, q);
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        FloatS1D is = i[*iter];
        FloatS1D qs = q[*iter];
        FloatS1D curv;
        MD_MATH.CcdfCurve(is, qs, curv);
        ccdfCurve.Resize(curv.GetSize());
        ccdfCurve[*iter] = curv;
    }
    ccdfCurve.Resize(ccdfCurve.GetSize() - 2);
    VSAPlotter::PlotConfiguration pconfigccdf = VSAPlotter::PLOT.GetConfigLine();
    pconfigccdf.dataconfig.Type               = PAIRS_LINE_PLOT;
    pconfigccdf.yaxisconfig.DisplayAsLog      = true;
    VSAPlotter::PLOT.Basic(workspaceName + "-CCDF", "ccdf", "measured", ccdfCurve, pconfigccdf);

    MD_MATH.DeInterleaveComplex(plotData.CplxIdeal, i, q);
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        FloatS1D is = i[*iter];
        FloatS1D qs = q[*iter];
        FloatS1D curv;
        MD_MATH.CcdfCurve(is, qs, curv);
        ccdfCurve.Resize(curv.GetSize());
        ccdfCurve[*iter] = curv;
    }
    ccdfCurve.Resize(ccdfCurve.GetSize() - 2);

    VSAPlotter::PLOT.Basic(workspaceName + "-CCDF", "ccdf", "reference", ccdfCurve, pconfigccdf);

#endif

    // printf("Num Training Symbols ");
    // plotData.NumTrainingSymbols.Print();
    // printf("\n");

    FloatM   iqSkew, magImb, dcOff;
    FloatM1D equalizerMag;
    FloatM1D equalizerPhase;

    // FloatM sig = MATH.Sigma(plotData.constellationMeasured );
    // FloatM mn = MATH.Average(plotData.constellationMeasured );
    // printf("Sigma = ");sig.Print();
    // printf("mean = ");mn.Print();

    // ComputeErrors(plotData.CplxMeasured, plotData.CplxIdeal,
    // plotData.channelType, plotData.sampleRate, iqSkew, magImb, dcOff);
    // ComputeDebugResults(plotData.longTrainingMeas,
    // plotData.longTrainingIdeal,plotData.NumTrainingSymbols,
    // plotData.sampleRateUsed, magImb, equalizerMag,  equalizerPhase);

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
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", plotData.evmRmsPct[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";
    htmlText += "<font color=\"white\">";

    // EVM (RMS) dB
    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">RMS EVM (dB)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", plotData.evmRmsDb[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

    // EVM (RMS) Pk
    htmlText += "<tr><td nowrap=\"nowrap\">RMS EVM Pk (%)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", plotData.evmRmsPeakPct[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

    // EVM (RMS) Pk
    htmlText += "<tr><td nowrap=\"nowrap\">RMS EVM Pk (dB)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", plotData.evmRmsPeakDb[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

    // Mag Imb
    //    htmlText += "<tr><td nowrap=\"nowrap\">Mag Imbalance (dB)</td>";
    //    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //    {
    //        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%f</td>",
    //        magImb[*iter].GetScalarValue());
    //        htmlText += buff;
    //    }
    //    htmlText += "</tr>";

    //    // Channel Power
    //    htmlText += "<tr><td nowrap=\"nowrap\">Channel Power (dBm)</td>";
    //    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //    {
    //        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", -10.2);
    //        htmlText += buff;
    //    }
    //    htmlText += "</tr>";

    // Sync Location
    htmlText += "<tr><td nowrap=\"nowrap\">Sync Location (Sample)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>", plotData.syncLoc[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr>";

    //    // dc Offset
    //    htmlText += "<tr><td nowrap=\"nowrap\">IQ Offset (dB)</td>";
    //    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //    {
    //        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%f</td>",
    //        dcOff[*iter].GetScalarValue());
    //        htmlText += buff;
    //    }
    //    htmlText += "</tr>";
    //
    //
    //    // IQSkew
    //    htmlText += "<tr><td nowrap=\"nowrap\">IQ Time Skew (ps)</td>";
    //    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //    {
    //        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%f</td>",
    //        iqSkew[*iter].GetScalarValue()/1e-12);
    //        htmlText += buff;
    //    }
    //    htmlText += "</tr>";

    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";

    // Plot
    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black

    VSAPlotter::PlotConfiguration pconfig = VSAPlotter::PLOT.GetConfigConstellation();
    pconfig.plotconfig.Title              = "";
    pconfig.plotconfig.SubTitle           = "";
    pconfig.dataconfig.Type               = PAIRS_PLUSES_PLOT;
    VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellation", plotData.constellationMeasured, 0, 0, 20,
                              50, pconfig);
    pconfig.dataconfig.Type = PAIRS_CIRCLES_PLOT;
    VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellation ideal", plotData.constellationIdeal, 0, 0,
                              20, 50, pconfig);

    pconfig                   = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Label = "dBc";
    pconfig.xaxisconfig.Label = "Bin";

    VSAPlotter::PLOT.LockedLine(workspaceName, "Frequency Domain", "freq domain", freqdomainshift, 21, 0, 25, 50,
                                pconfig);

    pconfig.yaxisconfig.Label = "dB";
    pconfig.xaxisconfig.Label = "Sample";

    VSAPlotter::PLOT.LockedLine(workspaceName, "Envelope Measured", "envelope", envelope, 0, 50, 46, 50, pconfig);

    pconfig                   = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Min   = 0.0;
    pconfig.yaxisconfig.Max   = 3.0;
    pconfig.yaxisconfig.Mode  = PLOT_NO_AUTO_SCALE;
    pconfig.yaxisconfig.Label = "EVM %";
    pconfig.xaxisconfig.Label = "Symbol";

    VSAPlotter::PLOT.LockedLine(workspaceName, "EVM vs Symbol", "evmVsSymbol", plotData.evmVsSymbol, 47, 0, 23, 33,
                                pconfig);
    VSAPlotter::PLOT.LockedLine(workspaceName, "EVM vs Symbol", "evmRms", rmsEvmLine, 47, 0, 23, 33, pconfig);

    // pconfig.yaxisconfig.Max = 1.5;
    // pconfig.yaxisconfig.Min = 0.5;
    pconfig.yaxisconfig.Mode  = PLOT_SCALE_ON_FIRST;
    pconfig.yaxisconfig.Label = "Deg";

    VSAPlotter::PLOT.LockedLine(workspaceName, "Pilot Phase vs Symbol", "pilotPhase", plotData.pilotPhaseVsSymbol, 47,
                                33, 23, 33, pconfig);

    pconfig.yaxisconfig.Label = "Mag";
    VSAPlotter::PLOT.LockedLine(workspaceName, "Pilot Mag vs Symbol", "pilotMag", plotData.pilotMagVsSymbol, 47, 66, 23,
                                34, pconfig);

    // VSAPlotter::PLOT.LockedHTML    (workspaceName, "Results",
    // htmlText,                       71,  0, 28, 33);//if plotting equalizer
    VSAPlotter::PLOT.LockedHTML(workspaceName, "Results", htmlText, 71, 0, 28, 100);

    if (0)
    {
        pconfig.yaxisconfig.Label = "Mag [dB]";
        pconfig.xaxisconfig.Label = "";
        VSAPlotter::PLOT.LockedLine(workspaceName, "Equalizer Mag", "eqMag", 20.0 * MATH.Log(mag + 1e-19), 71, 33, 28,
                                    33, pconfig);
        pconfig.yaxisconfig.Label = "Deg";
        VSAPlotter::PLOT.LockedLine(workspaceName, "Equalizer Phase", "eqPhase", phaze, 71, 66, 28, 34, pconfig);
    }
}

void ModDemodDot11Ofdm::ComputeDebugResults(const FloatM1D &ltfMeas, const FloatM1D &ltfRef,
                                            const UnsignedM &numSymbols, const FloatM &sampleRate, FloatM &magImb,
                                            FloatM1D &equalizerMag, FloatM1D &equalizerPhase)
{

    SiteIter  siterator = ActiveSites.Begin();
    UnsignedS symbs     = numSymbols[*siterator]; // use the num symbols from the first site
    IntM      diff      = numSymbols - symbs;
    IntM      symbsm    = MATH.Abs((diff));
    if (symbsm.AnyGreater(0))
    {
        fprintf(stderr, "ERROR:: ModDemodDot11Ofdm::ComputeDebugResults() "
                        "Different NumTraining Symbols per site. Unable to "
                        "debug\n");
        return;
    }
    FloatS    fs         = sampleRate[*siterator];
    UnsignedM measSize   = ltfMeas.GetSize();
    UnsignedM refSize    = ltfRef.GetSize();
    FloatM    scale      = 760;
    FloatM1D  ltfMeasLoc = ltfMeas;

    ltfMeasLoc /= scale;

    VSAPlotter::PLOT.BasicLine("IQSkewDebug", "lt", "Meas", ltfMeasLoc);
    VSAPlotter::PLOT.BasicLine("IQSkewDebug", "lt", "id", ltfRef);

    // printf("meas ref size\n");
    // measSize.Print();
    // refSize.Print();

    printf("symbls = %u\n", symbs.GetScalarValue());
    UnsignedS c_size = ltfRef.GetSize();
    c_size /= symbs;
    UnsignedS r_size = c_size / 2;

    FloatM1D cplxMeasF = MATH.ComplexFFT(ltfMeas.Slice(0, c_size - 1));
    FloatM1D cplxRefF  = MATH.ComplexFFT(ltfRef.Slice(0, c_size - 1));
    FloatM1D cdiv      = MATH.ComplexDivide(cplxMeasF, cplxRefF);
    FloatM1D cdivs     = cdiv;
    //  MD_MATH.FftShift(cdiv, cdivs);

    FloatM1D phase;

    MD_MATH.PhaseProfile(cdivs, PHASE_RAD, phase);

    FloatM1D magResp;
    MD_MATH.Envelope(cdiv, magResp);

    // MD_MATH.TimeDelay(magResp, fs, -1/sampleRate);
    // magResp.Resize(magResp.GetSize()-1, SV_CONTENT_KEEP);
    // MD_MATH.TimeDelay(magResp, fs, (1/sampleRate)* 24); //HARD CODED FRO NOW
    // magResp.Resize(48);
    equalizerMag.Resize(magResp.GetSize());

    // equalizerMag=MATH.Log(magResp+0.0000001e-18)*20.0;
    equalizerMag.Slice(2, 122) = magResp.Slice(2, 122);
    equalizerMag.Slice(equalizerMag.GetSize() - 122, equalizerMag.GetSize() - 2) =
        magResp.Slice(equalizerMag.GetSize() - 122, equalizerMag.GetSize() - 2);
    // equalizerMag-=MATH.Max(equalizerMag);
    equalizerMag /= MATH.Max(equalizerMag);

    MD_MATH.FftShift(equalizerMag, magResp);

    VSAPlotter::PLOT.BasicLine("IQSkewDebug", "Phase", "Phase", phase);
    VSAPlotter::PLOT.BasicLine("IQSkewDebug", "Mag", "Mag", magResp);

    UnsignedS Bins = 24;
    // printf("Bins = %u\n", Bins.GetScalarValue());

    FloatM   slope, intercept;
    FloatM1D rampAry(Bins);
    VP.GenerateRamp(0.0, 1.0, rampAry, 1, Bins);

    MD_MATH.LeastSquaresFit(phase.Slice(2, Bins + 1), rampAry, slope, intercept);

    intercept.Print();
    slope.Print();

    rampAry *= slope;
    rampAry += intercept;

    // VSAPlotter::PLOT.BasicLine("IQSkewDebug", "Phase", "Fit", rampAry);
    //
    FloatM delay = slope / (2 * MATH.Rad(FloatM(180.0)) * (sampleRate / (c_size / 2)));
    delay.Print();

    FloatM1D icap(r_size), qcap(r_size);
    FloatM1D iref(r_size), qref(r_size);

    MD_MATH.DeInterleaveComplex(ltfMeas, icap, qcap);
    MD_MATH.DeInterleaveComplex(ltfRef, iref, qref);

    MD_MATH.CarrierRotation(icap, qcap, MATH.Deg(-(intercept - slope)));

    MD_MATH.TimeDelay(icap, fs, delay);
    MD_MATH.TimeDelay(qcap, fs, delay);

    MD_MATH.InterleaveComplex(icap, qcap, ltfMeasLoc);

    cplxMeasF = MATH.ComplexFFT(ltfMeasLoc.Slice(0, c_size - 1));
    cplxRefF  = MATH.ComplexFFT(ltfRef.Slice(0, c_size - 1));
    cdiv      = MATH.ComplexDivide(cplxMeasF, cplxRefF);
    cdivs     = cdiv;
    MD_MATH.FftShift(cdiv, cdivs);

    cdivs.Slice(0, 132 * 2)                                     = 0.0;
    cdivs.Slice(cdivs.GetSize() - 132 * 2, cdivs.GetSize() - 1) = 0.0;
    cdivs.Slice(255 * 2, 257 * 2)                               = 0.0;

    MD_MATH.PhaseProfile(cdivs, PHASE_RAD, phase);

    VSAPlotter::PLOT.BasicLine("IQSkewDebug", "Phase", "Phase", phase);

    FloatM gaini, gainq, dci, dcq;
    MD_MATH.LeastSquaresFit(icap, iref, gaini, dci);
    MD_MATH.LeastSquaresFit(qcap, qref, gainq, dcq);

    icap /= gaini;
    qcap /= gainq;

    icap -= dci;
    qcap -= dcq;

    VSAPlotter::PLOT.BasicLine("IQSkewDebug", "I", "icap", icap);
    VSAPlotter::PLOT.BasicLine("IQSkewDebug", "I", "iref", iref);

    VSAPlotter::PLOT.BasicLine("IQSkewDebug", "q", "qcap", qcap);
    VSAPlotter::PLOT.BasicLine("IQSkewDebug", "q", "qref", qref);

    FloatM iqOffset = (dci * dci) + (dcq * dcq);
    iqOffset        = MATH.Log(iqOffset + 0.00001e-18) * 10.0;

    // printf("OFF");
    //  iqOffset.Print();

    FloatM iqMagImbalance = MATH.Log(gaini / gainq + 0.00001e-18) * 20.0;
    // iqMagImbalance.Print();

    magImb = iqMagImbalance;

    //        MD_MATH.PhaseProfileWrapped(cdiv, PHASE_RAD, phase);
    //    MD_MATH.TimeDelay(phase, fs, -1/sampleRate);
    //    magResp.Resize(phase.GetSize()-1, SV_CONTENT_KEEP);
    //    MD_MATH.TimeDelay(phase, fs, (1/sampleRate)* 24); //HARD CODED FRO NOW
    //
    //     phase.Resize(48);
    //     equalizerPhase.Resize(48);
    //    VP.PhaseUnwrapRad(MATH.Rad(FloatS(180.0)), phase, 1, equalizerPhase, 1,
    //    48);
    //
    //    equalizerPhase = MATH.Deg(equalizerPhase);
}

void ModDemodDot11Ofdm::GatherLeastSquares(const FloatM1D &yvals, const FloatM1D &xvals, const FloatM1D &envelope,
                                           FloatM &slope, FloatM &intercept)
{

    FloatM    maxEnvelope = MATH.Max(envelope);
    UnsignedS size        = xvals.GetSize();
    FloatM1D  threshold(size, maxEnvelope / 4.0);
    FloatM1D  clipary(size);
    FloatM1D  xgather(size);
    FloatM1D  ygather(size);

    VP.CompareGreaterOrEqual(envelope, 1, threshold, 1, clipary, 1, size);

    UnsignedS count = 0;
    SiteIter  siterator;
    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        count = 0;
        for (unsigned i = 0; i < size; i++)
        {
            if (clipary[*siterator][i] > 0.0)
            {
                xgather[*siterator][count] = xvals[*siterator][i];
                ygather[*siterator][count] = yvals[*siterator][i];
                ++count;
            }
        }
    }
    xgather.Resize(count, SV_CONTENT_KEEP);
    ygather.Resize(count, SV_CONTENT_KEEP);

    VSAPlotter::PLOT.BasicLine("GatherLeast", "Gather", "clipary", clipary);
    VSAPlotter::PLOT.BasicLine("GatherLeast", "Gather", "envelope", envelope);
    VSAPlotter::PLOT.BasicLine("GatherLeast", "Gather", "threshold", threshold);
    VSAPlotter::PLOT.BasicLine("GatherLeast", "Gathered", "xgather", xgather);
    VSAPlotter::PLOT.BasicLine("GatherLeast", "Gathered", "ygather", ygather);

    FloatM1D phase_out(count);
    VP.PhaseUnwrapRad(MATH.Rad(FloatS(180.0)), ygather, 1, phase_out, 1, count);

    MD_MATH.LeastSquaresFit(phase_out, xgather, slope, intercept);
}

// void ModDemodDot11Ofdm::PlotRfWaveform(const StringS &waveIdString)
//{
//   PlotRfWaveform(waveIdString); //just for the time being
//}
void ModDemodDot11Ofdm::RegisterRfWaveParameters()
{

    /*These are the channel Types and numbers
      0  CHAN_UNDEFINED = 0,
      1  CHAN_HT_20MHZ,  		///< High Throughput 20MHz bandwidth
      2  CHAN_NON_HT_20MHZ,  ///< Legacy 20MHz bandwidth. 802.11a/g
      3  CHAN_HT_40MHZ,		 	///< High Throughput 40MHz bandwidth
      4  CHAN_NON_HT_40MHZ,  ///< Non High Throughput 40MHz bandwidth
      5  CHAN_HT_GF_20MHZ,   ///< Greenfield 20MHz bandwidth
      6  CHAN_HT_GF_40MHZ, 	///< Greenfield 40MHz bandwidth
      7  CHAN_HT_80MHZ, 			///< High Throughput 80MHz bandwidth
      (802.11ac)
      8  CHAN_HT_160MHZ,			///< High Throughput 160MHz bandwidth
      (802.11ac)
      9  CHAN_P              ///< 802.11p Vehicular wireless access




    */

    RF_CONFIG.AddPropertyTag("Dot11ChannelType", RF_UNSIGNED);
}

    }; // namespace APPS
};     // namespace UTL         
