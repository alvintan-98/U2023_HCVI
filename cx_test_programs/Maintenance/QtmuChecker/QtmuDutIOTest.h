#pragma once
/*************************************************************************\
* (c) Copyright 2009-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
//***************************************************************
//
//  Module : QtmuDutIoTest.h
//  Purpose: Header file for QtmuDutIoTest.cpp
//
//  This file is used in both qtmu_ck and connect_ck,
//  any changes need to be tested in both.
//
//***************************************************************
#include "Qtmu/QtmuBoard.h"

#ifdef WIN32
#define QTMU_DUTIO_OVI_CHANNEL              1 /* DVI channel used in chicklet tests */
#else
#define QTMU_DUTIO_OVI_CHANNEL              2 /* OVI channel used in chicklet tests */
#endif
#define QTMU_DUTIO_CHICKLET_DELAY            20 /* mSec */
#define QTMU_CHECKER_OVI_RELAY_DELAY          5 /* mSec */
#define QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY    5 /* mSec */

//
// Chicklet tests
//

#define QTMU_CHICKLET_OPEN_CIRCUIT_CURRENT   (30E-6)
#define QTMU_CHICKLET_OPEN_CIRCUIT_VCLAMP    (4.0)

#define QTMU_CHICKLET_VCCMAX                (3.6)
#define QTMU_CHICKLET_VCCNOM                (3.3)
#define QTMU_CHICKLET_VCCMIN                (3.2)
#define QTMU_CHICKLET_BUFFER_VCLAMP_HI      (QTMU_CHICKLET_VCCMAX + 0.2)
#define QTMU_CHICKLET_BUFFER_VCLAMP_LO      (0.0 - 0.2)
#define QTMU_CHICKLET_BUFFER_CURRENT        (20.0E-3)
#define QTMU_CHICKLET_BUFFER_SRCRES         (5.0)
#define QTMU_CHICKLET_BUFFER_SRCRES_VDROP   (QTMU_CHICKLET_BUFFER_SRCRES * QTMU_CHICKLET_BUFFER_CURRENT)

#define QTMU_CHICKLET_BUFFER_VOL_MIN   (0.0 + 0.2 * QTMU_CHICKLET_BUFFER_SRCRES_VDROP)
#define QTMU_CHICKLET_BUFFER_VOL_TGT   (0.0 + 1.0 * QTMU_CHICKLET_BUFFER_SRCRES_VDROP)
#define QTMU_CHICKLET_BUFFER_VOL_MAX   (0.0 + 5.0 * QTMU_CHICKLET_BUFFER_SRCRES_VDROP)

#define QTMU_CHICKLET_BUFFER_VOH_MIN   (QTMU_CHICKLET_VCCMIN - 5.0 * QTMU_CHICKLET_BUFFER_SRCRES_VDROP)
#define QTMU_CHICKLET_BUFFER_VOH_TGT   (QTMU_CHICKLET_VCCNOM - 1.0 * QTMU_CHICKLET_BUFFER_SRCRES_VDROP)
#define QTMU_CHICKLET_BUFFER_VOH_MAX   (QTMU_CHICKLET_VCCMAX - 0.2 * QTMU_CHICKLET_BUFFER_SRCRES_VDROP)

// Use the same ranges and clamp value as qtmu_cal:
#define QTMU_CHICKLET_LEAKAGE_IRANGE            (0.050)		/*  50mA range */
#define QTMU_CHICKLET_LEAKAGE_ICLAMP            (0.050)     /*  50mA */
#define QTMU_CHICKLET_LEAKAGE_SETTLE_TIME       (20)        /*  20ms */
#define QTMU_CHICKLET_LEAKAGE_TGT               (0.0)
#define QTMU_CHICKLET_LEAKAGE_MAX               (0.004)     /*  4mA */
#define QTMU_CHICKLET_LEAKAGE_MIN               (-0.004)    /* -4mA */

#define QTMU_CHICKLET_LOWV_CAL_SIGNAL_HI     (2.5)
#define QTMU_CHICKLET_LOWV_CAL_SIGNAL_LO     (0.3)
#define QTMU_CHICKLET_LOWV_CAL_SIGNAL_MARGIN (0.6)

#define QTMU_CHICKLET_LOWV_LEAKAGE_VOLTAGES  \
  QTMU_CHICKLET_LOWV_CAL_SIGNAL_HI + QTMU_CHICKLET_LOWV_CAL_SIGNAL_MARGIN, \
  QTMU_CHICKLET_LOWV_CAL_SIGNAL_HI, \
  0.0,                              \
  QTMU_CHICKLET_LOWV_CAL_SIGNAL_LO, \
  QTMU_CHICKLET_LOWV_CAL_SIGNAL_LO - QTMU_CHICKLET_LOWV_CAL_SIGNAL_MARGIN

#define     CHICKLET_02_LEAKAGE_NOT_DEBUGGED_YET 1
#if         CHICKLET_02_LEAKAGE_NOT_DEBUGGED_YET

#define QTMU_CHICKLET_HIGHV_LEAKAGE_VOLTAGES \
  QTMU_CHICKLET_LOWV_LEAKAGE_VOLTAGES

