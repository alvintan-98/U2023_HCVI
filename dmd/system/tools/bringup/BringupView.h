// BringupView.h: interface for the CSCBringupView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BRINGUPVIEW_H__7A6246B7_32FE_4DCC_AF09_EA3532CF1E84__INCLUDED_)
#define AFX_BRINGUPVIEW_H__7A6246B7_32FE_4DCC_AF09_EA3532CF1E84__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wx/docview.h"
#ifndef __WXMSW__
#include "TextEdit.h"
#define  CSCTextEdit bu::CSCTextEdit
#else
class CSCTextEdit;
#endif

#include "wx/string.h"

class CSCDocMDIChildFrame;
class CSCBringupFrame;

//-------------------------------------------------------------------------------
//              CSCView 
//-------------------------------------------------------------------------------

class CSCView:public wxView
{
    DECLARE_DYNAMIC_CLASS(CSCView)
  public:

    CSCView();

    ~CSCView();

    virtual void OnDraw(wxDC * pDc)
    {
    };
    //void OnUpdate(wxView *pSender, wxObject *pHint = (wxObject *) NULL);

    CSCDocMDIChildFrame *GetMDIChildFrame()
    {
        return (CSCDocMDIChildFrame *) GetFrame();
    };

    void SetTitle_Tooltip(wxString title, wxString tooltip = "");
    wxString GetToolTip();

    virtual void OnDeactiveView(wxView * activeView);
    CSCBringupFrame *GetMainFrame();

    virtual void AddMenus()
    {
    };
    virtual void RemoveMenus()
    {
    };

	void setViewDataRadix(CSCBuCommon::EDataRadix i) { m_iDataRadixView = i; };
	CSCBuCommon::EDataRadix getViewDataRadix() { return m_iDataRadixView ; };


  protected:
    CSCDocMDIChildFrame * m_pChildFrame;
    static int m_iViews;
  private:
	CSCBuCommon::EDataRadix  m_iDataRadixView;
};


//-------------------------------------------------------------------------------
//              CSCBringupView 
//-------------------------------------------------------------------------------

class CSCBringupView:public CSCView
{
    DECLARE_DYNAMIC_CLASS(CSCBringupView)
  public:
    static int BringupViewCount()
    {
        return m_iBringupViews;
    }
  private:
    static int m_iBringupViews;

  public:

    CSCBringupView();
    ~CSCBringupView();

    bool OnCreate(wxDocument * pDoc, long lFlags);
    bool OnClose(bool pDeleteWindow = TRUE);
    void OnActivateView(bool bActivate, wxView * pActiveView,
                        wxView * pDeactiveView);
    void OnChangeFilename();
    virtual void OnDeactiveView(wxView * activeView);

    CSCTextEdit *GetTextEdit()
    {
        return m_pTextEdit;
    };

    void SetCursorStatus(long lPosCur);
    void ShowSendToolbar(bool bShow = true);
    void ShowComWizardToolbar(bool bShow = true);

    void AddMenus();
    void RemoveMenus();
    void SetCursorToStopPos(long lendpos);

  protected:
    void OnIdle(wxIdleEvent & event);

  private:

    CSCTextEdit * m_pTextEdit;

    long m_lPosCur;

    DECLARE_EVENT_TABLE()
};

#endif // !defined(AFX_BRINGUPVIEW_H__7A6246B7_32FE_4DCC_AF09_EA3532CF1E84__INCLUDED_)
