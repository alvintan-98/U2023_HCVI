//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Locknath Shil
// Module: TestIDRegistry.h
// Created: 20080222
// Description: Test ID registry for DSQ Verify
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
{ "dsq_vrf: Verify AC",                        10000000, 30000000 },
{ "dsq_vrf: Verify TMU",                       30000000, 60000000 },
{ "", 0, 0 } // Array terminator
};

