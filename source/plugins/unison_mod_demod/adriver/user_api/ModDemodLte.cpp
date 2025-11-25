///////////////////////////////////////////////////////////////////
// Name:          ModDemodLte.cpp
// Purpose:       LTE Uplink/Downlink Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Aug 30, 2011   Created
// 1.1           Sep 29, 2011   Added check for zero size before grabbing array
// pointers
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodLte.h"
#include "ModDemodLteData.h"
#include "UTL_ModDemodPlotter.h"
#include "RfConfiguration.h"
//#include "LTE_DSP.h"
#include "FftwImpl.h"
#include "LteDemodDsp.h"
#include "ModDemodCalcRunner.h"

#include <stdio.h>

#include <algorithm>
#include <vector>


namespace UTL {
    namespace APPS {

LteDemodOptions::LteDemodOptions()
{
    enableDcOffsetCorrection = false;
    enableDataEqualizer      = false;
    ;
    enableIqImbalanceCalc = false;
#ifdef LTE_ENABLE_FASTREF
    useFastReference = false;
#endif
}

ModDemodLte::ModDemodLte()
    : m_pluginLibAccess(false)
{
    // printf("Initializing Modulation Library for LTE Uplink and Downlink\n");

    RegisterRfWaveParameters();
    m_WantAclr2 = false;
}
ModDemodLte::~ModDemodLte() {}

IntS ModDemodLte::Evm(FloatM1D &measArray, LteWaveformData &waveformData, LteTrigger &TRIGGER, FloatS F_IF,
                      FloatS sampleRate, LteEvmData &results, const BoolS &enablePlots, const StringS &plotTag)
{
    IntS     retval;
    FloatM1D cplxRef;
    cplxRef = waveformData.refArray;

    if (waveformData.linkDirection == LTE_UPLINK)
    {
        retval = UplinkEvm(measArray, waveformData.refArray, waveformData.channelBandwidth,
                           waveformData.cyclicPrefixType, TRIGGER, F_IF, sampleRate, results, enablePlots, plotTag);
    }
    else
    {
        retval = DownlinkEvm(measArray, waveformData.refArray, waveformData.channelBandwidth,
                             waveformData.cyclicPrefixType, TRIGGER, F_IF, sampleRate, results, enablePlots, plotTag);
    }

    return (retval);
}
IntS ModDemodLte::Evm(FloatM1D &measArray, LteWaveformData &waveformData, LteTrigger &TRIGGER, FloatS F_IF,
                      FloatS sampleRate, const LteDemodOptions &demodOpts, LteEvmData &results,
                      const BoolS &enablePlots, const StringS &plotTag)
{
    IntS     retval;
    FloatM1D cplxRef;
    cplxRef = waveformData.refArray;

    if (waveformData.linkDirection == LTE_UPLINK)
    {
#ifdef LTE_ENABLE_FASTREF
        retval = UplinkEvmInternal(measArray, waveformData.refArray, waveformData.FastReferenceData,
                                   waveformData.channelBandwidth, waveformData.cyclicPrefixType, TRIGGER, F_IF,
                                   sampleRate, demodOpts, results, enablePlots, plotTag);
#else
        retval =
            UplinkEvm(measArray, waveformData.refArray, waveformData.channelBandwidth, waveformData.cyclicPrefixType,
                      TRIGGER, F_IF, sampleRate, demodOpts, results, enablePlots, plotTag);
#endif
    }
    else
    {
        retval = DownlinkEvm(measArray, waveformData.refArray, waveformData.channelBandwidth,
                             waveformData.cyclicPrefixType, TRIGGER, F_IF, sampleRate, results, enablePlots, plotTag);
    }

    return (retval);
}

IntS ModDemodLte::ModDemodLte::UplinkEvmInternal(FloatM1D &measure_array, FloatM1D &reference_array,
                                                 const std::vector<std::vector<double>> &fastRef,
                                                 const LteBandwidth &BW, const LteCpType &CP_TYPE,
                                                 const LteTrigger &TRIGGER, const FloatS &F_IF,
                                                 const FloatS &SAMPLE_RATE, const LteDemodOptions &demodOpts,
                                                 LteEvmData &results, const BoolS &enablePlots, const StringS &plotTag)
{
    Profiler p(__PRETTY_FUNCTION__);

    void *lib_function = NULL;

    // if(GetBaseSampleRate(BW)>SAMPLE_RATE)
    //{
    // fprintf(stderr, "ModDemodLte::UplinkEvm->ERROR: Sample Rate %f is less than
    // base sample rate %f for this bandwidth\n", SAMPLE_RATE.GetScalarValue(),
    // GetBaseSampleRate(BW).GetScalarValue());
    // return(-1);
    //}

    int NumSites = ActiveSites.GetNumSites();

    std::vector<demodCalcDataStruct> calcdata;
    std::vector<pthread_t>           demod_thread;
    std::vector<pthread_attr_t>      demod_thread_attrib;
    std::vector<LteDemodulator>      lteDemodulators;
    std::vector<wFft>                lteFfts;
    //  lteFfts.reserve(NumSites);
    lteDemodulators.reserve(NumSites);

    //    for(int i = 0;i<NumSites;i++)
    //    {
    //        wFft xFft;
    //        lteFfts.push_back(xFft);
    //
    //
    //
    //    }

    wFft fftAlgorith;

    if (results.constellation.GetSize() < measure_array.GetSize() / 2)
        //  constellation.Resize(measure_array.GetSize()/2);
        results.constellation.Resize(measure_array.GetSize() / 2);
    // TIME.StartTimer();
    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginLibAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    double *not_needed = NULL;

    calcdata.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    int      msr_sz, ref_sz, const_sz;
    double * msr_ary, *ref_ary, *const_ary;

    bool useFastRef = false;
#ifdef LTE_ENABLE_FASTREF
    if (fastRef.size() && demodOpts.useFastReference)
    {
        useFastRef = true;
    }
#endif
    // printf("Before loop Enable Fast Ref = %i\n", useFastRef);
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {

        lteDemodulators.push_back(LteDemodulator(&fftAlgorith)); // this was pre-allocated with reserve above
        // lteDemodulators.push_back(LteDemodulator(&lteFfts[sitecount]));    //this
        // was pre-allocated with reserve above

        msr_sz   = measure_array[*siterator].GetSize();
        ref_sz   = reference_array[*siterator].GetSize();
        const_sz = results.constellation[*siterator].GetSize();

        msr_ary   = NULL;
        ref_ary   = NULL;
        const_ary = NULL;

        if (msr_sz)
        {
            measure_array[*siterator].GetPointers(msr_ary, not_needed);
        }

        if (ref_sz)
        {
            reference_array[*siterator].GetPointers(ref_ary, not_needed);
        }

        if (const_sz)
        {
            results.constellation[*siterator].GetPointers(const_ary, not_needed);
        }

        lteDemodulators[sitecount].SetParams(msr_ary, msr_sz, ref_ary, ref_sz, BW, CP_TYPE, 1, TRIGGER, F_IF,
                                             SAMPLE_RATE, const_ary, const_sz);
        lteDemodulators[sitecount].SetDcOffsetTracking(demodOpts.enableDcOffsetCorrection);
        lteDemodulators[sitecount].SetDataEqualizer(demodOpts.enableDataEqualizer);
        lteDemodulators[sitecount].SetIQImbalanceEstimation(demodOpts.enableIqImbalanceCalc);
        lteDemodulators[sitecount].SetUseFastReference(useFastRef);
        lteDemodulators[sitecount].SetFastReferenceData(fastRef);

        calcdata[sitecount].demod = &lteDemodulators[sitecount];

        // printf("Before Call\n");
        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_calc,
                                          &calcdata[sitecount]);
        }
        else
        {
            lteDemodulators[sitecount].RunCalc();
            //   do_lte_demod(&lte_data[sitecount]);
        }
    }
    // printf("Inernal =");TIME.StopTimer().Print();
    // TIME.StartTimer();

    // printf("Get Results\n");
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);
        // results.evm[*siterator] = lte_data[sitecount].result;
        results.evm[*siterator]                = lteDemodulators[sitecount].GetEvmResult();
        results.dataEvm[*siterator]            = lteDemodulators[sitecount].GetDataEvmResult();
        results.iqOffsetdB[*siterator]         = lteDemodulators[sitecount].GetIQOffsetResult();
        results.gainImbalancedB[*siterator]    = lteDemodulators[sitecount].GetGainImbalance();
        results.quadratureErrorDeg[*siterator] = lteDemodulators[sitecount].GetQuadratureError();
        results.maxDataEvm[*siterator]         = lteDemodulators[sitecount].GetMaxDataEvm();
        results.maxDataEvmSymbol[*siterator]   = lteDemodulators[sitecount].GetMaxDataEvmLocation();

        // evm_results[*siterator] = lte_data[sitecount].result;
    }
    //  TIME.StopTimer().Print();
    //   printf("Instant\n");
    // printf("Plot\n");
    if (enablePlots)
    {

        PlotDemod(results, measure_array, SAMPLE_RATE, plotTag);
    }

    return (0);
}

