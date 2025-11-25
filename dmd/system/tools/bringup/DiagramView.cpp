// DiagramView.cpp: implementation of the CSCDiagramView class.
//
//////////////////////////////////////////////////////////////////////

#include "DiagramView.h"
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "DiagramDoc.h"
#include "BringupFrame.h"
#include "DcElement.h"
#include <wx/gdicmn.h>
#include "Block.h"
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
#include "wx/layout.h"
#include "wx/font.h"
#include "wx/control.h"
#include "wx/cmndata.h"
#include <wx/grid.h>
#include <wx/listctrl.h>
#include "wx/dcprint.h"
#include "wx/checkbox.h"
#include "wx/gauge.h"
#include <wx/notebook.h>
#include "wx/string.h"
#include "MenubarManager.h"

#include <wx/fontdlg.h>
#include <wx/log.h>

//===============================================================================
//              CSCDiagramView 
//===============================================================================
IMPLEMENT_DYNAMIC_CLASS(CSCDiagramView, CSCView)

     int CSCDiagramView::m_iDiagramViews = 0;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDiagramView::CSCDiagramView():
m_Pen(*wxBLACK_PEN), m_Brush(*wxTRANSPARENT_BRUSH)
{
    //wxJOIN_BEVEL, wxJOIN_MITER, wxJOIN_ROUND
    m_Pen.SetJoin(wxJOIN_MITER);

    //wxCAP_ROUND, wxCAP_PROJECTING, wxCAP_BUTT
    m_Pen.SetCap(wxCAP_PROJECTING);

    ++m_iDiagramViews;
    ++m_iViews;

	setViewDataRadix(CSCBuCommon::DATA_FLOAT);
}

CSCDiagramView::~CSCDiagramView()
{
    --m_iDiagramViews;
    --m_iViews;
}

bool
CSCDiagramView::OnCreate(wxDocument * pDoc, long WXUNUSED(flags))
{

    wxGetApp().CreateTransViewChildFrame(pDoc, this);

    GetMDIChildFrame()->SetTitle(_T("CSCDiagramView"));

    m_pDrawing = CreateDrawing(this, GetMDIChildFrame());

    CSCBringupFrame *pMainFrame = GetMainFrame();

    pMainFrame->AppendFloatReadDataRadix();
    pMainFrame->SetReadDataRadix(getViewDataRadix());
    CSCToolbarManager *pToolMng = pMainFrame->GetToolbarManager();

    if (!pToolMng->ToolBarPtr(CSCToolbarManager::ID_ZOOM_TOOLBAR)) {
        pToolMng->CreateZoomToolbar();
    }



    if (!pToolMng->ToolBarPtr(CSCToolbarManager::ID_TRANS_TOOLBAR)) {
        pToolMng->CreateTransToolbar();
    }
    m_iZoomSel = 0;
    pMainFrame->SetZoomSelection(m_iZoomSel);    
    m_dScale = LocalScale(pMainFrame->GetScaleValue(m_iZoomSel));     

    wxClientDC dc(m_pDrawing);

    SetFont();
    dc.SetFont(m_Font);

    CSCDcElement::SetDC((CSCDC *) & dc);
    CSCBlock::setBlkPen(&m_Pen);
    CSCBlock::setBlkBrush(&m_Brush);


    CSCDiagramDoc *pDiagDoc = ((CSCDiagramDoc *) pDoc);

    pDiagDoc->CreateBlocks();

    //wxSize szDiag = pDiagDoc->GetDiagrSize();
    //wxPoint ptLeftTop = pDiagDoc->GetLeftTop();

// m_pixelsX = 950;
// m_pixelsY = 850;

    //SetPixels(szDiag.x + ptLeftTop.x*2, szDiag.y + ptLeftTop.y*2);//*2...
    SetScrollbars();


#ifdef __X__
    // X seems to require a forced resize
    int x, y;

    GetMDIChildFrame()->GetSize(&x, &y);
    GetMDIChildFrame()->SetSize(-1, -1, x, y);
#endif
    GetMDIChildFrame()->Show(TRUE);
    Activate(TRUE);

    return TRUE;
}

