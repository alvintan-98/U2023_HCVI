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

// effect.h
//--------------------------------------------------------------------------;

#ifndef __VELVIDEOEFFECT__
#define __VELVIDEOEFFECT__

#define  EFFECT_NAME                   "VEL Flip"
#define  EFFECT_NAME_W                 L"VEL Flip"
#define  EFFECT_PPAGE_NAME             "VEL Flip Effect Property Page"
#define  EFFECT_PPAGE_NAME_W           L"VEL Flip Effect Property Page"
#define  EFFECT_CLSID                  CLSID_VELFlipVideoEffect
#define  EFFECT_PPAGE_CLSID            CLSID_VELFlipEffectPropertyPage

typedef struct
{
  int   nPlates;
  int   orientation;
  int   direction;
  int   color;
  float maxZoom;
}
velEffectParams;

extern velEffectParams params0;

// Class ID for CEffectFilter objects
//
// {DA9CDC10-B5B4-11d1-B7B0-00A0C9904580}
DEFINE_GUID(EFFECT_CLSID, 
0xda9cdc10, 0xb5b4, 0x11d1, 0xb7, 0xb0, 0x0, 0xa0, 0xc9, 0x90, 0x45, 0x80);

// Property Page
//
// {DA9CDC11-B5B4-11d1-B7B0-00A0C9904580}
DEFINE_GUID(EFFECT_PPAGE_CLSID, 
0xda9cdc11, 0xb5b4, 0x11d1, 0xb7, 0xb0, 0x0, 0xa0, 0xc9, 0x90, 0x45, 0x80);

// below stuff is implementation-only....
#ifdef _EFFECT_IMPLEMENTATION_

#include "vmbase.h"
#include "ieffect.h"

const int MAXINPUTS = 2;
const int NEFFECTS = 4;

class CEffectFilter : public CBaseVideoMixer,
          public ISpecifyPropertyPages,
          public IEffect,
          public CPersistStream
{
/* Nested interfaces */

public:

    CEffectFilter(LPUNKNOWN, HRESULT *);
    ~CEffectFilter();

    // override this to say what interfaces we support and where
    STDMETHODIMP NonDelegatingQueryInterface(REFIID, void **);

    DECLARE_IUNKNOWN;


    // this goes in the factory template table to create new instances
    static CUnknown * WINAPI CreateInstance(LPUNKNOWN, HRESULT *);

    HRESULT WriteToStream(IStream *pStream);
    HRESULT ReadFromStream(IStream *pStream);
    int SizeMax();

    // ISpecifyPropertyPages
    STDMETHODIMP GetPages(CAUUID *pPages);

    // Override CPersist stream method
    STDMETHODIMP GetClassID(CLSID *pClsid);

protected:

    HRESULT ActuallyDoEffect(BITMAPINFOHEADER *lpbi, double effectTimePercent,
                             BYTE *pIn1, BYTE *pIn2, BYTE *pOut);

    HRESULT MixSamples(IMediaSample *pMediaSampleOut);
    HRESULT CanMixType(const CMediaType *pmt);

    HRESULT SetMediaType(int iPin, const CMediaType *pmt);

private:

    CRefTime    m_streamOffsets[2];
    CRefTime    m_streamLengths[2];
    CRefTime    m_effectStartTime;
    CRefTime    m_effectTime;
    CRefTime    m_movieLength;

    velEffectParams m_params;

public:
    //
    // --- IEffect ---
    //

    STDMETHOD(SetEffectParameters) (
        int effectNum, REFTIME startTime, REFTIME endTime,
        void *params);

    STDMETHOD(GetEffectParameters) (
        int *effectNum, REFTIME *startTime, REFTIME *endTime,
        void *params);

};
#endif // _Effect_H_ implementation only....

#endif /* __VELVIDEOEFFECT__ */
