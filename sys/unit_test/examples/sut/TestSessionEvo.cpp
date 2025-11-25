//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: TestSessionEvo.cpp
// Created: Oct 26, 2007
// Description:
//   Verify that loading a evo file sets up a legacy session.
//
// Jul 2010: Removed this test from Makefile because legacy mode is not intended
//           to be supported. Leaving source files here as a way to document this.
//

#include <unit_test/LtxSutMacros.h>
#include <TestProg.hxx>
#include <mtplib/mtp_client.hxx>


bool MySetupFunction()
{
  UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
  //	UtlResourceManager->GenerateLegacyResources();
 
  return true;
}


LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("ExprSpec.evo", MySetupFunction);
