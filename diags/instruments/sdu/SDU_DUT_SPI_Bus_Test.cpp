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
// Module: SDU_DUT_SPI_Bus_Test.cpp
// Created: June 17, 2010
// Description:
//             Implementation of class for SDU DUT board SPI bus functionality test.
//
// History:
//            2010/17/08  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SDU_DUT_SPI_Bus.h"
#include<Unison.h>
#include "SDU_TestID_Registry.h"          // for SDU_ck_Registry
#include "system/diag/SYSTEMDiag.h"                             //for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/SDU.h"                  //for SDU XDB info
#include "UDSDiagSupport.h"  //for DiagSupportLib

//Define where the registers live to shorten the names being used
using namespace LTXC::SDU::SEG1::SDU;

namespace
{
    const double SPI_DlyVal = 100e-6;
};

void SDU_DUT_SPI_Bus_Test::InitParams()
{
}

void SDU_DUT_SPI_Bus_Test::TaskSetup()
{
}

//extern DMDTesterApi *tester;

void SDU_DUT_SPI_Bus_Test::DCVTaskExecute()
{
   const int WRITE_REG = SPI_DIAG;
   const int READ_REG = SPI_DIAG;

   const int ALL_RB_BITS = SPI_DIAG_MISO_RB | SPI_DIAG_MOSI_RB | SPI_DIAG_CSN_RB | SPI_DIAG_SCLK_RB;
   const int ALL_BITS_WE = SPI_DIAG_FRC_MISO_WE | SPI_DIAG_FRC_MOSI_WE | SPI_DIAG_FRC_CSN_WE | SPI_DIAG_FRC_SCLK_WE;

   unsigned int rdDat = 0;
   unsigned int expDat = 0;

   m_dlog->useRegistry(SDU_ck_Registry);
   m_dlog->DLogTestTitle("SDU DUT Board SPI Bus Test");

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
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, SPI_DIAG_FRC_DIAG_EN_WE | SPI_DIAG_FRC_DIAG_EN);

         //Clear out all force bits
         expDat = 0;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, ALL_BITS_WE);
	 DiagSupportLib::secDly(slotCnt, SPI_DlyVal);

         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & ALL_RB_BITS;
         //dlog here - expected = 0x0
         m_dlog->DLog(testID,      //const int testID
                                    slotCnt,   //const int slot
                                    0,       //const int channel
                                    rdDat,   //const double value
                                    expDat,  //const double expected
                                    expDat,  //const double loLimit
                                    expDat,  //const double hiLimit
                                    DCV::DLOG_SCALE_NONE,  //const DCV::DLOG_SCALE_ENUM  displayScaling
                                    DCV::DLOG_UNIT_HEX32,   //const DCV::DLOG_UNIT_ENUM   baseUnit
                                    "Expect 0 after all SPI bus bits reset",  //const char *comment
                                    0     //const int numDigits=6,
            );     //const DCV::STDF_RATIO_ENUM  stdfRatio=DCV::STDF_RATIO_LINEAR


         expDat = SPI_DIAG_MISO_RB;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, SPI_DIAG_FRC_MISO | SPI_DIAG_FRC_MISO_WE);
	 DiagSupportLib::secDly(slotCnt, SPI_DlyVal);

         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & ALL_RB_BITS;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect SPI bus MISO bit to be high",  0);
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, SPI_DIAG_FRC_MISO_WE);

         //SPR 143311 - Add delay after setting MISO bit low to allow time
         //for the charge to bleed off.  This bit has a unique circuit where
         //the output buffer input line instead of connecting straight to the 
         //FPGA goes through a diode and has a 100k pull-down to ground, hence
         //the long time constant.  The calculated RC was 2uS so I gave it 20uS
         //just to be safe.
         TIME.QueueDelay("MISO_DELAY", 20e-6);
         TIME.Wait("MISO_DELAY");

         expDat = SPI_DIAG_MOSI_RB;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, SPI_DIAG_FRC_MOSI | SPI_DIAG_FRC_MOSI_WE);
	 DiagSupportLib::secDly(slotCnt, SPI_DlyVal);

         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & ALL_RB_BITS;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect SPI bus MOSI bit to be high",  0);
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, SPI_DIAG_FRC_MOSI_WE);

         expDat = SPI_DIAG_CSN_RB;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, SPI_DIAG_FRC_CSN | SPI_DIAG_FRC_CSN_WE);
	 DiagSupportLib::secDly(slotCnt, SPI_DlyVal);

         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & ALL_RB_BITS;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect SPI bus CSN bit to be high",  0);
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, SPI_DIAG_FRC_CSN_WE);

         expDat = SPI_DIAG_SCLK_RB;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, SPI_DIAG_FRC_SCLK | SPI_DIAG_FRC_SCLK_WE);
	 DiagSupportLib::secDly(slotCnt, SPI_DlyVal);

         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 1) & ALL_RB_BITS;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect SPI bus SCLK bit to be high",  0);
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, SPI_DIAG_FRC_SCLK_WE);

         //Reset all bits to 0
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, ALL_BITS_WE);

         //Disable diagnostic mode
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 1, SPI_DIAG_FRC_DIAG_EN_WE);

      } // if (TestSlot(slotCnt))

   } // slot loop

}  //SDU_DUT_SPI_Bus_Test::DCVTaskExecute


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void SDU_DUT_SPI_Bus_Test::TaskCleanup(bool /*is_reset*/)
{
}


void SDU_DUT_SPI_Bus_Test::UpdateCharParams()
{
}
