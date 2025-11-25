/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// SBA api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
// ========================================================================= 

#include "Sba.h"
#include "SbaIDriver.h"

BOOL      StiSba::PowerUpFailed (void)    {return SbaPowerUpFailed();}
// Sba board functions.
void      StiSba::SystemInit  (void)      {SbaSystemInit();}
STISTATUS StiSba::BoardInit   (UINT slot) {return SbaBoardInit (slot);}
STISTATUS StiSba::SyncBusInit (UINT slot) {return SbaSyncBusInit (slot);}
STISTATUS StiSba::SetAnalogToCalRelayState (UINT slot, ABUS_LINE abusLine, CAL_BUS_LINE calLine, SBA_RELAY_STATE state)
{ 
    return SbaSetAnalogToCalRelayState (slot,abusLine, calLine, state);
}

STISTATUS StiSba::SetCalBusRelay (UINT slot, SBA_CAL_RELAY_SET set, SBA_RELAY_STATE command)
{
    return SbaSetCalBusRelay (slot, set, command);
}

STISTATUS StiSba::SetDVMRelay (UINT slot, SSBA_DVM_RELAY_SET set, SBA_RELAY_STATE command)
{
    return SsbaSetDVMRelay (slot, set, command);
}

STISTATUS StiSba::SetDVMRelay (UINT slot, SBA_DVM_RELAY_SET set, SBA_RELAY_STATE command)
{
    return SbaSetDVMRelay (slot, set, command);
}

STISTATUS StiSba::SetAnalogBusRelay (UINT slot, SBA_ANALOG_RELAY_SET set, SBA_RELAY_STATE command)
{
    return SbaSetAnalogBusRelay (slot, set, command);
}

STISTATUS StiSba::SetAnalogBusMeasureRelay(UINT slot, SBA_ANALOG_MEASURE_RELAY_SET set, SBA_RELAY_STATE command)
{
    return SbaSetAnalogBusMeasureRelay(slot, set, command);
}

STISTATUS StiSba::SetPmuCalRelay (UINT slot, SBA_PMU_CAL_RELAY_SET set, SBA_RELAY_STATE command)
{
    return SbaSetPmuCalRelay (slot, set, command);
}

STISTATUS StiSba::SetKelvinRelay (UINT slot, SBA_KELVIN_SET set, SBA_RELAY_STATE command)
{
    return SbaSetKelvinRelay (slot, set, command);
}

STISTATUS StiSba::ConnectDVMVoltage (UINT slot)
{
    return SbaConnectDVMVoltage (slot);
}

STISTATUS StiSba::ConnectDVMVoltage (SINGLE_CAGE cage)
{
    return SbaConnectDVMVoltage (SbaSlotFromCage(cage));
}

STISTATUS StiSba::ConnectDVMCurrent (SINGLE_CAGE cage)
{
    return SbaConnectDVMCurrent (SbaSlotFromCage(cage));
}

STISTATUS StiSba::ConnectDVMCurrent (UINT slot)
{
    return SbaConnectDVMCurrent (slot);
}

STISTATUS StiSba::ConnectSysAnalog (MULTI_CAGE cages, ABUS_LINE line)
{
    return SbaConnectSysAnalog (cages, line);
}


STISTATUS StiSba::ConnectDutAnalog (MULTI_CAGE cages, ABUS_LINE line)
{
    return SbaConnectDutAnalog (cages, line);
}


STISTATUS StiSba::DisconnectDVM ()
{
    return SbaDisconnectDVM ();
}

STISTATUS StiSba::DisconnectSysAnalog (ABUS_LINE line)
{
    return SbaDisconnectSysAnalog (line);
}

STISTATUS StiSba::DisconnectSysAnalog (MULTI_CAGE cages, ABUS_LINE line)
{
    return SbaDisconnectSysAnalog (cages, line);
}

STISTATUS StiSba::DisconnectDutAnalog (MULTI_CAGE cages, ABUS_LINE line)
{
    return SbaDisconnectDutAnalog (cages, line);
}

STISTATUS StiSba::DisconnectDutAnalog (ABUS_LINE line)
{
    return SbaDisconnectDutAnalog (line);
}

STISTATUS StiSba::ConnectAnalogToCal (SINGLE_CAGE cage, ABUS_LINE abusLine, CAL_BUS_LINE calLine)
{ 
    return SbaSetAnalogToCalRelayState (SbaSlotFromCage(cage), abusLine, calLine, SBA_RELAY_CLOSE);
}

STISTATUS StiSba::DisconnectAnalogToCal (SINGLE_CAGE cage, ABUS_LINE abusLine, CAL_BUS_LINE calLine)
{ 
    return SbaSetAnalogToCalRelayState (SbaSlotFromCage(cage), abusLine, calLine, SBA_RELAY_OPEN);
}

