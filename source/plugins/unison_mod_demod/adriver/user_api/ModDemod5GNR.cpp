///////////////////////////////////////////////////////////////////
// Name:          ModDemod5GNR.cpp
// Purpose:       5GNR Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2018
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Sep 10, 2019   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemod5GNR.h"

#include "UTL_ModDemodPlotter.h"
#include "RfConfiguration.h"

#include "FftwImpl.h"
#include "ModDemodCalcRunner.h"
#include "NR5GDemodDsp.h"

#include <stdio.h>
#include <complex.h>

#include <algorithm>
#include <vector>


namespace UTL {
    namespace APPS {

void NR5GDemodConfiguration::ConfigureFromWaveform(const NR5GWaveformData &waveData)
{

    channelBandwidth = waveData.channelBandwidth;
    frequencyRange   = waveData.frequencyRange;
    numerology       = waveData.numerology;

    dmrsDuration      = waveData.dmrsDuration;
    puschMappingType  = waveData.puschMappingType;
    dmrsPosition      = waveData.dmrsPosition;
    dmrsConfiguration = waveData.dmrsConfiguration;
    dmrsAddPos        = waveData.dmrsAddPos;

    transformPrecodingEnabled = waveData.transformPrecodingEnabled;
}

ModDemod5GNR::ModDemod5GNR()
    : m_pluginLibAccess(false)
{
    // printf("Initializing Modulation Library for PRE5G Uplink and Downlink\n");
 
    RegisterRfWaveParameters();
}
ModDemod5GNR::~ModDemod5GNR() {}

IntS ModDemod5GNR::PUSCHDemodInternal(FloatM1D &measArray, FloatM1D &refArray, std::vector< std::vector<std::complex<double> > > &refSymArray, const FloatS &refSampleRate, const FloatS &sampleRate,
                                      NR5GDemodConfiguration &demodConfiguration, const NR5GDemodOptions &demodOpts,
                                      NR5GEvmData &results, const BoolS &enablePlots, const StringS &plotTag)
{   
    NR_SYNCHRONIZATION synchronizationType = FREE_RUN_SYNC;
  
    if (demodOpts.demodSyncMode == NR5G_TRIGGERED)
        synchronizationType = TRIGGERED_SYNC;

    if (demodOpts.demodSyncMode == NR5G_TRIGGERED_BURST)
        synchronizationType = TRIGGERED_BURST_SYNC;
       
    UnsignedS downsample =1; 
    if(sampleRate!=refSampleRate)  //Do the resampling there
    {
        //fprintf(stderr, "PUSCHDemodInternal->Sample rate does not match reference rate!\n");
        UnsignedS us = 0;       
        MD_MATH.ResamplingRatio(sampleRate, refSampleRate,us, downsample);
        if(us>1)
        {
            fprintf(stderr, "ModDemod5GNR::PUSCHDemodInternal->ERROR: Upsample not supported\n");
            return(-1);
        }
        FloatS  newSize = (double)measArray.GetSize()/(double)downsample;
        FloatS fr;
        IntS in;
        MD_MATH.IntFrac(newSize, fr, in);
        if(fr>0)
        {
            fprintf(stderr, "ModDemod5GNR::PUSCHDemodInternal->ERROR: Decimation requires fractional array size\n");
            return(-1);
        
        }
       
    }    

    NR_NUMEROLOGY numerology = MU_0;
    if (demodConfiguration.numerology == NR5G_30KHZ_SCS)
        numerology = MU_1;
    if (demodConfiguration.numerology == NR5G_60KHZNCP_SCS)
        numerology = MU_2_NCP;
    if (demodConfiguration.numerology == NR5G_60KHZECP_SCS)
        numerology = MU_2_ECP;
    if (demodConfiguration.numerology == NR5G_120KHZ_SCS)
        numerology = MU_3;
    if (demodConfiguration.numerology == NR5G_240KHZ_SCS)
        numerology = MU_4;

    NR_CHANNEL_BW channelBandwidth = CH_BW_100M;
    switch (demodConfiguration.channelBandwidth)
    {
    case (NR5G_BW_5MHZ):
        channelBandwidth = CH_BW_5M;
        break;
    case (NR5G_BW_10MHZ):
        channelBandwidth = CH_BW_10M;
        break;
    case (NR5G_BW_15MHZ):
        channelBandwidth = CH_BW_15M;
        break;
    case (NR5G_BW_20MHZ):
        channelBandwidth = CH_BW_20M;
        break;
    case (NR5G_BW_25MHZ):
        channelBandwidth = CH_BW_25M;
        break;
    case (NR5G_BW_30MHZ):
        channelBandwidth = CH_BW_30M;
        break;
    case (NR5G_BW_35MHZ):                   // Added 2023 for Release 17
        channelBandwidth = CH_BW_35M;
        break;
    case (NR5G_BW_40MHZ):
        channelBandwidth = CH_BW_40M;
        break;
    case (NR5G_BW_45MHZ):                   // Added 2023 for Release 17
        channelBandwidth = CH_BW_45M;
        break;
    case (NR5G_BW_50MHZ):
        channelBandwidth = CH_BW_50M;
        break;
    case (NR5G_BW_60MHZ):
        channelBandwidth = CH_BW_60M;
        break;
    case (NR5G_BW_70MHZ):
        channelBandwidth = CH_BW_70M;
        break;
    case (NR5G_BW_80MHZ):
        channelBandwidth = CH_BW_80M;
        break;
    case (NR5G_BW_90MHZ):
        channelBandwidth = CH_BW_90M;
        break;
    case (NR5G_BW_100MHZ):
        channelBandwidth = CH_BW_100M;
        break;
    case (NR5G_BW_200MHZ):
        channelBandwidth = CH_BW_200M;
        break;
    case (NR5G_BW_400MHZ):
        channelBandwidth = CH_BW_400M;
        break;
    default:

        fprintf(stderr, "ModDemod5GNR::PUSCHDemodInternal ::ERROR->Invalid channel "
                        "bandwidth\n");
        break;
    };

    NR_FREQUENCY_RANGE frequencyRange = FR1;
    if (demodConfiguration.frequencyRange == NR5G_FR2)
        frequencyRange = FR2;

    NR_DMRS_CONFIG_TYPE dmrsConfigType = DMRS_CONFIG_TYPE1;
    if (demodConfiguration.dmrsConfiguration == NR5G_DMRS_CONFIG_TYPE2)
        dmrsConfigType = DMRS_CONFIG_TYPE2;

    int                   dmrsAddPos   = demodConfiguration.dmrsAddPos;
    NR_PUSCH_MAPPING_TYPE puschMapping = PUSCH_MAPPING_TYPEA;
    if (demodConfiguration.puschMappingType == NR5G_PUSCH_TYPEB)
        puschMapping = PUSCH_MAPPTING_TYPEB;

    NR_DMRS_TYPEA_POS typeAPos = DMRS_TYPEA_POS2;
    if (demodConfiguration.dmrsPosition == NR5G_DMRS_POS3)
        typeAPos = DMRS_TYPEA_POS3;

    NR_DMRS_DURATION dmrsDuration = DMRS_SINGLE_SYMBOL;
    if (demodConfiguration.dmrsDuration == NR5G_DMRS_DUAL_SYMBOL)
        dmrsDuration = DMRS_DUAL_SYMBOL;

    bool enableTransformPrecoding   = demodConfiguration.transformPrecodingEnabled;
    bool enableDcOffsetCompensation = demodOpts.enableDcOffsetCorrection;

    // printf("Copy enums "); TIME.StopTimer().Print();
    //   TIME.StartTimer();

    int NumSites = ActiveSites.GetNumSites();

    std::vector<demodCalcDataStruct> calcdata;
    std::vector<pthread_t>           demod_thread;
    std::vector<pthread_attr_t>      demod_thread_attrib;
    std::vector<NR5GDemodulator>     Demodulators;
    std::vector<wFft>                lteFfts;
    Demodulators.reserve(NumSites);
    wFft fftAlgorith;

    if (results.constellation.GetSize() < refArray.GetSize() / 2)
        results.constellation.Resize(refArray.GetSize());
    // TIME.StartTimer();
    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginLibAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    double *not_needed = NULL;
    const double *not_needed_const = NULL;

    calcdata.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    int      msr_sz, ref_sz, const_sz;
    const double * msr_ary, *ref_ary; 
    double  *const_ary;
    //  printf("Before Site Loops "); TIME.StopTimer().Print();
    //  TIME.StartTimer();

    // for FFT precomputed 
    std::complex<double> *ref_cache_ary = NULL;
    int     ref_cache_sz1    =  refSymArray.size();
    int ref_cache_sz2 = 0;
    if (ref_cache_sz1)
    {   ref_cache_sz2 = refSymArray[0].size();
    }
//    std::cout << "Sz1 " <<ref_cache_sz1 << " Sz2 "<< ref_cache_sz2 << std::endl;
 
    FloatM1D downsampledArray;
    if(downsample>1)
    {
        msr_sz = measArray.GetSize()/downsample;
        downsampledArray.Resize(msr_sz, SV_CONTENT_LOSE);
        VP.Pick(measArray, 0, downsample*2, downsampledArray, 0, 2, msr_sz/2);
        VP.Pick(measArray, 1, downsample*2, downsampledArray, 1, 2, msr_sz/2);

    
    }

    bool debugit = true;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {

        Demodulators.push_back(NR5GDemodulator(&fftAlgorith)); // this was pre-allocated with reserve above
        if(downsample<=1)
        {
        msr_sz   = measArray[*siterator].GetSize();
        }
        ref_sz   = refArray[*siterator].GetSize();
        const_sz = results.constellation[*siterator].GetSize();

        msr_ary = NULL;
        ref_ary = NULL;
        const_ary = NULL;

        if (msr_sz)
        {
            if(downsample>1)
                downsampledArray[*siterator].GetPointers(msr_ary, not_needed_const);
            else
                measArray[*siterator].GetPointers(msr_ary, not_needed_const);
        }

        if (ref_sz)
        {
            refArray[*siterator].GetPointers(ref_ary, not_needed_const);
        }

        if (const_sz)
        {
            results.constellation[*siterator].GetPointers(const_ary, not_needed);
        }
        
        
        // for FFT precompute 
        if(ref_cache_sz1)
        {   
            ref_cache_ary = &refSymArray[sitecount][0];
        }

        Demodulators[sitecount].SetParams(msr_ary, msr_sz, ref_ary, ref_sz,
                                          synchronizationType, // TRIGGERED_SYNC,
                                                               // //FREE_RUN_SYNC
                                          sampleRate/downsample, numerology, channelBandwidth, frequencyRange, dmrsConfigType,
                                          dmrsAddPos, puschMapping, typeAPos, dmrsDuration, enableTransformPrecoding,
                                          sitecount, debugit, enableDcOffsetCompensation, const_ary, const_sz);

        Demodulators[sitecount].SetDebugLevel(demodOpts.debug);

        // if it exists, set the precomputed fft for the reference: 
//        Demodulators[sitecount].SetRefSymbolData(ref_cache_ary); //, ref_cache_sz2);

        calcdata[sitecount].demod = &Demodulators[sitecount];
        //  printf("SetParams "); TIME.StopTimer().Print();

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

            // TIME.StartTimer();
            Demodulators[sitecount].RunCalc();
            // printf("Demod Time ");TIME.StopTimer().Print();
            //   do_lte_demod(&lte_data[sitecount]);
        }
    }
    // printf("Inernal =");TIME.StopTimer().Print();
    // TIME.StartTimer();

