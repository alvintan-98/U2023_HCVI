#pragma once
/****************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
// This file several helper methods used in multiple places for the Helios driver.

#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/ResourceMemory.h"
#include "testerbus/resource/NestedRsrcIter.h"
#include <math.h>

namespace LTXC {
    namespace Helios {

	// For runtime usage to convert adapterboad tx/rx[p|n] resources to SV3D-lane resources.
	class SV3DResourceConverter : public Core::SitelessHwResource {
	  void convertRsrcMask();
	public:
	  SV3DResourceConverter(const Resource&);
	  SV3DResourceConverter(const SV3DResourceConverter&);
	  SV3DResourceConverter &operator=(const Resource&);
	  SV3DResourceConverter &operator=(const SV3DResourceConverter&);
	};

	// For runtime usage to convert SV3D-Lane to adapterboad tx/rx[p|n] resources
        // Output is a plain Resource which has Site capability.
	class SV3DSiteLaneConverter : public Core::Resource {
	void convertRsrcMask();
	public:
	  SV3DSiteLaneConverter(const Resource &lanes);
	  SV3DSiteLaneConverter &operator=(const Resource &lanes);
	};
    }
}

