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

{ "Initialize HVVI Calibration",                10000000, 11000000 },
{ "Common Mode Range",                          11000000, 12000000 },
{ "Force Voltage",                              12000000, 14000000 },
{ "Super Differential Amplifiers",              14000000, 16000000 },
{ "Measure Voltage",                            16000000, 18000000 },
{ "Measure Current",                            18000000, 19000000 },
{ "Measure Small Current",                      19000000, 20000000 },
{ "Force Current",                              20000000, 21000000 },
{ "Force Small Current",                        21000000, 22000000 },
{ "Zero Current Offset",                        22000000, 23000000 },
{ "Calibration Cleanup",                        23000000, 24000000 },
{ "Transient Detect Calibration",               24000000, 25000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
