// curi_twacComms.h : main header file for the curi_twacComms DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols


// Ccuri_twacCommsApp
// See curi_twacComms.cpp for the implementation of this class
//

class Ccuri_twacCommsApp : public CWinApp
{
public:
	Ccuri_twacCommsApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
