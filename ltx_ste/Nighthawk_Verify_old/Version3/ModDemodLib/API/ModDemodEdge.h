///////////////////////////////////////////////////////////////////
//Name:          ModDemodEdge.h
//Purpose:       Edge Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Aug 30, 2011   Created
///////////////////////////////////////////////////////////////////

#pragma once

#ifndef _MOD_DEMOD_EDGE_H_
#define _MOD_DEMOD_EDGE_H_

#include "Unison.h"
#include "ModDemodLib.h"
//#include "ModDemodEdgeData.h"


/**
 * Structure of data returned by the EVM function
 */
typedef struct
{
    FloatM      evm;
    FloatM      offsetEvm;
    FloatM      freqError;
    FloatM      burstStart;
    FloatM      burstStop;
    FloatM1D    iqMeas;
    FloatM1D    constellation;
} EdgeEvmData;


class ModDemodEdge: public ModDemodLib
{
public:
    ModDemodEdge();
   ~ModDemodEdge();
 
    IntS Evm (FloatM1D &measArray, FloatM1D &iIdeal, FloatM1D &qIdeal, FloatM1D &spectrum, FloatM1D &filter, FloatS sampleRate, FloatS ifFreq, IntS osr , FloatM1D &evmResults, FloatM1D &constellation);
};
#endif

