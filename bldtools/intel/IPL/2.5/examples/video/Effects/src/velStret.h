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
// File   : "velstret.h".
// Author : Lev Nezhdanov.
*/

#ifndef __VELSTRET_H__
#define __VELSTRET_H__


#include "ipl.h"


#ifdef __cplusplus
    extern "C" {
#endif /* __cplusplus */


/* Type of transition */
#define VEL_PUSH         0
#define VEL_COVER        1
#define VEL_CONSTRICT    2

/* Direction of stretch */
#define VEL_FROM_LEFT    0
#define VEL_FROM_RIGHT   1
#define VEL_FROM_TOP     2
#define VEL_FROM_BOTTOM  3

void
velTrStretch(

    IplImage*   srcImageA,
    IplImage*   srcImageB,
    IplImage*   dstImage,
    int         type,
    int         direction,
    float       fraction

);


#ifdef __cplusplus
    }; /* extern "C" */
#endif /* __cplusplus */


#endif /* __VELSTRET_H__ */


/* End of file. */
