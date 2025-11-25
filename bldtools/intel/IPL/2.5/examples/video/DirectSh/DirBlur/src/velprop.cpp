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
#include <windowsx.h>
#include <streams.h>
#include <commctrl.h>
#include <olectl.h>
#include <memory.h>
#include <stdlib.h>
#include <stdio.h>
#include <tchar.h>

#include "resource.h"
#include "veluids.h"
#include "ieffect.h"
#include "velxeff.h"
#include "velprop.h"


//
// CreateInstance
//
// Used by the ActiveMovie base classes to create instances
//
CUnknown *CVELXEffProperties::CreateInstance(LPUNKNOWN lpunk, HRESULT *phr)
{
    CUnknown *punk = new CVELXEffProperties(lpunk, phr);
    if (punk == NULL) {
    *phr = E_OUTOFMEMORY;
    }
    return punk;

} // CreateInstance


//
// Constructor
//
CVELXEffProperties::CVELXEffProperties(LPUNKNOWN pUnk, HRESULT *phr) :
    CBasePropertyPage(NAME("VEL Special Effects Property Page"),
                      pUnk,IDD_VELXEFFPROP,IDS_TITLE),
    m_pIPEffect(NULL),
    m_bIsInitialized(FALSE)
{

    m_params.aperture     = 16;
    m_params.angle        = 180;
    m_params.displacement = .5;

    InitCommonControls();

    ASSERT(phr);

} // (Constructor)


//
// SetDirty
//
// Sets m_hrDirtyFlag and notifies the property page site of the change
//
void CVELXEffProperties::SetDirty()
{
    m_bDirty = TRUE;
    if (m_pPageSite) {
        m_pPageSite->OnStatusChange(PROPPAGESTATUS_DIRTY);
    }
}


//
// OnReceiveMessage
//
// Handles the messages for our property window
//
BOOL CVELXEffProperties::OnReceiveMessage(HWND hwnd, UINT uMsg, 
                                          WPARAM wParam, LPARAM lParam)
{
    switch(uMsg) {
        case WM_INITDIALOG:
            return (LRESULT) 1;

        case WM_HSCROLL:
            SetDirty();
            return (LRESULT) 1;

        case WM_VSCROLL:
            SetDirty();
            return (LRESULT) 1;

        case WM_COMMAND:
            if (m_bIsInitialized) {
                switch (LOWORD(wParam)) {
                case IDC_VELXEFF:
                case IDC_START:
                case IDC_LENGTH:

                    SetDirty();
                    break;
                }
            }
            return (LRESULT) 1;

        case WM_DESTROY:
            return (LRESULT) 1;
    }
    return CBasePropertyPage::OnReceiveMessage(hwnd,uMsg,wParam,lParam);

} // OnReceiveMessage


//
// OnConnect
//
// Called when we connect to a transform filter
//
HRESULT CVELXEffProperties::OnConnect(IUnknown *pUnknown)
{
    ASSERT(m_pIPEffect == NULL);

    HRESULT hr = pUnknown->QueryInterface(IID_IIPEffect, (void **) &m_pIPEffect);
    if (FAILED(hr)) {
        return E_NOINTERFACE;
    }

    ASSERT(m_pIPEffect);

    // Get the initial image property
    m_pIPEffect->get_IPEffect(&m_effect, &m_start, &m_length, &m_params);
    m_bIsInitialized = FALSE ;
    return NOERROR;

} // OnConnect


//
// OnDisconnect
//
// Likewise called when we disconnect from a filter
//
HRESULT CVELXEffProperties::OnDisconnect()
{
    // Release of Interface after setting the appropriate old effect value

    if (m_pIPEffect == NULL) {
        return E_UNEXPECTED;
    }

    m_pIPEffect->Release();
    m_pIPEffect = NULL;
    return NOERROR;

} // OnDisconnect


//
// OnActivate
//
// We are being activated
//
HRESULT CVELXEffProperties::OnActivate()
{
    TCHAR   sz[60];

    _stprintf(sz, TEXT("%1.2f"), m_length);
    Edit_SetText(GetDlgItem(m_Dlg, IDC_LENGTH), sz);
    _stprintf(sz, TEXT("%1.2f"), m_start);
    Edit_SetText(GetDlgItem(m_Dlg, IDC_START), sz);

    SetSlider(GetDlgItem(m_Dlg, IDC_SLIDER1), 1,  64, m_params.aperture);
    SetSlider(GetDlgItem(m_Dlg, IDC_SLIDER2), 0, 360, m_params.angle);
    SetSlider(GetDlgItem(m_Dlg, IDC_SLIDER3), 0, 100, m_params.displacement*100);

    CheckRadioButton(m_Dlg, IDC_APERTURE1, IDC_APERTURE, m_effect);
    EnableWindow(GetDlgItem(m_Dlg, IDC_APERTURE1), FALSE);

    m_bIsInitialized = TRUE;
    return NOERROR;

} // OnActivate


//
// OnDeactivate
//
// We are being deactivated
//
HRESULT CVELXEffProperties::OnDeactivate(void)
{
    ASSERT(m_pIPEffect);
    m_bIsInitialized = FALSE;
    GetControlValues();
    return NOERROR;

} // OnDeactivate


//
// SetSlider
//
// Set up the slider (common control) to allow the user to adjust the effect
//
HWND CVELXEffProperties::SetSlider(HWND hwndSlider, 
                  int start, int end, double dValue)
{

    SendMessage(hwndSlider, TBM_SETRANGE, TRUE, MAKELONG(start, end));
    SendMessage(hwndSlider, TBM_SETPOS, TRUE, (int)(dValue));

    return hwndSlider;
}


//
// OnApplyChanges
//
// Apply any changes so far made
//
HRESULT CVELXEffProperties::OnApplyChanges()
{
    GetControlValues();
    m_pIPEffect->put_IPEffect(m_effect, m_start, m_length, &m_params);

    return NOERROR;
} // OnApplyChanges


void CVELXEffProperties::GetControlValues()
{
    ASSERT(m_pIPEffect);
    
TCHAR sz[STR_MAX_LENGTH];
REFTIME tmp1, tmp2 ;

    // Get the start and effect times

    Edit_GetText(GetDlgItem(m_Dlg, IDC_LENGTH), sz, STR_MAX_LENGTH);
    tmp2 = COARefTime(atof(sz));

    Edit_GetText(GetDlgItem(m_Dlg, IDC_START), sz, STR_MAX_LENGTH);
    tmp1 = COARefTime(atof(sz));

    // Quick validatation of the fields

    if (tmp1 >= 0 && tmp2 >= 0) {
        m_start  = tmp1;
        m_length = tmp2;
    }

    m_params.aperture = 
        SendMessage(GetDlgItem(m_Dlg,IDC_SLIDER1),TBM_GETPOS,0,0L);
    m_params.angle = 
        SendMessage(GetDlgItem(m_Dlg,IDC_SLIDER2),TBM_GETPOS,0,0L);
    m_params.displacement = 
        (double)(SendMessage(GetDlgItem(m_Dlg,IDC_SLIDER3),TBM_GETPOS,0,0L)/100.);

    // Find which type of aperture we have selected
    for (int i = IDC_APERTURE1; i <= IDC_APERTURE; i++) {
        if (IsDlgButtonChecked(m_Dlg, i)) {
            m_effect = i;
            break;
        }
    }
}
