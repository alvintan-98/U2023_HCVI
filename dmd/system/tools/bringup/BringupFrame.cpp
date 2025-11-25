// BringupFrame.cpp: implementation of the CSCBringupFrame class.
//
//////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef _MSC_VER
#pragma warning ( disable : 4786)       //AA.
#endif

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

#include <wx/fontdlg.h>
#include <fstream>
#include <iostream>
using namespace std;

#include "BringupFrame.h"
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
#include "BringupApp.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "Tester.h"
#include "SpinCtrl.h"
#include "UramBraView.h"

#include "OutputText.h"
#include "DebugSettings.h"
#include "wx/string.h"
#include "CommandWizard.h"
#include "RightPanel.h"
#include "BottomPanel.h"
#include "Debuger.h"
#include "DebugThread.h"
#include "PpmuDoc.h"
#include "PpmuView.h"
#include "Dpin96CntrResDoc.h"
#include "Dpin96CntrResView.h"
#include "PateDriverDoc.h"
#include "PateDriverView.h"
#include "PateComparatorDoc.h"
#include "PateComparatorView.h"
#include "PElevelsView.h"
#include "PeDriveCompareStateView.h"

//#include "ColorDlg.h"

#include "BPMSlotEventRoutingView.h"
#include "VenusView.h"          //for zoom
#include "MenubarManager.h"
#include "InstDIBU.h"
#include "RelayLoadBoard.h"

#include "bitmaps/new.xpm"
#include "bitmaps/open.xpm"
#include "bitmaps/save.xpm"
#include "bitmaps/copy.xpm"
#include "bitmaps/cut.xpm"
#include "bitmaps/paste.xpm"
#include "bitmaps/print.xpm"
#include "bitmaps/help.xpm"

#ifdef STATUS_MAILBOX
#endif //STATUS_MAILBOX

#include <wx/stattext.h>
#include <wx/event.h>

#define PG_TEST 0
#if PG_TEST && defined(__WXDEBUG__)
static int pgtime = 0;
#endif

DEFINE_EVENT_TYPE(wxEVT_MY_CUSTOM_COMMAND)

#define EVT_MY_CUSTOM_COMMAND(id, fn) \
    DECLARE_EVENT_TABLE_ENTRY( \
        wxEVT_MY_CUSTOM_COMMAND, id, wxID_ANY, \
        (wxObjectEventFunction)(wxEventFunction) wxStaticCastEvent( wxCommandEventFunction, &fn ), \
        (wxObject *) NULL \
    ),


//////////////////////////////////////////////////////////////////////
// CSCBringupFrame
//////////////////////////////////////////////////////////////////////

/*
* This is the top-level window of the application.
*/

IMPLEMENT_CLASS(CSCBringupFrame, wxDocMDIParentFrame)

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCBringupFrame, wxDocMDIParentFrame)
  EVT_MY_CUSTOM_COMMAND(wxID_ANY, CSCBringupFrame::OnStatusBar)

  EVT_IDLE(CSCBringupFrame::OnIdle)

  EVT_COMBOBOX(ID_COMBO_INSTRUMENTS, CSCBringupFrame::OnIntrumentCombo)
  EVT_MENU(ID_BU_ABOUT, CSCBringupFrame::OnAbout) // ChooseFont 
  EVT_MENU(ID_BU_CONTENTS, CSCBringupFrame::OnContents)   

  EVT_MENU(ID_CLOSE, CSCBringupFrame::OnCloseView)    
  EVT_UPDATE_UI(ID_CLOSE, CSCBringupFrame::OnUpdateCloseView)    

  EVT_MENU(ID_BTN_DPIN96_INIT, CSCBringupFrame::OnDpin96Init)    
  EVT_UPDATE_UI(ID_BTN_DPIN96_INIT, CSCBringupFrame::OnUpdateDpin96Init)    

  EVT_MENU(ID_BTN_COMMANDWIZARD, CSCBringupFrame::OnCommandWizard)    
  EVT_UPDATE_UI(ID_BTN_COMMANDWIZARD, CSCBringupFrame::OnUpdateCommandWizard)    

  EVT_TOOL(ID_BTN_BROADCAST, CSCBringupFrame::OnBroadcast)      

  EVT_COMBOBOX (ID_COMBO_CHANNELSELECTOR, CSCBringupFrame::ChannelSelected)
  
  EVT_MENU(ID_RUN_OUTPUT, CSCBringupFrame::OnRunOutput) 
  
  EVT_TOOL(CSCOutputText::ID_HIDE, CSCBringupFrame::OnOutputHide)  

  EVT_TOOL(ID_TREE, CSCBringupFrame::OnTreeHide)    
  
//  EVT_UPDATE_UI(ID_TREE, CSCBringupFrame::OnUpdateTree)  

  EVT_TOOL(CSCOutputText::ID_CLEAR, CSCBringupFrame::OnClearOutput)
  EVT_UPDATE_UI(CSCOutputText::ID_CLEAR, CSCBringupFrame::OnUpdateClearOutput)

  EVT_MENU(CSCBringupFrame::ID_DBGSETTINGS, CSCBringupFrame::OnDebugSettings)
  //EVT_MENU(CSCBringupFrame::ID_COLORMODE, CSCBringupFrame::OnColorMode)
  EVT_UPDATE_UI(CSCBringupFrame::ID_DBGSETTINGS, CSCBringupFrame::OnUpdateDebugSettings)
  EVT_SIZE(CSCBringupFrame::OnSize)

  EVT_MENU(CSCBringupFrame::ID_BI_STATE, CSCBringupFrame::OnBiPageDlg)
  EVT_MENU(CSCBringupFrame::ID_BTN_TEST_POINT, CSCBringupFrame::OnTestPointDlg)

  EVT_COMBOBOX(CSCBringupFrame::ID_COMBO_READDATARADIX, CSCBringupFrame::OnReadDataRadix)  
  EVT_UPDATE_UI(CSCBringupFrame::ID_COMBO_READDATARADIX, CSCBringupFrame::OnUpdateReadDataRadix)

  EVT_COMBOBOX(CSCBringupFrame::ID_COMBO_ZOOM, CSCBringupFrame::OnReadComboZoom)  
  EVT_UPDATE_UI(CSCBringupFrame::ID_COMBO_ZOOM, CSCBringupFrame::OnUpdateReadComboZoom)  

  EVT_TOOL(CSCBringupFrame::ID_BTN_TRANS_DATA_FROM, CSCBringupFrame::OnDataFromHw)
  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_TRANS_DATA_FROM, CSCBringupFrame::OnUpdateDataFromHw)

  EVT_TOOL(CSCBringupFrame::ID_BTN_TRANS_DATA_TO, CSCBringupFrame::OnDataToHw)
  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_TRANS_DATA_TO, CSCBringupFrame::OnUpdateDataToHw)
  EVT_TOOL(CSCBringupFrame::ID_BTN_COL_AUTO_SIZE, CSCBringupFrame::OnColAutoSize)
  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_COL_AUTO_SIZE, CSCBringupFrame::OnUpdateOnColAutoSize)
  EVT_SPINCTRL(ID_URAM_OFFSET, CSCBringupFrame::OnUramOffsetChanged)
#ifndef BU_WXWIN_2_8
  EVT_TEXT_ENTER(ID_URAM_OFFSET, CSCBringupFrame::OnUramOffsetChanged) 
#endif
  EVT_UPDATE_UI(ID_URAM_OFFSET, CSCBringupFrame::OnUpdateUramOffset)

  EVT_TOOL(CSCBringupFrame::ID_BTN_DEBUGRUN, CSCBringupFrame::OnRun)
  EVT_TOOL(CSCBringupFrame::ID_BTN_DEBUGREPEAT, CSCBringupFrame::OnRepeat)
  EVT_TOOL(CSCBringupFrame::ID_BTN_DEBUGSTEP, CSCBringupFrame::OnStep)
  EVT_TOOL(CSCBringupFrame::ID_BTN_DEBUGSTOP, CSCBringupFrame::OnStop)

  EVT_UPDATE_UI(CSCBringupFrame::ID_COMBO_INSTRUMENTS, CSCBringupFrame::OnUpdateInstruments)

  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_DEBUGRUN, CSCBringupFrame::OnUpdateRun)
  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_DEBUGREPEAT, CSCBringupFrame::OnUpdateRepeat)
  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_DEBUGSTEP, CSCBringupFrame::OnUpdateStep)
  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_DEBUGSTOP, CSCBringupFrame::OnUpdateStop)

  EVT_MENU(CSCBringupFrame::ID_SELECTALL, CSCBringupFrame::OnSelectAll)
  EVT_MENU(CSCBringupFrame::ID_UNDO, CSCBringupFrame::OnUndo)
  EVT_MENU(CSCBringupFrame::ID_REDO, CSCBringupFrame::OnRedo)
  EVT_MENU(CSCBringupFrame::ID_CUT, CSCBringupFrame::OnCut)
  EVT_MENU(CSCBringupFrame::ID_COPY, CSCBringupFrame::OnCopy)
  EVT_MENU(CSCBringupFrame::ID_PASTE, CSCBringupFrame::OnPaste)
  EVT_MENU(CSCBringupFrame::ID_CLEAR, CSCBringupFrame::OnClear)

  EVT_UPDATE_UI(CSCBringupFrame::ID_SELECTALL, CSCBringupFrame::OnUpdateSelectAll)
  EVT_UPDATE_UI(CSCBringupFrame::ID_UNDO, CSCBringupFrame::OnUpdateUndo)
  EVT_UPDATE_UI(CSCBringupFrame::ID_REDO, CSCBringupFrame::OnUpdateRedo)
  EVT_UPDATE_UI(CSCBringupFrame::ID_CUT, CSCBringupFrame::OnUpdateCut)
  EVT_UPDATE_UI(CSCBringupFrame::ID_COPY, CSCBringupFrame::OnUpdateCopy)
  EVT_UPDATE_UI(CSCBringupFrame::ID_PASTE, CSCBringupFrame::OnUpdatePaste)
  EVT_UPDATE_UI(CSCBringupFrame::ID_CLEAR, CSCBringupFrame::OnUpdateClear)

  EVT_TOOL(CSCBringupFrame::ID_BTN_PGBURSTRUN, CSCBringupFrame::OnPGRun)
  EVT_TOOL(CSCBringupFrame::ID_BTN_PGBURSTSTOP, CSCBringupFrame::OnPGStop)
  EVT_TOOL(CSCBringupFrame::ID_BTN_PGBURSTSTOPINFLOOP, CSCBringupFrame::OnPGStopInfLoop)
  EVT_TOOL(CSCBringupFrame::ID_BTN_DIAGRAMVIEW, CSCBringupFrame::OnVenusDiagram)
  EVT_TOOL(CSCBringupFrame::ID_BTN_PPMUVIEW, CSCBringupFrame::OnPpmuDiagram)
  EVT_TOOL(CSCBringupFrame::ID_BTN_PATEDRIVERVIEW, CSCBringupFrame::OnPateDriverDiagram)
  EVT_TOOL(CSCBringupFrame::ID_BTN_PATECOMPARATORVIEW, CSCBringupFrame::OnPateComparatorDiagram)
  EVT_TOOL(CSCBringupFrame::ID_BTN_PATEDIAGANDTEST, CSCBringupFrame::OnPateDiagAndTestDiagram)
  EVT_TOOL(CSCBringupFrame::ID_BTN_CENTRALVIEW, CSCBringupFrame::OnCentralDiagram)
  EVT_TOOL(CSCBringupFrame::ID_BTN_CLONEPATECHANNEL, CSCBringupFrame::OnClonePateChannel)
  EVT_TOOL(CSCBringupFrame::ID_BTN_ZOOMIN, CSCBringupFrame::OnDiagramZoomIn)
  EVT_TOOL(CSCBringupFrame::ID_BTN_ZOOMOUT, CSCBringupFrame::OnDiagramZoomOut)
  EVT_TOOL(CSCBringupFrame::ID_BTN_DPS16_BLOCKDIAGRAM, CSCBringupFrame::OnDps16BlockDiagram)
  EVT_TOOL(CSCBringupFrame::ID_BTN_VIS16_MAIN, CSCBringupFrame::OnVIS16Main)
  EVT_TOOL(CSCBringupFrame::ID_BTN_VIS16_MEASUREMENT, CSCBringupFrame::OnVIS16Measurement)
  EVT_TOOL(CSCBringupFrame::ID_BTN_VIS16_COMPARATOR, CSCBringupFrame::OnVIS16Comparator)
