//-----------------------------------------------------------------------------
/*
 * (c) Copyright 2003-2006 Credence Systems Corporation, Inc.
 * This computer program includes Confidential, Proprietary Information
 * and is a trade secret of Credence Systems Corporation. All use, disclosure, and/or
 * reproduction is prohibited unless authorized in writing by an officer
 * of Credence Systems Corporation. All Rights Reserved.
 */
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//
// This is a small program to demonstrate the use of the Sapphire Common
// Access Port (CAP) interface for controlling the tester.
//
// It shows how to connect to a tester, load and run a test program, and
// set and get global variables. Note that this is only a very small part
// of what is possible with the CAP interface.
//
// The program is written as a console application, using C style functions
// rather than classes for simplicity. CAP can be used from C++, Java and
// Python.
//
//-----------------------------------------------------------------------------

#ifdef _WINDOWS
// Make sure we have the afx versions now.
#include "stdafx.h"
// #include <windows.h>	// basic windows system calls
#include <WinInet.h>	// Internet library, for connecting to the Orion process
#include <iostream>		// for console I/O
#include <tchar.h>		// for _T() macro for Unicode-independence
#include <atlbase.h>	// for CA2CT macro
#else
#include <unistd.h>
#include <strings.h>
#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <errno.h>
#include <pthread.h>
#endif

#include "curi_manager.h"
#include "production_manager_intern.h"
#include "Error.h"
#include "ResultConsumer.h"

#ifdef _USE_XTOS_PLUGINS_
#include <CorbaCapArea_if.h>
#endif

#include <algorithm>
#include <tlhelp32.h>


#ifdef _DEBUG
#define new DEBUG_NEW
#endif


using namespace Sapphire::CAP;

// Declarations of static global variables
//! The Corba Object Request Broker (top level reference to Corba system)
static CORBA::ORB_var orbV = CORBA::ORB::_nil();
static orbV_index = 0;
//! The Corba Portable Object Adaptor (used by Corba server classes)
static PortableServer::POA_var poa = PortableServer::POA::_nil();
//-----------------------------------------------------------------------------
//
// Constructor.
//
//-----------------------------------------------------------------------------
production_manager::production_manager(std::string& status, long& statusCode, std::string& programState) : m_status(status), m_statusCode(statusCode), m_programState(programState),
m_pOrion(Sapphire::Orion::Entrance::_nil()),
m_pOrionTPShell(Sapphire::Orion::OrionArea::_nil()),
m_pCap(CommonAccessPort::_nil()),
m_pCorbaCap(CapArea::_nil()),
m_pResultConsumer(NULL),
m_attached(false),
m_pMgr(PortableServer::POAManager::_nil()),
m_testProgramExeID(0),
m_CapIOR_Str("")
{
	m_resultConsumerThread = NULL;
	m_resultConsumerThreadID = 0;
	m_enableTP_IO_Win = false;
	m_resultConsumerID = 0;
	m_didAttachToExisting = false;
	m_inLot = false;
	m_unloadPending = false;
	m_manualExecuteFlow = false;

	buildProcessMap();
#ifdef _USE_XTOS_PLUGINS_
	m_pluginMap.clear();
#endif
	
	char buf[256]; sprintf(buf, "INTERNAL_RESULT_CONSUMER_MUTEX_CTRL_%d", (unsigned int) time(NULL));
    m_haveResultConsumerMutex = ((m_resultConsumerMutex = CreateMutex(NULL, FALSE, buf)) != NULL);
}

//-----------------------------------------------------------------------------
//
// Destructor. This unloads the test program. Doing this in the destructor makes sure
// the test program process is killed under all circumstances.
//
//-----------------------------------------------------------------------------
production_manager::~production_manager()
{
	// Unload the test program. This is done by quitting the Test Program process
	// that we created earlier. To load a different program it is necessary to kill
	// the test program process and create a new one.
//	if ( !CORBA::is_nil(m_pCap) && !m_attached )
//	{
//		KillTp();
//		std::cout << "Killed the test program process" << std::endl;
//	}
	if (m_haveResultConsumerMutex) {CloseHandle(m_resultConsumerMutex); m_haveResultConsumerMutex = false;} 
	OrbStop();
}


