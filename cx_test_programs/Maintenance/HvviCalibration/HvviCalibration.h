/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#pragma once
#include "DcvMeter.h"
#include "Hvvi/HvviBoard.h"

#define METER_BOX 22
#define HVVICAL_AUTONUM -10000

extern bool g_passFlag;

extern bool InitializeCal           (UINT slot);
extern bool CalCMR                  (UINT slot);
extern bool CalForceVoltage         (UINT slot);
extern bool CalMeasureVoltage       (UINT slot);
extern bool CalForceCurrent         (UINT slot);
extern bool CalSmallForceCurrent    (UINT slot);
extern bool CalMeasureCurrent       (UINT slot);
extern bool CalSmallMeasureCurrent  (UINT slot);
extern bool CalTransientDetect      (UINT slot);
extern bool CalZCurrentOffset       (UINT slot);
extern CCV_STATE CleanupCal         (UINT slot);
// Utilities
extern double CalculateGain         (double range, double averageDiff);
extern const char* GetRangeString   (HVVI_RANGES range);
extern const char* GetRailsString   (HVVI_POWER_RAIL rail);
extern void ConnectVCalRelayToMeter (UINT slot, UINT pin);
extern void ConnectICalRelayToMeter (UINT slot, UINT pin);
extern void OpenCalRelay            (UINT slot, UINT pin);
extern double MeterMeasureVoltage   (HVVI_RANGES range, double nplc = 0.0);
extern double MeterMeasureCurrent   (HVVI_RANGES range, double nplc = 0.0);
extern DcvMeter::Measure_Range getDmmRange (HVVI_RANGES hvviRange);
extern void ConfigMeterMeasureVoltage      (HVVI_RANGES range, double nplc = 0.0);
extern void ConfigMeterMeasureCurrent      (HVVI_RANGES range, double nplc = 0.0);
extern double MeterMeasure          ();
extern void MeterSetVoltageRange    (HVVI_RANGES range, double nplc = 0.0);

typedef struct
{
    double offest_gain_array[HVVI_PINS];
} OFFEST_GAIN_ARRAY;
