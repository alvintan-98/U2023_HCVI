//
// Copyright (C) LTX 2008.
// 				 ALL RIGHTS RESERVED.
//
// Author: Shreyank Shah
// Module: TestIDRegistry.hxx
// Created: 20080624
// Description: Test ID registry for Vi16BCalibration
//
// 20080624 - Shreyank Shah
//   Created based on Vi16Calibration.
//

#ifndef WIN32

#include "diagRegistryClass.hxx"

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

{ "VI16BCAL Initialization",                            10000000,  10500000 },
{ "VI16BCAL CMR Calibration",                           20000000,  30000000 },
{ "VI16BCAL Force Voltage Calibration",                 30000000,  40000000 },
{ "VI16BCAL Measure Voltage Calibration",               40000000,  50000000 },
{ "VI16BCAL Force Current Calibration",                 50000000,  60000000 },
{ "VI16BCAL Measure Current Calibration",               60000000,  70000000 },
{ "VI16BCAL Measure Differential Voltage Calibration",  1000000000,  2000000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */

