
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
/// \file     PD1_RegisterTest.cpp
/// \brief    Register Test for PHX_PD1
/// 
//////////////////////////////////////////////////////////////////////////
#include "PD1_CheckerSupport.h"
#include "include/dev/DcvReg.h"
#include "PD1_RegisterTest.h"  //class definition.
#include "PHX_PD1_RegTest.h"  //Structures that show registers to test
#include "PD1_Check_TestID_Registry.h"    // for PD_ck_Registry

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using LTXC::Cosmos::MicroSecDelay;

ChkUtils RegTest;
PD_RegisterTest PD1RegTest;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {
  std::map<int, PinGroupFilter *> formatFilterMap;  // Pin filter map
  std::map<int, utl_IPinML *> pinInfoGrpMap;        // IPinML map

  // derived class from dcvReg
  class pd1_dcvReg : public dcvReg
  {
  protected:
    virtual bool recoverReg(int slot, LTXC::Core::Register &reg, 
                            LTXC::Core::HWContext &hwc);
  };
  
  // The following function recovers the register test
  bool pd1_dcvReg::recoverReg(int slot, LTXC::Core::Register &reg, 
                              LTXC::Core::HWContext &hwc)
  {
    bool status=true;
#if 0

    // Register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
    int resetWaitDly(10); // Wait 10us after issuing an SBUS reset
    int rdData  = reg.read(CPIN::SBUS_STAT);
    int errBits = rdData & (CPIN::SBUS_STAT_SB_OFF |
                            CPIN::SBUS_STAT_SB_TO  | 
                            CPIN::SBUS_STAT_SB_ERR);

    if (errBits != 0) {
      // Dlog
      status &= DCV::GenericDlog::DLog(-1, slot, 0, rdData, 0, 0, 0, 
                                       DCV::DLOG_SCALE_NONE, 
                                       DCV::DLOG_UNIT_HEX32,
                                       "SBUS_STAT:0xdeadbad1");
      
      // Reset CPIN
      reg.write(CPIN::SBUS_CTL, CPIN::SBUS_CTL_RST);
      hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
    } 
#endif

    return status;
  } 

}//namespac

//*************************************************************************
// Add registers to the Bus Access Test list
//*************************************************************************
void AddRegToBusAccessTestList(const utl_IPinML& iPins, dcvReg *testDcvReg)
{
  utl_IPinML testPins = iPins;

  for (int regCnt=0; strcmp(PHX_PD1_REGTEST[regCnt].regName, "LAST_REG")!=0;
       regCnt++)
  {
	// CWLEE: Need to revisit it after both FPGA document and header file are updated.
    // Test selected registers
    if ((strcmp(PHX_PD1_REGTEST[regCnt].regName,"FPGA_DIAG"      )!=0)&&		// CPIN
        (strcmp(PHX_PD1_REGTEST[regCnt].regName,"CPSW_ST0"       )!=0)&&		// Switch
        (strcmp(PHX_PD1_REGTEST[regCnt].regName,"CPSW_ST1"       )!=0)&&		// Switch
        (strcmp(PHX_PD1_REGTEST[regCnt].regName,"CPSW_ST2"       )!=0))		// Switch
    {
      continue;
    }

    // Skip read only registers
    if (PHX_PD1_REGTEST[regCnt].wrMask == 0) {
      continue; // No bits to test
    }

    int testID = PHX_PD1_REGTEST[regCnt].regNum;
    int regFmt = PHX_PD1_REGTEST[regCnt].regFmt;

    if (formatFilterMap.count(regFmt) == 0) {
      formatFilterMap[regFmt] = new PinGroupFilter(testPins, regFmt);
    }
    PinGroupFilter *filtGrp = formatFilterMap[regFmt];

    if (pinInfoGrpMap.count(regFmt) == 0) {
      pinInfoGrpMap[regFmt] = new utl_IPinML(filtGrp->PinMLGroup());
    }
    utl_IPinML *pinInfoGrp = pinInfoGrpMap[regFmt];

    dcvRegInfo regInfo={pinInfoGrp, 
                        PHX_PD1_REGTEST[regCnt].regName,  
                        static_cast<int>(PHX_PD1_REGTEST[regCnt].regNum),  
                        static_cast<int>(PHX_PD1_REGTEST[regCnt].wrMask),
                        static_cast<int>(PHX_PD1_REGTEST[regCnt].weMask),
                        static_cast<int>(PHX_PD1_REGTEST[regCnt].segNum),
                        static_cast<int>(PHX_PD1_REGTEST[regCnt].regFmt),
                        testID, 
                        {true,true,true}};

    testDcvReg->addReg(regInfo);
  }
}

