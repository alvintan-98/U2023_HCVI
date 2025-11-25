#include <boost/filesystem/operations.hpp>
#include <boost/system/error_code.hpp>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/time.h>
#include <unistd.h>
#include <pwd.h>

#include "CSCOICHelper.h"
#include "CSCOICTesterObjects.h"
#include "CSCOICControl.h"
#include "CSCOICApp.h"
#include "CSCOICFrame.h"
#include "CSCOICUtils.h"
#include "wx/thread.h"
#include "CSCOICSiteInformation.h"
#include "CSCOICSiteStatus.h"
#include "CSCOICIO.h"
#include <string>
#include <sstream>
#include <sys/stat.h>
#include "boost/regex.hpp"
#include <boost/filesystem.hpp>
#include <iomanip>

//#include "CSCOICRemoteInterface.h"
#include "CSCMessageTypes.h"

#include "CSCOICErrorPanel.h"

#if 0
#define OICU_SN_ALL
#else
//#define OICU_BasicStateNotification
//#define OICU_SN_programChange
//#define OICU_SN_testerReady
//#define OICU_SN_testerDisconnect
//#define OICU_SN_evtcDisconnected
//#define OICU_SN_evtcConnected
//#define OICU_SN_testerStateChange
//#define OICU_SN_programRunDone
//#define OICU_SN_selectedSitesChange
//#define OICU_SN_loadedSitesChange
//#define OICU_SN_selectedSitesChangeWithModule
//#define OICU_SN_loadedSitesChangeWithModule
//#define OICU_SN_testerMessage
//#define OICU_SN_alarmChange
//#define OICU_SN_lotChange
#endif

#if 0
#define OICU_EN_ALL
#else
//#define OICU_BasicEvxioStreamClient
//#define OICU_EvxioMessage
//#define OICU_EvxioMessageWithType
//#define OICU_EvxioMessageWithTypeAndModule
#endif


using namespace CSC;
using namespace CSC::OIC;

namespace bfs = boost::filesystem;

//////////////////////////////////////////////////////////////////////
//
//
//
//////////////////////////////////////////////////////////////////////

BasicStateNotification::BasicStateNotification(const TestheadConnection &thc):
StateNotification(thc)
{
#if defined(OICU_SN_ALL) || defined(OICU_BasicStateNotification)
    std::cerr << "OICU_BasicStateNotification::BasicStateNotification" <<std::endl;
#endif

	m_bProgramReady = true;

	m_bLoaded = false;
	m_bAfterEOT = false;
	m_bTesterBusy = false;
	Helper::m_runStatus = Helper::RunCompleted;
	Helper::m_RobStartCount = 0;
	m_bProgUnloading = false;
}

enum State {
	program_not_loaded,
	program_loaded,
	program_running,
	tester_paused,
	tester_idle
};


void BasicStateNotification::handleTesterReady()
{
#ifdef LOG_EVXA
	fprintf(stderr, "handling Tester Ready\n");
#endif
    lockGui();
	Control::getInstance()->UpdateControls(false);
    Control::getInstance()->setButtonState(0);

	Frame::getInstance()->enableLoad(false);
	Frame::getInstance()->enableView(false);
    unlockGui();

	State st = program_not_loaded;

	ProgramControl* pProgram = TesterObjects::getProgram();

	if ( !m_bLoaded) {
		st = program_not_loaded;
		Helper::Init();

	} else {
		if (pProgram->isProgramRunning()) {
			st = program_running;
		} else
			if (pProgram->isTesterPaused()) {
			st = tester_paused;
		} else {
			st = tester_idle;
		}
	}

	if (st == program_running || st == tester_paused ||  st == tester_idle) {
		lockGui();
		Control::getInstance()->setGemControlMode(pProgram->getGemControlMode());

		std::string prog_name;
		if ( Helper::getLoadedProgram(prog_name) != EVXA::OK)
			Frame::getInstance()->fatalError(TesterObjects::getProgram()->getStatusBuffer());

		Control::getInstance()->setJobFile(prog_name);

		Control::getInstance()->setLoadCompleted();

		if (st == tester_idle) {
			Frame::getInstance()->setToolStatus(Frame::Loaded);
			Control::getInstance()->setAction(Control::NewLot);
		} else if (st == program_running) {
			Frame::getInstance()->enableSetLot(false);
			Frame::getInstance()->setToolStatus(Frame::Running);
			Control::getInstance()->setAction(Control::Running);
		} else if (st == tester_paused) {
			Frame::getInstance()->enableSetLot(false);
			Frame::getInstance()->setToolStatus(Frame::Paused);
			Control::getInstance()->setAction(Control::Paused);
		}
		unlockGui();
	}

}

void BasicStateNotification::testerReady(void)
{
#if defined(OICU_SN_ALL) || defined(OICU_SN_testerReady)
    std::cerr << "OICU_SN_testerReady: testerReady" <<std::endl;
#endif

#ifdef LOG_EVXA
	fprintf(stderr, "HANDLER: Tester ready for use\n");
#endif

	if( Helper::isTesterReadyHandled())
		return;

	Helper::bTesterReady = true;
	handleTesterReady();

}


void BasicStateNotification::testerStateChange(const EVX_TESTER_STATE tester_state)
{
	if (tester_state == EVX_TESTER_PAUSED) {
#ifdef LOG_EVXA
		fprintf(stderr, "EVX_TESTER_PAUSED : Tester paused\n");
#endif
			Helper::handleRunPaused();

	} else if (tester_state == EVX_TESTER_RESUMED) {
#ifdef LOG_EVXA
		fprintf(stderr, "EVX_TESTER_RESUMED:Tester resumed\n");
#endif
			Helper::handleRunResumed();

	} else {
#ifdef LOG_EVXA
		fprintf(stderr, "Tester state unknown\n");
#endif
	}

}

