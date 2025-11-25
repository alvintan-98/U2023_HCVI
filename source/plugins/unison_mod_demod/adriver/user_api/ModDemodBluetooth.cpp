///////////////////////////////////////////////////////////////////
// Name:          ModDemodBluetooth.cpp
// Purpose:       Bluetooth library
// Author:        James Kondel
// Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Sep 4, 2013   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodBluetooth.h"
#include "ModDemodBluetoothData.h"
#include "UTL_ModDemodChannelizer.h"
#include "UTL_ModDemodFilters.h"
#include "UTL_ModDemodPlotter.h"
#include "UTL_ModDemodWaveform.h"

#include "FftwImpl.h"

#include <algorithm>
#include <math.h>
#include <stdio.h>
#define JAMES_DEBUG if (0)
//#define BT_WAVE_PATH SYS.GetProgramPath() + "../Waveforms/BT_MEASURE_FILTER/"


namespace UTL {
    namespace APPS {

BluetoothEdrDemodOptions::BluetoothEdrDemodOptions()
{
    numberOfPskSymbolsToAnalyze     = UTL_VOID;
    enablePskDriftTracking          = false;
    returnDemodulatedDeviationArray = false;
    GfskPowerBackoffFactor          = 0.1;
    DpskPowerBackoffFactor          = 0.1;

    pulseDetectHoldoffTimeSeconds = 160e-6;
    phaseIntSymbols               = 4;
}

BluetoothEdrDemodResults::BluetoothEdrDemodResults()
{
    rmsEvmPct                     = -999.9;
    rmsDevm                       = -999.9;
    peakDevm                      = -999.9;
    peakDevmLocation              = 0;
    devm99pct                     = -999.9;
    carrierFrequencyError         = -999.9;
    maximumEdrBlockFrequencyError = -9999999.99;
    rmsPhaseErrorDegrees          = -999.9;
    rmsMagErrorPct                = -999.9;
    gfskBurstPowerdBm             = -999.9;
    edrBurstPowerdBm              = -999.9;

    numSlots             = 0;
    burstDurationSamples = 0;
    oversamplingRatio    = 0;
    edrSyncLocation      = 0;
    burstStartIndex      = 0; // Location of burst start in main time domain signal

    GfskDeviationSignal = UTL_VOID;
}

void *do_bt_burst_isolator(void *btdata)
{

    bt_burst_iso_data *data = (bt_burst_iso_data *)btdata;

    const double *cplxCapConst = &data->cplxCap[0];

    //  BtBurstDetectionCV3(data->cplxCap, data->cplxCapNelm, data->sampleRate,
    //  data->BurstsOut);
    BtBurstDetectionDecimate(cplxCapConst, data->cplxCapNelm, data->sampleRate, data->BurstsOut);
    return (NULL);
}
void *do_bt_le_demodulation(void *btdemoddata)
{
    bt_le_demod_data *data = (bt_le_demod_data *)btdemoddata;

    const double *cplxCapConst = &data->cplxCap[0];

    std::vector<BtBurst> BurstsOut;
    BtBurstDetectionDecimate(cplxCapConst, data->cplxCapNelm, data->sampleRate, BurstsOut);

    int minburst = data->burstStart;
    int maxburst = data->burstsToAnalyze;

    if (minburst >= BurstsOut.size())
        minburst = 0;

    if (maxburst < 0)
        maxburst = BurstsOut.size() - 1;
    else
        maxburst = minburst + data->burstsToAnalyze - 1;

    if (maxburst >= BurstsOut.size())
        maxburst = BurstsOut.size() - 1;

    data->demodData.resize(BurstsOut.size()); // Going to measure all the bursts
    //   printf("Number of Bursts Detected = %i\n",  BurstsOut.size());
    data->burstsAnalyzed = 0;
    // for(int i = 0;i<BurstsOut.size();i++)
    for (int i = minburst; i <= maxburst; i++)
    {
        // printf("$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$\n\n\n");
        // printf("Burst Start Index = %i\n", BurstsOut[i].startIndex);
        data->demodData[i - minburst].burstStartIndex      = BurstsOut[i].startIndex;
        data->demodData[i - minburst].dFxAverage           = 0.0;
        data->demodData[i - minburst].maxDriftPer50us      = 0.0;
        data->demodData[i - minburst].maxDriftFromPreamble = 0.0;
        data->demodData[i - minburst].disablePduLengthMask = data->disablePduLengthMask;
        data->demodData[i - minburst].symbolRate           = data->symbolRate;

        // printf(">>>> burstID i: %i burstTime.size(): %i duration %f numSlots %i startIndex %i symbolRate %f\n", i, (int)BurstsOut[i].burstTime.size(), (double)BurstsOut[i].duration, (int)BurstsOut[i].numSlots, (int)BurstsOut[i].startIndex, (double)data->symbolRate );

        BtLeBurstDemodulation(BurstsOut[i].burstTime, data->sampleRate, BurstsOut[i].duration, BurstsOut[i].numSlots,
                              data->demodData[i - minburst], data->fftAlgo);

        data->demodData[data->burstsAnalyzed].burstStartIndex = BurstsOut[i].startIndex;
        data->burstsAnalyzed++;

        //   printf("$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$\n\n\n");
    }

    return (NULL);
}
void *do_bt_br_demodulation(void *btdemoddata)
{
    bt_br_demod_data *data = (bt_br_demod_data *)btdemoddata;

    std::vector<std::complex<double>> cplxBurst;
    if (data->enableBurstDetection)
    {
        const double *cplxCapConst = &data->cplxCap[0];

        std::vector<BtBurst> BurstsOut;
        BtBurstDetectionDecimate(cplxCapConst, data->cplxCapNelm, data->sampleRate, BurstsOut);
        if (!BurstsOut.size())
        {
            return (NULL);
        }
        cplxBurst = BurstsOut[0].burstTime;
    }
    else
    {
        // std::vector< std::complex<double> > cplxBurst(data->cplxCapNelm/2);
        cplxBurst.resize(data->cplxCapNelm / 2);
        for (int i = 0; i < data->cplxCapNelm / 2; i++)
        {
            cplxBurst[i] = std::complex<double>(data->cplxCap[i * 2], data->cplxCap[i * 2 + 1]);
        }
    }

    BtGfskBurstDemodulation(cplxBurst, data->sampleRate, data->demodData.maxNumBlocks, false, data->demodData,
                            data->fftAlgo);

    return (NULL);
}

void *do_bt_edr_demodulation(void *btdemoddata)
{
    bt_demod_data *data = (bt_demod_data *)btdemoddata;

    std::vector<BtBurst> BurstsOut;
    // BtBurstDetectionCV3(data->cplxCap, data->cplxCapNelm, data->sampleRate,
    // BurstsOut);

    // TIME.StartTimer();
    //  BtBurstDetectionDecimate(data->cplxCap, data->cplxCapNelm,
    //  data->sampleRate, BurstsOut);        // 3 sep 2014
    // BtBurstDetectionDecimateNew(data->cplxCap, data->cplxCapNelm,
    // data->sampleRate, BurstsOut);        // 3 sep 2014
    BtBurstDetectionDecimateExactStart(data->cplxCap, data->cplxCapNelm, data->sampleRate, data->pulseDetectHoldoff,
                                       BurstsOut); // 16 Jan 2015
                                                   // TIME.StopTimer().Print();
    // printf("Burst Time above\n");

    data->dataResults.resize(data->burstsToAnalyze.size());

    // InitializeStuff
    for (int i = 0; i < data->dataResults.size(); i++)
    {
        data->dataResults[i].rmsEvm                 = -999.9;
        data->dataResults[i].rmsDevm                = -999.9;
        data->dataResults[i].peakDevm               = -999.9;
        data->dataResults[i].peakDevmLocation       = 0;
        data->dataResults[i].devm99pct              = -999.9;
        data->dataResults[i].carrierFrequencyError  = 0.0;
        data->dataResults[i].maxBlockFrequencyError = -9999999.99; // initialize to some huge value to guarantee it will
                                                                   // fail if not calculated
        data->dataResults[i].rmsPhaseErrorDeg         = -999.9;
        data->dataResults[i].rmsMagErrorPct           = -999.9;
        data->dataResults[i].gfskPower                = -999.9;
        data->dataResults[i].edrPower                 = -999.9;
        data->dataResults[i].gfskToEdrPowerDifference = 0.0;
        data->dataResults[i].numSlots                 = 0;
        data->dataResults[i].burstDuration            = 0;
        data->dataResults[i].edrSyncLocation          = 0;
        data->dataResults[i].burstStartIndex          = 0;
        data->dataResults[i].oversamplingRatio        = 0;

        data->dataResults[i].returnDeviation            = data->returnDeviation;
        data->dataResults[i].numSymbolsToAnalyze        = data->numSymbolsToAnalyze;
        data->dataResults[i].enableEdrFreqDriftTracking = data->enableEdrFreqDriftTracking;
        data->dataResults[i].edrPowerBackoffFactor      = data->edrPowerBackoffPct;
        data->dataResults[i].gfskPowerBackoffFactor     = data->gfskPowerBackoffPct;
        data->dataResults[i].phaseIntSymbols            = data->phaseIntSymbols;
    }

    // printf("Num Brsts detected = %i\n", BurstsOut.size());
    int retc;
    data->burstsAnalyzed = 0;
    for (int i = 0; i < BurstsOut.size(); i++)
    {
        if (data->burstsToAnalyze.count(i))
        {

            // printf("Duration = %i   numSlots = %i\n", BurstsOut[i].duration,
            // BurstsOut[i].numSlots);
            data->cplxDataSlices.push_back(BurstsOut[i].burstTime); // put here so I get the PRE-FILTER data. Put
                                                                    // after the demod to get the corrected and
                                                                    // post filter data
            retc = BtBurstDemodulaton(BurstsOut[i].burstTime, data->sampleRate, BurstsOut[i].duration,
                                      BurstsOut[i].numSlots, data->dataResults[data->burstsAnalyzed], data->fftAlgo);
            if (retc == 0)
            {
                data->dataResults[data->burstsAnalyzed].burstStartIndex = BurstsOut[i].startIndex;
                data->burstsAnalyzed++;
            }
        }
    }

    return (NULL);
}

ModDemodBluetooth::ModDemodBluetooth()
{

    m_SlotPeriod = 625e-6;
    m_symRate    = 1e6;
}

ModDemodBluetooth::~ModDemodBluetooth() {}
BluetoothWaveformData ModDemodBluetooth::GetWaveformData(const StringS &urfTag)
{
    BluetoothWaveformData data;
    static_cast<BasicRfWaveform &>(data) = m_waveformAccess.GetBasicWaveform(urfTag);

    return (data);
}

void ModDemodBluetooth::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                                     const FloatS &capturePeriod, const UnsignedS &oversamplingRatio,
                                     RfTriggerSource &trigger)
{
    UnsignedS locOsr = oversamplingRatio;
    if (locOsr < 4)
    {
        fprintf(stderr, "ModDemodBluetooth::MeasureSetup::ERROR -> Oversampling "
                        "ratio is less than 4x. Forcing OSR to 16x\n");
        locOsr = 16;
    }

    FloatS    SampleRate        = m_symRate * locOsr;
    FloatS    IfFreq            = 48e6;
    UnsignedS numCaptureSamples = UnsignedS((unsigned)MATH.Round(capturePeriod * SampleRate));
    ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, -IfFreq, SampleRate, numCaptureSamples, 1,
                             65e6, 65e6, IfFreq, trigger);
}
void ModDemodBluetooth::MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                                     const UnsignedS &numSlotsToCapture, const UnsignedS &oversamplingRatio,
                                     RfTriggerSource &trigger)
{
    MeasureSetup(measurePin, measureLevel, measureFrequency, numSlotsToCapture * m_SlotPeriod, oversamplingRatio,
                 trigger);
}

void ModDemodBluetooth::ApplyGfskMeasureFilter(FloatM1D &complexIn, const FloatS &samplingRate)
{

    FloatS BitRate = m_symRate;
    FloatS frac    = 0.0;
    IntS   OSR     = 1;
    MD_MATH.IntFrac(samplingRate / BitRate, frac, OSR);
    if (frac != 0)
    {
        fprintf(stderr,
                "ModDemodBluetooth::ApplyGfskMeasureFilter::ERROR: "
                "SamplingRate must be an integer multiple of %f",
                m_symRate.GetScalarValue());
        return;
    }

    UnsignedS inSize = complexIn.GetSize();
    FloatS1D  filterArrayReal(btGfskMeasureFilter16OsrNoDelay);
    UnsignedS filterOsr = 16;
    FloatS    fRatio    = FloatS((double)filterOsr) / FloatS((double)OSR);

    if (fRatio > 1) // Decimate
    {

        filterArrayReal = MATH.Decimate(filterArrayReal, (unsigned)fRatio);
    }

    if (fRatio == 0.5) // use 32MHz filter
    {

        filterArrayReal = btGfskMeasureFilter32OsrNoDelay;
        //    // filterArrayReal = filterMatNoDelay;
        // filterArrayReal = filterMatNoDelay;
    }
    else
    {

        if (fRatio < 1) // Interpolate
        {
            filterArrayReal = MATH.UpSample(filterArrayReal, (unsigned)(1.0 / fRatio), UP_SAMPLE_IDEAL);
        }
    }

    UnsignedS filterSizeReal = filterArrayReal.GetSize();
    if (inSize < filterSizeReal * 2)
    {
        complexIn.Resize(filterSizeReal * 2); // Padd out the time domain if the
                                              // input array is too small. Very rare
                                              // case
        inSize = filterSizeReal * 2;
    }

    JAMES_DEBUG VSAPlotter::PLOT.BasicLine("BtApplyFilter", "filtReal", "filterArray", filterArrayReal);
    JAMES_DEBUG printf("Real Filter Size = %u\n", filterArrayReal.GetSize());

    FloatS1D filterCplx(inSize);
    VP.Pick(filterArrayReal, 0, 1, filterCplx, 0, 2, filterSizeReal / 2);
    VP.Pick(filterArrayReal, filterSizeReal / 2, 1, filterCplx, inSize - filterSizeReal, 2, filterSizeReal / 2);

    filterCplx   = MATH.ComplexFFT(filterCplx);
    FloatS scale = MATH.Sqrt(filterCplx[0] * filterCplx[0] + filterCplx[1] * filterCplx[1]);
    filterCplx /= scale;

    JAMES_DEBUG
    {
        printf("Scale = ");
        scale.Print();
        FloatS1D specFilt;
        MD_MATH.Envelope(filterCplx, specFilt);

        VSAPlotter::PLOT.BasicLine("BtApplyFilter", "filtcplx", "filterArray", filterCplx);
        VSAPlotter::PLOT.BasicLine("BtApplyFilter", "specfilt", "specFilt", specFilt);
    }

    FloatM1D filterCplxM = filterCplx;

    complexIn = MATH.ComplexFFT(complexIn);

    JAMES_DEBUG
    {
        VSAPlotter::PLOT.BasicLine("BtApplyFilter", "cplxin", "cf", filterCplx);
        VSAPlotter::PLOT.BasicLine("BtApplyFilter", "cplxin", "c", complexIn);
    }

    FloatM1D cm = MATH.ComplexMultiply(complexIn, filterCplx);
    complexIn   = MATH.InverseComplexFFT(cm);
}

