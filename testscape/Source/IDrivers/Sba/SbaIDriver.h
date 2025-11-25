/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef SbaIDriver_H
#define SbaIDriver_H

#include "SbaBoard.h"
#include "../GIDrivers.h"
#include "GSba.h"
// SBA and SSBA register symbols.
#define BOARD_ID                0x0000
#define INVENTORY_EEPROM        0x0001
#define INTERRUPT_ENABLE        0x0002
#define RESERVED1               0x0003
#define RESERVED2               0x0004
#define RESERVED3               0x0005
#define RESERVED4               0x0006
#define RESERVED5               0x0007
#define SBA_CONTROL_STATUS      0x0008
#define MEASURE_SELECT          0x0009
#define SYNCBUS_CONTROL         0x000A  // SBA
#define SYNCBUS_DRIVE_SELECT    0x000B  // SBA
#define SYNCBUS_CPU_TRIGGER     0x000C  // SBA
#define SYNCBUS_TMU_TRIGGER     0x000D  // SBA
#define SYNCBUS_TRIGGER_SELECT  0x000E  // SBA
#define SYNCBUS_TRIGGER_DETECT  0x000F  // SBA
#define SYNCBUS_TRIGGER_CONTROL 0x0010  // SBA
#define SYNCBUS_LVDS_DRIVE      0x0020  // SBA
#define ADC                     0x0021
#define TMU_MUX_CONTROL         0x0022  // SBA
#define BUS_RELAY_CONTROL       0x0023
#define MEASURE_RELAY_CONTROL   0x0024
// SSBA Registers
#define DUT_SYN_CTRL			0x000A  // SSBA
#define SSBA_H_VSLOT			0x0011
#define DVM_RELAY_CONTROL       0x0025  // SSBA
#define SSBA_BP_SYN_DIR         0x0040  //  "
#define SSBA_BP_SYN_CTRL        0x0041
#define SSBA_SYS_SYN_DIR        0x0042
#define SSBA_SYS_SYN_CTRL       0x0043
#define SSBA_SYS_SYN_SEL        0x0044
#define SSBA_SYS1_BP_SEL        0x0045
#define SSBA_SYS2_BP_SEL        0x0046
#define SSBA_SYS3_BP_SEL        0x0047
#define SSBA_SYS4_BP_SEL        0x0048
#define SSBA_SYS5_BP_SEL        0x0049
#define SSBA_SYS6_BP_SEL        0x004A
#define SSBA_SYS7_BP_SEL        0x004B
#define SSBA_SYS8_BP_SEL        0x004C
#define SSBA_BDIAG_ADDR         0x0080
#define SSBA_BDIAG_DATA         0x0081
#define SSBA_BDIAG_BCNT         0x0082
#define SSBA_WTO_ADDR           0x0083
#define SSBA_SYNC               0x0084
#define SSBA_DELAY              0x0085
// Slot 0 registers
#define DUT_BD_PROM1			0x0008
#define DUT_BD_PROM2			0x0009
#define DUT_SYN_CTRL			0x000A  // SSBA
// Board status bits.
#define DUT_SITE_OFF            0x0100
#define POWER_FAULT             0x0200
#define EXTERNAL_REFERENCE      0x0400

