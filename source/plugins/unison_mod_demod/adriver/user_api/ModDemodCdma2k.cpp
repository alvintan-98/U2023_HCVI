///////////////////////////////////////////////////////////////////
// Name:          ModDemodCdma2k.cpp
// Purpose:       CDMA2K Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Oct 6, 2011   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodCdma2k.h"
#include "UTL_ModDemodPlotter.h"
#include <stdio.h>
#include <vector>

using namespace std;

namespace UTL {
    namespace APPS {

int Cdma2kWaveformData::LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath)
{
    SitesContext cxt(LOADED_SITES_TYPE);
    int          ret = m_waveReader.LoadWaveformFile(waveIdString, waveformFilePath);

    static_cast<BasicRfWaveform &>(*(this)) = m_waveReader.GetBasicWaveform(waveIdString);

    //  FloatS1D iarray, qarray, filter, ichip, qchip, ref;
    FloatS1D filterLOC, ichip, qchip, ref;
    //    GetBasebandArrays(urfTag, iarray, qarray);

    m_waveReader.GetFilterFreqResponse(waveIdString, filterLOC);
    m_waveReader.GetReferenceArray(waveIdString, ref);

    m_waveReader.GetIdealIChips(waveIdString, ichip);
    m_waveReader.GetIdealQChips(waveIdString, qchip);

    // iArray = iarray;
    // qArray = qarray;
    // bbSampleRate = GetBasebandSampleRate(urfTag);
    //  bbPeakToAverage = GetBasebandPeakToAverage(urfTag);

    refSpectrum   = ref;
    filter        = filterLOC;
    iIdeal        = ichip;
    qIdeal        = qchip;
    chipRate      = m_waveReader.GetIdealChipRate(waveIdString);
    refSampleRate = m_waveReader.GetReferenceSampleRate(waveIdString);
    bbBandwidth   = m_waveReader.GetBasebandBandwidth(waveIdString);

    OversamplingRatio = IntS((int)MATH.Round(refSampleRate / chipRate));

    return (ret);
}

ModDemodCdma2k::ModDemodCdma2k()
{
    m_numAdjacentChannels = 1;
    m_chipRate            = 1.2288e6;
}

ModDemodCdma2k::~ModDemodCdma2k() {}
Cdma2kWaveformData ModDemodCdma2k::GetWaveformData(const StringS &urfTag)
{
    SitesContext       cxt(LOADED_SITES_TYPE);
    Cdma2kWaveformData data;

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

    return (data);
}

IntS ModDemodCdma2k::Evm(FloatM1D &measureArray, Cdma2kWaveformData &referenceWaveData, Cdma2kEvmData &evmResults,
                         const BoolS &enablePlots, const StringS &plotTag)
{

    return (m_gdemodAccess.Evm(measureArray, referenceWaveData.iIdeal, referenceWaveData.qIdeal,
                               referenceWaveData.refSpectrum, referenceWaveData.filter, referenceWaveData.bbSampleRate,
                               referenceWaveData.bbSampleRate / 4, referenceWaveData.OversamplingRatio, evmResults,
                               enablePlots, plotTag));
}

IntS ModDemodCdma2k::Evm(FloatM1D &measure_array, FloatM1D &i_ideal, FloatM1D &q_ideal, FloatM1D &spectrum,
                         FloatM1D &filter, const FloatS &sample_rate, const FloatS &f_if, const IntS &osr,
                         Cdma2kEvmData &evmResults, const BoolS &enablePlots, const StringS &plotTag)
{
    return (m_gdemodAccess.Evm(measure_array, i_ideal, q_ideal, spectrum, filter, sample_rate, f_if, osr, evmResults,
                               enablePlots, plotTag));
}

void ModDemodCdma2k::AclrMeasureSetup(const PinM &measurePin, const FloatM &measureLevel,
                                      const FloatS &measureFrequency, const FloatS &capturePeriod,
                                      const UnsignedS numDreAverages)
{

    FloatS sampleRate  = m_chipRate * 4;
    FloatS sampleClock = ModDemodHw::ComputeDigitizerSampleClock(sampleRate);
    FloatS digLoFreq   = sampleClock / 4.0;

    UnsignedS numSamples  = (unsigned)((capturePeriod / (1 / sampleRate)) + 0.5);
    UnsignedS numAverages = numDreAverages;
    FloatS    loOffset    = -digLoFreq;

    ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, sampleRate, numSamples, numAverages,
                             50e6, 50e6, digLoFreq);
}

