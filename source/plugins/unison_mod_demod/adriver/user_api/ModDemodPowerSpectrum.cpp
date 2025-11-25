///////////////////////////////////////////////////////////////////
// Name:          ModDemodPowerSpectrum.cpp
// Purpose:       RF Power Spectrum
// Author:        James Kondel
// Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Mar 14, 2013   Created
///////////////////////////////////////////////////////////////////
#include "UTL_ModDemodPowerSpectrum.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "UTL_ModDemodSpectrum.h"
#include <stdio.h>

#include <math.h>


namespace UTL {
    namespace APPS {

#define SMALL_NUMBER 1e-19

RfPowerSpectrum::RfPowerSpectrum()
{

    m_PlotBandwidth  = UTL_VOID;
    m_complex        = false;
    m_PlotCenterFreq = UTL_VOID;

    m_gatePeriodSeconds = UTL_VOID;
    m_gateOffsetSeconds = UTL_VOID;
    m_spectrumGateMode  = RFSPECTRUM_GATE_ASYNC;

    m_triggerMode = RFSPECTRUM_GATE_TRIG_EXTERNAL;

    m_filterPeriodSeconds = UTL_VOID;
    m_triggerThresholddBm = UTL_VOID;

    m_enbw = 1.0;

    m_spectralInvert = false;
}
RfPowerSpectrum::~RfPowerSpectrum() {}

void RfPowerSpectrum::SetTimeGate(const FloatS &gatePeriodSeconds, const RfPowerSpectrumGateMode &mode,
                                  const FloatS &gateOffsetSeconds)
{
    m_gatePeriodSeconds = gatePeriodSeconds;
    m_gateOffsetSeconds = gateOffsetSeconds;
    m_spectrumGateMode  = mode;
}
void RfPowerSpectrum::SetTimeGateTrigger(const RfPowerSpectrumGateTriggerMode &triggerMode,
                                         const FloatS &filterPeriodSeconds, const FloatS &triggerThresholddBm)
{
    m_triggerMode         = triggerMode;
    m_filterPeriodSeconds = filterPeriodSeconds;
    m_triggerThresholddBm = triggerThresholddBm;
}
void RfPowerSpectrum::applyTimeGate(FloatM1D &TimeDomain, const FloatS &sampleRate, const BoolS &isComplex,
                                    FloatM1D &timeOut)
{

    printf("RfPowerSpectrum::applyTimeGate->API not implemented in this version!\n");
}
void RfPowerSpectrum::InvertSpectra()
{
    if (m_complex)
    {
        VP.Reverse(m_PowerSpectrum, 1, m_PowerSpectrum.GetSize());
        VP.Reverse(m_MarkerSpectrum, 1, m_PowerSpectrum.GetSize());
    }
    else
    {
        FloatM1D tempo(m_PowerSpectrum);
        FloatM1D tempomark(m_MarkerSpectrum);
        VP.PickElements(tempo, UnsignedS(m_PowerSpectrum.GetSize() - 1), IntS(-1), m_PowerSpectrum.GetSize() - 1,
                        m_PowerSpectrum, UnsignedS(0), IntS(1), m_PowerSpectrum.GetSize());
        VP.PickElements(tempomark, m_MarkerSpectrum.GetSize() - 1, -1, m_MarkerSpectrum.GetSize() - 1, m_MarkerSpectrum,
                        0, 1, m_MarkerSpectrum.GetSize());
    }
}
void RfPowerSpectrum::SetSpectralInversion(const BoolS &invertSpectrum)
{
    m_spectralInvert = invertSpectrum;

    if (m_PowerSpectrum.GetSize())
    {
        InvertSpectra();
    }
}
void RfPowerSpectrum::CreateFromCplxPowerSpectrum(FloatM1D &complexPowerSpectrum, const FloatS &rbw,
                                                  const FloatS &centerFreq, const FloatS &enbwScaleFactor)
{
    UnsignedS size = complexPowerSpectrum.GetSize();

    if (complexPowerSpectrum.GetSize() == 0)
    {
        fprintf(stderr, "RfPowerSpectrum::CreateFromCplxPowerSpectrum->Input array "
                        "size should be greater than 0\n");
        return;
    }

    m_rbw    = rbw;
    m_enbw   = rbw * enbwScaleFactor;
    m_fStart = centerFreq - (m_rbw * size / 2);

    MD_MATH.FftShift(complexPowerSpectrum, m_PowerSpectrum);

    m_MarkerSpectrum.Resize(m_PowerSpectrum.GetSize());
    m_MarkerSpectrum = NAN;
    m_complex        = true;

    if (m_spectralInvert)
        InvertSpectra();
}
void RfPowerSpectrum::CreateFromCplxSpectrum(FloatM1D &complexSpectrum, const FloatS &rbw, const FloatS &centerFreq,
                                             const FloatS &enbwScaleFactor)
{
    FloatM1D powerSpectrum;
    MD_MATH.PowerEnvelope(complexSpectrum, powerSpectrum);
    CreateFromCplxPowerSpectrum(powerSpectrum, rbw, centerFreq, enbwScaleFactor);
}

void RfPowerSpectrum::CreateFromRealTime(FloatM1D &realTimeDomain, const FloatS &sampleRate, const FloatS &rbw,
                                         const FloatS &startFreq, const FloatS &percentOverlap,
                                         const SpectrumDetectorMode &detectorMode)
{
    UnsignedS requiredSize = (unsigned)(sampleRate / rbw);
    UnsignedS size;
    if (requiredSize > realTimeDomain.GetSize())
        size = realTimeDomain.GetSize();
    else
        size = requiredSize;

    if (realTimeDomain.GetSize() == 0)
    {

        fprintf(stderr, "RfPowerSpectrum::CreateFromRealTime->Input array size "
                        "should be greater than 0\n");
        return;
    }

    size = MD_MATH.FindFftSize(size);

    if (size > realTimeDomain.GetSize()) // Zero pad
        realTimeDomain.Resize(size);     // should stuff zeros

    FloatS percentOverlapToUse = percentOverlap;
    if (percentOverlap > 1.0 || percentOverlap < 0.0)
    {
        fprintf(stderr, "RfPowerSpectrum::CreateFromRealTime->Invalid "
                        "percentOverlap. Valid range is 0 to 1.0. Using 0.5 "
                        "default\n");
        percentOverlapToUse = 0.5;
    }

    m_rbw  = sampleRate / FloatS((double)size);
    m_enbw = m_rbw * 1.5;
    // m_fStart = centerFreq - (m_rbw*size/4);     //TODO: FIX THIS
    m_fStart = startFreq;

    UnsignedS OverlapN = (int)MATH.Round(((double)size * (1 - percentOverlapToUse)));
    // UnsignedS OverlapN = size/2;
    UnsignedS vbwBins = 1;

    MD_SPECTRUM.SpectrumCalcReal(realTimeDomain, size, OverlapN, vbwBins, m_PowerSpectrum, detectorMode);

    m_MarkerSpectrum.Resize(m_PowerSpectrum.GetSize());
    m_MarkerSpectrum = NAN;

    m_complex = false;

    if (m_spectralInvert)
        InvertSpectra();
}

void RfPowerSpectrum::CreateFromCplxTime(FloatM1D &complexTimeDomain, const FloatS &sampleRate, const FloatS &rbw,
                                         const FloatS &centerFreq, const FloatS &percentOverlap,
                                         const SpectrumDetectorMode &detectorMode)
{
    BoolS timeCode = false;

    if ((complexTimeDomain.GetSize() % 2))
    {
        fprintf(stderr, "RfPowerSpectrum::CreateFromCplxTime->Complex Array Length "
                        "Must be EVEN\n");
        return;
    }

    UnsignedS requiredSize = (unsigned)(sampleRate / rbw);
    UnsignedS size, sizeCplx;
    if (requiredSize > complexTimeDomain.GetSize() / 2)
        size = complexTimeDomain.GetSize() / 2;
    else
        size = requiredSize;

    if (complexTimeDomain.GetSize() == 0)
    {

        fprintf(stderr, "RfPowerSpectrum::CreateFromCplxTime->Input array size "
                        "should be greater than 0\n");
        return;
    }
    
    size     = MD_MATH.FindFftSize(size);
    sizeCplx = size * 2;

    if (size * 2 > complexTimeDomain.GetSize())
        complexTimeDomain.Resize(size * 2); // ZERO PAD if the idea size is greater
                                            // than input array size. TODO; Fix
                                            // this, not a good idea

    FloatS percentOverlapToUse = percentOverlap;
    if (percentOverlap > 1.0 || percentOverlap < 0.0)
    {
        fprintf(stderr, "RfPowerSpectrum::CreateFromCplxTime->Invalid "
                        "percentOverlap. Valid range is 0 to 1.0. Using 0.5 "
                        "default\n");
        percentOverlapToUse = 0.5;
    }

    m_rbw  = sampleRate / FloatS((double)size);
    m_enbw = m_rbw * 1.5;

     //printf("size = %u      rbw = %f\n", size.GetScalarValue(),
     //m_rbw.GetScalarValue());
    m_fStart = centerFreq - (m_rbw * size / 2);
     //printf("Fdelta = %f\n", (m_fStart-centerFreq).GetScalarValue());
    UnsignedS OverlapN = (int)MATH.Round(((double)sizeCplx * (1 - percentOverlapToUse))); // /10;  //50Z% 10 for 90 cpt
       //printf("size = %u sizeCplx = %u   OverlapN = %u\n",
       //size.GetScalarValue(), sizeCplx.GetScalarValue(),
       //OverlapN.GetScalarValue());

    if (OverlapN % 2)
        --OverlapN;

     //printf("size = %u sizeCplx = %u   OverlapN = %u\n", size.GetScalarValue(),
     //sizeCplx.GetScalarValue(), OverlapN.GetScalarValue());
    UnsignedS vbwBins = 1;
    FloatM1D  tempPower;

    MD_SPECTRUM.SpectrumCalcComplex(complexTimeDomain, sizeCplx, OverlapN, vbwBins, tempPower, detectorMode);

    MD_MATH.FftShift(tempPower, m_PowerSpectrum);

    m_MarkerSpectrum.Resize(m_PowerSpectrum.GetSize());
    m_MarkerSpectrum = NAN;

    m_complex = true;

    if (m_spectralInvert)
        InvertSpectra();
}
FloatM1D RfPowerSpectrum::GetPowerSpectrumArray() const { return (m_PowerSpectrum); }
FloatM1D RfPowerSpectrum::GetMarkerArray() { return (m_MarkerSpectrum); }
FloatS   RfPowerSpectrum::GetEnbw()
{
    // return(m_rbw*1.5); //true for only the hanning window we use in the
    // analysis
    return (m_enbw); // true for only the hanning window we use in the analysis
}
void RfPowerSpectrum::Plot(const StringS &workspaceName, const StringS &plotName, const StringS &spectrumTraceName)
{

    if(m_PowerSpectrum.GetSize()==0)
    {
    
        fprintf(stderr, "RfPowerSpectrum::Plot->Warning: Attempting to plot an empty spectrum!\n");
    
        return;
    }


    VSAPlotter::PlotConfiguration conf = VSAPlotter::PLOT.GetConfigLine();
    conf.yaxisconfig.Label             = "dBm";
    conf.xaxisconfig.Multiplier        = m_rbw / 1e6;
    conf.xaxisconfig.Offset            = m_fStart / 1e6;
    conf.xaxisconfig.TotalTicks        = 20;
    conf.xaxisconfig.NumMajorTicks     = 5;
    conf.xaxisconfig.Label             = "MHz";
    //  conf.xaxisconfig.Width = 10;
    conf.plotconfig.Persistence = 10;

    FloatM1D powerPlot = CONV.VoltsTodBm(MATH.Sqrt(m_PowerSpectrum / 2.0) + SMALL_NUMBER, 50.0);

    SiteIter siterator;
    int      mkrSize  = m_MarkerSpectrum.GetSize();
    bool     plotMark = false;
    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        double *pt, *nc;
        if (mkrSize > 0)
        {
            m_MarkerSpectrum[*siterator].GetPointers(pt, nc);
            for (int i = 0; i < mkrSize; i++)
            {
                if (!isnan(pt[i]))
                {
                    plotMark = true;
                    break;
                }
            }
        }
    }