// Common to all board (GCA)
C_DRIVER_API IDRIVERS_API STEPREG   GetTestHeadBoardId (UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      SbaPowerUpFailed (void);

// Specific to SBA
C_DRIVER_API IDRIVERS_API void      SbaSetTIPLed    (BOOL on);
C_DRIVER_API IDRIVERS_API void      SbaSystemInit   (void);
             IDRIVERS_API void      SbaSystemInit   (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS SbaBoardInit    (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS SbaSyncBusInit  (UINT slot);
C_DRIVER_API IDRIVERS_API double    SbaPowerSupplyLevel (UINT slot,POWER_SUPPLY powerSupply); 
C_DRIVER_API IDRIVERS_API BOOL      SbaPowerCycled  (void);
C_DRIVER_API IDRIVERS_API BOOL      SbaDutSitePowerCycled (void);
C_DRIVER_API IDRIVERS_API BOOL      SbaIsDutSiteOff (void);
C_DRIVER_API IDRIVERS_API BOOL      SbaIsPowerFault (void);
C_DRIVER_API IDRIVERS_API BOOL      SbaIsExternalReferencePresent (void);
C_DRIVER_API IDRIVERS_API void      SbaInitDutSite  (void);
C_DRIVER_API IDRIVERS_API STEPREG   ReadInterfaceFpgaRev(UINT slot);

C_DRIVER_API IDRIVERS_API STISTATUS SbaSsbiSysSyncBusMasterEnable (UINT slot, SYNCBUS_LINE sysLine, SBA_SYNC_SOURCE source);
C_DRIVER_API IDRIVERS_API STISTATUS SbaSsbiSysSyncBusMasterDisable (UINT slot, SYNCBUS_LINE sysLine);
C_DRIVER_API IDRIVERS_API STISTATUS SbaSsbiSysSyncBusSlaveEnable (UINT slot, SYNCBUS_LINE sysLine);

C_DRIVER_API IDRIVERS_API STISTATUS SbaDutSiteSysSyncBusMasterEnable (UINT slot, SYNCBUS_LINE sysLine, SBA_DUT_RECEIVE_MODE mode);
C_DRIVER_API IDRIVERS_API STISTATUS SbaDutSiteSysSyncBusMasterDisable (UINT slot, SYNCBUS_LINE sysLine);
C_DRIVER_API IDRIVERS_API STISTATUS SbaDutSiteSysSyncBusSlaveEnable (UINT slot, SYNCBUS_LINE sysLine);

C_DRIVER_API IDRIVERS_API STISTATUS SbaSysSyncBusMasterEnable (UINT slot, SYNCBUS_LINE sysLine, SYNCBUS_LINE bpLine);
C_DRIVER_API IDRIVERS_API STISTATUS SbaSysSyncBusMasterDisable (UINT slot, SYNCBUS_LINE sysLine);
C_DRIVER_API IDRIVERS_API STISTATUS SbaSysSyncBusSlaveEnable (UINT slot, SYNCBUS_LINE sysLine);

C_DRIVER_API IDRIVERS_API STISTATUS SbaSyncBusMasterEnable  (UINT slot,SYNCBUS_LINE line, SBA_SYNC_SOURCE source);
C_DRIVER_API IDRIVERS_API STISTATUS SbaSyncBusMasterDisable (UINT slot,SYNCBUS_LINE line);
C_DRIVER_API IDRIVERS_API STISTATUS SbaSyncBusSlaveEnable   (UINT slot,SYNCBUS_LINE line);

C_DRIVER_API IDRIVERS_API STISTATUS SbaSyncBusCPUTrigger    (UINT slot,SYNCBUS_LINE line);
C_DRIVER_API IDRIVERS_API BOOL      SbaIsSyncBusTriggered   (UINT slot,SYNCBUS_LINE line);
C_DRIVER_API IDRIVERS_API STISTATUS SbaResetSyncBusTriggerDetect (UINT slot,SYNCBUS_LINE line);
C_DRIVER_API IDRIVERS_API STISTATUS SbaSyncBusTriggerSelect  (UINT slot,SYNCBUS_LINE line, SBA_TRIGGER trigger);
C_DRIVER_API IDRIVERS_API STISTATUS SbaISyncBusTriggerSelect (UINT slot, SYNCBUS_LINE line, SBA_TRIGGER trigger);
C_DRIVER_API IDRIVERS_API STISTATUS SsbaISyncBusTriggerSelect(UINT slot, SYNCBUS_LINE line);
C_DRIVER_API IDRIVERS_API STISTATUS SbaSeqTriggerDriveSelect (UINT slot,SBA_TRIGGER trigger, SYNCBUS_LINE line);
C_DRIVER_API IDRIVERS_API STISTATUS SbaISeqTriggerDriveSelect(UINT slot, SBA_TRIGGER trigger, SYNCBUS_LINE line);
C_DRIVER_API IDRIVERS_API STISTATUS SsbaISeqTriggerDriveSelect(UINT slot, SYNCBUS_LINE sysLine);
C_DRIVER_API IDRIVERS_API STISTATUS SbaResetSeqTrigger      (UINT slot,SBA_TRIGGER trigger);
C_DRIVER_API IDRIVERS_API STISTATUS SsbaResetSeqTrigger     (UINT slot,  SYNCBUS_LINE sysline);
C_DRIVER_API IDRIVERS_API BOOL      SsbaDetectEXBaseBoard   (UINT slot);
C_DRIVER_API IDRIVERS_API STEPREG   SsbaReadSsbiFpgaRev     (UINT slot);

extern STISTATUS SbaSetCalBusRelay          (UINT slot, SBA_CAL_RELAY_SET set,            SBA_RELAY_STATE command);
extern STISTATUS SsbaSetDVMRelay            (UINT slot, SSBA_DVM_RELAY_SET set,           SBA_RELAY_STATE command);
extern STISTATUS SbaSetDVMRelay             (UINT slot, SBA_DVM_RELAY_SET set,            SBA_RELAY_STATE command);
extern STISTATUS SbaSetAnalogBusRelay       (UINT slot, SBA_ANALOG_RELAY_SET set,         SBA_RELAY_STATE command);
extern STISTATUS SbaSetAnalogBusMeasureRelay(UINT slot, SBA_ANALOG_MEASURE_RELAY_SET set, SBA_RELAY_STATE command);
extern STISTATUS SbaSetPmuCalRelay          (UINT slot, SBA_PMU_CAL_RELAY_SET set,        SBA_RELAY_STATE command);
extern STISTATUS SbaSetKelvinRelay          (UINT slot, SBA_KELVIN_SET set,               SBA_RELAY_STATE command);

extern STISTATUS SbaConnectDVMVoltage       (UINT slot);
extern STISTATUS SbaConnectDVMCurrent       (UINT slot);
extern STISTATUS SbaConnectSysAnalog        (MULTI_CAGE cages, ABUS_LINE line);
extern STISTATUS SbaConnectDutAnalog        (MULTI_CAGE cages, ABUS_LINE line);
extern STISTATUS SbaConnectRF16Analog		(ABUS_LINE line);
extern STISTATUS SbaDisconnectDVM           (void);
extern STISTATUS SbaDisconnectSysAnalog     (ABUS_LINE line);
extern STISTATUS SbaDisconnectSysAnalog     (MULTI_CAGE cages, ABUS_LINE line);
extern STISTATUS SbaDisconnectDutAnalog     (MULTI_CAGE cages, ABUS_LINE line);
extern STISTATUS SbaDisconnectDutAnalog     (ABUS_LINE line);
extern STISTATUS SbaDisconnectRF16Analog	(ABUS_LINE line);
extern STISTATUS SbaSetAnalogToCalRelayState(UINT slot, ABUS_LINE line, CAL_BUS_LINE calLine, SBA_RELAY_STATE state);

extern STISTATUS SbaGotoStoredState         (UINT slots, const SbaHardwareStatus& storedState);
extern STISTATUS SbaTestAndUpdateState      (UINT slots,       SbaHardwareStatus& testState);
extern STISTATUS TesterGotoStoredState      (const TesterStatus& storedState);
extern STISTATUS TesterTestAndUpdateState   (      TesterStatus& testState);

extern void      SbaAddSyncBusConnection    (UINT slot, SYNCBUS_LINE line, SyncBusConnectionState& connection);
extern void      SbaRemoveSyncBusConnection (UINT slot, SYNCBUS_LINE line, SyncBusConnectionState& connection);
extern void      SbaAddAnalogBusConnection  (UINT slot,    ABUS_LINE line, AnalogBusConnectionState& connection);
extern void      SbaRemoveAnalogBusConnection(UINT slot,   ABUS_LINE line, AnalogBusConnectionState& connection);

extern BOOL                 SbaIsSba                (UINT slot);    // Either Sba or Ssba
extern BOOL                 SbaIsSsba               (UINT slot);
extern BOOL                 SbaIsNotSsba            (UINT slot);    // Sba but not Ssba
extern BOOL                 SbaIsSbc                (UINT slot);
#ifdef __cplusplus
extern StiSsbaBoard*        SsbaGetTestHeadBoard    (UINT slot);
extern StiSbaBoard*         SbaGetTestHeadBoard     (UINT slot);
extern StiTesterBoard*      SbbGetTestHeadBoard     (UINT slot);
extern StiSequencerBoard*   SeqGetTestHeadBoard     (UINT slot);
extern StiTestHeadBoard*    SbcGetTestHeadBoard     (UINT slot);
#endif

//double MeasurePowerSupply (POWER_SUPPLY);
//Syncbus functions.
#endif
