/****************************************************************************\
* (c) Copyright 2019-2020, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_DigSampleMemoryTest.cpp
//
// Purpose: Tests the data memory to set the prime13 & prime13_not pattern 
// and read the memory to verify if the memory is set to what is written. 
//
// History:
//          04/15/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_DigSampleMemoryTest.h"  //class definition.
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "UDSDiagSupport.h"                                       // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                          // for GenericDlog::
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"                   // WDSP registers
#include "WDSP_Check_TestID_Registry.h"                           // for WDSP_ck_Registry
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"

#define WDSP_SEGNUM_0    0
#define WDSP_SEGNUM_1    1
#define WDSP_REGFMT_0    0
#define numOfPat         6   // patterns: All_1, All_0, 5a, a5,  prime13, prime13_not

using namespace LTXC;
using namespace DCV;  //for DLOG
using namespace Core;
using namespace DCVAPI; // for PinGroupFilter and dcvMemory
using namespace WDSP_DIG;
using namespace WDSP_DIG::SEG1::SAIL;

// The following function converts the instrRelId (used by the memory test engine
// by default) into a user channel (1-4).
int wdsp_dcvMemory::getChannelToLog(int instrumentRelativeId)
{
    int verbose1(0);
    DiagSupportLib::GetCharParameter("Verbose", verbose1);
    if (verbose1) 
        std::cout << "instrumentRelativeId= " << instrumentRelativeId << std::endl;
    return (WDSPConfigSupport::getDspRelChannelId(instrumentRelativeId));
}

/***************************************************************************
** Capture Memory Test (FPGA memory)
****************************************************************************/
LTXC::DCVAPI::DiagStatus WDSP_DigSampleMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool testPassed(true);
    unsigned int startAddr1=0x0, startAddr2=0x7FFFFDF0 /*last 512 possible addresses*/;
    int length=512, memInc=0;
    int verbose=0, numPassToDlog=10, numFailToDlog=10;
    dcvMemoryInfo memInfo;

    GenericDlog::useRegistry(WDSP_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    // Get parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Length", length);
    DiagSupportLib::GetCharParameter("StartAddr1", startAddr1);
    DiagSupportLib::GetCharParameter("StartAddr2", startAddr2);
    DiagSupportLib::GetCharParameter("Inc", memInc);
    DiagSupportLib::GetCharParameter("NumPassToDlog", numPassToDlog);
    DiagSupportLib::GetCharParameter("NumFailToDlog", numFailToDlog);
    
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    
    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    
    // Fill out the memory structure
    memInfo.memName               = "DIG_MEMDAT";
    memInfo.regAddress            = DIG_MEMDAT_P;
    memInfo.regData               = DIG_MEMDAT;
    memInfo.testID                = 40000;
    memInfo.pinsToTest            = iPins;
    memInfo.regAddress_Msk        = DIG_MEMDAT_P_ADR;
    memInfo.regAddress_Wprtct     = 0x0;
    memInfo.regData_Msk           = DIG_MEMDAT_VAL;
    memInfo.regData_Wprtct        = 0x0;
    memInfo.segNum                = WDSP_SEGNUM_1;
    memInfo.regFmt                = WDSP_REGFMT_0;
    memInfo.startAddrToTest       = startAddr1;
    memInfo.addressInc            = memInc;
    memInfo.numberOfFailsToDlog   = numPassToDlog;
    memInfo.numberOfPassesToDlog  = numFailToDlog;
    memInfo.lengthOfAddressToTest = length;
    
    for (int i=0; i<numOfPat; i++) {
        if(i<=3) // All_1, All_0, 5a, a5
            memInfo.patternsToTest[i] = false;
        else // prime13, prime13_not
            memInfo.patternsToTest[i] = true;
    }

    // Test first 512 addresses
    wdsp_dcvMemory testMemoryI1(memInfo);
    testPassed &= testMemoryI1.doMemTest();

    // Test last 512 addresses
    memInfo.testID                = 80000;
    memInfo.startAddrToTest       = startAddr2;
    wdsp_dcvMemory testMemoryI2(memInfo);
    testPassed &= testMemoryI2.doMemTest();
    
    // Restore the DIG_MEMDAT_P to 0
    for (SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
        reg.setResource(*segItr);
        
    	  reg.write(DIG_MEMDAT_P, 0 );
    }
  
    return (testPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_DigSampleMemoryTest::TaskCleanup(const utl_IPinML& iPins)
{
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Restore the DIG_MEMDAT_P to 0
    for (SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
        reg.setResource(*segItr);
        
    	  reg.write(DIG_MEMDAT_P, 0 );
    }
}

