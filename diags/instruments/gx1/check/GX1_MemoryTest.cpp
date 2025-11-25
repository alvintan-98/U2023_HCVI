/*************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MemoryTest.cpp
//
// Purpose: Contains GX1 Memory Test definition.
//
// History:
//          09/25/2012 Ming Fu.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"                                        // class definition.
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"              // GX1 registers
#include "config/phx_gx1/GX1Globals.h"                          // for MAX_CHANNELS_PER_SECTION
#include "dev/DcvMemory.h"
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "DCVDatalog/genericDlog.h"                             // for DCV::GenericDlog::
#include "GX1_Check_TestID_Registry.h"                          // for GX1_ck_Registry
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf

#define GX1_SEGNUM_1    1
#define GX1_REGFMT_1    1
#define GX1_REGFMT_8    8


using namespace LTXC;
using namespace DCV;                                            // for DCV::GenericDLog::
using namespace DCVAPI;
using namespace PHX_GX1;
using namespace PHX_GX1::SEG1;
using namespace PHX_GX1::SEG1::PE;


LTXC::DCVAPI::DiagStatus CaptureMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool dlogPassed(true);

    GenericDlog::useRegistry(GX1_ck_Registry);
    GenericDlog::DLogTestTitle("Capture Memory");

	// ...

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus VmcMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool dlogPassed(true);

    utl_IPinML pinToTest;

    GenericDlog::useRegistry(GX1_ck_Registry);
    GenericDlog::DLogTestTitle("Vmc Memory");

    // Get test mode
	bool sim_mode = Core::TesterBusIf::isSimMode();
#ifdef LEFTOVER_FROM_MPT
    if (sim_mode != true) {
        std::cout << "Warning: HW is not available on Eval card. "
                  << "Skip this test." << std::endl; 
        return DCVAPI::DIAGSTATUS_PASS;
    }
#endif /* LEFTOVER_FROM_MPT */

    // Get parameters from SMC+
    int startAddr = 0x0;
	int length = 0xffffffff;
	int memInc = 0x64000;    
    if ( !DiagSupportLib::GetCharParameter("StartAddr", startAddr)) {
    	startAddr = 0x0;
	}
    if ( !DiagSupportLib::GetCharParameter("Length", length)) {
		length = 0xffffffff;
	}
    if ( !DiagSupportLib::GetCharParameter("Inc", memInc)) {
		memInc = 1;    
	}

    //==================================================
    // Vector Memory SoDimm Test
    //==================================================

    PinGroupFilter filtGrpBySegment(iPins, MAX_CHANNELS_PER_SECTION);
    utl_IPinML pinInfoGrpBySegment(filtGrpBySegment.PinMLGroup());

    dcvMemoryInfo sodimmMemInfo;
    sodimmMemInfo.memName               = "VMC memory";
    sodimmMemInfo.regAddress            = STG::VMEM_DAT_P;
    sodimmMemInfo.regData               = STG::VMEM_DAT;
    sodimmMemInfo.testID                = 20000;
    sodimmMemInfo.pinsToTest            = pinInfoGrpBySegment;
    sodimmMemInfo.regAddress_Msk        = 0xffffffff;
    sodimmMemInfo.regData_Msk           = 0xffffffff;
    sodimmMemInfo.regData_Wprtct        = 0x0;
    sodimmMemInfo.segNum                = 99; // Not applicable (for bus registers only)
    sodimmMemInfo.regFmt                = MAX_CHANNELS_PER_SECTION;
    sodimmMemInfo.startAddrToTest       = startAddr;
    sodimmMemInfo.addressInc            = memInc;
    sodimmMemInfo.numberOfFailsToDlog   = 20;
    if (sim_mode) {
        sodimmMemInfo.lengthOfAddressToTest = 32;
    } else {
        sodimmMemInfo.lengthOfAddressToTest = length;
    }
    for (int i=0; i<NUMOFPAT; i++) {
        sodimmMemInfo.patternsToTest[i] = true;
    }
    dcvMemory testVmcMemory(sodimmMemInfo);
    testVmcMemory.doMemTest();

