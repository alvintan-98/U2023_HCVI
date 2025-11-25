#include "CSCOICFrame.h"
#include "CSCOICControl.h"
#include "CSCOICHelper.h"
#include "CSCRemoteInterface.h"
#include "CSCOICTesterObjects.h"
#include "CSCOICStateNotification.h"
#include "CSCOICSiteStatus.h"
#include "CSCOICUtils.h"
#include "wx/thread.h"
#include "CSCOICDefs.h"
#include <string>
#include "imaServerApi.h"
#include <tpra.h>
#include "SubflowSync/include/SubflowSyncClientApi.h"

#include <include/evxio.hxx>
#include "stdlib.h"
#include <algorithm>

using namespace CSC::OIC;

////////////////////////////////////////////////////////////////
//
//
//
//
///////////////////////////////////////////////////////////////


#define COMPONENT "OIC"
#define CCASE_ID_STR ""
#define CCASE_BUGFIX_LABEL ""
#define BASELINE "V1.0.0 BLD8"

IMASysConfig Helper::sysConfig;

unsigned int Helper::testheadCount;
int Helper::numOfSites = -1;
TestExecType Helper::type = TestExecNotLoaded;

int Helper::MissingInt  = -1;
bool Helper::bTesterReady = false;

int Helper::num_unknown_args = 0;
char** Helper::unknown_args = NULL; 	// unknown command line argument to propagate to envif

int Helper::isIMA = -1;
std::string Helper::connectError="";
std::string Helper::launcher_commands = "";// 151889 MEM 2014-04-01 
std::string Helper::tpra_file;
bool Helper::bForceClosing = false;// 151889 MEM 2014-04-01 

bool Helper::m_bFrameClosing = false;

int Helper::m_RobStartCount = 0;
CSC::OIC::Helper::RunStatus Helper::m_runStatus = Helper::RunCompleted;
bool Helper::m_bShowUnloaded = true;
int Helper::m_iSiteResColCount = -1;
CSC::OIC::Helper::ResetInitiated Helper::m_eResetType = FromExternal;
CSC::OIC::Helper::WaferStatus Helper::m_waferStatus = Helper::WaferEnd;

bool Helper::m_TesterExist = false;

//External Globals ------------------------------------------
pthread_t m_thread{};

pthread_t threadConnect{};
pthread_t threadDisconnect{};


pthread_t ErrThread{};
pthread_t UnThread{};

int iHead= 1;
std::string strTesterName;

bool bAttached = false;
bool bRestarted = false;

bool bExitServerLoop = false;  //Flag to exit server loop and program
bool bTesterReconnect = false; //Flag to reconnect to tester.

bool bSelectLoop = true;  // Flag to get back to select

bool bConnectedToIMAServer = false;
unsigned int thCount = (unsigned int)(-1);


EVXAStatus connectStatus;

EVXAStatus Helper::connect_1(const char* testerName, std::string& error)
{
	//create async processing thread
	if (!createThread_for_Connect(testerName)) {
		error = "Unable to create connect thread";
	}
	else
	error = connectError;

	return connectStatus;
}

bool Helper::createThread_for_Connect(const char* testerName)
{
	pthread_attr_t attr;
	if (pthread_attr_init(&attr) != 0) {
		return false;
	}

	if (pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED) != 0) {
		return false;
	}

	if (::pthread_create(&threadConnect, &attr, asyncConnect, (void*)testerName)) {
		return false;
	}

	return true;
}

void* Helper::asyncConnect(void* arg)
{
	const char* testerName = (const char*)arg;

	connectStatus = connect(testerName, connectError);

	if(connectStatus != EVXA::OK) {

		wxCommandEvent e(EVT_CONNECT_FAILED, wxID_ANY);
		Control::getInstance()->GetEventHandler()->AddPendingEvent(e);

	}

	return 0;

}

EVXAStatus Helper::connect(const char* testerName, std::string& error)
{
	char err_msg[512];
	bRestarted = false;

	EVXAStatus testerStatus = EVXA::OK;
	TesterConnection* pTester = 0;

	if(Helper::type == TestExecUtl) {

		pTester = new TesterConnection(testerName);
	}

        testerStatus = pTester->getStatus();

        if ( testerStatus != EVXA::OK) 
        {
                char testheadStatusBuffer[256];
                EVXAStatus restartStatus;
                if(Helper::type == TestExecUtl) 
                {
                        TestheadConnection testhead(testerName, iHead);
                        std::string loadPath = Control::getInstance()->getLoadFileName();
                        std::string restartTesterOptions;
                        if (!Helper::tpra_file.empty())
                                restartTesterOptions = "-tpra " + Helper::tpra_file;
                        else if (!loadPath.empty())
                        {
                                std::string tpraPath = UTL::TPRA::ReplaceUnaWithTpra(loadPath, true);
                                if (!tpraPath.empty())
                                       restartTesterOptions = "-tpra " + tpraPath;
                        }
                
                        restartStatus = testhead.restartTester(restartTesterOptions.c_str());
                        strcpy(testheadStatusBuffer,testhead.getStatusBuffer());
		}
                else
		{
			TestheadConnection testhead("localhost", true, false);
			restartStatus = testhead.getStatus();
			strcpy(testheadStatusBuffer,testhead.getStatusBuffer());
		}

		if (restartStatus != EVXA::OK) 
                {
                        // SPR 161384 Klocwork memory leak
			snprintf(err_msg, sizeof(err_msg), "ERROR in TestheadConnection restartTester:\n%s\n",
					testheadStatusBuffer);
#ifdef LOG_EVXA
                        fprintf(stderr, err_msg);
#endif
                        error = err_msg;
                        delete pTester;
                        return restartStatus;
                }
                bRestarted = true;
        }
	else if(Helper::type == TestExecUtl) 
	{
	    m_TesterExist = true;
	}

	EVXAStatus status = reconnect(testerName, error);
	if (status != EVXA::OK) {
		delete pTester;
		return status;
	}


#ifdef LOG_EVXA
	fprintf(stderr, "Connected to Tester %s\n", testerName);
#endif

	if( Helper::type == TestExecUtl) {
		//create async processing thread
		if (!createProcessThread()) {
			const std::string str = "Unable to create processing thread";
		}
	}

	delete pTester;
	bAttached = true;
	error="";
	return EVXA::OK;
}

