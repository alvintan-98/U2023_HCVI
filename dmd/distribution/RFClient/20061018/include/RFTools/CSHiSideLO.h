
# ifndef CSHISIDELO_H
# define CSHISIDELO_H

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
 | Description: This class corrects time domain traces for the effects of using
 |				a high side LO.
 |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSHiSideLO
{

public:

/*============================================================*
    Correct for the effects of a high side LO in an acquired 
	waveform. The sample rate must be 65 Msps and the final IF
	must be 13 MHz.
 *============================================================*/
	static void CorrectTD
	(
		const CSFloat32 *pIn,		// [in] pointer to the input array
		CSUInt32 numIn,				// [in] number of points in the input array
		CSFloat32*& pOut			// [out] pointer to the output array
									//	this should be the address of a CSFloat32*
									//	on return this points to the output data
									//	the caller is responsible for cleaning up this memory
									//	the number of points in this array is numIn
	);

/*============================================================*
    Correct for the effects of a high side LO in an acquired 
	waveform. The sample rate must be 65 Msps and the final IF
	must be 13 MHz.
 *============================================================*/
	static void CorrectTD
	(
		CSFloat32 *pInOut,		    // [in] pointer to the input/Output array
		CSUInt32 numIn 				// [in] number of points in the input array
	);

}; // class CSHiSideLO


# endif // CSHISIDELO_H

