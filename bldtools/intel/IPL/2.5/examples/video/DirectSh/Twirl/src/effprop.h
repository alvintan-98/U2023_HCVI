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
// File   : "effprop.h".
// Author : Roman Belenov.
*/

// effprop.h
//--------------------------------------------------------------------------;
//

class CEffectProperties : public CBasePropertyPage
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

    void SetDirty();

    CEffectProperties(LPUNKNOWN lpunk, HRESULT *phr);


    HWND        SetSlider(HWND hwnd, int start, int end, double value);
    HWND        SetListBox(HWND hwnd, int sel);
    void        OnSliderNotification(WPARAM wParam);

    STDMETHODIMP GetFromDialog();


    BOOL m_bIsInitialized;  // Will be false while we set init values in Dlg
                                                          // to prevent theDirty flag from being set.

                                                          int         m_interpolate;
    int         m_nrevs;
    int         m_smooth;

    REFTIME     m_start;
    REFTIME     m_length;

    int         m_fSwapInputs;

    IEffect     *m_pEffect;
    IEffect     *pIEffect(void) { ASSERT(m_pEffect); return m_pEffect; }

};
