//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for DPCChecker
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

{ "dpc_ck: Initialize",                        10000000, 11000000 },
{ "dpc_ck: AREC",                              11000000, 12000000 },
{ "dpc_ck: At Speed",                          12000000, 13000000 },
{ "dpc_ck: Burst Compare",                     13000000, 14000000 },
{ "dpc_ck: Clock Rate",                        14000000, 15000000 },
{ "dpc_ck: DLL Voltage",                       15000000, 16000000 },
{ "dpc_ck: Driver Shape",                      16000000, 17000000 },
{ "Dpc DUT IO Test",                           17000000, 18000000 },
{ "dpc_ck: Edge Placement",                    18000000, 19000000 },
{ "dpc_ck: Format",                            19000000, 20000000 },
{ "dpc_ck: History RAM",                       20000000, 21000000 },
{ "dpc_ck: HVDP Connector",                    21000000, 22000000 },
{ "dpc_ck: ID EEprom",                         22000000, 23000000 },
{ "dpc_ck: Board ID",                          23000000, 24000000 },
{ "dpc_ck: Keep Alive",                        24000000, 25000000 },
{ "dpc_ck: Match",                             25000000, 26000000 },
{ "dpc_ck: Memory",                            26000000, 27000000 },
{ "dpc_ck: Multiplex",                         27000000, 33000000 }, // larger range
{ "dpc_ck: Multiplex SyncBusMasterEnable",     33000000, 34000000 },
{ "dpc_ck: Pin Comparator",                    34000000, 35000000 },
{ "dpc_ck: Pin Driver",                        35000000, 36000000 },
{ "dpc_ck: Pin Load",                          36000000, 37000000 },
{ "dpc_ck: PMU",                               37000000, 38000000 },
{ "dpc_ck: Receive Memory",                    38000000, 39000000 },
{ "dpc_ck: Register",                          39000000, 40000000 },
{ "dpc_ck: Send Memory",                       40000000, 41000000 },
{ "dpc_ck: SVM LVM",                           41000000, 42000000 },
{ "dpc_ck: Sync Bus Clock",                    42000000, 45000000 }, // larger range
{ "dpc_ck: Sync Bus Trigger",                  45000000, 48000000 }, // larger range
{ "dpc_ck: Temperature",                       48000000, 49000000 },
{ "dpc_ck: TMU Bus Arm",                       49000000, 50000000 },
{ "dpc_ck: TMU Bus Start",                     50000000, 51000000 },
{ "dpc_ck: TMU Bus Stop",                      51000000, 52000000 },
{ "dpc_ck: Timing Set",                        52000000, 53000000 },
{ "dpc_ck: Vernier Linearity",                 53000000, 54000000 },
{ "dpc_ck: Relay Test",      	               54000000, 55000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};
