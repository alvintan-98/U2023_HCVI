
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
// Module: Clipon_DcvUtil.cpp
//
// Purpose: CLIPON Diag Utility functions
//
//////////////////////////////////////////////////////////////////////////

#include "dev/Clipon_DcvUtil.h"
#include "UDSDiagSupport.h"
#include "utl_PinML.h"
#include "testerbus/resource/RsrcItemIter.h"

//#define SHOW_DEBUG

using namespace LTXC;


// Return a list of Clipon pins to test that will be valid if the instrument
// is a true Clipon, or a Tophat (e.g. UCST).  The utl_IPinML pin list passed
// in by SMC+ is valid only if the instrument name is Clipon.  Otherwise,
// synthesize a pin list from the testerbus resource.
// Args:
//   original_iPins - the original pin list as passed in from the UDS
//                    infrastructure.
//   clipon_iPins   - the corresponding Clipon pin list (return val).
//                    infrastructure.
void Clipon_DcvUtil::getCliponTestPins(const utl_IPinML& original_iPins, utl_IPinML& clipon_iPins)
{
	// If Clipon is present (as an instrument), just return the incoming pin
	// list.
	if (original_iPins.GetNumPins() > 0) {
		clipon_iPins = original_iPins;
		return;
	}

	Core::Resource cliponRsrc = Core::ResourceManager::Reference().getNullResource();
	getCliponTestPinsRsrc(original_iPins, cliponRsrc);

	// Synthesize the new utl_IPinML from the testerbus Resources, one pin at a
	// time.  iPins is static, because this function returns a reference.
	static utl_IPinML iPins;
	UTL::PinML pins;
	clipon_iPins = utl_IPinML::NullIPinML();
	for (Core::RsrcItemIter rItr(cliponRsrc); !rItr.atEnd(); ++rItr) {
		utl_PinSRec const & pinRec = utl_PinSRec::Lookup((*rItr).getFirstResourceItem());
		int pgid = pinRec.GetPgid();
		pins += UTL_GetPinMLFromPgid(pgid);
	}
	clipon_iPins = UTL_GetInternalPinML(pins);

	return ;
}

void Clipon_DcvUtil::getCliponTestPinsRsrc(const utl_IPinML& original_iPins, Core::Resource& cliponRsrc)
{
	// If Clipon is present (as an instrument), just return the incoming pin
	// list.
	if (original_iPins.GetNumPins() > 0) {
		cliponRsrc = original_iPins.GetFilteredTesterBusResource();
		return;
	}

	// Convert utl_IPinML to (unfiltered) PinML.
	// Obtain all configured (user-selected) pins, regardless of HwType.
	utl_IPinML configPins = DiagSupportLib::GetConfiguredPins();
#ifdef SHOW_DEBUG
	cout << "GetConfiguredPins = " << configPins << endl;
#endif

	// Convert utl_IPinML to a testerbus resource.
	Core::Resource rsrc(configPins.GetFilteredTesterBusResource());
#ifdef SHOW_DEBUG
	cout << "Testerbus resource for GetConfiguredPins = " << rsrc << endl;
#endif

	// Find intersection of user-selected resources (pins) and installed Tophat
	// pins.
	Core::Resource tophatRsrc("LTXC_TAILOR_TOPHAT");
#ifdef SHOW_DEBUG
	cout << "resource LTXC_TAILOR_TOPHAT = " << tophatRsrc << endl;
#endif
	rsrc &= tophatRsrc;
	cliponRsrc = rsrc;
#ifdef SHOW_DEBUG
	cout << "intersection = " << cliponRsrc << endl;
#endif

	return;
}
