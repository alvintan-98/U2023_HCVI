//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: SetupSegv.cpp
// Created: Nov 09, 2007
// Description:
//

#include <unit_test/LtxEutMacros.h>

bool MyBadSetupFunction()
{
  int *badPointer = NULL;

  int x = *badPointer;

  return true;
}


RUN_UTSO_WITH_SETUP( "./ExternalFails.utso", MyBadSetupFunction );

  
