//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Naomi Nguyen 
// Module: TestIDRegistry.hxx
// Created: 20080527
// Description: Test ID registry for dctm char 
//
// 20080527 - Naomi Nguyen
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

{ "dctm_char: DCMeter_MeasureNoise_Test",                 10000000,   20000000 },
{ "dctm_char: DCMeter_DutConnect_Test",                   20000000,   30000000 },
{ "dctm_char: DCMeter_DutDisconnect_Test",                30000000,   40000000 },

{ "dctm_char: DC_Source_DUT_Connect_Test",                40000000,   50000000 },
{ "dctm_char: DC_Source_DUT_Waveform",                	  50000000,   60000000 },
{ "dctm_char: DC_Source_Rate_Measurement",                60000000,   70000000 },
{ "dctm_char: DC_Source_Low_FrequencyNoise_SPIO_Test",    70000000,   80000000 },
{ "dctm_char: DC_Source_NoneZeroNoise_Test",    	  80000000,   90000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
