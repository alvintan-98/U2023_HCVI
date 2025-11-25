#include <limits>
#include <errno.h>
#include <string.h>
#include "CSCOICControl.h"
#include "CSCOICApp.h"
#include <string>
#include "CSCOICFrame.h"
#include "CSCOICIO.h"
#include "CSCOICNewLotDialog.h"
#include "CSCOICSetRobotDialog.h"
#include "CSCOICSetSitesDialog.h"
#include "CSCOICSiteInformation.h"
#include "CSCOICSiteStatus.h"
#include "system/include/cscDatalog/CSCDatalogParametricTestRecord.h"
#include "CSCOICSummaryDialog.h"
#include "CSCOICDlgSummarySetup.h"
#if !defined(_MSC_VER)
#include "CSCOICSupervisorDialog.h"
#endif
#include "CSCOICYieldAlarmDialog.h"
#include <wx/dialog.h>
#include "CSCGetUlongFromUser.h"
#include "CSCProductName.h"
#include "CSCOICTesterObjects.h"
#include "CSCOICStateNotification.h"
#include "wx/thread.h"
#include <wx/file.h>
#include <wx/filedlg.h>
#include <wx/tooltip.h>
#include <wx/process.h>
#if defined(_MSC_VER)
#include <wx/msw/winundef.h>
#endif
#include <glib.h>
#include "optionscfg/Options.h"

#ifdef max
#undef max
#endif

using namespace CSC::OIC;

DEFINE_EVENT_TYPE(EVT_CONNECT)
DEFINE_EVENT_TYPE(EVT_DISCONNECT)
DEFINE_EVENT_TYPE(EVT_LOADFAILED)
DEFINE_EVENT_TYPE(EVT_RUNFAILED)
DEFINE_EVENT_TYPE(EVT_SYS_ALARM)
DEFINE_EVENT_TYPE(EVT_EQUIP_ALARM)
DEFINE_EVENT_TYPE(EVT_CLEAR_ALARM)
DEFINE_EVENT_TYPE(EVT_ENABLE_NEXT_LOT)
DEFINE_EVENT_TYPE(EVT_LOADEND)
DEFINE_EVENT_TYPE(EVT_CONNECT_FAILED)
DEFINE_EVENT_TYPE(EVT_UNLOADEND)
DEFINE_EVENT_TYPE(EVT_DISCONNECTED)
DEFINE_EVENT_TYPE(EVT_LOADRESIZE)


pthread_t StopThread;

Control *Control::m_instance = 0;

static const unsigned int ActionButton = 1 << 0;
static const unsigned int DatalogButton = 1 << 1;
static const unsigned int SerialNumberButton = 1 << 2;
static const unsigned int SummaryButton = 1 << 3;
static const unsigned int SetSitesButton = 1 << 4;
static const unsigned int StopButton = 1 << 5;
static const unsigned int FixtureCalButton = 1 << 6;
static const unsigned int RtsButton = 1 << 7;
static const unsigned int ResetButton = 1 << 8;

BEGIN_EVENT_TABLE(Control, wxPanel)
	EVT_BUTTON(IdControlAction, Control::onAction)
	EVT_BUTTON(IdControlDatalog, Control::onDatalog)
	EVT_BUTTON(IdControlSerialNumber, Control::onSerialNumber)
	EVT_BUTTON(IdControlSummary, Control::onSummary)
	EVT_BUTTON(IdControlYields, Control::onYields)
	EVT_BUTTON(IdControlHardBins, Control::onHardBins)
	EVT_BUTTON(IdControlSoftBins, Control::onSoftBins)
	EVT_BUTTON(IdControlSetSites, Control::onSetSites)
	EVT_BUTTON(IdControlFixtureCal, Control::onFixtureCal)
	EVT_BUTTON(IdControlFocusCal, Control::onFocusCal)
	EVT_BUTTON(IdControlRts, Control::onRTS)
	EVT_BUTTON(IdControlLoadComplete, Control::onLoadComplete)
	EVT_BUTTON(IdControlStop, Control::onStop)
	EVT_BUTTON(IdControlReset, Control::onReset)
	EVT_BUTTON(IdControlWaferMap, Control::onWaferMap)
	EVT_TIMER(IdControlLoadStartTimer, Control::onLoadStartTimer)
	EVT_COMMAND(wxID_ANY, EVT_CONNECT, Control::onConnect)
	EVT_COMMAND(wxID_ANY, EVT_DISCONNECT, Control::onDisconnect)
	EVT_COMMAND(wxID_ANY, EVT_LOADFAILED, Control::onLoadFailed)
	EVT_COMMAND(wxID_ANY, EVT_RUNFAILED, Control::onRunFailed)
	EVT_COMMAND(wxID_ANY, EVT_SYS_ALARM, Control::onSystemAlarm)
	EVT_COMMAND(wxID_ANY, EVT_EQUIP_ALARM, Control::onEquipmentAlarm)
	EVT_COMMAND(wxID_ANY, EVT_CLEAR_ALARM, Control::onClearAlarm)
	EVT_COMMAND(wxID_ANY, EVT_ENABLE_NEXT_LOT, Control::onEnableNextLot)
	EVT_COMMAND(wxID_ANY, EVT_LOADEND, Control::onEndOfLoad)
	EVT_COMMAND(wxID_ANY, EVT_CONNECT_FAILED, Control::onConnectFailed)
	EVT_COMMAND(wxID_ANY, EVT_UNLOADEND, Control::onEndOfUnload)
	EVT_COMMAND(wxID_ANY, EVT_DISCONNECTED, Control::onDisconnected)
	EVT_COMMAND(wxID_ANY, EVT_LOADRESIZE, Control::onResizeLoadVars)
END_EVENT_TABLE()

