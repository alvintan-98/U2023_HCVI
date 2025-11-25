#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//
// Author: Cheng-Wei Lee
// Module: GX1_CalIDRegistry.h
// Created: Apr. 3, 2013
// Description: Test ID registry for GX1 cal
//
//   The 2nd (start) column is the first ID to be used.
//   The 3rd (end) column is the last legal value + 1,
//   e.g. to use IDs 1000 to 1129, use "1000, 1130", (not "1000, 1129")
//

#include "diagRegistryClass.hxx"

static DiagRegistry localRegistry[]
= {
	//////////////////////////////////////////////////////////////////////////
	// Description                                         First        Last+1
	// ------------------------------------------          -----      ------

	{ "Resistor Cal",                                    11000000,    11500000 },
	{ "ADC Cal",                                         11500000,    12000000 },
	{ "Measure Voltage Cal",                             12000000,    13000000 },
	{ "Force Voltage Cal",                               13000000,    14000000 },
	{ "Force Current Cal (Range 200uA)",                 14000000,    14002000 },
	{ "Force Current Cal (Range 2mA)",                   14002000,    14004000 },
	{ "Force Current Cal (Range 50mA)",                  14004000,    15000000 },
	{ "Measure Current Cal (Range 2uA)",                 15000000,    15001000 },
	{ "Measure Current Cal (Range 20uA)",                15001000,    15002000 },
	{ "Measure Current Cal (Range 200uA)",               15002000,    15003000 },
	{ "Measure Current Cal (Range 2mA)",                 15003000,    15004000 },
	{ "Measure Current Cal (Range 50mA)",                15004000,    16000000 },
	{ "Clamp Voltage Cal",                               16000000,    16500000 },
	{ "Clamp Current Cal",                               16500000,    17000000 },
	{ "PreDrive High Cal (HV)",                          17000000,    17001000 },
	{ "PreDrive High Cal (HS)",                          17001000,    17002000 },
	{ "PreDrive Low Cal (HV)",                           17002000,    17003000 },
	{ "PreDrive Low Cal (HS)",                           17003000,    17004000 },
	{ "PreDrive Term Cal (HV)",                          17004000,    17005000 },
	{ "PreDrive Term Cal (HS)",                          17005000,    17006000 },
	{ "PreDrive High Cal (SS)",                          17006000,    17007000 },
	{ "PreDrive Low Cal (SS)",                           17007000,    17008000 },
	{ "PreDrive Term Cal (SS)",                          17008000,    17009000 },

	{ "PreDAC Control Cal",                              17009000,    17010000 },
	{ "DAC Control Cal",                                 17010000,    18000000 },

	{ "Comparator Level Cal",                            18000000,    19000000 },
	{ "PreROUT Cal",                                     19000000,    19050000 },
	{ "PreROUT Cal (SS)",                                19005000,    19100000 },
	{ "RLoad Cal",                                       19100000,    19200000 },
	{ "Drive High Cal (HV)",                             19200000,    19201000 },
	{ "Drive High Cal (HS)",                             19201000,    19202000 },
	{ "Drive Low Cal (HV)",                              19202000,    19203000 },
	{ "Drive Low Cal (HS)",                              19203000,    19204000 },
	{ "Drive Term Cal (HV)",                             19204000,    19205000 },
	{ "Drive Term Cal (HS)",                             19205000,    19206000 },
	{ "Driver Impedance Cal",                            19206000,    19300000 },
	{ "Driver Impedance Cal (SS)",                       19300000,    20000000 },
	{ "Drive High Cal (SS)",                             20000000,    20001000 },
	{ "Drive Low Cal (SS)",                              20001000,    20002000 },
	{ "Drive Term Cal (SS)",                             20002000,    20003000 },
	{ "RLoad Cal (SS)",                                  20003000,    20200000 },

	{ "ADC Vrf",                                         62000000,    62001000 },
	{ "Measure Voltage Vrf",                             62001000,    63000000 },
	{ "Force Voltage Vrf",                               63000000,    64000000 },
	{ "Force Current Vrf (Range 200uA)",                 64000000,    64002000 },
	{ "Force Current Vrf (Range 2mA)",                   64002000,    64004000 },
	{ "Force Current Vrf (Range 50mA)",                  64004000,    65000000 },
	{ "Measure Current Vrf (Range 2uA)",                 65000000,    65001000 },
	{ "Measure Current Vrf (Range 20uA)",                65001000,    65002000 },
	{ "Measure Current Vrf (Range 200uA)",               65002000,    65003000 },
	{ "Measure Current Vrf (Range 2mA)",                 65003000,    65004000 },
	{ "Measure Current Vrf (Range 50mA)",                65004000,    65900000 },
	{ "Full Current Vrf",                                65900000,    66000000 },
	{ "Clamp Voltage Vrf",                               66000000,    66500000 },
	{ "Clamp Current Vrf",                               66500000,    67000000 },
	{ "Comparator Level Vrf",                            67000000,    68000000 },
	{ "Driver Impedance Vrf",                            68000000,    68100000 },
	{ "RLoad Vrf",                                       68100000,    69000000 },
	{ "Drive High Vrf (HV)",                             69000000,    69001000 },
	{ "Drive High Vrf (HS)",                             69001000,    69002000 },
	{ "Drive Low Vrf (HV)",                              70002000,    70003000 },
	{ "Drive Low Vrf (HS)",                              70003000,    70004000 },
	{ "Drive Term Vrf (HV)",                             70004000,    70005000 },
	{ "Drive Term Vrf (HS)",                             70005000,    70006000 },
	{ "FV Oscillation Vrf",                              70006000,    70007000 },
	{ "Drive High Vrf (SS)",                             70007000,    70008000 },
	{ "Drive Low Vrf (SS)",                              70008000,    70009000 },
	{ "Drive Term Vrf (SS)",                             70009000,    70010000 },
	{ "Driver Impedance Vrf (SS)",                       70001000,    70101000 },
	{ "RLoad Vrf (SS)",                                  70101000,    70200000 },
	{ "PPMU Rise Time Vrf",                              70201000,    70300000 },
	{ "Current Compliance Vrf",                          70300000,    70400000 },

	{ "ADC Chk",                                         80000000,    80001000 },
	{ "Measure Voltage Chk",                  			 80001000,    81000000 },
	{ "Force Voltage Chk",                  			 81000000,    82000000 },
	{ "Force Current Chk (Range 200uA)",                 82000000,    82002000 },
	{ "Force Current Chk (Range 2mA)",                   82002000,    82004000 },
	{ "Force Current Chk (Range 50mA)",                  82004000,    83000000 },
	{ "Measure Current Chk (Range 2uA)",                 83000000,    83001000 },
	{ "Measure Current Chk (Range 20uA)",                83001000,    83002000 },
	{ "Measure Current Chk (Range 200uA)",               83002000,    83003000 },
	{ "Measure Current Chk (Range 2mA)",                 83003000,    83004000 },
	{ "Measure Current Chk (Range 50mA)",                83004000,    84000000 },
	{ "Clamp Voltage Chk",                  			 84000000,    85000000 },
	{ "Drive High Chk (HV)",                             85000000,    85001000 },
	{ "Drive High Chk (HS)",                             85001000,    85002000 },
	{ "Drive Low Chk (HV)",                              85002000,    85003000 },
	{ "Drive Low Chk (HS)",                              85003000,    85004000 },
	{ "Drive Term Chk (HV)",                             85004000,    85005000 },
	{ "Drive Term Chk (HS)",                             85005000,    86000000 },
	{ "Comparator Level Chk",                            86000000,    87000000 },
	{ "Driver Impedance Chk",                  			 87000000,    88000000 },

	//////////////////////////////////////////////////////////////////////////
	{ "", 0, 0 } // Array terminator
};
