/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */
#include "AwgHsb/AwgHsbIDriver.h"

#define	HP34401_ADDR		22
#define METER_BOX		22
#define REVISION "1.00.00"
#define LAST_COMPILE __DATE__
#define AWGHSBCAL_AUTONUM -10000 // Datalog update for OSI, SPR 117197, Chuck Brooks, 12/7/07
const int AWGHSB_CHANS_PER_BOARD = 2; // Datalog update for OSI, SPR 117197, Chuck Brooks, 12/7/07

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

// Prototypes of functions in Characterize.cpp
BOOL CharacterizeLoadResistancesOfCoaxOutputs(UINT slot, UINT pin, StiAwgHsbCalibration *cal);
BOOL CharacterizeFullScaleVoltage (UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_FILTER filter, AWGHSB_ATTENUATION_TYPE inputAttenuation, 
								   AWGHSB_ATTENUATION_TYPE outputAttenuation, AWGHSB_CONN_TYPE connect, AWGHSB_CAL_POINT_TYPE point);
BOOL CharacterizeCompDacGain (UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_ATTENUATION_TYPE inputAttenuation, AWGHSB_ATTENUATION_TYPE outputAttenuation, AWGHSB_CONN_TYPE connect);
BOOL CharacterizeSymmetryCompDacCode (UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_FILTER filter, AWGHSB_ATTENUATION_TYPE inputAttenuation, 
									  AWGHSB_ATTENUATION_TYPE outputAttenuation, AWGHSB_CONN_TYPE connect, AWGHSB_CAL_POINT_TYPE point);
BOOL CharacterizeOffsetVoltage (UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_FILTER filter, AWGHSB_ATTENUATION_TYPE inputAttenuation,
								AWGHSB_ATTENUATION_TYPE outputAttenuation, AWGHSB_CONN_TYPE connect, AWGHSB_CAL_POINT_TYPE point);
BOOL CharacterizeDcVoltage (UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_ATTENUATION_TYPE outputAttenuation, AWGHSB_CONN_TYPE connect, 
							AWGHSB_CAL_POINT_TYPE point);
double AttenuateValue(double value, AWGHSB_ATTENUATION_TYPE attenuation);
double Interpolate(double inval, double inCoef0, double inCoef1, double outCoef0, double outCoef1);
double CorrectMeasuredOutputVoltageForLoadResistance(UINT pin, StiAwgHsbCalibration *cal, AWGHSB_CONN_TYPE connect, double measuredOutputVoltage);