BluetoothData ModDemodBluetooth::BluetoothGfskAnalysis(FloatM1D complexIn, const FloatS &samplingRate,
                                                       const UnsignedS &numSlots, const UnsignedS1D &syncSequence,
                                                       const BoolS &doSymTiming, const BoolS &pulseSearch,
                                                       const BoolS &enablePlots, const StringS &plotTag)
{

    Sites sitesIn      = ActiveSites;
    Sites sitesWorking = ActiveSites;

    BluetoothData returnData;

    returnData.initialCarrierFrequencyError = -samplingRate / 2; // Some crazy value
    returnData.preambleAveragePower         = -999.9;
    returnData.preamblePeakPower            = -999.9;

    FloatS BitRate = 1e6;
    FloatS frac    = 0.0;
    IntS   OSR     = 1;
    MD_MATH.IntFrac(samplingRate / BitRate, frac, OSR);
    if (frac != 0)
    {
        fprintf(stderr, "BT Find Burst:: ERROR: SamplingRate must be an integer "
                        "multiple of 1e6");
        return (returnData);
    }
    IntM startIndex = 0;
    if (pulseSearch)
    {
        RfEnvelope envelope;
        envelope.CreateFromCplxTime(complexIn, samplingRate);
        // Find beginning of first burst
        // startIndex =  envelope.GetBurstStartIndex((1/1MHz)*2, 25dB); //integrate
        // over 2 symbols
        startIndex = envelope.GetBurstStartIndex((1 / 1e6) * 2,
                                                 10/*dB*/); // integrate over 2 symbols
    }

    FloatS    slotDuration = 625e-6 * numSlots;
    UnsignedS burstSamples = (unsigned)(slotDuration * samplingRate);

    JAMES_DEBUG
    {
        printf("Start index = ");
        startIndex.Print();
        printf("burstSamples = ");
        burstSamples.Print();
        printf("slotDuration = ");
        slotDuration.Print();
    }

    FloatS1D syncSeq = syncSequence;
    syncSeq *= 2.0;
    syncSeq -= 1.0;
    FloatS1D syncUpsample = MATH.UpSample(syncSeq, OSR, UP_SAMPLE_ZERO_ORDER_HOLD);

    // FloatS1D filterTaps(syncUpsample.GetSize()-1);
    // MD_MATH.GaussianImpulse(0.5, 1MHz*OSR, OSR, filterTaps);

    FloatS1D syncFilt(syncUpsample.GetSize());
    syncFilt = syncUpsample;

    syncFilt /= MATH.Max(MATH.Abs(syncFilt));
    syncFilt *= 160e3;

    FloatM1D demodTime;

    demodTime.Resize((complexIn.GetSize() / 2) - 2);

    FloatM1D phaze(complexIn.GetSize());
    MD_MATH.PhaseProfile(complexIn, PHASE_RAD, phaze);
    demodTime.Slice(0, (complexIn.GetSize() / 2) - 3) =
        phaze.Slice(2, complexIn.GetSize() / 2 - 1) - phaze.Slice(0, complexIn.GetSize() / 2 - 3);
    demodTime /= ((1 / samplingRate) * 2);

    demodTime /= MATH.Rad(180.0) * 2.0;

    // check for exceeding array
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (startIndex[*siterator] + burstSamples > demodTime[*siterator].GetSize())
        {
            fprintf(stderr,
                    "ModDemodBluetooth::BluetoothFindBurst -> Error, Burst "
                    "Start location + slot duration (%u) exceeds capture "
                    "period.\n",
                    burstSamples.GetScalarValue());

            sitesWorking -= *siterator; // Remove the site
            if (sitesWorking.GetNumSites() > 0)
                RunTime.SetActiveSites(sitesWorking);
            else
            {
                RunTime.SetActiveSites(sitesIn);
                return (returnData);
            }

            // UnsignedS remainder  = demodTime[*siterator].GetSize()-
            // startIndex[*siterator];
            // UnsignedS newSamples  = burstSamples;

            // newSamples =  MD_MATH.FindFftSize(remainder, false);

            // burstSamples= newSamples; //Not what i want to do

            // printf("error: %i       %i  New samples =%i\n",
            // startIndex[SITE_1].GetScalarValue(),
            // (startIndex+burstSamples-1)[SITE_1].GetScalarValue(),
            // burstSamples.GetScalarValue());
        }
    }
    FloatM1D cary;
    MD_MATH.Correlate(syncFilt, demodTime.Slice(startIndex, startIndex + burstSamples - 1), cary);

    // VSAPlotter::PLOT.BasicLine("GFSK Debug ", "Cary", "cary", cary);

    FloatM1D xtrms = MATH.Xtrm(cary.Slice(0, 10 * OSR)); // Check for peak over 10 symbols
    // FloatM1D xtrms = MATH.Xtrm(cary.Slice(0, 12*OSR));  //Check for peak over
    // 10 symbols
    IntM burstStartLocation = xtrms[1] + startIndex;

    // check for exceeding array
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (burstStartLocation[*siterator] + burstSamples > demodTime[*siterator].GetSize())
        {
            fprintf(stderr,
                    "ModDemodBluetooth::BluetoothFindBurst -> Error, Burst "
                    "Start location + slot duration (%u) exceeds capture "
                    "period.\n",
                    burstSamples.GetScalarValue());
            sitesWorking -= *siterator; // Remove the site
            if (sitesWorking.GetNumSites() > 0)
                RunTime.SetActiveSites(sitesWorking);
            else
            {
                RunTime.SetActiveSites(sitesIn);
                return (returnData);
            }

            // UnsignedS remainder  = demodTime[*siterator].GetSize()-
            // burstStartLocation[*siterator];
            // UnsignedS newSamples  = burstSamples;

            // newSamples =  MD_MATH.FindFftSize(remainder, false);

            // burstSamples= newSamples; //Not what i want to do

            // printf("error: %i       %i  New samples =%i\n",
            // startIndex[SITE_1].GetScalarValue(),
            // (startIndex+burstSamples-1)[SITE_1].GetScalarValue(),
            // burstSamples.GetScalarValue());
        }
    }

    JAMES_DEBUG
    {
        printf("BurstStartLoc = ");
        burstStartLocation.Print();
    }

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        demodTime[*siterator].Slice(0, startIndex[*siterator]) = 0.0;

    //  if(doSymTiming)
    //  {

    // FloatM1D syncSpectrum = MATH.FFT(demodTime.Slice(burstStartLocation+OSR/2,
    // (burstStartLocation+OSR/2)+OSR*2   -1));
    FloatM1D syncSpectrum =
        MATH.FFT(demodTime.Slice(burstStartLocation + OSR, (burstStartLocation + OSR) + OSR * 2 - 1));

    FloatM phase = MATH.Deg(MATH.ATan2(syncSpectrum[3], syncSpectrum[2])) - 90.0;

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        // FloatS1D signs = MATH.Sign(demodTime[*siterator]);

        if (phase[*siterator] < -90.0)
        {
            phase[*siterator] += 180.0;
        }

        if (phase[*siterator] > 90.0)
        {
            phase[*siterator] -= 180.0;
        }
    }

    FloatS fp        = syncSpectrum.GetSize() / samplingRate;
    FloatM timeDelay = (phase / 360.0) * fp;

    FloatM fracm;
    IntM   in;
    MD_MATH.IntFrac(timeDelay / (1 / samplingRate), fracm, in);
    fracm *= (1 / (samplingRate));
    // frac+=(1/samplingRate);
    // frac-=(1/samplingRate);

    //   printf("Time Delay Samples ="); (timeDelay/(1/samplingRate)).Print();

    //  printf("in Frac =" );fracm.Print();
    //   in.Print();
    if (doSymTiming)
    {
        fracm = timeDelay;
        FloatM1D i, q;
        MD_MATH.DeInterleaveComplex(complexIn, i, q);
        MD_MATH.TimeDelay(i, samplingRate, fracm);
        MD_MATH.TimeDelay(q, samplingRate, fracm);
        MD_MATH.InterleaveComplex(i, q, complexIn);

        demodTime.Resize((complexIn.GetSize() / 2) - 2);

        FloatM1D phaze(complexIn.GetSize());
        MD_MATH.PhaseProfile(complexIn, PHASE_RAD, phaze);
        demodTime.Slice(0, (complexIn.GetSize() / 2) - 3) =
            phaze.Slice(2, complexIn.GetSize() / 2 - 1) - phaze.Slice(0, complexIn.GetSize() / 2 - 3);
        demodTime /= ((1 / samplingRate) * 2);

        demodTime /= MATH.Rad(180.0) * 2.0;

        // VSAPlotter::PLOT.BasicLine("BtFindBurst_"+plotTag, "syncSpec",
        // "fft",syncSpectrum);
        // VSAPlotter::PLOT.BasicLine("BtFindBurst_"+plotTag, "syncSpecTimeSlioce",
        // "time",demodTime.Slice(burstStartLocation+OSR/2,
        // (burstStartLocation+OSR/2)+OSR*2 -1));
    }
    else
    {
        burstStartLocation -= IntM((timeDelay / (1 / samplingRate)) + 0.5);
        // IntM((timeDelay/(1/samplingRate))+0.5).Print();

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if (burstStartLocation[*siterator] <= 0)
            {
                burstStartLocation[*siterator] = 0;
            }
        }
    }

    FloatM1D sampledSig(burstSamples, 0.0);
    FloatM1D sampledDeci(burstSamples / OSR);
    FloatM1D xtremes2symbols;
    FloatM1D xtremesnext2symbols;

    FloatM averageFreq;

    if (true)
    {
        // Or use the peak search method
        xtremes2symbols     = MATH.Xtrm(demodTime.Slice(burstStartLocation + OSR, burstStartLocation + OSR + OSR * 2));
        xtremesnext2symbols = MATH.Xtrm(
            demodTime.Slice(burstStartLocation + OSR + OSR * 2, burstStartLocation + OSR + OSR * 2 + OSR * 2));

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            sampledSig[*siterator][UnsignedS((unsigned)xtremes2symbols[*siterator][1]) + OSR] =
                xtremes2symbols[*siterator][0];
            sampledSig[*siterator][UnsignedS((unsigned)xtremes2symbols[*siterator][3]) + OSR] =
                xtremes2symbols[*siterator][2];
            sampledSig[*siterator][UnsignedS((unsigned)xtremesnext2symbols[*siterator][1]) + OSR * 3] =
                xtremesnext2symbols[*siterator][0];
            sampledSig[*siterator][UnsignedS((unsigned)xtremesnext2symbols[*siterator][3]) + OSR * 3] =
                xtremesnext2symbols[*siterator][2];
        }
        averageFreq = (xtremes2symbols[0] + xtremes2symbols[2] + xtremesnext2symbols[0] + xtremesnext2symbols[2]) / 4;
    }
    else
    {
        VP.PickElements(demodTime.Slice(burstStartLocation, burstStartLocation + burstSamples - 1), OSR / 2, OSR,
                        burstSamples - 1, sampledSig, OSR / 2, OSR, burstSamples / OSR);
        VP.PickElements(demodTime.Slice(burstStartLocation, burstStartLocation + burstSamples - 1), OSR / 2, OSR,
                        burstSamples - 1, sampledDeci, 0, 1, burstSamples / OSR);

        averageFreq = MATH.Average(sampledDeci.Slice(1, 4));
    }
    returnData.initialCarrierFrequencyError = averageFreq;
    returnData.packetStartSampleIndex       = burstStartLocation;
    returnData.packetStopSampleIndex        = burstStartLocation + burstSamples;

    // This is just here for debug
    // TODO: Really need to apply the gaussian filter to the gfskData array and
    // then compare
    // at symbol locations, but the 160KHz dev is good enough for debugging now
    UnsignedS analysisBits = 126; // Access code and header

    //        FloatM1D gfskDataArray(analysisBits);
    //        FloatM1D thres(analysisBits, 0.0);
    //        VP.CompareGreater(sampledDeci, 1, thres, 1, gfskDataArray, 1,
    //        analysisBits);
    //
    //        gfskDataArray*=320KHz;
    //        gfskDataArray-=160KHz;
    //
    //        FloatM1D diff = gfskDataArray-sampledDeci.Slice(0, analysisBits-1);
    //        FloatM ferror = MATH.Average(diff);
    //        sampledDeci.Slice(0, analysisBits-1) += ferror;
    //        FloatM peakDeviation = MATH.Max(MATH.Abs(sampledDeci.Slice(1,
    //        analysisBits-1)));
    //        FloatM rmsDeviation = MATH.RMS(sampledDeci.Slice(1,
    //        analysisBits-1));
    // peakDeviation.Print();
    // rmsDeviation.Print();

    // ferror.Print();

    if (enablePlots)
    {

        // VSAPlotter::PLOT.BasicLine("BtDemod_"+plotTag, "deciData",
        // "demoddeci",sampledDeci);
        // VSAPlotter::PLOT.BasicLine("BtDemod_"+plotTag, "deciData",
        // "ideal",gfskDataArray);
        // VSAPlotter::PLOT.BasicLine("BtDemod_"+plotTag, "deciDataDiff",
        // "diff",diff);
        UnsignedS gfskSamples =
            (analysisBits + 2) * OSR; // add 2 bits for the spectral plots to make for efficient fft's
        FloatM1D envelope;
        MD_MATH.Envelope(complexIn.Slice(burstStartLocation * 2, (burstStartLocation * 2 + (burstSamples * 2)) - 1),
                         envelope);
        envelope *= envelope;
        FloatM powerHeader              = MATH.Average(envelope.Slice(0, (gfskSamples)-1));
        FloatM powerHeaderDbm           = CONV.VoltsTodBm((MATH.Sqrt(powerHeader) / MATH.Sqrt(2.0)) + 1e-18, 50.0);
        returnData.preambleAveragePower = powerHeaderDbm;
        FloatM1D window                 = MATH.HannWindow(gfskSamples);
        FloatM1D windowCplx(window.GetSize() * 2);
        MD_MATH.InterleaveComplex(window, window, windowCplx);
        FloatM1D gfskSpectrum = MATH.ComplexPowerFFT(
            complexIn.Slice(burstStartLocation * 2, (burstStartLocation * 2 + gfskSamples * 2) - 1) * windowCplx);
        FloatM1D gfskSpectrumShift;
        MD_MATH.FftShift(gfskSpectrum, gfskSpectrumShift);

        window = MATH.HannWindow(burstSamples);
        MD_MATH.InterleaveComplex(window, window, windowCplx);

        FloatM1D spectrumSlot = MATH.ComplexPowerFFT(
            complexIn.Slice(burstStartLocation * 2, (burstStartLocation * 2 + (burstSamples * 2)) - 1) * windowCplx);
        FloatM1D spectrumSlotShift;
        MD_MATH.FftShift(spectrumSlot, spectrumSlotShift);

        JAMES_DEBUG
        {

            for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {

                StringS sitest = MD_MATH.SiteToString(siterator.GetValue());

                printf("%s: ", ((std::string)sitest).c_str());
                //           for(int i = 0; i<analysisBits; i++)
                //                printf("%i ", (int)gfskDataArray[*siterator][i]);

                printf("\n");
            }
        }

        // gfskDataArray.Print();
        // printf("Average Initial Freq = ");averageFreq.Print();

        // VSAPlotter::PLOT.BasicLine("BtFindBurst_"+plotTag, "Correl",
        // "cary",cary);

        VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black
        VSAPlotter::PlotConfiguration pconfigx = VSAPlotter::PLOT.GetConfigLine();
        pconfigx.yaxisconfig.Label             = "Frequency Deviation [Hz]";
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "demod", "demodTime",
                                    demodTime.Slice(burstStartLocation, burstStartLocation + (127 * OSR) - 1), 47, 50,
                                    53, 50, pconfigx);
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "demod", "demodTimeSample",
                                    sampledSig.Slice(0, (127 * OSR) - 1), 47, 50, 53, 50, pconfigx);
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "demod", "syncseq", syncFilt, 47, 50, 53, 50, pconfigx);

        FloatM1D rawMainEnvelope;
        MD_MATH.Envelope(complexIn, rawMainEnvelope);
        rawMainEnvelope = CONV.VoltsTodBm((rawMainEnvelope) / MATH.Sqrt(2.0) + 1e-18, 50.0);

        FloatM1D markEnvel(rawMainEnvelope.GetSize());
        markEnvel                                                                  = NAN;
        markEnvel.Slice(burstStartLocation, burstStartLocation + burstSamples - 1) = MATH.Max(rawMainEnvelope) - 100.0;

        pconfigx.yaxisconfig.Label = "Power [dBm]";
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "Raw Envelope", "rawenvelope", rawMainEnvelope, 0, 51, 46, 50,
                                    pconfigx);
        pconfigx.dataconfig.Type = SCATTER_PLOT;
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "Raw Envelope", "burstUsed", markEnvel, 0, 51, 46, 50,
                                    pconfigx);

        pconfigx.dataconfig.Type   = LINE_PLOT;
        envelope                   = CONV.VoltsTodBm(MATH.Sqrt(envelope) / MATH.Sqrt(2.0) + 1e-18, 50.0);
        pconfigx.yaxisconfig.Label = "Power [dBm]";
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "Analysis Envelope", "envelope", envelope, 0, 0, 46, 50,
                                    pconfigx);

        gfskSpectrum               = CONV.VoltsTodBm(MATH.Sqrt(gfskSpectrumShift / 2.0) + 1e-18, 50.0);
        pconfigx.yaxisconfig.Label = "Power [dBm]";
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "SpectrumHeader", "spectrum", gfskSpectrum, 47, 0, 25, 50,
                                    pconfigx);

        // spectrumSlot = CONV.VoltsTodBm(MATH.Sqrt(spectrumSlotShift/2.0)+1e-18,
        // 50.0);
        // pconfigx.yaxisconfig.Label = "Power [dBm]";
        // VSAPlotter::PLOT.LockedLine("BtDemod_"+plotTag, "SpectrumSlot",
        // "spectrum",spectrumSlot, 47, 50, 25, 50,pconfigx);

        StringS htmlText;
        char    buff[1000];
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

        // deviation
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">RMS "
                    "Deviation (KHz)</td>";
        //    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        //    {
        //        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
        //        rmsDeviation[*iter].GetScalarValue()/1KHz);
        //        htmlText += buff;
        //    }
        htmlText += "</tr></font>";
        htmlText += "<font color=\"white\">";
        // ferr
        htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Frequency "
                    "Error (Hz)</td>";
        //    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        //    {
        //        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
        //        ferror[*iter].GetScalarValue());
        //        htmlText += buff;
        //    }
        htmlText += "</tr>";

        htmlText += "</tr></font>";
        htmlText += "<font color=\"white\">";

        // initial freq
        htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Initial "
                    "Carrier Error (Hz)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", averageFreq[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr>";
        htmlText += "</tr>";

        // Mag error (rms)
        htmlText += "<tr><td nowrap=\"nowrap\">Header Power (dBm)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", powerHeaderDbm[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr>";

        htmlText += "</tr>";
        htmlText += "</font></tbody></table></body></html>";

        VSAPlotter::PLOT.LockedHTML("BtDemod_" + plotTag, "Results", htmlText, 73, 0, 28, 50);
    }

    RunTime.SetActiveSites(sitesIn);

    // VSAPlotter::PLOT.BasicLine("BtDemod_"+plotTag, "demodFull",
    // "demodTime",demodTime);
    // VSAPlotter::PLOT.BasicLine("BtDemod_"+plotTag, "deciData",
    // "demoddeci",sampledDeci);
    // printf("Plotted\n");
    return (returnData);
}

