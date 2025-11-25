// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: Padps1ChkThermometer.cpp
// Description: Padps1ChkThermometer DCV source file
//

#include "Padps1ChkThermometer.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]

//#define C_DRIVER_API extern "C"  //from /vobs/idrivers/config/xseries_config/GOemTester.h
#include "Sba/Dtt.h"


#include "dev/UTLSysSupport.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

using namespace DCV;
using namespace std;

#define DEBUG_PRINT 0

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkThermometer::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkThermometer::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkThermometer::Execute(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Execute")
   if (TaskSetupPass == false) return(DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   GenericDlog::useRegistry(PADPS1_ck_Registry);
   GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   double expTemp(0.0), tempLoLim(0.0), tempHiLim(0.0);
   if (!DiagSupportLib::GetTaskLimits("TemperatureLimits", expTemp, tempLoLim, tempHiLim, 0.0, 0.0, 0.0))
   {
       if (DEBUG_PRINT)
	   printf(">>>>>TemperatureLimits NOT found<<<<<!\n");
   }
   else
   {
       if (DEBUG_PRINT)
	   printf("expTemp = %f, tempLoLim = %f, tempHiLim =%f\n", expTemp, tempLoLim, tempHiLim);
   }

   utl_IPinMLIter piter;
   int slotNum, prevSlot(-1);
   for (piter = iPins.Begin() ; !piter.End() ; piter++)
   {
       slotNum = (*piter).GetBoardSlot();
       if (slotNum != prevSlot)
       {
	   double readTemp = isSim ? 12.34 : SbaReadTemperature(slotNum, 1,  0x0001);
	   DCV::GenericDlog::DLog(0,
				  slotNum, 0,
				  readTemp, expTemp, tempLoLim, tempHiLim,
				  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE,   //INT HEX16,
				  "PADPS1 Temperature", 0);

	   prevSlot = slotNum;
       }
   }
/*
 
bool TestThermometer (UINT slot)
{
    char comment[512];
    BOOL passFlag = TRUE;
    double temp; 

    tester->DLogTestTitle("hcovi_ck: Temperature");
    hcovi->InitDtt (slot);
    temp = hcovi->ReadTemperature (slot); 
    sprintf(comment, "Test Temperature");
    passFlag &= tester->DLog (HCOVICHK_AUTONUM, "HcOvi Temperature", temp, 10.0, 70.0, U_deg_C, comment, slot, 0);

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
void Padps1ChkThermometer::TaskCleanup(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Cleanup")

   DCV_TRACE_END("Cleanup")
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkThermometer::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}