IntS ModDemodLte::UplinkEvm(FloatM1D &measure_array, FloatM1D &reference_array, const LteBandwidth &BW,
                            const LteCpType &CP_TYPE, const LteTrigger &TRIGGER, const FloatS &F_IF,
                            const FloatS &SAMPLE_RATE, const LteDemodOptions &demodOpts, LteEvmData &results,
                            const BoolS &enablePlots, const StringS &plotTag)
{
    std::vector<std::vector<double>> dummy;
    return (UplinkEvmInternal(measure_array, reference_array, dummy, BW, CP_TYPE, TRIGGER, F_IF, SAMPLE_RATE, demodOpts,
                              results, enablePlots, plotTag));
}
IntS ModDemodLte::UplinkEvm(FloatM1D &measure_array, FloatM1D &reference_array, const LteBandwidth &BW,
                            const LteCpType &CP_TYPE, const LteTrigger &TRIGGER, const FloatS &F_IF,
                            const FloatS &SAMPLE_RATE, LteEvmData &results, const BoolS &enablePlots,
                            const StringS &plotTag)
// IntS ModDemodLte::UplinkEvm(FloatM1D &measure_array, FloatM1D
// &reference_array,const LteBandwidth &BW,const LteCpType &CP_TYPE,const
// LteTrigger &TRIGGER,const FloatS &F_IF,const FloatS &SAMPLE_RATE, FloatM
// &evm_results, FloatM1D &constellation)
{
    LteDemodOptions opts;
    return (UplinkEvm(measure_array, reference_array, BW, CP_TYPE, TRIGGER, F_IF, SAMPLE_RATE, opts, results,
                      enablePlots, plotTag));
}

IntS ModDemodLte::UplinkEvm  (FloatS1D measArray, FloatS1D refArray,const LteBandwidth BW,const LteCpType CP_TYPE,const LteTrigger TRIGGER,const FloatS F_IF,const FloatS sampleRate, const LteDemodOptions demodOpts, FloatS1D &results)
{
    Profiler p(__PRETTY_FUNCTION__);
    IntS sts = 0;

     wFft fftAlgorith;
    LteDemodulator lteDemodulator(&fftAlgorith);
    
    

    double *not_needed = NULL;

 
    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    int      msr_sz, ref_sz, const_sz;
    double * msr_ary, *ref_ary, *const_ary;

  
 
         //  
    msr_sz   = measArray.GetSize();
    ref_sz   = refArray.GetSize();
    const_sz = 0;

    msr_ary   = NULL;
    ref_ary   = NULL;
    const_ary = NULL;

    if (msr_sz)
    {
        measArray.GetPointers(msr_ary, not_needed);
    }

    if (ref_sz)
    {
        refArray.GetPointers(ref_ary, not_needed);
    }


    lteDemodulator.SetParams(msr_ary, msr_sz, ref_ary, ref_sz, BW, CP_TYPE, 1, TRIGGER, F_IF,
                                         sampleRate, const_ary, const_sz);
    lteDemodulator.SetDcOffsetTracking(demodOpts.enableDcOffsetCorrection);
    lteDemodulator.SetDataEqualizer(demodOpts.enableDataEqualizer);
    lteDemodulator.SetIQImbalanceEstimation(demodOpts.enableIqImbalanceCalc);
    lteDemodulator.SetUseFastReference(false);
    
 
    lteDemodulator.RunCalc();
  

    if(results.GetSize()<7)
        results.Resize(7, SV_CONTENT_LOSE);


    results[0]     = lteDemodulator.GetEvmResult();
    results[1]     = lteDemodulator.GetDataEvmResult();
    results[2]     = lteDemodulator.GetIQOffsetResult();
    results[3]     = lteDemodulator.GetGainImbalance();
    results[4]     = lteDemodulator.GetQuadratureError();
    results[5]     = lteDemodulator.GetMaxDataEvm();
    results[6]     = lteDemodulator.GetMaxDataEvmLocation();

  
    return(sts);
}


IntS ModDemodLte::DownlinkEvm(FloatM1D measure_array, FloatM1D reference_array, LteBandwidth BW, LteCpType CP_TYPE,
                              LteTrigger TRIGGER, FloatS F_IF, FloatS SAMPLE_RATE, LteEvmData &results,
                              const BoolS &enablePlots, const StringS &plotTag)
{
    Profiler p(__PRETTY_FUNCTION__);

    // void *lib_function = DemodLibrary.GetLibFunction("LTEDemodDbl");
    void *lib_function = NULL;
    //    lib_function = m_pluginLibAccess.GetLibFunction("LTEDemodDbl");
    //    if(!lib_function)
    //    {
    //       // fprintf(stderr, "LTEUplinkEVM: ERROR Demodulation Function Not
    //       Found!\n");
    //       // return(-1);
    //    }

    if (GetBaseSampleRate(BW) > SAMPLE_RATE)
    {
        fprintf(stderr,
                "ModDemodLte::DownlinkEvm->ERROR: Sample Rate %f is less "
                "than base sample rate %f for this bandwidth\n",
                SAMPLE_RATE.GetScalarValue(), GetBaseSampleRate(BW).GetScalarValue());
        return (-1);
    }

    int NumSites = ActiveSites.GetNumSites();

    std::vector<demodCalcDataStruct> calcdata;
    std::vector<pthread_t>           demod_thread;
    std::vector<pthread_attr_t>      demod_thread_attrib;
    std::vector<LteDemodulator>      lteDemodulators;
    lteDemodulators.reserve(NumSites);

    wFft fftAlgorith;

    if (results.constellation.GetSize() < measure_array.GetSize() / 2)
        //  constellation.Resize(measure_array.GetSize()/2);
        results.constellation.Resize(measure_array.GetSize() / 2);
    //  TIME.StartTimer();
    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginLibAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    double *not_needed = NULL;

    calcdata.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    int      msr_sz, ref_sz, const_sz;
    double * msr_ary, *ref_ary, *const_ary;

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {

        lteDemodulators.push_back(LteDemodulator(&fftAlgorith)); // this was pre-allocated with reserve above

        // lteDemodulators[sitecount];

        msr_sz   = measure_array[*siterator].GetSize();
        ref_sz   = reference_array[*siterator].GetSize();
        const_sz = results.constellation[*siterator].GetSize();

        msr_ary   = NULL;
        ref_ary   = NULL;
        const_ary = NULL;

        if (msr_sz)
        {
            measure_array[*siterator].GetPointers(msr_ary, not_needed);
        }

        if (ref_sz)
        {
            reference_array[*siterator].GetPointers(ref_ary, not_needed);
        }

        if (const_sz)
        {
            results.constellation[*siterator].GetPointers(const_ary, not_needed);
        }

        lteDemodulators[sitecount].SetParams(msr_ary, msr_sz, ref_ary, ref_sz, BW, CP_TYPE, 2, TRIGGER, F_IF,
                                             SAMPLE_RATE, const_ary, const_sz);

        calcdata[sitecount].demod = &lteDemodulators[sitecount];

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_calc,
                                          &calcdata[sitecount]);
            //  return_codez = pthread_create(&demod_thread[sitecount],
            //  &demod_thread_attrib[sitecount],(void
            //  *)&(lteDemodulators[sitecount].RunCalc()) ,NULL);
        }
        else
        {
            lteDemodulators[sitecount].RunCalc();
            //   do_lte_demod(&lte_data[sitecount]);
        }
    }
    // printf("Inernal =");TIME.StopTimer().Print();
    // TIME.StartTimer();
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);
        // results.evm[*siterator] = lte_data[sitecount].result;
        results.evm[*siterator] = lteDemodulators[sitecount].GetEvmResult();
        // evm_results[*siterator] = lte_data[sitecount].result;
    }
    //   TIME.StopTimer().Print();
    //  printf("Instant\n");
    if (enablePlots)
    {

        PlotDemod(results, measure_array, SAMPLE_RATE, plotTag);
    }

    return (0);
}

// TODO:: Replace this internally with LteWaveformData loadFromFile method....
LteWaveformData ModDemodLte::GetWaveformData(const StringS &waveIdString)
{
    Profiler p(__PRETTY_FUNCTION__);
    SitesContext    cxt(LOADED_SITES_TYPE);
    LteWaveformData data;
    FloatS1D        iTemp, qTemp;
    m_waveAccess.GetBasebandArrays(waveIdString, iTemp, qTemp);

    data.waveIdString = waveIdString;

    data.bbSamples = m_waveAccess.GetBasebandSamples(waveIdString);
#if 1
    // If the baseband samples is specified greater than the stored size, pad the
    // waveform out
    // this is the case for various duty cycles
    if (data.bbSamples != 0 && data.bbSamples > iTemp.GetSize())
    {
        iTemp.Resize(data.bbSamples, SV_CONTENT_KEEP);
        qTemp.Resize(data.bbSamples, SV_CONTENT_KEEP);
    }
    data.iArray = iTemp;
    data.qArray = qTemp;

    data.bbSampleRate    = m_waveAccess.GetBasebandSampleRate(waveIdString);
    data.bbPeakToAverage = m_waveAccess.GetBasebandPeakToAverage(waveIdString);
    data.bbBandwidth     = m_waveAccess.GetBasebandBandwidth(waveIdString);

    m_waveAccess.GetCplxReferenceArray(waveIdString, iTemp);

    data.refArray      = iTemp;
    data.refSampleRate = m_waveAccess.GetReferenceSampleRate(waveIdString);

    data.channelBandwidth = LTE_BW_UNDEFINED;
    unsigned value;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "LteBandwidth"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "LteBandwidth", value);
        data.channelBandwidth = (LteBandwidth)value;
    }

    data.cyclicPrefixType = LTE_CP_UNDEFINED;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "LteCpType"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "LteCpType", value);
        data.cyclicPrefixType = (LteCpType)value;
    }

    data.linkDirection = LTE_LINK_UNDEFINED;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "LteLinkDirection"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "LteLinkDirection", value);
        data.linkDirection = (LteLinkDirection)value;
    }

    data.udConfig = LTE_TDD_UD_CONFIG_NONE;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "LteUDConfig"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "LteUDConfig", value);
        data.udConfig = (LteUdConfig)value;
    }

    data.frameStructure = LTE_FRAME_UNDEFINED;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "LteFrameStructure"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "LteFrameStructure", value);
        data.frameStructure = (LteFrameStructure)value;
    }

    data.bbMarkerSample = m_waveAccess.GetBasebandMarkerLocation(waveIdString);

