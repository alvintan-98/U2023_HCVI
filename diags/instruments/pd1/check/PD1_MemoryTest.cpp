
/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD1_MemoryTest.cpp
//
// Purpose: Contains PD Memory Test definition.
//
// History:
//
//
//////////////////////////////////////////////////////////////////////////

#include "PD1_MemoryTest.h"  //class definition.
#include "XDB/Phoenix/derived/registers/PHX_PD1.h"  // PD1 register defs
#include "dev/DcvMemory.h"
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                  // for GenericDlog::
#include "PD1_Check_TestID_Registry.h"    // for PD1_ck_Registry

#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "dev/UTLDriverManager.h"                               // for UTL_DRIVER_MANAGER

#define PD1_SEGNUM_0    0
#define PD1_SEGNUM_1    1
#define PD1_REGFMT_0    0
#define PD1_REGFMT_12   12

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter and dcvMemory
using namespace DCV;  //for DLOG
using namespace Core;
using namespace LTXC::PHX_PD1::SEG1::PDIG;

namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  
  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }
}

///////////////////////////////////////////////////////////////////////////
// FPGA Internal Memory Test
///////////////////////////////////////////////////////////////////////////
#define numOfPat     6   // patterns: All_1, All_0, 5a, a5,  prime13, prime13_not

/***************************************************************************
** Capture Memory Test (FPGA memory)
****************************************************************************/
LTXC::DCVAPI::DiagStatus PD_CaptureMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool dlogPassed(true);  
    int startAddr=0x0, length=0x4FFFF, memInc=1;   
    int verbose=0;
    utl_IPinML pinToTest;
    dcvMemoryInfo memInfo;

    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    // Get verbose parameter
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    
    // Filter pins by group
    PinGroupFilter filtGrpBy0(iPins, PD1_REGFMT_0);
    utl_IPinML pinInfoGrpBy0(filtGrpBy0.PinMLGroup());

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PD1 boards.
	for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
		reg.setResource(hwc.getResource());
		
		reg.write(MEMDAT_P,  MEMDAT_P_RDSIZE_WE | (1 << MEMDAT_P_RDSIZE_OFFSET) );
	}

    // Fill out the memory structure
    memInfo.memName            = "MEMDAT";
    memInfo.regAddress         = MEMDAT_P;
    memInfo.regData            = MEMDAT;
    memInfo.testID             = 40000;    
    memInfo.pinsToTest         = pinInfoGrpBy0; 
    memInfo.regAddress_Msk     = MEMDAT_P_ADR;   
    memInfo.regAddress_Wprtct  = MEMDAT_P_ADR_WE;    
    memInfo.regData_Msk        = MEMDAT_VAL;  
    memInfo.regData_Wprtct     = 0x0;      
    memInfo.segNum             = PD1_SEGNUM_1;    
    memInfo.regFmt             = PD1_REGFMT_0;    
    memInfo.startAddrToTest    = startAddr; 
    memInfo.addressInc         = memInc; 
    memInfo.numberOfFailsToDlog= 10;
    memInfo.numberOfPassesToDlog= 10;

    if (isSim()) {
        memInfo.lengthOfAddressToTest = 32768;    
    } else {
        memInfo.lengthOfAddressToTest = length;
    }

    for (int i=0; i<numOfPat; i++) {
        memInfo.patternsToTest[i] = true;  
    }

    dcvMemory testMemory(memInfo);
    testMemory.doMemTest();

	// Restore the RDSize
	// Loop through all selected PD1 boards.
	for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
		reg.setResource(hwc.getResource());
		
		reg.write(MEMDAT_P,  MEMDAT_P_RDSIZE_WE | MEMDAT_P_ADR_WE );
	}

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