Control::Control(wxWindow *parent, wxWindowID id, const wxPoint& pos,
  const wxSize& size, signed int style, const wxString& name)
  : wxPanel(parent, id, pos, size, style, name),
	m_newLotDialog(0),
	m_yieldAlarmDialog(0),
	m_inLot(false),
	m_paused(false),
	m_GemControlMode(GemLocal),
	m_currentAction(Load),
	m_buttonState(0),
	m_rts(0),
	m_bLoadStarted(false),
	m_type(TestExecNotLoaded),
	m_newType(TestExecNotLoaded),
	m_constButCount(0),
	m_bLoadAfterUnload(false),
	m_bDisconnectAfterUnload(false),
    m_bWaitForStopNotification(false)
{

	m_instance = this;

	m_buttonLabels[ButtonLoad] = "Load";
	m_buttonLabels[ButtonNewLot] = "New\nLot";
	m_buttonLabels[ButtonSetRobot] = "Set\nRobot";
	m_buttonLabels[ButtonStartLot] = "Start\nLot";
	m_buttonLabels[ButtonStart] = "Start";
	m_buttonLabels[ButtonPause] = "Pause";
	m_buttonLabels[ButtonResume] = "Resume";
	m_buttonLabels[ButtonEndLot] = "End\nLot";
	m_buttonLabels[ButtonDatalog] = "Datalog";
	m_buttonLabels[ButtonSerialNumber] = "Set Serial\nNumber";
	m_buttonLabels[ButtonSummary] = "Summary";
	m_buttonLabels[ButtonYields] = "Site\nYields";
	m_buttonLabels[ButtonHardBins] = "Hard\nBins";
	m_buttonLabels[ButtonSoftBins] = "Soft\nBins";
	m_buttonLabels[ButtonSetSites] = "Set\nSites";
	m_buttonLabels[ButtonStop] = "Stop";
	m_buttonLabels[ButtonFixtureCal] = "Fixture\nCal";
	m_buttonLabels[ButtonFocusCal] = "Focus\nCal";
	m_buttonLabels[ButtonRts] = "RTS";
	m_buttonLabels[ButtonReset] = "Reset";
	m_buttonLabels[ButtonWaferMap] = "Wafer\nMap";
	m_buttonLabels[ButtonEndWafer] = "End\nWafer";

	setButtonSize();

	m_loadStartTimer.SetOwner(this, IdControlLoadStartTimer);

	const unsigned int yOffset = 2;
	const unsigned int xOffset = 2;
	wxBoxSizer *pageSizer = new wxBoxSizer(wxVERTICAL);

	wxBoxSizer *buttonSizer = new wxBoxSizer(wxHORIZONTAL);
	m_buttonSizer = buttonSizer;
	buttonSizer->Add(xOffset, 0);
	buttonSizer->Add(m_actionButton = new wxBitmapButton(this,
	  IdControlAction, getButtonBitmap(ButtonLoad)), 0, wxLEFT);
	m_actionButton->SetToolTip("Action");
	setActionButton(ButtonLoad);
	buttonSizer->Add(5, 0);
	buttonSizer->Add(m_datalogButton = new wxBitmapButton(this,
	  IdControlDatalog, getButtonBitmap(ButtonDatalog)), 0, wxLEFT);
	m_datalogButton->SetToolTip("Set datalog options");
	buttonSizer->Add(5, 0);
	buttonSizer->Add(m_serialNumberButton = new wxBitmapButton(this,
	  IdControlSerialNumber, getButtonBitmap(ButtonSerialNumber)),
	  0, wxLEFT);
	m_serialNumberButton->SetToolTip(
	  "Set serial number of next device to be tested");
	buttonSizer->Add(5, 0);
	buttonSizer->Add(m_summaryButton = new wxBitmapButton(this,
	  IdControlSummary, getButtonBitmap(ButtonSummary)), 0, wxLEFT);
	m_summaryButton->SetToolTip("Generate summary");
	buttonSizer->Add(5, 0);
	buttonSizer->Add(m_yieldsButton = new wxBitmapButton(this,
	  IdControlYields, getButtonBitmap(ButtonYields)), 0, wxLEFT);
	m_yieldsButton->Enable(false);
	m_yieldsButton->SetToolTip("Show site yields display");
	buttonSizer->Add(5, 0);
	buttonSizer->Add(m_hardBinsButton = new wxBitmapButton(this,
	  IdControlHardBins, getButtonBitmap(ButtonHardBins)), 0, wxLEFT);
	m_hardBinsButton->Enable(false);
	m_hardBinsButton->SetToolTip("Show hard bins display");
	buttonSizer->Add(5, 0);
	buttonSizer->Add(m_softBinsButton = new wxBitmapButton(this,
	  IdControlSoftBins, getButtonBitmap(ButtonSoftBins)), 0, wxLEFT);
	m_softBinsButton->Enable(false);
	m_softBinsButton->SetToolTip("Show soft bins display");
	buttonSizer->Add(5, 0);
	buttonSizer->Add(m_setSitesButton = new wxBitmapButton(this,
	  IdControlSetSites, getButtonBitmap(ButtonSetSites)), 0, wxLEFT);
	m_setSitesButton->SetToolTip("Enable/Disable sites");
	buttonSizer->Add(5, 0);

	m_constButCount = buttonSizer->GetChildren().size();

	//buttons for dmd
	m_fixtureCalButton = new wxBitmapButton(this,
											IdControlFixtureCal, getButtonBitmap(ButtonFixtureCal));
	m_fixtureCalButton->SetToolTip("Fixture Cal");
	m_fixtureCalButton->Show(false);

	m_rtsButton = new wxBitmapButton(this,IdControlRts, getButtonBitmap(ButtonRts));
	m_rtsButton->SetToolTip("Realtime Statistics");
	m_rtsButton->Show(false);

	m_bDmdButtonsAdded = false;

	//buttons for utl
	m_focusCalButton = new wxBitmapButton(this, IdControlFocusCal, getButtonBitmap(ButtonFocusCal));
	m_focusCalButton->SetToolTip("Focus Cal");
	m_focusCalButton->Show(false);

	m_bUtlButtonsAdded = false;

	buttonSizer->Add(m_resetButton = new wxBitmapButton(this,
	  IdControlReset, getButtonBitmap(ButtonReset)), 0, wxLEFT);
	buttonSizer->Add(5, 0);

    // SPR193550 added a production options to disable the reset button to prevent accidental resets
    m_bResetButtonEnabled = !stgcore::CustomerConfigOptions::Parse().production_controls.disable_reset_button;
	m_resetButton->Enable(m_bResetButtonEnabled);

	buttonSizer->Add(m_stopButton = new wxBitmapButton(this,
	  IdControlStop, getButtonBitmap(ButtonStop)), 0, wxLEFT);
	buttonSizer->Add(5, 0);

	buttonSizer->Add(m_waferMapButton = new wxBitmapButton(this,
	  IdControlWaferMap, getButtonBitmap(ButtonWaferMap)), 0, wxLEFT);
	buttonSizer->Add(5, 0);
	m_waferMapButton->Enable(false);

	setButtonState(ActionButton);

	pageSizer->Add(0, yOffset);
	pageSizer->Add(buttonSizer, 0, wxEXPAND);
	pageSizer->Add(0, yOffset);
	SetSizeHints(50, m_actionButton->GetSize().GetHeight() + (2 * yOffset));
	SetSizer(pageSizer);
	Layout();
	Show(true);
}

Control::~Control()
{
    KillWaitForStopNotificationThread();

	delete m_newLotDialog;

	m_instance = 0;
}

void Control::UpdateControls(bool bDMD)
{
	Frame * pFrame = Frame::getInstance();
	pFrame->UpdateMenus(!bDMD);
	pFrame->UpdateNotebookPages(bDMD);
	pFrame->UpdateStatusBar(!bDMD);

	UpdateControlsButtons(bDMD);
}

void Control::UpdateControlsButtons(bool bAdd)
{
	int index = m_constButCount;

	if(bAdd) {
		if(m_bUtlButtonsAdded) {
			m_buttonSizer->Detach(index+1);
			m_buttonSizer->Detach(index);

			m_bUtlButtonsAdded = false;
			m_focusCalButton->Show(false);
		}
		if(!m_bDmdButtonsAdded) {

			m_buttonSizer->Insert(index, 5, 0);
			m_buttonSizer->Insert(index, m_rtsButton, 0, wxLEFT);

			m_buttonSizer->Insert(index, 5, 0);
			m_buttonSizer->Insert(index, m_fixtureCalButton, 0, wxLEFT);
			m_bDmdButtonsAdded = true;
			m_fixtureCalButton->Show(true);
			m_rtsButton->Show(true);
		}

	}else{
		if(m_bDmdButtonsAdded) {

			m_buttonSizer->Detach(index+3);
			m_buttonSizer->Detach(index+2);

			m_buttonSizer->Detach(index+1);
			m_buttonSizer->Detach(index);
			m_bDmdButtonsAdded = false;
			m_fixtureCalButton->Show(false);
			m_rtsButton->Show(false);
		}

		if(!m_bUtlButtonsAdded) {
			m_buttonSizer->Insert(index, 5, 0);
			m_buttonSizer->Insert(index, m_focusCalButton, 0, wxLEFT);

			m_bUtlButtonsAdded = true;
			m_focusCalButton->Show(true);
		}
	}

	Layout();
}


void Control::setGemControlMode(GemControlMode mode)
{
	m_GemControlMode = mode;
}


