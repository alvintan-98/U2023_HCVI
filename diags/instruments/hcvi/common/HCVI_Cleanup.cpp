/**************************************************************************
 * (c) Copyright 2025-2025, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module : HCVI_Cleanup.cpp
// Description: Class definition for Cleanup tasks. These will be run as
//              mandatory tasks.
//
///////////////////////////////////////////////////////////////////////////

#include "HCVI_Cleanup.h"  //class definition.
#include "HCVI_SafetyManager.h" // for SafetyManager
#include "HCVI_DiagUtil.h"
#include "../check/HCVI_CheckTestIdRegistry.h"
#include "dev/DcvApiDiagSupport.h"
#include "genericDlog.h"
#include "HCVI_CalVrfTestIdRegistry.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"
#include "UnisonDiag.h"
#include "vi/support/hcvi/config/hcviConfigSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace std;
using namespace Core;

LTXC::DCVAPI::DiagStatus HCVI_Cleanup::Execute(const utl_IPinML& iPins)
{
    int dcvMode = 0;
    bool testPassed = true;

    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(HCVI_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(HCVI_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // This completely destroys the singleton, required so HCVI DCV lib can unload
    SafetyManager::cleanup();

    // TODO: Add any cleanup tasks that need to be run here.

#ifdef USE_FPVI_POWERBOX
    // Use SDU control bits
    // cbits 0(lsb) to 1(msb) will control selections for channel 1
    // cbits 2(lsb) to 3(msb) will control selections for channel 2
    // cbits 4(lsb) to 5(msb) will control selections for channel 3
    // cbits 6(lsb) to 7(msb) will control selections for channel 4
    int cbitSlot = 0; // SDU slot
    PinML cbitPins;
    for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
    {
        const Core::ResourceItem &rsrcItem((*pinIter).GetTesterBusResourceItem());
        unsigned chan = rsrcItem2RelativeChannel(rsrcItem); // 0-based channel
        std::stringstream cbitBit0, cbitBit1;
        cbitBit0 << "Slot" << cbitSlot << "_CBIT_" << (chan * 2 + 1);
        cbitBit1 << "Slot" << cbitSlot << "_CBIT_" << (chan * 2 + 2);
        PinML cbitPins0(cbitBit0.str().c_str());
        PinML cbitPins1(cbitBit1.str().c_str());
        cbitPins += cbitPins0;
        cbitPins += cbitPins1;
    } // for pinIter
    //std::cout << "Cleanup::cbitPins: " << cbitPins << std::endl;
    CBIT.Open(cbitPins);
    Cosmos::MicroSecDelay::wait(50000); // Settling time for power switch (50ms)
    HCVI_DcvUtil::sduPowerSupplies(false); // Power off the SDU power supplies for the FPVI power box
#endif

    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr)
        DCV::GenericDlog::DLogPassMessage(sItr.getSlotId(), 0, 0, "", ""); // For SMC+ status

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}