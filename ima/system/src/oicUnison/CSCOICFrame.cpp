#include <iostream>
#include <string>
#include "CSCOICFrame.h"
#include "CSCOICApp.h"
#include "CSCOICControl.h"
#include "CSCOICIO.h"
#include "CSCOICProperties.h"
#include "CSCOICSiteInformation.h"
#include "wx/thread.h"
#include "CSCProductName.h"
#include "CSCOICErrorPanel.h"
#include "CSCOICTesterObjects.h"
#include "CSCOICDlgIOSetup.h"
#include "CSCOICDlgOpVars.h"
#include "CSCOICDlgDatalog.h"
#include "CSCOICDlgSummarySetup.h"
#include "CSCOICSetupExtEquip.h"
#include "CSCOICUserInputDlg.h"
#include "CSCOICNonGuiUtils.h"
#include "CSCOICAboutDialog.h"
#include <wx/dialog.h>
#include <wx/checkbox.h>


#include <gtk/gtk.h>
#include <errno.h>

using namespace CSC::OIC;
using namespace std;


const wxString ERRORS_PAGE_NAME = "Errors";
const wxString SUMMARY_PAGE_NAME = "Summary";

extern void wxapp_install_idle_handler();
extern bool g_isIdle;

Frame *Frame::m_instance = 0;


const char* Frame::s_prj_env = "ima";
const char* Frame::s_PRJ_ENV = "CUSTOMER_DIR";

DEFINE_EVENT_TYPE(EVT_UNLOAD_END)

BEGIN_EVENT_TABLE(Frame, wxFrame)
	EVT_CLOSE(Frame::onClose)
	EVT_SIZE(Frame::onSize)
	EVT_MENU(wxID_EXIT, Frame::onExit)
	EVT_MENU(IdFrameLoad, Frame::onLoad)
	EVT_MENU(IdFrameClearOutput, Frame::onClearOutput)
	EVT_UPDATE_UI(IdFrameClearOutput, Frame::onUpdateClearOutput)
	EVT_MENU(IdFrameClearAllOutput, Frame::onClearAllOutput)
	EVT_MENU(IdFrameViewStatusOnly, Frame::onView)
	EVT_MENU(IdFrameViewYields, Frame::onView)
	EVT_MENU(IdFrameViewBinning, Frame::onView)
	EVT_MENU(IdFrameViewPassFail, Frame::onView)
	EVT_MENU(IdFrameViewHardBinNumbers, Frame::onView)
	EVT_MENU(IdFrameViewSoftBinNumbers, Frame::onView)
	EVT_MENU(IdFrameSetLot, Frame::onSetLot)
	EVT_MENU(id_Datalog_On, Frame::onDatalogOn)
	EVT_MENU(id_Datalog_Fails_Only, Frame::onDatalogFailsOnly)
	EVT_MENU(id_Datalog_Off, Frame::onDatalogOff)
	EVT_MENU(id_Datalog_Setup, Frame::onDatalogSetup)
	EVT_MENU(IdFrameIOStreams, Frame::onIOStreams)
	EVT_UPDATE_UI(IdFrameIOStreams, Frame::onUpdateIOStreams)
	EVT_MENU(IdFrameOperatorVariables, Frame::onOperatorVariables)
	EVT_UPDATE_UI(IdFrameOperatorVariables, Frame::onUpdateOperatorVariables)
	EVT_MENU(IdFrameSummary, Frame::onSummary)
	EVT_UPDATE_UI(IdFrameSummary, Frame::onUpdateSummary)
	EVT_MENU(IdFrameExtEq, Frame::onExternalEquipment)
	EVT_UPDATE_UI(IdFrameExtEq, Frame::onUpdateExternalEquipment)
	EVT_MENU(IdFrameOnlineHelp, Frame::onOnlineHelp)
	EVT_MENU(IdFrameAbout, Frame::about)
	EVT_MENU(IdFrameRelatedDocuments, Frame::onRelatedDocuments)
	EVT_MENU(IdFrameReleaseNotes, Frame::onReleaseNotes)
	EVT_NOTEBOOK_PAGE_CHANGED(IdFrameNotebook, Frame::onPageChanged)
	EVT_COMMAND(wxID_ANY, EVT_UNLOAD_END, Frame::onEndOfUnload)
	EVT_MENU(IdFrameSendUserInput, Frame::onSendUserInput)
	EVT_UPDATE_UI(IdFrameSendUserInput, Frame::onUpdateSendUserInput)
    EVT_MENU_RANGE(Id3rdPartyMenu,Id3rdPartyMenuLast, Frame::on3rdPartyMenu)
END_EVENT_TABLE()

static const std::string defaultTitle("LTXC - Operator Control");