void
CSCDiagramView::SetFont()
{
#ifdef __WXMSW__
    m_Font = *wxSMALL_FONT;
#else
    m_Font = wxFont(6, wxTELETYPE, wxNORMAL, wxNORMAL, FALSE, "Courier");
#endif
}

void
CSCDiagramView::OnActivateView(bool activate, wxView * activeView,
                               wxView * deactiveView)
{
    CSCBringupFrame *pMainFrame = GetMainFrame();

#ifdef __WXDEBUG__
// wxLogDebug(wxString::Format("CSCDiagramView::OnActivateView -  this 0x%x, act 0x%x, activeView 0x%x, deactiveView 0x%x \n", this, activate, activeView, deactiveView ));
#endif
    if (deactiveView && (!activate || activeView != deactiveView)) {
        if (!activate
            || activeView->GetClassInfo() != deactiveView->GetClassInfo())
            ((CSCView *) deactiveView)->RemoveMenus();

        ((CSCView *) deactiveView)->OnDeactiveView(activeView);
    }

    if (activate) {
        AddMenus();
        pMainFrame->AppendFloatReadDataRadix();
        pMainFrame->SetZoomSelection(m_iZoomSel); 

		((CSCBringupFrame*)GetMainFrame())->SetReadDataRadix(getViewDataRadix());
		//((CSCBringupFrame*)GetMainFrame())->ReadDataRadixByActiveView(activeView);
	}

    if (activate) {
        pMainFrame->GetToolbarManager()->
            ShowToolbar(CSCToolbarManager::ID_ZOOM_TOOLBAR);
        pMainFrame->GetToolbarManager()->
            ShowToolbar(CSCToolbarManager::ID_TRANS_TOOLBAR);
    } else {
        pMainFrame->GetToolbarManager()->
            HideToolbar(CSCToolbarManager::ID_ZOOM_TOOLBAR);
        pMainFrame->GetToolbarManager()->
            HideToolbar(CSCToolbarManager::ID_TRANS_TOOLBAR);
    }
}

void
CSCDiagramView::OnDeactiveView(wxView * activeView)
{
// wxLogDebug("CSCDiagramView::OnDeactiveView\n");
    CSCBringupFrame *pMainFrame = GetMainFrame();

    if (pMainFrame->GetToolbarManager()->ToolBarPtr(CSCToolbarManager::ID_ZOOM_TOOLBAR))        //wxASSERT(parentFrame);
        pMainFrame->GetToolbarManager()->
            HideToolbar(CSCToolbarManager::ID_ZOOM_TOOLBAR);

    if (pMainFrame->GetToolbarManager()->ToolBarPtr(CSCToolbarManager::ID_TRANS_TOOLBAR))       //wxASSERT(parentFrame);
        pMainFrame->GetToolbarManager()->
            HideToolbar(CSCToolbarManager::ID_TRANS_TOOLBAR);

    if (activeView == this
        || activeView->GetClassInfo()->GetBaseClass1() !=
        GetClassInfo()->GetBaseClass1())
        pMainFrame->RemoveFloatReadDataRadix();
}

bool
CSCDiagramView::OnClose(bool bDeleteWindow)
{
    if (!GetDocument()->Close())
        return FALSE;

    Activate(FALSE);

    m_pDrawing->ResetViewPtr();

    CSCBringupFrame *pMainFrame = GetMainFrame();

    if (pMainFrame)             //wxASSERT(parentFrame);
    {
        if (CSCDiagramView::DiagramViewCount() == 1) {
            pMainFrame->GetToolbarManager()->
                DeleteToolbar(CSCToolbarManager::ID_ZOOM_TOOLBAR);
            if (m_iViews == 1)
                pMainFrame->GetToolbarManager()->
                    DeleteToolbar(CSCToolbarManager::ID_TRANS_TOOLBAR);
        }
    }

    RemoveMenus();

    if (bDeleteWindow)
        delete GetMDIChildFrame();

    return TRUE;
}


CSCDrawing *
CSCDiagramView::CreateDrawing(wxView * view, wxMDIChildFrame * parent)
{
    int width, height;

    parent->GetClientSize(&width, &height);

    CSCDrawing *pDrawing =
        new CSCDrawing(view, parent, wxPoint(0, 0), wxSize(width, height), 0);
    pDrawing->SetCursor(wxCursor(*wxSTANDARD_CURSOR));
    pDrawing->SetBackgroundColour(GetBackgroundColour());

    // Give it scrollbars
// pDrawing->SetScrollbars(20, 20, 50, 50);

    return pDrawing;
}

