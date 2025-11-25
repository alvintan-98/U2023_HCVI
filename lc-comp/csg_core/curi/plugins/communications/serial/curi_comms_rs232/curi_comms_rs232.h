// curi_comms_rs232.h : main header file for the curi_comms_rs232 DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols


// Ccuri_comms_rs232App
// See curi_comms_rs232.cpp for the implementation of this class
//

class Ccuri_comms_rs232App : public CWinApp
{
public:
	Ccuri_comms_rs232App();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