EVXAStatus Helper::reconnect(const char* testerName, std::string& error)
{
	strTesterName = testerName;
	char err_msg[256];
	EVXAStatus status = TesterObjects::getInstance()->createTesterObjects(testerName, iHead);
	if (status != EVXA::OK) {// could not create objects so exit
		sprintf(err_msg,"Could not connect to Tester %s, exiting\n", testerName);
#ifdef LOG_EVXA
		fprintf(stderr, err_msg);
#endif

		error = err_msg;
		return status;
	}

    TesterConnection *pTester = TesterObjects::getInstance()->m_pTester;
    int tryNum(12000); // 12000*.1s = 1200s/60 = 20min to allow for user to notice and allow FPGA reprogram time
    while (tryNum)
    {
        if ( pTester->isTesterReady(iHead) ) 
        {
            std::vector<std::string> imaModuleNames = Helper::getModuleTesterNames();
            LTXC::ConnectTestersToSubflowSync(imaModuleNames);
            if ( !Helper::isTesterReadyHandled()) 
            {
                bTesterReady = true;
                TesterObjects::getInstance()->m_pStateNotif->handleTesterReady();
                status = EVXA::OK;
                TestheadConnection* testhead = TesterObjects::getInstance()->m_pThConnection;
                if (testhead != nullptr)
                {
                    // Check to see whether this version of optool matches the new session.
                    const char* software_rev = EVXA::getRevision();
                    const char* software_build_number = EVXA::getBuildNumber();
                    std::string tester_rev = testhead->getTesterRevision() ?: "";
                    std::string tester_build_number = testhead->getTesterBuildNumber() ?: "";
                    // if the build number or version has changed, update the environment
                    if (software_rev != tester_rev ||
                       (!tester_rev.empty() && !tester_build_number.empty() && software_build_number != tester_build_number))
                           EVXA::setLtxhome(tester_rev.c_str(), nullptr, tester_build_number.empty() ? nullptr : tester_build_number.c_str());
                }
            }
	    break;
        }
        else
        {
            usleep(100000);
            tryNum--;
        }
    }
    if (!tryNum) 
    {
			status = EVXA::CONNECTION_TIMEDOUT;
			error = "Connection timed out";
	}
	return status;
}

// 151889 MEM 2014-04-01
bool Helper::RestartLauncherIfNeeded() 
{
  bool bLauncherRestarted = false;
  if (bForceClosing && !launcher_commands.empty())
  {
	fprintf(stderr, "Restarting Launcher. This may take up to 30 seconds.\n");
	unsetenv("LD_LIBRARY_PATH"); // clear for launcher
	system(launcher_commands.c_str());
	bLauncherRestarted = true;
  }
 return bLauncherRestarted;
}

// 151889 MEM 2014-04-01
bool Helper::ForceClosing() 
{
  return bForceClosing;
}

bool Helper::isTesterReadyHandled(){return bTesterReady;}
bool Helper::isTesterRestarted(){return bRestarted;}


void Helper::Init()
{
        lockGui();
	Control::getInstance()->setGemControlMode(
											 TesterObjects::getProgram()->getGemControlMode());
	Frame::getInstance()->setToolStatus(Frame::Connected);
	unlockGui();

#ifdef LOG_EVXA
	fprintf(stderr, "Init completed\n");
#endif

	wxCommandEvent e(EVT_CONNECT, wxID_ANY);
	Control::getInstance()->GetEventHandler()->AddPendingEvent(e);

}

bool Helper::createProcessThread()
{
	pthread_attr_t attr;
	if (pthread_attr_init(&attr) != 0) {
		return false;
	}

	if (pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE) != 0) {
		return false;
	}

	if (::pthread_create(&m_thread, &attr, asyncHandlerEVXA, Control::getInstance())) {
		return false;
	}

	return true;
}

void* Helper::asyncHandlerEVXA(void* arg)
{
	
	// This is treated as unused variable and raises a warning
	//Control* pThis = (Control*)arg;
	//assert(pThis != NULL);

	serverLoop();
	return 0;
}

void Helper::disconnect()
{
	wxBusyCursor busy;

	bool shutdownExe = bRestarted;

	bExitServerLoop = true;
	bTesterReconnect = false;
	Helper::bTesterReady = false;

#ifdef LOG_EVXA
	if(bExitServerLoop) {
		fprintf(stderr, "bExitServerLoop = true;\n");
		fprintf(stderr, "bTesterReconnect = false;\n");
	}
#endif

	std::string testerName(TesterObjects::getInstance()->m_pTester->getName());

	if (shutdownExe) {

		EVXAStatus result = TesterObjects::getTestheadConnection()->restartTester(const_cast<char*>("-k"));

		if (result == EVXA::OK) {
#ifdef LOG_EVXA
			fprintf(stderr, "Successfully ended tester.\n");
#endif
		} else {

			if (result != EVXA::NOT_EXIST) {

				char err_msg[256];
				sprintf( err_msg, "Error ending tester: %s .\n",
						 TesterObjects::getTestheadConnection()->getStatusBuffer());
				Frame::getInstance()->fatalError(err_msg);
			}
		}
	}

	if ( Helper::type == TestExecUtl && !Helper::isIMA ) {
		//terminate processing thread
		pthread_cancel(m_thread);
		pthread_join(m_thread, NULL);//??
	}

	TesterObjects::getInstance()->deleteTesterObjects();//SPR 148480

	bAttached = false;//15.10.10

#ifdef LOG_EVXA
	fprintf(stderr, "disconnected\n");
#endif

}


/* This routine is used to setup the server loop.  In it is the controls
to exit out of the loop and the program.
*/

void Helper::serverLoop()
{
	bExitServerLoop = false;
	bTesterReconnect = false;
	bSelectLoop = true;


	bool bMainLoop = true;

	while (bMainLoop == true) {  // This is to allow reconnects if needed

		bSelectLoop = true;

		while ( bSelectLoop && !bExitServerLoop) {   // This is to go back to select loop after select is handled.
			bSelectLoop = main_serverLoop();
		}

#ifdef LOG_EVXA
		if(bExitServerLoop) {
			fprintf(stderr, "EXIT MAIN Server Loop\n");
		}
#endif

		if ( bTesterReconnect ) { //try to reconnect to tester
			bTesterReconnect = false;
			bExitServerLoop = false;
#ifdef LOG_EVXA
			fprintf(stderr, "serverLoop trying to reconnect\n");
#endif

			TesterObjects::getInstance()->deleteTesterObjects();

			std::string error;
			EVXAStatus status = reconnect(strTesterName.c_str(), error);


			if (status == EVXA::OK) {
#ifdef LOG_EVXA
				fprintf(stderr, "reconnect successful\n");
#endif
			} else {
#ifdef LOG_EVXA
				fprintf(stderr, "reconnect unsuccessful, exiting\n");
#endif
				bMainLoop = false;
			}
		} else // quit server and exit program.
			bMainLoop = false;
	}

}

// tasatrya, SPR159442
void* Helper::ErrorProcessingThread(void* arg)
{
    BasicEvxioStreamClient* pThis = (BasicEvxioStreamClient*)arg;
    assert(pThis != NULL);

    if (pThis->ErrorRespond() != EVXA::OK)
    {
#ifdef LOG_EVXA
		const char *errbuf = TesterObjects::getInstance()->m_pEvxio->getStatusBuffer();
		fprintf(stderr, "ERROR stream respond: %s\n", errbuf);
		fprintf(stderr, "bTesterReconnect = 1\n");
#endif
		return (void*)0;
    }
    return (void*)1;
}

bool Helper::createErrorProcessingThread(BasicEvxioStreamClient* pBasicEvxioStreamClient)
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
    void* iThreadReturn;
    ::pthread_create(&ErrThread, &attr, ErrorProcessingThread, pBasicEvxioStreamClient);
    pthread_join(ErrThread, &iThreadReturn);
    if(iThreadReturn == 0)
    {
        return false;
    }
    return true;
}