STISTATUS StiSba::ConnectAnalogToCal (UINT slot, ABUS_LINE abusLine, CAL_BUS_LINE calLine)
{ 
    return SbaSetAnalogToCalRelayState (slot, abusLine, calLine, SBA_RELAY_CLOSE);
}

STISTATUS StiSba::DisconnectAnalogToCal (UINT slot, ABUS_LINE abusLine, CAL_BUS_LINE calLine)
{ 
    return SbaSetAnalogToCalRelayState (slot, abusLine, calLine, SBA_RELAY_OPEN);
}

double    StiSba::PowerSupplyLevel (UINT slot, POWER_SUPPLY powerSupply) {return SbaPowerSupplyLevel(slot,    powerSupply);}
BOOL      StiSba::PowerCycled  (void) {return SbaPowerCycled ();}
BOOL      StiSba::DutSitePowerCycled  (void) {return SbaDutSitePowerCycled ();}
void      StiSba::InitDutSite  (void) {SbaInitDutSite ();}
BOOL      StiSba::IsSba     (UINT slot) {return SbaIsSba    (slot);}
BOOL      StiSba::IsThis    (UINT slot) {return SbaIsSba    (slot);}
BOOL      StiSba::IsSsba    (UINT slot) {return SbaIsSsba   (slot);}
BOOL      StiSba::IsNotSsba (UINT slot) {return SbaIsNotSsba(slot);}
BOOL      StiSba::IsSbc     (UINT slot) {return SbaIsSbc    (slot);}
// SyncBus Control
// SSBI control of System Sync Bus
STISTATUS StiSba::SsbiSysSyncBusMasterEnable  (UINT slot, SYNCBUS_LINE sysLine, SBA_SYNC_SOURCE source) 
		{return SbaSsbiSysSyncBusMasterEnable (slot, sysLine, source); }
STISTATUS StiSba::CPUTriggerDriveSysSyncBusLine (SYNCBUS_LINE sysSyncBusLine) 
		{return SbaSsbiSysSyncBusMasterEnable (1, sysSyncBusLine, SBA_SS_CPU); }
STISTATUS StiSba::SsbiSysSyncBusMasterDisable (UINT slot, SYNCBUS_LINE sysLine)
		{return SbaSsbiSysSyncBusMasterDisable (slot, sysLine); }
STISTATUS StiSba::CPUTriggerDisableSysSyncBusLine (SYNCBUS_LINE sysSyncBusLine)
		{return SbaSsbiSysSyncBusMasterDisable (1, sysSyncBusLine); }
STISTATUS StiSba::SeqTriggerDisableSysSyncBusLine (SYNCBUS_LINE sysSyncBusLine)
		{return SbaSsbiSysSyncBusMasterDisable (1, sysSyncBusLine); }
STISTATUS StiSba::SsbiSysSyncBusSlaveEnable  (UINT slot,SYNCBUS_LINE sysLine) 
		{return SbaSsbiSysSyncBusSlaveEnable (slot, sysLine); }

// Dut Site control of System Sync Bus
STISTATUS StiSba::DutSiteDriveSysSyncBusLine     (UINT slot, SYNCBUS_LINE sysSyncBusLine,  SBA_DUT_RECEIVE_MODE mode) 
		{return SbaDutSiteSysSyncBusMasterEnable (slot, sysSyncBusLine, mode); }
STISTATUS StiSba::DutSiteDisableSysSyncBusLine  (UINT slot, SYNCBUS_LINE sysSyncBusLine)
		{return SbaDutSiteSysSyncBusMasterDisable (slot, sysSyncBusLine); }
STISTATUS StiSba::DutSiteReceiveSysSyncBusLine  (UINT slot,SYNCBUS_LINE sysSyncBusLine) 
		{return SbaDutSiteSysSyncBusSlaveEnable (slot, sysSyncBusLine); }

// Sba control of System Sync Bus
STISTATUS StiSba::SysSyncBusMasterEnable  (UINT slot, SYNCBUS_LINE sysLine, SYNCBUS_LINE bpLine) 
		{return SbaSysSyncBusMasterEnable (slot, sysLine, bpLine); }
STISTATUS StiSba::DriveSysSyncBusLine     (UINT slot, SYNCBUS_LINE sysSyncBusLine, SYNCBUS_LINE backPlaneSyncBusLine) 
		{return SbaSysSyncBusMasterEnable (slot, sysSyncBusLine, backPlaneSyncBusLine); }
STISTATUS StiSba::DisableSysSyncBusLine  (UINT slot, SYNCBUS_LINE sysSyncBusLine)
		{return SbaSysSyncBusMasterDisable (slot, sysSyncBusLine); }
