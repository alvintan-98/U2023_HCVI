
#ifndef CSPowerCalc_H
#define CSPowerCalc_H

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2001, Credence Systems Corp.           |
 |  Modulation Instruments Division                      |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments.  |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments.    |
 |                                                       |
 *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

#include "CSTypes.h"

class CSComplex32;
class CSFrequency;
class CSPower;
class CSStatus;

/*============================================================*
    Calulate Power in a band
 *============================================================*/
extern RFTOOLS_LINKSPEC  void CalcPowerInABand
(
    CSFloat32*          pFreqDomain,        // (Input) pointer to FD Data (magnitude data)
    CSInt32             numFreqPoints,      // (Input) number of FD points
    const CSFrequency&  startFDFreq,        // (Input) start FD frequency
	const CSFrequency&  stopFDFreq,         // (Input) stop (ending) FD frequency
    const CSFrequency&  rbw,                // (Input) res BW
    const CSFrequency&  startBWFreq,        // (Input) starting frequency of desired band
    const CSFrequency&  stopBWFreq,         // (Input) ending freq of desired band
	CSPower&            powerInWatts,       // (Ouput) power in watts
    CSStatus&           status
);



/*============================================================*
    Calulate Power in a band
 *============================================================*/
extern RFTOOLS_LINKSPEC  void CalcPowerInABand
(
    CSComplex32*        pFreqDomain,        // (Input) pointer to FD Data
    CSInt32             numFreqPoints,      // (Input) number of FD points
    const CSFrequency&  startFDFreq,        // (Input) start FD frequency
	const CSFrequency&  stopFDFreq,         // (Input) stop (ending) FD frequency
    const CSFrequency&  rbw,                // (Input) res BW
    const CSFrequency&  startBWFreq,        // (Input) starting frequency of desired band
    const CSFrequency&  stopBWFreq,         // (Input) ending freq of desired band
	CSPower&            powerInWatts,       // (Ouput) power in watts
    CSStatus&           status
);



/*============================================================*
    Sum Power in a band
    Sum the power in a vector of powers
    Throws: CSStatus on range errors
    Returns: power in Watts

    Note that the start and stop index are floating point numbers,
    these are the indexes into the power array for the desired
    band.
 *============================================================*/
extern RFTOOLS_LINKSPEC CSFloat32 SumPowerInABand
(
    CSUInt32    numFreqPoints,          // [in] number of FD points
    const CSFloat32*  pFDPower_Watts,   // [in] pointer to FD Data (magnitude)
    CSFloat64   deltaFreq,              // [in] delta frequency of the input data
    CSFloat64   RBW,                    // [in] res BW
    CSFloat32   fStartIndex,            // [in] start index in the input array
    CSFloat32   fStopIndex              // [in] stop index in the input array
);


#endif   // ifndef CSPowerCalc_H