BluetoothData ModDemodBluetooth::BluetoothLEAnalysis(FloatM1D complexIn, const FloatS &samplingRate,
                                                     const UnsignedS &numSlots, const UnsignedS1D &syncSequence,
                                                     const BoolS &doSymTiming, const BoolS &pulseSearch,
                                                     const BoolS &enablePlots, const StringS &plotTag)
{
    BluetoothData returnData;
    FloatS        BitRate = 1e6;
    FloatS        frac    = 0.0;
    IntS          OSR     = 1;
    MD_MATH.IntFrac(samplingRate / BitRate, frac, OSR);
    if (frac != 0)
    {
        fprintf(stderr, "BT Find Burst:: ERROR: SamplingRate must be an integer "
                        "multiple of 1MHz");
        return (returnData);
    }
    IntM startIndex = 0;
    if (pulseSearch)
    {
        RfEnvelope envelope;
        envelope.CreateFromCplxTime(complexIn, samplingRate);
        // Find beginning of first burst
        // startIndex =  envelope.GetBurstStartIndex((1/1MHz)*2, 25dB); //integrate
        // over 2 symbols
        startIndex = envelope.GetBurstStartIndex((1 / 1e6) * 2,
                                                 20/*dB*/); // integrate over 2 symbols
    }

    FloatS    slotDuration = 625e-6 * numSlots;
    UnsignedS burstSamples = (unsigned)(slotDuration * samplingRate);

    JAMES_DEBUG
    {
        printf("Start index = ");
        startIndex.Print();
        printf("burstSamples = ");
        burstSamples.Print();
        printf("slotDuration = ");
        slotDuration.Print();
    }

    FloatS1D syncSeq = syncSequence;
    syncSeq *= 2.0;
    syncSeq -= 1.0;
    FloatS1D syncUpsample = MATH.UpSample(syncSeq, OSR, UP_SAMPLE_ZERO_ORDER_HOLD);

    // FloatS1D filterTaps(syncUpsample.GetSize()-1);
    // MD_MATH.GaussianImpulse(0.5, 1MHz*OSR, OSR, filterTaps);

    FloatS1D syncFilt(syncUpsample.GetSize());
    syncFilt = syncUpsample;

    syncFilt /= MATH.Max(MATH.Abs(syncFilt));
    syncFilt *= 250e3;

    FloatM1D demodTime;

    demodTime.Resize((complexIn.GetSize() / 2) - 2);

    FloatM1D phaze(complexIn.GetSize());
    MD_MATH.PhaseProfile(complexIn, PHASE_RAD, phaze);
    demodTime.Slice(0, (complexIn.GetSize() / 2) - 3) =
        phaze.Slice(2, complexIn.GetSize() / 2 - 1) - phaze.Slice(0, complexIn.GetSize() / 2 - 3);
    demodTime /= ((1 / samplingRate) * 2);

    demodTime /= MATH.Rad(180.0) * 2.0;

    // check for exceeding array
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (startIndex[*siterator] + burstSamples > demodTime[*siterator].GetSize())
        {
            fprintf(stderr,
                    "ModDemodBluetooth::BluetoothFindBurst -> Error, Burst "
                    "Start location + slot duration (%u) exceeds capture "
                    "period.\n",
                    burstSamples.GetScalarValue());
            UnsignedS remainder  = demodTime[*siterator].GetSize() - startIndex[*siterator];
            UnsignedS newSamples = burstSamples;

            newSamples = MD_MATH.FindFftSize(remainder, false);

            burstSamples = newSamples; // Not what i want to do

            printf("error: %i       %i  New samples =%i\n", startIndex[SITE_1].GetScalarValue(),
                   (startIndex + burstSamples - 1)[SITE_1].GetScalarValue(), burstSamples.GetScalarValue());
        }
    }
    FloatM1D cary;
    MD_MATH.Correlate(syncFilt, demodTime.Slice(startIndex, startIndex + burstSamples - 1), cary);
    VSAPlotter::PLOT.BasicLine("BTD", "cary", "cary", cary);
    //   FloatM1D xtrms = MATH.Xtrm(cary.Slice(0, 48*OSR));  //Check for peak over
    //   64 symbols
    FloatM1D xtrms              = MATH.Xtrm(cary.Slice(0, 64 * OSR)); // Check for peak over 64 symbols
    IntM     burstStartLocation = xtrms[1] + startIndex;

    // check for exceeding array
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (burstStartLocation[*siterator] + burstSamples > demodTime[*siterator].GetSize())
        {
            fprintf(stderr,
                    "ModDemodBluetooth::BluetoothFindBurst -> Error, Burst "
                    "Start location + slot duration (%u) exceeds capture "
                    "period.\n",
                    burstSamples.GetScalarValue());
            UnsignedS remainder  = demodTime[*siterator].GetSize() - burstStartLocation[*siterator];
            UnsignedS newSamples = burstSamples;

            newSamples = MD_MATH.FindFftSize(remainder, false);

            burstSamples = newSamples; // Not what i want to do

            printf("error: %i       %i  New samples =%i\n", startIndex[SITE_1].GetScalarValue(),
                   (startIndex + burstSamples - 1)[SITE_1].GetScalarValue(), burstSamples.GetScalarValue());
        }
    }

    JAMES_DEBUG
    {
        printf("BurstStartLoc = ");
        burstStartLocation.Print();
    }

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        demodTime[*siterator].Slice(0, startIndex[*siterator]) = 0.0;

    if (doSymTiming)
    {

        // FloatM1D syncSpectrum =
        // MATH.FFT(demodTime.Slice(burstStartLocation+OSR/2,
        // (burstStartLocation+OSR/2)+OSR*2   -1));
        FloatM1D syncSpectrum =
            MATH.FFT(demodTime.Slice(burstStartLocation + OSR, (burstStartLocation + OSR) + OSR * 2 - 1));

        FloatM phase = MATH.Deg(MATH.ATan2(syncSpectrum[3], syncSpectrum[2])) - 90.0;

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            // FloatS1D signs = MATH.Sign(demodTime[*siterator]);

            if (phase[*siterator] < -90.0)
            {
                phase[*siterator] += 180.0;
            }

            if (phase[*siterator] > 90.0)
            {
                phase[*siterator] -= 180.0;
            }
        }

        FloatS fp        = syncSpectrum.GetSize() / samplingRate;
        FloatM timeDelay = (phase / 360.0) * fp;

        FloatM frac;
        IntM   in;
        MD_MATH.IntFrac(timeDelay / (1 / samplingRate), frac, in);
        frac *= (1 / (samplingRate));
        // frac+=(1/samplingRate);
        // frac-=(1/samplingRate);

        frac = timeDelay;
        FloatM1D i, q;
        MD_MATH.DeInterleaveComplex(complexIn, i, q);
        MD_MATH.TimeDelay(i, samplingRate, frac);
        MD_MATH.TimeDelay(q, samplingRate, frac);
        MD_MATH.InterleaveComplex(i, q, complexIn);

        demodTime.Resize((complexIn.GetSize() / 2) - 2);

        FloatM1D phaze(complexIn.GetSize());
        MD_MATH.PhaseProfile(complexIn, PHASE_RAD, phaze);
        demodTime.Slice(0, (complexIn.GetSize() / 2) - 3) =
            phaze.Slice(2, complexIn.GetSize() / 2 - 1) - phaze.Slice(0, complexIn.GetSize() / 2 - 3);
        demodTime /= ((1 / samplingRate) * 2);

        demodTime /= MATH.Rad(180.0) * 2.0;

        // VSAPlotter::PLOT.BasicLine("BtFindBurst_"+plotTag, "syncSpec",
        // "fft",syncSpectrum);
        // VSAPlotter::PLOT.BasicLine("BtFindBurst_"+plotTag, "syncSpecTimeSlioce",
        // "time",demodTime.Slice(burstStartLocation+OSR/2,
        // (burstStartLocation+OSR/2)+OSR*2 -1));
    }

    FloatM1D sampledSig(burstSamples, 0.0);
    FloatM1D sampledDeci(burstSamples / OSR);

    // VSAPlotter::PLOT.BasicLine("BtFindBurst_"+plotTag, "syncSpecTimeSlioce",
    // "time",demodTime.Slice(burstStartLocation , (burstStartLocation+ 8*OSR
    // -1)));
    VSAPlotter::PLOT.BasicLine(
        "BtFindBurst_" + plotTag, "syncSpecTimeSlioce", "time",
        demodTime.Slice(burstStartLocation + OSR / 2, burstStartLocation + OSR / 2 + 8 * OSR - 1));

    // Calculate the initial carrier frequency offset
    FloatM ICFO =
        MATH.Average(demodTime.Slice(burstStartLocation + OSR / 2, burstStartLocation + OSR / 2 + 8 * OSR - 1));
    printf("ICFO = ");
    ICFO.Print();

    VP.PickElements(demodTime.Slice(burstStartLocation, burstStartLocation + burstSamples - 1), OSR / 2, OSR,
                    burstSamples - 1, sampledSig, OSR / 2, OSR, burstSamples / OSR);
    VP.PickElements(demodTime.Slice(burstStartLocation, burstStartLocation + burstSamples - 1), OSR / 2, OSR,
                    burstSamples - 1, sampledDeci, 0, 1, burstSamples / OSR);

    IntM1D accessAddressBits(32);
    IntM1D pduHeaderBits(16);
    IntM1D preambleBits(8);

    IntM1D bits(sampledDeci.GetSize());

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        for (int i = 0; i < sampledDeci.GetSize(); ++i)
        {
            if (sampledDeci[*siterator][i] > 0)
                bits[*siterator][i] = 1;
            else
                bits[*siterator][i] = 0;
        }
    }

    VSAPlotter::PLOT.BasicLine("Bits", "bits", "bits", bits);

    preambleBits      = bits.Slice(0, 7);
    accessAddressBits = bits.Slice(8, 8 + accessAddressBits.GetSize() - 1);
    pduHeaderBits     = bits.Slice(8 + accessAddressBits.GetSize() - 1, 8 + accessAddressBits.GetSize() - 1 + 16 - 1);

    VSAPlotter::PLOT.BasicLine("Bits", "access", "bits", accessAddressBits);
    VSAPlotter::PLOT.BasicLine("Bits", "pdu", "bits", pduHeaderBits);
    VSAPlotter::PLOT.BasicLine("Bits", "preamble", "bits", preambleBits);

    FloatM averageFreq = ICFO; // MATH.Average(sampledDeci.Slice(1, 4));

    //  printf("%f  %f  %f  %f\n", sampledDeci[SITE_1][1]/1KHz,
    //  sampledDeci[SITE_1][2]/1KHz,sampledDeci[SITE_1][3]/1KHz,sampledDeci[SITE_1][4]/1KHz);
    // averageFreq = MATH.Average(demodTime.Slice(burstStartLocation+OSR/2+OSR,
    // burstStartLocation+OSR/2+OSR*4));
    //  printf("stat %u stop %u\n");
    // (burstStartLocation+OSR/2+OSR).Print();
    // ( burstStartLocation+OSR/2+OSR*4).Print();

    returnData.initialCarrierFrequencyError = averageFreq;
    returnData.packetStartSampleIndex       = burstStartLocation;
    returnData.packetStopSampleIndex        = burstStartLocation + burstSamples;

    // This is just here for debug
    // TODO: Really need to apply the gaussian filter to the gfskData array and
    // then compare
    // at symbol locations, but the 160KHz dev is good enough for debugging now
    UnsignedS analysisBits = 126; // Access code and header

    FloatM1D gfskDataArray(analysisBits);
    FloatM1D thres(analysisBits, 0.0);
    VP.CompareGreater(sampledDeci, 1, thres, 1, gfskDataArray, 1, analysisBits);

    gfskDataArray *= 320e3;
    gfskDataArray -= 160e3;

    FloatM1D diff   = gfskDataArray - sampledDeci.Slice(0, analysisBits - 1);
    FloatM   ferror = MATH.Average(diff);
    sampledDeci.Slice(0, analysisBits - 1) += ferror;
    FloatM peakDeviation = MATH.Max(MATH.Abs(sampledDeci.Slice(1, analysisBits - 1)));
    FloatM rmsDeviation  = MATH.RMS(sampledDeci.Slice(1, analysisBits - 1));
    // peakDeviation.Print();
    // rmsDeviation.Print();

    // ferror.Print();

    if (enablePlots)
    {

        // VSAPlotter::PLOT.BasicLine("BtDemod_"+plotTag, "deciData",
        // "demoddeci",sampledDeci);
        // VSAPlotter::PLOT.BasicLine("BtDemod_"+plotTag, "deciData",
        // "ideal",gfskDataArray);
        // VSAPlotter::PLOT.BasicLine("BtDemod_"+plotTag, "deciDataDiff",
        // "diff",diff);
        UnsignedS gfskSamples =
            (analysisBits + 2) * OSR; // add 2 bits for the spectral plots to make for efficient fft's
        FloatM1D envelope;
        MD_MATH.Envelope(complexIn.Slice(burstStartLocation * 2, (burstStartLocation * 2 + (burstSamples * 2)) - 1),
                         envelope);
        envelope *= envelope;
        FloatM powerHeader              = MATH.Average(envelope.Slice(0, (gfskSamples)-1));
        FloatM powerHeaderDbm           = CONV.VoltsTodBm((MATH.Sqrt(powerHeader) / MATH.Sqrt(2.0)) + 1e-18, 50.0);
        returnData.preambleAveragePower = powerHeaderDbm;
        FloatM1D window                 = MATH.HannWindow(gfskSamples);
        FloatM1D windowCplx(window.GetSize() * 2);
        MD_MATH.InterleaveComplex(window, window, windowCplx);
        FloatM1D gfskSpectrum = MATH.ComplexPowerFFT(
            complexIn.Slice(burstStartLocation * 2, (burstStartLocation * 2 + gfskSamples * 2) - 1) * windowCplx);
        FloatM1D gfskSpectrumShift;
        MD_MATH.FftShift(gfskSpectrum, gfskSpectrumShift);

        window = MATH.HannWindow(burstSamples);
        MD_MATH.InterleaveComplex(window, window, windowCplx);

        FloatM1D spectrumSlot = MATH.ComplexPowerFFT(
            complexIn.Slice(burstStartLocation * 2, (burstStartLocation * 2 + (burstSamples * 2)) - 1) * windowCplx);
        FloatM1D spectrumSlotShift;
        MD_MATH.FftShift(spectrumSlot, spectrumSlotShift);

        JAMES_DEBUG
        {

            for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {

                StringS sitest = MD_MATH.SiteToString(siterator.GetValue());

                printf("%s: ", ((std::string)sitest).c_str());
                for (int i = 0; i < analysisBits; i++)
                    printf("%i ", (int)gfskDataArray[*siterator][i]);

                printf("\n");
            }
        }

        // gfskDataArray.Print();
        // printf("Average Initial Freq = ");averageFreq.Print();

        // VSAPlotter::PLOT.BasicLine("BtFindBurst_"+plotTag, "Correl",
        // "cary",cary);

        VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black
        VSAPlotter::PlotConfiguration pconfigx = VSAPlotter::PLOT.GetConfigLine();
        pconfigx.yaxisconfig.Label             = "Frequency Deviation [Hz]";
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "demod", "demodTime",
                                    demodTime.Slice(burstStartLocation, burstStartLocation + (47 * 8 * OSR) - 1), 47,
                                    50, 53, 50, pconfigx);
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "demod", "demodTimeSample",
                                    sampledSig.Slice(0, (47 * 8 * OSR) - 1), 47, 50, 53, 50, pconfigx);
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "demod", "syncseq", syncFilt, 47, 50, 53, 50, pconfigx);

        FloatM1D rawMainEnvelope;
        MD_MATH.Envelope(complexIn, rawMainEnvelope);
        rawMainEnvelope = CONV.VoltsTodBm((rawMainEnvelope) / MATH.Sqrt(2.0) + 1e-18, 50.0);

        FloatM1D markEnvel(rawMainEnvelope.GetSize());
        markEnvel                                                                  = NAN;
        markEnvel.Slice(burstStartLocation, burstStartLocation + burstSamples - 1) = MATH.Max(rawMainEnvelope) - 100.0;

        pconfigx.yaxisconfig.Label = "Power [dBm]";
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "Raw Envelope", "rawenvelope", rawMainEnvelope, 0, 51, 46, 50,
                                    pconfigx);
        pconfigx.dataconfig.Type = SCATTER_PLOT;
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "Raw Envelope", "burstUsed", markEnvel, 0, 51, 46, 50,
                                    pconfigx);

        pconfigx.dataconfig.Type   = LINE_PLOT;
        envelope                   = CONV.VoltsTodBm(MATH.Sqrt(envelope) / MATH.Sqrt(2.0) + 1e-18, 50.0);
        pconfigx.yaxisconfig.Label = "Power [dBm]";
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "Analysis Envelope", "envelope", envelope, 0, 0, 46, 50,
                                    pconfigx);

        gfskSpectrum               = CONV.VoltsTodBm(MATH.Sqrt(gfskSpectrumShift / 2.0) + 1e-18, 50.0);
        pconfigx.yaxisconfig.Label = "Power [dBm]";
        VSAPlotter::PLOT.LockedLine("BtDemod_" + plotTag, "SpectrumHeader", "spectrum", gfskSpectrum, 47, 0, 25, 50,
                                    pconfigx);

        // spectrumSlot = CONV.VoltsTodBm(MATH.Sqrt(spectrumSlotShift/2.0)+1e-18,
        // 50.0);
        // pconfigx.yaxisconfig.Label = "Power [dBm]";
        // VSAPlotter::PLOT.LockedLine("BtDemod_"+plotTag, "SpectrumSlot",
        // "spectrum",spectrumSlot, 47, 50, 25, 50,pconfigx);

        StringS htmlText;
        char    buff[1000];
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

        // deviation
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">RMS "
                    "Deviation (KHz)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", rmsDeviation[*iter].GetScalarValue() / 1e3);
            htmlText += buff;
        }
        htmlText += "</tr></font>";
        htmlText += "<font color=\"white\">";
        // ferr
        htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Frequency "
                    "Error (Hz)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", ferror[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr>";

        htmlText += "</tr></font>";
        htmlText += "<font color=\"white\">";

        // initial freq
        htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Initial "
                    "Carrier Error (Hz)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", averageFreq[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr>";
        htmlText += "</tr>";

        // Mag error (rms)
        htmlText += "<tr><td nowrap=\"nowrap\">Header Power (dBm)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", powerHeaderDbm[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr>";

        htmlText += "</tr>";
        htmlText += "</font></tbody></table></body></html>";

        VSAPlotter::PLOT.LockedHTML("BtDemod_" + plotTag, "Results", htmlText, 73, 0, 28, 50);
    }

    // VSAPlotter::PLOT.BasicLine("BtDemod_"+plotTag, "demodFull",
    // "demodTime",demodTime);
    // VSAPlotter::PLOT.BasicLine("BtDemod_"+plotTag, "deciData",
    // "demoddeci",sampledDeci);
    // printf("Plotted\n");
    return (returnData);
}
// BluetoothData ModDemodBluetooth::AnalyzeBluetoothCapture(FloatM1D &complexIn,
// const FloatS &samplingRate, const BtPacketType &packetType, const UnsignedS1D
// &syncSequence, const BoolS &enableSymTiming, const BoolS &enablePulseSearch,
// const BoolS &enablePlots, const StringS &plotTag)
//{
//
//    BluetoothData results;
//    FloatM1D complexInFilter = complexIn;
//
//    //Apply the measure filter
//    ApplyGfskMeasureFilter(complexInFilter, samplingRate);
//
//
//    return(results);
//}

IntM ModDemodBluetooth::FindBursts(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate, FloatM2D &cplxBurstsOut,
                                   UnsignedM1D &burstDurationOut, UnsignedM1D &numSlotsOut)
{

    IntM numBursts;

    int NumSites = ActiveSites.GetNumSites();

    if (cplxTimeDomainIn.GetSize() < 2)
    {
        fprintf(stderr, "Bluetooth::FindBursts:: ERROR, input array is empty!\n");
        return (-1);
    }

    std::vector<bt_burst_iso_data> bt_data;
    std::vector<pthread_t>         demod_thread;
    std::vector<pthread_attr_t>    demod_thread_attrib;

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;
    double *not_needed = NULL;

    bt_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {

        bt_data[sitecount].cplxCapNelm = cplxTimeDomainIn[*siterator].GetSize();
        bt_data[sitecount].sampleRate  = sampleRate;

        bt_data[sitecount].cplxCap = NULL;

        if (bt_data[sitecount].cplxCapNelm)
            cplxTimeDomainIn[*siterator].GetPointers(bt_data[sitecount].cplxCap, not_needed);

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount],
                                          do_bt_burst_isolator, &bt_data[sitecount]);
        }
        else
        {
            do_bt_burst_isolator(&bt_data[sitecount]);
        }
    }

    int maxBursts    = 0; // max burst over all the sites
    int maxBurstSize = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);
        numBursts[*siterator] = bt_data[sitecount].BurstsOut.size();

        if (numBursts[*siterator] > maxBursts)
            maxBursts = numBursts[*siterator];

        for (int i = 0; i < bt_data[sitecount].BurstsOut.size(); i++)
        {
            if (bt_data[sitecount].BurstsOut[i].burstTime.size() > maxBurstSize)
            {
                maxBurstSize = bt_data[sitecount].BurstsOut[i].burstTime.size();
            }
        }
    }

    // printf("Max Bursts = %i   Max Burst Len = %i\n", maxBursts, maxBurstSize);

    cplxBurstsOut.Resize(maxBursts, maxBurstSize * 2,
                         SV_CONTENT_LOSE); //*2 for complex
    burstDurationOut.Resize(maxBursts, SV_CONTENT_LOSE);
    numSlotsOut.Resize(maxBursts, SV_CONTENT_LOSE);

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        for (int i = 0; i < bt_data[sitecount].BurstsOut.size(); i++)
        {
            burstDurationOut[*siterator][i] = bt_data[sitecount].BurstsOut[i].duration;
            numSlotsOut[*siterator][i]      = bt_data[sitecount].BurstsOut[i].numSlots;

            double *data, *nocare;
            cplxBurstsOut[*siterator][i].GetPointers(data, nocare);
            // copy the burst
            for (int j = 0; j < bt_data[sitecount].BurstsOut[i].burstTime.size(); j++)
            {
                data[j * 2]     = std::real(bt_data[sitecount].BurstsOut[i].burstTime[j]);
                data[j * 2 + 1] = std::imag(bt_data[sitecount].BurstsOut[i].burstTime[j]);
            }
        }
    }
    return (numBursts);
}