//-----------------------------------------------------------------------------
//
// This function connects to the Orion process, which must already be running.
//
// This function sets up the m_OrionIOR and m_pOrion member variables.
//
// Parameters:
// IPaddress - IP address of the tester to connect to. Either a name or a
//             numeric address ("nn.nn.nn.nn") can be used. "localhost"
//             means the same machine that this program is running on.
// port      - port number to connect to. For Orion, this is usually 6620.
//             The parameter is provided to allow for the case when more than
//             one Orion process is running on a single system.
// Returns:
// true if successful, false if an error occurs
//
//-----------------------------------------------------------------------------
bool production_manager::ConnectToOrion(const std::string& IPaddress, unsigned long port, std::string& releasePath)
{
	bool success = false;

	// To talk to Sapphire we need to get a reference to the Corba interface.
	// This is done by connecting to a well-known socket on the Orion process
	// and sending a request for the IOR of Orion's Corba interface. After that
	// eveything is done through Corba. The socket is not needed any more and
	// can be closed.
	// Orion's socket interface is actually an http server. This makes it very
	// easy to use on platforms like Windows and languages like Java and Python
	// that support an internet connection library.
	// However, there is no such library on Unix as standard, so we use the raw
	// socket interface to send and receive an http message.

#ifdef _WINDOWS
	HINTERNET rootHandle = InternetOpen(_T("production_manager"), INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
	if (rootHandle == NULL)
	{
		m_status = "ERROR: could not initialize Windows Internet library";
		m_statusCode = -1;
	}
	else
	{
		// Set connection timeout to 5 seconds (default is 5 minutes!)
		DWORD timeoutVal = 5000;
		//InternetSetOption(rootHandle, INTERNET_OPTION_CONNECT_TIMEOUT, &timeoutVal, sizeof timeoutVal);
		InternetSetOption(rootHandle, INTERNET_OPTION_RECEIVE_TIMEOUT, &timeoutVal, sizeof timeoutVal);

		char address[100];
		(void)sprintf(address, "http://%s:%d/ior", IPaddress.c_str(), port);
		HINTERNET orionHandle = InternetOpenUrl(rootHandle, CA2CT(address), NULL, 0,
			INTERNET_FLAG_PRAGMA_NOCACHE | INTERNET_FLAG_NO_CACHE_WRITE, 0);
		if (orionHandle == NULL)
		{
			m_status = "ERROR: could not connect to Orion process";
			m_statusCode = -1;
		}
		else
		{
			char iorBuffer[1024];
			DWORD bytesRead;
			BOOL i_status = InternetReadFile(orionHandle, iorBuffer, sizeof iorBuffer, &bytesRead);
			if ( !i_status )
			{
				m_status = "ERROR: failed to read IOR from Orion process";
				m_statusCode = -1;
			}
			else
			{
				iorBuffer[bytesRead] = '\0';
				m_OrionIOR = iorBuffer;
				success = true;
			}
			InternetCloseHandle(orionHandle);
		}
		InternetCloseHandle(rootHandle);
	}
#else // Not _WINDOWS GIL : Clean this up later to use status and statusCode
	int fd = socket(AF_INET, SOCK_STREAM, 0);
	if (fd == -1)
	{
		PrintError("Failed to create socket for Orion connection",
		           strerror(errno), NULL);
	}
	else
	{
		bool ok = true; // will be reset if anything goes wrong
		char ior_buf[1024];
		struct hostent *hostptr = gethostbyname(IPaddress);
		if (hostptr == NULL)
		{
			PrintError("Host name for tester is unknown",
			           IPaddress, NULL);
			ok = false;
		}
		if (ok)
		{
			struct sockaddr_in addr;
			addr.sin_family = AF_INET;
			addr.sin_port = htons(port);
			bcopy((void *)hostptr->h_addr, (void *)&addr.sin_addr,
			      hostptr->h_length);
			int status = connect(fd, (struct sockaddr *)&addr,
			                     sizeof addr);
			if (status == -1)
			{
				PrintError("Could not connect to Orion process",
				           strerror(errno), NULL);
				ok = false;
			}
		}
		if (ok)
		{
			const char *request = "GET /ior HTTP/1.0\r\n\r\n";
			int req_len = strlen(request) + 1;
			int num_bytes = write(fd, request, req_len);
			if (num_bytes != req_len)
			{
				PrintError("Failed to send request for IOR to Orion process",
				           strerror(errno), NULL);
				ok = false;
			}
		}
		if (ok)
		{
			// Read reply from Orion. It will probably arrive in seceral parts,
			// and we ought to parse it properly as http messages.
			// This very crude implementation just carries on reading until we
			// have received at least 50 characters and searches for "IOR:" to
			// pick out the bit we are interested in.
			int total_bytes = 0;
			do
			{
				int num_bytes = recv(fd, &ior_buf[total_bytes], sizeof ior_buf - total_bytes, 0);
				if (num_bytes <= 0)
				{
					PrintError("Failed to read IOR from Orion process",
					           strerror(errno), NULL);
					ok = false;
				}
				else
				{
					total_bytes += num_bytes;
				}
			} while (ok && (total_bytes < 50));
		}
		if (ok)
		{
			char *cp = strstr(ior_buf, "IOR:");
			if (cp != NULL)
			{
				int len = strcspn(cp, " \t\r\n");
				cp[len] = '\0';
				m_OrionIOR = cp;
				success = true;
			}
			else
			{
				PrintError("Invalid IOR received from Orion process",
				           strerror(errno), NULL);
				ok = false;
			}
		}
		(void)close(fd);
	}
#endif // _WINDOWS

	// Convert the stringified form of the Corba interface to an object reference
	// that we can use to make calls on.
	if (success)
	{
		success = false; // will be reset to true if it works
		try
		{
			// Convert the IOR string to the Orion interface object
			const char *p = m_OrionIOR.c_str();
			CORBA::Object_var obj = orbV->string_to_object(m_OrionIOR.c_str());
			m_pOrion = Sapphire::Orion::Entrance::_narrow(obj);
			success = true;

		}
		CATCH_TESTER_EXCEPTIONS("Invalid IOR received from Orion process")
	}

	buildProcessMap(); // Rebuild after attempting to connect.


	if (releasePath.length() < 1) {
	    const DWORD bufLen = 2048;
    	DWORD searchSize;
		char buffer[bufLen], *bPtr;
		searchSize = SearchPath(NULL, "orion", ".exe", bufLen, buffer, &bPtr);
		if ((searchSize > 0) && (searchSize < bufLen)) {
			std::string checkIt(buffer);
			size_t loc = 0;
			if ((loc = checkIt.find("bin\\orion.exe")) != std::string::npos) {
				releasePath = checkIt.substr(0, (loc-1));
			}
		}
	}

	return success;
}

//-----------------------------------------------------------------------------
//
// This function checks if there is already a TestProgram process running on the
// tester. Having two test program processes running on a tester is generally not
// a good idea, as they might both try to control the tester hardware at once.
//
// Orion is in fact rather general purpose - it doesn't handle test program processes
// any differently from other processes. So the way to do this is first to ask
// Orion for a list of all the processes that it has started, and then for each one
// in the list to find out what Corba interfaces it implements - the test program
// is defined by the fact that it implements the CAP interface.
//
// Parameters:
// testProgramProcessId - set to the process ID if a test program process is already
//                        running on the tester, or zero if there is no process running
//
//-----------------------------------------------------------------------------
bool production_manager::CheckExistingTestProgram(std::string& username)
{
	if (!CORBA::is_nil(m_pCap)) return true; // Have one already.
	bool success = false;

    m_testProgramExeID = 0;

	try
	{
		// Get a list of processes that Orion has started
		Sapphire::Orion::OrionArea_var testHeadInterface = m_pOrion->getArea("TestHead");
		Sapphire::lib::util::StringSeq_var processList = testHeadInterface->getSarray("Processes", 0, 0);

		// Each item in the list is a string: <state> <process-id> [<username>]
		int numProcesses = processList->length();
		for (int i = 0; (i < numProcesses) && (m_testProgramExeID == 0); i++)
		{
			char *fullStr = strdup((const char *)processList[i]);
			const char *delim = " \t";
			const char *state = strtok(fullStr, delim);
			int processId = atol(strtok(NULL, delim));
			const char *uName = strtok(NULL, delim);

			// Test Program processes always allocate the test head. Running is not currently
			// implemented, but included for future compatibility
			if ( (strcmp(state, "ALLOCATED") == 0) || (strcmp(state, "RUNNING") == 0) )
			{
				// Check if the process has a CAP interface
				m_pOrionTPShell->setL("ProcessID", processId);
				Sapphire::lib::util::StringSeq_var interfaceList = m_pOrionTPShell->getSarray("Interfaces", 0, 0);
				int numInterfaces = interfaceList->length();
				for (int j = 0; (j < numInterfaces) && (m_testProgramExeID == 0); j++)
				{
					if (strcmp(interfaceList[j], "CAP") == 0)
					{
						// We have found a test program process!
						m_status  = state;
						m_testProgramExeID = processId;
  						success = true;
						username = uName;
						m_didAttachToExisting = true;
					}
				}
			}
			(void)free(fullStr);
		}
	}
	CATCH_TESTER_EXCEPTIONS("Error getting process details from Orion process")

	return success;
}

//-----------------------------------------------------------------------------
//
// This function logs in to the Orion process.
//
// Orion uses the account information we provide when we ask to create a new process.
// The process will run under the specified account.
//
// This function sets up the m_pOrionTPShell member variable.
//
// Parameters:
// domain   - the Windows domain where username is defined (can usually be "").
// username - the name of the Windows user account that the test program process
//            should be run under when it is created by the Orion process.
// password - the password of the account specified by domain and username.
//
//-----------------------------------------------------------------------------
bool production_manager::LogIn(std::string& username, char *password, std::string& domain)
{
	if (CORBA::is_nil(m_pOrion)) return false;
	if (!CORBA::is_nil(m_pOrionTPShell)) return true; // Log in once only

	bool success = false;

	try
	{
		m_pOrionTPShell = m_pOrion->getArea("Shell");
		m_pOrionTPShell->setS("Domain", domain.c_str());
		m_pOrionTPShell->setS("Username", username.c_str());
		m_pOrionTPShell->setS("Password", password);
		m_pOrionTPShell->invoke("ValidatePassword");

//		CORBA::String_var o_relPath = m_pOrionTPShell->getS("ReleasePath");
//		std::string l_relPath((const char *) o_relPath);

		// This "Shell" area is now set up to use this account. It is important
		// to keep the reference and use the same shell area for further operations.

//		m_username = username;
//		m_domain = domain;

		success = true;
	}
	CATCH_TESTER_EXCEPTIONS("Failed to log in to Orion process")

	return success;
}

//-----------------------------------------------------------------------------
//
// This function asks Orion to start a new Test Program process.
// It sets the m_pCap member variable to the CAP interface object of
// the new Test Program process and creates a top-level CAP area specific
// to this application (m_pCorbaCap).
//
//-----------------------------------------------------------------------------
bool production_manager::startResultDaemon(void)
{
	if (m_resultConsumerID) return true; // already have one.
	if (m_didAttachToExisting) return true; // Hoping....
	// if (CheckExistingHelper("ResultDaemon", m_resultConsumerID, status, statusCode)) return true;
	// long procID = 0; // We do not care about the ID
	return StartHelper("ResultDaemon", ".exe", m_resultConsumerID, true);
}

bool production_manager::startApplication(const std::string& theApp, long& processID)
{
    PROCESS_INFORMATION processInfo; // will be cleared by startProcess.
   ZeroMemory( &processInfo, sizeof(PROCESS_INFORMATION) );

	int l_pos = theApp.find_last_of("\\/");
	if (l_pos == std::string::npos) l_pos = 0;
	int r_pos = theApp.find_last_of(".");
	if (r_pos < l_pos) r_pos = std::string::npos;
	std::string l_app = theApp.substr(l_pos, r_pos);
	std::transform(l_app.begin(), l_app.end(), l_app.begin(), tolower);

	std::map<std::string, PROCESS_INFORMATION>::iterator curApp;
	if ((curApp = m_processMap.find(l_app)) != m_processMap.end()) {
		// Check if the process is still running, if not, goto _startApp_,
		// else update processID and return.
		try	{
			HANDLE hProcess = OpenProcess( SYNCHRONIZE, FALSE, curApp->second.dwProcessId );
			if (hProcess) {
				// Process is running, just copy the data and return.
				processID = curApp->second.dwProcessId;
				CloseHandle(hProcess);
				return true;
			}
		}
		catch(...) {
		}
		// If we get to here, then the process is no longer running, so remove the reference.
		m_processMap.erase(curApp);
	}

	if (!_startApp_(l_app, theApp, processInfo)) return false;
	m_processMap[l_app] = processInfo;
	processID = processInfo.dwProcessId;
	return true;
}

bool production_manager::_startApp_(const std::string& appRef, const std::string& theApp, PROCESS_INFORMATION processInfo)
{
#if 0 // Causing crash during launch of ControlTool, changing over to start process.
	return StartHelper(theApp, ".exe", processID, true);
#else
    bool ok = false;
	if (appRef.compare("controltool") == 0) {
		ok = startProcess("ControlTool.exe", NORMAL_PRIORITY_CLASS, processInfo);
	}
	else if (appRef.compare("testprogramio") == 0) {
		// Check if testProgram is loaded first, if not, we cannot start the IO window.
		if (CORBA::is_nil(m_pCorbaCap)) {
			m_status = std::string("WARNING: No Test Program, cannot start IO window");
			m_statusCode = -1;
			return false;
		}
		std::string cmd = "TestProgramIO.exe -Orion ";
		cmd += m_OrionIOR;
		cmd += std::string(" -Process ");
		char buf[256];
		sprintf(buf, "%ld", m_testProgramExeID);
		cmd += std::string(buf);
		ok = startProcess(cmd, NORMAL_PRIORITY_CLASS, processInfo);
	}
	else if (appRef.compare("orion") == 0) {
		ok = startProcess("orion.exe", CREATE_NEW_CONSOLE, processInfo);
	}
	else { // Just try starting the app for now, will add more checks later...
		ok = startProcess(theApp, NORMAL_PRIORITY_CLASS, processInfo);
	}
	return ok;
#endif
}

#ifdef _USE_XTOS_PLUGINS_

typedef CPlugApp* (*L_LPPLUGAPP)();

// bool production_manager::startPlugin(const std::string& thePlugin, CRuntimeClass *theRuntimeClass, CRuntimeClass *theChildFrame, CRuntimeClass *theDockFrame)
bool production_manager::startPlugin(const std::string& thePlugin, CRuntimeClass *theRuntimeClass)
{
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = std::string("WARNING: No Test Program loaded, will not start plugin");
		m_statusCode = -1;
		return false;
	}
#if 0
	if ((theRuntimeClass == NULL) || (theChildFrame == NULL) || (theDockFrame == NULL)) {
		m_status = std::string("ERROR: No MDI Frame passed to startPlugin");
		m_statusCode = -1;
		return false;
	}
#endif

	std::string l_plugin = thePlugin; // Need to pre set with sapphire dir...
	l_plugin += std::string(".dll");
	std::transform(l_plugin.begin(), l_plugin.end(), l_plugin.begin(), tolower);

	std::map<std::string, CPlugApp *>::iterator findPlugin = m_pluginMap.find(l_plugin);

	if (findPlugin != m_pluginMap.end()) return true; // For now, no checks.

	CPlugApp *pPlug = NULL;

	try {
		HINSTANCE hInst = AfxLoadLibrary(l_plugin.c_str());
		if (hInst) {
			L_LPPLUGAPP CreateApp = (L_LPPLUGAPP)::GetProcAddress(hInst, "CreateApp");

			if (CreateApp)
			{
				pPlug = CreateApp();
				if (pPlug) {
					if (theRuntimeClass) pPlug->SetFrameClass(theRuntimeClass);
					else pPlug->SetFrameClass(RUNTIME_CLASS(CFrameWnd));
					
//					pPlug->SetFrameClass(theRuntimeClass);
//					pPlug->SetFrameClass(theChildFrame);
					// pPlug->SetDockingFrameClass(theDockFrame);

					pPlug->InitInstance();
				}
			}
		}
		else
		{
			AfxFreeLibrary(hInst);
		}

		if (pPlug) {
//			pPlug->SetCAP(m_CapIOR_Str.c_str());
//			pPlug->SetCAP(m_pCap);
			// Sapphire::CAP::CapArea_var l_topCap = m_pCap->getArea("CorbaCap");
// 			Sapphire::CAP::CorbaCapArea_var l_CapArea = Sapphire::CAP::CorbaCapArea::_narrow(l_topCap);
#if 1
#if 0
			try {
				Sapphire::CAP::CapClientHelper *pChelper = pPlug->GetCapClientHelper();
			} catch (...) {
				int i = 0;
				i++;
			}
#endif

			Sapphire::CAP::CorbaCapArea_var l_CapArea = Sapphire::CAP::CorbaCapArea::_narrow(m_pCorbaCap);

			try { pPlug->SetCorbaCap(l_CapArea); } 
			catch(Sapphire::lib::error::Basic& err)	{
				int i = 0;
				i++;
			}
			catch(Sapphire::lib::error::Fatal& err) {
				int i = 0;
				i++;
			}
			catch(CORBA::SystemException& err) {
				int i = 0;
				i++;
			}
			catch(CORBA::Exception& err) {
				int i = 0;
				i++;
			}
			catch (...) {
				int i = 0;
				i++;
			}
#endif
			pPlug->SetTestProgramState(TRUE);
			pPlug->OnCmdMsg(pPlug->GetStartupCmdId(), CN_COMMAND, NULL, NULL);
		}
	}
	catch (...) {}

	if (pPlug) m_pluginMap[l_plugin] = pPlug;
	
	return (pPlug == NULL ? false : true);

}
#endif

