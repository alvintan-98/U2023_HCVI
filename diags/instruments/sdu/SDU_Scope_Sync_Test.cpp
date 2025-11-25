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
// Module: SDU_I2C_Bus_Test.cpp
// Created: June 17, 2010
// Description:
//             Implementation of class for SDU scope sync functionality test.
//
// History:
//            2010/17/08  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SDU_Scope_Sync.h"
#include<Unison.h>
#include "SDU_TestID_Registry.h"          // for SDU_ck_Registry
#include "system/diag/SYSTEMDiag.h"                             //for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/SDU.h"                  //for SDU XDB info
#include "UDSDiagSupport.h"  //for DiagSupportLib

//Define where the registers live to shorten the names being used
using namespace LTXC::SDU::SEG1::SDU;

namespace
{
  const double Scope_DlyVal = 10e-6; // 10 micro second delay for settling time
};

void SDU_Scope_Sync_Test::InitParams()
{
}

void SDU_Scope_Sync_Test::TaskSetup()
{
}

void SDU_Scope_Sync_Test::DCVTaskExecute()
{
   m_dlog->useRegistry(SDU_ck_Registry);
   m_dlog->DLogTestTitle("SDU Scope Sync Test");

   const int DLOG_INCREMENT = 10;
   int testID = 0;

   //Get all pins that match the Hardware Type Attribute in Task Description
   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
   SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

   const int WRITE_REG = STP;
   const int READ_REG = STP;

   //NOTE: ask James to make separate in bit charts
   const int32 STP_RB1 = 0x2000;
   const int32 STP_RB0 = 0x1000;
   const int32 ALL_RB_MASK = STP_RB0 | STP_RB1;

   const int32 STP_SEL1_SET_LEVEL_0 = 0x0;
   const int32 STP_SEL1_SET_LEVEL_1 = 1 << STP_SEL1_OFFSET;  //0x40

   const int32 STP_SEL0_SET_LEVEL_0 = 0x0;
   const int32 STP_SEL0_SET_LEVEL_1 = 1 << STP_SEL0_OFFSET;  //0x1;

   unsigned int rdDat = 0;
   unsigned int wrDat = 0;
   char dlogMsg[128];

   for (int slotCnt = 0; slotCnt < MAX_PHX_SLOTS; slotCnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (TestSlot(slotCnt))
      {
         testID = 0;

         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, STP_SEL0_WE | STP_SEL1_WE);  //Write 0 to all bits
         DiagSupportLib::secDly(slotCnt, Scope_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & ALL_RB_MASK;
         m_dlog->DLog(0,      //const int testID
                                    slotCnt,   //const int slot
                                    0,       //const int channel
                                    rdDat,   //const double value
                                    0,    //const double expected
                                    0,    //const double loLimit
                                    0,    //const double hiLimit
                                    DCV::DLOG_SCALE_NONE,  //const DCV::DLOG_SCALE_ENUM  displayScaling
                                    DCV::DLOG_UNIT_HEX32,   //const DCV::DLOG_UNIT_ENUM   baseUnit
                                    "Expect 0 after both scope sync bits reset",  //const char *comment
                                    0     //const int numDigits=6,
            );     //const DCV::STDF_RATIO_ENUM  stdfRatio=DCV::STDF_RATIO_LINEAR

         //Test all lines with all 1s
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, STP_SEL0_SET_LEVEL_1 | STP_SEL0_WE | STP_SEL1_SET_LEVEL_1 | STP_SEL1_WE);  //Write 1 to all bits
         DiagSupportLib::secDly(slotCnt, Scope_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & ALL_RB_MASK;
         sprintf(dlogMsg, "Expect 0x%X with both scope sync set to 1", ALL_RB_MASK);

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, ALL_RB_MASK, ALL_RB_MASK, ALL_RB_MASK,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    dlogMsg, 0 );

         //Test scope sync 0 = 0, scope sync 1 = 1
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, STP_SEL0_SET_LEVEL_0 | STP_SEL0_WE | STP_SEL1_SET_LEVEL_1 | STP_SEL1_WE);
         DiagSupportLib::secDly(slotCnt, Scope_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & ALL_RB_MASK;
         sprintf(dlogMsg, "Expect 0x%X with scope sync 0 = 0 and scope sync 1 = 1", STP_RB1);

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, STP_RB1, STP_RB1, STP_RB1,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    dlogMsg, 0 );

         //Test scope sync 0 = 1, scope sync 1 = 0
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, STP_SEL0_SET_LEVEL_1 | STP_SEL0_WE | STP_SEL1_SET_LEVEL_0 | STP_SEL1_WE);
         DiagSupportLib::secDly(slotCnt, Scope_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & ALL_RB_MASK;
         sprintf(dlogMsg, "Expect 0x%X with scope sync 0 = 1 and scope sync 1 = 0", STP_RB0);

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, STP_RB0, STP_RB0, STP_RB0,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    dlogMsg, 0 );

         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, STP_SEL0_WE | STP_SEL1_WE);  //Write 0 to all bits
         DiagSupportLib::secDly(slotCnt, Scope_DlyVal);

      } // if (TestSlot(slotCnt))
   } // slot loop

}  //SDU_Scope_Sync_Test::DCVTaskExecute


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void SDU_Scope_Sync_Test::TaskCleanup(bool /*is_reset*/)
{
}


void SDU_Scope_Sync_Test::UpdateCharParams()
{
}

