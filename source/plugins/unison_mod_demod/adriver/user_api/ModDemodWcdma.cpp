///////////////////////////////////////////////////////////////////
// Name:          ModDemodWcdma.cpp
// Purpose:       Wcdma Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Oct 6, 2011   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodWcdma.h"
#include "UTL_ModDemodPlotter.h"
#include <stdio.h>
#include <vector>

using namespace std;

namespace UTL {
    namespace APPS {

int WcdmaWaveformData::LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath)
{

    SitesContext cxt(LOADED_SITES_TYPE);
    int          ret = m_waveReader.LoadWaveformFile(waveIdString, waveformFilePath);

    static_cast<BasicRfWaveform &>(*(this)) = m_waveReader.GetBasicWaveform(waveIdString);

    //  FloatS1D iarray, qarray, filter, ichip, qchip, ref;
    FloatS1D filterx, ichip, qchip, ref;
    //    GetBasebandArrays(urfTag, iarray, qarray);

    m_waveReader.GetFilterFreqResponse(waveIdString, filterx);
    m_waveReader.GetReferenceArray(waveIdString, ref);

    m_waveReader.GetIdealIChips(waveIdString, ichip);
    m_waveReader.GetIdealQChips(waveIdString, qchip);

    // iArray = iarray;
    // qArray = qarray;
    // bbSampleRate = GetBasebandSampleRate(urfTag);
    //  bbPeakToAverage = GetBasebandPeakToAverage(urfTag);

    refSpectrum   = ref;
    filter        = filterx;
    iIdeal        = ichip;
    qIdeal        = qchip;
    chipRate      = m_waveReader.GetIdealChipRate(waveIdString);
    refSampleRate = m_waveReader.GetReferenceSampleRate(waveIdString);
    bbBandwidth   = m_waveReader.GetBasebandBandwidth(waveIdString);

    OversamplingRatio = IntS((int)MATH.Round(refSampleRate / chipRate));

    numSlots = (bbSamples / OversamplingRatio) / 2560;

    return (ret);
}

ModDemodWcdma::ModDemodWcdma() { m_numAdjacentChannels = 1; }

ModDemodWcdma::~ModDemodWcdma() {}
WcdmaWaveformData ModDemodWcdma::GetWaveformData(const StringS &urfTag)
{
    SitesContext      cxt(LOADED_SITES_TYPE);
    WcdmaWaveformData data;

    static_cast<BasicRfWaveform &>(data) = m_waveAccess.GetBasicWaveform(urfTag);

    //  FloatS1D iarray, qarray, filter, ichip, qchip, ref;
    FloatS1D filter, ichip, qchip, ref;
    //    GetBasebandArrays(urfTag, iarray, qarray);

    m_waveAccess.GetFilterFreqResponse(urfTag, filter);
    m_waveAccess.GetReferenceArray(urfTag, ref);

    m_waveAccess.GetIdealIChips(urfTag, ichip);
    m_waveAccess.GetIdealQChips(urfTag, qchip);

    // data.iArray = iarray;
    // data.qArray = qarray;
    // data.bbSampleRate = GetBasebandSampleRate(urfTag);
    //  data.bbPeakToAverage = GetBasebandPeakToAverage(urfTag);

    data.refSpectrum   = ref;
    data.filter        = filter;
    data.iIdeal        = ichip;
    data.qIdeal        = qchip;
    data.chipRate      = m_waveAccess.GetIdealChipRate(urfTag);
    data.refSampleRate = m_waveAccess.GetReferenceSampleRate(urfTag);
    data.bbBandwidth   = m_waveAccess.GetBasebandBandwidth(urfTag);

    data.OversamplingRatio = IntS((int)MATH.Round(data.refSampleRate / data.chipRate));

    data.numSlots = (data.bbSamples / data.OversamplingRatio) / 2560;

    return (data);
}

IntS ModDemodWcdma::Evm(FloatM1D &measureArray, WcdmaWaveformData &referenceWaveData, WcdmaEvmData &evmResults,
                        const BoolS &enablePlots, const StringS &plotTag)
{

    return (m_gdemodAccess.Evm(measureArray, referenceWaveData.iIdeal, referenceWaveData.qIdeal,
                               referenceWaveData.refSpectrum, referenceWaveData.filter, referenceWaveData.bbSampleRate,
                               referenceWaveData.bbSampleRate / 4, referenceWaveData.OversamplingRatio, evmResults,
                               enablePlots, plotTag));
}

IntS ModDemodWcdma::Evm(FloatM1D &measure_array, FloatM1D &i_ideal, FloatM1D &q_ideal, FloatM1D &spectrum,
                        FloatM1D &filter, const FloatS &sample_rate, const FloatS &f_if, const IntS &osr,
                        WcdmaEvmData &evmResults, const BoolS &enablePlots, const StringS &plotTag)
{
    return (m_gdemodAccess.Evm(measure_array, i_ideal, q_ideal, spectrum, filter, sample_rate, f_if, osr, evmResults,
                               enablePlots, plotTag));
}

void ModDemodWcdma::AclrMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                                     const UnsignedS &numTimeslots, const UnsignedS &numAdjacentChannels,
                                     const UnsignedS numDreAverages)
{
    FloatS fsScale = (double)numAdjacentChannels;
    if (numAdjacentChannels > 2)
    {
        fprintf(stderr, "ModDemodWcdma::AclrMeasureSetup::Error-> Max number of "
                        "adjacent channels is 2!\n");
        fsScale = 2.0;
    }
    m_numAdjacentChannels = numAdjacentChannels;

    FloatS    sampleRate    = 23.04e6 * fsScale;
    FloatS    digLoFreq     = 46.08e6 / 2.0;
    FloatS    capturePeriod = numTimeslots * (10e-3 / 15);
    UnsignedS numSamples    = (unsigned)((capturePeriod / (1 / sampleRate)) + 0.5);
    UnsignedS numAverages   = numDreAverages;
    FloatS    loOffset      = -digLoFreq;

    ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, sampleRate, numSamples, numAverages,
                             50e6, 50e6, digLoFreq);
}

