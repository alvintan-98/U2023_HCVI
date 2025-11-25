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

static DiagRegistry localRegistryMW[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                        First        Last+1
// ------------------------------------------         -----        ------
{ "HF AC sine loopback",                              400000000,   410000000 },
{ "LF AC sine loopback",                              410000000,   420000000 },
{ "LF AC arb loopback",                               430000000,   440000000 },
{ "HF AC arb loopback",                               440000000,   450000000 },
{ "LF AWG filter test",                               450000000,   460000000 },
{ "HF AWG filter test",                               460000000,   470000000 },
{ "HF square loopback",                               470000000,   480000000 },
{ "Calibrate PMU",                                    480000000,   490000000 },
{ "Verify PMU",                                       490000000,   500000000 },
{ "Calibrate LF AWG",                                 500000000,   510000000 },
{ "Verify LF AWG",                                    510000000,   520000000 },
{ "Calibrate HF AWG",                                 520000000,   530000000 },
{ "Verify HF AWG",                                    530000000,   540000000 },
{ "Calibrate LF ADC",                                 540000000,   550000000 },
{ "Verify LF ADC",                                    550000000,   560000000 },
{ "Calibrate HF ADC",                                 560000000,   570000000 },
{ "Verify HF ADC",                                    570000000,   580000000 },
{ "Clear Caldata",                                    580000000,   590000000 },
{ "LF AWG Baseline",                                  590000000,   600000000 },
{ "HF AWG Baseline",                                  600000000,   610000000 },
{ "LF AWG DC Test",                                   610000000,   620000000 },
{ "HF AWG DC Test",                                   620000000,   630000000 },
{ "LF ADC DC Test",                                   630000000,   640000000 },
{ "HF ADC DC Test",                                   640000000,   650000000 },
{ "HF ADC DC drift Test",                             650000000,   660000000 },
{ "HF ADC DC imp Test",                               660000000,   670000000 },
{ "LF ADC DC drift Test",                             670000000,   680000000 },
{ "Test Supply",                                      680000000,   690000000 },
{ "Fault Supply",                                     690000000,   700000000 },
{ "Test SRAM",                                        700000000,   710000000 },
{ "Test Temperatur Sensor",                           710000000,   720000000 },
{ "Test EEPROM",                                      720000000,   730000000 },
{ "Test Clock locking",                               730000000,   740000000 },
{ "Test PMU Diag",                                    740000000,   750000000 },
{ "Read K-Grade",                                     750000000,   760000000 },
{ "Set K-Grade",                                      760000000,   770000000 },
{ "Clear K-Grade",                                    770000000,   780000000 },
{ "LF AWG trigger test",                              780000000,   790000000 },
{ "HF AWG trigger test",                              790000000,   800000000 },
{ "LF ADC trigger test",                              800000000,   810000000 },
{ "Multiwave Blocktransfer Test",                     810000000,   820000000 },
{ "Align ADC-DAC RAM Interface",                      820000000,   830000000 },
{ "meas AGND",                                        830000000,   840000000 },
{ "Multiwave DUT IO Test",                            840000000,   850000000 },
{ "Multiwave Clean Up Test",                          850000000,   860001000 },
{ "Store MWAVE EEPROM CAL Data",                      860000000,   870000000 }, 
{ "Restore MWAVE EEPROM CAL Data",                    870000000,   880000000 },
{ "Reset EEPROM Cal Data",                            880000000,   890000000 },
//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator

};