void ModDemodCdma2k::PowerMeasureSetup(const PinM &measurePin, const FloatM &measureLevel,
                                       const FloatS &measureFrequency, const FloatS &capturePeriod)
{

    FloatS    sampleRate  = m_chipRate * 4;
    FloatS    sampleClock = ModDemodHw::ComputeDigitizerSampleClock(sampleRate);
    FloatS    digLoFreq   = sampleClock / 4.0;
    UnsignedS numSamples  = (unsigned)((capturePeriod / (1 / sampleRate)) + 0.5);
    UnsignedS numAverages = 1;
    FloatS    loOffset    = -digLoFreq;
    ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, sampleRate, numSamples, numAverages,
                             50e6, 50e6, digLoFreq);
}

FloatM ModDemodCdma2k::GetChannelPower(const FloatM &RfFreq, const BoolS &enablePlots, const StringS &plotTag)
{
    RfPowerSpectrum spectrum = GetMeasurePowerSpectrum();

    FloatM power = spectrum.GetBandPower(RfFreq, m_chipRate);
    if (enablePlots)
    {

        spectrum.SetPlotBandwidth(m_chipRate * 1.5, ModDemodHw::GetMeasureFreqCache());
        spectrum.Plot(plotTag);
    }

    return (power);
}

void ModDemodCdma2k::EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,
                                     const Cdma2kWaveformData &waveformData)
{

    // TODO::Need to add some error checking in here
    FloatS    finalSampleRate = waveformData.refSampleRate;
    FloatS    finalIf         = finalSampleRate / 4.0;
    FloatS    adcClock        = ModDemodHw::ComputeDigitizerSampleClock(finalSampleRate); // 61.44MHz*2;
    FloatS    loOffset        = -adcClock / 4.0;
    FloatS    ddcLo           = MATH.Abs(loOffset + finalIf);
    UnsignedS numSamples      = waveformData.refSpectrum.GetSize();

    // loOffset.Print();
    //   ddcLo.Print();
    // finalSampleRate.Print();
    // numSamples.Print();
    ModDemodHw::MeasureSetup(measurePin, measureLevel, measureFrequency, loOffset, finalSampleRate, numSamples, 1,
                             50e6, 50e6, MATH.Abs(ddcLo));
}

IntS ModDemodCdma2k::GetEvm(Cdma2kWaveformData &referenceWaveData, Cdma2kEvmData &evmResults, const BoolS &enablePlots,
                            const StringS &plotTag)
{

    FloatM1D capture = ModDemodHw::GetMeasureTimeDomain();

    capture = MATH.ComplexFFT(capture);
    capture.Resize(capture.GetSize() / 2);
    VP.Set(0.0, capture, 1, 2);
    capture = MATH.InverseFFT(capture);

    return (Evm(capture, referenceWaveData, evmResults, enablePlots, plotTag));
}

Cdma2kAclrResults ModDemodCdma2k::GetAclr(const BoolS &enablePlots, const StringS &plotTag)
{
    Cdma2kAclrResults results;

    results.MainChannelAbsolutePower    = UTL_VOID;
    results.UpperAdjacentRelativePower  = UTL_VOID;
    results.UpperAlternateRelativePower = UTL_VOID;
    results.LowerAdjacentRelativePower  = UTL_VOID;
    results.LowerAlternateRelativePower = UTL_VOID;

    RfPowerSpectrum spectrum = ModDemodHw::GetMeasurePowerSpectrum(10e3);

    FloatS bw       = 1.2288e6;
    FloatS measFreq = ModDemodHw::GetMeasureFreqCache();

    results.MainChannelAbsolutePower = spectrum.GetBandPower(measFreq, bw);

    bw = 30e3;
    results.UpperAdjacentRelativePower =
        results.MainChannelAbsolutePower - spectrum.GetBandPower(measFreq + 855e3, bw);
    results.LowerAdjacentRelativePower =
        results.MainChannelAbsolutePower - spectrum.GetBandPower(measFreq - 855e3, bw);

    results.UpperAlternateRelativePower =
        results.MainChannelAbsolutePower - spectrum.GetBandPower(measFreq + 1.98e6, bw);
    results.LowerAlternateRelativePower =
        results.MainChannelAbsolutePower - spectrum.GetBandPower(measFreq - 1.98e6, bw);

    if (enablePlots)
    {
        spectrum.SetPlotBandwidth(25e6, measFreq);
        spectrum.Plot("Cdma2k Aclr - " + plotTag);
    }

    return (results);
}

    }; // namespace APPS
};     // namespace UTL         
