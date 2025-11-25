// hotkey_dll_hook.cpp : Defines the initialization routines for the DLL.
//
#include <cmos_curi_platform.h>
#include "hotkey_dll_hook.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

//
//  Note!
//
//      If this DLL is dynamically linked against the MFC
//      DLLs, any functions exported from this DLL which
//      call into MFC must have the AFX_MANAGE_STATE macro
//      added at the very beginning of the function.
//
//      For example:
//
//      extern "C" BOOL PASCAL EXPORT ExportedFunction()
//      {
//          AFX_MANAGE_STATE(AfxGetStaticModuleState());
//          // normal function body here
//      }
//
//      It is very important that this macro appear in each
//      function, prior to any calls into MFC.  This means that
//      it must appear as the first statement within the
//      function, even before any object variable declarations
//      as their constructors may generate calls into the MFC
//      DLL.
//
//      Please see MFC Technical Notes 33 and 58 for additional
//      details.
//

//////////////////////////////////////////////////////////////////////////

// CTestFootSwitchApp

BEGIN_MESSAGE_MAP(CHotKeyApp, CWinApp)
END_MESSAGE_MAP()

IMPLEMENT_DYNCREATE(CHotKeyThread, CWinThread)

BEGIN_MESSAGE_MAP(CHotKeyThread, CWinThread)
END_MESSAGE_MAP()


// CHotKeyListener
BEGIN_MESSAGE_MAP(CHotKeyListener, CFrameWnd)
    ON_MESSAGE(WM_HOTKEY,OnHotKey)
END_MESSAGE_MAP()

//ON_WM_CREATE()


//////////////////////////////////////////////////////////////////////////

// Class functions, CHotKeyListener

CHotKeyListener::CHotKeyListener()
{
    m_modifier = 0;
    m_virtKey = 0;
    m_hotKeyEnabled = false;
    m_triggered = false;

    m_hotKeyAtom = GlobalAddAtom(_T("CURI_HOTKEY_LISTNER_ATOM"));
    m_haveMutex = ((m_Mutex = CreateMutex(NULL, FALSE, _T("CURI_HOTKEY_LISTNER_ATOM_MUTEX_KEY"))) != NULL);

}

CHotKeyListener::~CHotKeyListener()
{
    if (m_hotKeyEnabled) {
        UnregisterHotKey(m_hWnd, m_hotKeyAtom);
        m_hotKeyEnabled = false;
    }
    if (m_haveMutex) {
        CloseHandle(m_Mutex);
        m_haveMutex = false;
    }
    GlobalDeleteAtom(m_hotKeyAtom);
}

bool CHotKeyListener::EnableHotKey(bool useCtrl, bool useShift, bool useAlt, bool useOSKey, VIRT_KEY_TYPE virtKey)
{
    if (!m_hotKeyAtom || !m_haveMutex) return false;

    access();

    unsigned int  local_modifier = 0;
    if (useCtrl)  local_modifier |= MOD_CONTROL;
    if (useShift) local_modifier |= MOD_SHIFT;
    if (useAlt)   local_modifier |= MOD_ALT;
    if (useOSKey) local_modifier |= MOD_WIN;

    if ((local_modifier == m_modifier) && (virtKey == m_virtKey)) { release(); return true; } // This key is already setup

    // If we already have a hotkey, we must disable it first.

    if (m_hotKeyEnabled) {
        UnregisterHotKey(m_hWnd, m_hotKeyAtom);
        m_hotKeyEnabled = false;
    }

    // Now try to enable the new hotkey.

    // The (? true : false) is to insure correct convertion of windows BOOL to c++ bool type

    if ((m_hotKeyEnabled = (RegisterHotKey(m_hWnd, m_hotKeyAtom, local_modifier, virtKey) ? true : false))) {
        m_modifier = local_modifier;
        m_virtKey = virtKey;
    }
    else {
        m_modifier = 0;
        m_virtKey = 0;
    }

    release();

    return m_hotKeyEnabled;
}



LRESULT CHotKeyListener::OnHotKey(WPARAM wParam, LPARAM lParam)
{
    if (!m_haveMutex) return 0;
    access();
    m_triggered = true;
    release();
    return 0;
}

bool CHotKeyListener::clearHotkey(void)
{
    if (m_hotKeyEnabled) {
        UnregisterHotKey(m_hWnd, m_hotKeyAtom);
        m_hotKeyEnabled = false;
    }

	return true;
}


