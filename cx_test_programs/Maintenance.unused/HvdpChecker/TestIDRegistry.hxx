//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20090302
// Description: Test ID registry for HvdpChecker
//
// Note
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

{ "HVDP_ck EEProm",                      2000000, 2100000 },
{ "HVDP_ck Thermometer",                 2100000, 2200000 },
{ "HVDP_ck FPGA",                        2200000, 2300000 },
{ "HVDP_ck HVDP_DUT_and_BUS_Relays",     2300000, 2400000 },
{ "HVDP_ck ABus1",                       2400000, 2500000 },
{ "HVDP_ck ABus2",                       2500000, 2600000 },
{ "HVDP_ck ABus3",                       2600000, 2700000 },
{ "HVDP_ck ABus4",                       2700000, 2800000 },
{ "HVDP_ck CalBus",                      2800000, 2900000 },
{ "HVDP_ck 8_to_1_Attenuator",           2900000, 3000000 },
{ "HVDP_ck DutLoad",                     3000000, 3100000 },
{ "HVDP_ck ByPass_Mode_Output_Accuracy", 3100000, 3200000 },
{ "HVDP_ck Drive_Mode_Output_Accuracy",  3200000, 3300000 },
{ "HVDP_ck Input_Impedance",             3300000, 3400000 },
//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