    // typedef struct
    //{
    //    FloatM      evmRmsPct;            ///< Overall RMS Error Vector
    //    Magnitude of the signal in percent
    //    FloatM      dataEvmRmsPct;        ///< RMS Error Vector Magnitude of the
    //    data portions of the signal only, in percent
    //    FloatM 		dmrsEvmRmsPct;		  ///< RMS Error
    //    Vector Magnitude of the DMRS signal only, in percent
    //    FloatM      iqOffsetdB;     	///< IQ Offset in dB. Represents the
    //    magnitude of the carrier leakage. Note: This result is only available
    //    when DC offset correction is enabled.
    //
    //    FloatM1D constellation;
    //
    //} NR5GEvmData;
    //
    // TIME.StartTimer();

 
    // printf("Get Results\n");
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);
        //  results.evm[*siterator] = lte_data[sitecount].result;
        results.evmRmsPct[*siterator]     = Demodulators[sitecount].GetEvmResult();
        results.dataEvmRmsPct[*siterator] = Demodulators[sitecount].GetDataEvmResult();
        results.dmrsEvmRmsPct[*siterator] = Demodulators[sitecount].GetDmrsEvmResult();
        results.iqOffsetdB[*siterator]    = Demodulators[sitecount].GetIQOffsetResult();

        //  evm_results[*siterator] = lte_data[sitecount].result;
    }

     //TODO: Future TTR can put this above the pthread_join so that the calcs run in parallel
    //however this spectrum calc can potentially re-size the measureArray depending on user params
    //so we need to resolve that first.  
    if(demodOpts.enableSpectrum)
    {
        results.spectrum.CreateFromCplxTime(measArray, sampleRate, demodOpts.spectrumRBW, demodOpts.spectrumCenterFreq, demodOpts.spectrumOverlap);
    }   

    // printf("Get Results "); TIME.StopTimer().Print();

    //  TIME.StopTimer().Print();
    //   printf("Instant\n");
    // printf("Plot\n");
    if (enablePlots)
    {

        PlotDemod(results, measArray, sampleRate, plotTag);
    }

    return (0);
}

