// TextCtrl.h: interface for the CSCTextCtrl class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TEXTCTRL_H__B3D8EEB5_FB5E_4434_89A1_2B04952986EC__INCLUDED_)
#define AFX_TEXTCTRL_H__B3D8EEB5_FB5E_4434_89A1_2B04952986EC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef __WXGTK__
#include "TextCtrlB.h"
#else
#include <wx/textctrl.h>
#endif

class CSCBuTester;

class CSCOutputText:public
#ifdef __WXGTK__
    bu::
#endif
    wxTextCtrl
{
  public:

    enum ePOPUPM
    {
        ID_CLEAR = 1000,
        ID_HIDE
    };

  public:

    CSCOutputText(wxWindow * parent, wxWindowID id =
                  -1, const wxString & value = "", const wxPoint & pos =
                  wxDefaultPosition, const wxSize & size =
                  wxDefaultSize, long style = 0);
    virtual ~
    CSCOutputText();

    void
    OnClear(wxCommandEvent & WXUNUSED(event));
    void
    OnUpdateClear(wxUpdateUIEvent & event);

    void
    OnHide(wxCommandEvent & WXUNUSED(event));
    // void HideOutput();
//  void ShowOutput();

    void
    OnSelectAll(wxCommandEvent & event);
    void
    OnUpdateSelectAll(wxUpdateUIEvent & event);

    void
    Init(CSCBuTester * pTester);


    // override streambuf method
#ifndef NO_TEXT_WINDOW_STREAM
    int
    overflow(int i);
#endif                          // NO_TEXT_WINDOW_STREAM

  private:
    char
        m_arrCharBuf[1024];
    char *
        m_pCharBuf;

//  bool m_bHide;

    DECLARE_EVENT_TABLE()


};

#endif // !defined(AFX_TEXTCTRL_H__B3D8EEB5_FB5E_4434_89A1_2B04952986EC__INCLUDED_)
