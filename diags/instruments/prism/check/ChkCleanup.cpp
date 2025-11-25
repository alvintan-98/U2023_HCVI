/**************************************************************************
 * (c) Copyright 2018-2019, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module : ChkCleanup.cpp
// Created: 09/10/2018 
// Description:
//             Reset the hardware after a reset or abort 
//
// History:
//           09/10/2018 Sukhjot Bassi  Rev. 1.0  Created
//
///////////////////////////////////////////////////////////////////////////

#include "ChkCleanup.h"                                         // Class definition (s/b first #include)
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "DcvDlogControl.h"
#include "genericDlog.h"
#include "../common/PRISM_DiagUtil.h"
#include "support_lib/prism/config/prismConfigSupport.h"        // for getDspRelChannelId()
#include "UDSDiagSupport.h"                                     // DiagSupportLib
#include "../check/PRISM_Check_TestID_Registry.h"
#include "../common/PRISM_Cal_Vrf_TestID_Registry.h"
#include <iomanip>

using namespace LTXC;
using namespace UTL;
using namespace std;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus ChkCleanup::Execute(const utl_IPinML& iPins)
{
    PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
    bool testPassed(true);

    int dcvMode=0;
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(PRISM_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DCV::DcvDlogControl::SetStdfEnable(true);

    PRISMDcvUtil::disconnectAll(iPins);

    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource srcPinsRsrc(srciPins.GetFilteredTesterBusResource());
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::setDdsTone(srcPinsRsrc, 0.0 /*freq*/, 0.0 /*amplitude*/, 0.0 /*phase*/);

    int verbose = 0;
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    if (verbose) {
        cout << endl;
        cout << "Resource number to pin name cross-reference table" << endl;
        cout << setw(10) << "Slot" << setw(10) << "dlogChan" << setw(10)
             << "userChan" << setw(10) << "Rsrcnum" << "    " << "Resource" << endl;
        utl_IPinMLIter pinItr;
        for (Core::SlotRsrcIter slotItr(allPinsRsrc); !slotItr.atEnd(); ++slotItr) {
            int baseRsrc = (*slotItr).getFirstResourceItem().getRsrcNum();
            //for (Core::SegmentRsrcIter sItr(*slotItr); !sItr.atEnd(); ++sItr) {
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
                Core::ResourceItem const &ritem((*rItr).getFirstResourceItem());
                int slot     = ritem.getSlotId();
                int dlogChan = ritem.getInstrRelativeId();
                int userChan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId(ritem);
                int rnum     = ritem.getRsrcNum() - baseRsrc;
                cout << setw(10) << slot << setw(10) << dlogChan << setw(10)
                     << userChan << setw(10) << rnum << "    " << (*rItr) << endl;
            }  // RsrcItemIter
            // }  // SegmentRsrcIter
        }  // SlotRsrcIter
    }

    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        DCV::GenericDlog::DLogPassMessage(sItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------
