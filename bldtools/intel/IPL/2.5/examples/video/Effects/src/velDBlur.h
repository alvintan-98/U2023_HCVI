/*COPYRIGHT**
// -------------------------------------------------------------------------
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of the accompanying license
//  agreement or nondisclosure agreement with Intel Corporation and may not
//  be copied or disclosed except in accordance with the terms of that
//  agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
// -------------------------------------------------------------------------
**COPYRIGHT*/

#ifndef __VELBLUR_H__
#define __VELBLUR_H__

#include "ipl.h"

#ifdef __cplusplus
    extern "C" {
#endif  /* __cplusplus */

#define VEL_BLUR_LINEAR     0x00000001
#define VEL_BLUR_TRIANGLE   0x00000002

typedef struct _velBlurParams
{
    int     aperture;           /* The aperture of convolution kernel.        */
    double  angle;              /* The angle of Blur effect                   */
    double  displacement;       /* The displacement of the anchor cell in the */
                                /* kernel.                                    */
    int     flag;               /* The additional flag                        */
} velBlurParams;


void velDirectBlur( IplImage *ImgSrc, IplImage *ImgDst,
                    velBlurParams *velParams );
/*
    Direct Blur video effect

    The Direct Blur filter allows you to create a blurring effect for
    defined direction. You can reposition the center point and set the
    intensity of the effect.

    ImgSrc      - Source image
    ImgDst      - Destination image
    velParams   - Structure, defines parameters of effect
*/


#ifdef __cplusplus
    }; /* extern "C" */
#endif  /* __cplusplus */

#endif  /* __VELBLUR_H__ */

/* End of file */
