// ToolbarManager.cpp: implementation of the CSCToolbarManager class.
//
//////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#if !wxUSE_DOC_VIEW_ARCHITECTURE
#error You must set wxUSE_DOC_VIEW_ARCHITECTURE to 1 in setup.h!
#endif

#if !wxUSE_MDI_ARCHITECTURE
#error You must set wxUSE_MDI_ARCHITECTURE to 1 in setup.h!
#endif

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
#include "wx/mdi.h"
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
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "SpinCtrl.h"
using namespace std;

#include "Instrument.h"
#include "vector"
#include "CSCBpmDiagSetGet.h"
#include "string"
#include "map"

class CSCSpinCtrl;


/*
   for multi-row toolbars layout update TOOLBAR_ROW_CNT and m_pToolbarAttr array.
   {
      {ID_PG_TOOLBAR}
   }
   */
SToolbarAttr
    CSCToolbarManager::m_pToolbarAttr[TOOLBAR_ROW_CNT][TOOLBAR_IN_ROW_CNT] = {
    {
     {ID_SEND_TOOLBAR}
     ,
     {ID_COMWIZARD_TOOLBAR}
     ,
     {ID_BRA_TOOLBAR}
     ,
     {ID_PG_TOOLBAR}
     ,
     {ID_ZOOM_TOOLBAR}
     ,
     {ID_TRANS_TOOLBAR}
	  ,
    {ID_COLSIZE_TOOLBAR}
	  ,
	  {ID_DPS16_TOOLBAR}
    ,
     {ID_VIS16_TOOLBAR}
	 ,
	 {ID_DIBU_TOOLBAR}
     }
};

wxToolBar *
CSCToolbarManager::m_pToolbarPtr[ID_TOOLBARS] = { 0 };

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCToolbarManager::CSCToolbarManager(CSCBringupFrame * pMainFrame):
m_pMainFrame(pMainFrame)
{

}

bool
CSCToolbarManager::AddToolbar(wxToolBar * p_ToolBar)
{
    assert(!m_pToolbarPtr[p_ToolBar->GetId()]);

    m_pToolbarPtr[p_ToolBar->GetId()] = p_ToolBar;

    for (int i = 0; i < TOOLBAR_ROW_CNT; i++) {
        for (int j = 0; j < TOOLBAR_IN_ROW_CNT; j++) {
            if (m_pToolbarAttr[i][j].iIndex == p_ToolBar->GetId()) {
                m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex] = p_ToolBar;
                return TRUE;
            }
        }
    }

    return FALSE;
}

#ifdef __WXMSW__

void
CSCToolbarManager::LayoutToolbar()
{

    wxSize sizeClW = m_pMainFrame->GetClientWindow()->GetSize();
    wxSize sizeCl = m_pMainFrame->GetClientSize();
    int offsetX = 0;
    int offsetY = 0;

    for (int i = 0; i < TOOLBAR_ROW_CNT; i++) {
        for (int j = 0; j < TOOLBAR_IN_ROW_CNT; j++) {
            if (m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex] != NULL
                && m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]->IsShown()) {
                wxSize sizeTlB =
                    m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]->GetSize();

                m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]->SetSize(0,
                                                                    offsetY,
                                                                    sizeClW.
                                                                    x +
                                                                    sizeTlB.x,
                                                                    sizeTlB.
                                                                    y);
                offsetX += sizeTlB.x;
                offsetY += sizeTlB.y;
                wxASSERT(offsetX >
                         m_pMainFrame->GetClientWindow()->GetMaxWidth());
            }
        }
    }

    m_pMainFrame->Refresh();
}

