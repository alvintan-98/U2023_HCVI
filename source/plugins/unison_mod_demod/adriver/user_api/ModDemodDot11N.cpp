///////////////////////////////////////////////////////////////////
// Name:          ModDemodDot11.cpp
// Purpose:       802.11a/g/n Demodulation DSP library
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Aug 30, 2011   Created
// 1.1           Sep 29, 2011   Added check for zero size before grabbing array
// pointers
// 1.2           Oct 3, 2011    Added the deshuffle calls
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodDot11N.h"
#include <stdio.h>


namespace UTL {
    namespace APPS {

ModDemodDot11N::ModDemodDot11N()
{
    //    printf("Initializing Modulation Library for 802.11a/g/n\n");
}

ModDemodDot11N::~ModDemodDot11N() {}

/*
 * Calculate EVM
 */
IntS ModDemodDot11N::Evm(FloatM1D &measArray, FloatM1D &refArray, const Dot11nChannelType chanType,
                         const Dot11PilotTracking PILOT_TRACK, const FloatS ifFreq, const FloatS sampleRate,
                         const Dot11EqualizerTraining EQ_TRAIN, const Dot11Trigger TRIGGER, OfdmEvmData &evmResults,
                         const BoolS &enablePlots, const StringS &plotTag)
{

    Dot11ChannelType newChan;
    switch (chanType)
    {
    case (DOT11N_CHAN_HT_20MHZ):
        newChan = CHAN_HT_20MHZ;
        break;
    case (DOT11N_CHAN_NON_HT_20MHZ):
        newChan = CHAN_NON_HT_20MHZ;
        break;
    case (DOT11N_CHAN_HT_40MHZ):
        newChan = CHAN_HT_40MHZ;
        break;
    case (DOT11N_CHAN_NON_HT_40MHZ):
        newChan = CHAN_NON_HT_40MHZ;
        break;
    case (DOT11N_CHAN_HT_GF_20MHZ):
        newChan = CHAN_HT_GF_20MHZ;
        break;
    case (DOT11N_CHAN_HT_GF_40MHZ):
        newChan = CHAN_HT_GF_40MHZ;
        break;
    default:
        fprintf(stderr, "802.11n EVM. Error. Invalid Channel Type\n");
        return (-1);
    }

    OfdmDemod(measArray, refArray, newChan, PILOT_TRACK, ifFreq, sampleRate, EQ_TRAIN, TRIGGER, evmResults, enablePlots,
              plotTag);

    return (0);
}

    }; // namespace APPS
};     // namespace UTL         
