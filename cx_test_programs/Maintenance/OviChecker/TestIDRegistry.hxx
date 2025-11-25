//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for OviChecker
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

{ "EEProm Test",                  500000,  1000000 },
{ "Configuration Check",         1000000,  1050000 },
{ "Temperature Test",            1050000,  1200000 },
{ "FPGA Test",                   1200000,  2000000 },
{ "Register Diagnostics",        2000000,  2200000 },
{ "CBits Register Test",         2200000,  3000000 },
{ "10V Reference",               3000000,  4000000 },
{ "Force V Measure V",           4000000,  5000000 },
{ "Force I Measure Clamp V",     5000000,  6000000 },
{ "Force V Measure Zero I",      6000000,  7000000 },
{ "Channel to Channel",          7000000,  8000000 },
{ "ADC Sampling",                8000000,  9000000 },
{ "Modulation",                  9000000, 10000000 },
{ "Synchronous Bus, Mode 2",    10000000, 10500000 },
{ "Synchronous Bus, Mode 3",    10500000, 11000000 },
{ "Alarms",                     11000000, 11200000 },
{ "Alarms, Positive Error",     11200000, 11700000 },
{ "Alarms, Negative Error",     11700000, 12000000 },
{ "Measure Differential",       12000000, 13000000 },
{ "Analog Relays",              13000000, 14000000 },
// Dut IO test has 2 subtitles:
{ "Ovi DUT IO Test",            14000000, 15000000 },
{   "DUT Bus Test",             14000000, 14500000 },
{   "DUT Connection Test",      14500000, 15000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
