
#ifndef CSEVMMath_H
#define CSEVMMath_H

/*============================================================================*
 |                                                                            |
 | Copyright (C) 2001, Credence Systems Corporation                           |
 | 7899 Lexington Drive, Suite 201                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence. No part of this program may be       |
 | copied, transmitted, or duplicated by any means without prior written      |
 | approval of Credence.                                                      |
 |                                                                            |
 *============================================================================*/


/*============================================================================*
 | Description: This class calculates Error Vector Magnitude (EVM) for various
 |                wireless standards.
 |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!


// symbol rates
static const CSFloat64 PHS_SYMBOL_RATE  = 192000.0;
static const CSFloat64 GSM_SYMBOL_RATE = 270833.33333333;
static const CSFloat64 EDGE_SYMBOL_RATE = 270833.33333333;
static const CSFloat64 SYMBOL_RATE_80211B = 11e6;
static const CSInt32 LONG_SEQUENCE_SLACK_SAMPLES_80211A = 64;
static const CSFloat64 PROCESSING_SAMPLE_RATE_80211A = 20e6;

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSEVMMath
{

public:


/*============================================================*
    Calculate EVM for 802.11a. A data rate of 54 Mbps is assumed.
 *============================================================*/
    static void Calc80211a
    (
        CSFloat32* pISymbols,        // [in] pointer to the I symbol array
        CSFloat32* pQSymbols,        // [in] pointer to the Q symbol array
        CSUInt32 numSymbols,        // [in] number of elements in the pISymbols and
                                    //        pQSymbols arrays
        CSUInt32 numFrames,            // [in] number of frames
        CSUInt32 numSymbolsPerFrame,// [in] number of OFDM symbols per frame
        CSFloat32& evm                // [out] computed EVM
    );


/*============================================================*
    Calculate EVM for 802.11b
 *============================================================*/
    static void Calc80211b
    (
        CSFloat32* pISymbols,        // [in] pointer to the I symbol array
        CSFloat32* pQSymbols,        // [in] pointer to the Q symbol array
        CSUInt32 numSymbols,        // [in] number of elements in the pISymbols and
                                    //        pQSymbols arrays
        CSFloat32& evm                // [out] computed EVM
    );


/*============================================================*
    Calculate EVM for GSM
 *============================================================*/
    static void CalcGSM
    (
        CSFloat32* pISymbols,        // [in] pointer to the I symbol array
        CSFloat32* pQSymbols,        // [in] pointer to the Q symbol array
        CSUInt32 numSymbols,        // [in] number of elements in the pISymbols and
                                    //        pQSymbols arrays
        CSFloat32& evm                // [out] computed EVM
    );


/*============================================================*
    Calculate EVM for EDGE
 *============================================================*/
    static void CalcEDGE
    (
        CSFloat32* pISymbols,        // [in] pointer to the I symbol array
        CSFloat32* pQSymbols,        // [in] pointer to the Q symbol array
        CSUInt32 numSymbols,        // [in] number of elements in the pISymbols and
                                    //        pQSymbols arrays
        CSFloat32* pIIdealSymbols,        // [in] pointer to the ideal I symbol array
        CSFloat32* pQIdealSymbols,        // [in] pointer to the ideal Q symbol array
        CSUInt32 numIdealSymbols,        // [in] number of elements in the pIIdealSymbols and
                                    //        pQIdealSymbols arrays
        CSFloat32& evm                // [out] computed EVM
    );


/*============================================================*
    Calculate EVM for PHS
 *============================================================*/
    static void CalcPHS
    (
        CSFloat32* pISymbols,        // [in] pointer to the I symbol array
        CSFloat32* pQSymbols,        // [in] pointer to the Q symbol array
        CSUInt32 numSymbols,        // [in] number of elements in the pISymbols and
                                    //        pQSymbols arrays
        CSFloat32& evm                // [out] computed EVM
    );


/*============================================================*
    Find the ideal 802.11a symbol point for the given IQ values.
 *============================================================*/
    static void FindIdealSymbolPoint80211a
    (
        CSFloat32  iValue,
        CSFloat32  qValue,
        CSFloat32 &iIdeal,
        CSFloat32 &qIdeal
    );


