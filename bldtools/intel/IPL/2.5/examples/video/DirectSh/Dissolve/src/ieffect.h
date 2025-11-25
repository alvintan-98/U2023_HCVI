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

// ieffect.h
//--------------------------------------------------------------------------;
//

// A custom interface to allow the user to adjust the effect level.

#ifndef __IEFFECT__
#define __IEFFECT__

#ifdef __cplusplus
extern "C" {
#endif

//
// IEffect's GUID
//
// {C11ACFA2-97DF-11d1-9099-00A0C942CCA7}
DEFINE_GUID(IID_IVELEffect, 
0xc11acfa2, 0x97df, 0x11d1, 0x90, 0x99, 0x0, 0xa0, 0xc9, 0x42, 0xcc, 0xa7);

//
// IEffect
//
DECLARE_INTERFACE_(IEffect, IUnknown) {

    STDMETHOD(GetEffectParameters) (THIS_
                  int *effectNum, REFTIME *StartTime, REFTIME *EndTime,
                  void *params
                  ) PURE;
                
    STDMETHOD(SetEffectParameters) (THIS_
                  int effectNum, REFTIME StartTime, REFTIME EndTime,
                  void *params
                  ) PURE;

};


#ifdef __cplusplus
}
#endif

#endif // __IEFFECT__