#else  /* ! CHICKLET_02_LEAKAGE_NOT_DEBUGGED_YET */

#define QTMU_CHICKLET_HIGHV_CAL_SIGNAL_HI     ( 10.0)
#define QTMU_CHICKLET_HIGHV_CAL_SIGNAL_LO     (-10.0)
#define QTMU_CHICKLET_HIGHV_CAL_SIGNAL_MARGIN (  6.0)

#define QTMU_CHICKLET_HIGHV_LEAKAGE_VOLTAGES \
  QTMU_CHICKLET_HIGHV_CAL_SIGNAL_HI + QTMU_CHICKLET_HIGHV_CAL_SIGNAL_MARGIN, \
  QTMU_CHICKLET_HIGHV_CAL_SIGNAL_HI,                                         \
  QTMU_CHICKLET_LOWV_LEAKAGE_VOLTAGES,                                       \
  QTMU_CHICKLET_HIGHV_CAL_SIGNAL_LO,                                         \
  QTMU_CHICKLET_HIGHV_CAL_SIGNAL_LO - QTMU_CHICKLET_HIGHV_CAL_SIGNAL_MARGIN

#endif /* ! CHICKLET_02_LEAKAGE_NOT_DEBUGGED_YET */

//
// DUT IO (Interconnect) test
//

// The chicklet is still in the circuit,
// so use the same leakage limits as the Chicklet test
#define QTMU_DUTIO_VOLTAGE                  (2.5)
#define QTMU_DUTIO_ICLAMP                   (100E-3)
#define QTMU_DUTIO_OPEN_LEAKAGE_IRANGE      (QTMU_CHICKLET_LEAKAGE_IRANGE)
#define QTMU_DUTIO_OPEN_LEAKAGE_ICLAMP      (QTMU_CHICKLET_LEAKAGE_ICLAMP)

#define QTMU_DUTIO_DIRECT_TRACE_RESISTANCE_TGT  ( 4.0)
#define QTMU_DUTIO_DIRECT_TRACE_RESISTANCE_MIN  ( 1.0)
#define QTMU_DUTIO_DIRECT_TRACE_RESISTANCE_MAX  ( 9.0)

#define QTMU_DUTIO_DIRECT_RESISTANCE_TGT (QTMU_CHECKER_TGT_DIRECT_IMPEDANCE + QTMU_DUTIO_DIRECT_TRACE_RESISTANCE_TGT)
#define QTMU_DUTIO_DIRECT_RESISTANCE_MIN (QTMU_CHECKER_MIN_DIRECT_IMPEDANCE + QTMU_DUTIO_DIRECT_TRACE_RESISTANCE_MIN)
#define QTMU_DUTIO_DIRECT_RESISTANCE_MAX (QTMU_CHECKER_MAX_DIRECT_IMPEDANCE + QTMU_DUTIO_DIRECT_TRACE_RESISTANCE_MAX)

#define QTMU_DUTIO_OPEN_LEAKAGE_TGT             (QTMU_CHICKLET_LEAKAGE_TGT)
#define QTMU_DUTIO_OPEN_LEAKAGE_MAX             (QTMU_CHICKLET_LEAKAGE_MAX)
#define QTMU_DUTIO_OPEN_LEAKAGE_MIN             (QTMU_CHICKLET_LEAKAGE_MIN)

// Direct path
#define QTMU_CHECKER_TGT_DIRECT_IMPEDANCE  52.5
#define QTMU_CHECKER_MIN_DIRECT_IMPEDANCE  49.0 
#define QTMU_CHECKER_MAX_DIRECT_IMPEDANCE  56.0

bool Qtmuck_LoadboardID_Test(UINT slot);
bool Qtmuck_Chicklet_Circuit_Test(UINT slot);
bool Qtmuck_DutIO_Interconnect_Test(int slot);
bool QTMPXck_DutIO_Interconnect_Test(int slot); 
bool DelayValidation(int slot);
bool BusyValidation(int slot);
bool ErrorValidation(int slot);

enum eQtmuDcv_SelfTestWaveformDCMode {
  QtmuDcv_SelfTestHighCurrent = SelfTestHighCurrent,
  QtmuDcv_SelfTestHighVoltage = SelfTestHighVoltage,
  QtmuDcv_SelfTestLowVoltage  = SelfTestLowVoltage,
  QtmuDcv_SelfTestLoadboard,
  QtmuDcv_SelfTestDisconnect
};

void QtmuDcv_SelfTestControl(UINT slot, eQtmuDcv_SelfTestWaveformDCMode relaySelect, UINT outSelect);

////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////
// Moved here from QtmuDcv.h

//
// enum's for QtmuChicklet_SetPort();

enum QTMU_Buffer_OnOff { Buffer_Off, Buffer_On };
enum QTMU_Ovi_OnOff    { Ovi_Off,    Ovi_On   };

// For Cal:
void QtmuChicklet_ConnectOvi(UINT InstSlot);
void QtmuChicklet_Disconnect(UINT InstSlot);

// For checker:
void QtmuChicklet_SetPort(UINT InstSlot,
   QTMU_Buffer_OnOff bufferOE,
   QTMU_Buffer_OnOff bufferFets,
   QTMU_Ovi_OnOff    oviFets);

