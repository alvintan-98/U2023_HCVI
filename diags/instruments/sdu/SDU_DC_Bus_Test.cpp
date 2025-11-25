//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2010 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: SDU_DC_Bus_Test.cpp
// Created: June 17, 2010
// Description:
//             Implementation of class for SDU DUT board DC bus functionality test.
//
// History:
//            2010/17/08  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SDU_DC_Bus.h"
#include "SDU_TestID_Registry.h"                // for SDU_ck_Registry
#include "system/diag/SYSTEMDiag.h"             //for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/SDU.h"  //for SDU registers
#include "testerbus/manager/TesterBusIf.h" // for LTXC::Core::TesterBusIf().getSystemTypeName()
#include "UDSDiagSupport.h"

//Define where the registers live to shorten the names being used
using namespace LTXC::SDU::SEG1::SDU;
using namespace std;


//These structs will be used in the checker to both set up
//the test path and determine which relays in the path to test.
//

static SDU_Relay_Info relayTestInfo_SDU_Force[] = 
{
//   Relay name    Test   ABUS  Comment
//   for driver    relay? relay?
//
// { "IHF_BHF",   false, false, " " },  //THCTL Controlled by gate_on
   { "R_BHF_SHF",  true, false, "Test Force High: Backplane -> SDU Relay K6" },
   { "R_SHF_LHF",  true, false, "Test Force High: SDU -> Loadboard Relay K11" },
   { "O_LHF_LLF",  true, false, "Test SDU Force High -> SDU Force Low Diag Opto-Relay K18" },
   { "R_SLF_LLF",  true, false, "Test Force Low: SDU -> Loadboard Relay K14" },
   { "R_BLF_SLF",  true, false, "Test Force Low: Backplane -> SDU Relay K9" },
   { "R_BLF_GND", false, false, " " },  //THCTL
   { NULL, false, false, " " }
};

static SDU_Relay_Info relayTestInfo_SDU_Sense[] = 
{
//   { "IHF_BHF",   false, false, " " },    //THCTL
   { "R_BHS_BHF", false, false, " " },  //THCTL
   { "R_BHS_SHS",  true, false, "Test Sense High: Backplane -> SDU Bus Relay K8" },
   { "R_SHS_LHS",  true, false, "Test Sense High: SDU -> Loadboard Relay K13" },
   { "O_LHS_LLS",  true, false, "Test SDU Sense High -> SDU Sense Low Diag Opto-Relay K19" },
   { "R_SLS_LLS",  true, false, "Test Sense Low: SDU -> Loadboard Relay K15" },
   { "R_BLS_SLS",  true, false, "Test Sense Low: Backplane -> SDU Relay K10" },
   { "R_BLS_GND", false, false, " " },  //THCTL
   { NULL, false, false, " " }
};

static SDU_Relay_Info relayTestInfo_ABUS_13[] = 
{
//   { "IHF_BHF",     false, false, " " },    //THCTL
   { "R_BHF_BAB3",  false, false, " " },  //THCTL
   { "R_BAB3_SAB3", true,  true,  "Test Legacy ABUS: ABUS3 Backplane -> Loadboard Relay K4" },
   { "O_SAB1_SAB3", true,  true,  "Test Legacy ABUS: ABUS1 -> ABUS3 Diag Opto-Relay K20" },
   { "R_BAB1_SAB1", true,  true,  "Test Legacy ABUS: ABUS1 Backplane -> Loadboard Relay K2" },
   { "R_BLF_BAB1",  false, false, " " },  //THCTL
   { "R_BLF_GND",   false, false, " " },  //THCTL
   { NULL, false, false, " " }
};

