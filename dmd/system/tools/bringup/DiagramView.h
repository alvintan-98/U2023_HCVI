// DiagramView.h: interface for the CSCDiagramView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DIAGRAMVIEW_H__B80A7696_9D0C_4DCC_9853_935F01E80B84__INCLUDED_)
#define AFX_DIAGRAMVIEW_H__B80A7696_9D0C_4DCC_9853_935F01E80B84__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "BringupView.h"

#ifdef BU_WXWIN_2_8
#include <wx/pen.h>
#include <wx/brush.h>
#endif

class CSCDrawing;
class wxMDIChildFrame;

//-------------------------------------------------------------------------------
//              CSCDiagramView 
//-------------------------------------------------------------------------------

class CSCDiagramView:public CSCView
{
    DECLARE_DYNAMIC_CLASS(CSCDiagramView)

  public:
    CSCDiagramView();
    virtual ~ CSCDiagramView();

  public:
    static int DiagramViewCount()
    {
        return m_iDiagramViews;
    }
    virtual bool OnCreate(wxDocument * pDoc, long WXUNUSED(flags));
    virtual void OnActivateView(bool bActivate, wxView * pActiveView,
                                wxView * pDeactiveView);
    virtual bool OnClose(bool pDeleteWindow = TRUE);
    virtual void OnDraw(wxDC * pDc);
    virtual void OnDeactiveView(wxView * activeView);

    virtual CSCDrawing *CreateDrawing(wxView * view,
                                      wxMDIChildFrame * parent);

    virtual void DiagramZoom(int iZoomSel, double dScale);     
    void SetPixels(int x, int y)
    {
        m_pixelsX = x;
        m_pixelsY = y;
    }                           //AA.

    CSCDrawing *Drawing()
    {
        return m_pDrawing;
    };

	void Refresh();

    const wxFont & GetFont()
    {
        return m_Font;
    };
    
	virtual void SetFont();
	
	virtual wxColor GetBackgroundColour(){return wxColor(234, 234, 234);};
		
    virtual void OnMouseEvent(wxMouseEvent & event)
    {
        assert(false);
    };                          //AA  

    void AddMenus();
    void RemoveMenus();

	double GetScale(){return m_dScale;};

  protected:
    void SetScrollbars();       
    virtual double LocalScale(double dGlobalScale){return dGlobalScale;};

    // void ChooseFont(wxFont& pFont);

  protected:
    CSCDrawing * m_pDrawing;
    double m_dScale;            //AA.  
    int m_iZoomSel;
    int m_pixelsX;
    int m_pixelsY;
    wxFont m_Font;
    wxPen m_Pen;
    wxBrush m_Brush;

  private:
    static int m_iDiagramViews;
};


//-------------------------------------------------------------------------------
//              CSCDrawing 
//-------------------------------------------------------------------------------

class CSCDrawing:public wxScrolledWindow
{
    DECLARE_DYNAMIC_CLASS(CSCDrawing)

  public:
    CSCDrawing();
    CSCDrawing(wxView * v, wxMDIChildFrame * frame, const wxPoint & pos,
               const wxSize & size, long style);

    virtual void OnDraw(wxDC & dc);
    void OnMouseEvent(wxMouseEvent & event);

#if defined(__WXMSW__)
	void OnScrollwin(wxScrollWinEvent& event);
#endif

    void ResetViewPtr()
    {
        m_pwxView = NULL;
    };

  private:
    wxView * m_pwxView;

    DECLARE_EVENT_TABLE()
};



////////////////////////////////////////////////////////////////////////////////////////////////////////
//            CSCSwitchDlg
class wxRadioBox;

class CSCSwitchDlg:public wxDialog
{
  public:
    CSCSwitchDlg(wxWindow * pParent, const wxString sLabel, bool bOn =
                 true, const wxString sTitle = "Switch");

      virtual ~ CSCSwitchDlg();

    bool IsOn()
    {
        return m_bOn;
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

    bool m_bOn;
    wxString m_sLabel;

    DECLARE_EVENT_TABLE()
};

////////////////////////////////////////////////////////////////////////////////////////////////////////
//            CSCCpuRegDlg
class wxRadioBox;

class CSCCpuRegDlg:public wxDialog
{
  public:
    CSCCpuRegDlg(wxWindow * pParent, const wxString sLabel, bool bOn =
                 true, const wxString sTitle = "CPU Register");