void Control::setAction(Action action)
{
	m_paused = false;
	switch (action) {
	  case Load:
		setActionButton(ButtonLoad);
		Frame::getInstance()->setToolStatus(Frame::Connected);
		setButtonState(ActionButton);
		break;
	  case LoadAborted:
		Frame::getInstance()->setToolStatus(Frame::LoadAborted);
		Frame::getInstance()->enableLoad(!Helper::bForceClosing); // don't enable if we're in tpra mode
		setButtonState(ActionButton);
		break;
	  case LoadFailed:
		Frame::getInstance()->setToolStatus(Frame::LoadFailed);
		Frame::getInstance()->enableLoad(!Helper::bForceClosing); // don't enable if we're in tpra mode
		setButtonState(ActionButton);
		break;
	  case Unloaded:
		setActionButton(ButtonLoad);
		Frame::getInstance()->setTitle();
		Frame::getInstance()->setToolStatus(Frame::Unloaded);
		setButtonState(ActionButton);
		break;
	  case NewLot: {
		setActionButton(ButtonNewLot);
		setFrameTitle();
		Frame::getInstance()->setToolStatus(Frame::Loaded);
		Frame::getInstance()->HideStatusGauge();
		if (m_type == TestExecUtl ) {
			setButtonState(
						  ActionButton|DatalogButton|SerialNumberButton|SetSitesButton|FixtureCalButton|ResetButton);
		}
		break; }
	  case SetRobot:
		setActionButton(ButtonSetRobot);
		setButtonState(
		  ActionButton|DatalogButton|SerialNumberButton|SetSitesButton|ResetButton);
		break;
	  case LotStart: {
	  case Start:
		setActionButton(action == LotStart ? ButtonStartLot : ButtonStart);
		setFrameTitle();
		Frame::getInstance()->setToolStatus(Frame::NewLot);
		if (m_type == TestExecUtl ) {
			setButtonState(ActionButton|DatalogButton|SerialNumberButton|SetSitesButton|FixtureCalButton|ResetButton);
		}
		break; }
	case Running:
	{
		setActionButton(ButtonPause);
		Frame::getInstance()->enableLoad(false);
		Frame::getInstance()->setToolStatus(Frame::Running);
		setButtonState(ActionButton|ResetButton|StopButton);

		m_stopButton->SetToolTip("Stop testing\n\
WARNING: Testing cannot be continued after a stop");
		break;
	}
    case RunStopped:
		if (Helper::m_waferStatus == Helper::WaferStart)
			setActionButton(ButtonEndWafer);
        else
            setActionButton(m_inLot == true ? ButtonEndLot : ButtonNewLot);

		Frame::getInstance()->setToolStatus(Frame::RunStopped);

		if (m_type == TestExecUtl ) {
		setButtonState(ActionButton|SummaryButton|FixtureCalButton|ResetButton);
		}
		SiteStatus::getInstance()->StopTimer();
		break;
	  case RunFailed:
		setActionButton(ButtonNewLot);
		Frame::getInstance()->setToolStatus(Frame::RunFailed);
		if (m_type == TestExecUtl ) {
			setButtonState(ActionButton|SummaryButton|FixtureCalButton|ResetButton);
		}
		SiteStatus::getInstance()->StopTimer();
		break;
	case Paused:
		setActionButton(ButtonResume);
		Frame::getInstance()->setToolStatus(Frame::Paused);
		if (m_type == TestExecUtl ) {
			setButtonState(ActionButton|DatalogButton|SerialNumberButton|
		  SummaryButton|SetSitesButton|ResetButton|StopButton);
		}

		m_paused = true;
		SiteStatus::getInstance()->StopTimer();
		break;
	  case NextLot:
		setActionButton(ButtonNewLot);
		Frame::getInstance()->setToolStatus(Frame::Done);
		if (m_type == TestExecUtl ) {
			setButtonState(ActionButton|DatalogButton|SerialNumberButton|
		  SummaryButton|SetSitesButton|ResetButton);
		}
		break;
	  case EndWafer:
        setActionButton(ButtonEndLot);
		break;
	}
	m_currentAction = action;
}

static void log_handler (const gchar*, GLogLevelFlags, const gchar*, gpointer)
{
}

void Control::onLoadButton()
{
    
	m_bDisconnectAfterUnload = false;

	std::string jobPath(m_loadPath);
	m_loadPath.clear();

	if (jobPath.empty() == true) {
        wxFileDialog dialog(Frame::getInstance(),
                            "Select Test Program to Load", "", "",
                            "Unison test program (*.una)|*.una", wxOPEN|wxCHANGE_DIR);    
        ////////////////////

		g_log_set_handler ("Gtk", G_LOG_LEVEL_WARNING, log_handler, NULL);

		if (dialog.ShowModal() == wxID_OK) {
			jobPath = dialog.GetPath().c_str();
		}

		g_log_set_handler ("Gtk", G_LOG_LEVEL_WARNING, g_log_default_handler, NULL);
	}

	if (jobPath.empty() == false) {

		Frame::getInstance()->ShowStatusGauge();

		m_loadFileName = wxFileName(jobPath.c_str());

		//connect depending on extension type
		wxString strExt = m_loadFileName.GetExt();
		TestExecType type = Helper::GetTypeFromExt(strExt);

		if(type != TestExecUtl )
			Frame::getInstance()->fatalError("Unknown type of test program\n");

		m_newType = type;
		//if there is need to reconnect
		bool bConnect = false;
		if ( !Helper::IsTesterAttached() ) {
			bConnect = true;
		} else {
			if ( type != m_type ) {

				SiteStatus::getInstance()->Clean();
				DisableBinButtons();
				Frame::getInstance()->GetStatusBar()->SetStatusText("",1);

				//if old testexec is TestExecUTL, unload program before disconnect
				if (m_type == TestExecUtl && Helper::isTesterRestarted()
					&& TesterObjects::getProgram()->isProgramLoaded()) {

					::wxSafeYield();
					m_bDisconnectAfterUnload = true;
					EVXAStatus status = Helper::Unload();

					if (status != EVXA::OK) {
						char err_msg[256];
						sprintf(err_msg, "Error unloading program:\t%s\n%s\n",
								EVXA::codeString(status), TesterObjects::getProgram()->getStatusBuffer());

						Frame::getInstance()->showError(err_msg);
					}

					return;//continue to disconnect,connect, when unloaded notification will come
				}
				else{
					//disconnect and connect to appropriate type of test exec.
					Helper::disconnect();
					bConnect = true;
				}
			}
		}

		// if there is need to connect, connect then wait for connection establishment and then load
		if( bConnect) {
			connectAfterDisconnect();
		}
		else{//if no need to connect, just load
			LoadProgram();
		}
	}
}

void Control::connectAfterDisconnect()
{
	::wxBeginBusyCursor();
	Frame::getInstance()->setToolStatus(Frame::Connecting);

	m_type = m_newType;
	Helper::type = m_type;
	bool bUpdate = false;
	m_newType = TestExecNotLoaded;

	std::string error;
	EVXAStatus status = Helper::connect_1(m_hostName.c_str(), error);
	if ( status != EVXA::OK)
		HandleConnectErrorStatus(status, error);
}

void Control::onDisconnected(wxCommandEvent& event)
{
	//disconnected form tester, now continue to connect
	connectAfterDisconnect();
}


void Control::setLoadStarted()
{
	m_loadStartTimer.Stop();
	::wxEndBusyCursor();
	m_stopButton->SetToolTip("Stop test program load");
	m_bLoadStarted = true;
}

