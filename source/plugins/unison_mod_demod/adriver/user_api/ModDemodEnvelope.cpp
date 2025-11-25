///////////////////////////////////////////////////////////////////
// Name:          ModDemodEnvelope.h
// Purpose:       RF Envelope
// Author:        James Kondel
// Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Apr 12, 2013   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodEnvelope.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "Unison.h"
#include <math.h>
#include <stdio.h>


namespace UTL {
    namespace APPS {

RfEnvelope::RfEnvelope()
{
    m_Period         = 0;
    m_SampleInterval = 0;
    m_debug          = false;
}
RfEnvelope::~RfEnvelope() {}
void RfEnvelope::CreateFromCplxTime(FloatM1D &complexTimeDomain, const FloatS &sampleRate)
{
    UnsignedS cplxN = complexTimeDomain.GetSize();
    if (!cplxN % 2)
    {
        fprintf(stderr, "ERROR: RfEnvelope::CreateFromCplxTime-> Input waveform is "
                        "not complex\n");
        return;
    }

    m_Period         = (FloatS((double)cplxN) / 2.0) / sampleRate;
    m_SampleInterval = 1.0 / sampleRate;
    MD_MATH.Envelope(complexTimeDomain, m_Envelope);

    m_Marker.Resize(m_Envelope.GetSize());
    m_Marker = NAN;
}
void RfEnvelope::CreateFromRealTime(FloatM1D &realTimeDomain, const FloatS &sampleRate)
{
    UnsignedS N = realTimeDomain.GetSize();

    m_Period         = (FloatS((double)N)) / sampleRate;
    m_SampleInterval = 1.0 / sampleRate;

    FloatM1D cplxTimeDomain;
    MD_MATH.HilbertTransform(realTimeDomain, cplxTimeDomain);
    MD_MATH.Envelope(cplxTimeDomain, m_Envelope);

    m_Marker.Resize(m_Envelope.GetSize());
    m_Marker = NAN;
}

FloatS RfEnvelope::GetPeriod() { return (m_Period); }
FloatS RfEnvelope::GetSampleInterval() { return (m_SampleInterval); }
FloatS RfEnvelope::GetSampleRate() { return (1.0 / m_SampleInterval); }

FloatM RfEnvelope::GetAveragePower() { return (GetAveragePower(UnsignedM(0), UTL_VOID)); }
FloatM RfEnvelope::GetAveragePower(const FloatM &timeGateStart, const FloatS &timeGateDuration)
{

    UnsignedM startSample     = UnsignedM(MATH.Round(timeGateStart / m_SampleInterval));
    UnsignedS durationSamples = UTL_VOID;

    if (timeGateDuration != UTL_VOID)
        durationSamples = (unsigned)(MATH.Round(timeGateDuration / m_SampleInterval));

    return (GetAveragePower(startSample, durationSamples));
}

FloatM RfEnvelope::GetAveragePower(const UnsignedM &timeGateStartSample, const UnsignedS &timeGateDuration)
{

    FloatM1D pwr = m_Envelope * m_Envelope;

    UnsignedM startSample = timeGateStartSample;
    UnsignedM stopSample  = (pwr.GetSize()) - 1;

    if (timeGateDuration != UTL_VOID)
        stopSample = (timeGateDuration + startSample) - 1;

    FloatM powerValue = 0.0;

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        if (stopSample[*siterator] > (pwr.GetSize() - 1))
        {
            fprintf(stderr, "RfEnvelope::GetAveragePower::Warning->timeGateDuration "
                            "exceeds envelope period. Setting this value to "
                            "maximum!\n");
            stopSample[*siterator] = (pwr.GetSize()) - 1;
        }
        if (startSample[*siterator] > (pwr.GetSize()) - 1)
        {
            fprintf(stderr, "RfEnvelope::GetAveragePower::Warning->"
                            "timeGateStartSample exceeds envelope period. Setting "
                            "this value to minimum!\n");
            startSample[*siterator] = 0;
        }

        if (startSample[*siterator] > stopSample[*siterator])
        {
            fprintf(stderr, "RfEnvelope::GetAveragePower::Warning->"
                            "timeGateStartSample is larger than timeGateStopSample. "
                            "Swapping values!\n");
            UnsignedS tempo        = startSample[*siterator];
            startSample            = stopSample[*siterator];
            stopSample[*siterator] = tempo;
        }
        // printf("Start Samp = %i    Stop Samp = %i\n",
        // startSample[*siterator].GetScalarValue(),
        // stopSample[*siterator].GetScalarValue());
        powerValue[*siterator] = MATH.Average(pwr[*siterator].Slice(startSample[*siterator], stopSample[*siterator]));

        m_Marker[*siterator].Slice(startSample[*siterator], stopSample[*siterator]) = powerValue[*siterator];
    }

