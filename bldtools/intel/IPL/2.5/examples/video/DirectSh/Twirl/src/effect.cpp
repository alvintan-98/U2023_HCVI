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
// File   : "effect.cpp".
// Author : Roman Belenov.
*/

// effect.cpp
//--------------------------------------------------------------------------;
//
// Base class for VEL Twirl  filter
//

#include <streams.h>
#include <initguid.h>
#include <mmsystem.h>
#include <vfw.h>
#include <olectl.h>
#include <stdlib.h>

#include "ipl.h"
#include "vel.h"

#include "ieffect.h"

#define _EFFECT_IMPLEMENTATION_
#include "effect.h"
#include "effprop.h"

// setup data

const AMOVIESETUP_MEDIATYPE
sudPinTypes =   { &MEDIATYPE_Video                // clsMajorType
                  , &MEDIASUBTYPE_NULL }  ;       // clsMinorType

const AMOVIESETUP_PIN
psudPins[] = {
      { L"Input"            // strName
        , FALSE               // bRendered
        , FALSE               // bOutput
        , FALSE               // bZero
        , FALSE               // bMany
        , &CLSID_NULL         // clsConnectsToFilter
        , L"Output"           // strConnectsToPin
        , 1                   // nTypes
        , &sudPinTypes }      // lpTypes

    , { L"Input"            // strName
        , FALSE               // bRendered
        , FALSE               // bOutput
        , FALSE               // bZero
        , FALSE               // bMany
        , &CLSID_NULL         // clsConnectsToFilter
        , L"Output"           // strConnectsToPin
        , 1                   // nTypes
        , &sudPinTypes }      // lpTypes

    , { L"Output"           // strName
        , FALSE               // bRendered
        , TRUE                // bOutput
        , FALSE               // bZero
        , FALSE               // bMany
        , &CLSID_NULL         // clsConnectsToFilter
        , L"Input"            // strConnectsToPin
        , 1                   // nTypes
        , &sudPinTypes } };   // lpTypes


const AMOVIESETUP_FILTER
sudEffect = { &CLSID_VELTwirl           // clsID
              , L"VEL Twirl"             // strName
              , MERIT_DO_NOT_USE                // dwMerit
              , 3                               // nPins
              , psudPins };                     // lpPin


// list of class ids and creator functions for class factory
CFactoryTemplate g_Templates[] = {
    { L"VEL Twirl"
      , &CLSID_VELTwirl
      , CEffectFilter::CreateInstance
      , NULL
      , &sudEffect }
    ,
    { L"VEL Twirl Page"
      , &CLSID_VELTwirlPropertyPage
      , CEffectProperties::CreateInstance }
};

int g_cTemplates = sizeof(g_Templates) / sizeof(g_Templates[0]);


// this goes in the factory template table to create new instances
CUnknown *CEffectFilter::CreateInstance(LPUNKNOWN pUnk, HRESULT * phr)
{
    return new CEffectFilter(pUnk, phr);
}


/* Implements the CEffectFilter class */

CEffectFilter::CEffectFilter(LPUNKNOWN pUnk, HRESULT *phr)
    : CBaseVideoMixer(NAME("VEL Shutters"), pUnk,
                      CLSID_VELTwirl, phr, MAXINPUTS),
      CPersistStream(pUnk, phr)
{
    m_interpolate=0;
    m_nrevs=10;
    m_smooth=0;

    char sz[60];
    GetProfileStringA("Quartz", "EffectStart", "2.0", sz, 60);
    m_effectStartTime = COARefTime(atof(sz));

    GetProfileStringA("Quartz", "EffectLength", "5.0", sz, 60);
    m_effectTime = COARefTime(atof(sz));

    m_streamOffsets[0] = 0;
    m_streamOffsets[1] = 0;
    m_streamLengths[0] = CRefTime(100000000L);
    m_streamLengths[1] = CRefTime(100000000L);

    m_apOffsets = m_streamOffsets;
    m_apLengths = m_streamLengths;

    m_bUsingClock = TRUE;

    // BIG hack: should be getting this period from one of the input streams,
    // or a dialog box, or something....
    m_iClockPeriod = 1000 / 15;
}

CEffectFilter::~CEffectFilter()
{
    // get the critsec to ensure that all threads have exited
    CAutoLock lock(&m_csFilter);
}

STDMETHODIMP CEffectFilter::NonDelegatingQueryInterface(REFIID riid, void **ppv)
{
    CheckPointer(ppv,E_POINTER);

    if (riid == IID_ISpecifyPropertyPages) {
        return GetInterface((ISpecifyPropertyPages *) this, ppv);
    }
    else if (riid == IID_IVELTwirl) {
        return GetInterface((IEffect *) this, ppv);
    } else if (riid == IID_IPersistStream) {
        return GetInterface((IPersistStream *) this, ppv);
    }
    else {
        return CBaseVideoMixer::NonDelegatingQueryInterface(riid, ppv);
    }
}