IntS ModDemod5GNR::PUSCHDemod  (FloatS1D measArray, FloatS1D refArray, const FloatS sampleRate, NR5GDemodConfiguration demodConfiguration, const NR5GDemodOptions demodOpts, FloatS1D &results)
{
    NR_SYNCHRONIZATION synchronizationType = FREE_RUN_SYNC;
    if (demodOpts.demodSyncMode == NR5G_TRIGGERED)
        synchronizationType = TRIGGERED_SYNC;
    if (demodOpts.demodSyncMode == NR5G_TRIGGERED_BURST)
        synchronizationType = TRIGGERED_BURST_SYNC;  
   
    NR_NUMEROLOGY numerology = MU_0;
    if (demodConfiguration.numerology == NR5G_30KHZ_SCS)
        numerology = MU_1;
    if (demodConfiguration.numerology == NR5G_60KHZNCP_SCS)
        numerology = MU_2_NCP;
    if (demodConfiguration.numerology == NR5G_60KHZECP_SCS)
        numerology = MU_2_ECP;
    if (demodConfiguration.numerology == NR5G_120KHZ_SCS)
        numerology = MU_3;
    if (demodConfiguration.numerology == NR5G_240KHZ_SCS)
        numerology = MU_4;

    NR_CHANNEL_BW channelBandwidth = CH_BW_100M;
    switch (demodConfiguration.channelBandwidth)
    {
    case (NR5G_BW_5MHZ):
        channelBandwidth = CH_BW_5M;
        break;
    case (NR5G_BW_10MHZ):
        channelBandwidth = CH_BW_10M;
        break;
    case (NR5G_BW_15MHZ):
        channelBandwidth = CH_BW_15M;
        break;
    case (NR5G_BW_20MHZ):
        channelBandwidth = CH_BW_20M;
        break;
    case (NR5G_BW_25MHZ):
        channelBandwidth = CH_BW_25M;
        break;
    case (NR5G_BW_30MHZ):
        channelBandwidth = CH_BW_30M;
        break;
    case (NR5G_BW_35MHZ):                   // Added 2023 for Release 17
        channelBandwidth = CH_BW_35M;
        break;
    case (NR5G_BW_40MHZ):
        channelBandwidth = CH_BW_40M;
        break;
    case (NR5G_BW_45MHZ):                   // Added 2023 for Release 17
        channelBandwidth = CH_BW_45M;
        break;
    case (NR5G_BW_50MHZ):
        channelBandwidth = CH_BW_50M;
        break;
    case (NR5G_BW_60MHZ):
        channelBandwidth = CH_BW_60M;
        break;
    case (NR5G_BW_70MHZ):
        channelBandwidth = CH_BW_70M;
        break;
    case (NR5G_BW_80MHZ):
        channelBandwidth = CH_BW_80M;
        break;
    case (NR5G_BW_90MHZ):
        channelBandwidth = CH_BW_90M;
        break;
    case (NR5G_BW_100MHZ):
        channelBandwidth = CH_BW_100M;
        break;
    case (NR5G_BW_200MHZ):
        channelBandwidth = CH_BW_200M;
        break;
    case (NR5G_BW_400MHZ):
        channelBandwidth = CH_BW_400M;
        break;
    default:

        fprintf(stderr, "ModDemod5GNR::PUSCHDemod ::ERROR->Invalid channel "
                        "bandwidth\n");
        break;
    };

    NR_FREQUENCY_RANGE frequencyRange = FR1;
    if (demodConfiguration.frequencyRange == NR5G_FR2)
        frequencyRange = FR2;

    NR_DMRS_CONFIG_TYPE dmrsConfigType = DMRS_CONFIG_TYPE1;
    if (demodConfiguration.dmrsConfiguration == NR5G_DMRS_CONFIG_TYPE2)
        dmrsConfigType = DMRS_CONFIG_TYPE2;

    int                   dmrsAddPos   = demodConfiguration.dmrsAddPos;
    NR_PUSCH_MAPPING_TYPE puschMapping = PUSCH_MAPPING_TYPEA;
    if (demodConfiguration.puschMappingType == NR5G_PUSCH_TYPEB)
        puschMapping = PUSCH_MAPPTING_TYPEB;

    NR_DMRS_TYPEA_POS typeAPos = DMRS_TYPEA_POS2;
    if (demodConfiguration.dmrsPosition == NR5G_DMRS_POS3)
        typeAPos = DMRS_TYPEA_POS3;

    NR_DMRS_DURATION dmrsDuration = DMRS_SINGLE_SYMBOL;
    if (demodConfiguration.dmrsDuration == NR5G_DMRS_DUAL_SYMBOL)
        dmrsDuration = DMRS_DUAL_SYMBOL;

    bool enableTransformPrecoding   = demodConfiguration.transformPrecodingEnabled;
    bool enableDcOffsetCompensation = demodOpts.enableDcOffsetCorrection;

    // printf("Copy enums "); TIME.StopTimer().Print();
    //   TIME.StartTimer();

    int NumSites = ActiveSites.GetNumSites();

     
     
    wFft fftAlgorith;
    NR5GDemodulator     Demodulator(&fftAlgorith);
     
   

    double *not_needed = NULL;
    const double *not_needed_const = NULL;
   
    double   h;
 
    int      return_codez = 0;
    int      msr_sz, ref_sz, const_sz;
    const double * msr_ary, *ref_ary;
    double       *const_ary;
    //  printf("Before Site Loops "); TIME.StopTimer().Print();
    //  TIME.StartTimer();
   

    bool debugit = true;
    
        
    msr_sz   = measArray .GetSize();
    ref_sz   = refArray.GetSize();
    const_sz = 0;

    msr_ary   = NULL;
    ref_ary   = NULL;
    const_ary = NULL;  //siteless calc will not return the constellation

    if (msr_sz)
    {
        measArray.GetPointers(msr_ary, not_needed_const);
    }

    if (ref_sz)
    {
        refArray.GetPointers(ref_ary, not_needed_const);
    }


    Demodulator.SetParams(msr_ary, msr_sz, ref_ary, ref_sz,
                                      synchronizationType, // TRIGGERED_SYNC,
                                                           // //FREE_RUN_SYNC
                                      sampleRate, numerology, channelBandwidth, frequencyRange, dmrsConfigType,
                                      dmrsAddPos, puschMapping, typeAPos, dmrsDuration, enableTransformPrecoding,
                                      0, debugit, enableDcOffsetCompensation, const_ary, const_sz);

    Demodulator.SetDebugLevel(demodOpts.debug);

    Demodulator.RunCalc();
          
    
   
    
    if(demodOpts.enableSpectrum)
    {
        fprintf(stderr, "ModDemod5GNR::PUSCHDemod->Warning, spectrum calculation is not available with the siteless version of this API\n"); 
    
     }    

    if(results.GetSize()<4)
        results.Resize(4, SV_CONTENT_LOSE);
    
    results[0]   = Demodulator.GetEvmResult();
    results[1]   = Demodulator.GetDataEvmResult();
    results[2]   = Demodulator.GetDmrsEvmResult();
    results[3]   = Demodulator.GetIQOffsetResult();

    return (0);
    
}

