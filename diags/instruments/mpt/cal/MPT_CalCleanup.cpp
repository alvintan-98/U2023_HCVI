//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Description:
//             Implementation of MPT vernier span calibration.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "instruments/mpt/cal/MPT_CalCleanup.h"  //class definition.
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs
#include "config/phx_mp1/MP1Globals.h"
#include "genericDlog.h"

#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"

using namespace LTXC;

// ================================================================
MPT_CalCleanup::MPT_CalCleanup()
{
};

LTXC::DCVAPI::DiagStatus MPT_CalCleanup::Execute(const utl_IPinML& iPins)
{
	using namespace DCV;
	using namespace LTXC::PHX_MP1::SEG1::PAT;

	// No test title for the cleanup function -- we don't want it to appear in
	// the diag summary.

	//Populate groupRsrc from iPins
	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, groupRsrc);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(groupRsrc);

	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource(*sItr);
		reg.write(ST_LAT_DLY, MP1_TO_DPIN96_POST_MOON_LATENCY);
		DCV::GenericDlog::DLogPassMessage(sItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
	}

	// The real determination of status is done in class DCVBase.  The value
	// returned here can be either pass or fail (but, not abort or incomplete).
	return (DCVAPI::DIAGSTATUS_PASS);

}  //MPT_CalCleanup::Execute

