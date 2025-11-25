// 55v8_comms_loopback.h : main header file for the 55v8_comms_loopback DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols



class C55v8_comms_loopbackApp : public CWinApp
{
public:
	C55v8_comms_loopbackApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