//and for Unison and for Diamond
void Control::FixtureCalCompleted()
{
	Helper::m_eResetType = Helper::FromExternal;

	setButtonState(m_fixcalbuttonState);
	m_yieldsButton->Enable(true);
	m_hardBinsButton->Enable(true);
	m_softBinsButton->Enable(true);
	if(m_fixtureCalButton->IsShown()) {
		m_fixtureCalButton->Enable(true);
	}
	if(m_focusCalButton->IsShown()) {
		setButtonState(ActionButton|FixtureCalButton|ResetButton);
	}
}

void Control::DisableBinButtons()
{
	m_yieldsButton->Enable(false);
	m_hardBinsButton->Enable(false);
	m_softBinsButton->Enable(false);
}


void Control::RunFixtureCalAfterLoad()
{
	if (m_type == TestExecUtl )
		return;

	ProgramControl * pProgram = TesterObjects::getProgram();
	std::string fixFlags;


	EVXAStatus status = pProgram->getDmdFixtureCalFlags(m_jobPath, fixFlags);
	if (status != EVXA::OK) {

		char err[256];
		sprintf(err, "getDmdFixtureCalFlags : %s/n",pProgram->getStatusBuffer());
		Frame::getInstance()->fatalError(err);
	}

	bool bRun=false;
	bool bDlg=false;
	for (int i=0; i<(int)fixFlags.size(); i++) {
		if (fixFlags.find("-FRUN")!=std::string::npos) bRun=true;
		if (fixFlags.find("-FDLG")!=std::string::npos) bDlg=true;
	}

	if (bRun) {
		int answer = wxOK; // Default to OK, if the user did not want to confirm with dialog.
		if (bDlg) {
		  answer = wxMessageBox("Fixture Cal is about to run. Remove all devices from the sockets.", "Fixture Cal Warning Message", wxOK | wxCANCEL, this);
		}
		if (answer == wxOK) {

			if (EVXA::OK != pProgram->recalibrateTester()) {
				std::string error("Fixture Cal Error.\n");
				error += pProgram->getStatusBuffer();

				Frame::getInstance()->fatalError(error);
			}

			m_fixcalbuttonState=m_buttonState;
			setButtonState(0);
			m_yieldsButton->Enable(false);
			m_hardBinsButton->Enable(false);
			m_softBinsButton->Enable(false);
		}

	}
}


void Control::setLoadCompleted()
{
	Frame::getInstance()->enableView(true);
	Frame::getInstance()->enableAbout(true);
	Frame::getInstance()->UpdateDatalogState();

	SiteInformation::getInstance()->resetAll();

	Helper::SetNumofSites();

	std::map<unsigned int,Helper::SiteState> siteStatus;
	std::vector< std::map<unsigned int,Helper::SiteState> > thSiteStatus;
	Helper::GetEnbDisSites(thSiteStatus,siteStatus,true);

	SiteStatus::getInstance()->initialize(siteStatus);
	::wxGetApp().getYieldDisplay()->initialize(thSiteStatus);
	::wxGetApp().getHardBinDisplay()->initialize(thSiteStatus);
	::wxGetApp().getSoftBinDisplay()->initialize(thSiteStatus);
	m_yieldsButton->Enable(true);
	m_hardBinsButton->Enable(true);
	m_softBinsButton->Enable(true);
	enableWaferMapButton(true);

	if (m_type == TestExecUtl ) {
		m_focusCalButton->Enable(true);
	}

	std::string jobName = "";

	ProgramControl * pProgram = TesterObjects::getProgram();
	pProgram->clearStatus();

	jobName = pProgram->getProgramPath();

	if (pProgram->getStatus() != EVXA::OK) {
		char err[256];
		sprintf(err, "getProgramPath : %s/n",pProgram->getStatusBuffer());
		Frame::getInstance()->fatalError(err);
	}

	if ( m_jobFile.empty() || jobName != m_jobPath) {
		setJobFile(jobName);
	}

	wxCommandEvent levent( wxEVT_COMMAND_BUTTON_CLICKED, IdControlLoadComplete );
	GetEventHandler()->AddPendingEvent( levent );

	m_bLoadStarted = false;
}

void Control::onEnableNextLot(wxCommandEvent& event)
{
	setAction(NextLot);
	wxEndBusyCursor();
}

void Control::setInLot(bool inLot, const std::string& id)
{
	m_inLot = inLot;
	m_lotId = id;
	setFrameTitle();
}

void Control::setLot()
{
	if (m_newLotDialog->ShowModal() == wxID_OK) {
		if (m_newLotDialog->getRobotType().empty() == false) {
			m_robotType = m_newLotDialog->getRobotType();
		}

		if (m_robotType.empty() == true) {
			setAction(SetRobot);
		} else {
			setAction(isManualRobot() == true ? LotStart : Start);
		}
	}
}

void Control::setButtonSize()
{
	wxBitmap bitmap(200, 200);
	wxMemoryDC dc;
	dc.SelectObject(bitmap);
	for (std::map<ButtonLabel,std::string>::const_iterator pos =
	  m_buttonLabels.begin(); pos != m_buttonLabels.end(); ++pos) {
		std::vector<std::string>strings = getStrings(pos->second);
		wxCoord totalHeight = 0;
		for (std::vector<std::string>::const_iterator stringPos =
		  strings.begin(); stringPos != strings.end(); ++stringPos) {
			wxCoord w, h;
			dc.GetTextExtent(stringPos->c_str(), &w, &h);
			totalHeight += h;
			w += 2 * 4;
			if (w > m_buttonSize.GetWidth()) {
				m_buttonSize.SetWidth(w);
			}
		}
		totalHeight += 4;
		if (totalHeight > m_buttonSize.GetHeight()) {
			m_buttonSize.SetHeight(totalHeight);
		}
	}
	m_buttonSize.SetHeight(m_buttonSize.GetHeight() + 2);
}

void Control::setFrameTitle()
{
	std::string title;
	if (m_jobFile.empty() == false) {
		wxFileName fileName(m_jobFile.c_str());
		title += "[ ";//title += "[ Job: ";
		title += fileName.GetName().c_str();
		if (m_robotType.empty() == false) {
			title += " - Robot: ";
			title += m_robotType;

		}
		if (m_lotId.empty() == false) {
			title += " - Lot ID: ";
			title += m_lotId;
		}
		title += " ]";
	}

	Frame::getInstance()->setTitle(title);
}

wxBitmap Control::getButtonBitmap(ButtonLabel label)
{
	if (m_buttonBitmaps.find(label) == m_buttonBitmaps.end()) {
		// Emperical offset to get button text centered.  GetTextExtent()
		// in 2.8 does return the right sizes.
		const unsigned int offset = 4;
		wxBitmap bitmap(m_buttonSize.GetWidth() + offset,
		  m_buttonSize.GetHeight() + offset);
		wxMemoryDC dc;
		dc.SelectObject(bitmap);
		dc.SetPen(*wxBLACK_PEN);
		dc.SetBrush(*wxWHITE_BRUSH);
		dc.DrawRectangle(0, 0, m_buttonSize.GetWidth() + offset,
		  m_buttonSize.GetHeight() + offset);
		if (label == ButtonStart) {
			dc.SetTextForeground(*wxGREEN);
		}
		std::vector<std::string>strings = getStrings(m_buttonLabels[label]);
		if (strings.size() == 1) {
			wxCoord w, h;
			dc.GetTextExtent(strings.front().c_str(), &w, &h);
			dc.DrawText(strings.front().c_str(), (m_buttonSize.GetWidth()
			  - w) / 2, (m_buttonSize.GetHeight() - h) / 2);
		} else {
			wxCoord y = 4;
			for (std::vector<std::string>::const_iterator pos =
			  strings.begin(); pos != strings.end(); ++pos) {
				wxCoord w, h;
				dc.GetTextExtent(pos->c_str(), &w, &h);
				dc.DrawText(pos->c_str(), (m_buttonSize.GetWidth() - w)
				  / 2, y);
				y += h - 2;
			}
		}
		m_buttonBitmaps[label] = bitmap;
	}
	return m_buttonBitmaps[label];
}