//////////
BluetoothLeDemodOptions::BluetoothLeDemodOptions()
{

    numberOfBurstsToAnalyze = -1;
    burstStartOffset        = 0;
    disablePacketLengthMask = false;
    symbolRate              = BTLE_SYM_RATE_1M;
}

BluetoothLeDemodResults::BluetoothLeDemodResults() {}

FloatM BluetoothLeDemodResults::GetF0Average()
{
    FloatM avgf = 0;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (NumBurstsAnalyzed[*siterator] > 0)
            avgf[*siterator] = MATH.Average(F0[*siterator].Slice(0, NumBurstsAnalyzed[*siterator] - 1));
    }
    return (avgf);
}

FloatM BluetoothLeDemodResults::GetAverageBurstPower()
{
    FloatM1D powerval(BurstPower);
    FloatM1D sc(BurstPower.GetSize(), 10.0);
    powerval = MATH.Pow(sc, BurstPower / 10.0);
    // FloatM avgpow = MATH.Average(powerval);

    FloatM avgpow = 0;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (NumBurstsAnalyzed[*siterator] > 0)
            avgpow[*siterator] = MATH.Average(powerval[*siterator].Slice(0, NumBurstsAnalyzed[*siterator] - 1));
    }
    avgpow = MATH.Log(avgpow + 1e-18) * 10.0;
    return (avgpow);
}
FloatM BluetoothLeDemodResults::GetPeakBurstPower()
{
    FloatM1D powerval(BurstPeakPower);

    FloatM peakpow = 0;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (NumBurstsAnalyzed[*siterator] > 0)
            peakpow[*siterator] = MATH.Max(powerval[*siterator].Slice(0, NumBurstsAnalyzed[*siterator] - 1));
    }

    return (peakpow);
}

FloatM BluetoothLeDemodResults::GetMaximumDriftRate() { return (MATH.Max(MATH.Abs(MaxDriftPer50us))); }
FloatM BluetoothLeDemodResults::GetMaximumDriftFromF0() { return (MATH.Max(MATH.Abs(MaxDriftFromPreamble))); }
FloatM BluetoothLeDemodResults::GetMaximumFn()
{
    if (Fn.GetSize() == 0)
        return (0);
    return (MATH.Max(Fn));
}
FloatM BluetoothLeDemodResults::GetMinimumFn()
{
    if (Fn.GetSize() == 0)
        return (0);
    return (MATH.Min(Fn));
}
FloatM BluetoothLeDemodResults::GetDeltaF1Average()
{
    FloatM Df1a  = 0.0;
    BoolM  mixed = IsMixedPacketAnalysis();

    FloatM avgval = 0.0;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        // printf("\n\n");
        //  dFxMaxNumValuesPerBurst[*siterator].Print();
        //  if(mixed[*siterator])
        //  {
        int numburst       = NumBurstsAnalyzed[*siterator];
        avgval[*siterator] = 0.0;
        int counter        = 0;
        for (int i = 0; i < numburst; i++)
        {
            if (PacketType[*siterator][i] == 1)
            {

                //     printf("FdxPerBurstz = %u\n",
                //     dFxMaxNumValuesPerBurst[*siterator][i]);
                if (dFxMaxNumValuesPerBurst[*siterator][i] > 0)
                    avgval[*siterator] +=
                        MATH.Sum(dFxMaxValues[*siterator][i].Slice(0, dFxMaxNumValuesPerBurst[*siterator][i] - 1));

                counter += dFxMaxNumValuesPerBurst[*siterator][i]; // dFxMaxValues[*siterator][i].GetSize();
            }
        }
        if (counter > 0)
            avgval[*siterator] /= counter;
        //  }else
        //  {
        // Only accumulate if we are packet type 1.
        //      if(PacketType[*siterator].GetSize()>0)
        //     {
        //         if(PacketType[*siterator][0] == 1)
        //            avgval[*siterator] = MATH.Average(dFxMaxValues[*siterator]);
        //    }
        // }
    }
    Df1a = avgval;
    return (Df1a);
}

FloatM BluetoothLeDemodResults::GetMaxdFx(const int &pduType)
{
    FloatM maxval = 0.0;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        int numburst = NumBurstsAnalyzed[*siterator];

        for (int i = 0; i < numburst; i++)
        {
            if (PacketType[*siterator][i] == pduType)
            {
                double localmax = 0.0;
                if (dFxMaxNumValuesPerBurst[*siterator][i] > 0)
                {
                    localmax =
                        MATH.Max(dFxMaxValues[*siterator][i].Slice(0, dFxMaxNumValuesPerBurst[*siterator][i] - 1));
                    if (localmax > maxval[*siterator])
                        maxval[*siterator] = localmax;
                }
            }
        }
    }

    return (maxval);
}
FloatM BluetoothLeDemodResults::GetMindFx(const int &pduType)
{
    FloatM minval = 0.0;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        int numburst = NumBurstsAnalyzed[*siterator];

        for (int i = 0; i < numburst; i++)
        {
            if (PacketType[*siterator][i] == pduType)
            {
                double localmax = 0.0;
                if (dFxMaxNumValuesPerBurst[*siterator][i] > 0)
                {
                    localmax =
                        MATH.Min(dFxMaxValues[*siterator][i].Slice(0, dFxMaxNumValuesPerBurst[*siterator][i] - 1));
                    if (minval[*siterator] == 0.0)
                        minval[*siterator] = localmax;
                    if (localmax < minval[*siterator])
                        minval[*siterator] = localmax;
                }
            }
        }
    }

    return (minval);
}

FloatM BluetoothLeDemodResults::GetMaximumDeltaF1Max() { return (GetMaxdFx(1)); }
FloatM BluetoothLeDemodResults::GetMinimumDeltaF1Max() { return (GetMindFx(1)); }
FloatM BluetoothLeDemodResults::GetDeltaF2Max99p9Pct()
{

    FloatM val   = 0.0;
    BoolM  ismix = IsMixedPacketAnalysis();
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        if (ismix[*siterator])
        {
            fprintf(stderr, "BluetoothLeDemodResults::GetDeltaF2Max99p9Pct()->API "
                            "not supported for Mixed packet analysis. Mixed PDU "
                            "types found in the capture\n");
            continue;
        }

        int numburst    = NumBurstsAnalyzed[*siterator];
        int totalNumber = 0;
        for (int i = 0; i < numburst; i++)
        {
            if (PacketType[*siterator][i] == 2)
            {
                totalNumber += dFxMaxNumValuesPerBurst[*siterator][i];
            }
        }
        // printf("TotalNumber Of elements = %i\n", totalNumber);
        int excludes = (int)ceil(0.001 * (double)totalNumber);
        //  printf("Exclude for 99.9pct = %i\n", excludes);

        std::vector<double> dfxvals;
        dfxvals.reserve(totalNumber);
        //  printf("reserved\n");
        for (int i = 0; i < numburst; i++)
        {
            if (PacketType[*siterator][i] == 2)
            {
                if (dFxMaxNumValuesPerBurst[*siterator][i] > 0)
                {
                    for (int j = 0; j < dFxMaxNumValuesPerBurst[*siterator][i]; j++)
                    {

                        dfxvals.push_back(dFxMaxValues[*siterator][i][j]);
                    }
                }
            }
        }
        //   printf("sort\n");
        std::sort(dfxvals.begin(), dfxvals.end());

        int exindex = excludes; //-1
        if (exindex < dfxvals.size())
            val[*siterator] = dfxvals[exindex];

        //  printf("99pctValue = %f\n", val[*siterator].GetScalarValue() );
    }

    return (val);
}

FloatM BluetoothLeDemodResults::GetMaximumDeltaF2Max() { return (GetMaxdFx(2)); }
FloatM BluetoothLeDemodResults::GetMinimumDeltaF2Max() { return (GetMindFx(2)); }
void   BluetoothLeDemodResults::PlotEyeDiagram(const int &burstNum, const StringS &plotTag)
{

    // FloatM2D DemodSignal; ///<Demodulated bluetooth packet array for each
    // detected burst. [burstNumberIndex][burstArrayIndex]
    //  BurstStartIndices
    //  DemodSignal
    // GetNumberOfBurstsAnalyzed

    //  PduLengthOctets

    int offs = 16;

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        int i = burstNum % NumBurstsAnalyzed[*siterator];

        // printf("DemodSignalSize = %i\n", DemodSignal[SITE_1][i].GetSize());
        // printf("Burst start index = %i\n", PduStartIndex[SITE_1][i]);
        int del = 0;

        if (PacketType[*siterator][i] == 2)
        {
            offs = OversamplingRatio;
            del  = (int)OversamplingRatio / 2;
        }
        else
        {
            offs = OversamplingRatio * 4;
            del  = OversamplingRatio * 3 + OversamplingRatio / 2;
        }

        int samples = (PduLengthOctets[*siterator][i]) * 8 * OversamplingRatio;

        int slices = (int)floor((samples - (PduStartIndex[*siterator][i] + del)) / (offs));

        FloatS1D eyeArray(slices * samples * 2);

        // printf("Slices = %i\n", slices);
        for (int j = 0; j < slices; j++)
        {

            VSAPlotter::PLOT.BasicLine(
                "PlotEyeDiagram", "testing", "demodSignal_" + CONV.IntToString(j) + CONV.IntToString(i),
                DemodSignal[*siterator][i].Slice(j * offs + (PduStartIndex[*siterator][i] + del + 0),
                                                 offs * j + offs + (PduStartIndex[*siterator][i] + del) + 0));
        }
    }
}

FloatM BluetoothLeDemodResults::GetDeltaF2Average()
{
    FloatM Df2a  = 0.0;
    BoolM  mixed = IsMixedPacketAnalysis();

    FloatM avgval = 0.0;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        // if(mixed[*siterator])
        //  {
        int numburst       = NumBurstsAnalyzed[*siterator];
        avgval[*siterator] = 0.0;
        int counter        = 0;
        for (int i = 0; i < numburst; i++)
        {
            if (PacketType[*siterator][i] == 2)
            {

                if (dFxMaxNumValuesPerBurst[*siterator][i] > 0)
                    avgval[*siterator] +=
                        MATH.Sum(dFxMaxValues[*siterator][i].Slice(0, dFxMaxNumValuesPerBurst[*siterator][i] - 1));

                // counter+=dFxMaxValues[*siterator][i].GetSize();
                counter += dFxMaxNumValuesPerBurst[*siterator][i];
            }
        }
        if (counter > 0)
            avgval[*siterator] /= counter;
        //  }else
        //  {
        // Only accumulate if we are packet type 1.
        //      if(PacketType[*siterator].GetSize()>0)
        //     {
        //          if(PacketType[*siterator][0] == 2)
        //              avgval[*siterator] = MATH.Average(dFxMaxValues[*siterator]);
        //     }
        // }
    }
    Df2a = avgval;
    return (Df2a);
}
FloatM BluetoothLeDemodResults::GetMaximumF1F0Delta()
{

    //  FloatM2D Fn; [site][burst][n]

    UnsignedS sz = Fn.GetSize(2);
    FloatM1D  deltaz(sz, 0.0);

    if (sz != 0)
    {
        for (int i = 0; i < sz; i++)
        {
            if (Fn[i].GetSize() > 1)
            {
                FloatM value = 0.0;

                value = Fn[i][1] - Fn[i][0];

                deltaz.SetValue(i, value);
            }
        }
        return (MATH.Max(MATH.Abs(deltaz)));
    }
    else
        return (0.0);
}
UnsignedM BluetoothLeDemodResults::GetNumberOfBurstsAnalyzed() { return (NumBurstsAnalyzed); }
BoolM     BluetoothLeDemodResults::IsMixedPacketAnalysis()
{
    IntS  delta     = 0; // = MATH.Max(PacketType) - MATH.Min(PacketType);
    BoolM returnVal = false;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (NumBurstsAnalyzed[*siterator] > 0)
            delta = IntS((int)MATH.Max(PacketType[*siterator].Slice(0, NumBurstsAnalyzed[*siterator] - 1)) -
                         (int)MATH.Min(PacketType[*siterator].Slice(0, NumBurstsAnalyzed[*siterator] - 1)));
        if (delta > 0)
            returnVal[*siterator] = true;
    }

    return (returnVal);
}

IntS ModDemodBluetooth::LeDemodulation(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate,
                                       BluetoothLeDemodResults &results, const BluetoothLeDemodOptions &optionArgs,
                                       const BoolS &enablePlots, const StringS &plotTag)
{
    // TIME.StartTimer();
    int NumSites = ActiveSites.GetNumSites();

    if (cplxTimeDomainIn.GetSize() < 2)
    {
        fprintf(stderr, "Bluetooth::LeDemodulation:: ERROR, input array is empty!\n");
        return (-1);
    }
    std::vector<bt_le_demod_data> bt_data;
    std::vector<pthread_t>        demod_thread;
    std::vector<pthread_attr_t>   demod_thread_attrib;
    // std::vector<wFft> fftAlgos;
    wFft fftAlgorith;

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginAccess.GetExecutionMode();
    if ((mode == MODE_PARALLEL && NumSites > 1) || (mode == MODE_PARALLEL_STATIC && NumSites >1))
        threadit = true;

    double *not_needed = NULL;

    bt_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    double srate = 1e6;
    if (optionArgs.symbolRate == BTLE_SYM_RATE_2M)
        srate = 2e6;

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {

        bt_data[sitecount].cplxCapNelm          = cplxTimeDomainIn[*siterator].GetSize();
        bt_data[sitecount].sampleRate           = sampleRate;
        bt_data[sitecount].burstStart           = optionArgs.burstStartOffset.GetScalarValue();
        bt_data[sitecount].burstsToAnalyze      = optionArgs.numberOfBurstsToAnalyze.GetScalarValue();
        bt_data[sitecount].disablePduLengthMask = optionArgs.disablePacketLengthMask;
        bt_data[sitecount].symbolRate           = srate;
        bt_data[sitecount].fftAlgo              = &fftAlgorith; //&fftAlgos[sitecount];

        bt_data[sitecount].cplxCap = NULL;

    // printf("cplxCapNelm %i sampleRate %f burstStart %i burstsToAnalyze %i disablePduLengthMask %i symbolRate %f \n", (int)cplxTimeDomainIn[*siterator].GetSize(), (double)sampleRate, (int)optionArgs.burstStartOffset.GetScalarValue(), (int)optionArgs.numberOfBurstsToAnalyze.GetScalarValue(), (int)optionArgs.disablePacketLengthMask, srate);

        if (bt_data[sitecount].cplxCapNelm)
            cplxTimeDomainIn[*siterator].GetPointers(bt_data[sitecount].cplxCap, not_needed);

        if (threadit)
        {
            //  TIME.StartTimer();
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount],
                                          do_bt_le_demodulation, &bt_data[sitecount]);
            //  FloatS kick =   TIME.StopTimer()/1ms;
            //  kick.Print();
            // printf("Thred\n");
        }
        else
        {
            do_bt_le_demodulation(&bt_data[sitecount]);
        }
    }

    unsigned maxNumBurstsAnalyzed = 0;
    unsigned maxNumCcf            = 0;
    unsigned maxNumdFx            = 0;
    unsigned maxnumFn             = 0;
    unsigned maxnumDriftPer50us   = 0;
    unsigned maxDemodFskSz        = 0;

    // printf("\njouin\n");

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        //  printf("Before Results\n");

        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);

        if (bt_data[sitecount].burstsAnalyzed > maxNumBurstsAnalyzed)
            maxNumBurstsAnalyzed = bt_data[sitecount].burstsAnalyzed;

        if (results.dFxMaxNumValuesPerBurst.GetSize() < maxNumBurstsAnalyzed)
            results.dFxMaxNumValuesPerBurst.Resize(maxNumBurstsAnalyzed, SV_CONTENT_KEEP);

        if (results.FxCcfNumValuesPerBurst.GetSize() < maxNumBurstsAnalyzed)
            results.FxCcfNumValuesPerBurst.Resize(maxNumBurstsAnalyzed, SV_CONTENT_KEEP);

        if (results.FnNumValuesPerBurst.GetSize() < maxNumBurstsAnalyzed)
            results.FnNumValuesPerBurst.Resize(maxNumBurstsAnalyzed, SV_CONTENT_KEEP);

        if (results.DriftPer50usNumValuesPerBurst.GetSize() < maxNumBurstsAnalyzed)
            results.DriftPer50usNumValuesPerBurst.Resize(maxNumBurstsAnalyzed, SV_CONTENT_KEEP);

        for (int i = 0; i < bt_data[sitecount].burstsAnalyzed; i++)
        {
            results.FxCcfNumValuesPerBurst[*siterator][i] = bt_data[sitecount].demodData[i].Fxccf.size();
            if (bt_data[sitecount].demodData[i].Fxccf.size() > maxNumCcf)
                maxNumCcf = bt_data[sitecount].demodData[i].Fxccf.size();

            results.dFxMaxNumValuesPerBurst[*siterator][i] = bt_data[sitecount].demodData[i].dFxMaxValues.size();
            if (bt_data[sitecount].demodData[i].dFxMaxValues.size() > maxNumdFx)
                maxNumdFx = bt_data[sitecount].demodData[i].dFxMaxValues.size();

            results.FnNumValuesPerBurst[*siterator][i] = bt_data[sitecount].demodData[i].Fn.size();
            if (bt_data[sitecount].demodData[i].Fn.size() > maxnumFn)
                maxnumFn = bt_data[sitecount].demodData[i].Fn.size();

            results.DriftPer50usNumValuesPerBurst[*siterator][i] = bt_data[sitecount].demodData[i].driftPer50us.size();
            if (bt_data[sitecount].demodData[i].driftPer50us.size() > maxnumDriftPer50us)
                maxnumDriftPer50us = bt_data[sitecount].demodData[i].driftPer50us.size();

            if (bt_data[sitecount].demodData[i].demodfsk.size() > maxDemodFskSz)
                maxDemodFskSz = bt_data[sitecount].demodData[i].demodfsk.size();
        }
