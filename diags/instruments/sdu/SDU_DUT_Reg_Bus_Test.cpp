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
// Module: SDU_DUT_Reg_Bus_Test.cpp
// Created: June 17, 2010
// Description:
//             Implementation of class for SDU DUT board DUT register bus functionality test.
//
// History:
//            2010/17/08  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SDU_DUT_Reg_Bus.h"
#include<Unison.h>
#include "SDU_TestID_Registry.h"          // for SDU_ck_Registry
#include "system/diag/SYSTEMDiag.h"                             //for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/SDU.h"                  //for SDU XDB info
#include "UDSDiagSupport.h"             //for DiagSupportLib (secDly)

//Define where the registers live to shorten the names being used
using namespace LTXC::SDU::SEG1::SDU;


void SDU_DUT_Reg_Bus_Test::InitParams()
{
}

void SDU_DUT_Reg_Bus_Test::TaskSetup()
{
}

void SDU_DUT_Reg_Bus_Test::DCVTaskExecute()
{
   m_dlog->useRegistry(SDU_ck_Registry);
   m_dlog->DLogTestTitle("SDU DUT Board Register Bus Test");

   //Get all pins that match the Hardware Type Attribute in Task Description
   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
   SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

   const IntS WRITE_REG = LB_RBUS_RB;
   const IntS READ_REG = LB_RBUS_RB;
   
   const double Reg_DlyVal = 500e-6;

   const int32 RBUS_ALL_RB_MASK = LB_RBUS_RB_RD | LB_RBUS_RB_WR | LB_RBUS_RB_ADDR | LB_RBUS_RB_DATA;

   unsigned int rdDat = 0;
   unsigned int wrDat = 0;
   char dlogMsg[128];

   const int DLOG_INCREMENT = 10;
   int testID = 0;

   for (int slotCnt = 0; slotCnt < MAX_PHX_SLOTS; slotCnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (TestSlot(slotCnt))
      {
         testID = 0;

         wrDat = 0;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, wrDat | LB_RBUS_RB_DIAG_EN);  //Write 0 to all bits
         DiagSupportLib::secDly(slotCnt, Reg_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & RBUS_ALL_RB_MASK;
         //dlog here - expected = 0x0
         m_dlog->DLog(testID,    //const int testID
                                    slotCnt,   //const int slot
                                    0,       //const int channel
                                    rdDat,   //const double value
                                    wrDat,    //const double expected
                                    wrDat,    //const double loLimit
                                    wrDat,    //const double hiLimit
                                    DCV::DLOG_SCALE_NONE,  //const DCV::DLOG_SCALE_ENUM  displayScaling
                                    DCV::DLOG_UNIT_HEX32,   //const DCV::DLOG_UNIT_ENUM   baseUnit
                                    "Expect 0 after all Register bits reset",  //const char *comment
                                    0     //const int numDigits=6,
            );     //const DCV::STDF_RATIO_ENUM  stdfRatio=DCV::STDF_RATIO_LINEAR

         //Test all lines with all 1s
         wrDat = 0x3FFFF;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, wrDat | LB_RBUS_RB_DIAG_EN);  //Write 1 to all bits
         DiagSupportLib::secDly(slotCnt, Reg_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & RBUS_ALL_RB_MASK;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, wrDat, wrDat, wrDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    "Expect 0x7FFFF on data lines after write", 0 );

         //Test all lines with 0xAA
         wrDat = 0x2AAAA;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, wrDat |  LB_RBUS_RB_DIAG_EN);  //Write AA pattern
         DiagSupportLib::secDly(slotCnt, Reg_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & RBUS_ALL_RB_MASK;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, wrDat, wrDat, wrDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    "Expect 0x2AAAA on data lines after write", 0 );

         //Test all lines with 0x55
         wrDat = 0x15555;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, wrDat | LB_RBUS_RB_DIAG_EN);  //Write walking 1 to all bits
         DiagSupportLib::secDly(slotCnt, Reg_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & RBUS_ALL_RB_MASK;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0, rdDat, wrDat, wrDat, wrDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                    "Expect 0x55555 on data lines after write", 0 );

         //Walking 1 test
         for (int cnt = 0; cnt < 18; cnt++)
         {
            wrDat = 1 << cnt;

            UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, wrDat | LB_RBUS_RB_DIAG_EN);  //Write walking 1 to all bits
            DiagSupportLib::secDly(slotCnt, Reg_DlyVal);
            rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & RBUS_ALL_RB_MASK;
            sprintf(dlogMsg, "Expect 0x%X after write", wrDat);

            testID += DLOG_INCREMENT;
            m_dlog->DLog(testID, slotCnt, 0, rdDat, wrDat, wrDat, wrDat,
                                       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                       dlogMsg, 0 );
         }

         //Walking 0 test
         wrDat = 0x7FFFF;
         for (int cnt = 0; cnt < 18; cnt++)
         {
            wrDat = 0x3FFFF - (1 << cnt);

            UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, wrDat | LB_RBUS_RB_DIAG_EN);  //Write walking 1 to all bits
            DiagSupportLib::secDly(slotCnt, Reg_DlyVal);
            rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & RBUS_ALL_RB_MASK;
            sprintf(dlogMsg, "Expect 0x%X after write", wrDat);
            testID += DLOG_INCREMENT;
            m_dlog->DLog(testID, slotCnt, 0, rdDat, wrDat, wrDat, wrDat,
                                       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                                       dlogMsg, 0 );
         }

         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, 0 | LB_RBUS_RB_DIAG_EN);  //Write 0 to all bits

      } // if (TestSlot(slotCnt))
   } // slot loop

}  //SDU_DUT_Reg_DUT_Bus_Test::DCVTaskExecute


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void SDU_DUT_Reg_Bus_Test::TaskCleanup(bool /*is_reset*/)
{
}


void SDU_DUT_Reg_Bus_Test::UpdateCharParams()
{
}