/*============================================================*
    Scale 802.11a symbols for computation of EVM.
    The symbols are input as pISymbols and pQSymbols. The
    output symbols are in pICorrSymbols and pQCorrSymbols.
    A data rate of 54 Mbps (64-QAM) is assumed.
 *============================================================*/
    static void RotateScale80211a
    (
        CSFloat32* pISymbols,        // [in] pointer to the input I symbol array
        CSFloat32* pQSymbols,        // [in] pointer to the input Q symbol array
        CSUInt32 numSymbols,        // [in] number of points in the symbol arrays
        CSFloat32*& pICorrSymbols,    // [out] pointer to the output I symbol array
        CSFloat32*& pQCorrSymbols    // [out] pointer to the output Q symbol array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
    );


/*============================================================*
    Rotate and scale 802.11b symbols for computation of EVM.
    The symbols are input as pISymbols and pQSymbols. The
    output symbols are in pICorrSymbols and pQCorrSymbols.
    The output is derotated and scaled for subsequent EVM
    computation.
 *============================================================*/
    static void RotateScale80211b
    (
        CSFloat32* pISymbols,        // [in] pointer to the input I symbol array
        CSFloat32* pQSymbols,        // [in] pointer to the input Q symbol array
        CSUInt32 numSymbols,        // [in] number of points in the symbol arrays
        CSFloat32*& pICorrSymbols,    // [out] pointer to the output I symbol array
        CSFloat32*& pQCorrSymbols    // [out] pointer to the output Q symbol array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
    );


/*============================================================*
    Rotate and scale GSM symbols for computation of EVM.
    The symbols are input as pISymbols and pQSymbols. The
    output symbols are in pICorrSymbols and pQCorrSymbols.
    The output is derotated and scaled for subsequent EVM
    computation.
 *============================================================*/
    static void RotateScaleGSM
    (
        CSFloat32* pISymbols,        // [in] pointer to the input I symbol array
        CSFloat32* pQSymbols,        // [in] pointer to the input Q symbol array
        CSUInt32 numSymbols,        // [in] number of points in the symbol arrays
        CSFloat32*& pICorrSymbols,    // [out] pointer to the output I symbol array
        CSFloat32*& pQCorrSymbols    // [out] pointer to the output Q symbol array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
    );


/*============================================================*
    Rotate and scale EDGE symbols for computation of EVM.
    The symbols are input as pISymbols and pQSymbols. The
    ideal symbols are input as pIIdealSymbols and 
    pQIdealSymbols. The output symbols are in pICorrSymbols 
    and pQCorrSymbols. The output is derotated and scaled for 
    subsequent EVM computation.
 *============================================================*/
    static void RotateScaleEDGE
    (
        CSFloat32* pISymbols,        // [in] pointer to the input I symbol array
        CSFloat32* pQSymbols,        // [in] pointer to the input Q symbol array
        CSUInt32 numSymbols,        // [in] number of points in the symbol arrays
        CSFloat32* pIIdealSymbols,        // [in] pointer to the input ideal I symbol array
        CSFloat32* pQIdealSymbols,        // [in] pointer to the input ideal Q symbol array
        CSUInt32 numIdealSymbols,        // [in] number of points in the ideal symbol arrays
        CSFloat32*& pICorrSymbols,    // [out] pointer to the output I symbol array
        CSFloat32*& pQCorrSymbols,    // [out] pointer to the output Q symbol array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
        CSUInt32& numCorrSymbols    // [out] number of symbols in the pICorrSymbols and
                                    //        pQCorrSymbols arrays
    );


/*============================================================*
    Rotate and scale EDGE symbols for computation of EVM.
    The symbols are input as pISymbols and pQSymbols. The
    ideal symbols are input as pIIdealSymbols and 
    pQIdealSymbols. The output symbols are in pICorrSymbols 
    and pQCorrSymbols. The output is derotated and scaled for 
    subsequent EVM computation.

    This function uses a new straight-line fitting algorithm.

    After testing, this algorithm doesn't seem to work. A
    newer and improveder version may be coming.
 *============================================================*/
    static void RotateScaleEDGE_New
    (
        CSFloat32* pISymbols,      // [in] pointer to the input I symbol array
        CSFloat32* pQSymbols,      // [in] pointer to the input Q symbol array
        CSUInt32 numSymbols,       // [in] number of points in the symbol arrays
        CSFloat32* pIIdealSymbols, // [in] pointer to the input ideal I symbol array
        CSFloat32* pQIdealSymbols, // [in] pointer to the input ideal Q symbol array
        CSUInt32 numIdealSymbols,  // [in] number of points in the ideal symbol arrays
        CSFloat32*& pICorrSymbols, // [out] pointer to the output I symbol array
        CSFloat32*& pQCorrSymbols, // [out] pointer to the output Q symbol array
                                   //       these should be the addresses of CSFloat32*'s
                                   //       on return this points to the output data
                                   //       the caller is responsible for cleaning up 
                                   //       this memory
        CSUInt32& numCorrSymbols   // [out] number of symbols in the pICorrSymbols and
                                   //       pQCorrSymbols arrays
    );