std::vector<std::string>Control::getStrings(const std::string& label)
{
	std::vector<std::string>strings;
	std::string::size_type curPos = 0;
	std::string::size_type pos;
	while ((pos = label.find_first_of('\n', curPos)) != std::string::npos) {
		strings.push_back(label.substr(curPos, pos - curPos));
		curPos = pos + 1;
	}
	strings.push_back(label.substr(curPos));
	return strings;
}

void Control::setActionButton(ButtonLabel label)
{
	wxBitmap bitmap = getButtonBitmap(label);
	m_actionButton->SetBitmapDisabled(bitmap);
	m_actionButton->SetBitmapFocus(bitmap);
	m_actionButton->SetBitmapLabel(bitmap);
	m_actionButton->SetBitmapSelected(bitmap);
	m_actionLabel = label;
	switch (label) {
	  case ButtonConnect: {
		std::string tip("Connect to ");
		tip += CSC::DMD::PRODUCT_NAME + " test executive";
		m_actionButton->SetToolTip(tip.c_str());
		break; }
	  case ButtonLoad:
		m_actionButton->SetToolTip("Load test program");
		break;
	  case ButtonNewLot:
		Frame::getInstance()->enableLoad(!Helper::bForceClosing); // don't enable if we're in tpra mode
		m_actionButton->SetToolTip("Set lot parameters");
		break;
	  case ButtonSetRobot:
		m_actionButton->SetToolTip("Set robot type");
		break;
	  case ButtonStartLot:
		m_actionButton->SetToolTip("Generate manual lot start");
		break;
	  case ButtonStart:
		m_actionButton->SetToolTip("Start testing");
		break;
	  case ButtonPause:
		m_actionButton->SetToolTip("Pause testing at next EOT");
		break;
	  case ButtonResume:
		m_actionButton->SetToolTip("Resume testing");
		break;
	  case ButtonEndLot:
		m_actionButton->SetToolTip("Generate manual lot end");
		break;
	  case ButtonEndWafer:
		m_actionButton->SetToolTip("Generate manual wafer end");
		break;
	  default:
		break;
	}
}

void Control::setButtonState(unsigned int state)
{

	m_buttonState = state;

	if(m_type == TestExecUtl)
		m_resetButton->Show(true);

	if (m_GemControlMode == GemLocal) {
		//
		// NOTE: There is a bug in wxGTK where if the mouse is over the
		// button when inactived/activated it will not respond to the mouse.
		// The mouse must be moved off the button and then repositioned
		// over it again to click the button.
		//
		// This behavoir is annoying when using the manual (single step)
		// handler.  The action button (set to Resume) will not respond
		// and the user must move the mouse every time they want to test
		// the next part.
		//
		// A workaround is to replace the old button with a new button.
		//
		wxBitmapButton *button = new wxBitmapButton(this,
		  IdControlAction, m_actionButton->GetBitmapLabel());
		button->SetToolTip(m_actionButton->GetToolTip()->GetTip());
		m_buttonSizer->Replace(m_actionButton, button);
		m_actionButton->Destroy();
		m_actionButton = button;

		if (m_type == TestExecUtl ) {
		bool bIsShown = m_focusCalButton->IsShown();
		button = new wxBitmapButton(this,
									IdControlFocusCal, m_focusCalButton->GetBitmapLabel());
		button->SetToolTip(m_focusCalButton->GetToolTip()->GetTip());
		m_buttonSizer->Replace(m_focusCalButton, button);
		m_focusCalButton->Destroy();
		m_focusCalButton = button;
		m_focusCalButton->Show(bIsShown);
		}

		Layout();


		m_actionButton->Enable((state & ActionButton) == 0 ? false : true);

		bool datalogState = (state & DatalogButton) == 0 ? false : true;
		m_datalogButton->Enable(datalogState);
		Frame::getInstance()->SetDatalogState(datalogState);


		m_serialNumberButton->Enable((state & SerialNumberButton) == 0 ? false :
		  true);
		m_summaryButton->Enable((state & SummaryButton) == 0 ? false : true);
		m_setSitesButton->Enable((state & SetSitesButton) == 0 ? false : true);

		if (m_type == TestExecUtl ) {
			m_focusCalButton->Enable((state & FixtureCalButton) == 0 ? false : true);
		}

		m_stopButton->Enable((state & StopButton) == 0 ? false : true);

		m_resetButton->Enable((state & ResetButton) == 0 ? false : m_bResetButtonEnabled);

	} else {
		m_actionButton->Enable(false);
		m_datalogButton->Enable(false);
		m_serialNumberButton->Enable(false);
		m_summaryButton->Enable(false);
		m_setSitesButton->Enable(false);

		if (m_type == TestExecUtl ) {
			m_focusCalButton->Enable(false);
		}

		m_stopButton->Enable((state & StopButton) == 0 ? false : true);
		m_resetButton->Enable((state & ResetButton) == 0 ? false : m_bResetButtonEnabled);
	}
    if (isStopButtonEnabled())
    {
        KillWaitForStopNotificationThread();
    }
}

bool Control::getNewLotXmlPath(std::string& strPath) const
{
	TestExecType testType;
	TesterObjects::getProgram()->getTestExecType(testType);
	std::string strFileName = "NewLotUnison.xml";

	// Create file earch priority order...
	std::vector<std::string>paths;

	// First look in test directory
	wxFileName fileName(m_jobPath.c_str());
	wxFileName jobPath(fileName.GetPath().IsEmpty() == true ? "." :
	  fileName.GetPath(), strFileName);
	paths.push_back(jobPath.GetFullPath().c_str());
	wxString env;

	if (::wxGetEnv("UNISON_NEWLOT_CONFIG_FILE", &env) == true) {
		paths.push_back(env.c_str());
	}

	if (::wxGetEnv(Frame::s_PRJ_ENV, &env) == false) {
		Frame::getInstance()->fatalError(
		std::string("Environment variable ") + Frame::s_PRJ_ENV + " undefined.");
	}
	std::string sysPath = env.c_str();
	sysPath += "/sys/" + strFileName;
	paths.push_back(sysPath);

	std::string path;
	for (std::vector<std::string>::const_iterator pos = paths.begin();
	  pos != paths.end() && path.empty() == true; ++pos) {
		if (wxFile::Access(pos->c_str(), wxFile::read) == true) {
			path = *pos;
		}
	}
	if (path.empty() == true) {
        char szError[1024];
		Frame::getInstance()->fatalError(
		  "Unable to open New Lot configuration file: \n\n" +
		  sysPath + ": " + strerror_r(errno, szError, 1024));

		return false; // <- actually never is going to happen since fatalError() will call exit().
	}

	strPath = path;

	return true;
}


