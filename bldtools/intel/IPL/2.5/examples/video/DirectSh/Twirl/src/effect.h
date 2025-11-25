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
  // File   : "effect.h".
  // Author : Roman Belenov.
*/

// effect.h
//--------------------------------------------------------------------------;

#ifndef __EFFECT_H__
#define __EFFECT_H__

// Class ID for CEffectFilter objects
//
// {C6FC38F0-B51E-11d1-89A0-00A0C9989B65}
DEFINE_GUID(CLSID_VELTwirl,
            0xc6fc38f0, 0xb51e, 0x11d1, 0x89, 0xa0,
            0x0, 0xa0, 0xc9, 0x98, 0x9b, 0x65);

// Property Page
//
// {C6FC38F1-B51E-11d1-89A0-00A0C9989B65}
DEFINE_GUID(CLSID_VELTwirlPropertyPage,
            0xc6fc38f1, 0xb51e, 0x11d1, 0x89, 0xa0,
            0x0, 0xa0, 0xc9, 0x98, 0x9b, 0x65);

// below stuff is implementation-only....
#ifdef _EFFECT_IMPLEMENTATION_

#include "vmbase.h"

const int MAXINPUTS = 2;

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

    int         m_interpolate;
    int         m_nrevs;
    int         m_smooth;

    CRefTime    m_streamOffsets[2];
    CRefTime    m_streamLengths[2];
    CRefTime    m_effectStartTime;
    CRefTime    m_effectTime;
    CRefTime    m_movieLength;

public:
    //
    // --- IEffect ---
    //

    STDMETHOD(SetEffectParameters) (
        REFTIME startTime, REFTIME lengthTime,
        int interpolate, int nrevs, int smooth);

    STDMETHOD(GetEffectParameters) (
        REFTIME *startTime, REFTIME *lengthTime,
        int *interpolate, int *nrevs, int *smooth);

};
#endif // _Effect_H_ implementation only....

#endif /* __EFFECT_H__ */
