// PateDriverView.h: interface for the CSCPateDriverView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PATEDRIVERVIEW_H__1835848F_DB64_49A1_8410_C1F2B1147EA3__INCLUDED_)
#define AFX_PATEDRIVERVIEW_H__1835848F_DB64_49A1_8410_C1F2B1147EA3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramView.h"

//-------------------------------------------------------------------------------
//              CSCPateDriverView 
//-------------------------------------------------------------------------------

class CSCPateDriverView:public CSCDiagramView
{
    DECLARE_DYNAMIC_CLASS(CSCPateDriverView)

  public:
    CSCPateDriverView();
    virtual ~ CSCPateDriverView();
    virtual void OnMouseEvent(wxMouseEvent & event);

    virtual void SetFont();
};

//-------------------------------------------------------------------------------
//              CSCPateDriverDiagram 
//-------------------------------------------------------------------------------

class CSCPateDriverDiagram:public CSCDrawing
{
    DECLARE_DYNAMIC_CLASS(CSCPateDriverDiagram)

  public:
    CSCPateDriverDiagram();
    CSCPateDriverDiagram(wxView * v, wxMDIChildFrame * frame,
                         const wxPoint & pos, const wxSize & size,
                         long style);

    virtual void OnDraw(wxDC & dc);

  private:
      wxView * m_pwxView;
};

#endif // !defined(AFX_PATEDRIVERVIEW_H__1835848F_DB64_49A1_8410_C1F2B1147EA3__INCLUDED_)
