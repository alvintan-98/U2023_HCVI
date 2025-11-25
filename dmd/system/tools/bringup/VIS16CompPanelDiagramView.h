// VIS16CompPanelDiagramView.h: interface for the CSCVIS16CompPanelDiagramView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VIS16COMPPANELDIAGRAMVIEW_H__77B54917_3C82_4393_9D81_F2D1043E4F33__INCLUDED_)
#define AFX_VIS16COMPPANELDIAGRAMVIEW_H__77B54917_3C82_4393_9D81_F2D1043E4F33__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramView.h"

class CSCVIS16CompPanelDiagramView : public CSCDiagramView  
{
	DECLARE_DYNAMIC_CLASS(CSCVIS16CompPanelDiagramView)
		
public:
	CSCVIS16CompPanelDiagramView();
	virtual ~ CSCVIS16CompPanelDiagramView();
	virtual void OnMouseEvent(wxMouseEvent & event);
	
	virtual void SetFont();
};

//-------------------------------------------------------------------------------
//              CSCVIS16CompPanelDiagram 
//-------------------------------------------------------------------------------

class CSCVIS16CompPanelDiagram:public CSCDrawing
{
    DECLARE_DYNAMIC_CLASS(CSCVIS16CompPanelDiagram)

  public:
    CSCVIS16CompPanelDiagram();
    CSCVIS16CompPanelDiagram(wxView * v, wxMDIChildFrame * frame, const wxPoint & pos,
                    const wxSize & size, long style);

    virtual void OnDraw(wxDC & dc);

  private:
      wxView * m_pwxView;
};

#endif // !defined(AFX_VIS16COMPPANELDIAGRAMVIEW_H__77B54917_3C82_4393_9D81_F2D1043E4F33__INCLUDED_)