IntS ModDemod5GNR::PUSCHDemod(FloatM1D &measArray, FloatM1D &refArray, const FloatS &sampleRate,
                              NR5GDemodConfiguration &demodConfiguration, const NR5GDemodOptions &demodOpts,
                              NR5GEvmData &results, const BoolS &enablePlots, const StringS &plotTag)
{
    std::vector< std::vector< std::complex<double> > > voidarray;

    return (PUSCHDemodInternal(measArray, refArray, voidarray, sampleRate,  sampleRate, demodConfiguration, demodOpts, results, enablePlots,
                               plotTag));
}
IntS ModDemod5GNR::PUSCHDemod(FloatM1D &measArray, FloatM1D &refArray, const FloatS &sampleRate,
                              NR5GDemodConfiguration &demodConfiguration, NR5GEvmData &results,
                              const BoolS &enablePlots, const StringS &plotTag)
{
    NR5GDemodOptions demodOpts;
    return (PUSCHDemod(measArray, refArray, sampleRate, demodConfiguration, demodOpts, results, enablePlots, plotTag));
}
IntS ModDemod5GNR::PUSCHDemod (FloatM1D &measArray, NR5GWaveformData &waveData, const FloatS &sampleRate, NR5GDemodConfiguration &demodConfiguration, const NR5GDemodOptions &demodOpts, NR5GEvmData &results, const BoolS &enablePlots , const StringS &plotTag)
{
   std::vector< std::vector <std::complex<double> > > voidarray;

    return (PUSCHDemodInternal(measArray, waveData.refArray, voidarray, waveData.refSampleRate,  sampleRate, demodConfiguration, demodOpts, results, enablePlots,
                               plotTag));
    
}
IntS ModDemod5GNR::PUSCHDemod (FloatM1D &measArray, NR5GWaveformDataPc &waveData, const FloatS &sampleRate, NR5GDemodConfiguration &demodConfiguration, const NR5GDemodOptions &demodOpts, NR5GEvmData &results, const BoolS &enablePlots , const StringS &plotTag)
{
    return ( PUSCHDemodInternal(measArray, waveData.refArray, waveData.m_demodPrecomputeData, waveData.refSampleRate,  sampleRate, demodConfiguration, demodOpts, results, enablePlots,
                               plotTag) ); 
}



void ModDemod5GNR::EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                                   const NR5GWaveformData &waveformData, const FloatS &capturePeriodSeconds,
                                   const IntS &avgs, RfTriggerSource &trigger)
{
    FloatS sampleRate = 192e6;
    IntS   capSamples = (int)MATH.Round(capturePeriodSeconds * sampleRate);

    FloatS DigFF    = 1.0 / capturePeriodSeconds;
    FloatS loOffset = -sampleRate / 4.0 + (DigFF / 5);

    if (capSamples % 2) // make sure we dont capture an odd number of samples...crash bad
    {
        ++capSamples;
        if (avgs > 1)
            fprintf(stderr, "ModDemod5GNR::Warning->Capture samples modified to "
                            "avoid odd capture length. Averaging may not function "
                            "properly\n");
    }

    ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, sampleRate, capSamples * 2, 5 * avgs,
                             150e6, DSP_FILTER_LOW_PASS, 200e6, MATH.Abs(loOffset));
}

#if 0 
void NR5GWaveformData::Plot(const StringS &plotIdString)
{

//TODO:: Check if GetBasebandArrays returns error status and abort
    StringS workspaceName = "PRE5GWave-"+ plotIdString;
    char buff[1000];

    FloatS1D iArrays, qArrays, cplxArray;
    FloatS1D spectrum, spectrumShift;
    iArrays = iArray[(*(ActiveSites.Begin()))];
    qArrays = qArray[(*(ActiveSites.Begin()))];
    // m_waveAccess.GetBasebandArrays(waveIdString, iArray, qArray);

    //Build up the spectrum
    MD_MATH.InterleaveComplex(iArrays, qArrays, cplxArray);
    spectrum = MATH.Log(MATH.ComplexPowerFFT(cplxArray)+1e-18)*10;
    MD_MATH.FftShift(spectrum, spectrumShift);
    spectrumShift-=MATH.Max(spectrumShift);

    //Build up an envelope
    FloatS1D envelope, peakVal, averageVal;
    MD_MATH.Envelope(cplxArray, envelope);
    peakVal.Resize   (envelope.GetSize(), SV_CONTENT_LOSE);
    averageVal.Resize(envelope.GetSize(), SV_CONTENT_LOSE);
    peakVal     = MATH.Max(envelope)+1e-18;
    averageVal  = MATH.RMS(envelope)+1e-18;

    peakVal = MATH.Log(peakVal)*20.0;
    averageVal = MATH.Log(averageVal)*20.0;
    envelope = MATH.Log(envelope+1e-18)*20.0;

    FloatS sampleRate = bbSampleRate;  //m_waveAccess.GetBasebandSampleRate(waveIdString);
    FloatS period = bbSamples/sampleRate;  // m_waveAccess.GetBasebandPeriod(waveIdString);
    FloatS ff = 1.0/period;
    UnsignedS numSamples = bbSamples;  //m_waveAccess.GetBasebandSamples(waveIdString);
    FloatS peaktoaverage = bbPeakToAverage; // m_waveAccess.GetBasebandPeakToAverage(waveIdString);

    FloatS obw;
    FloatS1D results;
    MD_MATH.OccupiedBandwidthComplex(cplxArray, sampleRate, sampleRate,99.0, results);
    //   results[0] = obw;
    //   results[1] = centroid_freq;
    //   results[2] = total_power;

    obw = results[0];

#if 0

    /*
     *  Create HTML text for the numerical display
     */
    StringS htmlText;

    htmlText = "<html><head></head><body bgcolor=\"black\"><p>&nbsp;</p>";
    htmlText += "<table border=\"0\" cellspacing=\"2\" cellpadding=\"2\" align=\"left\"><caption>Summary</caption>";

    // Site column text
    htmlText += "<tbody><tr><td>&nbsp;</td><font color=\"yellow\">";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">BB Parameter</td>");
    htmlText += buff;

    htmlText += "</font></tr>";

    //Sample rate
    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Sample Rate (MHz)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>", (sampleRate/1MHz).GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    //Samples
    htmlText += "<tr><td nowrap=\"nowrap\">Samples</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>", numSamples.GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    //Period
    htmlText += "<tr><td nowrap=\"nowrap\">Period (sec)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.9f</td>", period.GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    //FF
    htmlText += "<tr><td nowrap=\"nowrap\">Fourier Freq (Hz)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.6e</td>", ff.GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    //PAR
    htmlText += "<tr><td nowrap=\"nowrap\">PAR (dB)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>", peaktoaverage.GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";

    //OBW
    htmlText += "<tr><td nowrap=\"nowrap\">99% Power (MHz)</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.4f</td>", (obw/1MHz).GetScalarValue());
    htmlText += buff;
    htmlText += "</tr>";



    htmlText += "<tr><td nowrap=\"nowrap\">------------</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">--------</td>" );
    htmlText += buff;
    htmlText += "</tr>";


    UnsignedS param = 1;




   // param = (unsigned)channelBandwidth; //m_waveAccess.GetUnsignedParameter(waveIdString, "Pre5GBandwidth");
 

    StringS nameToReturn = "100MHz";
    std::string parameterString = (std::string)nameToReturn;

    //PRE5G BW
    htmlText += "<tr><td nowrap=\"nowrap\">PRE5G Bandwidth</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%s</td>",parameterString.c_str());
    htmlText += buff;
    htmlText += "</tr>";

    //PRE5G CP Type

    param =(unsigned)cyclicPrefixType;  // m_waveAccess.GetUnsignedParameter(waveIdString, "Pre5GCpType");
    nameToReturn = "NCP";
 

    parameterString = (std::string)nameToReturn;  //CyclicParamToString(param);

    htmlText += "<tr><td nowrap=\"nowrap\">CP Type</td>";
    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%s</td>", parameterString.c_str());
    htmlText += buff;
    htmlText += "</tr>";

    //PRE5G Link Direction