bool Helper::main_serverLoop()
{
	int stateSockId = TesterObjects::getInstance()->m_pStateNotif->getSocketId();
	int evxioSockId = TesterObjects::getInstance()->m_pEvxio->getEvxioSocketId();
	int errorSockId = TesterObjects::getInstance()->m_pEvxio->getErrorSocketId();

	fd_set read_fd;

	FD_ZERO(&read_fd);
	FD_SET(fileno(stdin), &read_fd); //add input to select
	FD_SET(stateSockId, &read_fd); //add state notifications to select
	FD_SET(evxioSockId, &read_fd); // add evxio notifications to select
	FD_SET(errorSockId, &read_fd); // add evxio errors to select

	int nMaxFD = std::max(stateSockId, std::max(evxioSockId, errorSockId));

	int num_fds = nMaxFD + 1;
	int num_ready;

	struct timeval tv;
	tv.tv_sec = 0;
	tv.tv_usec = 10000;

	while (!bExitServerLoop) {
		if ((num_ready = select(num_fds, &read_fd, NULL, NULL, &tv)) < 0)
		{
			perror("main_serverLoop select failed ");
		} else
			break;
	}
	if (bExitServerLoop) {
		return true;
	}

	if (FD_ISSET(fileno(stdin), &read_fd)) // handle requests from stdin
		//handleStdIn()
		;



	if (FD_ISSET(stateSockId, &read_fd)) { //handle requests for state notifications.
	        if (TesterObjects::getInstance()->m_pStateNotif->respond(stateSockId) != EVXA::OK) {
#ifdef LOG_EVXA
			const char *errbuf = TesterObjects::getInstance()->m_pStateNotif->getStatusBuffer();
			fprintf(stderr, "ERROR state respond: %s\n", errbuf);
#endif
			bTesterReconnect = true;
#ifdef LOG_EVXA
			fprintf(stderr, "bTesterReconnect = 1\n");
#endif
			return false;
		}
	}
	if (FD_ISSET(evxioSockId, &read_fd)) { //handle requests for evxio notifications.
		if ( TesterObjects::getInstance()->m_pEvxio->streamsRespond() != EVXA::OK) {
#ifdef LOG_EVXA
			const char *errbuf = TesterObjects::getInstance()->m_pEvxio->getStatusBuffer();
			fprintf(stderr, "ERROR stream respond: %s\n", errbuf);
#endif
			bTesterReconnect = true;
#ifdef LOG_EVXA
			fprintf(stderr, "bTesterReconnect = 1\n");
#endif
			return false;
		}
	}
	if (FD_ISSET(errorSockId, &read_fd)) { //handle requests for evxio errors.
        if (!createErrorProcessingThread(TesterObjects::getInstance()->m_pEvxio)){
            bTesterReconnect = true;
            return false;
        }
	}

	return true;
}

// tasatrya, SPR159442
void* Helper::WaitForNotificationDuringUnloadThread(void* arg)
{
	SNWaitObject::GetInstance().waitForNotification();
	return (void*)0;
}

bool Helper::createWaitForNotificationDuringUnloadThread()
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
    ::pthread_create(&UnThread, &attr, WaitForNotificationDuringUnloadThread, NULL);
    return true;
}

void Helper::DeleteWaitForNotificationDuringUnloadThread()
{
	SNWaitObject::GetInstance().ExitNotificationEarly();
    void* iThreadReturn;
    if (UnThread)
        pthread_join(UnThread, &iThreadReturn);
}

EVXAStatus Helper::Unload()
{
	wxBusyCursor busy;

	Frame::getInstance()->setToolStatus(Frame::Unloading);

	Control::getInstance()->DisableBinButtons();

	Control::getInstance()->enableWaferMapButton(false);

    Control::getInstance()->KillWaitForStopNotificationThread();

	EVXAStatus status = EVXA::OK;
	TesterObjects* pTObj = TesterObjects::getInstance();
	ProgramControl *pProgram = pTObj->m_pProgram;

	char err_msg[256];

	if (pTObj->m_pThConnection->isProgramLoaded()) {

		pProgram->clearStatus();
		
		std::vector<EVX_PROGRAM_STATE> states1 = { EVX_PROGRAM_UNLOADED, MAX_EVX_PROGRAM_STATE };
		SNWaitObject::GetInstance().setupProgramNotification(states1);
		status = pProgram->unload(EVXA::NO_WAIT);

		if ( status != EVXA::OK) {

			const char *errBuf = pProgram->getStatusBuffer();

			sprintf(err_msg, "ERROR Program Unload: %s\n", errBuf);
#ifdef LOG_EVXA
			fprintf(stderr, err_msg);
#endif
			pProgram->clearStatus();
		}
		createWaitForNotificationDuringUnloadThread();
	}

	Frame::getInstance()->setToolStatus(Frame::Unloaded);

	return status;
}

EVXAStatus Helper::start(std::string& err_msg)
{
	EVXAStatus status = EVXA::BAD_STATUS;
	err_msg = "unknown error";

	BasicStateNotification * pStateNotif = TesterObjects::getInstance()->m_pStateNotif;
	if ( pStateNotif->IsProgramReady() ) {

		bSelectLoop = true;
#ifdef LOG_EVXA
		fprintf (stderr, "Start\n" );
#endif
		TesterObjects::getInstance()->m_pProgram->clearStatus();

		if( !Control::getInstance()->isManualRobot() && (Helper::type == TestExecUtl))
		{
			status = TesterObjects::getProgram()->faprocInvoke("start");
		}
		else
		{
			status = TesterObjects::getProgram()->start(EVXA::NO_WAIT);
		}

		if ( status != EVXA::OK) {

			char err[256];
			const char* errBuf = TesterObjects::getProgram()->getStatusBuffer();
			sprintf(err, "ERROR executeTest: %s\n", errBuf);

#ifdef LOG_EVXA
			fprintf (stderr, err);
#endif

			Control::getInstance()->setRunError(errBuf);
			wxCommandEvent e(EVT_RUNFAILED, wxID_ANY);
			Control::getInstance()->GetEventHandler()->AddPendingEvent(e);

			err_msg=err;
		}
	}else{
		err_msg = "ERROR start: program is not ready\n";
		status = EVXA::PROGRAM_NOT_READY;
	}


	return status;
}

EVXAStatus Helper::pauseRun(std::string& error)
{
	ProgramControl *pProgram = TesterObjects::getInstance()->m_pProgram;
	if (pProgram->isProgramLoaded() ) {

		pProgram->clearStatus();

		EVXAStatus status;
		if(Helper::type == TestExecUtl) {
			if (!Control::getInstance()->isManualRobot() ){
				status = pProgram->faprocInvoke("suspend");
			}else{
				status = pProgram->pause();
			}
		}

		if ( status != EVXA::OK) {
			char err_msg[256];
			sprintf(err_msg, "ERROR pause: %s\n", pProgram->getStatusBuffer());
#ifdef LOG_EVXA
			fprintf (stderr, err_msg );
#endif
			error = err_msg;
			return status;
		}

	}else{
		error = "Program is not loaded !/n";
		return EVXA::NO_PROGRAM_LOADED;
	}

	error = "";
	return EVXA::OK;
}