Frame::Frame(wxWindow *parent, wxWindowID id, const wxString& title,
  const wxPoint& pos, const wxSize& size, signed int style, const wxString& name)
  : wxFrame(parent, id, title, pos, size, style, name),
	m_control(0),
	m_notebook(0),
	m_oicHelp(0),
	m_errorPanel(0),
	m_errorsPageId(0),
	m_summaryIo(0),
	m_summaryPageId(0)
{
	m_instance = this;
	m_pStatusGauge = 0;
	Helper::m_bFrameClosing = false;

	setTitle();

	wxMenuBar *menuBar = new wxMenuBar();
	wxMenu *menu = new wxMenu();
	menu->Append(IdFrameLoad, "Load...");
	menu->Append(IdFrameClearOutput, "Clear Output Window");

	if(Helper::isIma()) {
		menu->Append(IdFrameClearAllOutput, "Clear All Output Windows");
	}

	menu->AppendSeparator();
	menu->Append(wxID_EXIT, "Exit");
	menuBar->Append(menu, "&File");

	CSCMenu* menu1 = new CSCMenu();
	menu1->AppendRadioItem(IdFrameViewStatusOnly, "Status Only");
	menu1->AppendRadioItem(IdFrameViewYields, "Yields");
	menu1->AppendRadioItem(IdFrameViewBinning, "Binning");
	menu1->AppendRadioItem(IdFrameViewPassFail, "Pass/Fail");
	menu1->AppendRadioItem(IdFrameViewHardBinNumbers, "Hard Bin Numbers");
	menu1->AppendRadioItem(IdFrameViewSoftBinNumbers, "Soft Bin Numbers");
	menuBar->Append(menu1, "&View");

	menu = new wxMenu();
	menu->Append(IdFrameSetLot, "Set Lot Values...");

	//for DMD
	m_pDmdDatalogMenuItem= new wxMenuItem(menu, IdFrameDatalog, "Setup");

	//for both DMD and UTL
	m_datalogSubMenu = new wxMenu("");
	wxMenuItem* itemDatalog = menu->AppendSubMenu(m_datalogSubMenu,"Datalog");
	itemDatalog->Enable(false);

	m_pIOStreamsMenuItem= new wxMenuItem(menu, IdFrameIOStreams, "I/O Streams");
	m_pOpVarMenuItem= new wxMenuItem(menu, IdFrameOperatorVariables, "Operator Variables");
	m_pSummaryMenuItem= new wxMenuItem(menu, IdFrameSummary, "Summary");
	m_pExtEqMenuItem= new wxMenuItem(menu, IdFrameExtEq, "Setup External Equipment");

	menu->Append(IdFrameSendUserInput, "Send User Input");

	menuBar->Append(menu, "&Tools");

	m_pToolsMenu = menu;
	m_bDmdMenusAdded = false;
	m_bUtlMenusAdded = false;
	m_b3rdPartyMenusAdded = false;// 152945 04-28-2014 support for 3rd party

	m_bDmdNbPagesAdded = false;
	m_bUtlNbPagesAdded = false;

	menu = new wxMenu();
	menu->Append(IdFrameOnlineHelp, "&Help");
	menu->Append(IdFrameAbout, "&About...");
	menu->AppendSeparator();
	if (Helper::isIMA) {
		menu->Append(IdFrameRelatedDocuments, "Related Documents (pdf)");
	}
#if 0 // Realease Notes pdf absent in this moment
	menu->Append(IdFrameReleaseNotes, "Release Notes (pdf)");
#endif
	menuBar->Append(menu, "Help");

	SetMenuBar(menuBar);
    enableAbout(false);
	enableSetLot(false);
	enableView(false);

	m_control = new Control(this, IdFrameControl);
	m_bTabsCreated = false;
	CreateTabs();

	SetStatusBar(new wxStatusBar(this, IdFrameStatusBar, wxST_SIZEGRIP));
	m_statusMessages[NotConnected] = "Not Connected";
	m_statusMessages[Connecting] = "Connecting...";
	m_statusMessages[Connected] = "Connected";
	m_statusMessages[Initializing] = "Initializing...";
	m_statusMessages[Loading] = "Loading...";
	m_statusMessages[Loaded] = "Loaded";
	m_statusMessages[LoadAborted] = "Load Aborted";
	m_statusMessages[LoadFailed] = "Load Failed";
	m_statusMessages[Unloading] = "Unloading...";
	m_statusMessages[Unloaded] = "Unloaded";
	m_statusMessages[NewLot] = "New Lot";
	m_statusMessages[Running] = "Testing...";

	m_statusMessages[RunStopped] = "Testing Stopped";
	m_statusMessages[RunFailed] = "Run Failed";
	m_statusMessages[Paused] = "Paused";
	m_statusMessages[Done] = "Lot Completed";

	m_datalogStatusMessages[On] = "Datalog: On";
	m_datalogStatusMessages[FailsOnly] = "Datalog: Fails Only";
	m_datalogStatusMessages[Off] = "Datalog: Off";

	wxCoord maxWidth_0 = 0;
	wxClientDC dc(this);
	for (std::map<ToolStatus,wxString>::const_iterator
	  msgPos = m_statusMessages.begin(); msgPos != m_statusMessages.end();
	  ++msgPos) {
		wxCoord w, h;
		dc.GetTextExtent(msgPos->second + "M", &w, &h);
		maxWidth_0 = w > maxWidth_0 ? w : maxWidth_0;
	}

	int maxWidth_1 = 0;
	for (std::map<DatalogStatus,wxString>::const_iterator
	  msgPos = m_datalogStatusMessages.begin(); msgPos != m_datalogStatusMessages.end();
	  ++msgPos) {
		wxCoord w, h;
		dc.GetTextExtent(msgPos->second + "M", &w, &h);
		maxWidth_1 = w > maxWidth_1 ? w : maxWidth_1;
	}

	m_wdthToolSts = maxWidth_0;
	m_wdthDatalogSts = maxWidth_1;

	int widths[2];
	widths[0] = m_wdthToolSts;
	widths[1] = -1;
	GetStatusBar()->SetFieldsCount(2, widths);

	m_statusDatalogField = -1;
	m_statusDev_GaugeField = 1;

	setToolStatus(NotConnected);
	createStatusGauge();

	if (size.GetWidth() == 0) {
		SetSize(m_control->GetSizer()->GetMinSize().GetWidth(),
		  size.GetHeight());
	}
	if (pos.x == 0 && pos.y == 0) {
		Center();
	}

	// NOTE: Sizers for this window do not work correctly on either GTK or
	// MSW.  Layout window manually.
	wxSizeEvent e(GetSize());
	onSize(e);

	SetMinSize(m_control->getMinSize());

	Show(true);

	startHelp(); // Open the help file and create the viewer
}