    FloatM1D markerPlot = CONV.VoltsTodBm(MATH.Sqrt(m_MarkerSpectrum / 2.0) + SMALL_NUMBER, 50.0);

    int slicestart, slicestop;
    if (m_PlotBandwidth == UTL_VOID)
    {
        slicestart = 0;
        slicestop  = m_PowerSpectrum.GetSize() - 1;
    }
    else
    {
        int centerBin = m_PowerSpectrum.GetSize() / 2;
        int sumBins   = (MATH.Round(m_PlotBandwidth / m_rbw)) / 2; // Num bins of each side of center
        if (m_PlotCenterFreq != UTL_VOID)
        {
            centerBin = MATH.Round((m_PlotCenterFreq - m_fStart) / m_rbw);
        }

        slicestart = centerBin - sumBins;
        slicestop  = centerBin + sumBins;

        if (slicestart > slicestop)
        {
            int temp   = slicestop;
            slicestop  = slicestart;
            slicestart = temp;
        }

        if (slicestop >= m_PowerSpectrum.GetSize())
            slicestop = m_PowerSpectrum.GetSize() - 1;
        if (slicestart >= m_PowerSpectrum.GetSize())
            slicestart = m_PowerSpectrum.GetSize() - 1;

        if (slicestart < 0)
            slicestart = 0;
        if (slicestop < 0)
            slicestop = 0;

        if (slicestart == slicestop)
        {
            fprintf(stderr, "RfPowerSpectrum::Plot->WARNING::Attempting to plot zero "
                            "bandwidth. Setting to max bandwidth!\n");
            slicestart = 0;
            slicestop  = m_PowerSpectrum.GetSize() - 1;
        }

        // check this one more time
        if (slicestart > slicestop)
        {
            int temp   = slicestop;
            slicestop  = slicestart;
            slicestart = temp;
        }

        FloatS startf = m_fStart + (slicestart * m_rbw);

        conf.xaxisconfig.Offset = startf / 1e6;
    }

