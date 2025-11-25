///////////////////////////////////////////////////////////////////
// Name:          ModDemodDot11.cpp
// Purpose:       802.11ac Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Oct 25, 2012   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodDot11AC.h"
#include "UTL_ModDemodMath.h"
#include <stdio.h>

#include "UTL_ModDemodPlotter.h"


namespace UTL {
    namespace APPS {

ModDemodDot11AC::ModDemodDot11AC()
{
    m_chanTypeCache   = DOT11AC_CHAN_HT_80MHZ;
    m_ratCache        = 5;
    m_offsetBinCache  = 0;
    m_nReseqCplxCache = 0;
    m_FsReseqCache    = 160e6;
    m_FsMeasureCache  = 480e6;
}

ModDemodDot11AC::~ModDemodDot11AC() {}

Dot11OfdmWaveformData ModDemodDot11AC::GetWaveformData(const StringS &waveIdString)
{
    return (ModDemodDot11Ofdm::GetWaveformData(waveIdString));
}

IntS ModDemodDot11AC::ResequenceTimeDomain(FloatM1D &measArray, const UnsignedS stride)
{
    return (Deshuffle(measArray, stride));
}
IntS ModDemodDot11AC::ResequenceTimeDomainToComplex(FloatM1D &measArray, FloatM1D &complexOutArray,
                                                    const UnsignedS ifBin, const UnsignedS stride)
{
    return (DeshuffleToComplex2(measArray, complexOutArray, ifBin, stride));
    return (DeshuffleToComplex(measArray, complexOutArray, ifBin,
                               stride)); // original
}

/*
 * Calculate EVM
 */
IntS ModDemodDot11AC::Evm(FloatM1D &measArray, FloatM1D &refArray, const Dot11acChannelType chanType,
                          const Dot11PilotTracking PILOT_TRACK, const FloatS ifFreq, const FloatS sampleRate,
                          const Dot11EqualizerTraining EQ_TRAIN, const Dot11Trigger TRIGGER, OfdmEvmData &evm_results,
                          const BoolS &enablePlots, const StringS &plotTag)
{

    Dot11ChannelType newChan;
    switch (chanType)
    {
    case (DOT11AC_CHAN_HT_20MHZ):
        newChan = CHAN_HT_20MHZ;
        break;
    case (DOT11AC_CHAN_NON_HT_20MHZ):
        newChan = CHAN_NON_HT_20MHZ;
        break;
    case (DOT11AC_CHAN_HT_40MHZ):
        newChan = CHAN_HT_40MHZ;
        break;
    case (DOT11AC_CHAN_NON_HT_40MHZ):
        newChan = CHAN_NON_HT_40MHZ;
        break;
    case (DOT11AC_CHAN_HT_GF_20MHZ):
        newChan = CHAN_HT_GF_20MHZ;
        break;
    case (DOT11AC_CHAN_HT_GF_40MHZ):
        newChan = CHAN_HT_GF_40MHZ;
        break;
    case (DOT11AC_CHAN_HT_80MHZ):
        newChan = CHAN_HT_80MHZ;
        break;
    case (DOT11AC_CHAN_HT_160MHZ):
        newChan = CHAN_HT_160MHZ;
        break;
    default:
        fprintf(stderr, "802.11ac EVM. Error. Invalid Channel Type\n");
        return (-1);
    }

    OfdmDemod(measArray, refArray, newChan, PILOT_TRACK, ifFreq, sampleRate, EQ_TRAIN, TRIGGER, evm_results,
              enablePlots, plotTag);

    return (0);
}
void ModDemodDot11AC::EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel,
                                      const FloatS &measureFrequency, const FloatS &waveformRepeatPeriod,
                                      FloatS &totalCapturePeriod, const Dot11acChannelType chanType,
                                      RfTriggerSource &trigger)
{

    FloatS RepPeriod = waveformRepeatPeriod;
    FloatS FF        = 1 / RepPeriod;

    m_chanTypeCache = chanType;

    //    DOT11AC_CHAN_HT_20MHZ=1,  	///< High Throughput 20MHz bandwidth
    //    DOT11AC_CHAN_NON_HT_20MHZ, 	///< Legacy 20MHz bandwidth
    //    DOT11AC_CHAN_HT_40MHZ,		///< High Throughput 40MHz bandwidth
    //    DOT11AC_CHAN_NON_HT_40MHZ,  ///< Non High Throughput 40MHz bandwidth
    //    DOT11AC_CHAN_HT_GF_20MHZ,   ///< Greenfield 20MHz bandwidth
    //    DOT11AC_CHAN_HT_GF_40MHZ, 	///< Greenfield 40MHz bandwidth
    //    DOT11AC_CHAN_HT_80MHZ, 		///< High Throughput 80MHz bandwidth
    //    DOT11AC_CHAN_HT_160MHZ 		///< High Throughput 160MHz bandwidth

    SamplingParametersS params;
    UnsignedS           DRE     = 1;
    FloatS              period  = RepPeriod * DRE * 1.5;
    FloatS              FsReseq = 80e6;
    if (chanType == DOT11AC_CHAN_HT_80MHZ || chanType == DOT11AC_CHAN_HT_160MHZ || chanType == DOT11AC_CHAN_HT_40MHZ ||
        chanType == DOT11AC_CHAN_NON_HT_40MHZ || chanType == DOT11AC_CHAN_HT_GF_40MHZ)
    {

        if (chanType == DOT11AC_CHAN_HT_160MHZ)
        {
            DRE     = 1;
            FsReseq = 160e6;
        }
        if (chanType == DOT11AC_CHAN_HT_80MHZ)
        {
            DRE     = 1;
            FsReseq = 160e6;
        }

        period = RepPeriod * DRE * 1.5 * 5;

        RfHardwareType system = GetHardwareType();
        FloatS         maxFs  = 105e6;

        params = MD_MATH.CalculateUndersamplingParams(RepPeriod, 200e6, 120e6, maxFs);

        if (system == RF_TYPE_32_HB)
        {
            params.DigitizerSampleRate *= 2.0;
            params.DigitizerNpoints *= 2;
        }
    }
    else
    {

        params.DigitizerSampleRate = 40e6;
        params.DigitizerNpoints    = (unsigned)(params.DigitizerSampleRate / FF + 0.5);
        params.SamplingRatio       = 1;
        params.RfLoOffset          = 20e6;
        params.IfBinNumber =
            (unsigned)(params.RfLoOffset / (params.DigitizerSampleRate / params.DigitizerNpoints) + 0.5);
        params.TotalCaptureBandwidth = params.DigitizerSampleRate;
        period                       = RepPeriod * DRE * 1.5 * params.SamplingRatio;
        FsReseq                      = params.DigitizerSampleRate;
    }

    FloatS    DigFF = FF / params.SamplingRatio;
    UnsignedS DigN  = params.DigitizerNpoints;
    FloatS    DigFs = params.DigitizerSampleRate;

    FloatS loOffset = -params.RfLoOffset; //-78.125KHz * 1580;

    UnsignedS offsetBin = params.IfBinNumber; //(int)(MATH.Abs(loOffset)/AwgFF + 0.5);

    UnsignedS NReseq     = (int)(FsReseq / FF + 0.5);
    UnsignedS NReseqCplx = NReseq * 2;
    UnsignedS RAT        = (int)(FF / DigFF); // should be 1 for 20MHz

    m_ratCache        = RAT;
    m_offsetBinCache  = offsetBin;
    m_nReseqCplxCache = NReseqCplx;
    m_FsReseqCache    = FsReseq;
    m_FsMeasureCache  = DigFs * RAT;

    FloatS fracval;
    IntS   intval;
    MD_MATH.IntFrac(totalCapturePeriod / (1 / DigFs), fracval, intval);

    if (fracval != 0.0)
    {
        fprintf(stderr,
                "ModDemodDot11AC::EvmMeasureSetup -> Warning, Unable to "
                "resolve exact totalCapturePeriod. Actual capture period "
                "is: %f seconds \n",
                (intval * (1 / DigFs)).GetScalarValue());
    }

    DigN = intval;

    // printf("DigFs = %f   DigFF = %f  DigN = %u   AwgFs = %f  AwgFF = %f  AwgN =
    // %u\n", DigFs.GetScalarValue(), DigFF.GetScalarValue(),
    // DigN.GetScalarValue(), AwgFs.GetScalarValue(), AwgFF.GetScalarValue(),
    // AwgN.GetScalarValue());
    // printf("LoOffset = %f OffsetBin = %u    FsResq=%f   NResq=%u\n",
    // loOffset.GetScalarValue(), offsetBin.GetScalarValue(),
    // FsReseq.GetScalarValue(), NReseq.GetScalarValue());

    SetMeasureRangingMode(RF_RANGE_HIGH_SNR);

    if (chanType == DOT11AC_CHAN_HT_80MHZ || chanType == DOT11AC_CHAN_HT_160MHZ || chanType == DOT11AC_CHAN_HT_40MHZ ||
        chanType == DOT11AC_CHAN_NON_HT_40MHZ || chanType == DOT11AC_CHAN_HT_GF_40MHZ)
        MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, DigFs, DigN, DRE, 200e6, 200e6, trigger);
    else
        MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, DigFs, DigN, DRE, 40e6, 40e6,
                     MATH.Abs(loOffset),
                     trigger); // Change to 40MHz filters for Dragon Compatibility
                               // MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, DigFs,
                               // DigN, DRE, 50MHz, 50MHz, MATH.Abs(loOffset));       //Before
}
void ModDemodDot11AC::EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel,
                                      const FloatS &measureFrequency, const FloatS &waveformPeriod,
                                      const Dot11acChannelType chanType, RfTriggerSource &trigger)
{

    FloatS AwgPeriod = waveformPeriod;
    FloatS AwgFF     = 1 / AwgPeriod;

    m_chanTypeCache = chanType;

    //    DOT11AC_CHAN_HT_20MHZ=1,  	///< High Throughput 20MHz bandwidth
    //    DOT11AC_CHAN_NON_HT_20MHZ, 	///< Legacy 20MHz bandwidth
    //    DOT11AC_CHAN_HT_40MHZ,		///< High Throughput 40MHz bandwidth
    //    DOT11AC_CHAN_NON_HT_40MHZ,  ///< Non High Throughput 40MHz bandwidth
    //    DOT11AC_CHAN_HT_GF_20MHZ,   ///< Greenfield 20MHz bandwidth
    //    DOT11AC_CHAN_HT_GF_40MHZ, 	///< Greenfield 40MHz bandwidth
    //    DOT11AC_CHAN_HT_80MHZ, 		///< High Throughput 80MHz bandwidth
    //    DOT11AC_CHAN_HT_160MHZ 		///< High Throughput 160MHz bandwidth

    SamplingParametersS params;
    UnsignedS           DRE     = 1;
    FloatS              period  = AwgPeriod * DRE * 1.5;
    FloatS              FsReseq = 80e6;
    if (chanType == DOT11AC_CHAN_HT_80MHZ || chanType == DOT11AC_CHAN_HT_160MHZ || chanType == DOT11AC_CHAN_HT_40MHZ ||
        chanType == DOT11AC_CHAN_NON_HT_40MHZ || chanType == DOT11AC_CHAN_HT_GF_40MHZ)
    {

        if (chanType == DOT11AC_CHAN_HT_160MHZ)
        {
            DRE     = 1;
            FsReseq = 160e6;
        }
        if (chanType == DOT11AC_CHAN_HT_80MHZ)
        {
            DRE     = 1;
            FsReseq = 160e6;
        }

        period = AwgPeriod * DRE * 1.5 * 5;

        RfHardwareType system = GetHardwareType();
        FloatS         maxFs  = 105e6;

        params = MD_MATH.CalculateUndersamplingParams(AwgPeriod, 200e6, 120e6, maxFs);

        if (system == RF_TYPE_32_HB)
        {
            params.DigitizerSampleRate *= 2.0;
            params.DigitizerNpoints *= 2;
        }
    }
    else
    {

        params.DigitizerSampleRate = 40e6;
        params.DigitizerNpoints    = (unsigned)(params.DigitizerSampleRate / AwgFF + 0.5);
        params.SamplingRatio       = 1;
        params.RfLoOffset          = 20e6;
        params.IfBinNumber =
            (unsigned)(params.RfLoOffset / (params.DigitizerSampleRate / params.DigitizerNpoints) + 0.5);
        params.TotalCaptureBandwidth = params.DigitizerSampleRate;
        period                       = AwgPeriod * DRE * 1.5 * params.SamplingRatio;
        FsReseq                      = params.DigitizerSampleRate;
    }

    FloatS    DigFF = AwgFF / params.SamplingRatio;
    UnsignedS DigN  = params.DigitizerNpoints;
    FloatS    DigFs = params.DigitizerSampleRate;

    FloatS loOffset = -params.RfLoOffset; //-78.125KHz * 1580;

    UnsignedS offsetBin = params.IfBinNumber; //(int)(MATH.Abs(loOffset)/AwgFF + 0.5);

    UnsignedS NReseq     = (int)(FsReseq / AwgFF + 0.5);
    UnsignedS NReseqCplx = NReseq * 2;
    UnsignedS RAT        = (int)(AwgFF / DigFF); // should be 1 for 20MHz

    m_ratCache        = RAT;
    m_offsetBinCache  = offsetBin;
    m_nReseqCplxCache = NReseqCplx;
    m_FsReseqCache    = FsReseq;
    m_FsMeasureCache  = DigFs * RAT;

    // printf("DigFs = %f   DigFF = %f  DigN = %u   AwgFs = %f  AwgFF = %f  AwgN =
    // %u\n", DigFs.GetScalarValue(), DigFF.GetScalarValue(),
    // DigN.GetScalarValue(), AwgFs.GetScalarValue(), AwgFF.GetScalarValue(),
    // AwgN.GetScalarValue());
    // printf("LoOffset = %f OffsetBin = %u    FsResq=%f   NResq=%u\n",
    // loOffset.GetScalarValue(), offsetBin.GetScalarValue(),
    // FsReseq.GetScalarValue(), NReseq.GetScalarValue());

    SetMeasureRangingMode(RF_RANGE_HIGH_SNR);

    if (chanType == DOT11AC_CHAN_HT_80MHZ || chanType == DOT11AC_CHAN_HT_160MHZ || chanType == DOT11AC_CHAN_HT_40MHZ ||
        chanType == DOT11AC_CHAN_NON_HT_40MHZ || chanType == DOT11AC_CHAN_HT_GF_40MHZ)
        MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, DigFs, DigN, DRE, 200e6, 200e6, trigger);
    else
        MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, DigFs, DigN, DRE, 40e6, 40e6,
                     MATH.Abs(loOffset),
                     trigger); // Change to 40MHz filters for Dragon Compatibility
                               // MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, DigFs,
                               // DigN, DRE, 50MHz, 50MHz, MATH.Abs(loOffset));       //Before
}
void ModDemodDot11AC::EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel,
                                      const FloatS &measureFrequency, const Dot11OfdmWaveformData &waveformData,
                                      const Dot11acChannelType chanType, RfTriggerSource &trigger)
{

    FloatS    AwgFs     = waveformData.bbSampleRate;
    UnsignedS AwgN      = waveformData.bbSamples;
    FloatS    AwgPeriod = AwgN / AwgFs;
    // FloatS AwgFF = 1/AwgPeriod;

    EvmMeasureSetup(measurePin, measureLevel, measureFrequency, AwgPeriod, chanType, trigger);
}
FloatM1D ModDemodDot11AC::GetMeasureTimeDomain(const BoolS &calibrated, const BoolS &raw)
{

    if (raw || m_ratCache == 1)
    {
        return (ModDemodHw::GetMeasureTimeDomain(calibrated));
    }

    FloatM1D timeDomainShuffled;
    if (m_ratCache == 3 || m_ratCache == 5 || m_ratCache == 7)
    {
        timeDomainShuffled = ModDemodHw::GetMeasureTimeDomain(calibrated);
        ResequenceTimeDomain(timeDomainShuffled, m_ratCache);
    }
    else
    {
        fprintf(stderr,
                "Error::ModDemodDot11AC::GetMeasureTimeDomain->Invalid "
                "sampling stride %u\n",
                m_ratCache.GetScalarValue());
    }
    return (timeDomainShuffled);
}
RfPowerSpectrum ModDemodDot11AC::GetMeasurePowerSpectrum(const FloatS &desiredRbw)
{

    RfPowerSpectrum testDebug;
    BoolS           isComplex = ModDemodHw::GetMeasureIsComplexCache();

    if (isComplex) // If complex, nothing to descramble
    {
        testDebug = ModDemodHw::GetMeasurePowerSpectrum(desiredRbw);
    }
    else
    {

        FloatM1D junk        = GetMeasureTimeDomain(true);
        FloatS   measureFreq = ModDemodHw::GetMeasureFreqCache();
        FloatS   loOffset    = MATH.Abs(ModDemodHw::GetMeasureLoOffsetCache());
        FloatS   loFreq      = ModDemodHw::GetMeasureFreqCache() + ModDemodHw::GetMeasureLoOffsetCache();

        FloatS DigFs       = ModDemodHw::GetMeasureSampleRateCache();
        FloatS EffectiveFs = DigFs * m_ratCache;

        BoolS isComplex = ModDemodHw::GetMeasureIsComplexCache();

        testDebug.CreateFromRealTime(junk, EffectiveFs, desiredRbw, loFreq);
    }
    return (testDebug);
}
FloatS ModDemodDot11AC::ChannelTypeToBandwidth(const Dot11acChannelType &chanType)
{
    FloatS bandwidth = 0.0;
    ;
    switch (chanType)
    {
    case (DOT11AC_CHAN_HT_20MHZ):
        bandwidth = 18e6;
        break;
    case (DOT11AC_CHAN_NON_HT_20MHZ):
        bandwidth = 16.36e6;
        break;
    case (DOT11AC_CHAN_HT_GF_20MHZ):
        bandwidth = 18e6;
        break;
    case (DOT11AC_CHAN_HT_40MHZ):
    case (DOT11AC_CHAN_NON_HT_40MHZ):
    case (DOT11AC_CHAN_HT_GF_40MHZ):
        bandwidth = 36e6;
        break;
    case (DOT11AC_CHAN_HT_80MHZ):
        bandwidth = 78e6;
        break;
    case (DOT11AC_CHAN_HT_160MHZ):
        bandwidth = 156e6;
        break;
    default:
        fprintf(stderr, "802.11ac EVM. Error. Invalid Channel Type\n");
    }

    return (bandwidth);
}
FloatM ModDemodDot11AC::GetChannelPower(const FloatM &RfFreq, const BoolS &BurstDetect, const BoolS &enablePlots,
                                        const StringS &plotTag)
{
    FloatM             channelPower = -999.9;
    Dot11acChannelType chanType     = m_chanTypeCache;

    FloatM1D  timed     = GetMeasureTimeDomain(true);
    BoolS     isComplex = ModDemodHw::GetMeasureIsComplexCache();
    FloatS    DigFs     = ModDemodHw::GetMeasureSampleRateCache();
    UnsignedS samples   = ModDemodHw::GetMeasureNumSamplesCache();

    RfPowerSpectrum spectrum;

    if (isComplex && m_ratCache == 1) // cant be undersampled
    {
        if (BurstDetect)
        {

            RfEnvelope envel;
            envel.CreateFromCplxTime(timed, GetMeasureSampleRateCache());

            IntM startIndex = envel.GetBurstStartIndex(4e-6);
            timed           = MD_MATH.SliceComplexArray(timed, startIndex * 2, timed.GetSize());

            // VSAPlotter::PLOT.BasicLine("Time Domain", "time", "test", timed);

            SiteIter siterator  = ActiveSites.Begin();
            FloatS   centerFreq = RfFreq[*siterator];

            spectrum.CreateFromCplxTime(timed, DigFs, DigFs / samples, centerFreq);
        }
        else
            spectrum = GetMeasurePowerSpectrum(DigFs / samples);
    }
    else // We are real and/or undersampled
    {

        // printf("real\n");
        FloatS    DigFs       = ModDemodHw::GetMeasureSampleRateCache();
        FloatS    EffectiveFs = DigFs * m_ratCache;
        UnsignedS samples     = ModDemodHw::GetMeasureNumSamplesCache();

        if (BurstDetect)
        {
            FloatM1D   timed = GetMeasureTimeDomain(true);
            RfEnvelope envel;
            envel.CreateFromCplxTime(timed, GetMeasureSampleRateCache()); // NOTE:: This is a real signal,
                                                                          // but using the CplxTime for
                                                                          // speed. Will basicalyl create a
                                                                          // 2 sample smoother

            IntM startIndex = envel.GetBurstStartIndex(4e-6);
            timed           = MD_MATH.SliceRealArray(timed, startIndex * 2, timed.GetSize());

            // startIndex.Print();
            FloatS   sampleRate = GetMeasureSampleRateCache();
            SiteIter siterator  = ActiveSites.Begin();
            FloatS   centerFreq = RfFreq[*siterator];

            FloatS measureFreq = ModDemodHw::GetMeasureFreqCache();
            FloatS loOffset    = MATH.Abs(ModDemodHw::GetMeasureLoOffsetCache());
            FloatS loFreq      = ModDemodHw::GetMeasureFreqCache() + ModDemodHw::GetMeasureLoOffsetCache();
            FloatS DigFs       = ModDemodHw::GetMeasureSampleRateCache();
            FloatS EffectiveFs = DigFs * m_ratCache;

            // printf("Lo Ffreq  %f\n", loFreq.GetScalarValue());
            spectrum.CreateFromRealTime(timed, EffectiveFs, EffectiveFs / samples, loFreq);
        }
        else
            spectrum = GetMeasurePowerSpectrum(EffectiveFs / samples);
    }

    FloatS integrationBw = ChannelTypeToBandwidth(chanType);
    channelPower         = spectrum.GetBandPower(RfFreq, integrationBw);

    if (enablePlots)
    {
        // spectrum.SetPlotBandwidth(integrationBw*2);
        // spectrum.SetPlotBandwidth(200MHz);
        spectrum.Plot(plotTag);
    }

    return (channelPower);
}

