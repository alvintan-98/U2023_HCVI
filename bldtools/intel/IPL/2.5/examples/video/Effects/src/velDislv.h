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

/*********************************************************************\
*            Purpose : Dissolve effect interface.                     *
*            Author  : Vadim Pisarevsky.                              *
\*********************************************************************/

#ifndef __VELDISLV_H__
#define __VELDISLV_H__

#include "ipl.h"

#ifdef __cplusplus
    extern "C" {
#endif /* __cplusplus */

/* Dissolve type constants */
#define VEL_DISSOLVE_ADD     0
#define VEL_DISSOLVE_CROSS   1
#define VEL_DISSOLVE_DITHER  2
#define VEL_DISSOLVE_NON_ADD 3

/* VEL Dissolve transition function */
void velTrDissolve( IplImage *srcA, IplImage *srcB,
                  IplImage *dst, float fraction, int dissolveType);
/*
    velTrDissolve calculates dissolve transition stage.
    Finish image fades into start image by one of the several
    different methods.

    srcA         - Start source image
    srcB         - Finish source image
    dst          - Resultant image
    fraction     - Float fraction of transition completion.
                   It is between 0.f and 1.f
    dissolveType - Kind of the dissolve:
                       VEL_DISSOLVE_ADD     - additive dissolve
                       VEL_DISSOLVE_CROSS   - cross dissolve
                       VEL_DISSOLVE_DITHER  - dither dissolve
                       VEL_DISSOLVE_NON_ADD - non-additive dissolve
*/

#ifdef __cplusplus
    }
#endif /* __cplusplus */

#endif /* __VELDISLV_H__ */

/* End of file. */