void BasicStateNotification::evtcDisconnected(void)
{
#ifdef LOG_EVXA
	fprintf(stdout, ">>>>>>>>>>>>>>>>>>EVTC DISCONNECTED<<<<<<<<<<<<<<<<<<<<<<<<\n");
	fprintf(stderr, ">>>>>>>>>>>>>>>>>>EVTC DISCONNECTED<<<<<<<<<<<<<<<<<<<<<<<<\n");
#endif
}

void BasicStateNotification::evtcConnected(void)
{
#ifdef LOG_EVXA
	fprintf(stderr, ">>>>>>>>>>>>>>>>>>EVTC CONNECTED<<<<<<<<<<<<<<<<<<<<<<<<\n");
#endif
}

//----------------------------------------------------------------------------
// handleUnloadTestProg is called when the test program has started to be
// unloaded.
// EVX_PROGRAM_UNLOADING
void BasicStateNotification::handleUnloadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg)
{
	if(Helper::m_bFrameClosing)
		return;

	if(m_bProgUnloading)
		return;

	m_bProgUnloading = true;

#ifdef LOG_EVXA
	fprintf(stderr, "Unloading Test Prog: %s\nState: %d\n", text_msg, state);
#endif

lockGui();
	::wxBeginBusyCursor();
	Control::getInstance()->setButtonState(0);
	Frame::getInstance()->setToolStatus(Frame::Unloading);
	SiteStatus::getInstance()->Clean();
	Control::getInstance()->DisableBinButtons();
unlockGui();

}


//----------------------------------------------------------------------------
// handleEndUnloadTestProg is called when the test program hs completed unloading.
// EVX_PROGRAM_UNLOADED
void BasicStateNotification::handleEndUnloadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg)
{
	if(Helper::m_bFrameClosing)
		return;

	m_bProgUnloading = false;

#ifdef LOG_EVXA
	fprintf(stderr, "End Unload Test Prog: %s\nState: %d\n", text_msg, state);
#endif

lockGui();
	Frame::getInstance()->setToolStatus(Frame::Unloaded);
	::wxEndBusyCursor();
unlockGui();

	wxCommandEvent e(EVT_UNLOADEND, wxID_ANY);
	Control::getInstance()->GetEventHandler()->AddPendingEvent(e);

	/*if(Helper::m_bFrameClosing) {
		wxCommandEvent e(EVT_UNLOAD_END, wxID_ANY);
		Frame::getInstance()->GetEventHandler()->AddPendingEvent(e);
	}*/

}


//----------------------------------------------------------------------------
// handleLoadTestProg gets called when the test program has started to load.
void BasicStateNotification::handleLoadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg)
{
#ifdef LOG_EVXA
	fprintf(stderr, "Loading %s...\nState: %d\n", text_msg, state);
#endif

	m_bLoaded = false;

	lockGui();
	::wxBeginBusyCursor();
	Control::getInstance()->setButtonState(0);
	Frame::getInstance()->setToolStatus(Frame::Loading);
	Control::getInstance()->setLoadStarted();
	unlockGui();

}

//----------------------------------------------------------------------------
// handleEndLoadTestProg is called when the test program has completed loading
// and the OnLoadFlow has executed.
void BasicStateNotification::handleEndLoadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg)
{
#ifdef LOG_EVXA
	fprintf(stderr, "End Load Test Prog: %s\nState: %d\n", text_msg, state);
#endif

	if (!m_bLoaded) {
		m_bLoaded = true;

		wxCommandEvent e(EVT_LOADEND, wxID_ANY);
		Control::getInstance()->GetEventHandler()->AddPendingEvent(e);
	}

lockGui();
	::wxEndBusyCursor();
unlockGui();

}


// handleLoadFailedTestProg gets called when the test program has failed to load.
void BasicStateNotification::handleLoadFailedTestProg(const EVX_PROGRAM_STATE state, const char *text_msg)
{
	char msg[256];
	sprintf(msg, "Failed to load %s \nState: %d\n", text_msg, state);
#ifdef LOG_EVXA
	fprintf(stderr, msg);
#endif
	lockGui();
	Control::getInstance()->setLoadError(msg);
	unlockGui();
	wxCommandEvent e(EVT_LOADFAILED, wxID_ANY);
	Control::getInstance()->GetEventHandler()->AddPendingEvent(e);
}