void Frame::UpdateStatusBar(bool bUtl)
{
	wxStatusBar *pStatusBar = GetStatusBar();

	if(bUtl) {
		int widths[3];
		widths[0] = m_wdthToolSts;
		widths[1] = m_wdthDatalogSts;
		widths[2] = -1;
		pStatusBar->SetFieldsCount(3, widths);
		m_statusDatalogField = 1;
		m_statusDev_GaugeField = 2;

		pStatusBar->SetStatusText("",1);

	}else {
		int widths[2];
		widths[0] = m_wdthToolSts;
		widths[1] = -1;
		GetStatusBar()->SetFieldsCount(2, widths);
		m_statusDatalogField = -1;
		m_statusDev_GaugeField = 1;

		pStatusBar->SetStatusText("",1);
	}

	wxSizeEvent event;
	OnStatusBarSize(event);

}

void Frame::UpdateMenus(bool bUtl)
{
	if (bUtl) {

		if(m_bUtlMenusAdded)
			return;

		if(m_bDmdMenusAdded){
			m_datalogSubMenu->Remove(m_pDmdDatalogMenuItem);
			m_bDmdMenusAdded = false;
		}

		m_datalogSubMenu->AppendRadioItem(id_Datalog_On, "On");
		m_datalogSubMenu->AppendRadioItem(id_Datalog_Fails_Only,	   "Fails Only");
		m_datalogSubMenu->AppendRadioItem(id_Datalog_Off,    "Off");
		m_pDatalogSeparator = m_datalogSubMenu->AppendSeparator();
		m_datalogSubMenu->Append(id_Datalog_Setup,    "Setup...");

		m_pToolsMenu->Append(m_pIOStreamsMenuItem);
		m_pToolsMenu->Append(m_pOpVarMenuItem);
		m_pToolsMenu->Append(m_pSummaryMenuItem);
		m_pToolsMenu->Append(m_pExtEqMenuItem);

		m_bUtlMenusAdded = true;

		if (!m_b3rdPartyMenusAdded)
		{
		  if (mylaunchpoints.size() <= 0)
		  {
			ToolManager *toolman = ToolManager::GetInstance();
			if (toolman)
			{
			  // we must tell the tool manager to read the config.xml files 
			  // this can only occur AFTER the tester/simulator has started
			  // since it expects to find its ui.log file in the tester 
			  // directory
			  toolman->LoadConfigFiles();

			  /// Obtain all launch points for a parent tool:
			  try
			  {
				// the name passed in is case sensitive. 
				mylaunchpoints = toolman->GetLaunchPoints("oicu");
			  }
			  catch (std::exception& ex)
			  {
			  	// No need to report if no launch points were found
			  }
			}
		  }

		  for (int ii = 0; ii < mylaunchpoints.size() && ii < Id3rdPartyMenuLast; ii++)
		  {
			ToolManager::LaunchPoint lp = mylaunchpoints[ii];

			// the menu item should be just the name
			string menu_item =  lp.GetMenuItem();
			thirdPartyMenus.push_back(new wxMenuItem(m_pToolsMenu, Id3rdPartyMenu+ii, menu_item.c_str()));
		  }

		  for (int ii = 0; ii < thirdPartyMenus.size(); ii++)
		  {
			m_pToolsMenu->Append(thirdPartyMenus[ii]);

		  }
		  m_b3rdPartyMenusAdded = true;
		}
	}
	else{
		if(m_bDmdMenusAdded)
			return;

		if(m_bUtlMenusAdded){
			m_datalogSubMenu->Remove(id_Datalog_On);
			m_datalogSubMenu->Remove(id_Datalog_Fails_Only);
			m_datalogSubMenu->Remove(id_Datalog_Off);
			m_datalogSubMenu->Remove(m_pDatalogSeparator);
			m_datalogSubMenu->Remove(id_Datalog_Setup);

			m_pToolsMenu->Remove(m_pIOStreamsMenuItem);
			m_pToolsMenu->Remove(m_pOpVarMenuItem);
			m_pToolsMenu->Remove(m_pSummaryMenuItem);
			m_pToolsMenu->Remove(m_pExtEqMenuItem);
			m_bUtlMenusAdded = false;
		}

		if (m_b3rdPartyMenusAdded)
		{
		  for (int ii = 0; ii < thirdPartyMenus.size(); ii++)
		  {
			m_pToolsMenu->Remove(Id3rdPartyMenu+ii);
		  }
		}
		m_b3rdPartyMenusAdded = false;

		m_datalogSubMenu->Append(m_pDmdDatalogMenuItem);

		m_bDmdMenusAdded = true;
	}
}

void Frame::UpdateNotebookPages(bool bDmd)
{
	if (bDmd ) {

		if(m_bUtlNbPagesAdded){
			if(m_notebook->GetSelection() == (int)m_errorsPageId)
				SelectResultTab();

			m_notebook->RemovePage(m_errorsPageId);
			m_errorsPageId = -1;

			m_bUtlNbPagesAdded = false;
		}
		if(!m_bDmdNbPagesAdded && Helper::isIMA ){

			m_notebook->AddPage( m_summaryIo, SUMMARY_PAGE_NAME);
			m_summaryPageId = m_notebook->GetPageCount() - 1;

			m_bDmdNbPagesAdded = true;
		}

	}else{
		if(m_bDmdNbPagesAdded) {

			m_notebook->RemovePage(m_summaryPageId);
			m_summaryPageId = -1;

			m_bDmdNbPagesAdded = false;
		}

		if(!m_bUtlNbPagesAdded){
			m_notebook->AddPage( m_errorPanel, ERRORS_PAGE_NAME);
			m_errorsPageId = m_notebook->GetPageCount() - 1;

			m_bUtlNbPagesAdded = true;
		}
	}
}

