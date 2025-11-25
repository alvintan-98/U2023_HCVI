#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

// @cond INTERNAL

/*
 * dev/UTLTailorSupport.h
 * Structure definitions in /vobs/idrivers/include/dev/dev/UTLTailorSupport.h
 * This file is meant to contain common definitions between the generic
 * and physical drivers, such as the structures passed down via
 * properties. This file is separate from the TAILOR.h to reduce the
 * compile time for the user.
 * The file has to be included from the
 * /vobs/idrivers/include/dev/UnisonDriver.h header file.
 */

#include "UTLPropertyManager.h"

static const char * const TAILOR_NAME     = "tailor";
static const char * const TAILOR_GDT_NAME = "TAILOR";

extern UTL_PROPERTY_MANAGER *TailorPropertyManager;

namespace UTL {
	// Enums to identify properties for TAILOR
	// For backwards compatability add new enums to the end of the list!
	enum TAILOR_PR {
		TAILOR_PR_INVALID = -1,
		// Apps properties
		TAILOR_PR_ABUS_CONNECT_QUERY,
		TAILOR_PR_ABUS_CONNECT_SETUP,
//		TAILOR_PR_CONNECT_STATE_ABUS,

		// Diag-specific properties
	};
} // namespace UTL

// TAILOR GDT properties
enum TAILOR_GDT_PR {
	TAILOR_GDT_PR_NUMBER	// number of GDT properties - must be last
};

	// TAILOR GDT operations
enum TAILOR_GDT_OP {
	TAILOR_GDT_OP_NUMBER	// number of GDT operation - must be last
};

enum TAILOR_GDT_PANEL {
	TAILOR_GDT_PANEL,
	TAILOR_GDT_PANEL_SECONDARY
};

//-----------------------------------------------------------------------------
// TAILOR_GDT_Instrument Class
//-----------------------------------------------------------------------------
class TAILOR_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
public:
	TAILOR_GDT_Instrument(int hwType) : UTL_GDT_INSTRUMENT(TAILOR_GDT_NAME, hwType) {}
	~TAILOR_GDT_Instrument() {}

	int OnLoad() { return 0; }
	int OnUnload() { return 0; }

	int Initialize();
	void GetProperties(PinML const &pins);
	void CheckProperties(PinM const &pin);
	void ApplyProperties(PinM const &pin);
	void DoOperation(PinML const &pins, int operation);

	virtual	void InitializeSpecific();
};
// @endcond