void
CSCDiagramView::OnDraw(wxDC * pDc)
{
    double xScale, yScale;

    pDc->GetUserScale(&xScale, &yScale);
    pDc->SetUserScale(m_dScale, m_dScale);

    pDc->SetPen(m_Pen);
    pDc->SetBrush(m_Brush);
    pDc->SetFont(m_Font);

    pDc->SetBackground(wxBrush(m_pDrawing->GetBackgroundColour(), wxSOLID));

    ((CSCDiagramDoc *) GetDocument())->Draw(pDc);

    pDc->SetUserScale(xScale, yScale);

    pDc->SetPen(wxNullPen);
    pDc->SetBrush(wxNullBrush);
}

void
CSCDiagramView::SetScrollbars()
{
    int pixelsPerUnitX = 10;
    int pixelsPerUnitY = 10;
    int noUnitsX = (int) (m_dScale * m_pixelsX / pixelsPerUnitX);
    int noUnitsY = (int) (m_dScale * m_pixelsY / pixelsPerUnitY);

    m_pDrawing->SetScrollbars(pixelsPerUnitX, pixelsPerUnitY, noUnitsX,
                              noUnitsY);
}

void
CSCDiagramView::DiagramZoom(int iZoomSel, double dScale)
{
    m_iZoomSel = iZoomSel;
    m_dScale = LocalScale(dScale);
    SetScrollbars();
    m_pDrawing->Refresh();
}

/*
void CSCDiagramView::ChooseFont()
{
    wxFontData data;
   data.SetInitialFont(*wxNORMAL_FONT);
    data.SetColour(wxColour(_T("BLACK")));
   
    wxFontDialog dialog(GetMainFrame(), data);
    if ( dialog.ShowModal() == wxID_OK )
    {
        wxFontData retData = dialog.GetFontData();
        m_Font = retData.GetChosenFont();
      wxString str;
      wxLogDebug(wxString::Format("Family: %i, style: %i, faceName: %s", m_Font.GetFamily(), m_Font.GetStyle(), m_Font.GetFaceName()));
      //cout << "Family: " << m_Font.GetFamily() << "style: " << m_Font.GetStyle() << "faceName:" <<m_Font.GetFaceName() << endl;
   }
}
*/


void
CSCDiagramView::AddMenus()
{
    GetMainFrame()->GetMenubarManager()->
        AddMenu(CSCMenubarManager::MN_TOOLS_TRANSFER);
}

void
CSCDiagramView::RemoveMenus()
{
    GetMainFrame()->GetMenubarManager()->
        Remove(CSCMenubarManager::MN_TOOLS_TRANSFER);
}

void 
CSCDiagramView::Refresh()
{ 
	m_pDrawing->Refresh();
};

////////////////////////////////////////////////////////////////////////////////////////////////////////
//            CSCSwitchDlg


/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCSwitchDlg, wxDialog)
  EVT_BUTTON( ID_BUTTON_OK, CSCSwitchDlg::OnOK)
  EVT_BUTTON( ID_BUTTON_CANCEL, CSCSwitchDlg::OnCancel)
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCSwitchDlg::CSCSwitchDlg(wxWindow * pParent, const wxString sLabel,
                           bool bOn, const wxString sTitle)
    :
wxDialog(pParent, -1, sTitle),
m_bOn(bOn),
m_sLabel(sLabel)
{
    SetDialogItems(this, 1, 1);

    SetInitialSettings();

    SetTitle(sTitle);
}

CSCSwitchDlg::~CSCSwitchDlg()
{

}

void
CSCSwitchDlg::SetInitialSettings()
{
    m_pRadioBox = (wxRadioBox *) FindWindow(ID_RADIOBOX);

#ifdef __WXMSW__
    m_pRadioBox->wxWindow::SetLabel(m_sLabel);
#else
    m_pRadioBox->SetLabel(m_sLabel);
#endif

    int iSel = m_bOn ? 0 : 1;

    m_pRadioBox->SetSelection(iSel);
}