IntS ModDemodDot11AC::GetEvm(const Dot11OfdmWaveformData &waveformData, const Dot11PilotTracking PILOT_TRACK,
                             OfdmEvmData &evmResults, const BoolS &enablePlots, const StringS &plotTag)
{
    return (GetEvm(waveformData, PILOT_TRACK, LONG_TRAINING_ONLY, evmResults, enablePlots, plotTag));
}
IntS ModDemodDot11AC::GetEvm(const Dot11OfdmWaveformData &waveformData, const Dot11PilotTracking PILOT_TRACK,
                             const Dot11EqualizerTraining EQ_TRAIN, OfdmEvmData &evmResults, const BoolS &enablePlots,
                             const StringS &plotTag)
{
    FloatM1D timeDomain = GetMeasureTimeDomain(false, true); // get zee raw time domain
    FloatM1D cplx(m_nReseqCplxCache);

    FloatM1D cplxRef;
    cplxRef      = waveformData.refArray;
    FloatS refFs = waveformData.refSampleRate;

    if (m_ratCache > 1)
    {

        if (cplx.GetSize() != 0 && timeDomain.GetSize() != 0 && m_offsetBinCache < timeDomain.GetSize())
            ResequenceTimeDomainToComplex(timeDomain, cplx, m_offsetBinCache, m_ratCache);
        else
            fprintf(stderr, "ModDemodDot11AC::GetEvm -> Error, invalid resequence parameters\n");
    }
    else
        cplx = timeDomain;

    if (refFs != m_FsReseqCache)
    {
        if (refFs < m_FsReseqCache) // decimate measure
        {

            FloatS fr;
            IntS   in;
            MD_MATH.IntFrac(m_FsReseqCache / refFs, fr, in);
            if (fr != 0.0)
            {
                fprintf(stderr, "ERROR::ModDemodDot11AC::GetEvm--> reference and "
                                "measure sample rates are not integer related\n");
                return (-1);
            }
            FloatM1D im, qm;
            MD_MATH.DeInterleaveComplex(cplx, im, qm);
            im = MATH.Decimate(im, in);
            qm = MATH.Decimate(qm, in);
            MD_MATH.InterleaveComplex(im, qm, cplx);
        }
        else // Interpolate measure
        {

            FloatS fr;
            IntS   in;
            MD_MATH.IntFrac(refFs / m_FsReseqCache, fr, in);
            if (fr != 0.0)
            {
                fprintf(stderr, "ERROR::ModDemodDot11AC::GetEvm--> reference and "
                                "measure sample rates are not integer related\n");
                return (-1);
            }
            FloatM1D im, qm;
            MD_MATH.DeInterleaveComplex(cplx, im, qm);
            im = MATH.UpSample(im, in, UP_SAMPLE_IDEAL);
            qm = MATH.UpSample(qm, in, UP_SAMPLE_IDEAL);
            MD_MATH.InterleaveComplex(im, qm, cplx);
        }
    }

    return (Evm(cplx, cplxRef, m_chanTypeCache, PILOT_TRACK, 0.0, refFs, EQ_TRAIN, DOT11_FREE_RUN, evmResults,
                enablePlots, plotTag));
}