#if 0
bool production_manager::CheckExistingHelper(const std::string& helperName, long& helperID)
{
	if (CORBA::is_nil(m_pOrion)) {
		// Put in status here later.
		return false;
	}

	bool success = false;

    helperID = 0;

	try
	{
//		Sapphire::lib::util::StringSeq_var processList = m_pOrionTPShell->getSarray("Interfaces",0 ,0);
//		int numProcesses = processList->length();
//		for (int i = 0; (i < numProcesses) && (helperID == 0); i++) {
//			std::string whichProcess((const char *)processList[i]);
//			bool abc = false;
//		}
//		m_pOrionTPShell->setS("InterfaceName", helperName.c_str());
//		bool b = m_pOrionTPShell->getB("IsRunning");
//		helperID = m_pOrionTPShell->getL("ProcessID");
//		if (helperID != 0) success = true;
//		CORBA::String_var iorString = m_pOrionTPShell->getS("IOR"); // Check if it has an IOR...
//		std::string procIOR((const char *) iorString);
//		bool b = (procIOR.length() > 0 ? true : false);
	} catch (...) {
		m_status = "STATUS: Helper application is not running ";
		m_status += helperName;
		m_statusCode = -1;
	}

	return success;
}
#endif

bool production_manager::StartHelper(const std::string& helper, const std::string& helperExt, long& procID, bool sendCapIor, const std::string& extraData)
{
	if (m_OrionIOR.length() < 1) {
		m_status = "ERROR: Do not have a valid Orion IOR to start ";
		m_status += helper;
		m_statusCode = -1;
		return false;
	}



	// First check if there is already one running.

	bool success = false;

	// Start the Test Program Shell process (testProgram.exe)
	std::string commandBuf = std::string("Start ") + helper + helperExt + std::string(" ");
	if (sendCapIor) commandBuf += m_CapIOR_Str + std::string(" ");
	commandBuf += "-orion ";
	commandBuf += m_OrionIOR;
	if (extraData.length() > 0) {
		commandBuf += std::string(" ");
		commandBuf += extraData;
	}

	try
	{
#if 0
		 Sapphire::Orion::OrionArea_var oArea(Sapphire::Orion::OrionArea::_nil());
		if (LogIn(oArea)) {
			// This call starts the process
			procID = oArea->getL(commandBuf.c_str());
			oArea->setS("InterfaceName", helperName.c_str());
			oArea->setL("ProcessID", procID);
			// long testPid = oArea->getL("ProcessID");
			bool b = m_pOrionTPShell->getB("IsRunning");
			success = true;
		}
#else
			procID = m_pOrionTPShell->getL(commandBuf.c_str());
			//m_pOrionTPShell->setS("InterfaceName", helperName.c_str());
			//m_pOrionTPShell->setL("ProcessID", procID);
			//bool b = m_pOrionTPShell->getB("IsRunning");
			success = true;

#endif
	} catch (...) {
		m_status = "ERROR: Unable to start Helper app: ";
		m_status += helper;
		m_statusCode = -1;
	}

	return success;
}


									 
bool production_manager::StartTp(void)
{
	// We do not allow loading if a program already exists.
	if (!CORBA::is_nil(m_pCap)) {
		m_status = "ERROR: Cannot load test program when there is one currently loaded";
		m_statusCode = -1;
		return false;
	}
	if (m_OrionIOR.length() < 1) {
		m_status = "ERROR: Do not have a valid Orion IOR to start TestProgram.exe";
		m_statusCode = -1;
		return false;
	}

	bool success = false;

	// Start the Test Program Shell process (testProgram.exe)
	std::string commandBuf = "Start TestProgram.exe -Orion ";
	commandBuf += m_OrionIOR;

	try
	{
		// This call starts the TestProgram process
		m_testProgramExeID = m_pOrionTPShell->getL(commandBuf.c_str());
		// Note: TPProcessId would be used for connecting
		// to the I/O streams of the test program.
	
		// Get the Test Program's CAP interface. Note: this
		// call waits for the initialization of the Test
		// Program process to be complete.
		m_pOrionTPShell->setL("ProcessID", m_testProgramExeID);
		m_pOrionTPShell->setS("InterfaceName", "CAP");
		CORBA::String_var CapIORString = m_pOrionTPShell->getS("IOR");
		m_CapIOR_Str = std::string((const char *) CapIORString);
		CORBA::Object_var obj = orbV->string_to_object(CapIORString);
		m_pCap = CommonAccessPort::_narrow(obj);

		// If you want to allow other users (different account names) to be able
		// to attach to this test program, you can set "guest attach permission"
		// (see the description in AttachTp below). If you don't do this, only
		// the same user account will be able to attach to it.
		m_pOrionTPShell->setL("ProcessID", m_testProgramExeID);
		m_pOrionTPShell->setB("GuestAttachAllowed", true);
		m_pOrionTPShell->setS("GuestPassword", "somePasswordString"); // optional


		// Create a top-level CorbaCap area. This acts as a container
		// for all the CAP calls we will make. It keeps track of all the
		// CAP areas we create and allocates certain tester resources for
		// the application (the top-level CommonAccessPort is shared by
		// all applications using the test program).
		m_pCorbaCap = m_pCap->getArea("CorbaCap");

		success = true;
	}
	CATCH_TESTER_EXCEPTIONS("Failed to start test program process")

	if (m_enableTP_IO_Win) start_IO_win();

//	startResultDaemon(status, statusCode);

	return success;
}

bool production_manager::enable_IO_window(bool enable)
{
	if (m_enableTP_IO_Win == enable) return m_enableTP_IO_Win;
	if (!enable) stop_IO_win();
	else {
		if (CORBA::is_nil(m_pOrionTPShell)) { // Delayed enable
			m_enableTP_IO_Win = enable;
		} else start_IO_win();
	}
	return m_enableTP_IO_Win;
}


bool production_manager::start_IO_win(void)
{
	bool ok = false;
	if (m_testProgramExeID) {
#if 0
	std::string cmd = "TestProgramIO.exe -Orion ";
	cmd += m_OrionIOR;
		cmd += std::string(" -Process ");
		char buf[256];
		sprintf(buf, "%ld", m_testProgramExeID);
		cmd += std::string(buf);

	m_enableTP_IO_Win = startProcess(cmd, NORMAL_PRIORITY_CLASS);
#else

		long procID;
//		std::string procInfo("-Process ");
//		char buf[256];
//		sprintf(buf, "%ld", m_testProgramExeID);
//		procInfo += std::string(buf);
//		StartHelper("TestProgramIO", ".exe", procID, false, procInfo);
		ok = startApplication("TestProgramIO", procID);
#endif
	}

//	return m_enableTP_IO_Win;
	return ok;
}

bool production_manager::stop_IO_win(void)
{
	m_enableTP_IO_Win = false; // Need to expand this function
	return m_enableTP_IO_Win;
}


//-----------------------------------------------------------------------------
//
// This function attaches to an existing test program process by asking Orion for
// its CAP interface reference.
// It sets the m_pCap member variable to the CAP interface object of
// the new Test Program process and creates a top-level CAP area specific
// to this application (m_pCorbaCap).
//
// XTOS has some security protection for attaching to an existing test program, in
// order to block unwanted uses such as interrupting production runs. This is based
// on the account name of the owner of the process - this is the person who originally
// created it.
//
// First this application must log in to Orion, to identify who we are and validate
// our username and password. The owner of the existing process is always allowed
// to attach to it. By default, "guests" (other users) are not allowed to attach.
// However, the owner of the process can set "guest attach permission", which then allows
// other users to attach to the process. The owner can also optionally define a "guest
// password", which must be supplied by the guest user who is attaching (this is a
// similar system to controlling a remote PC with products like VNC or Timbuktu).
//
// Parameters:
// testProgramProcessId - the process Id of the test program to attach to
// domain               - the Windows domain where username is defined (can usually be "").
// username             - the name of the Windows user account that we are running under.
// password             - the password of the account specified by domain and username.
//
//-----------------------------------------------------------------------------
bool production_manager::AttachTp(std::string& username, char *password, std::string& domain)
{
	if (m_attached) return true;
	m_attached = false; // Over kill due to above if statement, but hey

	try
	{
		// Get the Test Program's CAP interface.
		m_pOrionTPShell->setS("Domain", domain.c_str());
		m_pOrionTPShell->setS("Username", username.c_str());
		m_pOrionTPShell->setS("Password", ""); // this would be the Guest Password
		m_pOrionTPShell->setL("ProcessID", m_testProgramExeID);
		m_pOrionTPShell->setS("InterfaceName", "CAP");
		CORBA::String_var CapIORString = m_pOrionTPShell->getS("IOR");
		m_CapIOR_Str = std::string((const char *)CapIORString);
		CORBA::Object_var obj = orbV->string_to_object(CapIORString);
		m_pCap = CommonAccessPort::_narrow(obj);

		// Create a top-level CorbaCap area. This acts as a container
		// for all the CAP calls we will make. It keeps track of all the
		// CAP areas we create and allocates certain tester resources for
		// the application (the top-level CommonAccessPort is shared by
		// all applications using the test program).
		m_pCorbaCap = m_pCap->getArea("CorbaCap");

		m_attached = true;
	}
	CATCH_TESTER_EXCEPTIONS("Failed to attach to existing test program process")

	if (m_enableTP_IO_Win) start_IO_win();

//	std::string st;
//	long ln;
//	startResultDaemon(st, ln);
	return m_attached;
}

