/****************************************************************************\
* (c) Copyright 2019-2020, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_DCV_Lib.cpp
//
// Purpose: WDSP Code for OnLibraryLoad and OnLibrarUnload. 
//
// History:
//          02/01/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include "dev/TaskFactory.h"
#include "dev/DcvTaskBase.h"                                    // for OnLibraryLoad()
#include "check/WDSP_DFAStatusTest.h"
#include "check/WDSP_CrossSegmentConnectivityTest.h"
#include "check/WDSP_DigBistMemoryTest.h"
#include "check/WDSP_DigClkConnectivityTest.h"
#include "check/WDSP_DigDdsRegRWTest.h"
#include "check/WDSP_DigJesdLaneClockTest.h"
#include "check/WDSP_DigJesdInterfaceTest.h"
#include "check/WDSP_DigOverrangeCommunicationTest.h"
#include "check/WDSP_DigSampleMemoryTest.h"
#include "check/WDSP_SyncBusTest.h"
#include "check/WDSP_MemoryInitTest.h"
#include "check/WDSP_PowerMonitorTest.h"
#include "check/WDSP_RegisterTest.h"
#include "check/WDSP_SysrefAlignmentTest.h"
#include "check/WDSP_PCIeCableTest.h"
#include "cal/WDSP_GeneratorCal.h"
#include "verify/WDSP_ClockPerformanceTest.h"
#include "verify/WDSP_AdcPerformanceTests.h"
#include "verify/WDSP_InputPathPerformanceTests.h"
#include "verify/WDSP_JesdSyncPerformanceTest.h"

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is 
// called from the Dispatcher, when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{

  // ======================================
  // Checker tasks
  // ======================================

  taskFactory.Register<WDSP_RegisterTest>                      ("WDSP_RegisterTest");
  taskFactory.Register<WDSP_PowerMonitorTest>                  ("WDSP_PowerMonitorTest");
  taskFactory.Register<WDSP_DFAStatusTest>                     ("WDSP_DFAStatusTest");
  taskFactory.Register<WDSP_MemoryInitTest>                    ("WDSP_MemoryInitTest");
  taskFactory.Register<WDSP_DigBistMemoryTest>                 ("WDSP_DigBistMemoryTest");
  taskFactory.Register<WDSP_DigClkConnectivityTest>            ("WDSP_DigClkConnectivityTest");
  taskFactory.Register<WDSP_DigDdsRegRWTest>                   ("WDSP_DigDdsRegRWTest");
  taskFactory.Register<WDSP_DigJesdLaneClockTest>              ("WDSP_DigJesdLaneClockTest");
  taskFactory.Register<WDSP_DigJesdInterfaceTest>              ("WDSP_DigJesdInterfaceTest");
  taskFactory.Register<WDSP_DigOverrangeCommunicationTest>     ("WDSP_DigOverrangeCommunicationTest");
  taskFactory.Register<WDSP_DigSampleMemoryTest>               ("WDSP_DigSampleMemoryTest");
  taskFactory.Register<WDSP_SyncBusTest>                       ("WDSP_SyncBusTest");
  taskFactory.Register<WDSP_SysrefAlignmentTest>               ("WDSP_SysrefAlignmentTest");
  taskFactory.Register<WDSP_CrossSegmentConnectivityTest>      ("WDSP_CrossSegmentConnectivityTest");
  taskFactory.Register<WDSP_PCIeCableTest>                     ("WDSP_PCIeCableTest");


  // ======================================
  // Cal tasks
  // ======================================    
  taskFactory.Register<WDSP_GeneratorCal>                   ("WDSP_GeneratorCal");
  taskFactory.Register<WDSP_GeneratorCalFilterArray>        ("WDSP_GeneratorCalFilterArray");
  taskFactory.Register<WDSP_GeneratorCalCheck>              ("WDSP_GeneratorCalCheck");


  // ======================================
  // Verify tasks
  // ======================================   
  taskFactory.Register<WDSP_ClockJitterTest>                   ("WDSP_ClockJitterTest");
  taskFactory.Register<WDSP_ClockSpursPhaseNoiseTest>          ("WDSP_ClockSpursPhaseNoiseTest");
  taskFactory.Register<WDSP_ClockSpursPhaseNoiseTestFilterArray> ("WDSP_ClockSpursPhaseNoiseTestFilterArray");
  taskFactory.Register<WDSP_AdcInputOffset>                    ("WDSP_AdcInputOffset");
  taskFactory.Register<WDSP_AdcPerformanceTests>               ("WDSP_AdcPerformanceTests");
  taskFactory.Register<WDSP_AdcACPerformanceTests>             ("WDSP_AdcACPerformanceTests");  
  taskFactory.Register<WDSP_AdcACPerformanceTestsFilterArray> ("WDSP_AdcACPerformanceTestsFilterArray");  
  taskFactory.Register<WDSP_InputPathPerformanceTests>         ("WDSP_InputPathPerformanceTests");
  taskFactory.Register<WDSP_JesdSync>                          ("WDSP_JesdSync");

  // ======================================
  // Common tasks
  // ======================================   


  return true;
}

// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
  return true;
}
