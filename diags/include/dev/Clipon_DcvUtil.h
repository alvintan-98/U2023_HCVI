#pragma once

/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: Clipon_DcvUtil.h
//
// Purpose: CLIPON Diag Utility functions
//
//////////////////////////////////////////////////////////////////////////


class utl_IPinML;
namespace LTXC {
namespace Core {
	class Resource;
}
}

class Clipon_DcvUtil
{
	public:
		// Return a list of Clipon pins to test that will be valid if the
		// instrument is a true Clipon, or a Tophat (e.g. UCST).  The utl_IPinML
		// pin list passed in by SMC+ is valid only if the instrument name is
		// Clipon.  Otherwise, synthesize a pin list from the testerbus resource.
		// Args:
		//   original_iPins - the original pin list as passed in from the UDS
		//                    infrastructure.
		//   clipon_iPins   - the corresponding Clipon pin list (return val).
		//                    infrastructure.
		static void getCliponTestPins(const utl_IPinML& original_iPins, utl_IPinML& clipon_iPins);

		// Similar to getCliponTestPins, but returns a testerbus Resource instead of
		// utl_IPinML.
		static void getCliponTestPinsRsrc(const utl_IPinML& original_iPins, LTXC::Core::Resource& cliponRsrc);

};

