// Dpin96CntrResView.h: interface for the CSCDpin96CntrResView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DPIN96CNTRRESVIEW_H__9D6C2E01_BD32_4D60_AFA4_EE87A5AA1B25__INCLUDED_)
#define AFX_DPIN96CNTRRESVIEW_H__9D6C2E01_BD32_4D60_AFA4_EE87A5AA1B25__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramView.h"

class CSCDpin96CntrResDoc;


//-------------------------------------------------------------------------------
//              CSCDpin96CntrResView 
//-------------------------------------------------------------------------------

class CSCDpin96CntrResView:public CSCDiagramView
{
    DECLARE_DYNAMIC_CLASS(CSCDpin96CntrResView)

  public:
    CSCDpin96CntrResView();
    virtual ~ CSCDpin96CntrResView();
    virtual void OnMouseEvent(wxMouseEvent & event);
    void SetFont();

  private:
      bool m_bBoth;
};

//-------------------------------------------------------------------------------
//              CSCCentralDiagram 
//-------------------------------------------------------------------------------

class CSCCentralDiagram:public CSCDrawing
{
    DECLARE_DYNAMIC_CLASS(CSCCentralDiagram)

  public:
    CSCCentralDiagram();
    CSCCentralDiagram(wxView * v, wxMDIChildFrame * frame,
                      const wxPoint & pos, const wxSize & size, long style);

    virtual void OnDraw(wxDC & dc);
//    void OnMouseEvent(wxMouseEvent& event);

  private:
      wxView * m_pwxView;

//    DECLARE_EVENT_TABLE()
};

////////////////////////////////////////////////////////////////////////////////////////////////////////
//            CSCAdcCalSwitchDlg
class wxRadioBox;
class wxCheckBox;

class CSCAdcCalSwitchDlg:public wxDialog
{
  public:
    CSCAdcCalSwitchDlg(wxWindow * pParent, const wxString sTitle,
                       const wxString sLabel, bool bOn = true, bool bBoth =
                       false);

      virtual ~ CSCAdcCalSwitchDlg();

    bool IsOn()
    {
        return m_bOn;
    };
    bool IsBoth()
    {
        return m_bBoth;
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

    wxRadioBox * m_pRadioBox;
    wxCheckBox *m_pCheckBox;

    bool m_bOn;
    bool m_bBoth;
    wxString m_sLabel;

    DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCCentralDacValDlg 
//-------------------------------------------------------------------------------
//            

class CSCCentralDacValDlg:public CSCIntValDlg
{
  public:
    CSCCentralDacValDlg(CSCDpin96CntrResDoc *pDoc, wxWindow * pParent, const wxString sLabel,
                   const wxString sValue = "", const wxString sTitle =
                   "DAC Data", unsigned int uiMaxValue = 0xFFFF);

      virtual ~ CSCCentralDacValDlg();

  protected:

    //event handlers
    void OnOK(wxCommandEvent & event);

  private:
	  CSCDpin96CntrResDoc *m_pDoc;

      DECLARE_EVENT_TABLE()

};


#endif // !defined(AFX_DPIN96CNTRRESVIEW_H__9D6C2E01_BD32_4D60_AFA4_EE87A5AA1B25__INCLUDED_)
