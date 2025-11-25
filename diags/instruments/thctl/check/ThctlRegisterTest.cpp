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
//* Module:  ThctlRegisterTest.cpp
//*
//* Purpose: Register test for THCTL instrument.
//*
//* History:
//*          08/06/2010  -mpb-  Created.
//*
//* NOTES:
//*    This is a pretty brain-dead test as written - it only tests writing 1s to all
//*    bits in each register and then reading them back.  After readback all bits are
//*    reset to 0s.
//*
//*************************************************************************************

#include "ThctlRegisterTest.h"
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
        LTXC::Core::Resource thcRsrc("_PHX_THCTL");

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int thctl_slot = 0; thctl_slot < MAX_PHX_SLOTS; thctl_slot++)
	{
		if (!TestSlot(thctl_slot)) continue;
                if (!thcRsrc.constructMask(false)[thctl_slot]) continue;

      regCnt = 0;
      test_id = 0;

      while (strcmp(THCTL_REGTEST[regCnt].regName, "LAST_REG") != 0)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         //__HACK__HACK__HACK
         //The  EVSW doesn't have the 'Do Not Test' registers defined yet
         //so we need to skip them for the time being.
         if (THCTL_REGTEST[regCnt].segNum == 1)
         {
            regCnt++;
            continue;
         }

         if (THCTL_REGTEST[regCnt].wrMask != 0)
         {
            //Write 1s to all bits
            wrVal =  THCTL_REGTEST[regCnt].wrMask |  THCTL_REGTEST[regCnt].weMask;

            UTL_SYSTEMDIAG::WriteRegister(THCTL_REGTEST[regCnt].regNum, thctl_slot, THCTL_REGTEST[regCnt].segNum, wrVal);

            expDat = THCTL_REGTEST[regCnt].wrMask;
            sprintf(dlogMsg, "Testing %s (segment %d)", THCTL_REGTEST[regCnt].regName, THCTL_REGTEST[regCnt].segNum);

            rdVal = UTL_SYSTEMDIAG::ReadRegister(THCTL_REGTEST[regCnt].regNum, thctl_slot, THCTL_REGTEST[regCnt].segNum) & THCTL_REGTEST[regCnt].wrMask;

            m_dlog->DLog(test_id, thctl_slot, 0, rdVal, expDat, expDat, expDat, DLOG_SCALE_NONE,
                                DLOG_UNIT_HEX32, dlogMsg, 0);
            test_id += AUTO_INCREMENT;

            //Clear all bits
            UTL_SYSTEMDIAG::WriteRegister(THCTL_REGTEST[regCnt].regNum, thctl_slot, THCTL_REGTEST[regCnt].segNum, THCTL_REGTEST[regCnt].weMask);
         }  //if any bits are writeable.

         regCnt++;
      }  //Register loop
   }  //bucket loop

}