#endif

    return (data);
}

UnsignedS ModDemodLte::GetFFTSize(const LteBandwidth &bandwidth)
{
    UnsignedS N_fft_sz;
    switch (bandwidth)
    {

    case LTE_BW_1p4MHZ:
        N_fft_sz = 128;
        // xN_rb_UL_max = 6;
        break;
    case LTE_BW_1p6MHZ:
        N_fft_sz = 128;
        // xN_rb_UL_max = 7;
        break;
    case LTE_BW_3MHZ:
        N_fft_sz = 256;
        // xN_rb_UL_max = 15;
        break;
    case LTE_BW_3p2MHZ:
        N_fft_sz = 256;
        // xN_rb_UL_max = 16;
        break;
    case LTE_BW_5MHZ:
        N_fft_sz = 512;
        // xN_rb_UL_max = 25;
        break;
    case LTE_BW_10MHZ:
        N_fft_sz = 1024;
        // xN_rb_UL_max = 50;
        break;
    case LTE_BW_15MHZ:
        N_fft_sz = 1536;
        // xN_rb_UL_max = 75;
        break;
    case LTE_BW_20MHZ:
        N_fft_sz = 2048;
        // xN_rb_UL_max = 100;
        break;
    default:
        fprintf(stderr, "LTE::Warning::Unknown LTE Bandwidth Parameter\n");
    }

    return (N_fft_sz);
}
FloatS ModDemodLte::GetIntegrationBandwidth(const LteBandwidth &bandwidth) { return (GetMaxRB(bandwidth) * 180e3); }
FloatS ModDemodLte::GetChannelBandwidth(const LteBandwidth &bandwidth)
{
    FloatS cbw;
    switch (bandwidth)
    {

    case LTE_BW_1p4MHZ:
        cbw = 1.4e6;
        break;
    case LTE_BW_1p6MHZ:

        cbw = 1.6e6;
        break;
    case LTE_BW_3MHZ:

        cbw = 3e6;
        break;
    case LTE_BW_3p2MHZ:

        cbw = 3.2e6;
        break;
    case LTE_BW_5MHZ:

        cbw = 5e6;
        break;
    case LTE_BW_10MHZ:

        cbw = 10e6;
        break;
    case LTE_BW_15MHZ:

        cbw = 15e6;
        break;
    case LTE_BW_20MHZ:

        cbw = 20e6;
        break;
    default:
        fprintf(stderr, "LTE::Warning::Unknown LTE Bandwidth Parameter\n");
    }

    return (cbw);
}
UnsignedS ModDemodLte::GetMaxRB(const LteBandwidth &bandwidth)
{
    UnsignedS xN_rb_UL_max;
    switch (bandwidth)
    {

    case LTE_BW_1p4MHZ:
        xN_rb_UL_max = 6;
        break;
    case LTE_BW_1p6MHZ:

        xN_rb_UL_max = 7;
        break;
    case LTE_BW_3MHZ:

        xN_rb_UL_max = 15;
        break;
    case LTE_BW_3p2MHZ:

        xN_rb_UL_max = 16;
        break;
    case LTE_BW_5MHZ:

        xN_rb_UL_max = 25;
        break;
    case LTE_BW_10MHZ:

        xN_rb_UL_max = 50;
        break;
    case LTE_BW_15MHZ:

        xN_rb_UL_max = 75;
        break;
    case LTE_BW_20MHZ:

        xN_rb_UL_max = 100;
        break;
    default:
        fprintf(stderr, "LTE::Warning::Unknown LTE Bandwidth Parameter\n");
    }

    return (xN_rb_UL_max);
}
FloatS ModDemodLte::GetBaseSampleRate(const LteBandwidth &bandwidth) { return (GetFFTSize(bandwidth) * 15e3); }

#if 1
void ModDemodLte::ResampleReference(FloatS1D &cplxReferenceIn, const FloatS &refSampleRateIn, const LteCpType &cpType,
                                    const LteBandwidth &bandwidth, const FloatS &desiredFs, FloatS1D &complexRefOut)
{
    Profiler p(__PRETTY_FUNCTION__);
    UnsignedS inSizeC = cplxReferenceIn.GetSize();
    if (inSizeC % 2)
    {
        fprintf(stderr, "ModDemodLte::ResampleReference->Error: Input must be complex\n");
        return;
    }
    UnsignedS inSize = inSizeC / 2;

    FloatS    baseSampleRate = GetBaseSampleRate(bandwidth);
    UnsignedS baseFftSize    = GetFFTSize(bandwidth);

    FloatS slotPeriod = 500e-6;

    FloatS    inputOsr          = refSampleRateIn / baseSampleRate;
    FloatS    outputOsr         = desiredFs / baseSampleRate;
    FloatS    ioRatio           = inputOsr / outputOsr;
    UnsignedS outSizeC          = (unsigned)MATH.Round(inSizeC / ioRatio);
    FloatS    inSamplesPerSlot  = refSampleRateIn * slotPeriod;
    FloatS    outSamplesPerSlot = desiredFs * slotPeriod;

    // inSamplesPerSlot.Print();

    UnsignedS numSlot = (unsigned)MATH.Round((double)inSize / inSamplesPerSlot);

    //  printf("numSlot\n");
    //  inSize.Print();
    //  numSlot.Print();

    // printf("Output osr = ");outputOsr.Print();

    complexRefOut.Resize(outSizeC);

    // outSizeC.Print();
    //  ioRatio.Print();

    UnsignedS inputFftSize  = (unsigned)MATH.Round(baseFftSize * inputOsr);
    UnsignedS outputFftSize = (unsigned)MATH.Round(baseFftSize * outputOsr);

    IntS   in;
    FloatS frac;
    MD_MATH.IntFrac(baseFftSize * outputOsr, frac, in);

    if (frac != 0.0)
    {
        fprintf(stderr,
                "ModDemodLte::ResampleReference-->Error, output sample "
                "rate would require fractional FFT size of %f samples. "
                "Returning\n",
                (double)baseFftSize * (double)outputOsr);
        return;
    }

    UnsignedS inputFftSizeC  = inputFftSize * 2;
    UnsignedS outputFftSizeC = outputFftSize * 2;

    // baseFftSize.Print();
    // inputFftSize.Print();
    //  outputFftSize.Print();

    UnsignedS1D baseCpLengths;
    UnsignedS   numSymbolsPerSlot = 7;
    if (cpType == LTE_NCP)
    {
        numSymbolsPerSlot = 7;
        baseCpLengths.Resize(numSymbolsPerSlot);
        for (int i = 0; i < numSymbolsPerSlot; i++)
            baseCpLengths[i] = 144 * baseFftSize / 2048;
        baseCpLengths[0] = 160 * baseFftSize / 2048;
    }
    else // ECP
    {
        numSymbolsPerSlot = 6;
        baseCpLengths.Resize(numSymbolsPerSlot);
        for (int i = 0; i < numSymbolsPerSlot; i++)
            baseCpLengths[i] = 512 * baseFftSize / 2048;
    }

    UnsignedS1D symbolIndices(numSymbolsPerSlot);
    UnsignedS1D symbolIndicesInput(numSymbolsPerSlot);
    UnsignedS1D symbolIndicesOutput(numSymbolsPerSlot);
    UnsignedS1D cpSizesInput(numSymbolsPerSlot);
    UnsignedS1D cpSizesOutput(numSymbolsPerSlot);
    for (int i = 0; i < numSymbolsPerSlot; i++)
    {
        if (i == 0)
        {
            symbolIndices[i] = baseCpLengths[i] * 2;
        }
        else
        {
            symbolIndices[i] = symbolIndices[i - 1] + (baseFftSize * 2) + (baseCpLengths[i] * 2);
        }
        symbolIndicesInput[i]  = (unsigned)MATH.Round((double)symbolIndices[i] * inputOsr);
        symbolIndicesOutput[i] = (unsigned)MATH.Round((double)symbolIndices[i] * outputOsr);

        MD_MATH.IntFrac((double)baseCpLengths[i] * outputOsr, frac, in);

        if (frac != 0.0)
        {
            fprintf(stderr,
                    "ModDemodLte::ResampleReference-->Error, output sample "
                    "rate would require fractional CP size of %f samples. "
                    "Returning",
                    (double)baseCpLengths[i] * (double)outputOsr);
            return;
        }

        cpSizesInput[i]  = (unsigned)MATH.Round((double)baseCpLengths[i] * inputOsr);
        cpSizesOutput[i] = (unsigned)MATH.Round((double)baseCpLengths[i] * outputOsr);
        //   printf("Symbol Indices base = %u        Input = %u      Output = %u
        //   CpBase = %u  CpIn = %u   CpOut = %u\n", symbolIndices[i],
        //   symbolIndicesInput[i], symbolIndicesOutput[i],
        //   baseCpLengths[i],cpSizesInput[i],cpSizesOutput[i] );
    }

    int idx           = 0;
    int slotOffset    = 0;
    int slotOffsetOut = 0;
    for (int i = 0; i < numSymbolsPerSlot * numSlot; i++)
    {
        if (idx == numSymbolsPerSlot - 1)
        {
            // printf("RollOver\n");
            slotOffset += (inSamplesPerSlot * 2);
            slotOffsetOut += (outSamplesPerSlot * 2);
        }
        idx = i % (numSymbolsPerSlot);

        //   printf("Index = %i\n", idx);
        UnsignedS sstart = symbolIndicesInput[idx] + slotOffset;
        UnsignedS sstop  = symbolIndicesInput[idx] + inputFftSizeC - 1 + slotOffset;
        //  sstart.Print();
        //   sstop.Print();
        FloatS1D symArray = cplxReferenceIn.Slice(sstart, sstop);
        MD_MATH.FrequencyCorrect(symArray, refSampleRateIn, -15e3 / 2);
        symArray = MATH.ComplexFFT(symArray);
        FloatS1D symOutArray(outputFftSizeC, 0.0);
        for (int x = 0; x < outputFftSize; x++)
        {
            if (x < inputFftSize)
                symOutArray[x] = symArray[x];
            else
                break;
        }
        for (int x = 0; x < outputFftSize; x++)
        {
            if (inputFftSizeC - x >= inputFftSize)
                symOutArray[outputFftSizeC - x - 1] = symArray[inputFftSizeC - x - 1];
            else
                break;
        }

        // VSAPlotter::PLOT.BasicLine("Resampler", "zz", "xxf",  symArray);
        // VSAPlotter::PLOT.BasicLine("Resampler", "zz", "xxout",  symOutArray);

        symOutArray = MATH.InverseComplexFFT(symOutArray);

        MD_MATH.FrequencyCorrect(symOutArray, desiredFs, 15e3 / 2);
        //  printf("CP E\n");
        // cyclic extension
        FloatS1D symOutExtended(MATH.Round(baseCpLengths[idx] * 2 * outputOsr) + outputFftSizeC);
        symOutExtended.Slice(MATH.Round(baseCpLengths[idx] * 2 * outputOsr),
                             MATH.Round(baseCpLengths[idx] * 2 * outputOsr) + outputFftSizeC - 1) = symOutArray;
        // printf("Slice1\n");
        symOutExtended.Slice(0, MATH.Round(baseCpLengths[idx] * 2 * outputOsr) - 1) =
            symOutArray.Slice(outputFftSizeC - baseCpLengths[idx] * 2 * outputOsr, outputFftSizeC - 1) * -1.0;

        //   printf("Slite 2\n");

        sstart = symbolIndicesOutput[idx] + (unsigned)slotOffsetOut -
                 (unsigned)(MATH.Round(baseCpLengths[idx] * 2 * outputOsr));
        sstop = symbolIndicesOutput[idx] + outputFftSizeC - 1 + (unsigned)slotOffsetOut;
        //  sstart.Print();
        //  sstop.Print();
        complexRefOut.Slice(sstart, sstop) = symOutExtended;

        // VSAPlotter::PLOT.BasicLine("Resampler", "outextended",
        // CONV.IntToString(IntS(i+slotOffset)),  complexRefOut);
    }
}