void
CSCSwitchDlg::OnOK(wxCommandEvent & event)
{
    int iSel = m_pRadioBox->GetSelection();

    m_bOn = iSel == 0;

#ifndef BU_WXWIN_2_8
	wxDialog::OnOK(event);
#else
    EndModal(wxID_OK);
#endif
}

void
CSCSwitchDlg::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}



//===============================================================================
//              CSCDrawing 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCDrawing, wxScrolledWindow)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE( CSCDrawing, wxScrolledWindow )    
EVT_MOUSE_EVENTS( CSCDrawing::OnMouseEvent ) 
#if defined(__WXMSW__)
EVT_SCROLLWIN( CSCDrawing::OnScrollwin)
#endif

END_EVENT_TABLE()
 /* *INDENT-ON* */

#if defined(__WXMSW__)
 void CSCDrawing::OnScrollwin(wxScrollWinEvent& event)
{
	int pixelsPerUnitX=0;
	int pixelsPerUnitY=0;

	GetScrollPixelsPerUnit(&pixelsPerUnitX, &pixelsPerUnitY);

	if((pixelsPerUnitX==1 || pixelsPerUnitY==1) && event.GetEventType()!=wxEVT_SCROLLWIN_THUMBTRACK)
	{
		int x, y;

		GetVirtualSize(&x, &y);
		SetScrollbars(10,10, x/10, y/10, 
			(int)(GetScrollPos(wxHORIZONTAL)/10.0 + 0.5), (int)(GetScrollPos(wxVERTICAL)/10.0 + 0.5));
		event.SetPosition(event.GetPosition()/10);
	}
	event.Skip();
}
#endif

CSCDrawing::CSCDrawing()
{
}


CSCDrawing::CSCDrawing(wxView * v, wxMDIChildFrame * frame,
                       const wxPoint & pos, const wxSize & size, long style):
wxScrolledWindow(frame, -1, pos, size, style),
m_pwxView(v)
{
}

// Define the repainting behaviour
void
CSCDrawing::OnDraw(wxDC & dc)
{
    if (m_pwxView)
        m_pwxView->OnDraw(&dc);
}

