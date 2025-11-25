#include "diagRegistryClass.hxx"

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////////////
// Description                                         	 First  			 Last+1
// ------------------------------------------         	 -----				 ------

//////////////////////////////////////////////////////////////////////////////////
// Description                                         	 First  		 Last+1
// ------------------------------------------         	 -----			 ------

//NOTE: The order of these tests is based off of the
//order of the test numbers found in CSCHDVITaskBase.h

//NOTE: The 'u' at the end of each test number tells the
//      compiler to treat this number as unsigned.

//NOTE: Check DMM is actually used in cal (hence the different number) but it is compiled with
//diags which is why it is included in this file.
{"Check DMM",						1500000000u,  		1600000000u },

// Factory Verification
{"Check calibration hardware",				2000000000u,		2010000000u },
{"VFVM Factory Verification",				2010000000u,		2020000000u },
{"VFIM Factory Verification",				2020000000u,		2030000000u },
{"IFVM Factory Verification",				2030000000u,		2040000000u },
{"IFIM Factory Verification",				2040000000u,		2050000000u },
{"VClamps Factory Verification",			2050000000u,		2060000000u },
{"IClamps Factory Verification",			2060000000u,		2070000000u },
{"PAS Factory Verification",				2070000000u,		2090000000u },
{"VM Differential Factory Verification",	2090000000u,		2100000000u },
{"Resource Factory Verification",			2100000000u,		2110000000u },

// Checker
{"Record Temperature for Chk",			        2500000000u,            2600000000u },
{"Characterize Temperature Chk",		        2600000000u,            3000000000u },
{"Check PAS Waveform",					3000000000u,   		3010000000u },
{"Check VIS Waveform",					3010000000u,   		3020000000u },
{"Ganging relays Diagnostics",				3020000000u,		3030000000u },
{"ADC Checker",						3030000000u,		3040000000u },
{"Check alarms",					3040000000u,		3050000000u },
{"Cal Usage Diagnostics",				3050000000u,		3060000000u },
{"Check VIS communication",				3060000000u,		3065000000u },
{"Check PAS communication",				3065000000u,		3070000000u },
{"Check events",					3070000000u,		3080000000u },
{"Check VIS relay matrix",				3080000000u,   		3090000000u },
//Reset check?                                          3090000000u,   		3100000000u },  //??
{"Group and Site Diagnostics",				3100000000u,		3110000000u },
//MEM check?                                            3110000000u,   		3120000000u },  //??
//VIS Capture?                                          3120000000u,   		3130000000u },  //??
{"Span Check Diagnostics",				3130000000u,		3140000000u },
{"Gang Check Diagnostics",				3140000000u,		3150000000u },
//NOTE: Leakage Test is in the original test grouping as a part of the checker but it is
//currently included as a part of the factory verification
{"Leakage Test",					3150000000u,		3160000000u },  //???
{"Differential Test",					3160000000u,		3170000000u },
{"Check local bus",					3170000000u,		3180000000u },
{"Check high speed bus",				3180000000u,		3190000000u },
//Jupiter check?                                        3190000000u,   		3200000000u },  //??
{"PAS Baseline Diagnostics",				3200000000u,		3210000000u },
{"Check powerup reset",					3210000000u,		3220000000u },
{"Check software reset",				3220000000u,		3230000000u },
{"Check SRAM",						3230000000u,		3240000000u },
{"Flash Diagnostics",					3240000000u,		3250000000u },
{"Check VIS capture memory",				3250000000u,		3260000000u },
//Flash diag?                                        	3260000000u,		3270000000u },  //??Duplicate?
{"DAC Correction Checker",				3270000000u,  		3280000000u },  //??
{"HDVI DUT IO Check",  					3280000000u,  		3290000000u },
{"HDVI Clean Up Test",  				3290000000u,  		3290001000u },
{"SR Out Checker",					3300000000u,		3310000000u },

// QuickCheck (Customer Verification)
{"Record Temperature for Vrf",			        4000000000u,             4020000000u },
{"VFIM Verification",				        4020000000u,             4030000000u },
{"IFVM Verification",				        4030000000u,             4040000000u },
{"VClamps Verification",			        4050000000u,             4060000000u },
{"IClamps Verification",			        4060000000u,             4070000000u },
{"PAS Verification",				        4070000000u,             4080000000u },
{"DAC Correction Checker",					4080000000u,		4090000000u },
{"Store HDVI EEPROM CAL Data",      4090000000u,             4100000000u }, 
{"Restore HDVI EEPROM CAL Data",    4100000000u,             4110000000u },
{"Continuity Test Chk",             4110000000u,             4120000000u },
{"DIB Test Chk",                    4120000000u,             4130000000u },

///////////////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};
