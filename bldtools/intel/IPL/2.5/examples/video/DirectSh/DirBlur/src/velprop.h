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


#include "ipl.h"
#include "vel.h"

class CVELXEffProperties : public CBasePropertyPage
{

public:

    static CUnknown * WINAPI CreateInstance(LPUNKNOWN lpunk, HRESULT *phr);

private:

    BOOL OnReceiveMessage(HWND hwnd,UINT uMsg,WPARAM wParam,LPARAM lParam);
    HRESULT OnConnect(IUnknown *pUnknown);
    HRESULT OnDisconnect();
    HRESULT OnActivate();
    HRESULT OnDeactivate();
    HRESULT OnApplyChanges();

    void    GetControlValues();

    void    SetDirty();

    HWND    SetSlider(HWND hwnd, int start, int end, double value);

    CVELXEffProperties(LPUNKNOWN lpunk, HRESULT *phr);

    BOOL      m_bIsInitialized;     // Used to ignore startup messages
    int       m_effect;             // Which effect are we processing
    REFTIME   m_start;              // When the effect will begin
    REFTIME   m_length;             // And how long it will last for
    IIPEffect *m_pIPEffect;         // The custom interface on the filter

    velBlurParams m_params;         // VEL effect parameters

}; // VELXEffProperties