    VSAPlotter::PLOT.BasicLine(workspaceName, plotName, spectrumTraceName + "sig",
                               powerPlot.Slice(slicestart, slicestop), conf);
    if (plotMark)
        VSAPlotter::PLOT.BasicLine(workspaceName, plotName, spectrumTraceName + "mark",
                                   markerPlot.Slice(slicestart, slicestop), conf);
}

void   RfPowerSpectrum::Plot(const StringS &plotTag) { Plot("RfPowerSpectrum_" + plotTag, "Spectrum"); }
FloatM RfPowerSpectrum::GetIntegratedPhaseNoise(const FloatS &carrierOffsetStartFrequency,
                                                const FloatS &carrierOffsetStopFrequency)
{
    FloatS startf = carrierOffsetStartFrequency;
    FloatS stopf  = carrierOffsetStopFrequency;
    if (carrierOffsetStopFrequency < carrierOffsetStartFrequency)
    {
        stopf  = carrierOffsetStartFrequency;
        startf = carrierOffsetStopFrequency;
    }

    IntM     offset = 2;
    FloatM1D xtrmz  = MATH.Xtrm(m_PowerSpectrum.Slice(offset, m_PowerSpectrum.GetSize() - 1 - offset));
    IntM     idx    = xtrmz[1] + offset;
    IntM     start  = idx - offset;
    IntM     stop   = idx + offset;
    FloatM   powerz = MATH.Sum(m_PowerSpectrum.Slice(start, stop));
    // FloatM powerdBm = CONV.VoltsTodBm(MATH.Sqrt(powerz/2.0)+SMALL_NUMBER,
    // 50.0);
    m_MarkerSpectrum.Slice(start, stop) = powerz;

    FloatM magBef, magAft, magAt;

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        if (((idx[*siterator] - 1) >= 0) || (((idx[*siterator] - 1) < m_PowerSpectrum.GetSize())))
            magBef[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator] - 1]);
        else
        {
            fprintf(stderr, "RfPowerSpectrum::GetPhaseNoise->Warning, invalid tone bin\n");
            magBef[*siterator] = SMALL_NUMBER;
        }

        if (((idx[*siterator]) >= 0) || ((idx[*siterator] < m_PowerSpectrum.GetSize())))
            magAt[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator]]);
        else
        {
            fprintf(stderr, "RfPowerSpectrum::GetPhaseNoise->Warning, invalid tone bin\n");
            magAt[*siterator] = SMALL_NUMBER;
        }

        if (((idx[*siterator] + 1) >= 0) || (((idx[*siterator] + 1) < m_PowerSpectrum.GetSize())))
            magAft[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator] + 1]);
        else
        {
            fprintf(stderr, "RfPowerSpectrum::GetPhaseNoise->Warning, invalid tone bin\n");
            magAft[*siterator] = SMALL_NUMBER;
        }
    }

    ParabolInterpResultsM parabol   = MD_MATH.ParabolicPeakInterpolation(magBef, magAt, magAft);
    FloatM                peakLoc   = parabol.PeakLocation;
    FloatM                freqTone1 = m_fStart + (idx + peakLoc) * m_rbw;

    FloatM freqOffsetStart = freqTone1 + startf;
    FloatM freqOffsetStop  = freqTone1 + stopf;

    IntM startb = MATH.Round((freqOffsetStart - m_fStart) / m_rbw);
    IntM stopb  = MATH.Round((freqOffsetStop - m_fStart) / m_rbw);

    FloatM powerinteg;

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        if (stopb[*siterator] >= m_PowerSpectrum.GetSize() || startb[*siterator] >= m_PowerSpectrum.GetSize())
        {
            fprintf(stderr, "RfPowerSpectrum::GetIntegratedPhaseNoise -> ERROR: "
                            "requested frequency is outside of the captured "
                            "bandwidth\n");

            // return(0.0);
        }

        if (stopb[*siterator] >= m_PowerSpectrum.GetSize())
            stopb[*siterator] = m_PowerSpectrum.GetSize() - 1;

        if (startb[*siterator] >= m_PowerSpectrum.GetSize())
            startb[*siterator] = m_PowerSpectrum.GetSize() - 1;

        if (startb[*siterator] < 0)
            startb[*siterator] = 0;

        if (stopb[*siterator] < 0)
            stopb[*siterator] = 0;

        if (stopb[*siterator] < startb[*siterator])
        {
            int tmp            = stopb[*siterator];
            stopb[*siterator]  = startb[*siterator];
            startb[*siterator] = tmp;
        }

        powerinteg[*siterator] =
            MATH.Sum(m_PowerSpectrum[*siterator].Slice((int)startb[*siterator], (int)stopb[*siterator]));
        m_MarkerSpectrum[*siterator].Slice((int)startb[*siterator], (int)stopb[*siterator]) = powerinteg[*siterator];
    }

    FloatM phasedeg = MATH.Deg(MATH.Sqrt(2 * (powerinteg / powerz)));
    // phasedeg.Print();
    return (phasedeg);
}
FloatM RfPowerSpectrum::GetPhaseNoise(const FloatS &carrierOffsetFrequency, const FloatS &bandwidth)
{

    // find tone
    IntM     offset = 2;
    FloatM1D xtrmz  = MATH.Xtrm(m_PowerSpectrum.Slice(offset, m_PowerSpectrum.GetSize() - 1 - offset));
    IntM     idx    = xtrmz[1] + offset;
    IntM     start  = idx - offset;
    IntM     stop   = idx + offset;

    FloatM powerz                       = MATH.Sum(m_PowerSpectrum.Slice(start, stop));
    FloatM powerdBm                     = CONV.VoltsTodBm(MATH.Sqrt(powerz / 2.0) + SMALL_NUMBER, 50.0);
    m_MarkerSpectrum.Slice(start, stop) = powerz;

    FloatM magBef, magAft, magAt;

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        if (((idx[*siterator] - 1) >= 0) || (((idx[*siterator] - 1) < m_PowerSpectrum.GetSize())))
            magBef[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator] - 1]);
        else
        {
            fprintf(stderr, "RfPowerSpectrum::GetPhaseNoise->Warning, invalid tone bin\n");
            magBef[*siterator] = SMALL_NUMBER;
        }

        if (((idx[*siterator]) >= 0) || ((idx[*siterator] < m_PowerSpectrum.GetSize())))
            magAt[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator]]);
        else
        {
            fprintf(stderr, "RfPowerSpectrum::GetPhaseNoise->Warning, invalid tone bin\n");
            magAt[*siterator] = SMALL_NUMBER;
        }

        if (((idx[*siterator] + 1) >= 0) || (((idx[*siterator] + 1) < m_PowerSpectrum.GetSize())))
            magAft[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator] + 1]);
        else
        {
            fprintf(stderr, "RfPowerSpectrum::GetPhaseNoise->Warning, invalid tone bin\n");
            magAft[*siterator] = SMALL_NUMBER;
        }
    }

    ParabolInterpResultsM parabol   = MD_MATH.ParabolicPeakInterpolation(magBef, magAt, magAft);
    FloatM                peakLoc   = parabol.PeakLocation;
    FloatM                freqTone1 = m_fStart + (idx + peakLoc) * m_rbw;

    FloatM freqOffset = freqTone1 + carrierOffsetFrequency;

    FloatS integ = bandwidth;
    if (bandwidth == UTL_VOID)
        integ = m_rbw;

    FloatM bpower = GetBandPower(freqOffset, integ);

    bpower = MATH.Pow(10, bpower / 10) / MATH.Pow(10, powerdBm / 10);

    FloatM pn =
        10.0 * MATH.Log(bpower + SMALL_NUMBER) - 10.0 * MATH.Log(m_rbw * MATH.Round(integ / m_rbw) + SMALL_NUMBER);

    return (pn);
}

