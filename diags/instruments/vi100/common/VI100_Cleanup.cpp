/**************************************************************************
 * (c) Copyright 2021-, Cohu, Inc.                                        *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module : VI100_Cleanup.cpp
// Created: 27/09/2021
// Description:
//             Reset the hardware after a reset or abort
//
// History:
//           27/09/2021  Rev. 1.0  Created
//
///////////////////////////////////////////////////////////////////////////

#include "VI100_Cleanup.h"                                       // Class definition
#include "VI100_DiagUtil.h"
#include "UDSDiagSupport.h"
#include "VI100_Cal_Vrf_TestID_Registry.h"                       // for VI100_ck_Registry
#include "../check/VI100_Check_TestID_Registry.h"
#include "genericDlog.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UnisonDiag.h"
#include "testerbus/hwaccess/HWContext.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "DcvDlogControl.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace DCV;
// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_Cleanup::Execute(const utl_IPinML& iPins)
{
    int dcvMode = 0;
    bool testPassed = true;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    DcvDlogControl::SetStdfEnable(true);    

    // Ungang any channels that may be ganged
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    UTL::PinML viAPinsMaster;
    utl_IPinML viAiPinsMaster;
    VI100_DcvUtil::GetEveryFourAPins(iPins, viAPinsMaster, viAiPinsMaster);
#define DEADBAD_CHECK
#ifdef DEADBAD_CHECK
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());    
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(viAiPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      unsigned val = reg.read(FCM_CSR);
      if ((val == 0xDEADBAD1) || (val == 0xDEADBAD2))
        UTL_ReportError(UTL_ERR_GENERIC_OK_DIALOG, "DEADBAD1/DEADBAD2 detected");
    }
#endif

    VI.Gate(viAPinsMaster, VI_GATE_OFF_LOZ);
    VI.SetConfigIndependent(viAPinsMaster);
    
    VI100_DcvUtil::SafeMode(iPins, true /*resetSwitches*/);    
    
    // Reset the rails back to SW default safely
    VI100_DcvUtil::ResetRails(viAiPins);

    VI.Initialize(viAPins);

    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        DCV::GenericDlog::DLogPassMessage(sItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