EVXAStatus Helper::resumeRun(bool stop, std::string& error)
{
	EVXAStatus status = EVXA::OK;
	ProgramControl *pProgram = TesterObjects::getInstance()->m_pProgram;

	if ( type == TestExecUtl){

		if(stop){
			status = requestStop(error);
		}
		else{

			if (m_runStatus == Helper::RunPaused) {

				pProgram->clearStatus();

				if (!Control::getInstance()->isManualRobot() ){
					Helper::m_RobStartCount = 0;
					status = pProgram->faprocInvoke("resume");
				}else{
                    // Manual control
                    if (pProgram->isTesterPaused())
					{
                        status = pProgram->resume();

					    if ( status == EVXA::OK) {
						    status = pProgram->start(EVXA::NO_WAIT);
					    }
                    }
                    else
                    {
				        status = pProgram->start(EVXA::NO_WAIT);
                    }
				}
			}

			if ( status != EVXA::OK) {
				char err_msg[256];
				sprintf(err_msg, "ERROR resume: %s\n", pProgram->getStatusBuffer());
				Frame::getInstance()->showError(err_msg);
				return status;
			}

		}
	}

	return status;
}

EVXAStatus Helper::connectToImaServ()
{
	if (bConnectedToIMAServer)
		return EVXA::OK;

	if(!connectToImaServer())
	{
		// Can not establish connection with IMA Server
		disconnectFromImaServ();
		return EVXA::CONNECTION_REFUSED;
	}
	bConnectedToIMAServer = true;
	return EVXA::OK;
}

void Helper::disconnectFromImaServ()
{
	disconnectFromImaServer();
	bConnectedToIMAServer = false;
}
bool Helper::isIma()
{
	if(isIMA==-1) {
		isIMA = sysConfig.isIMA();
	}

	return isIMA;

}

std::string Helper::getModuleTesterPath(int id)
{
    std::string ret;
    if (isIma())
        ret = sysConfig.getModuleTesterPath(id);
        
    return ret;
}

std::string Helper::getHostTesterPath()
{
    std::string ret;
    if (isIma())
        ret = sysConfig.getHostTesterPath();
        
    return ret;
}

std::vector<std::string> Helper::getModuleTesterNames()
{
    std::vector<std::string> ret;
    if (isIma())
        for (int i = 0; i < sysConfig.getModuleCount(); ++i)
            ret.push_back(sysConfig.getModuleTesterName(i));
    return ret;
}

unsigned int Helper::getNumberOfModules() 
{
    unsigned int numModules = 0;
    if (isIma())
        numModules = (unsigned int)sysConfig.getModuleCount();

    return numModules;
}

unsigned int Helper::getTestheadCount()
{
	if(thCount != (unsigned int)-1) {
		return thCount;
	}

	if(isIMA) {
		EVXAStatus status = connectToImaServ();
		if (status != EVXA::OK) {
			char err_msg[256];
			sprintf( err_msg, "Failed to connect to IMA Server.");
			Frame::getInstance()->fatalError(err_msg);
		}

		std::vector<testheadInfo>  testerConfig;
		if (!getTesterConfiguration(testerConfig)) {

			disconnectFromImaServ();

			char err_msg[256];
			sprintf( err_msg, "Can not get IMA configuration from IMA Server.");
			Frame::getInstance()->fatalError(err_msg);

		}

		thCount = testerConfig.size();

	}else{
		thCount = 1;
	}


	return thCount;
}

void Helper::SetNumofSites()
{
	testheadCount = Helper::getTestheadCount();
	numOfSites = TesterObjects::getProgram()->getNumberOfLoadedSites();

	TesterObjects::getProgram()->getTestExecType(type);

	TesterObjects::getInstance()->m_pStateNotif->UpdateThCount();
}

unsigned int Helper::GetThFromSite(unsigned int site)
{
	if (type == TestExecUtl ) {
		/*
		int numTh = Helper::getTestheadCount();

		//int numOfSites = TesterObjects::getProgram()->getNumberOfLoadedSites();

		//0 site included in first module, the rest modules haven't 0
		unsigned int numOfSitesInOneTh = (numOfSites - 1)/ numTh;
		if(site < numOfSitesInOneTh + 1)
			return 0;

		unsigned int uiTh = (site - (numOfSitesInOneTh + 1)) / numOfSitesInOneTh + 1;
		return uiTh;
		*/
		return 0;
	} else {

		int numTh = Helper::getTestheadCount();

		int numOfSitesInOneTh = numOfSites / numTh;
		unsigned int uiTh = site / numOfSitesInOneTh;
		return uiTh;
	}
}

unsigned int Helper::GetNumSitesPerTH()
{
	int inumTh = testheadCount;
	int inumOfSites = numOfSites;
	int numOfSitesInOneTh = inumOfSites / inumTh;
	return numOfSitesInOneTh;
}


EVXAStatus Helper::getEnabledDisabledSites(std::vector<unsigned int>& sitesEnabled,
										   std::vector<unsigned int>& sitesDisabled,
										   std::vector<unsigned int>& sitesUnloaded)
{
	sitesEnabled.clear();
	sitesDisabled.clear();

	ProgramControl * pProgram = TesterObjects::getProgram();

	int numLoadedSites = pProgram->getNumberOfLoadedSites();
	EVXAStatus status = pProgram->getStatus();
	if (status != EVXA::OK) {
		return status;
	}

	int numSelectedSites = pProgram->getNumberOfSelectedSites();
	status = pProgram->getStatus();
	if (status != EVXA::OK) {
		return status;
	}

	int *pLoadedSites = pProgram->getLoadedSites();
	status = pProgram->getStatus();
	if (status != EVXA::OK) {
 // SPR 161384 Klocwork memory leak
  delete pLoadedSites;
		return status;
	}


	int *pSelectedSites = pProgram->getSelectedSites();
	status = pProgram->getStatus();
	if (status != EVXA::OK) {
  // SPR 161384 Klocwork memory leak
  delete pSelectedSites;
		return status;
	}

	for ( int iSite = 0; iSite < numSelectedSites; ++iSite) {
		if ( pLoadedSites[iSite] == 0){
			if( Helper::m_bShowUnloaded) {
				sitesUnloaded.push_back( iSite);
			}
		}
		else
		if ( pSelectedSites[iSite] == 1 )
			sitesEnabled.push_back( iSite);
		else
			sitesDisabled.push_back( iSite);
	}

	for ( int iSite = numSelectedSites; iSite < numLoadedSites; ++iSite) {
		if( pLoadedSites[iSite] == 1 ) {
				sitesDisabled.push_back( iSite);
		}
		else
			if( Helper::m_bShowUnloaded) {
				sitesUnloaded.push_back( iSite);
			}
	}


	return EVXA::OK;
}




