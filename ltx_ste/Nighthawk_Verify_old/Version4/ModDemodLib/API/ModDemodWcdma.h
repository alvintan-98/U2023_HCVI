///////////////////////////////////////////////////////////////////
//Name:          ModDemodWcdma.h
//Purpose:       Wcdma Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Oct 6, 2011   Created
///////////////////////////////////////////////////////////////////


#ifndef _MOD_DEMOD_WCDMA_H_
#define _MOD_DEMOD_WCDMA_H_

#include "Unison.h"
#include "ModDemodLib.h"
//#include "ModDemodWcdmaData.h"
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
} WcdmaEvmData;

//typedef struct
//{
//    FloatM1D    iArray;
//    FloatM1D    qArray;
//    FloatS      bbSampleRate;
//    FloatS      bbPeakToAverage;
//    
//    FloatM1D    refSpectrum;
//    FloatM1D    filter;
//    FloatM1D    iIdeal;
//    FloatM1D    qIdeal;
//
//    FloatS      chipRate;
//    FloatS      refSampleRate;
//    IntS      OversamplingRatio;
//
//}WcdmaWaveformData;
class WcdmaWaveformData: public BasicRfWaveform
{
public:
 
    FloatM1D    refSpectrum;
    FloatM1D    filter;
    FloatM1D    iIdeal;
    FloatM1D    qIdeal;

    FloatS      chipRate;
    FloatS      refSampleRate;
    IntS      OversamplingRatio;
    
    UnsignedS numSlots;
    
};

typedef struct
{
    FloatM MainChannelAbsolutePower;
    FloatM UpperAdjacentRelativePower;
    FloatM UpperAlternateRelativePower;
    FloatM LowerAdjacentRelativePower;
    FloatM LowerAlternateRelativePower;
}WcdmaAclrResults;


class ModDemodWcdma: public ModDemodLib, private RfWaveform, public ModDemodHw
{
public:
    ModDemodWcdma();
    ~ModDemodWcdma();
    
    WcdmaWaveformData GetWaveformData(const StringS &urfTag);
    
    
    void AclrMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const UnsignedS &numTimeslots, const UnsignedS &numAdjacentChannels=1, const UnsignedS numDreAverages = 1);
    void PowerMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const UnsignedS &numTimeslots);
    void EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const WcdmaWaveformData &waveformData);
    
 
    FloatM GetChannelPower(const FloatM &RfFreq, const BoolS &enablePlots, const StringS &plotTag );
    IntS GetEvm(WcdmaWaveformData &referenceWaveData, WcdmaEvmData &evmResults);
    WcdmaAclrResults GetAclr(const BoolS &enablePlots, const StringS &plotTag);
    
    
    
    
    IntS Evm(FloatM1D &measure_array, FloatM1D &i_ideal,FloatM1D &q_ideal,FloatM1D &spectrum, FloatM1D &filter, const FloatS &sample_rate, const FloatS &f_if, const IntS &osr , WcdmaEvmData &evmResults);

    IntS Evm(FloatM1D &measureArray, WcdmaWaveformData &referenceWaveData, WcdmaEvmData &evmResults);
private:
    UnsignedS m_numAdjacentChannels;


};
extern ModDemodWcdma WCDMA;
#endif

