///////////////////////////////////////////////////////////////////
// Name:          ModDemodDot11AG.cpp
// Purpose:       802.11a/g Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Oct 24, 2012   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodDot11AG.h"

#include "UTL_ModDemodPlotter.h"

#include <stdio.h>


namespace UTL {
    namespace APPS {

ModDemodDot11AG::ModDemodDot11AG() {}

ModDemodDot11AG::~ModDemodDot11AG() {}
// void ModDemodDot11AG::EvmMeasureSetup(const PinM &measurePin, const FloatM
// &measureLevel, const FloatS &measureFrequency, const StringS &waveIdTag,
// const FloatS &capturePeriodSeconds)
//{
//
//    FloatS SampleRate = 40MHz;
//
//
//    FloatS referenceSampleRate = GetReferenceSampleRate(waveIdTag);
//
//    if(referenceSampleRate!=SampleRate)
//    {
//        fprintf(stderr, "ERROR:: ModDemodDot11AG::EvmMeasureSetup -> reference
//        waveform sample rate must be 40MHz, aborting! FS = %f\n",
//        referenceSampleRate.GetScalarValue());
//      //  return;
//    }
//
//
//    FloatS1D refArray;
//    GetCplxReferenceArray(waveIdTag, refArray);
//    UnsignedS numCaptureSamples = refArray.GetSize();
//
//    numCaptureSamples = (unsigned)MATH.Round(
//    capturePeriodSeconds/SampleRate);
//
// printf("Number of capture samples = %u\n",
// numCaptureSamples.GetScalarValue());
//    FloatS IfFreq = 20MHz;
//
//    MeasureSetup(measurePin, measureLevel, measureFrequency, -IfFreq,
//    SampleRate, numCaptureSamples, 1, 65MHz, 65MHz, IfFreq);
//
//
//
//}

Dot11OfdmWaveformData ModDemodDot11AG::GetWaveformData(const StringS &waveIdString)
{
    return (ModDemodDot11Ofdm::GetWaveformData(waveIdString));
}

void ModDemodDot11AG::SpectralMaskMeasureSetup(const PinM &measurePin, const FloatM &measureLevel,
                                               const FloatS &measureFrequency, const FloatS &capturePeriod)
{

    FloatS    targetClock       = 124.9999e6; // Need at least 30MHz of Bandwidth for the spectral mask.
    FloatS    SampleRate        = targetClock / 2.0;
    FloatS    IfFreq            = targetClock / 4.0;
    FloatS    loOffset          = -IfFreq;
    UnsignedS numCaptureSamples = UnsignedS((unsigned)MATH.Round(capturePeriod * SampleRate));

    MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, SampleRate, numCaptureSamples, 1, 65e6, 65e6,
                 IfFreq);
}
void ModDemodDot11AG::PowerMeasureSetup(const PinM &measurePin, const FloatM &measureLevel,
                                        const FloatS &measureFrequency, const FloatS &capturePeriod)
{
    FloatS    SampleRate        = 40e6;
    FloatS    IfFreq            = 20e6;
    UnsignedS numCaptureSamples = UnsignedS((unsigned)MATH.Round(capturePeriod * SampleRate));
    MeasureSetup(measurePin, measureLevel, measureFrequency, -IfFreq, SampleRate, numCaptureSamples, 1, 65e6, 65e6,
                 IfFreq);
}

void ModDemodDot11AG::EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel,
                                      const FloatS &measureFrequency, const Dot11OfdmWaveformData &waveformData)
{
    FloatS SampleRate = 40e6;

    UnsignedS basebandSamples     = waveformData.bbSamples;
    FloatS    basebandSampleRate  = waveformData.bbSampleRate;  // GetBasebandSampleRate(waveIdTag);
    FloatS    referenceSampleRate = waveformData.refSampleRate; // GetReferenceSampleRate(waveIdTag);

    if (referenceSampleRate != SampleRate)
    {
        fprintf(stderr,
                "ERROR:: ModDemodDot11AG::EvmMeasureSetup -> reference "
                "waveform sample rate must be 40MHz, aborting! FS = %f\n",
                referenceSampleRate.GetScalarValue());
        //  return;
    }

    UnsignedS numCaptureSamples = waveformData.refArray.GetSize();

    if (basebandSampleRate != 0.0)
    {
        FloatS fr;
        IntS   in;
        MD_MATH.IntFrac(basebandSampleRate / SampleRate, fr, in);

        //      printf("Sample Reate BB Rate %f %f\n",
        //      basebandSampleRate.GetScalarValue(), SampleRate.GetScalarValue());
        if (fr != 0.0 && fr != 0.5)
        {
            fprintf(stderr, "ERROR:: ModDemodDot11AG::EvmMeasureSetup -> baseband "
                            "sample rate is not an integer multiple of capture rate, "
                            "aborting!  \n");
            return;
        }
        numCaptureSamples = basebandSamples / UnsignedS((unsigned)MATH.Round(basebandSampleRate / SampleRate));
    }

    // printf("Number of capture samples = %u\n",
    // numCaptureSamples.GetScalarValue());
    FloatS IfFreq = 20e6;

    MeasureSetup(measurePin, measureLevel, measureFrequency, -IfFreq, SampleRate, numCaptureSamples, 1, 40e6, 40e6,
                 IfFreq);
}

