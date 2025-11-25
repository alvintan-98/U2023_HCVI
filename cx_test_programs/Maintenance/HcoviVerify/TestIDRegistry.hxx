//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for HcoviVerify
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

{ "HCOVI Verify Configuration Check",             10000,    50000 },
{ "HCOVI Verify Temperature Check",               50000,  1000000 },
{ "HCOVI Verify Force Voltage",                 1000000,  1500000 },
{ "HCOVI Verify Measure Voltage",               1500000,  2000000 },
{ "HCOVI Verify Force Current",                 2000000,  2500000 },
{ "HCOVI Verify Measure Current",               2500000,  3000000 },
{ "HCOVI Verify Force Small Current Ranges",    3000000,  3500000 },
{ "HCOVI Verify Small Current Ranges Measure",  3500000,  4000000 },
{ "HCOVI Verify Parallel Current Measure",      4000000,  4500000 },
{ "HCOVI Verify Differential Measure",          4500000,  5000000 },
{ "HCOVI Verify Voltage Clamps",                5000000,  5500000 },
{ "HCOVI Verify Current Clamps",                5500000,  6000000 },
{ "HCOVI Verify Parallel Bus",                  6000000,  6500000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