#endif

void ModDemodLte::ExtractSyncArray(FloatS1D &cplxReferenceIn, const FloatS &refSampleRateIn, const LteCpType &cpType,
                                   const LteBandwidth &bandwidth, const FloatS &desiredFs, FloatS1D &complexRefOut)
{
    Profiler p(__PRETTY_FUNCTION__);
    UnsignedS inSizeC = cplxReferenceIn.GetSize();
    if (inSizeC % 2)
    {
        fprintf(stderr, "ModDemodLte::ResampleReference->Error: Input must be complex\n");
        return;
    }
    UnsignedS inSize = inSizeC / 2;

    FloatS    baseSampleRate = GetBaseSampleRate(bandwidth);
    UnsignedS baseFftSize    = GetFFTSize(bandwidth);

    FloatS slotPeriod = 500e-6;

    FloatS    inputOsr          = refSampleRateIn / baseSampleRate;
    FloatS    outputOsr         = desiredFs / baseSampleRate;
    FloatS    ioRatio           = inputOsr / outputOsr;
    UnsignedS outSizeC          = (unsigned)MATH.Round(inSizeC / ioRatio);
    FloatS    inSamplesPerSlot  = refSampleRateIn * slotPeriod;
    FloatS    outSamplesPerSlot = desiredFs * slotPeriod;

    // inSamplesPerSlot.Print();

    UnsignedS numSlot = (unsigned)MATH.Round((double)inSize / inSamplesPerSlot);

    //  printf("numSlot\n");
    //  inSize.Print();
    //  numSlot.Print();

    // printf("Output osr = ");outputOsr.Print();

    complexRefOut.Resize(outSizeC);

    // outSizeC.Print();
    //  ioRatio.Print();

    UnsignedS inputFftSize  = (unsigned)MATH.Round(baseFftSize * inputOsr);
    UnsignedS outputFftSize = (unsigned)MATH.Round(baseFftSize * outputOsr);

    IntS   in;
    FloatS frac;
    MD_MATH.IntFrac(baseFftSize * outputOsr, frac, in);

    if (frac != 0.0)
    {
        fprintf(stderr,
                "ModDemodLte::ResampleReference-->Error, output sample "
                "rate would require fractional FFT size of %f samples. "
                "Returning\n",
                (double)baseFftSize * (double)outputOsr);
        return;
    }

    UnsignedS inputFftSizeC  = inputFftSize * 2;
    UnsignedS outputFftSizeC = outputFftSize * 2;

    // baseFftSize.Print();
    // inputFftSize.Print();
    //  outputFftSize.Print();

    UnsignedS1D baseCpLengths;
    UnsignedS   numSymbolsPerSlot = 7;
    if (cpType == LTE_NCP)
    {
        numSymbolsPerSlot = 7;
        baseCpLengths.Resize(numSymbolsPerSlot);
        for (int i = 0; i < numSymbolsPerSlot; i++)
            baseCpLengths[i] = 144 * baseFftSize / 2048;
        baseCpLengths[0] = 160 * baseFftSize / 2048;
    }
    else // ECP
    {
        numSymbolsPerSlot = 6;
        baseCpLengths.Resize(numSymbolsPerSlot);
        for (int i = 0; i < numSymbolsPerSlot; i++)
            baseCpLengths[i] = 512 * baseFftSize / 2048;
    }

    UnsignedS1D symbolIndices(numSymbolsPerSlot);
    UnsignedS1D symbolIndicesInput(numSymbolsPerSlot);
    UnsignedS1D symbolIndicesOutput(numSymbolsPerSlot);
    UnsignedS1D cpSizesInput(numSymbolsPerSlot);
    UnsignedS1D cpSizesOutput(numSymbolsPerSlot);
    for (int i = 0; i < numSymbolsPerSlot; i++)
    {
        if (i == 0)
        {
            symbolIndices[i] = baseCpLengths[i] * 2;
        }
        else
        {
            symbolIndices[i] = symbolIndices[i - 1] + (baseFftSize * 2) + (baseCpLengths[i] * 2);
        }
        symbolIndicesInput[i]  = (unsigned)MATH.Round((double)symbolIndices[i] * inputOsr);
        symbolIndicesOutput[i] = (unsigned)MATH.Round((double)symbolIndices[i] * outputOsr);

        MD_MATH.IntFrac((double)baseCpLengths[i] * outputOsr, frac, in);

        if (frac != 0.0)
        {
            fprintf(stderr,
                    "ModDemodLte::ResampleReference-->Error, output sample "
                    "rate would require fractional CP size of %f samples. "
                    "Returning",
                    (double)baseCpLengths[i] * (double)outputOsr);
            return;
        }

        cpSizesInput[i]  = (unsigned)MATH.Round((double)baseCpLengths[i] * inputOsr);
        cpSizesOutput[i] = (unsigned)MATH.Round((double)baseCpLengths[i] * outputOsr);
        //   printf("Symbol Indices base = %u        Input = %u      Output = %u
        //   CpBase = %u  CpIn = %u   CpOut = %u\n", symbolIndices[i],
        //   symbolIndicesInput[i], symbolIndicesOutput[i],
        //   baseCpLengths[i],cpSizesInput[i],cpSizesOutput[i] );
    }

    int idx           = 0;
    int slotOffset    = 0;
    int slotOffsetOut = 0;
    for (int i = 0; i < numSymbolsPerSlot * numSlot; i++)
    {
        if (idx == numSymbolsPerSlot - 1)
        {
            // printf("RollOver\n");
            slotOffset += (inSamplesPerSlot * 2);
            slotOffsetOut += (outSamplesPerSlot * 2);
        }
        idx = i % (numSymbolsPerSlot);

        //   printf("Index = %i\n", idx);
        UnsignedS sstart = symbolIndicesInput[idx] + slotOffset;
        UnsignedS sstop  = symbolIndicesInput[idx] + inputFftSizeC - 1 + slotOffset;
        //  sstart.Print();
        //   sstop.Print();
        FloatS1D symArray = cplxReferenceIn.Slice(sstart, sstop);
        MD_MATH.FrequencyCorrect(symArray, refSampleRateIn, -15e3 / 2);
        symArray = MATH.ComplexFFT(symArray);
        FloatS1D symOutArray(outputFftSizeC, 0.0);
        for (int x = 0; x < outputFftSize; x++)
        {
            if (x < inputFftSize)
                symOutArray[x] = symArray[x];
            else
                break;
        }
        for (int x = 0; x < outputFftSize; x++)
        {
            if (inputFftSizeC - x >= inputFftSize)
                symOutArray[outputFftSizeC - x - 1] = symArray[inputFftSizeC - x - 1];
            else
                break;
        }

        // VSAPlotter::PLOT.BasicLine("Resampler", "zz", "xxf",  symArray);
        // VSAPlotter::PLOT.BasicLine("Resampler", "zz", "xxout",  symOutArray);

        symOutArray = MATH.InverseComplexFFT(symOutArray);

        MD_MATH.FrequencyCorrect(symOutArray, desiredFs, 15e3 / 2);
        //  printf("CP E\n");
        // cyclic extension
        FloatS1D symOutExtended(MATH.Round(baseCpLengths[idx] * 2 * outputOsr) + outputFftSizeC);
        symOutExtended.Slice(MATH.Round(baseCpLengths[idx] * 2 * outputOsr),
                             MATH.Round(baseCpLengths[idx] * 2 * outputOsr) + outputFftSizeC - 1) = symOutArray;
        // printf("Slice1\n");
        symOutExtended.Slice(0, MATH.Round(baseCpLengths[idx] * 2 * outputOsr) - 1) =
            symOutArray.Slice(outputFftSizeC - baseCpLengths[idx] * 2 * outputOsr, outputFftSizeC - 1) * -1.0;

        //   printf("Slite 2\n");

        sstart = symbolIndicesOutput[idx] + (unsigned)slotOffsetOut -
                 (unsigned)(MATH.Round(baseCpLengths[idx] * 2 * outputOsr));
        sstop = symbolIndicesOutput[idx] + outputFftSizeC - 1 + (unsigned)slotOffsetOut;
        //  sstart.Print();
        //  sstop.Print();

        if ((i % numSymbolsPerSlot == 3 && cpType == LTE_NCP) || (i % numSymbolsPerSlot == 2 && cpType == LTE_ECP))
            complexRefOut.Slice(sstart, sstop) = symOutExtended;
        else
            complexRefOut.Slice(sstart, sstop) = 0.0;

        // VSAPlotter::PLOT.BasicLine("Resampler", "outextended",
        // CONV.IntToString(IntS(i+slotOffset)),  complexRefOut);
    }
}

