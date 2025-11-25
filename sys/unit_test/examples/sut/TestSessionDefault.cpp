//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: TestSessionDefault.cpp
// Created: Oct 26, 2007
// Description:
//   Verify that loading no file defaults to a unison session.
//


#include <unit_test/LtxSutMacros.h>
#include <TestProg.hxx>
#include <mtplib/mtp_client.hxx>

TEST(UnisonDefaultSession)
{
  CHECK_EQUAL(EVX_UNISON_SESSION_TYPE, MTP_Client::GetSessionType());
  CHECK_EQUAL(EVX_UNISON_SESSION_TYPE, EV_CURTP->getSessionType());
}

SIMPLE_RUN_ALL();