#ifdef VIS16_SELFTEST
  EVT_TOOL(CSCBringupFrame::ID_BTN_VIS16_SELFTEST, CSCBringupFrame::OnVIS16Selftest)
#endif
  EVT_TOOL(CSCBringupFrame::ID_BTN_EVENTROUTING, CSCBringupFrame::OnBPMSlotEventRouting)
  EVT_TOOL(CSCBringupFrame::ID_BTN_EVENTCONFIG, CSCBringupFrame::OnBPMLogicEventConfig)
  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_EVENTROUTING, CSCBringupFrame::OnUpdateBPMSlotEventRouting)
  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_EVENTCONFIG, CSCBringupFrame::OnUpdateBPMLogicEventConfig)

  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_PGBURSTRUN, CSCBringupFrame::OnUpdatePGRun)
  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_PGBURSTSTOP, CSCBringupFrame::OnUpdatePGStop)
  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_PGBURSTSTOPINFLOOP, CSCBringupFrame::OnUpdatePGStopInfLoop)

  EVT_MENU(CSCBringupFrame::ID_BTN_RELLOADBOARD, CSCBringupFrame::OnRelayLoadBoard)
  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_RELLOADBOARD, CSCBringupFrame::OnUpdateRelayLoadBoard)

#ifdef STATUS_MAILBOX
  EVT_MENU(CSCBringupFrame::ID_MENU_SMB_STATE, CSCBringupFrame::OnStatusMailBoxState)
  EVT_MENU_RANGE(CSCBringupFrame::ID_MENU_SMB_GENFAULT+1, CSCBringupFrame::ID_MENU_SMB_FAULT_LAST, CSCBringupFrame::OnGenFault)  

  EVT_UPDATE_UI(CSCBringupFrame::ID_MENU_SMB_STATE, CSCBringupFrame::OnUpdateSmbState)
  EVT_UPDATE_UI(CSCBringupFrame::ID_MENU_SMB_GENFAULT, CSCBringupFrame::OnUpdateGenFault)
#endif //STATUS_MAILBOX 

  EVT_TOOL(CSCBringupFrame::ID_BTN_INCREMENT, CSCBringupFrame::OnIncrement)
  EVT_TOOL(CSCBringupFrame::ID_BTN_DECREMENT, CSCBringupFrame::OnDecrement)

  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_INCREMENT, CSCBringupFrame::OnUpdateIncrement)
  EVT_UPDATE_UI(CSCBringupFrame::ID_BTN_DECREMENT, CSCBringupFrame::OnUpdateDecrement)

  EVT_TOOL(CSCBringupFrame::ID_BTN_10MHZCLKPWEN, CSCBringupFrame::On10MHzClkPwEn)
  EVT_TOOL(CSCBringupFrame::ID_BTN_400MHZCLKPWEN, CSCBringupFrame::On400MHzClkPwEn)
  
END_EVENT_TABLE()
 /* *INDENT-ON* */



     SZoomValue CSCBringupFrame::m_sZoom[ZOOM_SCALE_COUNT] = {
         {1, "100%"},
         {2, "200%"},
         {3, "300%"}
     };



CSCBringupFrame::CSCBringupFrame(wxDocManager * pManager, wxFrame * pFrame,
                                 const wxString & sTitle, const wxPoint & pos,
                                 const wxSize & size, long lType, bool bStopOnFail):
wxDocMDIParentFrame(pManager, pFrame, -1, sTitle, pos, size, lType,
                    _T("myFrame")),
m_pThread(NULL),
m_statbmp(0),
m_ePgState(PG_STOPPED),
m_pPgTimer(NULL),
m_uiRepeats(1),
m_bBackwardDPin128(false),
m_bDpin96BurstRW(false),
m_bStopOnFail(bStopOnFail),
m_bDpin96RawAddrValid(true),
m_iUramOff(0),
m_eDebugState(DEBUG_STOPPED),
m_eDebugging(ID_BTN_DEBUGSTOP),
m_bEnableDebug(true),
m_bIsBTSfile(false),
m_pRightPanel(NULL),
m_iInstSel(0),
m_bRunFromCursor(false),
m_bEnableBreakpoints(false)
, m_uiBurstStartAddr(0)
{

#ifdef __WXGTK24__
    wxArtProvider::Push(new CSCArtProvider);
#endif

    m_pHelp =
        new wxHtmlHelpController(wxHF_TOOLBAR | wxHF_CONTENTS | wxHF_BOOKMARKS
                                 | wxHF_PRINT);

    m_pTester = new CSCBuTester(this);
    CSCInstrument::SetTester(m_pTester);
    m_pTester->InitTester();

    m_pDebugger = new CSCDebugger(this);
    m_pTbManager = new CSCToolbarManager(this);
    m_pMenuBarMan = new CSCMenubarManager(this);

    if (wxGetApp().GetBuMode() == CSCBringupApp::BU_REGULAR
        && (CSCInstDpin96::InstDpin96Count() ))
        m_pRightPanel = new CSCRightPanel(this);

    m_pBottomPanel = new CSCBottomPanel(this);
    m_pTextWindow = m_pBottomPanel->GetOutputText();
    //m_pRightPanel->Hide();

    CreateToolBar(+wxNO_BORDER | wxTB_FLAT | wxTB_HORIZONTAL |
                  wxCLIP_CHILDREN);
    InitToolBar(GetToolBar());

    m_pTextWindow->Init(m_pTester);

    CreateStatusBar(ST_FIELDS);
    InitStatusBar(GetStatusBar());

    m_pDpin96RegCmd = new CSCDpin96RegCmd();

    if (m_pTester->InstrumentCount()) {
        m_pCmbInstr->SetSelection(m_iInstSel);
    } else {
        GetToolBar()->EnableTool(ID_BTN_BROADCAST, false);
    }

    m_iBeforeAll = 0;
    m_eOmniStatus = ST_OMNIALL;
    m_bInfLoop = false;
    m_bContinueInfLoop = m_bInfLoop;

    if (m_pTester->InstDpin96Count())
        m_pTbManager->CreatePGToolbar();

    if(m_pTester->InstDps16Count())
        m_pTbManager->CreateDps16Toolbar();

    if( m_pTester->InstVIS16Count() )
        m_pTbManager->CreateVIS16Toolbar();

    if( m_pTester->InstDIBUCount() )
        m_pTbManager->CreateDibuToolbar();

    m_iChannel = 0;
    m_dZoomValue = 1;
    m_iZoomSelection = 0;
    InitHelp();

}

CSCBringupFrame::~CSCBringupFrame()
{
    if (m_pPgTimer)
        delete m_pPgTimer;

    if (m_pDebugger) {
        delete m_pDebugger;
    }
    if (m_pTester) {
        delete m_pTester;
    }
    delete m_pDpin96RegCmd;

    if (m_pTbManager) {
        delete m_pTbManager;
    }
    delete m_pMenuBarMan;

    const wxString file = "BringupHelp.zip_zip_bringup.hhp.cached";
    if( ::wxFileExists(file) )
    {
      ::wxRemoveFile(file);
    }

    delete m_pHelp;
    delete wxConfig::Set(NULL);
}


void
CSCBringupFrame::OnRunOutput(wxCommandEvent & event)
{
    GetStatusBar()->SetStatusText(event.GetString(), ST_RUN);
}

void
CSCBringupFrame::InitHelp()
{
    m_pHelp->UseConfig(wxConfig::Get());
    bool ret;

    m_pHelp->SetTempDir(wxT("."));

    wxFileSystem::AddHandler(new wxZipFSHandler);

    ret = m_pHelp->AddBook(wxFileName(wxT("BringupHelp.zip"), wxPATH_UNIX));
    if (!ret) {
        const char *dmd = getenv("CUSTOMER_DIR");

        if (dmd) {
            wxString hlpPath(dmd);

            hlpPath += "/doc/dmd";

            if (m_pHelp->
                AddBook(wxFileName
                        (hlpPath, wxT("BringupHelp.zip"), wxPATH_UNIX)))
                return;
        }
        // wxMessageBox(wxT("Failed adding book BringupHelp.zip"));
    }
}

void
CSCBringupFrame::OnContents(wxCommandEvent & WXUNUSED(event))
{
    m_pHelp->DisplayContents();
}

void
CSCBringupFrame::OnAbout(wxCommandEvent & WXUNUSED(event))
{
    wxString strTitle;

    strTitle.Printf(
		"\n"
		"Bringup Tool Version: 1.1\n"
		"\n"
		"%s\n"
		"\n"
		"%s",
		wxGetApp().DndMarketingVersion().c_str(),
		wxGetApp().GetCCaseId().c_str());

    (void) _MessageBox(strTitle, _T("About Bringup"));

}

void
CSCBringupFrame::OnCloseView(wxCommandEvent & event)
{
    //m_pCmbChannelSel->Hide();
    wxDocManager *pDocManager = wxGetApp().GetDocManager();

    pDocManager->OnFileClose(event);
}

void
CSCBringupFrame::OnUpdateCloseView(wxUpdateUIEvent & event)
{
    wxDocManager *pDocManager = wxGetApp().GetDocManager();

    pDocManager->OnUpdateFileClose(event);
}

void CSCBringupFrame::OnDpin96Init(wxCommandEvent& WXUNUSED(event) )
{
    EnableDebug(false);

    if(_MessageBox("Do you want to initialize currently selected Dpin96?", 
                "Confirmation",
                wxYES_NO | wxICON_QUESTION)  == wxYES)
    {
        wxBusyCursor busyCursor;     

        GetOutputTxtWnd()->Clear();

#ifdef REDIRECT_STDOUT
        GetOutputTxtWnd()->AppendText("Initializing currently selected Dpin96 ...\n");
        wxGetApp().WxGtkRedirectStdout(false);
#endif
        ((CSCInstDpin96*)SelectedBoard())->InitInstrument();

#ifdef REDIRECT_STDOUT
        wxGetApp().WxGtkRestoreStdout();
#endif
        
        GetOutputTxtWnd()->AppendText("Dpin96 map-init done.\n");
    }
    EnableDebug(true);
}

void CSCBringupFrame::OnUpdateDpin96Init(wxUpdateUIEvent& event)
{  
  event.Enable(    m_pTester->InstrumentCount() 
          && IsCurrInst(CSCBuCommon::IT_DPin96)
          && m_bEnableDebug
          && m_eDebugState == DEBUG_STOPPED);
}

void
CSCBringupFrame::OnCommandWizard(wxCommandEvent & WXUNUSED(event))
{
    m_pDpin96RegCmd->SetInstDpin96((CSCInstDpin96 *) SelectedBoard());
    m_pDpin96RegCmd->m_pDpin96Rd->DefautRadix(GetReadDataRadix());
// GetSelectedSection();

    CSCCommandWizard dlgWizard(this, m_pDpin96RegCmd);

    dlgWizard.CenterOnParent();
    if (dlgWizard.ShowModal() == wxID_OK) {

    }
}
void
CSCBringupFrame::OnUpdateCommandWizard(wxUpdateUIEvent & event)
{
    event.Enable(m_pTester->InstrumentCount()
				 && IsCurrInst(CSCBuCommon::IT_DPin96)
                 && m_bEnableDebug
                 && m_eDebugState == DEBUG_STOPPED && IsActiveBringupView());
}

