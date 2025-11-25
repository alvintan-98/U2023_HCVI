///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2018 by Cohu Inc, Milpitas, California.                  //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    Cohu reserves all rights, title and interest with respect          //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Sukhjot Bassi
// Module : PRISM_DCV_Lib.cpp
// Created: 09/10/2018
// Description:
//             PRISM code for OnLibraryLoad and OnLibraryUnload.
//
// History:
//           09/10/2019   -sbassi- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "check/PRISM_EventBus.h"
#include "check/PRISM_RegisterTest.h"
#include "check/PRISM_DigMemory.h"
#include "check/ChkCleanup.h"
#include "check/PRISM_DacDataBits.h"
#include "check/PRISM_AdcDataBits.h"
#include "check/PRISM_RelayTest.h"
#include "check/PRISM_DutIo.h"
#include "check/PRISM_OverrangeDetect.h"
#include "check/PRISM_ClkGenTest.h"
#include "check/PRISM_ImpedanceTest.h"
#include "check/PRISM_PowerMonitor.h"
#include "check/PRISM_NoiseDensity.h"
#include "check/PRISM_MemsTests.h"
#include "common/PRISM_CalfileTask.h"
#include "common/PRISM_DigitizerCal.h"
#include "common/PRISM_Loopback.h"
#include "common/PRISM_DigVcmCal.h"
#include "common/PRISM_AwgOffsetCal.h"
#include "common/PRISM_AwgVcmCal.h"
#include "common/PRISM_AwgCal.h"
#include "common/PRISM_PeakExcursion.h"
#include "verify/PRISM_AmplitudeAccuracy.h"

// ---------------------------------------------------------------------------

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is
// called from the Dispatcher, when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{

    // ======================================
    // Checker tasks
    // ======================================

    taskFactory.Register<PRISM_EventBus>                          ("PRISM_EventBus");
    taskFactory.Register<PRISM_RegisterTest>                      ("PRISM_RegisterTest");
    taskFactory.Register<PRISM_DigMemoryTest>                     ("PRISM_DigMemoryTest");
    taskFactory.Register<PRISM_DacDataBits>                       ("PRISM_DacDataBits");
    taskFactory.Register<PRISM_AdcDataBits>                       ("PRISM_AdcDataBits");
    taskFactory.Register<PRISM_RelayTest>                         ("PRISM_RelayTest");
    taskFactory.Register<PRISM_DutIo>                             ("PRISM_DutIo");
    taskFactory.Register<PRISM_OverrangeDetect>                   ("PRISM_OverrangeDetect");
    taskFactory.Register<PRISM_ImpedanceTest>                     ("PRISM_ImpedanceTest");
    taskFactory.Register<ChkCleanup>                              ("ChkCleanup");
    taskFactory.Register<PRISM_ClkGenTest>                        ("PRISM_ClkGenTest");
    taskFactory.Register<PRISM_PowerMonitor>                      ("PRISM_PowerMonitor");
    taskFactory.Register<PRISM_NoiseDensity>                      ("PRISM_NoiseDensity");
    taskFactory.Register<PRISM_Mems>                              ("PRISM_Mems");

    // ======================================
    // Cal tasks
    // ======================================

    taskFactory.Register<PRISM_LoadCal>                           ("PRISM_LoadCal");
    taskFactory.Register<PRISM_LoadDefaultCal>                    ("PRISM_LoadDefaultCal");
    taskFactory.Register<PRISM_SaveCal>                           ("PRISM_SaveCal");

    //
    // ======================================
    // Verify tasks
    // ======================================

    taskFactory.Register<PRISM_AmplitudeAccuracy>                 ("PRISM_AmplitudeAccuracy");

    // ======================================
    // Common tasks
    // ======================================

    taskFactory.Register<PRISM_DigitizerCal>                      ("PRISM_DigitizerCal");
    taskFactory.Register<PRISM_Loopback>                          ("PRISM_Loopback");
    taskFactory.Register<PRISM_DigVcmCal>                         ("PRISM_DigVcmCal");
    taskFactory.Register<PRISM_AwgOffsetCal>                      ("PRISM_AwgOffsetCal");
    taskFactory.Register<PRISM_AwgVcmCal>                         ("PRISM_AwgVcmCal");
    taskFactory.Register<PRISM_AwgCal>                            ("PRISM_AwgCal");
    taskFactory.Register<PRISM_POWCheck>                          ("PRISM_POWCheck");    // inhouse
    taskFactory.Register<PRISM_AwgOffsetVsVcm>                    ("PRISM_AwgOffsetVsVcm");    // inhouse
    taskFactory.Register<PRISM_FreqSweep>                         ("PRISM_FreqSweep");   // inhouse
    taskFactory.Register<PRISM_PeakExcursion>                     ("PRISM_PeakExcursion");

    return true;
}

// ---------------------------------------------------------------------------

// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
    return true;
}

// ---------------------------------------------------------------------------
