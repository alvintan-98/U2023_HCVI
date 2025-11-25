//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2016 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//* Module:  VThctlInterImaCalAnalogBusTest.cxx
//*
//* Purpose: Test cal bus and analog bus connections between IMA
//*
//* History:
//*          03/08/2016 - Created.
//*
//*************************************************************************************

#include "VThctlInterImaCalAnalogBusTest.h"
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info
#include "SYSTEMDiag.h"
#include "DcvPmu.h"                     // for g_pmu
#include "TestIDRegistry.h"			// for localRegistry[]
#include "testerbus/manager/TesterBusIf.h"

#define ADC_DAC_BUSY_CHECK      1

#define FIRST_VTREF_SLOT     31
#define SECOND_VTREF_SLOT     63

using namespace DCV;
using namespace UTL; // For Unison data type
using namespace LTXC;
using namespace LTXC::PHX_VTAP::SEG2::VTMC;

//These structs will be used in the checker to both set up
//the test path and determine which relays in the path to test.
//
namespace 
{
  struct Relay_Info
  {
    const char *rlyName;    //Name of relay - matches bit chart name
    bool testRly;           //Test this relay?  Used to screen out THCTL relays
    bool abusRly;           //Is this an legacy X-Series analog bus relay?
    const char *testDescr;  //Test description
  };

   struct Relay_Test_Limits
   {
         const char *limName;   //name of limit
         float expDeflt;    //default expected value
         float hiLimDeflt;  //default high limit
         float loLimDeflt;  //default low limit
   };

   std::map <const StringS, Relay_Test_Limits> testLimits;

   struct Relay_Test_Info
   {
         Relay_Info *rlyInfo;   //
         const char* closedLimDeflt;    //name of relay closed test limit structure
         const char* openLimDeflt;      //name of relay open test limit structure
         const char* testComment;       //desription of test
   };

   std::map <const char*, Relay_Test_Info> testInfo;