FloatM RfPowerSpectrum::GetTonePower()
{
    IntM     offset   = 2;
    FloatM1D xtrmz    = MATH.Xtrm(m_PowerSpectrum.Slice(offset, m_PowerSpectrum.GetSize() - 1 - offset));
    IntM     idx      = xtrmz[1] + offset;
    IntM     start    = idx - offset;
    IntM     stop     = idx + offset;
    FloatM   powerz   = MATH.Sum(m_PowerSpectrum.Slice(start, stop));
    FloatM   powerdBm = CONV.VoltsTodBm(MATH.Sqrt(powerz / 2.0) + SMALL_NUMBER, 50.0);
    m_MarkerSpectrum.Slice(start, stop) = powerz;
    return (powerdBm);
}

TonePowerResults RfPowerSpectrum::GetToneFrequency()
{

    IntM     offset = 2;
    FloatM1D xtrmz  = MATH.Xtrm(m_PowerSpectrum.Slice(offset, m_PowerSpectrum.GetSize() - 1 - offset));
    IntM     idx    = xtrmz[1] + offset;
    IntM     start  = idx - offset;
    IntM     stop   = idx + offset;

    FloatM magBef, magAft, magAt;

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        if (((idx[*siterator] - 1) >= 0) || (((idx[*siterator] - 1) < m_PowerSpectrum.GetSize())))
            magBef[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator] - 1]);
        else
        {
            fprintf(stderr, "RfPowerSpectrum::GetToneFrequency->Warning, invalid tone bin\n");
            magBef[*siterator] = SMALL_NUMBER;
        }

        if (((idx[*siterator]) >= 0) || ((idx[*siterator] < m_PowerSpectrum.GetSize())))
            magAt[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator]]);
        else
        {
            fprintf(stderr, "RfPowerSpectrum::GetToneFrequency->Warning, invalid tone bin\n");
            magAt[*siterator] = SMALL_NUMBER;
        }

        if (((idx[*siterator] + 1) >= 0) || (((idx[*siterator] + 1) < m_PowerSpectrum.GetSize())))
            magAft[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator] + 1]);
        else
        {
            fprintf(stderr, "RfPowerSpectrum::GetToneFrequency->Warning, invalid tone bin\n");
            magAft[*siterator] = SMALL_NUMBER;
        }
    }

    FloatM powerz                       = MATH.Sum(m_PowerSpectrum.Slice(start, stop));
    FloatM powerdBm                     = CONV.VoltsTodBm(MATH.Sqrt(powerz / 2.0) + SMALL_NUMBER, 50.0);
    m_MarkerSpectrum.Slice(start, stop) = powerz;

    ParabolInterpResultsM parabol   = MD_MATH.ParabolicPeakInterpolation(magBef, magAt, magAft);
    FloatM                peakLoc   = parabol.PeakLocation;
    FloatM                freqTone1 = m_fStart + (idx + peakLoc) * m_rbw;

    TonePowerResults results;
    results.TonePowerdBm    = powerdBm;
    results.ToneFrequencyHz = freqTone1;
    results.ToneProbability = ((-parabol.ParabolCurvature) / MATH.Sqrt(powerz)) * 2.449;
    return (results);
}

