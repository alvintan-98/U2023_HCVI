// TimingVCD.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CTimingVCDApp:
// See TimingVCD.cpp for the implementation of this class
//

class CTimingVCDApp : public CWinApp
{
public:
	CTimingVCDApp();

// Overrides
	public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
};

extern CTimingVCDApp theApp;