HRESULT CEffectFilter::CanMixType(const CMediaType *pmt)
{
    // Firstly, can we mix this video type? We reject everything but
    // non-compressed, fixed size samples.
    if (!IsEqualGUID(*pmt->Type(), MEDIATYPE_Video))
        return VFW_E_INVALIDMEDIATYPE;

    if ((*pmt->FormatType() != FORMAT_VideoInfo) || !pmt->IsFixedSize())
        return E_FAIL;

    if (pmt->FormatLength() < SIZE_VIDEOHEADER) return E_FAIL;

    VIDEOINFO *pvi = (VIDEOINFO *) pmt->Format();

    if (pvi == NULL) return E_FAIL;

    if (pvi->bmiHeader.biCompression != BI_RGB &&
        pvi->bmiHeader.biCompression != BI_BITFIELDS)
        return E_INVALIDARG;
    if(pvi->bmiHeader.biBitCount < 24 )
        return E_INVALIDARG;
    return S_OK;
}


IplImage* IplFromBMP(BITMAPINFOHEADER *hBmp)
{
    int nChannels = hBmp->biBitCount == 1 ? 1 : hBmp->biBitCount/8;
    int depth     = hBmp->biBitCount == 1 ? IPL_DEPTH_1U : IPL_DEPTH_8U;

    IplImage *img=iplCreateImageHeader(nChannels,          // number of channels
                                       0,                  // # of alpha channel, 0-absent
                                       depth,              // bit depth of channel
                                       "RGB",              // color model
                                       "BGR",              // channel sequence
                                       IPL_DATA_ORDER_PIXEL,// data ordering (by pixels or by channels)
                                       IPL_ORIGIN_BL,      // bitmap origin (_BL - bottom left)
                                       IPL_ALIGN_DWORD,    // scan lines alignment
                                       hBmp->biWidth,      // width in pixels
                                       hBmp->biHeight,     // height and
                                       0,                  // ROI, 0 - entire image
                                       0,                  // MASK ROI, 0 - entire image
                                       0,                  // image ID - reserved
                                       0);                 // tile info.

    return img;
}


HRESULT CEffectFilter::ActuallyDoEffect(
    BITMAPINFOHEADER *lpbi, double effTmPercent,
    BYTE *pIn1, BYTE *pIn2, BYTE *pOut)
{

    IplImage *imgIn1=IplFromBMP(lpbi);
    imgIn1->imageData=imgIn1->imageDataOrigin = (char*)(pIn1);

    IplImage *imgIn2=IplFromBMP(lpbi);
    imgIn2->imageData=imgIn2->imageDataOrigin = (char*)(pIn2);

    IplImage *imgOut=IplFromBMP(lpbi);
    imgOut->imageData=imgOut->imageDataOrigin = (char*)(pOut);

    velTrTwirl(imgIn1,imgIn2,imgOut,
               (float)effTmPercent,m_nrevs,m_interpolate,m_smooth);
    return NOERROR;
}


HRESULT CEffectFilter::MixSamples(IMediaSample *pOutSample)
{
    HRESULT hr = NOERROR;
    double effTmPercent;

    BYTE *pDataOut;

    IMediaSample *pTSample = NULL;

    // Check to see if it is time to do the sample

    if(m_apInput[0]->SampleReady()) {
        pTSample = (IMediaSample *) m_apInput[0]->GetHeadSample();
    }
    else if(m_apInput[1]->SampleReady()) {
        pTSample = (IMediaSample *) m_apInput[1]->GetHeadSample();
    }
    else {
        return E_FAIL;
    }

    CRefTime tStart, tStop;
    pTSample->GetTime((REFERENCE_TIME *) &tStart, (REFERENCE_TIME *) &tStop);

    pOutSample->GetPointer(&pDataOut);
    ASSERT( pDataOut != NULL );

    int size = pOutSample->GetSize();

    effTmPercent=0;

    if( tStart < m_effectStartTime ) {
        if( m_apInput[0]->SampleReady() ) {

            IMediaSample *pSample = NULL;
            pSample = (IMediaSample *) m_apInput[0]->GetHeadSample();

            BYTE *pSrc;
            pSample->GetPointer(&pSrc);
            ASSERT( pSrc != NULL );
            CopyMemory(pDataOut, pSrc, size);
        }
        else {
            return E_FAIL;
        }
    }
    else if (tStart >= m_effectStartTime &&
             tStop <= (m_effectStartTime + m_effectTime)) {
        if( m_apInput[1]->SampleReady() ) {

            IMediaSample *pSample2 = NULL;
            pSample2 = (IMediaSample *) m_apInput[1]->GetHeadSample();

            BYTE *pSrc2;
            pSample2->GetPointer(&pSrc2);
            if( pSrc2 == NULL ) {
                return E_FAIL;
            }

            BITMAPINFOHEADER *pbmi = HEADER(m_pOutput->CurrentMediaType().Format());

            effTmPercent =
                ( tStart.Millisecs()-m_effectStartTime.Millisecs() )/
                (double)( m_effectTime.Millisecs() );
            if ( effTmPercent < 0. ) effTmPercent = 0.;
            if ( effTmPercent > 1. ) effTmPercent = 1.;

            if( m_apInput[0]->SampleReady() ) {

                IMediaSample *pSample1 = NULL;
                pSample1 = (IMediaSample *) m_apInput[0]->GetHeadSample();

                BYTE *pSrc1;
                pSample1->GetPointer(&pSrc1);

                hr = ActuallyDoEffect(pbmi, effTmPercent, pSrc1, pSrc2, pDataOut);
            }
            else {
                CopyMemory(pDataOut, pSrc2, size);
            }

        }
        else {
            return E_FAIL;
        }
    }
    else {      // tStart > m_effectStartTime + m_effectTime 
        if( m_apInput[1]->SampleReady() ) {

            IMediaSample *pSample = NULL;
            pSample = (IMediaSample *) m_apInput[1]->GetHeadSample();

            BYTE *pSrc;
            pSample->GetPointer(&pSrc);
            ASSERT( pSrc != NULL );

            CopyMemory(pDataOut, pSrc, size);
        }
        else {
            return E_FAIL;
        }

    }
    return hr;
}