//-----------------------------------------------------------------------------
//
// This function kills the Test Program process.
//
//-----------------------------------------------------------------------------
bool production_manager::KillTp(void)
{
	if (m_inLot)  {
		m_unloadPending = true;
	    return true;
	} else m_unloadPending = false; // clear it out in case.


	if (m_pResultConsumer != NULL)
	{
#if 0
		HANDLE h_rcProcess = 0;

		try
		{
			h_rcProcess = OpenProcess( SYNCHRONIZE, FALSE, m_resultConsumerID );
		} catch (...) {}
#endif
		try
		{

			if (m_haveResultConsumerMutex) releaseResultConsumerMutex();

		}
		CATCH_TESTER_EXCEPTIONS("Could not unsubscribe from results")
		//m_pResultConsumer = NULL;
#if 0
		bool l_isDown = true;

		try {
			if (h_rcProcess) {
				DWORD state = WaitForSingleObject(h_rcProcess, (120 * 1000)); // 2 Mins in miliseconds
				CloseHandle(h_rcProcess);
				if (state == WAIT_TIMEOUT) l_isDown = false;
			}

		}
		catch (...) {}

		if (l_isDown) m_resultConsumerID = 0;
#endif
	}

	try
	{
		HANDLE hProcess = OpenProcess( SYNCHRONIZE, FALSE, m_testProgramExeID );
		m_pCap->quit();

		hProcess = OpenProcess( SYNCHRONIZE, FALSE, m_testProgramExeID );
		if (hProcess) {
			DWORD state = WaitForSingleObject(hProcess, (120 * 1000)); // 2 Mins in miliseconds
			CloseHandle(hProcess);
			if (state == WAIT_TIMEOUT) throw (0); // Go to the info
		}

	}
	CATCH_TESTER_EXCEPTIONS("Could not kill the test program process")

	// m_pMgr->deactivate();
	m_testProgramExeID = 0;

	if (CORBA::is_nil(m_pCorbaCap)) {
		int a = 0;
		a++;
	}

    m_pCorbaCap = CapArea::_nil();
	m_pCap = CommonAccessPort::_nil();
	m_attached = false;
	m_didAttachToExisting = false;
	// m_pMgr = PortableServer::POAManager::_nil();

	return true;
}

//-----------------------------------------------------------------------------
//
// This function asks the Test Program process to load some XML files.
//
// Parameters:
// filePath - the directory path of the files to load, e.g. D:\SysTest\*.xml
// javaDebugMode - whether the Java Test Templates should be debuggable or run in optimized mode which makes the test program run faster
//
//-----------------------------------------------------------------------------
bool production_manager::LoadXml(const std::vector<std::string>& filePaths, bool javaDebugMode)
{
	if (CORBA::is_nil(m_pCorbaCap)) return false;
	if (m_attached) return false; // Already have a program loaded.
	try
	{
		// Ask the Test Program process to load the required xml files
		CapArea_var tp = m_pCorbaCap->getArea("TestProgram");
		try {
			tp->setB("Debug", javaDebugMode);
			for (unsigned idx = 0; idx < filePaths.size(); idx++) {
				std::string cur = filePaths[idx];
				std::string::iterator sIter;
				for (sIter = cur.begin(); sIter != cur.end(); sIter++) if (*sIter == '/') *sIter = '\\';

				std::string::reference lastCh = cur.at((cur.length()-1));
				if (lastCh != '\\') cur += std::string("\\");
				cur += std::string("*.xml");


				tp->setS("FileName", cur.c_str());
				tp->invoke("Load");
			}

			CORBA::String_var tps = tp->getS("TpState");
			m_programState = std::string((const char *)tps);

			m_attached = true;
		} catch (...) { /* Put status in here later */}
		tp->cleanUp();
	}
	CATCH_TESTER_EXCEPTIONS("Failed to load test program")

	startResultDaemon();

	return m_attached;
}

//-----------------------------------------------------------------------------
//
// This function runs a flow and waits for it to finish.
//
// Parameters:
// actionName - the name of the flow in the Test Program to run
//
//-----------------------------------------------------------------------------
bool production_manager::RunFlow(const std::string& actionName)
{
	bool success = false;
	try
	{
		// Start execution of the flow
		CapArea_var tp = m_pCorbaCap->getArea("TestProgram");
		try {
			tp->setS("ActionName", actionName.c_str());
			tp->setD("TimeOut", -1.0);
			tp->invoke("Execute");
			tp->invoke("WaitForCompletion");
			CORBA::String_var tps = tp->getS("TpState");
			m_programState = std::string((const char *)tps);
			success = true;
		} catch (...) {}
		tp->cleanUp();
	}
	CATCH_TESTER_EXCEPTIONS("Failed to start execution of test program flow")

	return success;

}



bool production_manager::RunManualFlow(const std::string& whichFlow)
{
	bool success = false;
	m_manualExecuteFlow = true;
	try
	{
		// Start execution of the flow
		CapArea_var tp = m_pCorbaCap->getArea("TestProgram");
		try {
			CapArea_var siteMask = tp->getObject("LoadedSiteMask");
		    CapArea_var iter = siteMask->getArea("Iterator");
			while (iter->hasNext()) {
				long tSite = iter->getL("Next");
				siteMask->setL("Site", tSite);
			}
			tp->setObject("ExecutedSiteMask", siteMask);

			tp->setS("ActionName", whichFlow.c_str());
			tp->setD("TimeOut", -1.0);
			tp->invoke("Execute");
			//tp->invoke("WaitForCompletion");
			CORBA::String_var tps = tp->getS("TpState");
			m_programState = std::string((const char *)tps);
			success = true;
		} catch (...) {}
		tp->cleanUp();
	}
	CATCH_TESTER_EXCEPTIONS("Failed to start execution of test program flow")

	m_manualExecuteFlow = false;
	return success;

}

//-----------------------------------------------------------------------------
//
// This function prints the name of the currently loaded test program.
// It demonstrates how to obtain the name of the loaded test program.
// A typical use would be to get the name after attaching to an existing test
// program process.
//
// An XTOS test program consists of xml "blocks" that are loaded from xml files.
// The blocks can be split up between different files in any way you want. You can
// put all the blocks in a single file, or each block in a different file, or
// anything in between. In general, the files for a test program do not have to
// all be in the same directory. This all gives rise to a question: what is the
// name of a test program?
// The answer is that XTOS "expects" the main files for a test program to live
// together in a single directory. That directory defines the test program, and
// its path is the test program name. (It is also possible to put files in
// subdirectories, see the user manual for details). The ability to load extra xml
// files from different places is a very useful and powerful feature that allows a
// program to be extended or even modified to support different variants or different
// circumstances, but loading such files does not change the test program name.
// The way this works is that XTOS expects the main part of a test program to be
// loaded using a wildcard specification ("*.xml"). Loading files using a wildcard
// defines the test program name.
//
// This function demonstrates how to get the test program name (path) with the
// getS("Path") cap call. If no test program is loaded (no files have been loaded
// with a wildcard), then getS("Path") will return an empty string. Note that prior
// to XTOS 1.4.2 it used to return the XTOS installation directory however.
//
//-----------------------------------------------------------------------------

bool production_manager::getTpInfo(const std::string& whichInfo, std::string& info)
{
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = std::string("ERROR: CORBA Test Program CAP invalid (getTpInfo : ");
		m_status += whichInfo;
		m_status += std::string(")");
		m_statusCode = -1;
		return false;
	}

	bool ok = false;

	try {
		CapArea_var tp = m_pCorbaCap->getArea("TestProgram");
		try {
		    CORBA::String_var tpInfo = tp->getS(whichInfo.c_str());
		    info = std::string((const char *)tpInfo);
    		ok = true;
		} catch (...) {
		    m_status = std::string("ERROR: Failed to get Test Program Info : ");
			m_status += whichInfo;
		    m_statusCode = -1;
		}
		tp->cleanUp();
	} catch (...) {
		m_status = std::string("ERROR: Failed to get Test Program Info : ");
		m_status += whichInfo;
		m_statusCode = -1;
	}
	return ok;
}


bool production_manager::setTpEnv(const std::string& whichEnv, const std::string& env)
{
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = std::string("ERROR: CORBA Test Program CAP invalid (setTpEnv : ");
		m_status += whichEnv;
		m_status += std::string(")");
		m_statusCode = -1;
		return false;
	}

	bool ok = false;

	try {
		CapArea_var envA = m_pCorbaCap->getArea("Environment");
		try {
			// This is a blind set, not a real good idea...
			envA->setS("VariableName", whichEnv.c_str());
			envA->setS("VariableValue", env.c_str());
		    ok = true;
		} catch (...) {
		    m_status = std::string("ERROR: Failed to set Test Program Environment : ");
			m_status += whichEnv;
		    m_statusCode = -1;
		}
		envA->cleanUp();
	} catch (...) {
		m_status = std::string("ERROR: Failed to set Test Program Environment : ");
		m_status += whichEnv;
		m_statusCode = -1;
	}
	return ok;
}


bool production_manager::getTpEnv(const std::string& whichEnv, std::string& env)
{
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = std::string("ERROR: CORBA Test Program CAP invalid (getTpEnv : ");
		m_status += whichEnv;
		m_status += std::string(")");
		m_statusCode = -1;
		return false;
	}

	bool ok = false;

	try {
		CapArea_var envA = m_pCorbaCap->getArea("Environment");
		try {
			// This is a blind set, not a real good idea...
			envA->setS("VariableName", whichEnv.c_str());
			CORBA::String_var envStr = envA->getS("VariableValue");
			env = std::string((const char *)envStr);
		    ok = true;
		} catch (...) {
		    m_status = std::string("ERROR: Failed to get Test Program Environment : ");
			m_status += whichEnv;
		    m_statusCode = -1;
		}
		envA->cleanUp();
	} catch (...) {
		m_status = std::string("ERROR: Failed to get Test Program Environment : ");
		m_status += whichEnv;
		m_statusCode = -1;
	}
	return ok;
}

