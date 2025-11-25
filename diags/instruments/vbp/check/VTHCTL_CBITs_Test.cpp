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
// Module: VTHCTL_CBITs_Test.cpp
// Created: Mar 10 , 2016
// Description:
//             Implementation of class for VTHCTL CBIT functionality test.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#include "VTHCTL_CBITs_Test.h"
#include "TestIDRegistry.h"
#include "system/diag/SYSTEMDiag.h"                             //for UTL_SYSTEMDIAG
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info

//Define where the registers live to shorten the names being used
using namespace LTXC::PHX_VTAP::SEG2::VTMC;

//Get_CBIT_Status
//Returns the status of all SDU cbits for a given slot.
void VTHCTL_CBITs_Test::Get_CBIT_Status(int slotNum,
                            unsigned int &cbitVal,
                            unsigned int &expect  )
{
  cbitVal = UTL_SYSTEMDIAG::ReadRegister(CBIT000_IN, slotNum, 2, expect);  //CBITS   1 -  32

}

void VTHCTL_CBITs_Test::WrCbit(int slotNum, int regNum, unsigned int wrVal)
{
   switch (regNum)
   {
      case 0: UTL_SYSTEMDIAG::WriteRegister(CBIT000_OUT, slotNum, 2, wrVal);  break;
      case 1: UTL_SYSTEMDIAG::WriteRegister(CBIT016_OUT, slotNum, 2, wrVal);  break;
   }
}

void VTHCTL_CBITs_Test::InitParams()
{
}

void VTHCTL_CBITs_Test::TaskSetup()
{
}

//extern DMDTesterApi *tester;

void VTHCTL_CBITs_Test::DCVTaskExecute()
{
   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle("CBITs Test");

   std::string dlogComment;

   //Get all pins that match the Hardware Type Attribute in Task Description
   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

   SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

   for (int sltCnt = 0; sltCnt < MAX_PHX_SLOTS; sltCnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (TestSlot(sltCnt))
      {
         for (int regCnt = 0; regCnt < 2; regCnt++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;

            WrCbit(sltCnt, regCnt, 0xFFFF0000);  //reset all CBITs in this register
         }
      } // if (TestSlot(slotCnt))
   } // slot loop


   unsigned int cbitData1;
   unsigned int expData1 = 0xFFFFFFFF;  //CBIT reads back '1' unless enabled (Open collector)

   const StringS CBIT_DlyName = "CBIT_Dly";
   double CBIT_DlyVal = 100e-6;
   int curSlot = -1;
   unsigned int testID = 0;

   for (utl_IPinMLIter taskConfiguredPinsIter = taskConfiguredIPinML.Begin(); !taskConfiguredPinsIter.End(); taskConfiguredPinsIter++)
   {
     //iterate on the cbits.
     for (int cbitNum=0; cbitNum<32; cbitNum++)
       {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      const StringS pinName = EV_Pgid((*taskConfiguredPinsIter).GetPgid()).GetName();

      int nameCnt = 0;
      int slotNum = -1;
          //int cbitNum;
      int cbitCalc;  //value to use in calculations.

          cbitCalc = cbitNum;  //value to use in calculations.

         slotNum = (*taskConfiguredPinsIter).GetBoardSlot();
          if (slotNum != curSlot)
         {
            testID = 0;  //Reset testID
            curSlot = slotNum;
         }
         else
            testID++;

         //Which of the 2 CBIT register are we writing to?
         int wrReg = (cbitCalc & 0x7F) >> 4;

         //Calculate writes value based on cbitNum
         int resetVal  = (1 << ((cbitCalc & 0xF) + 16));   //value to reset CBIT
         int setVal = resetVal  | (1 << (cbitCalc & 0xF));  //value to set CBIT

         WrCbit(slotNum, wrReg, setVal);  //Write CBIT ON

         TIME.QueueDelay(CBIT_DlyName, CBIT_DlyVal);
         TIME.Wait(CBIT_DlyName);

         expData1 = 0xFFFFFFFF;  //CBIT reads back '1' unless enabled (Open collector)
 
         //Calculate which register will hold the bit to check
         //and the expected readback value based on cbitNum
         int rdReg = (cbitCalc & 0x60) >> 5;  //div 32
         unsigned int whichBit = 1 << (cbitCalc & 0x1F);

         //Set the the appropriate bit in the correct expData
          expData1 -= whichBit; 

         Get_CBIT_Status(slotNum, cbitData1, expData1);  //Read status of all CBITs
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         //datalog results of all 4 cbitDataX value here
         dlogComment = "Testing " + pinName + " - Reading CBIT0000_IN";
         m_dlog->DLog(testID,      //const int testID
                      slotNum,     //const int slot
                      rdReg,       //const int channel
                      cbitData1,   //const double value
                      expData1,    //const double expected
                      expData1,    //const double loLimit
                      expData1,    //const double hiLimit
                      DCV::DLOG_SCALE_NONE,  //const DCV::DLOG_SCALE_ENUM  displayScaling
                      DCV::DLOG_UNIT_HEX32,   //const DCV::DLOG_UNIT_ENUM   baseUnit
                      dlogComment.c_str(),  //const char *comment
                      0     //const int numDigits=6,
            );     //const DCV::STDF_RATIO_ENUM  stdfRatio=DCV::STDF_RATIO_LINEAR

         WrCbit(slotNum, wrReg, resetVal);  //Write CBIT OFF
           }  // for (int cbitNum=0; cbitNum<32; cbitNum++)
   }  //pin loop

}  //SDU_CBITs_Test::DCVTaskExecute


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void VTHCTL_CBITs_Test::TaskCleanup(bool /*is_reset*/)
{
}


void VTHCTL_CBITs_Test::UpdateCharParams()
{
}

