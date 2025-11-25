//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Davit Baghdasaryan
// Module: TestIDRegistry_chk.h
// Created: 20100507
// Description: Test ID registry for Dpin96_chk
//
// 20071105 - Lew Mullen
//   The 2nd (start) column is the first ID to be used.
//   The 3rd (end) column is the last legal value + 1,
//   e.g. to use IDs 1000 to 1129, use "1000, 1130", (not "1000, 1129")
//
#ifndef DPIN96TestIDRegistry_chk_H
#define DPIN96TestIDRegistry_chk_H

#include "diagRegistryClass.hxx"

static DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

{ "PATE PE Type Test",                  			3000000,   5000000 },
{ "PMU Bus Leakage Test",                  			5000000,   7000000 },
{ "PMU Relay Leakage Test",                  		7000000,   9000000 },
{ "Crash Linux",                  					9000000,   11000000 },
{ "Write Default AC Cal Values to Eeprom",			11000000,   13000000 },//Calibration task
{ "ADC Controller Diag",                  			13000000,   15000000 },
{ "Compound Pulse AC Cal",                  		15000000,   17000000 },
{ "Dcm Apg concurrent burst",                  		17000000,   19000000 },
{ "Deskew Validation",                  			19000000,   21000000 },//Calibration task
{ "Deskew Validation Dual Active",                  21000000,   23000000 },
{ "ConCurrent Counter Test",                  		23000000,   25000000 },
{ "DCM data transfer Test",                  		25000000,   27000000 },
{ "64 bit Transfer Test",                  			27000000,   29000000 },
{ "Drive To Compare Offsets via Even Odd LB",		29000000,   31000000 },
{ "TDR Engine Test",                  				31000000,   33000000 },//Calibration task
{ "Vernier Linearity Errors",                  		33000000,   35000000 },
{ "Dynamic Format Logic",                  			35000000,   37000000 },
{ "Basic Omni",                  					37000000,   39000000 },
{ "Log Vernier Gate Delays",                  		39000000,   41000000 },
{ "Log Tincident Diff",                  			41000000,   43000000 },
{ "TIMER3",                  						43000000,   45000000 },
{ "Log Cal Ram",                  					45000000,   47000000 },
{ "Measure PE Temperature",                  		47000000,   49000000 },
{ "Basic Omni",                  					49000000,   51000000 },
{ "Scan Wave",                  					51000000,   53000000 },//etl task
{ "Even-Odd Width",                  				53000000,   55000000 },
{ "Even-Odd Width for Shmoo",                  		55000000,   57000000 },
{ "Even-Odd Termination Voltage",                  	57000000,   59000000 },
{ "BI Fast Fifo Write Test",                  		59000000,   61000000 },
//{ "Dpin96 TMS Test",                  				61000000,   63000000 },// This test is located in TestIDRegistry_cal.h file
{ "DC Comparator Pre-test",                  		63000000,   65000000 },
{ "DC Driver Pre-test",                  			65000000,   67000000 },
{ "DC FV16 Pre-test",                  				67000000,   69000000 },
{ "DC Clamp Pre-test",                  			69000000,   71000000 },
{ "DC Measure Voltage Pre-test",                  	71000000,   73000000 },
{ "DC Force Current Pre-test",                  	73000000,   75000000 },
{ "DC Measure Current Pre-test",                  	75000000,   77000000 },
{ "DC Comparator Measure Current Pre-test",			77000000,   79000000 },
{ "DC Correction Value Statistics",                 79000000,   81000000 },
{ "DC Error Statistics",                  			81000000,   83000000 },
{ "DC Cal Overall Results",                  		83000000,   85000000 },
{ "Dump Cal Constants",                  			85000000,   87000000 },
{ "DC Cal Errors per Channel",                  	87000000,   89000000 },
{ "DC Cal Errors per Cal Item",                  	89000000,   91000000 },
{ "DC Cal Errors Summary",                  		91000000,   93000000 },
{ "Dump Board Versions",                  			93000000,   95000000 },
{ "Caldiag Init",                  					95000000,   97000000 },

{ "Driver Reference Test",                  		97000000,   99000000 },
{ "Comparator Reference Test",                  	99000000,   101000000 },
{ "ADC Test Unabridged",                  			101000000,   103000000 },
{ "ADC Test",                  						103000000,   105000000 },
{ "Base Register Test",                  			105000000,   107000000 },
{ "PATE Register Test",                  			107000000,   109000000 },
{ "PMU FI-MI Test",                  				109000000,   111000000 },
{ "PMU FV-MV Test",                  				111000000,   113000000 },
{ "BI Health Check",                  				113000000,   115000000 },
{ "PATE PE Temperature Test",                  		115000000,   117000000 },
{ "Driver Disable Test",                  			117000000,   119000000 },
{ "PMU Clamp Test",                  				119000000,   121000000 },
{ "Hi Speed Comparator Switch Test",				121000000,   123000000 },
{ "MC DRAM R-W Test",                  				123000000,   125000000 },
{ "MC DRAM Walk-1 Addr Test",                  		125000000,   127000000 },
{ "MC Capture RAM Walk-1 Addr Test",				127000000,   129000000 },
{ "MC DRAM Stress Test",                  			129000000,   131000000 },
{ "MC Capture Mem Stress Test",                  	131000000,   133000000 },
{ "MC DMA Stream Loading Verify",                  	133000000,   135000000 },
{ "MC DMA Stream Loading Stress Test",				135000000,   137000000 },
{ "MC Basic Pattern Burst",                  		137000000,   139000000 },
{ "MC MNO bit walk test",                  			139000000,   141000000 },
{ "MC Repeat Test",                  				141000000,   143000000 },
{ "MC Progressive Repeat Test",                  	143000000,   145000000 },
{ "MC Loop Test",                  					145000000,   147000000 },
{ "MC Loop Boundary Test",                  		147000000,   149000000 },
{ "MC - Omni Multi-Period Test",                  	149000000,   151000000 },
{ "MC - Omni Expanded Period Bits Test",			151000000,   153000000 },
{ "MC Fail on Last Vector Test",                  	153000000,   155000000 },
{ "MC Fail per Channel Diag",                  		155000000,   157000000 },