/*============================================================*
    Rotate and scale PHS symbols for computation of EVM.
    The symbols are input as pISymbols and pQSymbols. The
    output symbols are in pICorrSymbols and pQCorrSymbols.
    The output is derotated and scaled for subsequent EVM
    computation.
 *============================================================*/
    static void RotateScalePHS
    (
        CSFloat32* pISymbols,        // [in] pointer to the input I symbol array
        CSFloat32* pQSymbols,        // [in] pointer to the input Q symbol array
        CSUInt32 numSymbols,        // [in] number of points in the symbol arrays
        CSFloat32*& pICorrSymbols,    // [out] pointer to the output I symbol array
        CSFloat32*& pQCorrSymbols    // [out] pointer to the output Q symbol array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
    );


/*============================================================*
    Pre-process an RF signal to prepare for a calculation of
    EVM for 802.11a. This performs a quadrature separation
    to I and Q waveforms. These are output as pIWave and pQWave.
    The sample rate of these waveforms is 32.5 Msps. These 
    waveforms are then resampled at 20 Msps, which is a good sample
    rate for 802.11a. The resampling can include an optional
    time delay. The symbols are output as pISymbols and
    pQSymbols. 
    The input is assumed to be sampled at 65 Msps and to be 
    centered on a final IF of 13 MHz.
    A data rate of 54 Mbps is assumed.
 *============================================================*/
static void RFPreProcess80211a
(
    CSFloat64 sampleRate,
    CSFloat32* pData,               // [in] pointer to the acquired data
    CSUInt32 numData,               // [in] number of elements in the pData array
    CSUInt32 numFrames,             // [in] number of frames in the input data
    CSUInt32 numSymbolsPerFrame,    // [in] number of OFDM symbols per frame in the input data
    CSFloat32*& pIWave,             // [out] pointer to the output I waveform array
    CSFloat32*& pQWave,             // [out] pointer to the output Q waveform array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
    CSUInt32& numWave,              // [out] number of points in the waveform arrays
                                    //        this should be the address of a CSInt32
    CSFloat32*& pISymbols,          // [out] pointer to the output I symbol array
    CSFloat32*& pQSymbols,          // [out] pointer to the output Q symbol array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
    CSUInt32& numSymbols,           // [out] number of points in the symbol arrays
    CSFloat64 frameStartWindow_Sec, // [in] the window of time over which the start of the
                                    //        first frame must be found
    CSFloat32 dspGuardBandHeadSec,
    CSFloat32 dspGuardBandTailSec
);


/*============================================================*
    Pre-process an RF signal to prepare for a calculation of
    EVM for 802.11b. This performs a quadrature separation
    to I and Q waveforms. These are output as pIWave and pQWave.
    The sample rate of these waveforms is 32.5 Msps. These 
    waveforms are then resampled at 11 Msps, which is the symbol
    rate for 802.11b. The resampling can include an optional
    time delay. The symbols are output as pISymbols and
    pQSymbols. 
    The input is assumed to be sampled at 65 Msps and to be 
    centered on a final IF of 13 MHz.
    Note that a maximum of 1000 symbols will be created because
    that is the number of symbols called for in an 802.11b EVM 
    calculation.
 *============================================================*/
    static void RFPreProcess80211b
    (
        CSFloat64 sampleRate,
        CSFloat32* pData,           // [in] pointer to the acquired data
        CSUInt32 numData,           // [in] number of elements in the pData array
        CSFloat32*& pIWave,         // [out] pointer to the output I waveform array
        CSFloat32*& pQWave,         // [out] pointer to the output Q waveform array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
        CSUInt32& numWave,          // [out] number of points in the waveform arrays
                                    //        this should be the address of a CSInt32
        CSFloat32*& pISymbols,      // [out] pointer to the output I symbol array
        CSFloat32*& pQSymbols,      // [out] pointer to the output Q symbol array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
        CSUInt32& numSymbols,       // [out] number of points in the symbol arrays
                                    //        this should be the address of a CSInt32
        CSFloat32 timeDelay=0.0f,   // [in] optional parameter specifying time delay to be
                                    //        applied to the output data (the output will be
                                    //        delayed from the input by this amount)
        CSFloat64 symbolRate = SYMBOL_RATE_80211B
    );


