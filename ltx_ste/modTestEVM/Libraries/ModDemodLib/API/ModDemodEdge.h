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
#include "ModDemodWaveform.h"
#include "ModDemodHardware.h"



/**
 * Structure of data returned by the EVM function
 */
 
typedef struct
{
    FloatM      evm;
    FloatM      originOffset;
    FloatM1D    constellation;
} EdgeEvmData;


class EdgeWaveformData: public BasicRfWaveform
{
public:
 
    FloatM1D    refSpectrum;
    FloatM1D    filter;
    FloatM1D    iIdeal;
    FloatM1D    qIdeal;

    FloatS      chipRate;
    FloatS      refSampleRate;
    IntS        refOversamplingRatio;
    
    UnsignedS sliceSize;
    
};


class ModDemodEdge: public ModDemodHw   //private ModDemodLib, private RfWaveform
{
public:
    ModDemodEdge();
   ~ModDemodEdge();
   
    EdgeWaveformData GetWaveformData(const StringS &urfTag);

 
    IntS Evm (FloatM1D &measArray, FloatM1D &iIdeal, FloatM1D &qIdeal, FloatM1D &spectrum, FloatM1D &filter, FloatS sampleRate, FloatS ifFreq, IntS osr , EdgeEvmData &evmResults);

    IntS Evm(FloatM1D &measureArray, EdgeWaveformData &referenceWaveData, EdgeEvmData &evmResults);

private:
    ModDemodLib m_pluginLibAccess;
    RfWaveform m_waveformCacheAccess;

};
#endif

