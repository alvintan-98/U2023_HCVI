// PateDiagAndTestView.cpp: implementation of the CSCPateDiagAndTestView class.
//
//////////////////////////////////////////////////////////////////////

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "Block.h"
#include <wx/gdicmn.h>
#include "PateDiagAndTestDoc.h"
#include "PateDiagAndTestView.h"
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
#include "VenusView.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC_CLASS(CSCPateDiagAndTestView, CSCDiagramView)

    CSCPateDiagAndTestView::CSCPateDiagAndTestView()
{
    m_pixelsX = 900;
    m_pixelsY = 450;
}

CSCPateDiagAndTestView::~CSCPateDiagAndTestView()
{
}

void
CSCPateDiagAndTestView::SetFont()
{
    m_Font = wxFont(10, wxTELETYPE, wxNORMAL, wxNORMAL, FALSE, "Courier");
}

#include <wx/menu.h>
void
CSCPateDiagAndTestView::OnMouseEvent(wxMouseEvent & event)
{
	if(!event.LeftDClick()) return;
	
    wxPoint pt = event.GetPosition();
    wxPoint ptOrig = m_pDrawing->CalcUnscrolledPosition(pt);

    ptOrig.x = (int) (ptOrig.x / m_dScale);
    ptOrig.y = (int) (ptOrig.y / m_dScale);

    CSCPateDiagAndTestDoc *pDoc = (CSCPateDiagAndTestDoc *) GetDocument();
    CSCBlock *pBlock = pDoc->HitTest(ptOrig);

    if (pBlock == NULL)
        return;


    wxString sLabel;

    switch (pBlock->BlockType()) {
     case CSCBlock::BLK_CPU_REG_EN:
     case CSCBlock::BLK_CPU_REG_SEL:
         {
             CSCCpuReg *pCpuReg = (CSCCpuReg *) pBlock;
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
                                 pBus->GetBlockDataStr(), "CPU Bus", 0xF);

             dlgBus.CenterOnParent();
             if (dlgBus.ShowModal() == wxID_OK) {
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());
                 wxString str = dlgBus.GetStrValue();

                 ((CSCMultiMux*)pDoc->GetBlockPtr()[CSCPateDiagAndTestDoc::MUX15IN])->SetValue(dlgBus.GetIntValue());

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
//              CSCPateDiagAndTestDiagram 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCPateDiagAndTestDiagram, CSCDrawing)

    CSCPateDiagAndTestDiagram::CSCPateDiagAndTestDiagram()
{
}


CSCPateDiagAndTestDiagram::CSCPateDiagAndTestDiagram(wxView * v,
                                                     wxMDIChildFrame * frame,
                                                     const wxPoint & pos,
                                                     const wxSize & size,
                                                     long style):
CSCDrawing(v, frame, pos, size, style)
{
}

// Define the repainting behaviour
void
CSCPateDiagAndTestDiagram::OnDraw(wxDC & dc)
{
    if (m_pwxView)
        m_pwxView->OnDraw(&dc);
}
