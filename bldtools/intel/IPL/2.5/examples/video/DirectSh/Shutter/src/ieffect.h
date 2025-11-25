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

#ifndef __IVELSHUTTERS__
#define __IVELSHUTTERS__

#ifdef __cplusplus
extern "C" {
#endif


//
// IEffect's GUID
//
// {C2923615-9AFB-11d1-8975-00A0C9989B65}
DEFINE_GUID(IID_IVELShutters,
            0xc2923615, 0x9afb, 0x11d1, 0x89, 0x75, 0x0, 0xa0, 0xc9, 0x98, 0x9b, 0x65);


//
// IEffect
//
DECLARE_INTERFACE_(IEffect, IUnknown) {

    STDMETHOD(GetEffectParameters) (THIS_
                                    REFTIME *StartTime,
                                    REFTIME *EndTime,
                                    int     *m_type,
                                    int     *m_interpolate,
                                    int     *m_direction,
                                    int     *m_nbands
    ) PURE;

    STDMETHOD(SetEffectParameters) (THIS_
                                    REFTIME StartTime,
                                    REFTIME EndTime,
                                    int    m_type,
                                    int    m_interpolate,
                                    int    m_direction,
                                    int    m_nbands
    ) PURE;

};


#ifdef __cplusplus
}
#endif

#endif // __IVELSHUTTERS__

// End of file.
