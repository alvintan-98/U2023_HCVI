/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_HVAuthzd.cpp
//
// Purpose: HVAuthzd control
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_HVAuthzd.h"
#include "../check/HCVI_CheckTestIdRegistry.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CalVrfTestIdRegistry.h"
#include "HCVI_DiagUtil.h"
#include "support_lib/phx_system/hvAuthorized.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter

using namespace LTXC;
using namespace DCV;
using namespace LTXC::PHX_HCVI;

//------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_HVAuthzdEnable::Execute(const utl_IPinML& iPins)
{
    int dcvMode = 0;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(HCVI_ck_Registry);
    else
        GenericDlog::useRegistry(HCVI_cal_vrf_Registry);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());
    HvAuthorized &hvAuthzd(HvAuthorized::reference());
    hvAuthzd.enable(hwc);

    for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
        // Datalog a pass message to prevent "untested" in the diag summary, and
        // the "uncalibrated" triangle in the SMC+ GUI
        int slot = (*iPinItr).GetBoardSlot();
        GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_HVAuthzdDisable::Execute(const utl_IPinML& iPins)
{
    int dcvMode = 0;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(HCVI_ck_Registry);
    else
        GenericDlog::useRegistry(HCVI_cal_vrf_Registry);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());
    HvAuthorized &hvAuthzd(HvAuthorized::reference());
    hvAuthzd.reset(hwc);

    for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
        // Datalog a pass message to prevent "untested" in the diag summary, and
        // the "uncalibrated" triangle in the SMC+ GUI
        int slot = (*iPinItr).GetBoardSlot();
        GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------