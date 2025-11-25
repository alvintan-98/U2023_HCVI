// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: Padps1ChkDiagRegisters.cpp
// Description: Padps1ChkDiagRegisters DCV source file
//

#include "Padps1ChkDiagRegisters.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]
#include "PADPS1_RegTest.h"

#include "SYSTEMDiag.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"

#include "dev/UTLSysSupport.h"

using namespace DCV;
using namespace std;

#define DEBUG_PRINT 0

namespace {
//    bool WalkingOneRegTest (int slotNum, int regAddr, bool isSimMode, unsigned mask = 0xffff)
    bool WalkingOneRegTest (int slotNum, phxRegInfo &regInfo, bool isSimMode)
    {
	char comment[512];
	bool passFlag = true;
	int regAddr(regInfo.regNum);
	unsigned mask(regInfo.wrMask);
	unsigned wdata;
	int j;
	unsigned bit_present;
	unsigned regData(0x1234);  // = UTL_SYSTEMDIAG::ReadRegister(1/*IDENT*/,  slotNum,      1,    0);

	unsigned saveData = isSimMode ? 0 : ((unsigned) UTL_SYSTEMDIAG::ReadRegister(regAddr, slotNum,      1,    0)) | regInfo.wrMask;


	sprintf (comment, "PADPS1 Register Test, Name %s, Addr 0x%x", regInfo.regName, regAddr);

	for (j = 0, wdata = 0x1; j < 16; j++, wdata = wdata<<1) // for each bit
	{
	    bit_present = wdata & mask;
	    if ( bit_present == wdata)
	    {
//		hcovi->WriteRegister (slot, addr, wdata);
//		hcovi->WriteRegister (slot, 000, 0xffff); //write bad data to bus
//		hcovi->ReadRegister (slot, addr, &rdata);
//		passFlag &= tester->DLog (0, reg_name, rdata, (wdata | exp_offset), (wdata | exp_offset), U_HEX16, comment, slot, channel);
		UTL_SYSTEMDIAG::WriteRegister(regAddr,  slotNum, 1, wdata);
		UTL_SYSTEMDIAG::WriteRegister(0,  slotNum, 1, 0xffff); //write bad data to bus
		regData = isSimMode ? wdata : (unsigned) UTL_SYSTEMDIAG::ReadRegister(regAddr, slotNum,      1,    0);
		DCV::GenericDlog::DLog(0,
				       slotNum, 0,
				       regData, wdata, wdata, wdata,
				       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16,
				       comment, 0); //"PADPS1 Register Test", 0);
	    }
	}

	UTL_SYSTEMDIAG::WriteRegister(regAddr,  slotNum, 1, saveData);

	return passFlag;
    }
};

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkDiagRegisters::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkDiagRegisters::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkDiagRegisters::Execute(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Execute")
   if (TaskSetupPass == false) return(DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   GenericDlog::useRegistry(PADPS1_ck_Registry);
   GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   utl_IPinMLIter piter;
   int slotNum, prevSlot(-1);
   for (piter = iPins.Begin() ; !piter.End() ; piter++)
   {
       slotNum = (*piter).GetBoardSlot();
       if (slotNum != prevSlot)
       {
	   int regIdx(0);
	   do
	   {
	       if (DEBUG_PRINT)
		   printf("idx %d, register %s, mask = 0x%X\n",
			  regIdx, PADPS1_REGTEST[regIdx].regName,
			  PADPS1_REGTEST[regIdx].wrMask);

	       if ((PADPS1_REGTEST[regIdx].wrMask != 0) &&
		   (PADPS1_REGTEST[regIdx].regNum != LTXC::XSeries_PADPS1::BIG::PADPS1::IDPROM))
	       { 
		   if (DEBUG_PRINT)
		       printf("Testing idx %d, register %s\n", regIdx, PADPS1_REGTEST[regIdx].regName);
		   WalkingOneRegTest (slotNum, PADPS1_REGTEST[regIdx], isSim);
	       }
	       regIdx++;
	   } while (strcmp(PADPS1_REGTEST[regIdx].regName, "LAST_REG"));

	   prevSlot = slotNum;
       }
   }

#if 0

// =========================================================================
// Diagnostic Registers
// ========================================================================= 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "HcoviChecker.h"
#include "Hcovi/HcoviIDriver.h"  //Required for W/R to registers



bool RelayEnableTest (UINT slot, const char* reg_name, WORD addr, WORD mask)
{
	char comment[512];
	BOOL passFlag = TRUE;
	STEPREG wdata, rdata;
        int channel = 0; // this is a board test

	sprintf (comment, "Addr 0x%x", addr);

	/// Test Relay Enable OFF 
	wdata = 0x0000;
	hcovi->WriteRegister (slot, addr, wdata);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0006);  // 0x9, turn off Relay Enable bit so relays do not switch
	wdata = 0xffff;
	hcovi->WriteRegister (slot, addr, wdata);
	WaitmSec (10);
	hcovi->ReadRegister (slot, addr, &rdata);
	rdata = rdata | mask;
	wdata = 0xffff | mask;
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Relay Enable Off", rdata, wdata, wdata, U_HEX16, comment, slot, channel);

	/// Test Relay Enable ON 
	wdata = 0x0000;
	hcovi->WriteRegister (slot, addr, wdata);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0007);  // 0x9, turn on Relay Enable bit
	wdata = 0xffff;
	hcovi->WriteRegister (slot, addr, wdata);
	WaitmSec (10);
	hcovi->ReadRegister (slot, addr, &rdata);
	rdata = rdata | mask;
	wdata = 0xffff | mask;
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Relay Enable On", rdata, wdata, wdata, U_HEX16, comment, slot, channel);

	wdata = 0x0000;
	hcovi->WriteRegister (slot, addr, wdata);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0000);  // 0x9, turn off Relay Enable bit
	hcovi->WriteRegister (slot, addr, wdata);
	
	g_passFlag &= passFlag;
	return passFlag;
}

