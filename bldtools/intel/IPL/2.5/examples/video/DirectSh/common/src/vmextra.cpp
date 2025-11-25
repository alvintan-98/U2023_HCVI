//==========================================================================;
//
//  THIS CODE AND INFORMATION IS PROVIDED "AS IS" WITHOUT WARRANTY OF ANY
//  KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
//  IMPLIED WARRANTIES OF MERCHANTABILITY AND/OR FITNESS FOR A PARTICULAR
//  PURPOSE.
//
//  Copyright (c) 1992 - 1996  Microsoft Corporation.  All Rights Reserved.
//
//  Portions Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//--------------------------------------------------------------------------;

#include <streams.h>        // ActiveMovie base class definitions
#include <mmsystem.h>       // Needed for definition of timeGetTime
#include <limits.h>         // Standard data type limit definitions
#include <measure.h>        // Used for time critical log functions

#include "vmextra.h"

#pragma warning(disable:4355)

// Implements the CMultiPinPosPassThru class

CMultiPinPosPassThru::CMultiPinPosPassThru(TCHAR *pName,LPUNKNOWN pUnk) :
    CMediaPosition(pName,pUnk),
    m_apMP(NULL),
    m_iPinCount(0)
{
}

HRESULT CMultiPinPosPassThru::SetPins(CBasePin **apPins,
				      CRefTime *apOffsets,
				      int iPinCount)
{
    int i;

    // Discard our current pointers
    ResetPins();

    // Reset our start/stop times
    m_rtStartTime = 0;
    m_rtStopTime = 0;
    m_rtPrerollTime = 0;
    m_dRate = 1.0;

    // Check that all pointers are valid
    if (!apPins) {
        DbgBreak("bad pointer");
        return E_POINTER;
    }

    // We need each pin to be connected
    for (i = 0; i < iPinCount; i++)
        if (apPins[i] == NULL)
            return E_POINTER;

    // Allocate an array of pointers to the pin's IMediaPosition interfaces.
    m_apMP = new IMediaPosition*[iPinCount];

    if (m_apMP == NULL) {
        return E_OUTOFMEMORY;
    }

    // Reset in case of trouble
    for (i = 0; i < iPinCount; i++) {
        m_apMP[i] = NULL;
    }

    m_iPinCount = iPinCount;

    // Get the IMediaPosition interface for each pin
    for (i = 0; i < iPinCount; i++) {
        IPin *pConnected;

        HRESULT hr = apPins[i]->ConnectedTo(&pConnected);
        if (FAILED(hr)) {
            ResetPins();
            return hr;
        }

        IMediaPosition * pMP;
        hr = pConnected->QueryInterface(IID_IMediaPosition, (void **) &pMP);
        pConnected->Release();

        if (FAILED(hr)) {
            ResetPins();
            return hr;
        }
        m_apMP[i] = pMP;
    }

    // Finally set the pointer up if all went well

    m_apOffsets = apOffsets;
    get_Duration(&m_rtStopTime);
    return NOERROR;
}

HRESULT CMultiPinPosPassThru::ResetPins(void)
{
    // Must be called when a pin is connected
    if (m_apMP != NULL) {
        for (int i = 0; i < m_iPinCount; i++)
            if( m_apMP[i] )
                m_apMP[i]->Release();

        delete [] m_apMP;
        m_apMP = NULL;
    }
    return NOERROR;
}

CMultiPinPosPassThru::~CMultiPinPosPassThru()
{
    ResetPins();
}

// --- IMediaPosition methods ---------

STDMETHODIMP CMultiPinPosPassThru::get_Duration(REFTIME * plength)
{
    CheckPointer(plength,E_POINTER)
    CheckPointer(m_apMP,E_NOTIMPL);
    ValidateReadWritePtr(plength,sizeof(REFTIME));

    // our duration is the minimum duration of all of our
    // input pins

    REFTIME rtDuration;
    REFTIME rt;
    HRESULT hr;

    // Initialise rtDuration with the duration of our first pin

    ASSERT(m_apMP[0] != NULL);
    hr = m_apMP[0]->get_Duration(&rtDuration);

    if (FAILED(hr)) {
        return hr;
    }

    if (m_apOffsets) {
	rtDuration += (REFTIME) COARefTime(m_apOffsets[0]);
    }

    // Compare the rtDuration with the duration of
    // every other input pin and keep the lowest
    for (int i = 1; i < m_iPinCount; i++) {
        ASSERT(m_apMP[i] != NULL);

        HRESULT hr = m_apMP[i]->get_Duration(&rt);
        if (FAILED(hr))
            return hr;

	if (m_apOffsets)
	    rt += (REFTIME) COARefTime(m_apOffsets[i]);

        if (rt < rtDuration)
            rtDuration = rt;
    }

    *plength = rtDuration;
    return NOERROR;
}

STDMETHODIMP CMultiPinPosPassThru::put_CurrentPosition(REFTIME llTime)
{
    CheckPointer(m_apMP,E_NOTIMPL);
    ASSERT(llTime <= m_rtStopTime);

    m_rtStartTime = llTime;

    // Inform everybody of our new start time
    for (int i = 0; i < m_iPinCount; i++) {
        ASSERT(m_apMP[i] != NULL);

	REFTIME rt = m_rtStartTime;

	// adjust for when this particular stream starts
	if (m_apOffsets) {
	    if (rt < (REFTIME) COARefTime(m_apOffsets[i]))
		rt = 0;
	    else
		rt -= (REFTIME) COARefTime(m_apOffsets[i]);
	}

        HRESULT hr = m_apMP[i]->put_CurrentPosition(rt);
        if (FAILED(hr)) {
            return hr;
        }
    }
    return NOERROR;
}

