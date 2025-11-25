// PpmuView.h: interface for the CSCPpmuView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PpmuVIEW_H__5AC8557F_9B7A_4B4E_9A4E_EF26428ADB7F__INCLUDED_)
#define AFX_PpmuVIEW_H__5AC8557F_9B7A_4B4E_9A4E_EF26428ADB7F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramView.h"

//-------------------------------------------------------------------------------
//              CSCPpmuView 
//-------------------------------------------------------------------------------

class CSCPpmuView:public CSCDiagramView
{
    DECLARE_DYNAMIC_CLASS(CSCPpmuView)

  public:
    CSCPpmuView();
    virtual ~ CSCPpmuView();
    virtual void OnMouseEvent(wxMouseEvent & event);    //AA  

    virtual void SetFont();
};

//-------------------------------------------------------------------------------
//              CSCPpmuDiagram 
//-------------------------------------------------------------------------------

class CSCPpmuDiagram:public CSCDrawing
{
    DECLARE_DYNAMIC_CLASS(CSCPpmuDiagram)

  public:
    CSCPpmuDiagram();
    CSCPpmuDiagram(wxView * v, wxMDIChildFrame * frame, const wxPoint & pos,
                   const wxSize & size, long style);

    virtual void OnDraw(wxDC & dc);
//    void OnMouseEvent(wxMouseEvent& event);

  private:
      wxView * m_pwxView;

    //DECLARE_EVENT_TABLE()
};



#endif // !defined(AFX_PpmuVIEW_H__5AC8557F_9B7A_4B4E_9A4E_EF26428ADB7F__INCLUDED_)
