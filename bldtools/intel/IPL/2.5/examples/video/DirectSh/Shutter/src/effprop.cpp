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
// File   : "effprop.cpp".
// Author : Roman Belenov.
*/

// effprop.cpp
//--------------------------------------------------------------------------;
//

#include <streams.h>

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <olectl.h>
#include <memory.h>
#include <stdlib.h>
#include <stdio.h>
#include <tchar.h>

#include "resource.h"
#include "ieffect.h"
#include "effect.h"
#include "effprop.h"

// *
// * CEffectProperties
// *


//
// CreateInstance
//
CUnknown * WINAPI CEffectProperties::CreateInstance(LPUNKNOWN lpunk, HRESULT *phr) {

    CUnknown *punk = new CEffectProperties(lpunk, phr);
    if (punk == NULL) {
        *phr = E_OUTOFMEMORY;
    }

    return punk;
}


//
// CEffectProperties::Constructor
//
CEffectProperties::CEffectProperties(LPUNKNOWN pUnk, HRESULT *phr)
    : CBasePropertyPage(NAME("VEL Shutters"),pUnk,
                        IDD_EFFECTPROP, IDS_TITLE),
      m_start(2),
      m_length(5),
      m_type(0),
      m_interpolate(0),
      m_direction(0),
      m_nbands(0),
      m_pEffect(NULL),
      m_bIsInitialized(FALSE)
{
    InitCommonControls();
}


//
// SetDirty
//
// Sets m_hrDirtyFlag and notifies the property page site of the change
//
void CEffectProperties::SetDirty()
{
    m_bDirty = TRUE;
    if (m_pPageSite) {
        m_pPageSite->OnStatusChange(PROPPAGESTATUS_DIRTY);
    }
}


BOOL CEffectProperties::OnReceiveMessage(HWND hwnd,
                                         UINT uMsg,
                                         WPARAM wParam,
                                         LPARAM lParam)
{
    switch (uMsg) {
        case WM_INITDIALOG: {
            TCHAR   sz[60];

            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Horizontal Bands");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Vertical Bands");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Horizontal Bands Turn");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Vertical Bands Turn");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Horizontal Crush");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Vertical Crush");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Horizontal Shift");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Vertical Shift");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Horizontal Turn");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Vertical Turn");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Horizontal Perspective Turn");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Vertical Perspective Turn");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Horizontal Counter Bands");
            SendMessage(GetDlgItem(hwnd, IDC_TYPE),LB_INSERTSTRING,-1,
                        (WPARAM)"Vertical Counter Bands");

            SendMessage(GetDlgItem(hwnd, IDC_INTERPOLATE),LB_INSERTSTRING,-1,
                        (WPARAM)"Nearest neighbor");
            SendMessage(GetDlgItem(hwnd, IDC_INTERPOLATE),LB_INSERTSTRING,-1,
                        (WPARAM)"Linear");
            SendMessage(GetDlgItem(hwnd, IDC_INTERPOLATE),LB_INSERTSTRING,-1,
                        (WPARAM)"Cubic");

            SendMessage(GetDlgItem(hwnd, IDC_DIRECTION),LB_INSERTSTRING,-1,
                        (WPARAM)"From origin");
            SendMessage(GetDlgItem(hwnd, IDC_DIRECTION),LB_INSERTSTRING,-1,
                        (WPARAM)"To origin");
            SendMessage(GetDlgItem(hwnd, IDC_DIRECTION),LB_INSERTSTRING,-1,
                        (WPARAM)"To middle");
            SendMessage(GetDlgItem(hwnd, IDC_DIRECTION),LB_INSERTSTRING,-1,
                        (WPARAM)"From middle");

            SetListBox(GetDlgItem(hwnd, IDC_TYPE), m_type);
            SetListBox(GetDlgItem(hwnd, IDC_INTERPOLATE), m_interpolate);
            SetListBox(GetDlgItem(hwnd, IDC_DIRECTION), m_direction);
            SetSlider(GetDlgItem(hwnd, IDC_NBANDS), 1,  21, m_nbands);

            _stprintf(sz, TEXT("%.2f"), m_length);
            Edit_SetText(GetDlgItem(hwnd, IDC_LENGTH), sz);
            _stprintf(sz, TEXT("%.2f"), m_start);
            Edit_SetText(GetDlgItem(hwnd, IDC_START), sz);

            return (LRESULT) 1;
        }

        case WM_HSCROLL: {
            SetDirty();
            return (LRESULT) 1;
        }

        case WM_COMMAND: {
            if (m_bIsInitialized) {
                switch (LOWORD(wParam)) {
                    case IDC_START:
                    case IDC_LENGTH:
                        SetDirty();
                        break;
                }
            }
            return (LRESULT) 1;
        }

        case WM_DESTROY: {
            return (LRESULT) 1;
        }

    }
    return CBasePropertyPage::OnReceiveMessage(hwnd,uMsg,wParam,lParam);
}


