/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Analog Bus Relay Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::

bool Test_AnalogBusRelay ( UINT slot)
{
	// =========================================================================
	// This test will verify the operation of the analog bus relays using 
	// channel 1 of the HCOVI board under test. 
	// ========================================================================= 
    double measure;
    int m_time = 3;
	int channel;
	BOOL passFlag = TRUE;
	UINT sbaSlot = SbaSlotForCageSlot(slot);
	
    tester->DLogTestTitle("hcovi_ck: Analog Bus Relay");

	sba->BoardInit(sbaSlot);
	hcovi->BoardInit( slot);
	WaitmSec (10);

		//Check Analog 1 Relay
		channel = HCOVI_CHAN1;

		hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //K8
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_CLOSE); //K14
		hcovi->SetCurrent(slot, channel,5e-6, 4.0, -1.0, HCOVI_RANGE_50UA); //set current on HCOVI Channel 1 for 50ua at 1V	
		WaitmSec(5);

		hcovi->ConnectAnalog(slot,channel, HCOVI_LOCAL, HCOVI_GATE_SWITCH); //close Analog 1 relay
		hcovi->GateOn( slot, channel);  
		WaitmSec (m_time);
        hcovi->MeasureVoltage (slot, channel, &measure, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM), "Analog 1 Relay Close", measure, -0.1, 0.1, U_V, NULL, slot, channel);
		hcovi->GateOff( slot, channel);  

		//	as of SPR 128324 this no longer works - remote hiz connects force and sense now (vm open)
		//	whereas previously it connected sense and vm (force open)
		//
#define   AFTER_SPR128234
#ifndef   AFTER_SPR128234
		hcovi->ConnectAnalog(slot,channel, HCOVI_REMOTE_HIZ, HCOVI_GATE_SWITCH);
#else
		hcovi->Disconnect(slot,channel); //open Analog 1 relay
#endif
		hcovi->GateOn( slot, channel);  

		WaitmSec (m_time);
        hcovi->MeasureVoltage (slot, channel, &measure, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Analog 1 Relay Open", measure, 3.5, 4.5, U_V, NULL, slot, channel);

		hcovi->GateOff( slot, channel);  
		hcovi->Disconnect(slot,channel);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_OPEN);
		
		//Check Analog 2 Relay
		channel = HCOVI_CHAN1;

		hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

		hcovi->SetCurrent(slot, channel,5e-6, 6.0, -1.5, HCOVI_RANGE_50UA); //set current on HCOVI Channel 1 for 50ua at 1V	
		WaitmSec(5);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_CLOSE); //K9
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_CLOSE); //K15

		hcovi->ConnectAnalog(slot, channel, HCOVI_REMOTE, HCOVI_GATE_SWITCH);
		hcovi->GateOn( slot, channel);  
		WaitmSec (m_time);
        hcovi->MeasureVoltage (slot, channel, &measure, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Analog 2 Relay Close", measure, -0.1, 0.1, U_V, NULL, slot, channel);
		hcovi->GateOff( slot, channel);  

		hcovi->ConnectAnalog(slot, channel, HCOVI_LOCAL, HCOVI_GATE_SWITCH);
		hcovi->GateOn( slot, channel);  

		WaitmSec (m_time);
        hcovi->MeasureVoltage (slot, channel, &measure, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Analog 2 Relay Open", measure, 5.5, 6.5, U_V, NULL, slot, channel);

		hcovi->GateOff( slot, channel);  
		hcovi->Disconnect(slot, channel);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_OPEN);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_OPEN);
		
		
		//Check Analog 3 Relay
		channel = HCOVI_CHAN2;

		hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

		hcovi->SetCurrent(slot, channel,5e-6, 4.0, -1.0, HCOVI_RANGE_50UA); //set current on HCOVI Channel 2 for 50ua at 1V	
		WaitmSec(5);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE); //K10
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //K8
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_CLOSE); //K14
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA3, SBA_RELAY_CLOSE); //K12

		hcovi->ConnectAnalog(slot, channel, HCOVI_LOCAL, HCOVI_GATE_SWITCH); //close Analog 3 relay
		hcovi->GateOn( slot, channel);  
		WaitmSec (m_time);
        hcovi->MeasureVoltage (slot, channel, &measure, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM), "Analog 3 Relay Close", measure, -0.1, 0.1, U_V, NULL, slot, channel);
		hcovi->GateOff( slot, channel);  

		//	as of SPR 128324 this no longer works - remote hiz connects force and sense now (vm open)
		//	whereas previously it connected sense and vm (force open)
		//
#ifndef   AFTER_SPR128234
		hcovi->ConnectAnalog(slot, channel, HCOVI_REMOTE_HIZ, HCOVI_GATE_SWITCH);
#else
		hcovi->Disconnect(slot, channel); //open Analog 3 relay
#endif
		hcovi->GateOn( slot, channel);  

		WaitmSec (m_time);
        hcovi->MeasureVoltage (slot, channel, &measure, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Analog 3 Relay Open", measure, 3.5, 4.5, U_V, NULL, slot, channel);

		hcovi->GateOff( slot, channel);  
		hcovi->Disconnect(slot, channel);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_OPEN);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA3, SBA_RELAY_OPEN);
		
		//Check Analog 4 Relay
		channel = HCOVI_CHAN2;

		hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

		hcovi->SetCurrent(slot, channel,5e-6, 6.0, -1.5, HCOVI_RANGE_50UA); //set current on HCOVI Channel 2 for 50ua at 1V	
		WaitmSec(5);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_CLOSE); //K11
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_CLOSE); //K9
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_CLOSE); //K15
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_CLOSE); //K13

		hcovi->ConnectAnalog(slot, channel, HCOVI_REMOTE, HCOVI_GATE_SWITCH);
		hcovi->GateOn( slot, channel);  
		WaitmSec (m_time);
        hcovi->MeasureVoltage (slot, channel, &measure, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Analog 4 Relay Close", measure, -0.1, 0.1, U_V, NULL, slot, channel);
		hcovi->GateOff( slot, channel);  

		hcovi->ConnectAnalog(slot, channel, HCOVI_LOCAL, HCOVI_GATE_SWITCH);
		hcovi->GateOn( slot, channel);  

		WaitmSec (m_time);
        hcovi->MeasureVoltage (slot, channel, &measure, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Analog 4 Relay Open", measure, 5.5, 6.5, U_V, NULL, slot, channel);

		hcovi->GateOff( slot, channel);  
		hcovi->Disconnect(slot, channel);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_OPEN);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_OPEN);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_OPEN);
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_OPEN);

	hcovi->BoardInit( slot);
	sba->BoardInit(sbaSlot);

	g_passFlag &= passFlag;
	return passFlag;
}