void ModDemodLte::EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                                  const LteWaveformData &waveformData, RfTriggerSource &trigger)
{
    Profiler p(__PRETTY_FUNCTION__);

    LteBandwidth bandwidth           = waveformData.channelBandwidth;
    FloatS       referenceSampleRate = waveformData.refSampleRate;

    FloatS converterRate = ModDemodHw::ComputeDigitizerSampleClock(referenceSampleRate);

    //  FloatS loOffset = -referenceSampleRate/2.0;
    FloatS    loOffset          = -converterRate / 4.0;
    UnsignedS numCaptureSamples = waveformData.refArray.GetSize() / 2;

    if (waveformData.bbSampleRate != 0.0)
    {
        // removed this Aug4 because the demod can now accept sample rates which are
        // not integer multiples of the baserate
        //        FloatS fr;
        //        IntS in;
        //        MD_MATH.IntFrac(waveformData.bbSampleRate/referenceSampleRate, fr,
        //        in);
        //
        //        if(fr!=0.0 && fr!=0.5)
        //        {
        //            fprintf(stderr, "ERROR:: ModDemodLte::EvmMeasureSetup ->
        //            baseband sample rate is not an integer multiple of capture
        //            rate, aborting!  \n");
        //            return;
        //
        //        }
        //  numCaptureSamples =waveformData.bbSamples/ UnsignedS((unsigned)
        //  MATH.Round(waveformData.bbSampleRate/referenceSampleRate));
        numCaptureSamples =
            (unsigned)MATH.Round((double)waveformData.bbSamples / (waveformData.bbSampleRate / referenceSampleRate));
        if (numCaptureSamples % 2) // make sure we dont capture an odd number of samples
            ++numCaptureSamples;
    }

    if (ModDemodHw::GetHardwareType() == RF_TYPE_32_HB)
    {
        loOffset = -160e6;
        ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, referenceSampleRate,
                                 numCaptureSamples, 1, 150e6, DSP_FILTER_BANDPASS, 100e9, MATH.Abs(loOffset),
                                 trigger);
    }
    else
        ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, referenceSampleRate,
                                 numCaptureSamples, 1, 50e6, 50e6, MATH.Abs(loOffset), trigger);
    // ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency,
    // loOffset,referenceSampleRate, numCaptureSamples, 1, 50MHz, 50MHz,
    // loOffset);
}

void ModDemodLte::AclrMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                                   const LteBandwidth &BW, const FloatS &capturePeriodSeconds,
                                   const BoolS &includeAclr2, const UnsignedS numDreAverages, RfTriggerSource &trigger)
{
    Profiler p(__PRETTY_FUNCTION__);

    FloatS integrationBandwidth = GetIntegrationBandwidth(BW);
    FloatS channelBandwidth     = GetChannelBandwidth(BW);

    FloatS              digFilter = 50e6;
    FloatS              ifFilter  = 50e6;
    std::vector<double> bandwidths;

    bandwidths.push_back(channelBandwidth + integrationBandwidth / 2);
    bandwidths.push_back((channelBandwidth / 2 + 2.5e6) + 1.92e6);
    m_WantAclr2 = includeAclr2;
    if (includeAclr2)
    {
        bandwidths.push_back((channelBandwidth / 2 + 2.5e6 + 5e6) + 1.92e6);
    }

    std::sort(bandwidths.begin(), bandwidths.end());

    double maxBwRequired = bandwidths[bandwidths.size() - 1] * 2;

    FloatS sampleRate = 46.08e6;

    if (ModDemodHw::GetHardwareType() == RF_TYPE_NH || ModDemodHw::GetHardwareType() == RF_TYPE_32_HB)
        sampleRate = 61.44e6;
    // else
    // {

    for (int i = 8; i > 0; i /= 2)
    {
        if (sampleRate / i > maxBwRequired)
        {
            sampleRate /= i;
            break;
        }
    }

    // }

    FloatS    digitizerSampleClock = ModDemodHw::ComputeDigitizerSampleClock(sampleRate);
    FloatS    loOffset             = -digitizerSampleClock / 4.0;
    UnsignedS numCaptureSamples    = (unsigned)MATH.Round(capturePeriodSeconds * sampleRate);

    if (ModDemodHw::GetHardwareType() == RF_TYPE_32_HB)
    {
        digFilter = 150e6;
        ifFilter  = 100e9;
        loOffset  = -160e6;
        ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, sampleRate, numCaptureSamples,
                                 numDreAverages, digFilter, DSP_FILTER_BANDPASS, ifFilter, MATH.Abs(loOffset), trigger);
    }
    else
        ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, sampleRate, numCaptureSamples,
                                 numDreAverages, digFilter, ifFilter, MATH.Abs(loOffset), trigger);
}

