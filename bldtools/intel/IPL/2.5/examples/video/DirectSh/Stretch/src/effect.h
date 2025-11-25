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
// File   :  "effect.h".
// Author :  Roman Belenov.
// Modified: Yuri Nesterenko.
*/

// effect.h
//--------------------------------------------------------------------------;

#ifndef __VELSTRETCH__
#define __VELSTRETCH__

// Class ID for CEffectFilter objects
//
// {0B9DF4B0-BD73-11d1-AAE9-00A0C942CDF6}
DEFINE_GUID(CLSID_VELStretch, 
0xb9df4b0, 0xbd73, 0x11d1, 0xaa, 0xe9, 0x0, 0xa0, 0xc9, 0x42, 0xcd, 0xf6);

// Property Page
//
// {0B9DF4B1-BD73-11d1-AAE9-00A0C942CDF6}
DEFINE_GUID(CLSID_VELStretchPropertyPage, 
0xb9df4b1, 0xbd73, 0x11d1, 0xaa, 0xe9, 0x0, 0xa0, 0xc9, 0x42, 0xcd, 0xf6);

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
    int         m_direction;

    CRefTime    m_streamOffsets[2];
    CRefTime    m_streamLengths[2];
    CRefTime    m_effectStartTime;
    CRefTime    m_effectTime;
//    CRefTime    m_movieLength;

public:
    //
    // --- IEffect ---
    //

    STDMETHOD(SetEffectParameters) (
            REFTIME startTime, REFTIME endTime,
            int type,int direction);

    STDMETHOD(GetEffectParameters) (
            REFTIME *startTime, REFTIME *endTime,
            int *type,int *direction);

};
#endif // _Effect_H_ implementation only....

#endif /* __VELSTRETCH__ */
