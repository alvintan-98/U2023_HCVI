
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                    //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_DCV_Lib.cpp
// Created: March 14, 2017
// Description:
//             SD1 code for OnLibraryLoad and OnLibraryUnload.
//
//////////////////////////////////////////////////////////////////////////////////////



#include "common/SD_CalfileTask.h"
#include "check/SD1_BasicTests.h"
#include "check/SD1_BoardIdTest.h"
#include "check/SD1_FWModeChk.h"
#include "check/SD1_DataBusTest.h"
#include "check/SD1_RegisterTest.h"
#include "check/SD1_TriggerTest.h"
#include "check/SD1_JitterTest.h"
#include "check/SD1_TxSkewTest.h"
#include "check/SD1_UpdateCalDate.h"
#include "check/SD1_ModuleTest.h"
#include "cal/SD1_RestoreCal.h"
#include "check/SD_ConnectionTest.h"
#include "common/SD_Levels.h"
#include "common/SD_PpmuVoltageForce.h"
#include "check/SD_RrefTestChk.h"
#include "check/SD_EFSwitchTest.h"
#include "check/SD_DebugMonitor.h"
#include "common/SD_DacOverlap.h"
#include "common/SD_PpmuVoltageClamp.h"
#include "common/SD_PpmuCurrentForceMeasure.h" 
#include "check/SD_PpmuCurrentClamp.h"
#include "check/SD_PpmuVoltageMeasureChk.h"
#include "check/SD_PpmuBasicTests.h"
#include "common/SD_PpmuCurrentForce.h"
#include "common/SD_PpmuCurrentMeasure.h"

// #include "verify/SD1_LoopBackVerify.h"
#include "verify/SD1_LVDSVerify.h"
#include "common/SD_PpmuAdcMv.h"
#include "common/SD_PpmuResistor.h"
#include "check/SD_PpmuAdcMvDgs.h"
#include "check/SD_PpmuRrefVlow.h"
#include "verify/SD_EyeCharacterize.h"

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
   // ======================================
   // Checker tasks 
   // ======================================   
    taskFactory.Register<SD1_ChipIdTest>          ("SD1_ChipIdTest");
    taskFactory.Register<SD1_BoardIdTest>         ("SD1_BoardIdTest");
    taskFactory.Register<SD1_FWModeChk>           ("SD1_FWModeChk");
    taskFactory.Register<SD1_BaseboardTempTest>   ("SD1_BaseboardTempTest");
    taskFactory.Register<SD1_ModuleTempTest>      ("SD1_ModuleTempTest");
    taskFactory.Register<SD1_BaseboardPowerTest>  ("SD1_BaseboardPowerTest");
    taskFactory.Register<SD1_ModulePowerTest>     ("SD1_ModulePowerTest");
    taskFactory.Register<SD1_DataBusTest>         ("SD1_DataBusTest");
    taskFactory.Register<SD1_RegisterTest>        ("SD1_RegisterTest");
    taskFactory.Register<SD1_EventBusTest>        ("SD1_EventBusTest");
    taskFactory.Register<SD1_TriggerTest>         ("SD1_TriggerTest");
    taskFactory.Register<SD_ConnectionTest>       ("SD_ConnectionTest");
    taskFactory.Register<SD_RrefTestChk>          ("SD_RrefTestChk");
    taskFactory.Register<SD_EFSwitchTest>         ("SD_EFSwitchTest");
    taskFactory.Register<SD_DebugMonitor>         ("SD_DebugMonitor");
    taskFactory.Register<SD_PpmuCurrentClamp>     ("SD_PpmuCurrentClamp");
    taskFactory.Register<SD_PpmuVoltageMeasureChk>("SD_PpmuVoltageMeasureChk");
    taskFactory.Register<SD_PeIntVoltagesTest>    ("SD_PeIntVoltagesTest");
    taskFactory.Register<SD_PmuTemperatureTest>   ("SD_PmuTemperatureTest");
    taskFactory.Register<SD_PpmuAdcMvDgs>         ("SD_PpmuAdcMvDgs");
    taskFactory.Register<SD_PpmuRrefVlow>         ("SD_PpmuRrefVlow");
    
   // taskFactory.Register<SD1_DutIoTest>         ("SD1_DutIoTest");
    taskFactory.Register<SD1_JitterTest>          ("SD1_JitterTest");
    taskFactory.Register<SD1_ModuleTest>          ("SD1_ModuleTest");
    taskFactory.Register<SD1_UpdateCalDate>       ("SD1_UpdateCalDate");
    taskFactory.Register<SD1_Cleanup>             ("SD1_Cleanup");

   // taskFactory.Register<SD1_DutIoTest>           ("SD1_DutIoTest");
   // ======================================
   // Cal tasks
   // ======================================   
   //
    taskFactory.Register<SD1_CalValidityChk>      ("SD1_CalValidityChk");
    taskFactory.Register<SD1_RestoreCal>          ("SD1_RestoreCal");
    taskFactory.Register<SD_LoadDefaultCal>       ("SD_LoadDefaultCal");
    taskFactory.Register<SD_LoadCal>              ("SD_LoadCal");
    taskFactory.Register<SD_SaveCal>              ("SD_SaveCal");
    taskFactory.Register<SD_DefaultCalInEeprom>   ("SD_DefaultCalInEeprom");
    taskFactory.Register<SD_LoadCalFromFileToEeprom> ("SD_LoadCalFromFileToEeprom");
    taskFactory.Register<SD_SaveCalFromEepromToFile> ("SD_SaveCalFromEepromToFile");
   // ======================================
   // Verify tasks
   // ======================================   
   //  taskFactory.Register<SD1_LoopBackVerify>  ("SD1_LoopBackVerify");
    taskFactory.Register<SD1_LVDSVerify>         ("SD1_LVDSVerify");
    taskFactory.Register<SD_EyeCharacterize>     ("SD_EyeCharacterize");

   // ======================================
   // Common tasks
   // ======================================   
    taskFactory.Register<SD_SwingTest>            ("SD_SwingTest");
    taskFactory.Register<SD_CommonModeTest>       ("SD_CommonModeTest");
    taskFactory.Register<SD_VodTest>              ("SD_VodTest");
    taskFactory.Register<SD_PpmuVoltageForce>     ("SD_PpmuVoltageForce");
    taskFactory.Register<SD_PpmuAdcMv>            ("SD_PpmuAdcMv");
    taskFactory.Register<SD_PpmuResistor>         ("SD_PpmuResistor");
    taskFactory.Register<SD_DacOverlap>           ("SD_DacOverlap");
    taskFactory.Register<SD_PpmuVoltageClamp>     ("SD_PpmuVoltageClamp");
    taskFactory.Register<SD_PpmuCurrentForce>     ("SD_PpmuCurrentForce");
    taskFactory.Register<SD_PpmuCurrentMeasure>   ("SD_PpmuCurrentMeasure");
    taskFactory.Register<SD_PpmuCurrentForceMeasure>("SD_PpmuCurrentForceMeasure");
    taskFactory.Register<SD_CphyLoadboardCheck>   ("SD_CphyLoadboardCheck");

   // ======================================
   // Factory tasks
   // ======================================   
    taskFactory.Register<SD1_TxSkewTest>          ("SD1_TxSkewTest");

   // ======================================
   return true;
}

// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
    return true;
}
