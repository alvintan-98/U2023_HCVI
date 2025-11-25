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
// Module: HCVI_LBPresent.cpp
//
// Purpose: LB Present control
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_LBPresent.h"              // class definition.
#include "../check/HCVI_CheckTestIdRegistry.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CalVrfTestIdRegistry.h"
#include "HCVI_DiagUtil.h"
#include "support_lib/phx_system/loadboardPresent.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"

using namespace LTXC;
using namespace DCV;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_LBPresentBypass::Execute(const utl_IPinML& iPins)
{
    int dcvMode = 0;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(HCVI_ck_Registry);
    else
        GenericDlog::useRegistry(HCVI_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());
    LoadboardPresent &lbPresent(LoadboardPresent::reference());
    lbPresent.enable(hwc);
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(BRD_CSR, BRD_CSR_LB_PRESENT_ERR); // clear error
    }

    for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
        // Datalog a pass message to prevent "untested" in the diag summary, and
        // the "uncalibrated" triangle in the SMC+ GUI
        int slot = (*iPinItr).GetBoardSlot();
        GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_LBPresentReset::Execute(const utl_IPinML& iPins)
{
    int dcvMode = 0;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(HCVI_ck_Registry);
    else
        GenericDlog::useRegistry(HCVI_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());
    LoadboardPresent &lbPresent(LoadboardPresent::reference());
    lbPresent.reset(hwc);

    for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
        // Datalog a pass message to prevent "untested" in the diag summary, and
        // the "uncalibrated" triangle in the SMC+ GUI
        int slot = (*iPinItr).GetBoardSlot();
        GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------