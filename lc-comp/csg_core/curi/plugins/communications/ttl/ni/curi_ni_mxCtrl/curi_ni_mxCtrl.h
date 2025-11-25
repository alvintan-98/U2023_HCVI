// curi_ni_mxCtrl.h : main header file for the curi_ni_mxCtrl DLL
//

#pragma once

#include "resource.h"		// main symbols


// Ccuri_ni_mxCtrlApp
// See curi_ni_mxCtrl.cpp for the implementation of this class
//

class Ccuri_ni_mxCtrlApp : public CWinApp
{
public:
	Ccuri_ni_mxCtrlApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