static SDU_Relay_Info relayTestInfo_ABUS_24[] = 
{
//   { "IHF_BHF",     false, " " },    //THCTL
   { "R_BHS_BHF",   false, false, " " },  //THCTL
   { "R_BHS_BAB4",  false, false, " " },  //THCTL
   { "R_BAB4_SAB4",  true, true,  "Test Legacy ABUS: ABUS4 Backplane -> Loadboard Relay K5" },
   { "O_SAB2_SAB4",  true, true,  "Test Legacy ABUS: ABUS2 -> ABUS4 Diag Relay K16" },
   { "R_BAB2_SAB2",  true, true,  "Test Legacy ABUS: ABUS2 Backplane -> Loadboard Relay K3" },
   { "R_BLS_BAB2",  false, false, " " },  //THCTL
   { "R_BLS_GND",   false, false, " " },  //THCTL
   { NULL, false, false, " " }
};

static SDU_Relay_Info relayTestInfo_SDU_Guard[] = 
{
   { "O_IHG_BHG_N",  false, false, " " },  //THCTL
   { "R_BHG_SHG",   true, false, "Test Guard High: SDU Bus -> Backplane Relay K7" },
   { "R_SHG_LHG",   true, false, "Test Guard High SDU Bus -> Loadboard Relay K12" },
   { "O_LHG_GND",   true, false, "Test Guard High SDU Bus -> Ground Diag Opto-Relay K17" },  //Diag Opto-Relay K17" },
//   { "IHF_BHF",    false, false, " " },  //THCTL
   { "R_BHF_20K",  false, false, " " },  //THCTL
   { "R_BLF_GND",  false, false, " " },  //THCTL
   { NULL, false, false, " " }
};

static SDU_Relay_Info relayTestInfo_TMU_Force[] = 
{
//   { "IHF_BHF",   false, false, " " },  //THCTL
   { "R_BHF_SHF",  true, false, " " },
   { "R_STF_THF",  true, false, " " },  //TMU Specific
   { "O_THF_TLF",  true, false, " " },  //TMU Specific
   { "R_SLF_TLF",  true, false, " " },  //TMU Specific
   { "R_BLF_SLF",  true, false, " " },
   { "R_BLF_GND", false, false, " " },  //THCTL
   { NULL, false, false, " " }
};

static SDU_Relay_Info relayTestInfo_TMU_Sense[] = 
{
//   { "IHF_BHF",   false, false, " " },  //THCTL
   { "BHS_BHF",   false, false, " " },  //THCTL
   { "R_BHS_SHS",  true, false, " " },
   { "R_SHS_THS",  true, false, " " },  //TMU Specific
   { "O_THS_TLS",  true, false, " " },  //TMU Specific
   { "R_SLS_TLS",  true, false, " " },  //TMU Specific
   { "R_BLS_SLS",  true, false, " " },
   { "R_BLF_GND", false, false, " " },   //THCTL
   { NULL, false, false, " " }
};


static SDU_Relay_Info relayTestInfo_TMU_Guard[] = 
{
   { "O_IHG_BHG",  false, false, " " },  //THCTL
   { "R_BHG_SHG",   true, false, " " },
   { "R_SHG_THG",   true, false, " " },  //TMU Specific
   { "O_LHG_GND",   true, false," " },
//   { "IHF_BHF",    false, false," " },  //THCTL
   { "R_BHF_20K",  false, false," " },  //THCTL
   { "R_BLF_GND",  false, false," " },  //THCTL
   { NULL, false,  false, " " }
};

static map <const char *, const char *> testNames;


//Define default limits.  Real limits come from the XML file.
static const float FORCE_CLOSED_EXP_DEFLT = 0.03;
static const float FORCE_CLOSED_HILIM_DEFLT = 0.08;
static const float FORCE_CLOSED_LOLIM_DEFLT = 0.01;

static const float FORCE_OPEN_EXP_DEFLT = 5.5;
static const float FORCE_OPEN_HILIM_DEFLT = 6.5;
static const float FORCE_OPEN_LOLIM_DEFLT = 4.5;

static const float SENSE_CLOSED_EXP_DEFLT = 0.23;
static const float SENSE_CLOSED_HILIM_DEFLT = 0.33;
static const float SENSE_CLOSED_LOLIM_DEFLT = 0.13;

