// cmos_curi_external_API.h : main header file for the cmos_curi_external_API DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols


// Ccmos_curi_external_APIApp
// See cmos_curi_external_API.cpp for the implementation of this class
//

class Ccmos_curi_external_APIApp : public CWinApp
{
public:
	Ccmos_curi_external_APIApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