bool WalkingOneRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD exp_offset)
{
	char comment[512];
	BOOL passFlag = TRUE;
	STEPREG wdata, rdata;
	int j;
	WORD bit_present;
        int channel = 0; // this is a board test

	sprintf (comment, "Addr 0x%x", addr);

	for (j = 0, wdata = 0x1; j < 16; j++, wdata = wdata<<1) // for each bit
	{
		bit_present = wdata & mask;
		if ( bit_present == wdata)
		{
			hcovi->WriteRegister (slot, addr, wdata);
			hcovi->WriteRegister (slot, 000, 0xffff); //write bad data to bus
			hcovi->ReadRegister (slot, addr, &rdata);
			passFlag &= tester->DLog (HCOVICHK_AUTONUM, reg_name, rdata, (wdata | exp_offset), (wdata | exp_offset), U_HEX16, comment, slot, channel);
		}

	}

	g_passFlag &= passFlag;
	return passFlag;
}



bool WalkingZeroRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD exp_offset)
{
	char comment[512];
	BOOL passFlag = TRUE;
	STEPREG wdata, rdata;
	int j;
	WORD bit_present;
        int channel = 0; // this is a board test

	sprintf (comment, "Addr 0x%x", addr);

	for (j = 0, wdata = 0x1; j < 16; j++, wdata = (~(wdata<<1)) & 0xffff) // for each bit
	{
		bit_present = wdata | (~mask);
		if ( bit_present == wdata)
		{
			hcovi->WriteRegister (slot, addr, wdata);
			hcovi->WriteRegister (slot, 000, 0xa0f5); //write bad data to bus
			hcovi->ReadRegister (slot, addr, &rdata);
			passFlag &= tester->DLog (HCOVICHK_AUTONUM, reg_name, rdata, (wdata | exp_offset), (wdata | exp_offset), U_HEX16, comment, slot, channel);
		}

	}

	g_passFlag &= passFlag;
	return passFlag;
}
bool InitializeRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD results)
{
	char comment[512];
	BOOL passFlag = TRUE;
	STEPREG rdata;
        int channel = 0; // this is a board test

	sprintf (comment, "Addr 0x%x, Initialize", addr); 
	hcovi->WriteRegister (slot, addr, (0xffff & mask) );

	hcovi->BoardInit (slot);
	WaitmSec (10);

	hcovi->ReadRegister (slot, addr, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, reg_name, rdata, results, results, U_HEX16, comment, slot, channel);

	g_passFlag &= passFlag;
	return passFlag;
}
bool BoardResetRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD results)
{
	char comment[512];
	BOOL passFlag = TRUE;
	STEPREG rdata;
        int channel = 0; // this is a board test

	sprintf (comment, "Addr 0x%x, Board Reset", addr); 
	hcovi->WriteRegister (slot, addr, (0xffff & mask) );

	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x8000);  // 0x9, turn on Board Reset bit
	WaitmSec (10);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0000);  // 0x9, turn off Board Reset bit
	WaitmSec (10);

	hcovi->ReadRegister (slot, addr, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, reg_name, rdata, results, results, U_HEX16, comment, slot, channel);

	g_passFlag &= passFlag;
	return passFlag;
}
bool ExtResetRegTest (UINT slot, const char* reg_name, WORD addr, WORD mask, WORD results)
{
	char comment[512];
	BOOL passFlag = TRUE;
	STEPREG rdata;
        int channel = 0; // this is a board test

	sprintf (comment, "Addr 0x%x, Board Reset Ext", addr); 
	hcovi->WriteRegister (slot, addr, (0xffff & mask) );

	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x8004);  // 0x9, turn on Ext Reset Enable bit
	WaitmSec (10);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0000);  // 0x9, turn off Ext Reset Enable bit
	WaitmSec (10);

	hcovi->ReadRegister (slot, addr, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, reg_name, rdata, results, results, U_HEX16, comment, slot, channel);

	g_passFlag &= passFlag;
	return passFlag;
}