/*============================================================*
    Pre-process an RF signal to prepare for a calculation of
    EVM for GSM. This performs a quadrature separation
    to I and Q waveforms. These are output as pIWave and pQWave.
    The sample rate of these waveforms is 32.5 Msps. These 
    waveforms are then resampled at 270833.333 sps, which is the 
    symbol rate for GSM. The resampling can include an optional
    time delay. The symbols are output as pISymbols and
    pQSymbols. 
    The input is assumed to be sampled at 65 Msps and to be 
    centered on a final IF of 13 MHz.
 *============================================================*/
    static void RFPreProcessGSM
    (
        CSFloat64 sampleRate,
        CSFloat32* pData,           // [in] pointer to the acquired data
        CSUInt32 numData,           // [in] number of elements in the pData array
        CSFloat32*& pIWave,         // [out] pointer to the output I waveform array
        CSFloat32*& pQWave,         // [out] pointer to the output Q waveform array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
        CSUInt32& numWave,          // [out] number of points in the waveform arrays
                                    //        this should be the address of a CSInt32
        CSFloat32*& pISymbols,      // [out] pointer to the output I symbol array
        CSFloat32*& pQSymbols,      // [out] pointer to the output Q symbol array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
        CSUInt32& numSymbols,       // [out] number of points in the symbol arrays
                                    //        this should be the address of a CSInt32
        CSFloat32 timeDelay=0.0f    // [in] optional parameter specifying time delay to be
                                    //        applied to the output data (the output will be
                                    //        delayed from the input by this amount)
    );


/*============================================================*
    Pre-process an RF signal to prepare for a calculation of
    EVM for EDGE. This performs a quadrature separation
    to I and Q waveforms. These are output as pIWave and pQWave.
    The sample rate of these waveforms is 32.5 Msps. These 
    waveforms are then resampled at 270833.333 sps, which is the 
    symbol rate for EDGE. The resampling can include an optional
    time delay. The symbols are output as pISymbols and
    pQSymbols. 
    The input is assumed to be sampled at 65 Msps and to be 
    centered on a final IF of 13 MHz.
 *============================================================*/
    static void RFPreProcessEDGE
    (
        CSFloat64 sampleRate,
        CSFloat32* pData,           // [in] pointer to the acquired data
        CSUInt32 numData,           // [in] number of elements in the pData array
        CSFloat32*& pIWave,         // [out] pointer to the output I waveform array
        CSFloat32*& pQWave,         // [out] pointer to the output Q waveform array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
        CSUInt32& numWave,          // [out] number of points in the waveform arrays
                                    //        this should be the address of a CSInt32
        CSFloat32*& pISymbols,      // [out] pointer to the output I symbol array
        CSFloat32*& pQSymbols,      // [out] pointer to the output Q symbol array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
        CSUInt32& numSymbols,       // [out] number of points in the symbol arrays
                                    //        this should be the address of a CSInt32
        CSFloat32 timeDelay=0.0f    // [in] optional parameter specifying time delay to be
                                    //        applied to the output data (the output will be
                                    //        delayed from the input by this amount)
    );


/*============================================================*
    Pre-process an RF signal run through the DDC to prepare for 
    a calculation of EVM for EDGE. The input waveforms are 
    resampled to 270833.333 sps, which is the symbol rate for 
    EDGE. The resampling can include an optional time delay. 
    The symbols are output as pISymbols and pQSymbols. 
    The input is assumed to be sampled at 650 ksps and is the
    output from the DDC operating in mode 1.
 *============================================================*/
    static void DDC1PreProcessEDGE
    (
        CSFloat64 sampleRate,
        CSFloat32* pIData,          // [in] pointer to the acquired I data
        CSFloat32* pQData,          // [in] pointer to the acquired Q data
        CSUInt32 numData,           // [in] number of elements in the pIData and pQData arrays
        CSFloat32*& pISymbols,      // [out] pointer to the output I symbol array
        CSFloat32*& pQSymbols,      // [out] pointer to the output Q symbol array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
        CSUInt32& numSymbols,       // [out] number of points in the symbol arrays
                                    //        this should be the address of a CSInt32
        CSFloat32 timeDelay=0.0f    // [in] optional parameter specifying time delay to be
                                    //        applied to the output data (the output will be
                                    //        delayed from the input by this amount)
    );


