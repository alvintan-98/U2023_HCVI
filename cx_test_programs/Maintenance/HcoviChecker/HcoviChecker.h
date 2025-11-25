/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */
#pragma once
#include "GOemTester.h"
#include "Hcovi/HcoviBoardEnums.h"


#ifndef HCOVI_CHECKER_H
#define HCOVI_CHECKER_H

#define REVISION "1"
#define LAST_COMPILE __DATE__

#define METER_BOX 22
#define HCOVICHK_AUTONUM        -10000

extern bool			g_passFlag;

extern bool Get_FactoryTestMode (void);
extern CCV_STATE InitializeHcoviChecker  (UINT slot);
extern bool TestEEProm				(UINT slot);
extern bool TestThermometer			(UINT slot);
extern bool TestFPGA				(UINT slot);
extern bool TestDiagRegisters		(UINT slot);
extern bool TestFIFO				(UINT slot);
extern bool TestADCRef				(UINT slot);
extern bool Test_GateOnOff			(UINT slot);
extern bool Test_ForceV_MeasV		(UINT slot);
extern bool Test_ForceV_MeasV_DVM	(UINT slot);
extern bool Test_ForceV_MeasV_Irange(UINT slot);
extern bool Test_MeasAverageVoltage	(UINT slot);
extern bool Test_MeasV_Chan_to_Chan	(UINT slot);
extern bool Test_MeasAverageDiff	(UINT slot);
extern bool Test_MeasV_Ranges		(UINT slot);
extern bool Test_ForceV_MeasZeroI	(UINT slot);
extern bool Test_ForceI_MeasI		(UINT slot);
extern bool Test_ForceI_MeasI_DVM	(UINT slot);
extern bool Test_MeasAverageCurrent	(UINT slot);
extern bool Test_VClamps			(UINT slot);
extern bool Test_IClamps			(UINT slot);
extern bool Test_SyncBus			(UINT slot);
extern bool Test_CalRelay			(UINT slot);
extern bool Test_AnalogBusRelay		(UINT slot);
extern bool Test_ClampAlarm			(UINT slot);
extern bool Test_Compensation		(UINT slot);
extern bool Test_ParallelBus		(UINT slot);
extern bool Test_Imon				(UINT slot);

extern void CleanupChecker			(UINT slot);

/*   Utilities  */
extern const char* GetRangeString   (HCOVI_RANGES range);
extern const char* GetCompTimeString(HCOVI_COMP_TIME range);
extern const char* GetCompGainString(HCOVI_COMP_GAIN1 range);
extern void Set_Meter_Config_HCOVI(HCOVI_RANGES range_enum);

#endif
