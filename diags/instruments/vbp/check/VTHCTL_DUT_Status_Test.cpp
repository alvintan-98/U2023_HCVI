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
// Module: VTHCTL_DUT_Status_Test.cpp
// Created: Mar 10, 2016
// Description:
//             Implementation of class for SDUVTHCTL DUT board DC bus functionality test.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#include "VTHCTL_DUT_StatusTest.h"
#include "TestIDRegistry.h"
#include "system/diag/SYSTEMDiag.h"                             //for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info

//Define where the registers live to shorten the names being used
using namespace LTXC::PHX_VTAP::SEG2::VTMC;

void VTHCTL_DUT_Status_Test::InitParams()
{
//   printf("VTHCTL_DUT_Status_Test::InitParams\n");
}

void VTHCTL_DUT_Status_Test::TaskSetup()
{
//   printf("VTHCTL_DUT_Status_Test::TaskSetup\n");
}

void VTHCTL_DUT_Status_Test::DCVTaskExecute()
{
   const int WRITE_REG = LB_CSR;
   const int READ_REG = LB_CSR;
   const int READ_MASK = LB_CSR_HVAUTHZD_RB | LB_CSR_BP_LB_PRESENT_RB | LB_CSR_LB_PRESENT;

   unsigned int wrVal = 0;
   unsigned int rdDat = 0;
   unsigned int expDat = 0;

   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle("DUT Board Status Signal Test");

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

         int THCTL_SLOT = (slotCnt < 32) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT;

         //Enable diag mode
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, LB_CSR_DIAG_MODE | LB_CSR_DIAG_MODE_WE);

         //Enable HVAUTH output buffer, enable LBPRSNT output buffer
         //Write HVAUTH, DUT_SITE_ON, and LB_PRESENT to low.
         wrVal = LB_CSR_HVAUTHZD_OE | LB_CSR_HVAUTHZD_WE | LB_CSR_BP_LB_PRESENT_OVR_WE | LB_CSR_LB_PRESENT_OE | LB_CSR_LB_PRESENT_WE;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, wrVal);

         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 2, expDat) & READ_MASK;
         //dlog here - expected = 0x0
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
                                    "Expect 0 after all loadboard status bits reset",  //const char *comment
                                    0     //const int numDigits=6,
            );     //const DCV::STDF_RATIO_ENUM  stdfRatio=DCV::STDF_RATIO_LINEAR

         //Check for HVAUTH bit being clear at THCTL
         expDat = 0;
         rdDat = UTL_SYSTEMDIAG::ReadRegister(TH_MISC, THCTL_SLOT, 2, expDat) & TH_MISC_HV_AUTHZD;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect HV Authorize bit to be low at THCTL",  0);

         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         //Set HV Authorize bit
         wrVal = LB_CSR_HVAUTHZD_FRC | LB_CSR_HVAUTHZD_OE | LB_CSR_HVAUTHZD_WE;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, wrVal);

         //Check for HVAUTH bit on SDU
         expDat = LB_CSR_HVAUTHZD_RB;
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 2, expDat) & READ_MASK;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect HV Authorize bit to be high at SDU",  0);

         //Check for HVAUTH bit being received by THCTL
         expDat = TH_MISC_HV_AUTHZD;
         rdDat = UTL_SYSTEMDIAG::ReadRegister(TH_MISC, THCTL_SLOT, 2, expDat);
         rdDat &= expDat;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect HV Authorize bit to be high at THCTL",  0);
         //Reset HV Authorize bit and disable HVAUTH diag output
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, LB_CSR_HVAUTHZD_WE);

         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         //Check for DUT Site ON bit being clear at THCTL
         expDat = 0;
         rdDat = UTL_SYSTEMDIAG::ReadRegister(TH_MISC, THCTL_SLOT, 2, expDat) & TH_MISC_DUT_ON;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect DUT Site ON bit to be low at THCTL",  0);

         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         //Set DUT Site ON bit
         wrVal = LB_CSR_BP_LB_PRESENT_OVR | LB_CSR_BP_LB_PRESENT_OVR_WE;
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, wrVal);
         expDat = LB_CSR_BP_LB_PRESENT_RB;
         rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, slotCnt, 2, expDat) & READ_MASK;
         rdDat &= expDat;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect Backplane Loadboard Present bit to be high at SDU",  0);

         expDat = TH_MISC_DUT_ON;
         rdDat = UTL_SYSTEMDIAG::ReadRegister(TH_MISC, THCTL_SLOT, 2, expDat);
         rdDat &= expDat;

         testID += DLOG_INCREMENT;
         m_dlog->DLog(testID, slotCnt, 0,
                                    rdDat, expDat, expDat, expDat,
                                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                                    "Expect DUT Site ON bit to be high at THCTL",  0);
         //Reset DUT Site ON override and LB Present OE bits
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, LB_CSR_BP_LB_PRESENT_OVR_WE | LB_CSR_LB_PRESENT_WE);

         //Disable diag mode
         UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, slotCnt, 2, LB_CSR_DIAG_MODE_WE);

      } // if (TestSlot(slotCnt))
   } // slot loop

}  //VTHCTL_DUT_Status_Test::DCVTaskExecute


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void VTHCTL_DUT_Status_Test::TaskCleanup(bool /*is_reset*/)
{
}


void VTHCTL_DUT_Status_Test::UpdateCharParams()
{
}

