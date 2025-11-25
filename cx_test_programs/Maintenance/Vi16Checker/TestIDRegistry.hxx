//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for Vi16Checker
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

{ "Vi16 Initialize Checker",                        10000000,  10500000 },
{ "Vi16 EEPROM Test",                               10500000,  11000000 },
{ "Vi16 Thermometer Test",                          11000000,  11500000 },
{ "Vi16 FPGA Test",                                 11500000,  12000000 },
{ "Vi16 Read Back Register Test",                   12000000,  26000000 },
{ "Vi16 Diagnostic Register Test",                  26000000,  69000000 },
{ "Vi16 FIFO Control Register Test",                69000000,  70000000 },
{ "Vi16 Force Voltage Measure Voltage Test",        70000000,  71000000 },
{ "Vi16 Force DAC Bit Weight Test",                 71000000,  72000000 },
{ "Vi16 ADC Sampling Test",                         72000000,  83000000 },
{ "Vi16 10-Volt Reference Test",                    83000000,  84000000 },
{ "Vi16 Force Current Measure Voltage Clamp Test",  84000000,  86000000 },
{ "Vi16 Force Voltage Measure Zero Current Test",   86000000,  88000000 },
{ "Vi16 Channel-to-Channel Test",                   88000000,  90000000 },
{ "Vi16 Sync Bus Test",                             90000000,  91000000 },
{ "Vi16 Alarm Test",                                91000000,  91020000 },
{ "Vi16 Alarm Error and Clear Tests",               91020000,  91300000 },
{ "Vi16 Alarm Pos V Tests",                         91300000,  92000000 },
{ "Vi16 Alarm Neg V Tests",                         92000000,  93000000 },
{ "Vi16 Pos I Alarm Test",                          93000000,  94000000 },
{ "Vi16 Neg I Alarm Test",                          94000000,  95000000 },
{ "Vi16 Differential Measure Test",                 95000000, 101000000 },
{ "Vi16 DUT IO Test",                              101000000, 103000000 },
{ "Vi16 Analog Relay Test",                        103000000, 105000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
