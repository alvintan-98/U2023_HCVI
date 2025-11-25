
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2015-2015 by LTX-Credence, Milpitas, California.         //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//
// Module : CLIPON_DCV_Lib.cpp
// Purpose: CLIPON code for OnLibraryLoad and OnLibraryUnload.
// History: 03/12/2015 Adel Sawaya.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include "check/CLIPON_RegisterTest.h"
#include "check/CLIPON_BasicTests.h"
#include "check/CLIPON_DcCalBusTest.h"
#include "check/CLIPON_DataBusTest.h"
#include "check/CLIPON_DutIoTest.h"
#include "check/CLIPON_BoardIDTest.h"

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is 
// called from the Dispatcher, when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{

    // ======================================
    // Checker tasks
    // ======================================
    taskFactory.Register<CLIPON_ChipIdTest>                    ("CLIPON_ChipIdTest");
    taskFactory.Register<CLIPON_RegisterTest>                  ("CLIPON_RegisterTest");  
    taskFactory.Register<CLIPON_PowerMonitorTest>              ("CLIPON_PowerMonitorTest");
    taskFactory.Register<CLIPON_BowtieVoltagePowerMonitorTest> ("CLIPON_BowtieVoltagePowerMonitorTest");
    taskFactory.Register<CLIPON_DcCalBusTest>                  ("CLIPON_DcCalBusTest");
    taskFactory.Register<CLIPON_DataBusTest>                   ("CLIPON_DataBusTest");
    taskFactory.Register<CLIPON_DutIoTest>                     ("CLIPON_DutIoTest");
    taskFactory.Register<CLIPON_BoardIDTest>                   ("CLIPON_BoardIDTest");
    taskFactory.Register<CLIPON_EventBusTest>                  ("CLIPON_EventBusTest");
    taskFactory.Register<CLIPON_TemperatureTest>               ("CLIPON_TemperatureTest");
    taskFactory.Register<CLIPON_Cleanup>                       ("CLIPON_Cleanup");


    // ======================================
    // Verify tasks
    // ======================================   

    return true;
}

// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
	return true;
}