//    param =(unsigned)linkDirection;  //m_waveAccess.GetUnsignedParameter(waveIdString, "Pre5GLinkDirection");
//
//
//    nameToReturn = "Unknown";
//    switch(param)
//    {
//    case(1):
//        nameToReturn = "Uplink";
//        break;
//    case(2):
//        nameToReturn = "Downlink";
//        break;
//    default:
//        nameToReturn = "Unknown";
//        break;
//    }
//
//
//    parameterString = (std::string)nameToReturn;  //DirectionParamToString(param);
//    htmlText += "<tr><td nowrap=\"nowrap\">Direction</td>";
//    snprintf(buff, 1000, "<td nowrap=\"nowrap\">%s</td>", parameterString.c_str());
//    htmlText += buff;
//    htmlText += "</tr>";




    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";
#endif
    // Plot
    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black

    VSAPlotter::PlotConfiguration pconfig = VSAPlotter::PLOT.GetConfigLine();
    pconfig.yaxisconfig.Label = "dBc";
    pconfig.xaxisconfig.Label = "Bin";


    VSAPlotter::PLOT.LockedLine    (workspaceName, "Spectrum",     "spectrum",          spectrumShift,                0,  0, 35, 50, pconfig);

    pconfig.yaxisconfig.Label = "dBc";
    pconfig.xaxisconfig.Label = "Sample";
    VSAPlotter::PLOT.LockedLine    (workspaceName, "Envelope",     "envelope",          envelope,                36,  0, 34, 50, pconfig);
    VSAPlotter::PLOT.LockedLine    (workspaceName, "Envelope",     "peak",          peakVal,                36,  0, 34, 50, pconfig);
    VSAPlotter::PLOT.LockedLine    (workspaceName, "Envelope",     "average",        averageVal,                36,  0, 34, 50, pconfig);

    pconfig.yaxisconfig.Label = "";
    pconfig.xaxisconfig.Label = "Sample";
    VSAPlotter::PLOT.LockedLine    (workspaceName, "I/Q",     "I",            iArray,                          0, 50, 70, 50, pconfig);
    VSAPlotter::PLOT.LockedLine    (workspaceName, "I/Q",     "Q",            qArray,                          0, 50, 70, 50, pconfig);
//    VSAPlotter::PLOT.LockedLine    (workspaceName, "Complex Measured",     "qMeasured",            qArray,                          0, 50, 46, 50);
//    VSAPlotter::PLOT.LockedLine    (workspaceName, "EVM vs Symbol",        "evmVsSymbol",          plotData.evmVsSymbol*100,       47,  0, 23, 33);
//    VSAPlotter::PLOT.LockedLine    (workspaceName, "Mag Error vs Symbol",  "magErrorVsSymbol",     plotData.magErrorVsSymbol,      47, 33, 23, 33);
//    VSAPlotter::PLOT.LockedLine    (workspaceName, "Phase Error vs Symbol","phaseErrorVsSymbol",   plotData.phaseErrorVsSymbol,    47, 66, 23, 34);
//    VSAPlotter::PLOT.LockedHTML    (workspaceName, "Parameters",                                      htmlText,                       71,  0, 28, 100);




}

#endif

// StringS ModDemod5GNR::DirectionParamToString(const unsigned &directionNum)
//{
//    StringS nameToReturn = "Unknown";
//    switch(directionNum)
//    {
//    case(1):
//        nameToReturn = "Uplink";
//        break;
//    case(2):
//        nameToReturn = "Downlink";
//        break;
//    default:
//        nameToReturn = "Unknown";
//        break;
//    }
//    return(nameToReturn);
//}
// StringS ModDemod5GNR::CyclicParamToString(const unsigned &cyclicNum)
//{
//    StringS nameToReturn = "Unknown";
//    switch(cyclicNum)
//    {
//    case(1):
//        nameToReturn = "NCP";
//        break;
//    case(2):
//        nameToReturn = "ECP";
//        break;
//    default:
//        nameToReturn = "Unknown";
//        break;
//    }
//    return(nameToReturn);
//}
// StringS ModDemod5GNR::BandwidthParamToString(const unsigned &bandwidth)
//{
//
//    StringS nameToReturn = "Unknown";
//    switch(bandwidth)
//    {
//    case(1):
//        nameToReturn = "1.4MHz";
//        break;
//    case(2):
//        nameToReturn = "1.6MHz";
//        break;
//    case(3):
//        nameToReturn = "3MHz";
//        break;
//    case(4):
//        nameToReturn = "3.2MHz";
//        break;
//    case(5):
//        nameToReturn = "5MHz";
//        break;
//    case(6):
//        nameToReturn = "10MHz";
//        break;
//    case(8):
//        nameToReturn = "20MHz";
//        break;
//    case(7):
//        nameToReturn = "15MHz";
//        break;
//    default:
//        nameToReturn = "Unknown";
//    }
//
//    return(nameToReturn);
//}
//

void ModDemod5GNR::RegisterRfWaveParameters()
{

    //	NR5G_BANDWIDTH  channelBandwidth;
    //    NR5G_FREQ_RANGE	frequencyRange;
    //    NR5G_NUMEROLOGY	numerology;
    //
    // 	NR5G_PUSCH_MAPPING_TYPE puschMappingType;
    //	NR5G_DMRS_DURATION dmrsDuration;
    //	NR5G_DMRS_TYPEA_POS dmrsPosition;
    //	NR5G_DMRS_CONFIG dmrsConfiguration;
    //	int dmrsAddPos;
    //
    //	bool transformPrecodingEnabled;

    /*Bandwidths
    NR5G_BW_5MHZ, 0
    NR5G_BW_10MHZ, 1
    NR5G_BW_15MHZ, 2
    NR5G_BW_20MHZ, 3
    NR5G_BW_25MHZ, 4
    NR5G_BW_30MHZ, 5
    NR5G_BW_40MHZ, 6
    NR5G_BW_50MHZ,	7
    NR5G_BW_60MHZ, 8
    NR5G_BW_70MHZ,	9
    NR5G_BW_80MHZ, 10
    NR5G_BW_90MHZ, 11
    NR5G_BW_100MHZ, 12
    NR5G_BW_200MHZ, 13
    NR5G_BW_400MHZ 14
    NR5G_BW_35MHZ 15    // Added 2023 for Release 17
    NR5G_BW_45MHZ 16    // Added 2023 for Release 17
    * */

    // RF_CONFIG.AddPropertyTag("NR5GBandwidth", RF_UNSIGNED);
    RF_CONFIG.AddPropertyTag("NR5GChannelBW", RF_UNSIGNED);

    /*FreqRange
            NR5G_FR1, 0
            NR5G_FR2  1
     * */
    // RF_CONFIG.AddPropertyTag("NR5GFreqRange", RF_UNSIGNED);
    RF_CONFIG.AddPropertyTag("NR5GFrequencyRange", RF_UNSIGNED);

    /*Numerologies
    NR5G_15KHZ_SCS, 	0
    NR5G_30KHZ_SCS, 	1
    NR5G_60KHZNCP_SCS, 2
    NR5G_60KHZECP_SCS, 3
    NR5G_120KHZ_SCS, 	4
    NR5G_240KHZ_SCS     5
    * */

    RF_CONFIG.AddPropertyTag("NR5GNumerology", RF_UNSIGNED);

    /*Pusch Mapping
    NR5G_PUSCH_TYPEA,	0
    NR5G_PUSCH_TYPEB	1
    * */

    // RF_CONFIG.AddPropertyTag("NR5GPuschMappingType", RF_UNSIGNED);
    RF_CONFIG.AddPropertyTag("NR5GPuschDmrsCombined", RF_UNSIGNED);

    /*Duration
    NR5G_DMRS_SINGLE_SYMBOL, 0
    NR5G_DMRS_DUAL_SYMBOL     1
    * */

    RF_CONFIG.AddPropertyTag("NR5GDmrsDuration", RF_UNSIGNED);

    /*Position
    NR5G_DMRS_POS2, 	0
    NR5G_DMRS_POS3		1
    */

    // RF_CONFIG.AddPropertyTag("NR5GDmrsPosition", RF_UNSIGNED);//This comes from
    // NR5GPuschDmrsCombined?

    /*
    NR5G_DMRS_CONFIG_TYPE1, 0
    NR5G_DMRS_CONFIG_TYPE2	1
    */

    // RF_CONFIG.AddPropertyTag("NR5GDmrsConfiguration", RF_UNSIGNED);
    RF_CONFIG.AddPropertyTag("NR5GDmrsConfigType", RF_UNSIGNED);

    /* valid values 0-3 */
    RF_CONFIG.AddPropertyTag("NR5GDmrsAdditionalPos", RF_UNSIGNED);

    /* 0 = off, 1 = on */
    RF_CONFIG.AddPropertyTag("NR5GTransformPrecoder", RF_UNSIGNED);
}

