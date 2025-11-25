#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: SDU_DC_Bus.h
// Created: June 17, 2010
// Description:
//             Definition of class related to SDU DC_Bus
//
// History:
//            2010/06/17  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "DCVBase.h"
#include "DcvPmu.h"
#include "Unison.h"

struct SDU_Relay_Info
{
      const char *rlyName;    //Name of relay - matches bit chart name
      bool testRly;           //Test this relay?  Used to screen out THCTL relays
      bool abusRly;           //Is this an legacy X-Series analog bus relay?
      const char *testDescr;  //Test description
};

class SDU_DC_Bus_Test : public DCVBase
{
  private:

   struct SDU_Relay_Test_Limits
   {
         const char *limName;   //name of limit
         float expDeflt;    //default expected value
         float hiLimDeflt;  //default high limit
         float loLimDeflt;  //default low limit
   };

   std::map <const StringS, SDU_Relay_Test_Limits> testLimits;

   struct SDU_Relay_Test_Info
   {
         SDU_Relay_Info *rlyInfo;   //
         const char* closedLimDeflt;    //name of relay closed test limit structure
         const char* openLimDeflt;      //name of relay open test limit structure
         const char* testComment;       //desription of test
   };

   std::map <const char*, SDU_Relay_Test_Info> testInfo;

   std::map <const char*, const SDU_Relay_Info*> relayTestInfo;

  public:
   virtual void InitParams();               // Used to initialize Task data
   virtual void TaskSetup();                // Hardware setup
   virtual void TaskCleanup(bool is_reset); // Hardware teardown
   virtual void DCVTaskExecute();           // Used to execute a Task
   virtual void UpdateCharParams();         // Used to update Char parameter
   void SetupRelays(int testSlot,
                    SDU_Relay_Info *rlyInfo,
                    bool rlyAction);    //false = open, true = close

   void SetTestInfo(const char *testPath,
                    SDU_Relay_Info *rlyInfo,  //List of relays to test for this setup
                    const char *closedLim,    //Name of default relay closed limits.
                    const char *openLim,      //Name of default relay open limits.
                    const char *comment);     //Comment on what test does

   void SetTestLimits(const char * limitName,
                      float expVal,
                      float hiLim,
                      float loLim);

   void SetupTestCurrent(DcvPmu *g_pmu,
                         int testSlot,
                         float current,
                         float range);
};

UDSTASK_CLASS(SDU_DC_Bus_Test)
