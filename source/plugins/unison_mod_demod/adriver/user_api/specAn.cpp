///////////////////////////////////////////////////////////////////
// Name:          specAn.cpp
// Purpose:       RF Spectrum Analysis
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Apr 26, 2013   Created
///////////////////////////////////////////////////////////////////
#include "specAn.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>


namespace UTL {
    namespace APPS {

specAn::specAn()
{

    m_TargetConverterRate = 122.88e6;
    m_FftSizeMap.clear();
}
specAn::~specAn() {}

samplingParameters specAn::calculateSamplingParameters(const double &rbw, const double &span)
{
    // First make a best guess at the number of decimation stages needed to meet
    // the bandwidth requirement
    //  double   converterRate; // Digitizer converter rate
    //  double   sampleRate;    // effective sampling rate
    //  unsigned acquireN;      // Number of samples to be acquired (accounting for # averages, and overlap percentage)
    //  unsigned processN;      // Number of samples that shall be used as a processing block to achieve requested RBW
    //  double   ifFreq;        // where to place the LO

    double SampleRate = m_TargetConverterRate / powf(2.0, floor(log10(m_TargetConverterRate / span) / log10(2.0)));
    printf("Sample Rate = %f\n", SampleRate / 1e6);

    // Now we need to hit the rbw
    double fSamples = roundf(SampleRate / rbw);
    printf("Fsamples = %f\n", fSamples);
    unsigned fftSize = FindFftSize((unsigned)fSamples);
    printf("Usamples = %u\n", fftSize);
    double NewSampleRate = rbw * fftSize;
    printf("NewSampleRate = %f\n", NewSampleRate / 1e6);

    double DigitizerClock = 0.0;
    if (NewSampleRate <= 62.5e6)
    {
        double deciRatioFrac  = 62.5e6 / NewSampleRate;
        double deciStagesFrac = log2(deciRatioFrac);
        double deciStages     = ceil(deciStagesFrac);

        double deciRatio = pow(2, deciStages);

        if (deciStages > 8)
        {
            NewSampleRate *= (deciRatio / 256);
            fftSize *= (deciRatio / 256);
            deciStages = 8;
            deciRatio  = 256;
        }
        DigitizerClock = NewSampleRate * deciRatio;
    }
    else
    {
        fprintf(stderr,
                "ModDemodHw::MeasureSetup -> Warning, requested bandwidth "
                "%f is too high. Setting to maximum %f\n",
                span, 62.5e6);
        NewSampleRate  = 62.5e6;
        DigitizerClock = SampleRate * 2;
    }

    printf("NewSampleRate = %5.10f  Dig Cloc %5.10f\n", NewSampleRate / 1e6, DigitizerClock / 1e6);
    printf("Final N = %u\n", fftSize);

    // Check for the sampling error
    // FloatS ratio = capturePeriod*SampleRate;
    // ratio.Print();
    // FloatS fracval;
    // IntS intval;
    // MD_MATH.IntFrac(ratio, fracval, intval);
    // printf("Frac %f int = %i Ratio %f\n", fracval.GetScalarValue(),
    // intval.GetScalarValue(), ratio.GetScalarValue());
    // if(fracval!=0.0 || intval%2 != 0)
    //{
    // if(intval%2 != 0)
    // intval++;
    // printf("not UTP sync\n");
    // FloatS clockAdjust = FloatS((double)intval)/capturePeriod;

    // SampleRate =clockAdjust;

    // printf("clock adjust = %e  Sample Rate = %f New Ratio = %f\n",
    // clockAdjust.GetScalarValue(), SampleRate.GetScalarValue(),
    // (capturePeriod*SampleRate).GetScalarValue());

    //}
    return samplingParameters();	// HELP James
}
void specAn::IntFrac(const double &value, double &frac_val, int &int_val)
{
    double locvalue = value;
    double intval;
    if (value > 0)
        intval = floor(value);
    else
        intval = ceil(value);
    locvalue -= intval;
    frac_val = locvalue;
    int_val  = ((int)intval);

    //    printf("Value = %f\n", value.GetScalarValue());
}

unsigned specAn::FindFftSize(const unsigned &value)
{

    unsigned two, three, five;
    two   = 2;
    three = 1;
    five  = 1;
    unsigned currentValue;
    unsigned closestValue = 0;
    unsigned compare      = value + (value / 2);
    long     diff1, diff2;

    if (m_FftSizeMap.count(value))
        return (m_FftSizeMap[value]);

    if (IsGoodFftSize(value))
    {

        m_FftSizeMap[value] = value;
        return (value);
    }

    currentValue = two;
    while (two <= compare)
    {
        three = 1;
        while ((three * two) <= compare)
        {
            five = 1;
            while ((three * two * five) <= compare)
            {
                currentValue = three * two * five;
                diff1        = currentValue - value;
                diff2        = closestValue - value;
                // printf("Diff1 = %i    Diff2 = %i    %u    %u \n", diff1, diff2,
                // closestValue, currentValue);
                if (abs(diff1) < abs(diff2))
                {
                    closestValue = currentValue;
                    // printf("  -----   >   closestValuye = %u   Current Value = %u\n",
                    // closestValue, currentValue);
                }
                five *= 5;
            }
            three *= 3;
        }
        two *= 2;
    }
    m_FftSizeMap[value] = closestValue;
    return (closestValue);
}

bool specAn::IsGoodFftSize(const unsigned &value)
{
    unsigned i;
    unsigned thenumber = value;

    if (IsPowerOfTwo(value))
        return (true);

    std::vector<unsigned> factorz;
    for (i = 2; i <= thenumber; i++)
    {
        if ((thenumber % i) == 0)
        {
            // i
            if ((i != 2) || (i != 3) || (i != 5))
                return (false);
            thenumber /= i;
            if (thenumber == 1)
                break;
            i = 1;
        }
    }
    return (true);
}

bool specAn::IsPowerOfTwo(const unsigned &value)
{
    unsigned valuLoc = value;
    unsigned bits    = sizeof(valuLoc) * 8;

    unsigned num = 0;
    for (int i = 0; i < bits; i++)
    {
        num += (valuLoc & 1);
        if (num > 1)
            return (false);
        valuLoc >>= 1;
    }
    return (true);
}

    }; // namespace APPS
};     // namespace UTL         
