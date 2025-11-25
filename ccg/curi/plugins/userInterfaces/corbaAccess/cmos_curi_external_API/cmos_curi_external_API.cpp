// cmos_curi_external_API.cpp : Defines the initialization routines for the DLL.
//

#define __CCE_API_DLL_MASTER__


#include "stdafx.h"
#include "cmos_curi_external_API_class.h"
#include "cmos_curi_external_API.h"
#include "ccea_corbaLink.h"
#include <iostream>
#include <vector>
#include <sharedMem.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

bool startCuri(void);

//
//	Note!
//
//		If this DLL is dynamically linked against the MFC
//		DLLs, any functions exported from this DLL which
//		call into MFC must have the AFX_MANAGE_STATE macro
//		added at the very beginning of the function.
//
//		For example:
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//		{
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// normal function body here
//		}
//
//		It is very important that this macro appear in each
//		function, prior to any calls into MFC.  This means that
//		it must appear as the first statement within the 
//		function, even before any object variable declarations
//		as their constructors may generate calls into the MFC
//		DLL.
//
//		Please see MFC Technical Notes 33 and 58 for additional
//		details.
//

// Ccmos_curi_external_APIApp

BEGIN_MESSAGE_MAP(Ccmos_curi_external_APIApp, CWinApp)
END_MESSAGE_MAP()


// Ccmos_curi_external_APIApp construction

Ccmos_curi_external_APIApp::Ccmos_curi_external_APIApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only Ccmos_curi_external_APIApp object

Ccmos_curi_external_APIApp theApp;

// Ccmos_curi_external_APIApp initialization

externalToCuri *curiLink = NULL;

BOOL Ccmos_curi_external_APIApp::InitInstance()
{
	CWinApp::InitInstance();

	startCuri();


	std::string ior(getIOR());

	curiLink = new externalToCuri(ior);

	try {
		curiLink->init();
	} catch (...) {}

	return TRUE;
}

const char mutexID[] = "MUTEX";
const char bridgeWinID[] = "INTERNAL_SEND_MESSAGE_BRIDGE";

bool startCuri(void)
{
	bool boolReturn = false;
	std::string curiMutex("_XTOS_TO_CURI_INTERFACE_MUTEX_");
	std::string curiBridge("_XTOS_TO_CURI_INTERFACE_INTERNAL_SEND_MESSAGE_BRIDGE_");

	HANDLE appMutex;

	if (!(appMutex = CreateMutex(NULL, FALSE, curiMutex.c_str())))
	{
		return false;
	}
	else {
		if (GetLastError() != ERROR_ALREADY_EXISTS) {
			// Release the mutex first so the app can start!
			ReleaseMutex(appMutex);
			CloseHandle(appMutex);

			std::string postCommand("xtos2curi.exe /m ");
			postCommand += curiMutex + std::string(" /b ") + curiBridge;

			// Start the process:

			PROCESS_INFORMATION piProcInfo; 
			STARTUPINFO siStartInfo; 
			// Set up members of the PROCESS_INFORMATION structure. 
			ZeroMemory( &piProcInfo, sizeof(PROCESS_INFORMATION) );
            // Set up members of the STARTUPINFO structure. 
			ZeroMemory( &siStartInfo, sizeof(STARTUPINFO) );
            siStartInfo.cb = sizeof(STARTUPINFO); 

		    // Create the child process. 


			BOOL cp = CreateProcess(
				NULL, 
				((char *)postCommand.c_str()),   // command line 
				NULL,          // process security attributes 
				NULL,          // primary thread security attributes 
				FALSE,         // handles are inherited 
				0,             // creation flags 
				NULL,          // use parent's environment 
				NULL,          // use parent's current directory 
				&siStartInfo,  // STARTUPINFO pointer 
				&piProcInfo);  // receives PROCESS_INFORMATION 


			

			boolReturn = true;
		}
		int maxTry = 10;
		boolReturn = false;
		while (maxTry) {
			HWND hWnd = ::FindWindow(NULL, curiBridge.c_str());
			if (hWnd) { boolReturn = true; maxTry = 0; }
			else { Sleep(500);  maxTry--; }
		}
	}

	return boolReturn;
}

////////////////////// CLASS Implementations /////////////////////////

class cmos::curi::communicationsHelper {
public:
	std::string m_reference;
	std::string m_volatile;
public:
	communicationsHelper(const std::string& whichComm, const std::string& accessID) {
		m_reference = whichComm + std::string(":") + accessID + std::string(":");
		m_volatile = "";
	}
};

cmos::curi::communicationConnection::communicationConnection(const std::string& whichComm, const std::string& accessID)
{
	m_helper = new cmos::curi::communicationsHelper(whichComm, accessID);
}

