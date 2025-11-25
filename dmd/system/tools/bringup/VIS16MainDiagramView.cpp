// VIS16MainDiagramView.cpp: implementation of the CSCVIS16MainDiagramView class.
//
//////////////////////////////////////////////////////////////////////
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "VIS16MainDiagramView.h"
#include "VIS16MainDiagramDoc.h"
#include "Block.h"
#include <wx/gdicmn.h>
#include "Resources_wdr.h"
#include "wx/dcclient.h"
#include "wx/window.h"
#include <wx/splitter.h>
#include <wx/spinctrl.h>
#include <wx/tglbtn.h>
#include "wx/filedlg.h"
#include "wx/button.h"
#include <wx/image.h>
#include "wx/dirdlg.h"
#include "wx/bmpbuttn.h"
#include "wx/palette.h"
#include "wx/frame.h"
#include "wx/dynarray.h"
#include "wx/combobox.h"
#include <wx/spinbutt.h>
#include "wx/choice.h"
#include "wx/stream.h"
#include <wx/statline.h>
#include "wx/msgdlg.h"
#include "memory.h"
#include "wx/valtext.h"
#include "wx/brush.h"
#include "wx/textdlg.h"
#include "wx/dcmemory.h"
#include "wx/listbox.h"
#include "wx/statbmp.h"
#include "wx/gdicmn.h"
#include "wx/colour.h"
#include <wx/treectrl.h>
#include "wx/icon.h"
#include "wx/validate.h"
#include "wx/textctrl.h"
#include "wx/menuitem.h"
#include "wx/region.h"
#include "wx/toplevel.h"
#include "math.h"
#include "wx/utils.h"
#include "wx/choicdlg.h"
#include "wx/dc.h"
#include "wx/scrolbar.h"
#include "wx/app.h"
#include "wx/toolbar.h"
#include "wx/cursor.h"
#include "wx/slider.h"
#include "wx/ctrlsub.h"
#include "wx/pen.h"
#include "wx/checklst.h"
#include "wx/stopwatch.h"
#include "wx/settings.h"
#include "wx/scrolwin.h"
#include "wx/dataobj.h"
#include "wx/stattext.h"
#include "wx/radiobox.h"
#include "wx/gdiobj.h"
#include "wx/bitmap.h"
#include "wx/dialog.h"
#include "wx/dcscreen.h"
#include "wx/module.h"
#include "wx/statbox.h"
#include "wx/statusbr.h"
#include "wx/containr.h"
#include "wx/radiobut.h"
#include "wx/sizer.h"
#include "wx/image.h"
#include "wx/layout.h"
#include "wx/font.h"
#include "wx/control.h"
#include "wx/cmndata.h"
#include <wx/grid.h>
#include <wx/toolbar.h>
#include <wx/listctrl.h>
#include "wx/dcprint.h"
#include "wx/thread.h"
#include "wx/checkbox.h"
#include "wx/gauge.h"
#include <wx/notebook.h>
#include "wx/string.h"
#include "InstVIS16.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
//===============================================================================
//              CSCDps16BlockDiagramView 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCVIS16MainDiagramView, CSCDiagramView)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCVIS16MainDiagramView::CSCVIS16MainDiagramView()
{
    m_pixelsX = 730;
    m_pixelsY = 580;
}

CSCVIS16MainDiagramView::~CSCVIS16MainDiagramView()
{

}

