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
// File:   "_vlTrans.h".
// Author: Roman Belenov.
*/

#ifndef ___VLTRANS_H__
#define ___VLTRANS_H__

/*
The function _velLinearTranslate calculates there will be the image
of point src, if the interval src_start..src_end is translated into
dst_start..dst_end assuming that the transformation is linear.
*/

#ifdef __cplusplus
    extern "C" {
#endif /* __cplusplus */

double _velLinearTranslate ( double src , double src_start , double src_end ,
                         double dst_start , double dst_end );

#ifdef __cplusplus
    }; /* extern "C" */
#endif /* __cplusplus */

#endif /* ___VLTRANS_H__ */

/* End of file. */
