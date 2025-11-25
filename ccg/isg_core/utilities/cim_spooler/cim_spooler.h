// cim_spooler.h : main header file for the CIM_SPOOLER application
//

#if !defined(AFX_CIM_SPOOLER_H__30F4936F_92B9_41CC_9952_8B811B19F450__INCLUDED_)
#define AFX_CIM_SPOOLER_H__30F4936F_92B9_41CC_9952_8B811B19F450__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols
#include <CSharedData.h>


class CCim_spoolerData {
public:

	CStdString _spoolFile;
	CStdString _completedFolder;
	CStdString _machineName;

	CStdString _ftpServer;
	CStdString _ftpUser;
	CStdString _ftpPw;
	CStdString _transferLog;

	CStdString _localDir;
	CStdString _remoteDir;
	CStdString _remoteDlDir;
};


class CCim_xferCmds : public CFrameWnd
{
public:
	afx_msg int OnGetSkipFile(WPARAM wParam, LPARAM lParam);
	CCim_spoolerData *sData;

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpApp:
// See cim_ftp.cpp for the implementation of this class
//

class CCim_spoolerApp : public CWinApp
{
public:

	CCim_spoolerData spoolData;

	CCim_xferCmds *xferCmd;

	CCim_spoolerApp();
	
	void exitNow(void) { PostMessage(m_pMainWnd->GetSafeHwnd(), WM_QUIT, 0, 0); }

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCim_ftpApp)
	public:
	virtual BOOL InitInstance();
	virtual BOOL ExitInstance();
	//}}AFX_VIRTUAL

// Implementation
	//{{AFX_MSG(CCim_spoolerApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CIM_SPOOLER_H__30F4936F_92B9_41CC_9952_8B811B19F450__INCLUDED_)
