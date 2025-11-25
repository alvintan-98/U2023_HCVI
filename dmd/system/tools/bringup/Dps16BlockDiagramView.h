// Dps16BlockDiagramView.h: interface for the CSCDps16BlockDiagramView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DPS16BLOCKDIAGRAMVIEW_H__98A281B1_D6BB_4AC4_B051_BEEB1ACE3850__INCLUDED_)
#define AFX_DPS16BLOCKDIAGRAMVIEW_H__98A281B1_D6BB_4AC4_B051_BEEB1ACE3850__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramView.h"

class CSCDps16BlockDiagramView : public CSCDiagramView  
{
	DECLARE_DYNAMIC_CLASS(CSCDps16BlockDiagramView)

  public:
    CSCDps16BlockDiagramView();
    virtual ~ CSCDps16BlockDiagramView();
    virtual void OnMouseEvent(wxMouseEvent & event);

    virtual void SetFont();
	virtual wxColor GetBackgroundColour(){return *wxWHITE;};
};

//-------------------------------------------------------------------------------
//              CSCDps16BlockDiagram 
//-------------------------------------------------------------------------------

class CSCDps16BlockDiagram:public CSCDrawing
{
    DECLARE_DYNAMIC_CLASS(CSCDps16BlockDiagram)

  public:
    CSCDps16BlockDiagram();
    virtual void OnDraw(wxDC & dc);

  private:
      wxView * m_pwxView;
};

//---------------------------------------------------------------
//       CSCSetCurrentRangeDlg
//---------------------------------------------------------------

class CSCSetCurrentRangeDlg:public wxDialog
{
public:
	CSCSetCurrentRangeDlg(wxWindow * pParent, const wxString strRange, 
								const wxString sTitle = "Set Range");
	virtual ~ CSCSetCurrentRangeDlg();

	void SetInitialSettings(const wxString strRange);

    void OnOK(wxCommandEvent & event);
    void OnCancel(wxCommandEvent & event);

private:
    wxStaticText * m_pRange;
    wxSizer *SetDialogItems(wxWindow * parent, bool call_fit =
                            TRUE, bool set_sizer = TRUE);

	DECLARE_EVENT_TABLE()
};

#endif // !defined(AFX_DPS16BLOCKDIAGRAMVIEW_H__98A281B1_D6BB_4AC4_B051_BEEB1ACE3850__INCLUDED_)
