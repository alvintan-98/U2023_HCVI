
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : GX1_RegisterTest.cpp
// Purpose: Register Test for GX1
// History: 03/27/2013 Ming Fu.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"                                        // for class definition.
#include "PHX_GX1_SPEARLET_RegTest.h"
#include "config/phx_gx1/GX1Globals.h"                          // for MAX_CHANNELS_PER_SECTION
#include "GX1_Check_TestID_Registry.h"                          // for GX1_ck_Registry
#include "genericDlog.h"                                        // for GenericDlog::
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_GX1_SPEARLET;
using namespace DCV;                                            // for GenericDlog::

LTXC::DCVAPI::DiagStatus Spearlet_RegisterTest::Execute(const utl_IPinML& iPins)
{
	GenericDlog::useRegistry(GX1_ck_Registry);

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

	if(taskName.compare("Spearlet Databus Chk") == 0)
	{
		GenericDlog::DLogTestTitle("Spearlet Databus");
	}
	else
	{
		GenericDlog::DLogTestTitle("Spearlet Register");
	}

	return GX1_RegisterTest::GX_RegisterTest(iPins, MAX_CHANNELS_PER_SECTION, &(PHX_GX1_SPEARLET_REGTEST[0]));
}