void
CSCBringupFrame::OnBroadcast(wxCommandEvent & event)
{
    m_pTester->SetBroadcast(!!event.GetInt());
}

void
CSCBringupFrame::OnTreeHide(wxCommandEvent & event)
{
    event.GetInt()? m_pRightPanel->Show() : m_pRightPanel->Hide();      
    wxSizeEvent evt;

    OnSize(evt);
}

void
CSCBringupFrame::OnOutputHide(wxCommandEvent & event)
{
    event.GetInt()? m_pBottomPanel->Show() : m_pBottomPanel->Hide();
    wxSizeEvent evt;

    OnSize(evt);
}

void
CSCBringupFrame::OnClearOutput(wxCommandEvent & event)
{
    m_pTextWindow->OnClear(event);
}

void
CSCBringupFrame::OnUpdateClearOutput(wxUpdateUIEvent & event)
{
    m_pTextWindow->OnUpdateClear(event);
}

void
CSCBringupFrame::ShowOutput(bool bShow, int iTab /*= 0*/ )
{
    bool bIsShown = m_pBottomPanel->IsShown();

    if (bIsShown = false && bShow == false ||
        bIsShown == bShow && m_pBottomPanel->GetSelection() == iTab)
        return;


    if (bShow) {
        if (bIsShown != bShow)
            m_pBottomPanel->Show();

        m_pBottomPanel->SetSelection(iTab);
    } else {
        m_pBottomPanel->Hide();
    }

    wxSizeEvent evt;

    OnSize(evt);

    GetToolBar()->ToggleTool(CSCOutputText::ID_HIDE, bShow);
}

/*
 * 
void CSCBringupFrame::OnUpdateTree(wxUpdateUIEvent& event)
{  
  m_pTextWindow->OnUpdateClear(event);
}
*/

void
CSCBringupFrame::InitToolBar(wxToolBar * pToolBar)
{
    int i;
    const int iBitmaps = 8;
    wxBitmap *bitmaps[8];

    bitmaps[0] = new wxBitmap(new_xpm);
    bitmaps[1] = new wxBitmap(open_xpm);
    bitmaps[2] = new wxBitmap(save_xpm);
    bitmaps[3] = new wxBitmap(copy_xpm);
    bitmaps[4] = new wxBitmap(cut_xpm);
    bitmaps[5] = new wxBitmap(paste_xpm);
    bitmaps[6] = new wxBitmap(print_xpm);
    bitmaps[7] = new wxBitmap(help_xpm);

    int iWidth = 24;
    int iCurrentX = 5;

    pToolBar->AddTool(wxID_NEW, *(bitmaps[0]), wxNullBitmap, FALSE, iCurrentX,
                      -1, (wxObject *) NULL, _T("New file"));

    iCurrentX += iWidth + 5;
    pToolBar->AddTool(wxID_OPEN, *bitmaps[1], wxNullBitmap, FALSE, iCurrentX,
                      -1, (wxObject *) NULL, _T("Open file"));

    iCurrentX += iWidth + 5;
    pToolBar->AddTool(wxID_SAVE, *bitmaps[2], wxNullBitmap, FALSE, iCurrentX,
                      -1, (wxObject *) NULL, _T("Save file"));

    /* iCurrentX += iWidth + 5;
     * pToolBar->AddSeparator();
     * pToolBar->AddTool(wxID_COPY, *bitmaps[3], wxNullBitmap, FALSE, iCurrentX, -1, (wxObject *) NULL, _T("Copy"));
     * 
     * iCurrentX += iWidth + 5;
     * pToolBar->AddTool(wxID_CUT, *bitmaps[4], wxNullBitmap, FALSE, iCurrentX, -1, (wxObject *) NULL, _T("Cut"));
     * 
     * iCurrentX += iWidth + 5;
     * pToolBar->AddTool(wxID_PASTE, *bitmaps[5], wxNullBitmap, FALSE, iCurrentX, -1, (wxObject *) NULL, _T("Paste"));
     */
    iCurrentX += iWidth + 5;
    pToolBar->AddSeparator();


    //pToolBar->AddTool(ID_BTN_COMMANDWIZARD, GeneralTb(2), wxNullBitmap, FALSE, iCurrentX, -1, (wxObject *) NULL, _T("Command Wizard"));
    //iCurrentX += iWidth + 5; //06.05.04

    pToolBar->AddTool(ID_BTN_BROADCAST, GeneralTb(5), wxNullBitmap, TRUE,
                      iCurrentX, -1, (wxObject *) NULL, _T("Broadcast"));
    iCurrentX += iWidth + 5;

    // neither the generic nor Motif native toolbars really support this
#if (wxUSE_TOOLBAR_NATIVE && !USE_GENERIC_TBAR) && !defined(__WXMOTIF__) && !defined(__WXX11__) && !defined(__WXMAC__)
    // adding a combo to a vertical toolbar is not very smart
    m_pCmbInstr =
        new wxComboBox(pToolBar, ID_COMBO_INSTRUMENTS, _T(""),
                       wxDefaultPosition, wxSize(200, -1), 0, (wxString *) 0,
                       wxCB_READONLY);

    for (int iInst = 0; iInst < m_pTester->InstrumentCount(); iInst++) {
        m_pCmbInstr->Append(m_pTester->InstInfoList() +
                            MAX_INST_INFO_CHAR * iInst);
    }


    pToolBar->AddControl(m_pCmbInstr);

    iCurrentX += iWidth + 5 + 200;

    m_pCmbReadDataRadix =
        new wxComboBox(pToolBar, ID_COMBO_READDATARADIX, _T(""),
                       wxDefaultPosition, wxSize(60, -1), 0, (wxString *) 0,
                       wxCB_READONLY);

    m_pCmbReadDataRadix->Append("Hex", (void *) CSCBuCommon::DATA_HEX);
    m_pCmbReadDataRadix->Append("Dec", (void *) CSCBuCommon::DATA_DEC);
    m_pCmbReadDataRadix->Append("Oct", (void *) CSCBuCommon::DATA_OCT);
    m_pCmbReadDataRadix->Append("Bin", (void *) CSCBuCommon::DATA_BIN);

    m_pCmbReadDataRadix->SetSelection(DR_HEX);

    pToolBar->AddControl(m_pCmbReadDataRadix);

    iCurrentX += iWidth + 5 + 50;
    //m_pCmbChannelSel = new CSCChanSelCombo(pToolBar, ID_COMBO_CHANNELSELECTOR, _T(""), wxDefaultPosition, wxSize(150,-1), 0, (wxString*)0 );  
    //pToolBar->AddControl(m_pCmbChannelSel);  

    //iCurrentX += iWidth + 5 + 150;    


#endif // toolbars which don't support controls

    pToolBar->AddSeparator();

    if (wxGetApp().GetBuMode() == CSCBringupApp::BU_REGULAR
        && CSCInstDpin96::InstDpin96Count()) {
        pToolBar->AddTool(ID_TREE, GeneralTb(3), wxNullBitmap, TRUE,
                          iCurrentX, -1, (wxObject *) NULL, _T("Tree View"));
        pToolBar->ToggleTool(ID_TREE, true);

        iCurrentX += iWidth + 5;
    }

    pToolBar->AddTool(CSCOutputText::ID_HIDE, GeneralTb(1), wxNullBitmap,
                      TRUE, iCurrentX, -1, (wxObject *) NULL, _T("Output"));
    pToolBar->ToggleTool(CSCOutputText::ID_HIDE, true);

    iCurrentX += iWidth + 5;
    pToolBar->AddTool(CSCOutputText::ID_CLEAR, GeneralTb(0), wxNullBitmap,
                      FALSE, iCurrentX, -1, (wxObject *) NULL,
                      _T("Clear output"));

    iCurrentX += iWidth + 5;
    pToolBar->AddSeparator();
    pToolBar->AddTool(ID_BU_ABOUT, *bitmaps[7], wxNullBitmap, FALSE,
                      iCurrentX, -1, (wxObject *) NULL, _T("Help"));

    iCurrentX += iWidth + 35;
    pToolBar->AddTool(ID_CLOSE, GeneralTb(4), wxNullBitmap, FALSE, iCurrentX,
                      -1, (wxObject *) NULL, _T("Close View"));

    pToolBar->Realize();

    for (i = 0; i < iBitmaps; i++)
        delete bitmaps[i];

}

void
CSCBringupFrame::InitStatusBar(wxStatusBar * pStatBar)
{
    wxString s;
    const int widths[] = { -1, 45, 240, 90, 125 };

    pStatBar->SetFieldsCount(ST_FIELDS, widths);

    s.Printf(_T("Repeat %d"), m_uiRepeats);
    pStatBar->SetStatusText(s, ST_REPEAT);
}


#ifdef STATUS_MAILBOX

void
CSCBringupFrame::UpdateSMBStatusBar()
{
    wxStatusBar *pStatBar = GetStatusBar();
    const char **xpm = 0;

    CSCInstrument *pInst = SelectedBoard();
    bool bBoardHasSMB = pInst->HasStatusMailbox();

    if (bBoardHasSMB) {
        bool bBusMState = pInst->getBusMasteringState();

        if (bBusMState)
            xpm = mailbox_xpm;
        else
            xpm = mailbox_dis_xpm;
    } else {
        xpm = mailbox_none_xpm;
    }


    if (m_statbmp)
        m_statbmp->SetBitmap(wxIcon(xpm));
    else
        m_statbmp = new wxStaticBitmap(pStatBar, -1, wxIcon(xpm));

    wxRect rect;

    pStatBar->GetFieldRect(ST_SMB, rect);
    wxSize size = m_statbmp->GetSize();

    m_statbmp->Move(rect.x + (rect.width - size.x) / 2,
                    rect.y + (rect.height - size.y) / 2);


}
#endif //STATUS_MAILBOX

void
CSCBringupFrame::OnSize(wxSizeEvent & event)
{
    int iW, iH;

    GetClientSize(&iW, &iH);

    if (iW == 0 && iH == 0) {
        event.Skip();
        return;
    }
    //output window
    int iLogwinHight = 0;

    if (m_pBottomPanel->IsShown()) {
        iLogwinHight = (int) (iH * m_pBottomPanel->GetProportion());
        m_pBottomPanel->SetSize(0, iH - iLogwinHight, iW, iLogwinHight);
    }

    GetClientWindow()->SetSize(0, m_pTbManager->GetLayoutY(), iW,
                               iH - iLogwinHight -
                               m_pTbManager->GetLayoutY());



    // tree control
    if (m_pRightPanel && m_pRightPanel->IsShown()) {
        int iPanelW = 0;
        int tbY = 0;

        if (m_pTbManager) {
            tbY = m_pTbManager->GetLayoutY();
        }

        iPanelW = (int) (iW * m_pRightPanel->GetProportion());

        m_pRightPanel->SetSize(iW - iPanelW, 0 + tbY, iPanelW,
                               iH - tbY - iLogwinHight);
        GetClientWindow()->SetSize(0, 0 + tbY, iW - iPanelW,
                                   iH - tbY - iLogwinHight);

    }
    // SPR 161384 Klocwork memory leak
    if (m_pTbManager) {
      m_pTbManager->LayoutToolbar();
    }

#ifdef STATUS_MAILBOX
    UpdateSMBStatusBar();
#endif //STATUS_MAILBOX

    // FIXME: On wxX11, we need the MDI frame to process this
    // event, but on other platforms this should not
    // be done.
#ifdef __WXUNIVERSAL__
    event.Skip();
#endif

}

