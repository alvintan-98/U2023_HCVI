// curi_sh_tcpip.h : main header file for the curi_sh_tcpip DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols


// Ccuri_sh_tcpipApp
// See curi_sh_tcpip.cpp for the implementation of this class
//

class Ccuri_sh_tcpipApp : public CWinApp
{
public:
	Ccuri_sh_tcpipApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
