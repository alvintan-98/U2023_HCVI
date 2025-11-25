//
// Copyright (C) LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Chuck Brooks
// Module: DigHsbCalTestIDRegistry.hxx
// Created: 20080117
// Description: Test ID registry for DigHsb calibration
//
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
{	"DIGHSB Calibrate Tester Initialize",       	1000000,  2000000  }, 
{	"DIGHSB Calibrate DigHsb Initialize",       	2000000,  3000000  },
{	"DIGHSB Calibrate Comp DAC",                	3000000,  8000000  },
{	"DIGHSB Calibrate Offset DAC",              	8000000,  9000000  },
{	"DIGHSB Calibrate PMU Connection",          	9000000,  10000000 },
{	"DIGHSB Calibrate Measure Path",            	10000000, 30000000 },
{	"DIGHSB Calibrate Clean Up Test",				30000000, 30010000 },
//////////////////////////////////////////////////////////////////////////
{"", 0, 0} // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