// Note this is not an IMediaPosition method
//  - this is just used by StartStreaming

STDMETHODIMP CMultiPinPosPassThru::get_StartTime(REFTIME * pllTime)
{
    CheckPointer(pllTime,E_POINTER)
    CheckPointer(m_apMP,E_NOTIMPL);
    ValidateReadWritePtr(pllTime,sizeof(REFTIME));

    // Start time is initialised to zero in SetPins
    *pllTime = m_rtStartTime;
    return NOERROR;
}

STDMETHODIMP CMultiPinPosPassThru::get_StopTime(REFTIME * pllTime)
{
    CheckPointer(pllTime,E_POINTER)
    CheckPointer(m_apMP,E_NOTIMPL);
    ValidateReadWritePtr(pllTime,sizeof(REFTIME));

    // m_rtStopTime is initialised to get_Duration in SetPins
    *pllTime = m_rtStopTime;
    return NOERROR;
}

STDMETHODIMP CMultiPinPosPassThru::put_StopTime(REFTIME llTime)
{
    CheckPointer(m_apMP,E_NOTIMPL);
    ASSERT(llTime >= m_rtStartTime);

    m_rtStopTime = llTime ;

    // Inform everybody of our new stop time
    for (int i = 0; i < m_iPinCount; i++) {
        ASSERT(m_apMP[i] != NULL);

	REFTIME rt = m_rtStopTime;

	// Adjust for when this particular stream starts
	if (m_apOffsets) {
	    if (rt < (REFTIME) COARefTime(m_apOffsets[i]))
		rt = 0;
	    else
		rt -= (REFTIME) COARefTime(m_apOffsets[i]);
	}

        HRESULT hr = m_apMP[i]->put_StopTime(rt);

        if (FAILED(hr))
            return hr;
    }
    return NOERROR;
}

STDMETHODIMP CMultiPinPosPassThru::get_PrerollTime(REFTIME * pllTime)
{
    CheckPointer(pllTime,E_POINTER)
    CheckPointer(m_apMP,E_NOTIMPL);
    ValidateReadWritePtr(pllTime,sizeof(REFTIME));

    // Our preroll is the maximum of all our the prerolls
    // on the input pins
    REFTIME rt, rtPreroll = 0;

    for (int i = 1; i < m_iPinCount; i++) {
        ASSERT(m_apMP[i] != NULL);

        HRESULT hr = m_apMP[i]->get_PrerollTime(&rt);
        if (FAILED(hr))
            return hr;

        if (rt > rtPreroll)
            rtPreroll = rt;
    }

    *pllTime = rtPreroll;
    return NOERROR;
}

STDMETHODIMP CMultiPinPosPassThru::put_PrerollTime(REFTIME llTime)
{
    CheckPointer(m_apMP,E_NOTIMPL);

    // Inform all of our input times of the new preroll

    for (int i = 0; i < m_iPinCount; i ++) {
        ASSERT(m_apMP[i] != NULL);

        HRESULT hr = m_apMP[i]->put_PrerollTime(llTime);
        if (FAILED(hr))
            return hr;
    }
    return NOERROR;
}

STDMETHODIMP CMultiPinPosPassThru::get_Rate(double * pdRate)
{
    CheckPointer(pdRate,E_POINTER)
    CheckPointer(m_apMP,E_NOTIMPL);
    ValidateReadWritePtr(pdRate,sizeof(double));

    // m_dRate is initialised to 1.0 in SetPins
    *pdRate = m_dRate;
    return NOERROR;
}

STDMETHODIMP CMultiPinPosPassThru::put_Rate(double dRate)
{
    CheckPointer(m_apMP,E_NOTIMPL);

    if (0.0 == dRate) {
	return E_INVALIDARG;
    }

    m_dRate = dRate;

    // Inform everybody of our new rate
    for (int i = 0; i < m_iPinCount; i++) {
        ASSERT(m_apMP[i] != NULL);

        HRESULT hr = m_apMP[i]->put_Rate(m_dRate);

        if (FAILED(hr))
            return hr;
    }
    return NOERROR;
}

STDMETHODIMP CMultiPinPosPassThru::CanSeekForward(LONG *pCanSeekForward)
{
    CheckPointer(pCanSeekForward,E_POINTER);
    for (int i = 0; i < m_iPinCount; i++) {
        ASSERT(m_apMP[i] != NULL);

        HRESULT hr = m_apMP[i]->CanSeekForward(pCanSeekForward);
        if (FAILED(hr)) {
            return hr;
        }

        // anyone saying no stops us supporting it

        if (*pCanSeekForward == OAFALSE) {
            return NOERROR;
        }
    }
    return NOERROR;
}

STDMETHODIMP CMultiPinPosPassThru::CanSeekBackward(LONG *pCanSeekBackward)
{
    CheckPointer(pCanSeekBackward,E_POINTER);
    for (int i = 0; i < m_iPinCount; i++) {
        ASSERT(m_apMP[i] != NULL);

        HRESULT hr = m_apMP[i]->CanSeekBackward(pCanSeekBackward);
        if (FAILED(hr)) {
            return hr;
        }

        // anyone saying no stops us supporting it

        if (*pCanSeekBackward == OAFALSE) {
            return NOERROR;
        }
    }
    return NOERROR;
}
