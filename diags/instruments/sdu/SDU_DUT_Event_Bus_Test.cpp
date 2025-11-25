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
// Module: SDU_DUT_Event_Bus_Test.cpp
// Created: June 17, 2010
// Description:
//             Implementation of class for SDU DUT board DUT register bus functionality test.
//
// History:
//            2010/17/08  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SDU_DUT_Event_Bus.h"
#include<Unison.h>
#include "SDU_TestID_Registry.h"          // for SDU_ck_Registry
#include "system/diag/SYSTEMDiag.h"                             //for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/SDU.h"                  //for SDU XDB info

//Define where the registers live to shorten the names being used
using namespace LTXC::SDU::SEG1::SDU;

void SDU_DUT_Event_Bus_Test::InitParams()
{
}

void SDU_DUT_Event_Bus_Test::TaskSetup()
{
}

void SDU_DUT_Event_Bus_Test::DCVTaskExecute()
{
   const int DLOG_INCREMENT = 10;
   int testID = 0;

   m_dlog->useRegistry(SDU_ck_Registry);
   m_dlog->DLogTestTitle("SDU DUT Board Event Bus Test");

   //Get all pins that match the Hardware Type Attribute in Task Description
   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
   SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

   const int WRITE_REG = EVNTO_CSR;

   const unsigned int ALL_OE   = EVNTO_CSR_OE0 | EVNTO_CSR_OE0_WE | EVNTO_CSR_OE1 | EVNTO_CSR_OE1_WE;

   const unsigned int ALL_DIAG_WE = EVNTO_CSR_DIAG0_WE | EVNTO_CSR_DIAG1_WE;

   const int READ_REG = EVNTI_CSR;

   const unsigned int EVNTI_CSR_RB_BOTH = EVNTI_CSR_RB1 | EVNTI_CSR_RB0;

   unsigned int rdDat = 0;
   unsigned int expDat = 0;
   char dlogMsg[128];

   double Disable_Delay = 50e-6;
   const char *Delay_Name ="Disable_Delay";

   for (int slotCnt = 0; slotCnt < MAX_PHX_SLOTS; slotCnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (TestSlot(slotCnt))
      {
         testID = 0;

         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, EVNTO_CSR_DIAG_EN | EVNTO_CSR_DIAG_EN_WE);
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, ALL_OE);  //enable both outputs
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, 0 | ALL_DIAG_WE);  //Set both outputs to 0
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1);
         rdDat &= EVNTI_CSR_RB_BOTH;

         expDat = 0;
         m_dlog->DLog(testID,      //const int testID
                                    slotCnt,   //const int slot
                                    0,       //const int channel
                                    rdDat,   //const double value
                                    expDat,  //const double expected
                                    expDat,  //const double loLimit
                                    expDat,  //const double hiLimit
                                    DCV::DLOG_SCALE_NONE,  //const DCV::DLOG_SCALE_ENUM  displayScaling
                                    DCV::DLOG_UNIT_HEX32,   //const DCV::DLOG_UNIT_ENUM   baseUnit
                                    "Expect 0 after all register bits reset",  //const char *comment
                                    0     //const int numDigits=6,
            );     //const DCV::STDF_RATIO_ENUM  stdfRatio=DCV::STDF_RATIO_LINEAR

         //Test both lines with 1s
         expDat = EVNTI_CSR_RB_BOTH;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, EVNTO_CSR_DIAG0 | EVNTO_CSR_DIAG1 | ALL_DIAG_WE);  //Write 1 to both outputs
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1);
         rdDat &= EVNTI_CSR_RB_BOTH;
         sprintf(dlogMsg, "Expect 0x%X after write both events = 1", expDat);

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    dlogMsg, 0 );

         //Test EVENT 0 line = 1, EVENT 1 line = 0
         expDat = EVNTI_CSR_RB0;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, EVNTO_CSR_DIAG0 | ALL_DIAG_WE);  //Write 1 to EVENT 0
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1);
         rdDat &= EVNTI_CSR_RB0;
         sprintf(dlogMsg, "Expect 0x%X after write EVENT 0 = 1, EVENT 1 = 0", expDat);

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    dlogMsg, 0 );

         //Test EVENT 0 line = 0, EVENT 1 line = 1
         expDat = EVNTI_CSR_RB1;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, EVNTO_CSR_DIAG1 | ALL_DIAG_WE);  //Write 1 to EVENT 1
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1);
         rdDat &= EVNTI_CSR_RB1;
         sprintf(dlogMsg, "Expect 0x%X after write EVENT 0 = 0, EVENT 1 = 1", expDat);

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    dlogMsg, 0 );

         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, EVNTO_CSR_DIAG0 | EVNTO_CSR_DIAG1 | ALL_DIAG_WE);  //Write 1 to both outputs

         //Test Ouput Enable of EVENT 1
         expDat = EVNTI_CSR_RB0;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, EVNTO_CSR_OE1_WE);  //Disable event 1 output

         //SPR 138764 - Add delay between output disable and readback
         TIME.QueueDelay(Delay_Name, Disable_Delay);
         TIME.Wait(Delay_Name);

         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1);
         rdDat &= EVNTI_CSR_RB_BOTH;
         sprintf(dlogMsg, "Expect 0x%X after write both events = 1 and diable event 1 output", expDat);

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, EVNTI_CSR_RB0, EVNTI_CSR_RB0, EVNTI_CSR_RB0,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    dlogMsg, 0 );

         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, ALL_OE);  //Enable both outputs

         //Test Ouput Enable of EVENT 0
         expDat = EVNTI_CSR_RB1;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, EVNTO_CSR_OE0_WE);  //Disable event 0 output

         //SPR 138764 - Add delay between output disable and readback
         TIME.QueueDelay(Delay_Name, Disable_Delay);
         TIME.Wait(Delay_Name);

         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1);
         sprintf(dlogMsg, "Expect 0x%X after write both events = 1 and diable event 0 output", expDat);
         rdDat &= EVNTI_CSR_RB_BOTH;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    dlogMsg, 0 );

         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, ALL_OE);  //Enable both outputs
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, EVNTO_CSR_DIAG_EN_WE);  //Disable diag mode

      } // if (TestSlot(slotCnt))
   } // slot loop

}  //SDU_DUT_Event_DUT_Bus_Test::DCVTaskExecute


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void SDU_DUT_Event_Bus_Test::TaskCleanup(bool /*is_reset*/)
{
}


void SDU_DUT_Event_Bus_Test::UpdateCharParams()
{
}