//*************************************************************************
// Add registers to the Full Register Test list
//*************************************************************************
void AddRegToFullRegTestList(const utl_IPinML& iPins, dcvReg *testDcvReg)
{
  utl_IPinML testPins = iPins;

  for (int regCnt=0; strcmp(PHX_PD1_REGTEST[regCnt].regName, "LAST_REG")!=0;
       regCnt++)
  {
    //=================================================================
    // Full Register Test:
    //=================================================================
    // Skip read only registers
    if (PHX_PD1_REGTEST[regCnt].wrMask == 0) {
      continue;
    }

    int testID = PHX_PD1_REGTEST[regCnt].regNum;
    int regFmt = PHX_PD1_REGTEST[regCnt].regFmt;

    if (formatFilterMap.count(regFmt) == 0) {
      formatFilterMap[regFmt] = new PinGroupFilter(testPins, regFmt);
    }
    PinGroupFilter *filtGrp = formatFilterMap[regFmt];

    if (pinInfoGrpMap.count(regFmt) == 0) {
      pinInfoGrpMap[regFmt] = new utl_IPinML(filtGrp->PinMLGroup());
    }
    utl_IPinML *pinInfoGrp = pinInfoGrpMap[regFmt];

    dcvRegInfo regInfo={pinInfoGrp, 
                        PHX_PD1_REGTEST[regCnt].regName,  
                        static_cast<int>(PHX_PD1_REGTEST[regCnt].regNum),  
                        static_cast<int>(PHX_PD1_REGTEST[regCnt].wrMask),
                        static_cast<int>(PHX_PD1_REGTEST[regCnt].weMask),
                        static_cast<int>(PHX_PD1_REGTEST[regCnt].segNum),
                        static_cast<int>(PHX_PD1_REGTEST[regCnt].regFmt),
                        testID, 
                        {true,true,true}};

    testDcvReg->addReg(regInfo);
  }
}

//*************************************************************************
// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
//*************************************************************************
static bool debugPrint() 
{
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("DIAG_DEBUG") != 0);
  return debug_enable;
}

//*************************************************************************
// InitParams is intended for initializing task data, such as 
// characterization parameters.  It is called once per session.
//*************************************************************************
void PD_RegisterTest::InitParams(const utl_IPinML& iPins) 
{
  if (debugPrint()) {
    std::cout << "PD_RegisterTest::InitParams(const utl_IPinML& iPins)" << std::endl;
  }
  DiagSupportAPI::GetTaskParameter("Verbose",    PD1RegTest.verbose, 0);
  DiagSupportAPI::GetTaskParameter("FullRegTest",PD1RegTest.fullRegTest,false);
}

//*************************************************************************
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
//*************************************************************************
void PD_RegisterTest::GetParams() 
{ 
  if (debugPrint()) {
    std::cout << "PD_RegisterTest::GetParams()" << std::endl;
  }
  DiagSupportAPI::GetCharParameter("Verbose",    PD1RegTest.verbose);
  DiagSupportAPI::GetCharParameter("FullRegTest",PD1RegTest.fullRegTest);  
}

//*************************************************************************
// Setup is intended for initializing hardware.
// It is called once per task execution.
//*************************************************************************
void PD_RegisterTest::TaskSetup(const utl_IPinML& iPins) 
{
  if (debugPrint()) {
    std::cout << "PD_RegisterTest::TaskSetup(const utl_IPinML& iPins)" << std::endl;
  }
}

//*************************************************************************
// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
//*************************************************************************
void PD_RegisterTest::TaskCleanup(const utl_IPinML& iPins) 
{
  if (debugPrint()) {
    std::cout << "PD_RegisterTest::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
  }
  // Reset Instrument
  MicroSecDelay::wait(200);
  RegTest.FullReset(iPins);
}

//*************************************************************************
// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
//*************************************************************************
void PD_RegisterTest::UpdateCharParams(const utl_IPinML& iPins) 
{
   if (debugPrint()) {
     std::cout << "PD_RegisterTest::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
   }
}


/**************************************************************************
** Register Test Execute 
***************************************************************************/
LTXC::DCVAPI::DiagStatus PD_RegisterTest::Execute(const utl_IPinML& iPins)
{
  bool dlogPassed(true);
  bool dmaRead, singleRead;
  dcvReg *testDcvReg = new pd1_dcvReg;
  utl_IPinML testPins = iPins;

  GenericDlog::useRegistry(PD_ck_Registry);

  // Init and Setup
  GetParams();

  formatFilterMap.clear();
  pinInfoGrpMap.clear();

  //------------------------------------------------------------------
  // Add registers to the test list
  //------------------------------------------------------------------
  if (PD1RegTest.fullRegTest) {
    GenericDlog::DLogTestTitle("Register Chk");
    DiagSupportLib::GetCharParameter("CheckOtherInstancesUsingDmaRead",
                                   dmaRead);
    DiagSupportLib::GetCharParameter("CheckOtherInstancesUsingSingleRead",
                                   singleRead);  
    AddRegToFullRegTestList(iPins, testDcvReg);
  }

  // Data bus test (short version of register test)
  else {
    GenericDlog::DLogTestTitle("Data Path Chk");
    AddRegToBusAccessTestList(iPins, testDcvReg);
  }

  //------------------------------------------------------------------
  // run register test
  //------------------------------------------------------------------
  // When checking for crossTalk, use DMA when testing other pins
  if (dmaRead) {
    testDcvReg->doRegTest(UseDmaOnOtherPins); 
  } 

  // When checking for crossTalk, read one resource at a time (slow)
  else if (singleRead) { 
    testDcvReg->doRegTest(UseSingleReadPerRsrc);
  }

  // Skip check for cross tack between pins
  else {
    testDcvReg->doRegTest(SkipCrossTalkCheck);
  }

  // clean up the pgid's.
	std::map<int, PinGroupFilter *> ::iterator FilterIter(formatFilterMap.begin());
	while (FilterIter != formatFilterMap.end()) {
		delete (*FilterIter).second;
		++FilterIter;
	}

	std::map<int, utl_IPinML *>     ::iterator PinInfoIter(pinInfoGrpMap.begin());
	while (PinInfoIter != pinInfoGrpMap.end()) {
		delete (*PinInfoIter).second;
		++PinInfoIter;
	}


  delete testDcvReg;

  //------------------------------------------------------------------
  // Clearup after register test
  //------------------------------------------------------------------
  RegTest.FullReset(iPins); 
  //DriverReset();

  return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