#ifdef LEFTOVER_FROM_MPT
    dcvMemory testXpatMemory(sodimmMemInfo);
    testXpatMemory.doMemTest();

    //==================================================
    // MPAT SODIMM Memory Test
    //==================================================
    sodimmMemInfo.memName               = "MPAT SODIMM";
    sodimmMemInfo.regAddress            = TXR_DIR_ADR;
    sodimmMemInfo.regData               = TXR_DIR_DAT;
    sodimmMemInfo.testID                = 30000;
    sodimmMemInfo.pinsToTest            = pinInfoGrpBy0;
    sodimmMemInfo.regAddress_Msk        = 0xC0000000;
    sodimmMemInfo.regData_Msk           = 0x0;
    sodimmMemInfo.regData_Wprtct        = 0x0;
    sodimmMemInfo.segNum                = GX1_SEGNUM_1;
    sodimmMemInfo.regFmt                = GX1_REGFMT_0;    
    sodimmMemInfo.startAddrToTest       = startAddr; 
    sodimmMemInfo.addressInc            = memInc; 
    sodimmMemInfo.numberOfFailsToDlog   = 0;    
    if (sim_mode) {
        sodimmMemInfo.lengthOfAddressToTest = 1;    
    } else {
        sodimmMemInfo.lengthOfAddressToTest = length;
    }
    for (int i=0; i<NUMOFPAT; i++) {
        sodimmMemInfo.patternsToTest[i] = true;  
    }

    dcvMemory STGPATMem(sodimmMemInfo);
    dlogPassed = STGPAT_Mem.doMemTest();
#else  /* LEFTOVER_FROM_MPT */
    dlogPassed = false;
#endif /* LEFTOVER_FROM_MPT */

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus SpearHydrantTest::Execute(const utl_IPinML& iPins)