      virtual ~ CSCCpuRegDlg();

    bool IsOn()
    {
        return m_bOn;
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

    bool m_bOn;
    wxString m_sLabel;

    DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCValDlg 
//-------------------------------------------------------------------------------
//  
class wxTextCtrl;
class wxStaticText;
class CSCCentralDoc;
class CSCCentralDac;
class wxBoxSizer;

class CSCValDlg : public wxDialog
{
public:
	CSCValDlg(wxWindow * pParent, const wxString sLabel,
                           const wxString sValue, const wxString sTitle);
	virtual ~CSCValDlg() { };

	wxString GetStrValue() { return m_sValue; };

protected:
    virtual void SetInitialSettings();

private:
    wxSizer * SetDialogItems(wxWindow * parent, bool call_fit =
                             TRUE, bool set_sizer = TRUE);

protected:
    wxBoxSizer * m_pTopSizer;
    wxTextCtrl *m_pTxtValue;
    wxStaticText *m_pStLabel;

    wxString m_sLabel;
    wxString m_sValue;
};

//-------------------------------------------------------------------------------
//              CSCIntValDlg 
//-------------------------------------------------------------------------------
//            
class CSCIntValDlg:public CSCValDlg
{
  public:
    CSCIntValDlg(wxWindow * pParent, const wxString sLabel,
                 const wxString sValue = "", const wxString sTitle =
                 "DAC Data", unsigned int uiMaxValue = 0xFFFF);

    virtual ~ CSCIntValDlg();

    unsigned int GetIntValue()
    {
        return m_uiValue;
    };

  protected:
    //event handlers
    void OnOK(wxCommandEvent & event);
    void OnCancel(wxCommandEvent & event);

  protected:
    unsigned int m_uiMaxValue;
    unsigned int m_uiValue;

    DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCDoubleValDlg 
//-------------------------------------------------------------------------------
//            
class CSCDoubleValDlg:public CSCValDlg
{
  public:
    CSCDoubleValDlg(wxWindow * pParent, const wxString sLabel,
                 const wxString sValue = "", const wxString sTitle =
                 "DAC Data", double dMaxValue = 6.0);

    virtual ~ CSCDoubleValDlg();

    double GetDoubleValue()
    {
        return m_dValue;
    };

  protected:
    //event handlers
    void OnOK(wxCommandEvent & event);
    void OnCancel(wxCommandEvent & event);

  protected:
    double m_dMaxValue;
    double m_dValue;

    DECLARE_EVENT_TABLE()
};

//---------------------------------------------------------------
//       CSCUserValueDlg
//---------------------------------------------------------------
class wxComboBox;

class CSCUserValueDlg:public wxDialog
{
public:
	CSCUserValueDlg(wxWindow * pParent, const wxString sLabel, wxString* psComboArray = NULL,
		int iComboNamesCount = 0, int iInitValue = 0, const wxString sTitle = "User Value");
	
	virtual ~ CSCUserValueDlg();

	void SetInitialSettings(wxWindow * pParent, const wxString sLabel, wxString* psComboArray, int iComboNamesCount, int iValue);
	double GetDoubleValue() { return m_dValue; };
	int GetIntValue();

	void SetMinMaxDoubleVal(wxString sMeasure, double dInitValue, double dMin = 0.0, double dMax = 0x40000000);
	
    void OnOK(wxCommandEvent & event);
    void OnCancel(wxCommandEvent & event);


private:
	 wxStaticText *m_pLabel;
    wxTextCtrl *m_pTextCtrlValue;
	 wxComboBox *m_pComboValue;
	 
    wxSizer *SetDialogItems(wxWindow * parent, bool call_fit =
                            TRUE, bool set_sizer = TRUE);

	 double m_dValue;
	 double m_dMinValue;
	 double m_dMaxValue;
	 wxString m_sMeasure;

	DECLARE_EVENT_TABLE()
};

#endif // !defined(AFX_DIAGRAMVIEW_H__B80A7696_9D0C_4DCC_9853_935F01E80B84__INCLUDED_)
