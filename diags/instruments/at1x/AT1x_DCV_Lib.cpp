
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2017 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Adel Sawaya
// Module : AT1x_DCV_Lib.cpp
// Created: 10/03/2017
// Description:
//             AT1x code for OnLibraryLoad and OnLibraryUnload.
//
// History:
//           10/03/2017   -asawaya- Created.
//
///////////////////////////////////////////////////////////////////////////


#include "check/AT1x_Checker.h"
#include "common/AT1x_CentralAttenuator.h"
#include "common/AT1x_CalfileTask.h"
#include "common/AT1x_MeasureCurrent.h"
#include "common/AT1x_MeasureVoltage.h"
#include "common/AT1x_CommonMode.h"
#include "common/AT1x_ForceVoltage.h"
#include "common/AT1x_TransientDetect.h"
#include "common/AT1x_TimingCal.h"
#include "check/AT1x_DutIoCheck.h"
#include "common/AT1x_LinDrive.h"
#include "common/AT1x_LinCanResistance.h"
#include "check/AT1x_LinDriveLevel.h"
#include "check/AT1x_LinCapacitance.h"
#include "common/AT1x_Leakage.h"
#include "check/AT1x_CanCapacitor.h"
#include "check/AT1x_CalSwitches.h"
#include "check/AT1x_ClampVoltage.h"
#include "check/AT1x_LinDigital.h"
#include "common/AT1x_ResistanceLeakage.h"
#include "check/AT1x_CanResistorSwitches.h"
#include "cal/AT1x_CalSetupCleanup.h"
#include "verify/AT1x_VrfSetupCleanup.h"
#include "common/AT1x_HVAuthzd.h"
#include "check/AT1x_HVAuthzdConnect.h"
#include "check/AT1x_SpecialLinSupplyStep.h"
#include "check/AT1x_SlmsSharedBus.h"
#include "check/AT1x_EventBus.h"

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is 
// called from the Dispatcher, when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{

  // ======================================
  // Checker tasks
  // ======================================

  taskFactory.Register<AT1x_PowerMonitorTest>                  ("AT1x_PowerMonitorTest");  
  taskFactory.Register<AT1x_RegisterTest>                      ("AT1x_RegisterTest");  
  taskFactory.Register<AT1x_DutIoCheck>                        ("AT1x_DutIoCheck");
  taskFactory.Register<AT1x_LinDriveLevel>                     ("AT1x_LinDriveLevel");
  taskFactory.Register<AT1x_LinCapacitance>                    ("AT1x_LinCapacitance");
  taskFactory.Register<AT1x_CanCapacitor>                      ("AT1x_CanCapacitor");
  taskFactory.Register<AT1x_CalSwitches>                       ("AT1x_CalSwitches");
  taskFactory.Register<AT1x_ClampVoltage>                      ("AT1x_ClampVoltage");
  taskFactory.Register<AT1x_LinDigital>                        ("AT1x_LinDigital");
  taskFactory.Register<AT1x_CanResistorSwitches>               ("AT1x_CanResistorSwitches");
  taskFactory.Register<AT1x_HVAuthzdConnect>                   ("AT1x_HVAuthzdConnect");
  taskFactory.Register<AT1x_SpecialLinSupplyStep>              ("AT1x_SpecialLinSupplyStep");
  taskFactory.Register<AT1x_SlmsSharedBus>                     ("AT1x_SlmsSharedBus");
  taskFactory.Register<AT1x_EventBus>                          ("AT1x_EventBus");

  taskFactory.Register<ChkCleanup>                             ("ChkCleanup");  


  // ======================================
  // Cal tasks
  // ======================================    
  taskFactory.Register<AT1x_CalSetup>                          ("AT1x_CalSetup");
  taskFactory.Register<AT1x_CalCleanup>                        ("AT1x_CalCleanup");

  //
  // ======================================
  // Verify tasks
  // ======================================   
  taskFactory.Register<AT1x_VrfSetup>                          ("AT1x_VrfSetup");
  taskFactory.Register<AT1x_VrfCleanup>                        ("AT1x_VrfCleanup");

  // ======================================
  // Common tasks
  // ======================================   
  taskFactory.Register<AT1x_CentralAttenuator>                 ("AT1x_CentralAttenuator");
  taskFactory.Register<AT1x_ForceVoltage>                      ("AT1x_ForceVoltage");
  taskFactory.Register<AT1x_MeasureCurrent>                    ("AT1x_MeasureCurrent");
  taskFactory.Register<AT1x_HwOffsetPreCal>                    ("AT1x_HwOffsetPreCal");
  taskFactory.Register<AT1x_InputVoltagePreCal>                ("AT1x_InputVoltagePreCal");
  taskFactory.Register<AT1x_MeasureVoltage>                    ("AT1x_MeasureVoltage");
  taskFactory.Register<AT1x_CommonMode>                        ("AT1x_CommonMode");
  taskFactory.Register<AT1x_TransientDetect>                   ("AT1x_TransientDetect");
  taskFactory.Register<AT1x_TimingCal>                         ("AT1x_TimingCal");
  taskFactory.Register<AT1x_LinDrive>                          ("AT1x_LinDrive");
  taskFactory.Register<AT1x_LinCanResistance>                  ("AT1x_LinCanResistance");
  taskFactory.Register<AT1x_Leakage>                           ("AT1x_Leakage");
  taskFactory.Register<AT1x_ResistanceLeakage>                 ("AT1x_ResistanceLeakage");
  taskFactory.Register<AT1x_LoadDefaultCal>                    ("AT1x_LoadDefaultCal");
  taskFactory.Register<AT1x_LoadCal>                           ("AT1x_LoadCal");
  taskFactory.Register<AT1x_LoadDefaultTimingCal>              ("AT1x_LoadDefaultTimingCal");
  taskFactory.Register<AT1x_LoadDefaultPathResistance>         ("AT1x_LoadDefaultPathResistance");
  taskFactory.Register<AT1x_SaveCal>                           ("AT1x_SaveCal");
  taskFactory.Register<AT1x_HVAuthzdEnable>                    ("AT1x_HVAuthzdEnable");
  taskFactory.Register<AT1x_HVAuthzdDisable>                   ("AT1x_HVAuthzdDisable");

  return true;
}

// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
  return true;
}
