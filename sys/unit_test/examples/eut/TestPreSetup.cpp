//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: TestPreSetup.cpp
// Created: Sep 05, 2007
// Description:
//

#include <unit_test/LtxEutMacros.h>

#include <stdio.h>

bool MyPreSetupFunction()
{
  printf("This is my pre-setup function. This should print BEFORE 'Loading...'\n");

  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP( "./ExternalLib.utso", "AdapterBoard.uno",
                                     MyPreSetupFunction);