EVXAStatus Helper::enableSites(const std::vector<unsigned int>& siteNumbers,std::string& error)
{
	EVXAStatus status = EVXA::OK;
	error.clear();

	int iSiteNumSize= siteNumbers.size();

	int numLoadedSites = TesterObjects::getProgram()->getNumberOfLoadedSites();

	int numSelectedSites = TesterObjects::getProgram()->getNumberOfSelectedSites();
	int *pSelectedSites = TesterObjects::getProgram()->getSelectedSites();

	status = TesterObjects::getProgram()->getStatus();

	if (status != EVXA::OK) {
 // SPR 161384 Klocwork memory leak
  delete  pSelectedSites;
		return status;
	}

	int *site_array = new int [numLoadedSites];
	memset(site_array, 0, numLoadedSites * sizeof(int));

	for(int iSite = 0; iSite < numSelectedSites; ++iSite) {
		site_array[iSite] = pSelectedSites[iSite];
	}

	int iSite = 1;
	for (int i = 0 ; i < iSiteNumSize && iSite < numLoadedSites; ++iSite) {
		if ( iSite == (int)siteNumbers[i] ) {
			site_array[iSite] = 1;
			++i;
		}
	}

	while (site_array[numLoadedSites - 1] == 0) {
		--numLoadedSites;
	}

	status = TesterObjects::getProgram()->setSelectedSites(numLoadedSites, site_array);

	if ( status != EVXA::OK) {
		char err[256];
		sprintf(err,"ERROR in setSelectedSites: %s", TesterObjects::getProgram()->getStatusBuffer());
#ifdef LOG_EVXA
		fprintf(stderr, err);
#endif
		error = err;
		TesterObjects::getProgram()->clearStatus();
	}

#ifdef LOG_EVXA
	fprintf(stderr, "Number of Selected sites = %d, number of Loaded sites = %d\n"
		, TesterObjects::getProgram()->getNumberOfSelectedSites()
		, TesterObjects::getProgram()->getNumberOfLoadedSites());
#endif

	delete [] site_array;

	return status;
}

EVXAStatus Helper::disableSites(const std::vector<unsigned int>& siteNumbers,std::string& error)
{
	EVXAStatus status = EVXA::OK;
	error.clear();

	int iSiteNumSize = siteNumbers.size();

	int numLoadedSites = TesterObjects::getProgram()->getNumberOfLoadedSites();

	int numSelectedSites = TesterObjects::getProgram()->getNumberOfSelectedSites();
	int *pSelectedSites = TesterObjects::getProgram()->getSelectedSites();

	status = TesterObjects::getProgram()->getStatus();
	if (status != EVXA::OK) {
 // SPR 161384 Klocwork memory leak
  delete pSelectedSites;
		return status;
	}

	int *site_array = new int [numLoadedSites];
	memset(site_array, 0, numLoadedSites * sizeof(int));

	for(int iSite = 0; iSite < numSelectedSites; ++iSite) {

		site_array[iSite] = pSelectedSites[iSite];
	}

	int iSite = 1;
	for (int i = 0; i < iSiteNumSize && iSite < numLoadedSites; ++iSite) {
		if ( iSite == (int)siteNumbers[i] ) {
			site_array[iSite] = 0;
			++i;
		}
	}

	while (site_array[numLoadedSites - 1] == 0) {
		--numLoadedSites;
	}

	status = TesterObjects::getProgram()->setSelectedSites(numLoadedSites, site_array);
	if ( status != EVXA::OK) {
		char err[256];
		sprintf(err, "ERROR in setSelectedSites: %s", TesterObjects::getProgram()->getStatusBuffer());
#ifdef LOG_EVXA
		fprintf(stderr, err);
#endif
		error = err;
		TesterObjects::getProgram()->clearStatus();
	}

#ifdef LOG_EVXA
	fprintf(stderr, "Number of Selected sites = %d, number of Loaded sites = %d\n"
		, TesterObjects::getProgram()->getNumberOfSelectedSites()
		, TesterObjects::getProgram()->getNumberOfLoadedSites());
#endif

	delete [] site_array;
	return status;
}


EVXAStatus Helper::GetEnbDisSites(
						   std::vector< std::map<unsigned int, SiteState> >& siteStatusByTh,
						   std::map<unsigned int, SiteState>& siteStatusMix, bool bNeedMix/* = false*/)
{
	EVXAStatus status;

	std::vector<unsigned int> enabledSites;
	std::vector<unsigned int> disabledSites;
	std::vector<unsigned int> unloadedSites;

	status = Helper::getEnabledDisabledSites(enabledSites,disabledSites,unloadedSites);
	if(status != EVXA::OK) {
		return status;
	}

	int numTh = Helper::getTestheadCount();
	siteStatusByTh.resize(numTh);

	unsigned int uiTh;

	std::vector<unsigned int>::const_iterator pos;
	for ( pos = enabledSites.begin(); pos != enabledSites.end(); ++pos) {
		uiTh = Helper::GetThFromSite(*pos);
		siteStatusByTh[uiTh][*pos] = Selected;

		if (bNeedMix) {
			siteStatusMix[*pos] = Selected;
		}
	}

	for ( pos = disabledSites.begin(); pos != disabledSites.end(); ++pos) {

		if (type == TestExecUtl && *pos == 0) {
			continue;
		}

		uiTh = Helper::GetThFromSite(*pos);
		siteStatusByTh[uiTh][*pos] = Disabled;

		if (bNeedMix) {
			siteStatusMix[*pos] = Disabled;
		}
	}

	for ( pos = unloadedSites.begin(); pos != unloadedSites.end(); ++pos) {

		if (type == TestExecUtl && *pos == 0) {//??
			continue;
		}

		uiTh = Helper::GetThFromSite(*pos);
		siteStatusByTh[uiTh][*pos] = Unloaded;

		if (bNeedMix) {
			siteStatusMix[*pos] = Unloaded;
		}
	}

	return EVXA::OK;
}



EVXAStatus Helper::getLoadedProgram(std::string& prog_name)
{
	std::string jobName = "";

	ProgramControl * pProgram = TesterObjects::getProgram();
	pProgram->clearStatus();

	jobName = pProgram->getProgramPath();

	if ( pProgram->getStatus() != EVXA::OK) {
		return pProgram->getStatus();
	}

	prog_name = jobName;
	return EVXA::OK;
}



EVXAStatus Helper::requestStop(std::string& error)
{
	EVXAStatus status =  EVXA::OK;

	ProgramControl* pProgram = TesterObjects::getProgram();

	pProgram->clearStatus();

	if(Helper::type == TestExecUtl) {
		if (!Control::getInstance()->isManualRobot() ){
			status = pProgram->faprocInvoke("End Lot", "wait_end_DUT_test");
		}else{
			Helper::m_eResetType = FromStop;
			status = pProgram->reset();
		}
	}


	if (status != EVXA::OK) {
		char err_msg[256];
		sprintf(err_msg,"ERROR Program Stop: %s\n", pProgram->getStatusBuffer());
		Frame::getInstance()->showError(err_msg);
		pProgram->clearStatus();
		error = err_msg;
		return status;
	}

	bSelectLoop = false;

	error = "";
	return EVXA::OK;
}

bool Helper::IsTesterAttached() { return bAttached;}

void Helper::SetTesterAttached(bool bAttach){ bAttached = bAttach;}

bool Helper::IsConnectToImaServer() { return bConnectedToIMAServer;}