void ModDemod5GNR::PlotDemod(const NR5GEvmData &data, const FloatM1D &timeDomain, const FloatS &sampleRate,
                             const StringS &optionalPlotID)
{

    StringS workspaceName;
    char    buff[1000];

    if (optionalPlotID != "")
    {
        workspaceName = optionalPlotID + "5G NR DEMOD";
    }
    else
    {
        workspaceName = "5G NR DEMOD";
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
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.evmRmsPct[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    // Data EVM (rms)
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">DATA RMS EVM (%)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.dataEvmRmsPct[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    // DMRS EVM (rms)
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">DMRS RMS EVM (%)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.dmrsEvmRmsPct[*iter].GetScalarValue());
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

#if 0 
        // Data EVM (rms)
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">DATA RMS EVM Pk (%)</td>";
    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f @ sym %i</td>", data.maxDataEvm[*iter].GetScalarValue(),data.maxDataEvmSymbol[*iter].GetScalarValue() );
        htmlText += buff;
    }
    htmlText += "</tr></font>";
#endif

#if 0
    //IQ offset
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">IQ Offset (dB)</td>";
    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        if(data.iqOffsetdB[*iter] == 999.9)
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
        else
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.iqOffsetdB[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";


    //Gain Imbalance
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">IQ Gain Imbalance (dB)</td>";
    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        if(data.gainImbalancedB[*iter] == 999.9)
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
        else
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.gainImbalancedB[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

          
    //Quadrature Error
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">IQ Quad Error (Deg)</td>";
    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        if(data.quadratureErrorDeg[*iter] == 999.9)
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
        else
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", data.quadratureErrorDeg[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

#endif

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

NR5GWaveformData::NR5GWaveformData()
{

    channelBandwidth = NR5G_BW_100MHZ;
    frequencyRange   = NR5G_FR1;
    numerology       = NR5G_30KHZ_SCS;

    dmrsDuration      = NR5G_DMRS_SINGLE_SYMBOL;
    puschMappingType  = NR5G_PUSCH_TYPEA;
    dmrsPosition      = NR5G_DMRS_POS2;
    dmrsConfiguration = NR5G_DMRS_CONFIG_TYPE1;
    dmrsAddPos        = 1;

    transformPrecodingEnabled = true; ///< Transform precoding enabled = DFT-S-OFDM
}


NR5GWaveformDataPc::NR5GWaveformDataPc()
{

    channelBandwidth = NR5G_BW_100MHZ;
    frequencyRange   = NR5G_FR1;
    numerology       = NR5G_30KHZ_SCS;

    dmrsDuration      = NR5G_DMRS_SINGLE_SYMBOL;
    puschMappingType  = NR5G_PUSCH_TYPEA;
    dmrsPosition      = NR5G_DMRS_POS2;
    dmrsConfiguration = NR5G_DMRS_CONFIG_TYPE1;
    dmrsAddPos        = 1;

    transformPrecodingEnabled = true; ///< Transform precoding enabled = DFT-S-OFDM
}

void NR5GWaveformDataPc::ClearPrecomputeDemodData()
{
    m_demodPrecomputeData.clear();    
}


NR5G_PRECOMPUTE_STATUS NR5GWaveformDataPc::PrecomputeDemodData(const BoolS printErrors)
{

    // TO DO: the following translation of enums from NR5G to NR should be done in specific GetFiles so the code would not be copied PUSCHInternal()
    NR_NUMEROLOGY numerologyDsp = MU_0;
    if ( numerology == NR5G_30KHZ_SCS )
        numerologyDsp = MU_1;
    if ( numerology == NR5G_60KHZNCP_SCS )
        numerologyDsp = MU_2_NCP;
    if ( numerology == NR5G_60KHZECP_SCS )
        numerologyDsp = MU_2_ECP;
    if ( numerology == NR5G_120KHZ_SCS )
        numerologyDsp = MU_3;
    if ( numerology == NR5G_240KHZ_SCS )
        numerologyDsp = MU_4;

    NR_CHANNEL_BW channelBandwidthDsp = CH_BW_100M;
    switch ( channelBandwidth )
    {
    case (NR5G_BW_5MHZ):
        channelBandwidthDsp = CH_BW_5M;
        break;
    case (NR5G_BW_10MHZ):
        channelBandwidthDsp = CH_BW_10M;
        break;
    case (NR5G_BW_15MHZ):
        channelBandwidthDsp = CH_BW_15M;
        break;
    case (NR5G_BW_20MHZ):
        channelBandwidthDsp = CH_BW_20M;
        break;
    case (NR5G_BW_25MHZ):
        channelBandwidthDsp = CH_BW_25M;
        break;
    case (NR5G_BW_30MHZ):
        channelBandwidthDsp = CH_BW_30M;
        break;
    case (NR5G_BW_35MHZ):                   // Added 2023 for Release 17
        channelBandwidthDsp = CH_BW_35M;
        break;
    case (NR5G_BW_40MHZ):
        channelBandwidthDsp = CH_BW_40M;
        break;
    case (NR5G_BW_45MHZ):                   // Added 2023 for Release 17
        channelBandwidthDsp = CH_BW_45M;
        break;
    case (NR5G_BW_50MHZ):
        channelBandwidthDsp = CH_BW_50M;
        break;
    case (NR5G_BW_60MHZ):
        channelBandwidthDsp = CH_BW_60M;
        break;
    case (NR5G_BW_70MHZ):
        channelBandwidthDsp = CH_BW_70M;
        break;
    case (NR5G_BW_80MHZ):
        channelBandwidthDsp = CH_BW_80M;
        break;
    case (NR5G_BW_90MHZ):
        channelBandwidthDsp = CH_BW_90M;
        break;
    case (NR5G_BW_100MHZ):
        channelBandwidthDsp = CH_BW_100M;
        break;
    case (NR5G_BW_200MHZ):
        channelBandwidthDsp = CH_BW_200M;
        break;
    case (NR5G_BW_400MHZ):
        channelBandwidthDsp = CH_BW_400M;
        break;
    default:

        fprintf(stderr, "ModDemod5GNR::PUSCHDemod ::ERROR->Invalid channel "
                        "bandwidth\n");
        break;
    };

    NR_FREQUENCY_RANGE frequencyRangeDsp = FR1;
    if (frequencyRange == NR5G_FR2)
        frequencyRangeDsp = FR2;

    NrConfiguration *nrConfig = new NrConfiguration((double)refSampleRate, refArray.GetSize()/2, numerologyDsp, channelBandwidthDsp, frequencyRangeDsp);
    
    int NumSymbols = nrConfig->GetNumSymbols();
    int NumSymbolsPerSlot = nrConfig->GetNumSymbolsPerSlot();
    int NumSlotBlocks = (int)floor((double)NumSymbols/(double)NumSymbolsPerSlot);

    std::vector< NrSymbolParam > paramsVec;

    nrConfig->GetSymbolParams(paramsVec);  //retrieve all symbol params

    int slotBlockIndex;
    int NumSymbolsPerSlotLocal;
    int StartSymbolLocal;
    int StartIndexRefLocal;
    int StopIndexRefLocal;


    // resize the dataPrecompute
    int numLoadedSites  = LoadedSites.GetNumSites(); 
    m_fftSizePc  = nrConfig->GetFFTSize();

    NumSymbolsPerSlotLocal = nrConfig->GetNumSymbolsPerSlot();
    m_totalNumSymb = NumSymbolsPerSlotLocal*NumSlotBlocks;
    m_demodPrecomputeData.resize(numLoadedSites);
    for(size_t s = 0;s<numLoadedSites;++s)
    {
        m_demodPrecomputeData[s].resize(m_totalNumSymb * m_fftSizePc);
    }


    // for one site we precompute the FFT of the reference array
        for( int slotBlockIndex = 0; slotBlockIndex<NumSlotBlocks; ++slotBlockIndex )
        {
            NumSymbolsPerSlotLocal = nrConfig->GetNumSymbolsPerSlot();
            StartSymbolLocal = slotBlockIndex * NumSymbolsPerSlotLocal;

        
            StartIndexRefLocal  = 0;
            StopIndexRefLocal   = 0; 
            
            // processing one slot block at a time
            for ( int k = 0; k<NumSymbolsPerSlotLocal; ++k )
            {

                StartIndexRefLocal   = 2*paramsVec[StartSymbolLocal+k].GetDataStartIndex();
                StopIndexRefLocal    = StartIndexRefLocal + m_fftSizePc*2-1;

                FloatM1D fft = MATH.ComplexFFT(refArray.Slice(StartIndexRefLocal, StopIndexRefLocal));
                
                for( size_t w = 0; w<fft.GetSize(); w=w+2 )
                {
                    m_demodPrecomputeData[0][(slotBlockIndex*NumSymbolsPerSlotLocal+k)*m_fftSizePc + w/2]= std::complex<double>(fft[*ActiveSites.Begin()][w], fft[*ActiveSites.Begin()][w+1]);
                }
            }   // end for (int k = 0; ....)
        } // end for (int slotBlocIndex .... )
        
//     if(debugging) printf("Precomputing waveform data!\n");
//    VSAPlotter::PLOT.BasicLine("Data Prec ", "one site the rest 0", "abc", m_demodPrecomputeData[0]);

    // add the precomputed fft of the reference for all the sites 
    for(size_t s = 1;s<numLoadedSites;++s)
    {
        for(size_t i = 0; i<m_demodPrecomputeData[0].size(); ++i)
       {
            m_demodPrecomputeData[s][i]   = m_demodPrecomputeData[0][i];
       }
//       VSAPlotter::PLOT.BasicLine("Data Again ", "all sites", CONV.IntToString(s), m_demodPrecomputeData[s]);
    }

    delete nrConfig;
    return (NR5G_PC_OK);
    
}

int NR5GWaveformData::LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath)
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

    channelBandwidth = NR5G_BW_100MHZ;
    unsigned value;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GChannelBW"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GChannelBW", value);
        channelBandwidth = (NR5GBandwidth)value;
    }

    frequencyRange = NR5G_FR1;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GFrequencyRange"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GFrequencyRange", value);
        frequencyRange = (NR5G_FREQ_RANGE)value;
    }
    numerology = NR5G_30KHZ_SCS;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GNumerology"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GNumerology", value);
        numerology = (NR5G_NUMEROLOGY)value;
    }

    puschMappingType = NR5G_PUSCH_TYPEA;
    dmrsPosition     = NR5G_DMRS_POS2;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GPuschDmrsCombined"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GPuschDmrsCombined", value);

        if (value == 0) // PUSCH_DMRS_TYPEA2
        {
            puschMappingType = NR5G_PUSCH_TYPEA;
            dmrsPosition     = NR5G_DMRS_POS2;
        }
        if (value == 1) // PUSCH_DMRS_TYPEA3
        {
            puschMappingType = NR5G_PUSCH_TYPEA;
            dmrsPosition     = NR5G_DMRS_POS3;
        }
        if (value == 2) // PUSCH_DMRS_TYPEB
        {
            puschMappingType = NR5G_PUSCH_TYPEB;
            dmrsPosition     = NR5G_DMRS_POS2;
        }
    }

    dmrsDuration = NR5G_DMRS_SINGLE_SYMBOL;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GDmrsDuration"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GDmrsDuration", value);
        dmrsDuration = (NR5G_DMRS_DURATION)value;
    }

    dmrsConfiguration = NR5G_DMRS_CONFIG_TYPE1;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GDmrsConfigType"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GDmrsConfigType", value);
        dmrsConfiguration = (NR5G_DMRS_CONFIG)value;
    }

    dmrsAddPos = 0;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GDmrsAdditionalPos"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GDmrsAdditionalPos", value);
        dmrsAddPos = value;
    }

    transformPrecodingEnabled = true;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GTransformPrecoder"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GTransformPrecoder", value);
        transformPrecodingEnabled = value;
    }

    bbMarkerSample = m_waveReader.GetBasebandMarkerLocation(waveIdString);

    return (ret);
}

