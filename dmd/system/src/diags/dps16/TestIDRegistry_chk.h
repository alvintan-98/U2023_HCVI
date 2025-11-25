//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for OviCalibration
//
// 20071105 - Lew Mullen
//   The 2nd (start) column is the first ID to be used.
//   The 3rd (end) column is the last legal value + 1,
//   e.g. to use IDs 1000 to 1129, use "1000, 1130", (not "1000, 1129")
//

#include "diagRegistryClass.hxx"

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

{ "Read FPGA Version",                                  10000000,    30000000 },
{ "Check Dps16 Memory",                                 30000000,   130000000 },
{ "Verify the Dps16 ADC",                              130000000,   150000000 },
{ "Verify Dps16 Force Voltage",                        150000000,   170000000 },
{ "Verify Dps16 Measure Current",                      170000000,   190000000 },
{ "Verify Dps16 Current Limit",                        190000000,   210000000 },
{ "Verify Dps16 4A Gang Mode",                         210000000,   230000000 },
{ "Verify Dps16 8A Gang Mode",                         230000000,   250000000 },
{ "Verify Dps16 16A Gang Mode",                        250000000,   270000000 },
{ "Check Dps16 site control",                          270000000,   290000000 },
{ "Dps16 Cp Continuity",                               290000000,   310000000 },
{ "Dps16 Cp Iddq",                                     310000000,   330000000 },
{ "Dps16 Cp 2A",                                       330000000,   350000000 },
{ "Dps16 Cp 4A",                                       350000000,   370000000 },
{ "Dps16 Cp 8A",                                       370000000,   390000000 },
{ "Dps16 Cp 16A",                                      390000000,   410000000 },
{ "Dps16 DUT IO Test",                                 400000000,   420000000 },
{ "Store DPS16 EEPROM CAL Data",                       420000000,   420001000 }, 
{ "Restore DPS16 EEPROM CAL Data",                     420001000,   420002000 },
{ "Dps16 Clean Up Test",                               420000000,   420000100 },
//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator

};