static const float SENSE_OPEN_EXP_DEFLT = 5.5;
static const float SENSE_OPEN_HILIM_DEFLT = 6.5;
static const float SENSE_OPEN_LOLIM_DEFLT = 4.5;

static const float GUARD_CLOSED_EXP_DEFLT = 0.0567;
static const float GUARD_CLOSED_HILIM_DEFLT = 0.08505;
static const float GUARD_CLOSED_LOLIM_DEFLT = 0.02835;

static const float GUARD_OPEN_EXP_DEFLT = 1.0;
static const float GUARD_OPEN_HILIM_DEFLT = 1.1;
static const float GUARD_OPEN_LOLIM_DEFLT = 0.9;

//SetTestInfo
//Set up testInfo map with passed in data
void SDU_DC_Bus_Test::SetTestInfo(const char *testPath,
                                  SDU_Relay_Info *rlyInfo,  //List of relays to test for this setup
                                  const char *closedLim,  //Name of default relay closed limits.
                                  const char *openLim,    //Name of default relay open limits.
                                  const char *comment)    //Comment on what test does
{
   testInfo[testPath].rlyInfo = rlyInfo;
   testInfo[testPath].closedLimDeflt = closedLim;
   testInfo[testPath].openLimDeflt = openLim;
   testInfo[testPath].testComment = comment;
}

void SDU_DC_Bus_Test::SetTestLimits(const char *limitName,
                                    float expVal,
                                    float hiLim,
                                    float loLim)
{
   testLimits[limitName].limName = limitName;
   testLimits[limitName].expDeflt   = expVal;
   testLimits[limitName].hiLimDeflt = hiLim;
   testLimits[limitName].loLimDeflt = loLim;
}

static const int DCV_ABUS_OPEN_ALL = -1;
static const int DCV_ABUS_CLOSE_ALL = -2;
static const int allRlys = ABUS_CSR_O_SAB1_SAB3 | ABUS_CSR_O_SAB2_SAB4 | ABUS_CSR_R_BAB1_SAB1 | ABUS_CSR_R_BAB2_SAB2 | ABUS_CSR_R_BAB3_SAB3 | ABUS_CSR_R_BAB4_SAB4;


//SetupRelays
//Sets all specified relays in the test path to specified state
void SDU_DC_Bus_Test::SetupRelays(int slotNum, SDU_Relay_Info *rlyInfo, bool rlyAction)
{
   int cnt = 0;
   const char* rlyName = rlyInfo[cnt].rlyName;

   do
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      int wrSlot = 0;

      if (rlyName != NULL)
      {
         if (!rlyInfo[cnt].testRly)  //If FALSE it is a THCTL relay
         {
            wrSlot = (slotNum < 31) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT;  //Convert to THCTL slot
         }
         else
            wrSlot = slotNum;
#if USE_DEBUG_STATEMENTS
         if (rlyAction)
            printf("Closing relay %s\n", rlyName);
         else
            printf("Opening relay %s\n", rlyName);
#endif
	 UTL_SYSTEMDIAG::SetRelay(wrSlot, rlyName, rlyAction);
      }
      cnt++;
      rlyName = rlyInfo[cnt].rlyName;
   } while (rlyName != NULL);
}


void SDU_DC_Bus_Test::TaskSetup()
{
}


