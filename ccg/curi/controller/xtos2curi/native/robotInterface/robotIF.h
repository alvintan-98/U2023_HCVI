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

#define WM_NOTIFY_XTOS2ISG_EXIT               (WM_USER + 2000)


class CHiddenCommands : public CFrameWnd
{
public:
	afx_msg LRESULT OnExitCommand(WPARAM wParam, LPARAM lParam);
//	afx_msg void OnExitCommand(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
// CCim_ftpApp:
// See cim_ftp.cpp for the implementation of this class
//

class Cxtos2isgIF : public CWinApp
{
public:

	CHiddenCommands *m_hiddenCommands;

	Cxtos2isgIF();
	
	void exitNow(void) { PostMessage(m_pMainWnd->GetSafeHwnd(), WM_QUIT, 0, 0); }

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Cxtos2isgIF)
	public:
	virtual BOOL InitInstance();
	virtual BOOL ExitInstance();
	//}}AFX_VIRTUAL

// Implementation
	//{{AFX_MSG(Cxtos2isgIF)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CIM_SPOOLER_H__30F4936F_92B9_41CC_9952_8B811B19F450__INCLUDED_)
