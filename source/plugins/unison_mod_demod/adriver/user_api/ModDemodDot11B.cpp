///////////////////////////////////////////////////////////////////
// Name:          ModDemodDot11B.cpp
// Purpose:       802.11b Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Nov 6, 2012   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodDot11B.h"
#include "UTL_ModDemodMath.h"
#include <stdio.h>


namespace UTL {
    namespace APPS {

ModDemodDot11B::ModDemodDot11B() {}

ModDemodDot11B::~ModDemodDot11B() {}

/*
 * Calculate EVM
 */
IntS ModDemodDot11B::Evm(FloatM1D &measArray, FloatS1D &filterArray, const Dot11BDataRateS dataRate,
                         const FloatS sample_rate, const BqpskDataTypeS DATA_TYPE, const BqpskFreqCorrectionS FREQ_CORR,
                         BqpskEvmData &evmResults, const BoolS &enablePlots, const StringS &plotTag)
{
    BQPSK_MOD_TYPE modType  = MOD_TYPE_QPSK;
    FloatS         chipRate = 11e6;
    switch (dataRate)
    {
    case (DOT11B_1MBPS):
        modType = MOD_TYPE_BPSK;
        break;
    case (DOT11B_2MBPS):
        modType = MOD_TYPE_QPSK;
        break;
    default:
        modType = MOD_TYPE_QPSK;
        break;
    }
    FloatS osrFloat = sample_rate / chipRate;
    IntS   intv;
    FloatS fracv;
    MD_MATH.IntFrac(osrFloat, fracv, intv);

    if (fracv > 0.0)
    {
        fprintf(stderr, "ERROR: 802.11b: Sample rate must be an integer multiple of %f\n", chipRate.GetScalarValue());
        return (-1);
    }
    UnsignedS oversamplingRatio = intv;

    StringS modifiedPlotTag = plotTag + " 802.11b ";
    BQpskDemod(measArray, filterArray, modType, sample_rate, oversamplingRatio, DATA_TYPE, FREQ_CORR, evmResults,
               enablePlots, modifiedPlotTag);

    return (0);
}

    }; // namespace APPS
};     // namespace UTL         