//----------------------------------------------------------------------------
// handleStartTest is called when the test program has started execution.
// EVX_PROGRAM_START
void BasicStateNotification::handleStartTest(const EVX_PROGRAM_STATE state, const char *text_msg)
{
	if(!Control::getInstance()->isManualRobot() && (Helper::type == TestExecUtl)){
		Helper::m_RobStartCount++;
	}

	bool bHandleStart = false;

	if (Helper::type == TestExecUtl) {
		if (Control::getInstance()->isManualRobot()) {
			bHandleStart = true;
		} else if (Helper::m_RobStartCount == 1) {
			bHandleStart = true;
		}
	}

	if(bHandleStart) {

		wxCommandEvent e(EVT_STARTTIMER, wxID_ANY);
		SiteStatus::getInstance()->GetEventHandler()->AddPendingEvent(e);// start timer

	#ifdef LOG_EVXA
		fprintf(stderr, "Start Test: %s\nState: %d\n", text_msg, state);
	#endif

		m_bProgramReady = false;
		m_bAfterEOT = false;
		lockGui();
		Frame::getInstance()->enableSetLot(false);
		Control::getInstance()->setAction(Control::Running);
		unlockGui();

		Helper::m_runStatus = Helper::RunStarted;
	}

	if(Helper::type == TestExecUtl){
		std::vector<unsigned int> siteNumbers;
		m_siteStatusCache.getSelectedSites(siteNumbers);

		sitesReady(siteNumbers.size(), &siteNumbers[0]);

		std::vector<unsigned int>::const_iterator it;

		for ( it = siteNumbers.begin(); it != siteNumbers.end(); ++it) {
			deviceStart(*it);
		}
	}

}

//----------------------------------------------------------------------------
// handleReset is called when the test program starts reset.
// EVX_PROGRAM_RESET
void BasicStateNotification::handleReset(const EVX_PROGRAM_STATE state, const char *text_msg)
{
}


//----------------------------------------------------------------------------
// handleEndOfReset is called when the test program completes reset.
// EVX_PROGRAM_RESET_DONE
void BasicStateNotification::handleEndOfReset(const EVX_PROGRAM_STATE state, const char *text_msg)
{
	switch (Helper::m_eResetType) {
	case Helper::FromExternal:
		{
			// The program reset had been initiated from elsewhere than pressing "Stop" button

//			// At this moment we already have handleEndOfTest() called once. 
//			// So, drop m_bAfterEOT to false after this dummy call to 'handleEndOfTest()'
//			handleEndOfTest(0, NULL, NULL, NULL, NULL, NULL);
//			m_bAfterEOT = false;  

			// Does the same as above commented lines stripped from unnecessary updates.
			lockGui();
			Frame::getInstance()->setToolStatus(Frame::Running);
			unlockGui();
		}
		break;
	case Helper::FromStop:
		{
			// The program reset had been initiated by pressing "Stop" button
			Helper::m_eResetType = Helper::FromExternal;
			Helper::handleEndOfStop();
		}
		break;
	case Helper::ForFocusCal:
		{
			// The program reset had been initiated by pressing "Reset" button
			// after FocusCal
			lockGui();
			Control::getInstance()->FixtureCalCompleted();
			unlockGui();
		}
		break;
	default:
		wxASSERT(false);
		break;
	}
}


//----------------------------------------------------------------------------
// handleChangeState is called for specific state changes such as pattern resolving.
// see evxa_core_state_notification.cxx for specif states that call this function.
// EVX_PROGRAM_READY:
// EVX_PROGRAM_RUNNING:
void BasicStateNotification::handleChangeState(const EVX_PROGRAM_STATE state, const char *text_msg)
{
#ifdef LOG_EVXA
	fprintf(stderr, "Change State: %s\nState: %d\n", text_msg, state);
#endif

	if ((state == EVX_PROGRAM_READY)  ) {

		if((Helper::type == TestExecUtl) && Helper::m_RobStartCount >= 1 )
			return;

		m_bProgramReady = true;

		if (m_bAfterEOT) {
			lockGui();
			Control::getInstance()->setAction(Control::Paused);
			unlockGui();
			m_bAfterEOT = false;
			Helper::m_runStatus = Helper::RunPaused;
		}
	}
}


// handleProgWaferStartEnd is called for program wafer start/end notification handling
// If oicu receives the EVX_PROGRAM_WAFER_START programChange StateNotification then the 
// EndLot button transforms to the EndWafer button
// and when pressed issues a TesterObjects::getProgram()->setEndOfWafer();
// After that when oicu receives the EVX_PROGRAM_WAFER_END programChange StateNotification 
// then the EndWafer button transforms to the EndLot button 
// and when pressed issues a TesterObjects::getProgram()->setEndOfLot(); 
void BasicStateNotification::handleProgWaferStartEnd(const EVX_PROGRAM_STATE state, const char *text_msg)
{
#ifdef LOG_EVXA
	fprintf(stderr, "Change State: %s\nState: %d\n", text_msg, state);
#endif

	if (!Control::getInstance()->isManualRobot())
		return;

	if (state == EVX_PROGRAM_WAFER_START) {
		Helper::m_waferStatus = Helper::WaferStart;
	}
	else if (state == EVX_PROGRAM_WAFER_END) {
		Helper::m_waferStatus = Helper::WaferEnd;

        lockGui();
        Control::getInstance()->setAction(Control::EndWafer);
        unlockGui();
	}		
}


void BasicStateNotification::programChange(const EVX_PROGRAM_STATE state, const char *text_msg)
{
#if defined(OICU_SN_ALL) || defined(OICU_SN_programChange)
    std::cerr << "OICU_SN_programChange: programChange: " << state << " " << text_msg <<std::endl;
#endif

//	time_t rawtime;
//	time ( &rawtime );
//	fprintf(stderr, "%s,%d %s: %s\n",ctime (&rawtime), state, getProgramStateName(state), text_msg);

	switch (state) {

	case EVX_PROGRAM_LOADING:
		{
#ifdef LOG_EVXA
			fprintf(stderr, "EVX_PROGRAM_LOADING \n");
#endif
			handleLoadTestProg(state, text_msg);
			m_bTesterBusy = true;
		}
		break;

	case EVX_PROGRAM_LOADED:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_LOADED \n");
#endif
			handleEndLoadTestProg(state, text_msg);
			m_bTesterBusy = false;
		}
		break;

	case EVX_PROGRAM_LOAD_FAILED:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_LOAD_FAILED \n");
#endif
			handleLoadFailedTestProg(state, text_msg);
			m_bTesterBusy = false;
		}
		break;

	case EVX_PROGRAM_SAVING:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_SAVING \n");
