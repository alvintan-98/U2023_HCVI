// UramBraView.h: interface for the CSCUramBraView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_URAMBRAVIEW_H__6FCE6919_422B_4089_853F_35DD08DEFE80__INCLUDED_)
#define AFX_URAMBRAVIEW_H__6FCE6919_422B_4089_853F_35DD08DEFE80__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "InteractView.h"
#include "system/tools/bringup/ChanSelCombo.h"

#define REG_CTRLS 44

class CSCUramBraView:public CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCUramBraView)

  public:
    static int UramBraViewCount()
    {
        return m_iUramBraViews;
    }
  private:
    static int m_iUramBraViews;

  public:
    CSCUramBraView();
    virtual ~ CSCUramBraView();

    void OnComboChanged(wxCommandEvent & event);
    void OnBraAddChanged(wxCommandEvent & event);
    void OnPgLcChanged(wxCommandEvent & event);

    void OnPgFlgChanged(wxCommandEvent & event);

    void OnFlgRegChanged(wxCommandEvent & event);
    void OnBraLcChanged(wxCommandEvent & event);

    wxSizer *CreateCtrls(wxWindow * parent, bool call_fit =
                         TRUE, bool set_sizer = TRUE);

    void SetCtrlsVal(unsigned int uiMemOff);
	 void GetCtrlsVal(unsigned int uiMemOff);

    void SetRegVal(int iCtrlId, unsigned int uiVal);
    unsigned int GetRegVal(int iCtrlId);

    int FindRegIndByCtrlId(int iId);

    wxWindow *CtrlPrt(int iId)
    {
        return wxWindow::FindWindowById(iId, m_pPanel);
    };
    bool StrToHex(unsigned int &uiVal, wxString & strVal, wxString & strPrev,
                  wxTextCtrl * pTxtCtrl, unsigned int uiMax,
                  wxString & strUser);

    void SetPendingFlg();

  public:
    struct SRegCtrl
    {
        int iId;
        int *piRegInd;
    };
    static SRegCtrl m_arrRegCtrl[REG_CTRLS];

  private:
    virtual void CreateView();

  private:
    wxScrolledWindow * m_pSrclWin;
    wxPanel *m_pPanel;

    wxString m_strBraAdd;
    wxString m_strPgFlg;
    unsigned int m_uiFlg0;
    unsigned int m_uiFlg1;

    wxString m_strPgFlgEn;
    unsigned int m_uiFlgEn0;
    unsigned int m_uiFlgEn1;

    wxString m_strBraLc[4];

    DECLARE_EVENT_TABLE()
};


#endif // !defined(AFX_URAMBRAVIEW_H__6FCE6919_422B_4089_853F_35DD08DEFE80__INCLUDED_)
