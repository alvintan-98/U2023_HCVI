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
  // File   : "ieffect.h".
  // Author : Roman Belenov.
*/

// ieffect.h
//--------------------------------------------------------------------------;
//

// A custom interface to allow the user to adjust the effect level.

#ifndef __IEFFECT_H__
#define __IEFFECT_H__

#ifdef __cplusplus
extern "C" {
#endif


  //
  // IEffect's GUID
  //
  // {C6FC38F2-B51E-11d1-89A0-00A0C9989B65}
  DEFINE_GUID(IID_IVELTwirl,
              0xc6fc38f2, 0xb51e, 0x11d1, 0x89, 0xa0, 0x0, 0xa0, 0xc9, 0x98, 0x9b, 0x65);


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
                               int    *m_interpolate,
                               int    *m_nrevs,
                               int    *m_smooth
                               ) PURE;

    STDMETHOD(put_StartParam) (THIS_
                               int    m_interpolate,
                               int    m_nrevs,
                               int    m_smooth
                               ) PURE;


#endif

    STDMETHOD(GetEffectParameters) (THIS_
                                    REFTIME *StartTime,
                                    REFTIME *EndTime,
                                    int     *m_interpolate,
                                    int     *m_nrevs,
                                    int     *m_smooth
                                    ) PURE;

    STDMETHOD(SetEffectParameters) (THIS_
                                    REFTIME StartTime,
                                    REFTIME EndTime,
                                    int    m_interpolate,
                                    int    m_nrevs,
                                    int    m_smooth
                                    ) PURE;

  };


#ifdef __cplusplus
}
#endif

#endif // __IEFFECT_H__