#endif
		}
		break;

	case EVX_PROGRAM_SAVED:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_SAVED \n");
#endif
		}
		break;

	case EVX_PROGRAM_UNLOADING:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_UNLOADING \n");
#endif
			handleUnloadTestProg(state, text_msg);
			m_bTesterBusy = true;
		}
		break;

	case EVX_PROGRAM_UNLOADED:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_UNLOADED \n");
#endif
			handleEndUnloadTestProg(state, text_msg);
			m_bTesterBusy = false;
		}
		break;

	case EVX_PROGRAM_START:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_START \n");
#endif
			handleStartTest(state, text_msg);
			m_bTesterBusy = true;
		}
		break;

	case EVX_PROGRAM_RESET:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_RESET \n");
#endif
			handleReset(state, text_msg);
			m_bTesterBusy = true;
		}
		break;

	case DMD_PROGRAM_RUN_STOPPING:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"DMD_PROGRAM_RUN_STOPPING \n");
#endif
			m_bTesterBusy = true;
		}
		break;
	case EVX_PROGRAM_RESET_DONE:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_RESET_DONE \n");
#endif
			handleEndOfReset(state, text_msg);
			m_bTesterBusy = false;
			m_bProgramReady = true;//??
		}
		break;
	case DMD_PROGRAM_RUN_STOPPED:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_RUN_STOPPED \n");
#endif
			Helper::handleEndOfStop();
			m_bTesterBusy = false;
			m_bProgramReady = true;//??
		}
		break;
	case EVX_PROGRAM_PATLOADING:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_PATLOADING \n");
#endif
		}
		break;
	case EVX_PROGRAM_CALFILE_LOAD: {
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_CALFILE_LOAD \n");
#endif
		}
		break;
	case EVX_PROGRAM_RESOLVING:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_RESOLVING \n");
#endif
		}
		break;
	case EVX_PROGRAM_READY:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_READY \n");
#endif

			handleChangeState(state, text_msg);
			m_bTesterBusy = false;
		}
		break;
	case EVX_PROGRAM_RUNNING:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_RUNNING \n");
#endif

			handleChangeState(state, text_msg);
			m_bTesterBusy = true;
		}
		break;
#ifdef UNUSED_CADENCE
	case EVX_PROGRAM_CAD:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_CAD \n");
#endif
		}
		break;
#endif // UNUSED_CADENCE
	case EVX_PROGRAM_UTL:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_UTL \n");
#endif
		}
		break;
	case EVX_PROGRAM_NONE:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_NONE \n");
#endif
		}
		break;

	case EVX_USER_DEFINED:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_USER_DEFINED \n");
#endif
		}
		break;

	case EVX_ENVISION_DLOG_CHANGE:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_ENVISION_DLOG_CHANGE \n");
#endif
			lockGui();
			Frame::getInstance()->UpdateDatalogState();
			unlockGui();

		}
		break;

	case EVX_PROGRAM_LOAD_CONT:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_LOAD_CONT \n");
#endif
			lockGui();
			Frame::getInstance()->update_progress_bar("Load", text_msg);
			unlockGui();
		}
		break;

	case EVX_PROGRAM_ON_DEMAND_CONT:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_ON_DEMAND_CONT \n");
#endif
		}
		break;

	case EVX_PROGRAM_ON_LOAD_CONT:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_ON_LOAD_CONT \n");
#endif
		}
		break;

	case EVX_PROGRAM_SAVE_CONT:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_SAVE_CONT \n");
#endif
		}
		break;

	case EVX_PROGRAM_OVERLAY_CONT:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_OVERLAY_CONT \n");
#endif
		}
		break;

	case EVX_PROGRAM_CALIBRATING_DONE:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_CALIBRATING_DONE \n");
#endif
			lockGui();
			Control::getInstance()->FixtureCalCompleted();
			unlockGui();
		}
		break;
	case EVX_PROGRAM_WAFER_START:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_WAFER_START \n");
#endif
			handleProgWaferStartEnd(state, text_msg);
		}
		break;
	case EVX_PROGRAM_WAFER_END:
		{
#ifdef LOG_EVXA
			fprintf(stderr,"EVX_PROGRAM_WAFER_END \n");
#endif
			handleProgWaferStartEnd(state, text_msg);
		}
		break;
	default:
		break;
	}  // end switch

	// tell the main thread we got the notification.
	SNWaitObject::GetInstance().sendNotificationComplete(EVX_PROGRAM_CHANGE, state);

}


//----------------------------------------------------------------------------
// handleEndOfTest is called when the test program completes execution.
// The bin results are available from this entry point.
void BasicStateNotification::handleEndOfTest(const int array_size,int site[],int serial[],int swbin[],int hwbin[],int pass[])
{
	EOT_Unison(array_size, site, swbin, hwbin, pass);

	m_bAfterEOT = true;

}


void BasicStateNotification::UpdateThCount()
{
	unsigned int testheadCount = Helper::getTestheadCount();
	if (m_sitesCountOnEOT.size() != testheadCount ) {
		m_sitesCountOnEOT.clear();
		m_sitesCountOnEOT.insert(m_sitesCountOnEOT.begin(), testheadCount, 0 );//AA.
	}
}


