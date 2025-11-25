// BPMLogicEventAndOrView.h: interface for the CSCBPMLogicEventAndOrView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(BPM_LOGIC_EVENT_AND_OR_VIEW_H)
#define BPM_LOGIC_EVENT_AND_OR_VIEW_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramView.h"

class CSCBPMLogicEventAndOrView : public CSCDiagramView  
{
	DECLARE_DYNAMIC_CLASS(CSCBPMLogicEventAndOrView)
		
public:
	CSCBPMLogicEventAndOrView();
	virtual ~ CSCBPMLogicEventAndOrView();
	virtual void OnMouseEvent(wxMouseEvent & event);
	
	virtual void SetFont();
};

//-------------------------------------------------------------------------------
//              CSCBPMLogicEventAndOrDiagram 
//-------------------------------------------------------------------------------

class CSCBPMLogicEventAndOrDiagram:public CSCDrawing
{
    DECLARE_DYNAMIC_CLASS(CSCBPMLogicEventAndOrDiagram)

  public:
    CSCBPMLogicEventAndOrDiagram();

    virtual void OnDraw(wxDC & dc);

  private:
      wxView * m_pwxView;
};

#endif // !defined(BPM_LOGIC_EVENT_AND_OR_VIEW_H)
