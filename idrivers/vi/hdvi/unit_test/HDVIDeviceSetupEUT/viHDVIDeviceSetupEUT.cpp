/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
#include "dev/unit_test/UTL_UnitTestEutMacros.h"
#include "dev/UTLDriver.h"
#include "testerbus/manager/TesterBusIf.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
  // temporary (EUT is to be run in sim only)
  // hack to allow EUT to run on tester
  // was set in /vobs/sys/unit_test/utils/EnvSetup.cpp
  unsetenv("DMD_TESTER_MODE");

  using_sim = LTXC::Core::TesterBusIf().isSimMode(); // sim or real tester

  //	NOTE:
  //
  //	Driver loading is now done in EnvSetup.cpp by LoadUnisonDrivers
  //	which occurs between presetup and postsetup. As a result the ProcessEvent
  //	call for preload needs to move into the postsetup
  //

  return true;
}

bool PostSetup(void)
{
	if (SetActiveAdapterboard("my_lb"))
		return true;
	return false;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("viHDVIDeviceSetupEUTLIB.utso", "viHDVIDeviceSetupEUT.uno", PreSetup, PostSetup);
