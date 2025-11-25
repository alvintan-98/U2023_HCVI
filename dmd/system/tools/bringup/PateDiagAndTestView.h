// PateDiagAndTestView.h: interface for the CSCPateDiagAndTestView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PATEDIAGRAMANDTESTVIEW_H__D5C0DCCC_2809_47A3_8250_11DC3FEDD40F__INCLUDED_)
#define AFX_PATEDIAGRAMANDTESTVIEW_H__D5C0DCCC_2809_47A3_8250_11DC3FEDD40F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramView.h"

class CSCPateDiagAndTestView:public CSCDiagramView
{
    DECLARE_DYNAMIC_CLASS(CSCPateDiagAndTestView)

  public:
    CSCPateDiagAndTestView();
    virtual ~ CSCPateDiagAndTestView();
    virtual void OnMouseEvent(wxMouseEvent & event);

    virtual void SetFont();

};

//-------------------------------------------------------------------------------
//              CSCPateDiagAndTestDiagram 
//-------------------------------------------------------------------------------

class CSCPateDiagAndTestDiagram:public CSCDrawing
{
    DECLARE_DYNAMIC_CLASS(CSCPateDiagAndTestDiagram)

  public:
    CSCPateDiagAndTestDiagram();
    CSCPateDiagAndTestDiagram(wxView * v, wxMDIChildFrame * frame,
                              const wxPoint & pos, const wxSize & size,
                              long style);

    virtual void OnDraw(wxDC & dc);

  private:
      wxView * m_pwxView;
};

#endif // !defined(AFX_PATEDIAGRAMANDTESTVIEW_H__D5C0DCCC_2809_47A3_8250_11DC3FEDD40F__INCLUDED_)
