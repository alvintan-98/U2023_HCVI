//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for DigHsbChecker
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

{ "DIGHSB Initialization",                      110000000, 110500000 },
{ "DIGHSB Temperature Test",                    110500000, 111000000 },
{ "DIGHSB FPGA Rev Test",                       111000000, 112000000 },
{ "DIGHSB Register Test",                       112000000, 114000000 },
{ "DIGHSB Memory Test",                         114000000, 130000000 },
{ "DIGHSB Offset DAC Test",                     130000000, 131000000 },
{ "DIGHSB ADC Data Bits Test",                  131000000, 132000000 },
{ "DIGHSB Diff Mode Comp DAC Test",             132000000, 133000000 },
{ "DIGHSB Clock Gen Test",                      133000000, 134000000 },
{ "DIGHSB UTP Average Test",                    134000000, 157000000 },
{ "DIGHSB Burst Transfer Test",                 157000000, 159000000 },
{ "DIGHSB SyncBus Test",                        159000000, 160000000 },
{ "DIGHSB ABUS Relay Path Test",                160000000, 161000000 },
{ "DIGHSB CBUS Relay Path Test",                161000000, 162000000 },
{ "DIGHSB Path Relay Test",                     162000000, 163000000 },
{ "DIGHSB Overrange Detect Test",               163000000, 164000000 },
{ "DIGHSB Exhaustive Burst Transfer Test",      164000000, 197000000 },
{ "DigHsb DUT IO Test",                         197000000, 200000000 },
{ "DIGHSB Checker Clean Up Test",				200000000, 200100000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