void Frame::CreateTabs()
{
	if (m_bTabsCreated)
		return;

	m_notebook = new wxNotebook(this, IdFrameNotebook,
								wxDefaultPosition, wxDefaultSize, wxNB_TOP);
	SiteStatus *status = new SiteStatus(m_notebook, IdFrameSiteStatus);
	m_notebook->AddPage( status, "Results" );

	unsigned int maxSize = getIniDataviewerSize();

	if (Helper::isIma()) {

		int iTestheadCount = Helper::getTestheadCount();

		for (int iTh = 0; iTh < iTestheadCount; ++iTh) {
			IO *io = new IO(m_notebook, IdFrameIo+iTh, "", wxDefaultPosition,
							wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY,
							wxDefaultValidator, "OICIO", maxSize);
			m_notebook->AddPage( io, wxString::Format("Output M%d", iTh ));
			m_io.push_back(io);
		}


		m_summaryIo = new IO(m_notebook, IdFrameIoSummary, "", wxDefaultPosition,
							 wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY,
							 wxDefaultValidator, "OICIO", maxSize);

	} else {

		IO *io = new IO(m_notebook, IdFrameIo, "", wxDefaultPosition,
						wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY,
						wxDefaultValidator, "OICIO", maxSize);
		m_notebook->AddPage( io, "Output");
		m_io.push_back(io);
	}

	m_errorPanel = new ErrorPanel(m_notebook, IdFrameError);

	wxSizeEvent e(GetSize());
	onSize(e);

	Show(true);

	SiteStatus::getInstance()->setView(Properties::getInstance()->getStatusView());//from app

	m_bTabsCreated = true;

	SetSavedView();
}

void Frame::SetSavedView()
{
	wxMenuBar *menuBar = GetMenuBar();

	if (Properties::getInstance()->getStatusView() == SiteStatus::Yields) {
		menuBar->FindItem(IdFrameViewYields)->Check(true);
	} else if (Properties::getInstance()->getStatusView() ==
	  SiteStatus::Binning) {
		menuBar->FindItem(IdFrameViewBinning)->Check(true);
	}else if (Properties::getInstance()->getStatusView() ==
	  SiteStatus::Pass_Fail) {
		menuBar->FindItem(IdFrameViewPassFail)->Check(true);
	}else if (Properties::getInstance()->getStatusView() ==
	  SiteStatus::HardBinNumbers) {
		menuBar->FindItem(IdFrameViewHardBinNumbers)->Check(true);
	}else if (Properties::getInstance()->getStatusView() ==
	  SiteStatus::SoftBinNumbers) {
		menuBar->FindItem(IdFrameViewSoftBinNumbers)->Check(true);
	}
}

void Frame::setTitle(const std::string& titleMessage)
{
	wxString title(defaultTitle.c_str());
	if (titleMessage.empty() == false) {
		title += ' ';
		title += titleMessage.c_str();
	}
	SetTitle(title);
}

void Frame::createStatusGauge()
{
	wxStatusBar* pStatusBar = GetStatusBar();

	m_pStatusGauge = new wxGauge(pStatusBar, -1, 100, wxDefaultPosition, wxDefaultSize, wxGA_HORIZONTAL);

	pStatusBar->Connect(IdFrameStatusBar, wxEVT_SIZE, (wxObjectEventFunction)&Frame::OnStatusBarSize, 0, this);

	m_pStatusGauge->Hide();
}

void Frame::HideStatusGauge()
{
	if(m_pStatusGauge->IsShown()) {
		m_pStatusGauge->Hide();
	}
}

void Frame::ShowStatusGauge()
{
	if(!m_pStatusGauge->IsShown()) {
		m_pStatusGauge->Show();
	}
}

void Frame::OnStatusBarSize(wxSizeEvent& event)
{
	wxStatusBar* pStatusBar = GetStatusBar();
	wxRect tempRect;
	pStatusBar->GetFieldRect(m_statusDev_GaugeField, tempRect);

	int resizeField_of_Frame = 20;
	int gaugeWidth = tempRect.GetWidth()-resizeField_of_Frame < 140 ? tempRect.GetWidth()-resizeField_of_Frame : 140;

	int gaugeStartPos = tempRect.GetX()+tempRect.GetWidth()-resizeField_of_Frame -gaugeWidth;

	m_pStatusGauge->SetSize(gaugeStartPos, tempRect.GetY(), gaugeWidth, tempRect.GetHeight());
}

void Frame::setToolStatus(ToolStatus status)
{
	if(Helper::m_bFrameClosing) {
		return;
	}
	std::map<ToolStatus,wxString>::const_iterator pos =
	  m_statusMessages.find(status);
	wxASSERT(pos != m_statusMessages.end());
	GetStatusBar()->SetStatusText(pos->second);
	//GetStatusBar()->Update();
}

void Frame::setDeviceStatus()
{
	setToolStatus(Running);
	GetStatusBar()->SetStatusText(wxString::Format(
	  "Passed: %u  Failed: %u  Total: %u  Yield: %3.2f%%",
	  SiteInformation::getInstance()->getPassCount(),
	  SiteInformation::getInstance()->getFailCount(),
	  SiteInformation::getInstance()->getTotalCount(),
	  SiteInformation::getInstance()->getPassYield()), m_statusDev_GaugeField);
}

void Frame::setDatalogStatus(DatalogStatus status)
{
	std::map<DatalogStatus,wxString>::const_iterator pos =
	  m_datalogStatusMessages.find(status);

	wxASSERT(pos != m_datalogStatusMessages.end());
	GetStatusBar()->SetStatusText(pos->second, m_statusDatalogField);

	CheckMenuItem(status);
}

void Frame::CheckMenuItem(DatalogStatus status)
{
	switch(status){
	case On:
		m_DatalogChkID = id_Datalog_On;
		break;
	case FailsOnly:
		m_DatalogChkID = id_Datalog_Fails_Only;
		break;
	case Off:
		m_DatalogChkID = id_Datalog_Off;
		break;
	}

	m_datalogSubMenu->Check(m_DatalogChkID, true);
}

void Frame::showError(const std::string& error)
{
	::wxMessageBox(error.c_str(), warningString, wxICON_ERROR|wxOK, this);
}