void BasicStateNotification::EOT_Unison(const int array_size,int site[],int swbin[],int hwbin[],int pass[])
{
	lockGui();

	for (int ii = 0; ii < array_size; ii++) {

		unsigned int siteNumber = ii;

		if (site[ii] == 1) { //valid site

			bool bPass = pass[ii];
			unsigned int uiHardBinNumber = hwbin[ii];
			unsigned int uiSoftBinNumber = swbin[ii];

			SiteInformation::getInstance()->update(siteNumber,bPass, uiHardBinNumber,uiSoftBinNumber);

			SiteStatus::getInstance()->setStatus(siteNumber, bPass ? Datalog::Pass: Datalog::Fail);

		}
	}

	::wxGetApp().getYieldDisplay()->update();
	::wxGetApp().getHardBinDisplay()->update();
	::wxGetApp().getSoftBinDisplay()->update();

	Frame::getInstance()->setDeviceStatus();
	unlockGui();
}

void BasicStateNotification::programRunDone(const int array_size,int site[],
											int serial[],int swbin[],
											int hwbin[],int pass[],
											LWORD)
{
#ifdef LOG_EVXA
	fprintf(stderr,"EOT = programRunDone, array_size=%d \n", array_size);
	for(int i = 0; i < array_size; ++i) {
		fprintf(stderr,"site[%d]=%d, ", i, site[i]);
	}
	fprintf(stderr,"\n");
#endif
	if (array_size > SiteStatus::getInstance()->getStaticBitmapSize()+1) // array_size counts site index 0
	{
		wxCommandEvent e(EVT_LOADRESIZE, wxID_ANY);
		Control::getInstance()->GetEventHandler()->AddPendingEvent(e);
		m_bAfterEOT = true;
	}
	else
		handleEndOfTest(array_size, site, serial, swbin, hwbin, pass);

	//delete the arguments
	if (site != NULL) {
		delete []site;
		site = NULL;
	}
	if (serial != NULL) {
		delete []serial;
		serial = NULL;
	}
	if (hwbin != NULL) {
		delete []hwbin;
		hwbin = NULL;
	}
	if (swbin != NULL) {
		delete []swbin;
		swbin = NULL;
	}
	if (pass != NULL) {
		delete []pass;
		pass = NULL;
	}
}

void BasicStateNotification::alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
										 const signed int time_occurred, const char *description)
{
	if (Helper::type == TestExecUtl) {
		//amargary 09 Oct 2010
		//currently we will not process alarms if test executive is Unison,
		//because we will process them as errors
		return;
	}

	bool systemAlarm = false;
	bool criticalAlarm = false;

	if (alarm_type == RUNTIME_ERROR) {
		systemAlarm = true;
		criticalAlarm = true;
	} else
		if (alarm_type == HARDWARE_FAILURE || alarm_type == PWR_UP_ERROR) {
		systemAlarm = false;
		criticalAlarm = false;
	}

	switch (alarm_state) {

	case EVX_ALARM_SET:
		{
			wxCommandEvent e(systemAlarm == true ? EVT_SYS_ALARM : EVT_EQUIP_ALARM,
							 wxID_ANY);
			e.SetString(description);
			Control::getInstance()->GetEventHandler()->AddPendingEvent(e);

#ifdef LOG_EVXA
			fprintf(stderr, "EVX_ALARM_SET %s\n", description);
#endif
		}
		break;

	case EVX_ALARM_CLEAR:
		{
#ifdef LOG_EVXA
			fprintf(stderr, "EVX_ALARM_CLEAR %s\n", description);
#endif
			wxCommandEvent e(EVT_CLEAR_ALARM, wxID_ANY);
			Control::getInstance()->GetEventHandler()->AddPendingEvent(e);
		}
		break;
	default:
		break;
	}

}
void BasicStateNotification::gemControlModeChange(GemControlMode newMode)
{
	lockGui();
	Control::getInstance()->setGemControlMode(newMode);
	unlockGui();

}

void BasicStateNotification::lotChange(const EVX_LOT_STATE lot_state, const char *lot_id)
{
	switch (lot_state) {
	case EVX_LOT_START:
		{
#ifdef LOG_EVXA
			fprintf(stderr, "EVX_LOT_START\n");
#endif

			lockGui();
			Control::getInstance()->setInLot(true, lot_id);
			// Reset the site information and then update the displays.
			SiteInformation::getInstance()->resetPassFailInfo();
			::wxGetApp().getYieldDisplay()->update();
			::wxGetApp().getHardBinDisplay()->update();
			::wxGetApp().getSoftBinDisplay()->update();
			unlockGui();
		}
		break;

	case EVX_LOT_END:
		{
#ifdef LOG_EVXA
			fprintf(stderr, "EVX_LOT_END\n");
#endif

			if(!Control::getInstance()->isManualRobot() && (Helper::type == TestExecUtl)){

				Helper::handleEndOfStop();

				m_bTesterBusy = false;
				m_bProgramReady = true;
			}

			lockGui();

			Control::getInstance()->setInLot(false);
			SiteStatus::getInstance()->setReady();
			Frame::getInstance()->resetDeviceStatus();

			wxCommandEvent evt(EVT_ENABLE_NEXT_LOT, wxID_ANY);
			Control::getInstance()->GetEventHandler()->AddPendingEvent(evt);

			unlockGui();
		}

		break;

	default:
		break;
	}
}