void ModDemodWcdma::PowerMeasureSetup(const PinM &measurePin, const FloatM &measureLevel,
                                      const FloatS &measureFrequency, const UnsignedS &numTimeslots)
{

    FloatS    sampleRate    = 23.04e6 / 4;
    FloatS    digLoFreq     = 46.08e6 / 2.0;
    FloatS    capturePeriod = numTimeslots * (10e-3 / 15);
    UnsignedS numSamples    = (unsigned)((capturePeriod / (1 / sampleRate)) + 0.5);
    UnsignedS numAverages   = 1;
    FloatS    loOffset      = -digLoFreq;

    ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, sampleRate, numSamples, numAverages,
                             50e6, 50e6, digLoFreq);
}

FloatM ModDemodWcdma::GetChannelPower(const FloatM &RfFreq, const BoolS &enablePlots, const StringS &plotTag)
{
    RfPowerSpectrum spectrum = GetMeasurePowerSpectrum();

    FloatM power = spectrum.GetBandPower(RfFreq, 3.84e6);
    if (enablePlots)
    {

        spectrum.SetPlotBandwidth(7.68e6, ModDemodHw::GetMeasureFreqCache());
        spectrum.Plot(plotTag);
    }

    return (power);
}

void ModDemodWcdma::EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                                    const WcdmaWaveformData &waveformData)
{

    // TODO::Need to add some error checking in here
    FloatS    finalSampleRate = waveformData.refSampleRate;
    FloatS    finalIf         = finalSampleRate / 4.0;
    FloatS    adcClock        = ModDemodHw::ComputeDigitizerSampleClock(finalSampleRate); // 61.44MHz*2;
    FloatS    loOffset        = -adcClock / 4.0;
    FloatS    ddcLo           = MATH.Abs(loOffset + finalIf);
    UnsignedS numSamples      = waveformData.refSpectrum.GetSize();

    FloatS filterDig = 50e6;
    FloatS filterIf  = 50e6;
    if (ModDemodHw::GetHardwareType() == RF_TYPE_32_HB)
    {
        filterDig *= 2.0;
        filterIf *= 2.0;
    }

    //    adcClock.Print();
    //    loOffset.Print();
    //      ddcLo.Print();
    //     finalSampleRate.Print();
    //     numSamples.Print();

    ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, finalSampleRate, numSamples, 1,
                             filterDig, filterIf, MATH.Abs(ddcLo));
}
IntS ModDemodWcdma::GetEvm(WcdmaWaveformData &referenceWaveData, WcdmaEvmData &evmResults, const BoolS &enablePlots,
                           const StringS &plotTag)
{

    FloatM1D capture = ModDemodHw::GetMeasureTimeDomain();
    capture          = MATH.ComplexFFT(capture);
    capture.Resize(capture.GetSize() / 2);
    VP.Set(0.0, capture, 1, 2);
    capture = MATH.InverseFFT(capture);
    return (Evm(capture, referenceWaveData, evmResults, enablePlots, plotTag));
}

WcdmaAclrResults ModDemodWcdma::GetAclr(const BoolS &enablePlots, const StringS &plotTag)
{
    WcdmaAclrResults results;

    results.MainChannelAbsolutePower    = UTL_VOID;
    results.UpperAdjacentRelativePower  = UTL_VOID;
    results.UpperAlternateRelativePower = UTL_VOID;
    results.LowerAdjacentRelativePower  = UTL_VOID;
    results.LowerAlternateRelativePower = UTL_VOID;

    RfPowerSpectrum spectrum = ModDemodHw::GetMeasurePowerSpectrum(10e3);

    FloatS bw       = 3.84e6;
    FloatS measFreq = ModDemodHw::GetMeasureFreqCache();

    results.MainChannelAbsolutePower   = spectrum.GetBandPower(measFreq, bw);
    results.UpperAdjacentRelativePower = results.MainChannelAbsolutePower - spectrum.GetBandPower(measFreq + 5e6, bw);
    results.LowerAdjacentRelativePower = results.MainChannelAbsolutePower - spectrum.GetBandPower(measFreq - 5e6, bw);

    if (m_numAdjacentChannels > 1)
    {
        results.UpperAlternateRelativePower =
            results.MainChannelAbsolutePower - spectrum.GetBandPower(measFreq + 10e6, bw);
        results.LowerAlternateRelativePower =
            results.MainChannelAbsolutePower - spectrum.GetBandPower(measFreq - 10e6, bw);
    }

    if (enablePlots)
    {
        spectrum.SetPlotBandwidth(25e6, measFreq);
        spectrum.Plot("Wcdma Aclr - " + plotTag);
    }

    return (results);
}

    }; // namespace APPS
};     // namespace UTL         
