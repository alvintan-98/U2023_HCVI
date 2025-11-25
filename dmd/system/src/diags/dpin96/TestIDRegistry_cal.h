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

static DiagRegistry localRegistry[] = 
{
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------
//
// the exact range to be counted from datalog when it is available
{ "Init Cal Files",                      		499900,   500000 },
{ "External DC Cal",                      		500000,   500400 },
{ "Pipeline Cal",                      			500400,   500800 },
{ "Pipeline Verify",                   			500800,   600000 },
{ "DC Gnd Level Cal",                      		600000,   600400 },
{ "DC Comparator Cal",                      	600400,   600800 },
{ "DC Driver Cal",       	               		601200,   601600 },
{ "DC FV16 Cal",       	               	    	601600,   601800 },
{ "DC Clamp Cal",       	               	    602200,   602600 },
{ "DC Measure Voltage Cal",       	        	602600,   603000 },
{ "DC Force Current Cal",       	        	603000,   603400 },
{ "DC Measure Current Cal",       	        	604000,   604200 },
{ "DC Comparator Measure Current Cal",       	604600,   605000 },

{ "Reset EEPROM contents",       				605000,   605200 },
{ "EEPROM to file",       						605200,   605400 },
{ "File to EEPROM",       						605400,   605600 },
{ "DMM Level Char",       						605600,   605800 },
{ "DPIN96 AC Cal",       						605800,   606300 },

{ "Backup Nvm",       							606300,   606500 },
{ "Slot to Slot Timing" ,       				606500,   606700 },
{ "Create AC Cal File With Data From EEPROM",   606700,   606900 },

{ "Comparator",    								606900,   607000 },
{ "Driver",    									607000,   607300 },
{ "Driver To Compare Offset",    				607300,   607600 },
{ "Vernier",    								607600,   607800 },
{ "Temperatur Baseline",    					607800,   608000 },
{ "AC Temperature Compensation",                608000,   608800 },

/// Verification

{ "External DC Verify",							700000,	  800000 },
{ "DC Comparator Verify",						800000,	  900000 },
{ "DC Driver Verify",							900000,	  1000000},
{ "DC FV16 Verify",								1000000,  1100000},
{ "DC Clamp Verify",							1100000,  1200000},
{ "DC Measure Voltage Verify",					1200000,  1300000},
{ "DC Force Current Verify",					1300000,  1400000},
{ "DC Measure Current Verify", 					1400000,  1500000},
{ "DC Comparator Measure Current Verify",		1500000,  1600000},
{ "DC PPMU-DUT Path Resistance Cal",       		1600000,  1700000},

/// Checker
{ "DC MI Performance Verify",           		1700000,  1800000},
{ "Dpin96 TMS Test",                  			1800000,  1900000},

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator

};
