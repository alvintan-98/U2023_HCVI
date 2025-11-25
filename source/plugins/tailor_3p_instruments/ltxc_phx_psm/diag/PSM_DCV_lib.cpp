
/*************************************************************************\
* (c) Copyright 2002-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     ExampleVIDiagLib.cpp
/// \brief    Example code of OnLibraryLoad and OnLibraryUnload
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include "PSM1_MiscTests.h"
#include "PSM1_BoardIDTest.h"
#include "PSM1_DataPathTest.h"
#include "PSM1_HDVIDisconnectTest.h"
#include "PSM1_DPIN96DisconnectTest.h"
#include "PSM1_GX1DisconnectTest.h"
#include "PSM1_GX1AttenuateTest.h"
#include "PSM_HDVICurrentLeakage.h"
#include "PSM_GX1CurrentLeakageTest.h"
#include "PSM5_CLIPONTemperatureSensor.h"
#include "PSM5_GX1StabilizeTemperature.h"
#include "PSM5_GX1FixtureMeasureTest.h"
#include "PSM5_PD2xPathCapacitance.h"
#include "PSM5_PD2xNoiseTests.h"
#include "PSM5_PD2xCrosstalk.h"
#include "PSM5_PD2xPathResistance.h"
#include "PSM5_PD2xMVAccuracy.h"
#include "PSM5_GX1ContinuityTest.h"
#include "PSM5_GX1CurrentLeakageTest.h"
#include "PSM5_GX1TimingVerifyTest.h"
#include "PSM5_VIS16PathResistance.h"
#include "PSM5_VIS16CurrentLeakage.h"
#include "PSM5_VI1xPathResistance.h"
#include "PSM5_VI1xCurrentLeakage.h"
#include "PSM5_HDVIPathResistance.h"
#include "PSM5_HDVICurrentLeakage.h"
#include "PSM5_HDVILoadResistance.h"
#include "PSM5_PMVIxPathResistance.h"
#include "PSM5_PMVIxCurrentLeakage.h"
#include "PSM5_PMVIxLoadResistance.h"
#include "PSM5_LoadCal.h"
#include "PSM5_HSI2xPathResistance.h"
#include "PSM5_HSI2xCurrentLeakage.h"
#include "PSM5_SDUCBitsTest.h"
#include "PSM5_LoadboardCheck.h"
#include "PSM5_MP1DCResistance.h"

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
   // ======================================
   // Checker tasks
   // ======================================   
    taskFactory.Register<PSM1_BoardIDTest>                 ("PSM1_BoardIDTest");
    taskFactory.Register<PSM1_DataPathTest>                ("PSM1_DataPathTest");
    taskFactory.Register<PSM1_HDVIDisconnectTest>          ("PSM1_HDVIDisconnectTest");
    taskFactory.Register<PSM1_DPIN96DisconnectTest>        ("PSM1_DPIN96DisconnectTest");
    taskFactory.Register<PSM1_Cleanup>                     ("PSM1_Cleanup");

    // ======================================
    // Verify tasks
    // ======================================   
    taskFactory.Register<PSM1_LoadGX1Cal>                  ("PSM1_LoadGX1Cal");
    taskFactory.Register<PSM1_GX1DisconnectTest>           ("PSM1_GX1DisconnectTest");
    taskFactory.Register<PSM1_GX1AttenuateSwitchTest>      ("PSM1_GX1AttenuateSwitchTest");
    taskFactory.Register<PSM1_GX1AttenuateAccuracyTest>    ("PSM1_GX1AttenuateAccuracyTest");

    taskFactory.Register<PSM_GX1CurrentLeakageTest>        ("PSM_GX1CurrentLeakageTest");
    taskFactory.Register<PSM_HDVICurrentLeakage>           ("PSM_HDVICurrentLeakage");

    taskFactory.Register<PSM5_LoadboardCheck>              ("PSM5_LoadboardCheck");
    taskFactory.Register<PSM5_LoadCal>                     ("PSM5_LoadCal");
    taskFactory.Register<PSM5_CLIPONTemperatureSensor>     ("PSM5_CLIPONTemperatureSensor");

    taskFactory.Register<PSM5_PD2xPathCapacitance>         ("PSM5_PD2xPathCapacitance");
    taskFactory.Register<PSM5_PD2xNoiseTests>              ("PSM5_PD2xNoiseTests");
    taskFactory.Register<PSM5_PD2xCrosstalk>               ("PSM5_PD2xCrosstalk");
    taskFactory.Register<PSM5_PD2xPathResistance>          ("PSM5_PD2xPathResistance");
    taskFactory.Register<PSM5_PD2xMVAccuracy>              ("PSM5_PD2xMVAccuracy");

    taskFactory.Register<PSM5_GX1StabilizeTemperature>     ("PSM5_GX1StabilizeTemperature");
    taskFactory.Register<PSM5_GX1FixtureMeasureTest>       ("PSM5_GX1FixtureMeasureTest");
    taskFactory.Register<PSM5_GX1ContinuityTest>           ("PSM5_GX1ContinuityTest");
    taskFactory.Register<PSM5_GX1CurrentLeakageTest>       ("PSM5_GX1CurrentLeakageTest");
    taskFactory.Register<PSM5_GX1TimingVerifyTest>         ("PSM5_GX1TimingVerifyTest");

    taskFactory.Register<PSM5_VIS16PathResistance>         ("PSM5_VIS16PathResistance");
    taskFactory.Register<PSM5_VIS16CurrentLeakage>         ("PSM5_VIS16CurrentLeakage");

    taskFactory.Register<PSM5_VI1xPathResistance>          ("PSM5_VI1xPathResistance");
    taskFactory.Register<PSM5_VI1xCurrentLeakage>          ("PSM5_VI1xCurrentLeakage");

    taskFactory.Register<PSM5_HDVIPathResistance>          ("PSM5_HDVIPathResistance");
    taskFactory.Register<PSM5_HDVICurrentLeakage>          ("PSM5_HDVICurrentLeakage");
    taskFactory.Register<PSM5_HDVILoadResistance>          ("PSM5_HDVILoadResistance");

    taskFactory.Register<PSM5_PMVIxPathResistance>         ("PSM5_PMVIxPathResistance");
    taskFactory.Register<PSM5_PMVIxCurrentLeakage>         ("PSM5_PMVIxCurrentLeakage");
    taskFactory.Register<PSM5_PMVIxLoadResistance>         ("PSM5_PMVIxLoadResistance");

    taskFactory.Register<PSM5_HSI2xPathResistance>         ("PSM5_HSI2xPathResistance");
    taskFactory.Register<PSM5_HSI2xCurrentLeakage>         ("PSM5_HSI2xCurrentLeakage");

    taskFactory.Register<PSM5_SDUCBitsTest>                ("PSM5_SDUCBitsTest");

    taskFactory.Register<PSM5_MP1DCResistance>             ("PSM5_MP1DCResistance");

    return true;
}

// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
    return true;
}
