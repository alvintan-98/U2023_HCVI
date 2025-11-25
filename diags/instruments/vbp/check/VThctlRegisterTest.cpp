//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2016 by LTXC,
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
//* Module: VThctlRegisterTest.cpp
//*
//* Purpose: Register test for VTHCTL instrument.
//*
//* History:
//*          03/08/2016 - Created.
//*
//* NOTES:
//*    This is a pretty brain-dead test as written - it only tests writing 1s to all
//*    bits in each register and then reading them back.  After readback all bits are
//*    reset to 0s.
//*
//*************************************************************************************

#include "VThctlRegisterTest.h"
#include "system/diag/SYSTEMDiag.h"
#include "TestIDRegistry.h"			// for localRegistry[]

using namespace DCV;
using namespace UTL; // For Unison data types

void ThRegTestTask::DCVTaskExecute()
{
   const int    AUTO_INCREMENT     = 100;
   int          test_id;
   StringS      name;

   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle("Register Test");

   int regCnt = 0;
   int thctl_slot = 0;
   int bucket = 0;
   unsigned int wrVal, rdVal, expDat;
   char dlogMsg[128];

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int thctl_slot = 0; thctl_slot < MAX_PHX_SLOTS; thctl_slot++)
	{
        StringS name;

		if (!TestSlot(thctl_slot)) continue;

      name = UTL_SYSTEMDIAG::GetInstrumentNameForSlot(thctl_slot);
      if ((name != "PHX_VTREF") && (name != "PHX_VBP"))
      {
          continue;
      }

      regCnt = 0;
      test_id = 0;

      while (strcmp(PHX_VTAP_REGTEST[regCnt].regName, "LAST_REG") != 0)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;


         if ((name == "PHX_VTREF") && (PHX_VTAP_REGTEST[regCnt].segNum<2)){ // VTREF only supports Seg2
           regCnt++;
           continue;
         }

         if ((name == "PHX_VBP") && (PHX_VTAP_REGTEST[regCnt].segNum==2)){ // VTHCTL only supports Seg1 and seg0
           regCnt++;
           continue;
         }

        if (PHX_VTAP_REGTEST[regCnt].wrMask != 0)
         {
            //Write 1s to all bits
            wrVal =  PHX_VTAP_REGTEST[regCnt].wrMask |  PHX_VTAP_REGTEST[regCnt].weMask;

            UTL_SYSTEMDIAG::WriteRegister(PHX_VTAP_REGTEST[regCnt].regNum, thctl_slot, PHX_VTAP_REGTEST[regCnt].segNum, wrVal);

            expDat = PHX_VTAP_REGTEST[regCnt].wrMask;
            sprintf(dlogMsg, "Testing %s (segment %d)", PHX_VTAP_REGTEST[regCnt].regName, PHX_VTAP_REGTEST[regCnt].segNum);

            rdVal = UTL_SYSTEMDIAG::ReadRegister(PHX_VTAP_REGTEST[regCnt].regNum, thctl_slot, PHX_VTAP_REGTEST[regCnt].segNum, expDat) & PHX_VTAP_REGTEST[regCnt].wrMask;

            m_dlog->DLog(test_id, thctl_slot, 0, rdVal, expDat, expDat, expDat, DLOG_SCALE_NONE,
                                DLOG_UNIT_HEX32, dlogMsg, 0);
            test_id += AUTO_INCREMENT;

            //Clear all bits
            UTL_SYSTEMDIAG::WriteRegister(PHX_VTAP_REGTEST[regCnt].regNum, thctl_slot, PHX_VTAP_REGTEST[regCnt].segNum, PHX_VTAP_REGTEST[regCnt].weMask);
         }  //if any bits are writeable.

         regCnt++;
      }  //Register loop
   }  //bucket loop

}