FloatM RfPowerSpectrum::GetTonePower(const FloatM &frequency)
{
    IntM toneB  = MATH.Round((frequency - m_fStart) / m_rbw);
    
    IntM offset = 2;
    IntM idx    = toneB;
    IntM start  = idx - offset;
    IntM stop   = idx + offset;

    FloatM powerz, powerdBm;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (start[*siterator] < 0)
        {
            start[*siterator] = 0;
            stop[*siterator]  = 1;
            fprintf(stderr, "GetTOnePower ERROR. Index below array range!\n");
        }
        if (stop[*siterator] >= m_PowerSpectrum.GetSize())
        {
            stop[*siterator]  = m_PowerSpectrum.GetSize() - 1;
            start[*siterator] = m_PowerSpectrum.GetSize() - 2;
            fprintf(stderr, "GetTOnePower ERROR. Index exceeds array!\n");
        }
		
        powerz[*siterator] = MATH.Sum(m_PowerSpectrum[*siterator].Slice(start[*siterator], stop[*siterator]));
        powerdBm[*siterator] = CONV.VoltsTodBm(MATH.Sqrt(powerz[*siterator] / 2.0) + SMALL_NUMBER, 50.0);
        m_MarkerSpectrum[*siterator].Slice(start[*siterator], stop[*siterator]) = powerz[*siterator];
    }

    /*
    FloatM powerz                       = MATH.Sum(m_PowerSpectrum.Slice(start, stop));
    FloatM powerdBm                     = CONV.VoltsTodBm(MATH.Sqrt(powerz / 2.0) + SMALL_NUMBER, 50.0);
    m_MarkerSpectrum.Slice(start, stop) = powerz;
    */
    return (powerdBm);
}
void RfPowerSpectrum::SetLinearMarker(const FloatM &startFreq, const FloatM &startValuedBm, const FloatM &stopFreq,
                                      const FloatM &stopValuedBm)
{

    IntM startBin = MATH.Round((startFreq - m_fStart) / m_rbw);
    IntM stopBin  = MATH.Round((stopFreq - m_fStart) / m_rbw);

    FloatM startVal = startValuedBm;
    FloatM stopVal  = stopValuedBm;

    FloatM1D mask(m_MarkerSpectrum.GetSize());
    SiteIter siterator;
    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        if (stopBin[*siterator] >= m_PowerSpectrum[*siterator].GetSize())
            stopBin[*siterator] = m_PowerSpectrum[*siterator].GetSize() - 1;

        if (startBin[*siterator] >= m_PowerSpectrum[*siterator].GetSize())
            startBin[*siterator] = m_PowerSpectrum[*siterator].GetSize() - 1;
        if (startBin[*siterator] < 0)
            startBin[*siterator] = 0;
        if (stopBin[*siterator] < 0)
            stopBin[*siterator] = 0;

        if (stopBin[*siterator] < startBin[*siterator])
        {
            IntS   temp = stopBin[*siterator];
            FloatS val  = stopVal[*siterator];

            stopBin[*siterator] = startBin[*siterator];
            stopVal[*siterator] = startVal[*siterator];

            startBin[*siterator] = temp;
            startVal[*siterator] = val;
        }
        if (stopBin[*siterator] >= m_PowerSpectrum[*siterator].GetSize())
            stopBin[*siterator] = m_PowerSpectrum[*siterator].GetSize() - 1;
        if (startBin[*siterator] < 0)
            startBin[*siterator] = 0;


        if (stopBin[*siterator] == startBin[*siterator])
        {
            mask[*siterator][stopBin[*siterator]] = startVal[*siterator];
        }
        else
        {



            mask[*siterator].Slice(startBin[*siterator], stopBin[*siterator]) = MATH.GenerateRamp(
                stopBin[*siterator] - startBin[*siterator] + 1, startVal[*siterator], stopVal[*siterator]);

        }


        mask[*siterator] = CONV.dBmToVolts(mask[*siterator] + 0.000000001,
                                           50.0); // THIS THING IS SLOWWWWWWWWWWWWWWWWWWW


        mask[*siterator] *= MATH.Sqrt(FloatS(2.0));

        mask[*siterator] *= mask[*siterator];


        m_MarkerSpectrum[*siterator].Slice((int)startBin[*siterator], (int)stopBin[*siterator]) =
            mask[*siterator].Slice(startBin[*siterator], stopBin[*siterator]);
    }
}
void RfPowerSpectrum::SetBandMarker(const FloatM &centerFreq, const FloatS &bandwidth, const FloatM &valuedBm)
{
    IntM sumBins = FloatM(MATH.Round(bandwidth / m_rbw));
    IntM centerB = MATH.Round((centerFreq - m_fStart) / m_rbw);
    IntM start   = centerB - (sumBins / 2);
    IntM stop    = centerB + (sumBins / 2);

    if (stop >= m_PowerSpectrum.GetSize())
        stop = m_PowerSpectrum.GetSize() - 1;
    if (start < 0)
        start = 0;
    FloatM value = CONV.dBmToVolts(valuedBm + 0.000000001, 50.0);

    // FloatM value = MATH.Pow(FloatM(10.0), valuedBm/10.0)*50000;

    //   value-=SMALL_NUMBER;
    value *= MATH.Sqrt(FloatS(2.0));

    value *= value;
    // value+=SMALL_NUMBER;
    m_MarkerSpectrum.Slice(start, stop) = value;
}
FloatM RfPowerSpectrum::GetBandPower(const FloatM &centerFreq, const FloatS &bandwidth)
{
    IntM   sumBins = FloatM(MATH.Round(bandwidth / m_rbw));
    IntM   centerB = MATH.Round((centerFreq - m_fStart) / m_rbw);
    IntM   start   = centerB - (sumBins / 2);
    IntM   stop    = centerB + (sumBins / 2);
    FloatM powerz;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        if (stop[*siterator] >= m_PowerSpectrum.GetSize() || start[*siterator] >= m_PowerSpectrum.GetSize())
        {
            fprintf(stderr, "RfPowerSpectrum::GetBandPower -> ERROR: requested "
                            "frequency is outside of the captured bandwidth\n");

            stop[*siterator]  = m_PowerSpectrum.GetSize() - 1;
            start[*siterator] = m_PowerSpectrum.GetSize() - 1;
        }

        if (stop[*siterator] >= m_PowerSpectrum.GetSize())
            stop[*siterator] = m_PowerSpectrum.GetSize() - 1;
        if (start[*siterator] > m_PowerSpectrum.GetSize())
            start[*siterator] = m_PowerSpectrum.GetSize() - 1;

        if (start[*siterator] < 0)
            start[*siterator] = 0;
        if (stop[*siterator] < 0)
            stop[*siterator] = 0;

        if (stop[*siterator] < start[*siterator])
        {
            int tmp           = stop[*siterator];
            stop[*siterator]  = start[*siterator];
            start[*siterator] = tmp;
        }

        powerz[*siterator] = MATH.Sum(m_PowerSpectrum[*siterator].Slice(start[*siterator], stop[*siterator]));
        m_MarkerSpectrum[*siterator].Slice(start[*siterator], stop[*siterator]) = powerz[*siterator];
    }

    // FloatM powerz = MATH.Sum(m_PowerSpectrum.Slice(start, stop));

    //   m_MarkerSpectrum.Slice(start, stop) = powerz;
    FloatM powerdBm = CONV.VoltsTodBm(MATH.Sqrt(powerz / 2.0) + SMALL_NUMBER, 50.0);

    return (powerdBm);
}
FloatM RfPowerSpectrum::GetPeakPower()
{

    FloatM powerz   = MATH.Max(m_PowerSpectrum);
    FloatM powerdBm = CONV.VoltsTodBm(MATH.Sqrt(powerz / 2.0), 50.0);
    return (powerdBm);
}