void Control::onAction(wxCommandEvent& event)
{
	if (m_actionLabel == ButtonLoad) {
		onLoadButton();
	} else if (m_actionLabel == ButtonNewLot) {
				std::string path;
		getNewLotXmlPath(path);
		wxASSERT(!path.empty());

		delete m_newLotDialog;
#ifdef LOG_EVXA
		fprintf(stderr, path.c_str());
#endif
		m_newLotDialog = new NewLotDialog(Frame::getInstance(),
										  NewLot::Entry::loadFile(path));

		EVXAStatus status = m_newLotDialog->GetStatus();
		if (status != EVXA::OK) {
			Helper::HandleErrorStatus(status, EVXA::codeString(status));
		}

		if (m_newLotDialog->ShowModal() == wxID_OK) {
			m_robotType = m_newLotDialog->getRobotType();

			if (m_robotType.empty() == true) {
				setAction(SetRobot);
			} else {
				setAction(isManualRobot() == true ? LotStart : Start);
				Frame::getInstance()->enableSetLot(true);
			}
		}

	} else if (m_actionLabel == ButtonSetRobot) {
		SetRobotDialog dialog(Frame::getInstance());
		EVXAStatus status = dialog.GetStatus();
		if (status != EVXA::OK) {
			Helper::HandleErrorStatus(status, TesterObjects::getProgram()->getStatusBuffer());
		}
		if (dialog.ShowModal() == wxID_OK) {
			m_robotType = dialog.getRobotType();

			setAction(isManualRobot() == true ? LotStart : Start);
		}
	} else if (m_actionLabel == ButtonStartLot) {
		Frame::getInstance()->enableSetLot(false);

		Frame::getInstance()->setIODisplaysWidth();

		if( isManualRobot()){

			ProgramControl *pProgram = TesterObjects::getProgram();
			pProgram->clearStatus();

			const char* lotId = pProgram->getLotInformation(EVX_LotLotID);//AA. SPR 148440
			EVXAStatus status = pProgram->getStatus();
			Helper::HandleErrorStatus(status, pProgram->getStatusBuffer() );

			status = pProgram->setStartOfLot(lotId);
			if ( status != EVXA::OK) {
				char err_msg[256];
				sprintf(err_msg, "ERROR in setStartOfLot:\t%s\n%s\n",
						EVXA::codeString(status),
						pProgram->getStatusBuffer());
	#ifdef LOG_EVXA

				fprintf(stderr, err_msg);
	#endif
				pProgram->clearStatus();
				if(status != EVXA::OK) {
				Helper::HandleErrorStatus(status, err_msg);
				}
			}
		}

		setAction(Start);

	} else if (m_actionLabel == ButtonStart) {

		Frame::getInstance()->enableSetLot(false);
		Frame::getInstance()->SelectResultTab();

		Frame::getInstance()->setIODisplaysWidth();

		if (TesterObjects::getProgram()->isProgramLoaded()) {
			std::string err_msg;
			EVXAStatus status = Helper::start(err_msg);

			if(status != EVXA::OK) {
			Helper::HandleErrorStatus(status, err_msg);
			}

		} else {
#ifdef LOG_EVXA
			fprintf(stderr,"Program not loaded\n");
#endif
			Frame::getInstance()->fatalError("Program not loaded\n");
		}

		setButtonState(0);

	} else if (m_actionLabel == ButtonPause) {

		setButtonState(0);

		std::string error;
		EVXAStatus status = Helper::pauseRun(error);

		if(status != EVXA::OK) {
		Helper::HandleErrorStatus(status, error);
		}

	} else if (m_actionLabel == ButtonResume) {

		Frame::getInstance()->setIODisplaysWidth();

		setButtonState(0);

		std::string error;
		EVXAStatus status = Helper::resumeRun(false, error);
		if(status != EVXA::OK) {
		Helper::HandleErrorStatus(status, error);
		}

	} else if (m_actionLabel == ButtonEndLot) {

		Frame::getInstance()->setIODisplaysWidth();

		setButtonState(0);
		wxBeginBusyCursor();

		if( isManualRobot()){
			TesterObjects::getProgram()->clearStatus();
			EVXAStatus status = TesterObjects::getProgram()->setEndOfLot();
			if ( status != EVXA::OK) {
				char err_msg[256];
				sprintf(err_msg, "ERROR in setEndOfLot:\t%s\n%s\n",
						EVXA::codeString(status), TesterObjects::getProgram()->getStatusBuffer());
	#ifdef LOG_EVXA
				fprintf(stderr, err_msg);
	#endif
				TesterObjects::getProgram()->clearStatus();
				if(status != EVXA::OK) {
					Helper::HandleErrorStatus(status, err_msg);
				}
			}
		}
	}  else if (m_actionLabel == ButtonEndWafer) {
		Frame::getInstance()->setIODisplaysWidth();

		if( isManualRobot()){
			TesterObjects::getProgram()->clearStatus();
			EVXAStatus status = TesterObjects::getProgram()->setEndOfWafer();
			if ( status != EVXA::OK) {
				char err_msg[256];
				sprintf(err_msg, "ERROR in setEndOfWafer:\t%s\n%s\n",
						EVXA::codeString(status), TesterObjects::getProgram()->getStatusBuffer());
	#ifdef LOG_EVXA
				fprintf(stderr, err_msg);
	#endif
				TesterObjects::getProgram()->clearStatus();
				if(status != EVXA::OK) {
					Helper::HandleErrorStatus(status, err_msg);
				}
			}
		}
	}

}

void Control::onDatalog(wxCommandEvent& event)
{
	if (m_type == TestExecUtl ) {
		wxMenu menu("");
		menu.AppendRadioItem(id_Datalog_On, "On");
		menu.AppendRadioItem(id_Datalog_Fails_Only, 	  "Fails Only");
		menu.AppendRadioItem(id_Datalog_Off,	"Off");
		menu.AppendSeparator();
		menu.Append(id_Datalog_Setup,    "Setup...");

		menu.Check(Frame::getInstance()->getDatalogCheckedId(), true);

		wxPoint pt = ScreenToClient(::wxGetMousePosition());
		PopupMenu(&menu, pt.x, pt.y);
	}
}


void Control::onSerialNumber(wxCommandEvent& event)
{
	unsigned int serialNumber = 0;

	ProgramControl* pProgram = TesterObjects::getProgram();
	const char* lotInfo = pProgram ->getLotInformation(EVX_LotNextSerial);

	EVXAStatus status = pProgram->getStatus();
	Helper::HandleErrorStatus(status, pProgram->getStatusBuffer() );

	if( lotInfo != NULL)
		sscanf(lotInfo, "%u", &serialNumber);

	serialNumber = ::CSC::GetULongFromUser("",
										   "Enter serial number of next device:", "Set Serial Number",
										   serialNumber, 1, std::numeric_limits<signed int>::max(),
										   Frame::getInstance());
	if (serialNumber != static_cast<unsigned int>(-1)) {

		char lotInfo[256];
		sprintf(lotInfo,"%u",serialNumber);

		status = pProgram->setLotInformation(EVX_LotNextSerial, lotInfo);
		Helper::HandleErrorStatus(status, pProgram->getStatusBuffer() );

	}
}

void Control::onSummary(wxCommandEvent& event)
{
	if (m_type == TestExecUtl ) {

		DlgSummarySetup dlgSummary(this);
		dlgSummary.ShowModal();
	}
}

void Control::onYields(wxCommandEvent& event)
{
	::wxGetApp().getYieldDisplay()->Show(true);
	::wxGetApp().getYieldDisplay()->update();
	::wxGetApp().getYieldDisplay()->Raise();
}

void Control::onHardBins(wxCommandEvent& event)
{
	::wxGetApp().getHardBinDisplay()->Show(true);
	::wxGetApp().getHardBinDisplay()->update();
	::wxGetApp().getHardBinDisplay()->Raise();
}