#else
void
CSCToolbarManager::LayoutToolbar()
{
    //int iTbIndex = 0;
    //wxSize sizeClW = m_pMainFrame->GetClientWindow()->GetSize();
    wxSize sizeCl = m_pMainFrame->GetClientSize();
    int offsetX = 0;
    int offsetY = 0;
    int temp;

    for (int i = 0; i < TOOLBAR_ROW_CNT; i++) {
        wxToolBar *currentToolBar = NULL;

        for (int j = 0; j < TOOLBAR_IN_ROW_CNT; j++) {
            if (m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex] != NULL
                && m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]->IsShown()) {
                wxSize sizeTlB =
                    m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]->GetBestSize();

                m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]->SetSize(offsetX,
                                                                    offsetY,
                                                                    sizeTlB.x,
                                                                    sizeTlB.
                                                                    y);

                offsetX += sizeTlB.x;
                temp = sizeTlB.y;
                currentToolBar = m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex];
                wxASSERT(offsetX >
                         m_pMainFrame->GetClientWindow()->GetMaxWidth());

            }
        }
        if (currentToolBar != NULL) {
            wxSize sizeTlB = currentToolBar->GetSize();

            currentToolBar->SetSize(offsetX - sizeTlB.x, offsetY,
                                    sizeCl.x + sizeTlB.x + offsetX,
                                    sizeTlB.y);
            currentToolBar = NULL;
        }
        offsetX = 0;
        offsetY = temp;
    }

    m_pMainFrame->Refresh();

}
#endif

void
CSCToolbarManager::ShowToolbar(int tbIndex)
{
    for (int i = 0; i < TOOLBAR_ROW_CNT; i++) {
        for (int j = 0; j < TOOLBAR_IN_ROW_CNT; j++) {
            if (m_pToolbarAttr[i][j].iIndex == tbIndex) {
                assert(m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]);

                m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]->Show();
                wxSizeEvent evt;

                m_pMainFrame->OnSize(evt);
                return;
            }
        }
    }
}

void
CSCToolbarManager::HideToolbar(int tbIndex)
{
    for (int i = 0; i < TOOLBAR_ROW_CNT; i++) {
        for (int j = 0; j < TOOLBAR_IN_ROW_CNT; j++) {
            if (m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]
                && m_pToolbarAttr[i][j].iIndex == tbIndex) {
                m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]->Hide();
                wxSizeEvent evt;

                m_pMainFrame->OnSize(evt);
                return;
            }
        }
    }
}

int
CSCToolbarManager::GetLayoutY()
{
    int sizeY = 0;

    for (int i = 0; i < TOOLBAR_ROW_CNT; i++) {
        for (int j = 0; j < TOOLBAR_IN_ROW_CNT; j++) {
            if (m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]
                && m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]->IsShown()) {
                sizeY +=
                    m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex]->GetSize().
                    GetY();
#ifndef __WXMSW__
                break;
#endif
            }
        }
    }
    return sizeY;
}

void
CSCToolbarManager::DeleteToolbar(int tbIndex)
{
    assert(m_pToolbarPtr[tbIndex]);
    assert(!m_pToolbarPtr[tbIndex]->IsShown());

    for (int i = 0; i < TOOLBAR_ROW_CNT; i++) {
        for (int j = 0; j < TOOLBAR_IN_ROW_CNT; j++) {
            if (m_pToolbarAttr[i][j].iIndex == tbIndex) {
                m_pToolbarPtr[m_pToolbarAttr[i][j].iIndex] = NULL;
            }
        }
    }

    delete m_pToolbarPtr[tbIndex];

    m_pToolbarPtr[tbIndex] = NULL;

    m_pMainFrame->GetStatusBar()->SetStatusText("", CSCBringupFrame::ST_EDIT);
}

CSCToolbarManager::~CSCToolbarManager()
{
    for (int i = 0; i < ID_TOOLBARS; i++)
        delete m_pToolbarPtr[i];

}

