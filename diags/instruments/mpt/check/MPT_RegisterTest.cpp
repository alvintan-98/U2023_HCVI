
/*************************************************************************\
* (c) Copyright 2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
/// \file     MTP_RegisterTest.cpp
/// \brief    Register Test for PHX_MP1
/// 
//////////////////////////////////////////////////////////////////////////
#include "MPT_CheckerSupport.h"
#include "MPT_RegisterTest.h"  //class definition.
#include "PHX_MP1_RegTest.h"  //Structures that show registers to test
#include "MPT_Check_TestID_Registry.h"    // for MPT_ck_Registry

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_MP1::SEG1;
using namespace LTXC::PHX_MP1::SEG1::PAT;

ChkUtils RegTest;
MPT_RegisterTest MptRegTest;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {
  std::map<int, PinGroupFilter *> formatFilterMap;  // Pin filter map
  std::map<int, utl_IPinML *> pinInfoGrpMap;        // IPinML map

  // derived class from dcvReg
  class mpt_dcvReg : public dcvReg
  {
  protected:
    virtual bool recoverReg(int slot, LTXC::Core::Register &reg, 
                            LTXC::Core::HWContext &hwc);
  };
  
  // The following function recovers the register test
  bool mpt_dcvReg::recoverReg(int slot, LTXC::Core::Register &reg, 
                              LTXC::Core::HWContext &hwc)
  {
    bool status=true;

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

    return status;
  } 

}//namespac

//*************************************************************************
// Add registers to the Bus Access Test list
//*************************************************************************
void AddRegToBusAccessTestList(const utl_IPinML& iPins, dcvReg *testDcvReg)
{
  utl_IPinML testPins = iPins;

  for (int regCnt=0; strcmp(PHX_MP1_REGTEST[regCnt].regName, "LAST_REG")!=0;
       regCnt++)
  {
    // Test selected registers
    if ((strcmp(PHX_MP1_REGTEST[regCnt].regName,"FPGA_DIAG"      )!=0)&&
        (strcmp(PHX_MP1_REGTEST[regCnt].regName,"MPAT_FPGA_DIAG" )!=0)&&
        (strcmp(PHX_MP1_REGTEST[regCnt].regName,"PE_CH_F2_LVL"   )!=0)&&        
        (strcmp(PHX_MP1_REGTEST[regCnt].regName,"CAL_SWITCH_CTL" )!=0)&&
        (strcmp(PHX_MP1_REGTEST[regCnt].regName,"CAL_LOAD_CTL"   )!=0))
    {
      continue;
    }

    // Skip read only registers
    if (PHX_MP1_REGTEST[regCnt].wrMask == 0) {
      continue; // No bits to test
    }

    int testID = PHX_MP1_REGTEST[regCnt].regNum;
    int regFmt = PHX_MP1_REGTEST[regCnt].regFmt;

    if (formatFilterMap.count(regFmt) == 0) {
      formatFilterMap[regFmt] = new PinGroupFilter(testPins, regFmt);
    }
    PinGroupFilter *filtGrp = formatFilterMap[regFmt];

    if (pinInfoGrpMap.count(regFmt) == 0) {
      pinInfoGrpMap[regFmt] = new utl_IPinML(filtGrp->PinMLGroup());
    }
    utl_IPinML *pinInfoGrp = pinInfoGrpMap[regFmt];

    dcvRegInfo regInfo={pinInfoGrp, 
                        PHX_MP1_REGTEST[regCnt].regName,  
                        static_cast<int>(PHX_MP1_REGTEST[regCnt].regNum),  
                        static_cast<int>(PHX_MP1_REGTEST[regCnt].wrMask),
                        static_cast<int>(PHX_MP1_REGTEST[regCnt].weMask),
                        static_cast<int>(PHX_MP1_REGTEST[regCnt].segNum),
                        static_cast<int>(PHX_MP1_REGTEST[regCnt].regFmt),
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

  for (int regCnt=0; strcmp(PHX_MP1_REGTEST[regCnt].regName, "LAST_REG")!=0;
       regCnt++)
  {
#if 0
    //=================================================================
    // Debug Test:
    //=================================================================

    // debug only: test a single register 
    if (strcmp(PHX_MP1_REGTEST[regCnt].regName, "PIN_STATE") !=0) {
      continue;
    }

    // skip register: TODO
    if ((strcmp(PHX_MP1_REGTEST[regCnt].regName, "PE_DRV_CTL")        == 0) ||
        (strcmp(PHX_MP1_REGTEST[regCnt].regName, "PE_CH_EN_PATH_CTL") == 0) ||
        (strcmp(PHX_MP1_REGTEST[regCnt].regName, "PE_CH_DA_PATH_CTL") == 0) ||
        (strcmp(PHX_MP1_REGTEST[regCnt].regName, "PIN_STATE")         == 0))
    {
      continue;
    }
#endif

    //=================================================================
    // Full Register Test:
    //=================================================================
    if (PHX_MP1_REGTEST[regCnt].wrMask == 0) {
      continue; // No bits to test
    }

    int testID = PHX_MP1_REGTEST[regCnt].regNum;
    int regFmt = PHX_MP1_REGTEST[regCnt].regFmt;

    // For register PE_TXEN_FRC:
    // resource=0,10,12,22,24,34,36,46,48,58,60,70,72,82
    if (strcmp(PHX_MP1_REGTEST[regCnt].regName, "PE_TXEN_FRC") == 0) 
    {
      // Filter pins
      PinGroupFilter filtByPin0 (iPins, 12, 0);  // pin  0,12,24, ...
      PinGroupFilter filtByPin10(iPins, 12, 10); // pin 10,22,34, ...   
      
      utl_IPinML grp1_iPins(filtByPin0.PinMLGroup());
      utl_IPinML grp2_iPins(filtByPin10.PinMLGroup());
      //printf("Number of grp1 pins = %d\n", grp1_iPins.GetNumPins());
      //printf("Number of grp2 pins = %d\n", grp2_iPins.GetNumPins());

      // Transfer IPinML to PinML
      PinML grp1_ML = UTL_GetPinMLFromPgid(grp1_iPins.GetPgid());
      PinML grp2_ML = UTL_GetPinMLFromPgid(grp2_iPins.GetPgid());

      // Add two groups together
      PinML grp1And2_ML;
      if (grp1_iPins.GetNumPins() != 0) {
        grp1And2_ML = grp1_ML;
      } else if (grp2_iPins.GetNumPins() != 0) {
        grp1And2_ML = grp2_ML;
      } else {
        grp1And2_ML = grp1_ML + grp2_ML;
      }
      testPins = UTL_GetInternalPinML(grp1And2_ML);

      if (!testPins.GetNumPins()) {
        continue;   // no pins selected
      }
    }

    if (formatFilterMap.count(regFmt) == 0) {
      formatFilterMap[regFmt] = new PinGroupFilter(testPins, regFmt);
    }
    PinGroupFilter *filtGrp = formatFilterMap[regFmt];

    if (pinInfoGrpMap.count(regFmt) == 0) {
      pinInfoGrpMap[regFmt] = new utl_IPinML(filtGrp->PinMLGroup());
    }
    utl_IPinML *pinInfoGrp = pinInfoGrpMap[regFmt];

    dcvRegInfo regInfo={pinInfoGrp, 
                        PHX_MP1_REGTEST[regCnt].regName,  
                        static_cast<int>(PHX_MP1_REGTEST[regCnt].regNum),  
                        static_cast<int>(PHX_MP1_REGTEST[regCnt].wrMask),
                        static_cast<int>(PHX_MP1_REGTEST[regCnt].weMask),
                        static_cast<int>(PHX_MP1_REGTEST[regCnt].segNum),
                        static_cast<int>(PHX_MP1_REGTEST[regCnt].regFmt),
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
void MPT_RegisterTest::InitParams(const utl_IPinML& iPins) 
{
  if (debugPrint()) {
    std::cout << "MPT_RegisterTest::InitParams(const utl_IPinML& iPins)" << std::endl;
  }
  DiagSupportAPI::GetTaskParameter("Verbose",    MptRegTest.verbose, 0);
  DiagSupportAPI::GetTaskParameter("FullRegTest",MptRegTest.fullRegTest,false);
}

//*************************************************************************
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
//*************************************************************************
void MPT_RegisterTest::GetParams() 
{ 
  if (debugPrint()) {
    std::cout << "MPT_RegisterTest::GetParams()" << std::endl;
  }
  DiagSupportAPI::GetCharParameter("Verbose",    MptRegTest.verbose);
  DiagSupportAPI::GetCharParameter("FullRegTest",MptRegTest.fullRegTest);  
}

//*************************************************************************
// Setup is intended for initializing hardware.
// It is called once per task execution.
//*************************************************************************
void MPT_RegisterTest::TaskSetup(const utl_IPinML& iPins) 
{
  if (debugPrint()) {
    std::cout << "MPT_RegisterTest::TaskSetup(const utl_IPinML& iPins)" << std::endl;
  }
}

//*************************************************************************
// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
//*************************************************************************
void MPT_RegisterTest::TaskCleanup(const utl_IPinML& iPins) 
{
  if (debugPrint()) {
    std::cout << "MPT_RegisterTest::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
  }
}

//*************************************************************************
// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
//*************************************************************************
void MPT_RegisterTest::UpdateCharParams(const utl_IPinML& iPins) 
{
   if (debugPrint()) {
     std::cout << "MPT_RegisterTest::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
   }
}


/**************************************************************************
** Register Test Execute 
***************************************************************************/
LTXC::DCVAPI::DiagStatus MPT_RegisterTest::Execute(const utl_IPinML& iPins)
{
  bool dlogPassed(true);
  bool dmaRead, singleRead;
  dcvReg *testDcvReg = new mpt_dcvReg;
  utl_IPinML testPins = iPins;

  GenericDlog::useRegistry(MPT_ck_Registry);

  // Init and Setup
  GetParams();

  formatFilterMap.clear();
  pinInfoGrpMap.clear();

  //------------------------------------------------------------------
  // Add registers to the test list
  //------------------------------------------------------------------
  if (MptRegTest.fullRegTest) {
    GenericDlog::DLogTestTitle("Register");
    DiagSupportLib::GetCharParameter("CheckOtherInstancesUsingDmaRead",
                                   dmaRead);
    DiagSupportLib::GetCharParameter("CheckOtherInstancesUsingSingleRead",
                                   singleRead);  
    AddRegToFullRegTestList(iPins, testDcvReg);
  }

  // Data bus test (short version of register test)
  else {
    GenericDlog::DLogTestTitle("Bus Access");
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