//////////////////////////////////////////////////////////////////////////


// CTestFootSwitchApp construction
CHotKeyThread::CHotKeyThread()
{
    // TODO: add construction code here,
    // Place all significant initialization in InitInstance
	m_hotKeyListener = NULL;
	m_theApp = NULL;
	m_useCtrl = true;
	m_useShift = true;
	m_useAlt = true;
	m_useOSKey = true;
	m_virtKey = 'G';
	m_mutex = NULL;

}

// CTestFootSwitchApp initialization

BOOL CHotKeyThread::InitInstance()
{
	m_hotKeyListener = new CHotKeyListener();
    m_hotKeyListener->Create(NULL, _T("CURI_HOTKEY_LISTNER_ATOM_HIDDEN_WINDOW"));
    m_hotKeyListener->ShowWindow(SW_HIDE);
    m_pMainWnd = m_hotKeyListener;
	m_pMainWnd->UpdateWindow();
	m_hotKeyListener->EnableHotKey(m_useCtrl, m_useShift, m_useAlt, m_useOSKey, m_virtKey);


	if (m_theApp != NULL) m_theApp->m_hotKeyListener = m_hotKeyListener;

    return TRUE;
}

BOOL CHotKeyThread::ExitInstance()
{
	m_hotKeyListener->clearHotkey();
//	m_hotKeyListener->PostQuitMessage(0);
//	delete m_hotKeyListener;
	return TRUE;
}
//////////////////////////////////////////////////////////////////////////

// Class functions, CHotKeyListener

// CTestFootSwitchApp construction

CHotKeyApp::CHotKeyApp()
{
    // TODO: add construction code here,
    // Place all significant initialization in InitInstance
	m_hotKeyThread = NULL;
	m_hotKeyListener = NULL;

	char buffer[256];

	sprintf(buffer, "CURI_HOTKEY_APP_MUTEX_KEY_%ld_%d", (DWORD) ((void *)this), time(NULL));
//	sprintf(buffer, "CURI_HOTKEY_APP_MUTEX_KEY_%ld_%d", (DWORD) this, time(NULL));
	m_haveMutex = ((m_mutex = CreateMutex(NULL, FALSE, _T(buffer))) != NULL);



}

// CTestFootSwitchApp initialization

BOOL CHotKeyApp::InitInstance()
{
	CWinApp::InitInstance();
    return TRUE;
}

// The one and only CTestFootSwitchApp object

CHotKeyApp theApp;

extern "C" BOOL PASCAL EXPORT startHotKeyListener(bool useCtrl, bool useShift, bool useAlt, bool useOSKey, VIRT_KEY_TYPE virtKey)
{
    AFX_MANAGE_STATE(AfxGetStaticModuleState());

	if (theApp.m_hotKeyThread) {
		theApp.m_hotKeyThread->setKey(useCtrl, useShift, useAlt, useOSKey, virtKey);
		return (theApp.m_hotKeyListener->EnableHotKey(useCtrl, useShift, useAlt, useOSKey, virtKey) ? TRUE : FALSE);
	}

	theApp.m_hotKeyThread = (CHotKeyThread *) AfxBeginThread(RUNTIME_CLASS(CHotKeyThread), THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED);

	theApp.m_hotKeyThread->m_theApp = &theApp;
	theApp.m_hotKeyThread->setKey(useCtrl, useShift, useAlt, useOSKey, virtKey);
	theApp.set_thread_mutex();
	theApp.m_hotKeyThread->ResumeThread();

	return TRUE;
}

extern "C" BOOL PASCAL EXPORT HotKeyTriggered()
{
    AFX_MANAGE_STATE(AfxGetStaticModuleState());
	if (theApp.HotKeyTriggered()) return TRUE;
	return FALSE;
}

extern "C" BOOL PASCAL EXPORT stopHotKeyListener()
{
    AFX_MANAGE_STATE(AfxGetStaticModuleState());
	if (!theApp.m_hotKeyThread) return TRUE;

	theApp.PostThreadMessage(WM_QUIT, 0, 0);

	if (theApp.haveMutex()) {
		theApp.access(); // The thread has a hold of this mutex and will release it on exit, so wait for completion.
		theApp.release();
	}

	return TRUE;
}
