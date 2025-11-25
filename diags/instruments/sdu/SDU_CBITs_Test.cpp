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
// Module: SDU_CBITs_Test.cpp
// Created: June 15, 2010
// Description:
//             Implementation of class for SDU CBIT functionality test.
//
// History:
//            2010/06/15  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SDU_CBITs.h"
#include<Unison.h>
#include "SDU_TestID_Registry.h"          // for SDU_ck_Registry
#include "system/diag/SYSTEMDiag.h"                             //for UTL_SYSTEMDIAG
#include "XDB/Phoenix/derived/registers/SDU.h"                  //for SDU XDB info

//Define where the registers live to shorten the names being used
using namespace LTXC::SDU::SEG1::SDU;

//Get_CBIT_Status
//Returns the status of all SDU cbits for a given slot.
void SDU_CBITs_Test::Get_CBIT_Status(int slotNum,
                            unsigned int &cbitVal1,
                            unsigned int &cbitVal2,
                            unsigned int &cbitVal3,
                            unsigned int &cbitVal4 )
{
   cbitVal1 = UTL_SYSTEMDIAG::ReadRegister(CBIT000_IN, slotNum, 1);  //CBITS   1 -  32

   if (tr_sp->reset_flag != EVs_RUN_MODE) return;

   cbitVal2 = UTL_SYSTEMDIAG::ReadRegister(CBIT032_IN, slotNum, 1);  //CBITS  33 -  64

   if (tr_sp->reset_flag != EVs_RUN_MODE) return;

   cbitVal3 = UTL_SYSTEMDIAG::ReadRegister(CBIT064_IN, slotNum, 1);  //CBITS  64 -  96

   if (tr_sp->reset_flag != EVs_RUN_MODE) return;

   cbitVal4 = UTL_SYSTEMDIAG::ReadRegister(CBIT096_IN, slotNum, 1);  //CBITS  97 - 128

}

void SDU_CBITs_Test::WrCbit(int slotNum, int regNum, unsigned int wrVal)
{
   switch (regNum)
   {
      case 0: UTL_SYSTEMDIAG::WriteRegister(CBIT000_OUT, slotNum, 1, wrVal);  break;
      case 1: UTL_SYSTEMDIAG::WriteRegister(CBIT016_OUT, slotNum, 1, wrVal);  break;
      case 2: UTL_SYSTEMDIAG::WriteRegister(CBIT032_OUT, slotNum, 1, wrVal);  break;
      case 3: UTL_SYSTEMDIAG::WriteRegister(CBIT048_OUT, slotNum, 1, wrVal);  break;
      case 4: UTL_SYSTEMDIAG::WriteRegister(CBIT064_OUT, slotNum, 1, wrVal);  break;
      case 5: UTL_SYSTEMDIAG::WriteRegister(CBIT080_OUT, slotNum, 1, wrVal);  break;
      case 6: UTL_SYSTEMDIAG::WriteRegister(CBIT096_OUT, slotNum, 1, wrVal);  break;
      case 7: UTL_SYSTEMDIAG::WriteRegister(CBIT112_OUT, slotNum, 1, wrVal);  break;
   }
}

void SDU_CBITs_Test::InitParams()
{
}

void SDU_CBITs_Test::TaskSetup()
{
}

//extern DMDTesterApi *tester;

