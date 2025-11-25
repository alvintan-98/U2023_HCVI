

#include "UTL_ModDemodDot11AX.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "RfConfiguration.h"
#include "UTL_ModDemodLib.h"

#include <stdio.h>
#include <vector>

#include "Dot11axDemodDsp.h"
#include "FftwImpl.h"
#include "ModDemodCalcRunner.h"

#include "UTL_ModDemodChannelizer.h"

#include "Dot11axFrameConfig.h"



/*
 *  Internal class used to hold debug arrays for plotting
 */
namespace UTL {
    namespace APPS {
        class AxPlotData
        {
          public:
            AxPlotData(){};
            ~AxPlotData(){};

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
    }; // namespace APPS
};     // namespace UTL

using namespace std;

namespace UTL {
    namespace APPS {

Dot11axDemodOptions::Dot11axDemodOptions()
{

    enablePilotPhaseTracking     = true;
    enablePilotMagnitudeTracking = false;

    equalizerTraining   = LONG_TRAINING_ONLY;
    synchronizationMode = DOT11_FREE_RUN;

    dbg = 0;
    
 }

ModDemodDot11AX::ModDemodDot11AX() { RegisterRfWaveParameters(); }

ModDemodDot11AX::~ModDemodDot11AX() {}

void ModDemodDot11AX::EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel,
                                      const FloatS &measureFrequency, const FloatS &capturePeriod,
                                      const DOT11AX_SIGNAL_BANDWIDTH chanBandwidth, const UnsignedS &averages,
                                      RfTriggerSource &trigger)
{

    FloatS AwgPeriod = capturePeriod;
    FloatS AwgFF     = 1 / AwgPeriod;

    SamplingParametersS params;

    FloatS period = AwgPeriod * averages * 1.5;

    if (GetHardwareType() = RF_TYPE_32_HB)
    {

        FloatS DigFF      = AwgFF;
        FloatS sampleRate = 100e6;
        FloatS loOffset   = -150e6;
        switch (chanBandwidth)
        {

        case (BW_20):
            sampleRate = 25e6;
            break;
        case (BW_40):
            sampleRate = 50e6;
            break;
        case (BW_80):
            sampleRate = 100e6;
            break;
        default:
            fprintf(stderr, "ModDemodDOt11AX::EvmMeasureSetup->ERROR: Channel "
                            "Bandwidth not supported by this API. Manual instrument "
                            "setup is required.\n");
            break;
        };

        IntS numSamples = (int)MATH.Round(sampleRate / DigFF);

        SetMeasureRangingMode(RF_RANGE_HIGH_SNR);

        MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, sampleRate, numSamples, averages, 150e6,
                     DSP_FILTER_BANDPASS, 200e6, MATH.Abs(loOffset), trigger);
    }
    else
    {
        fprintf(stderr, "ModDemodDot11AX::EvmMeasureSetup->ERROR: RF Instrument "
                        "not supported.\n");

        return;
    }
}

IntS ModDemodDot11AX::OfdmDemod(FloatM1D &measArray, Dot11AxWaveformData &waveData, const FloatS sampleRate,
                                Dot11axDemodOptions &demodOptions, OfdmEvmData &evmResults, const BoolS &enablePlots,
                                const StringS &plotTag)
{
    Profiler p(__PRETTY_FUNCTION__);
    Dot11axDemodConfiguration config;
    // config.dataCyclicPrefixLength= waveData.cyclicPrefix;
    // config.heLtfLength = waveData.heLtfLength;
    // config.ppduFormat = waveData.ppduFormat;
    // config.signalBandwidth=waveData.signalBandwidth; 

    config.ConfigureFromWaveform(waveData);
    
    std::vector< std::vector<double> > voidarray;

    // If the sample rate of the input signal does not match the reference sample
    // rate...resample it
    // Not soo good for test time, but at least the calculation will run
    if (waveData.refSampleRate != sampleRate)
    {
        Channelizer chan(sampleRate, true);
        chan.AddChannel(0.0, sampleRate, waveData.refSampleRate);
        chan.Channelize(measArray);

        FloatM1D newTimeDOmain;
        chan.RetrieveTimeDomain(0, newTimeDOmain);
        return (OfdmDemodInternal(newTimeDOmain, waveData.refArray,voidarray ,voidarray, waveData.refSampleRate, config, demodOptions, evmResults,
                          enablePlots, plotTag));
    }

    return (
        OfdmDemodInternal(measArray, waveData.refArray,voidarray,voidarray, sampleRate, config, demodOptions, evmResults, enablePlots, plotTag));
}
IntS ModDemodDot11AX::OfdmDemod(FloatM1D &measArray, Dot11AxWaveformDataPc &waveData, const FloatS sampleRate,
                                Dot11axDemodOptions &demodOptions, OfdmEvmData &evmResults, const BoolS &enablePlots,
                                const StringS &plotTag)
{
    Profiler p(__PRETTY_FUNCTION__);
    Dot11axDemodConfiguration config;
    // config.dataCyclicPrefixLength= waveData.cyclicPrefix;
    // config.heLtfLength = waveData.heLtfLength;
    // config.ppduFormat = waveData.ppduFormat;
    // config.signalBandwidth=waveData.signalBandwidth; 

    config.ConfigureFromWaveform(waveData);
 
    // If the sample rate of the input signal does not match the reference sample
    // rate...resample it
    // Not soo good for test time, but at least the calculation will run
    if (waveData.refSampleRate != sampleRate)
    {
        Channelizer chan(sampleRate, true);
        chan.AddChannel(0.0, sampleRate, waveData.refSampleRate);
        chan.Channelize(measArray);

        FloatM1D newTimeDOmain;
        chan.RetrieveTimeDomain(0, newTimeDOmain);
        return (OfdmDemodInternal(newTimeDOmain, waveData.refArray,waveData.demodPrecomputeData ,waveData.demodPrecomputeData2, waveData.refSampleRate, config, demodOptions, evmResults,
                          enablePlots, plotTag));
    }

    return (
        OfdmDemodInternal(measArray, waveData.refArray,waveData.demodPrecomputeData,waveData.demodPrecomputeData2, sampleRate, config, demodOptions, evmResults, enablePlots, plotTag));
}

//Siteless Ofdm Calc requested by qorvo
IntS ModDemodDot11AX::OfdmDemod ( FloatS1D measArray, FloatS1D refArray, const FloatS sampleRate, const Dot11axDemodConfiguration demodConfig, const Dot11axDemodOptions demodOptions, FloatS1D &evmResults)
{
    Profiler p(__PRETTY_FUNCTION__);
    IntS sts = 0;
    if (measArray.GetSize() < refArray.GetSize())
    {
        fprintf(stderr, "Dot11OfdmEVM:: ERROR Size of measArray should not be "
                        "smaller than the size of refArray!\n");
        return (-1);
    }

    demodCalcDataStruct calcdata;
    wFft                dot11Fft;
    
    
    size_t msr_sz = measArray.GetSize();
    size_t ref_sz = refArray.GetSize();

    double *msr_ary = NULL; 
    double *ref_ary = NULL;
    double *not_needed = NULL;

    if (msr_sz)
         measArray.GetPointers(msr_ary, not_needed);

    if (ref_sz)
         refArray.GetPointers(ref_ary, not_needed);
         
    bool enableSampleClockCompensation = demodOptions.dbg&DOT11AX_DB_SAMPLE_CLK_COMP;

    const double *msr_aryConst = &msr_ary[0]; // double *const msr_aryConst = &msr_ary[0];
    const double *ref_aryConst = &ref_ary[0]; // double *const ref_aryConst = &ref_ary[0];
    const double *ref_cache_aryConst = NULL;  // double *const ref_cache_aryConst = NULL;
    
    Dot11axDemodulator  Demodulator(&dot11Fft);

    Demodulator.SetParams(  msr_aryConst,
                            msr_sz, 
                            ref_aryConst,
                            ref_sz,
                            ref_cache_aryConst, 
                            demodOptions.enablePilotPhaseTracking,
                            demodOptions.enablePilotMagnitudeTracking, 
                            enableSampleClockCompensation, 
                            sampleRate,
                            demodOptions.equalizerTraining, 
                            demodOptions.synchronizationMode, 
                            0,
                            demodOptions.dbg); //, const_ary, const_sz);
    Demodulator.SetFrameParams(demodConfig.signalBandwidth, demodConfig.ppduFormat,
                                               demodConfig.dataCyclicPrefixLength, demodConfig.heLtfLength);
    Demodulator.SetSaveConstellation(false);
 
   
    sts = Demodulator.RunCalc();
 
   
    if(evmResults.GetSize()<5)
        evmResults.Resize(5, SV_CONTENT_LOSE);
    
     evmResults[0]   = Demodulator.GetEvmResult();
     evmResults[1]   = Demodulator.GetEvmResult(true);

     evmResults[2]   = Demodulator.GetPeakSymbolEvm();
     evmResults[3]   = Demodulator.GetPeakSymbolEvm(true);
     evmResults[4]   = Demodulator.GetPeakEvmSymbol();

       


    return(sts);
}                 
       
/*
 * Calculate EVM With Data analysis display
 */
IntS ModDemodDot11AX::OfdmDemod(FloatM1D &measArray, FloatM1D &refArray, const FloatS sampleRate,
                                Dot11axDemodConfiguration &demodConfig, Dot11axDemodOptions &demodOptions,
                                OfdmEvmData &evmResults, const BoolS &enablePlots, const StringS &plotTag)
{
    std::vector< std::vector<double> > voidarray;
    return(OfdmDemodInternal( measArray,  refArray,  voidarray,  voidarray, sampleRate,
                                demodConfig, demodOptions,
                                evmResults, enablePlots, plotTag));
}



IntS ModDemodDot11AX::OfdmDemodInternal(FloatM1D &measArray, FloatM1D &refArray, std::vector< std::vector<double> >&refSymArray, std::vector< std::vector<double> > &refArrayVector, const FloatS sampleRate,
                                Dot11axDemodConfiguration &demodConfig, Dot11axDemodOptions &demodOptions,
                                OfdmEvmData &evmResults, const BoolS &enablePlots, const StringS &plotTag)
{
    Profiler p(__PRETTY_FUNCTION__);

 
    void *lib_function = NULL;
    int   NumSites     = ActiveSites.GetNumSites(); 

    if (measArray.GetSize() < refArray.GetSize())
    {
        fprintf(stderr, "Dot11OfdmEVM:: ERROR Size of measArray should not be "
                        "smaller than the size of refArray!\n");
        return (-1);
    }
    
    if(refSymArray.size()>0 && refSymArray.size()<refArray.GetSize())
    {
    
        fprintf(stderr, "Dot11OfdmEvm:: ERROR Size of refSymArray should not be smaller than the size of refArray!\n");
        return(-1);
    }

    bool useRefVector = false;
    if(refArrayVector.size())
    {
        if(refArrayVector[0].size()==refArray.GetSize())  //JPK
        {
            useRefVector = true;
        }
    }
  
    // vector<dot11_data_struct> dot11_data;
    vector<pthread_t>      demod_thread;
    vector<pthread_attr_t> demod_thread_attrib;
 
    std::vector<demodCalcDataStruct> calcdata;
    std::vector<Dot11axDemodulator>  Demodulators;
    std::vector<wFft>                dot11Ffts(NumSites, wFft());

    Demodulators.reserve(NumSites);
    
    AxPlotData plotData;

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;

    UnsignedS sizeToUse;

   

    double *not_needed = NULL;

    calcdata.resize(NumSites);
    // dot11_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;

    int     msr_sz, ref_sz;    //, const_sz;
    double *msr_ary;
    double *ref_ary; //, *const_ary;
    double *ref_cache_ary = NULL;
    
        
 
    msr_sz = measArray.GetSize();
    ref_sz = refArray.GetSize();
    
    int ref_cache_sz =  0;  
    

    if(refSymArray.size())
    {
        ref_cache_sz = refSymArray.size();
    }
    

    ////// Thread load-balancing per site //////
    std::vector<int> numThreadsPerSiteVecS;
    int totalNumThreads = 0;   
    int numThreadsPerSite = 0;
    int tempSplitThreadThreshold = 0;

    totalNumThreads = int(ModDemodLib::GetNumProcessors());

    //// Note: Defaults to one thread per site for any RF Subsystem released before RedDragon, 
    //// assuming enum list in UTL_ModDemodHardware.h is updated in chronological order.
    if((mode == MODE_SERIAL) || (totalNumThreads <= NumSites) || (GetHardwareType() < 6) )
    {
        numThreadsPerSiteVecS.resize(NumSites, 1); //one thread per site
    }
    else //(totalNumThreads > NumSites)
    {   
        
        if(mode == MODE_PARALLEL)
        {
            numThreadsPerSite = (totalNumThreads/NumSites); //Dynamic mode, uses ActiveSites
        
            if(totalNumThreads % NumSites == 0)
            {
                numThreadsPerSiteVecS.resize(NumSites, numThreadsPerSite); //ideal case
            }
            else //fair split
            {
                tempSplitThreadThreshold = (NumSites - (totalNumThreads % NumSites));

                for(int i=0; i<NumSites; i++)
                {
                    if(i >= tempSplitThreadThreshold)
                    {
                        numThreadsPerSiteVecS.emplace_back((numThreadsPerSite + 1));
                    }
                    else
                    {
                        numThreadsPerSiteVecS.emplace_back(numThreadsPerSite);
                    }
                }
            }
            
        }
        else if(mode == MODE_PARALLEL_STATIC)
        { 
            numThreadsPerSite = (totalNumThreads/LoadedSites.GetNumSites()); //Static mode, uses LoadedSites
            numThreadsPerSiteVecS.resize(NumSites, numThreadsPerSite);
        }
        
        for(int i=0; i<(int)NumSites; i++)
        {
            if(numThreadsPerSiteVecS[i] < 1) //guarantees each site will be assigned at least one thread
                numThreadsPerSiteVecS[i] = 1;
        }
    }

    
    //////////////////////////////////////////


    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
 
//JPK: What if no active sites       
        int sidx = (*siterator)-1;
        
        
 

        msr_ary = NULL;
        ref_ary = NULL;
        ref_cache_ary = NULL;


        if (msr_sz )
            measArray[*siterator].GetPointers(msr_ary, not_needed);
                
        if (ref_sz)
        {
            if(useRefVector) ref_ary=&refArrayVector[sidx][0];
            else
                refArray[*siterator].GetPointers(ref_ary, not_needed);
            
        }  
      
        if(ref_cache_sz)
            ref_cache_ary = &refSymArray[sidx][0];
 
        bool enableSampleClockCompensation = demodOptions.dbg&DOT11AX_DB_SAMPLE_CLK_COMP;
        // Demodulators[sitecount].SetParams(msr_ary,  msr_sz, ref_ary, ref_sz,
        // CHAN_TYPE, PILOT_TRACK, ifFreq, sampleRate, EQ_TRAIN,TRIGGER);  //,
        // const_ary, const_sz);
        // 
        
        
        const double *msr_aryConst = &msr_ary[0];
        const double *ref_aryConst = &ref_ary[0];
        const double *ref_cache_aryConst = ref_cache_ary;

        Demodulators.push_back(Dot11axDemodulator(&dot11Ffts[sitecount])); // see reserve above


        Demodulators[sitecount].SetParams(  msr_aryConst,
                                            msr_sz, 
                                            ref_aryConst,
                                            ref_sz,
                                            ref_cache_aryConst, 
                                            demodOptions.enablePilotPhaseTracking,
                                            demodOptions.enablePilotMagnitudeTracking,
                                            enableSampleClockCompensation, 
                                            sampleRate,
                                            demodOptions.equalizerTraining, 
                                            demodOptions.synchronizationMode, 
                                            sitecount,
                                            demodOptions.dbg, 
                                            numThreadsPerSiteVecS[sitecount] //numThreadsPerSiteVecS[sidx]
                                        );
        Demodulators[sitecount].SetFrameParams(demodConfig.signalBandwidth, demodConfig.ppduFormat,
                                               demodConfig.dataCyclicPrefixLength, demodConfig.heLtfLength);
        Demodulators[sitecount].SetSaveConstellation(enablePlots || evmResults.enableConstellation);
        Demodulators[sitecount].SetRefSymbolData(ref_cache_aryConst, ref_cache_sz);
        
  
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
            Demodulators[sitecount].RunCalc();
        }
 
     }

 
    
 

    int maxConstSize      = 0;
    int maxSymbolSize     = 0;
    int maxTimeDomainSize = 0;
    int maxNumTones       = 0;

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
    
 
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);
 
        evmResults.evm[*siterator]   = Demodulators[sitecount].GetEvmResult();
        evmResults.evmdB[*siterator] = Demodulators[sitecount].GetEvmResult(true);

        evmResults.peakSymbolEvm[*siterator]         = Demodulators[sitecount].GetPeakSymbolEvm();
        evmResults.peakSymbolEvmdB[*siterator]       = Demodulators[sitecount].GetPeakSymbolEvm(true);
        evmResults.peakSymbolEvmLocation[*siterator] = Demodulators[sitecount].GetPeakEvmSymbol();

        if (Demodulators[sitecount].GetConstellationSize() > maxConstSize)
            maxConstSize = Demodulators[sitecount].GetConstellationSize();

        if (enablePlots || evmResults.enableEvmVsSymbol)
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

    if (evmResults.enableEvmVsSymbol)
    {
        evmResults.evmVsSymbol.Resize(maxSymbolSize, SV_CONTENT_LOSE);
    }
    if (evmResults.enableConstellation)
    {
        evmResults.constellation.Resize(maxConstSize, SV_CONTENT_LOSE);
    }

    double *cnst;
    double *blah;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (evmResults.enableConstellation)
        {
            evmResults.constellation[*siterator].GetPointers(cnst, blah);
            Demodulators[sitecount].CopyConstellationMsr(cnst, maxConstSize);
        }
        if (evmResults.enableEvmVsSymbol)
        {
            evmResults.evmVsSymbol[*siterator].GetPointers(cnst, blah);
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

            //                plotData.numSd[*siterator]      =
            //                Demodulators[sitecount].GetNumSd();
            plotData.syncLoc[*siterator] = Demodulators[sitecount].GetSyncSampleLocation();
        }
    }
 
    if (enablePlots)
    {
        plotData.constellationMeasured = evmResults.constellation;
        plotData.evmRmsPct             = evmResults.evm;
        plotData.evmRmsDb              = evmResults.evmdB;

        plotData.evmRmsPeakPct = evmResults.peakSymbolEvm;
        plotData.evmRmsPeakDb  = evmResults.peakSymbolEvmdB;

        Plot(plotData, plotTag);
    }
    
 
 
    return (0);
}



