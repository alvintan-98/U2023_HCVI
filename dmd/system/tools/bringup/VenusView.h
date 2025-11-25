// VenusView.h: interface for the CSCVenusView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VENUSVIEW_H__5AC8557F_9B7A_4B4E_9A4E_EF26428ADB7F__INCLUDED_)
#define AFX_VENUSVIEW_H__5AC8557F_9B7A_4B4E_9A4E_EF26428ADB7F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramView.h"

//-------------------------------------------------------------------------------
//              CSCVenusView 
//-------------------------------------------------------------------------------

class CSCVenusView:public CSCDiagramView
{
    DECLARE_DYNAMIC_CLASS(CSCVenusView)

  public:
    CSCVenusView();
    virtual ~ CSCVenusView();
    virtual void OnMouseEvent(wxMouseEvent & event);    //AA  

    virtual void SetFont();
};

//-------------------------------------------------------------------------------
//              CSCVenusDiagram 
//-------------------------------------------------------------------------------

class CSCVenusDiagram:public CSCDrawing
{
    DECLARE_DYNAMIC_CLASS(CSCVenusDiagram)

  public:
    CSCVenusDiagram();
    CSCVenusDiagram(wxView * v, wxMDIChildFrame * frame, const wxPoint & pos,
                    const wxSize & size, long style);

    virtual void OnDraw(wxDC & dc);
//    void OnMouseEvent(wxMouseEvent& event);

  private:
      wxView * m_pwxView;

//    DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCDacLevelDlg 
//-------------------------------------------------------------------------------
class wxTextCtrl;
class wxStaticText;
class CSCPateDoc;
class CSCDac;

class CSCDacLevelDlg:public wxDialog
{
  public:
    CSCDacLevelDlg(CSCPateDoc * pDoc, CSCDac * pBlock, wxWindow * pParent,
                   const wxString sLabel, int iVoltageRange,
                   const wxString sValue = "", const wxString sTitle =
                   "DAC Level");

      virtual ~ CSCDacLevelDlg();

    wxString GetValue()
    {
        return m_sValue;
    };

  protected:
    void SetInitialSettings();

    //event handlers
    void OnOK(wxCommandEvent & event);
    void OnCancel(wxCommandEvent & event);

  private:
    wxSizer * SetDialogItems(wxWindow * parent, bool call_fit =
                             TRUE, bool set_sizer = TRUE);

  private:
    CSCPateDoc * m_pDoc;
    CSCDac *m_pBlock;

    wxRadioBox *m_pRadioBox;
    wxTextCtrl *m_pTxtValue;
    wxStaticText *m_pStLabel;

    int m_iVoltageRange;
    wxString m_sLabel;
    wxString m_sValue;

    DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCPateDacDlg 
//-------------------------------------------------------------------------------
class wxTextCtrl;
class wxStaticText;
class CSCPateDoc;
class CSCDac;

class CSCPateDacDlg:public wxDialog
{
  public:
    CSCPateDacDlg(CSCPateDoc * pDoc,
                  CSCDac * pBlock,
                  wxWindow * pParent, const wxString sTitle = "DAC Level");

      virtual ~ CSCPateDacDlg();

    wxString GetValue()
    {
        return m_sValue;
    };

  protected:
    void SetInitialSettings();

    //event handlers
    void OnOK(wxCommandEvent & event);
    void OnCancel(wxCommandEvent & event);

  private:
    wxSizer * SetDialogItems(wxWindow * parent, bool call_fit =
                             TRUE, bool set_sizer = TRUE);

  private:
    CSCPateDoc * m_pDoc;
    CSCDac *m_pBlock;

    wxRadioBox *m_pRadioBox;
    wxTextCtrl *m_pTxtValue;
    wxStaticText *m_pStLabel;

    int m_iVoltageRange;
    wxString m_sLabel;
    wxString m_sValue;

    unsigned int m_uiValue;

    DECLARE_EVENT_TABLE()
};

#endif // !defined(AFX_VENUSVIEW_H__5AC8557F_9B7A_4B4E_9A4E_EF26428ADB7F__INCLUDED_)
