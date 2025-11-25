//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for AwgHrChecker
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

{ "AwgHR Initialize Checker",                         20000000,  21000000 },
{ "AwgHR FPGA Revision",                              21000000,  22000000 },
{ "AwgHR Temperature",                                22000000,  23000000 },
{ "AwgHR PLL",                                        23000000,  24000000 },
{ "AwgHR Registers",                                  24000000,  27000000 },
{ "AwgHR Data Bus",                                   27000000,  29000000 },
{ "AwgHR Memory",                                     29000000,  31000000 },
{ "AwgHR SyncBus",                                    31000000,  32000000 },
{ "AwgHR Relays",                                     32000000,  34000000 },
{ "AwgHR DUT IO Test",                                34000000,  35000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};