FloatM RfPowerSpectrum::GetPeakFrequency()
{

    FloatM1D xtr   = MATH.Xtrm(m_PowerSpectrum);
    IntM     index = xtr[1];
    return (m_rbw * FloatM(index) + m_fStart);
}

FloatM RfPowerSpectrum::GetPeakPower(const FloatM &centerFreq, const FloatS &bandwidth)
{
    IntM sumBins = FloatM(MATH.Round(bandwidth / m_rbw));
    IntM centerB = MATH.Round((centerFreq - m_fStart) / m_rbw);
    IntM start   = centerB - (sumBins / 2);
    IntM stop    = centerB + (sumBins / 2);

    if (stop >= m_PowerSpectrum.GetSize())
        stop = m_PowerSpectrum.GetSize() - 1;
    if (start < 0)
        start = 0;

    FloatM powerz = MATH.Max(m_PowerSpectrum.Slice(start, stop));

    FloatM powerdBm = CONV.VoltsTodBm(MATH.Sqrt(powerz / 2.0), 50.0);
    SetBandMarker(centerFreq, bandwidth, powerdBm);

    return (powerdBm);
}
FloatM RfPowerSpectrum::GetPeakFrequency(const FloatM &centerFreq, const FloatS &bandwidth)
{
    IntM sumBins = FloatM(MATH.Round(bandwidth / m_rbw));
    IntM centerB = MATH.Round((centerFreq - m_fStart) / m_rbw);
    IntM start   = centerB - (sumBins / 2);
    IntM stop    = centerB + (sumBins / 2);

    if (stop >= m_PowerSpectrum.GetSize())
        stop = m_PowerSpectrum.GetSize() - 1;
    if (start < 0)
        start = 0;

    FloatM1D xtr = MATH.Xtrm(m_PowerSpectrum.Slice(start, stop));

    IntM   index = xtr[1] + start;
    FloatM freq  = m_rbw * FloatM(index) + m_fStart;

    FloatM powerdBm = CONV.VoltsTodBm(MATH.Sqrt(xtr[0] / 2.0), 50.0);
    SetBandMarker(centerFreq, bandwidth, powerdBm);

    return (freq);
}
ObwResults RfPowerSpectrum::GetObw(const FloatS &percentPower)
{

    ObwResults results;

    FloatM    totalPower   = MATH.Sum(m_PowerSpectrum);
    UnsignedS spectrumSize = m_PowerSpectrum.GetSize();

    FloatM    pct_pwr = (((100.0 - percentPower) / 2.0) / 100.0) * totalPower;
    UnsignedS i;
    UnsignedM lower_bin, upper_bin;

    upper_bin        = spectrumSize;
    lower_bin        = 0;
    FloatS sum_power = 0.0;

    FloatM   forwardSum = 0.0;
    FloatM   reverseSum = 0.0;
    int      j, k;
    SiteIter siterator;

    for (int i = 0, j = spectrumSize - 1, k = 0; i < spectrumSize; ++i, --j, ++k)
    {
        forwardSum += m_PowerSpectrum[k];
        reverseSum += m_PowerSpectrum[j];

        for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if (forwardSum[*siterator] >= pct_pwr[*siterator] && upper_bin[*siterator] == spectrumSize)
                upper_bin[*siterator] = k;

            if (reverseSum[*siterator] >= pct_pwr[*siterator] && lower_bin[*siterator] == 0)
                lower_bin[*siterator] = j;
        }
    }

    FloatM lower_freq, upper_freq, obw, centroid_freq;
    FloatM occupiedPower;

    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (upper_bin[*siterator] < lower_bin[*siterator])
        {
            unsigned bn           = upper_bin[*siterator];
            upper_bin[*siterator] = lower_bin[*siterator];
            lower_bin[*siterator] = bn;
        }
        occupiedPower[*siterator] =
            MATH.Sum(m_PowerSpectrum[*siterator].Slice(lower_bin[*siterator], upper_bin[*siterator]));
    }

    lower_freq = lower_bin * m_rbw + m_fStart;
    upper_freq = upper_bin * m_rbw + m_fStart;
    obw        = upper_freq - lower_freq;

    centroid_freq = ((upper_freq - lower_freq) / 2.0) + lower_freq;

    results.OccupiedBandwidth = obw;
    results.CentroidFrequency = centroid_freq;
    results.TotalPowerdBm     = CONV.VoltsTodBm(MATH.Sqrt(totalPower / 2.0), 50.0);
    results.OccupiedPowerdBm  = CONV.VoltsTodBm(MATH.Sqrt(occupiedPower / 2.0), 50.0);

    return (results);
}