void
CSCBringupFrame::OnDebugSettings(wxCommandEvent & WXUNUSED(event))
{
    //CSCBringupView *pActiveView = (CSCBringupView*)GetActiveView();

    CSCDebugSettings dlgSettings(this, m_uiRepeats,
                                 m_bBackwardDPin128, m_bDpin96BurstRW,
                                 m_bRunFromCursor, m_bStopOnFail,
                                 m_bDpin96RawAddrValid, m_bEnableBreakpoints);

    dlgSettings.CenterOnParent();
    if (dlgSettings.ShowModal() == wxID_OK) {
        m_uiRepeats = dlgSettings.GetRepCount();

        m_bBackwardDPin128 = dlgSettings.GetDPin128();
        m_bDpin96BurstRW = dlgSettings.GetDpin96BurstRW();
        m_bRunFromCursor = dlgSettings.GetRunFromCursor();
        m_bStopOnFail = dlgSettings.GetStopOnFail();
        m_bDpin96RawAddrValid = dlgSettings.GetDpin96RawAddrValid();
        m_bEnableBreakpoints = dlgSettings.GetEnableBreakpoints();

        wxString s;

        wxStatusBar *pStatBar = GetStatusBar();

        s.Printf(_T("Repeat %d"), m_uiRepeats);
        pStatBar->SetStatusText(s, ST_REPEAT);
    }
}

int
CSCBringupFrame::SelectedInstInd()
{
    return m_iInstSel;
}

CSCInstrument *
CSCBringupFrame::SelectedBoard()
{
    return m_pTester->GetSelectedInstrument();
}

//#define STREAM_TO_OUTTXT
#if defined(STREAM_TO_OUTTXT)
#endif //STREAM_TO_OUTTXT

void
CSCBringupFrame::Run(bool bNewThread, bool bOneLine, int iRepeats)
{
	if(m_eDebugState == DEBUG_RUNNING) 
		return;

	m_eDebugState = DEBUG_RUNNING;

    CSCBringupView *pBringupView = IsActiveBringupView();
	CSCInstrument *pInst = SelectedBoard();

    if (!pBringupView)
        return;

    //   if(pBringupView->GetDocument()->IsModified() && !pBringupView->GetDocument()->Save())
    //      return; 

    wxGetApp().EnableMemViewEditing(false);
    m_pDebugView = pBringupView;

#if 0 && defined(DEVICE_DRIVER)
	pInst->GetDeviceDriver()->invalidateCache();
#endif

    m_pDebugger->SetActiveInstrument(pInst);
    m_eDebugState = DEBUG_RUNNING;

    m_pDebugView->GetMDIChildFrame()->Disable();
    m_pTextWindow->Clear();
    GetStatusBar()->SetStatusText("", ST_RUN);

    wxString strTitle;

    m_pDebugView->GetDocument()->GetPrintableName(strTitle);

    m_pDebugger->InitDebugger(m_pDebugView);

    strTitle += " : Running script ...\n";

#if defined(STREAM_TO_OUTTXT)

    //wxTextCtrl *control = new wxTextCtrl(...);
    std::streambuf * sbOld = std::cout.rdbuf();
    std::cout.rdbuf(*m_pTextWindow);
    // use cout as usual, the output appears in the text control

    cout << strTitle.c_str();

    std::cout.rdbuf(sbOld);

#else //STREAM_TO_OUTTXT
    m_pTextWindow->AppendText(strTitle);
#endif //STREAM_TO_OUTTXT

    ::wxBeginBusyCursor();

    m_bDpin96RawAddrValidTmp = GetDpin96RawAddrValid();
    m_bDpin96BurstRWTmp = GetDpin96BurstRW();

    if (bNewThread) {
        m_pThread =
            new CSCDebugThread(m_pDebugger, m_pDebugView->GetTextEdit(),
                               bOneLine, iRepeats);
        m_pThread->Run();
    } else {
        m_pDebugger->Run(false, bOneLine, iRepeats);
    }
}

void
CSCBringupFrame::OnRun(wxCommandEvent & WXUNUSED(event))
{
	if(m_eDebugState == DEBUG_STOPPED)
	{
		m_eDebugging = ID_BTN_DEBUGRUN;
		ShowOutput(true);
		Run(true, false, 0);
	}
}

void
CSCBringupFrame::OnRepeat(wxCommandEvent & WXUNUSED(event))
{
	if(m_eDebugState == DEBUG_STOPPED)
	{
		m_eDebugging = ID_BTN_DEBUGREPEAT;
		ShowOutput(true);
		Run(true, true, m_uiRepeats);
	}
}

void
CSCBringupFrame::OnStep(wxCommandEvent & WXUNUSED(event))
{
	if(m_eDebugState == DEBUG_STOPPED)
	{
		m_eDebugging = ID_BTN_DEBUGSTEP;
		ShowOutput(true);
		Run(true, true, 0);
	}
}

void
CSCBringupFrame::OnStop(wxCommandEvent & WXUNUSED(event))
{
    if (!m_pThread)
        return;

    m_pThread->Delete();
    delete m_pThread;

    m_pThread = NULL;
    Stop();
}

void
CSCBringupFrame::Stop()
{
	m_eDebugState = DEBUG_STOPPED;

    EnableDebug(false);
    if (m_pDebugger->m_sMessage.empty()) {
        m_pTextWindow->AppendText("Drawing reading data...");
    } else {
        m_pTextWindow->AppendText(m_pDebugger->m_sMessage.c_str());
    }
    ::wxYieldIfNeeded();



    m_pDebugger->
        ReplaceRdData(BaskwardDpin128()? CSCBuCommon::
                      DATA_NO_X_HEX : GetReadDataRadix());

    ::wxEndBusyCursor();
    wxGetApp().EnableMemViewEditing(true);

    SetDpin96RawAddrValid(m_bDpin96RawAddrValidTmp);
    SetDpin96BurstRW(m_bDpin96BurstRWTmp);

    EnableDebug(true);

	m_eDebugging = ID_BTN_DEBUGSTOP;
}

void
CSCBringupFrame::SetLineColStatus(long lRow, long lCol)
{
    wxString s;

    s.Printf(_T(" Ln %li, Col %li "), lRow + 1, lCol + 1);
    GetStatusBar()->SetStatusText(s, ST_EDIT);
}

void
CSCBringupFrame::OnUpdateReadDataRadix(wxUpdateUIEvent & event)
{
    event.Enable(m_pTester->InstrumentCount()
                 && !m_bBackwardDPin128);
}

void
CSCBringupFrame::OnUpdateDebugSettings(wxUpdateUIEvent & event)
{
    event.Enable(m_pTester->InstrumentCount() &&
                 m_eDebugState == DEBUG_STOPPED && IsActiveBringupView());
}

void
CSCBringupFrame::OnUpdateInstruments(wxUpdateUIEvent & event)
{
    event.Enable(m_pTester->InstrumentCount() &&
                 m_eDebugState == DEBUG_STOPPED && m_ePgState == PG_STOPPED);
}

void
CSCBringupFrame::OnUpdateRun(wxUpdateUIEvent & event)
{
//included to bypass GTK+ 2.10 bug: after clicking the tool button it loses the focus.
    event.Check(m_eDebugging == ID_BTN_DEBUGRUN);

	if(m_eDebugging != ID_BTN_DEBUGRUN) {
		event.Enable(m_bEnableDebug && m_eDebugState == DEBUG_STOPPED
					 && IsActiveBringupView());
	}
}

void
CSCBringupFrame::OnUpdateRepeat(wxUpdateUIEvent & event)
{
//included to bypass GTK+ 2.10 bug: after clicking the tool button it loses the focus.
    event.Check(m_eDebugging == ID_BTN_DEBUGREPEAT);

	if(m_eDebugging != ID_BTN_DEBUGREPEAT) {
		event.Enable(m_bEnableDebug && m_uiRepeats
					 && m_eDebugState == DEBUG_STOPPED && IsActiveBringupView());
	}
}

void
CSCBringupFrame::OnUpdateStep(wxUpdateUIEvent & event)
{
//included to bypass GTK+ 2.10 bug: after clicking the tool button it loses the focus.
	event.Check(m_eDebugging == ID_BTN_DEBUGSTEP);

	if(m_eDebugging != ID_BTN_DEBUGSTEP) {
		event.Enable(m_bEnableDebug && m_eDebugState == DEBUG_STOPPED
					 && IsActiveBringupView());
	}
}

void
CSCBringupFrame::OnUpdateStop(wxUpdateUIEvent & event)
{
    event.Enable(m_bEnableDebug && m_eDebugState == DEBUG_RUNNING
                 && IsActiveBringupView());
}

void
CSCBringupFrame::OnSelectAll(wxCommandEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
#ifdef __WXMSW__
        pBringupView->GetTextEdit()->OnSelectAll(event);
#else
        pBringupView->GetTextEdit()->SelectAll();
#endif
    }
}

void
CSCBringupFrame::OnUpdateSelectAll(wxUpdateUIEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
#ifdef __WXMSW__
        pBringupView->GetTextEdit()->OnUpdateSelectAll(event);
#else
        event.Enable(!pBringupView->GetTextEdit()->GetValue().IsEmpty());
#endif
    }
}

void
CSCBringupFrame::OnCut(wxCommandEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
        pBringupView->GetTextEdit()->OnCut(event);
    }
}
void
CSCBringupFrame::OnCopy(wxCommandEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
        pBringupView->GetTextEdit()->OnCopy(event);
    }
}
void
CSCBringupFrame::OnPaste(wxCommandEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
        pBringupView->GetTextEdit()->OnPaste(event);
    }
}
void
CSCBringupFrame::OnClear(wxCommandEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
#ifdef __WXMSW__
        pBringupView->GetTextEdit()->OnDelete(event);
#else
        CSCTextEdit *pEdit = pBringupView->GetTextEdit();
        long lFrom = 0, lTo = 0;

        pEdit->GetSelection(&lFrom, &lTo);
        pEdit->Remove(lFrom, lTo);
#endif
    }
}

void
CSCBringupFrame::OnUndo(wxCommandEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
        pBringupView->GetTextEdit()->OnUndo(event);
    }
}

void
CSCBringupFrame::OnRedo(wxCommandEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
        pBringupView->GetTextEdit()->OnRedo(event);
    }
}

void
CSCBringupFrame::OnUpdateUndo(wxUpdateUIEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
        pBringupView->GetTextEdit()->OnUpdateUndo(event);
    }
}

void
CSCBringupFrame::OnUpdateRedo(wxUpdateUIEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
        pBringupView->GetTextEdit()->OnUpdateRedo(event);
    }
}

void
CSCBringupFrame::OnUpdateCut(wxUpdateUIEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
        pBringupView->GetTextEdit()->OnUpdateCut(event);
    }
}

void
CSCBringupFrame::OnUpdateCopy(wxUpdateUIEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
        pBringupView->GetTextEdit()->OnUpdateCopy(event);
    }
}
void
CSCBringupFrame::OnUpdatePaste(wxUpdateUIEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
        pBringupView->GetTextEdit()->OnUpdatePaste(event);
    }
}
void
CSCBringupFrame::OnUpdateClear(wxUpdateUIEvent & event)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
#ifdef __WXMSW__
        pBringupView->GetTextEdit()->OnUpdateDelete(event);
#else
        CSCTextEdit *pEdit = pBringupView->GetTextEdit();
        long lFrom = 0, lTo = 0;

        pEdit->GetSelection(&lFrom, &lTo);
        event.Enable(lFrom != lTo);
#endif
    }
}

CSCBuCommon::EDataRadix CSCBringupFrame::GetReadDataRadix()
{
  //32_to_64_porting
    return (CSCBuCommon::EDataRadix) reinterpret_cast<intptr_t> (m_pCmbReadDataRadix->
        GetClientData(m_pCmbReadDataRadix->GetSelection()));
}

