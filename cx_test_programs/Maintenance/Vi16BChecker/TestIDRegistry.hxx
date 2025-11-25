//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for Vi16BChecker
//
// 20071105 - Lew Mullen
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

{ "Vi16B Initialize Checker",                        1000000,  2000000 },
{ "Vi16B Temperature Check",                         2000000,  3000000 },
{ "Vi16B FPGA Revision",                             3000000,  4000000 },
{ "Vi16B Register Diagnostics",                      5000000,  6000000 },
{ "Vi16B 10V Reference",                             6000000,  7000000 },
{ "Vi16B Force Voltage, Measure Voltage",            7000000, 10000000 },
{ "Vi16B Force Voltage, Measure Voltage (Factory)", 10000000, 11000000 },
{ "Vi16B Force Current, Clamp Voltage",             11000000, 12000000 },
{ "Vi16B Force Voltage, Measure Zero Current",      12000000, 13000000 },
{ "Vi16B Force +44V,-4V Measure Zero Current",      13000000, 14000000 },
{ "Vi16B ADC Sampling",                             26000000, 27000000 },
{ "Vi16B Channel to Channel",                       14000000, 15000000 },
{ "Vi16B Channel to Channel, Force +-44mA",         15000000, 16000000 },
{ "Vi16B Channel to Channel, Current Clamps",       16000000, 17000000 },
{ "Vi16B Synchronous Bus",                          17000000, 18000000 },
{ "Vi16B Alarms",                                   18000000, 19000000 },
{ "Vi16B Alarms, Pos V",                            19000000, 20000000 },
{ "Vi16B Alarms, Neg V",                            20000000, 21000000 },
{ "Vi16B Alarms, Pos I",                            21000000, 22000000 },
{ "Vi16B Alarms, Neg I",                            22000000, 23000000 },
{ "Vi16B Differential Measure",                     23000000, 24000000 },
{ "Vi16B Analog Relays",                            24000000, 25000000 },
{ "Vi16B DUT IO Test",                              25000000, 26000000 },
{ "Vi16B Readback Reg Diagnostics (Factory)",       36000000, 56000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