bool TestDiagRegisters (UINT slot)
{
	char comment[512];
	char chan_strg[512];
	BOOL passFlag = TRUE;
	STEPREG wdata, rdata;
	int i;
	double voltage;
        int channel = 0; // this is a board test

        tester->DLogTestTitle("hcovi_ck: Diagnostic Registers");

	//tester->DLog (HCOVICHK_AUTONUM, "HCOVI Checker", "Diagnostic Registers Test START");

	///****************************************
	/// Reset board and check Registers values 
	///****************************************

	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x8000);  // 0x9, turn on Board Reset bit
	WaitmSec (10);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0000);  // 0x9, turn off Board Reset bit
	WaitmSec (10);

	/// Board ID Register, Address 0x000 
	sprintf (comment, "Addr 0x%x, Reset state", BOARD_ID);
	hcovi->ReadRegister (slot, BOARD_ID, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Board ID Reg", rdata, 0x03f6, 0x03f6, U_HEX16, comment, slot, channel);

	/// Inventory EEPROM Register, Address 0x001 
	sprintf (comment, "Addr 0x%x, Reset state", INVENTORY_EEPROM);
	hcovi->ReadRegister (slot, INVENTORY_EEPROM, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Inventory EEPROM Reg", rdata, rdata, rdata, U_HEX16, comment, slot, channel);

	// Interrupt & Reserved System registers, Address 0x002 - 007 
	//for (i= 2;i <=7;i++)
	//{
	//	sprintf (comment, "Addr 0x%x, Reset state", i);
	//	hcovi->ReadRegister (slot, i, &rdata);
	//	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Interrupt & Reserved System Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);
	//}

	/// StepSyncBus Control and Status Register, Address 0x008 
	sprintf (comment, "Addr 0x%x, Reset state", HCOVI_SYNCBUS_CONTROL);
	hcovi->ReadRegister (slot, HCOVI_SYNCBUS_CONTROL, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "SyncBus Control and Status Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);
	
	/// Board Control and Status Register, Address 0x009 
	sprintf (comment, "Addr 0x%x, Reset state", HCOVI_CONTROL_STATUS);
	hcovi->ReadRegister (slot, HCOVI_CONTROL_STATUS, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Board Control and Status Reg", rdata, 0x2000, 0x2000, U_HEX16, comment, slot, channel);

	/// Alarm Register, Address 0x00A 
	sprintf (comment, "Addr 0x%x, Reset state", CLAMP_ALARM_REGISTER);
	hcovi->ReadRegister (slot, CLAMP_ALARM_REGISTER, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Alarm Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);
	
	/// Delay Value Register, Address 0x00B 
	sprintf (comment, "Addr 0x%x, Reset state", AVERAGE_DELAY);
	hcovi->ReadRegister (slot, AVERAGE_DELAY, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Delay Value Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// Average Number Register, Address 0x00C 
	sprintf (comment, "Addr 0x%x, Reset state", AVERAGE_NUMBER);
	hcovi->ReadRegister (slot, AVERAGE_NUMBER, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Average Number Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// Sample Count Register, Address 0x00D 
	sprintf (comment, "Addr 0x%x, Reset state", SAMPLE_COUNT);
	hcovi->ReadRegister (slot, SAMPLE_COUNT, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Sample Count Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// Data Acquisition Register, Address 0x00E 
	sprintf (comment, "Addr 0x%x, Reset state", MUX_CONTROL_REGISTER);
	hcovi->ReadRegister (slot, MUX_CONTROL_REGISTER, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Data Acquisition Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// Temp Flag Register, Address 0x00F 
	sprintf (comment, "Addr 0x%x, Reset state", TEMPERATURE_ALARMS);
	hcovi->ReadRegister (slot, TEMPERATURE_ALARMS, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Temp Flag Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// FIFO Read Register, Address 0x020 
	sprintf (comment, "Addr 0x%x, Reset state", HV_DATAFIFO);
	hcovi->ReadRegister (slot, HV_DATAFIFO, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "FIFO Read Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// ADC Diagnostics Register, Address 0x021 
	sprintf (comment, "Addr 0x%x, Reset state", HV_ADC_DIAGNOSTICS);
	hcovi->ReadRegister (slot, HV_ADC_DIAGNOSTICS, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "ADC Diagnostics Reg", rdata, rdata, rdata, U_HEX16, comment, slot, channel);

	/// Force Relay Control Register, Address 0x048 
	sprintf (comment, "Addr 0x%x, Reset state", RELAY_FORCE);
	hcovi->ReadRegister (slot, RELAY_FORCE, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Force Relay Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// Cal Bus Relay Control Register, Address 0x049 
	sprintf (comment, "Addr 0x%x, Reset state", RELAY_CALIBRATION);
	hcovi->ReadRegister (slot, RELAY_CALIBRATION, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Cal Bus Relay Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// Analog Bus Relay Control Register, Address 0x04A 
	sprintf (comment, "Addr 0x%x, Reset state", RELAY_ANALOG);
	hcovi->ReadRegister (slot, RELAY_ANALOG, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Analog Bus Relay Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// Sense Relay Control Register, Address 0x04B 
	sprintf (comment, "Addr 0x%x, Reset state", RELAY_SENSE);
	hcovi->ReadRegister (slot, RELAY_SENSE, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Sense Relay Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// Diff Mode Register, Address 0x04C 
	sprintf (comment, "Addr 0x%x, Reset state", RELAY_DIFF);
	hcovi->ReadRegister (slot, RELAY_DIFF, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Diff Mode Reg", rdata, 0x00ff, 0x00ff, U_HEX16, comment, slot, channel);

	/// CBits Register, Address 0x04D 
	sprintf (comment, "Addr 0x%x, Reset state", RELAY_CBITS);
	hcovi->ReadRegister (slot, RELAY_CBITS, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "CBits Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// Isense to Analog Bus 1 Relay Control Register, Address 0x04E 
	sprintf (comment, "Addr 0x%x, Reset state", RELAY_ISENSE_ANALOG);
	hcovi->ReadRegister (slot, RELAY_ISENSE_ANALOG, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Isense to Analog Bus 1 Relay Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// Internal Ishare Control Register, Address 0x050 
	sprintf (comment, "Addr 0x%x, Reset state", RELAY_ISHARE_SLAVE);
	hcovi->ReadRegister (slot, RELAY_ISHARE_SLAVE, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Internal Ishare Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// External Ishare Control Register, Address 0x051 
	sprintf (comment, "Addr 0x%x, Reset state", RELAY_ISHARE_EXT);
	hcovi->ReadRegister (slot, RELAY_ISHARE_EXT, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "External Ishare Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// CPU Gate On Chan Register, Address 0x052 
	sprintf (comment, "Addr 0x%x, Reset state", CPU_GATE_ON);
	hcovi->ReadRegister (slot, CPU_GATE_ON, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "CPU Gate On Chan Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	/// Channel Control Registers, Address 0x060 - 0x067 
	for ( i = 0; i < 8; i++)
	{
		sprintf (comment, "Addr 0x%x, Reset state", RANGE_BASE + i);
		hcovi->ReadRegister (slot, RANGE_BASE + i, &rdata);
		sprintf (chan_strg, "Channel %d Control Reg", i + 1);
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, chan_strg, rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);
	}

	/// Channel Force DAC Register, Address 0x068 - 0x06F 
	for ( i = 0; i < 8; i++)
	{
		sprintf (comment, "Addr 0x%x, Reset state", FORCE_DAC_BASE + i);
		hcovi->ReadRegister (slot, FORCE_DAC_BASE + i, &rdata);
		sprintf (chan_strg, "Channel %d Force DAC Reg", i + 1);
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, chan_strg, rdata, 0x8000, 0x8000, U_HEX16, comment, slot, channel);
	}

	/// Channel Compensation Control Register, Address 0x070 - 0x077 
	for ( i = 0; i < 8; i++)
	{
		sprintf (comment, "Addr 0x%x, Reset state", COMPENSATION_BASE + i);
		hcovi->ReadRegister (slot, COMPENSATION_BASE + i, &rdata);
		sprintf (chan_strg, "Channel %d Compensation Control Reg", i + 1);
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, chan_strg, rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);
	}



	///********************************************
	/// Initalize board and check Registers values 
	///********************************************

	hcovi->BoardInit (slot);
	WaitmSec (10);

	/// Board ID Register, Address 0x000 
	sprintf (comment, "Addr 0x%x, Initalize", BOARD_ID);
	hcovi->ReadRegister (slot, BOARD_ID, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Board ID Reg", rdata, 0x03f6, 0x03f6, U_HEX16, comment, slot, channel);

	/// Inventory EEPROM Register, Address 0x001
	sprintf (comment, "Addr 0x%x, Initalize", INVENTORY_EEPROM);
	hcovi->ReadRegister (slot, INVENTORY_EEPROM, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Inventory EEPROM Reg", rdata, rdata, rdata, U_HEX16, comment, slot, channel);

	/// Interrupt & Reserved System registers, Address 0x002 - 007 
	//for (i= 2;i <=7;i++)
	//{
	//	sprintf (comment, "Addr 0x%x, Initalize", i);
	//	hcovi->ReadRegister (slot, i, &rdata);
	//	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Interrupt & Reserved System Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);
	//}

	/// StepSyncBus Control and Status Register, Address 0x008 
	sprintf (comment, "Addr 0x%x, Initalize", HCOVI_SYNCBUS_CONTROL);
	hcovi->ReadRegister (slot, HCOVI_SYNCBUS_CONTROL, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "SyncBus Control and Status Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);
	
	/// Board Control and Status Register, Address 0x009 
	sprintf (comment, "Addr 0x%x, Initalize", HCOVI_CONTROL_STATUS);
	hcovi->ReadRegister (slot, HCOVI_CONTROL_STATUS, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Board Control and Status Reg", rdata, 0x2003, 0x2003, U_HEX16, comment, slot, channel);

	/// Alarm Register, Address 0x00A 
	sprintf (comment, "Addr 0x%x, Initalize", CLAMP_ALARM_REGISTER);
	hcovi->ReadRegister (slot, CLAMP_ALARM_REGISTER, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Alarm Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);
	
	/// Delay Value Register, Address 0x00B 
	sprintf (comment, "Addr 0x%x, Initalize", AVERAGE_DELAY);
	hcovi->ReadRegister (slot, AVERAGE_DELAY, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Delay Value Reg", rdata, rdata, rdata, U_HEX16, comment, slot, channel);

	/// Average Number Register, Address 0x00C 
	sprintf (comment, "Addr 0x%x, Initalize", AVERAGE_NUMBER);
	hcovi->ReadRegister (slot, AVERAGE_NUMBER, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Average Number Reg", rdata, 0x0001, 0x0001, U_HEX16, comment, slot, channel);

	/// Sample Count Register, Address 0x00D 
	sprintf (comment, "Addr 0x%x, Initalize", SAMPLE_COUNT);
	hcovi->ReadRegister (slot, SAMPLE_COUNT, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Sample Count Reg", rdata, 0x0001, 0x0001, U_HEX16, comment, slot, channel);

	/// Data Acquisition Register, Address 0x00E 
	sprintf (comment, "Addr 0x%x, Initalize", MUX_CONTROL_REGISTER);
	hcovi->ReadRegister (slot, MUX_CONTROL_REGISTER, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Data Acquisition Reg", rdata, 0x0600, 0x0600, U_HEX16, comment, slot, channel);

	// Temp Flag Register, Address 0x00F 
	sprintf (comment, "Addr 0x%x, Initalize", TEMPERATURE_ALARMS);
	hcovi->ReadRegister (slot, TEMPERATURE_ALARMS, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Temp Flag Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	// FIFO Read Register, Address 0x020 
	sprintf (comment, "Addr 0x%x, Initalize", HV_DATAFIFO);
	hcovi->ReadRegister (slot, HV_DATAFIFO, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "FIFO Read Reg", rdata, rdata, rdata, U_HEX16, comment, slot, channel);

	// ADC Diagnostics Register, Address 0x021 
	sprintf (comment, "Addr 0x%x, Initalize", HV_ADC_DIAGNOSTICS);
	hcovi->ReadRegister (slot, HV_ADC_DIAGNOSTICS, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "ADC Diagnostics Reg", rdata, rdata, rdata, U_HEX16, comment, slot, channel);

	// Force Relay Control Register, Address 0x048 
	sprintf (comment, "Addr 0x%x, Initalize", RELAY_FORCE);
	hcovi->ReadRegister (slot, RELAY_FORCE, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Force Relay Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	// Cal Bus Relay Control Register, Address 0x049 
	sprintf (comment, "Addr 0x%x, Initalize", RELAY_CALIBRATION);
	hcovi->ReadRegister (slot, RELAY_CALIBRATION, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Cal Bus Relay Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	// Analog Bus Relay Control Register, Address 0x04A 
	sprintf (comment, "Addr 0x%x, Initalize", RELAY_ANALOG);
	hcovi->ReadRegister (slot, RELAY_ANALOG, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Analog Bus Relay Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	// Sense Relay Control Register, Address 0x04B 
	sprintf (comment, "Addr 0x%x, Initalize", RELAY_SENSE);
	hcovi->ReadRegister (slot, RELAY_SENSE, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Sense Relay Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	// Diff Mode Register, Address 0x04C 
	sprintf (comment, "Addr 0x%x, Initalize", RELAY_DIFF);
	hcovi->ReadRegister (slot, RELAY_DIFF, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Diff Mode Reg", rdata, 0x00ff, 0x00ff, U_HEX16, comment, slot, channel);

	// CBits Register, Address 0x04D 
	sprintf (comment, "Addr 0x%x, Initalize", RELAY_CBITS);
	hcovi->ReadRegister (slot, RELAY_CBITS, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "CBits Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	// Isense to Analog Bus 1 Relay Control Register, Address 0x04E 
	sprintf (comment, "Addr 0x%x, Initalize", RELAY_ISENSE_ANALOG);
	hcovi->ReadRegister (slot, RELAY_ISENSE_ANALOG, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Isense to Analog Bus 1 Relay Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	// Internal Ishare Control Register, Address 0x050 
	sprintf (comment, "Addr 0x%x, Initalize", RELAY_ISHARE_SLAVE);
	hcovi->ReadRegister (slot, RELAY_ISHARE_SLAVE, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Internal Ishare Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	// External Ishare Control Register, Address 0x051 
	sprintf (comment, "Addr 0x%x, Initalize", RELAY_ISHARE_EXT);
	hcovi->ReadRegister (slot, RELAY_ISHARE_EXT, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "External Ishare Control Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	// CPU Gate On Chan Register, Address 0x052 
	sprintf (comment, "Addr 0x%x, Initalize", CPU_GATE_ON);
	hcovi->ReadRegister (slot, CPU_GATE_ON, &rdata);
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "CPU Gate On Chan Reg", rdata, 0x0000, 0x0000, U_HEX16, comment, slot, channel);

	// Channel Control Registers, Address 0x060 - 0x067 
	for ( i = 0; i < 8; i++)
	{
		sprintf (comment, "Addr 0x%x, Initalize", RANGE_BASE + i);
		hcovi->ReadRegister (slot, RANGE_BASE + i, &rdata);
		sprintf (chan_strg, "Channel %d Control Reg", i + 1);
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, chan_strg, rdata, 0x0022, 0x0022, U_HEX16, comment, slot, channel);
	}

	// Channel Force DAC Register, Address 0x068 - 0x06F 
	for ( i = 0; i < 8; i++)
	{
		sprintf (comment, "Addr 0x%x, Initalize", FORCE_DAC_BASE + i);
		hcovi->ReadRegister (slot, FORCE_DAC_BASE + i, &rdata);
		sprintf (chan_strg, "Channel %d Force DAC Reg", i + 1);
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, chan_strg, rdata, 0x8000, 0x8000, U_HEX16, comment, slot, channel);
	}

	// Channel Compensation Control Register, Address 0x070 - 0x077 
	for ( i = 0; i < 8; i++)
	{
		sprintf (comment, "Addr 0x%x, Initalize", COMPENSATION_BASE + i);
		hcovi->ReadRegister (slot, COMPENSATION_BASE + i, &rdata);
		sprintf (chan_strg, "Channel %d Compensation Control Reg", i + 1);
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, chan_strg, rdata, 0x0001, 0x0001, U_HEX16, comment, slot, channel);
	}


	//********************
	// Test R/W Registers 
	//********************

	// StepSyncBus Control and Status Register, Address 0x008 
	WalkingOneRegTest (slot, "StepSyncBus Control and Status Reg", HCOVI_SYNCBUS_CONTROL, 0xffff, 0x0000); // change mask to 0x001f
	InitializeRegTest (slot, "StepSyncBus Control and Status Reg", HCOVI_SYNCBUS_CONTROL, 0x001f, 0x0000);
	BoardResetRegTest (slot, "StepSyncBus Control and Status Reg", HCOVI_SYNCBUS_CONTROL, 0x001f, 0x0000);
	ExtResetRegTest (slot, "StepSyncBus Control and Status Reg", HCOVI_SYNCBUS_CONTROL, 0x001f, 0x0000);

	// Board Control and Status Register, Address 0x009 
	WalkingOneRegTest (slot, "Board Control and Status Reg", HCOVI_CONTROL_STATUS, 0x00ff, 0x2000);
	InitializeRegTest (slot, "Board Control and Status Reg", HCOVI_CONTROL_STATUS, 0x7fff, 0x2003);

	// Delay Value Register, Address 0x00B 
	WalkingOneRegTest (slot, "Delay Value Reg", AVERAGE_DELAY, 0xffff, 0x0000);
	//InitializeRegTest (slot, "Delay Value Reg", AVERAGE_DELAY, 0xffff, 0x002A);
	BoardResetRegTest (slot, "Delay Value Reg", AVERAGE_DELAY, 0xffff, 0x0000);
	ExtResetRegTest (slot, "Delay Value Reg", AVERAGE_DELAY, 0xffff, 0x0000);

	// Average Number Register, Address 0x00C 
	WalkingOneRegTest (slot, "Average Number Reg", AVERAGE_NUMBER, 0xffff, 0x0000);
	InitializeRegTest (slot, "Average Number Reg", AVERAGE_NUMBER, 0xffff, 0x0001);
	BoardResetRegTest (slot, "Average Number Reg", AVERAGE_NUMBER, 0xffff, 0x0000);
	ExtResetRegTest (slot, "Average Number Reg", AVERAGE_NUMBER, 0xffff, 0x0000);

	// Sample Count Register, Address 0x00D 
	//	InitializeRegTest (slot, "Sample Count Reg", SAMPLE_COUNT, 0xffff, 0x0000);
	//	BoardResetRegTest (slot, "Sample Count Reg", SAMPLE_COUNT, 0xffff, 0x0000);
	//	ExtResetRegTest (slot, "Sample Count Reg", SAMPLE_COUNT, 0xffff, 0x0000);

	// Data Acquisition Register, Address 0x00E 
	WalkingOneRegTest (slot, "Data Acquisition Reg", MUX_CONTROL_REGISTER, 0xffff, 0x0000);
	InitializeRegTest (slot, "Data Acquisition Reg", MUX_CONTROL_REGISTER, 0xffff, 0x0600);
	BoardResetRegTest (slot, "Data Acquisition Reg", MUX_CONTROL_REGISTER, 0xffff, 0x0000);
	ExtResetRegTest (slot, "Data Acquisition Reg", MUX_CONTROL_REGISTER, 0xffff, 0x0000);

	// ADC Diagnostics Register, Address 0x021 
	//hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0040);
	//WalkingOneRegTest (slot, "ADC Diagnostics Reg", HV_ADC_DIAGNOSTICS, 0xffff, 0x0000);
	//InitializeRegTest (slot, "ADC Diagnostics Reg", HV_ADC_DIAGNOSTICS, 0xffff, 0x0000);
	//BoardResetRegTest (slot, "ADC Diagnostics Reg", HV_ADC_DIAGNOSTICS, 0xffff, 0x0000);
	//ExtResetRegTest (slot, "ADC Diagnostics Reg", HV_ADC_DIAGNOSTICS, 0xffff, 0x0000);

	// Force Relay Control Register, Address 0x048 
	WalkingOneRegTest (slot, "Force Relay Control Reg", RELAY_FORCE, 0xffff, 0x0000);
	InitializeRegTest (slot, "Force Relay Control Reg", RELAY_FORCE, 0xffff, 0x0000);
	BoardResetRegTest (slot, "Force Relay Control Reg", RELAY_FORCE, 0x00ff, 0x0000); 
	ExtResetRegTest (slot, "Force Relay Control Reg", RELAY_FORCE, 0x00ff, 0x0000);
	RelayEnableTest (slot, "Force Relay Control Reg", RELAY_FORCE, 0x00ff);

	// Cal Bus Relay Control Register, Address 0x049 
	WalkingOneRegTest (slot, "Cal Bus Relay Control Reg", RELAY_CALIBRATION, 0xffff, 0x0000);
	InitializeRegTest (slot, "Cal Bus Relay Control Reg", RELAY_CALIBRATION, 0xffff, 0x0000);
	BoardResetRegTest (slot, "Cal Bus Relay Control Reg", RELAY_CALIBRATION, 0x00ff, 0x0000); 
	ExtResetRegTest (slot, "Cal Bus Relay Control Reg", RELAY_CALIBRATION, 0x00ff, 0x0000);
	RelayEnableTest (slot, "Cal Bus Relay Control Reg", RELAY_CALIBRATION, 0x00ff);

	// Analog Bus Relay Control Register, Address 0x04A 
	WalkingOneRegTest (slot, "Analog Bus Relay Control Reg", RELAY_ANALOG, 0xffff, 0x0000);
	InitializeRegTest (slot, "Analog Bus Relay Control Reg", RELAY_ANALOG, 0xffff, 0x0000);
	BoardResetRegTest (slot, "Analog Bus Relay Control Reg", RELAY_ANALOG, 0x003f, 0x0000); 
	ExtResetRegTest (slot, "Analog Bus Relay Control Reg", RELAY_ANALOG, 0x003f, 0x0000);
	RelayEnableTest (slot, "Analog Bus Relay Control Reg", RELAY_ANALOG, 0x003f);

	// Sense Relay Control Register, Address 0x04B 
	WalkingOneRegTest (slot, "Sense Relay Control Reg", RELAY_SENSE, 0xffff, 0x0000);
	InitializeRegTest (slot, "Sense Relay Control Reg", RELAY_SENSE, 0xffff, 0x0000);
	BoardResetRegTest (slot, "Sense Relay Control Reg", RELAY_SENSE, 0x00ff, 0x0000); 
	ExtResetRegTest (slot, "Sense Relay Control Reg", RELAY_SENSE, 0x00ff, 0x0000);
	RelayEnableTest (slot, "Sense Relay Control Reg", RELAY_SENSE, 0x00ff);

	// Diff Mode Register, Address 0x04C 
	WalkingOneRegTest (slot, "Diff Mode Reg", RELAY_DIFF, 0xffff, 0x0000);
	InitializeRegTest (slot, "Diff Mode Reg", RELAY_DIFF, 0xffff, 0x00FF);
	BoardResetRegTest (slot, "Diff Mode Reg", RELAY_DIFF, 0xffff, 0x00FF); 
	ExtResetRegTest (slot, "Diff Mode Reg", RELAY_DIFF, 0xffff, 0x00FF);

	// CBits Register, Address 0x04D 
	WalkingOneRegTest (slot, "CBits Reg", RELAY_CBITS, 0xffff, 0x0000);
	InitializeRegTest (slot, "CBits Reg", RELAY_CBITS, 0xffff, 0x0000);
	BoardResetRegTest (slot, "CBits Reg", RELAY_CBITS, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "CBits Reg", RELAY_CBITS, 0xffff, 0x0000);

	// Isense to Analog Bus 1 Relay Control Register, Address 0x04E 
	WalkingOneRegTest (slot, "Isense to Analog Bus 1 Relay Control Reg", RELAY_ISENSE_ANALOG, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Isense to Analog Bus 1 Relay Control Reg", RELAY_ISENSE_ANALOG, 0xffff, 0x0000);
	BoardResetRegTest (slot, "Isense to Analog Bus 1 Relay Control Reg", RELAY_ISENSE_ANALOG, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Isense to Analog Bus 1 Relay Control Reg", RELAY_ISENSE_ANALOG, 0xffff, 0x0000);

	// Internal Ishare Control Register, Address 0x050 
	WalkingOneRegTest (slot, "Internal Ishare Control Reg", RELAY_ISHARE_SLAVE, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Internal Ishare Control Reg", RELAY_ISHARE_SLAVE, 0xffff, 0x0000);
	BoardResetRegTest (slot, "Internal Ishare Control Reg", RELAY_ISHARE_SLAVE, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Internal Ishare Control Reg", RELAY_ISHARE_SLAVE, 0xffff, 0x0000);

	// External Ishare Control Register, Address 0x051 
	WalkingOneRegTest (slot, "External Ishare Control Reg", RELAY_ISHARE_EXT, 0xffff, 0x0000); 
	InitializeRegTest (slot, "External Ishare Control Reg", RELAY_ISHARE_EXT, 0xffff, 0x0000);
	BoardResetRegTest (slot, "External Ishare Control Reg", RELAY_ISHARE_EXT, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "External Ishare Control Reg", RELAY_ISHARE_EXT, 0xffff, 0x0000);

	// Channel 1 Control Register, Address 0x060 
	WalkingOneRegTest (slot, "Channel 1 Control Reg", RANGE_BASE, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 1 Control Reg", RANGE_BASE, 0xffff, 0x0022);
	BoardResetRegTest (slot, "Channel 1 Control Reg", RANGE_BASE, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 1 Control Reg", RANGE_BASE, 0xffff, 0x0000);

	// Channel 2 Control Register, Address 0x061 
	WalkingOneRegTest (slot, "Channel 2 Control Reg", RANGE_BASE + 1, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 2 Control Reg", RANGE_BASE + 1, 0xffff, 0x0022);
	BoardResetRegTest (slot, "Channel 2 Control Reg", RANGE_BASE + 1, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 2 Control Reg", RANGE_BASE + 1, 0xffff, 0x0000);

	// Channel 3 Control Register, Address 0x062 
	WalkingOneRegTest (slot, "Channel 3 Control Reg", RANGE_BASE + 2, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 3 Control Reg", RANGE_BASE + 2, 0xffff, 0x0022);
	BoardResetRegTest (slot, "Channel 3 Control Reg", RANGE_BASE + 2, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 3 Control Reg", RANGE_BASE + 2, 0xffff, 0x0000);

	// Channel 4 Control Register, Address 0x063 
	WalkingOneRegTest (slot, "Channel 4 Control Reg", RANGE_BASE + 3, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 4 Control Reg", RANGE_BASE + 3, 0xffff, 0x0022);
	BoardResetRegTest (slot, "Channel 4 Control Reg", RANGE_BASE + 3, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 4 Control Reg", RANGE_BASE + 3, 0xffff, 0x0000);

	// Channel 5 Control Register, Address 0x064 
	WalkingOneRegTest (slot, "Channel 5 Control Reg", RANGE_BASE + 4, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 5 Control Reg", RANGE_BASE + 4, 0xffff, 0x0022);
	BoardResetRegTest (slot, "Channel 5 Control Reg", RANGE_BASE + 4, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 5 Control Reg", RANGE_BASE + 4, 0xffff, 0x0000);

	// Channel 6 Control Register, Address 0x065 
	WalkingOneRegTest (slot, "Channel 6 Control Reg", RANGE_BASE + 5, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 6 Control Reg", RANGE_BASE + 5, 0xffff, 0x0022);
	BoardResetRegTest (slot, "Channel 6 Control Reg", RANGE_BASE + 5, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 6 Control Reg", RANGE_BASE + 5, 0xffff, 0x0000);

	// Channel 7 Control Register, Address 0x066 
	WalkingOneRegTest (slot, "Channel 7 Control Reg", RANGE_BASE + 6, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 7 Control Reg", RANGE_BASE + 6, 0xffff, 0x0022);
	BoardResetRegTest (slot, "Channel 7 Control Reg", RANGE_BASE + 6, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 7 Control Reg", RANGE_BASE + 6, 0xffff, 0x0000);

	// Channel 8 Control Register, Address 0x067 
	WalkingOneRegTest (slot, "Channel 8 Control Reg", RANGE_BASE + 7, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 8 Control Reg", RANGE_BASE + 7, 0xffff, 0x0022);
	BoardResetRegTest (slot, "Channel 8 Control Reg", RANGE_BASE + 7, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 8 Control Reg", RANGE_BASE + 7, 0xffff, 0x0000);

	// Channel 1 Compensation Control Register, Address 0x070 
	WalkingOneRegTest (slot, "Channel 1 Compensation Control Reg", COMPENSATION_BASE, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 1 Compensation Control Reg", COMPENSATION_BASE, 0xffff, 0x0001);
	BoardResetRegTest (slot, "Channel 1 Compensation Control Reg", COMPENSATION_BASE, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 1 Compensation Control Reg", COMPENSATION_BASE, 0xffff, 0x0000);

	// Channel 2 Compensation Control Register, Address 0x071 
	WalkingOneRegTest (slot, "Channel 2 Compensation Control Reg", COMPENSATION_BASE + 1, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 2 Compensation Control Reg", COMPENSATION_BASE + 1, 0xffff, 0x0001);
	BoardResetRegTest (slot, "Channel 2 Compensation Control Reg", COMPENSATION_BASE + 1, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 2 Compensation Control Reg", COMPENSATION_BASE + 1, 0xffff, 0x0000);

	// Channel 3 Compensation Control Register, Address 0x072 
	WalkingOneRegTest (slot, "Channel 3 Compensation Control Reg", COMPENSATION_BASE + 2, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 3 Compensation Control Reg", COMPENSATION_BASE + 2, 0xffff, 0x0001);
	BoardResetRegTest (slot, "Channel 3 Compensation Control Reg", COMPENSATION_BASE + 2, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 3 Compensation Control Reg", COMPENSATION_BASE + 2, 0xffff, 0x0000);

	// Channel 4 Compensation Control Register, Address 0x073 
	WalkingOneRegTest (slot, "Channel 4 Compensation Control Reg", COMPENSATION_BASE + 3, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 4 Compensation Control Reg", COMPENSATION_BASE + 3, 0xffff, 0x0001);
	BoardResetRegTest (slot, "Channel 4 Compensation Control Reg", COMPENSATION_BASE + 3, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 4 Compensation Control Reg", COMPENSATION_BASE + 3, 0xffff, 0x0000);

	// Channel 5 Compensation Control Register, Address 0x074 
	WalkingOneRegTest (slot, "Channel 5 Compensation Control Reg", COMPENSATION_BASE + 4, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 5 Compensation Control Reg", COMPENSATION_BASE + 4, 0xffff, 0x0001);
	BoardResetRegTest (slot, "Channel 5 Compensation Control Reg", COMPENSATION_BASE + 4, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 5 Compensation Control Reg", COMPENSATION_BASE + 4, 0xffff, 0x0000);

	// Channel 6 Compensation Control Register, Address 0x075 
	WalkingOneRegTest (slot, "Channel 6 Compensation Control Reg", COMPENSATION_BASE + 5, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 6 Compensation Control Reg", COMPENSATION_BASE + 5, 0xffff, 0x0001);
	BoardResetRegTest (slot, "Channel 6 Compensation Control Reg", COMPENSATION_BASE + 5, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 6 Compensation Control Reg", COMPENSATION_BASE + 5, 0xffff, 0x0000);

	// Channel 7 Compensation Control Register, Address 0x076 
	WalkingOneRegTest (slot, "Channel 7 Compensation Control Reg", COMPENSATION_BASE + 6, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 7 Compensation Control Reg", COMPENSATION_BASE + 6, 0xffff, 0x0001);
	BoardResetRegTest (slot, "Channel 7 Compensation Control Reg", COMPENSATION_BASE + 6, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 7 Compensation Control Reg", COMPENSATION_BASE + 6, 0xffff, 0x0000);

	// Channel 8 Compensation Control Register, Address 0x077 
	WalkingOneRegTest (slot, "Channel 8 Compensation Control Reg", COMPENSATION_BASE + 7, 0xffff, 0x0000); 
	InitializeRegTest (slot, "Channel 8 Compensation Control Reg", COMPENSATION_BASE + 7, 0xffff, 0x0001);
	BoardResetRegTest (slot, "Channel 8 Compensation Control Reg", COMPENSATION_BASE + 7, 0xffff, 0x0000); 
	ExtResetRegTest (slot, "Channel 8 Compensation Control Reg", COMPENSATION_BASE + 7, 0xffff, 0x0000);

	//*****************************
	// Test Sample count Registers 
	//*****************************

	sprintf (comment, "Addr 0x%x", SAMPLE_COUNT);  // 0xd
	hcovi->BoardInit (slot);
	WaitmSec (10);

	for (i = 0, wdata = 0x1; i < 13; i++, wdata = wdata<<1)  // Read only Sample Count Register
	{
		voltage = hcovi->MeasureAverageVoltage (slot, 1, HCOVI_RANGE_1V, wdata, 5.04e-6);
		hcovi->ReadRegister (slot, SAMPLE_COUNT, &rdata);  // 0xd 
		passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Sample Count Reg", rdata, wdata, wdata, U_HEX16, comment, slot, channel);
	}

	// Clear Sample Count 
	sprintf (comment, "Addr 0x%x, Clear", SAMPLE_COUNT);  // 0xd
	voltage = hcovi->MeasureAverageVoltage (slot, 1, HCOVI_RANGE_1V, 0x0fff, 5.04e-6);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0000);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x2000);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0000);
	hcovi->ReadRegister (slot, SAMPLE_COUNT, &rdata);  // 0xd
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Sample Count Reg", rdata, 0, 0, U_HEX16, comment, slot, channel);

	// Board Init Sample Count 
	sprintf (comment, "Addr 0x%x, Initialize", SAMPLE_COUNT);  // 0xd
	voltage = hcovi->MeasureAverageVoltage (slot, 1, HCOVI_RANGE_1V, 0x0fff, 5.04e-6);
	hcovi->BoardInit (slot);
	WaitmSec (10);	
	hcovi->ReadRegister (slot, SAMPLE_COUNT, &rdata);  // 0xd
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Sample Count Reg", rdata, 0, 1, U_HEX16, comment, slot, channel);

	// Board Reset Sample Count 
	sprintf (comment, "Addr 0x%x, Board Reset", SAMPLE_COUNT);  // 0xd
	voltage = hcovi->MeasureAverageVoltage (slot, 1, HCOVI_RANGE_1V, 0x0fff, 5.04e-6);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0000);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x8000);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0000);
	hcovi->ReadRegister (slot, SAMPLE_COUNT, &rdata);  // 0xd
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Sample Count Reg", rdata, 0, 0, U_HEX16, comment, slot, channel);

	// Board Ext Reset Sample Count 
	sprintf (comment, "Addr 0x%x, Board Reset Ext", SAMPLE_COUNT);  // 0xd
	voltage = hcovi->MeasureAverageVoltage (slot, 1, HCOVI_RANGE_1V, 0x0fff, 5.04e-6);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0000);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x8004);
	hcovi->WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0000);
	hcovi->ReadRegister (slot, SAMPLE_COUNT, &rdata);  // 0xd
	passFlag &= tester->DLog (HCOVICHK_AUTONUM, "Sample Count Reg", rdata, 0, 0, U_HEX16, comment, slot, channel);

	hcovi->BoardInit (slot);
	WaitmSec (10);	

	// force Gate Off default mode to be Low Z, not part of hcovi->BoardInit()
	hcovi->GateOff (slot); 

	g_passFlag &= passFlag;
	return passFlag;
}

#endif 
 

    // Trace
    DCV_TRACE_VAR("TaskPassed", TaskPassed);
    DCV_TRACE_END("Execute")

    return( TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL );
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkDiagRegisters::TaskCleanup(const utl_IPinML& iPins)
{
    int pgid = iPins.GetPgid();
    PinML dpsPins = UTL_GetPinMLFromPgid(pgid);
    VI.Initialize(dpsPins);
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkDiagRegisters::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}
