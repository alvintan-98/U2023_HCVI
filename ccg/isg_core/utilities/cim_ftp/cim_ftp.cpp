// cim_ftp.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "cim_ftp.h"

#include "MainFrm.h"

#include <afxinet.h>

#include <stdio.h> // Going to replace FILE * with CStdFile later
#include <process.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool makeFolder(const char * whichFolder);
void spoolUP(PVOID param);
void doSpoolLoop(LPCTSTR sf);
bool transferFile(char *localFile, char *ftpFile, char *postCommand, int *tFail);

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpApp

BEGIN_MESSAGE_MAP(CCim_ftpApp, CWinApp)
	//{{AFX_MSG_MAP(CCim_ftpApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard file based document commands
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpApp construction

CCim_ftpApp::CCim_ftpApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCim_ftpApp object

CCim_ftpApp theApp;
CInternetSession *xfer_isession = NULL; 

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpApp initialization
HANDLE appMutex;

BOOL CCim_ftpApp::InitInstance()
{

	if (!(appMutex = CreateMutex(NULL, FALSE, "WINBOND_CIM_FTP_MUTEX")))
	{
		return FALSE;
	}

	if (GetLastError() == ERROR_ALREADY_EXISTS) {
		return FALSE; // already running, dont need another instance of the program.
	}

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	// Change the registry key under which our settings are stored.
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization.
	SetRegistryKey(_T("cim_ftp"));

	LoadStdProfileSettings(0);  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	pMainFrame->ShowWindow(SW_HIDE);
    pMainFrame->SetWindowText("Cim FTP");
	m_pMainWnd = pMainFrame;

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	// Quick and dirty hack, the first info should be the spool file

	TCHAR nBuf[MAX_COMPUTERNAME_LENGTH +2];
	DWORD nBufLen = MAX_COMPUTERNAME_LENGTH +2;

	GetComputerName(nBuf, &nBufLen);

	_machineName = nBuf;

	_spoolFile = cmdInfo.m_strFileName;

	if (_spoolFile.GetLength() < 1) _spoolFile = _T("C:\\Logfiles\\spool\\cim_spool.log");

	_completedFolder = _spoolFile.Left(_spoolFile.ReverseFind('\\'));

	_completedFolder += "\\uploaded";

	makeFolder(_completedFolder);

	TCHAR fServ[_MAX_FNAME];

    DWORD dwLen = GetEnvironmentVariable(_T("CIM_BC_SERVER"), fServ, _MAX_FNAME);
    if (dwLen == 0) {
		exitNow();
		return FALSE;
	}

	_ftpServer = fServ;
	_ftpUser = "user";
	_ftpPw = "123456";

	
	CString sessionName = CString("CIM_FTP_") + _machineName;

	xfer_isession = new CInternetSession(sessionName, 1, PRE_CONFIG_INTERNET_ACCESS);
	if (xfer_isession == NULL) {
		exitNow();
		return FALSE;
	}


	_beginthread(spoolUP, 0, (void *)((LPCTSTR) _spoolFile));

	// This is a process only, return control to windows.
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
int CCim_ftpApp::ExitInstance() 
{
    CloseHandle(appMutex);

	if (xfer_isession != NULL) {
		xfer_isession->Close();
		delete xfer_isession;
		xfer_isession = NULL;
	}

	return CWinApp::ExitInstance();
}

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpApp message handlers
bool makeFolder(const char * whichFolder)
{
	if (!whichFolder || !strlen(whichFolder))
		return false;


	DWORD dwAttrib = GetFileAttributes(whichFolder);

	// already exists ?
	if (dwAttrib != 0xffffffff)
		return ((dwAttrib & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);

	// recursively create from the top down
	char * szPath = strdup(whichFolder);
	char * p = strrchr(szPath, '\\');

	if (p) 
	{
		// The parent is a dir, not a drive
		*p = '\0';
			
		// if can't create parent
		if (!makeFolder(szPath))
		{
			free(szPath);
			return FALSE;
		}
		free(szPath);

		if (!::CreateDirectory(whichFolder, NULL)) 
			return FALSE;
	}
	
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////


void spoolUP(PVOID param)
{
	LPCTSTR sl = (LPCTSTR) param;
	if (sl) doSpoolLoop(sl);

	theApp.exitNow();
	_endthread();
}

void doSpoolLoop(LPCTSTR sf)
{
	CString spoolName = sf; // Just to have a local copy.
	CString spoolDir = spoolName.Left(spoolName.ReverseFind(_T('\\')));
	char *localFile, *ftpFile, *postCommand;
	char rdBuf[4096], *p;
	FILE *fp;
    DWORD dwAttrib;
	int transferFail = 0;



	for (;;) { // will return if need to quit
	    dwAttrib = GetFileAttributes(spoolName);

		if (dwAttrib != 0xffffffff) { // File exists so look in spool file
			if ((fp = fopen(spoolName, "r")) != NULL) { // use CFile later mabye
				while((!transferFail) && (p = fgets(rdBuf, 4096, fp))) {
					transferFail = 0;
					localFile = ftpFile = postCommand = NULL;
					localFile = rdBuf;
					p = strchr(localFile, '!');
					if (p) { // Should really use strtok
						*p = '\0'; p++;
						ftpFile = p;
						p = strchr(ftpFile, '!');
						if (p) {
							*p = '\0'; p++;
							postCommand = p;
						}
					}
					if (localFile && ftpFile) {
						transferFile(localFile, ftpFile, postCommand, &transferFail);
					}
				}
				fclose(fp);
			}
		}
// GO LIVE		return; // quit for the mo.
	    Sleep(90 * 1000); // 90 sec until next check.
	}

}


bool transferFile(char *localFile, char *ftpFile, char *postCommand, int *tFail)
{
    DWORD dwAttrib;
    dwAttrib = GetFileAttributes(localFile);

	char *p;

	p = localFile;
	while (p && (*p != '\0')) {
		if ((*p == '\r') || (*p == '\n')) *p = '\0';
		else p++;
	}

	p = ftpFile;
	while (p && (*p != '\0')) {
		if ((*p == '\r') || (*p == '\n')) *p = '\0';
		else p++;
	}

	p = postCommand;
	while (p && (*p != '\0')) {
		if ((*p == '\r') || (*p == '\n')) *p = '\0';
		else p++;
	}

	if (dwAttrib == 0xffffffff) return false;

	CFtpConnection * ipFtp = NULL;
	
	//xfer_isession
// Do the FTP transfer now.
	try {
		ipFtp = xfer_isession->GetFtpConnection(theApp._ftpServer, theApp._ftpUser, theApp._ftpPw);
	}
	catch (CInternetException *e) {
		TRACE("FTP login failed\n");
		return false;
	}

	if (ipFtp == NULL) return false;

	if (!(ipFtp->PutFile(localFile, ftpFile))) {
		ipFtp->Close();
		delete ipFtp;
        *tFail = 1;
		return false;
	}

	ipFtp->Close();
//	delete ipFtp;

	p = strrchr(localFile, '\\');
	if (p) p++;
	else p = localFile;
	CString moveTo = theApp._completedFolder + "\\";
	moveTo += p;

	rename(localFile, moveTo);

	if (!postCommand) return true;

   PROCESS_INFORMATION piProcInfo; 
   STARTUPINFO siStartInfo; 
 // Set up members of the PROCESS_INFORMATION structure. 
 
   ZeroMemory( &piProcInfo, sizeof(PROCESS_INFORMATION) );
 
// Set up members of the STARTUPINFO structure. 
 
   ZeroMemory( &siStartInfo, sizeof(STARTUPINFO) );
   siStartInfo.cb = sizeof(STARTUPINFO); 
 
// Create the child process. 

   CreateProcess(
	  NULL, 
      (char *)postCommand,           // command line 
      NULL,          // process security attributes 
      NULL,          // primary thread security attributes 
      FALSE,          // handles are inherited 
      0,             // creation flags 
      NULL,          // use parent's environment 
      NULL,          // use parent's current directory 
      &siStartInfo,  // STARTUPINFO pointer 
      &piProcInfo);  // receives PROCESS_INFORMATION 

	return true;
}