IntS ModDemodDot11AG::GetEvm(const Dot11OfdmWaveformData &waveformData, const Dot11PilotTracking PILOT_TRACK,
                             const Dot11EqualizerTraining EQ_TRAIN, OfdmEvmData &evmResults, const BoolS &enablePlots,
                             const StringS &plotTag)
{
    FloatM1D cplxCap = GetMeasureTimeDomain(false);
    FloatM1D cplxRef;
    cplxRef = waveformData.refArray;

    //    printf("call evm  %u    %u\n", cplxCap.GetSize(), cplxRef.GetSize());
    return (
        Evm(cplxCap, cplxRef, PILOT_TRACK, 0e6, 40e6, EQ_TRAIN, DOT11_FREE_RUN, evmResults, enablePlots, plotTag));
}
FloatM ModDemodDot11AG::GetChannelPower(const FloatM &RfFreq, const BoolS &BurstDetect, const BoolS &enablePlots,
                                        const StringS &plotTag)
{
    RfPowerSpectrum spectrum;
    if (BurstDetect)
    {
        FloatM1D   timed = GetMeasureTimeDomain(true);
        RfEnvelope envel;
        envel.CreateFromCplxTime(timed, GetMeasureSampleRateCache());

        IntM startIndex = envel.GetBurstStartIndex(4e-6);
        timed           = MD_MATH.SliceComplexArray(timed, startIndex * 2, timed.GetSize());

        // VSAPlotter::PLOT.BasicLine("Time Domain", "time", "test", timed);

        FloatS   sampleRate = GetMeasureSampleRateCache();
        SiteIter siterator  = ActiveSites.Begin();
        FloatS   centerFreq = RfFreq[*siterator];

        // TODO:: sampleRate/timed.GetSize() is wrong because data is complex
        spectrum.CreateFromCplxTime(timed, sampleRate, sampleRate / timed.GetSize(), centerFreq);
    }
    else
        spectrum = GetMeasurePowerSpectrum();

    FloatM power = spectrum.GetBandPower(RfFreq, 16.25e6);
    if (enablePlots)
    {
        spectrum.Plot(); // Todo add optional plot ta
    }

    return (power);
}