void Frame::fatalError(const std::string& error)
{
	::wxMessageBox(error.c_str(), fatalErrorString, wxICON_ERROR|wxOK, this);

	TesterObjects::unload();
	Helper::CleaUnknownArgs();
	::exit(1);
}

IO* Frame::GetSelTestheadIO()
{
	if( !m_notebook )
		return NULL;

	int iSelPage = m_notebook->GetSelection();
	int iTestheadCount = Helper::getTestheadCount();

	if( iSelPage == -1 || iSelPage == 0 //none was selected or selected results(first) tab
		|| iSelPage > iTestheadCount ){
		return NULL;
	}

	IO *io = GetTestheadIO(iSelPage-1);
	return io;
}

IO* Frame::GetTestheadIO(int iTh)
{
	wxASSERT( iTh >= 0 );
	IO *io = (IO*)m_notebook->GetPage(iTh + 1);//first page is "results"
	return io;
}

void Frame::onExit(wxCommandEvent& event)
{
	Close();
}

void Frame::onClose(wxCloseEvent& event)
{
	if(Helper::m_bFrameClosing)
		return;

	bool bConnected = Helper::IsTesterAttached();
	bool bProgLoaded = false;
	if(TesterObjects::getProgram()) {
		bProgLoaded = TesterObjects::getProgram()->isProgramLoaded();
	}
	if(bConnected && bProgLoaded) {

		Helper::RunStatus status = Helper::m_runStatus;

	////////////////////////////////////////////////////////////////////
	// RI/EVXA problem
	// haven't yet RunPausing and RunStopping states from notification
	// ////////////////////////////////////////////////////////////////
		///@@@ Needs to be revised and discussed /aararaty/
		bool bIsManual = TesterObjects::getProgram()->getActiveExtInterfaceObject().empty();

		if( Helper::IsTesterAttached() &&
                   (TesterObjects::getInstance()->m_pStateNotif->isTesterBusy() ||
                    status == Helper::RunPaused && bIsManual ||
                    status == Helper::RunStarted || status == Helper::RunContinued) )
		{
			if(!m_control->isStopButtonEnabled())
				m_control->enableStopButton(true);

			wxMessageDialog dialog(this,
			  "Tester is busy.\nYou must press the Stop button before exiting OIC.",
			  "Warning", wxOK | wxICON_WARNING);
			dialog.ShowModal();
			return;
		}
		if (Control::getInstance()->getInLot() == true) {
			wxMessageDialog dialog(this,
			"Testing still in progress.\nYou must press the Stop button"
			  " and then End Lot button before exiting OIC.",
			  "Warning", wxOK | wxICON_WARNING);
			dialog.ShowModal();
			return;
		}
	}

    // 151889 if m_bForceClosing is true, we'll skip this last dialog. bForceClosing 
	// is true when -kill is passed into oicu

	wxBusyCursor busy;
	if (!Helper::ForceClosing() && event.CanVeto() == true) {
		wxString message;

		message += "Are you sure you want to exit?";
		wxMessageDialog dialog(this, message, "Confirm Exit",
		  wxYES_NO|wxNO_DEFAULT|wxICON_QUESTION);
		if (dialog.ShowModal() == wxID_NO) {
			event.Veto();
			return;
		}

	}

	Helper::m_bFrameClosing = true;

	ToolManager *toolman = ToolManager::GetInstance();
	if (toolman)
	{
	  toolman->TerminateToolInstances();
	}

	if(bConnected) {

		Properties::getInstance()->setFrameRect(GetRect());

		Properties::getInstance()->setStatusView(SiteStatus::getInstance()->
		  getView());

		Properties::getInstance()->setYieldRect(
		  ::wxGetApp().getYieldDisplay()->GetRect());
		Properties::getInstance()->setShowYield(
		  ::wxGetApp().getYieldDisplay()->IsShown());

		Properties::getInstance()->setHardBinRect(
		  ::wxGetApp().getHardBinDisplay()->GetRect());
		Properties::getInstance()->setShowHardBin(
		  ::wxGetApp().getHardBinDisplay()->IsShown());

		Properties::getInstance()->setSoftBinRect(
		  ::wxGetApp().getSoftBinDisplay()->GetRect());
		Properties::getInstance()->setShowSoftBin(
		  ::wxGetApp().getSoftBinDisplay()->IsShown());
	}

	::wxSafeYield();

	Properties::unload();

	//if old testexec is TestExecUTL, unload program before disconnect
	if (Helper::type == TestExecUtl && 
	    TesterObjects::getProgram()->isProgramLoaded()) {

		EVXAStatus status = Helper::Unload();

		if (status != EVXA::OK) {
			char err_msg[256];
			sprintf(err_msg, "Error unloading program:\t%s\n%s\n",
					EVXA::codeString(status), TesterObjects::getProgram()->getStatusBuffer());

			Frame::getInstance()->showError(err_msg);
		}
	}

	DestroyAfterUnload();
}

void Frame::DestroyAfterUnload()
{
    Helper::DeleteWaitForNotificationDuringUnloadThread();
	if ( Helper::IsTesterAttached() ) {
		Helper::disconnect();
	}

	if ( Helper::IsConnectToImaServer() ) {
		Helper::disconnectFromImaServ();
	}

	// 151889 MEM 2014-04-01 - decides if it's supposed to call the launcher command
	// and calls it via an system call. 
	Helper::RestartLauncherIfNeeded();
	DestroyWindows();
}

void Frame::DestroyWindows()
{
	Destroy();
	::wxGetApp().getYieldDisplay()->Destroy();
	::wxGetApp().getHardBinDisplay()->Destroy();
	::wxGetApp().getSoftBinDisplay()->Destroy();
}