void Control::onSoftBins(wxCommandEvent& event)
{
	::wxGetApp().getSoftBinDisplay()->Show(true);
	::wxGetApp().getSoftBinDisplay()->update();
	::wxGetApp().getSoftBinDisplay()->Raise();
}


void Control::onRTS(wxCommandEvent& event)
{
	wxString env;

	::wxGetEnv(wxT(Frame::s_PRJ_ENV), &env);

	wxString command = env + "/bin/launch_rts -m online";

	if (m_rts == 0 || wxProcess::Exists(m_rts) == false) {
		m_rts = ::wxExecute(command);
	}
}


void Control::onSetSites(wxCommandEvent& event)
{
#if defined(_MSC_VER)
	bool hasPermission = true;
#else
	// Not sure if the Supervisor permissions is a good idea.  Comment out
	// until an final decision is made.  GPZ - 09/10/05
	bool hasPermission = /*SupervisorDialog::isDmdSup()*/true;
//  if (hasPermission == false) {
//  	SupervisorDialog dialog(Frame::getInstance());
//  	if (dialog.ShowModal() == wxID_OK) {
//  		hasPermission = true;
//  	}
//  }
#endif
	if (hasPermission) {

			SetSitesDialog sitesDialog(Frame::getInstance());
			EVXAStatus status = sitesDialog.GetStatus();
			if(status != EVXA::OK) {
				Helper::HandleErrorStatus(status,
										  TesterObjects::getProgram()->getStatusBuffer());
			}
			sitesDialog.ShowModal();

	}
}

// tasatrya, SPR159442
void* Control::WaitForStopNotificationThread(void* ptr)
{
    SNWaitObject::GetInstance().waitForNotification();
    return (void*)0;
}

bool Control::createWaitForStopNotificationThread()
{
    pthread_attr_t attr;
    if(pthread_attr_init(&attr) != 0)
    {
        return false;
    }
    if(pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE) != 0)
    {
        return false;
    }
    m_bWaitForStopNotification = true;
    void* iThreadReturn;
    ::pthread_create(&StopThread, &attr, WaitForStopNotificationThread, this);
    return true;
}

void Control::KillWaitForStopNotificationThread()
{
    if (!m_bWaitForStopNotification)
    {
        return;
    }
    void* iThreadReturn;
    pthread_join(StopThread, &iThreadReturn);
    m_bWaitForStopNotification = false;
}

void Control::onStop(wxCommandEvent& event)
{
	ProgramControl *program = TesterObjects::getProgram();

	if ( m_bLoadStarted ) {
		m_bLoadStarted = false;
		std::vector<EVX_PROGRAM_STATE> states1 = { EVX_PROGRAM_UNLOADED, MAX_EVX_PROGRAM_STATE};
		SNWaitObject::GetInstance().setupProgramNotification(states1);
		if ( program->abortLoad() != EVXA::OK ){
			char err[256];
			sprintf(err, "abortLoad : %s\n", program->getStatusBuffer() );
			Frame::getInstance()->fatalError(err);
		}
        createWaitForStopNotificationThread();
		Control::getInstance()->setAction(Control::LoadAborted);

		return;
	}

	std::string error;
	EVXAStatus status;


	if (m_paused == true) {

		status = Helper::resumeRun(true, error);

	} else {

		status = Helper::requestStop(error);
	}


	Helper::HandleErrorStatus(status, error);

	m_stopButton->Enable(false);

}

void Control::enableResetButton(bool enable)
{
	m_resetButton->Enable(m_bResetButtonEnabled && enable);
}

bool Control::isStopButtonEnabled()
{
	return m_stopButton->IsEnabled();
}

void Control::enableStopButton(bool enable)
{
	m_stopButton->Enable(enable);
    if (enable)
    {
        KillWaitForStopNotificationThread();
    }
}

void Control::enableWaferMapButton(bool enable)
{
	m_waferMapButton->Enable(enable);
}

void Control::onReset(wxCommandEvent& event)
{	
	ProgramControl *pProgram = TesterObjects::getProgram();
	if (pProgram->isProgramLoaded()) {

		EVXAStatus status = pProgram->halt((char *) "User requested a program reset from oicu");

		std::string error = pProgram->getStatusBuffer();
		Helper::HandleErrorStatus(status, error);

		m_resetButton->Enable(false);
	}
}

void Control::onFocusCal(wxCommandEvent& event)
{
	while ((m_buttonState& FixtureCalButton)==0);

	int answer = wxMessageBox("Are you sure you want to perform Focus Cal?",
							   "Focus Cal confirmation", wxYES | wxNO, this);
	if (answer != wxYES)
		return;

	ProgramControl *program = TesterObjects::getProgram();

	if(EVXA::OK != program->recalibrateTester()) {
		std::string error("Focus Cal Error.\n");
		error += program->getStatusBuffer();

		Frame::getInstance()->fatalError(error);
	}

	setButtonState(0);
	m_yieldsButton->Enable(false);
	m_hardBinsButton->Enable(false);
	m_softBinsButton->Enable(false);

	Helper::m_eResetType = Helper::ForFocusCal;
	m_resetButton->Enable(m_bResetButtonEnabled);
}

void Control::onFixtureCal(wxCommandEvent& event)
{
	while ((m_buttonState& FixtureCalButton)==0);

	// Always ask the user to confirm the fixture cal run when running manually
	int answer = wxMessageBox("Fixture Cal is about to run. Remove all devices from the sockets.", "Fixture Cal Warning Message", wxOK | wxCANCEL, this);
	if (answer == wxOK) {
		ProgramControl *program = TesterObjects::getProgram();

		if (EVXA::OK != program->recalibrateTester())
		{
			std::string error("Fixture Cal Error.\n");
			error += program->getStatusBuffer();

			Frame::getInstance()->fatalError(error);
		}
		m_fixcalbuttonState=m_buttonState;
		setButtonState(0);
		m_yieldsButton->Enable(false);
		m_hardBinsButton->Enable(false);
		m_softBinsButton->Enable(false);
  }
}


void Control::onLoadStartTimer(wxTimerEvent& event)
{

	::wxEndBusyCursor();
	std::string error("Timeout waiting for load start event.\n");
	error += CSC::DMD::PRODUCT_NAME + " test executive in unknown state.\n";
	error += "Restart OIC.";
	Frame::getInstance()->fatalError(error);
}


void Control::onConnectFailed(wxCommandEvent& event)
{
	::wxEndBusyCursor();

	Frame::getInstance()->fatalError(Helper::connectError);

}
void Control::onConnect(wxCommandEvent& event)
{
	//tester is ready
	//connected to tester, now continue load
	::wxEndBusyCursor();

	LoadProgram();
}

void Control::LoadProgram()
{
        if(Helper::type == TestExecUtl)
	{
             if (Helper::m_TesterExist)
	     {
                unsigned int i = 13;
     		while(i)
     		{
         		i = sleep(i);
     		}

       	    }

	}

	m_bLoadAfterUnload = false;

	//check if there is loaded program
	ProgramControl *pProgram = TesterObjects::getProgram();
	if ( pProgram->isProgramLoaded() ) {

		std::string prog_name;
		if ( Helper::getLoadedProgram(prog_name) != EVXA::OK)
			Frame::getInstance()->fatalError(TesterObjects::getProgram()->getStatusBuffer());

		const char* pLoadedProgName = prog_name.c_str();

		wxString strLoadFileName = m_loadFileName.GetFullPath();
		char* pNewProgName = (char*)(strLoadFileName.c_str());

		if( ::strcasecmp ( pLoadedProgName, pNewProgName) != 0 ){

			char mess[1024];
			sprintf(mess, "There is already loaded another program:\n %s. \n"
									  "Do you want to load new one anyway \n %s ?",
					pLoadedProgName, pNewProgName );

			if(wxYES == ::wxMessageBox(mess, "Warning", wxYES_NO, this )){

				::wxSafeYield();
				m_bLoadAfterUnload = true;
				EVXAStatus status = Helper::Unload();

				if(status != EVXA::OK) {
					char err_msg[256];
					sprintf(err_msg, "Error unloading program:\t%s\n%s\n",
					EVXA::codeString(status), pProgram->getStatusBuffer());
#ifdef LOG_EVXA
					fprintf(stderr, err_msg);
#endif
					pProgram->clearStatus();
					Frame::getInstance()->fatalError(err_msg);
					return;
				}

				return;//continue to load, when unloaded notification will come
			}
		}

		TesterObjects::getInstance()->m_pStateNotif->handleEndLoadTestProg(EVX_PROGRAM_LOADED,
																		   "loaded already from another tool\n");
	}
	else{
		LoadAfterUnload();
	}
}