bool production_manager::setTestBlockParam(const std::string& block, const std::string& token, const std::string& value)
{
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = "ERROR: CORBA Test Program CAP invalid (setTestBlockParam)";
		m_statusCode = -1;
		return false;
	}

	bool ok = false;
	BlockManager_var blockMgr = BlockManager::_nil();
	GenericBlock_var testBlk = GenericBlock::_nil();
	try
	{
		// Get a Block Manager for blocks of type "Test"
		CapArea_var blockMgrArea = m_pCorbaCap->getNamedArea("BlockManager", "Test");
		blockMgr = BlockManager::_narrow(blockMgrArea);
		testBlk = blockMgr->getBlock(block.c_str());
	}
	CATCH_TESTER_EXCEPTIONS("Could not find Test block in the test program")
	if ( !CORBA::is_nil(testBlk) )
	{
		// Get the section for the LotID parameter
		GenericBlock_var section = GenericBlock::_nil();
		try
		{
			Element_var element = testBlk->getElement("Param", token.c_str(), -1);
			section = element->section;
		}
 		CATCH_TESTER_EXCEPTIONS("Could not find parameter in test block")

		if ( !CORBA::is_nil(section) )
		{
			// Read and write the LotId parameter
			try
			{
				// Get LotId
				//Element_var valueElement = section->getElement("Value", "", -1);
				//const char *value =  valueElement->sValue;
				//std::cout << "Read LotId parameter, value = " << (const char *)value << std::endl;
				
				Element element;
				element.name = CORBA::string_dup("Value");
				element.type = STRING_ELEMENT;
				element.sAttribute = CORBA::string_dup("");
				element.sValue = CORBA::string_dup(value.c_str());
				section->setElement(element, -1);
				ok = true;
			}
			CATCH_TESTER_EXCEPTIONS("Failed to set test parameter")
		}
	}
	if ( !CORBA::is_nil(blockMgr) )
	{
		blockMgr->cleanUp();
	}
	return ok;
}


bool production_manager::getTestBlockParam(const std::string& block, const std::string& token, std::string& value)
{
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = "ERROR: CORBA Test Program CAP invalid (setTestBlockParam)";
		m_statusCode = -1;
		return false;
	}

	bool ok = false;
	BlockManager_var blockMgr = BlockManager::_nil();
	GenericBlock_var testBlk = GenericBlock::_nil();
	try
	{
		// Get a Block Manager for blocks of type "Test"
		CapArea_var blockMgrArea = m_pCorbaCap->getNamedArea("BlockManager", "Test");
		blockMgr = BlockManager::_narrow(blockMgrArea);
		testBlk = blockMgr->getBlock(block.c_str());
	}
	CATCH_TESTER_EXCEPTIONS("Could not find Test block in the test program")
	if ( !CORBA::is_nil(testBlk) )
	{
		// Get the section for the LotID parameter
		GenericBlock_var section = GenericBlock::_nil();
		try
		{
			Element_var element = testBlk->getElement("Param", token.c_str(), -1);
			section = element->section;
		}
 		CATCH_TESTER_EXCEPTIONS("Could not find parameter in test block")

		if ( !CORBA::is_nil(section) )
		{
			// Read and write the LotId parameter
			try
			{
				Element_var valueElement = section->getElement("Value", "", -1);
				const char *info =  valueElement->sValue;
				value = std::string((const char *)info);
				ok = true;
			}
			CATCH_TESTER_EXCEPTIONS("Failed to get test parameter")
		}
	}
	if ( !CORBA::is_nil(blockMgr) )
	{
		blockMgr->cleanUp();
	}
	return ok;
}

bool production_manager::OrbStart(void)
{
	if (!CORBA::is_nil(orbV)) {

		// Attach this class to a manager

		if (!CORBA::is_nil(m_pMgr)) return true; // Not sure how this would happen.... review later
		try {
			m_pMgr = poa->the_POAManager();
		} catch (...) {
			m_pMgr = PortableServer::POAManager::_nil();
			m_status = "ERROR: Failed to get CORBA POA manager";
			return false;
		}

		try {
			m_pMgr = poa->the_POAManager();
			m_pMgr->activate();
		} catch (...) {
			m_status = "ERROR: Failed to get CORBA POA manager";
			return false;
		}

		orbV_index++; // Up the index count in case people are attaching multiple interfaces.
		return true; // Already started, so return
	}

	// No orb was already stared, so set the first orb access up.
	int argc = 0;
	char *argv[] = { "" };
	orbV = CORBA::ORB_init(argc, argv, "omniORB3");
	if (CORBA::is_nil(orbV)) {
		m_status = "ERROR: Failed to initialize CORBA ORB";
		return false;
	}

	CORBA::Object_var obj;
	try {
	    obj = orbV->resolve_initial_references("RootPOA");
	} catch (...) {
		m_status = "ERROR: Failed to resolve CORBA RootPOA";
		orbV->destroy();
		orbV = CORBA::ORB::_nil();
		return false;
	}

	try {
		poa = PortableServer::POA::_narrow(obj);
	} catch (...) {
		m_status = "ERROR: Failed to narrow CORBA poa";
		orbV->destroy();
		orbV = CORBA::ORB::_nil();
		return false;
	}

	// Recurse back in to activate the class with the manager.

	return OrbStart();
}

void production_manager::OrbStop(void)
{
//	if (!CORBA::is_nil(m_pMgr)) m_pMgr->deactivate();

	if (!CORBA::is_nil(orbV)) {
	    orbV_index--;
		if (orbV_index < 1) {
			orbV->destroy();
			orbV_index = 0; // Just in case someone else tries to start it again.
		} else orbV_index = 0; // to be extra sure.
	}
}

bool production_manager::getTesterSites(std::vector<long>& sites)
{
	sites.clear();

	bool success = false;

	try
	{
		CapArea_var tp = m_pCorbaCap->getArea("TestProgram");
		CapArea_var siteMask = tp->getObject("LoadedSiteMask");

		CapArea_var iter = siteMask->getArea("Iterator");

		while (iter->hasNext()) {
			long tSite = (long) iter->getL("Next");
			sites.push_back(tSite);
		}
		iter->cleanUp();
		siteMask->cleanUp();
		tp->cleanUp();
		success = true;
	}
	catch (...) {
		m_status = "ERROR: Failed to get tester site information";
		m_statusCode = -1;
	}

	return success;

}

bool production_manager::executeFlow(const std::string& flowName, double timeout, const activeSiteMap& activeSiteInfo, bool mapping)
{
	bool success = false;
	bool haveSites = false;
	// mapping = false; // Just for this...
	try	{
		CapArea_var tp = m_pCorbaCap->getArea("TestProgram");
		BlockManager_var blockMgr = BlockManager::_nil();
		CapArea_var xPosVN = CapArea::_nil();
		CapArea_var yPosVN = CapArea::_nil();

		if (mapping) {
			try {
				CapArea_var blockMgrArea = m_pCorbaCap->getNamedArea("BlockManager", "Device");
				blockMgr = BlockManager::_narrow(blockMgrArea);
				GenericBlock_var mappingBlk = blockMgr->getBlock("");
				Element_var xEquation = mappingBlk->getElement("XPosition", "", -1);
				xPosVN = xEquation->eValue;
				Element_var yEquation = mappingBlk->getElement("YPosition", "", -1);
				yPosVN = yEquation->eValue;

			} catch (...) {
				m_status = "ERROR: Failed to get tester mapping BlockManager (Device)";
				m_statusCode = -1;
				if (!CORBA::is_nil(blockMgr)) blockMgr->cleanUp();
				tp->cleanUp();
				return false;
			}
		}

		CapArea_var siteMask = tp->getObject("LoadedSiteMask");
		CapArea_var iter = siteMask->getArea("Iterator");

		activeSiteMap::const_iterator curSiteInfo;
		while (iter->hasNext()) {
			long tSite = iter->getL("Next");
			if ((curSiteInfo = activeSiteInfo.find(tSite)) == activeSiteInfo.end()) siteMask->setL("ClearSite", tSite);
			else {
				haveSites = true;
				siteMask->setL("Site", tSite);
				if (mapping) {
					try {
						xPosVN->setL("Site",  tSite);
						xPosVN->setD("Value", curSiteInfo->second.x());
						yPosVN->setL("Site",  tSite);
						yPosVN->setD("Value", curSiteInfo->second.y());
					} catch (...) {};
				}
				// Need to find out key for setting retest flag...
			}
		}
		iter->cleanUp();

		if (haveSites) tp->setObject("ExecutedSiteMask", siteMask);
		siteMask->cleanUp();

		// Now start testing.
		if (haveSites) {
			tp->setS("ActionName", flowName.c_str());
			tp->setD("TimeOut", timeout);
			try {
				tp->invoke("Execute");
				try {
					tp->invoke("WaitForCompletion");
					CORBA::String_var tps = tp->getS("TpState");
					m_programState = std::string((const char *)tps);
				} catch (...) {
					m_status = "ERROR: Failed to complete execution of device flow : ";
					m_status += flowName;
					m_statusCode = -1;
				}
			} catch (...) {
				m_status = "ERROR: Failed to execute device flow : ";
				m_status += flowName;
				m_statusCode = -1;
			}
		}

		if (mapping) { // Do I need to cleanUp xPosVN & yPosVN?
			blockMgr->cleanUp();
		}

		tp->cleanUp();
		success = true;
	}
	catch (...) {
		m_status = "ERROR: Failed to get tester site information";
		m_statusCode = -1;
	}

	return success;
}

struct l_resConStruct {
	production_manager *p_pm;
	curi_manager *p_cm;
};

