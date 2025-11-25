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


#include <windows.h>
#include <streams.h>
#include <initguid.h>

#if (1100 > _MSC_VER)
#include <olectlid.h>
#else
#include <olectl.h>
#endif

#include "veluids.h"
#include "ieffect.h"
#include "velprop.h"
#include "velxeff.h"
#include "resource.h"

// Setup information

const AMOVIESETUP_MEDIATYPE sudPinTypes =
{
    &MEDIATYPE_Video,       // Major type
    &MEDIASUBTYPE_NULL      // Minor type
};

const AMOVIESETUP_PIN sudpPins[] =
{
    { L"Input",             // Pins string name
      FALSE,                // Is it rendered
      FALSE,                // Is it an output
      FALSE,                // Are we allowed none
      FALSE,                // And allowed many
      &CLSID_NULL,          // Connects to filter
      NULL,                 // Connects to pin
      1,                    // Number of types
      &sudPinTypes          // Pin information
    },
    { L"Output",            // Pins string name
      FALSE,                // Is it rendered
      TRUE,                 // Is it an output
      FALSE,                // Are we allowed none
      FALSE,                // And allowed many
      &CLSID_NULL,          // Connects to filter
      NULL,                 // Connects to pin
      1,                    // Number of types
      &sudPinTypes          // Pin information
    }
};

const AMOVIESETUP_FILTER sudVELXEff =
{
    &CLSID_VELXEff,               // Filter CLSID
    L"VEL Direct Blur Effects",   // String name (this name you see in GraphEdit)
    MERIT_DO_NOT_USE,             // Filter merit
    2,                            // Number of pins
    sudpPins                      // Pin information
};


// List of class IDs and creator functions for the class factory. This
// provides the link between the OLE entry point in the DLL and an object
// being created. The class factory will call the static CreateInstance

CFactoryTemplate g_Templates[] = {
    { L"VEL Direct Blur Effect"
    , &CLSID_VELXEff
    , CVELXEff::CreateInstance
    , NULL
    , &sudVELXEff }
  ,
    { L"VEL Direct Blur Special Effect"
    , &CLSID_VELXEffPropertyPage
    , CVELXEffProperties::CreateInstance }
};
int g_cTemplates = sizeof(g_Templates) / sizeof(g_Templates[0]);


//
// Constructor
//
CVELXEff::CVELXEff(TCHAR *tszName, LPUNKNOWN punk, HRESULT *phr) :
    CTransformFilter(tszName, punk, CLSID_VELXEff),
    m_effect(IDC_APERTURE),
    m_lBufferRequest(1),
    CPersistStream(punk, phr)
{
char sz[60];

    GetProfileStringA("Quartz", "EffectStart", "2.0", sz, 60);
    m_effectStartTime = COARefTime(atof(sz));
    GetProfileStringA("Quartz", "EffectLength", "5.0", sz, 60);
    m_effectTime = COARefTime(atof(sz));

    m_params.aperture     = 16;
    m_params.angle        = 180;
    m_params.displacement = .5;

} // (Constructor)


//
// CreateInstance
//
// Provide the way for COM to create a VELXEff object
//
CUnknown *CVELXEff::CreateInstance(LPUNKNOWN punk, HRESULT *phr)
{
CVELXEff *pNewObject = new CVELXEff(NAME("VEL Image Effects"), punk, phr);
    if (pNewObject == NULL) {
        *phr = E_OUTOFMEMORY;
    }
    return pNewObject;

} // CreateInstance


//
// NonDelegatingQueryInterface
//
// Reveals IIPEffect and ISpecifyPropertyPages
//
STDMETHODIMP CVELXEff::NonDelegatingQueryInterface(REFIID riid, void **ppv)
{
    CheckPointer(ppv,E_POINTER);

    if (riid == IID_IIPEffect) {
        return GetInterface((IIPEffect *) this, ppv);
    } else if (riid == IID_ISpecifyPropertyPages) {
        return GetInterface((ISpecifyPropertyPages *) this, ppv);
    } else {
        return CTransformFilter::NonDelegatingQueryInterface(riid, ppv);
    }

} // NonDelegatingQueryInterface