#if 0       
        printf("Number of Bursts analyzed = %i\n", bt_data[sitecount].burstsAnalyzed);
        for(int i = 0;i<bt_data[sitecount].burstsAnalyzed;i++)
        {
            printf("Burst Number %i\n", i);
            printf("    PDU Type = %i\n", bt_data[sitecount].demodData[i].pduType);
            printf("    PDU Len = %i\n", bt_data[sitecount].demodData[i].pduLengthOctets);
            printf("    Preamble Start = %i\n", bt_data[sitecount].demodData[i].preambleStartIndex);
            printf("    Burst Start = %i\n", bt_data[sitecount].demodData[i].burstStartIndex);
            printf("    F0 = %f\n", bt_data[sitecount].demodData[i].f0);
            
            
            if(bt_data[sitecount].demodData[i].pduType == 1)
            {
            
                 printf("    delta F1 Average = %f\n", bt_data[sitecount].demodData[i].dFxAverage);
                 printf("   *F1CCF[%i]:      ",bt_data[sitecount].demodData[i].Fxccf.size() );
                 for(int j = 0;j<bt_data[sitecount].demodData[i].Fxccf.size();j++)
                 {
                    printf("  %f  ", bt_data[sitecount].demodData[i].Fxccf[j]);
                 
                 
                 }
                 printf("\n");
                printf("   *deltaF1Max[%i]: ", bt_data[sitecount].demodData[i].dFxMaxValues.size());
                 for(int j = 0;j<bt_data[sitecount].demodData[i].dFxMaxValues.size();j++)
                 {
                    printf("  %f  ", bt_data[sitecount].demodData[i].dFxMaxValues[j]);
                 
                 
                 }
                 printf("\n");
            }else
            {
            
                 printf("    delta F2 Average = %f\n", bt_data[sitecount].demodData[i].dFxAverage);
                 printf("   *F2CCF[%i]:      ",bt_data[sitecount].demodData[i].Fxccf.size() );
                 for(int j = 0;j<bt_data[sitecount].demodData[i].Fxccf.size();j++)
                 {
                    printf("  %f  ", bt_data[sitecount].demodData[i].Fxccf[j]);
                 
                 
                 }
                 printf("\n");
                printf("   *deltaF2Max[%i]: ", bt_data[sitecount].demodData[i].dFxMaxValues.size());
                 for(int j = 0;j<bt_data[sitecount].demodData[i].dFxMaxValues.size();j++)
                 {
                    printf("  %f  ", bt_data[sitecount].demodData[i].dFxMaxValues[j]);
                 
                 
                 }
                 printf("\n");
                  printf("   *FN[%i]: ", bt_data[sitecount].demodData[i].Fn.size());
                 for(int j = 0;j<bt_data[sitecount].demodData[i].Fn.size();j++)
                 {
                    printf("  %f  ", bt_data[sitecount].demodData[i].Fn[j]);
                 
                 
                 }
                          
            
            }
            
            
        
            printf("\n\n");
        
        }

#endif
    }

    //  printf("Max Num Bursts Across Sites = %u\n", maxNumBurstsAnalyzed);
    //  printf("Max Num Ccf Values Across All Bursts and Sites = %u\n",
    //  maxNumCcf);
    //  printf("Max Num dFx Values Across All Bursts and Sites = %u\n",
    //  maxNumdFx);
    //  printf("Max Num Fn Values Across All Bursts and Sites = %u\n",  maxnumFn);
    //  printf("Max Num Drift/50us Values Across All Bursts and Sites = %u\n",
    //  maxnumDriftPer50us);

    // Box all output arrays
    results.PduStartIndex.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.PduLengthOctets.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.F0.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.MaxDriftFromPreamble.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.MaxDriftPer50us.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    // results.BurstPower.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.BurstPeakPower.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.PacketType.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.dFxAverage.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.FxCcf.Resize(maxNumBurstsAnalyzed, maxNumCcf, SV_CONTENT_LOSE);
    results.dFxMaxValues.Resize(maxNumBurstsAnalyzed, maxNumdFx, SV_CONTENT_LOSE);
    results.Fn.Resize(maxNumBurstsAnalyzed, maxnumFn, SV_CONTENT_LOSE);
    results.DriftPer50us.Resize(maxNumBurstsAnalyzed, maxnumDriftPer50us, SV_CONTENT_LOSE);
    results.BurstPower.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.BurstPeakPower.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.BurstStartIndices.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.BurstDuration.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.DemodSignal.Resize(maxNumBurstsAnalyzed, maxDemodFskSz, SV_CONTENT_LOSE);
    results.syncStartIndices.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);

    results.OversamplingRatio = (unsigned)MATH.Round(sampleRate / srate);

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {

        results.NumBurstsAnalyzed[*siterator] = bt_data[sitecount].burstsAnalyzed;

        double *  f0p, *bop, *dfxp, *driftp50ptr, *driftpptr;
        double *  bpp;
        double *  jp;
        unsigned *pktp, *jup;
        unsigned *pduPtr;
        unsigned *indicesp, *durationp;
        unsigned *syncindices;
        unsigned *pduStartPtr;
        results.PduStartIndex[*siterator].GetPointers(pduStartPtr, jup);
        results.PduLengthOctets[*siterator].GetPointers(pduPtr, jup);
        results.F0[*siterator].GetPointers(f0p, jp);
        results.BurstPower[*siterator].GetPointers(bop, jp);
        results.BurstPeakPower[*siterator].GetPointers(bpp, jp);
        results.BurstStartIndices[*siterator].GetPointers(indicesp, jup);
        results.BurstDuration[*siterator].GetPointers(durationp, jup);
        results.PacketType[*siterator].GetPointers(pktp, jup);
        results.dFxAverage[*siterator].GetPointers(dfxp, jp);
        results.MaxDriftPer50us[*siterator].GetPointers(driftp50ptr, jp);
        results.MaxDriftFromPreamble[*siterator].GetPointers(driftpptr, jp);
        results.syncStartIndices[*siterator].GetPointers(syncindices, jup);
        for (int bnum = 0; bnum < results.NumBurstsAnalyzed[*siterator]; bnum++)
        {
            pduPtr[bnum]      = bt_data[sitecount].demodData[bnum].pduLengthOctets;
            pduStartPtr[bnum] = bt_data[sitecount].demodData[bnum].pduStartIndex;
            f0p[bnum]         = bt_data[sitecount].demodData[bnum].f0;
            bop[bnum]         = bt_data[sitecount].demodData[bnum].burstPower;
            bpp[bnum]         = bt_data[sitecount].demodData[bnum].burstPeakPower;
            pktp[bnum]        = bt_data[sitecount].demodData[bnum].pduType;
            indicesp[bnum]    = bt_data[sitecount].demodData[bnum].burstStartIndex;
            durationp[bnum]   = bt_data[sitecount].demodData[bnum].burstDuration;
            dfxp[bnum]        = bt_data[sitecount].demodData[bnum].dFxAverage;
            driftp50ptr[bnum] = bt_data[sitecount].demodData[bnum].maxDriftPer50us;
            driftpptr[bnum]   = bt_data[sitecount].demodData[bnum].maxDriftFromPreamble;
            syncindices[bnum] = bt_data[sitecount].demodData[bnum].preambleStartIndex;
            //    (bnum,  bt_data[sitecount].demodData[bnum].f0);
            //    results.F0[*siterator].SetValue(bnum,
            //    bt_data[sitecount].demodData[bnum].f0);

            double *tp;
            if (results.DemodSignal[*siterator].GetSize() > 0)
            {
                results.DemodSignal[*siterator][bnum].GetPointers(tp, jp);
                for (int i = 0; i < bt_data[sitecount].demodData[bnum].demodfsk.size(); i++)
                {
                    tp[i] = bt_data[sitecount].demodData[bnum].demodfsk[i];
                }
            }

            if (results.Fn[*siterator].GetSize() > 0)
            {
                results.Fn[*siterator][bnum].GetPointers(tp, jp);
                for (int i = 0; i < bt_data[sitecount].demodData[bnum].Fn.size(); i++)
                {
                    tp[i] = bt_data[sitecount].demodData[bnum].Fn[i];
                }
            }

            if (results.DriftPer50us[*siterator].GetSize() > 0)
            {
                results.DriftPer50us[*siterator][bnum].GetPointers(tp, jp);
                for (int i = 0; i < bt_data[sitecount].demodData[bnum].driftPer50us.size(); i++)
                {
                    tp[i] = bt_data[sitecount].demodData[bnum].driftPer50us[i];
                }
            }

            if (results.FxCcf[*siterator].GetSize() > 0)
            {
                results.FxCcf[*siterator][bnum].GetPointers(tp, jp);
                for (int i = 0; i < bt_data[sitecount].demodData[bnum].Fxccf.size(); i++)
                {
                    tp[i] = bt_data[sitecount].demodData[bnum].Fxccf[i];
                }
            }

            if (results.dFxMaxValues[*siterator].GetSize() > 0)
            {
                results.dFxMaxValues[*siterator][bnum].GetPointers(tp, jp);
                for (int i = 0; i < bt_data[sitecount].demodData[bnum].dFxMaxValues.size(); i++)
                {
                    tp[i] = bt_data[sitecount].demodData[bnum].dFxMaxValues[i];
                }
            }
        }
    }
    //    FloatS stopp = TIME.StopTimer()/1ms;
    // printf("Copy Time = ");
    // stopp.Print();

    if (enablePlots)
    {
        BluetoothLeDemodPlotData plotdata;
        plotdata.demodResults = results;
        plotdata.cplxTime     = cplxTimeDomainIn;
        PlotLeInfoTab(plotdata, plotTag);
    }

    return (0);
}
IntS ModDemodBluetooth::LeDemodulation(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate,
                                       BluetoothLeDemodResults &results, const BoolS &enablePlots,
                                       const StringS &plotTag)
{
    BluetoothLeDemodOptions optionArgs;
    return (LeDemodulation(cplxTimeDomainIn, sampleRate, results, optionArgs, enablePlots, plotTag));
}

///////////////////////////////////////
void ModDemodBluetooth::PlotBrInfoTab(BluetoothBrDemodPlotData &plotData, const StringS &plotTag)
{

    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black
    VSAPlotter::PlotConfiguration pconfigx = VSAPlotter::PLOT.GetConfigLine();
    pconfigx.yaxisconfig.Label             = "Burst Power [dBm]";
    pconfigx.xaxisconfig.Label             = "Burst Number";

    //      pconfigx.xaxisconfig.SetTicks(0,
    //      plotData.demodResults.BurstPower.GetSize());

    FloatM maxEnvelope = MATH.Max(plotData.demodResults.envelope);

    if (plotData.demodResults.envelope.GetSize() >= plotData.demodResults.demodfsk.GetSize())
    {
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {

            for (int i = 0; i < plotData.demodResults.demodfsk.GetSize(); ++i)
            {
                if (plotData.demodResults.envelope[*iter][i] < maxEnvelope[*iter] / 32)
                    plotData.demodResults.demodfsk[*iter][i] = 0.0;
            }
        }
    }

    VSAPlotter::PLOT.LockedLine("BtBrDemod_" + plotTag, "Deviation", "Dev", plotData.demodResults.demodfsk, 0, 0, 69,
                                50, pconfigx);
    VSAPlotter::PLOT.LockedLine(
        "BtBrDemod_" + plotTag, "Envelope", "Env",
        10.0 * MATH.Log(plotData.demodResults.envelope * plotData.demodResults.envelope * 10.0 + 1e-20), 0, 51, 69, 50,
        pconfigx);

    //  pconfigx.yaxisconfig.Label = "F0 [Hz]";
    //   VSAPlotter::PLOT.LockedLine("BtLeDemod_"+plotTag, "F0",
    //   "F0",plotData.demodResults.F0,offsetx, 25, 25, 25, pconfigx);

    ////Do the text

    StringS htmlText;
    char    buff[1000];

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

    //       htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Bursts
    //       Detected</td>";
    //        for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //        {
    //            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>",
    //            plotData.demodResults.NumBurstsAnalyzed[*iter].GetScalarValue());
    //            htmlText += buff;
    //        }
    //        htmlText += "</tr></font>";
    //
    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">PDU Type</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>", plotData.demodResults.pduType[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Analysis "
                "Blocks (8 Bit)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>",
                 plotData.demodResults.numBlocksAnalyzed[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Analysis "
                "Blocks Drift (10 Bit)</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>",
                 plotData.demodResults.numBlocksAnalyzedDrift[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    //        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Avg
    //        Burst Power [dBm] </td>";
    //        FloatM bp = plotData.demodResults.GetAverageBurstPower();
    //        for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //        {
    //            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
    //            bp[*iter].GetScalarValue());
    //            htmlText += buff;
    //        }
    //        htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">------</td>";

    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">------</td>");
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Avg "
                "Deviation [kHz] </td>";
    FloatM favg = plotData.demodResults.avgDeviation / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {

        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", favg[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Min "
                "Deviation [kHz] </td>";
    FloatM fmin = plotData.demodResults.minDeviation / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {

        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", fmin[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max "
                "Deviation [kHz] </td>";
    FloatM fmax = plotData.demodResults.maxDeviation / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {

        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", fmax[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max Drift "
                "Rate [kHz/50us] </td>";
    FloatM fdrift = plotData.demodResults.maxDriftPer50us / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", fdrift[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max Drift "
                "Rel To F0 [kHz] </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
                 plotData.demodResults.maxDriftRelativeToF0[*iter].GetScalarValue() / 1e3);
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Initial "
                "Carrier F Offset [kHz] </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
                 plotData.demodResults.F0[*iter].GetScalarValue() / 1e3);
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">------</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">------</td>");
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Drift "
                "Analysis Start Idx </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%i</td>",
                 plotData.demodResults.driftAnalysisStartIdx[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Drift "
                "Analysis Stop Idx </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%i</td>",
                 plotData.demodResults.driftAnalysisStopIdx[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

#if 0    
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max |F1-F0| [kHz/55us] </td>";
        FloatM f1f0= plotData.demodResults.GetMaximumF1F0Delta()/1KHz;
        for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", f1f0[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
 
 
     
        
         htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max |F0-Fn| [kHz] </td>";
        FloatM driftf0= plotData.demodResults.GetMaximumDriftFromF0()/1KHz;
        for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", driftf0[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>"; 

        
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max Fn [kHz] </td>";
        FloatM maxfn= plotData.demodResults.GetMaximumFn()/1KHz;
        for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", maxfn[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>"; 
        
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Min Fn [kHz] </td>";
        FloatM minfn= plotData.demodResults.GetMinimumFn()/1KHz;
        for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", minfn[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
#endif

    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";

    VSAPlotter::PLOT.LockedHTML("BtBrDemod_" + plotTag, "Results", htmlText, 70, 0, 30, 100);
}

/////////////////////////////////////////////////////////
void ModDemodBluetooth::PlotLeInfoTab(BluetoothLeDemodPlotData &plotData, const StringS &plotTag)
{

#if 0

    //General Results
  //  FloatM1D F0;
    //FloatM1D BurstPower;
    UnsignedM1D PacketType;
    
    UnsignedM NumBurstsAnalyzed;
    
    //Modulation Characteristics
    FloatM1D dFxAverage;
    FloatM2D FxCcf;
    FloatM2D dFxMaxValues; 
    
    //Drift
    FloatM2D Fn;
    FloatM2D DriftPer50us;
    FloatM1D MaxDriftPer50us;
    FloatM1D MaxDriftFromPreamble;

};

#endif
    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black
    VSAPlotter::PlotConfiguration pconfigx = VSAPlotter::PLOT.GetConfigLine();
    pconfigx.yaxisconfig.Label             = "Burst Power [dBm]";
    pconfigx.xaxisconfig.Label             = "Burst Number";

    pconfigx.xaxisconfig.SetTicks(0, plotData.demodResults.BurstPower.GetSize());

    int offsetx = 50;
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "BurstPower", "power", plotData.demodResults.BurstPower,
                                offsetx, 0, 25, 25, pconfigx);

    pconfigx.yaxisconfig.Label = "F0 [Hz]";
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "F0", "F0", plotData.demodResults.F0, offsetx, 25, 25, 25,
                                pconfigx);

    pconfigx.yaxisconfig.Label = "Drift [Hz]";
    pconfigx.plotconfig.Legend = PLOT_LEGEND_TOP;
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "Drift", "MAX|F(n)-F(n-5)|",
                                plotData.demodResults.MaxDriftPer50us, offsetx, 50, 25, 25, pconfigx);
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "Drift", "MAX|F0-Fn|",
                                plotData.demodResults.MaxDriftFromPreamble, offsetx, 50, 25, 25, pconfigx);

    pconfigx.yaxisconfig.Label = "Delta F1/2 Average [Hz]";
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "dFxAverage", "dFx Average", plotData.demodResults.dFxAverage,
                                offsetx, 75, 25, 25, pconfigx);

    pconfigx.yaxisconfig.Label = "MagError";
    //   VSAPlotter::PLOT.LockedLine("BtEDRDemod_"+plotTag, "magErrorVsSymbol",
    //   "magerr",MATH.Abs(plotData.magErrorVsSymbol),offsetx, 50, 25, 25,
    //   pconfigx);

    pconfigx.yaxisconfig.Label = "PhaseErrorDeg";
    //   VSAPlotter::PLOT.LockedLine("BtEDRDemod_"+plotTag, "phaseErrorVsSymbol",
    //   "phaseerr",MATH.Abs(plotData.phaseErrorVsSymbol),offsetx, 75, 25, 25,
    //   pconfigx);

    // plotData.powerEnvelope = MATH.Log(plotData.powerEnvelope * 10.0 + 1e-18) *
    // 10.0;
    //  VSAPlotter::PLOT.LockedLine("BtEDRDemod_"+plotTag, "powerEnvelope",
    //  "envelope",plotData.powerEnvelope,0, 75, 49, 25, pconfigx);

    // Do the envelope;
    FloatM1D envelope;
    MD_MATH.PowerEnvelope(plotData.cplxTime, envelope);
    envelope                   = MATH.Log(envelope * 10 + 1e-18) * 10;
    pconfigx.yaxisconfig.Label = "Power Envelope [dBm]";
    pconfigx.xaxisconfig.Label = "Sample";
    pconfigx.plotconfig.Legend = PLOT_NO_LEGEND;
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "powerEnvelope", "envelope", envelope, 0, 75, 49, 25, pconfigx);

    FloatM1D burstLocations(envelope.GetSize(), NAN);
    for (int i = 0; i < plotData.demodResults.BurstStartIndices.GetSize(); i++)
    {
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            UnsignedS st  = plotData.demodResults.BurstStartIndices[*siterator][i];
            UnsignedS dur = plotData.demodResults.BurstDuration[*siterator][i];

            burstLocations[*siterator].Slice(st, st + dur) = -100.0;
        }
    }
    // pconfigx.dataconfig.Type = SCATTER_PLOT;
    pconfigx.dataconfig.Type = LINE_PLOT;
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "powerEnvelope", "marker", burstLocations, 0, 75, 49, 25,
                                pconfigx);

    // F1/2CCF....linearize the data
    FloatML linearz; //(plotData.demodResults.FxCcf.GetSize());
    FloatML mark;
    int     cnt = 0;
    int     j   = 0;
    for (int i = 0; i < plotData.demodResults.FxCcf.GetSize(2); i++)
    {
        //   printf("\n*\n");

        for (j = 0; j < plotData.demodResults.FxCcf.GetSize(1); j++)
        {
            if (j == 0)
            {
                mark.PushBack(plotData.demodResults.FxCcf[i][j]);
            }
            else
                mark.PushBack(NAN);
            //  printf("$");
            linearz.PushBack(plotData.demodResults.FxCcf[i][j]);

            cnt++;
        }
    }
    if(linearz.GetSize()==0 && mark.GetSize()==0)
    {
        linearz.Resize(1, 0);
        mark.Resize(1, 0);
    }
    pconfigx.yaxisconfig.Label = "Frequency [Hz]";
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "FxCCF", "CCF", linearz, 0, 50, 49, 25, pconfigx);

    pconfigx.dataconfig.Type = SCATTER_PLOT;
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "FxCCF", "marker", mark, 0, 50, 49, 25, pconfigx);
    pconfigx.dataconfig.Type = LINE_PLOT;

    // DeltaF1/F2max   dFxMaxValues;
    linearz.Clear(); //(plotData.demodResults.FxCcf.GetSize());
    mark.Clear();
    ;
    cnt = 0;
    j   = 0;
    for (int i = 0; i < plotData.demodResults.dFxMaxValues.GetSize(2); i++)
    {
        //   printf("\n*\n");

        for (j = 0; j < plotData.demodResults.dFxMaxValues.GetSize(1); j++)
        {
            if (j == 0)
            {
                mark.PushBack(plotData.demodResults.dFxMaxValues[i][j]);
            }
            else
                mark.PushBack(NAN);
            //  printf("$");
            linearz.PushBack(plotData.demodResults.dFxMaxValues[i][j]);

            cnt++;
        }
    }
    if(linearz.GetSize()==0 && mark.GetSize()==0)
    {
        linearz.Resize(1, 0);
        mark.Resize(1, 0);
    }
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "dFxMax", "dFxMax", linearz, 0, 25, 49, 25, pconfigx);

    pconfigx.dataconfig.Type = SCATTER_PLOT;
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "dFxMax", "marker", mark, 0, 25, 49, 25, pconfigx);
    pconfigx.dataconfig.Type = LINE_PLOT;

    // FloatM2D Fn;
    linearz.Clear(); //(plotData.demodResults.FxCcf.GetSize());
    mark.Clear();
    ;
    cnt = 0;
    j   = 0;
    for (int i = 0; i < plotData.demodResults.Fn.GetSize(2); i++)
    {
        //   printf("\n*\n");

        for (j = 0; j < plotData.demodResults.Fn.GetSize(1); j++)
        {
            if (j == 0)
            {
                mark.PushBack(plotData.demodResults.Fn[i][j]);
            }
            else
                mark.PushBack(NAN);
            //  printf("$");
            linearz.PushBack(plotData.demodResults.Fn[i][j]);

            cnt++;
        }
    }
    if(linearz.GetSize()==0 && mark.GetSize()==0)
    {
        linearz.Resize(1, 0);
        mark.Resize(1, 0);
    }
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "dFxMax", "Fn", linearz, 0, 25, 49, 25, pconfigx);

    pconfigx.dataconfig.Type = SCATTER_PLOT;
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "dFxMax", "marker2", mark, 0, 25, 49, 25, pconfigx);
    pconfigx.dataconfig.Type = LINE_PLOT;

    // FloatM2D DriftPer50us;

    linearz.Clear(); //(plotData.demodResults.FxCcf.GetSize());
    mark.Clear();
    ;
    cnt = 0;
    j   = 0;
    for (int i = 0; i < plotData.demodResults.DriftPer50us.GetSize(2); i++)
    {
        //   printf("\n*\n");

        for (j = 0; j < plotData.demodResults.DriftPer50us.GetSize(1); j++)
        {
            if (j == 0)
            {
                mark.PushBack(plotData.demodResults.DriftPer50us[i][j]);
            }
            else
                mark.PushBack(NAN);
            //    printf("$");
            linearz.PushBack(plotData.demodResults.DriftPer50us[i][j]);

            cnt++;
        }
    }
    if(linearz.GetSize()==0 && mark.GetSize()==0)
    {
        linearz.Resize(1, 0);
        mark.Resize(1, 0);
    }
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "dFxMax", "DriftPer50us", linearz, 0, 25, 49, 25, pconfigx);

    pconfigx.dataconfig.Type = SCATTER_PLOT;
    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "dFxMax", "marker3", mark, 0, 25, 49, 25, pconfigx);
    pconfigx.dataconfig.Type = LINE_PLOT;

    ////////////////
    // FloatM2D DriftPer50us;

    linearz.Clear(); //(plotData.demodResults.FxCcf.GetSize());
    //  mark.Clear();;

    FloatM1D linearData(plotData.demodResults.DemodSignal.GetSize(2) * plotData.demodResults.DemodSignal.GetSize(1));
    // FloatM1D
    // markerData(plotData.demodResults.DemodSignal.GetSize(2)*plotData.demodResults.DemodSignal.GetSize(1),
    // NAN);

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        cnt = 0;
        j   = 0;
        for (int i = 0; i < plotData.demodResults.DemodSignal[*siterator].GetSize(2); i++)
        {

            double *tp, *jp;
            double *xp;
            plotData.demodResults.DemodSignal[*siterator][i].GetPointers(tp, jp);
            linearData[*siterator].GetPointers(xp, jp);
            for (j = 0; j < plotData.demodResults.DemodSignal[*siterator].GetSize(1); j++)
            {

                xp[cnt] = tp[j];
                cnt++;
            }
        }
    }

    VSAPlotter::PLOT.LockedLine("BtLeDemod_" + plotTag, "DemodSignal", "DemodSignal", linearData, 0, 0, 49, 25,
                                pconfigx);

    //   pconfigx.dataconfig.Type = SCATTER_PLOT;
    //  VSAPlotter::PLOT.LockedLine("BtLeDemod_"+plotTag, "DemodSignal",
    //  "marker3",mark,0, 0, 49, 25, pconfigx);
    pconfigx.dataconfig.Type = LINE_PLOT;

    ////Do the text

    StringS htmlText;
    char    buff[1000];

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

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Bursts Detected</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>",
                 plotData.demodResults.NumBurstsAnalyzed[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">PDU Type</td>";
    BoolM mix = plotData.demodResults.IsMixedPacketAnalysis();

    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {

        if (mix[*iter])
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">mixed</td>");
        else
        {
            if (plotData.demodResults.PacketType[*iter].GetSize() > 0)
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>", plotData.demodResults.PacketType[*iter][0]);
            else
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">unknown</td>");
        }
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Avg Burst "
                "Power [dBm] </td>";
    FloatM bp = plotData.demodResults.GetAverageBurstPower();
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", bp[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">------</td>";

    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">------</td>");
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Delta F1 "
                "Average [kHz] </td>";
    FloatM f1avg = plotData.demodResults.GetDeltaF1Average() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        if (f1avg[*iter] == 0.0)
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
        else
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", f1avg[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Delta F2 "
                "Average [kHz] </td>";
    FloatM f2avg = plotData.demodResults.GetDeltaF2Average() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        if (f2avg[*iter] == 0.0)
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">N/A</td>");
        else
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", f2avg[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">------</td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">------</td>");
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max |F1-F0| "
                "[kHz/55us] </td>";
    FloatM f1f0 = plotData.demodResults.GetMaximumF1F0Delta() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", f1f0[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max Drift "
                "Rate [kHz/50us] </td>";
    FloatM drift = plotData.demodResults.GetMaximumDriftRate() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", drift[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max |F0-Fn| "
                "[kHz] </td>";
    FloatM driftf0 = plotData.demodResults.GetMaximumDriftFromF0() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", driftf0[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Max Fn [kHz] </td>";
    FloatM maxfn = plotData.demodResults.GetMaximumFn() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", maxfn[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"> Min Fn [kHz] </td>";
    FloatM minfn = plotData.demodResults.GetMinimumFn() / 1e3;
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", minfn[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    //
    //
    //
    //        for(int i = 0;i<burstPower.GetSize();i++)
    //        {
    //             htmlText += "<font color=\"#FFFDC1\"><tr><td
    //             nowrap=\"nowrap\">Burst "+CONV.IntToString(i);
    //             htmlText+=" (dBm)</td>";
    //
    //
    //        for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //        {
    //            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
    //            CONV.VoltsTodBm(MATH.Sqrt(FloatS(burstPower[*iter][i]) /2.0) +
    //            1e-18, FloatS(50.0)).GetScalarValue());
    //            htmlText += buff;
    //        }
    //        htmlText += "</tr></font>";
    //
    //
    //
    //        }
    //
    //
    //        //Blank space
    //                   htmlText += "<font color=\"#FFFDC1\"><tr><td
    //                   nowrap=\"nowrap\"></td>";
    //        for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //        {
    //            snprintf(buff, 1000, "<td nowrap=\"nowrap\"></td>");
    //            htmlText += buff;
    //        }
    //        htmlText += "</tr></font>";
    //
    //          //Blank space
    //                   htmlText += "<font color=\"#FFFDC1\"><tr><td
    //                   nowrap=\"nowrap\"></td>";
    //        for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //        {
    //            snprintf(buff, 1000, "<td nowrap=\"nowrap\"></td>");
    //            htmlText += buff;
    //        }
    //        htmlText += "</tr></font>";
    //
    //
    //
    //
    //                   htmlText += "<font color=\"#FFFDC1\"><tr><td
    //                   nowrap=\"nowrap\">Num Bursts</td>";
    //        for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //        {
    //            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>",
    //            NumBursts[*iter].GetScalarValue());
    //            htmlText += buff;
    //        }
    //        htmlText += "</tr></font>";
    //
    //
    //            for(int i = 0;i<burstDurationOut.GetSize();i++)
    //        {
    //             htmlText += "<font color=\"#FFFDC1\"><tr><td
    //             nowrap=\"nowrap\">Burst "+CONV.IntToString(i);
    //             htmlText+=" duration (us)</td>";
    //
    //
    //        for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //        {
    //            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.3f</td>",
    //            (burstDurationOut[*iter][i]*(1/(double)sampleRate))/1us);
    //            htmlText += buff;
    //        }
    //        htmlText += "</tr></font>";
    //
    //
    //
    //        }
    //

    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";

    VSAPlotter::PLOT.LockedHTML("BtLeDemod_" + plotTag, "Results", htmlText, 76, 0, 24, 100);
}

