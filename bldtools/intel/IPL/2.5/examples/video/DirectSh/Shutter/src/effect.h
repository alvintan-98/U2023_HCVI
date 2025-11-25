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

#ifndef __VELSHUTTERS__
#define __VELSHUTTERS__

// Class ID for CEffectFilter objects
//
// {C2923613-9AFB-11d1-8975-00A0C9989B65}
DEFINE_GUID(CLSID_VELShutters,
            0xc2923613, 0x9afb, 0x11d1, 0x89, 0x75, 0x0, 0xa0, 0xc9, 0x98, 0x9b, 0x65);

// Property Page
//
// {C2923614-9AFB-11d1-8975-00A0C9989B65}
DEFINE_GUID(CLSID_VELShuttersPropertyPage,
            0xc2923614, 0x9afb, 0x11d1, 0x89, 0x75, 0x0, 0xa0, 0xc9, 0x98, 0x9b, 0x65);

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

    int         m_type;
    int         m_interpolate;
    int         m_direction;
    int         m_nbands;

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
        REFTIME startTime, REFTIME endTime,
        int type, int interpolate,
        int direction, int nbands);

    STDMETHOD(GetEffectParameters) (
        REFTIME *startTime, REFTIME *endTime,
        int *type, int *interpolate,
        int *direction, int *nbands);

};
#endif // _Effect_H_ implementation only....

#endif /* __VELSHUTTERS__ */