void
CSCToolbarManager::CreateSendToolbar()
{
    long lStyle = wxTB_FLAT | wxTB_HORIZONTAL | wxTB_DOCKABLE | wxTB_TEXT;

    wxToolBar *pSendToolBar =
        new wxToolBar(m_pMainFrame, ID_SEND_TOOLBAR, wxDefaultPosition,
                      wxDefaultSize, lStyle);
    pSendToolBar->SetMargins(2, 2);

#if 0
    pSendToolBar->AddTool(CSCBringupFrame::ID_BTN_DEBUGRUN, GetBitmap(0),
                          "Run / Ctrl+R", wxT("Run"));
    pSendToolBar->AddTool(CSCBringupFrame::ID_BTN_DEBUGREPEAT, GetBitmap(2),
                          "Repeat / Ctrl+T", wxT("Repeat"));
    pSendToolBar->AddTool(CSCBringupFrame::ID_BTN_DEBUGSTEP, GetBitmap(3),
                          "SingleStep / Ctrl+L", wxT("SingleStep"));
    pSendToolBar->AddTool(CSCBringupFrame::ID_BTN_DEBUGSTOP, GetBitmap(6),
                          "Stop / Ctrl+Q", wxT("Stop"));
#else
//included to bypass GTK+ 2.10 bug: after clicking the tool button it loses the focus.
	pSendToolBar->AddTool(CSCBringupFrame::ID_BTN_DEBUGRUN,"",GetBitmap(0),wxNullBitmap,
						  wxITEM_CHECK,"Run / Ctrl+R",wxT("Run"));
	pSendToolBar->AddTool(CSCBringupFrame::ID_BTN_DEBUGREPEAT,"", GetBitmap(2),wxNullBitmap,
						  wxITEM_CHECK,"Repeat / Ctrl+T", wxT("Repeat"));
	pSendToolBar->AddTool(CSCBringupFrame::ID_BTN_DEBUGSTEP,"", GetBitmap(3),wxNullBitmap,
						  wxITEM_CHECK,"SingleStep / Ctrl+L", wxT("SingleStep"));
	pSendToolBar->AddTool(CSCBringupFrame::ID_BTN_DEBUGSTOP,"", GetBitmap(6),wxNullBitmap,
                          wxITEM_NORMAL,"Stop / Ctrl+Q", wxT("Stop"));
#endif

    pSendToolBar->Realize();

    AddToolbar(pSendToolBar);
}

void
CSCToolbarManager::CreateWizardToolbar()
{
    long lStyle = wxTB_FLAT | wxTB_HORIZONTAL | wxTB_DOCKABLE | wxTB_TEXT;

    wxToolBar *pWizardToolBar =
        new wxToolBar(m_pMainFrame, ID_COMWIZARD_TOOLBAR, wxDefaultPosition,
                      wxDefaultSize, lStyle);
    pWizardToolBar->SetMargins(2, 2);


    pWizardToolBar->AddTool(CSCBringupFrame::ID_BTN_COMMANDWIZARD,
                            GeneralTb(2), _T("Command Wizard"),
                            _T("Command Wizard"));

    pWizardToolBar->Realize();

    AddToolbar(pWizardToolBar);
}

void
CSCToolbarManager::CreateBraToolbar()
{
    long lStyle = wxTB_FLAT | wxTB_HORIZONTAL | wxTB_DOCKABLE | wxTB_TEXT;

    wxToolBar *pBraToolBar =
        new wxToolBar(m_pMainFrame, ID_BRA_TOOLBAR, wxDefaultPosition,
                      wxDefaultSize, lStyle);
    pBraToolBar->SetMargins(2, 2);

    CSCSpinCtrl *pUramOffspCtrl =
        new CSCSpinCtrl(pBraToolBar, CSCBringupFrame::ID_URAM_OFFSET,
                        wxT("0"), wxDefaultPosition, wxSize(60, -1),
                        wxTE_PROCESS_ENTER, 0, 2047, 0);
    m_pMainFrame->SetUramOffspCtrl(pUramOffspCtrl);
    m_pMainFrame->GetUramOffspCtrl()->
        SetFont(wxFont(11, wxROMAN, wxNORMAL, wxNORMAL));
    pBraToolBar->AddControl(m_pMainFrame->GetUramOffspCtrl());
    m_pMainFrame->GetUramOffspCtrl()->SetToolTip(wxT("Uram Addr"));

    pBraToolBar->Realize();

    AddToolbar(pBraToolBar);
}

void
CSCToolbarManager::CreateZoomToolbar()
{

    long lStyle = wxTB_FLAT | wxTB_HORIZONTAL | wxTB_DOCKABLE | wxTB_TEXT;

    wxToolBar *pZoomToolBar =
        new wxToolBar(m_pMainFrame, ID_ZOOM_TOOLBAR, wxDefaultPosition,
                      wxDefaultSize, lStyle);
    pZoomToolBar->SetMargins(2, 2);

    pZoomToolBar->AddTool(CSCBringupFrame::ID_BTN_ZOOMOUT, GetBitmap(11),
                          "Zoom Out", wxT("Zoom Out"));

    wxComboBox *pComboZoom =
        new wxComboBox(pZoomToolBar, CSCBringupFrame::ID_COMBO_ZOOM, _T(""),
                       wxDefaultPosition, wxSize(75, -1), 0, (wxString *) 0,
                       wxCB_READONLY);
    m_pMainFrame->SetComboZoom(pComboZoom);
    m_pMainFrame->GetComboZoom()->Append(m_pMainFrame->m_sZoom[0].
                                         strZoomValue);
    m_pMainFrame->GetComboZoom()->Append(m_pMainFrame->m_sZoom[1].
                                         strZoomValue);
    m_pMainFrame->GetComboZoom()->Append(m_pMainFrame->m_sZoom[2].
                                         strZoomValue);

    m_pMainFrame->GetComboZoom()->SetSelection(m_pMainFrame->
                                               m_iZoomSelection);

    pZoomToolBar->AddControl(m_pMainFrame->GetComboZoom());
    m_pMainFrame->GetComboZoom()->SetToolTip(wxT("Diagram Zoom"));

    pZoomToolBar->AddTool(CSCBringupFrame::ID_BTN_ZOOMIN, GetBitmap(12),
                          "Zoom In", wxT("Zoom In"));

    pZoomToolBar->Realize();

    AddToolbar(pZoomToolBar);

}