/*
 *  INTERNAL USE - Plotting function called by the EVM method
 */
void ModDemodDot11AX::Plot(const AxPlotData &plotData, const StringS &optionalPlotID)
{
    StringS workspaceName;
    char    buff[1000];

    if (optionalPlotID != "")
    {
        workspaceName = optionalPlotID + "802.11ax DEMOD";
    }
    else
    {
        workspaceName = "802.11ax DEMOD";
    }

    FloatM1D envelope((plotData.CplxMeasured.GetSize()) / 2);
    if(plotData.CplxMeasured.GetSize() > 0)
    {
        MD_MATH.Envelope(plotData.CplxMeasured, envelope);
        envelope += 1e-19;
        envelope = MATH.Log(envelope) * 20.0;
    }

    FloatM1D freqdomain((plotData.CplxMeasured.GetSize()) / 2);
    FloatM1D freqdomainshift((plotData.CplxMeasured.GetSize()) / 2);
    if(plotData.CplxMeasured.GetSize() > 0)
    {
        freqdomain = MATH.ComplexPowerFFT(plotData.CplxMeasured) + 1e-19;
        freqdomain = MATH.Log(freqdomain) * 10.0;
        freqdomain -= MATH.Max(freqdomain);
        MD_MATH.FftShift(freqdomain, freqdomainshift);
    }

    UnsignedS numsymbols = plotData.evmVsSymbol.GetSize();
    FloatM1D  rmsEvmLine(numsymbols, plotData.evmRmsPct);

    //  VSAPlotter::PLOT.BasicLine("testering", "hfcfft", "hfcfft",
    //  plotData.hfCfft);

    FloatM1D phaze;
    FloatM1D mag;
    FloatM1D ramp;
    FloatM1D hf;

    if(plotData.hfCfft.GetSize() > 0) 
    {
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
    }

    // VSAPlotter::PLOT.BasicLine(workspaceName, "phases", "hfcfftd", phaze);
    // VSAPlotter::PLOT.BasicLine("testering", "mag", "hfcfft",
    // 20.0*MATH.Log(mag+1e-19));

#if 1
    FloatM1D ccdfCurve;
    FloatM1D i, q;
    if(plotData.CplxMeasured.GetSize() > 0)
    {   MD_MATH.DeInterleaveComplex(plotData.CplxMeasured, i, q);
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            FloatS1D is = i[*iter];
            FloatS1D qs = q[*iter];
            FloatS1D curv;
            MD_MATH.CcdfCurve(is, qs, curv);
            ccdfCurve.Resize(curv.GetSize());
            ccdfCurve[*iter] = curv;
        }
    }
    ccdfCurve.Resize(ccdfCurve.GetSize() - 2);
    VSAPlotter::PlotConfiguration pconfigccdf = VSAPlotter::PLOT.GetConfigLine();
    pconfigccdf.dataconfig.Type               = PAIRS_LINE_PLOT;
    pconfigccdf.yaxisconfig.DisplayAsLog      = true;
    VSAPlotter::PLOT.Basic(workspaceName + "-CCDF", "ccdf", "measured", ccdfCurve, pconfigccdf);

    if(plotData.CplxIdeal.GetSize() > 0)
    {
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

void ModDemodDot11AX::RegisterRfWaveParameters()
{

    /*
        HE_LTF_LENGTH heLtfLength;
        CYCLIC_PREFIX_INTERVAL dataCyclicPrefixLength;

        PPDU_FORMAT ppduFormat;
        SIGNAL_BANDWIDTH signalBandwidth;



    enum CYCLIC_PREFIX_INTERVAL{CP_1_16TH, CP_1_8TH, CP_1_4TH};

    enum PPDU_FORMAT{NON_HT, HT_MM, HT_GF, VHT, HE_SU, HE_MU, HE_EXT_SU, HE_TRIG};
    enum SIGNAL_BANDWIDTH{BW_20, BW_40, BW_80, BW_160};
    enum HE_LTF_LENGTH{HE_LTF_1X, HE_LTF_2X, HE_LTF_4X};

    Dot11AxPpduFormat
        0 = ???
        1 = legacy
        2 = HT_MM
        3 = HT_GF
        4 = VHT
        5 = HE_SU
        6 = HE_MU
        7 = HE_EXT_SU
        8 = HE_TRIG

    Dot11AxSignalBandwidth
        0 = ???
        1 = 20
        2 = 40
        3 = 80
        4 = 160

    Dot11AxCyclicPrefix
        0 = ???
        1 = 1/16th
        2 = 1/8th
        3 = 1/4th

    Dot11AxHeLtfLength
        0 = ???
        1 = 1x
        2 = 2x
        3 = 4x

    */

    RF_CONFIG.AddPropertyTag("Dot11AxPpduFormat", RF_UNSIGNED);
    RF_CONFIG.AddPropertyTag("Dot11AxSignalBandwidth", RF_UNSIGNED);
    RF_CONFIG.AddPropertyTag("Dot11AxCyclicPrefix", RF_UNSIGNED);
    RF_CONFIG.AddPropertyTag("Dot11AxHeLtfLength", RF_UNSIGNED);
}


/////////////////////////////////////////////////////////
// Waveform
//////////////////////////////////////////////////////////
Dot11AxWaveformData::Dot11AxWaveformData()
{

}

Dot11AxWaveformDataPc::Dot11AxWaveformDataPc()
{

}


DOT11AX_PRECOMPUTE_STATUS Dot11AxWaveformDataPc::PrecomputeDemodData(const BoolS printErrors)
{

    SitesContext cxt(LOADED_SITES_TYPE); 
    bool debugging = false;
    
    if(debugging) printf("Precomputing waveform data!\n");
   
   // ModDemodDot11AX zDemod;
    
    //Dot11axDemodOptions opts;
    //opts.synchronizationMode=DOT11_TRIGGERED;
   // OfdmEvmData results;
    
    //demodPrecomputeData = UTL_VOID;
    demodPrecomputeData.clear();
    demodPrecomputeData2.clear();

        //m_demodPrecomputeData
  //  zDemod.OfdmDemod(refArray, *this, refSampleRate,opts, results, false);
#if 0  //TEMPORARY DEBUG
    if(results.evm.AnyGreater(0.25))
    {
        if(printErrors)
        {
            fprintf(stderr, "Dot11AxWaveformData::Warning::Evm of reference is too high. Unable to precompute demod data\n");
            fprintf(stderr, "   Evm = ");results.evm.Print();
        }
        return(DOT11AX_PC_HIGH_EVM);
    }
    
    //printf("Waveform EVM = ");results.evm.Print();
#endif                                
                                
    size_t refSize = refArray.GetSize()/2;
    Dot11axFrameConfig *config = Dot11axFrameConfigFact::GetConfig(  ppduFormat, signalBandwidth);
    if(config == NULL)
    {
        if(printErrors) fprintf(stderr, "Dot11AxWaveformData::Warning::Invalid Frame Config Parameters.");
        return(DOT11AX_PC_INVALID_PARAMS);
    }

    
   
    config->SetDataCpType(cyclicPrefix);
    config->SetLtfLength(heLtfLength);
   
    config->SetSamplingParams(refSampleRate, refSize);
    
    config->BuildSymbolIndices();
    std::vector<SymbolParams> *params =   config->GetSymbolIndicesPtr();
    
    int numLoadedSites = LoadedSites.GetNumSites();
    
    demodPrecomputeData.resize(numLoadedSites);
    demodPrecomputeData2.resize(numLoadedSites);
    
    for(size_t s = 0;s<numLoadedSites;++s)
    {
        demodPrecomputeData2[s].resize(refArray.GetSize());
        demodPrecomputeData[s].resize(refArray.GetSize());    
    }

    
    size_t numSymbols = params->size();
    for(size_t i = 0;i<demodPrecomputeData2[0].size();++i)
        demodPrecomputeData2[0][i] = refArray[*ActiveSites.Begin()][i];

    demodPrecomputeData.resize(refArray.GetSize());
    for(size_t i = 0;i<numSymbols;++i)
    {
        size_t startIndex = (*params)[i].startIndex;
        size_t stopIndex = (*params)[i].stopIndex;
        FloatM1D fft = MATH.ComplexFFT(refArray.Slice(startIndex, stopIndex));
        for(size_t w = 0;w<fft.GetSize();++w)
        {
            demodPrecomputeData[0][startIndex+w]=fft[*ActiveSites.Begin()][w];
        }
    }
    
    
    for(size_t s = 1;s<numLoadedSites;++s)
    {
        for(size_t i = 0;i<demodPrecomputeData2[0].size();++i)
        {
            demodPrecomputeData[s][i]   = demodPrecomputeData[0][i]; 
            demodPrecomputeData2[s][i]  = demodPrecomputeData2[0][i];
        }
    }
    
    
    if(debugging)
    {
        VSAPlotter::PLOT.BasicLine("Dot11", "refData", "plot", demodPrecomputeData[0]);
      //  printf("    -> Waveform EVM = ");results.evm.Print();
        printf("    -> Num Symbols  = %lu\n",(unsigned long)numSymbols);
    }
    delete config;
    return(DOT11AX_PC_OK);
    
    
}
void Dot11AxWaveformDataPc::ClearPrecomputeDemodData()
{
    demodPrecomputeData.clear();
    demodPrecomputeData2.clear();
}

int Dot11AxWaveformDataPc::LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath, const BoolS &preComputeDemodData)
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

    // First check to see if this is an older 802.11ax waveform
    // If so we will translate the Dot11ChannelType to the new parameters
    //(*this).channelType =  CHAN_UNDEFINED;
    (*this).heLtfLength     = HE_LTF_4X;
    (*this).cyclicPrefix    = CP_1_4TH;
    (*this).ppduFormat      = HE_SU;
    (*this).signalBandwidth = BW_80;

    unsigned value;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "Dot11ChannelType"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "Dot11ChannelType", value);
        Dot11ChannelType type = (Dot11ChannelType)value;

        /*These are the channel Types and numbers
            0  CHAN_UNDEFINED = 0,
            1  CHAN_HT_20MHZ,       ///< High Throughput 20MHz bandwidth
            2  CHAN_NON_HT_20MHZ,  ///< Legacy 20MHz bandwidth. 802.11a/g
            3  CHAN_HT_40MHZ,           ///< High Throughput 40MHz
           bandwidth
            4  CHAN_NON_HT_40MHZ,  ///< Non High Throughput 40MHz bandwidth
            5  CHAN_HT_GF_20MHZ,   ///< Greenfield 20MHz bandwidth
            6  CHAN_HT_GF_40MHZ,    ///< Greenfield 40MHz bandwidth
            7  CHAN_HT_80MHZ,           ///< High Throughput 80MHz
           bandwidth (802.11ac)
            8  CHAN_HT_160MHZ,          ///< High Throughput 160MHz
           bandwidth (802.11ac)
            9  CHAN_P              ///< 802.11p Vehicular wireless access
        */

        (*this).cyclicPrefix    = CP_1_4TH;
        (*this).heLtfLength     = HE_LTF_1X;
        (*this).signalBandwidth = BW_20;

        if (type == CHAN_HT_40MHZ || type == CHAN_NON_HT_40MHZ || type == CHAN_HT_GF_40MHZ)
            (*this).signalBandwidth = BW_40;
        if (type == CHAN_HT_80MHZ)
            (*this).signalBandwidth = BW_80;
        if (type == CHAN_HT_160MHZ)
            (*this).signalBandwidth = BW_160;

        (*this).ppduFormat = NON_HT;
        if (type == CHAN_HT_20MHZ || type == CHAN_HT_40MHZ)
            (*this).ppduFormat = HT_MM;

        if (type == CHAN_HT_GF_20MHZ || type == CHAN_HT_GF_40MHZ)
            (*this).ppduFormat = HT_GF;

        if (type == CHAN_NON_HT_40MHZ || type == CHAN_HT_80MHZ || type == CHAN_HT_160MHZ)
            (*this).ppduFormat = VHT;
    }

    //  RF_CONFIG.AddPropertyTag("Dot11AxPpduFormat", RF_UNSIGNED);
    // RF_CONFIG.AddPropertyTag("Dot11AxSignalBandwidth", RF_UNSIGNED);
    // RF_CONFIG.AddPropertyTag("Dot11AxCyclicPrefix", RF_UNSIGNED);
    // RF_CONFIG.AddPropertyTag("Dot11AxHeLtfLength", RF_UNSIGNED);

    // CYCLIC_PREFIX_INTERVAL  cyclicPrefix;   ///< {CP_1_16TH, CP_1_8TH,
    // CP_1_4TH};
    // PPDU_FORMAT ppduFormat;  ///< {NON_HT, HT_MM, HT_GF, VHT, HE_SU, HE_MU,
    // HE_EXT_SU, HE_TRIG};
    // SIGNAL_BANDWIDTH signalBandwidth;  ///<{BW_20, BW_40, BW_80, BW_160};
    // HE_LTF_LENGTH heLtfLength;  ///<{HE_LTF_1X, HE_LTF_2X, HE_LTF_4X};

    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "Dot11AxPpduFormat"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "Dot11AxPpduFormat", value);
        (*this).ppduFormat = (DOT11AX_PPDU_FORMAT)(value - 1);
    }

    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "Dot11AxSignalBandwidth"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "Dot11AxSignalBandwidth", value);
        (*this).signalBandwidth = (DOT11AX_SIGNAL_BANDWIDTH)(value - 1);
    }

    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "Dot11AxCyclicPrefix"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "Dot11AxCyclicPrefix", value);
        (*this).cyclicPrefix = (DOT11AX_CYCLIC_PREFIX_INTERVAL)(value - 1);
    }

    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "Dot11AxHeLtfLength"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "Dot11AxHeLtfLength", value);
        (*this).heLtfLength = (DOT11AX_HE_LTF_LENGTH)(value - 1);
    }
    
    if(preComputeDemodData)
    {
        PrecomputeDemodData(true);
    }else
    {
        ClearPrecomputeDemodData();
    }

    return (ret);

}