void SDU_DC_Bus_Test::InitParams()
{
   //Initialize testNames map.  This determines the orderof tests.
   testNames["SDU FORCE"] = "SDU FORCE PATH TEST";
   testNames["SDU SENSE"] = "SDU SENSE PATH TEST";
   testNames["SDU GUARD"] = "SDU GUARD PATH TEST";

   if (LTXC::Core::TesterBusIf().getSystemTypeName() != "VTAP") // VTAP does not support the ABUS
     {
       testNames["SDU ABUS 1_3"] = "SDU LEGACY ABUS 1_3 PATH TEST";
       testNames["SDU ABUS 2_4"] = "SDU LEGACY ABUS 2_4 PATH TEST";
     }

   //Initialize the testLimits structure for the test blocks
   SetTestLimits("FORCE_CLOSED", FORCE_CLOSED_EXP_DEFLT,
                 FORCE_CLOSED_HILIM_DEFLT, FORCE_CLOSED_LOLIM_DEFLT);

   SetTestLimits("FORCE_OPEN", FORCE_OPEN_EXP_DEFLT,
                 FORCE_OPEN_HILIM_DEFLT, FORCE_OPEN_LOLIM_DEFLT);

   SetTestLimits("SENSE_CLOSED", SENSE_CLOSED_EXP_DEFLT,
                 SENSE_CLOSED_HILIM_DEFLT, SENSE_CLOSED_LOLIM_DEFLT);

   SetTestLimits("SENSE_OPEN", SENSE_OPEN_EXP_DEFLT,
                 SENSE_OPEN_HILIM_DEFLT, SENSE_OPEN_LOLIM_DEFLT);

   SetTestLimits("GUARD_CLOSED", GUARD_CLOSED_EXP_DEFLT,
                 GUARD_CLOSED_HILIM_DEFLT, GUARD_CLOSED_LOLIM_DEFLT);

   SetTestLimits("GUARD_OPEN", GUARD_OPEN_EXP_DEFLT,
                 GUARD_OPEN_HILIM_DEFLT, GUARD_OPEN_LOLIM_DEFLT);

   //Initialize the testInfo structure for all test blocks

   //================ FORCE PATH TESTS ================

   //Test Force High SDU Bus -> Backplane Relay
   SetTestInfo("SDU FORCE",              //Used as the key for testInfo
               relayTestInfo_SDU_Force,  //Test relay structure
               "FORCE_CLOSED",           //Name of relay closed spec
               "FORCE_OPEN",             //Name of relay open spec
               "Test SDU Force line relays");  //Test comment - redundant?

   //================ SENSE PATH TESTS ================

   //Test Sense High SDU Bus -> Backplane Relay
   SetTestInfo("SDU SENSE", relayTestInfo_SDU_Sense,
               "SENSE_CLOSED", "SENSE_OPEN",
               "Test SDU Sense line relays");

   //================ GUARD PATH TESTS ================

   //Test Guard High SDU Bus -> Backplane Relay
   SetTestInfo("SDU GUARD", relayTestInfo_SDU_Guard,
               "GUARD_CLOSED", "GUARD_OPEN",
               "Test SDU Guard line relays");

   //================ LEGACY ABUS PATH TESTS ================
   if (LTXC::Core::TesterBusIf().getSystemTypeName() != "VTAP") // VTAP does not support the ABUS
     {
       //Test Legacy ABUS3 Backplane -> Loadboard Relay
       SetTestInfo("SDU ABUS 1_3", relayTestInfo_ABUS_13,
                   "FORCE_CLOSED", "FORCE_OPEN",  //For now use the same limits as 'FORCE' lines
                   "Test Legacy ABUS 1_3 relays");
       
       //Test Legacy ABUS4 Backplane -> Loadboard Relay
       SetTestInfo("SDU ABUS 2_4", relayTestInfo_ABUS_24,
                   "FORCE_CLOSED", "FORCE_OPEN",
                   "Test Legacy ABUS 2_4 relays");
     }
}


void SDU_DC_Bus_Test::SetupTestCurrent(DcvPmu *g_pmu, int testSlot, float current, float range)
{
   const StringS PMU_DlyName = "PMU_Dly";
   double PMU_DlyVal = 50e-6;

   g_pmu->gate_off(testSlot, 1);
   g_pmu->force(testSlot, 1, 0.0, 1.0, current, range, DcvPmu::ForceCurrent);
   UTL_SYSTEMDIAG::SetRelay(testSlot, "IHF_BHF", true);  //Close IHF_BHF relay AFTER force
   g_pmu->gate_on(testSlot, 1);

   DiagSupportLib::secDly(testSlot, PMU_DlyVal);  //  Wait(50e-6);
}

