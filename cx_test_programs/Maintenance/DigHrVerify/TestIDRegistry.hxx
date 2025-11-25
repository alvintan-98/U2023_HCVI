//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for DigHrVerify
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
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

{ "DigHr Verify Init",                             100000000,  200000000 },
{ "DigHr Verify Board and Driver Init",            200000000,  300000000 },
{ "DigHr Verify Offset DAC",                       400000000,  500000000 },
{ "DigHr Verify Filter and V-Range",               500000000,  600000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};