void
CSCDrawing::OnMouseEvent(wxMouseEvent & event)
{
	static long x=-1, y=-1;

	if(!(event.Dragging() && event.ControlDown()))
	{
		x=y=-1;

		if(GetCapture()==this)
			ReleaseMouse();

#ifdef BU_WXWIN_2_8
        if(!GetCursor().IsSameAs(*wxSTANDARD_CURSOR))
#else
        if(GetCursor() != *wxSTANDARD_CURSOR)
#endif
            SetCursor(*wxSTANDARD_CURSOR);
	}

#ifdef _MSC_VER
#pragma warning ( disable : 4305)
#endif

	if(event.LeftDown() && event.ControlDown())
	{
#ifdef _MSC_VER
#pragma warning ( disable : 4309)
#endif

		// For future C++ standards (c++0x and beyond):
		// Narrowing conversion from int to char in {} are not allowed
		// So you must cast any value > 127 to char first, 
		// or use an unsigned char array. This array is used as signed however.
		static char hand_close_bits[] = { 
				char(0x27), char(0xF1), char(255), char(255), 
				char(0xDB), char(0xC6), char(255), char(255),
				char(0xF7), char(0xB7), char(255), char(255), 
				char(0xF7), char(0xBF), char(255), char(255), 
				char(0xF1), char(0xDF), char(255), char(255), 
				char(0xFD), char(0xDF), char(255), char(255), 
				char(0xFD), char(0xDF), char(255), char(255), 
				char(0xFD), char(0xEF), char(255), char(255), 
				char(0xFB), char(0xEF), char(255), char(255), 
				char(0xF7), char(0xF7), char(255), char(255), 
				char(0xEF), char(0xF7), char(255), char(255),
				char(0xEF), char(0xF7), char(255), char(255),
				char(255),  char(255),  char(255), char(255), 
				char(255),  char(255),  char(255), char(255), 
				char(255),  char(255),  char(255), char(255),
				char(255),  char(255),  char(255), char(255),
				char(255),  char(255),  char(255), char(255),
				char(255),  char(255),  char(255), char(255),
				char(255),  char(255),  char(255), char(255),
				char(255),  char(255),  char(255), char(255),
				char(255),  char(255),  char(255), char(255),
				char(255),  char(255),  char(255), char(255),
				char(255),  char(255),  char(255), char(255), 
				char(255),  char(255),  char(255), char(255), 
				char(255),  char(255),  char(255), char(255), 
				char(255),  char(255),  char(255), char(255), 
				char(255),  char(255),  char(255), char(255), 
				char(255),  char(255),  char(255), char(255), 
				char(255),  char(255),  char(255), char(255),
				char(255),  char(255),  char(255), char(255), 
				char(255),  char(255),  char(255), char(255), 
				char(255),  char(255),  char(255), char(255) 
		};

		static char hand_close_mask[] = { 
				char(0xD8), char(0x0E), 0, 0, 
				char(0xFC), char(0x3F), 0, 0,
				char(0xF8), char(0x7F), 0, 0, 
				char(0xF8), char(0x7F), 0, 0, 
				char(0xFE), char(0x3F), 0, 0, 
				char(0xFE), char(0x3F), 0, 0, 
				char(0xFE), char(0x3F), 0, 0, 
				char(0xFE), char(0x1F), 0, 0, 
				char(0xFC), char(0x1F), 0, 0, 
				char(0xF8), char(0x0F), 0, 0, 
				char(0xF0), char(0x0F), 0, 0,
				char(0xF0), char(0x0F), 0, 0,
				0, 0, 0, 0, 
				0, 0, 0, 0, 
				0, 0, 0, 0,
				0, 0, 0, 0,
				0, 0, 0, 0,
				0, 0, 0, 0,
				0, 0, 0, 0,
				0, 0, 0, 0,
				0, 0, 0, 0,
				0, 0, 0, 0,
				0, 0, 0, 0, 
				0, 0, 0, 0, 
				0, 0, 0, 0, 
				0, 0, 0, 0, 
				0, 0, 0, 0, 
				0, 0, 0, 0, 
				0, 0, 0, 0,
				0, 0, 0, 0, 
				0, 0, 0, 0, 
				0, 0, 0, 0 
		};

#ifdef _MSC_VER
#pragma warning ( default : 4309)
#endif

#ifdef __WXMSW__
		wxBitmap hand_bitmap(hand_close_bits, 32, 32);
		wxBitmap hand_mask_bitmap(hand_close_mask, 32, 32);

		hand_bitmap.SetMask(new wxMask(hand_mask_bitmap));
		wxImage hand_image = hand_bitmap.ConvertToImage();
		hand_image.SetOption(wxIMAGE_OPTION_CUR_HOTSPOT_X, 8);
		hand_image.SetOption(wxIMAGE_OPTION_CUR_HOTSPOT_Y, 6);
		wxCursor hand_close_cursor(hand_image);
#else
		wxCursor hand_close_cursor(hand_close_bits, 32, 32,
			8, 6, hand_close_mask, wxWHITE, wxBLACK);
#endif
		SetCursor(hand_close_cursor);
		CaptureMouse();
	}
#if defined(__WXGTK__)
	else if(event.LeftUp() && event.ControlDown())
	{
		int pixelsPerUnitX=0;
		int pixelsPerUnitY=0;

		GetScrollPixelsPerUnit(&pixelsPerUnitX, &pixelsPerUnitY);

		if(pixelsPerUnitX==1 || pixelsPerUnitY==1)
		{

			int x, y;

			GetVirtualSize(&x, &y);

			SetScrollbars(10,10, x/10, y/10, 
                          GetScrollPos(wxHORIZONTAL)/10 + !!(GetScrollPos(wxHORIZONTAL)%10), 
                          GetScrollPos(wxVERTICAL)/10 + !!(GetScrollPos(wxVERTICAL)%10));
		}
	}
#endif
	else if(event.Dragging() && event.LeftIsDown() && event.ControlDown())
	{
		wxPoint pt(0,0);
		wxPoint ptOrig = CalcUnscrolledPosition(pt);

		ptOrig.x = (int) (ptOrig.x / ((CSCDiagramView *)m_pwxView)->GetScale());
		ptOrig.y = (int) (ptOrig.y / ((CSCDiagramView *)m_pwxView)->GetScale());

		if(x==-1 && y==-1)
		{
			int pixelsPerUnitX=0;
			int pixelsPerUnitY=0;

			GetScrollPixelsPerUnit(&pixelsPerUnitX, &pixelsPerUnitY);

			if(pixelsPerUnitX==10 || pixelsPerUnitY==10)
			{
#if 1
				SetScrollRate(1,1);
				Scroll(GetScrollPos(wxHORIZONTAL)*10, GetScrollPos(wxVERTICAL)*10);
#else


                int x, y;

                GetVirtualSize(&x, &y);

                SetScrollbars(10,10, x/10, y/10, 
                              GetScrollPos(wxHORIZONTAL)/10 + !!(GetScrollPos(wxHORIZONTAL)%10), 
                              GetScrollPos(wxVERTICAL)/10 + !!(GetScrollPos(wxVERTICAL)%10));
#endif
			}
		}
		if(x==-1) 
			x =  event.GetX();
		if(y==-1) 
			y = event.GetY();

		int iScrlX=0;
		int iScrlY=0;
		int iMoveX = event.GetX() - x;
		int iMoveY = event.GetY() - y;

		if(iMoveX)
		{
			if(iMoveX > 0)
			{
				if(!ptOrig.x)
					iScrlX = 0;
				else if(iMoveX > ptOrig.x)
					iScrlX = ptOrig.x;
				else
					iScrlX = iMoveX;
			}
			else
				iScrlX = iMoveX;
		}

		if(iMoveY)
		{
			if(iMoveY > 0)
			{
				if(!ptOrig.y)
					iScrlY = 0;
				else if(iMoveY > ptOrig.y)
					iScrlY = ptOrig.y;
				else
					iScrlY = iMoveY;
			}
			else
				iScrlY = iMoveY;
		}

		Scroll(	GetScrollPos(wxHORIZONTAL)-iScrlX,	GetScrollPos(wxVERTICAL)-iScrlY);

		x = event.GetX();
		y = event.GetY();
	}
	else if(event.LeftDClick() || event.RightDown() || event.LeftUp())
	{
        if (m_pwxView)
            ((CSCDiagramView *) m_pwxView)->OnMouseEvent(event);
	}
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
//            CSCCpuRegDlg

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCCpuRegDlg, wxDialog)
  EVT_BUTTON( ID_BUTTON_OK, CSCCpuRegDlg::OnOK)
  EVT_BUTTON( ID_BUTTON_CANCEL, CSCCpuRegDlg::OnCancel)
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCCpuRegDlg::CSCCpuRegDlg(wxWindow * pParent, const wxString sLabel,
                           bool bOn, const wxString sTitle)
    :
