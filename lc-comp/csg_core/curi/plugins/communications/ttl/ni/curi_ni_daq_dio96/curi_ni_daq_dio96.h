// curi_ni_daq_dio96.h : main header file for the curi_ni_daq_dio96 DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols


// Ccuri_ni_daq_dio96App
// See curi_ni_daq_dio96.cpp for the implementation of this class
//

class Ccuri_ni_daq_dio96App : public CWinApp
{
public:
	Ccuri_ni_daq_dio96App();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