   std::map <const char*, const Relay_Info*> relayTestInfo;



static Relay_Info relayTestInfo_SDU_Force[] = 
{
//   Relay name    Test   ABUS  Comment
//   for driver    relay? relay?
//
   { "R_SHF_LHF_VT",  true, false, "Test Force High: SDU -> Loadboard Relay K64" },
   { "O_LHF_LLF_VT",  true, false, "Test SDU Force High -> SDU Force Low Diag Opto-Relay K66" },
   { "R_SLF_LLF_VT",  true, false, "Test Force Low: SDU -> Loadboard Relay K63" },
   { "R_BLF_GND", false, false, " " },  //THCTL
   { NULL, false, false, " " }
};

static Relay_Info relayTestInfo_SDU_Sense[] = 
{
   { "R_BHS_BHF", false, false, " " },  //THCTL
   { "R_SHS_LHS_VT",  true, false, "Test Sense High: SDU -> Loadboard Relay K62" },
   { "O_LHS_LLS_VT",  true, false, "Test SDU Sense High -> SDU Sense Low Diag Opto-Relay K65" },
   { "R_SLS_LLS_VT",  true, false, "Test Sense Low: SDU -> Loadboard Relay K61" },
   { "R_BLS_GND", false, false, " " },  //THCTL
   { NULL, false, false, " " }
};

static Relay_Info relayTestInfo_SDU_Guard[] = 
{
   { "O_IHG_BHG_N",  false, false, " " },  //THCTL
   { "R_SHG_LHG_VT",   true, false, "Test Guard High SDU Bus -> Loadboard Relay K60" },
   { "O_LHG_GND_VT",   true, false, "Test Guard High SDU Bus -> Ground Diag Opto-Relay K67" },  //Diag Opto-Relay K67" },
   { "R_BHF_20K",  false, false, " " },  //THCTL
   { "R_BLF_GND",  false, false, " " },  //THCTL
   { NULL, false, false, " " }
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
void SetTestInfo(const char *testPath,
                                  Relay_Info *rlyInfo,  //List of relays to test for this setup
                                  const char *closedLim,  //Name of default relay closed limits.
                                  const char *openLim,    //Name of default relay open limits.
                                  const char *comment)    //Comment on what test does
{
   testInfo[testPath].rlyInfo = rlyInfo;
   testInfo[testPath].closedLimDeflt = closedLim;
   testInfo[testPath].openLimDeflt = openLim;
   testInfo[testPath].testComment = comment;
}

void SetTestLimits(const char *limitName,
                                    float expVal,
                                    float hiLim,
                                    float loLim)
{
   testLimits[limitName].limName = limitName;
   testLimits[limitName].expDeflt   = expVal;
   testLimits[limitName].hiLimDeflt = hiLim;
   testLimits[limitName].loLimDeflt = loLim;
}

//SetupRelays
//Sets all specified relays in the test path to specified state
void SetupRelays(int slotNum, Relay_Info *rlyInfo, bool rlyAction)
{
   int cnt = 0;
   const char* rlyName = rlyInfo[cnt].rlyName;
   int vtrefSlot (FIRST_VTREF_SLOT);
   if (slotNum <= FIRST_VTREF_SLOT)
     vtrefSlot = FIRST_VTREF_SLOT;
   else
     vtrefSlot = SECOND_VTREF_SLOT;
     

   do
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      int wrSlot = 0;

      if (rlyName != NULL)
      {
         if (!rlyInfo[cnt].testRly)  //If FALSE it is a THCTL relay
         {
           wrSlot =  vtrefSlot;  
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

void SetupTestCurrent(DcvPmu *g_pmu, int testSlot, float current, float range)
{
   const StringS PMU_DlyName = "PMU_Dly";
   double PMU_DlyVal = 50e-6;

   g_pmu->gate_off(testSlot, 1);
   g_pmu->force(testSlot, 1, 0.0, 1.0, current, range, DcvPmu::ForceCurrent);
   UTL_SYSTEMDIAG::SetRelay(testSlot, "IHF_BHF", true);  //Close IHF_BHF relay AFTER force
   g_pmu->gate_on(testSlot, 1);

   TIME.QueueDelay(PMU_DlyName, PMU_DlyVal); //  Wait(50e-6);
   TIME.Wait(PMU_DlyName);
}

}//end namespace

void ThImaCalAnalogBusTask::InitParams()
{
   //Initialize testNames map.  This determines the orderof tests.
   testNames["SDU FORCE"] = "SDU FORCE PATH TEST";
   testNames["SDU SENSE"] = "SDU SENSE PATH TEST";
   testNames["SDU GUARD"] = "SDU GUARD PATH TEST";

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

}

void 
ThImaCalAnalogBusTask:: DCVTaskExecute()        // Used to execute a Task
{

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle("Inter IMA Cal Bus Test");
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
   int minSlot = 999;
   int maxSlot = -1;
   int vtrefSlot (FIRST_VTREF_SLOT);

   for (int slotCnt = 0; slotCnt < MAX_PHX_SLOTS; slotCnt++)
   {
      if (slotCnt <= FIRST_VTREF_SLOT)
         vtrefSlot = FIRST_VTREF_SLOT;
      else
         vtrefSlot = SECOND_VTREF_SLOT;

      if (tr_sp->reset_flag != EVs_RUN_MODE)
      {
         UTL_SYSTEMDIAG::InitDCSubSystem(vtrefSlot);  //Make sure all THCTL relays are open
         return;
      }

      if (TestSlot(slotCnt))
      {
         testID = 0;

         if (slotCnt < minSlot)
            minSlot = slotCnt;

         if (slotCnt > maxSlot)
            maxSlot = slotCnt;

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
               UTL_SYSTEMDIAG::SetRelay(vtrefSlot, "IHF_BHF", false);  //Open IHF_BHF relay

               SetupRelays(slotCnt, testInfo[(*infoItr).first].rlyInfo, true);  //close all relays in test path
//               g_pmu->close_relay_cal_bus(slotCnt, 1);  //Connect THCTL voltmeter
               TIME.QueueDelay(Reg_DlyName, Reg_DlyVal); //  Wait(500e-6);
               TIME.Wait(Reg_DlyName);

               do
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE)
                  {
                     UTL_SYSTEMDIAG::InitDCSubSystem(vtrefSlot);  //Make sure all THCTL relays are open
                     return;
                  }

                  //If this relay has its 'testRly' bool set to true then test it!
                  if (testInfo[(*infoItr).first].rlyInfo[cnt].testRly)
                  {
                     //Close THCTL Voltmeter relays.
                     //UTL_SYSTEMDIAG::SetRelay(, "O_MLF_GND_N", true);  //Ground meter low
                     UTL_SYSTEMDIAG::SetRelay(vtrefSlot, "O_MLF_GND_N", true);  //Ground meter low
                     if (strcmp((*infoItr).first, "SDU GUARD") == 0)
                     {
//                        printf("Testing GUARD\n");
                        guardTest = true;
                        SetupTestCurrent(g_pmu, slotCnt, 50.0e-6, 100.0e-6);  //Program THCTL to force 50uA

                        UTL_SYSTEMDIAG::SetRelay(vtrefSlot, "O_MHF_BHG_N", true);   //Connect meter high to Guard
                        UTL_SYSTEMDIAG::SetRelay(vtrefSlot, "O_MHF_BHF_N", false);  //Disconnect meter high from HighForce
                        dlyVal = Guard_DlyVal;
                     }
                     else
                     {
                        SetupTestCurrent(g_pmu, slotCnt, 1.0e-3, 10.0e-3);  //Program THCTL to force 1mA

                        UTL_SYSTEMDIAG::SetRelay(vtrefSlot, "O_MHF_BHF_N", true);   //Connect meter high to HighForce
                        UTL_SYSTEMDIAG::SetRelay(vtrefSlot, "O_MHF_BHG_N", false);  //Disconnect meter high from Guard
                        dlyVal = Relay_DlyVal;
                     }
                     TIME.QueueDelay(Relay_DlyName, dlyVal); //  Wait(500e-6);
                     TIME.Wait(Relay_DlyName);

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

                     if (LTXC::Core::TesterBusIf().isSimMode())
                       measVal=expVal;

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
                        UTL_SYSTEMDIAG::InitDCSubSystem(vtrefSlot);  //Make sure all THCTL relays are open
                        return;
                     }

                     SetupTestCurrent(g_pmu, slotCnt, 1.0e-6, 10.0e-3);  //Program THCTL to force 1uA

                     if (guardTest)
                        SetupTestCurrent(g_pmu, slotCnt, 50.0e-6, 100.0e-6);  //Program THCTL to force 50uA
                     else
                        SetupTestCurrent(g_pmu, slotCnt, 1.0e-3, 10.0e-3);  //Program THCTL to force 1mA

                     //Open relay being tested and measure
		     UTL_SYSTEMDIAG::SetRelay(slotCnt, rlyName, false);

                     TIME.QueueDelay(Relay_DlyName, dlyVal);
                     TIME.Wait(Relay_DlyName);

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

                     if (LTXC::Core::TesterBusIf().isSimMode())
                       measVal=expVal;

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
                     UTL_SYSTEMDIAG::SetRelay(vtrefSlot, "IHF_BHF", false);
                     TIME.QueueDelay(Reg_DlyName, Reg_DlyVal); //  Wait(500e-6);
                     TIME.Wait(Reg_DlyName);

                     //Close relay under test
                     UTL_SYSTEMDIAG::SetRelay(slotCnt, rlyName, true);

                     //Open IHF_GND Relay();
                     UTL_SYSTEMDIAG::SetRelay(vtrefSlot, "IHF_BHF", true);
                     TIME.QueueDelay(Reg_DlyName, Reg_DlyVal); //  Wait(500e-6);
                     TIME.Wait(Reg_DlyName);

                     testID += DLOG_INCREMENT;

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
      UTL_SYSTEMDIAG::InitDCSubSystem(FIRST_VTREF_SLOT);
   else 
       UTL_SYSTEMDIAG::InitDCSubSystem(SECOND_VTREF_SLOT);
    


} // end ThImaCalAnalogBusTask:: DCVTaskExecute() 