// void ModDemodDot11AC::SourceWaveform( const PinM& SourcePin, const StringS
// &waveName, BasicRfWaveform &data, const FloatM& SourceFrequency, const
// FloatM& SourceLevel, const BoolS& LoadWave, const StringS &syncRef , const
// UnsignedS &loops)
//{
//
//        UnsignedS size = data.bbSamples;
//        if(size!=data.iArray.GetSize())
//        {
//            data.iArray.Resize(size, SV_CONTENT_KEEP);
//            data.qArray.Resize(size, SV_CONTENT_KEEP);
//        }
//        FloatS bbSampleRate = data.bbSampleRate;
////        FloatS filter = 45MHz;
////        if(bbSampleRate == 200MHz)
////            filter = 200MHz;
//      //  ModDemodHw::SourceWaveform(SourcePin, waveName, SourceFrequency,
//      SourceLevel, wave.iArray, wave.qArray, wave.bbSampleRate, filter,
//      LoadWave);
//
//        ModDemodHw::SourceWaveform(SourcePin, waveName, data, SourceFrequency,
//        SourceLevel, LoadWave, syncRef, loops);
//
//      //  ModDemodHw::SourceWaveform(SourcePin, waveName, SourceFrequency,
//      SourceLevel, data.iArray, data.qArray, bbSampleRate,filter, LoadWave);
//
//
//}
// void ModDemodDot11AC::SourceWaveform( const PinM& SourcePin, const StringS&
// UrfTag, const FloatM& SourceFrequency, const FloatM& SourceLevel, const
// BoolS& LoadWave)
//{
//    ModDemodHw::SourceWaveform(SourcePin,  UrfTag,  SourceFrequency,
//    SourceLevel,   LoadWave);
//}
// void ModDemodDot11AC::SourceWaveform( const PinM& SourcePin, const StringS&
// waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D
// iArray, FloatM1D qArray, const FloatS& SampleRate, const BoolS& LoadWave,
// const StringS &syncRef , const UnsignedS &loops )
//{
//
//    ModDemodHw::SourceWaveform( SourcePin, waveName, SourceFrequency,
//    SourceLevel, iArray, qArray, SampleRate, LoadWave, syncRef, loops);
//
//
//}
// void ModDemodDot11AC::SourceWaveform( const PinM& SourcePin, const StringS&
// waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D
// iArray, FloatM1D qArray, const FloatS& SampleRate, const FloatS& FilterFreq,
// const BoolS& LoadWave, const StringS &syncRef , const UnsignedS &loops)
//{
//    ModDemodHw::SourceWaveform(SourcePin, waveName,SourceFrequency,
//    SourceLevel, iArray,qArray,SampleRate, FilterFreq,LoadWave, syncRef,
//    loops);
//
//}

    }; // namespace APPS
};     // namespace UTL         
