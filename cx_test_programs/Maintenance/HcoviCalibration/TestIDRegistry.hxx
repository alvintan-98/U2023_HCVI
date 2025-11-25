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

// HCOVI Calibration
{ "HCOVI Calibration Configuration Check",             10000,    49999 },
{ "HCOVI Calibration Force Voltage",                 1000000,  1499999 },
{ "HCOVI Calibration Measure Voltage",               1500000,  1999999 },
{ "HCOVI Calibration Measure Current",               2000000,  2999999 },
{ "HCOVI Calibration Small Current Ranges Measure",  3000000,  3999999 },
{ "HCOVI Calibration Force Current",                 4000000,  4999999 },
{ "HCOVI Calibration Force Small Current Ranges",    5000000,  5999999 },
{ "HCOVI Calibration Parallel Current Measure",      6000000,  6999999 },
{ "HCOVI Calibration Cleanup Check",                   50000,    99999 },
// End HCOVI Calibration

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
