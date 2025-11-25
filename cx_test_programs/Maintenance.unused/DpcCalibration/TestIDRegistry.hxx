//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Locknath Shil
// Module: TestIDRegistry.hxx
// Created: 20080303
// Description: Test ID registry for DPC Calibration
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
{ "dpc_cal: PMU_ForceV",                       10000000, 11000000 },
{ "dpc_cal: PMU_ForceI",                       11000000, 12000000 },
{ "dpc_cal: PMU_MeasV",                        12000000, 13000000 },
{ "dpc_cal: PMU_MeasI",                        13000000, 14000000 },
{ "dpc_cal: PMU_MeasI_CM",                     14000000, 15000000 },
{ "dpc_cal: Pin_V",                            15000000, 17000000 },
{ "dpc_cal: Pin_V_Compare",                    17000000, 20000000 },
{ "dpc_cal: Pin_V_Commutator",                 20000000, 21000000 },
{ "dpc_cal: Pin_ILoad",                        21000000, 23000000 },
{ "dpc_cal: Pin_Speed",                        23000000, 24000000 },
{ "", 0, 0 } // Array terminator
};

