// curi_ni_ddkCtrl.h : main header file for the curi_ni_ddkCtrl DLL
//

#pragma once

#include "resource.h"		// main symbols


// Ccuri_ni_ddkCtrlApp
// See curi_ni_ddkCtrl.cpp for the implementation of this class
//

class Ccuri_ni_ddkCtrlApp : public CWinApp
{
public:
	Ccuri_ni_ddkCtrlApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