IntS ModDemodBluetooth::EdrDemodulation(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate,
                                        BluetoothEdrDemodResults &results, const BluetoothEdrDemodOptions &optionArgs,
                                        const UnsignedS &burstNumToAnalyze, const BoolS &enablePlots,
                                        const StringS &plotTag)
{

    int NumSites = ActiveSites.GetNumSites();

    if (cplxTimeDomainIn.GetSize() < 2)
    {
        fprintf(stderr, "Bluetooth::EdrDemodulation:: ERROR, input array is empty!\n");
        return (-1);
    }

    std::vector<bt_demod_data>  bt_data;
    std::vector<pthread_t>      demod_thread;
    std::vector<pthread_attr_t> demod_thread_attrib;
    wFft                        fftAlgorith;

    BluetoothEdrDemodPlotData plotData;

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginAccess.GetExecutionMode();
    if (mode == MODE_PARALLEL || mode == MODE_PARALLEL_STATIC)
        threadit = true;
    // printf("Threadit = %i\n", threadit);

    double *not_needed = NULL;

    bt_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {

        bt_data[sitecount].cplxCapNelm = cplxTimeDomainIn[*siterator].GetSize();
        bt_data[sitecount].sampleRate  = sampleRate;

        // False...do not return the deviation array
        bt_data[sitecount].returnDeviation    = optionArgs.returnDemodulatedDeviationArray;
        bt_data[sitecount].pulseDetectHoldoff = optionArgs.pulseDetectHoldoffTimeSeconds;
        bt_data[sitecount].phaseIntSymbols    = optionArgs.phaseIntSymbols;

        bt_data[sitecount].numSymbolsToAnalyze = -1; // Set to -1 indicates measure over all symbols
        if (optionArgs.numberOfPskSymbolsToAnalyze != UTL_VOID)
            bt_data[sitecount].numSymbolsToAnalyze = optionArgs.numberOfPskSymbolsToAnalyze;

        bt_data[sitecount].enableEdrFreqDriftTracking = optionArgs.enablePskDriftTracking;

        bt_data[sitecount].gfskPowerBackoffPct = optionArgs.GfskPowerBackoffFactor;
        bt_data[sitecount].edrPowerBackoffPct  = optionArgs.DpskPowerBackoffFactor;

        bt_data[sitecount].fftAlgo = &fftAlgorith;

        bt_data[sitecount].cplxCap = NULL;

        if (bt_data[sitecount].cplxCapNelm)
            cplxTimeDomainIn[*siterator].GetPointers(bt_data[sitecount].cplxCap, not_needed);

        bt_data[sitecount].burstsToAnalyze.insert(burstNumToAnalyze);

        if (threadit)
        {
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount],
                                          do_bt_edr_demodulation, &bt_data[sitecount]);
        }
        else
        {
            do_bt_edr_demodulation(&bt_data[sitecount]);
        }
        // printf("AfterCall\n");
    }

    int maxevmVsSymbolsz        = 0;
    int maxdevmVsSymbolsz       = 0;
    int maxmagErrorVsSymbolsz   = 0;
    int maxphaseErrorVsSymbolsz = 0;
    int maxpowerEnvelopesz      = 0;
    int maxmeasuredEdrSymbolsz  = 0;
    int maxidealEdrSymbolsz     = 0;

    int maxcplxTimeDomainBurstsz = 0;
    int maxCplxDataSliceSz       = 0;

    IntM originalCplxDataSliceSz = 0; // This is so that we can plot the spectrum
                                      // for bursts of different lengths
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        //  printf("Before Results\n");
        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);

        // printf("Num Bursts = %i\n", bt_data[sitecount].burstsAnalyzed);
        // originalCplxDataSliceSz[*siterator] =
        // bt_data[sitecount].cplxDataSlices[0].size();
        // printf("asdfs Results\n");
        if (bt_data[sitecount].burstsAnalyzed > 0)
        {
            //   printf("asdfdsfss Results\n");
            originalCplxDataSliceSz[*siterator] = bt_data[sitecount].cplxDataSlices[0].size();
            // check max sizes, this is the single packet analysis version
            if (bt_data[sitecount].dataResults[0].powerEnvelope.size() > maxpowerEnvelopesz)
                maxpowerEnvelopesz = bt_data[sitecount].dataResults[0].powerEnvelope.size();
            if (bt_data[sitecount].dataResults[0].evmVsSymbol.size() > maxevmVsSymbolsz)
                maxevmVsSymbolsz = bt_data[sitecount].dataResults[0].evmVsSymbol.size();
            if (bt_data[sitecount].dataResults[0].devmVSymbol.size() > maxdevmVsSymbolsz)
                maxdevmVsSymbolsz = bt_data[sitecount].dataResults[0].devmVSymbol.size();
            if (bt_data[sitecount].dataResults[0].magErrorVsSymbol.size() > maxmagErrorVsSymbolsz)
                maxmagErrorVsSymbolsz = bt_data[sitecount].dataResults[0].magErrorVsSymbol.size();
            if (bt_data[sitecount].dataResults[0].phaseErrorVsSymbol.size() > maxphaseErrorVsSymbolsz)
                maxphaseErrorVsSymbolsz = bt_data[sitecount].dataResults[0].phaseErrorVsSymbol.size();
            if (bt_data[sitecount].dataResults[0].measuredEdrSymbols.size() > maxmeasuredEdrSymbolsz)
                maxmeasuredEdrSymbolsz = bt_data[sitecount].dataResults[0].measuredEdrSymbols.size();
            if (bt_data[sitecount].dataResults[0].idealEdrSymbols.size() > maxidealEdrSymbolsz)
                maxidealEdrSymbolsz = bt_data[sitecount].dataResults[0].idealEdrSymbols.size();

            if (bt_data[sitecount].cplxDataSlices[0].size() > maxCplxDataSliceSz)
            {
                maxCplxDataSliceSz = bt_data[sitecount].cplxDataSlices[0].size();
            }

            results.rmsEvmPct[*siterator]             = bt_data[sitecount].dataResults[0].rmsEvm;
            results.rmsDevm[*siterator]               = bt_data[sitecount].dataResults[0].rmsDevm;
            results.peakDevm[*siterator]              = bt_data[sitecount].dataResults[0].peakDevm;
            results.peakDevmLocation[*siterator]      = bt_data[sitecount].dataResults[0].peakDevmLocation;
            results.devm99pct[*siterator]             = bt_data[sitecount].dataResults[0].devm99pct;
            results.carrierFrequencyError[*siterator] = bt_data[sitecount].dataResults[0].carrierFrequencyError;
            results.rmsPhaseErrorDegrees[*siterator]  = bt_data[sitecount].dataResults[0].rmsPhaseErrorDeg;
            results.rmsMagErrorPct[*siterator]        = bt_data[sitecount].dataResults[0].rmsMagErrorPct;
            results.gfskBurstPowerdBm[*siterator]     = bt_data[sitecount].dataResults[0].gfskPower;
            results.edrBurstPowerdBm[*siterator]      = bt_data[sitecount].dataResults[0].edrPower;
            results.numSlots[*siterator]              = bt_data[sitecount].dataResults[0].numSlots;
            results.burstDurationSamples[*siterator]  = bt_data[sitecount].dataResults[0].burstDuration;
            results.edrSyncLocation[*siterator]       = bt_data[sitecount].dataResults[0].edrSyncLocation;
            results.oversamplingRatio[*siterator]     = bt_data[sitecount].dataResults[0].oversamplingRatio;
            results.burstStartIndex[*siterator]       = bt_data[sitecount].dataResults[0].burstStartIndex;

            if (bt_data[sitecount].dataResults[0].enableEdrFreqDriftTracking)
                results.maximumEdrBlockFrequencyError[*siterator] =
                    bt_data[sitecount].dataResults[0].maxBlockFrequencyError;

            // GFSK return array
            if (bt_data[sitecount].dataResults[0].returnDeviation)
            {

                if (results.GfskDeviationSignal.GetSize() != bt_data[sitecount].dataResults[0].gfskDeviation.size())
                {

                    //  printf("Resize the array!\n");
                    results.GfskDeviationSignal.Resize(bt_data[sitecount].dataResults[0].gfskDeviation.size());
                }

                double *data, *nocare;
                results.GfskDeviationSignal[*siterator].GetPointers(data, nocare);

                CopyData(bt_data[sitecount].dataResults[0].gfskDeviation, data);
            }
        }

        //  printf("After Results\n");
    }

    // printf("BeforeEnablePlots\n");

    if (enablePlots)
    {
        plotData.demodOptions = optionArgs;

        plotData.cplxTimeDomainTotal = cplxTimeDomainIn;

        plotData.evmVsSymbol.Resize(maxevmVsSymbolsz);
        plotData.devmVsSymbol.Resize(maxdevmVsSymbolsz);
        plotData.magErrorVsSymbol.Resize(maxmagErrorVsSymbolsz);
        plotData.phaseErrorVsSymbol.Resize(maxphaseErrorVsSymbolsz);
        plotData.powerEnvelope.Resize(maxpowerEnvelopesz);
        plotData.measuredEdrSymbolsCplx.Resize(maxmeasuredEdrSymbolsz * 2);
        plotData.idealEdrSymbolsCplx.Resize(maxidealEdrSymbolsz * 2);
        plotData.cplxTimeDomainBurst.Resize(maxCplxDataSliceSz * 2);

        plotData.demodResults = results;

        for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
        {

            if (bt_data[sitecount].dataResults.size() && bt_data[sitecount].burstsAnalyzed > 0)
            {

                double *data, *nocare;
                plotData.evmVsSymbol[*siterator].GetPointers(data, nocare);

                //   printf("sizedata = %i\n", bt_data[sitecount].dataResults.size());
                //   printf("sizfffffffffffffffffffffff = %i\n",
                //   bt_data[sitecount].dataResults[0].evmVsSymbol.size());

                CopyData(bt_data[sitecount].dataResults[0].evmVsSymbol, data);

                plotData.devmVsSymbol[*siterator].GetPointers(data, nocare);
                CopyData(bt_data[sitecount].dataResults[0].devmVSymbol, data);

                // printf("devm");

                plotData.magErrorVsSymbol[*siterator].GetPointers(data, nocare);
                CopyData(bt_data[sitecount].dataResults[0].magErrorVsSymbol, data);
                // printf("mag");
                plotData.phaseErrorVsSymbol[*siterator].GetPointers(data, nocare);
                CopyData(bt_data[sitecount].dataResults[0].phaseErrorVsSymbol, data);
                // printf("phase");
                plotData.powerEnvelope[*siterator].GetPointers(data, nocare);
                CopyData(bt_data[sitecount].dataResults[0].powerEnvelope, data);
                // printf("power");
                plotData.idealEdrSymbolsCplx[*siterator].GetPointers(data, nocare);
                CopyDataComplex(bt_data[sitecount].dataResults[0].idealEdrSymbols, data);
                //   printf("ideal");

                plotData.measuredEdrSymbolsCplx[*siterator].GetPointers(data, nocare);
                CopyDataComplex(bt_data[sitecount].dataResults[0].measuredEdrSymbols, data);
                //   printf("measure");

                if (bt_data[sitecount].cplxDataSlices.size())
                {
                    plotData.cplxTimeDomainBurst[*siterator].GetPointers(data, nocare);
                    CopyDataComplex(bt_data[sitecount].cplxDataSlices[0], data);
                }
                //     printf("slice");

                plotData.originalBurstSz[*siterator] = originalCplxDataSliceSz[*siterator];

                //          printf("burst");
            }
        }

        PlotEdrInfoTab(plotData, plotTag);
    }

    // printf("Plotted!\n");

    return (0);
}