HRESULT CEffectFilter::SetMediaType(int iPin, const CMediaType *pmt)
{
    HRESULT hr = CBaseVideoMixer::SetMediaType(iPin, pmt);
    if (iPin == m_iInputPinCount) {
        CAutoLock l(&m_csFilter);
        DisplayType("SetMediaType (output) ", pmt);
    }
    return hr;
}


//
// --- IEffect ---
//

STDMETHODIMP CEffectFilter::GetEffectParameters(
    REFTIME *startTime, REFTIME *lengthTime,
    int *interpolate, int *nrevs, int *smooth)
{
    if (startTime)
        *startTime = COARefTime(m_effectStartTime);

    if (lengthTime)
        *lengthTime = COARefTime(m_effectTime);

    *interpolate=m_interpolate;
    *nrevs=m_nrevs;
    *smooth=m_smooth;

    return NOERROR;
}


STDMETHODIMP CEffectFilter::SetEffectParameters(
    REFTIME startTime, REFTIME lengthTime,
    int interpolate, int nrevs, int smooth)
{
    m_effectStartTime = COARefTime(startTime);
    m_effectTime = COARefTime(lengthTime);

    m_interpolate=interpolate;
    m_nrevs=nrevs;
    m_smooth=smooth;

    SetDirty(TRUE);

    return NOERROR;
}


#if 0
// !!! are we going to add something like this back again?
//
// GetEffectName
//
STDMETHODIMP CEffectFilter::get_EffectName(LPOLESTR *EffectName)
{
    if (EffectName) {
        const WCHAR szTitle[] = L"VEL Twirl";

        *EffectName = (LPOLESTR) CoTaskMemAlloc(sizeof(szTitle));

        if (!*EffectName) return E_OUTOFMEMORY;

        memcpy(*EffectName, &szTitle, sizeof(szTitle));
    }
    return NOERROR;
}
#endif


//
// --- IPersistStream stuff
//

#define WRITEOUT(var)  hr = pStream->Write(&var, sizeof(var), NULL); \
if (FAILED(hr)) return hr;

#define READIN(var)    hr = pStream->Read(&var, sizeof(var), NULL); \
if (FAILED(hr)) return hr;

STDMETHODIMP CEffectFilter::GetClassID(CLSID *pClsid)
{
    *pClsid = CLSID_VELTwirl;
    return NOERROR;
}

int CEffectFilter::SizeMax()
{
    return
        sizeof(m_effectStartTime)
        + sizeof(m_effectTime)
        + sizeof(m_interpolate)
        + sizeof(m_nrevs)
        + sizeof(m_smooth);
}

HRESULT CEffectFilter::WriteToStream(IStream *pStream)
{
    HRESULT hr;
    WRITEOUT(m_effectStartTime);
    WRITEOUT(m_effectTime);
    WRITEOUT(m_interpolate);
    WRITEOUT(m_nrevs);
    WRITEOUT(m_smooth);

    return NOERROR;
}


HRESULT CEffectFilter::ReadFromStream(IStream *pStream)
{
    HRESULT hr;
    READIN(m_effectStartTime);
    READIN(m_effectTime);
    READIN(m_interpolate);
    READIN(m_nrevs);
    READIN(m_smooth);
    return NOERROR;
}


//
// --- ISpecifyPropertyPages ---
//

//
// GetPages
//
// Returns the clsid's of the property pages we support
HRESULT CEffectFilter::GetPages(CAUUID *pcauuid)
{
    GUID *pguid;

    pcauuid->cElems = 1;
    pcauuid->pElems = pguid = (GUID *) CoTaskMemAlloc(sizeof(GUID) * pcauuid->cElems);

    if (pcauuid->pElems == NULL)
        return E_OUTOFMEMORY;

    *pguid = CLSID_VELTwirlPropertyPage;

    return NOERROR;
}

/***************************** Public Routine *****************************\
    * exported entry points for registration and
    * unregistration (in this case they only call
    * through to default implmentations).
    \**************************************************************************/
STDAPI DllRegisterServer()
{
    return AMovieDllRegisterServer2( TRUE );
}


STDAPI DllUnregisterServer()
{
    return AMovieDllRegisterServer2( FALSE );
}

/* End of file. */
