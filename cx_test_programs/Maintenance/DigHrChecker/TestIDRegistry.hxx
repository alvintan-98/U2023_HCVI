//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for DigHrChecker
//
// 20071105 - Lew Mullen
//   The 2nd (start) column is the first ID to be used.
//   The 3rd (end) column is the last legal value + 1,
//   e.g. to use IDs 1000 to 1129, use "1000, 1130", (not "1000, 1129")
//

#include "diagRegistryClass.hxx"

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                            First  Last+1
// -----------------------------          -----  ------

{ "DigHr Init Checker",                     200000000,  300000000 },
{ "DigHr Temperature",                      400000000,  500000000 },
{ "DigHr PLL",                              500000000,  600000000 },
{ "DigHr Registers",                        600000000,  700000000 },
{ "DigHr Data Bus",                         700000000,  800000000 },
{ "DigHr Memory",                           800000000,  900000000 },
{ "DigHr Sync Bus",                         900000000, 1000000000 },
{ "DigHr Relays",                          1000000000, 1100000000 },
{ "DigHr Burst Transfer",                  1200000000, 1300000000 },
{ "DigHR DUT IO Test",                     1300000000, 1400000000 },
{ "DigHr Exhaustive Burst Transfer Test",  1400000000, 1500000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};