BoolM RfPowerSpectrum::MarkerMask(const FloatM &centerFreq, const FloatS &bandwidth)
{
    IntM sumBins  = FloatM(MATH.Round(bandwidth / m_rbw));
    IntM centerB  = MATH.Round((centerFreq - m_fStart) / m_rbw);
    IntM startBin = centerB - (sumBins / 2);
    IntM stopBin  = centerB + (sumBins / 2);

    BoolM     result = true;
    FloatS1D  compArray;
    UnsignedS len;
    SiteIter  siterator;

    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (stopBin[*siterator] >= m_PowerSpectrum[*siterator].GetSize())
            stopBin[*siterator] = m_PowerSpectrum[*siterator].GetSize() - 1;
        if (startBin[*siterator] < 0)
            startBin[*siterator] = 0;

        len = stopBin[*siterator] - startBin[*siterator] + 1;
        compArray.Resize(len);
        compArray = 0.0;

        double *specPtr;
        double *dummy;
        double *maskPtr;

        m_PowerSpectrum[*siterator].GetPointers(specPtr, dummy);
        m_MarkerSpectrum[*siterator].GetPointers(maskPtr, dummy);

        for (int i = startBin[*siterator]; i <= stopBin[*siterator]; ++i)
        {
            if (!isnan(maskPtr[i]))
            {
                double subv = specPtr[i] - maskPtr[i];

                if (subv > 0.0) // SMALL_NUMBER*2)
                {
                    //      printf("subv = %i     %e ", i,subv);
                    result[*siterator] = false;
                    //    printf("****");
                    //       printf("\n");
                }
            }
        }

        //   printf("\n\n");

        // m_PowerSpectrum[*siterator].Slice((int)startBin[*siterator],
        // (int)stopBin[*siterator]) =
        // m_MarkerSpectrum[*siterator].Slice((int)startBin[*siterator],
        // (int)stopBin[*siterator]);

        // VP.CompareGreaterOrEqual(m_PowerSpectrum[*siterator].Slice((int)startBin[*siterator],
        // (int)stopBin[*siterator]), UnsignedS(1),
        // m_MarkerSpectrum[*siterator].Slice((int)startBin[*siterator],
        // (int)stopBin[*siterator]), UnsignedS(1), compArray, UnsignedS(1), len);

        //       VP.Sub(m_PowerSpectrum[*siterator].Slice((int)startBin[*siterator],
        //       (int)stopBin[*siterator]), UnsignedS(1),
        //       m_MarkerSpectrum[*siterator].Slice((int)startBin[*siterator],
        //       (int)stopBin[*siterator]), UnsignedS(1), compArray, UnsignedS(1),
        //       len);
        //
        //       // VSAPlotter::PLOT.BasicLine("blah", "blar", "spec",
        //       m_PowerSpectrum[*siterator].Slice((int)startBin[*siterator],
        //       (int)stopBin[*siterator]));
        //     // VSAPlotter::PLOT.BasicLine("blah", "blar", "mask",
        //     m_MarkerSpectrum[*siterator].Slice((int)startBin[*siterator],
        //     (int)stopBin[*siterator]));
        //      VSAPlotter::PLOT.BasicLine("blah", "blar", "dif", compArray);
        //       if(MATH.Max(compArray) > SMALL_NUMBER*2)
        //            result[*siterator] = false;
        //
        //  MATH.Max(compArray).Print();
        //  printf("Small Num = %e\n", SMALL_NUMBER*2);
    }
    // VSAPlotter::PLOT.BasicLine("blah", "blar", "compare", compArray);

    return (result);
}

void RfPowerSpectrum::SetPlotBandwidth(const FloatS &bandwidth, const FloatS &centerFreq)
{

    m_PlotBandwidth = bandwidth;

    m_PlotCenterFreq = centerFreq;
}