void BasicStateNotification::testerDisconnect()
{
	Helper::SetTesterAttached(false);
	wxCommandEvent e(EVT_DISCONNECT, wxID_ANY);
	Control::getInstance()->GetEventHandler()->AddPendingEvent(e);
}

void BasicStateNotification::selectedSitesChange(int overallMaxSite, std::vector<int> moduleSelectedSitesList)
{
	if (Helper::isIma())
		return;

	m_siteStatusCache.defineSelectedSites(0, overallMaxSite, moduleSelectedSitesList);
	enableDisableSites(0);
}

void BasicStateNotification::loadedSitesChange(int overallMaxSite, std::vector<int> moduleLoadedSitesList)
{
	if (Helper::isIma())
		return;

	m_siteStatusCache.defineLoadedSites(0, overallMaxSite, moduleLoadedSitesList);
}

void BasicStateNotification::loadedSitesChangeWithModule(int overallMaxSite, std::vector<int> moduleLoadedSitesList, int iModule)
{
	if (!Helper::isIma())
		return;

	m_siteStatusCache.defineLoadedSites(iModule, overallMaxSite, moduleLoadedSitesList);
}

void BasicStateNotification::selectedSitesChangeWithModule(int overallMaxSite, std::vector<int> moduleSelectedSitesList, int iModule)
{
	if (!Helper::isIma())
		return;

	m_siteStatusCache.defineSelectedSites(iModule, overallMaxSite, moduleSelectedSitesList);

	enableDisableSites(iModule);
}

void BasicStateNotification::enableDisableSites(int iModule)
{
	std::vector<int> enSites;
	std::vector<int> disSites;
	bool bValid = m_siteStatusCache.getChangedSites(iModule, enSites, disSites);

	if(!bValid)
		return;

	std::vector<int>::const_iterator it;

	for(it = enSites.begin(); it != enSites.end(); ++it)
		siteEnable(*it);

	for(it = disSites.begin();it != disSites.end(); ++it)
		siteDisable(*it);
}


void BasicStateNotification::siteEnable(unsigned int siteNumber)
{
	std::vector<unsigned int>sites;
	sites.push_back(siteNumber);
	lockGui();
	SiteStatus::getInstance()->setEnabled(sites, Helper::Selected);
	::wxGetApp().getYieldDisplay()->setEnabled(sites, Helper::Selected);
	::wxGetApp().getHardBinDisplay()->setEnabled(sites, Helper::Selected);
	::wxGetApp().getSoftBinDisplay()->setEnabled(sites, Helper::Selected);
	unlockGui();
}

void BasicStateNotification::siteDisable(unsigned int siteNumber)
{
	std::vector<unsigned int>sites;
	sites.push_back(siteNumber);
	lockGui();
	SiteStatus::getInstance()->setEnabled(sites, Helper::Disabled);
	::wxGetApp().getYieldDisplay()->setEnabled(sites, Helper::Disabled);
	::wxGetApp().getHardBinDisplay()->setEnabled(sites, Helper::Disabled);
	::wxGetApp().getSoftBinDisplay()->setEnabled(sites, Helper::Disabled);
	unlockGui();
}

void BasicStateNotification::sitesReady(unsigned int numberOfSites, unsigned int* sites_array)
{
	lockGui();
	for (unsigned int ind = 0; ind < numberOfSites; ++ind) {
		unsigned int site = sites_array[ind];

		if (SiteStatus::getInstance()->isEnabled(site) == false) {
			// Site may have been temporarily disabled at time of attach
			// or was enabled on the robot by operator. Enable site in
			// all displays.
			std::vector<unsigned int>sites;
			sites.push_back(site);
			SiteStatus::getInstance()->setEnabled(sites, Helper::Disabled);
			::wxGetApp().getYieldDisplay()->setEnabled(sites, Helper::Disabled);
			::wxGetApp().getHardBinDisplay()->setEnabled(sites, Helper::Disabled);
			::wxGetApp().getSoftBinDisplay()->setEnabled(sites, Helper::Disabled);
		}
	}
	SiteStatus::getInstance()->setReady(numberOfSites, sites_array);
	unlockGui();
}

void BasicStateNotification::deviceStart(unsigned int siteNumber)
{
	SiteStatus::getInstance()->setTesting(siteNumber);
}

void BasicStateNotification::deviceEnd(const DmdDeviceResultRecord& deviceResult)
{
}

void BasicStateNotification::testerMessage(const EVX_TESTER_MESSAGE_TYPE msg_type, const char* msg_txt)
{
    lockGui();
    // for now send all messages to display
    switch (msg_type)
    {
    case EVX_MSG_MESSAGE:
    case EVX_MSG_ADVISORY:
    case EVX_MSG_STATUS:
	if (msg_txt != NULL)
	    Frame::getInstance()->display_tester_message(msg_txt);
	break;
    default:
	break;
    }
    unlockGui();
}

