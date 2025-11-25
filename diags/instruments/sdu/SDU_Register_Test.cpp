//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2010 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//* Module:  SDU_Register_Test.cpp
//*
//* Purpose: Register test for SDU instrument.
//*
//* History:
//*          08/25/2010  -mpb-  Created.
//*
//* NOTES:
//*    This is a pretty brain-dead test as written - it only tests writing 1s to all
//*    bits in each register and then reading them back.  After readback all bits are
//*    reset to 0s.
//*
//*************************************************************************************

#if !defined(PIN_GROUP_ID_HXX)
#endif

#if !defined(SDU_REGISTER_H)
#include "SDU_Register.h"
#endif

#include "SDU_TestID_Registry.h"          // for SDU_ck_Registry

#if !defined(SYSTEM_DIAG_H)
#include <SYSTEMDiag.h>  //for UTL_SYSTEMDIAG access
#endif

using namespace UTL;

void SDU_Register_Test::DCVTaskExecute()
{

   m_dlog->useRegistry(SDU_ck_Registry);
   m_dlog->DLogTestTitle("SDU Register Test");

   int regCnt = 0;
   int bucket = 0;
   unsigned int wrVal, rdVal, expDat;
   char dlogMsg[128];

   const int DLOG_INCREMENT = 10;
   int testID = 0;

   //Get all pins that match the Hardware Type Attribute in Task Description
   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
   SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

   for (int slotCnt = 0; slotCnt < MAX_PHX_SLOTS; slotCnt++)
   {
      if (TestSlot(slotCnt))
      {
         regCnt = 0;
         testID = 0;  //reset testID

         while (strcmp(SDU_REGTEST[regCnt].regName, "LAST_REG") != 0)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;

            //__HACK__HACK__HACK
            //SDU doesn't have a FPGA on segment 2 and the auto-generated
            //XML file has these registers which cause the test to fail
            //when trying to read from a non-exsistent FPGA.
            if (SDU_REGTEST[regCnt].segNum == 2)
            {
               regCnt++;
               continue;
            }

            if (SDU_REGTEST[regCnt].wrMask != 0)
            {
               //Write 1s to all bits
               wrVal =  SDU_REGTEST[regCnt].wrMask |  SDU_REGTEST[regCnt].weMask;

               UTL_SYSTEMDIAG::WriteRegister(SDU_REGTEST[regCnt].regNum, slotCnt, SDU_REGTEST[regCnt].segNum, wrVal);

               expDat = SDU_REGTEST[regCnt].wrMask;
               sprintf(dlogMsg, "Testing %s (segment %d)", SDU_REGTEST[regCnt].regName, SDU_REGTEST[regCnt].segNum);

               rdVal = UTL_SYSTEMDIAG::ReadRegister(SDU_REGTEST[regCnt].regNum, slotCnt, SDU_REGTEST[regCnt].segNum) & SDU_REGTEST[regCnt].wrMask;

               m_dlog->DLog(testID,    //const int testID
                                          slotCnt,   //const int slot
                                          0,         //const int channel
                                          rdVal,     //const double value
                                          expDat,    //const double expected
                                          expDat,    //const double loLimit
                                          expDat,    //const double hiLimit
                                          DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
                                          DCV::DLOG_UNIT_HEX32,   //const DCV::DLOG_UNIT_ENUM   baseUnit
                                          dlogMsg,  //const char *comment
                                          0         //const int numDigits=6,
                  );     //const DCV::STDF_RATIO_ENUM  stdfRatio=DCV::STDF_RATIO_LINEAR

               //Clear all bits
               UTL_SYSTEMDIAG::WriteRegister(SDU_REGTEST[regCnt].regNum, slotCnt, SDU_REGTEST[regCnt].segNum, SDU_REGTEST[regCnt].weMask);
            }  //if any bits are writeable.

            testID += DLOG_INCREMENT;
            regCnt++;
         }  //Register loop
      }  //slot loop
   }

}
