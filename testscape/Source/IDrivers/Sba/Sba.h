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
//
// The SBA driver is also the garbage can for generic test head functions.
// ========================================================================= 

#ifndef Sba_H
#define Sba_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "GSba.h"
#include "SbaBoard.h"

class IDRIVERS_API StiSba : public StiIDriver
{
public:
    BOOL             PowerUpFailed          (void);
    // Sba board functions.
    static void      SystemInit             (void);
    static double    PowerSupplyLevel       (UINT slot,POWER_SUPPLY powerSupply);

    static STISTATUS SetCalBusRelay         (UINT slot, SBA_CAL_RELAY_SET set,            SBA_RELAY_STATE command);
    static STISTATUS SetDVMRelay            (UINT slot, SSBA_DVM_RELAY_SET set,           SBA_RELAY_STATE command);
    static STISTATUS SetDVMRelay            (UINT slot, SBA_DVM_RELAY_SET set,            SBA_RELAY_STATE command);
    static STISTATUS SetAnalogBusRelay      (UINT slot, SBA_ANALOG_RELAY_SET set,         SBA_RELAY_STATE command);
    static STISTATUS SetAnalogBusMeasureRelay(UINT slot, SBA_ANALOG_MEASURE_RELAY_SET set, SBA_RELAY_STATE command);
    static STISTATUS SetPmuCalRelay         (UINT slot, SBA_PMU_CAL_RELAY_SET set,        SBA_RELAY_STATE command);
    static STISTATUS SetKelvinRelay         (UINT slot, SBA_KELVIN_SET set,               SBA_RELAY_STATE command);

    static STISTATUS SetAnalogToCalRelayState(UINT slot, ABUS_LINE abusLine, CAL_BUS_LINE calLine, SBA_RELAY_STATE state);
    static STISTATUS ConnectDVMVoltage      (UINT        slot);
    static STISTATUS ConnectDVMVoltage      (SINGLE_CAGE cage);
    static STISTATUS ConnectDVMCurrent      (UINT        slot);
    static STISTATUS ConnectDVMCurrent      (SINGLE_CAGE cage);
    static STISTATUS DisconnectDVM          (void);
    static STISTATUS ConnectSysAnalog       (MULTI_CAGE cages, ABUS_LINE line);
    static STISTATUS DisconnectSysAnalog    (MULTI_CAGE cages, ABUS_LINE line);
    static STISTATUS DisconnectSysAnalog    (ABUS_LINE line);
    static STISTATUS ConnectDutAnalog       (MULTI_CAGE cages, ABUS_LINE line);
    static STISTATUS DisconnectDutAnalog    (MULTI_CAGE cages, ABUS_LINE line);
    static STISTATUS DisconnectDutAnalog    (ABUS_LINE line);
    static STISTATUS ConnectAnalogToCal     (UINT        slot, ABUS_LINE line, CAL_BUS_LINE calLine);
    static STISTATUS ConnectAnalogToCal     (SINGLE_CAGE cage, ABUS_LINE line, CAL_BUS_LINE calLine);
    static STISTATUS DisconnectAnalogToCal  (UINT        slot, ABUS_LINE line, CAL_BUS_LINE calLine);
    static STISTATUS DisconnectAnalogToCal  (SINGLE_CAGE cage, ABUS_LINE line, CAL_BUS_LINE calLine);

    static BOOL      PowerCycled            (void);
    static BOOL      DutSitePowerCycled     (void);
    static void      InitDutSite            (void);
    static BOOL      IsSba                  (UINT slot);
    static BOOL      IsSsba                 (UINT slot);
    static BOOL      IsNotSsba              (UINT slot);
    static BOOL      IsSbc                  (UINT slot);
// SyncBus Control
    static STISTATUS SsbiSysSyncBusMasterEnable     (UINT slot, SYNCBUS_LINE sysLine, SBA_SYNC_SOURCE source = SBA_SS_CPU);
    static STISTATUS SsbiSysSyncBusMasterDisable    (UINT slot, SYNCBUS_LINE sysLine);
    static STISTATUS SsbiSysSyncBusSlaveEnable      (UINT slot, SYNCBUS_LINE sysLine);
    static STISTATUS CPUTriggerDriveSysSyncBusLine  (SYNCBUS_LINE sysLine);
    static STISTATUS CPUTriggerDisableSysSyncBusLine(SYNCBUS_LINE sysLine);
    static STISTATUS SeqTriggerDisableSysSyncBusLine(SYNCBUS_LINE sysLine);

