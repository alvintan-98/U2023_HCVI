/*************************************************************************\
* (c) Copyright 2025-, Cohu, Inc.                                         *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/ 
//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_MemoryTest.cpp
//
// Purpose: This test checks the DDR external memory integrity
//          using direct memory read/write of different data patterns
//         (all 0s, all 1s, alt 01, LFSR)
//
//////////////////////////////////////////////////////////////////////////

#include "HCVI_MemoryTest.h"                         // class definition
#include "HCVI_CheckTestIdRegistry.h"              // for HCVI_ck_Registry
#include "../common/HCVI_DiagUtil.h"
#include "config/phx_hcvi/HCVIGlobals.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "dev/DcvMemory.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                             // for GenericDlog::
#include "UDSDiagSupport.h"                          // DiagSupportLib::GetTaskParameter
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"  // HCVI registers

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

//-----------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_DdrMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool status(true);
    int memInc(0x64000);
    int numOfPrints(5);
    unsigned startAddr(0x0);
    unsigned length = (0x3fffffff);

    dcvMemoryInfo ddrMemInfo;
    GenericDlog::useRegistry(HCVI_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("StartAddr", startAddr);
    DiagSupportLib::GetCharParameter("Length", length);
    DiagSupportLib::GetCharParameter("Inc", memInc);
    DiagSupportLib::GetCharParameter("NumOfPrints", numOfPrints);

    PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    // Filter pins by group
    PinGroupFilter filtGrpBy0(viAiPins, PHX_HCVI::RESOURCES_SPACE_SIZE_PER_SEGMENT_HCVI); // One pin per segment
    utl_IPinML pinInfoGrpBy0(filtGrpBy0.PinMLGroup());

    ddrMemInfo.memName               = "HCVI DDR";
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

    if (HCVI_DcvUtil::isSim())
        ddrMemInfo.lengthOfAddressToTest = 1;
    else
        ddrMemInfo.lengthOfAddressToTest = length;

    for (int i = 0; i < NUMOFPAT; i++) {
        ddrMemInfo.patternsToTest[i] = true;
    }
    dcvMemory testMemory(ddrMemInfo);
    status = testMemory.doMemTest();
    return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------