wxDialog(pParent, -1, sTitle),
m_bOn(bOn),
m_sLabel(sLabel)
{
    SetDialogItems(this, 1, 1);

    SetInitialSettings();

    SetTitle(sTitle);
}

CSCCpuRegDlg::~CSCCpuRegDlg()
{

}

void
CSCCpuRegDlg::SetInitialSettings()
{
    m_pRadioBox = (wxRadioBox *) FindWindow(ID_RADIOBOX);

#ifdef __WXMSW__
    m_pRadioBox->wxWindow::SetLabel(m_sLabel);
#else
    m_pRadioBox->SetLabel(m_sLabel);
#endif

    int iSel = m_bOn ? 1 : 0;

    m_pRadioBox->SetSelection(iSel);
}

void
CSCCpuRegDlg::OnOK(wxCommandEvent & event)
{
    int iSel = m_pRadioBox->GetSelection();

    m_bOn = iSel == 1;

#ifndef BU_WXWIN_2_8
	wxDialog::OnOK(event);
#else
    EndModal(wxID_OK);
#endif
}

void
CSCCpuRegDlg::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

//===============================================================================
//              CSCValDlg 
//===============================================================================
//

CSCValDlg::CSCValDlg(wxWindow * pParent, const wxString sLabel,
                           const wxString sValue, const wxString sTitle):
	wxDialog(pParent, -1, sTitle),
	m_sLabel(sLabel),
	m_sValue(sValue)
{
	m_pTopSizer = (wxBoxSizer *) SetDialogItems(this, 1, 1);
   SetInitialSettings();
   SetTitle(sTitle);
}

