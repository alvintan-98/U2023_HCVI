#pragma once

/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.


namespace LTXC {
namespace DCVAPI {

	// Return status for DcvTaskBase::Execute() method
	enum DiagStatus
	{
		DIAGSTATUS_NO_STATUS   = 0x0,  // Nothing assigned yet
		DIAGSTATUS_PASS        = 0x1,  // Task passed
		DIAGSTATUS_FAIL        = 0x2,  // Task failed
		DIAGSTATUS_DONE        = 0x4,  // Non test Task completed
		DIAGSTATUS_ERROR       = 0x20  // System error, driver fault, etc.
	};

}
}
