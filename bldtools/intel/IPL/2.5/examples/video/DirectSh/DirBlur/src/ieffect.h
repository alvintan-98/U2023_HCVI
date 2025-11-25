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

//--------------------------------------------------------------------------
// A custom interface to allow the user to perform image special effects

#ifndef __IEFFECT__
#define __IEFFECT__

#include "ipl.h"
#include "vel.h"

#ifdef __cplusplus
extern "C" {
#endif

// {09D64F46-B431-11d1-85BF-00A0C942CCA7}
DEFINE_GUID(IID_IIPEffect,
0x9d64f46, 0xb431, 0x11d1, 0x85, 0xbf, 0x0, 0xa0, 0xc9, 0x42, 0xcc, 0xa7);

DECLARE_INTERFACE_(IIPEffect, IUnknown)
{
    STDMETHOD(get_IPEffect) (THIS_
                int *effectNum,         // The current effect
                REFTIME *StartTime,     // Start time of effect
                REFTIME *Length,        // length of effect
                velBlurParams *params   // VEL effect parameters
             ) PURE;

    STDMETHOD(put_IPEffect) (THIS_
                int effectNum,          // Change to this effect
                REFTIME StartTime,      // Start time of effect
                REFTIME Length,         // Length of effect
                velBlurParams *params   // VEL effect parameters
             ) PURE;
};

#ifdef __cplusplus
}
#endif

#endif // __IEFFECT__

/* End of file. */