void
CSCBringupFrame::SetReadDataRadix(CSCBuCommon::EDataRadix iSel)
{
	switch (iSel) {
	case CSCBuCommon::DATA_HEX:
		m_pCmbReadDataRadix->SetSelection(DR_HEX);
		break;
	case CSCBuCommon::DATA_DEC:
		m_pCmbReadDataRadix->SetSelection(DR_DEC);
		break;
	case CSCBuCommon::DATA_OCT:
		m_pCmbReadDataRadix->SetSelection(DR_OCT);
		break;
	case CSCBuCommon::DATA_BIN:
		m_pCmbReadDataRadix->SetSelection(DR_BIN);
		break;
	case CSCBuCommon::DATA_FLOAT:
		m_pCmbReadDataRadix->SetSelection(DR_FLOAT);
		break;
	default:
		wxASSERT(0);
		break;
	}
}

void
CSCBringupFrame::AppendFloatReadDataRadix()
{
    if (m_pCmbReadDataRadix->GetCount() == DR_FLOAT)
        m_pCmbReadDataRadix->Append("Float", (void *) CSCBuCommon::DATA_FLOAT);
}

void
CSCBringupFrame::RemoveFloatReadDataRadix()
{
    if (m_pCmbReadDataRadix->GetCount() > DR_FLOAT) {
        m_pCmbReadDataRadix->Delete(DR_FLOAT);
        m_pCmbReadDataRadix->SetSelection(DR_HEX);
    }
}



void
CSCBringupFrame::OnIntrumentCombo(wxCommandEvent & WXUNUSED(event))
{
    m_iInstSel = m_pCmbInstr->GetSelection();
    IntrumentChanged();
}

void
CSCBringupFrame::IntrumentChanged()
{
    CSCBringupApp::EBuMode eBuMode = wxGetApp().GetBuMode();
    bool bIsDpin96 = eBuMode == CSCBringupApp::BU_REGULAR
	     && IsCurrInst(CSCBuCommon::IT_DPin96);

    if (m_pRightPanel)
        m_pRightPanel->Enable(bIsDpin96);

    UpdateMenuBar();

#ifdef STATUS_MAILBOX
    UpdateSMBStatusBar();
#endif //STATUS_MAILBOX

    if (bIsDpin96) {
        m_pTbManager->ShowToolbar(CSCToolbarManager::ID_PG_TOOLBAR);
        wxToolBar *pSendToolBar =
            m_pTbManager->ToolBarPtr(CSCToolbarManager::ID_SEND_TOOLBAR);
        if (pSendToolBar && pSendToolBar->IsShown()
            && m_pTbManager->
            ToolBarPtr(CSCToolbarManager::ID_COMWIZARD_TOOLBAR))
            m_pTbManager->
                ShowToolbar(CSCToolbarManager::ID_COMWIZARD_TOOLBAR);
    } else {
        m_pTbManager->HideToolbar(CSCToolbarManager::ID_PG_TOOLBAR);
        m_pTbManager->HideToolbar(CSCToolbarManager::ID_COMWIZARD_TOOLBAR);
    }


    //if (eBuMode == CSCBringupApp::BU_REGULAR
      //  && CSCInstDpin96::InstDpin96Count())
        //ShowNavigator(bIsDpin96);

	 if(IsCurrInst(CSCBuCommon::IT_DPS16)) 
		 m_pTbManager->ShowToolbar(CSCToolbarManager::ID_DPS16_TOOLBAR);
	 else
		 m_pTbManager->HideToolbar(CSCToolbarManager::ID_DPS16_TOOLBAR);

	 if(IsCurrInst(CSCBuCommon::IT_VIS16)) 
		 m_pTbManager->ShowToolbar(CSCToolbarManager::ID_VIS16_TOOLBAR);
	 else
		 m_pTbManager->HideToolbar(CSCToolbarManager::ID_VIS16_TOOLBAR);

	 if(IsCurrInst(CSCBuCommon::IT_DIBU)) 
	 {
		 m_pTbManager->ShowToolbar(CSCToolbarManager::ID_DIBU_TOOLBAR);
		 SetToolBarMenuClkPwEnButStates();
	 }
	 else
		 m_pTbManager->HideToolbar(CSCToolbarManager::ID_DIBU_TOOLBAR);

    // show navigator with appropriate tree
    bool bShowNav = false;
    if(bIsDpin96)
    {
        // SPR 161384 Klocwork memory leak
        if (m_pRightPanel) {
            m_pRightPanel->SetTree(CSCRightPanel::Dpin);
        }
        if (eBuMode == CSCBringupApp::BU_REGULAR && CSCInstDpin96::InstDpin96Count())
            bShowNav = true;
    }
    else
        ShowNavigator(bShowNav);

    if (m_pRightPanel)
        m_pRightPanel->Enable(bIsDpin96);
    // \show

	 /////////////////////////////////

    return;
}


#include "SramView.h"
#include "MemChnlRawView.h"
#include "BPMLogicEventConfigView.h"
#include "Dpin96FailCounterView.h"
#include "Dpin96ScanDataView.h"

void
CSCBringupFrame::ReadDataRadixByActiveView(wxView *pActiveView)
{
    if (pActiveView == NULL)
        return;

    if (pActiveView->IsKindOf(CLASSINFO(CSCDramRawView))
        || pActiveView->IsKindOf(CLASSINFO(CSCSramRawView))
        || pActiveView->IsKindOf(CLASSINFO(CSCMemRawView))
        || pActiveView->IsKindOf(CLASSINFO(CSCMemChnlRawView))
        || pActiveView->IsKindOf(CLASSINFO(CSCRegChnlRawView))
        || pActiveView->IsKindOf(CLASSINFO(CSCBPMLogicEventConfigView))
        || pActiveView->IsKindOf(CLASSINFO(CSCPeDriveCompareStateView))
        ) {
        CSCInteractView *pActiveView1 = ((CSCInteractView *) pActiveView);
        CSCRawMemGridTable *pTable =
            (CSCRawMemGridTable *) (pActiveView1->GetGrid()->GetTable());

        CSCBuCommon::EDataRadix radix = GetReadDataRadix();
        pTable->SetDataRadix(radix);

        //unsigned int uiMaxValue = pTable->GetCellMaxValue();

        pActiveView1->GetGrid()->AutoSizeColumns(false);
    } else {
        if (pActiveView->IsKindOf(CLASSINFO(CSCDpin96CntrResView))) {
            CSCDpin96CntrResView *pActiveView1 =
                ((CSCDpin96CntrResView *) pActiveView);
            ((CSCDpin96CntrResDoc *) pActiveView1->GetDocument())->
                ShowDataByRadix();
            pActiveView1->Drawing()->Refresh();
        } else if (pActiveView->IsKindOf(CLASSINFO(CSCVenusView))) {
            CSCVenusView *pActiveView1 = ((CSCVenusView *) pActiveView);

            ((CSCVenusDoc *) pActiveView1->GetDocument())->ShowDataByRadix();
            pActiveView1->Drawing()->Refresh();
        } else if (pActiveView->IsKindOf(CLASSINFO(CSCPpmuView))) {
            CSCPpmuView *pActiveView1 = ((CSCPpmuView *) pActiveView);

            ((CSCPpmuDoc *) pActiveView1->GetDocument())->ShowDataByRadix();
            pActiveView1->Drawing()->Refresh();
        } else if (pActiveView->IsKindOf(CLASSINFO(CSCPateDriverView))) {
            CSCPateDriverView *pActiveView1 =
                ((CSCPateDriverView *) pActiveView);
            ((CSCPateDriverDoc *) pActiveView1->GetDocument())->
                ShowDataByRadix();
            pActiveView1->Drawing()->Refresh();
        } else if (pActiveView->IsKindOf(CLASSINFO(CSCPateComparatorView))) {
            CSCPateComparatorView *pActiveView1 =
                ((CSCPateComparatorView *) pActiveView);
            ((CSCPateComparatorDoc *) pActiveView1->GetDocument())->
                ShowDataByRadix();
            pActiveView1->Drawing()->Refresh();
        }
		else if (pActiveView->IsKindOf(CLASSINFO(CSCDpin96FailCounterView))) {
			CSCInteractView *pActiveView1 = ((CSCInteractView *) pActiveView);
			CSCDpin96FailCounterGridTable *pTable =
				(CSCDpin96FailCounterGridTable *) (pActiveView1->GetGrid()->GetTable());

			CSCBuCommon::EDataRadix radix = GetReadDataRadix();
			pTable->SetDataRadix(radix);

			//unsigned int uiMaxValue = pTable->GetCellMaxValue();

			pActiveView1->GetGrid()->AutoSizeColumns(false);
		}
		else if (pActiveView->IsKindOf(CLASSINFO(CSCDpin96ScanDataView))) {
			CSCInteractView *pActiveView1 = ((CSCInteractView *) pActiveView);
			CSCDpin96ScanDataGridTable *pTable =
				(CSCDpin96ScanDataGridTable *) (pActiveView1->GetGrid()->GetTable());

			CSCBuCommon::EDataRadix radix = GetReadDataRadix();
			pTable->SetDataRadix(radix);
			//pActiveView1->GetGrid()->AutoSizeColumns(false);
			pActiveView1->GetGrid()->ForceRefresh();
		}
		else if (pActiveView->IsKindOf(CLASSINFO(CSCPElevelsView))) {
			((CSCInteractView *) pActiveView)->GetGrid()->ForceRefresh();
		}
    }
}

void
CSCBringupFrame::OnReadDataRadix(wxCommandEvent & WXUNUSED(event))
{
    wxView *pActiveView = GetActiveView();
//32_to_64_porting
	((CSCView*)pActiveView)->setViewDataRadix((CSCBuCommon::EDataRadix)reinterpret_cast<intptr_t>
		(m_pCmbReadDataRadix->GetClientData(m_pCmbReadDataRadix->GetCurrentSelection())));

	ReadDataRadixByActiveView(pActiveView);

}

void
CSCBringupFrame::AppendWizardCmd(int &iValidRepCount)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
        pBringupView->GetTextEdit()->AppendWizardCmd(m_pDpin96RegCmd->
                                                     GenerateScript
                                                     (iValidRepCount));
    }
}

void
CSCBringupFrame::ApplyWizardCmd(int &iValidRepCount)
{
    CSCBringupView *pBringupView = IsActiveBringupView();

    if (pBringupView) {
        //int nLines = pBringupView->GetTextEdit()->GetNumberOfLines();
        int nCount = m_pDpin96RegCmd->GetRepeat();

        pBringupView->GetTextEdit()->AppendWizardCmd(m_pDpin96RegCmd->
                                                     GenerateScript
                                                     (iValidRepCount));

        bool bRunFromCursor = m_bRunFromCursor;

        m_bRunFromCursor = true;

        if (nCount == 0)
            Run(false, true, 0);
        else
            Run(false, false, 0);

        m_bRunFromCursor = bRunFromCursor;

        Stop();
    }
}

CSCChanSelCombo *
CSCBringupFrame::GetChannelSelCombo()
{
    return m_pRightPanel->GetChannelSelCombo();
}

void
CSCBringupFrame::ChannelSelected(wxCommandEvent & event)
{
    event.Skip();
}

CSCBringupView *
CSCBringupFrame::IsActiveBringupView()
{
    wxView *pActiveView = GetActiveView();

    return (pActiveView && pActiveView->IsKindOf(CLASSINFO(CSCBringupView)))
        ? (CSCBringupView *) pActiveView : NULL;
}

CSCInteractView *
CSCBringupFrame::IsActiveInteractView()
{
    wxView *pActiveView = GetActiveView();

    return (pActiveView && pActiveView->IsKindOf(CLASSINFO(CSCInteractView)))
        ? (CSCInteractView *) pActiveView : NULL;
}

