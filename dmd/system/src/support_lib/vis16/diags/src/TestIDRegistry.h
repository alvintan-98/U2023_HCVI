#pragma once

#include "diagRegistryClass.hxx"

namespace{
DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First         Last+1
// ------------------------------------------          -----         ------

// Checker
{ "Version Register Chk",                               20000000,     40000000 },
{ "Test R_W Registers",                                 40000000,     60000000 },
{ "Test Temp Sensor",                                   60000000,     80000000 },
{ "Test Selftest Multiplexer",                          80000000,    100000000 },
{ "Test Single Measurement",                           100000000,    120000000 },
{ "Test Multiple Measurement",                         120000000,    140000000 },
{ "Test Periodic Measurement",                         140000000,    160000000 },
{ "Test Pulsed Measurement",                           160000000,    180000000 },
{ "Test Kelvin Unit",                                  180000000,    200000000 },
{ "Test Trigger Connection",                           200000000,    220000000 },
{ "Test TMS Base Functions",                           220000000,    240000000 },
{ "Test Slew Rate with TMS",                           240000000,    260000000 },
{ "Test Slew Rate",                                    260000000,    280000000 },
{ "Test CalMux Force Current",                         280000000,    300000000 },
{ "Test CalMux Force Voltage",                         300000000,    320000000 },
{ "Test VComp Go_NoGo",                                320000000,    340000000 },
{ "Test IComp Go_NoGo",                                340000000,    360000000 },
{ "Test DiffVM",                                       360000000,    380000000 },
{ "Test DiffVM CMRR",                                  380000000,    400000000 },
{ "Test ADC Input Filter",                             400000000,    420000000 },
{ "Test Sine Generator",                               420000000,    430000000 },
{ "CAL Data Dump",                                     430000000,    430010000 },
{ "CAL EEPROM Stress Test",                            430010000,    430020000 },
{ "Save Cal data to file",                             430020000,    430030000 },
{ "Restore Cal data from file",                        430030000,    430040000 },
{ "DUT IO Check",                                      430040000,    440090000 },
{ "Smart Matrix Version Chk",                          440090000,    450000000 },

// Calibration
{ "CAL EEPROM Reset",                                  440000000,    440100000 },
{ "Cal Test Version Register",                         440100000,    460000000 },
{ "Load Resistor Calibration",                         460000000,    480000000 },
{ "Voltage Range Calibration",                         480000000,    500000000 },
{ "CMRR_I_Calibration",                                500000000,    520000000 },
{ "Current Range Calibration",                         520000000,    540000000 },
{ "Current Range Calibration Internal",                540000000,    560000000 },
{ "Diff Voltage Range Calibration",                    560000000,    580000000 },
{ "Check Temperature",                                 580000000,    600000000 },

// Verification
{ "Load Resistor Verification",                        600000000,    620000000 },
{ "Voltage Range Verification",                        620000000,    640000000 },
{ "CMRR I Verification",                               640000000,    660000000 },
{ "Current Range Verification",                        660000000,    680000000 },
{ "Diff Voltage Range Verification",                   680000000,    700000000 },
{ "Voltage Check",                                     700000000,    710000000 },
{ "Measure Current Leakage",                           720005000,    730000000 },

// Cleanup
{ "Clean Up Test",                                     710000000,    710005000 },

//store restore
{ "Store EEPROM CAL Data",                             710005000,    720000000 },
{ "Restore EEPROM CAL Data",                           720000000,    720005000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator

};

}// end of namespace
