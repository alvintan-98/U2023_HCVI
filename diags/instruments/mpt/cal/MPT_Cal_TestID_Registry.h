//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2012 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: MPT_Check_TestID_Registry.h
// Created: September 12, 2012
// Description:
//             TestIDs for MPT cal.
//
// History:
//            2012/09/12  -mpb- Created.
//            2013/01/07  -nbg- Added PPMU Voltage Cals.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <diagRegistryClass.hxx>

static DiagRegistry MPT_cal_Registry[]
= {

//////////////////////////////////////////////////////////////////////////
// Description                                           	First           	Last
// --------------------------------------------          	-----           	------
   { "Load Default Cal",                              	100,            200 },
   { "Load Calfile",                             	200,            300 },
   { "Save Calfile",                              	300,            400 },
   { "PPMU Voltage Force Cal",                   	100000000,      110000000 },
   { "PPMU Voltage Measure Cal",                 	110000000,      120000000 },
   { "PPMU Current Force Range A Cal",           	120000000,      122000000 },
   { "PPMU Current Force Range B Cal",           	122000000,      124000000 },
   { "PPMU Current Force Range C Cal",           	124000000,      126000000 },
   { "PPMU Current Force Range D Cal",           	126000000,      128000000 },
   { "PPMU Current Force Range E Cal",           	128000000,      130000000 },
   { "PPMU Current Measure CMRR Range A Cal",    	130000000,      132000000 },
   { "PPMU Current Measure CMRR Range B Cal",    	132000000,      134000000 },
   { "PPMU Current Measure CMRR Range C Cal",    	134000000,      136000000 },
   { "PPMU Current Measure CMRR Range D Cal",    	136000000,      138000000 },
   { "PPMU Current Measure CMRR Range E Cal",    	138000000,      140000000 },
   { "PPMU Current Measure Range A Cal",         	140000000,      142000000 },
   { "PPMU Current Measure Range B Cal",         	142000000,      144000000 },
   { "PPMU Current Measure Range C Cal",         	144000000,      146000000 },
   { "PPMU Current Measure Range D Cal",         	146000000,      148000000 },
   { "PPMU Current Measure Range E Cal",         	148000000,      150000000 },
   { "PPMU Voltage Clamp Cal",                   	150000000,      160000000 },
   { "PPMU Current Clamp Range A Cal",           	160000000,      162000000 },
   { "PPMU Current Clamp Range B Cal",           	162000000,      164000000 },
   { "PPMU Current Clamp Range C Cal",           	164000000,      166000000 },
   { "PPMU Current Clamp Range D Cal",           	166000000,      168000000 },
   { "PPMU Current Clamp Range E Cal",           	168000000,      170000000 },

   { "BandGap Temperature Cal",              	 	170000000,      172000000 },
   { "DAC Overlap Cal",                      	 	172000000,      174000000 },

   { "PPMU F Range A Cal for Driver Impedance", 	200000000,      210000000 },
   { "DVH Level Cal for Driver Impedance",		210000000,      220000000 },

   { "ADC Range A Cal",                  		300000000,      310000000 },
   { "ADC Range B Cal",                	 		310000000,      320000000 },
   { "Resistor Cal",                       	 	320000000,      330000000 },
   { "DVH Level Cal",                    		330000000,      340000000 },
   { "DVL Level Cal",                    		340000000,      350000000 },
   { "VTT Level Cal",                    		350000000,      360000000 },
   { "TCAL Level Cal",                  	 	360000000,      370000000 },

   { "Comparator Level Cal",                            370000000,      380000000 },
   { "Driver Output Impedance Cal",                     380000000,      390000000 },

   { "ADC Range A Factory Cal",                         400000000,      410000000 },
   { "ADC Range B Factory Cal",                         410000000,      420000000 },
   { "DVH Level Factory Cal",                           420000000,      430000000 },
   { "PPMU Current Force Range A Factory Cal",          430000000,      440000000 },
   { "PPMU Voltage Measure Factory Cal",                440000000,      450000000 },

   { "Pin Vernier Cal",                                 500000000,      510000000 },
   { "Clock Vernier Cal",                               510000000,      520000000 },
   { "Bit Cell Alignment TX 533MHz Only",               520000000,      530000000 },
   { "Bit Cell Alignment TX RX All Frequencies",        530000000,      540000000 },
   { "TX Clock Divider Cal" ,                           540000000,      550000000 },
   { "RX Clock Divider Cal",                            550000000,      560000000 },
   { "Drive Align",                                     560000000,      570000000 },
   { "Compare Align",                                   570000000,      580000000 },
   { "Vernier Span Cal",                                580000000,      590000000 },
   { "Pipe Stage Align",                                590000000,      600000000 },
   { "De-skew Setup",                                   600000000,      610000000 },
   { "Drive Pipe Meas",                                 610000000,      620000000 },

   { "PPMU Voltage Force PreCal",           	        700000000,      710000000 },
   { "PPMU Voltage Measure PreCal",           	        710000000,      720000000 },

   { "PPMU Current Force Range A PreCal",           	720000000,      730000000 },
   { "PPMU Current Force Range B PreCal",           	730000000,      740000000 },
   { "PPMU Current Force Range C PreCal",           	740000000,      750000000 },
   { "PPMU Current Force Range D PreCal",           	750000000,      760000000 },
   { "PPMU Current Force Range E PreCal",           	760000000,      770000000 },

   { "PPMU Current Measure Range A PreCal",           	770000000,      780000000 },
   { "PPMU Current Measure Range B PreCal",           	780000000,      790000000 },
   { "PPMU Current Measure Range C PreCal",           	790000000,      800000000 },
   { "PPMU Current Measure Range D PreCal",           	800000000,      810000000 },
   { "PPMU Current Measure Range E PreCal",           	810000000,      820000000 },

   { "PPMU Voltage Clamp PreCal",           	        820000000,      830000000 },

   { "PPMU Current Clamp Range A PreCal",           	830000000,      840000000 },
   { "PPMU Current Clamp Range B PreCal",           	840000000,      850000000 },
   { "PPMU Current Clamp Range C PreCal",           	850000000,      860000000 },
   { "PPMU Current Clamp Range D PreCal",           	860000000,      870000000 },
   { "PPMU Current Clamp Range E PreCal",           	870000000,      880000000 },

   { "DVH Level PreCal",                    		880000000,      890000000 },
   { "DVL Level PreCal",                    		890000000,      900000000 },
   { "VTT Level PreCal",                    		900000000,      910000000 },
   { "TCAL Level PreCal",                    		910000000,      920000000 },
   { "Comparator Level PreCal",                 	920000000,      930000000 },

   //////////////////////////////////////////////////////////////////////////
   { "", 0, 0 } // Array terminator
};
