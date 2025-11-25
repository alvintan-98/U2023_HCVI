
# ifndef CSFFT_H
# define CSFFT_H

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
 | Description: This class performs forward and inverse FFTs.  All of the 
 | functions are static, so a user will never create a CSFFT object.  One
 | merely calls the functions by prefixing them with the class name, e.g.,
 | CSFFT::GetRadix2NumPoints(37).
 |
 *============================================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSComplex.h"
#include "CSTypes.h"
#include <math.h>

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSFFT
{

public:

    typedef enum {
        DIRECTION_FORWARD = 1,
        DIRECTION_INVERSE = 2
    } FFTDirection;


/*============================================================*
    Returns the number of points in a radix-2 FFT which will handle
    an FFT of num_points. Thus, if num_points=500, this routine 
    returns 512.
 *============================================================*/
    static CSUInt32 GetRadix2NumPoints(
        CSUInt32 num_points         // [in] number of time-domain points
    );

/*============================================================*
    Get the Radix2 order for the specified number
    Returns: order
 *============================================================*/
    static CSUInt32 GetRadix2Order(
        CSUInt32 num_points         // [in] number of time-domain points
    );

/*============================================================*
    This routine performs forward and inverse FFT's on a complex-valued 
    sequence. The number of input points must be a power of 2 (not
    checked).
    
    Notes: 

    1) The input data is complex stored in a float array. The organization is
            pData[0]=re[0]
            pData[1]=im[0]
            pData[2]=re[1]
            pData[3]=im[1]
            pData[4]=re[2]
            pData[5]=im[2], ...
    2) The size of the array pointed to by pData should be 
            nPoints*2*sizeof(float)
 *============================================================*/
    static void FFTRadix2(
        int num_points,             // [in] number of points (must be radix 2)
        float *pData,               // [in] data
        FFTDirection direction      // [in] DIRECTION_FORWARD or DIRECTION_REVERSE
    );

/*============================================================*
    This routine performs a forward FFT on a real-valued sequence of 
    time samples. The number of input points must be a power of 2 (not
    checked). It is generally twice as fast as a complex FFT of the 
    same size.

    Notes:

    1) The input data is the real time samples to be transformed.
    2) The output data is complex with only the positive frequencies computed.
        If needed, the value of the output at negative frequencies can be computed
        as the complex conjugate of the values at the positive frequencies.
    3) The organization of the input is 
            pData[0]=td[0]
            pData[1]=td[1]
            pData[2]=td[2]
            pData[3]=td[3], ...
    4) The organization of the output is 
            pData[0]=fd_re[0]
            pData[1]=fd_im[0]
            pData[2]=fd_re[1]
            pData[3]=fd_im[1]
            pData[4]=fd_re[2]
            pData[5]=fd_im[2], ...
    5) The size of the array pointed to by pData is
        nPoints*sizeof(float).
    6) Due to the desire to have the routine be in-place, the highest
        frequency fs/2 cannot be stored in the output. If it is important
        to have that component (such as you will desire to do an inverse
        transform on the output) then a standard complex FFT routine should
        be used instead of this one.
 *============================================================*/
    static void RealForwardFFTRadix2(
        int num_points,             // [in] number of points (must be radix 2)
        float *data_ptr             // [in] data
    );

} ;

# endif // CSFFT_H

