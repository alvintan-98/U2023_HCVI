
/***************************************************************************
 * (c) Copyright 2021-, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 **************************************************************************/
 
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_MemoryTest.cpp
//
// Purpose: This test checks the DDR external memory integrity
//          using direct memory read/write of different data patterns
//         (all 0s, all 1s, alt 01, LFSR)
//
// History:
//          05/10/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_MemoryTest.h"                         // class definition
#include "VI100_Check_TestID_Registry.h"              // for VI100_ck_Registry
#include "../common/VI100_DiagUtil.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"  // VI100 registers
#include "dev/DcvMemory.h"
#include "config/phx_vi100/VI100Globals.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "UDSDiagSupport.h"                          // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                             // for GenericDlog::

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace LTXC::PHX_VI100::SEG1::VIC;

//-----------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_DdrMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool status(true);
    int memInc(0x64000);
    int numOfPrints(5);
    unsigned startAddr(0x0);
    unsigned length = (0x3fffffff);

    dcvMemoryInfo ddrMemInfo;

    GenericDlog::useRegistry(VI100_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("StartAddr", startAddr);
    DiagSupportLib::GetCharParameter("Length", length);
    DiagSupportLib::GetCharParameter("Inc", memInc);
    DiagSupportLib::GetCharParameter("NumOfPrints", numOfPrints);

    PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    // Filter pins by group
    PinGroupFilter filtGrpBy0(viAiPins, PHX_VI100::MAX_RESOURCES_PER_SEGMENT); // One pin per segment
    utl_IPinML pinInfoGrpBy0(filtGrpBy0.PinMLGroup());

    ddrMemInfo.memName               = "VI100 DDR";
    ddrMemInfo.regAddress            = DDRDAT_P;
    ddrMemInfo.regData               = DDRDAT;
    ddrMemInfo.testID                = 20000;
    ddrMemInfo.pinsToTest            = pinInfoGrpBy0;
    ddrMemInfo.regAddress_Msk        = DDRDAT_P_ADR;
    ddrMemInfo.regAddress_Wprtct     = 0;
    ddrMemInfo.regData_Msk           = DDRDAT_VAL;
    ddrMemInfo.regData_Wprtct        = 0x0;
    ddrMemInfo.segNum                = -1;
    ddrMemInfo.regFmt                = 1;
    ddrMemInfo.startAddrToTest       = startAddr;
    ddrMemInfo.addressInc            = memInc;
    ddrMemInfo.numberOfFailsToDlog   = 10;
    ddrMemInfo.numberOfPassesToDlog  = numOfPrints;

    if (VI100_DcvUtil::isSim())
        ddrMemInfo.lengthOfAddressToTest = 1;
    else
        ddrMemInfo.lengthOfAddressToTest = length;

    for (int i=0; i<NUMOFPAT; i++) {
        ddrMemInfo.patternsToTest[i] = true;
    }

    dcvMemory testMemory(ddrMemInfo);

    status = testMemory.doMemTest();

    return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------
