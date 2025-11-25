// TestFootSwitch.h : main header file for the TestFootSwitch DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols


#define VIRT_KEY_TYPE unsigned int

class CHotKeyListener : public CFrameWnd
{
private:
	HANDLE          m_Mutex;
	bool            m_haveMutex;
	unsigned int    m_modifier;
	VIRT_KEY_TYPE   m_virtKey;
	bool            m_hotKeyEnabled;
	unsigned int    m_hotKeyAtom;
	bool            m_triggered;


	inline void access(void)  { WaitForSingleObject(m_Mutex, INFINITE); }
	inline void release(void) { ReleaseMutex(m_Mutex); }


public:
	CHotKeyListener();
	virtual ~CHotKeyListener();


	bool EnableHotKey(bool useCtrl, bool useShift, bool useAlt, bool useOSKey, VIRT_KEY_TYPE virtKey);
	bool HotKeyTriggered(void) { if (m_triggered) { m_triggered = false; return true; } return false; }
	bool clearHotkey(void);

protected:

	afx_msg LRESULT OnHotKey(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
};

class CHotKeyApp;

class CHotKeyThread : public CWinThread {
protected:
	CHotKeyThread();
	DECLARE_DYNCREATE(CHotKeyThread)

private:
		HANDLE *m_mutex;
		CHotKeyListener* m_hotKeyListener;
		bool m_useCtrl;
		bool m_useShift;
		bool m_useAlt;
		bool m_useOSKey;
		VIRT_KEY_TYPE m_virtKey;
		


public:
		CHotKeyApp *m_theApp;

public:
	virtual ~CHotKeyThread() {	if (m_mutex) ReleaseMutex(*m_mutex); }
	virtual BOOL InitInstance();
	virtual BOOL ExitInstance();
	
	void setKey(bool useCtrl, bool useShift, bool useAlt, bool useOSKey, VIRT_KEY_TYPE virtKey) {
		m_useCtrl = useCtrl;
		m_useShift = useShift;
		m_useAlt = useAlt;
		m_useOSKey = useOSKey;
		m_virtKey = virtKey;
	}

	inline void mutex(HANDLE *mutex) { m_mutex = mutex; if (m_mutex) WaitForSingleObject(*m_mutex, INFINITE); }

protected:
	DECLARE_MESSAGE_MAP()
};


// CTestFootSwitchApp
// See TestFootSwitch.cpp for the implementation of this class
//



class CHotKeyApp : public CWinApp
{
private:
	HANDLE m_mutex;
	bool m_haveMutex;

public:
	CHotKeyThread* m_hotKeyThread;
	CHotKeyListener* m_hotKeyListener;
public:
	CHotKeyApp();
	virtual ~CHotKeyApp() { if (m_haveMutex) { CloseHandle(m_mutex); m_haveMutex = false;} }

	inline void access(void)  { WaitForSingleObject(m_mutex, INFINITE); }
	inline void release(void) { ReleaseMutex(m_mutex); }
	inline bool haveMutex(void) { return m_haveMutex; }
	inline void set_thread_mutex(void) { if (m_hotKeyThread) m_hotKeyThread->mutex(&m_mutex); }

// Overrides
public:
	virtual BOOL InitInstance();
	virtual BOOL ExitInstance() { if (m_hotKeyThread) m_hotKeyThread->PostThreadMessage(WM_QUIT, 0, 0); return TRUE; }

	inline bool HotKeyTriggered(void) { if (m_hotKeyListener != NULL) return m_hotKeyListener->HotKeyTriggered(); return false;}

	DECLARE_MESSAGE_MAP()
};

extern "C" BOOL PASCAL EXPORT startHotKeyListener(bool useCtrl, bool useShift, bool useAlt, bool useOSKey, VIRT_KEY_TYPE virtKey);
extern "C" BOOL PASCAL EXPORT stopHotKeyListener();


extern "C" BOOL PASCAL EXPORT HotKeyTriggered();
