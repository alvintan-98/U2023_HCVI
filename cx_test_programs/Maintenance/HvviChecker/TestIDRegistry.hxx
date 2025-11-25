//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Naomi Nguyen 
// Module: TestIDRegistry.hxx
// Created: 20080204
// Description: Test ID registry for HvviChecker
//
// 20080204 - Naomi Nguyen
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

{ "hvvi_ck: Initialization",                    11000000,  12000000 },
{ "hvvi_ck: FPGA",                              12000000,  13000000 },
{ "hvvi_ck: Thermometer",                       13000000,  14000000 },
{ "hvvi_ck: Diag Registers",                    15000000,  16000000 },
{ "hvvi_ck: ForceV MeasV",                      16000000,  17000000 },
{ "hvvi_ck: ForceV Meas Zero I",                18000000,  19000000 },
{ "hvvi_ck: ForceI Meas Clamp V",               19000000,  20000000 },
{ "hvvi_ck: Differential Meas V",               20000000,  21000000 },
{ "hvvi_ck: Modulation",                        23000000,  24000000 },
{ "hvvi_ck: Channel to Channel",                24000000,  25000000 },
{ "hvvi_ck: Clamp Alarms",                      25000000,  26000000 },
{ "hvvi_ck: Gate Alarms",                       26000000,  27000000 },
{ "hvvi_ck: Sync Bus",                          27000000,  28000000 },
{ "hvvi_ck: Relay Status",                      28000000,  29000000 },
{ "HvVi DUT IO Test",                           29000000,  30000000 },
{ "hvvi_ck: Power Rail Switches",               30000000,  31000000 },
{ "hvvi_ck: Intelligent Power Metering",        31000000,  32000000 },
{ "hvvi_ck: Transient Detect Tests",            32000000,  33000000 },


//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