namespace {
	void mergeStdfFiles(const std::string& mergeCommand)
	{
		// keep the cout to let users know what's happening??
		std::cout << "Running '" << mergeCommand << "'\n" << std::endl;
		int ret = system(mergeCommand.c_str());
		if (ret != 0)
		{
			std::string errmsg = "ERROR: Could not run STDF merge. See Terminal for command.";
			Frame::getInstance()->display_tester_message(errmsg.c_str());
			errmsg.append("'").append(mergeCommand).append("'\n");
			fprintf(stderr, errmsg.c_str());
		}
	}
    // use methodology from DatalogManager for consistency, not asciio OpenFileFactory
    void backupFile(const std::string& finalFilename)
    {
        if (bfs::exists(finalFilename))
        {
            try {
                bfs::path backupFilename = finalFilename;
                backupFilename += ".bak.01";
                // If the final file already exists, we need to try and back it up:
                size_t count = 1;
                while (bfs::exists(backupFilename)) {
                    std::stringstream num;
                    num << std::setfill('0') << std::setw(2) << count;
                    backupFilename.replace_extension(num.str());
                    ++count;
                }
                // Attempt to rename the existing file to the new backup filename
                bfs::rename(finalFilename, backupFilename);
            }
            // Boost will throw exceptions for permission/other errors
            catch(std::exception & ex) {
                std::cerr << "ERROR: Unable to create backup Datalog file: " << ex.what() << std::endl;
            }
        }
    }
}

void BasicStateNotification::datalogChange(const EVX_DATALOG_STATE state, const char *datalogType, const char *identifier, const char *interim)
{
	switch (state) {

	case EVX_DATALOG_OPEN:
		{
#ifdef LOG_EVXA
			fprintf(stderr, "EVX_DATALOG_OPEN \nType: %s\n  Id:%s\nTemp:%s\n", datalogType, identifier, interim);
#endif
		}
		break;
	case EVX_DATALOG_CLOSE:
		{
#ifdef LOG_EVXA
			fprintf(stderr, "EVX_DATALOG_CLOSE \nType: %s\n  Id:%s\nTemp:%s\n", datalogType, identifier, interim);
#endif
			if (Helper::isIma() && strcmp(datalogType,"STDF")==0)
			{
#ifdef LOG_EVXA
				fprintf(stderr, "Need to merge datalog files\n");
#endif
				std::vector<std::string> fileIds;
				std::string id = identifier;
				std::istringstream iss(id);
				std::string temp;
                struct stat buffer; 
				while (std::getline(iss, temp, ','))
                    if (!temp.empty())
					    fileIds.push_back(temp);
#ifdef LOG_EVXA
				for (auto fId: fileIds)
					fprintf(stderr, "\t%s\n", fId.c_str());
#endif
				if (fileIds.size() > 1)
				{
					bfs::path stdfPath(".");
					size_t slashPos = fileIds.front().rfind('/');
					if (slashPos != std::string::npos)
						stdfPath = fileIds.front().substr(0, slashPos);
					
					std::string outFileName = fileIds.front().substr(slashPos+1);
					std::string fileExt;

					size_t dotPos = outFileName.rfind('.');
					if (dotPos != std::string::npos)
					{
						fileExt = outFileName.substr(dotPos);
						outFileName.erase(dotPos);
					}

					// check for _ima# from DatalogManager
					if (boost::regex_match(outFileName, boost::regex{".*_ima[0-9]$"}))
					{
						// strip last 5 chars (_ima#)
						outFileName.erase(outFileName.size()-5);
						// put extension back
						outFileName += fileExt;
					}
					else 
					{
						// put extension back
						outFileName += fileExt;
					    // otherwise, not sure what happened with filename...
					    // just leave it alone?
			            fprintf(stderr, "ERROR: Incorrect file name format for STDF merge. File name format should be <filepath>_ima#.<ext> File is '%s'\n", fileIds.front().c_str());
					}

					// now replace tester-specific dir (if found) with that from the IMA host
					boost::system::error_code ec;
					bfs::path stdfCanonicalPath = bfs::canonical(stdfPath, ec).c_str();
					for (unsigned i = 0; i < Helper::getNumberOfModules(); ++i)
					{
						std::string modPathStr = Helper::getModuleTesterPath(i);
						if (!modPathStr.empty())
						{
							bfs::path modPath(modPathStr);
							if (!bfs::exists(modPath)) // can't resolve it
								continue;
							bfs::path modPathCanonical = bfs::canonical(modPath, ec);
							bfs::path lexPath = stdfCanonicalPath.lexically_relative(modPathCanonical);
							// Check if relative path is a subdir/file path without starting with '..'
							// That means that the STDF-path started with the module path and we want
							// to replace that with the Host path instead
							// 
							// empty lexically_relative means they aren't relative at all
							if (!lexPath.empty() && (strcmp(lexPath.c_str(), ".") == 0 || lexPath.c_str()[0] != '.'))
							{
								stdfPath = Helper::getHostTesterPath();
								if (strcmp(lexPath.c_str(), ".") != 0)
									stdfPath /= lexPath;
								break; // found match, we're done
							}
						}
					}

					// build merge command
					std::stringstream mergeCmd;
                    std::string filepath = (stdfPath / outFileName).c_str();
					backupFile(filepath);
					mergeCmd << "ustdfv4 -m -o " << filepath;
					for (auto fId: fileIds)
					{
						mergeCmd << " " << fId;
					}
					// background it for now
					mergeCmd << " &";

					mergeStdfFiles(mergeCmd.str());
				}
			}
		}
		break;
		default:
		break;
	}
}

/**************************************************************************************
***************************************************************************************/

//----------------------------------------------------------------------------
// is called when there is data on an IO Stream this application is interested in.
//
BasicEvxioStreamClient:: BasicEvxioStreamClient(char *tester_name, int headNum)
:EvxioStreamsClient(tester_name, headNum)
,m_notDisplayedMess("") 
{
#if defined(OICU_EN_ALL) || defined(OICU_BasicEvxioStreamClient)
    std::cerr << "OICU_BasicEvxioStreamClient::BasicEvxioStreamClient" <<std::endl;
#endif
}