STISTATUS StiSba::SysSyncBusSlaveEnable  (UINT slot,SYNCBUS_LINE sysLine) 
		{return SbaSysSyncBusSlaveEnable (slot, sysLine); }
STISTATUS StiSba::ReceiveSysSyncBusLine  (UINT slot,SYNCBUS_LINE sysSyncBusLine) 
		{return SbaSysSyncBusSlaveEnable (slot, sysSyncBusLine); }


// Sba control of Backplane Sync Bus
STISTATUS StiSba::SyncBusMasterEnable  (UINT slot, SYNCBUS_LINE line, SBA_SYNC_SOURCE source) 
		{return SbaSyncBusMasterEnable (slot, line, source); }
STISTATUS StiSba::DriveBPSyncBusLine   (UINT slot, SYNCBUS_LINE line) 
		{return SbaSyncBusMasterEnable (slot, line, SBA_SS_CPU); }
STISTATUS StiSba::SyncBusMasterDisable (UINT slot, SYNCBUS_LINE line)
		{return SbaSyncBusMasterDisable(slot, line); }
STISTATUS StiSba::DisableBPSyncBusLine (UINT slot, SYNCBUS_LINE line)
		{return SbaSyncBusMasterDisable(slot, line); }
STISTATUS StiSba::SyncBusSlaveEnable   (UINT slot,SYNCBUS_LINE line) 
		{return SbaSyncBusSlaveEnable  (slot, line); }
STISTATUS StiSba::ReceiveBPSyncBusLine (UINT slot,SYNCBUS_LINE line) 
		{return SbaSyncBusSlaveEnable  (slot, line); }
// Sync Bus trigger control
STISTATUS StiSba::SyncBusCPUTrigger  (UINT slot,SYNCBUS_LINE line) 
		{return SbaSyncBusCPUTrigger (slot,line); }
STISTATUS StiSba::GenerateSysSyncBusCPUTrigger  (SYNCBUS_LINE sysSyncBusLine) 
		{return SbaSyncBusCPUTrigger (1,sysSyncBusLine); }
BOOL      StiSba::IsSyncBusTriggered  (UINT slot, SYNCBUS_LINE line) 
        {return SbaIsSyncBusTriggered (slot, line); }
STISTATUS StiSba::ResetSyncBusTriggerDetect  (UINT slot,SYNCBUS_LINE line) 
        {return SbaResetSyncBusTriggerDetect (slot,line); }
STISTATUS StiSba::SyncBusTriggerSelect  (UINT slot, SYNCBUS_LINE line, SBA_TRIGGER trigger) 
		{return SbaSyncBusTriggerSelect (slot, line, trigger); }
STISTATUS StiSba::SeqTriggerDriveSysSyncBusLine  (SYNCBUS_LINE sysSyncBusLine) 
		{return SbaSyncBusTriggerSelect (1, sysSyncBusLine, SBA_TRIGGER_1); }
STISTATUS StiSba::SeqTriggerDriveSelect ( UINT slot, SBA_TRIGGER trigger, SYNCBUS_LINE line)
		{return SbaSeqTriggerDriveSelect ( slot, trigger, line);}
STISTATUS StiSba::SeqTriggerReceiveSysSyncBusLine (SYNCBUS_LINE sysSyncBusLine)
		{return SbaSeqTriggerDriveSelect ( 1, SBA_TRIGGER_1, sysSyncBusLine);}
STISTATUS StiSba::ResetSeqTrigger( UINT slot, SBA_TRIGGER trigger)
		{return SbaResetSeqTrigger(slot, trigger);}
STISTATUS StiSba::ResetSeqTrigger( UINT slot, SYNCBUS_LINE sysSyncBusLine)
		{return SsbaResetSeqTrigger(slot, sysSyncBusLine);}
BOOL      StiSba::DetectEXBaseBoard (UINT slot)
        {return ::SsbaDetectEXBaseBoard (slot);}
STEPREG   StiSba::ReadSsbiFpgaRev (UINT slot)
        {return ::SsbaReadSsbiFpgaRev (slot);}


STISTATUS StiSba::SyncBusDrive (UINT slot, unsigned short line) {return DriveBPSyncBusLine(slot, (SYNCBUS_LINE)line);}
STISTATUS StiSba::SyncBusDisconnectDrive (UINT slot, unsigned short line) {return ReceiveBPSyncBusLine(slot, (SYNCBUS_LINE)line);}
STISTATUS StiSba::SyncBusDisconnectReceive (UINT slot, unsigned short line) {return STISTATUS_OK;}
STISTATUS StiSba::SyncBusReceive (UINT slot, unsigned short line) {return ReceiveBPSyncBusLine(slot, (SYNCBUS_LINE)line);}

// Internal


StiSbaBoard* StiSba::GetBoard (UINT slot)
{
    return SbaGetTestHeadBoard (slot);
}

