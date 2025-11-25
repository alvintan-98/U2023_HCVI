//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: TestBothSetups.cpp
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

bool MyPostSetupFunction()
{
  printf("This is my post-setup function. This should print AFTER 'Loading...'\n");

  return true;
}


LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP( "./ExternalLib.utso", "AdapterBoard.uno",
                                              MyPreSetupFunction, MyPostSetupFunction );

