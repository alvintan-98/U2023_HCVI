//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2015 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_DeskewSetup.cpp
// Description:
//             Implementation of the class for the MPT board de-skewe setup
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "MPT_DeskewSetup.h"  //class definition.
#include <math.h>

// These header files include various API's useful for diagnostics.

#include "manager/ThreadInfo.h"

#include "genericDlog.h"              // for GenericDlog::
#include "MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry

#include "common/MPT_CalfileTask.h"


#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"

#include "testerbus/manager/TesterBusIf.h"                      // for TesterBusIf
#include "dcvFindLib.h"
//#include "MPT_TCalCommon.h"  //for MPT_TCalFreqs

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace PHX_MP1;

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());
    MP1SetPeriod *setPerObj(MP1SetPeriod::instance());

};  //end of namespace


MPT_DeskewSetup::MPT_DeskewSetup()
{
#if 0
    int cnt;
    //Null finger pointers
    for (cnt = 0; cnt < 20; cnt++)
      fingerMap[cnt] = NULL;

    for (cnt = 32; cnt < 42; cnt++)
      fingerMap[cnt] = NULL;

    for (int i=0; i<14; i++){
      _compRef1p5[i] = 1.5;
    }
#endif

    debugEnable = false;
};


MPT_DeskewSetup::~MPT_DeskewSetup()
{
#if 0
    _charNoVal = -100.0;
    int cnt;
    //Re-null the finger board pointers.
    //Null finger pointers
    for (cnt = 0; cnt < 20; cnt++)
      fingerMap[cnt] = NULL;

    for (cnt = 32; cnt < 42; cnt++)
      fingerMap[cnt] = NULL;
#endif
};


DCVAPI::DiagStatus MPT_DeskewSetup::Execute(const utl_IPinML& iPins)
{
    using namespace UTL;

    GenericDlog::useRegistry(MPT_cal_Registry);
    GenericDlog::DLogTestTitle("De-skew Setup");

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    Core::Register &reg(hwc.getRegister());  //Used for register access

    bool tempBool;
    if (DiagSupportLib::GetCharParameter("DriveCalDebug", tempBool))
	debugEnable = (tempBool == true);
    else
	debugEnable = false;

#if 0
    //Loop on all slots - setup HW
    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
	//
	//Do basic setup of hardware
	//

//	int slot = slotItr.getSlotId();
	//	printf("Initializing slot %d\n", slot);

	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
	reg.setResource(hwc.getResource());  //Set reg to current resource

    }
#endif

//    PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());

    PinGroupFilter filtGrpBy1(iPins, 1 );
    SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());


    //Load the patterns on all the MPT boards.
    std::string fileName = GetPatternFilePath("mpt","pinAlign.pat");
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
//    SeqSetup(rsrc);

    if (debugPrint())
	DCV::GenericDlog::DLog(23456,
			       0, 0,
			       0, 0, 0, 0,
			       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,
			       "MPT_DeskewSetup before file load", 0);

    MP1SetPeriod::instance()->setCalibrationProgram(true);
    loader->load(fileName.c_str(), hwc, true);

//    if (debugPrint() && (DEBUG_BITS & DRIVE_ALIGN_DEBUG_INFO))
//	printf("Checking UI slip state after pattern load\n");

    Core::HWContext::ResourcePusher slipPush(hwc, rsrc);

    if (debugPrint())
	DCV::GenericDlog::DLog(23456,
			       0, 0,
			       0, 0, 0, 0,
			       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,
			       "MPT_DeskewSetup before findInitialSlipState", 0);

//    if (debugPrint() && (DEBUG_BITS & DRIVE_ALIGN_DEBUG_INFO))
//	printf("Finding initial UI slip state\n");
    setPerObj->findInitialSlipState(hwc);

    if (debugPrint())
	DCV::GenericDlog::DLog(23456,
			       0, 0,
			       0, 0, 0, 0,
			       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,
			       "MPT_DeskewSetup after findInitialSlipState", 0);

    Core::HWContext::ResourcePusher pushit2(hwc, rsrc);  //Populate hwc with slotItr contents
    reg.setResource(hwc.getResource());  //Set reg to current resource
    reg.write(STARTUP_DLY, 0);  //Make sure this is 0
    reg.write(ST_LAT_DLY, 0);  //Make sure this is 0

    MP1SetPeriod::instance()->setCalibrationProgram(false);
    //Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);
    setPerObj->check4UiSlip(hwc);
    MP1SetPeriod::instance()->setCalibrationProgram(true);

    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ )
    {
	int slot = (*slotItr).first;
	utl_IPinML thisSlotIPinMl =((*slotItr).second);
	Core::Resource thisSlotRsrc(thisSlotIPinMl.GetFilteredTesterBusResource());
	Core::HWContext::ResourcePusher pushitForThisSlot(hwc, thisSlotRsrc);

#if 0
	bool fingerStat=false;
	if ((fingerMap[slot] != NULL) || simMode)
	    fingerStat=true;

	DCV::GenericDlog::DLog(0, "Check Finger Board",  fingerStat,
			       TRUE , TRUE, U_BOOL, "", slot, 0);
#endif

	//f (debugPrint() && (DEBUG_BITS & DRIVE_ALIGN_DEBUG_INFO))
//   printf("Checking UI slip state after port-to-port/pin-to-pin cal\n");

	MP1SetPeriod::instance()->setCalibrationProgram(false);
	Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);
	setPerObj->check4UiSlip(hwc);
	MP1SetPeriod::instance()->setCalibrationProgram(true);


//	    Core::HWContext::ResourcePusher pushit3(hwc, thisSlotRsrc);// TODO: Don't need to push it again.
//	    loader->clearFlag(hwc, 0);
//	    Cosmos::MicroSecDelay::wait(500);   //0.5mSec sec Settling time for the loop to stop

	DCV::GenericDlog::DLog(0, "De-skew setup",  TRUE,
			       TRUE , TRUE, U_BOOL, "", slot, 0);
    }  //slot loop

//    Core::HWContext::ResourcePusher pushit3(hwc, rsrc); // TODO: Don't need to push it again.
//    loader->abort(hwc);
//    loader->unload(hwc);

    return (DCVAPI::DIAGSTATUS_PASS);
}  //MPT_DeskewSetup::Execute

void MPT_DeskewSetup::TaskCleanup(const utl_IPinML& iPins)
{
    if (debugPrint())
	printf("Executing MPT_DeskewSetup::TaskCleanup\n");

  MP1SetPeriod::instance()->setCalibrationProgram(false);
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

  Core::HWContext::ResourcePusher pushit(hwc, rsrc);
  loader->abort(hwc);
  loader->unload(hwc);

//  PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());
//  DIGITAL.SetDriveMode(pins_Ml, DIGITAL_DRV_MODE_OFF);
//  DIGITAL.SetLoadMode(pins_Ml, DIGITAL_LD_MODE_VTT);
//  DIGITAL.SetDriveState(pins_Ml, DIGITAL_DRV_STATE_OFF);
//  DIGITAL.Disconnect(pins_Ml, DIGITAL_DCL_TO_DUT);
}