IntS ModDemodBluetooth::EdrDemodulation(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate,
                                        BluetoothEdrDemodResults &results, const UnsignedS &burstNumToAnalyze,
                                        const BoolS &enablePlots, const StringS &plotTag)
{
    BluetoothEdrDemodOptions optionArgs;

    return (
        EdrDemodulation(cplxTimeDomainIn, sampleRate, results, optionArgs, burstNumToAnalyze, enablePlots, plotTag));
}
void ModDemodBluetooth::CopyData(const std::vector<double> &dataIn, double *dataoot)
{
    if (dataIn.size())
    {
        for (int i = 0; i < dataIn.size(); i++)
            dataoot[i] = dataIn[i];
    }
}
void ModDemodBluetooth::CopyDataComplex(const std::vector<std::complex<double>> &dataIn, double *dataoot)
{

    if (dataIn.size())
    {
        for (int i = 0; i < dataIn.size(); i++)
        {
            dataoot[i * 2]     = std::real(dataIn[i]);
            dataoot[i * 2 + 1] = std::imag(dataIn[i]);
        }
    }
}

FloatM ModDemodBluetooth::GetAverageBurstPower(const BoolS averageAllBursts, const BoolS &enablePlots,
                                               const StringS &plotTag)
{
    FloatM averagePowerDbm = 0.0;

    FloatS   sampleRate     = GetMeasureSampleRateCache();
    FloatM1D cplxTimeDomain = GetMeasureTimeDomain();

    UnsignedM1D burstDurationOut, numSlotsOut;
    FloatM2D    cplxBurstsOut;

    IntM NumBursts = FindBursts(cplxTimeDomain, sampleRate, cplxBurstsOut, burstDurationOut, numSlotsOut);

    FloatM2D envelopes;
    if (enablePlots)
        envelopes.Resize(cplxBurstsOut.GetSize(2), cplxBurstsOut.GetSize(1) / 2);

    FloatM1D burstPower(burstDurationOut.GetSize(), -999.9);
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        int loops = 1;
        if (averageAllBursts)
            loops = NumBursts[*siterator];

        averagePowerDbm[*siterator] = 0.0;
        for (int i = 0; i < loops; i++)
        {

            FloatS1D envelope;
            MD_MATH.Envelope(cplxBurstsOut[*siterator][i], envelope);
            envelope *= envelope;

            IntS   duration = burstDurationOut[*siterator][i];
            IntS   backoff  = duration / 5;
            FloatS powr     = MATH.Average(envelope.Slice(backoff, duration - backoff));

            averagePowerDbm[*siterator] += powr; // MATH.Average(envelope.Slice(backoff, duration-backoff));
            if (enablePlots)
            {
                burstPower[*siterator][i] = powr;
                envelopes[*siterator][i]  = CONV.VoltsTodBm(MATH.Sqrt((envelope + 1e-18) / 2), 50.0);
            }
        }
        if (loops)
            averagePowerDbm[*siterator] /= loops;
    }

    averagePowerDbm = CONV.VoltsTodBm(MATH.Sqrt(averagePowerDbm / 2.0) + 1e-18, 50.0);

    if (enablePlots)
    {
        // VSAPlotter::PLOT.Basic3D("BT-GetAvgBurstPowerx", "envelopex", "sadf",
        // envelopes   );

        VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black
        for (int i = 0; i < envelopes.GetSize(2); i++)
            VSAPlotter::PLOT.LockedLine("BT-GetAvgBurstPower" + plotTag, "envelope", "b" + CONV.IntToString(i),
                                        envelopes[i], 0, 0, 50, 100);

        StringS htmlText;
        char    buff[1000];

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

        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Avg Burst "
                    "Power (dBm)</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>", averagePowerDbm[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";

        for (int i = 0; i < burstPower.GetSize(); i++)
        {
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Burst " + CONV.IntToString(i);
            htmlText += " (dBm)</td>";

            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
                         CONV.VoltsTodBm(MATH.Sqrt(FloatS(burstPower[*iter][i]) / 2.0) + 1e-18, FloatS(50.0))
                             .GetScalarValue());
                htmlText += buff;
            }
            htmlText += "</tr></font>";
        }

        // Blank space
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"></td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\"></td>");
            htmlText += buff;
        }
        htmlText += "</tr></font>";

        // Blank space
        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\"></td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\"></td>");
            htmlText += buff;
        }
        htmlText += "</tr></font>";

        htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Num Bursts</td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>", NumBursts[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";

        for (int i = 0; i < burstDurationOut.GetSize(); i++)
        {
            htmlText += "<font color=\"#FFFDC1\"><tr><td nowrap=\"nowrap\">Burst " + CONV.IntToString(i);
            htmlText += " duration (us)</td>";

            for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.3f</td>",
                         (burstDurationOut[*iter][i] * (1 / (double)sampleRate)) / 1e-6);
                htmlText += buff;
            }
            htmlText += "</tr></font>";
        }

        htmlText += "</tr>";
        htmlText += "</font></tbody></table></body></html>";

        VSAPlotter::PLOT.LockedHTML("BT-GetAvgBurstPower" + plotTag, "Results", htmlText, 51, 0, 49, 100);
    }

    return (averagePowerDbm);
}
void ModDemodBluetooth::PlotEdrInfoTab(BluetoothEdrDemodPlotData &plotData, const StringS &plotTag)
{

    VSAPlotter::PLOT.SetGlobalBackgroundColor(16); // Black
    VSAPlotter::PlotConfiguration pconfigx = VSAPlotter::PLOT.GetConfigLine();
    pconfigx.yaxisconfig.Label             = "EVM%";
    pconfigx.xaxisconfig.Label             = "Symbol Number";
    int offsetx                            = 50;
    VSAPlotter::PLOT.LockedLine("BtEDRDemod_" + plotTag, "evmVsSymbol", "evm", plotData.evmVsSymbol, offsetx, 0, 25, 25,
                                pconfigx);

    pconfigx.yaxisconfig.Label = "DEVM";
    VSAPlotter::PLOT.LockedLine("BtEDRDemod_" + plotTag, "devmVsSymbol", "devm", plotData.devmVsSymbol, offsetx, 25, 25,
                                25, pconfigx);

    pconfigx.yaxisconfig.Label = "MagError";
    VSAPlotter::PLOT.LockedLine("BtEDRDemod_" + plotTag, "magErrorVsSymbol", "magerr",
                                MATH.Abs(plotData.magErrorVsSymbol), offsetx, 50, 25, 25, pconfigx);

    pconfigx.yaxisconfig.Label = "PhaseErrorDeg";
    VSAPlotter::PLOT.LockedLine("BtEDRDemod_" + plotTag, "phaseErrorVsSymbol", "phaseerr",
                                MATH.Abs(plotData.phaseErrorVsSymbol), offsetx, 75, 25, 25, pconfigx);

    if (plotData.powerEnvelope.GetSize())
        plotData.powerEnvelope = MATH.Log(plotData.powerEnvelope * 10.0 + 1e-18) * 10.0;

    pconfigx.yaxisconfig.Label = "[dBm]";
    pconfigx.xaxisconfig.Label = "Sample";
    VSAPlotter::PLOT.LockedLine("BtEDRDemod_" + plotTag, "powerEnvelope", "envelope", plotData.powerEnvelope, 0, 75, 49,
                                25, pconfigx);

    VSAPlotter::PlotConfiguration pconfig = VSAPlotter::PLOT.GetConfigConstellation();
    pconfig.plotconfig.Title              = "";
    pconfig.plotconfig.SubTitle           = "";
    pconfig.dataconfig.Type               = PAIRS_LINE_CIRCLES_PLOT;
    VSAPlotter::PLOT.LockedXY("BtEDRDemod_" + plotTag, "Constellation", "constellation ideal",
                              plotData.idealEdrSymbolsCplx, 0, 0, 25, 50, pconfig);
    pconfig.dataconfig.Type = PAIRS_PLUSES_PLOT;
    VSAPlotter::PLOT.LockedXY("BtEDRDemod_" + plotTag, "Constellation", "constellation",
                              plotData.measuredEdrSymbolsCplx, 0, 0, 25, 50, pconfig);

    FloatM1D timeDomainMarkerCplx(plotData.cplxTimeDomainTotal.GetSize(), NAN);

    FloatM minVal = MATH.Min(plotData.cplxTimeDomainTotal);
    minVal += (minVal / 8);

    double actualMinVal = 0.0;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        if (minVal[*siterator] < actualMinVal)
            actualMinVal = minVal[*siterator];
    }

    pconfigx.yaxisconfig.Label = "";
    pconfigx.xaxisconfig.Label = "Sample";
    VSAPlotter::PLOT.LockedLine("BtEDRDemod_" + plotTag, "TotalTimeDomain", "rawTimeDomain",
                                plotData.cplxTimeDomainTotal, 0, 50, 49, 25, pconfigx);

    UnsignedS burstSamples = plotData.cplxTimeDomainBurst.GetSize() / 2;
    if (burstSamples)
    {
        FloatM1D windowCplxTot(burstSamples * 2, 0.0);
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            int start = plotData.demodResults.burstStartIndex[*siterator] * 2;
            int stop =
                plotData.demodResults.burstStartIndex[*siterator] * 2 + plotData.originalBurstSz[*siterator] * 2 - 1;
            if (stop >= timeDomainMarkerCplx.GetSize())
            {
                stop = timeDomainMarkerCplx.GetSize() - 1;
            }

            //  printf("stop Index = %i\n", stop);
            //  printf("start Index = %i\n", stop);
            if (start < stop)
            {
                timeDomainMarkerCplx[*siterator].Slice(start, stop) = actualMinVal;

                FloatS1D window = MATH.HannWindow(plotData.originalBurstSz[*siterator]);
                FloatS1D windowCplx;
                MD_MATH.InterleaveComplex(window, window, windowCplx);
                windowCplxTot[*siterator].Slice(0, windowCplx.GetSize() - 1) = windowCplx;
            }
        }

        VSAPlotter::PLOT.LockedLine("BtEDRDemod_" + plotTag, "TotalTimeDomain", "rawTimeDomainMarker",
                                    timeDomainMarkerCplx, 0, 50, 49, 25, pconfigx);

        FloatM1D spectrumSlot = MATH.ComplexPowerFFT(plotData.cplxTimeDomainBurst * windowCplxTot);
        FloatM1D spectrumSlotShift;

        // printf("SpectrumSlotSize = %i\n", spectrumSlotShift.GetSize());
        MD_MATH.FftShift(spectrumSlot, spectrumSlotShift);
        //   printf("shifted\n");

        if (spectrumSlotShift.GetSize())
            spectrumSlotShift = CONV.VoltsTodBm(MATH.Sqrt(spectrumSlotShift / 2.0) + 1e-18, 50.0);

        pconfigx.xaxisconfig.Label = " ";
        VSAPlotter::PLOT.LockedLine("BtEDRDemod_" + plotTag, "Spectrum", "Spectrum", spectrumSlotShift, 26, 0, 23, 50,
                                    pconfigx);
    }

    StringS htmlText;
    char    buff[1000];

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
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
                 plotData.demodResults.rmsEvmPct[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";
    // htmlText += "<font color=\"white\">";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">RMS DEVM </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.3f</td>", plotData.demodResults.rmsDevm[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Peak DEVM </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.3f</td>",
                 plotData.demodResults.peakDevm[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Peak DEVM Loc </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>",
                 plotData.demodResults.peakDevmLocation[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">DEVM 99% </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2e</td>",
                 plotData.demodResults.devm99pct[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Avg Frequency "
                "Error [Hz] </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
                 plotData.demodResults.carrierFrequencyError[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">RMS Phase Error "
                "[DEG] </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
                 plotData.demodResults.rmsPhaseErrorDegrees[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">RMS Mag Error [%] </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
                 plotData.demodResults.rmsMagErrorPct[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">GFSK Power [dBm] </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
                 plotData.demodResults.gfskBurstPowerdBm[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">EDR Power [dBm] </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
                 plotData.demodResults.edrBurstPowerdBm[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Num Slots  </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>", plotData.demodResults.numSlots[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Burst Duration "
                "[samples]  </td>";
    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>",
                 plotData.demodResults.burstDurationSamples[*iter].GetScalarValue());
        htmlText += buff;
    }
    htmlText += "</tr></font>";

    if (plotData.demodOptions.enablePskDriftTracking)
    {
        htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">-------------  </td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">------</td>");
            htmlText += buff;
        }
        htmlText += "</tr></font>";

        htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Max Block "
                    "Freq Error [Hz]  </td>";
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
        {
            snprintf(buff, 1000, "<td nowrap=\"nowrap\">%5.2f</td>",
                     plotData.demodResults.maximumEdrBlockFrequencyError[*iter].GetScalarValue());
            htmlText += buff;
        }
        htmlText += "</tr></font>";
    }

    //
    //
    //
    //
    //    // Sync Location
    //    htmlText += "<tr><td nowrap=\"nowrap\">Sync Location (Sample)</td>";
    //    for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    //    {
    //        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>",
    //        plotData.syncLoc[*iter].GetScalarValue());
    //        htmlText += buff;
    //    }
    //    htmlText += "</tr>";

    htmlText += "</tr>";
    htmlText += "</font></tbody></table></body></html>";

    VSAPlotter::PLOT.LockedHTML("BtEDRDemod_" + plotTag, "Results", htmlText, 76, 0, 24, 100);
}

BluetoothEdrDemodResults ModDemodBluetooth::GetEdrDemodulationResults(const BoolS &enablePlots, const StringS &plotTag)
{
    return (GetEdrDemodulationResults(0, enablePlots, plotTag));
}

BluetoothEdrDemodResults ModDemodBluetooth::GetEdrDemodulationResults(const UnsignedS &burstNumToAnalyze,
                                                                      const BoolS &enablePlots, const StringS &plotTag)
{
    BluetoothEdrDemodOptions optionArgs;

    return (GetEdrDemodulationResults(optionArgs, burstNumToAnalyze, enablePlots, plotTag));
}

BluetoothEdrDemodResults ModDemodBluetooth::GetEdrDemodulationResults(const BluetoothEdrDemodOptions &optionArgs,
                                                                      const UnsignedS &               burstNumToAnalyze,
                                                                      const BoolS &enablePlots, const StringS &plotTag)
{
    BluetoothEdrDemodResults results;

    FloatS   sampleRate = GetMeasureSampleRateCache();
    FloatM1D cplxTime   = GetMeasureTimeDomain(true);

    if (!GetMeasureIsComplexCache())
    {
        fprintf(stderr, "GetEdrDemodulationResults::Error->Capture Time Domain "
                        "Must Be Complex!\n");
        return (results);
    }

    if (sampleRate == 8e6 || sampleRate == 16e6 || sampleRate == 32e6) // || sampleRate==4MHz  )
    {
        EdrDemodulation(cplxTime, sampleRate, results, optionArgs, burstNumToAnalyze, enablePlots, plotTag);
    }
    else
    {
        fprintf(stderr, "GetEdrDemodulationResults::Error->sample rate must be "
                        "8MHz, 16MHz or 32MHz\n");
        return (results);
    }
    return (results);
}

BluetoothLeDemodResults ModDemodBluetooth::GetLeDemodulationResults(const BluetoothLeDemodOptions &optionArgs,
                                                                    const BoolS &enablePlots, const StringS &plotTag)
{
    BluetoothLeDemodResults results;
    FloatS                  sampleRate = GetMeasureSampleRateCache();
    FloatM1D                cplxTime   = GetMeasureTimeDomain(true);

    if (!GetMeasureIsComplexCache())
    {
        fprintf(stderr, "GetLeDemodulationResults::Error->Capture Time Domain Must "
                        "Be Complex!\n");
        return (results);
    }

    if (sampleRate == 16e6 || sampleRate == 32e6 || sampleRate == 8e6)
    {
        LeDemodulation(cplxTime, sampleRate, results, optionArgs, enablePlots, plotTag);
    }
    else
    {
        fprintf(stderr, "GetLeDemodulationResults::Error->sample rate must be "
                        "16MHz or 32MHz\n");
        return (results);
    }
    return (results);
}

BluetoothLeDemodResults ModDemodBluetooth::GetLeDemodulationResults(const BoolS &enablePlots, const StringS &plotTag)
{
    BluetoothLeDemodOptions opts;
    return (GetLeDemodulationResults(opts, enablePlots, plotTag));
}

IntS ModDemodBluetooth::BasicRateModCharacteristics(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate,
                                                    const unsigned &analysisBytes, BluetoothModCharResults &results,
                                                    const BoolS &enablePlots, const StringS &plotTag)
{

    return (
        BasicRateModCharacteristics(cplxTimeDomainIn, sampleRate, analysisBytes, false, results, enablePlots, plotTag));
#if 0
     int NumSites = ActiveSites.GetNumSites();
    
    if(cplxTimeDomainIn.GetSize()<2)
    {
        fprintf(stderr, "Bluetooth::BasicRateModCharacteristics:: ERROR, input array is empty!\n");
        return(-1);
    }
    
    
    Channelizer chan ( sampleRate, true);
    
    chan.AddChannel(0.0, 8MHz, sampleRate);
    chan.Channelize(cplxTimeDomainIn);
    chan.RetrieveTimeDomain(0, cplxTimeDomainIn);
    cplxTimeDomainIn/=cplxTimeDomainIn.GetSize();
    
    std::vector<bt_br_demod_data> bt_data;
    std::vector<pthread_t> demod_thread;
    std::vector<pthread_attr_t> demod_thread_attrib;
   // std::vector<wFft> fftAlgos;
     wFft fftAlgorith;
    
    
    bool threadit = false;
    DEMOD_EXECUTE_MODE mode = m_pluginAccess.GetExecutionMode();
    if ((mode == MODE_PARALLEL && NumSites > 1) || (mode == MODE_PARALLEL_STATIC && NumSites >1))
        threadit = true;
  
    double *not_needed=NULL;

    bt_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);
 
  
    double h;
    SiteIter siterator; 
    int sitecount;
    int return_codez=0;
    for(siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
  
        bt_data[sitecount].cplxCapNelm   = cplxTimeDomainIn[*siterator].GetSize();
        bt_data[sitecount].sampleRate = sampleRate;
        bt_data[sitecount].demodData.maxNumBlocks = analysisBytes;
        bt_data[sitecount].fftAlgo = &fftAlgorith;  
        bt_data[sitecount].enableBurstDetection = false;
        
      bt_data[sitecount].demodData.numBlocksAnalyzed = 0;
      bt_data[sitecount].demodData.numBlocksAnalyzedDrift = 0;
      bt_data[sitecount].demodData.pduType = 0;
      bt_data[sitecount].demodData.dataStartIndex = 0;
      bt_data[sitecount].demodData.minDeviation = 0.0;
      bt_data[sitecount].demodData.minDevLoc = 0;
      bt_data[sitecount].demodData.maxDeviation = 0.0;
      bt_data[sitecount].demodData.maxDevLoc = 0;
      bt_data[sitecount].demodData.avgDeviation = 0.0;
      bt_data[sitecount].demodData.maxDriftPer50us = 0.0;

     ////
        bt_data[sitecount].cplxCap  = NULL;
 
        if(bt_data[sitecount].cplxCapNelm )
            cplxTimeDomainIn[*siterator].GetPointers(bt_data[sitecount].cplxCap, not_needed);
            
         if(threadit)
        {
      //  TIME.StartTimer();
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount], do_bt_br_demodulation, &bt_data[sitecount]);
  //  FloatS kick =   TIME.StopTimer()/1ms;
  //  kick.Print();
  //printf("Thred\n");
        }else
        {
            do_bt_br_demodulation( &bt_data[sitecount]);
  
        }   
   
    
    }
  
 
    unsigned maxNumBurstsAnalyzed = 0;
    unsigned maxNumCcf = 0;
    unsigned maxNumdFx = 0;
    unsigned maxnumFn = 0;
    unsigned maxnumDriftPer50us = 0;
    unsigned maxDemodFskSz = 0;
 
 //printf("\njouin\n");
    int demodArraySize = 0;
    for(siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
  //  printf("Before Results\n");
 
        if(threadit)pthread_join(demod_thread[sitecount], NULL);
           
   
        results.avgDeviation[*siterator] = bt_data[sitecount].demodData.avgDeviation;
        results.maxDeviation[*siterator] = bt_data[sitecount].demodData.maxDeviation;
        results.minDeviation[*siterator] = bt_data[sitecount].demodData.minDeviation;
        results.maxDeviationLoc[*siterator] = bt_data[sitecount].demodData.maxDevLoc;
        results.minDeviationLoc[*siterator] = bt_data[sitecount].demodData.minDevLoc;
        results.maxDriftPer50us[*siterator] = bt_data[sitecount].demodData.maxDriftPer50us;
        results.numBlocksAnalyzed[*siterator]= bt_data[sitecount].demodData.numBlocksAnalyzed;
        results.numBlocksAnalyzedDrift[*siterator]= bt_data[sitecount].demodData.numBlocksAnalyzedDrift;
        results.pduType[*siterator] = bt_data[sitecount].demodData.pduType;
        if(bt_data[sitecount].demodData.demodfsk.size() > demodArraySize)
            demodArraySize = bt_data[sitecount].demodData.demodfsk.size();
        
    }
    
     results.demodfsk.Resize(demodArraySize, SV_CONTENT_LOSE);
     for(siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
     {
        double *ptr, *junk;
        if(results.demodfsk.GetSize())
        {
            results.demodfsk[*siterator].GetPointers(ptr, junk);
            for(int i = 0;i<bt_data[sitecount].demodData.demodfsk.size();i++)
                ptr[i] =  bt_data[sitecount].demodData.demodfsk[i];
    
    
        }
    
     }
#if 0
  //  printf("Max Num Bursts Across Sites = %u\n", maxNumBurstsAnalyzed);
  //  printf("Max Num Ccf Values Across All Bursts and Sites = %u\n", maxNumCcf);
  //  printf("Max Num dFx Values Across All Bursts and Sites = %u\n",  maxNumdFx);
  //  printf("Max Num Fn Values Across All Bursts and Sites = %u\n",  maxnumFn);
  //  printf("Max Num Drift/50us Values Across All Bursts and Sites = %u\n",  maxnumDriftPer50us);
  
    //Box all output arrays
    results.PduStartIndex.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.PduLengthOctets.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.F0.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.MaxDriftFromPreamble.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.MaxDriftPer50us.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    //results.BurstPower.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.BurstPeakPower.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.PacketType.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.dFxAverage.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.FxCcf.Resize(maxNumBurstsAnalyzed, maxNumCcf, SV_CONTENT_LOSE);
    results.dFxMaxValues.Resize(maxNumBurstsAnalyzed, maxNumdFx, SV_CONTENT_LOSE);
    results.Fn.Resize(maxNumBurstsAnalyzed, maxnumFn, SV_CONTENT_LOSE);
    results.DriftPer50us.Resize(maxNumBurstsAnalyzed, maxnumDriftPer50us, SV_CONTENT_LOSE);
    results.BurstPower.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.BurstPeakPower.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.BurstStartIndices.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.BurstDuration.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
    results.DemodSignal.Resize(maxNumBurstsAnalyzed, maxDemodFskSz, SV_CONTENT_LOSE);
    results.syncStartIndices.Resize(maxNumBurstsAnalyzed, SV_CONTENT_LOSE);
 
    results.OversamplingRatio = (unsigned)MATH.Round(sampleRate/1MHz);
 
    for(siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
    
    
        results.NumBurstsAnalyzed[*siterator] = bt_data[sitecount].burstsAnalyzed;
        
        double *f0p, *bop, *dfxp, *driftp50ptr, *driftpptr;
        double *bpp;
        double *jp;
        unsigned *pktp, *jup;
        unsigned *pduPtr;
        unsigned *indicesp, *durationp;
        unsigned *syncindices;
        unsigned *pduStartPtr;
        results.PduStartIndex[*siterator].GetPointers(pduStartPtr, jup);
        results.PduLengthOctets[*siterator].GetPointers(pduPtr, jup);
        results.F0[*siterator].GetPointers(f0p, jp);  
        results.BurstPower[*siterator].GetPointers(bop, jp);
        results.BurstPeakPower[*siterator].GetPointers(bpp, jp);
        results.BurstStartIndices[*siterator].GetPointers(indicesp, jup);
        results.BurstDuration[*siterator].GetPointers(durationp, jup);
        results.PacketType[*siterator].GetPointers(pktp, jup);
        results.dFxAverage[*siterator].GetPointers(dfxp, jp);
        results.MaxDriftPer50us[*siterator].GetPointers(driftp50ptr, jp);
        results.MaxDriftFromPreamble[*siterator].GetPointers(driftpptr, jp);
        results.syncStartIndices[*siterator].GetPointers(syncindices, jup);
        for(int bnum = 0;bnum<results.NumBurstsAnalyzed[*siterator];bnum++)
        {
            pduPtr[bnum]=bt_data[sitecount].demodData[bnum].pduLengthOctets;
            pduStartPtr[bnum]=bt_data[sitecount].demodData[bnum].pduStartIndex;
            f0p[bnum] = bt_data[sitecount].demodData[bnum].f0;
            bop[bnum] =  bt_data[sitecount].demodData[bnum].burstPower;
            bpp[bnum] =  bt_data[sitecount].demodData[bnum].burstPeakPower;
            pktp[bnum] = bt_data[sitecount].demodData[bnum].pduType;
            indicesp[bnum] = bt_data[sitecount].demodData[bnum].burstStartIndex;
            durationp[bnum] = bt_data[sitecount].demodData[bnum].burstDuration;
            dfxp[bnum] = bt_data[sitecount].demodData[bnum].dFxAverage;
            driftp50ptr[bnum] = bt_data[sitecount].demodData[bnum].maxDriftPer50us;
            driftpptr[bnum] = bt_data[sitecount].demodData[bnum].maxDriftFromPreamble;
            syncindices[bnum] = bt_data[sitecount].demodData[bnum].preambleStartIndex;
        //    (bnum,  bt_data[sitecount].demodData[bnum].f0);
        //    results.F0[*siterator].SetValue(bnum,  bt_data[sitecount].demodData[bnum].f0);
        
        
            double *tp;
            if(results.DemodSignal[*siterator].GetSize()> 0)
            {
                results.DemodSignal[*siterator][bnum].GetPointers(tp, jp);
                for(int i = 0;i<bt_data[sitecount].demodData[bnum].demodfsk.size();i++)
                {
                    tp[i] = bt_data[sitecount].demodData[bnum].demodfsk[i];
                }
            }
            
            
            if(results.Fn[*siterator].GetSize() > 0)
            {
                results.Fn[*siterator][bnum].GetPointers(tp, jp);
                for(int i = 0;i<bt_data[sitecount].demodData[bnum].Fn.size();i++)
                {
                    tp[i]  =  bt_data[sitecount].demodData[bnum].Fn[i];
                }
            }
            
            if(results.DriftPer50us[*siterator].GetSize() > 0)
            {
                results.DriftPer50us[*siterator][bnum].GetPointers(tp, jp);
                for(int i = 0;i<bt_data[sitecount].demodData[bnum].driftPer50us.size();i++)
                {
                    tp[i]  =  bt_data[sitecount].demodData[bnum].driftPer50us[i];
                }
            }
            
            if(results.FxCcf[*siterator].GetSize() > 0)
            {
                results.FxCcf[*siterator][bnum].GetPointers(tp, jp);
                for(int i = 0;i<bt_data[sitecount].demodData[bnum].Fxccf.size();i++)
                {
                    tp[i]  =  bt_data[sitecount].demodData[bnum].Fxccf[i];
                }
            }
            
            if(results.dFxMaxValues[*siterator].GetSize() > 0)
            {
                results.dFxMaxValues[*siterator][bnum].GetPointers(tp, jp);
                for(int i = 0;i<bt_data[sitecount].demodData[bnum].dFxMaxValues.size();i++)
                {
                    tp[i]  =  bt_data[sitecount].demodData[bnum].dFxMaxValues[i];
                }
           }
        
        }
    
    
    
    
    
    }
  //    FloatS stopp = TIME.StopTimer()/1ms;
 // printf("Copy Time = ");
 //stopp.Print();      
 
    if(enablePlots)
    {
        BluetoothLeDemodPlotData plotdata;
        plotdata.demodResults = results;
        plotdata.cplxTime = cplxTimeDomainIn;
        PlotLeInfoTab(plotdata, plotTag);
    
    
    
    }

#endif

#endif

    return (0);
}

IntS ModDemodBluetooth::BasicRateModCharacteristics(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate,
                                                    const unsigned &analysisBytes, const bool &enableBurstDetect,
                                                    BluetoothModCharResults &results, const BoolS &enablePlots,
                                                    const StringS &plotTag)
{

    int NumSites = ActiveSites.GetNumSites();

    if (cplxTimeDomainIn.GetSize() < 2)
    {
        fprintf(stderr, "Bluetooth::BasicRateModCharacteristics:: ERROR, input "
                        "array is empty!\n");
        return (-1);
    }

    if (sampleRate > 8e6) // reduce bandwidth
    {
        Channelizer chan(sampleRate, true);

        chan.AddChannel(0.0, 8e6, sampleRate);
        chan.Channelize(cplxTimeDomainIn);
        chan.RetrieveTimeDomain(0, cplxTimeDomainIn);
        cplxTimeDomainIn /= cplxTimeDomainIn.GetSize();
    }

    std::vector<bt_br_demod_data> bt_data;
    std::vector<pthread_t>        demod_thread;
    std::vector<pthread_attr_t>   demod_thread_attrib;
    // std::vector<wFft> fftAlgos;
    wFft fftAlgorith;

    bool               threadit = false;
    DEMOD_EXECUTE_MODE mode     = m_pluginAccess.GetExecutionMode();
    if ((mode == MODE_PARALLEL && NumSites > 1) || (mode == MODE_PARALLEL_STATIC && NumSites >1))
        threadit = true;

    double *not_needed = NULL;

    bt_data.resize(NumSites);
    demod_thread.resize(NumSites);
    demod_thread_attrib.resize(NumSites);

    double   h;
    SiteIter siterator;
    int      sitecount;
    int      return_codez = 0;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {

        bt_data[sitecount].cplxCapNelm            = cplxTimeDomainIn[*siterator].GetSize();
        bt_data[sitecount].sampleRate             = sampleRate;
        bt_data[sitecount].demodData.maxNumBlocks = analysisBytes;
        bt_data[sitecount].fftAlgo                = &fftAlgorith; //&fftAlgos[sitecount];
        bt_data[sitecount].enableBurstDetection   = enableBurstDetect;

        bt_data[sitecount].demodData.numBlocksAnalyzed      = 0;
        bt_data[sitecount].demodData.numBlocksAnalyzedDrift = 0;
        bt_data[sitecount].demodData.pduType                = 0;
        bt_data[sitecount].demodData.dataStartIndex         = 0;
        bt_data[sitecount].demodData.minDeviation           = 0.0;
        bt_data[sitecount].demodData.minDevLoc              = 0;
        bt_data[sitecount].demodData.maxDeviation           = 0.0;
        bt_data[sitecount].demodData.maxDevLoc              = 0;
        bt_data[sitecount].demodData.avgDeviation           = 0.0;
        bt_data[sitecount].demodData.maxDriftPer50us        = 0.0;

        bt_data[sitecount].demodData.maxDriftRelativeToF0 = 0.0;
        bt_data[sitecount].demodData.icft                 = 0.0;
        bt_data[sitecount].demodData.maxDriftBlock        = 0;

        bt_data[sitecount].demodData.driftAnalysisStart = 0;
        bt_data[sitecount].demodData.driftAnalysisStop  = 0;

        ////
        bt_data[sitecount].cplxCap = NULL;

        if (bt_data[sitecount].cplxCapNelm)
            cplxTimeDomainIn[*siterator].GetPointers(bt_data[sitecount].cplxCap, not_needed);

        if (threadit)
        {
            //  TIME.StartTimer();
            pthread_attr_init(&demod_thread_attrib[sitecount]);
            pthread_attr_setdetachstate(&demod_thread_attrib[sitecount], PTHREAD_CREATE_JOINABLE);
            return_codez = pthread_create(&demod_thread[sitecount], &demod_thread_attrib[sitecount],
                                          do_bt_br_demodulation, &bt_data[sitecount]);
            //  FloatS kick =   TIME.StopTimer()/1ms;
            //  kick.Print();
            // printf("Thred\n");
        }
        else
        {
            do_bt_br_demodulation(&bt_data[sitecount]);
        }
    }

    unsigned maxNumBurstsAnalyzed = 0;
    unsigned maxNumCcf            = 0;
    unsigned maxNumdFx            = 0;
    unsigned maxnumFn             = 0;
    unsigned maxnumDriftPer50us   = 0;
    unsigned maxDemodFskSz        = 0;
    unsigned maxEnvelopeSz        = 0;

    // printf("\njouin\n");
    int demodArraySize = 0;

    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        //  printf("Before Results\n");

        if (threadit)
            pthread_join(demod_thread[sitecount], NULL);

        results.avgDeviation[*siterator]              = bt_data[sitecount].demodData.avgDeviation;
        results.maxDeviation[*siterator]              = bt_data[sitecount].demodData.maxDeviation;
        results.minDeviation[*siterator]              = bt_data[sitecount].demodData.minDeviation;
        results.maxDeviationLoc[*siterator]           = bt_data[sitecount].demodData.maxDevLoc;
        results.minDeviationLoc[*siterator]           = bt_data[sitecount].demodData.minDevLoc;
        results.maxDriftPer50us[*siterator]           = bt_data[sitecount].demodData.maxDriftPer50us;
        results.numBlocksAnalyzed[*siterator]         = bt_data[sitecount].demodData.numBlocksAnalyzed;
        results.numBlocksAnalyzedDrift[*siterator]    = bt_data[sitecount].demodData.numBlocksAnalyzedDrift;
        results.maxDriftRelativeToF0[*siterator]      = bt_data[sitecount].demodData.maxDriftRelativeToF0;
        results.F0[*siterator]                        = bt_data[sitecount].demodData.icft;
        results.maxDriftRelativeToF0Block[*siterator] = bt_data[sitecount].demodData.maxDriftBlock;

        results.driftAnalysisStartIdx[*siterator] = bt_data[sitecount].demodData.driftAnalysisStart;
        results.driftAnalysisStopIdx[*siterator]  = bt_data[sitecount].demodData.driftAnalysisStop;

        results.pduType[*siterator] = bt_data[sitecount].demodData.pduType;
        if (bt_data[sitecount].demodData.demodfsk.size() > demodArraySize)
            demodArraySize = bt_data[sitecount].demodData.demodfsk.size();

        if (bt_data[sitecount].demodData.envelope.size() > maxEnvelopeSz)
            maxEnvelopeSz = bt_data[sitecount].demodData.envelope.size();
    }

    results.demodfsk.Resize(demodArraySize, SV_CONTENT_LOSE);
    results.envelope.Resize(maxEnvelopeSz, SV_CONTENT_LOSE);
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        double *ptr, *junk;
        if (results.demodfsk.GetSize())
        {
            results.demodfsk[*siterator].GetPointers(ptr, junk);
            for (int i = 0; i < bt_data[sitecount].demodData.demodfsk.size(); i++)
                ptr[i] = bt_data[sitecount].demodData.demodfsk[i];
        }
        if (results.envelope.GetSize())
        {
            results.envelope[*siterator].GetPointers(ptr, junk);
            for (int i = 0; i < bt_data[sitecount].demodData.envelope.size(); i++)
                ptr[i] = bt_data[sitecount].demodData.envelope[i];
        }
    }

    if (enablePlots)
    {
        BluetoothBrDemodPlotData plotdata;
        plotdata.demodResults = results;
        plotdata.cplxTime     = cplxTimeDomainIn;
        PlotBrInfoTab(plotdata, plotTag);
    }

    return (0);
}

    }; // namespace APPS
};     // namespace UTL         