// TODO: For DIGHSB 20MHz bandwidth, set the dsp to use 23.04MHz sample rate for
// 20MHz bandwidth
void ModDemodLte::PowerMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                                    const LteBandwidth &BW, const FloatS &capturePeriodSeconds,
                                    RfTriggerSource &trigger)
{
    Profiler p(__PRETTY_FUNCTION__);

    FloatS    baseSampleRate       = GetBaseSampleRate(BW);
    FloatS    digitizerSampleClock = ModDemodHw::ComputeDigitizerSampleClock(baseSampleRate);
    FloatS    loOffset             = -digitizerSampleClock / 4.0;
    UnsignedS numCaptureSamples    = (unsigned)MATH.Round(capturePeriodSeconds * baseSampleRate);

    //  digitizerSampleClock.Print();
    if (ModDemodHw::GetHardwareType() == RF_TYPE_32_HB)
    {
        loOffset = -160e6;
        ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, baseSampleRate,
                                 numCaptureSamples, 1, 150e6, DSP_FILTER_BANDPASS, 100e9, MATH.Abs(loOffset),
                                 trigger);
    }
    else
        ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, baseSampleRate,
                                 numCaptureSamples, 1, 50e6, 50e6, MATH.Abs(loOffset), trigger);
}
FloatS1D ModDemodLte::GetTddBurstPeriods(const LteUdConfig &     uplinkDownlinkConfig,
                                         const LteLinkDirection &uplinkOrDownlink)
{
    FloatS1D ulinkperiod;
    FloatS1D dlinkperiod;

    //    LTE_TDD_UD_CONFIG_0 = 0,
    //    LTE_TDD_UD_CONFIG_1,
    //    LTE_TDD_UD_CONFIG_2,
    //    LTE_TDD_UD_CONFIG_3,
    //    LTE_TDD_UD_CONFIG_4,
    //    LTE_TDD_UD_CONFIG_5,
    //    LTE_TDD_UD_CONFIG_6,
    //    LTE_TDD_UD_CONFIG_NONE = 999

    switch (uplinkDownlinkConfig)
    {
    case (LTE_TDD_UD_CONFIG_0):
        ulinkperiod.Resize(2);
        ulinkperiod[0] = 3e-3;
        ulinkperiod[1] = 3e-3;

        dlinkperiod.Resize(2);
        dlinkperiod[0] = 1e-3;
        dlinkperiod[1] = 1e-3;
        break;
    case (LTE_TDD_UD_CONFIG_1):
        ulinkperiod.Resize(2);
        ulinkperiod[0] = 2e-3;
        ulinkperiod[1] = 2e-3;

        dlinkperiod.Resize(3);
        dlinkperiod[0] = 1e-3;
        dlinkperiod[1] = 2e-3;
        dlinkperiod[2] = 1e-3;
        break;
    case (LTE_TDD_UD_CONFIG_2):
        ulinkperiod.Resize(2);
        ulinkperiod[0] = 1e-3;
        ulinkperiod[1] = 1e-3;

        dlinkperiod.Resize(3);
        dlinkperiod[0] = 1e-3;
        dlinkperiod[1] = 3e-3;
        dlinkperiod[2] = 2e-3;
        break;
    case (LTE_TDD_UD_CONFIG_3):
        ulinkperiod.Resize(1);
        ulinkperiod[0] = 3e-3;

        dlinkperiod.Resize(2);
        dlinkperiod[0] = 1e-3;
        dlinkperiod[1] = 5e-3;

        break;
    case (LTE_TDD_UD_CONFIG_4):
        ulinkperiod.Resize(1);
        ulinkperiod[0] = 2e-3;

        dlinkperiod.Resize(2);
        dlinkperiod[0] = 1e-3;
        dlinkperiod[1] = 6e-3;

        break;
    case (LTE_TDD_UD_CONFIG_5):
        ulinkperiod.Resize(1);
        ulinkperiod[0] = 1e-3;

        dlinkperiod.Resize(2);
        dlinkperiod[0] = 1e-3;
        dlinkperiod[1] = 7e-3;

        break;
    case (LTE_TDD_UD_CONFIG_6):
        ulinkperiod.Resize(2);
        ulinkperiod[0] = 3e-3;
        ulinkperiod[1] = 2e-3;

        dlinkperiod.Resize(3);
        dlinkperiod[0] = 1e-3;
        dlinkperiod[1] = 1e-3;
        dlinkperiod[2] = 1e-3;

        break;
    default:
        fprintf(stderr, "ModDemodLte::GetTddBurstPeriods -> Warning, signal is not TDD-LTE\n");
        ulinkperiod.Resize(1);
        ulinkperiod[0] = 10e-3;
        dlinkperiod.Resize(1);
        dlinkperiod[0] = 10e-3;
        break;
    };
    if (uplinkOrDownlink == LTE_UPLINK)
        return (ulinkperiod);
    else
        return (dlinkperiod);
}
FloatM ModDemodLte::GetAveragePower(const FloatS &timeGateStartTime, const FloatS &timeGateStopTime,
                                    const BoolS &enablePlots, const StringS &plotTag)
{
    FloatS    sampleRate   = GetMeasureSampleRateCache();
    FloatS    timeStep     = 1 / sampleRate;
    UnsignedS startSamples = (unsigned)MATH.Round(timeGateStartTime / timeStep);
    UnsignedS stopSamples  = UTL_VOID;
    if (timeGateStopTime != UTL_VOID)
    {
        stopSamples = (unsigned)MATH.Round(timeGateStopTime / timeStep);
    }

    return (GetAveragePower(startSamples, stopSamples, enablePlots, plotTag, true));
}
FloatM ModDemodLte::GetAveragePower(const BoolS &enablePlots, const StringS &plotTag)
{
    return (GetAveragePower(UnsignedS(0), UTL_VOID, enablePlots, plotTag));
}
FloatM ModDemodLte::GetAveragePower(const UnsignedS &timeGateStartSample, const UnsignedS &timeGateStopSample,
                                    const BoolS &enablePlots, const StringS &plotTag, const BoolS &displayPlotAsTime)
{
    Profiler p(__PRETTY_FUNCTION__);

    if (!GetMeasureIsComplexCache())
    {
        fprintf(stderr, "ModDemodLte::GetTotalPower::ERROR->Capture must be "
                        "complex to use this API!\n");
        return (-999.99);
    }

    FloatM1D  timeDomain  = GetMeasureTimeDomain(true);
    UnsignedS startSample = timeGateStartSample;
    UnsignedS stopSample  = (timeDomain.GetSize() / 2) - 1;

    if (timeGateStopSample != UTL_VOID)
        stopSample = timeGateStopSample;

    if (stopSample > (timeDomain.GetSize() - 1))
    {
        fprintf(stderr, "ModDemodLte::GetTotalPower::Warning->timeGateStopSample "
                        "exceeds acquisition period. Setting this value to "
                        "maximum!\n");
        stopSample = (timeDomain.GetSize() / 2) - 1;
    }
    if (startSample > ((timeDomain.GetSize() / 2) - 1))
    {
        fprintf(stderr, "ModDemodLte::GetTotalPower::Warning->timeGateStartSample "
                        "exceeds acquisition period. Setting this value to "
                        "minimum!\n");
        startSample = 0;
    }

    if (startSample > stopSample)
    {
        fprintf(stderr, "ModDemodLte::GetTotalPower::Warning->timeGateStartSample "
                        "is larger than timeGateStopSample. Swapping values!\n");
        UnsignedS tempo = startSample;
        startSample     = stopSample;
        stopSample      = tempo;
    }

    FloatM1D powEnvelope;
    MD_MATH.PowerEnvelope(timeDomain, powEnvelope);
    FloatM powerValue = MATH.Average(powEnvelope.Slice(startSample, stopSample));

    powerValue = CONV.VoltsTodBm(MATH.Sqrt(powerValue / 2.0), 50.0);
    if (enablePlots)
    {

        FloatM1D plotDbmEnvelope = CONV.VoltsTodBm(MATH.Sqrt(powEnvelope / 2.0), 50.0);
        FloatM1D markerArray(plotDbmEnvelope.GetSize(), NAN);

        markerArray.Slice(startSample, stopSample) = powerValue;

        VSAPlotter::PlotConfiguration myconfig = VSAPlotter::PLOT.GetConfigLine();
        myconfig.xaxisconfig.Label             = "Samples";
        if (displayPlotAsTime)
        {

            myconfig.xaxisconfig.Label         = "Seconds";
            myconfig.xaxisconfig.Units         = "";
            myconfig.xaxisconfig.Multiplier    = (1.0 / GetMeasureSampleRateCache());
            myconfig.xaxisconfig.Offset        = 0.0;
            myconfig.xaxisconfig.TotalTicks    = 10;
            myconfig.xaxisconfig.NumMajorTicks = 5;
            myconfig.xaxisconfig.Width         = 6;
            myconfig.xaxisconfig.Precision     = -1;
            myconfig.xaxisconfig.Min           = UTL_VOID;
            myconfig.xaxisconfig.Max           = UTL_VOID;
        }

        VSAPlotter::PLOT.BasicLine("ModDemodLte::GetTotalPower - " + plotTag, "PowerEnvelope Vs Sample",
                                   "plotDbmEnvelope", plotDbmEnvelope, myconfig);
        VSAPlotter::PLOT.BasicLine("ModDemodLte::GetTotalPower - " + plotTag, "PowerEnvelope Vs Sample", "markerArray",
                                   markerArray, myconfig);
    }

    return (powerValue);
}

FloatM ModDemodLte::GetChannelPower(const FloatM &RfFreq, const LteBandwidth &BW, const BoolS &enablePlots,
                                    const StringS &plotTag)
{
    Profiler p(__PRETTY_FUNCTION__);

    FloatS integrationBandwidth = GetIntegrationBandwidth(BW);

    RfPowerSpectrum spectrum = GetMeasurePowerSpectrum();
    FloatM          power    = spectrum.GetBandPower(RfFreq, integrationBandwidth);
    if (enablePlots)
    {
        spectrum.SetPlotBandwidth(GetChannelBandwidth(BW), ModDemodHw::GetMeasureFreqCache());
        spectrum.Plot(plotTag); // Todo add optional plot ta
    }

    return (power);
}
LteAclrResults ModDemodLte::GetAclr(const FloatM &RfFreq, const LteBandwidth &BW, const BoolS &enablePlots,
                                    const StringS &plotTag)
{
    Profiler p(__PRETTY_FUNCTION__);
    FloatS integrationBandwidth = GetIntegrationBandwidth(BW);
    FloatS channelBandwidth     = GetChannelBandwidth(BW);

    RfPowerSpectrum spectrum   = GetMeasurePowerSpectrum();
    FloatM          power      = spectrum.GetBandPower(RfFreq, integrationBandwidth);
    FloatM          eutraUpper = spectrum.GetBandPower(RfFreq + channelBandwidth, integrationBandwidth);
    FloatM          eutraLower = spectrum.GetBandPower(RfFreq - channelBandwidth, integrationBandwidth);

    FloatM utraUpper1 = spectrum.GetBandPower(RfFreq + (channelBandwidth / 2 + 2.5e6), 3.84e6);
    FloatM utraLower1 = spectrum.GetBandPower(RfFreq - (channelBandwidth / 2 + 2.5e6), 3.84e6);

    FloatM utraUpper2 = -999.9;
    FloatM utraLower2 = -999.9;
    if (m_WantAclr2)
    {
        utraUpper2 = spectrum.GetBandPower(RfFreq + (channelBandwidth / 2 + 2.5e6 + 5e6), 3.84e6);
        utraLower2 = spectrum.GetBandPower(RfFreq - (channelBandwidth / 2 + 2.5e6 + 5e6), 3.84e6);
    }

    if (enablePlots)
    {
        spectrum.SetPlotBandwidth(channelBandwidth * 3, ModDemodHw::GetMeasureFreqCache());
        spectrum.Plot(plotTag);

        RfEnvelope envelope = GetMeasureEnvelope();
        envelope.Plot(plotTag);
    }

    LteAclrResults results;
    results.MainChannelAbsolutePower = power;
    results.UpperEutraAclr1          = power - eutraUpper;
    results.LowerEutraAclr1          = power - eutraLower;
    results.UpperUtraAclr1           = power - utraUpper1;
    results.LowerUtraAclr1           = power - utraLower1;
    results.UpperUtraAclr2           = power - utraUpper2;
    results.LowerUtraAclr2           = power - utraLower2;

    return (results);
}
IntS ModDemodLte::GetEvm(LteWaveformData &waveformData, LteEvmData &evmResults, const BoolS &enablePlots,
                         const StringS &plotTag)
{
    LteDemodOptions opts;
    return (GetEvm(waveformData, opts, evmResults, enablePlots, plotTag));
}