bool production_manager::createResultConsumer(curi_manager *cMgr, std::string& status, long& statusCode)
{
//  For some reason, they have made the destructor virtual private...
//	if (m_pResultConsumer) { delete m_pResultConsumer; m_pResultConsumer = NULL; }
	if (m_pResultConsumer) return true;

	// Time to thread...
	l_resConStruct *threadParam = new l_resConStruct;
	threadParam->p_pm = this;
	threadParam->p_cm = cMgr;

	// We use new so it does not unlock after scoping out of function
	if (m_haveResultConsumerMutex) accessResultConsumerMutex();

	m_resultConsumerThread = (HANDLE)_beginthreadex(NULL, 0, &production_manager::createResultConsumerThread, (void *)threadParam, 0, &m_resultConsumerThreadID);

	return (m_resultConsumerThread != NULL);
}

unsigned __stdcall production_manager::createResultConsumerThread(void *resConPtr)
{
	l_resConStruct *p_rc = (l_resConStruct *) resConPtr;

	p_rc->p_pm->m_pResultConsumer = new CResultConsumer(p_rc->p_pm->m_pCap, p_rc->p_pm->m_pCorbaCap, poa, *(p_rc->p_cm), p_rc->p_pm->resultConsumerID());
	
	if (p_rc->p_pm->m_pResultConsumer == NULL) {
		_endthreadex(0);
	}

	// Here we do scope out lock
	p_rc->p_pm->accessResultConsumerMutex();
	// Wait until master unlocks, then quit.

	try { 
		p_rc->p_pm->m_pResultConsumer->quit();
		p_rc->p_pm->m_pResultConsumer = NULL;
		p_rc->p_pm->m_resultConsumerID = 0;
    } catch (...) {}

	p_rc->p_pm->releaseResultConsumerMutex();


	
	return 0;
}
bool production_manager::startProcess(const std::string& process, long createFlag, PROCESS_INFORMATION& processInfo)
{
//   PROCESS_INFORMATION piProcInfo; 
   STARTUPINFO siStartInfo; 
 // Set up members of the PROCESS_INFORMATION structure. 
 
   ZeroMemory( &processInfo, sizeof(PROCESS_INFORMATION) );
 
// Set up members of the STARTUPINFO structure. 
 
   ZeroMemory( &siStartInfo, sizeof(STARTUPINFO) );
   siStartInfo.cb = sizeof(STARTUPINFO); 
 
// Create the child process. 

   BOOL ok = CreateProcess(
	  NULL, 
      (char *)process.c_str(),           // command line 
      NULL,          // process security attributes 
      NULL,          // primary thread security attributes 
      FALSE,         // handles are inherited 
      createFlag,    // creation flags 
      NULL,          // use parent's environment 
      NULL,          // use parent's current directory 
      &siStartInfo,  // STARTUPINFO pointer 
      &processInfo);  // receives PROCESS_INFORMATION

   return (ok == TRUE ? true : false);
}

bool production_manager::getDestinationSwitchTable(const std::string& datalogID, std::string& switchID)
{
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = "ERROR: CORBA Test Program CAP invalid (getDestinationSwitchTable)";
		m_statusCode = -1;
		return false;
	}
	BlockManager_var blockMgr = BlockManager::_nil();

	try
	{
		// Get a Block Manager for blocks of type "Test"
		CapArea_var blockMgrArea = m_pCorbaCap->getNamedArea("BlockManager", "Datalog");
		blockMgr = BlockManager::_narrow(blockMgrArea);
	}
	catch (...) {
		m_status = "ERROR: Unable to get Datalog block manager (getDestinationSwitchTable)";
		m_statusCode = -1;
		return false;
	}

	try {
		GenericBlock_var dlogBlock = blockMgr->getBlock("");

		Element_var dlogElem = dlogBlock->getElement("Destination", datalogID.c_str(), -1);
		GenericBlock_var dlogSection = dlogElem->section;
		Element_var switchTable = dlogSection->getElement("SwitchTableRef", "", -1);
		switchID = std::string(switchTable->sValue);
				
	}
	catch (...) {
		m_status = "ERROR: Unable to get Destination block (getDestinationSwitchTable) ";
		m_status += datalogID;
		m_statusCode = -1;
		blockMgr->cleanUp();
		return false;
	}
	blockMgr->cleanUp();

	return true;
}
	
bool production_manager::setDatalogSwitchEntry(const std::string& datalogID, const std::string& switchToken, const std::string& switchValue, const std::string& testID)
{
	std::string switchID;

    if (!getDestinationSwitchTable(datalogID, switchID)) return false;
	return setSwitchTableEntry(switchID, switchToken, switchValue, testID);
}

bool production_manager::getDatalogSwitchEntry(const std::string& datalogID, const std::string& switchToken, std::string& switchValue, const std::string& testID)
{
	std::string switchID;

    if (!getDestinationSwitchTable(datalogID, switchID)) return false;
	return getSwitchTableEntry(switchID, switchToken, switchValue, testID);
}

///////////////////////////
bool production_manager::doSwitchTableEntry(bool isSet, const std::string &switchTable, const std::string &testID, const std::string &switchToken, const std::string &setTo, std::string &getFrom)
{
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = "ERROR: CORBA Test Program CAP invalid (getDestinationSwitchTable)";
		m_statusCode = -1;
		return false;
	}
	BlockManager_var blockMgr = BlockManager::_nil();

	try
	{
		// Get a Block Manager for blocks of type "Test"
		CapArea_var blockMgrArea = m_pCorbaCap->getNamedArea("BlockManager", "Datalog");
		blockMgr = BlockManager::_narrow(blockMgrArea);
	}
	catch (...) {
		m_status = "ERROR: Unable to get Datalog block manager (doSwitchTableEntry) ";
		m_status += switchTable;
		m_statusCode = -1;
		return false;
	}

	try {
		GenericBlock_var dlogBlock = blockMgr->getBlock("");
		Element_var switchElem = dlogBlock->getElement("SwitchTable", switchTable.c_str(), -1);

		GenericBlock_var switchSection = switchElem->section;
		Element_var globElem = switchSection->getElement("SwitchList", "", -1);

		GenericBlock_var switchList = globElem->section;
		Element_var switchEntry = switchList->getElement(switchToken.c_str(), "", -1);

		getFrom = std::string(switchEntry->sValue);
		if (isSet) {
			if (getFrom.compare(setTo) != 0) { // only set if different.
				switchEntry->sValue = CORBA::string_dup(setTo.c_str());
				switchList->setElement(switchEntry, -1);
			}
		}
	}
	catch (...) {
		m_status = "ERROR: Unable to get switchTable block (doSwitchTableEntry) ";
		m_status += switchTable;
		m_statusCode = -1;
		blockMgr->cleanUp();
		return false;
	}
	blockMgr->cleanUp();

	return true;
}

///////////////////////////


bool production_manager::setSwitchTableEntry(const std::string& switchTable, const std::string& switchToken, const std::string& switchValue, const std::string& testID)
{
	if (testID.length() > 0) return false; // TestID's are not supported yet.

	std::string unused;
	return doSwitchTableEntry(true, switchTable, testID, switchToken, switchValue, unused);
}

bool production_manager::getSwitchTableEntry(const std::string& switchTable, const std::string& switchToken, std::string& switchValue, const std::string& testID)
{
	if (testID.length() > 0) return false; // TestID's are not supported yet.
	return doSwitchTableEntry(false, switchTable, testID, switchToken, "unused", switchValue);
}

bool production_manager::getDatalogDestinationList(std::vector<std::string>& destList)
{
	try { destList.clear(); } catch (...) {}

	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = "ERROR: CORBA Test Program CAP invalid (getDatalogDestinationList)";
		m_statusCode = -1;
		return false;
	}
	BlockManager_var blockMgr = BlockManager::_nil();

	try
	{
		// Get a Block Manager for blocks of type "Test"
		CapArea_var blockMgrArea = m_pCorbaCap->getNamedArea("BlockManager", "Datalog");
		blockMgr = BlockManager::_narrow(blockMgrArea);
	}
	catch (...) {
		m_status = "ERROR: Unable to get Datalog block manager (getDatalogDestinationList) ";
		m_statusCode = -1;
		return false;
	}

	try {
		GenericBlock_var dlogBlock = blockMgr->getBlock("");
		ElementList_var dlogList = dlogBlock->getElements();

		for (unsigned int i = 0; i < dlogList->length(); i++) {
			Element &elem = dlogList[i];
			if (elem.type == SECTION_ELEMENT) {
				if (strcmp((const char *) elem.name, "Destination") == 0) {
					destList.push_back(std::string((const char *)elem.sAttribute));
				}
			}
		}
	} catch (...) {
		m_status = "ERROR: Unable to get Datalog block manager (getDatalogDestinationList) ";
		m_statusCode = -1;
		return false;
	}

	return true;
}

bool production_manager::setDatalogSampling(const std::vector<production_manager_interface::sampleData>& dlogSampleData)
{
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = "ERROR: CORBA Test Program CAP invalid (setDatalogSampling)";
		m_statusCode = -1;
		return false;
	}
	BlockManager_var blockMgr = BlockManager::_nil();

	try
	{
		// Get a Block Manager for blocks of type "Test"
		CapArea_var blockMgrArea = m_pCorbaCap->getNamedArea("BlockManager", "Datalog");
		blockMgr = BlockManager::_narrow(blockMgrArea);
	}
	catch (...) {
		m_status = "ERROR: Unable to get Datalog block manager (getDestinationSwitchTable)";
		m_statusCode = -1;
		return false;
	}

	try {
		GenericBlock_var dlogBlock = blockMgr->getBlock("");

		Element_var samplingElem = dlogBlock->getElement("Sampling", "", -1);
		GenericBlock_var sampleSettings = samplingElem->section;

		ElementList_var sampleValues = sampleSettings->getElements();


		char buf[256];
		for (unsigned int i = 0, j = 0; ((i < sampleValues->length()) && (j < dlogSampleData.size())) ; i++) {
			Element &elem = sampleValues[i];
			if (elem.type == SECTION_ELEMENT) {
				if (strcmp((const char *) elem.name, "Sample") == 0) {
					GenericBlock_var gv = elem.section;
					Element_var startEntry = gv->getElement("Start", "", -1);
					Element_var stopEntry = gv->getElement("Stop", "", -1);
					Element_var intervalEntry = gv->getElement("Interval", "", -1);
					
					sprintf(buf, "%ld", dlogSampleData[j].start());
					startEntry->sValue = CORBA::string_dup(buf);
					gv->setElement(startEntry, -1);
		
					sprintf(buf, "%ld", dlogSampleData[j].stop());
					stopEntry->sValue = CORBA::string_dup(buf);
					gv->setElement(stopEntry, -1);

					sprintf(buf, "%ld", dlogSampleData[j].interval());
					intervalEntry->sValue = CORBA::string_dup(buf);
					gv->setElement(intervalEntry, -1);

					j++;
				}
			}
		}
	}
	catch (...) {
		m_status = "WARNING: Unable to get Sampling block (setDatalogSampling)";
		m_statusCode = -1;
		blockMgr->cleanUp();
		return false;
	}
	blockMgr->cleanUp();

	return true;
}