{ "DMM Checker",                  					157000000,   157500000 },
{ "DMM Cal",                  					157500000,   158000000 },
{ "DMM Vrf",                  					158000000,   159000000 },
{ "AC Basic Test",                  				159000000,   161000000 },
{ "AC Char Basic",                  				161000000,   163000000 },
{ "Omni Register-Memory Test",                  	163000000,   165000000 },
{ "Memory Controller Register-Memory Test",			165000000,   167000000 },
{ "DC Driver Leakage Test",                  		167000000,   168000000 },
{ "DC Driver Leakage Loose Test",                  	168000000,   169000000 },
{ "Basic Scan Test",                  				169000000,   171000000 },
{ "Stress Scan Test",                  				171000000,   173000000 },
{ "Conditional Branch on Present Fail",				173000000,   175000000 },
{ "IC VPRAM exhaustive memory test",				175000000,   177000000 },
{ "VForce on PMUF-PMUS-MON",                  		177000000,   179000000 },
{ "Slew rate test",                  				179000000,   181000000 },
{ "Enable Drivers",                  				181000000,   183000000 },
{ "Trigger Reflection Test",                  		183000000,   185000000 },
{ "System Trigger Test",                  			185000000,   187000000 },
{ "Dpin96 Functional Test",                  		187000000,   189000000 },
{ "AC Cal Load Board Continuity Test",				189000000,   191000000 },
{ "Display Timing Edges Calibration Values",		191000000,   193000000 },//etl task
{ "DPIN96 Vernier Cal",                  			193000000,   195000000 },
{ "AC mini-cal functional test",                  	195000000,   197000000 },
{ "MC Tight Pattern Burst",                  		197000000,   199000000 },

{ "AC Vernier functionality verify",				199000000,   201000000 },
{ "VMC Vector Memory Fill Test",                  	201000000,   203000000 },
{ "VMC Vector Memory Shift And Fill",				203000000,   205000000 },
{ "VMC Vector Memory Test Using Fpga",				205000000,   207000000 },
{ "VMC Vector Memory Insert Test",                  207000000,   209000000 },
{ "VMC Vector Memory Delete Test",                  209000000,   211000000 },

{ "MC Vector DRAM Integrity Test",					211000000,   213000000 },
{ "MC Capture RAM Integrity Test",					213000000,   215000000 },
{ "VMC DCM Memory Fill Test",                  		215000000,   217000000 },
{ "VMC DCM Memory Shift And Fill Test",				217000000,   219000000 },
{ "VMC DCM Memory Test Using Fpga",                 219000000,   221000000 },
{ "Bitmap Scrambler Functional Test",				221000000,   223000000 },
{ "DPIN96 Multi-Channel Vernier Cal",				223000000,   225000000 },
{ "MC Capture RAM Deserializer Test",				225000000,   227000000 },
{ "Wide Skew",										227000000,	 229000000 },//verification task
{ "Vernier Cal Verify",								229000000,	 231000000 },//verification task
{ "DC Driver Leakage Tight Test",					231000000, 	 233000000 },//verification task
{ "Vernier",										233000000,	 235000000 },//verification task
{ "Comparator",										235000000,	 237000000 },//verification task
{ "Drive",											237000000,	 239000000 },//verification task
{ "Drive to Compare Offset",						239000000,	 241000000 },//verification task
{ "Temperature Baseline",							241000000,	 243000000 },//verification task
{ "Slot to Slot Timing",							243000000,	 245000000 },//verification task
{ "Fixture Cal",									245000000,	 247000000 },//verification task
{ "Get Nvm copy from Nvm mirror",					247000000,	 249000000 },//verification task
{ "Create AC Cal File With Data From EEPROM",		249000000,	 251000000 },//verification task
{ "Drive to Compare Offset",						251000000,	 253000000 },//verification task
{ "MC Scan Stream Loading Verify",					253000000,   255000000 },
{ "MC Parallel Stream Loading Verify",				255000000,   257000000 },
{ "Wide Skew Compare Side",							257000000,   259000000 },//verification task
{ "MC Capture Mem Functional Test",					259000000,   261000000 },
{ "MC Deep Capture Tagged Test",					261000000,   263000000 },
{ "Driver",											263000000,   265000000 },//verification task
{ "DUT IO Test",									265000000,   266000000 },
{ "DPIN96 DC Cal EEPROM Dump",						266000000,   266100000 },
{ "Register Write Stress Test",					266100000,   267000000 },
{ "Store DPIN96 EEPROM CAL Data",       267000000,   268000000 }, 
{ "Restore DPIN96 EEPROM CAL Data",     268000000,   269000000 },
{ "DPIN96 Clean Up Test",							  269000000,   270000100 },
{ "PMU High Voltage Leakage Chk",							  271000000,   273000000 },
//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator

};

#endif /* DPIN96TestIDRegistry_chk_H */