bool cmos::curi::communicationConnection::write(const std::string& token)
{
	if (curiLink == NULL) return false;

	std::string cmd = m_helper->m_reference + std::string("Write");

	return curiLink->equipmentCommand(cmd, token);
}

bool cmos::curi::communicationConnection::read(std::string& value)
{
	if (curiLink == NULL) return false;

	std::string cmd = m_helper->m_reference + std::string("Read");

	return curiLink->equipmentCommand(cmd, value);
}

const std::string& cmos::curi::communicationConnection::read(void)
{
	m_helper->m_volatile = "FAIL READ";

	if (curiLink == NULL) return m_helper->m_volatile;

	std::string cmd = m_helper->m_reference + std::string("Read");

	curiLink->equipmentCommand(cmd, m_helper->m_volatile);

	return m_helper->m_volatile;
}


bool cmos::curi::communicationConnection::query(const std::string& token, std::string& value)
{
	if (curiLink == NULL) return false;

	std::string cmd = m_helper->m_reference + std::string("Query");

	return curiLink->equipmentCommand(cmd, token, value);
}

const std::string& cmos::curi::communicationConnection::query(const std::string& token)
{
	m_helper->m_volatile = "FAIL QUERY";

	if (curiLink == NULL) return m_helper->m_volatile;

	std::string cmd = m_helper->m_reference + std::string("Query");

	curiLink->equipmentCommand(cmd, token, m_helper->m_volatile);

	return m_helper->m_volatile;
}


bool cmos::curi::communicationConnection::set(const std::string& token, const std::string& value)
{
	if (curiLink == NULL) return false;

	std::string cmd = m_helper->m_reference + std::string("get");

	return curiLink->setS(cmd, value);
}


bool cmos::curi::communicationConnection::get(std::string& value)
{
	if (curiLink == NULL) return false;

	std::string cmd = m_helper->m_reference + std::string("get");

	return curiLink->getS(cmd, value);
}

const std::string& cmos::curi::communicationConnection::get(void)
{
	m_helper->m_volatile = "FAIL GET";
	if (curiLink == NULL) return m_helper->m_volatile;

	std::string cmd = m_helper->m_reference + std::string("get");

	curiLink->getS(cmd, m_helper->m_volatile);
	return m_helper->m_volatile;
}


bool cmos::curi::communicationConnection::listCommands(std::vector<std::string>& commandList)
{
	commandList.clear();
	return false;
}

bool cmos::curi::communicationConnection::listSettings(std::vector<std::string>& settingsList)
{
	settingsList.clear();
	return false;
}


bool cmos::curi::communicationConnection::directCommand(const std::string& command, std::string& value)
{
	if (curiLink == NULL) return false;

	std::string cmd = m_helper->m_reference + command;

	return curiLink->equipmentCommand(cmd, value);
}

bool cmos::curi::communicationConnection::directCommand(const std::string& command, const std::string& param, std::string& value)
{
	if (curiLink == NULL) return false;

	std::string cmd = m_helper->m_reference + command;

	return curiLink->equipmentCommand(cmd, param, value);
}


bool cmos::curi::communicationConnection::poll(void)
{
	if (curiLink == NULL) return false;

	std::string cmd = m_helper->m_reference + std::string("Poll");

	return curiLink->equipmentCommand(cmd, m_helper->m_volatile);
}

bool cmos::curi::communicationConnection::poll(std::string& value)
{
	if (curiLink == NULL) return false;

	std::string cmd = m_helper->m_reference + std::string("Poll");

	return curiLink->equipmentCommand(cmd, value);
}


bool cmos::curi::communicationConnection::purge(bool fullPurge)
{
	if (curiLink == NULL) return false;

	std::string cmd = m_helper->m_reference + std::string("Purge");

	return curiLink->equipmentCommand(cmd, (fullPurge ? std::string("TRUE") : std::string("FALSE")), m_helper->m_volatile);
}

bool cmos::curi::communicationConnection::waitForCompletion(const double& timeout)
{
	if (curiLink == NULL) return false;

	std::string cmd = m_helper->m_reference + std::string("Wait For");
	char buffer[256];
	sprintf(buffer, "%lf", timeout);

	return curiLink->equipmentCommand(cmd, buffer);
}


bool cmos::curi::communicationConnection::status(std::string& value)
{
	if (curiLink == NULL) return false;

	std::string cmd = m_helper->m_reference + std::string("Status");

	return curiLink->getS(cmd, value);
}

const std::string& cmos::curi::communicationConnection::status(void)
{
	m_helper->m_volatile = "FAIL STATUS";
	if (curiLink == NULL) return m_helper->m_volatile;

	std::string cmd = m_helper->m_reference + std::string("Status");

	curiLink->getS(cmd, m_helper->m_volatile);

	return m_helper->m_volatile;
}

