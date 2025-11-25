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

{ "Set Dps16 Calibration Values to Default",           500000000,   520000000 },
{ "Measure Dps16 Ref Voltages and Resistors",          520000000,   540000000 },
{ "Calibrate Dps16 ADC",                               540000000,   560000000 },
{ "Calibrate Dps16 Force Voltage",                     560000000,   580000000 },
{ "Calibrate Dps16 Current Measure",                   580000000,   600000000 },
{ "Calibrate Dps16 Current Limit",                     600000000,   620000000 },
{ "Print Dps16 Calibration",                           620000000,   640000000 },
//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator

};