IntS ModDemodLte::GetEvm(LteWaveformData &waveformData, const LteDemodOptions &demodOpts, LteEvmData &evmResults,
                         const BoolS &enablePlots, const StringS &plotTag)
{
    Profiler p(__PRETTY_FUNCTION__);

    FloatM1D cplxCap = GetMeasureTimeDomain(false);
    FloatM1D cplxRef;
    cplxRef = waveformData.refArray;

    FloatS sampleRate = ModDemodHw::GetMeasureSampleRateCache();
    // TIME.StartTimer();
    if (sampleRate != waveformData.refSampleRate)
    {
        UnsignedS capSize = cplxCap.GetSize() / 2;
        FloatS    capFF   = sampleRate / capSize;

        FloatS desiredFs = waveformData.refSampleRate;

        FloatM1D cplxSpec = MATH.ComplexFFT(cplxCap);
        FloatS   frac;
        IntS     intval;
        MD_MATH.IntFrac(desiredFs / capFF, frac, intval);

        if (frac != 0.0)
        {
            fprintf(stderr, "ModDemodLte::GetEvm -> Resampling error!\n");
            return (-1);
        }

        UnsignedS newN = intval;

        cplxCap.Resize(newN * 2, SV_CONTENT_LOSE);
        cplxCap = 0.0;

        if (desiredFs > sampleRate)
        {
            UnsignedS start     = capSize - 1;
            UnsignedS step      = 1;
            UnsignedS startNew  = newN * 2 - capSize - 1;
            UnsignedS nelements = cplxSpec.GetSize() / 2;

            VP.Pick(cplxSpec, 0, 1, cplxCap, 0, 1, cplxSpec.GetSize() / 2);
            VP.Pick(cplxSpec, start, step, cplxCap, startNew, step, nelements);
        }
        else
        {

            UnsignedS start     = capSize * 2 - newN - 1;
            UnsignedS step      = 1;
            UnsignedS startNew  = newN * 2 - newN - 1;
            UnsignedS nelements = newN;

            VP.Pick(cplxSpec, 0, 1, cplxCap, 0, 1, newN);
            VP.Pick(cplxSpec, start, step, cplxCap, startNew, step, nelements);
        }

        // VSAPlotter::PLOT.BasicLine("Resample", "test", "cap", cplxCap);

        cplxCap = MATH.InverseComplexFFT(cplxCap);
        //   VSAPlotter::PLOT.BasicLine("Resample", "tesdt", "cap", cplxCap);

        sampleRate = desiredFs;
        //   sampleRate.Print();
        //  printf("ref size = %u\n", waveformData.refArray.GetSize());
    }

    // TIME.StopTimer().Print();
    // printf("ResampTime\n");

    LteTrigger trig   = LTE_FREE_RUN;
    FloatS     IFFreq = 0.0;

    return (Evm(cplxCap, waveformData, trig, IFFreq, sampleRate, demodOpts, evmResults, enablePlots, plotTag));

    //
    //    if(waveformData.linkDirection == LTE_UPLINK)
    //    {
    //        retval = UplinkEvm  (cplxCap, cplxRef,
    //        waveformData.channelBandwidth,waveformData.cyclicPrefixType,
    //        LTE_FREE_RUN, 0.0,  sampleRate, evmResults);
    //    }else
    //    {
    //        retval = DownlinkEvm  (cplxCap, cplxRef,
    //        waveformData.channelBandwidth,waveformData.cyclicPrefixType,
    //        LTE_FREE_RUN, 0.0,  sampleRate, evmResults);
    //    }
    //
    //
    //    return(retval);
}
#ifdef LTE_ENABLE_FASTREF
void LteWaveformData::GenerateFastReference()
{

    if (refArray.GetSize() > 0)
    {
        //        ModDemodLte lteDemod;
        //        LteEvmData results;
        //        LteTrigger trig = LTE_FREE_RUN;
        //        lteDemod.Evm(refArray, *(this), trig, FloatS(0.0),
        //        FloatS(refSampleRate), results, false);
        //
        //        results.evm.Print();
        //
        //        VSAPlotter::PLOT.Constellation("GenerateFastReference", "const",
        //        "con", results.constellation);

        FloatS1D reference = refArray[*ActiveSites.Begin()];
        FloatS1D capture   = refArray[*ActiveSites.Begin()];
        double * dataPointer, *dummy;
        double * refPointer;
        double * conPointer;
        FloatS1D con(reference.GetSize());
        con.GetPointers(conPointer, dummy);
        reference.GetPointers(refPointer, dummy);
        capture.GetPointers(dataPointer, dummy);

        wFft fftAlgorith;

        int            thesize = refArray.GetSize();
        int            consize = con.GetSize();
        LteDemodulator demod(&fftAlgorith);

        demod.SetParams(dataPointer, thesize, refPointer, thesize, channelBandwidth, cyclicPrefixType, 1, LTE_TRIGGERED,
                        0.0, refSampleRate, conPointer, consize);
        demod.SetBuildFastReference(true);

        if (!demod.CheckParams())
        {

            fprintf(stderr, "LteWaveformData::GenerateFastReference()->Something is "
                            "wrong with the reference parameters\n");
            return;
        }

        demod.RunCalc();

        double refEvm = demod.GetEvmResult();
        printf("Reference Evm = %e\n");

        FastReferenceData = demod.GetFastReferenceData();
    }
    else
    {
        fprintf(stderr, "LteWaveformData::GenerateFastReference()->Reference data "
                        "not available!\n");
    }
}
#endif

void LteWaveformData::Plot(const StringS &plotIdString)
{

    // TODO:: Check if GetBasebandArrays returns error status and abort
    StringS workspaceName = "LTEWave-" + plotIdString;
    char    buff[1000];

    FloatS1D iArrays, qArrays, cplxArray;
    FloatS1D spectrum, spectrumShift;
    iArrays = iArray[(*(ActiveSites.Begin()))];
    qArrays = qArray[(*(ActiveSites.Begin()))];
    // m_waveAccess.GetBasebandArrays(waveIdString, iArray, qArray);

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
    envelope   = MATH.Log(envelope + 1e-18) * 20.0;

    FloatS    sampleRate    = bbSampleRate;           // m_waveAccess.GetBasebandSampleRate(waveIdString);
    FloatS    period        = bbSamples / sampleRate; // m_waveAccess.GetBasebandPeriod(waveIdString);
    FloatS    ff            = 1.0 / period;
    UnsignedS numSamples    = bbSamples;       // m_waveAccess.GetBasebandSamples(waveIdString);
    FloatS    peaktoaverage = bbPeakToAverage; // m_waveAccess.GetBasebandPeakToAverage(waveIdString);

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

    htmlText += "<tr><td nowrap=\"nowrap\">------------</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">--------</td>");
    htmlText += buff;
    htmlText += "</tr>";

    UnsignedS param = 1;

    param = (unsigned)channelBandwidth; // m_waveAccess.GetUnsignedParameter(waveIdString,
                                        // "LteBandwidth");

    StringS nameToReturn = "Unknown";
    switch (param)
    {
    case (1):
        nameToReturn = "1.4MHz";
        break;
    case (2):
        nameToReturn = "1.6MHz";
        break;
    case (3):
        nameToReturn = "3MHz";
        break;
    case (4):
        nameToReturn = "3.2MHz";
        break;
    case (5):
        nameToReturn = "5MHz";
        break;
    case (6):
        nameToReturn = "10MHz";
        break;
    case (8):
        nameToReturn = "20MHz";
        break;
    case (7):
        nameToReturn = "15MHz";
        break;
    default:
        nameToReturn = "Unknown";
    }

    std::string parameterString = (std::string)nameToReturn;

    // LTE BW
    htmlText += "<tr><td nowrap=\"nowrap\">LTE Bandwidth</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%s</td>", parameterString.c_str());
    htmlText += buff;
    htmlText += "</tr>";

    // LTE CP Type

    param = (unsigned)cyclicPrefixType; // m_waveAccess.GetUnsignedParameter(waveIdString,
                                        // "LteCpType");
    nameToReturn = "Unknown";
    switch (param)
    {
    case (1):
        nameToReturn = "NCP";
        break;
    case (2):
        nameToReturn = "ECP";
        break;
    default:
        nameToReturn = "Unknown";
        break;
    }

    parameterString = (std::string)nameToReturn; // CyclicParamToString(param);

    htmlText += "<tr><td nowrap=\"nowrap\">CP Type</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%s</td>", parameterString.c_str());
    htmlText += buff;
    htmlText += "</tr>";

    // LTE Link Direction

    param = (unsigned)linkDirection; // m_waveAccess.GetUnsignedParameter(waveIdString,
                                     // "LteLinkDirection");

    nameToReturn = "Unknown";
    switch (param)
    {
    case (1):
        nameToReturn = "Uplink";
        break;
    case (2):
        nameToReturn = "Downlink";
        break;
    default:
        nameToReturn = "Unknown";
        break;
    }

    parameterString = (std::string)nameToReturn; // DirectionParamToString(param);
    htmlText += "<tr><td nowrap=\"nowrap\">Direction</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%s</td>", parameterString.c_str());
    htmlText += buff;
    htmlText += "</tr>";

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
StringS ModDemodLte::DirectionParamToString(const unsigned &directionNum)
{
    StringS nameToReturn = "Unknown";
    switch (directionNum)
    {
    case (1):
        nameToReturn = "Uplink";
        break;
    case (2):
        nameToReturn = "Downlink";
        break;
    default:
        nameToReturn = "Unknown";
        break;
    }
    return (nameToReturn);
}
StringS ModDemodLte::CyclicParamToString(const unsigned &cyclicNum)
{
    StringS nameToReturn = "Unknown";
    switch (cyclicNum)
    {
    case (1):
        nameToReturn = "NCP";
        break;
    case (2):
        nameToReturn = "ECP";
        break;
    default:
        nameToReturn = "Unknown";
        break;
    }
    return (nameToReturn);
}
StringS ModDemodLte::BandwidthParamToString(const unsigned &bandwidth)
{

    StringS nameToReturn = "Unknown";
    switch (bandwidth)
    {
    case (1):
        nameToReturn = "1.4MHz";
        break;
    case (2):
        nameToReturn = "1.6MHz";
        break;
    case (3):
        nameToReturn = "3MHz";
        break;
    case (4):
        nameToReturn = "3.2MHz";
        break;
    case (5):
        nameToReturn = "5MHz";
        break;
    case (6):
        nameToReturn = "10MHz";
        break;
    case (8):
        nameToReturn = "20MHz";
        break;
    case (7):
        nameToReturn = "15MHz";
        break;
    default:
        nameToReturn = "Unknown";
    }

    return (nameToReturn);
}