void Frame::onEndOfUnload(wxCommandEvent& event)
{
	DestroyAfterUnload();
}
void Frame::on3rdPartyMenu(wxCommandEvent& event)
{
  int which_lp = (int)event.GetId() - Id3rdPartyMenu; // get the lp index to use
  if (which_lp >= 0 && which_lp < mylaunchpoints.size())
  {
	ToolManager::LaunchPoint lp = mylaunchpoints[which_lp];
	string result = lp.LaunchTool();
	if (!result.empty())
	{
	 // errMgr->issue(ERR_ERROR, "%s", result.c_str());
	  showError(result);
	}
  }
}

void Frame::onSize(wxSizeEvent& event)
{
	wxSize s = GetClientSize();
	if (m_control != 0 && m_notebook != 0) {
		wxRect cRect(0, 0, s.GetWidth(), m_control->GetSizer()->
		  GetMinSize().GetHeight());
		m_control->SetSize(cRect);
		wxRect sRect(0, m_control->GetSize().GetHeight(), s.GetWidth(),
		  s.GetHeight() - m_control->GetSize().GetHeight());
		m_notebook->SetSize(sRect);
	}
}

void Frame::onLoad(wxCommandEvent& event)
{
	Control::getInstance()->onLoadButton();
}

void Frame::onClearOutput(wxCommandEvent& event)
{
	IO* io = GetSelTestheadIO();
	if(NULL != io) {
		io->clear();
	}
}

void Frame::onUpdateClearOutput(wxUpdateUIEvent& event)
{
	IO* io = GetSelTestheadIO();
	event.Enable( io );
}

void Frame::onClearAllOutput(wxCommandEvent& event)
{
	std::vector<IO*>::iterator ioIt;
	for(ioIt =  m_io.begin(); ioIt != m_io.end(); ++ioIt)
		(*ioIt)->clear();

	if(m_summaryIo) {
		m_summaryIo->clear();
	}
}

void Frame::SelectResultTab()
{
	m_notebook->SetSelection(0);
}


void Frame::onView(wxCommandEvent& event)
{
	if( event.GetExtraLong() != 555 )
		return;

	SelectResultTab();

	SiteStatus::View view = SiteStatus::StatusOnly;

	if (event.GetId() == IdFrameViewYields) {
		view = SiteStatus::Yields;
	} else if (event.GetId() == IdFrameViewBinning) {
		view = SiteStatus::Binning;
	} else if (event.GetId() == IdFrameViewPassFail) {
		view = SiteStatus::Pass_Fail;
	} else if (event.GetId() == IdFrameViewHardBinNumbers) {
		view = SiteStatus::HardBinNumbers;
	} else if (event.GetId() == IdFrameViewSoftBinNumbers) {
		view = SiteStatus::SoftBinNumbers;
	}
	SiteStatus::getInstance()->setView(view);
	Control::getInstance()->setFrameTitle();
}


void Frame::onSetLot(wxCommandEvent& event)
{
	Control::getInstance()->setLot();
}

void Frame::onSendUserInput(wxCommandEvent& event)
{
	UserInputDlg dlgUserInput(this);
	dlgUserInput.ShowModal();
}

void Frame::onUpdateSendUserInput(wxUpdateUIEvent& event)
{
	TestheadConnection* pThC = TesterObjects::getTestheadConnection();
	event.Enable(pThC && pThC->isProgramLoaded());
}

void Frame::SetDatalogState(bool datalogState)
{
	if (Helper::type == TestExecNotLoaded )
		return;

	wxMenuBar *pMenuBar = GetMenuBar();
	int idDatalog = pMenuBar->FindMenuItem("Tools", "Datalog");
	wxMenuItem* itemDatalog = pMenuBar->FindItem(idDatalog);
	itemDatalog->Enable(datalogState);
}

void Frame::UpdateDatalogState()
{
	if (Helper::type != TestExecUtl )
		return;

	EVX_Filter filter;

	ProgramControl* pProgram = TesterObjects::getProgram();
	filter = pProgram->getDatalog();
	if (pProgram->getStatus() == EVXA::OK) {

		if ( filter == EVX_FilterOff) {
			setDatalogStatus(Off);

		} else if ( filter == EVX_FilterFail){
			setDatalogStatus(FailsOnly);

		} else  if ( filter == EVX_FilterOn){
			setDatalogStatus(On);
		}
	} else {
#ifdef LOG_EVXA
		fprintf(stderr, "ERROR: Couldn't set new datalog filter state.\n");
#endif
		pProgram->clearStatus();
	}
}

void Frame::onDatalogOn(wxCommandEvent& event)
{
	setDatalogStatus(On);
	Helper::SetDatalogFilter(EVX_FilterOn);
}
void Frame::onDatalogFailsOnly(wxCommandEvent& event)
{
	setDatalogStatus(Frame::FailsOnly);
	Helper::SetDatalogFilter(EVX_FilterFail);
}
void Frame::onDatalogOff(wxCommandEvent& event)
{
	setDatalogStatus(Frame::Off);
	Helper::SetDatalogFilter(EVX_FilterOff);
}

void Frame::onDatalogSetup(wxCommandEvent& event)
{
	DlgDatalogSetup dlgDataLogSetup(this);
	dlgDataLogSetup.ShowModal();
}


void Frame::onIOStreams(wxCommandEvent& event)
{
	DlgIOStreamsSetup dlgStreams(this);
	dlgStreams.ShowModal();
}

void Frame::onUpdateIOStreams(wxUpdateUIEvent& event)
{
	TestheadConnection* pThC = TesterObjects::getTestheadConnection();
	event.Enable(pThC && pThC->isProgramLoaded());
}

void Frame::onOperatorVariables(wxCommandEvent& event)
{
	DlgOpVarSetup dlgOpVars(this, 0);
	dlgOpVars.ShowModal();
}

void Frame::onUpdateOperatorVariables(wxUpdateUIEvent& event)
{
	TestheadConnection* pThC = TesterObjects::getTestheadConnection();
	event.Enable(pThC && pThC->isProgramLoaded());
}