wxView *
CSCBringupFrame::GetActiveView()
{
    return wxGetApp().GetDocManager()->GetCurrentView();
};

void
CSCBringupFrame::OnDataFromHw(wxCommandEvent & WXUNUSED(event))
{
    wxBusyCursor busyCursor;

	CSCInstrument *pInst = SelectedBoard();

	

	if(pInst->InstrumentType() == CSCBuCommon::IT_DPin96)

		((CSCInstDpin96 *)pInst)->SaveBiPage();



    EnableDebug(false);
    ((CSCInteractDocBase *) GetActiveView()->GetDocument())->DataFromHw();
    EnableDebug(true);



	if(pInst->InstrumentType() == CSCBuCommon::IT_DPin96)

		((CSCInstDpin96 *)pInst)->RestoreBiPage();

}

void
CSCBringupFrame::OnUpdateDataFromHw(wxUpdateUIEvent & event)
{
    if (GetActiveView()
        && GetActiveView()->IsKindOf(CLASSINFO(CSCInteractView)))
        event.Enable(GetActiveView() && m_bEnableDebug);
    else
        event.Enable(m_bEnableDebug);
}

void
CSCBringupFrame::OnDataToHw(wxCommandEvent & WXUNUSED(event))
{
    wxBusyCursor busyCursor;
	CSCInstrument *pInst = SelectedBoard();

	

	if(pInst->InstrumentType() == CSCBuCommon::IT_DPin96)

		((CSCInstDpin96 *)pInst)->SaveBiPage();


    EnableDebug(false);
    ((CSCInteractDocBase *) GetActiveView()->GetDocument())->DataToHw();
    EnableDebug(true);


	if(pInst->InstrumentType() == CSCBuCommon::IT_DPin96)

		((CSCInstDpin96 *)pInst)->RestoreBiPage();

}

void
CSCBringupFrame::OnUpdateDataToHw(wxUpdateUIEvent & event)
{
    if (GetActiveView()
        && GetActiveView()->IsKindOf(CLASSINFO(CSCInteractView))) {
        CSCInteractView *pInteractView = IsActiveInteractView();

        event.Enable(m_bEnableDebug && pInteractView
                     && !((CSCInteractDoc *) pInteractView->GetDocument())->
                     IsReadOnly());        
    } else
        event.Enable(m_bEnableDebug);
}

void
CSCBringupFrame::OnColAutoSize(wxCommandEvent & WXUNUSED(event))
{
  if (GetActiveView()
    && GetActiveView()->IsKindOf(CLASSINFO(CSCInteractView))) {//?? onupdate already checked
    CSCInteractView *pInteractView = IsActiveInteractView();
    ngrid::wxGrid* pGrid = pInteractView->GetGrid();
    
    wxArrayInt  arrayCols = pInteractView->GetGrid()->GetSelectedCols();
    for(unsigned int i = 0; i < arrayCols.Count(); ++i)
      pInteractView->GetGrid()->AutoSizeColumn(arrayCols[i], false);
    
    ngrid::wxGridCellCoordsArray arrayTL= pGrid->GetSelectionBlockTopLeft();
    if(arrayTL.Count()==1)
      for(int i = 0; i< pGrid->GetNumberCols(); ++i)
        pInteractView->GetGrid()->AutoSizeColumn(i, false);
      
    pInteractView->GetGrid()->Refresh();
  }
}

void
CSCBringupFrame::OnUpdateOnColAutoSize(wxUpdateUIEvent & event)
{
  if (GetActiveView()
        && GetActiveView()->IsKindOf(CLASSINFO(CSCInteractView))) {
        CSCInteractView *pInteractView = IsActiveInteractView();
        // SPR 161384
        if (pInteractView)
        {
          ngrid::wxGrid* pGrid = pInteractView->GetGrid();
          if(pGrid)
          {
            wxArrayInt  arrayCols = pGrid->GetSelectedCols();  
            /**/
            ngrid::wxGridCellCoordsArray arrayTL= pGrid->GetSelectionBlockTopLeft();
            ngrid::wxGridCellCoordsArray arrayBR= pGrid->GetSelectionBlockBottomRight();
            /**/
            bool bEnable = (arrayCols.Count()!=0) || 
              (arrayTL.Count()==1 && arrayTL[0].GetRow()==0 && arrayTL[0].GetCol()==0 
              && arrayBR[0].GetRow()==pGrid->GetNumberRows()-1 && arrayBR[0].GetCol()==pGrid->GetNumberCols()-1);
            event.Enable(bEnable);
          }
          else
            event.Enable(false);
        }
        else
          event.Enable(false);
  }
   else
          event.Enable(false);
}

void
#ifndef BU_WXWIN_2_8
CSCBringupFrame::OnUramOffsetChanged(wxCommandEvent & event)
#else
CSCBringupFrame::OnUramOffsetChanged(wxSpinEvent & event)
#endif
{
    unsigned long iValue = event.GetInt();
    wxString strValue = event.GetString();

    if (!strValue.IsEmpty() && (!strValue.ToULong(&iValue) || iValue > 2047)) {
        m_pUramOffSpCtrl->SetValue(m_iUramOff);
        _MessageBox(wxString::
                    Format(wxT("'%s' : invalid value"), strValue.c_str()));
        return;
    }

    m_iUramOff = iValue;

    CSCBiPageSaver BiPageSaver(*((CSCInstDpin96 *) SelectedBoard()));

    EnableDebug(false);
    ((CSCUramBraView *) GetActiveView())->SetCtrlsVal(GetUramOff());
    EnableDebug(true);
}

void
CSCBringupFrame::OnUpdateUramOffset(wxUpdateUIEvent & event)
{
    event.Enable(GetActiveView()
                 && GetActiveView()->IsKindOf(CLASSINFO(CSCUramBraView))
                 && GetEnableDebug() && GetDebugState() == DEBUG_STOPPED);
}


void
CSCBringupFrame::OnSavePageReg(wxString strValue)
{
    assert(IsCurrInst(CSCBuCommon::IT_DPin96));
    wxBusyCursor busyCursor;

    m_pTextWindow->Clear();
    m_pTextWindow->AppendText("Saving BI Page register ...");
    EnableDebug(false);
    ((CSCInstDpin96 *) m_pTester->GetSelectedInstrument())->SavePageReg();
    EnableDebug(true);
    m_pTextWindow->Clear();
    wxString strTemp;

    strTemp.Printf("BI Page register value %s saved.", strValue.c_str());
    m_pTextWindow->AppendText(strTemp);
    ShowOutput(true);
}

void
CSCBringupFrame::OnRestorePageReg(wxString strValue)
{
    assert(IsCurrInst(CSCBuCommon::IT_DPin96));
    wxBusyCursor busyCursor;

    m_pTextWindow->Clear();
    m_pTextWindow->AppendText("Restoring BI Page register ...");
    EnableDebug(false);
    ((CSCInstDpin96 *) m_pTester->GetSelectedInstrument())->RestorePageReg();
    EnableDebug(true);
    m_pTextWindow->Clear();
    wxString strTemp;

    strTemp.Printf("BI Page register value %s restored.", strValue.c_str());
    m_pTextWindow->AppendText(strTemp);
    ShowOutput(true);
}

bool
CSCBringupFrame::IsCurrInst(CSCBuCommon::EInstrumentType eInstType)
{
    return m_pTester->GetInstrument(m_iInstSel)->InstrumentType() == eInstType;
}

CSCInstDpin96* 
CSCBringupFrame::FirstDpin96Inst()
{
	return m_pTester->FirstDpin96Inst();
}

wxString
CSCBringupFrame::SelBrdModuleSlot()
{
    return m_pTester->BoardModuleSlot(m_iInstSel);
}

void
CSCBringupFrame::ShowNavigator(bool bShow)
{
    if (!m_pRightPanel || m_pRightPanel->IsShown() == bShow)
        return;

    wxCommandEvent event;

    event.SetInt(bShow);
    OnTreeHide(event);
    GetToolBar()->ToggleTool(ID_TREE, bShow);
}

void
CSCBringupFrame::OnIdle(wxIdleEvent & event)
{
    event.Skip();
}

void
CSCBringupFrame::OnBiPageDlg(wxCommandEvent & WXUNUSED(event))
{
    CSCBiPageDlg dlgBiPage(this);

    dlgBiPage.CenterOnParent();
    dlgBiPage.ShowModal();
}

void
CSCBringupFrame::On10MHzClkPwEn(wxCommandEvent & event)
{
	CSCInstDIBU *pInst = (CSCInstDIBU *) SelectedBoard();
	bool bState = !!event.GetInt();
	pInst->set10MHzClkPwEnState(bState);

	GetToolbarManager()->ToolBarPtr(CSCToolbarManager::ID_DIBU_TOOLBAR)->ToggleTool(ID_BTN_10MHZCLKPWEN, bState);
	GetMenubarManager()->Change10MHzClkPwEnState(bState);
}

void
CSCBringupFrame::On400MHzClkPwEn(wxCommandEvent & event)
{
	CSCInstDIBU *pInst = (CSCInstDIBU *) SelectedBoard();
	bool bState = !!event.GetInt();
	pInst->set400MHzClkPwEnState(bState);

	GetToolbarManager()->ToolBarPtr(CSCToolbarManager::ID_DIBU_TOOLBAR)->ToggleTool(ID_BTN_400MHZCLKPWEN, bState);
	GetMenubarManager()->Change400MHzClkPwEnState(bState);
}

void
CSCBringupFrame::SetToolBarMenuClkPwEnButStates()
{
	CSCInstDIBU* pInst = (CSCInstDIBU*)SelectedBoard();
	wxToolBar *pToolBar = GetToolbarManager()->ToolBarPtr(CSCToolbarManager::ID_DIBU_TOOLBAR);
	bool b10MHzClkPwEnState = pInst->get10MHzClkPwEnState();
	bool b400MHzClkPwEnState = pInst->get400MHzClkPwEnState();
	
	GetMenubarManager()->Change10MHzClkPwEnState(b10MHzClkPwEnState);
	GetMenubarManager()->Change400MHzClkPwEnState(b400MHzClkPwEnState);
	pToolBar->ToggleTool(ID_BTN_10MHZCLKPWEN, b10MHzClkPwEnState);
	pToolBar->ToggleTool(ID_BTN_400MHZCLKPWEN, b400MHzClkPwEnState);
}

void
CSCBringupFrame::OnIncrement(wxCommandEvent &event)
{
   wxView *pActiveView = GetActiveView();

    if(pActiveView && pActiveView->IsKindOf(CLASSINFO(CSCMemChnlRawView)))
    {
      ((CSCMemChnlRawView *)pActiveView)->OnIncCellValue(event);
    }

}
void
CSCBringupFrame::OnDecrement(wxCommandEvent &event)
{
   wxView *pActiveView = GetActiveView();

    if(pActiveView && pActiveView->IsKindOf(CLASSINFO(CSCMemChnlRawView)))
    {
      ((CSCMemChnlRawView *)pActiveView)->OnDecCellValue(event);
    }

}

void
CSCBringupFrame::OnUpdateIncrement(wxUpdateUIEvent & event)
{
  wxView *pActiveView = GetActiveView();
  if(pActiveView && pActiveView->IsKindOf(CLASSINFO(CSCMemChnlRawView)))  
   ((CSCMemChnlRawView *)pActiveView)->OnUpdateIncBut(event);    
  else
    event.Enable(false);
}

void
CSCBringupFrame::OnUpdateDecrement(wxUpdateUIEvent & event)
{
  wxView *pActiveView = GetActiveView();
  if(pActiveView && pActiveView->IsKindOf(CLASSINFO(CSCMemChnlRawView)))  
   ((CSCMemChnlRawView *)pActiveView)->OnUpdateDecBut(event);    
  else
    event.Enable(false);

}

