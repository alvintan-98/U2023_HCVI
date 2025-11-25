// PateDriverView.cpp: implementation of the CSCPateDriverView class.
//
//////////////////////////////////////////////////////////////////////
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "Block.h"
#include <wx/gdicmn.h>
#include "PateDriverDoc.h"
#include "PateDriverView.h"
#include "VenusView.h"

#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif

//===============================================================================
//              CSCPateDriverView 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCPateDriverView, CSCDiagramView)

    CSCPateDriverView::CSCPateDriverView()
{
    m_pixelsX = 980;
    m_pixelsY = 460;
}

CSCPateDriverView::~CSCPateDriverView()
{
}

void
CSCPateDriverView::SetFont()
{
#ifdef __WXMSW__
    //m_Font = *wxNORMAL_FONT;
    m_Font = *wxSMALL_FONT;
#else
    m_Font = wxFont(6, wxTELETYPE, wxNORMAL, wxNORMAL, FALSE, "Courier");
#endif
}

#include <wx/menu.h>
void
CSCPateDriverView::OnMouseEvent(wxMouseEvent & event)
{
	if(!event.LeftDClick()) return;
	
    wxPoint pt = event.GetPosition();
    wxPoint ptOrig = m_pDrawing->CalcUnscrolledPosition(pt);

    //   ptOrig-= m_diagLeftTop;

    ptOrig.x = (int) (ptOrig.x / m_dScale);
    ptOrig.y = (int) (ptOrig.y / m_dScale);


    CSCBlock *pBlock = ((CSCPateDriverDoc *) GetDocument())->HitTest(ptOrig);

    if (pBlock == NULL)
        return;


    CSCPateDriverDoc *pDoc = (CSCPateDriverDoc *) GetDocument();
    wxString sLabel;

    switch (pBlock->BlockType()) {
     case CSCBlock::BLK_CPU_REG_EN:
     case CSCBlock::BLK_CPU_REG_SEL:
         {
             CSCCpuReg *pCpuReg = (CSCCpuReg *) pBlock;
             int iCrId = pCpuReg->CircuitId();

             if (iCrId == CSCDpin96PinElectronics::CR_HIZ_OVRD)
                 break;

             bool bState = pCpuReg->GetState();
             CSCCpuRegDlg dlgSwitch(GetMainFrame(), pCpuReg->GetTextStr(),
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
                                 pBus->GetBlockDataStr(), "CPU Bus",
                                 ((CSCDpin96PateDriver *) pDoc->
                                  GetDpin96Pate())->
                                 GetBusMaxValue((CSCDpin96PinElectronics::
                                                 ECpuRegister) pBus->
                                                CircuitId()));

             dlgBus.CenterOnParent();
             if (dlgBus.ShowModal() == wxID_OK) {
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());
                 wxString str = dlgBus.GetStrValue();

                 pDoc->SetCpuBusVal(pBus, str);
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
//              CSCPateDriverDiagram 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCPateDriverDiagram, CSCDrawing)

    CSCPateDriverDiagram::CSCPateDriverDiagram()
{
}


CSCPateDriverDiagram::CSCPateDriverDiagram(wxView * v,
                                           wxMDIChildFrame * frame,
                                           const wxPoint & pos,
                                           const wxSize & size, long style):
CSCDrawing(v, frame, pos, size, style)
{
}

// Define the repainting behaviour
void
CSCPateDriverDiagram::OnDraw(wxDC & dc)
{
    if (m_pwxView)
        m_pwxView->OnDraw(&dc);
}