    static STISTATUS DutSiteDriveSysSyncBusLine     (UINT slot, SYNCBUS_LINE sysLine, SBA_DUT_RECEIVE_MODE mode);
    static STISTATUS DutSiteDisableSysSyncBusLine   (UINT slot, SYNCBUS_LINE sysLine);
    static STISTATUS DutSiteReceiveSysSyncBusLine   (UINT slot, SYNCBUS_LINE sysLine);

	static STISTATUS SysSyncBusMasterEnable		    (UINT slot, SYNCBUS_LINE sysLine, SYNCBUS_LINE bpLine);
    static STISTATUS DriveSysSyncBusLine            (UINT slot, SYNCBUS_LINE sysLine, SYNCBUS_LINE bpLine);
    static STISTATUS DisableSysSyncBusLine          (UINT slot, SYNCBUS_LINE sysLine);
    static STISTATUS SysSyncBusSlaveEnable          (UINT slot, SYNCBUS_LINE sysLine);
    static STISTATUS ReceiveSysSyncBusLine          (UINT slot, SYNCBUS_LINE sysLine);

	static STISTATUS SyncBusMasterEnable            (UINT slot, SYNCBUS_LINE line, SBA_SYNC_SOURCE source = SBA_SS_CPU);
    static STISTATUS DriveBPSyncBusLine             (UINT slot, SYNCBUS_LINE line); 
    static STISTATUS SyncBusMasterDisable           (UINT slot, SYNCBUS_LINE line);
    static STISTATUS DisableBPSyncBusLine           (UINT slot, SYNCBUS_LINE line);
    static STISTATUS SyncBusSlaveEnable             (UINT slot, SYNCBUS_LINE line);
    static STISTATUS ReceiveBPSyncBusLine           (UINT slot, SYNCBUS_LINE line); 
    static STISTATUS SyncBusCPUTrigger              (UINT slot, SYNCBUS_LINE line);

    static STISTATUS GenerateSysSyncBusCPUTrigger   (SYNCBUS_LINE sysLine); 
    static BOOL      IsSyncBusTriggered             (UINT slot, SYNCBUS_LINE line);
    static STISTATUS ResetSyncBusTriggerDetect      (UINT slot,SYNCBUS_LINE line);
    static STISTATUS SyncBusTriggerSelect           (UINT slot, SYNCBUS_LINE line, SBA_TRIGGER trigger);
    static STISTATUS SeqTriggerDriveSysSyncBusLine  (SYNCBUS_LINE sysLine); 
    static STISTATUS SeqTriggerReceiveSysSyncBusLine(SYNCBUS_LINE sysLine);
	static STISTATUS SeqTriggerDriveSelect          (UINT slot, SBA_TRIGGER trigger, SYNCBUS_LINE line);
	static STISTATUS SeqTriggerDriveSelect          (UINT slot, SYNCBUS_LINE line);
    static STISTATUS ResetSeqTrigger                (UINT slot, SBA_TRIGGER trigger);
    static STISTATUS ResetSeqTrigger                (UINT slot, SYNCBUS_LINE sysLine);

	STISTATUS SyncBusDrive (UINT slot, unsigned short line);
	STISTATUS SyncBusDisconnectDrive (UINT slot, unsigned short line);
	STISTATUS SyncBusDisconnectReceive (UINT slot, unsigned short line);
	STISTATUS SyncBusReceive (UINT slot, unsigned short line);

    static BOOL      DetectEXBaseBoard      (UINT slot);
    static STEPREG   ReadSsbiFpgaRev        (UINT slot);

    // Internal
    STISTATUS        BoardInit              (UINT slot);
    STISTATUS        SyncBusInit            (UINT slot);
    BOOL             IsThis                 (UINT slot);
    StiSbaBoard*     GetBoard               (UINT slot);
    const char* GetTraceModule              (void) {return "Sba Driver API";}
    const char* GetTraceId                  (void) {return "Sba Driver";}
private:
};
#endif
