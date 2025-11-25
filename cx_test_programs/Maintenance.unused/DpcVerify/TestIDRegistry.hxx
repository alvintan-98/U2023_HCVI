//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for DPCVerify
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
// Description                                  First    Last+1
// ------------------------------------------ --------- ---------

{ "dpc_vrf: Initialize",                       10000000, 11000000 },
{ "dpc_vrf: PMU ForceV",                      500000000,600000000 },
{ "dpc_vrf: PMU ForceI",                      600000000,700000000 },
{ "dpc_vrf: PMU MeasureV",                    700000000,800000000 },
{ "dpc_vrf: PMU MeasureI",                    800000000,900000000 },
{ "dpc_vrf: PMU MeasureI CM",                 400000000,500000000 },
{ "dpc_vrf: Pin CMP",                         200000000,250000000 },
{ "dpc_vrf: Pin ForceV",                      100000000,120000000 },
{ "dpc_vrf: Pin ForceI",                       22000000, 23000000 },
{ "dpc_vrf: Pin ALComm",                       30000000, 40000000 },
{ "dpc_vrf: Pin Leakage",                      25000000, 26000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

