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

#ifndef __VLINROI_H__
#define __VLINROI_H__


#include <ipl.h>


#ifdef __cplusplus
    extern "C" {
#endif /* __cplusplus */

/*
	Computes the intersection of two ROIs.

	The return value is 0 if dst is zero-area ROI. 1 otherwise.
    The src1 may be equal to NULL.
    The src2 may coincide with dst.
*/
int _velIntersectROI( IplROI* src1, IplROI* src2, IplROI* dst);

#ifdef __cplusplus
    }; /* extern "C"  */
#endif /* __cplusplus */


#endif /* __VELSHUTT_H__ */


/* End of file. */
