//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Naomi Nguyen 
// Module: TestIDRegistry.hxx
// Created: 20080227
// Description: Test ID registry for HvviVerify
//
// 20080227 - Naomi Nguyen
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

{ "hvvi_vrf: Initialization",                   11000000,  12000000 },
{ "hvvi_vrf: Force Voltage",                    12000000,  13000000 },
{ "hvvi_vrf: Measure Voltage",                  13000000,  14000000 },
{ "hvvi_vrf: Force Current",                    14000000,  15000000 },
{ "hvvi_vrf: Force Small Current",              16000000,  17000000 },
{ "hvvi_vrf: Measure Current",                  17000000,  18000000 },
{ "hvvi_vrf: Measure Small Current",            19000000,  20000000 },
{ "hvvi_vrf: Differential Measurement",         20000000,  21000000 },
{ "hvvi_vrf: Gate Off",                         21000000,  22000000 },
{ "hvvi_vrf: Temperature",                      22000000,  23000000 },
{ "hvvi_vrf: Relay Status",                     23000000,  24000000 },
{ "hvvi_vrf: Transient Detect",                 24000000,  25000000 },
{ "hvvi_vrf: Voltage Transient Detect AC",		25000000,  26000000 },
{ "hvvi_vrf: Contact Resistance Test",			26000000,  27000000 },
{ "hvvi_vrf: Resistance Test",					27000000,  28000000 },
{ "hvvi_vrf: Clamp",                            28000000,  29000000 },
{ "hvvi_vrf: Measure Adc Deviation",            29000000,  30000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
