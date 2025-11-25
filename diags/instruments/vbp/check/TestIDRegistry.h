//
// Author: 
// Module: VTestIDRegistry_chk.cpp
//         03/08/2016 - Created.
// Description: Test ID registry for VTHCTL checker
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
        // Description                                            First       Last+1
        // ------------------------------------------             -----       ------

        { "Internal Event Bus Test",                               5000000,   10000000 },
        { "Temperature Sensor Test",                              10000000,   10005000 },
        { "Fan Speed Test",                                       10005000,   10007000 },
        { "Event Bus Test",                                       10007000,   10020000 },
        { "Inter-IMA Event Bus Test",                             10020000,   10022000 },
        { "Cal Bus Relay Test",                                   10022000,   10040000 },
        { "Inter IMA Cal Bus Test",                               10040000,   10050000 },
        { "TMU Mux Test",                                         10050000,   10060000 },
        { "PCIe Bus Test",                                        10070000,   10075000 },
        { "DC Force Voltage Chk",                                 10100000,   10120000 },
        { "DC Force Current Chk",                                 10120000,   10140000 },
        { "DC Measure Voltage Chk",                               10140000,   10160000 },
        { "Register Test",                                        10180000,   10260000 },
        { "DC Force Voltage Cal",                                 10300000,   10305000 },
        { "DC Force Current Cal",                                 10305000,   10310000 },
        { "DC Measure Voltage Cal",                               10310000,   10315000 },
        { "DC Force Voltage Vrf",                                 10350000,   10355000 },
        { "DC Force Current Vrf",                                 10355000,   10365000 },
        { "DC Measure Voltage Vrf",                               10365000,   10375000 },
        { "System EEPROM Validation",                             10375000,   10385000 },
        { "Data Sequencer Test",                                  10385000,   10395000 },
        { "Clean Up Test",                                        10395000,   10396000 },
        { "PDB Test",                                             10396000,   10397000 },
        { "Power Monitor BackPlane Test",                         10397000,   10600000 },
        { "Power Monitor VTREF Test",                             10600000,   11000000 },
        { "DUT Board SPI Bus Test",                               11000000,   12000000 },
        { "DUT Board I2C Bus Test",                               12000000,   12500000 },
        { "DUT Board I2C EEPROM Bus Test",                        12500000,   13000000 },
        { "DUT Board Status Signal Test",                         13000000,   14000000 },
        { "DUT Board Utility Power Test",                         14000000,   15000000 },
        { "CBITs Test",                                           15000000,   16000000 },
        { "DUT Board Event Bus Test",                             16000000,   17000000 },
        { "Reference Clock Status",                               17000000,   18000000 },
        { "DUT Board IO Test",                                    19000000,   20000000 },
        { "DDS Register test",                                    20000000,   21000000 },
        { "cmiService Chk",                                       21000000,   22000000 },
        //////////////////////////////////////////////////////////////////////////
        { "", 0, 0 } // Array terminator
};
