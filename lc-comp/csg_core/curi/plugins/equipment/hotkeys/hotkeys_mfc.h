// hotkeys_mfc.h : main header file for the TestFootSwitch DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols



class CHotKeyMfcApp : public CWinApp
{
public:
	CHotKeyMfcApp();
	virtual ~CHotKeyMfcApp() {}


// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};

