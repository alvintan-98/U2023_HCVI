// PateComparatorView.h: interface for the CSCPateComparatorView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PATECOMPARATORVIEW_H__8F19FA7A_ECBE_4EA9_A36D_52C6A0101ABE__INCLUDED_)
#define AFX_PATECOMPARATORVIEW_H__8F19FA7A_ECBE_4EA9_A36D_52C6A0101ABE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramView.h"

//-------------------------------------------------------------------------------
//              CSCPateComparatorView 
//-------------------------------------------------------------------------------


class CSCPateComparatorView:public CSCDiagramView
{
    DECLARE_DYNAMIC_CLASS(CSCPateComparatorView)

  public:
    CSCPateComparatorView();
    virtual ~ CSCPateComparatorView();
    virtual void OnMouseEvent(wxMouseEvent & event);

    virtual void SetFont();

};

//-------------------------------------------------------------------------------
//              CSCPateComparatorDiagram 
//-------------------------------------------------------------------------------

class CSCPateComparatorDiagram:public CSCDrawing
{
    DECLARE_DYNAMIC_CLASS(CSCPateComparatorDiagram)

  public:
    CSCPateComparatorDiagram();
    CSCPateComparatorDiagram(wxView * v, wxMDIChildFrame * frame,
                             const wxPoint & pos, const wxSize & size,
                             long style);

    virtual void OnDraw(wxDC & dc);

  private:
      wxView * m_pwxView;
};


#endif // !defined(AFX_PATECOMPARATORVIEW_H__8F19FA7A_ECBE_4EA9_A36D_52C6A0101ABE__INCLUDED_)
