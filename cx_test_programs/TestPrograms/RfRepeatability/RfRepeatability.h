/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)
// Disable warning C4305: 'argument' : truncation from 'const double' to 'float'
#pragma warning (disable : 4305)


// User Multipliers  Ex. 260 MHz
#define A
#define mA *1e-3
#define uA *1e-6
#define nA *1e-9
#define pA *1e-12
#define fA *1e-15
#define V
#define mV *1e-3
#define uV *1e-6
#define nV *1e-9
#define pV *1e-12
#define fV *1e-15
#define S
#define mS *1e-3
#define uS *1e-6
#define nS *1e-9
#define pS *1e-12
#define fS *1e-15
#define Hz
#define KHz *1e3
#define MHz *1e6
#define GHz *1e9
#define dBm
#define dB
#define Vrms
#define mVrms *1e-3
#define uVrms *1e-6
#define Vpp
#define mVpp *1e-3
#define uVpp *1e-6
#define Vpk
#define mVpk *1e-3
#define uVpk *1e-6
#define W
#define mW   *1e-3
#define uW   *1e-6



extern double *loadFreqArray (char *fileName, unsigned short *numFreqs, unsigned short *numRead, unsigned short *units);
extern int  moment			(float data[], int n, float *ave, float *adev, float *sdev, float *svar, float *skew, float *curt, float *min, float *max);

// freqlist.txt
// this file contains the entire list of frequencies that are to be used
// by the RfRepeatability test application.
// The Count variable below represents the total number of frequencies
// that are to be used.
// The Units variable below represents the bit-position of each source
// to be tested.  
// Source 1 == 0x1 Source 2 == 0x2, source 3 == 0x4 and source 4 == 0x8
// Combinations of sources:  Source 1 & 2 == 0x3
#define COUNT 193
#define UNITS 0xF
double defaultFreqList[COUNT] = 
{
1.2500e+009,1.2501e+009,1.2542e+009,1.2600e+009,1.2750e+009,1.2876e+009,1.3000e+009,
1.3101e+009,1.3250e+009,1.3500e+009,1.3501e+009,1.3542e+009,1.3600e+009,1.3750e+009,
1.3876e+009,1.4000e+009,1.4101e+009,1.4250e+009,1.4500e+009,1.4750e+009,1.4876e+009,
1.5000e+009,1.5051e+009,1.5250e+009,1.5313e+009,1.5401e+009,1.5459e+009,1.5500e+009,
1.5750e+009,1.5876e+009,1.6000e+009,1.6051e+009,1.6250e+009,1.6313e+009,1.6401e+009,
1.6459e+009,1.6500e+009,1.6501e+009,1.6542e+009,1.6600e+009,1.6750e+009,1.6876e+009,
1.7000e+009,1.7101e+009,1.7250e+009,1.7500e+009,1.7501e+009,1.7542e+009,1.7600e+009,
1.7750e+009,1.7876e+009,1.8000e+009,1.8101e+009,1.8250e+009,1.8500e+009,1.8750e+009,
1.8876e+009,1.9000e+009,1.9101e+009,1.9250e+009,1.9500e+009,1.9750e+009,1.9876e+009,
2.0000e+009,2.0051e+009,2.0250e+009,2.0313e+009,2.0401e+009,2.0459e+009,2.0500e+009,
2.0750e+009,2.0876e+009,2.1000e+009,2.1051e+009,2.1250e+009,2.1313e+009,2.1401e+009,
2.1459e+009,2.1500e+009,2.1501e+009,2.1542e+009,2.1600e+009,2.1750e+009,2.1876e+009,
2.2000e+009,2.2101e+009,2.2250e+009,2.2500e+009,2.2501e+009,2.2542e+009,2.2600e+009,
2.2750e+009,2.2876e+009,2.3000e+009,2.3101e+009,2.3250e+009,2.3500e+009,2.3750e+009,
2.3876e+009,2.4000e+009,2.4051e+009,2.4250e+009,2.4313e+009,2.4401e+009,2.4459e+009,
2.4500e+009,2.4750e+009,2.4876e+009,2.5000e+009,2.5250e+009,2.5500e+009,2.5750e+009,
2.6000e+009,2.6250e+009,2.6500e+009,2.6750e+009,2.7000e+009,2.7250e+009,2.7500e+009,
2.7750e+009,2.8000e+009,2.8250e+009,2.8500e+009,2.8750e+009,2.9000e+009,2.9250e+009,
2.9500e+009,2.9750e+009,3.0000e+007,4.0000e+007,5.0000e+007,6.0000e+007,7.0000e+007,
8.0000e+007,9.0000e+007,1.0000e+008,1.1000e+008,1.2000e+008,1.3000e+008,1.4000e+008,
1.5000e+008,1.6000e+008,1.7000e+008,1.8000e+008,1.9000e+008,2.0000e+008,2.1000e+008,
2.2000e+008,2.3000e+008,2.4000e+008,2.5000e+008,2.6000e+008,2.7000e+008,2.8000e+008,
2.9000e+008,3.0000e+008,3.2500e+008,3.5000e+008,3.7500e+008,4.0000e+008,4.2500e+008,
4.5000e+008,4.7500e+008,5.0000e+008,5.2500e+008,5.5000e+008,5.7500e+008,6.0000e+008,
6.2500e+008,6.5000e+008,6.7500e+008,7.0000e+008,7.2500e+008,7.5000e+008,7.7500e+008,
8.0000e+008,8.2500e+008,8.5000e+008,8.7500e+008,9.0000e+008,9.2500e+008,9.5000e+008,
9.7500e+008,1.0000e+009,1.0250e+009,1.0500e+009,1.0750e+009,1.1000e+009,1.1250e+009,
1.1500e+009,1.1750e+009,1.2000e+009,1.2250e+009
};
