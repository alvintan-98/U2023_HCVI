// CSCPpmuView.cpp: implementation of the CSCPpmuView class.
//
//////////////////////////////////////////////////////////////////////

#ifdef BU_WXWIN_2_8
#include <wx/dcclient.h>
#endif

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "PpmuView.h"
#include "PpmuDoc.h"
#include "Block.h"
#include <wx/gdicmn.h>
#include "VenusView.h"

#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif

//===============================================================================
//              CSCPpmuView 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCPpmuView, CSCDiagramView)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCPpmuView::CSCPpmuView()
{
    m_pixelsX = 650;
    m_pixelsY = 300;
}

CSCPpmuView::~CSCPpmuView()
{
}

void
CSCPpmuView::SetFont()
{
#ifdef __WXMSW__
    //m_Font = *wxNORMAL_FONT;
    m_Font = *wxSMALL_FONT;
#else
    m_Font = wxFont(6, wxTELETYPE, wxNORMAL, wxNORMAL, FALSE, "Courier");
#endif
}


void
CSCPpmuView::OnMouseEvent(wxMouseEvent & event)
{
	if(!event.LeftDClick()) return;
	
    wxPoint pt = event.GetPosition();
    wxPoint ptOrig = m_pDrawing->CalcUnscrolledPosition(pt);

    //   ptOrig-= m_diagLeftTop;

    ptOrig.x = (int) (ptOrig.x / m_dScale);
    ptOrig.y = (int) (ptOrig.y / m_dScale);


    CSCBlock *pBlock = ((CSCPpmuDoc *) GetDocument())->HitTest(ptOrig);

    if (pBlock == NULL)
        return;


    CSCBringupFrame *pMainFrame = GetMainFrame();
    CSCPpmuDoc *pDoc = (CSCPpmuDoc *) GetDocument();
    wxString sLabel;

    switch (pBlock->BlockType()) {
     case CSCBlock::BLK_CPU_REG_EN:
     case CSCBlock::BLK_CPU_REG_SEL:
         {
             CSCCpuReg *pCpuReg = (CSCCpuReg *) pBlock;

             bool bState = pCpuReg->GetState();
             CSCCpuRegDlg dlgSwitch(pMainFrame, pCpuReg->GetTextStr(),
                                    bState);
             dlgSwitch.CenterOnParent();
             if (dlgSwitch.ShowModal() == wxID_OK) {
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());
                 bool bOn = dlgSwitch.IsOn();

                 pDoc->SetCpuRegState(pCpuReg, bOn);

                 m_pDrawing->Refresh();
             }
             break;
         }
     case CSCBlock::BLK_DAC:
         {
             CSCDac *pDac = (CSCDac *) pBlock;

             CSCPateDacDlg dlgDac(pDoc, pDac, GetMainFrame());

             dlgDac.CenterOnParent();
             if (dlgDac.ShowModal() == wxID_OK) {
                 m_pDrawing->Refresh();
             }
             break;
         }
     case CSCBlock::BLK_CPU_BUS:
         {
             CSCCpuBusBlue *pBus = (CSCCpuBusBlue *) pBlock;
             CSCIntValDlg dlgBus(GetMainFrame(), pBus->GetTextStr(),
                                 pBus->GetBlockDataStr(), "CPU Bus", 0xFF);

             dlgBus.CenterOnParent();
             if (dlgBus.ShowModal() == wxID_OK) {
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());
                 wxString str = dlgBus.GetStrValue();

                 pDoc->SetCpuBusVal(pBus, str);
                 m_pDrawing->Refresh();
             }
             break;
         }
     case CSCBlock::BLK_EXTERNAL_SIGNAL:
         {
             CSCExternalSvSignal *pSv = (CSCExternalSvSignal *) pBlock;

             wxClientDC dc(Drawing());

             dc.SetFont(GetFont());

             CSCCpuRegDlg dlgSwitch(pMainFrame, pSv->GetTextStr(),
                                    pSv->GetState() & 1);
             dlgSwitch.CenterOnParent();
             if (dlgSwitch.ShowModal() == wxID_OK) {
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());
                 bool bOn = dlgSwitch.IsOn();

                 pMainFrame->EnableDebug(false);
                 pDoc->setCpuRegister(CSCDpin96PinElectronics::CR_CPU_SV, bOn);
                 pMainFrame->EnableDebug(true);

                 pSv->SetState(bOn);

                 CSCPpmuSwitch *pChild0 =
                     (CSCPpmuSwitch *) pDoc->
                     GetArrayBlock(CSCPpmuDoc::SWITCH_SV);
                 pChild0->
                     SetState((CSCSwitchState::EState) bOn ? CSCSwitch::
                              SWITCHED_ON : CSCSwitch::SWITCHED_OFF);

                 CSCMux *pChild1 =
                     (CSCMux *) pDoc->GetArrayBlock(CSCPpmuDoc::MUX_SV);
                 pChild1->
                     SetState((CSCSwitchState::EState) bOn ? CSCSwitch::
                              SWITCHED_ON : CSCSwitch::SWITCHED_OFF);

                 m_pDrawing->Refresh();
             }
             break;
         }
     default:
         break;
    }

    event.Skip();
}


//===============================================================================
//              CSCPpmuDiagram 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCPpmuDiagram, CSCDrawing)

    CSCPpmuDiagram::CSCPpmuDiagram()
{
}


CSCPpmuDiagram::CSCPpmuDiagram(wxView * v, wxMDIChildFrame * frame,
                               const wxPoint & pos, const wxSize & size,
                               long style):
CSCDrawing(v, frame, pos, size, style)
{
}

// Define the repainting behaviour
void
CSCPpmuDiagram::OnDraw(wxDC & dc)
{
    if (m_pwxView)
        m_pwxView->OnDraw(&dc);
}
