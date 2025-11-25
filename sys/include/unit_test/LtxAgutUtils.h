#pragma once

////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Xcerra Corporation  2015
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
// Header file for AGUTs
//

#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "LtxUnitTestUtils.h"
#include "LtxUtso.h"
#include "LtxEutUtils.h"

void GUIPlayer(const char* cmd);
void GUIPlayerSync();
bool GUIPlayerSetup(std::string homeDir, std::string buildName, std::string simName, bool withTester, bool withHardware);
bool GUIPlayerCleanup(std::string homeDir, std::string buildName, std::string simName, bool withTester, bool withHardware);
int UTAGUTRunTests(int argc, char** argv, const char* utso[]);
