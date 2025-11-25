
#ifndef CSChirpZ_H
#define CSChirpZ_H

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
 | Description: This class implements Chirp-Z transforms
 |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSDefs.h"
#include "CSStatus.h"
#include "CSFFT.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSChirpZ
{

public:

/*============================================================*
    Forward Transform
 *============================================================*/
    static void InlineForward
    (
        CSComplex32 *pData,            // [in/out] pointer to input array
                                    //    output array is also returned in this array
                                    //    must be large enough to hold max(n_in,n_out)
        CSFloat32 start_time,        // [in] start value for the time base
        CSFloat32 delta_time,        // [in] increment value for the time base
        CSFloat64 start_freq,        // [in] start value for the frequency base
        CSFloat64 delta_freq,        // [in] increment value for the frequency base
        CSInt32 n_in,                // [in] number of time domain points
        CSInt32 n_out,                // [in] number of frequency domain points
        CSFloat32 w_gain            // [in] scaling factor for the transform
                                    //    the most common value is 2.0/n_in for forward
    );

/*============================================================*
    Inverse Transform
 *============================================================*/
    static void InlineInverse
    (
        CSComplex32 *pData,            // [in/out] pointer to input array
                                    //    output array is also returned in this array
                                    //    must be large enough to hold max(n_in,n_out)
        CSFloat32 start_time,        // [in] start value for the time base
        CSFloat32 delta_time,        // [in] increment value for the time base
        CSFloat64 start_freq,        // [in] start value for the frequency base
        CSFloat64 delta_freq,        // [in] increment value for the frequency base
        CSInt32 n_in,                // [in] number of frequency domain points
        CSInt32 n_out,                // [in] number of time domain points
        CSFloat32 w_gain            // [in] scaling factor for the transform
                                    //    the most common value is 1.0 for inverse
    );

/*============================================================*
    General Transform where the direction is passed in
 *============================================================*/
    static void InlineTransform
    (
        CSFFT::FFTDirection direction,    // [in] direction of the transform
        CSComplex32 *pData,            // [in/out] pointer to input array
                                    //    output array is also returned in this array
                                    //    must be large enough to hold max(n_in,n_out)
        CSFloat32 start_time,        // [in] start value for the time base
        CSFloat32 delta_time,        // [in] increment value for the time base
        CSFloat64 start_freq,        // [in] start value for the frequency base
        CSFloat64 delta_freq,        // [in] increment value for the frequency base
        CSInt32 n_in,                // [in] number of input points
        CSInt32 n_out,                // [in] number of output points
        CSFloat32 w_gain            // [in] scaling factor for the transform
                                    //    the most common value is 2.0/n_in for forward
                                    //    the most common value is 1.0 for inverse
    );

};    // class CSChirpZ


#endif