BoolM ModDemodDot11AG::GetSpectralMaskResult(const FloatM &RfFreq, const BoolS &enablePlots, const StringS &plotTag)
{
    BoolM maskPass = true;

    RfPowerSpectrum spectrum  = GetMeasurePowerSpectrum(100e3 / 1.5); // Get spectrum in 100KHz rbw
    FloatM          peakPower = spectrum.GetPeakPower(RfFreq, 18e6);
    spectrum.SetBandMarker(RfFreq, 18e6, peakPower);

    spectrum.SetLinearMarker(RfFreq - 11e6, peakPower - 20/*dB*/, RfFreq - 9e6, peakPower);
    spectrum.SetLinearMarker(RfFreq + 9e6, peakPower, RfFreq + 11e6, peakPower - 20.0/*dB*/);
    spectrum.SetLinearMarker(RfFreq - 20e6, peakPower - 28/*dB*/, RfFreq - 11e6, peakPower - 20.0);
    spectrum.SetLinearMarker(RfFreq + 11e6, peakPower - 20.0, RfFreq + 20e6, peakPower - 28.0/*dB*/);
    spectrum.SetLinearMarker(RfFreq - 30e6, peakPower - 40/*dB*/, RfFreq - 20e6, peakPower - 28.0);
    spectrum.SetLinearMarker(RfFreq + 20e6, peakPower - 28.0, RfFreq + 30e6, peakPower - 40.0/*dB*/);

    if (enablePlots)
    {
        spectrum.SetPlotBandwidth(60e6);
        spectrum.Plot(plotTag);
    }

    return (spectrum.MarkerMask(RfFreq, 60e6));
}

FloatS ModDemodDot11AG::GetChannelBandwidth() { return (52 * 312.5e3); }

/*
 * Calculate EVM
 */
IntS ModDemodDot11AG::Evm(FloatM1D &measArray, FloatM1D &refArray, const Dot11PilotTracking PILOT_TRACK,
                          const FloatS ifFreq, const FloatS sampleRate, const Dot11EqualizerTraining EQ_TRAIN,
                          const Dot11Trigger TRIGGER, OfdmEvmData &evm_results, const BoolS &enablePlots,
                          const StringS &plotTag)
{

    OfdmDemod(measArray, refArray, CHAN_NON_HT_20MHZ, PILOT_TRACK, ifFreq, sampleRate, EQ_TRAIN, TRIGGER, evm_results,
              enablePlots, plotTag);

    return (0);
}

// void ModDemodDot11AG::SourceWaveform( const PinM& SourcePin,const StringS
// &waveName, BasicRfWaveform &data, const FloatM& SourceFrequency, const
// FloatM& SourceLevel, const BoolS& LoadWave, const StringS &syncRef  , const
// UnsignedS &loops  )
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
//
//        ModDemodHw::SourceWaveform(SourcePin, waveName, data, SourceFrequency,
//        SourceLevel, LoadWave, syncRef, loops);
//
//      //  ModDemodHw::SourceWaveform(SourcePin, waveName, SourceFrequency,
//      SourceLevel, data.iArray, data.qArray, bbSampleRate,filter, LoadWave);
//
//
//}

// void ModDemodDot11AG::SourceWaveform( const PinM& SourcePin, const StringS&
// UrfTag, const FloatM& SourceFrequency, const FloatM& SourceLevel, const
// BoolS& LoadWave)
//{
//    ModDemodHw::SourceWaveform(SourcePin,  UrfTag,  SourceFrequency,
//    SourceLevel,   LoadWave);
//}
#if 0
void ModDemodDot11AG::SourceWaveform( const PinM& SourcePin, const StringS& waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D iArray, FloatM1D qArray, const FloatS& SampleRate, const BoolS& LoadWave, const StringS &syncRef  , const UnsignedS &loops )
{

    ModDemodHw::SourceWaveform( SourcePin, waveName, SourceFrequency, SourceLevel, iArray, qArray, SampleRate, LoadWave, syncRef, loops);


}
void ModDemodDot11AG::SourceWaveform( const PinM& SourcePin, const StringS& waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D iArray, FloatM1D qArray, const FloatS& SampleRate, const FloatS& FilterFreq, const BoolS& LoadWave, const StringS &syncRef  , const UnsignedS &loops )
{
    ModDemodHw::SourceWaveform(SourcePin, waveName,SourceFrequency, SourceLevel, iArray,qArray,SampleRate, FilterFreq,LoadWave, syncRef, loops);

}

#endif

    }; // namespace APPS
};     // namespace UTL         
