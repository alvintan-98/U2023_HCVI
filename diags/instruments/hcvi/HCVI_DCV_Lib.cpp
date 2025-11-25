/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_DCV_Lib.cpp
//
// Purpose: HCVI code for OnLibraryLoad and OnLibraryUnload
//
///////////////////////////////////////////////////////////////////////////

#include "check/HCVI_PowerMonitor.h"
#include "check/HCVI_RegisterTest.h"
#include "check/HCVI_EventBus.h"
#include "check/HCVI_BusAccess.h"
#include "check/HCVI_GateTest.h"
#include "check/HCVI_MeasureVoltage.h"
#include "check/HCVI_ForceVoltage.h"
#include "check/HCVI_Bandwidth.h"
#include "check/HCVI_RelayTests.h"
#include "check/HCVI_CurrentClamp.h"
#include "check/HCVI_VoltageClamp.h"
#include "check/HCVI_VoltageMonitor.h"
#include "check/HCVI_CurrentMonitor.h"
#include "check/HCVI_FvMvFloat.h"
#include "check/HCVI_Alarm.h"
#include "check/HCVI_RelayCount.h"
#include "check/HCVI_Credit.h"
#include "check/HCVI_CurrentLimiter.h"
#include "check/HCVI_Noise.h"
#include "check/HCVI_MemoryBIST.h"
#include "check/HCVI_MemoryTest.h"
#include "check/HCVI_30APowerDomain.h"
#include "check/HCVI_DutIO.h"
#include "check/HCVI_AmmeterCompensation.h"
#include "common/HCVI_CalfileTasks.h"
#include "common/HCVI_HVAuthzd.h"
#include "common/HCVI_LBPresent.h"
#include "common/HCVI_Safety.h"
#include "common/HCVI_TemperatureMonitor.h"
#include "common/HCVI_Cleanup.h"
#include "common/HCVI_ForceVoltageMeasureVoltage.h"
#include "common/HCVI_ForceCurrentMeasureCurrent.h"
#include "common/HCVI_Resistor.h"
#include "common/HCVI_Rail.h"                 
#include "verify/HCVI_FullLoad.h"
// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is
// called from the Dispatcher, when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
    // ======================================
    // Checker tasks
    // ======================================

    taskFactory.Register<HCVI_PowerMonitor>                     ("HCVI_PowerMonitor");
    taskFactory.Register<HCVI_RegisterTest>                     ("HCVI_RegisterTest");
    taskFactory.Register<HCVI_EventBus>                         ("HCVI_EventBus");
    taskFactory.Register<HCVI_BusAccess>                        ("HCVI_BusAccess");
    taskFactory.Register<HCVI_GateTest>                         ("HCVI_GateTest");
    taskFactory.Register<HCVI_MeasureVoltage>                   ("HCVI_MeasureVoltage");
    taskFactory.Register<HCVI_ForceVoltage>                     ("HCVI_ForceVoltage");
    taskFactory.Register<HCVI_Safety>                           ("HCVI_Safety");
    taskFactory.Register<HCVI_TemperatureMonitor>               ("HCVI_TemperatureMonitor");
    taskFactory.Register<HCVI_Bandwidth>                        ("HCVI_Bandwidth");
    taskFactory.Register<HCVI_RelayTests>                       ("HCVI_RelayTests");
    taskFactory.Register<HCVI_VoltageClamp>                     ("HCVI_VoltageClamp");
    taskFactory.Register<HCVI_CurrentClamp>                     ("HCVI_CurrentClamp");
    taskFactory.Register<HCVI_FvMvFloat>                        ("HCVI_FvMvFloat");
    taskFactory.Register<HCVI_VoltageMonitor>                   ("HCVI_VoltageMonitor");
    taskFactory.Register<HCVI_CurrentMonitor>                   ("HCVI_CurrentMonitor");
    taskFactory.Register<HCVI_Alarm>                            ("HCVI_Alarm");
    taskFactory.Register<HCVI_RelayCount>                       ("HCVI_RelayCount");
    taskFactory.Register<HCVI_Credit>                           ("HCVI_Credit");
    taskFactory.Register<HCVI_CurrentLimiter>                   ("HCVI_CurrentLimiter");
    taskFactory.Register<HCVI_Noise>                            ("HCVI_Noise");
    taskFactory.Register<HCVI_DdrBistTest>                      ("HCVI_DdrBistTest");
    taskFactory.Register<HCVI_DdrMemoryTest>                    ("HCVI_DdrMemoryTest");
    taskFactory.Register<HCVI_30APowerDomain>                   ("HCVI_30APowerDomain");
    taskFactory.Register<HCVI_DutIO>                            ("HCVI_DutIO");
    taskFactory.Register<HCVI_AmmeterCompensation>              ("HCVI_AmmeterCompensation");

    // ======================================
    // Common tasks
    // ======================================
    taskFactory.Register<HCVI_LoadCal>                          ("HCVI_LoadCal");
    taskFactory.Register<HCVI_LoadDefaultCal>                   ("HCVI_LoadDefaultCal");
    taskFactory.Register<HCVI_ForceVoltageMeasureVoltage>       ("HCVI_ForceVoltageMeasureVoltage");
    taskFactory.Register<HCVI_ForceCurrentMeasureCurrent>       ("HCVI_ForceCurrentMeasureCurrent");
    taskFactory.Register<HCVI_Resistor>                         ("HCVI_Resistor");
    taskFactory.Register<HCVI_Rail>                             ("HCVI_Rail");
    taskFactory.Register<HCVI_SaveCal>                          ("HCVI_SaveCal");
    taskFactory.Register<HCVI_HVAuthzdEnable>                   ("HCVI_HVAuthzdEnable");
    taskFactory.Register<HCVI_HVAuthzdDisable>                  ("HCVI_HVAuthzdDisable");
    taskFactory.Register<HCVI_LBPresentBypass>                  ("HCVI_LBPresentBypass");
    taskFactory.Register<HCVI_LBPresentReset>                   ("HCVI_LBPresentReset");
    taskFactory.Register<HCVI_Cleanup>                          ("HCVI_Cleanup");

    // ======================================
    // Verify Only tasks
    // ======================================
    taskFactory.Register<HCVI_FullLoad>                         ("HCVI_FullLoad");

    // ======================================
    // EDVT tasks
    // ======================================
    
    return true;
}

// ---------------------------------------------------------------------------

// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
    return true;
}

// ---------------------------------------------------------------------------
