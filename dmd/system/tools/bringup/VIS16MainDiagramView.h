// VIS16MainDiagramView.h: interface for the CSCVIS16MainDiagramView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VIS16MAINDIAGRAMVIEW_H__41514740_2BBE_46F7_916C_DDCA47C94007__INCLUDED_)
#define AFX_VIS16MAINDIAGRAMVIEW_H__41514740_2BBE_46F7_916C_DDCA47C94007__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramView.h"

class CSCVIS16MainDiagramView : public CSCDiagramView  
{
	DECLARE_DYNAMIC_CLASS(CSCVIS16MainDiagramView)
		
public:
	CSCVIS16MainDiagramView();
	virtual ~ CSCVIS16MainDiagramView();
	virtual void OnMouseEvent(wxMouseEvent & event);
	
	virtual void SetFont();
};

//-------------------------------------------------------------------------------
//              CSCVIS16MainDiagram 
//-------------------------------------------------------------------------------

class CSCVIS16MainDiagram:public CSCDrawing
{
    DECLARE_DYNAMIC_CLASS(CSCVIS16MainDiagram)

  public:
    CSCVIS16MainDiagram();
    CSCVIS16MainDiagram(wxView * v, wxMDIChildFrame * frame, const wxPoint & pos,
                    const wxSize & size, long style);

    virtual void OnDraw(wxDC & dc);

  private:
      wxView * m_pwxView;
};

#endif // !defined(AFX_VIS16MAINDIAGRAMVIEW_H__41514740_2BBE_46F7_916C_DDCA47C94007__INCLUDED_)
