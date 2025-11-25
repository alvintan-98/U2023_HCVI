// VIS16CompPanelDiagramView.cpp: implementation of the CSCVIS16CompPanelDiagramView class.
//
//////////////////////////////////////////////////////////////////////
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "VIS16CompPanelDiagramView.h"
#include "VIS16CompPanelDiagramDoc.h"
#include "Block.h"
#include <wx/gdicmn.h>
#include "InstVIS16.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
//===============================================================================
//              CSCVIS16CompPanelDiagramView 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCVIS16CompPanelDiagramView, CSCDiagramView)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCVIS16CompPanelDiagramView::CSCVIS16CompPanelDiagramView()
{
    m_pixelsX = 630;
    m_pixelsY = 560;
}

CSCVIS16CompPanelDiagramView::~CSCVIS16CompPanelDiagramView()
{

}

#include <wx/menu.h>
void
CSCVIS16CompPanelDiagramView::OnMouseEvent(wxMouseEvent & event)
{
    if(!event.LeftDClick()) return;
	
    wxPoint pt = event.GetPosition();
    wxPoint ptOrig = m_pDrawing->CalcUnscrolledPosition(pt);
	
    ptOrig.x = (int) (ptOrig.x / m_dScale);
    ptOrig.y = (int) (ptOrig.y / m_dScale);
	
    CSCBlock *pBlock = ((CSCVIS16CompPanelDiagramDoc *) GetDocument())->HitTest(ptOrig);
	
    if (pBlock == NULL)
        return;
	
    CSCBringupFrame *pMainFrame = GetMainFrame();
    CSCVIS16CompPanelDiagramDoc *pDoc = (CSCVIS16CompPanelDiagramDoc *) GetDocument();
	
    switch (pBlock->BlockType()) {
	case CSCBlock::BLK_WIDGET_DOUBLE:
		{
			CSCWidgetBlkDouble* pWidgetDouble = (CSCWidgetBlkDouble*) pBlock;
			wxString strVRange = ((CSCTextBlock*)pDoc->GetBlockPtr()[CSCVIS16CompPanelDiagramDoc::TEXT_VRANGE_VALUE])->GetString();
			wxString strIRange = ((CSCTextBlock*)pDoc->GetBlockPtr()[CSCVIS16CompPanelDiagramDoc::TEXT_IRANGE_VALUE])->GetString();

			int i;
			for(i=0; i < 4  && strVRange!=CSCVisChnl::sm_dVRangesStr[i]; i++);
			double dVRange = CSCVisChnl::sm_dRanges[i] * 1.15;

			for(i=0; i < 7  && strIRange!=CSCVisChnl::sm_dIRangesStr[i]; i++);
			double dIRange = CSCVisChnl::sm_dIRanges[i] * 1.15;
			
			if( pBlock == ( pDoc->GetBlockPtr()[CSCVIS16CompPanelDiagramDoc::BLOCK_WDG_VOH_V1] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetDouble->GetBlockDataStr());
				
				dlg.SetMinMaxDoubleVal("V", pDoc->GetDoubleFromWidgetBlkDouble(pWidgetDouble), -dVRange, dVRange);
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pDoc->VisChnlPtr()->setVOH(strVRange, dlg.GetDoubleValue());
					pDoc->SetDoubleToWidgetBlkDouble(pWidgetDouble, dlg.GetDoubleValue());
					pDoc->ComparatorOutput();
					m_pDrawing->Refresh();
				}
			}
			else if( pBlock == ( pDoc->GetBlockPtr()[CSCVIS16CompPanelDiagramDoc::BLOCK_WDG_VOL_V2] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetDouble->GetBlockDataStr());
				
				dlg.SetMinMaxDoubleVal("V", pDoc->GetDoubleFromWidgetBlkDouble(pWidgetDouble), -dVRange, dVRange);
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pDoc->VisChnlPtr()->setVOL(strVRange, dlg.GetDoubleValue());
					pDoc->SetDoubleToWidgetBlkDouble(pWidgetDouble, dlg.GetDoubleValue());
					pDoc->ComparatorOutput();
					m_pDrawing->Refresh();
				}
			}
			else if( pBlock == ( pDoc->GetBlockPtr()[CSCVIS16CompPanelDiagramDoc::BLOCK_WDG_IOH_I1] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetDouble->GetBlockDataStr());
				
				dlg.SetMinMaxDoubleVal("A", pDoc->GetDoubleFromWidgetBlkDouble(pWidgetDouble), -dIRange, dIRange);
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pDoc->VisChnlPtr()->setIOH(strIRange, dlg.GetDoubleValue());
					pDoc->SetDoubleToWidgetBlkDouble(pWidgetDouble, dlg.GetDoubleValue());
					pDoc->ComparatorOutput();
					m_pDrawing->Refresh();
				}
			}
			else if( pBlock == ( pDoc->GetBlockPtr()[CSCVIS16CompPanelDiagramDoc::BLOCK_WDG_IOL_I2] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetDouble->GetBlockDataStr());
				
				dlg.SetMinMaxDoubleVal("A", pDoc->GetDoubleFromWidgetBlkDouble(pWidgetDouble), -dIRange, dIRange);
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pDoc->VisChnlPtr()->setIOL(strIRange, dlg.GetDoubleValue());
					pDoc->SetDoubleToWidgetBlkDouble(pWidgetDouble, dlg.GetDoubleValue());
					pDoc->ComparatorOutput();
					m_pDrawing->Refresh();
				}
			}
		}
		break;
    default:
        assert(0);
        break;
    }
	
    event.Skip();
}

void
CSCVIS16CompPanelDiagramView::SetFont()
{
#ifdef __WXMSW__
	 m_Font = wxFont(12, 74, 90, 90, false, "Arial");
#else
	 m_Font = wxFont(12, 77, 90, 90, false, "Courier");
#endif
}


//===============================================================================
//              CSCVIS16CompPanelDiagram 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCVIS16CompPanelDiagram, CSCDrawing)

CSCVIS16CompPanelDiagram::CSCVIS16CompPanelDiagram()
{
}


CSCVIS16CompPanelDiagram::CSCVIS16CompPanelDiagram(wxView * v, wxMDIChildFrame * frame,
                                 const wxPoint & pos, const wxSize & size,
                                 long style):
CSCDrawing(v, frame, pos, size, style)
{
}

// Define the repainting behaviour
void
CSCVIS16CompPanelDiagram::OnDraw(wxDC & dc)
{
    if (m_pwxView)
        m_pwxView->OnDraw(&dc);
}
