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
// File   :  "ieffect.h".
// Author :  Roman Belenov.
// Modified: Yuri Nesterenko.
*/

// ieffect.h
//--------------------------------------------------------------------------;
//

// A custom interface to allow the user to adjust the effect level.

#ifndef __IVELSTRETCH__
#define __IVELSTRETCH__

#ifdef __cplusplus
extern "C" {
#endif

//
// IEffect's GUID
//
// {0B9DF4B2-BD73-11d1-AAE9-00A0C942CDF6}
DEFINE_GUID(IID_IVELStretch, 
0xb9df4b2, 0xbd73, 0x11d1, 0xaa, 0xe9, 0x0, 0xa0, 0xc9, 0x42, 0xcd, 0xf6);

//
// IEffect
//
DECLARE_INTERFACE_(IEffect, IUnknown) {
#if 0
    STDMETHOD(get_StartTime) (THIS_
                                  REFTIME *StartTime    /* [out] */
                                 ) PURE;

    STDMETHOD(put_StartTime) (THIS_
                                  REFTIME  StartTime    /* [in] */
                                 ) PURE;


    STDMETHOD(get_EndTime) (THIS_
                                  REFTIME *EndTime      /* [out] */
                                 ) PURE;

    STDMETHOD(put_EndTime) (THIS_
                                  REFTIME  EndTime      /* [in] */
                                 ) PURE;

    STDMETHOD(get_StartParam) (THIS_
                                  int    *m_type,         /* [out] */
                                  int    *m_direction
                                 ) PURE;

    STDMETHOD(put_StartParam) (THIS_
                                  int    m_type,          /* [in] */
                                  int    m_direction
                                 ) PURE;


#endif

    STDMETHOD(GetEffectParameters) (THIS_
                                  REFTIME *StartTime,
                                  REFTIME *EndTime,
                                  int     *m_type,
                                  int     *m_direction
                                 ) PURE;
                                
    STDMETHOD(SetEffectParameters) (THIS_
                                  REFTIME StartTime,
                                  REFTIME EndTime,
                                  int    m_type,
                                  int    m_direction
                                 ) PURE;

};


#ifdef __cplusplus
}
#endif

#endif // __IVELSTRETCH__
