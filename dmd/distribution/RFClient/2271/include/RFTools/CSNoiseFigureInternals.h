
# ifndef CSNOISEFIGURE_H
# define CSNOISEFIGURE_H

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
 | Description: This class implements the mathematics for noise figure 
 |				calibration and measurement
 |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSNoiseFigureInternals
{

public:

/*============================================================*
    Calculate the noise figure of a receiver during noise
	figure calibration
 *============================================================*/
	static void CalReceiverNF
    (
		CSFloat32 diodeENR_dB,		// [in] ENR of the calibration noise diode in dB
		CSFloat32 hotPower_Watts,	// [in] measured power of the hot state in watts
		CSFloat32 coldPowerWatts,	// [in] measured power of the cold state in watts
		CSFloat32 &receiverNF_dB,	// [out] computed noise figure in dB
		CSFloat32 pathLoss_dB=0.0f	// [in, optional] loss in dB from the diode to the 
									//	receiver, must be >= 0
    );

/*============================================================*
    Calculate the normalized hot and cold temperatures of a
	noise diode during noise figure calibration
 *============================================================*/
	static void CalNoiseTemp
    (
		CSFloat32 receiverNF_dB,	// [in] noise figure of the receiver in dB
		CSFloat32 hotPower_Watts,	// [in] measured power of the hot state in watts
		CSFloat32 loadPowerWatts,	// [in] measured power of a 50 ohm load in watts
		CSFloat32 &normHotTemp,		// [out] computed normalized hot temperature
		CSFloat32 &normColdTemp,	// [out] computed normalized cold temperature
		CSFloat32 pathLoss_dB=0.0f	// [in, optional] loss in dB from the diode to the 
									//	receiver, must be >= 0
    );

/*============================================================*
    Calculate the raw noise figure of a device during noise
	figure measurement
 *============================================================*/
	static void MeasRawNF
    (
		CSFloat32 hotPower_Watts,	// [in] measured power of the hot state in watts
		CSFloat32 coldPowerWatts,	// [in] measured power of the cold state in watts
		CSFloat32 normHotTemp,		// [in] normalized hot temperature of the noise source
		CSFloat32 normColdTemp,		// [in] normalized cold temperature of the noise source
		CSFloat32 &rawNF_dB			// [out] computed raw noise figure in dB
    );

/*============================================================*
    Calculate the corrected noise figure of a device during noise
	figure measurement
 *============================================================*/
	static void CorrectNF
	(
		CSFloat32 rawNF_dB,			// [in] measured raw noise figure
		CSFloat32 receiverNF_dB,	// [in] noise figure of the receiver in dB
		CSFloat32 dutGain_dB,		// [in] gain of the DUT in dB
		CSFloat32 &correctedNF_dB,	// [out] corrected noise figure in dB
		CSFloat32 preDUTLoss_dB=0.0f,	// [in, optional] pre-DUT loss in dB, must be >= 0
		CSFloat32 postDUTLoss_dB=0.0f	// [in, optional] post-DUT loss in dB, must be >= 0
    );

};	// class CSNoiseFigureInternals


# endif // CSNOISEFIGURE_H

