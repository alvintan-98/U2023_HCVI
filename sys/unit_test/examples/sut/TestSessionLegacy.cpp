#ifdef UNUSED_CADENCE
//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: TestSessionLegacy.cpp
// Created: Oct 26, 2007
// Description:
//   Verify that calling UTSetSessionType from setup function overrides 
//   the default.
//

#include <unit_test/LtxSutMacros.h>
#include <TestProg.hxx>
#include <mtplib/mtp_client.hxx>


bool MySetupFunction()
{
  UTSetSessionType(EVX_CADENCE_SESSION_TYPE);
 
  return true;
}
 

SIMPLE_RUN_ALL_WITH_SETUP(MySetupFunction)
#endif // UNUSED_CADENCE
