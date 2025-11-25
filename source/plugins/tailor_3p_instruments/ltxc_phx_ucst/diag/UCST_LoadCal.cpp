
/*************************************************************************\
 * (c) Copyright 2022, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: UCST_LoadCal.cpp
//
// Purpose: Load CalData for instruments specified in the UCST.
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "UCST_LoadCal.h"
#include "core/instrument_generic/caldata/CalDataCharacterizer.h"
#include "UcstDiagUtil.h"
#include "genericDlog.h"
#include "dev/PinSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "UDSDiagSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/ThreadInfo.h"
#include <mutex>

using namespace LTXC;
using namespace DCVAPI;
using namespace Core;
using namespace DCV;

namespace {
    // Singleton pattern for thread safety and destruction safety:
    std::recursive_mutex &mtx() {
        static std::recursive_mutex *instance(new std::recursive_mutex);
        return *instance;
    }
}

LTXC::DCVAPI::DiagStatus UCST_LoadCal::Execute(const utl_IPinML& iPins)
{
    DLOG::DLogTestTitle("Load CalData", 20000, 30000);

    // Find the GX1 pin list. These are the "associated pins" as selected by the SMC+ user.
    int assocPgid = DCVAPI::DiagSupportAPI::GetAssociatedPgid();
    UTL::PinML allGx1Pins = UTL_GetPinMLFromPgid(assocPgid);
    utl_IPinML gx1Ipins = UTL_GetInternalPinML(allGx1Pins);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource gx1Rsrc(gx1Ipins.GetFilteredTesterBusResource());
    // Flag to indentify SMC+ Ucst status
    bool isAnyCalLoaded(false);
    bool statusGx1Cage[2]={false, false};
    bool statusGx1CageInit[2]={false, false};

    // Write Cal Data to HW
    for (Core::SlotRsrcIter slotItr(gx1Rsrc); !slotItr.atEnd(); ++slotItr) {
        int const slot(slotItr.getSlotId());
        int const cage(slot/FIRST_THCTL_SLOT);
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);

        std::lock_guard<std::recursive_mutex> lock(mtx());
        Core::InstrCal *calData(dynamic_cast<Core::InstrCal*>(Core::InstrCal::findCalTable(slotItr.getSlotId())));
        calData->writeDataToHw(hwc);

        isAnyCalLoaded = true;
        // This condition will not execute more than once time for each cage
        if (statusGx1CageInit[cage] == false) {
            statusGx1CageInit[cage] = true;
            statusGx1Cage[cage]     = true;
        }

        // Log the status of GX1
        statusGx1Cage[cage] &= DCV::GenericDlog::DLogPassMessage(slotItr.getSlotId(), 0, 0, "", "");
    }
    // Log the status of UCST.
    if (isAnyCalLoaded) {
        const Core::Resource ucstRsrc(iPins.GetFilteredTesterBusResource());

        for (Core::SlotRsrcIter slotItr(ucstRsrc); !slotItr.atEnd(); ++slotItr) {
            int const slot(slotItr.getSlotId());
            int const cage(slot/FIRST_THCTL_SLOT);

            // Log the status of UCST
            if (statusGx1Cage[cage] == true)
                GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
        }
    }

    // Return value does not really matter:  it is not used by the DCV
    // datalogger, nor by SMC+.
    return DCVAPI::DIAGSTATUS_PASS;
}
