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

/*  Purpose: Twirl video effect.                                              */
/*  Author : Roman Belenov.                                                   */

#ifndef __VELTWIRL_H__
#define __VELTWIRL_H__

#include <ipl.h>

#ifdef __cplusplus
    extern "C" {
#endif /* __cplusplus */

/* Rotates the cover with simultaneous compression */

void velTrTwirl( IplImage*     srcImageA,  /* Background image         */
                 IplImage*     srcImageB,  /* Foreground image         */
                 IplImage*     dstImage,   /* Destination image        */
                 float         coverage,   /* Fraction of coverage     */
                 int           nRevs,      /* Number of revolutions    */
                 int           interpolate,/* Type of interpolation    */
                 int           smooth      /* Whether to smooth edges  */
               );

#ifdef __cplusplus
    }; /* extern "C"  */
#endif /* __cplusplus */

#endif  /* __VELTWIRL_H__ */

/* End of file. */