void Frame::onSummary(wxCommandEvent& event)
{
	DlgSummarySetup dlgSummary(this);

	dlgSummary.ShowModal();
}

void Frame::onUpdateSummary(wxUpdateUIEvent& event)
{
	TestheadConnection* pThC = TesterObjects::getTestheadConnection();

	event.Enable(pThC && pThC->isProgramLoaded());
}

void Frame::onExternalEquipment(wxCommandEvent& event)
{
	CSCOICSetupExtEquip dlg(this);

	dlg.ShowModal();
}

void Frame::onUpdateExternalEquipment(wxUpdateUIEvent& event)
{
	TestheadConnection* pThC = TesterObjects::getTestheadConnection();

	event.Enable(pThC && pThC->isProgramLoaded());
}

void Frame::about(wxCommandEvent&)
{
    AboutDialog aboutDialog(this);
    aboutDialog.ShowModal();
}

void Frame::onOnlineHelp(wxCommandEvent& event)
{
	bool bOK = false;
	char helpfile[1024];
	snprintf(helpfile, sizeof(helpfile), "%s%s", getenv("CUSTOMER_DIR"), "/../common/unison_doc/wwhelp/wwhimpl/js/html/wwhelp.htm");

    char resolvedPath[1024];
    if (realpath(helpfile, resolvedPath))
    {
        if (access(resolvedPath, F_OK) == 0) {
	    //21.05.2014 Lidia SPR151926
	    strcat(resolvedPath, "?context=Operation_Tools");
            strcat(resolvedPath, "&topic=section_OIC");
            bOK = true;
	}
    }
    if (bOK)
    {
        m_oicHelp->DisplayHelp(resolvedPath);
    }
    else
    {
        char szError[1024];
        wxString errMsg = "Error showing help: " + wxString(resolvedPath) + "\n\n" + strerror_r(errno, szError, 1024);
        ::wxMessageBox("Unable to find documentation folder.", errMsg,
            wxOK|wxCENTER|wxICON_ERROR, this);
    }

/*	
    // This part is needed for context help. See also Frame::startHelp()
    if (Helper::isIMA) {
		m_oicHelp->DisplaySection("index.html?context=Using_the_IMA_GUI&topic=htop_oic_overview_0");
	} else {
		m_oicHelp->DisplayHelp(CSCExtHelpController::HKEY_OIC_OVERVIEW_0,
							   CSCExtHelpController::CTX_OIC);
	}
*/
}

void Frame::onRelatedDocuments(wxCommandEvent& event)
{
	wxString strPrjEnv;
	if (::wxGetEnv( s_PRJ_ENV, &strPrjEnv) == true) {

		wxFileName fName( strPrjEnv + wxFileName::GetPathSeparator() +
						  (Helper::isIma() ? wxString("doc") + wxFileName::GetPathSeparator() + "ima" : "doc") +
						  wxFileName::GetPathSeparator() + "manuals" +
						  wxFileName::GetPathSeparator() + "interface.pdf");

		if (fName.IsFileReadable()) {
			wxString cmd = "acroread " + fName.GetFullPath();
			::wxExecute(cmd, wxEXEC_ASYNC | wxEXEC_MAKE_GROUP_LEADER);
		} else {
			wxString errMsg("Unable to find Related Documents.\n");
			errMsg += wxString("$") + s_PRJ_ENV + (Helper::isIma() ? "/doc/ima" : "/doc") +
				"/manuals/interface.pdf is not readable\n";
			::wxMessageBox(errMsg, errorString, wxOK|wxCENTER|wxICON_ERROR, this);
		}
	} else {
		wxString errMsg("Unable to find focumentation folder.\n");
		errMsg += wxString("Your environment variable \"") + s_PRJ_ENV + "\" is not set.\n";
		::wxMessageBox(errMsg, errorString, wxOK|wxCENTER|wxICON_ERROR, this);
	}
}

void Frame::onReleaseNotes(wxCommandEvent& event)
{
	wxString strPrjEnv;
	if (::wxGetEnv( s_PRJ_ENV, &strPrjEnv) == true) {
		wxFileName fName(strPrjEnv + wxFileName::GetPathSeparator() + "doc" +
		  wxFileName::GetPathSeparator() + "ima" +
		  wxFileName::GetPathSeparator() + "ReleaseNotes.pdf");
		if (fName.IsFileReadable()) {
			wxString cmd = "acroread " + fName.GetFullPath();
			::wxExecute(cmd, wxEXEC_ASYNC | wxEXEC_MAKE_GROUP_LEADER);
		} else {
			wxString errMsg("Unable to find Release Notes.\n");
			errMsg += wxString("$") + s_PRJ_ENV +"/doc/ima/ReleaseNotes.pdf is not readable\n";
			::wxMessageBox(errMsg, errorString, wxOK|wxCENTER|wxICON_ERROR,
			  this);
		}
	} else {
		wxString errMsg("Unable to find focumentation folder.\n");
		errMsg += wxString("Your environment variable \"") + s_PRJ_ENV + "\" is not set.\n";
		::wxMessageBox(errMsg, errorString, wxOK|wxCENTER|wxICON_ERROR, this);
	}
}

void Frame::startHelp()
{
	// Setup the html online help
	wxString prj, oicHelpViewer, prjhelp;
	wxString pathSep = wxFileName::GetPathSeparator();
	if (::wxGetEnv(s_PRJ_ENV, &prj) == false) {
		// Assume the RPM???
		prj = pathSep + "usr" + pathSep + s_prj_env + pathSep + "current" +
		  pathSep + "system";
	}
#if !defined(_MSC_VER)
	oicHelpViewer = prj + pathSep + "bin" + pathSep + "itehelp.bash";
#else
	oicHelpViewer = "iexplore.exe";
#endif

	m_oicHelp = new CSCExtHelpController();

	m_oicHelp->SetViewer(oicHelpViewer);
/*
    // This part is needed for context help. See also Frame::onOnlineHelp(wxCommandEvent& event)
	prjhelp = prj + pathSep + "doc" + pathSep + "ima" + pathSep + "Diamond_Help";

	if (::wxDirExists(prjhelp) == true) {
		m_oicHelp->Initialize(prjhelp);
	} else {
		::wxMessageBox("Unable to find documentation folder.", errorString,
		  wxOK|wxCENTER|wxICON_ERROR, this);
	}
*/
}