{
    bool dlogPassed(true);
    int memInc=0, numOfPrints=10;
    unsigned startAddr=0, length=8;

    dcvMemoryInfo memInfo, memInfoBy8;

    GenericDlog::useRegistry(GX1_ck_Registry);
    GenericDlog::DLogTestTitle("SpearHydrantTest");

    // Get parameters from SMC+
    DiagSupportLib::GetCharParameter("StartAddr", startAddr);
    //  DiagSupportLib::GetCharParameter("Length", length);
    //  DiagSupportLib::GetCharParameter("Inc", memInc) ;
    //  DiagSupportLib::GetCharParameter("NumOfPrints", numOfPrints);
    //        cout <<" startAddr =" <<startAddr<<endl;

    // Filter pins by group
    PinGroupFilter filtGrpBy1(iPins, GX1_REGFMT_1);
    utl_IPinML pinInfoGrpBy1(filtGrpBy1.PinMLGroup());

    PinGroupFilter filtGrpBy8(iPins, GX1_REGFMT_8);
    utl_IPinML pinInfoGrpBy8(filtGrpBy8.PinMLGroup());


    ///////////////////////////////////////////  Per Spear testing ////////////////////////////////////////////

    GenericDlog::DLogSubtitle("DIAG");
    memInfoBy8.memName               = "DIAG";
    memInfoBy8.regAddress            = VERN_FIX_SPAN_P;
    memInfoBy8.regData               = DIAG;
    memInfoBy8.testID                = 0;    
    memInfoBy8.pinsToTest            = pinInfoGrpBy8;    
    memInfoBy8.regAddress_Msk        = VERN_FIX_SPAN_P_ADR;  
    memInfoBy8.regAddress_Wprtct     = 0x0;    
    memInfoBy8.regData_Msk           = DIAG_B1 | DIAG_N1;    
    memInfoBy8.regData_Wprtct        = 0x0;    
    memInfoBy8.segNum                = GX1_SEGNUM_1;    
    memInfoBy8.regFmt                = GX1_REGFMT_8;    
    memInfoBy8.startAddrToTest       = startAddr; 
    memInfoBy8.addressInc            = memInc; 
    memInfoBy8.numberOfFailsToDlog   = 10; 
    memInfoBy8.numberOfPassesToDlog  = numOfPrints;    
    memInfoBy8.lengthOfAddressToTest = 1;    
    for (int i=0; i<NUMOFPAT; i++) {
        memInfoBy8.patternsToTest[i] = true;  
    }

    dcvMemory testMemBy8(memInfoBy8);
    testMemBy8.doMemTest();


    GenericDlog::DLogSubtitle("TGPERIOD");
    memInfoBy8.memName               = "TGPERIOD";
    memInfoBy8.regAddress            = TGPERIOD_P;
    memInfoBy8.regData               = TGPERIOD;
    memInfoBy8.testID                = 200;    
    memInfoBy8.regAddress_Msk        = TGPERIOD_P_ADR;  
    memInfoBy8.regData_Msk           = TGPERIOD_DAT;    
  
    if (Core::TesterBusIf::isSimMode()) {
        memInfoBy8.lengthOfAddressToTest = 1;    
    } else {
        memInfoBy8.lengthOfAddressToTest = TGPERIOD_P_ADR + 1;
    }
    dcvMemory testMemBy8A(memInfoBy8);
    testMemBy8A.doMemTest();

    GenericDlog::DLogSubtitle("TESTMEM_S");
    memInfoBy8.memName               = "TESTMEM_S";
    memInfoBy8.regAddress            = TESTMEM_P;
    memInfoBy8.regData               = TESTMEM_S;
    memInfoBy8.testID                = 400;    
    memInfoBy8.regAddress_Msk        = TESTMEM_P_ADR;  
    memInfoBy8.regData_Msk           = TESTMEM_S_DAT;    
  
    if (Core::TesterBusIf::isSimMode()) {
        memInfoBy8.lengthOfAddressToTest = 1;    
    } else {
        memInfoBy8.lengthOfAddressToTest = TESTMEM_P_ADR + 1;
    }
    dcvMemory testMemBy8B(memInfoBy8);
    testMemBy8B.doMemTest();

    GenericDlog::DLogSubtitle("TESTMEM_I");
    memInfoBy8.memName               = "TESTMEM_I";
    memInfoBy8.regAddress            = TESTMEM_P;
    memInfoBy8.regData               = TESTMEM_I;
    memInfoBy8.testID                = 600;    
    memInfoBy8.regAddress_Msk        = TESTMEM_P_ADR;  
    memInfoBy8.regData_Msk           = TESTMEM_I_DAT;    
  
    if (Core::TesterBusIf::isSimMode()) {
        memInfoBy8.lengthOfAddressToTest = 1;    
    } else {
        memInfoBy8.lengthOfAddressToTest = TESTMEM_P_ADR + 1;
    }
    dcvMemory testMemBy8C(memInfoBy8);
    testMemBy8C.doMemTest();

    GenericDlog::DLogSubtitle("TESTMEM_D");
    memInfoBy8.memName               = "TESTMEM_D";
    memInfoBy8.regAddress            = TESTMEM_P;
    memInfoBy8.regData               = TESTMEM_D;
    memInfoBy8.testID                = 800;    
    memInfoBy8.regAddress_Msk        = TESTMEM_P_ADR;  
    memInfoBy8.regData_Msk           = TESTMEM_D_DAT;    
  
    if (Core::TesterBusIf::isSimMode()) {
        memInfoBy8.lengthOfAddressToTest = 1;    
    } else {
        memInfoBy8.lengthOfAddressToTest = TESTMEM_P_ADR + 1;
    }
    dcvMemory testMemBy8D(memInfoBy8);
    testMemBy8D.doMemTest();

    GenericDlog::DLogSubtitle("DMUX0");
    memInfoBy8.memName               = "DMUX0";
    memInfoBy8.regAddress            = TESTMEM_P;
    memInfoBy8.regData               = DMUX0;
    memInfoBy8.testID                = 1000;    
    memInfoBy8.regAddress_Msk        = TESTMEM_P_ADR;  
    memInfoBy8.regData_Msk           = DMUX0_SEL | DMUX0_GLBL | DMUX0_CHAN | DMUX0_ENA;    
    memInfoBy8.regData_Wprtct        = DMUX0_SEL_WE | DMUX0_GLBL_WE | DMUX0_CHAN_WE | DMUX0_ENA_WE;    
  
    memInfoBy8.lengthOfAddressToTest = 1;    
    dcvMemory testMemBy8E(memInfoBy8);
    testMemBy8E.doMemTest();

    GenericDlog::DLogSubtitle("DMUX1");
    memInfoBy8.memName               = "DMUX1";
    memInfoBy8.regAddress            = TESTMEM_P;
    memInfoBy8.regData               = DMUX1;
    memInfoBy8.testID                = 1200;    
    memInfoBy8.regAddress_Msk        = TESTMEM_P_ADR;  
    memInfoBy8.regData_Msk           = DMUX1_SEL | DMUX1_GLBL | DMUX1_CHAN | DMUX1_ENA;    
    memInfoBy8.regData_Wprtct        = DMUX1_SEL_WE | DMUX1_GLBL_WE | DMUX1_CHAN_WE | DMUX1_ENA_WE;    
  
    memInfoBy8.lengthOfAddressToTest = 1;    
    dcvMemory testMemBy8F(memInfoBy8);
    testMemBy8F.doMemTest();



    ///////////////////////////////////////////  Per pin testing ////////////////////////////////////////////

    GenericDlog::DLogSubtitle("VERN_FIX_SPAN");
    memInfo.memName               = "VERN_FIX_SPAN";
    memInfo.regAddress            = VERN_FIX_SPAN_P;
    memInfo.regData               = VERN_FIX_SPAN;
    memInfo.testID                = 2000;    
    memInfo.pinsToTest            = pinInfoGrpBy1;    
    memInfo.regAddress_Msk        = VERN_FIX_SPAN_P_ADR;  
    memInfo.regAddress_Wprtct     = 0x0;    
    memInfo.regData_Msk           = VERN_FIX_SPAN_VAL;    
    memInfo.regData_Wprtct        = 0x0;    
    memInfo.segNum                = GX1_SEGNUM_1;    
    memInfo.regFmt                = GX1_REGFMT_1;    
    memInfo.startAddrToTest       = startAddr; 
    memInfo.addressInc            = memInc; 
    memInfo.numberOfFailsToDlog   = 10; 
    memInfo.numberOfPassesToDlog  = numOfPrints;    
    if (Core::TesterBusIf::isSimMode()) {
        memInfo.lengthOfAddressToTest = 1;    
    } else {
        memInfo.lengthOfAddressToTest = length;
        // cout <<" length =" <<length<<endl;
    }
    for (int i=0; i<NUMOFPAT; i++) {
        memInfo.patternsToTest[i] = true;  
    }

    dcvMemory testMem(memInfo);
    testMem.doMemTest();

    GenericDlog::DLogSubtitle("VERN_SPAN");
    memInfo.memName               = "VERN_SPAN";
    memInfo.regAddress            = VERN_SPAN_P;
    memInfo.regData               = VERN_SPAN;
    memInfo.testID                = 4000;    
    memInfo.regAddress_Msk        = VERN_SPAN_P_ADR;  
    memInfo.regData_Msk           = VERN_SPAN_VAL;    
    memInfo.regData_Wprtct        = VERN_SPAN_VAL_WE;    

    dcvMemory testMem1(memInfo);
    testMem1.doMemTest();

    GenericDlog::DLogSubtitle("TGSTB");
    memInfo.memName               = "TGSTB";
    memInfo.regAddress            = TGPTR;
    memInfo.regData               = TGSTB;
    memInfo.testID                = 6000;    
    memInfo.regAddress_Msk        = TGPTR_ADR;  
    memInfo.regData_Msk           = TGSTB_DAT;    
    memInfo.regData_Wprtct        = 0;    
    if (Core::TesterBusIf::isSimMode()) {
        memInfo.lengthOfAddressToTest = 1;    
    } else {
        memInfo.lengthOfAddressToTest = TGPTR_ADR +1;
    }

    dcvMemory testMem2(memInfo);
    testMem2.doMemTest();


    GenericDlog::DLogSubtitle("TGIOE");
    memInfo.memName               = "TGIOE";
    memInfo.regAddress            = TGPTR;
    memInfo.regData               = TGIOE;
    memInfo.testID                = 8000;    
    memInfo.regAddress_Msk        = TGPTR_ADR;  
    memInfo.regData_Msk           = TGIOE_DAT;    
    memInfo.regData_Wprtct        = 0;    
    if (Core::TesterBusIf::isSimMode()) {
        memInfo.lengthOfAddressToTest = 1;    
    } else {
        memInfo.lengthOfAddressToTest = TGPTR_ADR +1;
    }

    dcvMemory testMem3(memInfo);
    testMem3.doMemTest();


    GenericDlog::DLogSubtitle("TGDRV");
    memInfo.memName               = "TGDRV";
    memInfo.regAddress            = TGPTR;
    memInfo.regData               = TGDRV;
    memInfo.testID                = 10000;    
    memInfo.regAddress_Msk        = TGPTR_ADR;  
    memInfo.regData_Msk           = TGDRV_DAT;    
    memInfo.regData_Wprtct        = 0;    
    if (Core::TesterBusIf::isSimMode()) {
        memInfo.lengthOfAddressToTest = 1;    
    } else {
        memInfo.lengthOfAddressToTest = TGPTR_ADR +1;
    }

    dcvMemory testMem4(memInfo);
    testMem4.doMemTest();

    GenericDlog::DLogSubtitle("VTERM");
    memInfo.memName               = "VTERM";
    memInfo.regAddress            = TGPTR;
    memInfo.regData               = VTERM;
    memInfo.testID                = 12000;    
    memInfo.regAddress_Msk        = TGPTR_ADR;  
    memInfo.regData_Msk           = VTERM_VAL;    
    memInfo.regData_Wprtct        = 0;   
    memInfo.lengthOfAddressToTest = 1;   // This is not a hydrant but it will do the job 

    dcvMemory testMem5(memInfo);
    testMem5.doMemTest();

    GenericDlog::DLogSubtitle("DRV_ROUT");
    memInfo.memName               = "DRV_ROUT";
    memInfo.regAddress            = TGPTR;
    memInfo.regData               = DRV_ROUT;
    memInfo.testID                = 14000;    
    memInfo.regAddress_Msk        = TGPTR_ADR;  
    memInfo.regData_Msk           = DRV_ROUT_RO_SINK | DRV_ROUT_RO_SRC;    
    memInfo.regData_Wprtct        =  DRV_ROUT_RO_SINK_WE | DRV_ROUT_RO_SRC_WE;   
    memInfo.lengthOfAddressToTest = 1;   // This is not a hydrant but it will do the job 

    dcvMemory testMem6(memInfo);
    testMem6.doMemTest();

  GenericDlog::DLogSubtitle("TGFMT");
    memInfo.memName               = "TGFMT";
    memInfo.regAddress            = TGPTR;
    memInfo.regData               = TGFMT;
    memInfo.testID                = 16000;    
    memInfo.regAddress_Msk        = TGPTR_ADR;  
    memInfo.regData_Msk           = TGFMT_HOLD | TGFMT_FDAT | TGFMT_FIOE;    
    memInfo.regData_Wprtct        = TGFMT_HOLD_WE | TGFMT_FDAT_WE | TGFMT_FIOE_WE;   
    memInfo.lengthOfAddressToTest = 1;   // This is not a hydrant but it will do the job 

    dcvMemory testMem7(memInfo);
    testMem7.doMemTest();

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
