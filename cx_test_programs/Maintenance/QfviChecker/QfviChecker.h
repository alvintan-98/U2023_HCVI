#pragma once
/*************************************************************************\
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// =========================================================================
// Qfvi Checker Test Program file
// ========================================================================= 
// 20110707   SPR 136087 vkurkchi
//    ovi->g_pmu and meterMan->g_dcv_meter conversion
// 20110622 - SPR 135749 vkurkchi
//    test_method to testscape refactor
// 20110526 - SPR 135355 vkurkchi
//    File created
////////////////////////////////////////////////////////////

#include "GOemTester.h"   // for CCV_STATE

extern BOOL InitializeMeter(void);

CCV_STATE CheckerCleanUp( UINT Slot);
CCV_STATE CheckerInit( UINT Slot );
CCV_STATE ClampAlarmTest( UINT slot );
CCV_STATE DiagnosticRegisterTest( UINT slot);
CCV_STATE EEPromTest( UINT slot );
CCV_STATE InitState( UINT Slot );
CCV_STATE EndState( UINT Slot );
CCV_STATE FifoTest( UINT slot );
CCV_STATE ForceCurrentMeasCurrent( UINT slot );
CCV_STATE FpgaIdTest( UINT slot );
CCV_STATE GateOnOffTest( UINT slot );
CCV_STATE IClampTest( UINT slot );
CCV_STATE InterlockFanTest( UINT slot );
CCV_STATE MeasureVrangeTest( UINT slot );
CCV_STATE PrePowerTest( UINT slot );
CCV_STATE RailTest( UINT slot );
CCV_STATE TemperatureTest( UINT slot );
CCV_STATE VclampAutoTest( UINT slot );
CCV_STATE VclampTest( UINT slot );
CCV_STATE VmonitorTest( UINT slot );
CCV_STATE BandwidthTest( UINT slot );
CCV_STATE CalRelayDVMTest( UINT slot );
CCV_STATE CalRelayTest( UINT slot );
CCV_STATE CalResRelayTest( UINT slot );
CCV_STATE CompensationTest( UINT slot );
CCV_STATE CreditCheck( UINT slot );
CCV_STATE DutIoTest( UINT slot );
CCV_STATE ContactResistance( UINT slot );
CCV_STATE Resistance( UINT slot );
CCV_STATE ForceCurrentMeasCurrentCalR( UINT slot );
CCV_STATE ForceCurrentMeasCurrentChanToChan( UINT slot );
CCV_STATE ForceCurrentMeasCurrentDVM( UINT slot );
CCV_STATE ForceCurrentMeasCurrentOVI( UINT slot );
CCV_STATE ForceVMeasureVAutoTest( UINT slot );
CCV_STATE ForceVMeasureVDvmTest( UINT slot );
CCV_STATE ForceVMeasureVFloatTest( UINT slot );
CCV_STATE ForceVMeasureVIrangeTest( UINT slot );
CCV_STATE ForceVMeasureVTest( UINT slot );
CCV_STATE ForceVMeasZeroITest( UINT slot );
CCV_STATE ForceVoltageCurrent1P5Continuious( UINT slot );
CCV_STATE FullLoadTest( UINT slot );
CCV_STATE IClampChanToChan( UINT slot );
CCV_STATE IclampFuncTest( UINT slot );
CCV_STATE ImonitorTest( UINT slot );
CCV_STATE MeasAverageCurrent( UINT slot );
CCV_STATE MeasAverageVoltage( UINT slot );
CCV_STATE MeasureFilterTest( UINT slot );
CCV_STATE NoiseTest( UINT slot );
CCV_STATE ParallelIshareTest( UINT slot );
CCV_STATE ParallelIshareTestQFVIx( UINT slot );
CCV_STATE SyncBusTest( UINT slot );
CCV_STATE SmartMatrixTest( UINT slot );
CCV_STATE TransientDetectTest( UINT slot );
CCV_STATE CurrentLimiterTest( UINT slot );

