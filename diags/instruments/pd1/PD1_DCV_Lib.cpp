
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014-2015 by LTX-Credence, Milpitas, California.                    //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: PD1_DCV_Lib.cpp
// Created: October 13, 2041
// Description:
//             PD code for OnLibraryLoad and OnLibraryUnload.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "check/PD1_BasicTests.h"
#include "check/PD1_RegisterTest.h"
#include "check/PD1_MemoryTest.h"
#include "check/PD1_DutIoTest.h"
#include "check/PD1_VClampTest.h"
#include "common/PD1_CalfileTask.h"
#include "cal/PD1_CalMeasure.h"
#include "verify/PD1_VrfMeasure.h"


// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
   // ======================================
   // Checker tasks 
   // ======================================   
   taskFactory.Register<PD_ChipIdTest>            ("PD_ChipIdTest"           );
   taskFactory.Register<PD_HardwarePresentTest>   ("PD_HardwarePresentTest"  );
   taskFactory.Register<PD_PowerMonitorTest>      ("PD_PowerMonitorTest"     );
   taskFactory.Register<PD_TemperatureTest>       ("PD_TemperatureTest"      );
   taskFactory.Register<PD_RegisterTest>          ("PD_RegisterTest"         );
   taskFactory.Register<PD_DdrBistTest>           ("PD_DdrBistTest"          );
   taskFactory.Register<PD_DdrMemoryTest>         ("PD_DdrMemoryTest"        );
   taskFactory.Register<PD_TriggerTest>           ("PD_TriggerTest"          );
   taskFactory.Register<PD_AdcTimeoutTest>        ("PD_AdcTimeoutTest"       );
   taskFactory.Register<PD_BusAccessTest>         ("PD_BusAccessTest"        );
   taskFactory.Register<PD_CaptureMemoryTest>     ("PD_CaptureMemoryTest"    );
   taskFactory.Register<PD_ContinuityDacTest>     ("PD_ContinuityDacTest"    );
   taskFactory.Register<PD_LeakageDacTest>        ("PD_LeakageDacTest"       );
   taskFactory.Register<PD_HighVoltageDacTest>    ("PD_HighVoltageDacTest"   );
   taskFactory.Register<PD_AdcPathTest>           ("PD_AdcPathTest"          );
   taskFactory.Register<PD_HighSampleRateTest>    ("PD_HighSampleRateTest"   );
   taskFactory.Register<PD_VClampDiodesTest>      ("PD_VClampDiodesTest"     );
   taskFactory.Register<PD_AdcNoiseTest>          ("PD_AdcNoiseTest"         );
   taskFactory.Register<PD_DutIoTest>             ("PD_DutIoTest"            );
   taskFactory.Register<PD_BasicTestCleanup>      ("PD_BasicTestCleanup"     );
   taskFactory.Register<PD_BasicTestStartup>      ("PD_BasicTestStartup"     );

   // ======================================
   // Cal tasks
   // ======================================   
   taskFactory.Register<PD_ContinuityDacCal>     ("PD_ContinuityDacCal"      );
   taskFactory.Register<PD_LeakageDacCal>        ("PD_LeakageDacCal"         );
   taskFactory.Register<PD_HighVoltageDacCal>    ("PD_HighVoltageDacCal"     );
   taskFactory.Register<PD_AdcCal>               ("PD_AdcCal"                );

   // ======================================
   // Verify tasks
   // ======================================   
   taskFactory.Register<PD_ContinuityDacVrf>        ("PD_ContinuityDacVrf"        );
   taskFactory.Register<PD_LeakageDacVrf>           ("PD_LeakageDacVrf"           );
   taskFactory.Register<PD_HighVoltageDacVrf>       ("PD_HighVoltageDacVrf"       );
   taskFactory.Register<PD_AdcVrf>                  ("PD_AdcVrf"                  );
   taskFactory.Register<PD_AdcErrorVrf>             ("PD_AdcErrorVrf"             );
   taskFactory.Register<PD_LeakageContinuityDacVrf> ("PD_LeakageContinuityDacVrf" );

   // ======================================
   // Common tasks
   // ======================================   
   taskFactory.Register<PD_CalfileTask>          ("PD_CalfileTask"           );

   // ======================================

   // ======================================
   // Factory tasks
   // ======================================   
   // N/A

   // ======================================
   return true;
}

// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
  return true;
}

