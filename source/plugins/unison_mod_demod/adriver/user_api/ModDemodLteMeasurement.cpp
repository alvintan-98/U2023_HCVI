

#include "ModDemodLteMeasurement.h"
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

LteFddUplinkMeasurement::LteFddUplinkMeasurement(const StringS &measureName, const PinM &measurePin)
{
    m_MeasurePin  = measurePin;
    m_MeasureName = measureName;

    m_EvmEnabled  = false;
    m_fftAlgorith = NULL;

    //    m_MeasurePin.GetResourceInstance.Print();

    printf("Construct LteFddUplinkMeasurement\n");
}
LteFddUplinkMeasurement::~LteFddUplinkMeasurement()
{
    printf("Destroy LteFddUplinkMeasurement\n");
    // Cleanup the demods
    if (m_fftAlgorith)
    {

        printf("   Freeing Demodulators\n");
        delete m_fftAlgorith;
        m_fftAlgorith = NULL;
        for (int i = 0; i < m_Demodulators.size(); i++)
        {
            delete m_Demodulators[i];
            printf("     Delete Demod\n");
        }
        m_DemodSiteToIndexMap.clear();
        m_Demodulators.clear();
        printf("      Cleared\n");

        m_calcdata.clear();
        m_demod_thread.clear();
        m_demod_thread_attrib.clear();
        m_threadRunningStatus.clear();
    }
}

void LteFddUplinkMeasurement::EvmSetup(FloatM1D &refArray, const FloatS &refSampleRate,
                                       const FloatS &capturePeriodSeconds, const LteBandwidth &BW,
                                       const LteCpType &CP_TYPE, const LteTrigger &TRIGGER,
                                       const LteDemodOptions &demodOpts)
{

    m_refArray             = refArray;
    m_refSampleRate        = refSampleRate;
    m_capturePeriodSeconds = capturePeriodSeconds;
    m_BW                   = BW;
    m_CP_TYPE              = CP_TYPE;
    m_TRIGGER              = TRIGGER;
    m_demodOpts            = demodOpts;
}

// Extract the setup information from a LteWaveform
void LteFddUplinkMeasurement::EvmSetup(LteWaveformData &waveformData, const LteTrigger &TRIGGER,
                                       const LteDemodOptions &demodOpts)
{
    FloatS bbPeriod = waveformData.GetBaseBandPeriodMax();
    EvmSetup(waveformData.refArray, waveformData.refSampleRate, bbPeriod, waveformData.channelBandwidth,
             waveformData.cyclicPrefixType, TRIGGER, demodOpts);
}

void LteFddUplinkMeasurement::EvmEnable(const BoolS &enableEvm) { m_EvmEnabled = enableEvm; }

LteEvmData LteFddUplinkMeasurement::GetEvmResults()
{

    LteEvmData results;

    int      sitecount = 0;
    SiteIter siterator;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        int sindex = m_DemodSiteToIndexMap[siterator.GetValue()];
        if (m_threadRunningStatus[sindex])
            pthread_join(m_demod_thread[sindex], NULL);
        m_threadRunningStatus[sindex]       = false;
        results.evm[*siterator]             = m_Demodulators[sindex]->GetEvmResult();
        results.dataEvm[*siterator]         = m_Demodulators[sindex]->GetDataEvmResult();
        results.iqOffsetdB[*siterator]      = m_Demodulators[sindex]->GetIQOffsetResult();
        results.gainImbalancedB[*siterator] = m_Demodulators[sindex]->GetGainImbalance();
    }

    return (results);
}

void LteFddUplinkMeasurement::PowerSetup(const LteWaveformData &waveformData) {}
void LteFddUplinkMeasurement::PowerSetup(const LteBandwidth &BW) {}
void LteFddUplinkMeasurement::PowerEnable(const BoolS &enablePower) {}

