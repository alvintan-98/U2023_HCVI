
/*************************************************************************\
 * (c) Copyright 2020, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_BasicTasks.cpp
//
// Purpose: Do basic tasks common to chk, cal, and vrf.
//
// History:
//          03/17/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "../check/PD3x_Chk_TestID_Registry.h"
#include "../cal/PD3x_Cal_TestID_Registry.h"
#include "../verify/PD3x_Vrf_TestID_Registry.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "UnisonDlog.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "../common/PD3x_DiagUtil.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"              // PD3x registers
#include "PD3x_BasicTasks.h"


using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PD3x;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1::PD3;


LTXC::DCVAPI::DiagStatus PD3x_RailPwrMode::Execute(const utl_IPinML& iPins)
{
    int dcvModeInt(0);
    int pwrMode(1);
    bool modeChanged(true);

    DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
    DiagSupportLib::GetTaskParameter("PwrMode", pwrMode, 1);
    DcvMode dcvMode((DcvMode)dcvModeInt);

    switch (dcvMode) {
        case CHECKER:
            GenericDlog::useRegistry(PD3x_ck_Registry);
            break;
        case CALIBRATE:
            GenericDlog::useRegistry(PD3x_cal_Registry);
            break;
        case VERIFY:
            GenericDlog::useRegistry(PD3x_vrf_Registry);
            break;
        default:
            break;
    }

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    if (pwrMode == 2) {
        modeChanged = RuntimeManager::Reference().setComplianceMode(iPins, COMPLIANCE_MODE_25V);
    } else {
        modeChanged = RuntimeManager::Reference().setComplianceMode(iPins, COMPLIANCE_MODE_12p5V);
        // Set to high accuracy mode to get high accuracy license before using 6.25V range
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
    }

    //Check that software and hardware compliance mode have not gone out of sync. If so re-enforce their expected states.
    bool modeHwSwMatch(true);
    Core::HWContext hwc;
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {   
        // Push resource into the hardware context for access.Node
        Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
        Core::Register  &reg(hwc.getRegister());
        reg.setResource(hwc.getResource());
        unsigned rail((reg.read(CONTROL) & CONTROL_MODE) >> CONTROL_MODE_OFFSET);
        rail += 1; // match pwrMode format
        modeHwSwMatch &= (rail == pwrMode);
    } //for (SegmentRsrcIter

    if (!modeHwSwMatch) {
        modeChanged = RuntimeManager::Reference().reEnforceComplianceMode(iPins);
    }

    if (modeChanged) {
        VI.Initialize(pins);
        DIGITAL.Initialize(pins);
    }

    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        int slotNum(sItr.getSlotId());

        //Setting complicance mode will load Master DAC and per channel DAC calibration into the PMU IC,
        //this section will rewrite the cal registers in the PMU IC back to default in checkers.
        if (dcvMode == CHECKER) {
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
            PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));
            Core::Resource const & rsrc(calData.dac.masterDac.getManagedRsrcs());
            Core::HWContext::ResourcePusher pusher(hwc, rsrc);
            calData.dac.masterDac.writeDefaultsToHw(hwc);
            calData.dac.masterDacLSB.writeDefaultsToHw(hwc);
        }

        DCV::GenericDlog::DLogPassMessage(slotNum, 0, 0, "", "");  //For SMC+ status
    }

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}
