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

/*  Purpose:                                                                  */
/*    VEL Flip Over video effect.                                             */
/*                                                                            */
/*  Author(s):                                                                */
/*    Roman Belenov                                                           */
/*                                                                            */
/* -------------------------------------------------------------------------- */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#ifndef __VELFLIP_H__
#define __VELFLIP_H__

#include <ipl.h>

#define VEL_FLIP_FROM_ORIGIN 0
#define VEL_FLIP_TO_ORIGIN   1
#define VEL_FLIP_TO_MIDDLE   2
#define VEL_FLIP_FROM_MIDDLE 3

void velTrHFlipOver( IplImage *srcImage1, IplImage *srcImage2,
                     IplImage *dstImage, int nPlates, int direction,
                     float maxZoom, int *fillColor, int nColors, float stage,
                     int interpolate );
/*
 * Flips the plates with srcImage1 drawn on one side of it and srcImage2 on
 * another over the horizontal axis.
 *
 * srcImage1    -   The first source image 1 ( on stage = 0).
 * srcImage2    -   The first source image 2 ( on stage = 1).
 * dstImage     -   The destination image.
 * nplates      -   The number of plates to divide images into.
 * direction    -   The direction of flipping, one of the following:
 *                  VEL_FLIP_FROM_ORIGIN
 *                  VEL_FLIP_TO_ORIGIN
 *                  VEL_FLIP_FROM_MIDDLE
 *                  VEL_FLIP_TO_MIDDLE
 * maxZoom      -   The zoom of the width of the plates due to perspective
 *                  effects then stage = 0.5 . Varies from 1 to 2.
 * fillColor    -   The components of the fill color for each channel.
 * nColors      -   The number of elements in fillColor.
 * stage        -   The stage of the effect, changes from 0 to 1.
 * interpolate  -   The type of interpolate, as in IPL.
 *
 */


void velTrVFlipOver( IplImage *srcImage1, IplImage *srcImage2,
                     IplImage *dstImage, int nplates, int direction,
                     float maxZoom, int *fillColor, int nColors, float stage,
                     int interpolate );
/*
 * Flips the plates with srcImage1 drawn on one side of it and srcImage2 on
 * another over the vertical axis.
 *
 * srcImage1    -   The first source image 1 ( on stage = 0).
 * srcImage2    -   The first source image 2 ( on stage = 1).
 * dstImage     -   The destination image.
 * nplates      -   The number of plates to divide images into.
 * direction    -   The direction of flipping, one of the following:
 *                  VEL_FLIP_FROM_ORIGIN
 *                  VEL_FLIP_TO_ORIGIN
 *                  VEL_FLIP_FROM_MIDDLE
 *                  VEL_FLIP_TO_MIDDLE
 * maxZoom      -   The zoom of the width of the plates due to perspective
 *                  effects then stage = 0.5 . Varies from 1 to 2.
 * fillColor    -   The components of the fill color for each channel.
 * nColors      -   The number of elements in fillColor.
 * stage        -   The stage of the effect, changes from 0 to 1.
 * interpolate  -   The type of interpolate, as in IPL.
 *
 */

#ifdef __cplusplus
}; /* extern "C" */
#endif /* __cplusplus */


#endif /* __VELFLIP_H__ */

/* End of file. */