void SDU_CBITs_Test::DCVTaskExecute()
{
   m_dlog->useRegistry(SDU_ck_Registry);
   m_dlog->DLogTestTitle("SDU CBITs Test");

   std::string dlogComment;

   //Get all pins that match the Hardware Type Attribute in Task Description
   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

   SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

   for (int sltCnt = 0; sltCnt < MAX_PHX_SLOTS; sltCnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (TestSlot(sltCnt))
      {
         for (int regCnt = 0; regCnt < 8; regCnt++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;

            WrCbit(sltCnt, regCnt, 0xFFFF0000);  //reset all CBITs in this register
         }
      } // if (TestSlot(slotCnt))
   } // slot loop

//NOTE: As of 2010/07/21 in UOP the UTL_CBIT::Open command causes a crash when running
//      in a DMD simulator.
//   for (utl_IPinMLIter taskConfiguredPinsIter = taskConfiguredIPinML.Begin(); !taskConfiguredPinsIter.End(); taskConfiguredPinsIter++)
//   {
//      //Reset all CBITs
//      const StringS pinName = EV_Pgid((*taskConfiguredPinsIter).GetPgid()).GetName();
//      PinM tempPin(pinName);
//      UTL_CBIT::Open(tempPin);
//   }

   unsigned int cbitData1, cbitData2, cbitData3, cbitData4;
   unsigned int expData1 = 0xFFFFFFFF;  //CBIT reads back '1' unless enabled (Open collector)
   unsigned int expData2 = 0xFFFFFFFF;
   unsigned int expData3 = 0xFFFFFFFF;
   unsigned int expData4 = 0xFFFFFFFF;

   const StringS CBIT_DlyName = "CBIT_Dly";
   double CBIT_DlyVal = 100e-6;
   int curSlot = -1;
   unsigned int testID = 0;

   for (utl_IPinMLIter taskConfiguredPinsIter = taskConfiguredIPinML.Begin(); !taskConfiguredPinsIter.End(); taskConfiguredPinsIter++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      const StringS pinName = EV_Pgid((*taskConfiguredPinsIter).GetPgid()).GetName();

      int nameCnt = 0;
      int slotNum = -1;
      int cbitNum;
      int cbitCalc;  //value to use in calculations.

      PinM tempPin(pinName);

      //Get actual CBIT number and determine slot number
      std::string pinNameStr(static_cast <const char *> (pinName));
      std::size_t pos = pinNameStr.find("_CBIT_");  //for SlotX_CBIT_xxx
      int strLen = pinNameStr.length();
      if (pos != std::string::npos)
      {
         int start = pos + 6;
         std::string pNumStr = pinNameStr.substr(start, strLen - start);
         cbitNum = atoi(pNumStr.c_str());

         cbitCalc = cbitNum - 1;  //value to use in calculations.

         slotNum = (*taskConfiguredPinsIter).GetBoardSlot();
     }

      //If a valid slot then check the status of all CBITs for
      //for the correct readback value.
      if (slotNum > -1)
      {
         if (slotNum != curSlot)
         {
            testID = 0;  //Reset testID
            curSlot = slotNum;
         }
         else
            testID++;

         //Which of the 8 CBIT register are we writing to?
         int wrReg = (cbitCalc & 0x7F) >> 4;

         //Calculate writes value based on cbitNum
         int resetVal  = (1 << ((cbitCalc & 0xF) + 16));   //value to reset CBIT
         int setVal = resetVal  | (1 << (cbitCalc & 0xF));  //value to set CBIT

         WrCbit(slotNum, wrReg, setVal);  //Write CBIT ON

         TIME.QueueDelay(CBIT_DlyName, CBIT_DlyVal);
         TIME.Wait(CBIT_DlyName);

         expData1 = 0xFFFFFFFF;  //CBIT reads back '1' unless enabled (Open collector)
         expData2 = 0xFFFFFFFF;
         expData3 = 0xFFFFFFFF;
         expData4 = 0xFFFFFFFF;

         Get_CBIT_Status(slotNum, cbitData1, cbitData2, cbitData3, cbitData4);  //Read status of all CBITs

         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         //Calculate which register will hold the bit to check
         //and the expected readback value based on cbitNum
         int rdReg = (cbitCalc & 0x60) >> 5;  //div 32
         unsigned int whichBit = 1 << (cbitCalc & 0x1F);

         //Set the the appropriate bit in the correct expData
         switch (rdReg)
         {
            case 0: expData1 -= whichBit; break;
            case 1: expData2 -= whichBit; break;
            case 2: expData3 -= whichBit; break;
            case 3: expData4 -= whichBit; break;
         }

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

         dlogComment = "Testing " + pinName + " - Reading CBIT0032_IN";
         m_dlog->DLog(++testID, slotNum, rdReg,
                      cbitData2, expData2, expData2, expData2,
                      DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                      dlogComment.c_str());

         dlogComment = "Testing " + pinName + " - Reading CBIT0064_IN"; 
         m_dlog->DLog(++testID, slotNum, rdReg,
                      cbitData3, expData3, expData3, expData3,
                      DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                      dlogComment.c_str());

         dlogComment = "Testing " + pinName + " - Reading CBIT0096_IN"; 
         m_dlog->DLog(++testID, slotNum, rdReg,
                      cbitData4, expData4, expData4, expData4,
                      DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                      dlogComment.c_str());

         WrCbit(slotNum, wrReg, resetVal);  //Write CBIT OFF
      }  //if valid slot
   }  //pin loop

}  //SDU_CBITs_Test::DCVTaskExecute


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void SDU_CBITs_Test::TaskCleanup(bool /*is_reset*/)
{
}


void SDU_CBITs_Test::UpdateCharParams()
{
}

