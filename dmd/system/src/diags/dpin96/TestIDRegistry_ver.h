//
// Copyright (C) Trillium A Division of LTX 2010
//               ALL RIGHTS RESERVED
//
// Author: Gagik S Hakobyan
// Module: TestIDRegistry.hxx
// Created: 20100514
// Description: Test ID registry for OviCalibration
//
//       - Gagik S Hakobyan
//   The 2nd (start) column is the first ID to be used.
//   The 3rd (end) column is the last legal value + 1,
//   e.g. to use IDs 1000 to 1129, use "1000, 1130", (not "1000, 1129")
//

#include "diagRegistryClass.hxx"

DiagRegistry localRegistry[] = 
{
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------
//
// the exact range to be counted from datalog when it is available
{ "External DC Verify",                    		500000,   600000 },
{ "DC Comparator Verify",                      	600000,   700000 },
{ "DC Driver Verify",       	               	700000,   800000 },
{ "DC F16 Verify ",       	               		800000,   900000 }, 
{ "DC Clamp Verify",       	               	    900000,   1000000},
{ "DC Measure Voltage Verify ",       	       1000000,   1100000}, 
{ "DC Force Current Verify",       	           1100000,   1200000},
{ "DC Measure Current Verify",       	       1200000,   1300000},

{ "DPIN96 AC Verify",       				   1300000,   1400000},
{ "Wide Skew",       						   1400000,   1500000},
{ "THBMVersionRegisterTask",       			   1500000,   1600000},
{ "THBMTestADCInterfaceVoltageTask",       	   1600000,   1700000},
{ "THBMInputOutputMatrixTestTask",       	   1700000,   1800000},
{ "Deskew Validation",       		           1800000,   1900000},
//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator

};