void ModDemodLte::RegisterRfWaveParameters()
{

    /*These are the LTE Bandwidths and numbers

    0    LTE_BW_UNDEFINED
    1    LTE_BW_1p4MHZ,		///< 1.4MHz
    2    LTE_BW_1p6MHZ,		///< 1.6MHz
    3    LTE_BW_3MHZ,		///< 3MHz
    4    LTE_BW_3p2MHZ,		///< 3.2MHz
    5    LTE_BW_5MHZ,		///< 5MHz
    6    LTE_BW_10MHZ,		///< 10MHz
    7    LTE_BW_15MHZ,		///< 15MHz
    8    LTE_BW_20MHZ		///< 20MHz

    */

    RF_CONFIG.AddPropertyTag("LteBandwidth", RF_UNSIGNED);

    /*These are the LTE CP types and numbers

    0    LTE_CP_UNDEFINED
    1    LTE_NCP  	///< Normal Cyclic Prefix
    2    LTE_ECP   ///< Extended Cyclic Prefix

    */

    RF_CONFIG.AddPropertyTag("LteCpType", RF_UNSIGNED);

    /*These are the LTE link direction types and numbers

    0    LTE_LINK_UNDEFINED = 0,
    1    LTE_UPLINK,         ///<Uplink signal (handset to base)
    2    LTE_DOWNLINK        ///<Downlink signal (base to handset)

    */

    RF_CONFIG.AddPropertyTag("LteLinkDirection", RF_UNSIGNED);

    /*These are the LTE frame structure types

    0    LTE_FRAME_STRUCTURE_UNDEFINED = 0,
    1    LTE_FRAME_STRUCTURE_FDD,         ///<FDD:Frame structure type 1
    2    LTE_FRAME_STRUCTURE_TDD       ///<TDD:Frame structure type 2

    */
    RF_CONFIG.AddPropertyTag("LteFrameStructure", RF_UNSIGNED);

    /*These are the LTE Uplink/Downlink configurations for Frame structure type 2
    (TDD)
    From 36.211 tb 4.2-2

    0    LTE_TDD_UD_CONFIG_0
    1    LTE_TDD_UD_CONFIG_1
    2    LTE_TDD_UD_CONFIG_2
    3    LTE_TDD_UD_CONFIG_3
    4    LTE_TDD_UD_CONFIG_4
    5    LTE_TDD_UD_CONFIG_5
    6    LTE_TDD_UD_CONFIG_6
    999    LTE_TDD_UD_CONFIG_NONE       //Default for FDD mode. There is no U-D
    config for frams struct 1


    */
    RF_CONFIG.AddPropertyTag("LteUDConfig", RF_UNSIGNED);
}

void ModDemodLte::PlotDemod(const LteEvmData &data, const FloatM1D &timeDomain, const FloatS &sampleRate,
                            const StringS &optionalPlotID)
{

    StringS workspaceName;
    char    buff[1000];

    if (optionalPlotID != "")
    {
        workspaceName = optionalPlotID + "LTE DEMOD";
    }
    else
    {
        workspaceName = "LTE DEMOD";
    }

    FloatM1D envelope;
    MD_MATH.Envelope(timeDomain, envelope);
    envelope += 1e-19;
    envelope = MATH.Log(envelope) * 20.0;

    FloatM1D        freqdomainshift;
    FloatM1D        timex(timeDomain);
    RfPowerSpectrum spectrum;
    spectrum.CreateFromCplxTime(timex, sampleRate, 10e3, 0.0);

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

    // Data EVM (rms)
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">DATA RMS EVM (%)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.dataEvm[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    // Data EVM (rms)
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">DATA RMS EVM "
                "Pk (%)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f @ sym %i</td>", data.maxDataEvm[*iter].GetScalarValue(),
                 data.maxDataEvmSymbol[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    // IQ offset
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">IQ Offset (dB)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        if (data.iqOffsetdB[*iter] == 999.9)
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
        else
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.iqOffsetdB[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    // Gain Imbalance
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">IQ Gain "
                "Imbalance (dB)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        if (data.gainImbalancedB[*iter] == 999.9)
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
        else
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.gainImbalancedB[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    // Quadrature Error
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">IQ Quad Error "
                "(Deg)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        if (data.quadratureErrorDeg[*iter] == 999.9)
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
        else
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.quadratureErrorDeg[*iter].GetScalarValue());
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
    pconfig.dataconfig.Type               = PAIRS_PLUSES_PLOT;
    VSAPlotter::PLOT.LockedXY(workspaceName, "Constellation", "constellation", data.constellation, 0, 0, 20, 50,
                              pconfig);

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

LteWaveformData::LteWaveformData()
{

    channelBandwidth = LTE_BW_UNDEFINED;
    cyclicPrefixType = LTE_CP_UNDEFINED; ///< Defines the cyclic prefix length used
                                         /// in the waveform
    linkDirection  = LTE_LINK_UNDEFINED;     ///< See ::LTE_LINK_DIRECTION
    udConfig       = LTE_TDD_UD_CONFIG_NONE; ///< set to LTE_TDD_UD_CONFIG_NONE for FDD
    frameStructure = LTE_FRAME_FDD;          ///< TDD or FDD
}

int LteWaveformData::LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath)
{

    SitesContext cxt(LOADED_SITES_TYPE);

    int ret = m_waveReader.LoadWaveformFile(waveIdString, waveformFilePath);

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
    iArray = iTemp;
    qArray = qTemp;

    bbSampleRate    = m_waveReader.GetBasebandSampleRate(waveIdString);
    bbPeakToAverage = m_waveReader.GetBasebandPeakToAverage(waveIdString);
    bbBandwidth     = m_waveReader.GetBasebandBandwidth(waveIdString);

    m_waveReader.GetCplxReferenceArray(waveIdString, iTemp);

    refArray      = iTemp;
    refSampleRate = m_waveReader.GetReferenceSampleRate(waveIdString);

    channelBandwidth = LTE_BW_UNDEFINED;
    unsigned value;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "LteBandwidth"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "LteBandwidth", value);
        channelBandwidth = (LteBandwidth)value;
    }

    cyclicPrefixType = LTE_CP_UNDEFINED;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "LteCpType"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "LteCpType", value);
        cyclicPrefixType = (LteCpType)value;
    }

    linkDirection = LTE_LINK_UNDEFINED;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "LteLinkDirection"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "LteLinkDirection", value);
        linkDirection = (LteLinkDirection)value;
    }

    udConfig = LTE_TDD_UD_CONFIG_NONE;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "LteUDConfig"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "LteUDConfig", value);
        udConfig = (LteUdConfig)value;
    }

    frameStructure = LTE_FRAME_UNDEFINED;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "LteFrameStructure"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "LteFrameStructure", value);
        frameStructure = (LteFrameStructure)value;
    }

    bbMarkerSample = m_waveReader.GetBasebandMarkerLocation(waveIdString);

    return (ret);
}

    }; // namespace APPS
};     // namespace UTL         
