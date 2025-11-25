#ifndef D10RemInHandler_h_included
#define D10RemInHandler_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       D10RemInHandler.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/8/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    D10 system remote input handler.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/8/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wx/thread.h"

class D10RemInHandler : public wxThread
{
public:
	D10RemInHandler() 
	  : wxThread(wxTHREAD_JOINABLE) {}
	virtual ~D10RemInHandler() {}

private:
	D10RemInHandler(const D10RemInHandler& source);
	D10RemInHandler& operator=(D10RemInHandler& source);

	virtual ExitCode Entry();
};

#endif // #ifndef D10RemInHandler_h_included
