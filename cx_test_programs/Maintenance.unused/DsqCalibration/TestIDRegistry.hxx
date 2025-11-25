//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Locknath Shil
// Module: TestIDRegistry.h
// Created: 20080509
// Description: Test ID registry for DSQ Calibration
//
//   The 2nd (start) column is the first ID to be used.
//   The 3rd (end) column is the last legal value + 1,
//   e.g. to use IDs 1000 to 1129, use "1000, 1130", (not "1000, 1129")
//

#include "diagRegistryClass.hxx"

DiagRegistry localRegistry[]
= {
//
// Test Name                                   First     Last
//                                             TestID    TestID+1
// ------------------------------------------  --------  --------
{ "dsq_cal: Initialize",                       10000000, 11000000 },
{ "dsq_cal: AC Calibration",                   11000000, 12000000 },
{ "dsq_cal: TMU Calibration",                  12000000, 13000000 },
{ "", 0, 0 } // Array terminator
};

