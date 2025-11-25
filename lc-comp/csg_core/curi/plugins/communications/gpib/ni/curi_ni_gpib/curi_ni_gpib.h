// curi_ni_gpib.h : main header file for the curi_ni_gpib DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols


// Ccuri_ni_gpibApp
// See curi_ni_gpib.cpp for the implementation of this class
//

class Ccuri_ni_gpibApp : public CWinApp
{
public:
	Ccuri_ni_gpibApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
