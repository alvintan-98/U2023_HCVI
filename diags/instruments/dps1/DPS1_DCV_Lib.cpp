
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2015-2017 by LTX-Credence, Milpitas, California.         //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : DPS1_DCV_Lib.cpp
// Created: 10/21/2015
// Description:
//             DPS1 code for OnLibraryLoad and OnLibraryUnload.
//
// History:
//            10/21/2015  -cwl- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "check/DPS1_Checker.h"
#include "common/DPS1_CalfileTask.h"
#include "common/DPS1_VoltageMeasure.h"
#include "common/DPS1_VoltageForce.h"
#include "common/DPS1_CurrentMeasure.h"
#include "common/DPS1_CurrentClamp.h"
#include "common/DPS1_CalResistorTest.h"


// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is 
// called from the Dispatcher, when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{

	// ======================================
	// Checker tasks
	// ======================================

	taskFactory.Register<PowerMonitorTest>                  ("PowerMonitorTest");  

	// taskFactory.Register<DPS1_BistTest>                  ("DPS1_BistTest");

 	// taskFactory.Register<CaptureMemoryTest>              ("CaptureMemoryTest");

 	taskFactory.Register<DPS1_RegisterTest>                 ("DPS1_RegisterTest");

 	taskFactory.Register<DPS1_CalResistorCCV>               ("DPS1_CalResistorCCV");

 	taskFactory.Register<DPS1_CalBusConnectTest>            ("DPS1_CalBusConnectTest");

 	taskFactory.Register<DPS1_InterSampleDelayTest>         ("DPS1_InterSampleDelayTest");

 	taskFactory.Register<DPS1_CurrentSinkTest>              ("DPS1_CurrentSinkTest");

 	taskFactory.Register<DPS1_TriggerTest>                  ("DPS1_TriggerTest");

	taskFactory.Register<DPS1_DutIOTest>                    ("DPS1_DutIOTest");

	taskFactory.Register<DPS1_PwrCalculationTest>           ("DPS1_PwrCalculationTest");

	taskFactory.Register<DPS1_DataMemTest>                  ("DPS1_DataMemTest");

	taskFactory.Register<DPS1_CalFactorTest>                ("DPS1_CalFactorTest");

	taskFactory.Register<DPS1_Ref3V0Test>                   ("DPS1_Ref3V0Test");

	taskFactory.Register<DPS1_PathDropKelvinTest>           ("DPS1_PathDropKelvinTest");

	taskFactory.Register<DPS1_GangSwitchTest>               ("DPS1_GangSwitchTest");

	taskFactory.Register<DPS1_GangClampSwitchTest>          ("DPS1_GangClampSwitchTest");

	taskFactory.Register<DPS1_SwitchAmplifierTest>          ("DPS1_SwitchAmplifierTest");

	taskFactory.Register<DPS1_LowSenseCMRTest>              ("DPS1_LowSenseCMRTest");

	taskFactory.Register<DPS1_PowerTest>                    ("DPS1_PowerTest");

	taskFactory.Register<DPS1_FpgaRevTest>                  ("DPS1_FpgaRevTest");
	taskFactory.Register<ChkCleanup>                        ("ChkCleanup");

	// ======================================
	// Cal tasks
	// ======================================    

	// ======================================
	// Verify tasks
	// ======================================   
	taskFactory.Register<DPS1_GangIClampTest>               ("DPS1_GangIClampTest");

	// ======================================
	// Common tasks
	// ======================================   
	taskFactory.Register<Dps1VoltageMeasureCommon>          ("Dps1VoltageMeasureCommon");
	taskFactory.Register<Dps1CurrentClampCCV>               ("Dps1CurrentClampCCV");
	taskFactory.Register<Dps1VoltageForceCommon>            ("Dps1VoltageForceCommon");
	taskFactory.Register<Dps1CurrentMeasureCommon>          ("Dps1CurrentMeasureCommon");
	taskFactory.Register<DPS1_SaveCal>                      ("DPS1_SaveCal");
	taskFactory.Register<DPS1_LoadDefaultCal>               ("DPS1_LoadDefaultCal");
	taskFactory.Register<DPS1_LoadCal>                      ("DPS1_LoadCal");

	return true;
}

// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
	return true;
}
