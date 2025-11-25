//-----------------------------------------------------------------------------
/*
 * (c) Copyright 2003 Credence Systems Corporation, Inc.
 * This computer program includes Confidential, Proprietary Information
 * and is a trade secret of Credence Systems Corporation. All use, disclosure, and/or
 * reproduction is prohibited unless authorized in writing by an officer
 * of Credence Systems Corporation. All Rights Reserved.
*/
//-----------------------------------------------------------------------------
#ifdef _WINDOWS
// Make sure we have the afx versions now.
#include "stdafx.h"
#endif

#include <iostream>

#include "Error.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


//-----------------------------------------------------------------------------
//
// This function prints an error message
//
// Parameters:
// description - what the program was doing when the error occurred
// error       - what the error was (may be NULL)
// detail      - detailed information about the error (may be NULL)
//
//-----------------------------------------------------------------------------
void PrintError(const char *description, const char *error, const char *detail)
{
	std::cerr << description;
	if (error != NULL)
	{
		std::cerr << " - " << error;
	}
	std::cerr << std::endl;
	if (detail != NULL)
	{
		std::cerr << detail << std::endl;
	}
}