void Helper::SetAllStreams()
{
	TestheadConnection* testhead = TesterObjects::getInstance()->m_pThConnection;

	char* clientName = TesterObjects::getInstance()->getClientName();
	EV_IO_TYPE io_type = TesterObjects::getInstance()->m_pEvxio->getIOType();
	char err_msg[256];

	testhead->clearStatus();

	EVXAStatus status = testhead->setStreams(clientName,
								  io_type,
								  DFLT_DV_STRM_LIST);

	if (status !=  EVXA::OK) {
		sprintf( err_msg,
				 "Modifying client \"%s\":\n   %s",
				 clientName,
				 testhead->getStatusBuffer());
		Frame::getInstance()->fatalError(err_msg);
	}

}

bool Helper::HandleCwdStatus(EVXAStatus status)
{
	if(status != EVXA::OK) {

		if (status == EVXA::DMD_RI_CONNECTION_LOST ||
			status == EVXA::DMD_RI_SOCKET_ERROR) {
			return false;
		} else
			if (status == EVXA::DMD_RI_TEST_EXECUTIVE_ERROR) {
			std::string errorMessage("Unable to set remote working directory:\n\n");
			errorMessage += TesterObjects::getProgram()->getStatusBuffer();
			::wxMessageBox(errorMessage.c_str(), errorString,wxICON_ERROR|wxOK, Frame::getInstance());
			return false;
		} else if (status == EVXA::DMD_RI_UNKNOWN_ERROR) {
			Frame::getInstance()->fatalError(TesterObjects::getProgram()->getStatusBuffer());
			return false;
		}
	}
	return true;
}



void Helper::HandleErrorStatus(EVXAStatus status, std::string error)
{
	if (status == EVXA::DMD_RI_CONNECTION_LOST ||
		status == EVXA::DMD_RI_SOCKET_ERROR ||
		status == EVXA::DMD_RI_UNKNOWN_ERROR  ) {
		Frame::getInstance()->fatalError(error);
	}else if(status != EVXA::OK){
		Frame::getInstance()->showError(error);
	}
}


void Helper::HandleDialogErrorStatus(wxDialog* pDlg, EVXAStatus status, std::string error)
{
	if (status == EVXA::DMD_RI_CONNECTION_LOST ||
		status == EVXA::DMD_RI_SOCKET_ERROR) {
		pDlg->EndModal(wxID_CANCEL);
	} else
		if (status == EVXA::DMD_RI_TEST_EXECUTIVE_ERROR) {
		::wxMessageBox(error.c_str(), errorString,
					   wxICON_ERROR|wxOK, Frame::getInstance());
	} else if (status == EVXA::DMD_RI_UNKNOWN_ERROR) {
		Frame::getInstance()->fatalError(error);
	}
}

std::string Helper::getDefaultFileSpec(const std::string& jobName,
 const std::string& lotId)
{
	std::string fileName("Job_");
	if (jobName.empty() == true) {
		fileName += "Unknown";
	} else {
#if defined(_MSC_VER)
		if (jobName.rfind('/') != std::string::npos) {
			fileName += jobName.substr(jobName.rfind('/') + 1);
		} else if (jobName.rfind('\\') != std::string::npos) {
			fileName += jobName.substr(jobName.rfind('\\') + 1);
		} else {
			fileName += jobName;
		}
#else
		fileName += ::basename(const_cast<char*>(jobName.c_str()));
#endif
	}
	fileName += "_LotID_";
	if (lotId.empty() == true) {
		fileName += "Unknown";
	} else {
		fileName += lotId;
	}
	time_t t;
	::time(&t);
    tm t1;
	struct tm *now = localtime_r(&t, &t1);
	char dateBuf[128];
	::sprintf(dateBuf, "_%d-%02d-%02d_%02d%02d", now->tm_year + 1900,
	  now->tm_mon + 1, now->tm_mday, now->tm_hour, now->tm_min);
	fileName += dateBuf;
	const char *illegalChars = " :";
	std::string::size_type pos = fileName.find_first_of(illegalChars);
	while (pos != std::string::npos) {
		fileName[pos] = '_';
		pos = fileName.find_first_of(illegalChars, pos);
	}
	return fileName;
}

TestExecType Helper::GetTypeFromExt(const char* pExt)
{
	if( ::strcasecmp(pExt, "una") == 0 )
	return TestExecUtl;

	return TestExecUnknown;
}


void Helper::SetDatalogFilter(EVX_Filter filter)
{
	EVXAStatus status;
	ProgramControl *pProgram = TesterObjects::getInstance()->m_pProgram;

	pProgram->clearStatus();
	status = pProgram->setDatalog(filter);
	if (status != EVXA::OK)
		//display_program_error_status(program->getStatusBuffer());
		Frame::getInstance()->fatalError(pProgram->getStatusBuffer());

}