void
CSCToolbarManager::CreatePGToolbar()
{

    long lStyle = wxTB_FLAT | wxTB_HORIZONTAL | wxTB_DOCKABLE | wxTB_TEXT;

    wxToolBar *pPGToolBar =
        new wxToolBar(m_pMainFrame, ID_PG_TOOLBAR, wxDefaultPosition,
                      wxDefaultSize, lStyle);
    pPGToolBar->SetMargins(2, 2);


    pPGToolBar->AddTool(CSCBringupFrame::ID_BTN_DPIN96_INIT, GeneralTb(6), 
                        _T("Dpin96 map-init"), _T("Dpin96 map-init"));
    pPGToolBar->AddTool(CSCBringupFrame::ID_BTN_PGBURSTRUN, GetBitmap(9),
                        _T("PG Run"), _T("PG Run"));
    pPGToolBar->AddTool(CSCBringupFrame::ID_BTN_PGBURSTSTOP, GetBitmap(8),
                        _T("PG Stop"), _T("PG Stop"));
    pPGToolBar->AddTool(CSCBringupFrame::ID_BTN_PGBURSTSTOPINFLOOP, GetBitmap(25),
                        _T("PG Stop Infinite Loop"), _T("PG Stop Infinite Loop"));
    pPGToolBar->AddTool(CSCBringupFrame::ID_BTN_DIAGRAMVIEW, GetBitmap(10),
                        _T("Venus Diagram"), _T("Venus Diagram"));
    pPGToolBar->AddTool(CSCBringupFrame::ID_BTN_PATEDRIVERVIEW, GetBitmap(16),
                        _T("Driver Diagram"), _T("Driver Diagram"));
    pPGToolBar->AddTool(CSCBringupFrame::ID_BTN_PATECOMPARATORVIEW,
                        GetBitmap(17), _T("Comparator Diagram"),
                        _T("Comparator Diagram"));
    pPGToolBar->AddTool(CSCBringupFrame::ID_BTN_PPMUVIEW, GetBitmap(14),
                        _T("PPMU Diagram"), _T("PPMU Diagram"));
    pPGToolBar->AddTool(CSCBringupFrame::ID_BTN_PATEDIAGANDTEST,
                        GetBitmap(19), _T("Diag and Test Mux Diagram"),
                        _T("Diag and Test Mux Diagram"));
    pPGToolBar->AddTool(CSCBringupFrame::ID_BTN_CENTRALVIEW, GetBitmap(13),
                        _T("Central Resources Diagram"),
                        _T("Central Resources Diagram"));
    pPGToolBar->AddTool(CSCBringupFrame::ID_BTN_CLONEPATECHANNEL,
                        GetBitmap(18), _T("Clone Channel"),
                        _T("Clone Channel"));
    pPGToolBar->Realize();

    AddToolbar(pPGToolBar);
    ShowToolbar(pPGToolBar->GetId());

}

void
CSCToolbarManager::CreateTransToolbar()
{

    long lStyle = wxTB_FLAT | wxTB_HORIZONTAL | wxTB_DOCKABLE | wxTB_TEXT;

    wxToolBar *pCentralToolBar =
        new wxToolBar(m_pMainFrame, ID_TRANS_TOOLBAR, wxDefaultPosition,
                      wxDefaultSize, lStyle);
    pCentralToolBar->SetMargins(2, 2);

    pCentralToolBar->AddTool(CSCBringupFrame::ID_BTN_TRANS_DATA_FROM,
                             GetInteracBitmap(0), "Data From HW",
                             wxT("Data From HW"));
    pCentralToolBar->AddTool(CSCBringupFrame::ID_BTN_TRANS_DATA_TO,
                             GetInteracBitmap(1), "Data To HW",
                             wxT("Data To HW"));

    pCentralToolBar->Realize();

    AddToolbar(pCentralToolBar);
}

