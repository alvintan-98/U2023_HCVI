//
// Copyright (C) LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Chuck Brooks
// Module: AwgHsbCalTestIDRegistry.hxx
// Created: 20080117
// Description: Test ID registry for AwgHsb calibration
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
// Description                                     First    Last+1
// ------------------------------------------    --------  --------
{ "AWGHSB Calibrate Tester Initialize",           1000000,  2000000 },
{ "AWGHSB Calibrate AwgHsb Initialize",           2000000,  3000000 },
{ "AWGHSB Calibrate External Load Resistance",    3000000,  4000000 },
{ "AWGHSB Calibrate Instrument",                  4000000, 12000000 },
{ "AWGHSB Calibrate Clean Up Test",              12000000, 60000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