//
// Transform
//
HRESULT CVELXEff::Transform(IMediaSample *pIn, IMediaSample *pOut)
{
double effTmPercent;

    // Copy the properties across

HRESULT hr = Copy(pIn, pOut);
    if (FAILED(hr)) {
        return hr;
    }

    // Check to see if it is time to do the sample

CRefTime tStart, tStop ;
    pIn->GetTime((REFERENCE_TIME *) &tStart, (REFERENCE_TIME *) &tStop);

    effTmPercent=0;
    if (tStart >= m_effectStartTime) {
        if (tStop <= (m_effectStartTime + m_effectTime)) {

BYTE *pSrcBuffer;
            pIn->GetPointer(&pSrcBuffer);
            ASSERT(pSrcBuffer != NULL);

BYTE *pDstBuffer;
            pOut->GetPointer(&pDstBuffer);
            ASSERT(pDstBuffer != NULL);

BITMAPINFOHEADER *pbmi = HEADER(m_pOutput->CurrentMediaType().Format());

            effTmPercent=
                (tStart.Millisecs()-m_effectStartTime.Millisecs())*1000./
                m_effectTime.Millisecs();

            return VELTransform(pbmi, effTmPercent/1000., pSrcBuffer, pDstBuffer);
        }
    }
    return NOERROR;

} // Transform


//
// Copy
//
// Make destination times an identical copy of source times
//
HRESULT CVELXEff::Copy(IMediaSample *pSource, IMediaSample *pDest) const
{
    // Copy the sample data

BYTE *pSourceBuffer, *pDestBuffer;

long lSourceSize = pSource->GetActualDataLength();
long lDestSize   = pDest->GetSize();

    ASSERT(lDestSize >= lSourceSize);

    pSource->GetPointer(&pSourceBuffer);
    pDest->GetPointer(&pDestBuffer);

    CopyMemory( (PVOID) pDestBuffer,(PVOID) pSourceBuffer,lSourceSize);

    // Copy the sample times

REFERENCE_TIME TimeStart, TimeEnd;
    if (NOERROR == pSource->GetTime(&TimeStart, &TimeEnd)) {
        pDest->SetTime(&TimeStart, &TimeEnd);
    }

    LONGLONG MediaStart, MediaEnd;
    if (pSource->GetMediaTime(&MediaStart,&MediaEnd) == NOERROR) {
        pDest->SetMediaTime(&MediaStart,&MediaEnd);
    }

    // Copy the Sync point property

HRESULT hr = pSource->IsSyncPoint();
    if (hr == S_OK) {
        pDest->SetSyncPoint(TRUE);
    }
    else if (hr == S_FALSE) {
        pDest->SetSyncPoint(FALSE);
    }
    else {  // an unexpected error has occured...
        return E_UNEXPECTED;
    }

    // Copy the media type

AM_MEDIA_TYPE *pMediaType;
    pSource->GetMediaType(&pMediaType);
    pDest->SetMediaType(pMediaType);
    DeleteMediaType(pMediaType);

    // Copy the preroll property

    hr = pSource->IsPreroll();
    if (hr == S_OK) {
        pDest->SetPreroll(TRUE);
    }
    else if (hr == S_FALSE) {
        pDest->SetPreroll(FALSE);
    }
    else {  // an unexpected error has occured...
        return E_UNEXPECTED;
    }

    // Copy the discontinuity property

    hr = pSource->IsDiscontinuity();
    if (hr == S_OK) {
    pDest->SetDiscontinuity(TRUE);
    }
    else if (hr == S_FALSE) {
        pDest->SetDiscontinuity(FALSE);
    }
    else {  // an unexpected error has occured...
        return E_UNEXPECTED;
    }

    // Copy the actual data length

long lDataLength = pSource->GetActualDataLength();
    pDest->SetActualDataLength(lDataLength);

    return NOERROR;

} // Copy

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

