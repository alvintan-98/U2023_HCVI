#include "diagRegistryClass.hxx"

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////

//NOTE: The 'u' at the end of each test number tells the
//      compiler to treat this number as unsigned.

// Description                                  First             Last+1
// ------------------------------------------   -----             ------
	{"General Calibration",               	 1000000000u,    1030000000u },
	{"Channel Calibration",               	 1000000000u,    1200000000u },
	{"Dump Calibration to file",		 1200000000u,    1300000000u },
	{"Load Calibration from file",        	 1300000000u,    1400000000u },
	{"Calibration Status",		         1400000000u,    1500000000u },
	{"Store HDVI EEPROM CAL Data",           1500000000u,    1600000000u }, 
	{"Restore HDVI EEPROM CAL Data",         1600000000u,    1700000000u },
	{"Record Temperature for Cal",           1700000000u,    1800000000u },

//////////////////////////////////////////////////////////////////////////
	{ "", 0, 0 } // Array terminator

};
