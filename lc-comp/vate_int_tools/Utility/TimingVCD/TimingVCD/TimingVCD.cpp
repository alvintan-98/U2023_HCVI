// TimingVCD.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "TimingVCD.h"
#include "TimingVCDDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CTimingVCDApp

BEGIN_MESSAGE_MAP(CTimingVCDApp, CWinApp)
	ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()


// CTimingVCDApp construction

CTimingVCDApp::CTimingVCDApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only CTimingVCDApp object

CTimingVCDApp theApp;


// CTimingVCDApp initialization

BOOL CTimingVCDApp::InitInstance()
{
	CWinApp::InitInstance();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	SetRegistryKey(_T("Credence"));

	CTimingVCDDlg dlg;
	m_pMainWnd = &dlg;

	/////////////////////////////////////////////////////////////////////////

	dlg.m_sFolder = GetProfileString("Startup", "Folder");
	if (dlg.m_sFolder.IsEmpty())
	{
		CString path = getenv("CSC_VATE_BASE");
		path.Append("\\System\\Config\\asl_active_resmap.ini");
		char buf[MAX_PATH];
		ZeroMemory(buf, MAX_PATH);
		GetPrivateProfileString("ACTIVE_TEST_PROGRAM", "ActiveResourceMapPath", "D:\\", buf, MAX_PATH - 1, path);
		char* p = strrchr(buf, '\\');
		if (p)
		{
			*p = 0;
			p = strrchr(buf, '\\');
			if (p)
				*p = 0;
		}
		dlg.m_sFolder = buf;
		dlg.m_sFolder.TrimRight('\\');
		dlg.m_sFolder.Append("\\Datalog");
	}

	dlg.m_sOutput_file_name = GetProfileString("Startup", "Output_file_name");
	if (dlg.m_sOutput_file_name.IsEmpty())
		dlg.m_sOutput_file_name = "timings.vcd";

	/////////////////////////////////////////////////////////////////////////

	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

	/////////////////////////////////////////////////////////////////////////

	WriteProfileString("Startup", "Folder"          , dlg.m_sFolder          );
	WriteProfileString("Startup", "Output_file_name", dlg.m_sOutput_file_name);

	/////////////////////////////////////////////////////////////////////////

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}
