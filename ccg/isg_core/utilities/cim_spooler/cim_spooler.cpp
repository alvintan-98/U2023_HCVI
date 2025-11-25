// cim_spooler.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "cim_spooler.h"
#include "cim_spooler_xml.h"
#include "ecr.h"

#include "MainFrm.h"

#include <afxinet.h>

#include <stdio.h> // Going to replace FILE * with CStdFile later
#include <process.h>


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifndef _STRNICMP_
#define _STRNICMP_(s1, s2) _strnicmp(s1, s2, strlen(s1)) // sizeof must remove null terminator count
#endif



bool makeFolder(const char * whichFolder);
void spoolUP(PVOID param);
void doSpoolLoop(LPCTSTR sf);
bool transferFile(char *localFile, char *ftpFile, char *postCommand, int *tFail);
int convertBim(char *bimFile, char *fbmFile, char *spoolDir);
int convertBim2Fbm(char *process, char *bimFile, char *fbmFile);
bool get_ftp_file(const char *remote, const char *local);
int moveFile(char *localFile);
int purgeSpoolFile(long purgeOffset, char *spoolName);
bool createFBMfile(char bimCode, char *fbmSettings, const char *fname);


// Pass param class

class CParseCmdLine : public CCommandLineInfo
{
private:
	CStdString _spoolFile;
	CStdString _xmlConfigFile;

	enum NEXT_CMD_IS {
		NEXT_IS_NONE,
		NEXT_IS_SPOOL_FILE,
		NEXT_IS_XML_CONFIG_FILE
	};

	int _nextIs;

public:
	CParseCmdLine(void);
	virtual void ParseParam(LPCTSTR szParam, BOOL bFlag, BOOL bLast);

	LPCTSTR spoolFile(void) { return _spoolFile;}
	LPCTSTR xmlConfigFile(void) { return _xmlConfigFile;}
};

CParseCmdLine::CParseCmdLine(void)
{
	_nextIs = NEXT_IS_NONE;

	TCHAR nBuf[_MAX_FNAME +2];
	DWORD nBufLen = _MAX_FNAME +2;


    DWORD dwLen = GetEnvironmentVariable(_T("KALOS_BIN"), nBuf, nBufLen);
    if (dwLen == 0) {
		_xmlConfigFile = _T("C:\\kalos\\bin\\cimConf.xml");
	}
	else _xmlConfigFile = nBuf + CStdString("\\cimConf.xml");

	_spoolFile = _T("C:\\Logfiles\\spool\\cim_spool.log");
}


void CParseCmdLine::ParseParam(LPCTSTR szParam, BOOL bFlag, BOOL bLast)
{

	if (bFlag) {
		if      (_STRNICMP_(_T("s"), szParam) == 0) _nextIs = NEXT_IS_SPOOL_FILE;
		else if (_STRNICMP_(_T("c"), szParam) == 0) _nextIs = NEXT_IS_XML_CONFIG_FILE;
		else                                        _nextIs = NEXT_IS_NONE;
	}
	else {
		switch (_nextIs) {
		case NEXT_IS_SPOOL_FILE:      _spoolFile     = szParam; break;
		case NEXT_IS_XML_CONFIG_FILE: _xmlConfigFile = szParam; break;

		}
	}

}

/////////////////////////////////////////////////////////////////////////////
// CCim_xferCmds

BEGIN_MESSAGE_MAP(CCim_xferCmds, CFrameWnd)
	//{{AFX_MSG_MAP(CCim_spoolerApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
ON_MESSAGE(WM_CIM_GET_SKIP_FILE,      OnGetSkipFile)
	// Standard file based document commands
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CCim_spoolerApp

BEGIN_MESSAGE_MAP(CCim_spoolerApp, CWinApp)
	//{{AFX_MSG_MAP(CCim_spoolerApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard file based document commands
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCim_spoolerApp construction

CCim_spoolerApp::CCim_spoolerApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCim_spoolerApp object

CCim_spoolerApp theApp;
CInternetSession *xfer_isession = NULL; 
cim_parse_xml xmlConfig;

