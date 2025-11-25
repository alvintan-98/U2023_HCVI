
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: fxtmu_vrf_wrappers.cpp
//
// Purpose: Class definitions for FXTMU verify wrappers
//
//////////////////////////////////////////////////////////////////////////

#include "fxtmu_vrf_wrappers.h"
#include "tmuck_init.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "StdTimeCalVX6.hxx"
#include "TMU_CalValues.hxx"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include "timecal_Files.hxx"
#include "timecal_Vern.hxx"
#include "timecal_Length.hxx"
#include "timecal_CompAlign.hxx"
#include "timecal_DriveAlign.hxx"
#include "timecal_GroupOffsets.hxx"
#include "timecal_Slew.hxx"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "Unison.h"
#include "dev/DcvApiDiagSupport.h"
#include <stdarg.h>
#include "dev/PinGroupFilter.h"
#include "PinSort.h"
#include "diagLoaders.hxx"  //for clearPatternTimingfileNames

using namespace LTXC;
using namespace DCVAPI;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {

}

LTXC::DCVAPI::DiagStatus FxtmuVrfSetup::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<tmuck_init> inst(new tmuck_init);
	tr_system_reset(DCV_SS);  // loads the SETUP register
	clearPatternTimingfileNames();

	inst->EnableLoadboardInit = false;

	evK_diskload_std_cal( EVk_DCL_PPMU_KEY, 0 );
	evK_diskload_std_cal( EVk_TIMING_KEY, 0 );


	tm_rslt result = inst->Execute();

	utl_IPinMLIter piter;
	unsigned int slot;
	for (piter = iPins.Begin() ; !piter.End() ; piter++)
	{
		slot = (*piter).GetBoardSlot();
		if(result == PASS)
			DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
		else
			DCV::GenericDlog::DLogFailMessage(slot, 0, 0, "", "");
	}
	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus FxtmuTimingVrf::Execute(const utl_IPinML& iPins)
{

    std::unique_ptr< StdTimeCalVX6> inst(new StdTimeCalVX6);
	const char *tmpDigPins=0;
	char digitalPins[16384];
	DiagSupportAPI::GetCharParameter("DigitalPins",  tmpDigPins);
	strncpy(digitalPins, tmpDigPins, sizeof(digitalPins));

	PinML testPinML(digitalPins);
	utl_IPinML iPinsDigital = UTL_GetInternalPinML(testPinML);

    inst->setupTask((evc_Pgid)SortUnisonPinsByEnvisionOrder(iPinsDigital));
    ev_multi_int32 result = inst->Execute();

    PinGroupFilter filterByTMU(iPins, 0);
    utl_IPinML singlePinPerTMU(filterByTMU.PinMLGroup());
    utl_IPinMLIter tmuiter;
	PinGroupFilter filterByBoard(iPinsDigital, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());
	utl_IPinMLIter piter;
	tm_rslt slotresult;
	tm_rslt tmuresult = PASS;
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
    // The dispatcher and DCVBase class will handle reset, abort, etc.
    // The diag only needs to return pass or fail status.
    if (result == PASS)
    	return DCVAPI::DIAGSTATUS_PASS;
    else
    	return DCVAPI::DIAGSTATUS_FAIL;
}

void FxtmuTimingVrf::TaskCleanup(const utl_IPinML& iPins)
{
   std::unique_ptr<StdTimeCalVX6> inst(new StdTimeCalVX6);
   inst->Reset();
}

LTXC::DCVAPI::DiagStatus FxtmuDCVrf::Execute(const utl_IPinML& iPins)
{

    std::unique_ptr< StdTimeCalVX6> inst(new StdTimeCalVX6);

	inst->setupTask((evc_Pgid)iPins.GetPgid());
    ev_multi_int32 result = inst->Execute();

    // The dispatcher and DCVBase class will handle reset, abort, etc.
    // The diag only needs to return pass or fail status.
    if (result == PASS)
    	return DCVAPI::DIAGSTATUS_PASS;
    else
    	return DCVAPI::DIAGSTATUS_FAIL;
}

void FxtmuDCVrf::TaskCleanup(const utl_IPinML& iPins)
{
   std::unique_ptr<StdTimeCalVX6> inst(new StdTimeCalVX6);
   inst->Reset();
}

LTXC::DCVAPI::DiagStatus FxtmuVrfCleanup::Execute(const utl_IPinML& iPins)
{
	utl_IPinMLIter piter;
	unsigned int slot;
	for (piter = iPins.Begin() ; !piter.End() ; piter++)
	{
		slot = (*piter).GetBoardSlot();
		DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
	}
	return DCVAPI::DIAGSTATUS_PASS;
}

