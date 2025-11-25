// curi_ni_gpib.h : main header file for the curi_ni_gpib DLL
//

#pragma once

#include "resource.h"		// main symbols


// Ccuri_ni_gpibApp
// See curi_ni_gpib.cpp for the implementation of this class
//

class Ccuri_asl_ttlApp : public CWinApp
{
public:
	Ccuri_asl_ttlApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