HRESULT CEffectProperties::OnConnect(IUnknown *pUnknown)
{

    // Get IEffect interface

    ASSERT(m_pEffect == NULL);

    HRESULT hr = pUnknown->QueryInterface(IID_IVELShutters, (void **) &m_pEffect);
    if (FAILED(hr)) {
        return E_NOINTERFACE;
    }

    ASSERT(m_pEffect);
    pIEffect()->GetEffectParameters(&m_start, &m_length,
                                    &m_type, &m_interpolate,
                                    &m_direction,&m_nbands);

    m_bIsInitialized = FALSE ;

    return NOERROR;
}

HRESULT CEffectProperties::OnDisconnect()
{
    // Release the interface

    if (m_pEffect == NULL) {
        return(E_UNEXPECTED);
    }
    m_pEffect->Release();
    m_pEffect = NULL;
    return NOERROR;
}


// We are being activated

HRESULT CEffectProperties::OnActivate()
{
    m_bIsInitialized = TRUE;
    return NOERROR;
}


// We are being deactivated

HRESULT CEffectProperties::OnDeactivate(void)
{
    // remember present effect level for next Activate() call

    GetFromDialog();
    return NOERROR;
}


//
// SetSlider
//
// Set up the slider (common control) to allow the user to
// adjust the effect
HWND CEffectProperties::SetSlider(HWND hwndSlider,
                                  int start, int end, double dValue)
{

    SendMessage(hwndSlider, TBM_SETRANGE, TRUE, MAKELONG(start, end));
    SendMessage(hwndSlider, TBM_SETPOS, TRUE, (int)(dValue));

    return hwndSlider;
}


//
// SetListBox
//
// Set the listbox selection.
HWND CEffectProperties::SetListBox(HWND hwndListBox,
                                   int sel)
{

    SendMessage(hwndListBox, LB_SETCURSEL, sel, 0);

    return hwndListBox;
}


STDMETHODIMP CEffectProperties::GetFromDialog(void)
{
    TCHAR sz[60];

    Edit_GetText(GetDlgItem(m_hwnd, IDC_START), sz, 60);
    m_start = COARefTime(atof(sz));

    Edit_GetText(GetDlgItem(m_hwnd, IDC_LENGTH), sz, 60);
    m_length = COARefTime(atof(sz));

    m_type=(SendMessage(GetDlgItem(m_hwnd, IDC_TYPE),LB_GETCURSEL,0,0L));
    m_interpolate=(SendMessage(GetDlgItem(m_hwnd, IDC_INTERPOLATE),
                               LB_GETCURSEL,0,0L));
    m_direction=(SendMessage(GetDlgItem(m_hwnd, IDC_DIRECTION),
                             LB_GETCURSEL,0,0L));
    m_nbands=(SendMessage(GetDlgItem(m_hwnd, IDC_NBANDS),TBM_GETPOS,0,0L));

    return NOERROR;
}


HRESULT CEffectProperties::OnApplyChanges()
{
    GetFromDialog();

    m_bDirty  = FALSE; // the page is now clean

    pIEffect()->SetEffectParameters(m_start, m_length,
                                    m_type, m_interpolate,
                                    m_direction,m_nbands);

    return(NOERROR);
}
