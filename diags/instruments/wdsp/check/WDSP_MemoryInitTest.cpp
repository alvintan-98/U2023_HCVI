/****************************************************************************\
* (c) Copyright 2020, Cohu, Inc.                                             *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_MemoryInitTest.cpp
//
// Purpose: Checks the DDR4 memory initialization status. 
//
// History:
//          01/10/2020 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_MemoryInitTest.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPJESDSupport.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "UDSDiagSupport.h"                                       // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                          // for GenericDlog::
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"                   // WDSP registers
#include "WDSP_Check_TestID_Registry.h"                           // for WDSP_ck_Registry
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace WDSP_DIG;
using namespace WDSP_DIG::SEG1::SAIL;

namespace
{
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

}

LTXC::DCVAPI::DiagStatus WDSP_MemoryInitTest::Execute(const utl_IPinML& iPins)
{
    bool testPassed = true;
    int testID = 0;
    char    message[128];

    DCV::GenericDlog::useRegistry(WDSP_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    const Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    sprintf(message, "DDR4 Memory Initialization Status ");

    for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
    {
        const Resource &rsrc(*segItr);
        int slot = segItr.getSlotId();
        int chan = rsrc.getFirstResourceItem().getInstrRelativeId();
        int memInitRead = 0;

        reg.setResource(*segItr);
        memInitRead = (isSim() ? 1 : ((reg.read(SAIL_STATUS) & SAIL_STATUS_DIG_DDR_INIT_DONE) >> SAIL_STATUS_DIG_DDR_INIT_DONE_OFFSET));

        testPassed &= GenericDlog::DLog(testID, slot, WDSPConfigSupport::getDspRelChannelId(chan), memInitRead, 1, 1, 1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, message );
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_MemoryInitTest::TaskCleanup(const utl_IPinML& iPins)
{
}

