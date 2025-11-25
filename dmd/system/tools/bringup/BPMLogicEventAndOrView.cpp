// BPMLogicEventAndOrView.cpp: implementation of the CSCBPMLogicEventAndOrView class.
//
//////////////////////////////////////////////////////////////////////
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BPMLogicEventAndOrView.h"
#include "BPMLogicEventAndOrDoc.h"
#include "Block.h"
#include <wx/gdicmn.h>
#include "vector"
#include "CSCBpmDiagSetGet.h"
#include "string"
#include "map"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
//===============================================================================
//              CSCBPMLogicEventAndOrView 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCBPMLogicEventAndOrView, CSCDiagramView)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCBPMLogicEventAndOrView::CSCBPMLogicEventAndOrView()
{
    m_pixelsX = 1025;
    m_pixelsY = 520;
}

CSCBPMLogicEventAndOrView::~CSCBPMLogicEventAndOrView()
{

}

#include <wx/menu.h>
void
CSCBPMLogicEventAndOrView::OnMouseEvent(wxMouseEvent & event)
{
	if(!event.LeftUp()) return;
	
    wxPoint pt = event.GetPosition();
    wxPoint ptOrig = m_pDrawing->CalcUnscrolledPosition(pt);
	
    ptOrig.x = (int) (ptOrig.x / m_dScale);
    ptOrig.y = (int) (ptOrig.y / m_dScale);
	
    CSCBlock *pBlock = ((CSCBPMLogicEventAndOrDoc *) GetDocument())->HitTest(ptOrig);
	
    if (pBlock == NULL)
        return;
	
    CSCBPMLogicEventAndOrDoc *pDoc = (CSCBPMLogicEventAndOrDoc *) GetDocument();
	
    if(pBlock->BlockType() == CSCBlock::BLK_SWITCH){
        CSCSwitch2 *pSwitch = (CSCSwitch2 *) pBlock;
        
        bool bState = pSwitch->GetState() == CSCSwitch::SWITCHED_ON;

		pDoc->SetSwitchState(pSwitch, !bState);          
        m_pDrawing->Refresh();
	}
}

void
CSCBPMLogicEventAndOrView::SetFont()
{
#ifdef __WXMSW__
    //m_Font = *wxNORMAL_FONT;
    m_Font = *wxSMALL_FONT;
#else
    m_Font = wxFont(6, wxTELETYPE, wxNORMAL, wxNORMAL, FALSE, "Courier");
#endif
}


//===============================================================================
//              CSCBPMLogicEventAndOrDiagram 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCBPMLogicEventAndOrDiagram, CSCDrawing)

CSCBPMLogicEventAndOrDiagram::CSCBPMLogicEventAndOrDiagram()
{
}


// Define the repainting behaviour
void
CSCBPMLogicEventAndOrDiagram::OnDraw(wxDC & dc)
{
    if (m_pwxView)
        m_pwxView->OnDraw(&dc);
}