//
// VELTransform - VEL effect
//
HRESULT CVELXEff::VELTransform(BITMAPINFOHEADER *pbmi, 
                               double effTmPercent, BYTE *pIn, BYTE *pOut)

{
IplImage *imgSrc=IplFromBMP(pbmi);
    imgSrc->imageData=imgSrc->imageDataOrigin = (char*)(pIn);

IplImage *imgDst=IplFromBMP(pbmi);
    imgDst->imageData=imgDst->imageDataOrigin = (char*)(pOut);

velBlurParams par;          // Parameters for this effect
int w,h;

    // Parameters for this effect
    par.aperture=m_params.aperture;
    par.angle=(int)(m_params.angle*effTmPercent);
    par.displacement=m_params.displacement;

    // Assign ROI for IplImage
    w = imgSrc->width;
    h = imgSrc->height;

    imgSrc->roi=iplCreateROI(0,w/4,h/4,w/2,h/2);
    imgDst->roi=iplCreateROI(0,w/4,h/4,w/2,h/2);

    // Doing effect
    velDirectBlur(imgSrc, imgDst, &par);
    
    iplDeallocate(imgSrc, IPL_IMAGE_HEADER);
    iplDeallocate(imgDst, IPL_IMAGE_HEADER);

    return NOERROR;

} // VELTransform - VEL effect


// Check the input type is OK - return an error otherwise

HRESULT CVELXEff::CheckInputType(const CMediaType *mtIn)
{
    // check this is a VIDEOINFOHEADER type

    if (*mtIn->FormatType() != FORMAT_VideoInfo) {
        return E_INVALIDARG;
    }

    // Can we transform this type

    if (CanPerformVELXEff(mtIn)) {
        return NOERROR;
    }
    return E_FAIL;
}


//
// Checktransform
//
// Check a transform can be done between these formats
//
HRESULT CVELXEff::CheckTransform(const CMediaType *mtIn, const CMediaType *mtOut)
{
    if (CanPerformVELXEff(mtIn)) {
        if (*mtIn == *mtOut) {
            return NOERROR;
        }
    }
    return E_FAIL;

} // CheckTransform


//
// DecideBufferSize
//
// Tell the output pin's allocator what size buffers we
// require. Can only do this when the input is connected
//
HRESULT CVELXEff::DecideBufferSize(IMemAllocator *pAlloc,ALLOCATOR_PROPERTIES *pProperties)
{
    // Is the input pin connected

    if (m_pInput->IsConnected() == FALSE) {
        return E_UNEXPECTED;
    }

    ASSERT(pAlloc);
    ASSERT(pProperties);
    HRESULT hr = NOERROR;

    pProperties->cBuffers = 1;
    pProperties->cbBuffer = m_pInput->CurrentMediaType().GetSampleSize();
    ASSERT(pProperties->cbBuffer);

    // Ask the allocator to reserve us some sample memory, NOTE the function
    // can succeed (that is return NOERROR) but still not have allocated the
    // memory that we requested, so we must check we got whatever we wanted

    ALLOCATOR_PROPERTIES Actual;
    hr = pAlloc->SetProperties(pProperties,&Actual);
    if (FAILED(hr)) {
        return hr;
    }

    ASSERT( Actual.cBuffers == 1 );

    if (pProperties->cBuffers > Actual.cBuffers ||
            pProperties->cbBuffer > Actual.cbBuffer) {
                return E_FAIL;
    }
    return NOERROR;

} // DecideBufferSize


//
// GetMediaType
//
// I support one type, namely the type of the input pin
// This type is only available if my input is connected
//
HRESULT CVELXEff::GetMediaType(int iPosition, CMediaType *pMediaType)
{
    // Is the input pin connected

    if (m_pInput->IsConnected() == FALSE) {
        return E_UNEXPECTED;
    }

    // This should never happen

    if (iPosition < 0) {
        return E_INVALIDARG;
    }

    // Do we have more items to offer

    if (iPosition > 0) {
        return VFW_S_NO_MORE_ITEMS;
    }

    *pMediaType = m_pInput->CurrentMediaType();
    return NOERROR;

} // GetMediaType