/*============================================================*
    Pre-process an RF signal to prepare for a calculation of
    EVM for PHS. This performs a quadrature separation
    to I and Q waveforms. These are output as pIWave and pQWave.
    The sample rate of these waveforms is 32.5 Msps. These 
    waveforms are then resampled at 190 ksps, which is the symbol
    rate for PHS. The resampling can include an optional
    time delay. The symbols are output as pISymbols and
    pQSymbols. 
    The input is assumed to be sampled at 65 Msps and to be 
    centered on a final IF of 13 MHz.
 *============================================================*/
    static void RFPreProcessPHS
    (
        CSFloat64 sampleRate,
        CSFloat32* pData,           // [in] pointer to the acquired data
        CSUInt32 numData,           // [in] number of elements in the pData array
        CSFloat32*& pIWave,         // [out] pointer to the output I waveform array
        CSFloat32*& pQWave,         // [out] pointer to the output Q waveform array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
        CSUInt32& numWave,          // [out] number of points in the waveform arrays
                                    //        this should be the address of a CSInt32
        CSFloat32*& pISymbols,      // [out] pointer to the output I symbol array
        CSFloat32*& pQSymbols,      // [out] pointer to the output Q symbol array
                                    //        these should be the addresses of CSFloat32*'s
                                    //        on return this points to the output data
                                    //        the caller is responsible for cleaning up 
                                    //        this memory
        CSUInt32& numSymbols,       // [out] number of points in the symbol arrays
                                    //        this should be the address of a CSInt32
        CSFloat32 timeDelay=0.0f    // [in] optional parameter specifying time delay to be
                                    //        applied to the output data (the output will be
                                    //        delayed from the input by this amount)
    );


/*============================================================*
    Pre-process two baseband signals to prepare for a 
    calculation of EVM for 802.11a. The input waveforms are
    resampled at 20 Msps, which is a good sample rate for 802.11a.
    The resampling can include an optional time delay. The 
    symbols are output as pISymbols and pQSymbols. 
    A data rate of 54 Mbps is assumed.
 *============================================================*/
static void BBPreProcess80211a
(
    CSFloat64 dataSampleRate,    // [in] sample rate of the data in the pIData and
                                 //        pQData arrays
    CSFloat32* pIData,           // [in] pointer to the acquired I data
    CSFloat32* pQData,           // [in] pointer to the acquired Q data
    CSUInt32 numData,            // [in] number of elements in the input arrays
    CSUInt32 numFrames,          // [in] number of frames in the input data
    CSUInt32 numSymbolsPerFrame, // [in] number of OFDM symbols per frame in the input data
    CSFloat32*& pISymbols,       // [out] pointer to the output I symbol array
    CSFloat32*& pQSymbols,       // [out] pointer to the output Q symbol array
                                 //        these should be the addresses of CSFloat32*'s
                                 //        on return this points to the output data
                                 //        the caller is responsible for cleaning up 
                                 //        this memory
    CSUInt32& numSymbols,        // [out] number of points in the symbol arrays
                                 //        this should be the address of a CSInt32
    CSFloat64 frameStartWindow_Sec, // [in] the window of time over which the
                                    // start of the first frame must be found
    CSFloat32 dspGuardBandHeadSec,
    CSFloat32 dspGuardBandTailSec
);


