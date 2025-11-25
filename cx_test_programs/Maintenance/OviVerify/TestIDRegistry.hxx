//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for OviVerify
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

{ "OVI Force Voltage Verification",                 15000000,   20000000 },
{ "OVI Measure Voltage Verification",               20000000,   25000000 },
{ "OVI Force Current Verification",                 25000000,   30000000 },
{ "OVI Small Force Current Verification",           30000000,   35000000 },
{ "OVI Measure Current Verification",               35000000,   45000000 },
{ "OVI Small Measure Current Verification",         45000000,   50000000 },
{ "OVI Measure Differential Voltage Verification",  50000000,   55000000 },
{ "OVI Test Force I Measure Clamp V",               55000000,   60000000 },
{ "OVI Test Force V Measure Clamp I",               60000000,   65000000 },
{ "OVI Temperature Check",                          65000000,   70000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
