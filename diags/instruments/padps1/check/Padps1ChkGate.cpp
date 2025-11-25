// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: Padps1ChkGate.cpp
// Description: Padps1ChkGate DCV source file
//

#include "Padps1ChkGate.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]
#include "common/PADPS1_DiagUtil.h"


#include <stdio.h> // for sprintf

#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "dev/UTLSysSupport.h"

#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "support_lib/padps1/PADps1CalData.h"


using namespace DCV;
using namespace std;

#define DEBUG_PRINT 0

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkGate::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkGate::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkGate::Execute(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Execute")
   if (TaskSetupPass == false) return(DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   LTXC::Core::HWContext &hwc( LTXC::Core::HWContext::getCurrentThreadHWContext());
   LTXC::Core::Register &reg(hwc.getRegister());
   utl_IPinMLIter iPinItr(iPins.Begin());
   int slotNum((*iPinItr).GetBoardSlot());  // Slot associated with first DPS1 pin in crate
   Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
   PADPS1::PADps1CalData &calData(PADPS1::PADps1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
   calData.useDefaults += PADPS1::PADps1CalData::DPS_FV;

   GenericDlog::useRegistry(PADPS1_ck_Registry);
   GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   double expGateOff(0.0), gateOffLoLim(0.0), gateOffHiLim(0.0);
   if (!DiagSupportLib::GetTaskLimits("GateOffLimits", expGateOff, gateOffLoLim, gateOffHiLim, 0.0, 0.0, 0.0))
   {
       if (DEBUG_PRINT)
	   printf(">>>>>GateOffLimits NOT found<<<<<!\n");
   }
   else
   {
       if (DEBUG_PRINT)
	   printf("expGateOff = %f, gateOffLoLim = %f, gateOffHiLim = %f\n", expGateOff, gateOffLoLim, gateOffHiLim);
   }

   double expGateOn(0.0), gateOnLoLim(0.0), gateOnHiLim(0.0);
   if (!DiagSupportLib::GetTaskLimits("GateOnLimits", expGateOn, gateOnLoLim, gateOnHiLim, 0.0, 0.0, 0.0))
   {
       if (DEBUG_PRINT)
	   printf(">>>>>GateOnLimits NOT found<<<<<!\n");
   }
   else
   {
       if (DEBUG_PRINT)
	   printf("expGateOn = %f, gateOnLoLim = %f, gateOnHiLim = %f\n", expGateOn, gateOnLoLim, gateOnHiLim);
   }

   const PinML testPins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
   VI.Disconnect(testPins);
   VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
   VI.Disconnect(testPins);

   VI.Gate(testPins, VI_GATE_ON);

   VI.SetClampsI(testPins, 0.100, -0.100);
   VI.ForceV(testPins, 4.0, 8.0);  //force 4V in 8V range

   VI.SetMeasureVRange(testPins, 8.0);
   VI.SetMeasureDelay (testPins, 5.04e-6);
   VI.SetMeasureSamples (testPins, 1);

   VI.ForceV(testPins, 0.0, 8.0); // avoid a current spike in gate-off
   VI.Gate(testPins, VI_GATE_OFF_HIZ);

   FloatM measV;
   utl_IPinMLIter piter;
   int chanNum;
   for (piter = iPins.Begin() ; !piter.End() ; piter++)
   {
       slotNum = (*piter).GetBoardSlot();
       chanNum = (*piter).GetTesterBusResourceItem().getInstrRelativeId()+1;
       PinM singlePin(UTL_GetPinMFromPgid((*piter).GetPgid()));

       VI.ForceV(singlePin, 4.0, 8.0);  //GATE OFF sets FORCE DAC to 0x8000  force 4V in 8V range?
       VI.SetClampsV(singlePin, 8.0, -2.0);

//       VIGateModeM gateState = VI.GetGateMode(singlePin);
       //check state here

       //hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
       PADPS1_DiagUtil::setCompensation(singlePin,
					PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					PADPS1_DiagUtil::PADPS1_COMP_TIME_50US, false);



       hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

       VI.MeasureVAverage(singlePin, measV, slotNum * 0.001);  //meas V with gate OFF

       DCV::GenericDlog::DLog(0,
			      slotNum, chanNum,
			      measV[SITE_1], expGateOff, gateOffLoLim, gateOffHiLim,
			      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,   //INT HEX16,
			      "PADPS1 MeasV Gate OFF", 3);

       VI.Gate(singlePin, VI_GATE_ON);
       VI.SetClampsV(singlePin, 8.0, -2.0);

       hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

       VI.MeasureVAverage(singlePin, measV, 4.0 + (slotNum * 0.001));  //meas V with gate ON

       DCV::GenericDlog::DLog(100,
			      slotNum, chanNum,
			      measV[SITE_1], expGateOn, gateOnLoLim, gateOnHiLim,
			      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,   //INT HEX16,
			      "PADPS1 MeasV Gate ON", 3);

       VI.ForceV(singlePin, 0.0, 8.0); // avoid a current spike in gate-off
       VI.Gate(singlePin, VI_GATE_OFF_HIZ);
   }  //pin loop

/*

// =========================================================================
// Gate ON/OFF Check
// ========================================================================= 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::


bool Test_GateOnOff( UINT slot)
{
	// =========================================================================
	// 
	// ========================================================================= 
    char comment[512];
    double measured1;
    int m_time = 3;
	int channel;
	BOOL Gate_off_state, Gate_on_state;
	BOOL passFlag = TRUE;

    tester->DLogTestTitle("hcovi_ck: Gate OnOff");

	hcovi->BoardInit( slot);
	WaitmSec (10);

		// Check inital state of Gate On/Off 
		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			sprintf(comment,"Initial Gate ON/OFF state");

			Gate_on_state = hcovi->IsGatedOn( slot, channel);
			passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM),"Gate On, IsGatedOn state", Gate_on_state, 0, 0, U_INT, comment, slot, channel); 

			Gate_off_state = hcovi->IsGatedOff( slot, channel);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Gate On, IsGatedOff state", Gate_off_state, 1, 1, U_INT, comment, slot, channel); 

		}


		// Setup a voltage and measure it with Gate Off and with Gate On 
        int numDlog = 2; // number of DLog call in above for loop, this is to keep testID allign
		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			sprintf(comment,"Force V 4V with Gate OFF state");

			hcovi->SetVoltage( slot, channel, 4.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
			//hcovi->GateOff( slot, channel);  
            WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
  	        passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM)*(numDlog + 1), "Gate Off Measure V", measured1, -0.2, 0.2, U_V, comment, slot, channel);

			Gate_on_state = hcovi->IsGatedOn( slot, channel);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Gate On, IsGatedOn state", Gate_on_state, 0, 0, U_INT, comment, slot, channel); 

			Gate_off_state = hcovi->IsGatedOff( slot, channel);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Gate On, IsGatedOff state", Gate_off_state, 1, 1, U_INT, comment, slot, channel); 

			sprintf(comment,"Force V 4V with Gate ON state");

			hcovi->GateOn( slot, channel);  
            WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
  	        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Gate On Measure V", measured1, 3.5, 4.5, U_V, comment, slot, channel);

			Gate_on_state = hcovi->IsGatedOn( slot, channel);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Gate On, IsGatedOn state", Gate_on_state, 1, 1, U_INT, comment, slot, channel); 

			Gate_off_state = hcovi->IsGatedOff( slot, channel);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Gate On, IsGatedOff state", Gate_off_state, 0, 0, U_INT, comment, slot, channel); 

			hcovi->GateOff( slot, channel);  
		}

	hcovi->BoardInit( slot);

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
void Padps1ChkGate::TaskCleanup(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Cleanup")

   DCV_TRACE_END("Cleanup")
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkGate::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}






