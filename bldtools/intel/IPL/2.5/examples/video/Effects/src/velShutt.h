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

/*
// File   : "velshutt.h".
// Author : Roman Belenov.
*/

#ifndef __VELSHUTT_H__
#define __VELSHUTT_H__


#include <ipl.h>


#ifdef __cplusplus
    extern "C" {
#endif /* __cplusplus */


/*
        Types of Shutter
*/

#define VEL_SHUTT_H_BANDS         0
#define VEL_SHUTT_V_BANDS         1
#define VEL_SHUTT_H_BANDS_TURN    2
#define VEL_SHUTT_V_BANDS_TURN    3
#define VEL_SHUTT_H_CRUSH         4
#define VEL_SHUTT_V_CRUSH         5
#define VEL_SHUTT_H_SHIFT         6
#define VEL_SHUTT_V_SHIFT         7
#define VEL_SHUTT_H_TURN          8
#define VEL_SHUTT_V_TURN          9
#define VEL_SHUTT_H_P_TURN        10
#define VEL_SHUTT_V_P_TURN        11
#define VEL_SHUTT_H_COUNTER_BANDS 12
#define VEL_SHUTT_V_COUNTER_BANDS 13

/*
        Direction of opening
*/

#define VEL_SHUTT_FROM_ORIGIN 0
#define VEL_SHUTT_TO_ORIGIN   1
#define VEL_SHUTT_TO_MIDDLE   2
#define VEL_SHUTT_FROM_MIDDLE 3


/*
  Transition between two images symulating the shutters.
*/
void
velTrShutter(
    IplImage*   srcImage1,      /* Background image       */
    IplImage*   srcImage2,      /* Covering image         */
    IplImage*   dstImage,       /* Destination image      */
    int         type,           /* Type of shutter        */
    int         nbands,         /* Number of bands        */
    float       coverage,       /* Fraction of coverage   */
    int         interpolate,    /* Type of interpolation  */
    int         direction       /* Direction of opening   */
);

#ifdef __cplusplus
    }; /* extern "C"  */
#endif /* __cplusplus */


#endif /* __VELSHUTT_H__ */


/* End of file. */