void Frame::enableAbout(bool enable)
{
    GetMenuBar()->Enable(IdFrameAbout, enable);
}

void Frame::enableSetLot(bool enable) {
		GetMenuBar()->Enable(IdFrameSetLot, enable);
}

void Frame::enableView(bool enable) {
	GetMenuBar()->Enable(IdFrameViewStatusOnly, enable);
	GetMenuBar()->Enable(IdFrameViewYields, enable);
	GetMenuBar()->Enable(IdFrameViewBinning, enable);
	GetMenuBar()->Enable(IdFrameViewPassFail, enable);
	GetMenuBar()->Enable(IdFrameViewHardBinNumbers, enable);
	GetMenuBar()->Enable(IdFrameViewSoftBinNumbers, enable);
}


void Frame::onPageChanged(wxNotebookEvent& event)
{
	Control::getInstance()->setFrameTitle();
}

void Frame::setIODisplaysWidth() const
{
	std::vector<IO*>::const_iterator ioIt;
	for(ioIt =  m_io.begin(); ioIt != m_io.end(); ++ioIt)
	{
		(*ioIt)->setDisplayWidth();
	}
}

// -h- void update_progress_bar(const char *format, const char *text)
// parse contents of text string (received with state notification in format
// "<pct>; <message>") and update progress bar widget and info area accordingly.
//

void Frame::update_progress_bar(const char *format, const char *text)
{
	char *msg;
	int pct;

	pct = Helper::parse_progress_message(text, &msg);

	if (pct >= 0)
	{
		m_pStatusGauge->SetValue(pct);
	}


	if(msg)
	{
		wxString str(msg);
		GetStatusBar()->SetStatusText(str, m_statusDev_GaugeField);
	}

}

void Frame::display_tester_message (const char* text)
{
    if (text != NULL)
    {
	wxString str(text);
	GetStatusBar()->SetStatusText(str, m_statusDev_GaugeField);
    }
	
}

///////////////////////////////////////
//
//
//-----------------------------------------------------------------------------
// "activate"
//-----------------------------------------------------------------------------
//

IMPLEMENT_DYNAMIC_CLASS(CSCMenu,wxEvtHandler)

// we use normal item but with a special id for the menu title
static const int wxGTK_TITLE_ID = -3;

extern "C" {
static void csc_gtk_menu_clicked_callback( GtkWidget *widget, wxMenu *menu )
{
	if (g_isIdle)
		wxapp_install_idle_handler();

	int id = menu->FindMenuIdByMenuItem(widget);

	/* should find it for normal (not popup) menu */
	wxASSERT_MSG( (id != -1) || (menu->GetInvokingWindow() != NULL),
				  _T("menu item not found in gtk_menu_clicked_callback") );

	if (!menu->IsEnabled(id))
		return;

	wxMenuItem* item = menu->FindChildItem( id );
	wxCHECK_RET( item, wxT("ERROR in menu item callback") );

	if ( item->GetId() == wxGTK_TITLE_ID )
	{
		// ignore events from the menu title
		return;
	}

	if (item->IsCheckable())
	{
		bool isReallyChecked = item->IsChecked(),
			isInternallyChecked = item->wxMenuItemBase::IsChecked();

		// ensure that the internal state is always consistent with what is
		// shown on the screen
		item->wxMenuItemBase::Check(isReallyChecked);

		// we MUST report the events for the radio button going up

		// we must not report the events resulting from the calls to wxMenuItem::Check()
		if ( (item->GetKind() == wxITEM_RADIO && !isReallyChecked) ||
			( (item->GetKind() == wxITEM_CHECK) && (isInternallyChecked == isReallyChecked) ) )
		{
			return;
		}
	}


	// Is this menu on a menubar?  (possibly nested)
	wxFrame* frame = NULL;
	if(menu->IsAttached())
		frame = menu->GetMenuBar()->GetFrame();

	// FIXME: why do we have to call wxFrame::GetEventHandler() directly here?
	//  	  normally wxMenu::SendEvent() should be enough, if it doesn't work
	//  	  in wxGTK then we have a bug in wxMenu::GetInvokingWindow() which
	//  	  should be fixed instead of working around it here...
	if (frame)
	{
		// If it is attached then let the frame send the event.
		// Don't call frame->ProcessCommand(id) because it toggles
		// checkable items and we've already done that above.
		wxCommandEvent commandEvent(wxEVT_COMMAND_MENU_SELECTED, id);
		commandEvent.SetEventObject(frame);
		if (item->IsCheckable())
			commandEvent.SetInt(item->IsChecked());
		commandEvent.SetEventObject(menu);
		commandEvent.SetExtraLong(555);

		frame->GetEventHandler()->ProcessEvent(commandEvent);
	}
	else
	{
		// otherwise let the menu have it
		menu->SendEvent(id, item->IsCheckable() ? item->IsChecked() : -1);
	}
}
}

wxMenuItem* CSCMenu::DoAppend(wxMenuItem *mitem)
{
	 wxMenuItem *mitem1 =  wxMenu::DoAppend(mitem);

	 GtkWidget  *menuItem = GTK_WIDGET(mitem1->GetMenuItem());

	 g_signal_connect (menuItem, "activate",
							  G_CALLBACK (csc_gtk_menu_clicked_callback),
							  this);
	 return mitem1;
}

