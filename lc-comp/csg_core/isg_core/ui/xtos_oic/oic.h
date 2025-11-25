// oic.h : main header file for the oic application
//
#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

#include "LoadConfigWnd.h"
#include "StOperatnlWnd.h"
#include "TestResults.h"
#include "CummYieldPerSite.h"

#include "WaferTestResults.h"
#include "TestProgOutput.h"
#include "ToolsEng.h"
#include "MiscWnd.h"

#include "MiscDialogW.h"

// CoicApp:
// See oic.cpp for the implementation of this class
//

class CoicApp : public CWinApp
{
private:
public:
	CoicApp();

protected:
	const static int maxAmountOfWindows =10;
public:
				
// Overrides
public:
	virtual BOOL InitInstance();
	CLoadConfigWnd		*pLoadConfingWnd ;
protected:
// Implementation
	afx_msg void OnAppAbout();
	afx_msg void OnOpenWindows();
	afx_msg void OnTestResults();
	afx_msg void OnShowConfigWnd();
	afx_msg void OnLockUnlockPositions();
	afx_msg void OnLoadPositions();
	afx_msg void OnSavePositions();
	DECLARE_MESSAGE_MAP()
public:
	// // display window
	void OnShowTestProgramOutput(void);
};

extern CoicApp theApp;