void LteFddUplinkMeasurement::PrepareMeasurement()
{
    int NumLoadedSites = LoadedSites.GetNumSites();

    // Create and configure the Demodulators
    // If the FFT algorithm for the lte demod has not been allocated then we know
    // that the demods have not been setup
    if (m_EvmEnabled && m_fftAlgorith == NULL)
    {

        printf("Allocating Demodulators\n");
        m_fftAlgorith = new wFft;
        m_Demodulators.reserve(NumLoadedSites);

        m_calcdata.resize(NumLoadedSites);
        m_demod_thread.resize(NumLoadedSites);
        m_demod_thread_attrib.resize(NumLoadedSites);
        m_threadRunningStatus.resize(NumLoadedSites);

        SiteIter siterator;
        int      sitecount;
        for (siterator = LoadedSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
        {

            m_Demodulators.push_back(new LteDemodulator(m_fftAlgorith));
            m_DemodSiteToIndexMap[siterator.GetValue()] = m_Demodulators.size() - 1;
            printf(" Site = %i\n", siterator.GetValue());

            m_threadRunningStatus[sitecount] = false;
        }

        printf("Num Demodulators = %ld\n", (unsigned long)m_Demodulators.size());
    }
}

void LteFddUplinkMeasurement::RunMeasurement(FloatM1D &timeDomain, const FloatS &sampleRate, const BoolS &isComplex,
                                             const FloatS &centerFreq)
{
    // Kick Off the EVM stuff
    if (m_EvmEnabled)
    {

        DemodProcessing(timeDomain, sampleRate, isComplex);
    }

    //    if(m_PowerEnabled)
    //    {
    //
    //
    //
    //
    //
    //    }
    //
    //
    //
}
void LteFddUplinkMeasurement::RunMeasurement() {}

void LteFddUplinkMeasurement::DemodProcessing(FloatM1D &timeDomain, const FloatS &sampleRate, const BoolS &isComplex)
{

    void *lib_function = NULL;

    int NumSites = ActiveSites.GetNumSites();

    if (m_demodResults.constellation.GetSize() < timeDomain.GetSize() / 2)
        m_demodResults.constellation.Resize(timeDomain.GetSize() / 2);

    bool threadit = true;

    double *not_needed = NULL;

    double   h;
    SiteIter siterator;
    // int sitecount;
    int     return_codez = 0;
    int     msr_sz, ref_sz, const_sz;
    double *msr_ary, *ref_ary, *const_ary;

    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        int sindex = m_DemodSiteToIndexMap[siterator.GetValue()];

        msr_sz   = timeDomain[*siterator].GetSize();
        ref_sz   = m_refArray[*siterator].GetSize();
        const_sz = m_demodResults.constellation[*siterator].GetSize();

        msr_ary   = NULL;
        ref_ary   = NULL;
        const_ary = NULL;

        if (msr_sz)
        {
            timeDomain[*siterator].GetPointers(msr_ary, not_needed);
        }

        if (ref_sz)
        {
            m_refArray[*siterator].GetPointers(ref_ary, not_needed);
        }

        if (const_sz)
        {
            m_demodResults.constellation[*siterator].GetPointers(const_ary, not_needed);
        }
        double F_IF = 0.0;
        m_Demodulators[sindex]->SetParams(msr_ary, msr_sz, ref_ary, ref_sz, m_BW, m_CP_TYPE, 1, m_TRIGGER, F_IF,
                                          sampleRate, const_ary, const_sz);
        m_Demodulators[sindex]->SetDcOffsetTracking(m_demodOpts.enableDcOffsetCorrection);
        m_Demodulators[sindex]->SetDataEqualizer(m_demodOpts.enableDataEqualizer);

        m_calcdata[sindex].demod = m_Demodulators[sindex];

        if (threadit)
        {
            pthread_attr_init(&m_demod_thread_attrib[sindex]);
            pthread_attr_setdetachstate(&m_demod_thread_attrib[sindex], PTHREAD_CREATE_JOINABLE);
            return_codez =
                pthread_create(&m_demod_thread[sindex], &m_demod_thread_attrib[sindex], do_calc, &m_calcdata[sindex]);
            m_threadRunningStatus[sindex] = true;
        }
        else
        {
            m_Demodulators[sindex]->RunCalc();
            //   do_lte_demod(&lte_data[sitecount]);
        }
    }
    // printf("Inernal =");TIME.StopTimer().Print();
    // TIME.StartTimer();
    //    for(siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End();
    //    ++siterator, ++sitecount)
    //    {
    //
    //
    //
    //       // if(threadit)pthread_join(demod_thread[sitecount], NULL);
    //        // results.evm[*siterator] = lte_data[sitecount].result;
    //        //results.evm[*siterator] =
    //        lteDemodulators[sitecount].GetEvmResult();
    //       // results.dataEvm[*siterator] =
    //       lteDemodulators[sitecount].GetDataEvmResult();
    //       // results.iqOffsetdB[*siterator] =
    //       lteDemodulators[sitecount].GetIQOffsetResult();
    //       // results.gainImbalancedB[*siterator] =
    //       lteDemodulators[sitecount].GetGainImbalance();
    //        // evm_results[*siterator] = lte_data[sitecount].result;
    //    }
    ////   TIME.StopTimer().Print();
    //    //  printf("Instant\n");
    // if(enablePlots)
    // {

    //   PlotDemod(results, measure_array,SAMPLE_RATE,plotTag );

    // }
}

    }; // namespace APPS
};     // namespace UTL         
