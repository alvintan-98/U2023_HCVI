
/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VcoPreCal.cpp
//
// Purpose: Calibrate the FX digital patgen VCO, but do not save
// the cal values in the cal file.
//
//////////////////////////////////////////////////////////////////////////

// Envision header files
#include "VcoPreCal.h"
#include "VX6/timecal_Vern.hxx"

// Unison header files
#include "dev/PinGroupFilter.h"
#include "support_lib/include/xs/XS_Utilities.h"    // XS_VerifyPinGroup

using namespace DCV;

VcoPreCal::VcoPreCal() 
{
}

// Calibrate the FX digital patgen VCO, but do not save
// the cal values in the cal file.
LTXC::DCVAPI::DiagStatus VcoPreCal::Execute(const utl_IPinML& iPins)
{
	using namespace LTXC::DCVAPI;
	DiagCriteriaInt vcoLogger(0xA, 0x2, 0xE);
	vcoLogger.displayTestTitle("tmu_ck: VCO Cal Chk");

	// iPins is the FXTMU pin list.  VCO cal operates on the digital pins, and
	// we are going to calibrate the VCO for all pins, regardless of the user
	// pin selection.
	UTL::PinML testPinML("ALL_digital");
	utl_IPinML iPinsDigital = UTL_GetInternalPinML(testPinML);

	// The following legacy Envision objects are instantiated solely so we can
	// call the EVc_VernCalClass::calVco method with all the proper arguments.
	CalDLOG *dlog = new CalDLOG;  //Create datalog object
	EV_Pgid temppgid = iPinsDigital.GetPgid();
	XS_VerifyPinGroup(temppgid);
	FcalModeVector dummyModes(0);
	EVc_PinAttrs *pinAttrs = new EVc_PinAttrs(temppgid,
		temppgid, EVf_DiagCal, dummyModes, 0);
	EVc_TCalPrims *tcal_prims = new EVc_TCalPrims(*pinAttrs);
	EVc_VernCalClass vernCal(*pinAttrs, *tcal_prims, dlog);

	utl_IPinMLIter piter;
	for (piter = iPinsDigital.Begin() ; !piter.End() ; piter++) {
		EV_Pgid pgid = (*piter).GetPgid();
		int chan = pgid.GetTCNum();
		int vcoVal = 0;
		DiagCriteriaInt vcoLogger(0xA, 0x2, 0xE);

		if ((chan % 16 == 0)) {
			vcoVal = tr_sp->hwp_to_hw ? vernCal.CalVCO(EVc_VernCalClass::VCO_CT, chan) : 0xA;
			vcoLogger.between(chan, vcoVal, "CT PATGEN PLL");
		}

		vcoVal = tr_sp->hwp_to_hw ? vernCal.CalVCO(EVc_VernCalClass::VCO_Pin, chan) : 0xA;
		vcoLogger.between(chan, vcoVal, "Channel PATGEN PLL");
	}  // for piter

	// Examine the digital pin results for all tested slots, and set the
	// TMU slot result accordingly.  This is done to prevent blank
	// (missing) results in the SMC+ GUI summary.
	PinGroupFilter filterByTMU(iPins, 0);
	utl_IPinML singlePinPerTMU(filterByTMU.PinMLGroup());
	PinGroupFilter filterByBoard(iPinsDigital, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());
	utl_IPinMLIter tmuiter;
	tm_rslt slotresult, tmuresult;
	tmuresult = PASS;
	unsigned int slot, tmu_slot;
	for (piter = singlePinPerBoard.Begin() ; !piter.End() ; piter++)
	{
		slot = (*piter).GetBoardSlot();
		slotresult = DCV::GenericDlog::getSlotResult(slot);
		if(slotresult == FAIL)
			tmuresult = FAIL;
	}
	for (tmuiter = singlePinPerTMU.Begin() ; !tmuiter.End() ; tmuiter++)
	{
		tmu_slot = (*tmuiter).GetBoardSlot();
		if(tmuresult == PASS)
			DCV::GenericDlog::DLogPassMessage(tmu_slot, 0, 0, "", "");
		else
			DCV::GenericDlog::DLogFailMessage(tmu_slot, 0, 0, "", "");
	}

	return LTXC::DCVAPI::DIAGSTATUS_PASS;
}
