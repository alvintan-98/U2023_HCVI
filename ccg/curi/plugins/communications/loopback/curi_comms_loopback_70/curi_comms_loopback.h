// curi_comms_loopback.h : main header file for the curi_comms_loopback DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols


// Ccuri_comms_loopbackApp
// See curi_comms_loopback.cpp for the implementation of this class
//

class Ccuri_comms_loopbackApp : public CWinApp
{
public:
	Ccuri_comms_loopbackApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
