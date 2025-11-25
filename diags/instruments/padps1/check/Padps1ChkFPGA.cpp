// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: Padps1ChkFPGA.cpp
// Description: Padps1ChkFPGA DCV source file
//

#include "Padps1ChkFPGA.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]

#include "SYSTEMDiag.h"

#include "dev/UTLSysSupport.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

using namespace DCV;
using namespace std;

#define DEBUG_PRINT 0

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkFPGA::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkFPGA::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkFPGA::Execute(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Execute")
   if (TaskSetupPass == false) return(DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   GenericDlog::useRegistry(PADPS1_ck_Registry);
   GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   int expRev(0), revLoLim(0), revHiLim(0);
   if (!DiagSupportLib::GetTaskLimits("FPGARevLimits", expRev, revLoLim, revHiLim, 0, 0, 0))
   {
       if (DEBUG_PRINT)
	   printf(">>>>>FPGARevLimits NOT found<<<<<!\n");
   }
   else
   {
       if (DEBUG_PRINT)
	   printf("expRev = %d, revLoLim= %d, revHiLim = %d\n", expRev, revLoLim, revHiLim);
   }

   utl_IPinMLIter piter;
   int slotNum, prevSlot(-1);
   for (piter = iPins.Begin() ; !piter.End() ; piter++)
   {
       slotNum = (*piter).GetBoardSlot();
       if (slotNum != prevSlot)
       {
	   //                                             reg        slot   seg    sim
	   int regData = UTL_SYSTEMDIAG::ReadRegister(1/*IDENT*/,  slotNum,      1,    0);
	   int revNum = isSim ? 123 : regData >> 8;
	   DCV::GenericDlog::DLog(0,
				  slotNum, 0,
				  revNum, expRev, revLoLim, revHiLim,
				  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
				  "PADPS1 FPGA Revision", 0);
	   prevSlot = slotNum;
       }
   }
/*
 
bool TestFPGA (UINT slot)
{
    char comment[512];
    BOOL passFlag = TRUE;
    int minRev = 21, maxRev = 99;

    tester->DLogTestTitle("hcovi_ck: FPGA");
    STEPREG fpgaRev = hcovi->ReadInterfaceFpgaRev (slot);
    sprintf(comment, "Test FPGA");
    passFlag &= tester->DLog (HCOVICHK_AUTONUM, "HcOvi FPGA", fpgaRev, minRev, maxRev, U_INT, comment, slot, 0);

    g_passFlag &= passFlag;
    return passFlag;
} 
 
*/
    // Trace
    DCV_TRACE_VAR("TaskPassed", TaskPassed);
    DCV_TRACE_END("Execute")

    return( TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL );
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkFPGA::TaskCleanup(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Cleanup")

   DCV_TRACE_END("Cleanup")
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkFPGA::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}