ImdResults RfPowerSpectrum::GetIMD()
{

    ImdResults results;

    IntM     offset = 2;
    FloatM1D xtrmz  = MATH.Xtrm(m_PowerSpectrum.Slice(offset, m_PowerSpectrum.GetSize() - 1 - offset));
    IntM     idx    = xtrmz[1] + offset;

    IntM   start = idx - offset;
    IntM   stop  = idx + offset;
    FloatM magBef, magAft, magAt;
    FloatM powerzTone1;
    FloatM powerdBmTone1;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        powerzTone1[*siterator]   = MATH.Sum(m_PowerSpectrum[*siterator].Slice(start[*siterator], stop[*siterator]));
        powerdBmTone1[*siterator] = CONV.VoltsTodBm(MATH.Sqrt(powerzTone1[*siterator] / 2.0) + SMALL_NUMBER, 50.0);
        m_MarkerSpectrum[*siterator].Slice(start[*siterator], stop[*siterator]) = powerzTone1[*siterator];

        magBef[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator] - 1]);
        magAt[*siterator]  = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator]]);
        magAft[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator] + 1]);
    }

    ParabolInterpResultsM parabol   = MD_MATH.ParabolicPeakInterpolation(magBef, magAt, magAft);
    FloatM                peakLoc   = parabol.PeakLocation;
    FloatM                freqTone1 = m_fStart + (idx + peakLoc) * m_rbw;

    // Get the next tone
    FloatM1D xtrmzUpper(4);
    IntM     starting;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        if ((offset[*siterator] < start[*siterator]) &&
            (stop[*siterator] < m_PowerSpectrum.GetSize() - 1 - offset[*siterator]))
        {
            xtrmz[*siterator] = MATH.Xtrm(m_PowerSpectrum[*siterator].Slice(offset[*siterator], start[*siterator]));
            xtrmzUpper[*siterator] = MATH.Xtrm(m_PowerSpectrum[*siterator].Slice(
                stop[*siterator], m_PowerSpectrum.GetSize() - 1 - offset[*siterator]));
        }
        else
        {
            fprintf(stderr, "RfPowerSpectrum::GetIMD()->ERROR: Fundamental tones are "
                            "too close to capture bandwidth edges!\n");
            return (results);
        }
        starting = offset;
        if (xtrmz[*siterator][0] < xtrmzUpper[*siterator][0])
        {
            xtrmz[*siterator]    = xtrmzUpper[*siterator];
            starting[*siterator] = stop[*siterator];
        }

        idx[*siterator]   = IntS((int)xtrmz[*siterator][1]) + starting[*siterator];
        start[*siterator] = idx[*siterator] - offset[*siterator];
        stop[*siterator]  = idx[*siterator] + offset[*siterator];
    }
    FloatM powerzTone2;
    FloatM powerdBmTone2;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        powerzTone2[*siterator]   = MATH.Sum(m_PowerSpectrum[*siterator].Slice(start[*siterator], stop[*siterator]));
        powerdBmTone2[*siterator] = CONV.VoltsTodBm(MATH.Sqrt(powerzTone2[*siterator] / 2.0) + SMALL_NUMBER, 50.0);
        m_MarkerSpectrum[*siterator].Slice(start[*siterator], stop[*siterator]) = powerzTone2[*siterator];

        magBef[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator] - 1]);
        magAt[*siterator]  = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator]]);
        magAft[*siterator] = MATH.Sqrt(m_PowerSpectrum[*siterator][idx[*siterator] + 1]);
    }

    parabol          = MD_MATH.ParabolicPeakInterpolation(magBef, magAt, magAft);
    peakLoc          = parabol.PeakLocation;
    FloatM freqTone2 = m_fStart + (idx + peakLoc) * m_rbw;

    //  m_MarkerSpectrum.Print();

    freqTone1.SetPrecision(10);
    freqTone2.SetPrecision(10);
    // freqTone1.Print();
    // freqTone2.Print();

    FloatM toneSpacing = MATH.Abs(freqTone1 - freqTone2);
    // toneSpacing.Print();

    FloatM toneUpper = 2 * freqTone2 - freqTone1;
    FloatM toneLower = 2 * freqTone1 - freqTone2;

    FloatM powerUpper = GetTonePower(toneUpper);
    FloatM powerLower = GetTonePower(toneLower);

    results.FundamentalToneSpacing    = toneSpacing;
    results.FundamentalTone1PowerdBm  = powerdBmTone1;
    results.FundamentalTone2PowerdBm  = powerdBmTone2;
    results.FundamentalTone1Frequency = freqTone1;
    results.FundamentalTone2Frequency = freqTone2;

    results.Imd3Tone1PowerdBm = powerLower;
    results.Imd3Tone2PowerdBm = powerUpper;
    ;
    results.Imd3Tone1Frequency = toneLower;
    results.Imd3Tone2Frequency = toneUpper;

    // This should be to be consistent with keysight.
    // TOIlower = Pupper/2   + Plower - PlowerIntermod/2
    // TOIUpper = Plower/2 + Pupper - PupperIntermod/2

    // Delta Level third order should be
    // DeltaLower = PlowerIntermod - (2*plower + Pupper)/3
    // DeltaUpper = PupperIntermod - (2*Pupper + Plower)/3;

    results.Ip3Tone1 = powerdBmTone2 + ((powerdBmTone2 - powerLower) / 2);
    results.Ip3Tone2 = powerdBmTone1 + ((powerdBmTone1 - powerUpper) / 2);

    // peakLoc.Print() ;
    return (results);
}
void RfPowerSpectrum::Combine(const RfPowerSpectrum &spectrumToCombine, const RfPowerSpectrumCombineMode &mode)
{

    printf("RfPowerSpectrum::Combine NOT YET SUPPORTED!\n");

    FloatS rbw = spectrumToCombine.GetRbw();

    if (rbw != m_rbw)
    {
        fprintf(stderr, "RfPowerSpectrum::Combine:: ERRROR->RBW must match!\n");
        return;
    }

    FloatS startFreq = spectrumToCombine.GetStartFrequency();

    UnsignedS nBins     = m_PowerSpectrum.GetSize();
    UnsignedS thatnBins = spectrumToCombine.GetNumFrequencyBins();

    FloatS thisfStop = m_fStart + m_rbw * (nBins - 1);
    FloatS thatfStop = startFreq + m_rbw * (thatnBins - 1);

    startFreq.Print();
    m_fStart.Print();
    thatfStop.Print();
    thisfStop.Print();

    FloatS newStartFreq = m_fStart;
    FloatS newStopFreq  = thisfStop;
    if (startFreq < m_fStart)
    {
        newStartFreq = startFreq;
    }
    if (thatfStop > thisfStop)
    {
        newStopFreq = thatfStop;
    }
    UnsignedS newBins = (unsigned)((newStopFreq - newStartFreq) / m_rbw);

    FloatM1D newPowerSpectrum(newBins, 1e-19);
    FloatM1D thatPowerSpectrum = spectrumToCombine.GetPowerSpectrumArray();

    FloatM pthat, pthis;
    bool   usethis, usethat;
    FloatM powerval;
    for (int i = 0; i < newBins; ++i)
    {
        pthis       = 1e-19;
        pthat       = 1e-19;
        usethis     = false;
        usethat     = false;
        double freq = ((i * m_rbw) + newStartFreq);
        if (freq >= m_fStart && freq <= thisfStop)
        {
            usethis = true;
            pthis   = m_PowerSpectrum[(unsigned)MATH.Round((freq - m_fStart) / m_rbw)];
        }

        if (freq >= startFreq && freq <= thatfStop)
        {
            usethat = true;
            pthat   = thatPowerSpectrum[(unsigned)MATH.Round((freq - startFreq) / m_rbw)];
        }

        switch (mode)
        {
        case (RFSPECTRUM_AVERAGE):
            powerval = 0;
            if (usethis)
                powerval += pthis;
            if (usethat)
                powerval += pthat;

            if (usethis && usethat)
                powerval /= 2.0;

            break;
        case (RFSPECTRUM_MIN):

            break;
        case (RFSPECTRUM_MAX):

            break;
        default:
            break;
        };

        newPowerSpectrum.SetValue(i, powerval);
    }
    m_PowerSpectrum = newPowerSpectrum;
    m_fStart        = newStartFreq;
    m_MarkerSpectrum.Resize(m_PowerSpectrum.GetSize(), SV_CONTENT_KEEP);
    // newStartFreq.Print();
    ////  thatfStop.Print();
}
// TODO: Need to update the marker array

    }; // namespace APPS
};     // namespace UTL         