    powerValue = CONV.VoltsTodBm((MATH.Sqrt(powerValue / 2.0))+ 1e-19, 50.0);

    return (powerValue);
}
FloatM RfEnvelope::GetPeakPower()
{
    FloatM1D pwr = m_Envelope * m_Envelope;

    return (CONV.VoltsTodBm((MATH.Sqrt(MATH.Max(pwr)) / MATH.Sqrt(FloatS(2.0))) + 1e-19, 50.0));
    // return(CONV.VoltsTodBm((MATH.Max(m_Envelope)/MATH.Sqrt(FloatS(2.0)))+1e-19,
    // 50.0));
}
UnsignedM RfEnvelope::GetBurstStartIndex(const FloatS &symbolPeriodSeconds)
{
    UnsignedM   index;
    UnsignedM1D indices = GetBurstIndices(symbolPeriodSeconds);

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        index[*siterator] = indices[*siterator][0];
    }
    return (index);
}
UnsignedM RfEnvelope::GetBurstStartIndex(const FloatS &symbolPeriodSeconds, const FloatS &thresholdRelativeToPeakdB)
{

    UnsignedM   index;
    UnsignedM1D indices = GetBurstIndices(symbolPeriodSeconds, thresholdRelativeToPeakdB);

    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        index[*siterator] = indices[*siterator][0];
    }
    return (index);
}

FloatM RfEnvelope::GetDutyCyclePowerCorrection(const FloatS &symbolPeriodSeconds,
                                               const FloatS &thresholdRelativeToPeakdB)
{
    return (10.0 * MATH.Log(1.0 / GetDutyCycle(symbolPeriodSeconds, thresholdRelativeToPeakdB)));
}

FloatM RfEnvelope::GetDutyCycle(const FloatS &symbolPeriodSeconds, const FloatS &thresholdRelativeToPeakdB)
{
    return (MD_MATH.ComputeEnvelopeDutyCycle(m_Envelope, 1 / m_SampleInterval, symbolPeriodSeconds,
                                             thresholdRelativeToPeakdB));
}