void
CSCBringupFrame::OnPGRun(wxCommandEvent & WXUNUSED(event))
{
    CSCInstDpin96 *pInstDpin =(CSCInstDpin96 *) SelectedBoard();

    unsigned int section = m_eOmniStatus - 1;

    CSCPGBurstDlg dlgPGBurst(this, m_eOmniStatus, m_iBeforeAll, m_bInfLoop, m_uiBurstStartAddr);

    dlgPGBurst.CenterOnParent();
    if (dlgPGBurst.ShowModal() == wxID_OK) {
        m_eOmniStatus = dlgPGBurst.GetOmniStatus();
        m_iBeforeAll = dlgPGBurst.GetBeforeAll();
        m_bInfLoop = dlgPGBurst.GetInfLoop();
        m_bContinueInfLoop = m_bInfLoop;
        m_uiBurstStartAddr = dlgPGBurst.GetBurstStartAddr();
        pInstDpin->WriteReg(m_uiBurstStartAddr, section, RegInd::m_PG_URAM_ADD, 0);

        PgRun();
    }
}

void
CSCBringupFrame::PgRun()
{
  int iSelOmnis = GetPgSelectedOmnis();
  
  
  if (((CSCInstDpin96 *) SelectedBoard())->PgStart(iSelOmnis, m_uiBurstStartAddr ))
    _MessageBox("Error: CSCKalosRT::w_rt_pg_start()");
  else {
    m_bEnableDebug = false;
    m_ePgState = PG_RUNNING;
    
    if (m_pPgTimer)
      delete m_pPgTimer;
    
    m_pPgTimer = new CSCPgTimer(this);
    m_pPgTimer->Start(1000);
    
    wxString strOmni = "Omni";
    
    if (iSelOmnis == 1)
      strOmni += "0";
    else if (iSelOmnis == 2)
      strOmni += "1";
    
    GetStatusBar()->
      SetStatusText(wxString::
      Format("%s PG is running%s...", strOmni.c_str(),( m_bContinueInfLoop ? " in loop" : "")),
      ST_RUN);
  }
}

void
CSCBringupFrame::OnPGStop(wxCommandEvent & WXUNUSED(event))
{
    if (((CSCInstDpin96 *) SelectedBoard())->PgStop())
        _MessageBox("Error: rt_pg_stop()");
    else
    {
        FrmPgStop();
        m_bContinueInfLoop = false;
    }

    if (m_pPgTimer->IsRunning()) {
        m_pPgTimer->Stop();
#if PG_TEST && defined(__WXDEBUG__)
        pgtime = 0;
#endif

    }
}

void
CSCBringupFrame::OnPGStopInfLoop(wxCommandEvent & WXUNUSED(event))
{
  m_bContinueInfLoop = false;
  wxString strOmni("Omni");
  strOmni += m_eOmniStatus==1 ? "0" : (m_eOmniStatus== 2 ? "1" : ""); 
  GetStatusBar()->SetStatusText(strOmni + " PG is running...", ST_RUN);    
}

void
CSCBringupFrame::OnUpdatePGRun(wxUpdateUIEvent & event)
{
    event.Enable(m_bEnableDebug &&
                 m_eDebugState == DEBUG_STOPPED && m_ePgState == PG_STOPPED);
}

void
CSCBringupFrame::OnUpdatePGStop(wxUpdateUIEvent & event)
{
    event.Enable(m_ePgState == PG_RUNNING);
}

void
CSCBringupFrame::OnUpdatePGStopInfLoop(wxUpdateUIEvent & event)
{
    event.Enable(m_bContinueInfLoop);
}

void
CSCBringupFrame::FrmPgStop()
{
    m_bEnableDebug = true;
    m_ePgState = PG_STOPPED;
    GetStatusBar()->SetStatusText(" ", ST_RUN);    
}

void
CSCBringupFrame::OnVenusDiagram(wxCommandEvent & WXUNUSED(event))
{
    CSCChanSelDlg dlgChanSel(this, m_iChannel);

    dlgChanSel.CenterOnParent();
    if (dlgChanSel.ShowModal() == wxID_OK) {
        CSCBiPageSaver BiPageSaver(*((CSCInstDpin96 *) SelectedBoard()));

        m_iChannel = dlgChanSel.GetChannel();
        wxGetApp().CreateVenusDiagram(m_iChannel);
    }
}

void
CSCBringupFrame::OnPpmuDiagram(wxCommandEvent & WXUNUSED(event))
{
    CSCChanSelDlg dlgChanSel(this, m_iChannel);

    dlgChanSel.CenterOnParent();
    if (dlgChanSel.ShowModal() == wxID_OK) {
        CSCBiPageSaver BiPageSaver(*((CSCInstDpin96 *) SelectedBoard()));

        m_iChannel = dlgChanSel.GetChannel();
        wxGetApp().CreatePpmuDiagram(m_iChannel);
    }
}

void
CSCBringupFrame::OnPateDiagAndTestDiagram(wxCommandEvent & WXUNUSED(event))
{
    CSCChanSelDlg dlgChanSel(this, m_iChannel);

    dlgChanSel.CenterOnParent();
    if (dlgChanSel.ShowModal() == wxID_OK) {
        m_iChannel = dlgChanSel.GetChannel();
        wxGetApp().CreatePateDiagAndTestDiagram(m_iChannel);
    }
}

void
CSCBringupFrame::OnPateDriverDiagram(wxCommandEvent & WXUNUSED(event))
{
    CSCChanSelDlg dlgChanSel(this, m_iChannel);

    dlgChanSel.CenterOnParent();
    if (dlgChanSel.ShowModal() == wxID_OK) {
        m_iChannel = dlgChanSel.GetChannel();
        wxGetApp().CreatePateDriverDiagram(m_iChannel);
    }
}

void
CSCBringupFrame::OnPateComparatorDiagram(wxCommandEvent & WXUNUSED(event))
{
    CSCChanSelDlg dlgChanSel(this, m_iChannel);

    dlgChanSel.CenterOnParent();
    if (dlgChanSel.ShowModal() == wxID_OK) {
        m_iChannel = dlgChanSel.GetChannel();
        wxGetApp().CreatePateComparatorDiagram(m_iChannel);
    }
}

void
CSCBringupFrame::OnCentralDiagram(wxCommandEvent & WXUNUSED(event))
{
    CSCBiPageSaver BiPageSaver(*((CSCInstDpin96 *) SelectedBoard()));

    wxGetApp().CreateCentralDiagram();
}

void
CSCBringupFrame::OnTestPointDlg(wxCommandEvent & WXUNUSED(event))
{
	CSCTestPointDlg testPntDlg(this);
	testPntDlg.CenterOnParent();
	testPntDlg.ShowModal();
}


void
CSCBringupFrame::OnClonePateChannel(wxCommandEvent & WXUNUSED(event))
{
    CSCClonePateDlg dlgClone(this);

    dlgClone.CenterOnParent();
    if (dlgClone.ShowModal() == wxID_OK) {
        wxBusyCursor busyCursor;
        unsigned int uiSrcPin = dlgClone.GetSourceChannel();
        unsigned int uiDestPin = dlgClone.GetDestinationChannel();

        CSCDpin96Pate *pPate =
            new CSCDpin96Pate((CSCInstDpin96 *) SelectedBoard(), uiSrcPin);

        EnableDebug(false);
        pPate->ClonePateChannel(uiDestPin);
        EnableDebug(true);
        // SPR 161384 Klocwork memory leak
        delete pPate;
    }
}

void
CSCBringupFrame::OnDiagramZoomIn(wxCommandEvent & WXUNUSED(event))
{
    if (m_iZoomSelection < ZOOM_SCALE_COUNT - 1) {
        m_iZoomSelection++;
        m_pComboZoom->SetSelection(m_iZoomSelection);
    }
    ((CSCDiagramView *) GetActiveView())->DiagramZoom(m_iZoomSelection, GetScaleValue(m_iZoomSelection));
}

void
CSCBringupFrame::OnDiagramZoomOut(wxCommandEvent & WXUNUSED(event))
{
    if (m_iZoomSelection > 0) {
        m_iZoomSelection--;
        m_pComboZoom->SetSelection(m_iZoomSelection);
    }
    ((CSCVenusView *) GetActiveView())->DiagramZoom(m_iZoomSelection, GetScaleValue(m_iZoomSelection));
}

void
CSCBringupFrame::OnReadComboZoom(wxCommandEvent & WXUNUSED(event))
{
    m_iZoomSelection = m_pComboZoom->GetSelection();

    ((CSCVenusView *) GetActiveView())->DiagramZoom(m_iZoomSelection, GetScaleValue(m_iZoomSelection));
}


void
CSCBringupFrame::OnUpdateReadComboZoom(wxUpdateUIEvent & event)
{

}

double
CSCBringupFrame::GetScaleValue(int iSelection)
{
    return m_sZoom[iSelection].dZStatus;
}

void
CSCBringupFrame::SetZoomSelection(int i)        //SB
{
    assert((i >= 0) && (i < ZOOM_SCALE_COUNT));
    m_iZoomSelection = i;
    m_pComboZoom->SetSelection(i);
}

/*
void CSCBringupFrame::ChooseFont(wxCommandEvent& WXUNUSED(event) )
{
    wxFontData data;
   data.SetInitialFont(*wxNORMAL_FONT);
    data.SetColour(wxColour(_T("BLACK")));
   wxFont font;
   
    wxFontDialog dialog(this, data);
    if ( dialog.ShowModal() == wxID_OK )
    {
        wxFontData retData = dialog.GetFontData();
        font = retData.GetChosenFont();
      wxString str;
      wxLogDebug(wxString::Format("Family: %i, style: %i, faceName: %s", font.GetFamily(), font.GetStyle(), font.GetFaceName().c_str()));
      //cout << "Family: " << m_Font.GetFamily() << "style: " << m_Font.GetStyle() << "faceName:" <<m_Font.GetFaceName() << endl;
      ((CSCVenusView*)GetActiveView())->ChangeFont(font);
   }
}
*/

void
CSCBringupFrame::OnDps16BlockDiagram(wxCommandEvent & WXUNUSED(event))
{
    CSCChanSelDlg dlgChanSel(this, m_iChannel, "Channel Selection", 15);

    dlgChanSel.CenterOnParent();
    if (dlgChanSel.ShowModal() == wxID_OK) {
        
		 m_iChannel = dlgChanSel.GetChannel();
       wxGetApp().CreateDps16BlockDiagram(m_iChannel);
    }
}

void 
CSCBringupFrame::OnVIS16Main(wxCommandEvent & WXUNUSED(event))
{
	CSCChanSelDlg dlgChanSel(this, m_iChannel, "Channel Selection", 15);

    dlgChanSel.CenterOnParent();
    if (dlgChanSel.ShowModal() == wxID_OK) {
        
		 m_iChannel = dlgChanSel.GetChannel();
       wxGetApp().CreateVis16MainDiagram(m_iChannel);
    }
}

void 
CSCBringupFrame::OnVIS16Measurement(wxCommandEvent & WXUNUSED(event))
{
  CSCChanSelDlg dlgChanSel(this, m_iChannel, "Channel Selection", 15);
  
  dlgChanSel.CenterOnParent();
  if (dlgChanSel.ShowModal() == wxID_OK) {
    
    m_iChannel = dlgChanSel.GetChannel();
    wxGetApp().CreateVIS16MeasView(m_iChannel);
  }
  
}
   
