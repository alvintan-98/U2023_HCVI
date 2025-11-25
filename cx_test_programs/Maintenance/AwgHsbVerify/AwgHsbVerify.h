/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */
#include "resource.h"
#include "AwgHsb/AwgHsbIDriver.h"

#define	HP34401_ADDR		22
#define METER_BOX		22
#define REVISION "1.00.00"
#define LAST_COMPILE __DATE__
#define AWGHSBVRF_AUTONUM -10000 // Datalog update for OSI, SPR 117030, Chuck Brooks, 10/31/07
const int AWGHSB_CHANS_PER_BOARD = 2; // Datalog update for OSI, SPR 117030, Chuck Brooks, 10/31/07

extern CCV_STATE g_ccvStatus;

extern UINT g_firstBoardSlot;
extern UINT g_slot;
extern UINT g_sbaSlot,g_pmuSlot;
extern BOOL g_factoryTestMode;
extern bool g_passFlag;
extern bool g_initialized;
extern bool g_loadboard_and_power_ok;

extern UINT g_pmuChan1;
extern UINT g_pmuChan2;
extern bool g_sysPhx;

extern UINT GetSlotNumber(void);

// Prototypes of functions in Verify.cpp
bool CharacterizeLoadResistancesOfCoaxOutputs(UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText);
bool VerifyWaveformAt0Offset(UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_FILTER filter, AWGHSB_CONN_TYPE connect, AWGHSB_CONN_TYPE connectLast);
bool VerifyOffsetAt0Wfm(UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_FILTER filter, AWGHSB_CONN_TYPE connect, AWGHSB_CONN_TYPE connectLast);
bool VerifyOffsetAndWfm(UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_FILTER filter, AWGHSB_CONN_TYPE connect, AWGHSB_CONN_TYPE connectLast);
bool VerifyDcMode(UINT slot, UINT pin, char *DlogText, AWGHSB_FILTER filter, AWGHSB_CONN_TYPE connect, AWGHSB_CONN_TYPE connectLast);
double CorrectMeasuredOutputVoltageForLoadResistance(UINT pin, StiAwgHsbCalibration *cal, AWGHSB_CONN_TYPE connect, double measuredOutputVoltage);

