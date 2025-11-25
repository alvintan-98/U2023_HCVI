//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080408
// Description: Test ID registry for Vi16Calibration
//
// 20080408 - Sean Frost
//   Created based on a previous version, stolen from Vi16checker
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

{ "Initialize VI16 Calibration",                            10000000,  10500000 },
{ "VI16 Calibration EEPROM Test",                           10500000,  11000000 },
{ "VI16 Calibration Thermometer Test",                      11000000,  11500000 },
{ "VI16 Force Voltage Calibration",                         70000000,  71000000 },
{ "VI16 High Accuracy Measure Voltage Calibration",         71000000,  72000000 }, 
{ "VI16 High Accuracy Force Voltage Calibration",           72000000,  73000000 },
{ "VI16 Measure Voltage Calibration",                       73000000,  83000000 },
{ "VI16 Force Current Calibration",                         84000000,  86000000 },
{ "VI16 Measure Current Calibration",                       86000000,  88000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