UnsignedM1D RfEnvelope::GetBurstIndices(const FloatS &symbolPeriodSeconds, const FloatS &thresholdRelativeToPeakdB)
{

    // Going to use the LOG envelope
    FloatM1D envLog = MATH.Log(m_Envelope + 1e-19) * 20;

    // FloatM threshold = minv + ((maxv-minv)/2)
    FloatM1D threshArray(envLog.GetSize());

    if (thresholdRelativeToPeakdB == UTL_VOID)
    {
        FloatM meanv = MATH.Average(envLog);
        threshArray  = meanv;
    }
    else
        threshArray = MATH.Max(envLog) - thresholdRelativeToPeakdB;

    FloatM1D clipped(envLog.GetSize());
    VP.CompareGreaterOrEqual(envLog, 1, threshArray, 1, clipped, 1, envLog.GetSize());

    UnsignedS integrationSamples = static_cast<unsigned>(MATH.Round(symbolPeriodSeconds / m_SampleInterval));

    if (integrationSamples != 0)
        clipped = MATH.RunningAverage(clipped, integrationSamples);

    FloatM1D differ(envLog.GetSize() - integrationSamples);
    differ = clipped.Slice(integrationSamples - 1, envLog.GetSize() - 1) -
             clipped.Slice(0, envLog.GetSize() - integrationSamples);
    FloatM1D ramp;
    ramp = MATH.GenerateRamp(differ.GetSize(), FloatM(1.0), FloatM(0.5));
    differ *= ramp;

    FloatM1D  xtr;
    FloatM1D  xtr2 = MATH.Xtrm(differ.Slice(0, differ.GetSize() - 1)); // Get peak in second half of array
    UnsignedM start, stop;
    stop  = UnsignedM(xtr2[3]);
    start = UnsignedM(xtr2[1]);

    SiteIter siterator;
    int      sitecount;
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        differ[*siterator].Slice(0, IntS((int)xtr2[*siterator][1])) = xtr2[*siterator][0];
    }

    xtr  = MATH.Xtrm(differ);
    stop = xtr[3];

    if (m_debug)
    {
        xtr2.Print();
        VSAPlotter::PLOT.BasicLine("BurstDebug", "debuggin", "envLog", envLog);
        VSAPlotter::PLOT.BasicLine("BurstDebug", "debuggin", "envLogthreshold", threshArray);
        VSAPlotter::PLOT.BasicLine("BurstDebug", "debugginclipper", "envclipped", clipped);
        VSAPlotter::PLOT.BasicLine("BurstDebug", "debugginclipper", "envclippeddiff", differ);
    }
    //  FloatM1D differAbs = MATH.Abs(differ);

    //   if(m_debug)
    //  VSAPlotter::PLOT.BasicLine("BurstDebug", "debugginclipper",
    //  "envclippeddiffabs", differAbs);

    start += integrationSamples;
    stop += integrationSamples;

    IntM burstDuration = stop - start;

    if (m_debug)
    {
        printf("Start bef = ");
        start.Print();
        printf("Stop bef= ");
        stop.Print();
        printf("Duration Bef = ");
        burstDuration.Print();
    }
    // burstDuration = MATH.Round((burstDuration/integrationSamples)
    // )*integrationSamples;

    UnsignedM1D indices(2);
    for (siterator = ActiveSites.Begin(), sitecount = 0; !siterator.End(); ++siterator, ++sitecount)
    {
        burstDuration[*siterator] =
            IntS((int)ceil((double)(burstDuration[*siterator] / integrationSamples))) * integrationSamples;
        stop[*siterator] = start[*siterator] + burstDuration[*siterator];
        if (start[*siterator] > envLog.GetSize() - 1)
            start[*siterator] = envLog.GetSize() - 1;
        if (stop[*siterator] > envLog.GetSize() - 1)
            stop[*siterator] = envLog.GetSize() - 1;

        indices[*siterator][0] = start[*siterator];
        indices[*siterator][1] = stop[*siterator];
    }

    if (m_debug)
    {
        printf("Start Index = ");
        start.Print();
        printf("Stop Index = ");
        stop.Print();
        printf("Duration = ");
        burstDuration.Print();
    }

    return (indices);
}
UnsignedM1D RfEnvelope::GetBurstIndices(const FloatS &symbolPeriodSeconds)
{

    return (GetBurstIndices(symbolPeriodSeconds, UTL_VOID));
}

void RfEnvelope::Plot(const StringS &plotTag)
{

    VSAPlotter::PlotConfiguration conf = VSAPlotter::PLOT.GetConfigLine();
    conf.xaxisconfig.Multiplier        = m_SampleInterval;
    conf.xaxisconfig.Offset            = 0.0;
    conf.xaxisconfig.TotalTicks        = 20;
    conf.xaxisconfig.NumMajorTicks     = 5;
    //  conf.xaxisconfig.Width = 10;
    conf.plotconfig.Persistence = 10;

    int  mkrSize  = m_Marker.GetSize();
    bool plotMark = false;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        double *pt, *nc;
        if (mkrSize > 0)
        {
            m_Marker[*siterator].GetPointers(pt, nc);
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

    VSAPlotter::PLOT.BasicLine("RfEnvelope_" + plotTag, "Envelope", "sig",
                               CONV.VoltsTodBm((m_Envelope / MATH.Sqrt(FloatS(2.0))) + 1e-19, 50.0), conf);

    if (plotMark)
        VSAPlotter::PLOT.BasicLine("RfEnvelope_" + plotTag, "Envelope", "mark",
                                   CONV.VoltsTodBm(MATH.Sqrt(m_Marker / 2.0) + 1e-19, 50.0), conf);
}

    }; // namespace APPS
};     // namespace UTL         
