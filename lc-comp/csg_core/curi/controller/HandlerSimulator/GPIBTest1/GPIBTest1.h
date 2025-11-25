// GPIBTest1.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols


// CGPIBTest1App:
// See GPIBTest1.cpp for the implementation of this class
//

class CGPIBTest1App : public CWinApp
{
public:
	CGPIBTest1App();

// Overrides
	public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
};

extern CGPIBTest1App theApp;