void BasicEvxioStreamClient::EvxioMessage(int responseNeeded, int responseAquired, const char *evxio_msg)
{
#if defined(OICU_EN_ALL) || defined(OICU_EvxioMessage)
    std::cerr << "OICU_EvxioMessage "<<  evxio_msg << std::endl;
#endif

    if (Helper::isIma())
		return;

	if (evxio_msg != NULL)
	{
#ifdef LOG_EVXA
		fprintf(stderr, "%s", evxio_msg);
#endif
	}

	unsigned int uiTesthead = 0;
	IO* pIO = Frame::getInstance()->GetIO(uiTesthead);

	if (pIO == NULL) {
		m_notDisplayedMess += evxio_msg;
		return;
	}

	m_notDisplayedMess += evxio_msg;

	wxCommandEvent evt(EVT_ADD_IO_TEXT, pIO->GetId());
	evt.SetClientData(new EvxioMessageInfo(m_notDisplayedMess.c_str(),
										   responseNeeded, responseAquired));
	pIO->GetEventHandler()->AddPendingEvent(evt);
	m_notDisplayedMess.clear();



}

void BasicEvxioStreamClient::EvxioMessageWithType(int responseNeeded, int responseAquired,
												  const char *evxio_msg, MsgDeviceType devType)
{
#if defined(OICU_EN_ALL) || defined(OICU_EvxioMessageWithType)
    std::cerr << "OICU_EvxioMessageWithType "<<  evxio_msg << std::endl;
#endif

	if( csc::Summary_T != devType.Val() )
		return;

	IO* pIO = Frame::getInstance()->GetSummaryIo();

	if (pIO == NULL)
		return;

	wxCommandEvent evt(EVT_ADD_IO_TEXT, pIO->GetId());
	evt.SetClientData(new EvxioMessageInfo(evxio_msg, responseNeeded, responseAquired));
	pIO->GetEventHandler()->AddPendingEvent(evt);



}

void BasicEvxioStreamClient::EvxioMessageWithTypeAndModule(int responseNeeded, int responseAquired, const char *evxio_msg,
														   MsgDeviceType devType, int moduleNum)
{
#if defined(OICU_EN_ALL) || defined(OICU_EvxioMessageWithTypeAndModule)
    std::cerr << "OICU_EvxioMessageWithTypeAndModule   module " << moduleNum << " " << evxio_msg << std::endl;
#endif

	IO* pIO = Frame::getInstance()->GetIO(moduleNum);

	if (pIO == NULL)
		return;

	wxCommandEvent evt(EVT_ADD_IO_TEXT, pIO->GetId());
	evt.SetClientData(new EvxioMessageInfo(evxio_msg, responseNeeded, responseAquired, moduleNum));
	pIO->GetEventHandler()->AddPendingEvent(evt);

}

void BasicEvxioStreamClient::notifyErrorMessage(const evx_err_msgrec& errMsg,
	int moduleNum)
{
	const char* msg = errMsg.error_msg;
	if (msg != NULL) {
#ifdef LOG_EVXA
		fprintf(stderr, "%s", msg);
#endif
	}

	ErrorPanel* errorPanel = Frame::getInstance()->GetErrorPanel();

	if (errorPanel == NULL)
		return;

	//note, that the copy will be deleted in the event handler
	evx_err_msgrec* errMsgCopy = new evx_err_msgrec(errMsg);

	wxCommandEvent evt(EVT_APPEND_ERR, errorPanel->GetId());
	evt.SetInt(moduleNum);
	evt.SetClientData(errMsgCopy);
	errorPanel->GetEventHandler()->AddPendingEvent(evt);
}

void BasicEvxioStreamClient::ErrorMessage(evx_err_msgrec errMsg)
{
	//in case if IMA is on, this message will be processed per IMA module,
	//using ErrorMessageAndModule function
	if (Helper::isIma())
		return;

	notifyErrorMessage(errMsg, 0);
}

void BasicEvxioStreamClient::ErrorMessageAndModule(evx_err_msgrec errMsg, int moduleNum)
{
	//in case if IMA is off, this message should not be processed
	if (!Helper::isIma())
		return;

	notifyErrorMessage(errMsg, moduleNum);
}

void BasicEvxioStreamClient::ErrorResponseMessage(evx_err_recv_rec reply)
{
	//in case if IMA is on, this message will be processed per IMA module
	if (Helper::isIma())
		return;

	notifyErrorMessageResponded(reply, 0);
}

void BasicEvxioStreamClient::ErrorResponseMessageAndModule(evx_err_recv_rec reply,
	int moduleNum)
{
	//in case if IMA is off, this message should not be processed
	if (!Helper::isIma())
		return;

	notifyErrorMessageResponded(reply, moduleNum);
}

void BasicEvxioStreamClient::notifyErrorMessageResponded(const evx_err_recv_rec& reply,
	int moduleNum)
{
	ErrorPanel* errorPanel = Frame::getInstance()->GetErrorPanel();

	if (errorPanel == NULL)
		return;

	//note, that the copy will be deleted in the event handler
	evx_err_recv_rec* replyCopy = new evx_err_recv_rec(reply);

	wxCommandEvent evt(EVT_ERR_RESPONDED_BY_OTHER_TOOL, errorPanel->GetId());
	evt.SetInt(moduleNum);
	evt.SetClientData(replyCopy);
	errorPanel->GetEventHandler()->AddPendingEvent(evt);
}

