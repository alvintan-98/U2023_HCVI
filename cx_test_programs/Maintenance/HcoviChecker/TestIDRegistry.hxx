//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20080110
// Description: Test ID registry for HcoviChecker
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

{ "hcovi_ck: Initialize",                      10000000, 11000000 },
{ "hcovi_ck: EEPROM",                          11000000, 12000000 },
{ "hcovi_ck: Temperature",                     12000000, 13000000 },
{ "hcovi_ck: FPGA",                            13000000, 14000000 },
{ "hcovi_ck: ADC Reference",                   14000000, 15000000 },
{ "hcovi_ck: ADC Ref DGS to GND",              15000000, 16000000 },
{ "hcovi_ck: Analog Bus Relay",                16000000, 17000000 },
{ "hcovi_ck: Cal Bus Relay",                   17000000, 18000000 },
{ "hcovi_ck: Clamp Alarm",                     18000000, 19000000 },
{ "hcovi_ck: Compensation",                    19000000, 20000000 },
{ "hcovi_ck: Compensation Gain",               20000000, 21000000 },
{ "hcovi_ck: Compensation Time",               21000000, 22000000 },
{ "hcovi_ck: Diagnostic Registers",            22000000, 30000000 }, // larger range
{ "HcOvi DUT IO Test",                         30000000, 31000000 },
{ "hcovi_ck: FIFO",                            31000000, 32000000 },
{ "hcovi_ck: ForceI MeasureI",                 32000000, 33000000 },
{ "hcovi_ck: ForceI MeasureI DVM",             33000000, 35000000 }, // larger range
{ "hcovi_ck: ForceV MeasureV",                 35000000, 36000000 },
{ "hcovi_ck: ForceV MeasureV DVM",             36000000, 37000000 },
{ "hcovi_ck: ForceV MeasureV IRange",          37000000, 38000000 },
{ "hcovi_ck: ForceV MeasureI Zero",            38000000, 39000000 },
{ "hcovi_ck: Gate OnOff",                      39000000, 40000000 },
{ "hcovi_ck: Imon",                            40000000, 41000000 },
{ "hcovi_ck: IClamp",                          41000000, 42000000 },
{ "hcovi_ck: MeasureI Average",                42000000, 43000000 },
{ "hcovi_ck: MeasureI Average Single",         43000000, 44000000 },
{ "hcovi_ck: MeasureV Average Differential",   44000000, 45000000 },
{ "hcovi_ck: MeasureV Average",                45000000, 46000000 },
{ "hcovi_ck: MeasureV Channel to Channel",     46000000, 47000000 },
{ "hcovi_ck: MeasureV VRange",                 47000000, 48000000 },
{ "hcovi_ck: Parallel Bus",                    48000000, 49000000 },
{ "hcovi_ck: Sync Bus",                        49000000, 50000000 },
{ "hcovi_ck: VClamp",                          50000000, 51000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
