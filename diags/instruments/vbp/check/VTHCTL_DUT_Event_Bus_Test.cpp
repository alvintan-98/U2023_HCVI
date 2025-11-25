//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2016 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: VTHCTL_DUT_Event_Bus_Test.cpp
// Created: Mar 10, 2016
// Description:
//             Implementation of class for SDU DUT board DUT register bus functionality test.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#include "VTHCTL_DUT_Event_Bus_Test.h"
#include "TestIDRegistry.h"
#include "system/diag/SYSTEMDiag.h"                             //for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info

//Define where the registers live to shorten the names being used
using namespace LTXC::PHX_VTAP::SEG2::VTMC;

void VTHCTL_DUT_Event_Bus_Test::InitParams()
{
}

void VTHCTL_DUT_Event_Bus_Test::TaskSetup()
{
}

void VTHCTL_DUT_Event_Bus_Test::DCVTaskExecute()
{
   const int DLOG_INCREMENT = 10;
   int testID = 0;

   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle("DUT Board Event Bus Test");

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

         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, EVNTO_CSR_DIAG_EN | EVNTO_CSR_DIAG_EN_WE);
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, ALL_OE);  //enable both outputs
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, 0 | ALL_DIAG_WE);  //Set both outputs to 0
         expDat = 0;
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 2, expDat);
         rdDat &= EVNTI_CSR_RB_BOTH;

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

         //Test EVENT 0 line = 1
         expDat = EVNTI_CSR_RB0;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, EVNTO_CSR_DIAG0 | ALL_DIAG_WE);  //Write 1 to EVENT 0
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 2, expDat);
         rdDat &= EVNTI_CSR_RB0;
         sprintf(dlogMsg, "Expect 0x%X after write EVENT = 1", expDat);

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    dlogMsg, 0 );

        //Test EVENT 0 line = 0, EVENT 1 line = 1
         expDat = EVNTI_CSR_RB1;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, EVNTO_CSR_DIAG1 | ALL_DIAG_WE);  //Write 1 to EVENT 1
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 2, expDat);
         rdDat &= EVNTI_CSR_RB1;
         sprintf(dlogMsg, "Expect 0x%X after write EVENT 0 = 0", expDat);

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, 0, 0, 0,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    dlogMsg, 0 );


         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, ALL_OE);  //Enable both outputs
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, EVNTO_CSR_DIAG_EN_WE);  //Disable diag mode

      } // if (TestSlot(slotCnt))
   } // slot loop

}  //SDU_DUT_Event_DUT_Bus_Test::DCVTaskExecute


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void VTHCTL_DUT_Event_Bus_Test::TaskCleanup(bool /*is_reset*/)
{
}


void VTHCTL_DUT_Event_Bus_Test::UpdateCharParams()
{
}