bool production_manager::getDatalogSampling(std::vector<production_manager_interface::sampleData>& dlogSampleData)
{
	try { dlogSampleData.clear(); } catch (...) {}

	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = "ERROR: CORBA Test Program CAP invalid (setDatalogSampling)";
		m_statusCode = -1;
		return false;
	}


	BlockManager_var blockMgr = BlockManager::_nil();

	try
	{
		// Get a Block Manager for blocks of type "Test"
		CapArea_var blockMgrArea = m_pCorbaCap->getNamedArea("BlockManager", "Datalog");
		blockMgr = BlockManager::_narrow(blockMgrArea);
	}
	catch (...) {
		m_status = "ERROR: Unable to get Datalog block manager (getDestinationSwitchTable)";
		m_statusCode = -1;
		return false;
	}

	try {
		GenericBlock_var dlogBlock = blockMgr->getBlock("");

		Element_var samplingElem = dlogBlock->getElement("Sampling", "", -1);
		GenericBlock_var sampleSettings = samplingElem->section;

		ElementList_var sampleValues = sampleSettings->getElements();

		for (unsigned int i = 0; i < sampleValues->length(); i++) {
			Element &elem = sampleValues[i];
			if (elem.type == SECTION_ELEMENT) {
				if (strcmp((const char *) elem.name, "Sample") == 0) {
					GenericBlock_var gv = elem.section;
					Element_var startEntry = gv->getElement("Start", "", -1);
					Element_var stopEntry = gv->getElement("Stop", "", -1);
					Element_var intervalEntry = gv->getElement("Interval", "", -1);
					
					unsigned long a, b, c;
					sscanf(startEntry->sValue, "%ld", &a);
					sscanf(stopEntry->sValue, "%ld", &b);
					sscanf(intervalEntry->sValue, "%ld", &c);

					dlogSampleData.push_back(production_manager_interface::sampleData(a, b, c));
				}
			}
		}
	}
	catch (...) {
		m_status = "WARNING: Unable to get Sampling block (setDatalogSampling)";
		m_statusCode = -1;
		blockMgr->cleanUp();
		return false;
	}
	blockMgr->cleanUp();

	return true;
}

bool production_manager::findFlowRefName(const std::string& flowID, std::string& flowRef)
{
	// This is a private function and checks on m_pCorbaCap should be performed before calling
	// this function.

	BlockManager_var blockMgr = BlockManager::_nil();
	GenericBlock_var testProgramBlk = GenericBlock::_nil();

	try
	{
		CapArea_var blockMgrArea = m_pCorbaCap->getNamedArea("BlockManager", "TestProgram");
		blockMgr = BlockManager::_narrow(blockMgrArea);
		testProgramBlk = blockMgr->getBlock("");
	}
	catch (...) {
		return false;
	}

	try {
		Element_var flowElem = testProgramBlk->getElement("Action", flowID.c_str(), -1);
		GenericBlock_var gb = flowElem->section;
		Element_var redir = gb->getElement("FlowRef", "", -1);

		flowRef = std::string(redir->sValue);
	} catch (...) {
		return false;
	}
	return true;
}

bool production_manager::getFlowList(std::vector<std::string>& flowList)
{
	return true;
}

bool populateTestList(const std::string& preStr, const std::string& flowRef, BlockManager_var& bm, std::vector<std::string>& testList)
{
	bool ok = true;
	try {
		GenericBlock_var gb = bm->getBlock(flowRef.c_str());


		ElementList_var flowList = gb->getElements();

		for (unsigned int i = 0; ((i < flowList->length()) && ok); i++) {
			Element &elem = flowList[i];
			if (elem.type == SECTION_ELEMENT) {
				if (strcmp((const char *) elem.name, "Node") == 0) {
					GenericBlock_var egb = elem.section;
					Element_var nodeType = egb->getElement("Type", "", -1);
					if (strcmp("Flow", nodeType->sValue) == 0) {
						std::string newPreStr = preStr;
						newPreStr = std::string((const char *) elem.sAttribute) + std::string(":");
						Element_var newFlowRef = egb->getElement("FlowRef", "", -1);
						std::string whichFlow((const char *) newFlowRef->sValue);
						ok = populateTestList(newPreStr, whichFlow, bm, testList);
					} else if ((strcmp("Entry", nodeType->sValue) != 0) && (strcmp("Exit", nodeType->sValue) != 0)) {
						std::string tName = preStr;
						tName += std::string((const char *) elem.sAttribute);
						testList.push_back(tName);
					}

				}
			}
		}
	} catch (...) {
		ok = false;
	}

	return ok;
}



bool production_manager::getTestList(std::vector<std::string>& testList, const std::string& flowID)
{
	try { testList.clear(); } catch (...) {}

	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = "ERROR: CORBA Test Program CAP invalid (getTestList)";
		m_statusCode = -1;
		return false;
	}
	
	std::string flowRef;

	if (!findFlowRefName(flowID, flowRef)) {
		m_status = "WARNING: Flow ";
		m_status += flowID;
		m_status += std::string(" not found in Device Program XML");
		m_statusCode = -1;
		return false;
	}
	BlockManager_var blockMgr = BlockManager::_nil();
	GenericBlock_var flowBlks = GenericBlock::_nil();
	bool ok = false;

	try
	{
		CapArea_var blockMgrArea = m_pCorbaCap->getNamedArea("BlockManager", "Flow");
		blockMgr = BlockManager::_narrow(blockMgrArea);
		ok = populateTestList("", flowRef, blockMgr, testList);
	}
	catch (...) {
		m_status = "ERROR: Unable to get Test Program block manager (getTestList)";
		m_statusCode = -1;
		ok = false;
	}

	if (!CORBA::is_nil(blockMgr)) blockMgr->cleanUp();
	return ok;
}

//		Sapphire::lib::util::StringSeq_var allBlocks = blockMgr->getSarray("Blocks", 0, 0);

//		int numBlocks = allBlocks->length();
//		for (int i = 0; i < numBlocks; i++)
//		{
//			char *fullStr = strdup((const char *)allBlocks[i]);
//			int abc = 0;
//			(void) free(fullStr);
//		}


#if 1

class l_dlogStruct {
public:
	production_manager *pm;
	const std::string& datalogID;
	const std::string& baseName;
	bool perSite;
	std::string& status;
	long& statusCode;
	bool rc;
	l_dlogStruct(production_manager *pPm, const std::string& ID, const std::string& bName, bool ps, std::string& s, long& sc)
		: datalogID(ID), baseName(bName), status(s), statusCode(sc) { pm = pPm; perSite = ps; rc = false; }
};

bool production_manager::start_datalog(const std::string& datalogID, const std::string& baseName, bool perSite)
{
//	std::cout << "Starting Datalogger... " << datalogID << std::endl;
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = "ERROR: CORBA Test Program CAP invalid (start_datalog)";
		m_statusCode = -1;
		return false;
	}

	l_dlogStruct *ds = new l_dlogStruct(this, datalogID, baseName, perSite, m_status, m_statusCode);

	if (ds == NULL) return false;

	unsigned tID;
    HANDLE th = (HANDLE)_beginthreadex(NULL, 0, &production_manager::start_datalogThread, (void *)ds, 0, &tID);

	WaitForSingleObject( th, INFINITE );
	CloseHandle( th );
	bool ok = ds->rc;
	delete ds;

	return ok;

}

unsigned __stdcall production_manager::start_datalogThread(void *pVoidParam)
{
	l_dlogStruct *ds = (l_dlogStruct *)pVoidParam;

//	std::cout << "Thread Starting Datalogger... " << ds->datalogID << std::endl;

	BlockManager_var blockMgr = BlockManager::_nil();

	try
	{
		// Get a Block Manager for blocks of type "Test"
		CapArea_var blockMgrArea = ds->pm->m_pCorbaCap->getNamedArea("BlockManager", "Datalog");
		blockMgr = BlockManager::_narrow(blockMgrArea);
	}
	catch (...) {
		ds->status = "ERROR: Unable to get Datalog block manager (start_datalog)";
		ds->statusCode = -1;
		ds->rc = false;
		_endthreadex(0);
	}

	std::string fileName(ds->baseName);
	if (ds->perSite) fileName += std::string("{site}");
	// Find out what type this is for filename.
	bool haveFile = false;

	try {
		GenericBlock_var dlogBlock = blockMgr->getBlock("");
		// Check the master enable switch
		Element_var masterEnable = dlogBlock->getElement("MasterEnable", "", -1);
		if (strcmp("ON", (const char *) masterEnable->sValue) != 0) {
			masterEnable->sValue = CORBA::string_dup("ON");
			dlogBlock->setElement(masterEnable, -1);
		}


		Element_var dlogElem = dlogBlock->getElement("Destination", ds->datalogID.c_str(), -1);
		GenericBlock_var dlogSection = dlogElem->section;
		ElementList_var dlogElemList = dlogSection->getElements();
		for (int i = 0; ((i < (int)dlogElemList->length()) && (!haveFile)); i++) {
				Element &elem = dlogElemList[i];
				if (elem.type == SECTION_ELEMENT) {
					if (strcmp((const char *)elem.name, "XML") == 0) {
						fileName += std::string(".xml");
						haveFile = true;
					}
					else if (strcmp((const char *)elem.name, "STANDARD") == 0) {
						fileName += std::string(".log");
						haveFile = true;
					}
					else if (strcmp((const char *)elem.name, "STDF") == 0) {
						fileName += std::string(".stdf");
						haveFile = true;
					}
					else if (strcmp((const char *)elem.name, "TEXT") == 0) {
						fileName += std::string(".txt");
						haveFile = true;
					}
				}
				if (haveFile) {
					Element_var fNameElem = elem.section->getElement("Filename", "", -1);
					fNameElem->sValue = CORBA::string_dup(fileName.c_str());
					elem.section->setElement(fNameElem, -1);
				}
			}
		if (haveFile) {
			try {
				Element_var status = dlogSection->getElement("Status", "", -1);
				status->sValue = CORBA::string_dup("Logging");
				dlogSection->setElement(status, -1);
			} catch (...) { haveFile = false; } // disable the file if we cannot start logging
		}
	}
	catch (...) {
		ds->status = "ERROR: Unable to get/enable Destination block (start_datalog) ";
		ds->status += ds->datalogID;
		ds->statusCode = -1;
		blockMgr->cleanUp();
		return false;
	}
	blockMgr->cleanUp();

	if (haveFile) {
		try {
		    ds->rc = true;
		} catch (...) {
			ds->status = "ERROR: Unable to to enable logging (start_datalog) ";
			ds->status += ds->datalogID;
			ds->statusCode = -1;
		}
	}

	else {
		ds->status = "ERROR: Unable to find file type of Destination block (start_datalog) ";
		ds->status += ds->datalogID;
		ds->statusCode = -1;
	}

	Sleep(2000);
	_endthreadex(0);
	return 0;
}

