//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: TestSessionUno.cpp
// Created: Oct 26, 2007
// Description:
//   Verify that loading a uno file sets up a unison session.
//


#include <unit_test/LtxSutMacros.h>
#include <TestProg.hxx>
#include <mtplib/mtp_client.hxx>


TEST(UnisonSessionFromUno)
{
  CHECK_EQUAL(EVX_UNISON_SESSION_TYPE, MTP_Client::GetSessionType());
  CHECK_EQUAL(EVX_UNISON_SESSION_TYPE, EV_CURTP->getSessionType());
}

#include <dev/UTLDriverManager.h>
bool MyPreSetup()
{
#if 0
  // Got this code from Mark for faster startup

  UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();
  pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );

  //      these are the only physical drivers we need
  //
  //		dmd_system must be loaded first
  //
  pDM->LoadDriver("dmd_system");
  if (pDM->GetDriver("dmd_system") == NULL) 
        fprintf(stdout, "\n    Driver dmd_system failed to load\n");
  pDM->LoadDriver("global_dmd_digital");
  if (pDM->GetDriver("global_dmd_digital") == NULL)
    fprintf(stdout, "\n    Driver global_dmd_digital failed to load\n");
  pDM->LoadDriver("dpin96_digital");
  if (pDM->GetDriver("dpin96_digital") == NULL)
    fprintf(stdout, "\n    Driver dpin96_digital failed to load\n");

  pDM->Initialize();
#endif

  return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("ExprSpec.uno", MyPreSetup);
