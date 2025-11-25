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
// Module: VTHCTL_DUT_I2C_Bus_Test.cpp
// Created: Mar 10, 2016
// Description:
//             Implementation of class for VTHCTL DUT board I2C bus functionality test.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#include "VTHCTL_DUT_I2C_Bus_Test.h"
#include "TestIDRegistry.h"
#include "system/diag/SYSTEMDiag.h"                             //for UTL_SYSTEMDIAG access
//#include "XDB/Phoenix/derived/registers/SDU.h"                  //for SDU XDB info
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info
#include "UDSDiagSupport.h"  //for DiagSupportLib

//Define where the registers live to shorten the names being used
//using namespace LTXC::SDU::SEG1::SDU;
using namespace LTXC::PHX_VTAP::SEG2::VTMC;

namespace
{
    const double I2C_DlyVal = 100e-6;
};

void VTHCTL_DUT_I2C_Bus_Test::InitParams()
{
}

void VTHCTL_DUT_I2C_Bus_Test::TaskSetup()
{
}

//This is the 'user' I2C bus
void VTHCTL_DUT_I2C_Bus_Test::DCVTaskExecute()
{
   const int WRITE_REG = I2C_DIAG;
   const int READ_REG = I2C_DIAG;

   const int ALL_RB_BITS = I2C_DIAG_UFD_RB | I2C_DIAG_UFC_RB | I2C_DIAG_IFD_RB | I2C_DIAG_IFC_RB;
   const int ALL_BIT_WE  = I2C_DIAG_UFD_WE | I2C_DIAG_UFC_WE | I2C_DIAG_IFD_WE | I2C_DIAG_IFC_WE;

   unsigned int rdDat = 0;
   unsigned int expDat = 0;

   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle("DUT Board I2C Bus Test");

   const int DLOG_INCREMENT = 10;
   int testID = 0;

   //Get all pins that match the Hardware Type Attribute in Task Description
   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
   SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

   for (int slotCnt = 0; slotCnt < MAX_PHX_SLOTS; slotCnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (TestSlot(slotCnt))
      {
         testID = 0;

         //Enable diagnostic mode
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, I2C_DIAG_EN | I2C_DIAG_EN_WE);

         //Clear all DATA and CLOCK bits
         expDat = 0;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, 0 | ALL_BIT_WE);
         DiagSupportLib::secDly(slotCnt, I2C_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 2, expDat) & ALL_RB_BITS;
         m_dlog->DLog(testID,      //const int testID
                                    slotCnt,   //const int slot
                                    0,       //const int channel
                                    rdDat,   //const double value
                                    expDat,    //const double expected
                                    expDat,    //const double loLimit
                                    expDat,    //const double hiLimit
                                    DCV::DLOG_SCALE_NONE,  //const DCV::DLOG_SCALE_ENUM  displayScaling
                                    DCV::DLOG_UNIT_HEX32,   //const DCV::DLOG_UNIT_ENUM   baseUnit
                                    "Expect 0 after all I2C bus bits reset",  //const char *comment
                                    0     //const int numDigits=6,
            );     //const DCV::STDF_RATIO_ENUM  stdfRatio=DCV::STDF_RATIO_LINEAR

         //
         //Test DUT I2C EEPROM  bus
         //
         //Set 'EEPROM' DATA bit
         expDat = I2C_DIAG_IFD_RB;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, I2C_DIAG_IFD | I2C_DIAG_IFD_WE);
         DiagSupportLib::secDly(slotCnt, I2C_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 2, expDat) & ALL_RB_BITS;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect I2C EEPROM bus data bit to be high",  0);

         //Reset 'EEPROM' DATA bit
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, I2C_DIAG_IFD_WE);

         //Set 'EEPROM' CLOCK bit
         expDat = I2C_DIAG_IFC_RB;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, I2C_DIAG_IFC | I2C_DIAG_IFC_WE);
         DiagSupportLib::secDly(slotCnt, I2C_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 2, expDat) & ALL_RB_BITS;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect I2C EEPROM bus clock bit to be high",  0);

         //Reset 'EEPROM' CLOCK bit
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, I2C_DIAG_IFC_WE);

      } // if (TestSlot(slotCnt))
   } // slot loop

// =============================================================

   m_dlog->DLogTestTitle("DUT Board I2C EEPROM Bus Test");

   for (int slotCnt = 0; slotCnt < MAX_PHX_SLOTS; slotCnt++)
   {
      if (TestSlot(slotCnt))
      {
         testID = 0;

         //
         //Test DUT I2C User bus
         //
         //Set 'user' DATA bit
         expDat = I2C_DIAG_UFD_RB;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, I2C_DIAG_UFD | I2C_DIAG_UFD_WE);
         DiagSupportLib::secDly(slotCnt, I2C_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 2, expDat) & ALL_RB_BITS;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect I2C user bus data bit to be high",  0);

         //Reset 'user' DATA bit
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, I2C_DIAG_UFD_WE);

         //Set 'user' CLOCK bit
         expDat = I2C_DIAG_UFC_RB;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, I2C_DIAG_UFC | I2C_DIAG_UFC_WE);
         DiagSupportLib::secDly(slotCnt, I2C_DlyVal);
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 2, expDat) & ALL_RB_BITS;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect I2C user bus clock bit to be high",  0);

         //Reset 'user' CLOCK bit
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, I2C_DIAG_UFC_WE);

         //Disable diagnostic mode
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, I2C_DIAG_EN_WE);

      } // if (TestSlot(slotCnt))
   } // slot loop

}  //VTHCTL_DUT_I2C_Bus_Test::DCVTaskExecute


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void VTHCTL_DUT_I2C_Bus_Test::TaskCleanup(bool /*is_reset*/)
{
}


void VTHCTL_DUT_I2C_Bus_Test::UpdateCharParams()
{
}
