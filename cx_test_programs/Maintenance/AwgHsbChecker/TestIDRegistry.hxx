//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for AwgHsbChecker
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

{ "awghsb: Initialization.",                           10000000, 11000000 },
{ "awghsb: FPGA Revision Test.",                       11000000, 12000000 },
{ "awghsb: Temperature Test.",                         12000000, 13000000 },
{ "awghsb: Register Test.",                            13000000, 14000000 },
{ "awghsb: Memory Test.",                              14000000, 16000000 },
{ "awghsb: Common Mode Offset Test.",                  16000000, 17000000 },
{ "awghsb: DAC Data Bits Test.",                       17000000, 18000000 },
{ "awghsb: Differential Mode Compensation DAC Test.",  18000000, 19000000 },
{ "awghsb: Relay Test.",                               19000000, 22000000 },
{ "awghsb: SYNC Bus Test.",                            22000000, 23000000 },
{ "awghsb: Clock Generator Test.",                     23000000, 24000000 },
{ "AwgHsb DUT IO Test",                                24000000, 25000000 },
{ "awghsb: Checker Clean Up Test",                     25000000, 26000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