/*============================================================*
    Pre-process two baseband signals to prepare for a 
    calculation of EVM for 802.11b. The input waveforms are
    resampled at 11 Msps, which is the symbol rate for 802.11b.
    The resampling can include an optional time delay. The 
    symbols are output as pISymbols and pQSymbols. 
    Note that a maximum of 1000 symbols will be created because
    that is the number of symbols called for in an 802.11b EVM 
    calculation.
 *============================================================*/
    static void BBPreProcess80211b
    (
        CSFloat64 dataSampleRate, // sample rate of pIData, pQData
        CSFloat32* pIData,        // [in] pointer to the acquired I data
        CSFloat32* pQData,        // [in] pointer to the acquired Q data
        CSUInt32 numData,         // [in] number of elements in the input arrays
        CSFloat32*& pISymbols,    // [out] pointer to the output I symbol array
        CSFloat32*& pQSymbols,    // [out] pointer to the output Q symbol array
                                  //        these should be the addresses of CSFloat32*'s
                                  //        on return this points to the output data
                                  //        the caller is responsible for cleaning up 
                                  //        this memory
        CSUInt32& numSymbols,     // [out] number of points in the symbol arrays
                                  //        this should be the address of a CSInt32
        CSFloat32 timeDelay=0.0f, // [in] optional parameter specifying time delay to be
                                  //        applied to the output data (the output will be
                                  //        delayed from the input by this amount)
        CSFloat64 symbolRate = SYMBOL_RATE_80211B
    );


/*============================================================*
    Pre-process two baseband signals to prepare for a 
    calculation of EVM for GSM. The input waveforms are
    resampled to 270833.333 sps, which is the symbol rate for GSM.
    The resampling can include an optional time delay. The 
    symbols are output as pISymbols and pQSymbols. 
 *============================================================*/
    static void BBPreProcessGSM
    (
        CSFloat64 dataSampleRate, // sample rate of pIData, pQData
        CSFloat32* pIData,        // [in] pointer to the acquired I data
        CSFloat32* pQData,        // [in] pointer to the acquired Q data
        CSUInt32 numData,         // [in] number of elements in the input arrays
        CSFloat32*& pISymbols,    // [out] pointer to the output I symbol array
        CSFloat32*& pQSymbols,    // [out] pointer to the output Q symbol array
                                  //        these should be the addresses of CSFloat32*'s
                                  //        on return this points to the output data
                                  //        the caller is responsible for cleaning up 
                                  //        this memory
        CSUInt32& numSymbols,     // [out] number of points in the symbol arrays
                                  //        this should be the address of a CSInt32
        CSFloat32 timeDelay=0.0f  // [in] optional parameter specifying time delay to be
                                  //        applied to the output data (the output will be
                                  //        delayed from the input by this amount)
    );


/*============================================================*
    Pre-process two baseband signals to prepare for a 
    calculation of EVM for EDGE. The input waveforms are
    resampled to 270833.333 sps, which is the symbol rate for 
    EDGE. The resampling can include an optional time delay. 
    The symbols are output as pISymbols and pQSymbols. 
 *============================================================*/
    static void BBPreProcessEDGE
    (
        CSFloat64 dataSampleRate, // sample rate of pIData, pQData
        CSFloat32* pIData,        // [in] pointer to the acquired I data
        CSFloat32* pQData,        // [in] pointer to the acquired Q data
        CSUInt32 numData,         // [in] number of elements in the input arrays
        CSFloat32*& pISymbols,    // [out] pointer to the output I symbol array
        CSFloat32*& pQSymbols,    // [out] pointer to the output Q symbol array
                                  //        these should be the addresses of CSFloat32*'s
                                  //        on return this points to the output data
                                  //        the caller is responsible for cleaning up 
                                  //        this memory
        CSUInt32& numSymbols,     // [out] number of points in the symbol arrays
                                  //        this should be the address of a CSInt32
        CSFloat32 timeDelay=0.0f  // [in] optional parameter specifying time delay to be
                                  //        applied to the output data (the output will be
                                  //        delayed from the input by this amount)
    );


/*============================================================*
    Pre-process two baseband signals to prepare for a 
    calculation of EVM for PHS. The input waveforms are
    resampled at 192 ksps, which is the symbol rate for PHS.
    The resampling can include an optional time delay. The 
    symbols are output as pISymbols and pQSymbols. 
 *============================================================*/
    static void BBPreProcessPHS
    (
        CSFloat64 dataSampleRate, // sample rate of pIData, pQData
        CSFloat32* pIData,        // [in] pointer to the acquired I data
        CSFloat32* pQData,        // [in] pointer to the acquired Q data
        CSUInt32 numData,         // [in] number of elements in the input arrays
        CSFloat32*& pISymbols,    // [out] pointer to the output I symbol array
        CSFloat32*& pQSymbols,    // [out] pointer to the output Q symbol array
                                  //        these should be the addresses of CSFloat32*'s
                                  //        on return this points to the output data
                                  //        the caller is responsible for cleaning up 
                                  //        this memory
        CSUInt32& numSymbols,     // [out] number of points in the symbol arrays
                                  //        this should be the address of a CSInt32
        CSFloat32 timeDelay=0.0f  // [in] optional parameter specifying time delay to be
                                  //        applied to the output data (the output will be
                                  //        delayed from the input by this amount)
    );

