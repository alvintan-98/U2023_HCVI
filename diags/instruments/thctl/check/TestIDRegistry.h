//
// Author: Cheng-Wei Lee
// Module: TestIDRegistry_chk.cpp
// Created: May 28, 2010
// Description: Test ID registry for THCTL checker
//
//   The 2nd (start) column is the first ID to be used.
//   The 3rd (end) column is the last legal value + 1,
//   e.g. to use IDs 1000 to 1129, use "1000, 1130", (not "1000, 1129")
//
//
// Any change is made in this file, please also update file ../calibration/TestIDRegistry.h


#include "diagRegistryClass.hxx"

static DiagRegistry localRegistry[]
= {
	//////////////////////////////////////////////////////////////////////////
	// Description                                         First  		Last+1
	// ------------------------------------------          -----  		------

	{ "Temperature Sensor Test",                            10000000,   10005000 },
	{ "Fan Speed Test",                                     10005000,   10007000 },
	{ "Event Bus Test",                                     10007000,   10020000 },
	{ "Inter-IMA Event Bus Test",                           10020000,   10022000 },
	{ "Cal Bus Relay Test",                                 10022000,   10040000 },
	{ "Inter IMA Cal and Analog Bus Test",                  10040000,   10050000 },
	{ "TMU Mux Test",                                       10050000,   10060000 },
	{ "PCIe Bus Test",                                      10070000,   10075000 },
	{ "DC Force Voltage Chk",                               10100000,   10120000 },
	{ "DC Force Current Chk",                               10120000,   10140000 },
	{ "DC Measure Voltage Chk",                             10140000,   10160000 },
	{ "Register Test",                                      10180000,   10260000 },
	{ "DC Force Voltage Cal",                               10300000,   10305000 },
	{ "DC Force Current Cal",                               10305000,   10310000 },
	{ "DC Measure Voltage Cal",                             10310000,   10315000 },
	{ "DC Force Voltage Vrf",                               10350000,   10355000 },
	{ "DC Force Current Vrf",                               10355000,   10365000 },
	{ "DC Measure Voltage Vrf",                             10365000,   10375000 },
	{ "System EEPROM Validation",                           10375000,   10385000 },
	{ "Data Sequencer Test for THCTL",                      10385000,   10395000 },
	{ "THCTL Clean Up Test",                                10395000,   10396000 },
	{ "PDB Test",                                           10396000,   10397000 },
	{ "Power Monitor Chk",                                  11000000,   12000000 },
	{ "cmiService Chk",                                     12000000,   13000000 },
	{ "Clock Signal Chk",                                   13000000,   14000000 },
	//////////////////////////////////////////////////////////////////////////
	{ "", 0, 0 } // Array terminator
};
