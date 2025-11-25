//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for Vi16BVerify
//
// 20071105 - Lew Mullen
//   The 2nd (start) column is the first ID to be used.
//   The 3rd (end) column is the last legal value + 1,
//   e.g. to use IDs 1000 to 1129, use "1000, 1130", (not "1000, 1129")
//

#ifndef WIN32

#include "diagRegistryClass.hxx"

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

{ "Initialize VI16B Verify",                    10000000, 11000000 },
{ "VI16B Verify Force Voltage",                 11000000, 17000000 },
{ "VI16B Verify Measure Voltage",               17000000, 24000000 },
{ "VI16B Force Current Verification",           24000000, 30000000 },
{ "VI16B Small Force Current Verification",     30000000, 34000000 },
{ "VI16B Verify Measure Current",               34000000, 40000000 },
{ "VI16B Small Measure Current Verification",   40000000, 44000000 },
{ "VI16B Differential Measure Verification",    44000000, 90000000 },
{ "VI16B Voltage Clamps Verification",          90000000, 93000000 },
{ "VI16B Current Clamps Verification",          93000000, 96000000 },
{ "VI16B Verify Cal Temperature",               96000000, 97000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