void 
CSCBringupFrame::OnVIS16Comparator(wxCommandEvent & WXUNUSED(event))
{
	CSCChanSelDlg dlgChanSel(this, m_iChannel, "Channel Selection", 15);

    dlgChanSel.CenterOnParent();
    if (dlgChanSel.ShowModal() == wxID_OK) {
        
		 m_iChannel = dlgChanSel.GetChannel();
       wxGetApp().CreateVis16CompPanelDiagram(m_iChannel);
    }
}
#ifdef VIS16_SELFTEST   
void 
CSCBringupFrame::OnVIS16Selftest(wxCommandEvent & WXUNUSED(event))
{
	CSCChanSelDlg dlgChanSel(this, m_iChannel, "Channel Selection", 15);

    dlgChanSel.CenterOnParent();
    if (dlgChanSel.ShowModal() == wxID_OK) {
        
		 m_iChannel = dlgChanSel.GetChannel();
       wxGetApp().CreateVis16SelftestDiagram(m_iChannel);
    }
}
#endif

#ifdef STATUS_MAILBOX
void
CSCBringupFrame::OnStatusMailBoxState(wxCommandEvent & event)
{
    wxBusyCursor busyCursor;

    EnableDebug(false);
    CSCInstrument *pSelBoard = SelectedBoard();
    bool bBusMState = pSelBoard->getBusMasteringState();

    GetMenubarManager()->ChangeSMBState(!bBusMState);
    pSelBoard->setBusMasteringState(!bBusMState);
    UpdateSMBStatusBar();
    EnableDebug(true);
}

void
CSCBringupFrame::OnUpdateSmbState(wxUpdateUIEvent & event)
{
    event.Enable(m_bEnableDebug);
}

void
CSCBringupFrame::OnUpdateGenFault(wxUpdateUIEvent & event)
{
    wxMenuBar *pMenuBar = GetMenuBar();
    int nSMB = pMenuBar->FindMenu("StatusMailbox");
    wxMenu *pStatusMailBoxMenu = pMenuBar->GetMenu(nSMB);

    event.Enable(m_bEnableDebug
                 && pStatusMailBoxMenu->
                 IsChecked(CSCBringupFrame::ID_MENU_SMB_STATE));
}

void
CSCBringupFrame::OnGenFault(wxCommandEvent & event)
{
    wxBusyCursor busyCursor;

    EnableDebug(false);
    int iFault = event.GetId() - CSCBringupFrame::ID_MENU_SMB_GENFAULT - 1;
    CSCInstrument *pSelBoard = SelectedBoard();

#if defined(EMULATOR)
    pSelBoard->GenFault(iFault);
#else
    if (m_pTester->isOnline()) {
        pSelBoard->GenFault(iFault);
    } else {
        wxString str("DMD_TESTER_MODE is not online!\n");

        getStatusMailboxTextCtrl()->AppendText(str);
    }
#endif

    ShowOutput(true, 1);
    EnableDebug(true);
}

wxTextCtrl *
CSCBringupFrame::getStatusMailboxTextCtrl()
{
    return m_pBottomPanel->GetStatusTab();
};
#endif //STATUS_MAILBOX


void
CSCBringupFrame::CreateMainFrameMenuBar()
{
    m_pMenuBarMan->CreaterMenuBar();
}

void
CSCBringupFrame::UpdateMenuBar()
{
    CSCBringupApp::EBuMode eBuMode = wxGetApp().GetBuMode();
    bool bIsDpin96 = eBuMode == CSCBringupApp::BU_REGULAR
        && IsCurrInst(CSCBuCommon::IT_DPin96);

    if (bIsDpin96) {
        GetMenubarManager()->AddMenu(CSCMenubarManager::MN_DPIN96);
    } else {
        GetMenubarManager()->Remove(CSCMenubarManager::MN_DPIN96);
    }

	if (IsCurrInst(CSCBuCommon::IT_DPS16)) {
        GetMenubarManager()->AddMenu(CSCMenubarManager::MN_DPS16);
    } else {
        GetMenubarManager()->Remove(CSCMenubarManager::MN_DPS16);
    }

    if (IsCurrInst(CSCBuCommon::IT_VIS16)) {
      GetMenubarManager()->AddMenu(CSCMenubarManager::MN_VIS16);
    } else {
      GetMenubarManager()->Remove(CSCMenubarManager::MN_VIS16);
    }

	 if (IsCurrInst(CSCBuCommon::IT_DIBU)) {
      GetMenubarManager()->AddMenu(CSCMenubarManager::MN_DIBU);
    } else {
      GetMenubarManager()->Remove(CSCMenubarManager::MN_DIBU);
    }

#ifdef STATUS_MAILBOX
    if (SelectedBoard()->HasStatusMailbox()) {
        GetMenubarManager()->AddMenu(CSCMenubarManager::MN_SMB);
        GetMenubarManager()->ChangeSMBState(SelectedBoard()->
                                            getBusMasteringState());
    } else {
        GetMenubarManager()->Remove(CSCMenubarManager::MN_SMB);
    }
#endif //STATUS_MAILBOX

};

void
CSCBringupFrame::OnBPMLogicEventConfig(wxCommandEvent & WXUNUSED(event))
{
	CSCInstDIBU *pInst = (CSCInstDIBU*)SelectedBoard();
	std::vector<unsigned int> modules;
	pInst->getModules(modules);

	CSCBPMModuleChooseDlg dlgModuleSel(this, modules);

    dlgModuleSel.CenterOnParent();
    if (dlgModuleSel.ShowModal() == wxID_OK) {
		wxGetApp().CreateBPMLogicEventConfView(dlgModuleSel.GetModule());
    }
}

void
CSCBringupFrame::OnUpdateBPMLogicEventConfig(wxUpdateUIEvent & event)
{
    event.Enable(((CSCInstDIBU*)SelectedBoard())->IsBackPlaneStarBackPlane());
}

void
CSCBringupFrame::OnBPMSlotEventRouting(wxCommandEvent & WXUNUSED(event))
{
  wxGetApp().CreateBPMSlotEventRoutingView();
}

void
CSCBringupFrame::OnUpdateBPMSlotEventRouting(wxUpdateUIEvent & event)
{
    event.Enable(((CSCInstDIBU*)SelectedBoard())->IsBackPlaneStarBackPlane());
}

void 
CSCBringupFrame::OnStatusBar(wxCommandEvent & event)
{
	GetStatusBar()->SetStatusText(event.GetString(),CSCBringupFrame::ST_RUN);
}

void
CSCBringupFrame::OnRelayLoadBoard(wxCommandEvent & WXUNUSED(event))
{
	CSCInstDpin96 *pInst96 = (CSCInstDpin96*)SelectedBoard();		
	int iModule = pInst96->getModule();
	int iSlot = 9;
	CSCInstrument *pInst = m_pTester->FindModuleSlotBoard(iModule, iSlot);
	if( 0 != pInst && pInst->InstrumentType() == CSCBuCommon::IT_DIBU)
	{		
		CSCRelayLoadBoardDlg dlgRelLoadBrd(this, (CSCInstDIBU*)pInst, pInst96);

		dlgRelLoadBrd.CenterOnParent();
		if (dlgRelLoadBrd.ShowModal() == wxID_OK) {
			}
    }	
		
}

void 
CSCBringupFrame::OnUpdateRelayLoadBoard(wxUpdateUIEvent & event)
{
	CSCInstDpin96 *pInst96 = (CSCInstDpin96*)SelectedBoard();		
	int iModule = pInst96->getModule();
	int iSlot = 9;
	CSCInstrument *pInst = m_pTester->FindModuleSlotBoard(iModule, iSlot);
	event.Enable( 0 != pInst && pInst->InstrumentType() == CSCBuCommon::IT_DIBU);
	
}	


//===============================================================
//       CSCPgTimer
//===============================================================
//
void
CSCPgTimer::Notify()
{
#if PG_TEST && defined(__WXDEBUG__)
    wxLogDebug("CSCPgTimer::Notify\n");
#endif

    int busy = 0;

    if (((CSCInstDpin96 *) m_pMainFrame->SelectedBoard())->PgWait(&busy))
        _MessageBox("Error: CSCKalosRT::w_rt_pg_get_busy()");
    else if (!busy) {

#if PG_TEST && defined(__WXDEBUG__)
        if (pgtime == 10) {
#endif

            if (IsRunning()) {
                Stop();
            }

            if(m_pMainFrame->m_bContinueInfLoop){
              m_pMainFrame->PgRun();
            }
            else{
              m_pMainFrame->FrmPgStop();
              m_pMainFrame->Refresh();
            }


#if PG_TEST && defined(__WXDEBUG__)
            pgtime = 0;
        }
        wxLogDebug(wxString::Format("Notify - > pgtime = %d\n", pgtime));
        pgtime++;
#endif
    }
}

//===============================================================
//       CSCDocMDIChildFrame
//===============================================================

IMPLEMENT_CLASS(CSCDocMDIChildFrame, wxDocMDIChildFrame)
#ifdef __WXGTK__
#include <glib.h>
#include <gdk/gdk.h>
#include <gtk/gtk.h>
#include "wx/gtk/win_gtk.h"
     void CSCDocMDIChildFrame::SetTitle_Tooltip(wxString title,
                                                wxString tooltip)
{
    wxMDIParentFrame *parent = (wxMDIParentFrame *) GetParent();

//#include "qqq.p"

    GtkNotebook *notebook = GTK_NOTEBOOK(parent->m_widget);
    GtkWidget *pPageWidget = m_widget;
    GtkWidget *event_box = gtk_event_box_new();

//create tooltip, attach to event_box
    GtkTooltips *tip = gtk_tooltips_new();

    gtk_tooltips_set_tip(tip, event_box, tooltip.c_str(), NULL);
    gtk_tooltips_enable(tip);

//create new label, add to event_box
    GtkWidget *pLabWidget = gtk_label_new(title.c_str());

    gtk_container_add(GTK_CONTAINER(event_box), pLabWidget);
    gtk_notebook_set_tab_label(notebook, pPageWidget, event_box);
    gtk_widget_show(event_box);
    gtk_widget_show(pLabWidget);

    //change title's font
    PangoFontDescription *font_desc = pango_font_description_new();

    pango_font_description_set_size(font_desc, 7500);
    gtk_widget_modify_font(pLabWidget, font_desc);
    pango_font_description_free(font_desc);
}


char *
CSCDocMDIChildFrame::GetTooltip()
{
    wxMDIParentFrame *parent = (wxMDIParentFrame *) GetParent();
    GtkWidget *pPageWidget = m_widget;

    GtkNotebook *notebook = GTK_NOTEBOOK(parent->m_widget);

    GtkWidget *event_box = gtk_notebook_get_tab_label(notebook, pPageWidget);
    GtkTooltipsData *data = gtk_tooltips_data_get(event_box);

    return data->tip_text;
}

#endif


#ifdef __WXGTK24__

//===============================================================
//       CSCArtProvider
//===============================================================
#include "bitmaps/helpbook.xpm"
#include "bitmaps/htmsidep.xpm"


wxBitmap CSCArtProvider::CreateBitmap(const wxArtID& id,
                                      const wxArtClient& client,
                                      const wxSize& size)
{
    wxBitmap rtnBitMap;
    
    if ( id == wxART_HELP_BOOK ){
      rtnBitMap = wxBitmap(helpbook_xpm);
    }
  else  if ( id == wxART_HELP_SIDE_PANEL ){  //client ==  wxART_TOOLBAR 
      rtnBitMap = wxBitmap(htmsidep_xpm);
    }
    else {
      return wxNullBitmap;
    }
    
  if(size != wxDefaultSize )
  {      
    int bmp_w = rtnBitMap.GetWidth();
    int bmp_h = rtnBitMap.GetHeight();

    if (bmp_w >= size.x || bmp_h >= size.y) {
      rtnBitMap.SetWidth(size.x);
      rtnBitMap.SetHeight(size.y);
    }
    }
    
    return rtnBitMap;
  }
#endif