void SDU_DC_Bus_Test::DCVTaskExecute()
{
   m_dlog->useRegistry(SDU_ck_Registry);
   m_dlog->DLogTestTitle("SDU DC Bus Test");

   const int DLOG_INCREMENT = 10;
   int testID = 0;

   //Get all pins that match the Hardware Type Attribute in Task Description
   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
   SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

   FloatS expVal, limLow, limHigh;
   double measVal = 0.0;

   const StringS Reg_DlyName = "WriteRegDly";
   double Reg_DlyVal = 500e-6;
   const StringS Relay_DlyName = "RelayRegDly";
   double Relay_DlyVal = 500e-6;
   double Guard_DlyVal = 1e-3;
   unsigned int thctlSlot = FIRST_THCTL_SLOT;
   int minSlot = 999;
   int maxSlot = -1;
   std::string boardVersion("");
   int brdVer(0);

   for (int slotCnt = 0; slotCnt < MAX_PHX_SLOTS; slotCnt++)
   {
      thctlSlot = (slotCnt < 32) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT;

      if (tr_sp->reset_flag != EVs_RUN_MODE)
      {
         UTL_SYSTEMDIAG::InitDCSubSystem(thctlSlot);  //Make sure all THCTL relays are open
         return;
      }

      if (TestSlot(slotCnt))
      {
         testID = 0;

         if (slotCnt < minSlot)
            minSlot = slotCnt;

         if (slotCnt > maxSlot)
            maxSlot = slotCnt;

	 boardVersion = UTL_SYSTEMDIAG::ReadBoardVersion(slotCnt);
	 brdVer = atoi(boardVersion.c_str());

         g_pmu->init(slotCnt);  //

         //Open cal bus relays for VSource and ISource
         UTL_SYSTEMDIAG::SetRelay(slotCnt, "VHF_BHF", false);
         UTL_SYSTEMDIAG::SetRelay(slotCnt, "IHF_BHF", false);

         //Program THCTL to force 10uA
         g_pmu->force(slotCnt,  //Slot
                      1,        //Channel
                      0.0,      //Voltage
                      1.0,      //VRange
                      10e-6,    //Current
                      1.0e-3,   //IRange
                      DcvPmu::ForceCurrent);  //Force mode

         for (map<const char*, const char*>::iterator infoItr = testNames.begin(); infoItr != testNames.end(); infoItr++)
         //loop through all test sets
         {
            int cnt = 0;
            bool guardTest = false;
            const char* rlyName = testInfo[(*infoItr).first].rlyInfo[cnt].rlyName;  //look at first name in testInfo
            double dlyVal = 0;

            //If we find a valid relay name at the start of the info structure then
            //sequence through the whole structure until we find a NULL rlyName
            if (rlyName != NULL)
            {
               g_pmu->gate_off(slotCnt, 1);
               g_pmu->set_measure_mode_voltage(slotCnt, 1, 1.0);

               //Open cal bus relays for ISource
               UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", false);  //Open IHF_BHF relay

               SetupRelays(slotCnt, testInfo[(*infoItr).first].rlyInfo, true);  //close all relays in test path
//               g_pmu->close_relay_cal_bus(slotCnt, 1);  //Connect THCTL voltmeter
               DiagSupportLib::secDly(slotCnt, Reg_DlyVal);  //  Wait(500e-6);

               do
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE)
                  {
                     UTL_SYSTEMDIAG::InitDCSubSystem(thctlSlot);  //Make sure all THCTL relays are open
                     return;
                  }

                  //If this relay has its 'testRly' bool set to true then test it!
                  if (testInfo[(*infoItr).first].rlyInfo[cnt].testRly)
                  {
                     //Close THCTL Voltmeter relays.
                     UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MLF_GND_N", true);  //Ground meter low
                     if (strcmp((*infoItr).first, "SDU GUARD") == 0)
                     {
//                        printf("Testing GUARD\n");
                        guardTest = true;
                        SetupTestCurrent(g_pmu, slotCnt, 50.0e-6, 100.0e-6);  //Program THCTL to force 50uA

                        UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHG_N", true);   //Connect meter high to Guard
                        UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHF_N", false);  //Disconnect meter high from HighForce
                        dlyVal = Guard_DlyVal;
                     }
                     else
                     {
                        SetupTestCurrent(g_pmu, slotCnt, 1.0e-3, 10.0e-3);  //Program THCTL to force 1mA

                        UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHF_N", true);   //Connect meter high to HighForce
                        UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHG_N", false);  //Disconnect meter high from Guard
                        dlyVal = Relay_DlyVal;
                     }

                     DiagSupportLib::secDly(thctlSlot, dlyVal);  //  Wait(500e-6);

                     g_pmu->measure(slotCnt, 1, &measVal);  //measure resulting voltage with CLOSED path
                     //  Get relay CLOSED limits
                     if (!GetTaskLimits (testLimits[testInfo[(*infoItr).first].closedLimDeflt].limName,      //Limit name tested relay test type
                                         expVal, limLow, limHigh,                                            //Limits returned by function
                                         testLimits[testInfo[(*infoItr).first].closedLimDeflt].expDeflt,     //Default expected
                                         testLimits[testInfo[(*infoItr).first].closedLimDeflt].hiLimDeflt,   //Default low limit
                                         testLimits[testInfo[(*infoItr).first].closedLimDeflt].loLimDeflt))  //Default high limit
                     {
                        std::cout << "Limit Parameter " << testLimits[testInfo[(*infoItr).first].closedLimDeflt].limName << " not found." << endl;
                        TaskNoError = false;
						return;
                     }

		     //SPR 149328 - Update sense line test limits for SDU2
                     if ((brdVer > 9) && (strcmp((*infoItr).first, "SDU SENSE") == 0))
		     {
			 expVal += 120e-3;   //350mV
			 limLow += 20e-3;    //150mV
			 limHigh += 220e-3;  //550mV
			 testID += 10000;
		     }

                     char testDesc[256];
                     sprintf(testDesc, "%s CLOSED", testInfo[(*infoItr).first].rlyInfo[cnt].testDescr);
                     //  DLOG using relay CLOSED limits
                     m_dlog->DLog(testID,     //const int testID
                                                slotCnt,    //const int slot
                                                0,          //const int channel
                                                measVal,    //const double value
                                                expVal,     //const double expected
                                                limLow,     //const double loLimit
                                                limHigh,    //const double hiLimit
                                                DCV::DLOG_SCALE_NONE,  //const DCV::DLOG_SCALE_ENUM  displayScaling
                                                DCV::DLOG_UNIT_VOLT,   //const DCV::DLOG_UNIT_ENUM   baseUnit
                                                testDesc,  //const char *comment
                                                3     //const int numDigits=6,
                        );     //const DCV::STDF_RATIO_ENUM  stdfRatio=DCV::STDF_RATIO_LINEAR

                     if (tr_sp->reset_flag != EVs_RUN_MODE)
                     {
                        UTL_SYSTEMDIAG::InitDCSubSystem(thctlSlot);  //Make sure all THCTL relays are open
                        return;
                     }

                     SetupTestCurrent(g_pmu, slotCnt, 1.0e-6, 10.0e-3);  //Program THCTL to force 1uA

                     if (guardTest)
                        SetupTestCurrent(g_pmu, slotCnt, 50.0e-6, 100.0e-6);  //Program THCTL to force 50uA
                     else
                        SetupTestCurrent(g_pmu, slotCnt, 1.0e-3, 10.0e-3);  //Program THCTL to force 1mA

                     //Open relay being tested and measure
		     UTL_SYSTEMDIAG::SetRelay(slotCnt, rlyName, false);

                     DiagSupportLib::secDly(slotCnt, dlyVal);

                     g_pmu->measure(slotCnt, 1, &measVal);  //measure resulting voltage with OPEN path
                     //  Get relay OPEN limits
                     if (!GetTaskLimits (testLimits[testInfo[(*infoItr).first].openLimDeflt].limName,      //Limit name tested relay test type
                                         expVal, limLow, limHigh,                                          //Limits returned by function
                                         testLimits[testInfo[(*infoItr).first].openLimDeflt].expDeflt,     //Default expected
                                         testLimits[testInfo[(*infoItr).first].openLimDeflt].hiLimDeflt,   //Default low limit
                                         testLimits[testInfo[(*infoItr).first].openLimDeflt].loLimDeflt))  //Default high limit
                     {
                        std::cout << "Limit Parameter " << testLimits[testInfo[(*infoItr).first].openLimDeflt].limName << " not found." << endl;
                        TaskNoError = false;
						return;
                     }

		     //SPR 149328 - Update sense line test limits for SDU2
                     if (strcmp((*infoItr).first, "SDU SENSE") == 0)
		     {
			 if (brdVer > 9)
			 {
			     expVal += 120e-3;
			     limLow += 120e-3;
			     limHigh += 120e-3;
			 }
		     }

                     testID += DLOG_INCREMENT;
                     sprintf(testDesc, "%s OPEN", testInfo[(*infoItr).first].rlyInfo[cnt].testDescr);
                     m_dlog->DLog(testID, slotCnt, 0, measVal, expVal,  limLow,  limHigh,
                                                DCV::DLOG_SCALE_NONE,  DCV::DLOG_UNIT_VOLT,  testDesc, 3); //  DLOG using relay OPEN limits

                     //Force minimal current through path, shunt it to ground on the THCTL, then open all relay
                     SetupTestCurrent(g_pmu, slotCnt, 1.0e-6, 10.0e-3);  //Program THCTL to force 1uA

                     //Close IHF_GND Relay();
                     // NOTE: IHF_GND is always in the opposite state of IHF_BHF (when the FPGA state
                     // machine is in a legal, settled configuration).  Diags cannot change one
                     // without changing the other.  Therefore, to avoid confusion, the driver
                     // deliberately does not provide a relay control for IHF_GND.  Diags must
                     // open IHF_BHF to close IHF_GND, and vice-versa.
                     g_pmu->gate_off(slotCnt, 1);
                     UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", false);
                     DiagSupportLib::secDly(thctlSlot, Reg_DlyVal);  //  Wait(500e-6);

                     //Close relay under test
		     UTL_SYSTEMDIAG::SetRelay(slotCnt, rlyName, true);

                     //Open IHF_GND Relay();
                     UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", true);
                     DiagSupportLib::secDly(thctlSlot, Reg_DlyVal);  //  Wait(500e-6);

                     testID += DLOG_INCREMENT;

                     if ((brdVer > 9) && (strcmp((*infoItr).first, "SDU SENSE") == 0))
		     {
			 testID -= 10000;
		     }

                  }  //if test this relay

                  cnt++;
                  rlyName = testInfo[(*infoItr).first].rlyInfo[cnt].rlyName;

               } while (rlyName != NULL);

               SetupRelays(slotCnt, testInfo[(*infoItr).first].rlyInfo, false);  //open all relays in test path

            }  //if first relay name != NULL

         }  //relay test loop

         g_pmu->gate_off(slotCnt, 1);
      } // if (TestSlot(slotCnt))

   } // slot loop

   if (minSlot < 32)  //Reset lower THCTL
      UTL_SYSTEMDIAG::InitDCSubSystem(FIRST_THCTL_SLOT);

   if (maxSlot > 31)  //Reset upper THCTL
      UTL_SYSTEMDIAG::InitDCSubSystem(SECOND_THCTL_SLOT);

}  //SDU_DC_Bus_Test::DCVTaskExecute


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void SDU_DC_Bus_Test::TaskCleanup(bool /*is_reset*/)
{
}


void SDU_DC_Bus_Test::UpdateCharParams()
{
}