// check all unknow arguments before propagate to envif to see if it really is
// an envif command line argument
// args -- command line argument list of optool
// args_index -- index for argument list of optool
// max_args   -- total number of arguments of optool
// envif_args -- arguments to propagate to envif
// envif_args_index -- index of envif arguments
int Helper::verify_commandline_for_envif( char* args[], int* args_index,
										 int max_args, char** envif_args,
										 int envif_args_index )
{
   if(( strcmp( args[*args_index], "-datalog" ) == 0 ) ||
	  ( strcmp( args[*args_index], "@datalog" ) == 0 ))
   {
	  envif_args[envif_args_index] = new char[9];
	  strcpy( envif_args[envif_args_index], "-datalog" );
	  envif_args[envif_args_index+1] = new char[9];
	  if((( *args_index + 1 ) < max_args ) &&
		 ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
	  {
		 *args_index += 1;
		 if(( strcmp( args[*args_index], "off" ) == 0 ) ||
			( strcmp( args[*args_index], "on" ) == 0 ) ||
			( strcmp( args[*args_index], "fail" ) == 0 ))
		 {
			strcpy( envif_args[envif_args_index+1], args[*args_index] );
			return 2;
		 }
	  }
	  strcpy( envif_args[envif_args_index+1], "off" );
	  return 2;
   }
   else if(( strcmp( args[*args_index], "-tpaflag" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@tpaflag" ) == 0 ))
   {
	  envif_args[envif_args_index] = new char[9];
	  strcpy( envif_args[envif_args_index], "-tpaflag" );
	  envif_args[envif_args_index+1] = new char[7];
	  if((( *args_index + 1 ) < max_args ) &&
		 ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
	  {
		 *args_index += 1;
		 if(( strcmp( args[*args_index], "load" ) == 0 ) ||
			( strcmp( args[*args_index], "demand" ) == 0 ))
		 {
			strcpy( envif_args[envif_args_index+1], args[*args_index] );
			return 2;
		 }
	  }
	  strcpy( envif_args[envif_args_index+1], "demand" );
	  return 2;
   }
   else if(( strcmp( args[*args_index], "-storedstate" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@storedstate" ) == 0 ))
   {
	  envif_args[envif_args_index] = new char[13];
	  strcpy( envif_args[envif_args_index], "-storedstate" );
	  envif_args[envif_args_index+1] = new char[4];
	  if((( *args_index + 1 ) < max_args ) &&
		 ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
	  {
		 *args_index += 1;
		 if(( strcmp( args[*args_index], "off" ) == 0 ) ||
			( strcmp( args[*args_index], "on" ) == 0 ))
		 {
			strcpy( envif_args[envif_args_index+1], args[*args_index] );
			return 2;
		 }
	  }
	  strcpy( envif_args[envif_args_index+1], "off" );
	  return 2;
   }
   else if(( strcmp( args[*args_index], "-paramcheck" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@paramcheck" ) == 0 ))
   {
	  envif_args[envif_args_index] = new char[12];
	  strcpy( envif_args[envif_args_index], "-paramcheck" );
	  envif_args[envif_args_index+1] = new char[4];
	  if((( *args_index + 1 ) < max_args ) &&
		 ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
	  {
		 *args_index += 1;
		 if(( strcmp( args[*args_index], "off" ) == 0 ) ||
			( strcmp( args[*args_index], "on" ) == 0 ))
		 {
			strcpy( envif_args[envif_args_index+1], args[*args_index] );
			return 2;
		 }
	  }
	  strcpy( envif_args[envif_args_index+1], "off" );
	  return 2;
   }
   else if( strcmp( args[*args_index], "-AutoProfiler" ) == 0 )
   {
	  envif_args[envif_args_index] = new char[ strlen( args[*args_index] ) + 1];
	  strcpy( envif_args[envif_args_index], args[*args_index] );
	  if((( *args_index + 1 ) < max_args ) &&
		 ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
	  {
		 *args_index += 1;
		 envif_args[envif_args_index+1] = new char[ strlen( args[*args_index] ) + 1];
		 strcpy( envif_args[envif_args_index+1], args[*args_index] );
		 return 2;
	  }
	  return 1;
   }
   //pass -nopattern to envif
   else if ( strcmp( args[*args_index], "-nopattern" ) == 0 )
   {
	   envif_args[envif_args_index] = new char[ strlen( args[*args_index] ) +1];
	   strcpy( envif_args[envif_args_index], args[*args_index] );
	   return 1;
   }
   else if(( strcmp( args[*args_index], "-axis" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-bin" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-capture" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-comfiguration" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-package" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-c++test" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-expression" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-flow" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-hardware" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-levels" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-log" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-method" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-microflow" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-objectmanager" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-pattern" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-patternsequence" ) == 0 ) ||
//  		 ( strcmp( args[*args_index], "-photo" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-plotdata" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-plotview" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-spec" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-test" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-trigger" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-wafermap" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-waveform" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-waveformcell" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-diags" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@axis" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@bin" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@capture" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@comfiguration" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@package" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@c++test" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@expression" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@flow" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@hardware" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@levels" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@log" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@method" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@microflow" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@objectmanager" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@pattern" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@patternsequence" ) == 0 ) ||
//  		 ( strcmp( args[*args_index], "@photo" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@plotdata" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@plotview" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@spec" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@test" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@trigger" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@wafermap" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@waveform" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@waveformcell" ) == 0 ) ||
		   ( strcmp( args[*args_index], "@diags" ) == 0 ))
   {
	  envif_args[envif_args_index] = new char[strlen( args[*args_index] )+1];
	  strcpy( envif_args[envif_args_index], args[*args_index]);
	  envif_args[envif_args_index][0] = '-';
	  return 1;
   }
   // argument for led
   else if(( strcmp( args[*args_index], "-o" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-no" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-sp" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nsp" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-dm" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-ndm" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-invisible" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-fd" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nfd" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-b" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nb" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-chku" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nchku" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-chkx" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nchkx" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-fu" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nfu" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-np" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-batch" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nbatch" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-mm" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-cmd" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-dr" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-ndr" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-de" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nde" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-di" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-ndi" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-dp" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-ndp" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-dcd" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-ndcd" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-fsp" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-dsp" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-da" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nda" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-dmr" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-ndmr" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-dmw" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-ndmw" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-tm" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-ntm" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-dsq" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-dpn" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-ndpn" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-ddseg" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nddseg" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-?" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-atl" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-atln" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nobj" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nsave" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-save" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-dwdgt" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-ndwdgt" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-nwiz" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-dtime" ) == 0 ))
   {
	  envif_args[envif_args_index] = new char[strlen( args[*args_index] )+1];
	  strcpy( envif_args[envif_args_index], args[*args_index]);
	  return 1;
   }
   else if(( strcmp( args[*args_index], "-wd" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-sm" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-ato" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-r" ) == 0 ) ||
		   ( strcmp( args[*args_index], "-I" ) == 0 ))
   {
	  envif_args[envif_args_index] = new char[5];
	  strcpy( envif_args[envif_args_index], args[*args_index] );
	  if((( *args_index + 1 ) < max_args ) &&
		 ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
	  {
		 *args_index += 1;
		 int len = strlen( args[*args_index] );
		 envif_args[envif_args_index+1] = new char[len + 1];
		 strcpy( envif_args[envif_args_index+1], args[*args_index] );
		 return 2;
	  }
	  return 1;
   }
   else if (strcmp(args[*args_index], "-isTC") == 0)
   {
	   envif_args[envif_args_index] = new char[6];
	   strcpy(envif_args[envif_args_index], args[*args_index]);
	   return 1;
   }
   else if ( strcmp( args[*args_index], "-debug" ) == 0 ) {

		envif_args[envif_args_index] = new char[7];
		strcpy( envif_args[envif_args_index++], "-debug" );
		return 1;
   }
   else if( strcmp( args[*args_index], "-debug_c" ) == 0 ){
	   envif_args[envif_args_index] = new char[7];
	   strcpy( envif_args[envif_args_index++], "-debug" );
	   return 1;
   }
   else if( strcmp( args[*args_index], "-compile" ) == 0 ){
	   envif_args[envif_args_index] = new char[9];
	   strcpy( envif_args[envif_args_index++], "-compile" );
	   return 1;
   }
   else if( strcmp( args[*args_index], "-tpra" ) == 0 ){
	   envif_args[envif_args_index] = new char[6];
	   strcpy( envif_args[envif_args_index++], "-tpra" );
        if((( *args_index + 1 ) < max_args ) &&
		    ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
	    {
		 *args_index += 1;
		 envif_args[envif_args_index] = new char[ strlen( args[*args_index] ) + 1];
		 strcpy( envif_args[envif_args_index], args[*args_index] );
         tpra_file = args[*args_index] ?: "";
		 return 2;
	    }
	   return 1;
   }
   return 0;
}

void Helper::CleaUnknownArgs()
{
	if( unknown_args )
	{
		int i = 0;
		while( unknown_args[i] != 0 )
		{
			delete[] unknown_args[i];
			unknown_args[i] = NULL;
			i++;
		}
		delete[] unknown_args;
		unknown_args = NULL;
	}

}
// 151889
bool Helper::parse_command_line(int argc, char* argv[], std::string& loadPath)
{
	for ( int ii = 1; ii < argc; ii++ ) {
		int n = strlen( argv[ii] );
		if (( n == 1 ) && ( *argv[ii] == '-' )) continue; // ignore "-"

		if ( strncmp( argv[ii], "--help", n ) == 0 ||
			 strncmp( argv[ii], "-h", n ) == 0 ){
			return printHelp();
		}else
		if ( strncmp( argv[ii], "--version", n ) == 0 ||
			 strncmp( argv[ii], "-v", n ) == 0 ){

			std::cout << "Version ID: " << CCASE_ID_STR << std::endl;
			std::cout << "Baseline: " << BASELINE << std::endl;
			return false;

		}
		// launcher will send the -kill when we're done in qualification mode 151889 MEM 2014-02-17		
		else if ((strncmp( argv[ii], "-kill", n ) == 0) ||      
			 (strncmp( argv[ii], "--kill", n ) == 0) ||
			 (strncmp( argv[ii], "-k", n ) == 0 )){
		  bForceClosing = true;
		} 
		 // -load the program "/..." 
		else if( (strncmp( argv[ii], "-load", n) == 0) ||   // load the program 151889 MEM 2014-02-17
			 (strncmp( argv[ii], "--load", n) == 0))
		{
		 if((( ii+1 ) < argc ) && ( *argv[ii+1] != '-' ))
		   {
			 loadPath =  argv[++ii];
		   }
		   else
		   {
			   fprintf( stderr, "oicu: Warning: No program argument was found for the -load command. Ignored.\n");
		   }
		}
         // launcher will send the -launcher "/..." command so that we can restart launcher when we're
         // done.
		else if( (strncmp( argv[ii], "-launcher", n) == 0) ||   // invoke launcher on exit 151889 MEM 2014-02-17
			 (strncmp( argv[ii], "--launcher", n) == 0) )
		{
		 if((( ii+1 ) < argc ) && ( *argv[ii+1] == '/' ))
		   {
			 launcher_commands =  argv[++ii];
			 launcher_commands += " &"; // make sure that oicu can die without having to wait for launcher
		   }
		   else
		   {
			   fprintf( stderr, "oicu: Warning: No arguments found for the -launcher command. Ignored.\n");
		   }
		}
		else
		{
		    if ( num_unknown_args == 0 ) unknown_args = new char*[argc - ii + 3];  // add 1 for -noErrorTool, 1 for -oicu, and 1 for NULL for end of argv.

			int good = Helper::verify_commandline_for_envif( argv, &ii, argc, unknown_args,
													 num_unknown_args );
			if ( good > 0 ) num_unknown_args += good;
			else {

				if (ii + 1 == argc && *argv[ii] != '-' ) {
					loadPath = argv[ii];
				} else {
					fprintf( stderr, "oicu: Warning: Unknown option [%s] "
						 "ignored.\n", argv[ii] );
				}
			}

		}
	}

	// Add -noErrorTool to arguments to envif for load.
	if (getenv("OICU_START_ERRORTOOL") == NULL) {
	    const char * noetool = "-noErrorTool";
	    int elen = strlen(noetool) + 1;
	    if( unknown_args ) {
		unknown_args[num_unknown_args] = new char[elen];
		strcpy(unknown_args[num_unknown_args], noetool);
		num_unknown_args++;
	    }
	    else {
		int num_args = 3; // 1 for etool, 1 for -oicu, 1 for NULL
		num_unknown_args = 0;
		unknown_args = new char*[num_args];
		unknown_args[num_unknown_args] = new char[elen];
		strcpy(unknown_args[num_unknown_args], noetool);
		num_unknown_args++;
	    }
	}

	// Add -oicu to arguments to envif for load
	const char * oicu_str = "-oicu";
	int elen = strlen(oicu_str) + 1;
	if( unknown_args ) {
	    unknown_args[num_unknown_args] = new char[elen];
	    strcpy(unknown_args[num_unknown_args], oicu_str);
	    num_unknown_args++;
	    unknown_args[ num_unknown_args ] = (char*)0;
	}
	else {
	    int num_args = 2; // 1 for -oicu, 1 for NULL
	    num_unknown_args = 0;
	    unknown_args = new char*[num_args];
	    unknown_args[num_unknown_args] = new char[elen];
	    strcpy(unknown_args[num_unknown_args], oicu_str);
	    num_unknown_args++;
	    unknown_args[num_unknown_args] = (char*)0;	    
	}
	
	return true;
}

bool Helper::printHelp()
{
	std::cout << "Usage:" << std::endl;
	std::cout << "  oic [options] | [<job path>]" << std::endl
	  << std::endl;
	std::cout << "  Options:" << std::endl;
	std::cout << "  --help  			-h  			  Displays this information" << std::endl;
	std::cout << "  --version   		-v  			  Display version" << std::endl;
	std::cout << "  --kill              -k                Do not reconfirm request to exit tool" << std::endl;
	std::cout << "  --launcher          -l                Restart launcher with supplied commands" << std::endl;
	return false;
}

void Helper::GetTesterName(std::string& hostName)
{
	char* pchTesterName = getenv("LTX_TESTER");
	if (!pchTesterName) {
		char err_msg[] = "The \"LTX_TESTER\" environment variable is undefined!";
		Frame::getInstance()->fatalError(err_msg);
	}

	hostName = pchTesterName;

}

// -h- int parse_progress_message(const char *msg, **parsed_msg)
//
// Certain state notifications generate messages of the form "<pct>; <msg>",
// where <pct> represents the percentage of the current operation that has
// been completed so far, and <msg> is an accompanying text message..  This
// routine parses these messages, returning the percent value and setting
// *parsed_msg to point to the accompanying message.  If the input string
// doesn't begin with a legitimate percent value or contains no delimiter
// (";"), we return -1.
int Helper::parse_progress_message(const char *msg, char **parsed_msg)
{
	signed int pct;
	char *tmp, *tmp2;

	*parsed_msg = (char *)msg;

	if (msg == NULL)
		return -1;

	pct = strtol(msg, &tmp, 10);

	if (tmp == msg) 					  // no integer value found
		return -1;
	else
	{
		if (!(tmp2 = strchr(tmp, ';')))   // no delimiter found
			return -1;
		else
			while (*tmp2 == ';' || isspace(*tmp2))
				tmp2++; 				  // skip over delimiter and space
	}

	*parsed_msg = tmp2;

	if (pct > 100)
		pct = 100;
	if (pct < 0)
		pct = 0;

	return (int)pct;
}

void Helper::UpdateProgressBar(const char *msg1, const char *msg2)
{
	lockGui();
	Frame::getInstance()->update_progress_bar(msg1, msg2);
	unlockGui();
}



void Helper::handleEndOfStop()
{
#ifdef LOG_EVXA
	fprintf(stderr, "handleEndOfStop\n");
#endif

	m_RobStartCount = 0;

	if ( !m_bFrameClosing && Control::getInstance()!= 0) {
	        lockGui();
		Control::getInstance()->setAction(Control::RunStopped);
		unlockGui();
	}

	m_runStatus = Helper::RunStopped;
}

void Helper::handleRunPaused()
{
    lockGui();
    Control::getInstance()->setAction(Control::Paused);
    m_runStatus = Helper::RunPaused;
    unlockGui();
}

void Helper::handleRunResumed()
{
	wxCommandEvent e(EVT_STARTTIMER, wxID_ANY);
	SiteStatus::getInstance()->GetEventHandler()->AddPendingEvent(e);

	lockGui();
	Control::getInstance()->setAction(Control::Running);
	unlockGui();
	m_runStatus = Helper::RunContinued;

}

