//
// Copyright (C) LTX Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: FMIConsistencyTest.cpp
// Created: Nov 20, 2013
// Description:
//

#include <unit_test/LtxSutMacros.h>
#include <EV_String.hxx>
#include <string>

TEST(FMIConsistency)
{
  char *customer_dir = getenv("CUSTOMER_DIR");

  // find the first "/" after /opt/ltx/releases
  char *slashPos = strchr(customer_dir + 19, '/');

  EV_String fpgaPath;
  fpgaPath.copy(customer_dir, slashPos - customer_dir + 1);
  fpgaPath.concat("common/fpga");

  EV_String command;
  command.copy(customer_dir, slashPos - customer_dir + 1);

  std::string path(getenv("ARCH_NAME") ? : "");
  path += "/bin/FMIConsistencyChecker -path ";
  command.concat(path.c_str());
  command.concat(fpgaPath);

  cout << "Running command: " << command << endl;

  int stat = system(command.getString());
  CHECK_EQUAL(0, WEXITSTATUS(stat));
}

SIMPLE_RUN_ALL();