int NR5GWaveformDataPc::LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath, const BoolS &preComputeDemodData)
{

    // LoadFromFile(waveIdString, waveformFilePath);
    // your code here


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

    channelBandwidth = NR5G_BW_100MHZ;
    unsigned value;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GChannelBW"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GChannelBW", value);
        channelBandwidth = (NR5GBandwidth)value;
    }

    frequencyRange = NR5G_FR1;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GFrequencyRange"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GFrequencyRange", value);
        frequencyRange = (NR5G_FREQ_RANGE)value;
    }
    numerology = NR5G_30KHZ_SCS;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GNumerology"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GNumerology", value);
        numerology = (NR5G_NUMEROLOGY)value;
    }

    puschMappingType = NR5G_PUSCH_TYPEA;
    dmrsPosition     = NR5G_DMRS_POS2;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GPuschDmrsCombined"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GPuschDmrsCombined", value);

        if (value == 0) // PUSCH_DMRS_TYPEA2
        {
            puschMappingType = NR5G_PUSCH_TYPEA;
            dmrsPosition     = NR5G_DMRS_POS2;
        }
        if (value == 1) // PUSCH_DMRS_TYPEA3
        {
            puschMappingType = NR5G_PUSCH_TYPEA;
            dmrsPosition     = NR5G_DMRS_POS3;
        }
        if (value == 2) // PUSCH_DMRS_TYPEB
        {
            puschMappingType = NR5G_PUSCH_TYPEB;
            dmrsPosition     = NR5G_DMRS_POS2;
        }
    }

    dmrsDuration = NR5G_DMRS_SINGLE_SYMBOL;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GDmrsDuration"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GDmrsDuration", value);
        dmrsDuration = (NR5G_DMRS_DURATION)value;
    }

    dmrsConfiguration = NR5G_DMRS_CONFIG_TYPE1;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GDmrsConfigType"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GDmrsConfigType", value);
        dmrsConfiguration = (NR5G_DMRS_CONFIG)value;
    }

    dmrsAddPos = 0;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GDmrsAdditionalPos"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GDmrsAdditionalPos", value);
        dmrsAddPos = value;
    }

    transformPrecodingEnabled = true;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "NR5GTransformPrecoder"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "NR5GTransformPrecoder", value);
        transformPrecodingEnabled = value;
    }

    bbMarkerSample = m_waveReader.GetBasebandMarkerLocation(waveIdString);

    if(preComputeDemodData)
    {
        PrecomputeDemodData(true);
    }else
    {
        ClearPrecomputeDemodData();
    }

    return (ret);
}


