//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for SsbaChecker
//
// 20071105 - Lew Mullen
//   The 2nd (start) column is the first ID to be used.
//   The 3rd (end) column is the last legal value + 1,
//   e.g. to use IDs 1000 to 1129, use "1000, 1130", (not "1000, 1129")
//

#ifndef TESTSCAPE

#include "diagRegistryClass.hxx"

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

{ "SSBA Configuration Check",           10000000,  11000000 },
{ "SSBA EEPROM Test",                   11000000,  12000000 },
{ "SSBA Thermometer Test",              12000000,  13000000 },
{ "SSBA FPGA Test",                     13000000,  14000000 },
{ "SSBA Board Init",                    14000000,  15000000 },
{ "SSBA Delay Timer Test",              15000000,  16000000 },
{ "SSBA Burst Transfer Test",           16000000,  17000000 },
{ "SSBA_CK OVI FIFO Test",              17000000,  18000000 },
{ "SBA REG A",                          18000000,  19000000 },
{ "SSBA Power Supply Test",             19000000,  20000000 },
{ "SSBA Relay Tests",                   20000000,  21000000 },
{ "SSBA_CK PMU Partial Relay Test",     21000000,  22000000 },
{ "SSBA_CK OVI Complete Relay Test",    22000000,  23000000 },
{ "SSBA Temperature Swing",             23000000,  24000000 },
{ "Ssba DUT IO Test",                   24000000,  25000000 },
{ "Ssba DUT Bus Test",                  24000000,  25000000 },
// Dut Power Test has a larger range so each LB has unique test ID
// Test IDs match Sba; see ../SbaChecker/TestIDRegistry.hxx
{ "Ssba DUT Power Test",                25000000,  27000000 },
{ "Cleanup",                            27000000,  28000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* TESTSCAPE (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* TESTSCAPE */