/*============================================================*
    Calculate the necessary measurement Resolution Bandwidth
    to acquire a number of 802.11a frames and OFDM symbols.
 *============================================================*/
    static CSFloat64 CalcRBW80211a
    (
        CSUInt32 numFrames,             // [in] number of frames
        CSUInt32 numSymbolsPerFrame,    // [in] number of OFDM symbols per frame
        CSFloat64 frameStartWindow_Sec, // [in] the window of time over which the start of the
                                        //      first frame must be found
        CSFloat32 dspGuardBandHeadSec,
        CSFloat32 dspGuardBandTailSec
    );


/*============================================================*
    Calculate the necessary measurement Resolution Bandwidth
    to acquire a number of 802.11b symbols. It assumes an
    11 Msymbols/sec symbol rate.
 *============================================================*/
    static CSFloat64 CalcRBW80211b
    (
        CSUInt32 numSymbols,
        CSFloat32 dspGuardBandHeadSec = 0,
        CSFloat32 dspGuardBandTailSec = 0,
        CSFloat64 symbolRate = SYMBOL_RATE_80211B
    );


/*============================================================*
    Calculate the necessary measurement Resolution Bandwidth
    to acquire a number of GSM symbols. It assumes a
    GSM_SYMBOL_RATE (270833.333) symbols/sec symbol rate.
 *============================================================*/
    static CSFloat64 CalcRBWGSM
    (
        CSUInt32 numSymbols,
        CSFloat32 dspGuardBandHeadSec = 0,
        CSFloat32 dspGuardBandTailSec = 0
    );


/*============================================================*
    Calculate the necessary measurement Resolution Bandwidth
    to acquire a number of EDGE symbols. It assumes a
    EDGE_SYMBOL_RATE (270833.333) symbols/sec symbol rate.
 *============================================================*/
    static CSFloat64 CalcRBWEDGE
    (
        CSUInt32 numSymbols,
        CSFloat32 dspGuardBandHeadSec = 0,
        CSFloat32 dspGuardBandTailSec = 0
    );


/*============================================================*
    Calculate the necessary measurement Resolution Bandwidth
    to acquire a number of PHS symbols. It assumes a
    PHS_SYMBOL_RATE (192000.0) symbols/sec symbol rate.
 *============================================================*/
    static CSFloat64 CalcRBWPHS
    (
        CSUInt32 numSymbols,
        CSFloat32 dspGuardBandHeadSec = 0,
        CSFloat32 dspGuardBandTailSec = 0
    );


/*============================================================*
    Calculate the necessary measurement Resolution Bandwidth
    to acquire a number of symbols.
 *============================================================*/
    static CSFloat64 CalcRBW
    (
        CSFloat64 symbolRate,
        CSUInt32 numSymbols,
        CSFloat32 dspGuardBandHeadSec,
        CSFloat32 dspGuardBandTailSec
    );


/*============================================================*
    Calculate the necessary number of acquired samples
    to acquire a number of symbols.
 *============================================================*/
    static CSUInt32 CalcNumAcqSamples
    (
        CSFloat64 symbolRate,
        CSUInt32 numSymbols,
        CSFloat32 dspGuardBandHeadSec,
        CSFloat32 dspGuardBandTailSec
    );

/*======================================================================*
    Find excess symbols
 *======================================================================*/
    static void FindExcessSymbols
    (
        CSFloat64 symbolRate,
        int &excessSymbols,
        int &headSymbolsToRemove,
        CSFloat32 dspGuardBandHead_s,
        int numSymbolPoints,
        int numSymbolsRequested
    );

/*======================================================================*
    Find excess wave points
 *======================================================================*/
    static void FindExcessWavePoints
    (
        CSFloat64 wavePointsSampleRate,
        CSFloat32 dspGuardBandHead_s,
        CSFloat32 dspGuardBandTail_s,
        int &excess,
        int &headWavePointsToRemove
    );



};    // class CSEVMMath

#endif