void Control::LoadAfterUnload()
{
    if(Helper::type == TestExecUtl) 
    {
	    if (Helper::m_TesterExist)
	    {
	        sleep(13);        
	    }
    }
    
	wxString strLoadFileName = m_loadFileName.GetFullPath();
	const char* programName = strLoadFileName.c_str();

#if !defined(_MSC_VER)
		if (m_loadFileName.GetPath().IsEmpty() == true || m_loadFileName.GetPath() == '.') {

			EVXAStatus status = TesterObjects::getProgram()->setCwd(::wxGetCwd().c_str());
			if( Helper::HandleCwdStatus(status) == false)
				return;

		} else {

			EVXAStatus status = TesterObjects::getProgram()->setCwd(m_loadFileName.GetPath().c_str());
			if( Helper::HandleCwdStatus(status) == false)
				return;
		}

#endif
		setJobFile(m_loadFileName.GetFullPath().c_str());

		TesterObjects* pTObj = TesterObjects::getInstance();
		ProgramControl *pProgram = pTObj->m_pProgram;
		pTObj->m_pStateNotif->SetLoaded(false);

#ifdef LOG_EVXA
			fprintf(stderr, "pProgram->load(...\n");
#endif

		if (pProgram->load(programName, EVXA::NO_WAIT,
						   EVXA::NO_DISPLAY, const_cast<const char**>(Helper::unknown_args)) != EVXA::OK) {

			char err_msg[256];
			sprintf(err_msg, "Error loading program:\t%s\n%s\n",
					EVXA::codeString(pProgram->getStatus()),pProgram->getStatusBuffer());
#ifdef LOG_EVXA
			fprintf(stderr, err_msg);
#endif

			Frame::getInstance()->fatalError(err_msg);
			return;
		}

#ifdef LOG_EVXA
			fprintf(stderr, "End of call pProgram->load(...\n");
#endif
		::wxBeginBusyCursor();

		m_loadStartTimer.Start(300000, wxTIMER_ONE_SHOT);
		setButtonState(0);

}

void Control::onDisconnect(wxCommandEvent& event)
{
	if (m_initError.empty() == false) {
		wxString errorMessage("Test Executive Initialization Failed:\n\n");
		errorMessage += m_initError.c_str();
		::wxMessageBox(errorMessage, errorString, wxICON_ERROR|wxOK,
		  Frame::getInstance());
		m_initError.clear();
		::wxEndBusyCursor();
	} else {
		::wxMessageBox("Test executive exited", errorString,
		  wxICON_ERROR|wxOK, Frame::getInstance());
		::wxEndBusyCursor();
	}

	setAction(Load);

}
void Control::onLoadFailed(wxCommandEvent& event)
{
	setAction(LoadFailed);
	wxString errorMessage("Load Failed:\n\n");
	errorMessage += m_loadError.c_str();
	::wxMessageBox(errorMessage, errorString, wxICON_ERROR|wxOK,
	  Frame::getInstance());
	m_loadError.clear();
}

void Control::onEndOfLoad(wxCommandEvent& event)
{
	Control::getInstance()->setLoadCompleted();
	Control::getInstance()->setAction(Control::NewLot);
	Frame::getInstance()->update_progress_bar("", "0;");
}

void Control::onResizeLoadVars(wxCommandEvent& event)
{
	Control::getInstance()->setLoadCompleted();
	Frame::getInstance()->showError("Number of sites went up after program load. Loaded adapterboard must have the max number of sites of any dynamic chosen adapterboard. Current OICU end of test data is lost.\nFix program to prevent.");
}

void Control::onEndOfUnload(wxCommandEvent& event)
{
	setJobFile("");

	if(m_bDisconnectAfterUnload) {
		//disconnect and connect to appropriate type of test exec.
		Helper::disconnect();
		connectAfterDisconnect();
		return;
	}

	if( m_bLoadAfterUnload ){
		LoadAfterUnload();
		m_bLoadAfterUnload = false;
		return;
	}

	setAction(Unloaded);
}

void Control::onRunFailed(wxCommandEvent& event)
{
	setAction(RunFailed);
	wxString errorMessage("Run Failed:\n\n");
	errorMessage += m_runError.c_str();
	::wxMessageBox(errorMessage, errorString, wxICON_ERROR|wxOK,
	  Frame::getInstance());
	m_runError.clear();
}

void Control::onSystemAlarm(wxCommandEvent& event)
{
	onClearAlarm(event);
	m_yieldAlarmDialog = new YieldAlarmDialog(Frame::getInstance(),
	  YieldAlarmDialog::SystemAlarm, event.GetString());
	m_yieldAlarmDialog->Show(true);
}

void Control::onEquipmentAlarm(wxCommandEvent& event)
{
	onClearAlarm(event);
	m_yieldAlarmDialog = new YieldAlarmDialog(Frame::getInstance(),
	  YieldAlarmDialog::EquipmentAlarm, event.GetString());
	m_yieldAlarmDialog->Show(true);
}

void Control::onClearAlarm(wxCommandEvent& event)
{
	if (m_yieldAlarmDialog != 0) {
		m_yieldAlarmDialog->Show(false);
		m_yieldAlarmDialog->Destroy();
		m_yieldAlarmDialog = 0;
	}
}

void Control::onLoadComplete(wxCommandEvent& event)
{
}

void Control::onWaferMap(wxCommandEvent& event)
{
	ProgramControl* program = TesterObjects::getProgram();
	Window WindowID = (Window)(wxTheApp->GetTopWindow()->GetId());

	program->setWindowId((signed int)WindowID);
	program->startTool(EVX_wafer);
}

void Control::HandleConnectErrorStatus(EVXAStatus status, const std::string& error)
{
	if ( status == EVXA::DMD_RI_CONNECTION_REFUSED) {

		::wxEndBusyCursor();
		::wxMessageBox(error.c_str(), errorString,
					   wxICON_ERROR|wxOK, Frame::getInstance());

		Frame::getInstance()->setToolStatus(Frame::NotConnected);
		setButtonState(ActionButton);
	} else if (status == EVXA::DMD_RI_FORK_ERROR) {
		::wxEndBusyCursor();
		std::string error("Connection refused on host: ");
		error += m_hostName;
		Frame::getInstance()->fatalError(error);
	} else {
		::wxEndBusyCursor();
		Frame::getInstance()->fatalError(error);
	}

}

wxSize Control::getMinSize()
{
	return !m_stopButton ? GetBestSize() :
		wxSize(GetBestSize().GetWidth() + m_stopButton->GetSize().GetWidth(),
			   GetBestSize().GetHeight() + m_stopButton->GetSize().GetHeight() * 3);
}

