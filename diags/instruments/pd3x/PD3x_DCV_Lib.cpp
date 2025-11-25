///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2020 by Cohu Inc, Milpitas, California.                  //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    Cohu reserves all rights, title and interest with respect          //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Hossein Moghadam
// Module : PD3x_DCV_Lib.cpp
// Created: 02/10/2020
// Description:
//             PD3x code for OnLibraryLoad and OnLibraryUnload.
//
// History:
//           02/10/2020   -hmoghada- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "check/PD3x_RegisterTest.h"
#include "check/PD3x_PowerMonitor.h"
#include "check/PD3x_EventBus.h"
#include "check/PD3x_BusAccess.h"
#include "check/PD3x_MemoryTests.h"
#include "check/PD3x_InterConnection.h"
#include "check/PD3x_CalDac.h"
#include "check/PD3x_AdcPath.h"
#include "check/PD3x_AdcNoise.h"
#include "check/PD3x_AdcSampleRate.h"
#include "check/PD3x_MeasureCurrentChk.h"
#include "check/PD3x_DutIO.h"
#include "check/PD3x_TemperatureTests.h"
#include "check/PD3x_LeakageTests.h"
#include "check/PD3x_ComparatorChk.h"
#include "verify/PD3x_Tmu.h"
#include "verify/PD3x_ConnectionResistance.h"
#include "verify/PD3x_Capacitance.h"
#include "common/PD3x_MasterDac.h"
#include "common/PD3x_BasicTasks.h"
#include "common/PD3x_CalfileTask.h"
#include "common/PD3x_CalResistors.h"
#include "common/PD3x_MeasureVoltage.h"
#include "common/PD3x_ForceVoltage.h"
#include "common/PD3x_MeasureCurrent.h"
#include "common/PD3x_CurrentLoad.h"
#include "common/PD3x_Comparator.h"

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is
// called from the Dispatcher, when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{

    // ======================================
    // Checker tasks
    // ======================================
    taskFactory.Register<PD3x_LoadDefaultCal>                    ("PD3x_LoadDefaultCal");
    taskFactory.Register<PD3x_RegisterTest>                      ("PD3x_RegisterTest");
    taskFactory.Register<PD3x_PowerMonitor>                      ("PD3x_PowerMonitor");
    taskFactory.Register<PD3x_EventBus>                          ("PD3x_EventBus");
    taskFactory.Register<PD3x_BusAccess>                         ("PD3x_BusAccess");
    taskFactory.Register<PD3x_DdrBistTest>                       ("PD3x_DdrBistTest");
    taskFactory.Register<PD3x_DdrMemoryTest>                     ("PD3x_DdrMemoryTest");
    taskFactory.Register<PD3x_TemperatureTests>                  ("PD3x_TemperatureTests");
    taskFactory.Register<PD3x_InterConnection>                   ("PD3x_InterConnection");
    taskFactory.Register<PD3x_CalDac>                            ("PD3x_CalDac");
    taskFactory.Register<PD3x_AdcPath>                           ("PD3x_AdcPath");
    taskFactory.Register<PD3x_AdcNoise>                          ("PD3x_AdcNoise");
    taskFactory.Register<PD3x_AdcSampleRate>                     ("PD3x_AdcSampleRate");
    taskFactory.Register<PD3x_MeasureCurrentChk>                 ("PD3x_MeasureCurrentChk");
    taskFactory.Register<PD3x_LeakageTests>                      ("PD3x_LeakageTests");
    taskFactory.Register<PD3x_ComparatorChk>                     ("PD3x_ComparatorChk");
    taskFactory.Register<PD3x_DutIO>                             ("PD3x_DutIO");

    // ======================================
    // Cal tasks
    // ======================================
    taskFactory.Register<PD3x_SaveCal>                           ("PD3x_SaveCal");

    //
    // ======================================
    // Verify tasks
    // ======================================
    taskFactory.Register<PD3x_Tmu>                               ("PD3x_Tmu");
    taskFactory.Register<PD3x_ConnectionResistance>              ("PD3x_ConnectionResistance");
    taskFactory.Register<PD3x_Capacitance>                       ("PD3x_Capacitance");


    // ======================================
    // Common tasks
    // ======================================
    taskFactory.Register<PD3x_RailPwrMode>                       ("PD3x_RailPwrMode");
    taskFactory.Register<PD3x_LoadCal>                           ("PD3x_LoadCal");
    taskFactory.Register<PD3x_CalResistors>                      ("PD3x_CalResistors");
    taskFactory.Register<PD3x_MeasureVoltage>                    ("PD3x_MeasureVoltage");
    taskFactory.Register<PD3x_ForceVoltage>                      ("PD3x_ForceVoltage");
    taskFactory.Register<PD3x_MeasureCurrent>                    ("PD3x_MeasureCurrent");
    taskFactory.Register<PD3x_CurrentLoad>                       ("PD3x_CurrentLoad");
    taskFactory.Register<PD3x_MasterDac>                         ("PD3x_MasterDac");
    taskFactory.Register<PD3x_Comparator>                        ("PD3x_Comparator");


    return true;
}


// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
    return true;
}

