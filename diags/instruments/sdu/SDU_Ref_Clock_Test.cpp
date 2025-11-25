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
// Module: SDU_Ref_Clock_Test.cpp
// Created: June 17, 2010
// Description:
//             Implementation of class for SDU DUT board reference clock functionality test.
//
// History:
//            2010/08/17  -mpb- Created.
//            2010/12/20  -mpb-  SPR 132898 - Improve test coverage.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SDU_Ref_Clock.h"
#include<Unison.h>
#include "SDU_TestID_Registry.h"          // for SDU_ck_Registry
#include "system/diag/SYSTEMDiag.h"                             //for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/SDU.h"                  //for SDU XDB info

//Define where the registers live to shorten the names being used
using namespace LTXC::SDU::SEG1::SDU;


void SDU_Ref_Clock_Test::InitParams()
{
}

void SDU_Ref_Clock_Test::TaskSetup()
{
}

//extern DMDTesterApi *tester;

void SDU_Ref_Clock_Test::DCVTaskExecute()
{
   unsigned int rdDat = 0;
   unsigned int wrDat;
   unsigned int expDat = 0;

   const int DLOG_INCREMENT = 10;
   int testID = 0;
   int curSlot = -1;

   m_dlog->useRegistry(SDU_ck_Registry);
   m_dlog->DLogTestTitle("SDU Reference Clock Status");

   //2010/06/18
   //This test is awaiting final definition of the clock status registers.
   //I noticed that the original register was missing from the current SDU FPGA
   //spec.  After consulting with James J. and John R. they agreed that we need
   //the bits that monitor the clocks need to be put back.  In addtion, the diag
   //needs to look at some other registers to gauge the health of the reference
   //clocks.  The 'correct' numbers need to be provided by HW eng.

   //STATUS - has single bit readbacks of clock status.
   //CLK_DCSYNC - number of 100MHz cycles
   //CLK10_CSR  - number of 10MHz cycles
   //CLK50_CSR  - number of 50MHz cycles
   //CLK1074_CSR - number of CLK1074 cycles

   //NOTE: These are made up names loosely based on the definitions from the (almost) latest FPGA spec.
   const int CLK10_CSR_CLK10_RC  = 0x80000000;
   const int CLK10_CSR_CLK10_DET = 0x40000000;
   const int CLK50_CSR_CLK50_RC  = 0x80000000;
   const int CLK50_CSR_CLK50_DET = 0x40000000;
   const int CLK1074_CSR_CLK1074_RC  = 0x80000000;
   const int CLK1074_CSR_CLK1074_DET = 0x40000000;

   const int CLK50_WINDOW_VAL = 1000;
   const int CLK1075_WINDOW_VAL = 1000;

   //Get all pins that match the Hardware Type Attribute in Task Description
   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
   SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

   for (int slotCnt = 0; slotCnt < MAX_PHX_SLOTS; slotCnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (TestSlot(slotCnt))
      {
         if (slotCnt != curSlot)
         {
            testID = 0;  //Reset test ID per slot
            curSlot = slotCnt;
         }

         expDat = STATUS_CLK100_LOCK;
         rdDat = UTL_SYSTEMDIAG::ReadRegister(STATUS, slotCnt, 1);
         rdDat &= expDat;
         m_dlog->DLog(testID,      //const int testID
                                    slotCnt,   //const int slot
                                    0,       //const int channel
                                    rdDat,   //const double value
                                    expDat,  //const double expected
                                    expDat,  //const double loLimit
                                    expDat,  //const double hiLimit
                                    DCV::DLOG_SCALE_NONE,  //const DCV::DLOG_SCALE_ENUM  displayScaling
                                    DCV::DLOG_UNIT_HEX32,   //const DCV::DLOG_UNIT_ENUM   baseUnit
                                    "Checking status of 100MHz lock",  //const char *comment
                                    0     //const int numDigits=6,
            );     //const DCV::STDF_RATIO_ENUM  stdfRatio=DCV::STDF_RATIO_LINEAR

         expDat = STATUS_SEGCLK_LOCK;
         rdDat = UTL_SYSTEMDIAG::ReadRegister(STATUS, slotCnt, 1);
         rdDat &= expDat;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    "Checking status of segment clock lock", 0 );

	 //Test 10MHz
	 const int CLK10_WINDOW_VAL = 8000;
	 const int CLK10_WINDOW_EXP = 800;

	 wrDat = (CLK10_WINDOW_VAL << CLK10_CSR_WINDOW_OFFSET) | CLK10_CSR_WINDOW_WE;
         UTL_SYSTEMDIAG::WriteRegister(CLK10_CSR, slotCnt, 1, wrDat);

         //Start counting clocks in specified window.
         UTL_SYSTEMDIAG::WriteRegister(CLK10_CSR, slotCnt, 1, CLK10_CSR_CNT_EN);
         TIME.QueueDelay("WINDOW DELAY", 1e-3);
         TIME.Wait("WINDOW DELAY");

         expDat = CLK10_WINDOW_EXP;
         rdDat = (UTL_SYSTEMDIAG::ReadRegister(CLK10_CSR, slotCnt, 1) & CLK10_CSR_CNT_RB) >> CLK10_CSR_CNT_RB_OFFSET;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, expDat, expDat - 10, expDat + 10,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, 
                                    "Checking number of counts in CLK10 window", 0);

	 //Test 50MHz
	 const int CLK50_WINDOW_VAL = 1000;
	 const int CLK50_WINDOW_EXP = 500;

	 wrDat = (CLK50_WINDOW_VAL << CLK50_CSR_WINDOW_OFFSET) | CLK50_CSR_WINDOW_WE;
         UTL_SYSTEMDIAG::WriteRegister(CLK50_CSR, slotCnt, 1, wrDat);

         //Start counting clocks in specified window.
         UTL_SYSTEMDIAG::WriteRegister(CLK50_CSR, slotCnt, 1, CLK50_CSR_CNT_EN);
         TIME.QueueDelay("WINDOW DELAY", 1e-3);
         TIME.Wait("WINDOW DELAY");

         expDat = CLK50_WINDOW_EXP;
         rdDat = (UTL_SYSTEMDIAG::ReadRegister(CLK50_CSR, slotCnt, 1) & CLK50_CSR_CNT_RB) >> CLK50_CSR_CNT_RB_OFFSET;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, expDat, expDat - 10, expDat + 10,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, 
                                    "Checking number of counts in CLK50 window", 0);

	 //Test 1074
	 const int CLK1074_WINDOW_VAL = 8000;
	 const int CLK1074_WINDOW_EXP = 10737;

	 wrDat = (CLK1074_WINDOW_VAL << CLK1074_CSR_WINDOW_OFFSET) | CLK1074_CSR_WINDOW_WE;
         UTL_SYSTEMDIAG::WriteRegister(CLK1074_CSR, slotCnt, 1, wrDat);

         //Start counting clocks in specified window.
         UTL_SYSTEMDIAG::WriteRegister(CLK1074_CSR, slotCnt, 1, CLK1074_CSR_CNT_EN);
         TIME.QueueDelay("WINDOW DELAY", 1e-3);
         TIME.Wait("WINDOW DELAY");

         expDat = CLK1074_WINDOW_EXP;
         rdDat = (UTL_SYSTEMDIAG::ReadRegister(CLK1074_CSR, slotCnt, 1) & CLK1074_CSR_CNT_RB) >> CLK1074_CSR_CNT_RB_OFFSET;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, expDat, expDat - 10, expDat + 10,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, 
                                    "Checking number of count in CLK1074 window", 0);

      } // if (TestSlot(slotCnt))
   } // slot loop

}  //SDU_Ref_Clock_Test::DCVTaskExecute


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void SDU_Ref_Clock_Test::TaskCleanup(bool /*is_reset*/)
{
}


void SDU_Ref_Clock_Test::UpdateCharParams()
{
}