int NR5GWaveformDataPc::LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath)
{

    return ( LoadFromFile(waveIdString, waveformFilePath, false) );

}


FloatS ModDemod5GNR::GetChannelBandwidth(const NR5GBandwidth &bandwidth)
{

    FloatS cbw = 0.0;
    switch (bandwidth)
    {

    case NR5G_BW_5MHZ:
        cbw = 5e6;
        break;
    case NR5G_BW_10MHZ:

        cbw = 10e6;
        break;
    case NR5G_BW_15MHZ:

        cbw = 15e6;
        break;
    case NR5G_BW_20MHZ:

        cbw = 20e6;
        break;
    case NR5G_BW_25MHZ:

        cbw = 25e6;
        break;
    case NR5G_BW_30MHZ:

        cbw = 30e6;
        break;
    case NR5G_BW_35MHZ:         // Added 2023 for Release 17

        cbw = 35e6;
        break;
    case NR5G_BW_40MHZ:

        cbw = 40e6;
        break;
    case NR5G_BW_45MHZ:         // Added 2023 for Release 17

        cbw = 45e6;
        break;
    case NR5G_BW_50MHZ:
      
        cbw = 50e6;
        break;
    case NR5G_BW_60MHZ:

        cbw = 60e6;
        break;
    case NR5G_BW_70MHZ:         // Enabled 2023 for Release 17

        cbw = 70e6;
        break;
    case NR5G_BW_80MHZ:

        cbw = 80e6;
        break;
    case NR5G_BW_90MHZ:

        cbw = 90e6;
        break;
    case NR5G_BW_100MHZ:
    
        cbw = 100e6;
        break;
    case NR5G_BW_200MHZ:
             cbw = 200e6;
      
        break;
    case NR5G_BW_400MHZ:
        
            cbw = 400e6;
        
        break;
    default:
        fprintf(stderr, "NR5G::ERROR::Unknown 5G Bandwidth Parameter\n");
    }


    return(cbw);



}

FloatS ModDemod5GNR::GetIntegrationBandwidth(const NR5GBandwidth &bandwidth,  const NR5GFreqRange &freqRange)
{
    FloatS cbw = 0.0;
    
//                NR5G_BW_5MHZ, 
//            NR5G_BW_10MHZ, 
//            NR5G_BW_15MHZ, 
//            NR5G_BW_20MHZ, 
//            NR5G_BW_25MHZ, 
//            NR5G_BW_30MHZ, 
//            NR5G_BW_40MHZ, 
//            NR5G_BW_50MHZ,
//            NR5G_BW_60MHZ, 
//            NR5G_BW_70MHZ,
//            NR5G_BW_80MHZ, 
//            NR5G_BW_90MHZ, 
//            NR5G_BW_100MHZ,
//            NR5G_BW_200MHZ, 
//            NR5G_BW_400MHZ,
//            NR5G_BW_35MHZ,        // Added 2023 for Release 17
//            NR5G_BW_45MHZ         // Added 2023 for Release 17

// In most cases bellow integration BW is: # RB x 12 x 15 x 2^(miu) + SCS
// For example: for 60 MHz BW, with miu = 1 (SCS = 30kHz) and 162 RB : 162 x 12 x 15 x 2 + 30kHz = 58320 + 30 = 58350kHz

     switch (bandwidth)
    {

    case NR5G_BW_5MHZ:
        cbw = 4.515e6;
        break;
    case NR5G_BW_10MHZ:

        cbw = 9.375e6;
        break;
    case NR5G_BW_15MHZ:

        cbw = 14.235e6;
        break;
    case NR5G_BW_20MHZ:

        cbw = 19.095e6;
        break;
    case NR5G_BW_25MHZ:

        cbw = 23.955e6;
        break;
    case NR5G_BW_30MHZ:

        cbw = 28.815e6;
        break;
    case NR5G_BW_35MHZ:     // Added May 2023 for Release 17

        cbw = 33.855e6;
        break;
    case NR5G_BW_40MHZ:

        cbw = 38.895e6;
        break;
    case NR5G_BW_45MHZ:     // Added May 2023 for Release 17
        
        cbw = 43.575e6;
        break;
    case NR5G_BW_50MHZ:
        if(freqRange == NR5G_FR1)
            cbw = 48.615e6;
        else
            cbw = 47.52e6;
        break;
    case NR5G_BW_60MHZ:

        cbw = 58.35e6;
        break;
    case NR5G_BW_70MHZ:     // Enabled May 2023 for Release 17

        cbw = 68.07e6;
        break;
    case NR5G_BW_80MHZ:

        cbw = 78.15e6;
        break;
    case NR5G_BW_90MHZ:

        cbw = 88.23e6;
        break;
    case NR5G_BW_100MHZ:
        if(freqRange == NR5G_FR1)
            cbw = 98.31e6;
        else
            cbw = 95.04e6;
        break;
    case NR5G_BW_200MHZ:
        if(freqRange == NR5G_FR2)
            cbw = 190.08e6;
        else
            fprintf(stderr, "NR5G::ERROR::Bandwidth Not Supported in FR1\n");

        break;
    case NR5G_BW_400MHZ:
        if(freqRange == NR5G_FR2)
            cbw = 380.16e6;
        else
            fprintf(stderr, "NR5G::ERROR::Bandwidth Not Supported in FR1\n");

        break;
    default:
        fprintf(stderr, "NR5G::ERROR::Unknown 5G Bandwidth Parameter\n");
    }


    return(cbw);
}




    }; // namespace APPS
};     // namespace UTL         