/////////////////////////////////////////////////////////////////////////////
// CCim_spoolerApp initialization
HANDLE appMutex;
HANDLE purgeMutex;

BOOL CCim_spoolerApp::InitInstance()
{

	if (!(appMutex = CreateMutex(NULL, FALSE, "WINBOND_CIM_SPOOLER_MUTEX")))
	{
		return FALSE;
	}

	if (GetLastError() == ERROR_ALREADY_EXISTS) {
		return FALSE; // already running, dont need another instance of the program.
	}

	if (!(purgeMutex = CreateMutex(NULL, FALSE, "WINBOND_CIM_SPOOLER_PURGE_MUTEX")))
	{
		return FALSE;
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
	SetRegistryKey(_T("cim_spooler"));

	LoadStdProfileSettings(0);  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	xferCmd = new CCim_xferCmds;
	if (!xferCmd->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	xferCmd->ShowWindow(SW_HIDE);
	m_pMainWnd = xferCmd;
    xferCmd->SetWindowText("Cim Spooler");
	xferCmd->sData = &spoolData;

	// Parse command line for standard shell commands, DDE, file open
	CParseCmdLine cmdInfo;
	ParseCommandLine(cmdInfo);


	TCHAR nBuf[MAX_COMPUTERNAME_LENGTH +2];
	DWORD nBufLen = MAX_COMPUTERNAME_LENGTH +2;

	GetComputerName(nBuf, &nBufLen);

	spoolData._machineName = nBuf;

	spoolData._spoolFile = cmdInfo.spoolFile();

	spoolData._completedFolder = spoolData._spoolFile.Left(spoolData._spoolFile.ReverseFind('\\'));

	spoolData._completedFolder += "\\uploaded";

	spoolData._transferLog = spoolData._completedFolder + "\\transfer.log";

	makeFolder(spoolData._completedFolder);

	xmlConfig.scan("CIMCONF", cmdInfo.xmlConfigFile(), NULL);


	spoolData._ftpServer = xmlConfig.getFtpAddr();
	spoolData._ftpUser = xmlConfig.getFtpUser();
	spoolData._ftpPw = xmlConfig.getFtpPassword();

	spoolData._localDir = xmlConfig.getLocalProgramBaseDir();
	spoolData._remoteDir = xmlConfig.getFtpProgramBaseDir();
	spoolData._remoteDlDir = xmlConfig.getFtpDatalogBaseDir();

    if (spoolData._ftpServer.GetLength() < 1) {
		exitNow();
		return FALSE;
	}

	
	CStdString sessionName = CStdString("CIM_SPOOLER_") + spoolData._machineName;

	xfer_isession = new CInternetSession(sessionName, 1, PRE_CONFIG_INTERNET_ACCESS);
	if (xfer_isession == NULL) {
		exitNow();
		return FALSE;
	}


	_beginthread(spoolUP, 0, (void *)((LPCTSTR) spoolData._spoolFile));

	// This is a process only, return control to windows.
	return TRUE;
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
afx_msg int CCim_xferCmds::OnGetSkipFile(WPARAM wParam, LPARAM lParam)
{
	char buffer[128];

	buffer[0] = '\0';

	CStdString glFileBase, glFile;
	CStdString grFileBase, grFile;

	glFileBase = sData->_localDir; glFileBase += "\\";
	// Winbond want to use a fixed dir and not the Product Dir for skip files.
	grFileBase = sData->_remoteDlDir; grFileBase += "/SKIPDAT/PF";

	get_kph_share_product(buffer, 128);

	glFileBase += buffer; glFileBase += "\\PF";

	get_kph_share_lot(buffer, 128);

	glFileBase += buffer;
	grFileBase += buffer;

	char toks[] = " \t,;:";

	get_kph_share_skipCodes(buffer, 128);
	char *t = strtok(buffer, toks);

	int wafNum = get_kph_share_wafer();
	int breakout = 0, xferTry = 0;

	while (!breakout && t) {
		glFile.Format("%s.%s%02d", glFileBase.c_str(), t, wafNum);
		grFile.Format("%s.%s%02d", grFileBase.c_str(), t, wafNum);

		for (xferTry = 0; xferTry < 5; xferTry++) {
			if (get_ftp_file(grFile.c_str(), glFile.c_str())) { breakout =1; xferTry = 999; }
		}
		t = strtok(NULL, toks);
	}

	if (breakout) {
		set_kph_share_response((char *)glFile.c_str(), glFile.GetLength());
		return 1;
	}

	
	return 0; // Failed ftp
}


bool get_ftp_file(const char *remote, const char *local)
{

	CFtpConnection * ipFtp = NULL;
	try {
		ipFtp = xfer_isession->GetFtpConnection(theApp.spoolData._ftpServer, theApp.spoolData._ftpUser, theApp.spoolData._ftpPw);
	}
	catch (CInternetException *e) {
		TRACE("FTP login failed\n");
		return false;
	}

	if (ipFtp == NULL) return false;

	if (!(ipFtp->GetFile(remote, local, false))) {
		ipFtp->Close();
		delete ipFtp;
		return false;
	}

	ipFtp->Close();
	return true;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
int CCim_spoolerApp::ExitInstance() 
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
// CCim_spoolerApp message handlers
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
	CStdString spoolName = sf; // Just to have a local copy.
	CStdString spoolDir = spoolName.Left(spoolName.ReverseFind(_T('\\')));
	char *localFile, *destFile, *postCommand;
	char rdBuf[4096], *p;
	FILE *fp;
    DWORD dwAttrib;
	int transferFail = 0;
	long purgeTo = 0;



	for (;;) { // will return if need to quit
	    dwAttrib = GetFileAttributes(spoolName);

		if (dwAttrib != 0xffffffff) { // File exists so look in spool file
			if ((fp = fopen(spoolName, "rb")) != NULL) { // use CFile later mabye
				purgeTo = ftell(fp);
				transferFail = 0;
				while((!transferFail) && (p = fgets(rdBuf, 4096, fp))) {
					localFile = destFile = postCommand = NULL;
					localFile = rdBuf;
					p = strchr(localFile, '!');
					if (p) { // Should really use strtok
						*p = '\0'; p++;
						destFile = p;
						p = strchr(destFile, '!');
						if (p) {
							*p = '\0'; p++;
							postCommand = p;
						}
					}
					if (localFile) { // Check for bim file first.
						if (_STRNICMP_("BIM: ", localFile) == 0) {
							transferFail = convertBim(localFile, destFile, (char *) spoolDir.c_str());
						}
						else if (_STRNICMP_("MOVE: ", localFile) == 0) {
							localFile += 5;
							transferFail = moveFile(localFile);
						}
						else if (destFile) {
							transferFile(localFile, destFile, postCommand, &transferFail);
						}
						if (!transferFail) purgeTo = ftell(fp);
					}
				}
				fclose(fp);
				if (purgeTo) purgeSpoolFile(purgeTo, (char *)spoolName.c_str());
			}
		}
// GO LIVE		return; // quit for the mo.
	    Sleep(30 * 1000); // 30 sec until next check.
	}

}

int moveFile(char *localFile)
{
	char *lp = localFile;
	while ((*lp == ' ') || (*lp == '\t')) lp++;

    DWORD dwAttrib;
    dwAttrib = GetFileAttributes(lp);
	if (dwAttrib == 0xffffffff) return 1;

	char *p = strrchr(lp, '\\');
	if (p) p++;
	else if ((p = strrchr(lp, '/')) != NULL) p++;
	else p = lp;
	CStdString moveTo = theApp.spoolData._completedFolder + "\\";
	moveTo += p;

	CString testFile = moveTo;
	int nextNum = 2;

	CString uExt;

    while (0xffffffff != GetFileAttributes(testFile)) {
		uExt.Format("_%d", nextNum);
		testFile = moveTo;
		testFile += uExt;
		nextNum++;
	};

	rename(lp, testFile);

	FILE *tlog;

	if (tlog = fopen(theApp.spoolData._transferLog, "a+")) {
		char tBuf[128];
		char dBuf[128];
		_strtime(tBuf);
		_strdate(dBuf);
		fprintf(tlog, "Moved [%s] to [%s] on %s %s\n", lp, testFile, dBuf, tBuf);
		fclose(tlog);
	}

	return 0;
}

bool transferFile(char *localFile, char *ftpFile, char *postCommand, int *tFail)
{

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

    DWORD dwAttrib;
    dwAttrib = GetFileAttributes(localFile);
	if (dwAttrib == 0xffffffff) return false;

	CFtpConnection * ipFtp = NULL;
	
	//xfer_isession
// Do the FTP transfer now.
	try {
		ipFtp = xfer_isession->GetFtpConnection(theApp.spoolData._ftpServer, theApp.spoolData._ftpUser, theApp.spoolData._ftpPw);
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
	CStdString moveTo = theApp.spoolData._completedFolder + "\\";
	moveTo += p;

	CString testFile = moveTo;
	int nextNum = 2;

	CString uExt;

    while (0xffffffff != GetFileAttributes(testFile)) {
		uExt.Format("_%d", nextNum);
		testFile = moveTo;
		testFile += uExt;
		nextNum++;
	};

	rename(localFile, testFile);

	FILE *tlog;

	if (tlog = fopen(theApp.spoolData._transferLog, "a+")) {
		char tBuf[128];
		char dBuf[128];
		_strtime(tBuf);
		_strdate(dBuf);
		fprintf(tlog, "Uploaded [%s] to [%s:%s] on %s %s\n", localFile, theApp.spoolData._ftpServer.c_str(), ftpFile, dBuf, tBuf);
		fclose(tlog);
	}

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

	if (tlog = fopen(theApp.spoolData._transferLog, "a+")) {
		char tBuf[128];
		char dBuf[128];
		_strtime(tBuf);
		_strdate(dBuf);
		fprintf(tlog, "Executed PostProcessor Command[%s] on %s %s\n", postCommand, dBuf, tBuf);
		fclose(tlog);
	}

	return true;
}

int convertBim(char *bimFile, char *fbmFile, char *spoolDir)
{
	char bimCode = bimFile[5], *pBim;

	char *p = bimFile;
	while (p && (*p != '\0')) {
		if ((*p == '\r') || (*p == '\n')) *p = '\0';
		else p++;
	}

	p = fbmFile;
	while (p && (*p != '\0')) {
		if ((*p == '\r') || (*p == '\n')) *p = '\0';
		else p++;
	}

	if ((bimCode == 'P') || (bimCode == 'D')) {
		// Must create a pass/DCFAIL bim file from the info given.
		p = strrchr(fbmFile, '/');
		if (!p) p = strrchr(fbmFile, '\\');
		if (!p) p = fbmFile;
		else p++;

		CStdString tmpFile = spoolDir;
		tmpFile += "\\";
		tmpFile += p;

		pBim = bimFile; pBim += 7;

		if (!createFBMfile(bimCode, pBim, tmpFile.c_str())) {

			return 0;
		}
		else {
			int failStat = 0;
			transferFile((char *) tmpFile.c_str(), fbmFile, NULL, &failStat);
			return failStat;
		}
	}

	else if (bimCode == 'E') {
		pBim = bimFile; pBim += 7;
		char *pProc = pBim;
		pBim = strchr(pBim, ' ');
		if (pBim) {
			*pBim = '\0';
			pBim++;
		}
		else { 
			FILE *tlog;
			if (tlog = fopen(theApp.spoolData._transferLog, "a+")) {
				char tBuf[128];
				char dBuf[128];
				_strtime(tBuf);
				_strdate(dBuf);
				fprintf(tlog, "FAILED: Convert BIM [%s] to FBM [%s] on %s %s\n", bimFile, fbmFile, dBuf, tBuf);
				fclose(tlog);
			}
			return 0;
		}

	    DWORD dwAttrib;
		dwAttrib = GetFileAttributes(pBim); // Already done so get out now.
		if (dwAttrib == 0xffffffff) return 0;

		return convertBim2Fbm(pProc, pBim, fbmFile);
	}
	return 0;
}



int convertBim2Fbm(char *process, char *bimFile, char *fbmFile)
{


//	return 1;

	FILE *tlog;
	char *p;

	char tmpFbmFile[2048];
	strcpy(tmpFbmFile, bimFile);

	p = strrchr(tmpFbmFile, '\\');
	if (!p) p = strrchr(tmpFbmFile, '/');
	if (p) {
		p++;
		*p = '\0';
	}
	else tmpFbmFile[0] = '\0';

	p = strrchr(fbmFile, '/');
	if (!p) p = strrchr(fbmFile, '\\');
	if (!p) p = fbmFile;
	else p++;
	strcat(tmpFbmFile, p);

//
// Procees the bim file here.
	_ECR_MAP_ ecrFileType = ecr_scan_file(bimFile);

	if (ecrFileType != ECR_BIM) {
		if (tlog = fopen(theApp.spoolData._transferLog, "a+")) {
			char tBuf[128];
			char dBuf[128];
			_strtime(tBuf);
			_strdate(dBuf);
			fprintf(tlog, "FAILED: Convert BIM [%s] to FBM [%s] on %s %s\n", bimFile, fbmFile, dBuf, tBuf);
			fclose(tlog);
		}
		clearAllEcr(); // Free up the memory used.
		return 0;
	}

    ecrBimToFbm(tmpFbmFile, true, process);

	clearAllEcr(); // Free up the memory used.
//
//
	p = strrchr(bimFile, '\\');
	if (p) p++;
	else p = bimFile;
	CStdString moveTo = theApp.spoolData._completedFolder + "\\";
	moveTo += p;

	CString testFile = moveTo;
	int nextNum = 2;

	CString uExt;

    while (0xffffffff != GetFileAttributes(testFile)) {
		uExt.Format("_%d", nextNum);
		testFile = moveTo;
		testFile += uExt;
		nextNum++;
	};

	rename(bimFile, testFile);


	if (tlog = fopen(theApp.spoolData._transferLog, "a+")) {
		char tBuf[128];
		char dBuf[128];
		_strtime(tBuf);
		_strdate(dBuf);
		fprintf(tlog, "Converted BIM [%s] to FBM [%s] on %s %s\n", bimFile, tmpFbmFile, dBuf, tBuf);
		fclose(tlog);
	}

	// Now do the transfer to the ftp site.
	
	int failStat = 0;
	
	transferFile(tmpFbmFile, fbmFile, NULL, &failStat);

	return failStat;
}


int purgeSpoolFile(long purgeOffset, char *spoolName)
{
	WaitForSingleObject(purgeMutex, INFINITE); // Insure that we are the sole access point on the file.

	CStdString purgeFile = spoolName; purgeFile += ".purged";

	if (0xffffffff != GetFileAttributes(purgeFile)) remove(purgeFile);  // Remove old purge file
	rename(spoolName, purgeFile);
	

	FILE *pfp = fopen(purgeFile, "rb");
	FILE *sfp = fopen(spoolName, "wb+");

	if (!pfp || !sfp) {
	    ReleaseMutex(purgeMutex);
		return 0;
	}

	fseek(pfp, purgeOffset, SEEK_SET); // Now pointing to last successful transfer.

	char buffer[8192];
	int n = 0;

	while (( n = fread(buffer, 1, 8192, pfp))) fwrite(buffer, 1, n, sfp);

	fclose(pfp);
	fclose(sfp);

	
    ReleaseMutex(purgeMutex);
	return 1;
}


bool createFBMfile(char bimCode, char *fbmSettings, const char *fname)
{

	if (!newFBMmap((bimCode == 'P' ? true : false), fname)) return false;


	int x, y, xSize, ySize, nIO, wafer;
	char prodName[64], progName[64], lotID[32], dateStr[64], process[8], failCat[64];
	sscanf(fbmSettings, "%s %s %s %s %s %s %d %d %d %d %d %d", prodName, progName, lotID, process, failCat, dateStr, &xSize, &ySize, &nIO, &x, &y, &wafer);


	setFBMdata(prodName, progName, failCat, lotID, dateStr, process, x, y, xSize, ySize, nIO, wafer);

	writeFBMdata();

	return true;
	
}