int Dot11AxWaveformData::LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath)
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

    // First check to see if this is an older 802.11ax waveform
    // If so we will translate the Dot11ChannelType to the new parameters
    //(*this).channelType =  CHAN_UNDEFINED;
    (*this).heLtfLength     = HE_LTF_4X;
    (*this).cyclicPrefix    = CP_1_4TH;
    (*this).ppduFormat      = HE_SU;
    (*this).signalBandwidth = BW_80;

    unsigned value;
    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "Dot11ChannelType"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "Dot11ChannelType", value);
        Dot11ChannelType type = (Dot11ChannelType)value;

        /*These are the channel Types and numbers
            0  CHAN_UNDEFINED = 0,
            1  CHAN_HT_20MHZ,       ///< High Throughput 20MHz bandwidth
            2  CHAN_NON_HT_20MHZ,  ///< Legacy 20MHz bandwidth. 802.11a/g
            3  CHAN_HT_40MHZ,           ///< High Throughput 40MHz
           bandwidth
            4  CHAN_NON_HT_40MHZ,  ///< Non High Throughput 40MHz bandwidth
            5  CHAN_HT_GF_20MHZ,   ///< Greenfield 20MHz bandwidth
            6  CHAN_HT_GF_40MHZ,    ///< Greenfield 40MHz bandwidth
            7  CHAN_HT_80MHZ,           ///< High Throughput 80MHz
           bandwidth (802.11ac)
            8  CHAN_HT_160MHZ,          ///< High Throughput 160MHz
           bandwidth (802.11ac)
            9  CHAN_P              ///< 802.11p Vehicular wireless access
        */

        (*this).cyclicPrefix    = CP_1_4TH;
        (*this).heLtfLength     = HE_LTF_1X;
        (*this).signalBandwidth = BW_20;

        if (type == CHAN_HT_40MHZ || type == CHAN_NON_HT_40MHZ || type == CHAN_HT_GF_40MHZ)
            (*this).signalBandwidth = BW_40;
        if (type == CHAN_HT_80MHZ)
            (*this).signalBandwidth = BW_80;
        if (type == CHAN_HT_160MHZ)
            (*this).signalBandwidth = BW_160;

        (*this).ppduFormat = NON_HT;
        if (type == CHAN_HT_20MHZ || type == CHAN_HT_40MHZ)
            (*this).ppduFormat = HT_MM;

        if (type == CHAN_HT_GF_20MHZ || type == CHAN_HT_GF_40MHZ)
            (*this).ppduFormat = HT_GF;

        if (type == CHAN_NON_HT_40MHZ || type == CHAN_HT_80MHZ || type == CHAN_HT_160MHZ)
            (*this).ppduFormat = VHT;
    }

    //  RF_CONFIG.AddPropertyTag("Dot11AxPpduFormat", RF_UNSIGNED);
    // RF_CONFIG.AddPropertyTag("Dot11AxSignalBandwidth", RF_UNSIGNED);
    // RF_CONFIG.AddPropertyTag("Dot11AxCyclicPrefix", RF_UNSIGNED);
    // RF_CONFIG.AddPropertyTag("Dot11AxHeLtfLength", RF_UNSIGNED);

    // CYCLIC_PREFIX_INTERVAL  cyclicPrefix;   ///< {CP_1_16TH, CP_1_8TH,
    // CP_1_4TH};
    // PPDU_FORMAT ppduFormat;  ///< {NON_HT, HT_MM, HT_GF, VHT, HE_SU, HE_MU,
    // HE_EXT_SU, HE_TRIG};
    // SIGNAL_BANDWIDTH signalBandwidth;  ///<{BW_20, BW_40, BW_80, BW_160};
    // HE_LTF_LENGTH heLtfLength;  ///<{HE_LTF_1X, HE_LTF_2X, HE_LTF_4X};

    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "Dot11AxPpduFormat"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "Dot11AxPpduFormat", value);
        (*this).ppduFormat = (DOT11AX_PPDU_FORMAT)(value - 1);
    }

    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "Dot11AxSignalBandwidth"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "Dot11AxSignalBandwidth", value);
        (*this).signalBandwidth = (DOT11AX_SIGNAL_BANDWIDTH)(value - 1);
    }

    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "Dot11AxCyclicPrefix"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "Dot11AxCyclicPrefix", value);
        (*this).cyclicPrefix = (DOT11AX_CYCLIC_PREFIX_INTERVAL)(value - 1);
    }

    if (RF_CONFIG.DoesTagExist((std::string)waveIdString, "Dot11AxHeLtfLength"))
    {
        RF_CONFIG.GetScalarPropertyValue((std::string)waveIdString, "Dot11AxHeLtfLength", value);
        (*this).heLtfLength = (DOT11AX_HE_LTF_LENGTH)(value - 1);
    }
  
    return (ret);

 
}

void Dot11axDemodConfiguration::ConfigureFromWaveform(const Dot11AxWaveformData &waveData)
{

    dataCyclicPrefixLength = waveData.cyclicPrefix;
    heLtfLength            = waveData.heLtfLength;
    ppduFormat             = waveData.ppduFormat;
    signalBandwidth        = waveData.signalBandwidth;
}

Dot11axDemodConfiguration::Dot11axDemodConfiguration(const Dot11AxWaveformData &waveData)
{
    ConfigureFromWaveform(waveData);
}

    }; // namespace APPS
};     // namespace UTL         
