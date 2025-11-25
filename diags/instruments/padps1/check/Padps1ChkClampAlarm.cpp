// Copyright (C) Xcerrae Corporation 2016-2017
//               All Rights Reserved
//
// File: Padps1ChkClampAlarm.cpp
// Description: Padps1ChkClampAlarm DCV source file
//

#include "Padps1ChkClampAlarm.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]

#include "common/PADPS1_DiagUtil.h"
#include "support_lib/padps1/PADps1CalData.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "utl_PinML.h"							// utl_IPinMLIter

#include "Sba/Sba.h"             // 
#include "InitTester.h"          // For GetIDriverPointer()

#include "UnisonDiagnosticDrivers.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"


//using namespace UTL;
using namespace DCV;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

namespace
{
    const int DEBUG_PRINT(0);
    const int DEBUG_PRINT_2(0);
    const int DEBUG_PRINT_3(0);
    const int noAlarm(0);
    const int alarmP(1);
    const int alarmN(2);

    void clearClampAlarms(int slotNum)
    {
	UTL_SYSTEMDIAG::WriteRegister(BOARD_CSR, slotNum, 1, BOARD_CSR_ALARM_CLEAR | BOARD_CSR_ALARM_EN);
    }

    int readClampAlarms(int slotNum, int chanNum)
    {
	unsigned rawAlarm = UTL_SYSTEMDIAG::ReadRegister(ALARM, slotNum, 1);
	int shiftVal = (chanNum - 1) * 2;
	int alarmVal = (rawAlarm & (3 << shiftVal)) >> shiftVal;
	if (DEBUG_PRINT)
	{ printf("readClampAlarms : ALARM = 0x%X\n", rawAlarm); }

	return alarmVal;
    }

};

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkClampAlarm::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkClampAlarm::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkClampAlarm::Execute(const utl_IPinML& ipins)
{
    GenericDlog::useRegistry(PADPS1_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    LTXC::Core::HWContext &hwc( LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    bool const isSim(Core::TesterBusIf().isSimMode());
    std::string dlogMsg("");
    int slotNum, chanNum;
    int alarmState(0);
    const PinML testPins(UTL_GetPinMLFromPgid(ipins.GetPgid()));

    VI.Disconnect(testPins);
    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(testPins);

    VI.SetMeasureVRange(testPins, 16.0);
    VI.SetMeasureDelay (testPins, 5.04e-6);
    VI.SetMeasureSamples (testPins, 1);

    StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    int sbaSlotPrev(-1);
    UINT sbaSlot(-1);

    //===========================================================
    // Test +/- Voltage clamp Alarm in FI mode 
    //===========================================================
    for (utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter)
    {
	slotNum = (*ipinIter).GetBoardSlot();
	chanNum = (*ipinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
	const PinM dpsPin(UTL_GetPinMFromPgid((*ipinIter).GetPgid()));

	//===========================================================
	//Test positive voltage clamp alarm set by forcing a positive
	//current into an open
	//===========================================================
	VI.Force(dpsPin, VI_FORCE_I, 100e-6, 500e-6, 4.0, -1.0);

	PADPS1_DiagUtil::setCompensation(dpsPin,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					 PADPS1_DiagUtil::PADPS1_COMP_TIME_9US, false);

	VI.Gate(dpsPin, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	clearClampAlarms(slotNum);
 	alarmState = isSim ? alarmP : readClampAlarms(slotNum, chanNum);
	GenericDlog::DLog(100, slotNum, chanNum,
			  alarmState, alarmP, alarmP, alarmP,
			  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
			  "Positive VClamp alarm SET", 0);

	if (DEBUG_PRINT_2)
	{
	    FloatM measV;
	    VI.MeasureVAverage(dpsPin, measV, 0.123);
	     printf("measured %gV\n", (double)measV[SITE_1]);
	}

	VI.Gate(dpsPin, VI_GATE_OFF_HIZ);

	//===========================================================
	//Test positive voltage clamp alarm clear
	//===========================================================
	VI.Force(dpsPin, VI_FORCE_V, 0.0, 16.0, 500e-6, -500e-6);

	VI.Gate(dpsPin, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	clearClampAlarms(slotNum);
 	alarmState = isSim ? noAlarm : readClampAlarms(slotNum, chanNum);
	GenericDlog::DLog(200, slotNum, chanNum,
			  alarmState, noAlarm, noAlarm, noAlarm,
			  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
			  "Positive VClamp alarm CLEAR", 0);

	VI.Gate(dpsPin, VI_GATE_OFF_HIZ);

	//===========================================================
	//Test negative voltage clamp alarm set by forcing a negative
	//current into an open
	//===========================================================
	VI.Force(dpsPin, VI_FORCE_I, -100e-6, 500e-6, 4.0, -1.0);

	VI.Gate(dpsPin, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	clearClampAlarms(slotNum);
 	alarmState = isSim ? alarmN : readClampAlarms(slotNum, chanNum);
	GenericDlog::DLog(300, slotNum, chanNum,
			  alarmState, alarmN, alarmN, alarmN,
			  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
			  "Negative VClamp alarm SET", 0);

	VI.Gate(dpsPin, VI_GATE_OFF_HIZ);

	//===========================================================
	//Test negative voltage clamp alarm clear
	//===========================================================
	VI.Force(dpsPin, VI_FORCE_V, 0.0, 16.0, 500e-6, -500e-6);

	VI.Gate(dpsPin, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	clearClampAlarms(slotNum);
 	alarmState = isSim ? noAlarm : readClampAlarms(slotNum, chanNum);
	GenericDlog::DLog(400, slotNum, chanNum,
			  alarmState, noAlarm, noAlarm, noAlarm,
			  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
			  "Negative VClamp alarm clear", 0);

	VI.Gate(dpsPin, VI_GATE_OFF_HIZ);
    }  //Pin loop clamp Alarm in FI mode 

    //====================================================================================================
    //====================================================================================================
    //====================================================================================================

    //===========================================================
    // Test +/- Current clamp Alarm in FV mode 
    //===========================================================

    sbaSlot = -1;
    sbaSlotPrev = -1;

    for (utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter)
    {
	slotNum = (*ipinIter).GetBoardSlot();
	chanNum = (*ipinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
	const PinM dpsPin(UTL_GetPinMFromPgid((*ipinIter).GetPgid()));

 	sbaSlot = SbaSlotForCageSlot(slotNum);
	if (sbaSlot != sbaSlotPrev) // only do this once per SSBA slot (once per cage)
	{
	    if (sbaSlotPrev != -1)
	    {
		// disconnect previous cage
		sba->SetCalBusRelay(sbaSlotPrev, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K4
		sba->SetCalBusRelay(sbaSlotPrev, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K10
		sba->SetCalBusRelay(sbaSlotPrev, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K8
		sba->SetCalBusRelay(sbaSlotPrev, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN); //SSBA relay K14
	    }

	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K4
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K10
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K8
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE); //SSBA relay K14
	}

	//connect the channel to GND via the CAL bus. 
	UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 1 << (chanNum - 1));
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	//===========================================================
	//Test positive current clamp alarm set
	//===========================================================
	VI.Force(dpsPin, VI_FORCE_V, 0.5, 8.0, 500e-6, -500e-6);

	VI.Gate(dpsPin, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	if (DEBUG_PRINT_3)
	{
	    printf("CA_RELAY = 0x%x\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(CA_RELAY, slotNum, 1));
	    FloatM measI;
	    VI.MeasureIAverage(dpsPin, measI, 0.123);
	    printf("measured %gA\n", (double)measI[SITE_1]);
	    printf("ALARM before clear = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(ALARM, slotNum, 1));
	}

	clearClampAlarms(slotNum);
 	alarmState = isSim ? alarmP : readClampAlarms(slotNum, chanNum);
	GenericDlog::DLog(1000, slotNum, chanNum,
			  alarmState, alarmP, alarmP, alarmP,
			  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
			  "Positive IClamp alarm SET", 0);

	VI.Gate(dpsPin, VI_GATE_OFF_HIZ);

	//===========================================================
	//Test positive current clamp alarm clear
	//===========================================================
	VI.Force(dpsPin, VI_FORCE_I, 0e-3, 50e-6, 16.0, -2.0);

	VI.Gate(dpsPin, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	clearClampAlarms(slotNum);
 	alarmState = isSim ? noAlarm : readClampAlarms(slotNum, chanNum);
	GenericDlog::DLog(1100, slotNum, chanNum,
			  alarmState, noAlarm, noAlarm, noAlarm,
			  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
			  "Positive IClamp alarm CLEAR", 0);

	VI.Gate(dpsPin, VI_GATE_OFF_HIZ);

	//===========================================================
	//Test negative current clamp alarm set
	//===========================================================
	VI.Force(dpsPin, VI_FORCE_V, -0.5, 16.0, 500e-6, -500e-6);

	VI.Gate(dpsPin, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	clearClampAlarms(slotNum);
 	alarmState = isSim ? alarmN : readClampAlarms(slotNum, chanNum);
	GenericDlog::DLog(1200, slotNum, chanNum,
			  alarmState, alarmN, alarmN, alarmN,
			  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
			  "Negative IClamp alarm SET", 0);

	VI.Gate(dpsPin, VI_GATE_OFF_HIZ);

	//===========================================================
	//Test negative current clamp alarm clear
	//===========================================================
	VI.Force(dpsPin, VI_FORCE_I, 0e-3, 50e-6, 16.0, -2.0);

	VI.Gate(dpsPin, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	clearClampAlarms(slotNum);
 	alarmState = isSim ? noAlarm : readClampAlarms(slotNum, chanNum);
	GenericDlog::DLog(1300, slotNum, chanNum,
			  alarmState, noAlarm, noAlarm, noAlarm,
			  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
			  "Negative IClamp alarm CLEAR", 0);

	VI.Gate(dpsPin, VI_GATE_OFF_HIZ);
	UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	sbaSlotPrev = sbaSlot;
    }  //Pin loop clamp Alarm in FV mode 

    return(DIAGSTATUS_PASS);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkClampAlarm::TaskCleanup(const utl_IPinML& iPins)
{
    int pgid = iPins.GetPgid();
    int slotNum(-1);
    StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    int sbaSlot(-1);
    int sbaSlotPrev(-1);
    PinML dpsPins(UTL_GetPinMLFromPgid(pgid));
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

    for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
    {
	slotNum = slotItr.getSlotId();
	UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);

 	sbaSlot = SbaSlotForCageSlot(slotNum);
	if (sbaSlot !=sbaSlotPrev) // only do this once per SSBA slot (once per cage)
	{   
	    // disconnect the channel from GND and the CAL bus. 
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K4
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K10
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K8
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN); //SSBA relay K14
	}
	sbaSlotPrev = sbaSlot;
    }
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkClampAlarm::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}