#include <wx/menu.h>
void
CSCVIS16MainDiagramView::OnMouseEvent(wxMouseEvent & event)
{
	if(!event.LeftDClick()) return;
	
    wxPoint pt = event.GetPosition();
    wxPoint ptOrig = m_pDrawing->CalcUnscrolledPosition(pt);
	
    ptOrig.x = (int) (ptOrig.x / m_dScale);
    ptOrig.y = (int) (ptOrig.y / m_dScale);
	
    CSCBlock *pBlock = ((CSCVIS16MainDiagramDoc *) GetDocument())->HitTest(ptOrig);
	
    if (pBlock == NULL)
        return;
	
    CSCBringupFrame *pMainFrame = GetMainFrame();
    CSCVIS16MainDiagramDoc *pDoc = (CSCVIS16MainDiagramDoc *) GetDocument();
	CSCVisChnl *pVisChnl = pDoc->VisChnlPtr();
    wxString sLabel;
	
	
	
    switch (pBlock->BlockType()) {
		
	case CSCBlock::BLK_WIDGET_COMBO:
		{
			CSCWidgetBlkCombo* pWidgetCombo = (CSCWidgetBlkCombo*) pBlock;
			
			if(pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_VRANGE] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetCombo->GetBlockDataStr(), pWidgetCombo->GetArrayPtr(), 
					pWidgetCombo->GetArrayElementsCount(),pWidgetCombo->GetComboValue() );
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					if((CSCVisChnl::EVRange)dlg.GetIntValue() == 
						CSCVisChnl::V60 && 
						(CSCVisChnl::EIRange)((CSCWidgetBlkCombo*)(pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_IRANGE]))->GetComboValue()==
						CSCVisChnl::I300m)
					{
						wxMessageBox("Following range combination is not allowed 60V, 300mA", 
							"Warning", wxOK | wxICON_EXCLAMATION , m_pDrawing);
					}
					else
					{
						pWidgetCombo->SetComboValue(dlg.GetIntValue());
						pDoc->VisChnlPtr()->setVRange((CSCVisChnl::EVRange)dlg.GetIntValue());
						m_pDrawing->Refresh();
					}
				}
			}
			else if(pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_VPOSSUPPLY] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetCombo->GetBlockDataStr(), pWidgetCombo->GetArrayPtr(), 
					pWidgetCombo->GetArrayElementsCount(),pWidgetCombo->GetComboValue() );
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pWidgetCombo->SetComboValue(dlg.GetIntValue());
					pDoc->VisChnlPtr()->setPosSupply((CSCVisChnl::ESupply)dlg.GetIntValue());
					m_pDrawing->Refresh();
				}
			}
			else if(pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_VNEGSUPPLY] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetCombo->GetBlockDataStr(), pWidgetCombo->GetArrayPtr(), 
					pWidgetCombo->GetArrayElementsCount(),pWidgetCombo->GetComboValue() );
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pWidgetCombo->SetComboValue(dlg.GetIntValue());
					pDoc->VisChnlPtr()->setNegSupply((CSCVisChnl::ESupply)dlg.GetIntValue());
					m_pDrawing->Refresh();
				}
			}
			else if(pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_OGT_HIGH] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetCombo->GetBlockDataStr(), pWidgetCombo->GetArrayPtr(), 
					pWidgetCombo->GetArrayElementsCount(),pWidgetCombo->GetComboValue() );
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					CSCVisChnl::EGateState eGate = (CSCVisChnl::EGateState)dlg.GetIntValue();
					
					pWidgetCombo->SetComboValue(eGate);
					pDoc->VisChnlPtr()->setOGateHigh(eGate);
					((CSCSwitch1 *)pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::SWITCH_HI_F_CHX])->SetState(eGate == CSCVisChnl::On);
					((CSCSwitch1 *)pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::SWITCH_HI_S_CHX])->SetState(eGate == CSCVisChnl::On);
					m_pDrawing->Refresh();
				}
			}
			else if(pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_OGT_LOW] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetCombo->GetBlockDataStr(), pWidgetCombo->GetArrayPtr(), 
					pWidgetCombo->GetArrayElementsCount(),pWidgetCombo->GetComboValue() );
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					CSCVisChnl::EGateState eGate = (CSCVisChnl::EGateState)dlg.GetIntValue();
					
					pWidgetCombo->SetComboValue(eGate);
					pDoc->VisChnlPtr()->setOGateLow((CSCVisChnl::EGateState)dlg.GetIntValue());
					((CSCSwitch1 *)pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::SWITCH_LO_S_CHX])->SetState(eGate == CSCVisChnl::On);
					m_pDrawing->Refresh();
				}
			}
			else if(pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_VGATE] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetCombo->GetBlockDataStr(), pWidgetCombo->GetArrayPtr(), 
					pWidgetCombo->GetArrayElementsCount(),pWidgetCombo->GetComboValue() );
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pWidgetCombo->SetComboValue(dlg.GetIntValue());
					pDoc->VisChnlPtr()->setVGate((CSCVisChnl::EGateState)dlg.GetIntValue());
					m_pDrawing->Refresh();
				}
			}
			else if(pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_IGATE] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetCombo->GetBlockDataStr(), pWidgetCombo->GetArrayPtr(), 
					pWidgetCombo->GetArrayElementsCount(),pWidgetCombo->GetComboValue() );
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pWidgetCombo->SetComboValue(dlg.GetIntValue());
					pDoc->VisChnlPtr()->setIGate((CSCVisChnl::EGateState)dlg.GetIntValue());
					m_pDrawing->Refresh();
				}
			}
			else if(pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_MGATE] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetCombo->GetBlockDataStr(), pWidgetCombo->GetArrayPtr(), 
					pWidgetCombo->GetArrayElementsCount(),pWidgetCombo->GetComboValue() );
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pWidgetCombo->SetComboValue(dlg.GetIntValue());
					pDoc->VisChnlPtr()->setMGate((CSCVisChnl::EGateState)dlg.GetIntValue());
					m_pDrawing->Refresh();
				}
			}
			else if(pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_IRANGE] ) )
			{
				
				CSCUserValueDlg dlg(pMainFrame, pWidgetCombo->GetBlockDataStr(), pWidgetCombo->GetArrayPtr(), 
					pWidgetCombo->GetArrayElementsCount(),pWidgetCombo->GetComboValue() );
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) 
				{
					const double eps = 1e-12;  // 1pA tolerance
					
					double IPosClamp = pDoc->VisChnlPtr()->getIPosClamp();
					double INegClamp = pDoc->VisChnlPtr()->getINegClamp();
					double dRange = CSCVisChnl::sm_dIRanges[(CSCVisChnl::EIRange)dlg.GetIntValue()];
					
					if( (CSCVisChnl::EVRange)((CSCWidgetBlkCombo*)(pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_VRANGE]))->GetComboValue()==
						CSCVisChnl::V60 && 
						(CSCVisChnl::EIRange)dlg.GetIntValue() ==
						CSCVisChnl::I300m)
					{
						wxMessageBox("Following range combination is not allowed 60V, 300mA", 
							"Warning", wxOK | wxICON_EXCLAMATION , m_pDrawing);
					}
					else if((IPosClamp + eps) < 0.0 || (IPosClamp - eps) > dRange ||
							(INegClamp + eps) < 0.0 || (INegClamp - eps) > dRange)
					{
						
						wxString msg; 
						if((IPosClamp + eps) < 0.0 || (IPosClamp - eps) > dRange)
							msg += wxString::Format("Current iPosLimit value %e A is out of range.\n", IPosClamp);

						if((INegClamp + eps) < 0.0 || (INegClamp - eps) > dRange)
							msg += wxString::Format("Current iNegLimit value %e A is out of range.\n", INegClamp);
						
						msg += wxString::Format("\nThe selected range is %e A.", dRange);
						
						wxMessageBox(msg, "Warning", wxOK | wxICON_EXCLAMATION , m_pDrawing);
					}
					else
					{
						pWidgetCombo->SetComboValue(dlg.GetIntValue());
						pDoc->VisChnlPtr()->setIClampRange((CSCVisChnl::EIRange)dlg.GetIntValue());
						m_pDrawing->Refresh();
					}
					
				}
			}
			else if(pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_SLEW_RATE] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetCombo->GetBlockDataStr(), pWidgetCombo->GetArrayPtr(), 
					pWidgetCombo->GetArrayElementsCount(),pWidgetCombo->GetComboValue() );
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pWidgetCombo->SetComboValue(dlg.GetIntValue());
					pDoc->VisChnlPtr()->setSlewRate((CSCVisChnl::ETiming)dlg.GetIntValue());
					m_pDrawing->Refresh();
				}
			}
			else if(pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_SETTLING_TIME] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetCombo->GetBlockDataStr(), pWidgetCombo->GetArrayPtr(), 
					pWidgetCombo->GetArrayElementsCount(),pWidgetCombo->GetComboValue() );
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pWidgetCombo->SetComboValue(dlg.GetIntValue());
					pDoc->VisChnlPtr()->setSettlingTime((CSCVisChnl::ETiming)dlg.GetIntValue());
					m_pDrawing->Refresh();
				}
			}
			
		 }
		 break;
		 
	case CSCBlock::BLK_WIDGET_DOUBLE:
		{
			CSCWidgetBlkDouble* pWidgetDouble = (CSCWidgetBlkDouble*) pBlock;
			
			if( pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::WIDGET_BLK_TIME] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetDouble->GetBlockDataStr(), NULL, 0, 0, "Start Soft Pulse");
				dlg.SetMinMaxDoubleVal("S", pDoc->GetDoubleFromWidgetBlkDouble(pWidgetDouble));
				dlg.CenterOnParent();
				wxButton *pButtonOK = (wxButton *) dlg.FindWindow(ID_BUTTON_OK);
				pButtonOK->SetLabel("Start");
				
				if (dlg.ShowModal() == wxID_OK) {
					pDoc->SetDoubleToWidgetBlkDouble(pWidgetDouble, dlg.GetDoubleValue());
					m_pDrawing->Refresh();
				}
			}
			else if( pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_IPOSLIMIT] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetDouble->GetBlockDataStr());
				int iRange = ((CSCWidgetBlkCombo*)pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_IRANGE])->GetComboValue();
				
				dlg.SetMinMaxDoubleVal("A", pDoc->GetDoubleFromWidgetBlkDouble(pWidgetDouble), 0, CSCVisChnl::sm_dIRanges[iRange]);
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pDoc->VisChnlPtr()->setIPosClamp(dlg.GetDoubleValue());
					pDoc->SetDoubleToWidgetBlkDouble(pWidgetDouble, dlg.GetDoubleValue());
					m_pDrawing->Refresh();
				}
			}
			else if( pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_INEGLIMIT] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetDouble->GetBlockDataStr());
				int iRange = ((CSCWidgetBlkCombo*)pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_IRANGE])->GetComboValue();
				
				dlg.SetMinMaxDoubleVal("A", pDoc->GetDoubleFromWidgetBlkDouble(pWidgetDouble), -CSCVisChnl::sm_dIRanges[iRange], 0);
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pDoc->VisChnlPtr()->setINegClamp(dlg.GetDoubleValue());
					pDoc->SetDoubleToWidgetBlkDouble(pWidgetDouble, dlg.GetDoubleValue());
					m_pDrawing->Refresh();
				}
			}
			else if( pBlock == ( pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::BLOCK_WIDGET_OUTPUT_VOLTAGE] ) )
			{
				CSCUserValueDlg dlg(pMainFrame, pWidgetDouble->GetBlockDataStr());
				
				dlg.SetMinMaxDoubleVal("V", pDoc->GetDoubleFromWidgetBlkDouble(pWidgetDouble), -60.0, 60.0);
				dlg.CenterOnParent();
				if (dlg.ShowModal() == wxID_OK) {
					pDoc->VisChnlPtr()->setVForce(dlg.GetDoubleValue());
					pDoc->SetDoubleToWidgetBlkDouble(pWidgetDouble, dlg.GetDoubleValue());
					m_pDrawing->Refresh();
				}
			}
		}
		break;
		
	case CSCBlock::BLK_SWITCH:
		if (pBlock ==  pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::SWITCH_100R_H] || 
			pBlock ==  pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::SWITCH_100R_L]  ) 
		{
			CSCSwitch *pSwitch = (CSCSwitch *) pBlock;
			
			sLabel = pSwitch->GetTextStr();
			
			bool bState = pSwitch->GetState() == CSCSwitch::SWITCHED_ON;
			
			CSCSwitchDlg dlgSwitch(pMainFrame, sLabel, bState);
			
			dlgSwitch.CenterOnParent();
			if (dlgSwitch.ShowModal() == wxID_OK) {
				bool bOn = dlgSwitch.IsOn();
				
				pVisChnl->setLinkFS(bOn);
				
				((CSCSwitch *)pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::SWITCH_100R_H])->SetState(bOn);
				((CSCSwitch *)pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::SWITCH_100R_L])->SetState(bOn);
                m_pDrawing->Refresh();
			}
		}
		else if (pBlock ==  pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::SWITCH_CLAMP_H] || 
			pBlock ==  pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::SWITCH_CLAMP_L]  ) 
		{
			CSCSwitch *pSwitch = (CSCSwitch *) pBlock;
			
			sLabel = pSwitch->GetTextStr();
			
			bool bState = pSwitch->GetState() == CSCSwitch::SWITCHED_ON;
			
			CSCSwitchDlg dlgSwitch(pMainFrame, sLabel, bState);
			
			dlgSwitch.CenterOnParent();
			if (dlgSwitch.ShowModal() == wxID_OK) {
				bool bOn = dlgSwitch.IsOn();
				
				pVisChnl->setLinkFS(bOn);
				
				((CSCSwitch *)pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::SWITCH_CLAMP_H])->SetState(bOn);
				((CSCSwitch *)pDoc->GetBlockPtr()[CSCVIS16MainDiagramDoc::SWITCH_CLAMP_L])->SetState(bOn);
                m_pDrawing->Refresh();
			}
		}
		break;
	default:
		break;
    }
    event.Skip();
}

void
CSCVIS16MainDiagramView::SetFont()
{
#ifdef __WXMSW__
	 m_Font = wxFont(8, 74, 90, 90, false, "Arial");
#else
	 m_Font = wxFont(8, 77, 90, 92, false, "Courier");
#endif
}


//===============================================================================
//              CSCVIS16MainDiagram 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCVIS16MainDiagram, CSCDrawing)

CSCVIS16MainDiagram::CSCVIS16MainDiagram()
{
}


CSCVIS16MainDiagram::CSCVIS16MainDiagram(wxView * v, wxMDIChildFrame * frame,
                                 const wxPoint & pos, const wxSize & size,
                                 long style):
CSCDrawing(v, frame, pos, size, style)
{
}

// Define the repainting behaviour
void
CSCVIS16MainDiagram::OnDraw(wxDC & dc)
{
    if (m_pwxView)
        m_pwxView->OnDraw(&dc);
}

