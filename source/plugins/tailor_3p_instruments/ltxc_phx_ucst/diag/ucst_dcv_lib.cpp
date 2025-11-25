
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


#include "UCST_BoardIDTest.h"
#include "UCST_RegisterTest.h"
#include "HvSwitchTest.h"
#include "LevelsEventTest.h"
#include "SwitchDelayTest.h"
#include "UCST_LoadCal.h"
#include "UCST_EventBus.h"

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
#if 0
	taskFactory.Register<ExampleUcstDiag /*diagnostic class*/>
		("ExampleUcstDiag");	// String name associated with diagnostic class. 
							// This string appears in xml file in DCV_TEST_CLASS field.
							// Normally, this string should match the C++ class name
							// exactly.
#endif
	taskFactory.Register<UCST_BoardIDTest> ("UCST_BoardIDTest");
	taskFactory.Register<DacAccuracy>      ("DacAccuracy");
	taskFactory.Register<HvSwitchTest>     ("HvSwitchTest");
	taskFactory.Register<UCST_RegisterTest>("UCST_RegisterTest");
	taskFactory.Register<LevelsEventTest>  ("LevelsEventTest");
	taskFactory.Register<SwitchDelayTest>  ("SwitchDelayTest");
	taskFactory.Register<UCST_LoadCal>     ("UCST_LoadCal");
	taskFactory.Register<UCST_EventBusTest>("UCST_EventBusTest");
	return true;
}

// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
	return true;
}
