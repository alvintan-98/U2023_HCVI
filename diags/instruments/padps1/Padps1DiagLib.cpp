
/*************************************************************************\
* (c) Copyright 2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file    Padps1DiagLib.cpp
/// \brief    Routine to execute when loading this library
/// 
/////////////////////////////////////////////////////////////////////////////////////


// temporary stuff

#include "check/Padps1ChkAnalogBusRelay.h"
#include "check/Padps1ChkCalRelay.h"
#include "check/Padps1ChkClampAlarm.h"
#include "check/Padps1ChkCleanup.h"
#include "check/Padps1ChkCompensation.h"
#include "check/Padps1ChkDiagRegisters.h"
#include "check/Padps1ChkDUTIO.h"
#include "check/Padps1ChkEEProm.h"
#include "check/Padps1ChkFIMI.h"
#include "check/Padps1ChkFPGA.h"
#include "check/Padps1ChkFVMZeroI.h"
#include "check/Padps1ChkGate.h"
#include "check/Padps1ChkIClamp.h"
#include "check/Padps1ChkMVrange.h"
#include "check/Padps1ChkParallelBus.h"
#include "check/Padps1ChkSetup.h"
#include "check/Padps1ChkSyncBus.h"
#include "check/Padps1ChkThermometer.h"
#include "check/Padps1ChkVClamp.h"

#include "cal/Padps1CalCleanup.h"
#include "cal/Padps1CalSaveFile.h"
#include "cal/Padps1CalSetup.h"

#include "verify/Padps1VrfCleanup.h"
#include "verify/Padps1VrfSetup.h"

#include "common/TestVoltageForce.h"
#include "common/TestVoltageMeasure.h"
#include "common/TestForceCurrent.h"
#include "common/TestMeasureCurrent.h"
#include "common/TestSmallMeasureCurrent.h"
#include "common/TestSmallForceCurrent.h"

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{

  taskFactory.Register<Padps1ChkSetup /*diagnostic class*/>
    ("Padps1ChkSetup");   // String that associated with diagnostic class. 
                          // This string appears in xml file in DCV_TEST_CLASS field.

  taskFactory.Register<Padps1ChkAnalogBusRelay>     ("Padps1ChkAnalogBusRelay");
  taskFactory.Register<Padps1ChkCalRelay>           ("Padps1ChkCalRelay");
  taskFactory.Register<Padps1ChkClampAlarm>         ("Padps1ChkClampAlarm");
  taskFactory.Register<Padps1ChkCleanup>            ("Padps1ChkCleanup");
  taskFactory.Register<Padps1ChkCompensation>       ("Padps1ChkCompensation");
  taskFactory.Register<Padps1ChkDiagRegisters>      ("Padps1ChkDiagRegisters");
  taskFactory.Register<Padps1SmcDUTIO>              ("Padps1SmcDUTIO");		// For SMC+
  taskFactory.Register<Padps1XDUTIO>                ("Padps1XDUTIO");		// For Envision
  taskFactory.Register<Padps1ChkEEProm>             ("Padps1ChkEEProm");
  taskFactory.Register<Padps1ChkFIMI>               ("Padps1ChkFIMI");
  taskFactory.Register<Padps1ChkFPGA>               ("Padps1ChkFPGA");
  taskFactory.Register<Padps1ChkFVMZeroI>           ("Padps1ChkFVMZeroI");
  taskFactory.Register<Padps1ChkGate>               ("Padps1ChkGate");
  taskFactory.Register<Padps1ChkIClamp>             ("Padps1ChkIClamp");
  taskFactory.Register<Padps1ChkMVrange>            ("Padps1ChkMVrange");
  taskFactory.Register<Padps1ChkParallelBus>        ("Padps1ChkParallelBus");
  taskFactory.Register<Padps1ChkSyncBus>            ("Padps1ChkSyncBus");
  taskFactory.Register<Padps1ChkThermometer>        ("Padps1ChkThermometer");
  taskFactory.Register<Padps1ChkVClamp>             ("Padps1ChkVClamp");

  taskFactory.Register<Padps1CalCleanup>            ("Padps1CalCleanup");
  taskFactory.Register<Padps1CalSaveFile>           ("Padps1CalSaveFile");
  taskFactory.Register<Padps1CalSetup>              ("Padps1CalSetup");

  taskFactory.Register<Padps1VrfSetup>              ("Padps1VrfSetup");
  taskFactory.Register<TestVoltageForce>            ("TestVoltageForce");
  taskFactory.Register<TestVoltageMeasure>          ("TestVoltageMeasure");
  taskFactory.Register<TestForceCurrent>            ("TestForceCurrent");
  taskFactory.Register<TestMeasureCurrent>          ("TestMeasureCurrent");
  taskFactory.Register<TestSmallMeasureCurrent>     ("TestSmallMeasureCurrent");
  taskFactory.Register<TestSmallForceCurrent>       ("TestSmallForceCurrent");
  taskFactory.Register<Padps1VrfCleanup>            ("Padps1VrfCleanup");

	return true;
}


// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
	return true;
}
