// uf200_comms_loopback.h : main header file for the uf200_comms_loopback DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols



class Cuf200_comms_loopbackApp : public CWinApp
{
public:
	Cuf200_comms_loopbackApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