void
CSCValDlg::SetInitialSettings()
{
    wxSize size = GetSize();
    int xStLabel;

    m_pTxtValue = (wxTextCtrl *) FindWindow(ID_TEXTCTRL_VALUE);
    m_pTxtValue->SetMaxLength(21);
    m_pTxtValue->SetValue(m_sValue);

    m_pStLabel = (wxStaticText *) FindWindow(ID_TEXT_LABEL);
    xStLabel = m_pStLabel->GetSize().x;
    m_pStLabel->SetLabel(m_sLabel);

    SetSize(size.x + (m_pStLabel->GetSize().x - xStLabel), size.y);
}

//===============================================================================
//              CSCIntValDlg 
//===============================================================================
//            
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCIntValDlg, CSCValDlg)
  EVT_BUTTON( ID_BUTTON_OK, CSCIntValDlg::OnOK)
  EVT_BUTTON( ID_BUTTON_CANCEL, CSCIntValDlg::OnCancel)
END_EVENT_TABLE()
 /* *INDENT-ON* */

CSCIntValDlg::CSCIntValDlg(wxWindow * pParent, const wxString sLabel,
                           const wxString sValue, const wxString sTitle,
                           unsigned int uiMaxValue) :
CSCValDlg(pParent, sLabel, sValue, sTitle),
m_uiMaxValue(uiMaxValue),
m_uiValue(~0U)
{
}

CSCIntValDlg::~CSCIntValDlg()
{

}

void
CSCIntValDlg::OnOK(wxCommandEvent & event)
{
    m_sValue = m_pTxtValue->GetValue();

    wxString str = m_sValue;
    unsigned int iVal;
    wxString strMess = "";

    if (m_sValue.IsEmpty())
        strMess = "Invalid data";
    else {
        if (CSCBuCommon::Str2Uint(iVal, m_sValue)) {
            if (iVal > m_uiMaxValue)
                strMess = "Value is not in allowable range";
            else
                m_uiValue = iVal;
        } else
            strMess = "Invalid data";
    }

    if (strMess != "")
        wxMessageBox(strMess, GetTitle(), wxOK, this);
    else
	{
#ifndef BU_WXWIN_2_8
		wxDialog::OnOK(event);
#else
        EndModal(wxID_OK);
#endif
	}
}

void
CSCIntValDlg::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

//===============================================================================
//              CSCDoubleValDlg 
//===============================================================================
//            
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCDoubleValDlg, CSCValDlg)
  EVT_BUTTON( ID_BUTTON_OK, CSCDoubleValDlg::OnOK)
  EVT_BUTTON( ID_BUTTON_CANCEL, CSCDoubleValDlg::OnCancel)
END_EVENT_TABLE()
 /* *INDENT-ON* */

CSCDoubleValDlg::CSCDoubleValDlg(wxWindow * pParent, const wxString sLabel,
                           const wxString sValue, const wxString sTitle, double dMaxValue) :
CSCValDlg(pParent, sLabel, sValue, sTitle),
m_dMaxValue(dMaxValue),
m_dValue(0.0)
{
}

CSCDoubleValDlg::~CSCDoubleValDlg()
{

}

void
CSCDoubleValDlg::OnOK(wxCommandEvent & event)
{
    m_sValue = m_pTxtValue->GetValue();

    wxString str = m_sValue;
    double dVal;
    wxString strMess = "";

    if (m_sValue.IsEmpty())
        strMess = "Invalid data";
    else {
        if (str.ToDouble(&dVal)) {
            if (dVal > m_dMaxValue || dVal < 0.0)
                strMess = "Value is not in allowable range";
            else
                m_dValue = dVal;
        } else
            strMess = "Invalid data";
    }

    if (strMess != "")
        wxMessageBox(strMess, GetTitle(), wxOK, this);
    else
	{
#ifndef BU_WXWIN_2_8
		wxDialog::OnOK(event);
#else
        EndModal(wxID_OK);
#endif
	}
}

void
CSCDoubleValDlg::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

//---------------------------------------------------------------
//       CSCUserValueDlg
//---------------------------------------------------------------

