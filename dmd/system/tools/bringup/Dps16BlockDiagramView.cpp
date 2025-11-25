// Dps16BlockDiagramView.cpp: implementation of the CSCDps16BlockDiagramView class.
//
//////////////////////////////////////////////////////////////////////

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "Dps16BlockDiagramView.h"
#include "Dps16BlockDiagramDoc.h"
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
#include "Dps16Diag.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

//===============================================================================
//              CSCDps16BlockDiagramView 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCDps16BlockDiagramView, CSCDiagramView)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCDps16BlockDiagramView::CSCDps16BlockDiagramView()
{
    m_pixelsX = 700;
    m_pixelsY = 540;
}

CSCDps16BlockDiagramView::~CSCDps16BlockDiagramView()
{

}

#include <wx/menu.h>
void
CSCDps16BlockDiagramView::OnMouseEvent(wxMouseEvent & event)
{
	if(!event.LeftDClick()) return;
	
    wxPoint pt = event.GetPosition();
    wxPoint ptOrig = m_pDrawing->CalcUnscrolledPosition(pt);
	
    ptOrig.x = (int) (ptOrig.x / m_dScale);
    ptOrig.y = (int) (ptOrig.y / m_dScale);
	
    CSCBlock *pBlock = ((CSCDps16BlockDiagramDoc *) GetDocument())->HitTest(ptOrig);
	
    if (pBlock == NULL)
        return;
	
    CSCBringupFrame *pMainFrame = GetMainFrame();
    CSCDps16BlockDiagramDoc *pDoc = (CSCDps16BlockDiagramDoc *) GetDocument();
    wxString sLabel;
	
	
    switch (pBlock->BlockType()) {
	case CSCBlock::BLK_DAC:
		{
			CSCDac0 *pDac = (CSCDac0 *) pBlock;
			if(pDac->CircuitId()==CSCDps16Diag::CI_FV_DAC || pDac->CircuitId()==CSCDps16Diag::CI_ILimit_DAC)
			{
				CSCDoubleValDlg dlgDac(GetMainFrame(), pDac->GetLabelText(), pDac->GetBlockDataStr());

				dlgDac.CenterOnParent();
				if (dlgDac.ShowModal() == wxID_OK) {
					pDoc->SetDacVal(pDac, dlgDac.GetDoubleValue());
					m_pDrawing->Refresh();
				}
			}
			
            break;
		}
		
	case CSCBlock::BLK_RESISTOR:
		{
			CSCResistor0 *pResistor0 = (CSCResistor0 *) pBlock;
			if(pResistor0->CircuitId() == -1) break;
			
			sLabel = pResistor0->GetTextStr();
			//bool bState = pResistor0->GetState() == true;
			CSCSetCurrentRangeDlg dlg(pMainFrame, sLabel);
			dlg.CenterOnParent();
			if (dlg.ShowModal() == wxID_OK) {
				pDoc->SetIRange(pResistor0);
				m_pDrawing->Refresh();
			}
			break;
		}
	default:
		break;
    }
    event.Skip();
}

void
CSCDps16BlockDiagramView::SetFont()
{
	
#ifdef __WXMSW__
    m_Font = *wxSMALL_FONT;
#else
    m_Font = wxFont(6, wxTELETYPE, wxNORMAL, wxBOLD, FALSE, "Courier");
#endif
	
}


//===============================================================================
//              CSCDps16BlockDiagram 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCDps16BlockDiagram, CSCDrawing)

CSCDps16BlockDiagram::CSCDps16BlockDiagram()
{
}


// Define the repainting behaviour
void
CSCDps16BlockDiagram::OnDraw(wxDC & dc)
{
    if (m_pwxView)
        m_pwxView->OnDraw(&dc);
}

//---------------------------------------------------------------
//       CSCSetCurrentRangeDlg
//---------------------------------------------------------------

BEGIN_EVENT_TABLE(CSCSetCurrentRangeDlg, wxDialog)
  EVT_BUTTON( ID_BUTTON_OK, CSCSetCurrentRangeDlg::OnOK)
  EVT_BUTTON( ID_BUTTON_CANCEL, CSCSetCurrentRangeDlg::OnCancel)
END_EVENT_TABLE()

CSCSetCurrentRangeDlg::CSCSetCurrentRangeDlg(wxWindow * pParent, const wxString strRange, const wxString sTitle) :
wxDialog(pParent, -1, sTitle)
{
	SetDialogItems(this);
	SetInitialSettings(strRange);
}

CSCSetCurrentRangeDlg::~CSCSetCurrentRangeDlg()
{
}

void
CSCSetCurrentRangeDlg::SetInitialSettings(const wxString strRange)
{
	m_pRange = (wxStaticText *) FindWindow(ID_TEXT_SET_RANGE);
	m_pRange->SetLabel("to " + strRange + _T(" ?"));
}


void
CSCSetCurrentRangeDlg::OnOK(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnOK(event);
#else
    EndModal(wxID_OK);
#endif
}
void
CSCSetCurrentRangeDlg::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}
