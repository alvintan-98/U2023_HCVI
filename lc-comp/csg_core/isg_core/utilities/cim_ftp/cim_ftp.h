// cim_ftp.h : main header file for the CIM_FTP application
//

#if !defined(AFX_CIM_FTP_H__30F4936F_92B9_41CC_9952_8B811B19F450__INCLUDED_)
#define AFX_CIM_FTP_H__30F4936F_92B9_41CC_9952_8B811B19F450__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpApp:
// See cim_ftp.cpp for the implementation of this class
//

class CCim_ftpApp : public CWinApp
{
public:

	CString _spoolFile;
	CString _completedFolder;
	CString _machineName;

	CString _ftpServer;
	CString _ftpUser;
	CString _ftpPw;

	CCim_ftpApp();
	
	void exitNow(void) { PostMessage(m_pMainWnd->GetSafeHwnd(), WM_QUIT, 0, 0); }

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCim_ftpApp)
	public:
	virtual BOOL InitInstance();
	virtual BOOL ExitInstance();
	//}}AFX_VIRTUAL

// Implementation
	//{{AFX_MSG(CCim_ftpApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CIM_FTP_H__30F4936F_92B9_41CC_9952_8B811B19F450__INCLUDED_)
