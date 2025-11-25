///@file ModDemodNsd.h
///\brief Noise spectral Density Calculation
///////////////////////////////////////////////////////////////////
//Name:          ModDemodNsd.h
//Purpose:       Noise Spectral Density DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Nov 30, 2011   Created
///////////////////////////////////////////////////////////////////


#ifndef _MOD_DEMOD_NSD_H_
#define _MOD_DEMOD_NSD_H_

#include "Unison.h"
#include "ModDemodLib.h"
//#include "ModDemodNsdData.h"

///@brief Noise spectral density return array formats
enum NSD_RETURN_TYPES
{
    NSD_POWER_FFT = 1, 
    NSD_MAG_FFT,  
    NSD_FFT, 	 
    NSD_POWER_SPECTRUM_DBM,		 
    NSD_POWER_SPECTRUM_DBM_HZ,   
    NSD_PHASE_DIFF_SPECTRUM,     
    NSD_CHAN_MAG_RATIO_SPECTRUM 
};
typedef EnumS<NSD_RETURN_TYPES>   NsdReturnType;


class ModDemodNsd: public ModDemodLib
{
public:
    ModDemodNsd();
    ~ModDemodNsd();
 
    IntS NsdCplx(FloatM1D time1_array, FloatM1D time2_array, UnsignedS correlations,  FloatS sample_rate, FloatS vbw, BoolS window_on, BoolS single_sideband, NsdReturnType return_what, FloatM1D &return_array); 


};
//extern ModDemodNsd NSD;
#endif

