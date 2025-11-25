//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for Vi16Verify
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

{ "Initialize VI16 Verify",                     100000000, 101000000 },
{ "VI16 Verify Force Voltage",                  101000000, 103000000 },
{ "VI16 Verify Measure Voltage",                103000000, 107000000 },
{ "VI16 Force Current Verification",            107000000, 110000000 },
{ "VI16 Small Force Current Verification",      110000000, 112000000 },
{ "VI16 Verify Measure Current",                112000000, 115000000 },
{ "VI16 Small Measure Current Verification",    115000000, 117000000 },
{ "VI16 Differential Measure Verification",     117000000, 128000000 },
{ "VI16 Voltage Clamps Verification",           128000000, 130000000 },
{ "VI16 Current Clamps Verification",           130000000, 132000000 },
{ "VI16 Verify Cal Temperature",                132000000, 133000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
