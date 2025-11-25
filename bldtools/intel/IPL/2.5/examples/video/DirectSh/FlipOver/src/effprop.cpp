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

#include "vel.h"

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
    : CBasePropertyPage(NAME(EFFECT_PPAGE_NAME),pUnk,
        IDD_EFFECTPROP, IDS_TITLE),
    m_pEffect(NULL),
    m_start(2),
    m_length(5),
    m_bIsInitialized(FALSE)
{
    m_params = params0;
    m_effect = 0;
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

            _stprintf(sz, TEXT("%.2f"), m_length);
            Edit_SetText(GetDlgItem(hwnd, IDC_LENGTH), sz);
            _stprintf(sz, TEXT("%.2f"), m_start);
            Edit_SetText(GetDlgItem(hwnd, IDC_START), sz);

            m_hwnd = hwnd;
            SetSlider( IDC_FLIP_NPLATES,   1, 10, m_params.nPlates );
            SetSlider( IDC_FLIP_MAX_ZOOM,100,200, m_params.maxZoom*100 );
            
            SetCheck( IDC_FLIP_HORZ, m_params.orientation == 0);
            SetCheck( IDC_FLIP_VERT, m_params.orientation == 1);

            SetCheck( IDC_FLIP_FROM_ORG,  
                      m_params.direction == VEL_FLIP_FROM_ORIGIN);
            SetCheck( IDC_FLIP_TO_ORG,  
                      m_params.direction == VEL_FLIP_TO_ORIGIN);
            SetCheck( IDC_FLIP_FROM_MIDL,  
                      m_params.direction == VEL_FLIP_FROM_MIDDLE);
            SetCheck( IDC_FLIP_TO_MIDL,  
                      m_params.direction == VEL_FLIP_TO_MIDDLE);

            InvalidateRect( m_hwnd, NULL, FALSE);
            UpdateWindow( m_hwnd );  
            
            return TRUE;
        }

        case WM_PAINT:   {
            PAINTSTRUCT ps;
            RECT        r;
            HBRUSH      br = CreateSolidBrush( m_params.color );
            BeginPaint( hwnd, &ps );
            GetWindowRect( GetDlgItem( hwnd, IDC_COLOR ), &r );
            ScreenToClient( hwnd, (POINT*)&r );
            ScreenToClient( hwnd, (POINT*)&r.right );
            FillRect( ps.hdc, &r, br );
            DeleteObject(br);
            EndPaint( hwnd, &ps );
            return TRUE;
        }

        case WM_HSCROLL: {
            SetDirty();
            return TRUE;
        }

        case WM_VSCROLL: {
            SetDirty();
            return TRUE;
        }

        case WM_COMMAND: {
            if (m_bIsInitialized) {
                switch (LOWORD(wParam)) {
                case IDC_CHOOSE: {
                    COLORREF custom[16];
                    CHOOSECOLOR cc;
                    memset(&cc,0, sizeof(cc));
                    memset(custom,255, sizeof(custom));
                    cc.lStructSize = sizeof(cc);
                    cc.hwndOwner = hwnd;
                    cc.lpCustColors = custom;
                    cc.rgbResult = m_params.color;
                    cc.Flags     = CC_ANYCOLOR | CC_RGBINIT |
                                   CC_FULLOPEN;  
                    if( !ChooseColor(&cc) ) return TRUE;
                    m_params.color = cc.rgbResult;
                    InvalidateRect( hwnd, 0, FALSE );
                    UpdateWindow( hwnd );
                }
                case IDC_EFFECT:
                case IDC_START:
                case IDC_LENGTH:
                    SetDirty();
                    break;
                }
            }
            return TRUE;
        }

        case WM_DESTROY: {
            return TRUE;
        }

    }
    return CBasePropertyPage::OnReceiveMessage(hwnd,uMsg,wParam,lParam);
}


HRESULT CEffectProperties::OnConnect(IUnknown *pUnknown)
{
    // Get IEffect interface
    ASSERT(m_pEffect == NULL);

    HRESULT hr = pUnknown->QueryInterface(IID_IVELEffect, (void **) &m_pEffect);
    if (FAILED(hr)) {
        return E_NOINTERFACE;
    }

    ASSERT(m_pEffect);
    pIEffect()->GetEffectParameters(0, &m_start, &m_length, &m_params);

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
// Setup range and position of slider
void CEffectProperties::SetSlider(int id, int start, int end, double dValue)
{
    HWND hwndSlider = GetDlgItem( m_hwnd, id );
    SendMessage(hwndSlider, TBM_SETRANGE, TRUE, MAKELONG(start, end));
    SendMessage(hwndSlider, TBM_SETPOS, TRUE, (int)(dValue));
}

//
// GetSlider
//
// Returns current position of slider
int CEffectProperties::GetSlider(int id)
{
    HWND hwndSlider = GetDlgItem( m_hwnd, id );
    return SendMessage( hwndSlider, TBM_GETPOS, 0, 0 );
}

//
// SetCheck
//
// Sets state of radio button or check button.
void CEffectProperties::SetCheck(int id, BOOL check)
{
    HWND hwndButton = GetDlgItem( m_hwnd, id );
    Button_SetCheck( hwndButton, check );
}

//
// SetCheck
//
// Returns current state of radio or check button
BOOL CEffectProperties::GetCheck(int id)
{
    HWND hwndButton = GetDlgItem( m_hwnd, id );
    return Button_GetCheck( hwndButton );
}


STDMETHODIMP CEffectProperties::GetFromDialog(void)
{
    TCHAR sz[60];

    Edit_GetText(GetDlgItem(m_hwnd, IDC_START), sz, 60);
    m_start = COARefTime(atof(sz));

    Edit_GetText(GetDlgItem(m_hwnd, IDC_LENGTH), sz, 60);
    m_length = COARefTime(atof(sz));

    m_params.nPlates     = GetSlider( IDC_FLIP_NPLATES );
    m_params.maxZoom     = (float)(GetSlider( IDC_FLIP_MAX_ZOOM ) *.01);
    m_params.orientation = GetCheck( IDC_FLIP_VERT );
    m_params.direction   = 
        GetCheck( IDC_FLIP_FROM_MIDL ) ? VEL_FLIP_FROM_MIDDLE :
        GetCheck( IDC_FLIP_FROM_ORG ) ? VEL_FLIP_FROM_ORIGIN :
        GetCheck( IDC_FLIP_TO_MIDL ) ? VEL_FLIP_TO_MIDDLE : 
                                       VEL_FLIP_TO_ORIGIN ;

    return NOERROR;
}


HRESULT CEffectProperties::OnApplyChanges()
{
    GetFromDialog();

    m_bDirty  = FALSE; // the page is now clean

    pIEffect()->SetEffectParameters(m_effect, m_start, m_length, &m_params);

    return(NOERROR);
}
