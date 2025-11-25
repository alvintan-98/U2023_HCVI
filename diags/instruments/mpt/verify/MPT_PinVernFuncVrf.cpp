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
//             Implementation of MPT pin vernier verification using a loop-back card
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>
#include "instruments/mpt/verify/MPT_PinVernFuncVrf.h"  //class definition.

#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"

#include "genericDlog.h"              // for GenericDlog::
#include "instruments/mpt/verify/MPT_Verify_TestID_Registry.h"  // for MPT_cal_Registry

#include "instruments/mpt/common/MPT_CalfileTask.h"


using namespace LTXC;
using namespace DCV;  //for DLOG

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    int _testType = 0;
};

MPT_PinVernFuncVrf::MPT_PinVernFuncVrf()
{
}


LTXC::DCVAPI::DiagStatus MPT_PinVernFuncVrf::Execute(const utl_IPinML& iPins)
{
    using namespace UTL;

    GenericDlog::useRegistry(MPT_vrf_Registry);
    GenericDlog::DLogTestTitle("PE Vernier Linearity Verify Using Functional Test");

    //Get debug parameters
    bool tempBool;
    if (DiagSupportLib::GetCharParameter("PinVernExtVrfDebug", tempBool ))
	debugEnable = (tempBool == true);
    else
	debugEnable = false;

    unsigned int tempUnsigned;
    if (DiagSupportLib::GetCharParameter("CalDebugBits", tempUnsigned))
	DEBUG_BITS = tempUnsigned;
    else
	DEBUG_BITS = 0;

    int tempInt;
    if (DiagSupportLib::GetCharParameter("TestType", tempInt))
	_testType = tempInt;
    else
	_testType= -1;

    DCV::GenericDlog::DLog(0, 0, 0,
			   0, 0, 0, 0,
			   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
			   "Test DLOG for Pin Vernier Functional task", 0);

    //Populate groupRsrc from iPins
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, groupRsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(groupRsrc);


    // The real determination of status is done in class DCVBase.  The value
    // returned here can be either pass or fail (but, not abort or incomplete).
    return (DCVAPI::DIAGSTATUS_PASS);
}


void MPT_PinVernFuncVrf::TaskSetup(const utl_IPinML& iPins)
{
    printf("Executing PinVernExtVrf::TaskSetup\n");
}

void MPT_PinVernFuncVrf::TaskCleanup(const utl_IPinML& iPins)
{
    printf("Executing PinVernExtVrf::TaskCleanup\n");
}