//
// CanPerformVELXEff
//
// Check if this is a RGB24 true colour format
//
BOOL CVELXEff::CanPerformVELXEff(const CMediaType *pMediaType) const
{
    if (IsEqualGUID(*pMediaType->Type(), MEDIATYPE_Video)) {
        if (IsEqualGUID(*pMediaType->Subtype(), MEDIASUBTYPE_RGB24)) {
            VIDEOINFOHEADER *pvi = (VIDEOINFOHEADER *) pMediaType->Format();
            return (pvi->bmiHeader.biBitCount == 24);
        }
    }
    return FALSE;

} // CanPerformVELXEff


#define WRITEOUT(var)  hr = pStream->Write(&var, sizeof(var), NULL); \
               if (FAILED(hr)) return hr;

#define READIN(var)    hr = pStream->Read(&var, sizeof(var), NULL); \
               if (FAILED(hr)) return hr;


//
// GetClassID
//
// This is the only method of IPersist
//
STDMETHODIMP CVELXEff::GetClassID(CLSID *pClsid)
{
    return CBaseFilter::GetClassID(pClsid);
} // GetClassID


//
// ScribbleToStream
//
// Overriden to write our state into a stream
//
HRESULT CVELXEff::ScribbleToStream(IStream *pStream)
{
    HRESULT hr;
    WRITEOUT(m_effect);
    WRITEOUT(m_effectStartTime);
    WRITEOUT(m_effectTime);
    WRITEOUT(m_params);
    return NOERROR;

} // ScribbleToStream


//
// ReadFromStream
//
// Likewise overriden to restore our state from a stream
//
HRESULT CVELXEff::ReadFromStream(IStream *pStream)
{
    HRESULT hr;
    READIN(m_effect);
    READIN(m_effectStartTime);
    READIN(m_effectTime);
    READIN(m_params);
    return NOERROR;

} // ReadFromStream


//
// GetPages
//
// Returns the clsid's of the property pages we support
//
STDMETHODIMP CVELXEff::GetPages(CAUUID *pPages)
{
    pPages->cElems = 1;
    pPages->pElems = (GUID *) CoTaskMemAlloc(sizeof(GUID));
    if (pPages->pElems == NULL) {
        return E_OUTOFMEMORY;
    }
    *(pPages->pElems) = CLSID_VELXEffPropertyPage;
    return NOERROR;

} // GetPages


//
// get_IPEffect
//
// Return the current effect selected
//
STDMETHODIMP CVELXEff::get_IPEffect(int *IPEffect, REFTIME *start, REFTIME *length,
                                    velBlurParams *params)
{
    CAutoLock cAutolock(&m_VELXEffLock);
    CheckPointer(IPEffect,E_POINTER);
    CheckPointer(start,E_POINTER);
    CheckPointer(length,E_POINTER);

    *IPEffect = m_effect;
    *start = COARefTime(m_effectStartTime);
    *length = COARefTime(m_effectTime);

    params->aperture    = m_params.aperture;
    params->angle       = m_params.angle;
    params->displacement= m_params.displacement;

    return NOERROR;

} // get_IPEffect


//
// put_IPEffect
//
// Set the required video effect
//
STDMETHODIMP CVELXEff::put_IPEffect(int IPEffect, REFTIME start, REFTIME length,
                                    velBlurParams *params)
{
    CAutoLock cAutolock(&m_VELXEffLock);

    m_effect          = IPEffect;
    m_effectStartTime = COARefTime(start);
    m_effectTime      = COARefTime(length);

    m_params.aperture     = params->aperture;
    m_params.angle        = params->angle;
    m_params.displacement = params->displacement;


    SetDirty(TRUE);
    return NOERROR;

} // put_IPEffect


//
// DllRegisterServer
//
// Handles sample registry and unregistry
//
STDAPI DllRegisterServer()
{
    return AMovieDllRegisterServer2( TRUE );

} // DllRegisterServer


//
// DllUnregisterServer
//
STDAPI DllUnregisterServer()
{
    return AMovieDllRegisterServer2( FALSE );

} // DllUnregisterServer
