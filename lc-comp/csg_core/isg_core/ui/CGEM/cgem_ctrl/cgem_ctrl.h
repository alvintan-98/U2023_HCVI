// cgem_ctrl.h : main header file for the START_CGEM_TP application
//

#if !defined(AFX_CGEM_CTRL_H__30F4936F_92B9_41CC_9952_8B811B19F450__INCLUDED_)
#define AFX_CGEM_CTRL_H__30F4936F_92B9_41CC_9952_8B811B19F450__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
//
// The following are re-direct maps that can be used for messaging.
//
#define WM_CGEM_UPDATE_PROCESS_STATE      (WM_USER + 1000 + CGEM_UPDATE_PROC_STATE)
#define WM_CGEM_UPDATE_CONTROL_STATE      (WM_USER + 1000 + CGEM_UPDATE_CTRL_STATE)
#define WM_CGEM_UPDATE_CUR_PP_DATA        (WM_USER + 1000 + CGEM_UPDATE_CUR_PP_DATA)
#define WM_CGEM_PRODUCT_DOWNLOAD_STATUS   (WM_USER + 1000 + CGEM_PRODUCT_DOWNLOAD_STATUS)
#define WM_CGEM_EQUIPMENT_CONSTANT_UPDATE (WM_USER + 1000 + CGEM_EQUIPMENT_CONSTANT_UPDATE)
#define WM_CGEM_UPDATE_LOT_INFORMATION    (WM_USER + 1000 + CGEM_UPDATE_LOT_INFORMATION)
#define WM_CGEM_REPORT_UPDATE             (WM_USER + 1000 + CGEM_REPORT_UPDATE)

#define WM_NOTIFY_CGEM_EXIT               (WM_USER + 2000)
#define WM_NOTIFY_CGEM_PAUSE              (WM_USER + 2001)
#define WM_NOTIFY_CGEM_RESUME             (WM_USER + 2002)
#define WM_NOTIFY_CGEM_QUIT               (WM_USER + 2003)

#if 1
#define MSG_FUNC_CALLBACK_RETURN LRESULT
#define MSG_FUNC_NEED_RETURN
#else
#define MSG_FUNC_CALLBACK_RETURN void
#endif


/////////////////////////////////////////////////////////////////////////////
//
class CHiddenCommands : public CFrameWnd
{
public:
	afx_msg MSG_FUNC_CALLBACK_RETURN OnExitCommand(WPARAM wParam, LPARAM lParam);
	afx_msg MSG_FUNC_CALLBACK_RETURN OnPauseCommand(WPARAM wParam, LPARAM lParam);
	afx_msg MSG_FUNC_CALLBACK_RETURN OnResumeCommand(WPARAM wParam, LPARAM lParam);
	afx_msg MSG_FUNC_CALLBACK_RETURN OnQuitNowCommand(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
};


class C_CGEM_Ctrl : public CWinApp
{
public:

	C_CGEM_Ctrl();

	CHiddenCommands *hidCmd;
	
	void exitNow(void) { PostMessage(m_pMainWnd->GetSafeHwnd(), WM_QUIT, 0, 0); }

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(C_CGEM_Ctrl)
	public:
	virtual BOOL InitInstance();
	virtual BOOL ExitInstance();
	//}}AFX_VIRTUAL

// Implementation
	//{{AFX_MSG(C_CGEM_Ctrl)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CGEM_CTRL_H__30F4936F_92B9_41CC_9952_8B811B19F450__INCLUDED_)
