//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Locknath Shil
// Module: TestIDRegistry.hxx
// Created: 20080227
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
{ "dsq_ck: Initialize",                        10000000, 11000000 },
{ "dsq_ck: BoardIDT",                          11000000, 12000000 },
{ "dsq_ck: EEPROM",                            12000000, 13000000 },
{ "dsq_ck: FRAM",                              13000000, 14000000 },
{ "dsq_ck: HRAM",                              14000000, 15000000 },
{ "dsq_ck: LVM",                               15000000, 16000000 },
{ "dsq_ck: MCLKCounter",                       16000000, 17000000 },
{ "dsq_ck: MCLKReg",                           17000000, 18000000 },
{ "dsq_ck: MRAM",                              18000000, 19000000 },
{ "dsq_ck: Pattern",                           19000000, 20000000 },
{ "dsq_ck: Reg",                               20000000, 21000000 },
{ "dsq_ck: SyncBus",                           21000000, 22000000 },
{ "dsq_ck: Thermometer",                       22000000, 23000000 },
{ "dsq_ck: TMU",                               23000000, 24000000 },
{ "Dsq DUT IO Test",                           24000000, 25000000 },
{ "", 0, 0 } // Array terminator
};