bool production_manager::stop_datalog(const std::string& datalogID)
{
//	std::cout << "Ending Datalogger... " << datalogID << std::endl;
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = "ERROR: CORBA Test Program CAP invalid (stop_datalog)";
		m_statusCode = -1;
		return false;
	}
	Sleep(2000);

	l_dlogStruct *ds = new l_dlogStruct(this, datalogID, "", false, m_status, m_statusCode);

	if (ds == NULL) return false;

	unsigned tID;
    HANDLE th = (HANDLE)_beginthreadex(NULL, 0, &production_manager::stop_datalogThread, (void *)ds, 0, &tID);

	WaitForSingleObject( th, INFINITE );
	CloseHandle( th );
	bool ok = ds->rc;
	delete ds;

	return ok;
}

unsigned __stdcall production_manager::stop_datalogThread(void *pVoidParam)
{
	l_dlogStruct *ds = (l_dlogStruct *)pVoidParam;

//	std::cout << "Thread Ending Datalogger... " << ds->datalogID << std::endl;
	BlockManager_var blockMgr = BlockManager::_nil();


	try
	{
		// Get a Block Manager for blocks of type "Test"
		CapArea_var blockMgrArea = ds->pm->m_pCorbaCap->getNamedArea("BlockManager", "Datalog");
		blockMgr = BlockManager::_narrow(blockMgrArea);
	}
	catch (...) {
		ds->status = "ERROR: Unable to get Datalog block manager (stop_datalog)";
		ds->statusCode = -1;
		_endthreadex(0);
	}

	try {
		GenericBlock_var dlogBlock = blockMgr->getBlock("");
		// Check the master enable switch
		Element_var dlogElem = dlogBlock->getElement("Destination", ds->datalogID.c_str(), -1);
		GenericBlock_var dlogSection = dlogElem->section;

		Element_var status = dlogSection->getElement("Status", "", -1);
		status->sValue = CORBA::string_dup("Stopped");
		dlogSection->setElement(status, -1);
		ds->rc = true;
	} catch (...) {
		ds->status = "ERROR: Unable to get/disable Destination block (stop_datalog) ";
		ds->status += ds->datalogID;
		ds->statusCode = -1;
	}

	blockMgr->cleanUp();
	_endthreadex(0);
	return 0;
}

#else

bool production_manager::start_datalog(const std::string& datalogID, const std::string& baseName, bool perSite)
{
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = "ERROR: CORBA Test Program CAP invalid (start_datalog)";
		m_statusCode = -1;
		return false;
	}

	BlockManager_var blockMgr = BlockManager::_nil();

	try
	{
		// Get a Block Manager for blocks of type "Test"
		CapArea_var blockMgrArea = m_pCorbaCap->getNamedArea("BlockManager", "Datalog");
		blockMgr = BlockManager::_narrow(blockMgrArea);
	}
	catch (...) {
		m_status = "ERROR: Unable to get Datalog block manager (start_datalog)";
		m_statusCode = -1;
		return false;
	}

	std::string fileName(baseName);
	if (perSite) fileName += std::string("{site}");
	// Find out what type this is for filename.
	bool haveFile = false;
	bool success = false;

	try {
		GenericBlock_var dlogBlock = blockMgr->getBlock("");
		// Check the master enable switch
		Element_var masterEnable = dlogBlock->getElement("MasterEnable", "", -1);
		if (strcmp("ON", (const char *) masterEnable->sValue) != 0) {
			masterEnable->sValue = CORBA::string_dup("ON");
			dlogBlock->setElement(masterEnable, -1);
		}


		Element_var dlogElem = dlogBlock->getElement("Destination", datalogID.c_str(), -1);
		GenericBlock_var dlogSection = dlogElem->section;
		ElementList_var dlogElemList = dlogSection->getElements();
		for (int i = 0; ((i < (int)dlogElemList->length()) && (!haveFile)); i++) {
				Element &elem = dlogElemList[i];
				if (elem.type == SECTION_ELEMENT) {
					if (strcmp((const char *)elem.name, "XML") == 0) {
						fileName += std::string(".xml");
						haveFile = true;
					}
					else if (strcmp((const char *)elem.name, "STANDARD") == 0) {
						fileName += std::string(".log");
						haveFile = true;
					}
					else if (strcmp((const char *)elem.name, "STDF") == 0) {
						fileName += std::string(".stdf");
						haveFile = true;
					}
					else if (strcmp((const char *)elem.name, "TEXT") == 0) {
						fileName += std::string(".txt");
						haveFile = true;
					}
				}
				if (haveFile) {
					Element_var fNameElem = elem.section->getElement("Filename", "", -1);
					fNameElem->sValue = CORBA::string_dup(fileName.c_str());
					elem.section->setElement(fNameElem, -1);
				}
			}
		if (haveFile) {
			try {
				Element_var status = dlogSection->getElement("Status", "", -1);
				status->sValue = CORBA::string_dup("Logging");
				dlogSection->setElement(status, -1);
			} catch (...) { haveFile = false; } // disable the file if we cannot start logging
		}
	}
	catch (...) {
		m_status = "ERROR: Unable to get/enable Destination block (start_datalog) ";
		m_status += datalogID;
		m_statusCode = -1;
		blockMgr->cleanUp();
		return false;
	}
	blockMgr->cleanUp();

	if (haveFile) {
		try {
		    success = true;
		} catch (...) {
			m_status = "ERROR: Unable to to enable logging (start_datalog) ";
			m_status += datalogID;
			m_statusCode = -1;
		}
	}

	else {
		m_status = "ERROR: Unable to find file type of Destination block (start_datalog) ";
		m_status += datalogID;
		m_statusCode = -1;
	}

	Sleep(1000);
	
	return success;
}

bool production_manager::stop_datalog(const std::string& datalogID)
{
	if (CORBA::is_nil(m_pCorbaCap)) {
		m_status = "ERROR: CORBA Test Program CAP invalid (stop_datalog)";
		m_statusCode = -1;
		return false;
	}

	BlockManager_var blockMgr = BlockManager::_nil();
	bool success = false;

	try
	{
		// Get a Block Manager for blocks of type "Test"
		CapArea_var blockMgrArea = m_pCorbaCap->getNamedArea("BlockManager", "Datalog");
		blockMgr = BlockManager::_narrow(blockMgrArea);
	}
	catch (...) {
		m_status = "ERROR: Unable to get Datalog block manager (stop_datalog)";
		m_statusCode = -1;
		return false;
	}

	Sleep(1000);

	try {
		GenericBlock_var dlogBlock = blockMgr->getBlock("");
		// Check the master enable switch
		Element_var dlogElem = dlogBlock->getElement("Destination", datalogID.c_str(), -1);
		GenericBlock_var dlogSection = dlogElem->section;

		Element_var status = dlogSection->getElement("Status", "", -1);
		status->sValue = CORBA::string_dup("Stopped");
		dlogSection->setElement(status, -1);
		success = true;
	} catch (...) {
		m_status = "ERROR: Unable to get/disable Destination block (stop_datalog) ";
		m_status += datalogID;
		m_statusCode = -1;
	}

	blockMgr->cleanUp();
	return success;
}
#endif

void production_manager::buildProcessMap(void)
{
	m_processMap.clear();

	// Lets walk through the list of processes and mark those we want to keep.

	HANDLE hProcessSnap;
	PROCESSENTRY32 pe32;

  // Take a snapshot of all processes in the system.
  hProcessSnap = CreateToolhelp32Snapshot( TH32CS_SNAPPROCESS, 0 );
  if( hProcessSnap == INVALID_HANDLE_VALUE ) return;

  // Set the size of the structure before using it.
  pe32.dwSize = sizeof( PROCESSENTRY32 );

  // Retrieve information about the first process,
  // and exit if unsuccessful
  if(!Process32First( hProcessSnap, &pe32 )) {
	  CloseHandle( hProcessSnap );
	  return;
  }

  int i = 0;
  do {
	  std::string pe_app = std::string(pe32.szExeFile);
	  int l_pos = pe_app.find_last_of("\\/");
	  if (l_pos == std::string::npos) l_pos = 0;
	  int r_pos = pe_app.find_last_of(".");
	  if (r_pos < l_pos) r_pos = std::string::npos;
	  std::string l_app = pe_app.substr(l_pos, r_pos);
	  std::transform(l_app.begin(), l_app.end(), l_app.begin(), tolower);
	  PROCESS_INFORMATION l_pi;
	  ZeroMemory( &l_pi, sizeof(PROCESS_INFORMATION) );
	  if ((l_app.compare("orion") == 0) ||
		  (l_app.compare("controltool") == 0) ||
		  (l_app.compare("testprogramio") == 0)
		  ) l_pi.dwProcessId = pe32.th32ProcessID; // We only collect the process IDs.

	  if (l_pi.dwProcessId != 0) m_processMap[l_app] = l_pi;
  } while (Process32Next(hProcessSnap, &pe32));

  CloseHandle(hProcessSnap);
}