BEGIN_EVENT_TABLE(CSCUserValueDlg, wxDialog)
	EVT_BUTTON( ID_BUTTON_OK, CSCUserValueDlg::OnOK)
	EVT_BUTTON( ID_BUTTON_CANCEL, CSCUserValueDlg::OnCancel)
END_EVENT_TABLE()

CSCUserValueDlg::CSCUserValueDlg(wxWindow * pParent, const wxString sLabel, wxString* psComboArray,
		int iComboNamesCount, int iInitValue, const wxString sTitle) :
	wxDialog(pParent, -1, sTitle),
	m_pComboValue(NULL)
{
	wxSizer* pSizer = SetDialogItems(this);
	SetInitialSettings(pParent, sLabel, psComboArray, iComboNamesCount, iInitValue);
	pSizer->Fit(this);
}

CSCUserValueDlg::~CSCUserValueDlg()
{
}

void
CSCUserValueDlg::SetInitialSettings(wxWindow * pParent, const wxString sLabel, wxString* psComboArray, int iComboNamesCount, int iValue)
{
	m_pLabel = (wxStaticText*) FindWindow(ID_TEXT_LABEL);
	
	//wxSize size = GetSize();
	//int iStartX = m_pLabel->GetSize().x;
	
	m_pLabel->SetLabel(sLabel);
	
	m_pTextCtrlValue = (wxTextCtrl*) FindWindow(ID_TEXTCTRL_VALUE);
	
	if(psComboArray)
	{
		m_pTextCtrlValue->Hide();
		wxSizer* pSizer = m_pTextCtrlValue->GetContainingSizer();
		pSizer->Remove(1);
		
		m_pComboValue = new wxComboBox( this, -1, wxT(""), m_pTextCtrlValue->GetPosition(), m_pTextCtrlValue->GetSize(), iComboNamesCount, psComboArray, wxCB_DROPDOWN );
		m_pComboValue->SetSelection(iValue);
		
		pSizer->Add( m_pComboValue, 0, +wxALIGN_CENTER|wxALL, 5 );
	}

	//SetSize(size.x + (m_pLabel->GetSize().x - iStartX), size.y);
}

void
CSCUserValueDlg::SetMinMaxDoubleVal(wxString sMeasure, double dInitValue, double dMin, double dMax)
{
	m_dValue = dInitValue;
	m_dMinValue = dMin; 
	m_dMaxValue = dMax; 
	m_sMeasure = sMeasure; 

	m_pTextCtrlValue->SetValue( CSCBuCommon::DoubleToStr(m_dValue) + m_sMeasure );
};

int
CSCUserValueDlg::GetIntValue()
{ 
	return m_pComboValue->GetSelection();
}

void CSCUserValueDlg::OnOK(wxCommandEvent& event)
{
	if(!m_pComboValue)
	{
		double dTempValue, dUnit;
		wxString strMes;

		char cMeasure[5];
		strcpy(cMeasure, m_sMeasure.GetData());
	
		if( !CSCBuCommon::StrToDouble(m_pTextCtrlValue->GetValue().c_str(), dTempValue, dUnit, cMeasure ) )
			strMes = "Invalid data";
		else
		{
			dTempValue *= dUnit;
			if( dTempValue < (m_dMinValue - 1e-9) || dTempValue > (m_dMaxValue + 1e-9) )

				//strMes = "Out of range!";
				strMes.Printf("Out of range. Allowed range : %s%s from %s%s.", 
					CSCBuCommon::DoubleToStr(m_dMinValue).c_str(), m_sMeasure.c_str(),
					CSCBuCommon::DoubleToStr(m_dMaxValue).c_str(), m_sMeasure.c_str() );
		}
		if(!strMes.IsEmpty())
		{
			wxMessageBox(strMes.c_str(), GetTitle(), wxOK | wxICON_EXCLAMATION , this);
			//m_pTextCtrlValue->SetValue( CSCBuCommon::DoubleToStr(m_dValue) +  m_sMeasure );
			return;
		}
		
		m_dValue = dTempValue;
	}
	
#ifndef BU_WXWIN_2_8
	wxDialog::OnOK(event);
#else
    EndModal(wxID_OK);
#endif
}

void
CSCUserValueDlg::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
    wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

