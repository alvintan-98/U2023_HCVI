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

#ifndef __VMEXTRA__
#define __VMEXTRA__

// A utility class which handles media position controls for many input pins
// connected to a single output pin

class CMultiPinPosPassThru : public CMediaPosition
{
protected:

    IMediaPosition **m_apMP;
    CRefTime *m_apOffsets;
    REFTIME m_rtStartTime;
    REFTIME m_rtStopTime;
    REFTIME m_rtPrerollTime;
    double m_dRate;
    int m_iPinCount;

public:

    CMultiPinPosPassThru(TCHAR *pName,LPUNKNOWN pUnk);
    ~CMultiPinPosPassThru();

    HRESULT SetPins(CBasePin **apPins,CRefTime *apOffsets,int iPinCount);
    HRESULT ResetPins(void);

    // IMediaPosition methods

    STDMETHODIMP get_Duration(REFTIME * plength);
    STDMETHODIMP put_CurrentPosition(REFTIME llTime);
    STDMETHODIMP get_StopTime(REFTIME * pllTime);
    STDMETHODIMP put_StopTime(REFTIME llTime);
    STDMETHODIMP get_PrerollTime(REFTIME * pllTime);
    STDMETHODIMP put_PrerollTime(REFTIME llTime);
    STDMETHODIMP get_Rate(double * pdRate);
    STDMETHODIMP put_Rate(double dRate);

    STDMETHODIMP get_CurrentPosition(REFTIME *pllTime) {
        return E_NOTIMPL;
    };

    // returns the recorded starttime as it was passed through
    STDMETHODIMP get_StartTime(REFTIME *pllTime);
    STDMETHODIMP CanSeekForward(LONG *pCanSeekForward);
    STDMETHODIMP CanSeekBackward(LONG *pCanSeekBackward);
};

#endif // __VMEXTRA__
