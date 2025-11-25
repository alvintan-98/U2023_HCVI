//
// Copyright (C) LTX Corporation 2011
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UtsoLoadingTestLib.cpp
// Created: Jan 03, 2011
// Description:
//   This unit test was added to regression test for SPR133060 which discovered that
//   the unit test framework was not getting the semaphore before loading in EUT utso 
//   libraries and if they contained global variables like the PinML below, then its
//   constructor ultimately calls code that needs the semaphore.
//

#include <unit_test/LtxUtso.h>
#include <TestProg.hxx>

#include <Unison.h>

PinM GPinM = "Lonely";
PinML GPinML = "in_pins";

TEST(GPinMTest)
{
  CHECK_EQUAL("Lonely", GPinM.GetName());
  CHECK_EQUAL("in_pins", GPinML.GetName());
}