void
CSCToolbarManager::CreateColSizeToolbar()
{

    long lStyle = wxTB_FLAT | wxTB_HORIZONTAL | wxTB_DOCKABLE | wxTB_TEXT;

    wxToolBar *pCentralToolBar =
        new wxToolBar(m_pMainFrame, ID_COLSIZE_TOOLBAR, wxDefaultPosition,
                      wxDefaultSize, lStyle);
    pCentralToolBar->SetMargins(2, 2);

    pCentralToolBar->AddTool(CSCBringupFrame::ID_BTN_COL_AUTO_SIZE,
                             GetInteracBitmap(2), "Auto Size Columns",
                             wxT("Auto Size Columns"));

    pCentralToolBar->Realize();

    AddToolbar(pCentralToolBar);
}

void
CSCToolbarManager::CreateDps16Toolbar()
{

    long lStyle = wxTB_FLAT | wxTB_HORIZONTAL | wxTB_DOCKABLE | wxTB_TEXT;

    wxToolBar *pDps16ToolBar =
        new wxToolBar(m_pMainFrame, ID_DPS16_TOOLBAR, wxDefaultPosition,
                      wxDefaultSize, lStyle);

    pDps16ToolBar->AddTool(CSCBringupFrame::ID_BTN_DPS16_BLOCKDIAGRAM, GetBitmap(20),
                        _T("Dps16 Block Diagram"), _T("Dps16 Block Diagram"));

    pDps16ToolBar->Realize();

    AddToolbar(pDps16ToolBar);
}

void
CSCToolbarManager::CreateDibuToolbar()
{
	long lStyle = wxTB_FLAT | wxTB_HORIZONTAL | wxTB_DOCKABLE | wxTB_TEXT;

    wxToolBar *pDibuToolBar =
        new wxToolBar(m_pMainFrame, ID_DIBU_TOOLBAR, wxDefaultPosition,
                      wxDefaultSize, lStyle);

	 pDibuToolBar->AddTool(CSCBringupFrame::ID_BTN_10MHZCLKPWEN, GetBitmap(26),
		 wxNullBitmap, TRUE, -1, -1, (wxObject *) NULL, _T("10 MHz Clock Power Enable"));
	 
	 pDibuToolBar->AddTool(CSCBringupFrame::ID_BTN_400MHZCLKPWEN, GetBitmap(27),
		 wxNullBitmap, TRUE, -1, -1, (wxObject *) NULL, _T("400 MHz Clock Power Enable"));
	 
	 pDibuToolBar->Realize();

    AddToolbar(pDibuToolBar);
}

void
CSCToolbarManager::CreateVIS16Toolbar()
{

    long lStyle = wxTB_FLAT | wxTB_HORIZONTAL | wxTB_DOCKABLE | wxTB_TEXT;

    wxToolBar *pVIS16ToolBar =
        new wxToolBar(m_pMainFrame, ID_VIS16_TOOLBAR, wxDefaultPosition,
                      wxDefaultSize, lStyle);

    pVIS16ToolBar->AddTool(CSCBringupFrame::ID_BTN_VIS16_MAIN, GetBitmap(21),
                        _T("Main Panel"), _T("Main Panel"));
    pVIS16ToolBar->AddTool(CSCBringupFrame::ID_BTN_VIS16_MEASUREMENT, GetBitmap(22),
                        _T("Measurement Panel"), _T("Measurement Panel"));
    pVIS16ToolBar->AddTool(CSCBringupFrame::ID_BTN_VIS16_COMPARATOR, GetBitmap(23),
                        _T("Comparator Panel"), _T("Comparator Panel"));
#ifdef VIS16_SELFTEST
	pVIS16ToolBar->AddTool(CSCBringupFrame::ID_BTN_VIS16_SELFTEST, GetBitmap(24),
                        _T("Selftest Panel"), _T("Selftest Panel"));
#endif

    pVIS16ToolBar->Realize();

    AddToolbar(pVIS16ToolBar);
}
