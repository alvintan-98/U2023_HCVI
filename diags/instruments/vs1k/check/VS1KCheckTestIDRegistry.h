#pragma once
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2010 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Henry Benson
// Module: VS1KCheckTestIDRegistry.h
// Created: Sept 10, 2012
// Description:
//             Implementation of test ids for VS1K checker
//
//////////////////////////////////////////////////////////////////////////////////////
//


#include <diagRegistryClass.hxx>

static DiagRegistry VS1K_ck_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                                         First           Last+1
    // ------------------------------------------          -----           ------
    { "ID Prom Chk",                                       100000000,      110000000 },
    { "FPGA Rev Chk",                                      110000000,      120000000 },
    { "Temperature Chk",                                   120000000,      130000000 },
    { "Databus Uniqueness Chk",                            130000000,      140000000 },
    { "Reset Chk",                                         140000000,      150000000 },
    { "Address Bus Uniqueness Chk",                        150000000,      160000000 }, 
    { "Bulk Interlock Chk",                                160000000,      170000000 },
    { "Cable Interlock Chk",                               170000000,      180000000 },
    { "DUT Site On Chk",                                   180000000,      190000000 },
    { "Channel DAC Uniqueness Chk",                        190000000,      200000000 },
    { "Temperature Sensor Chk",                            200000000,      210000000 },
    { "Measure Ground Chk",                                210000000,      220000000 },
    { "Measure VREFs Chk",                                 220000000,      230000000 },
    { "Measure Supplies Chk",                              230000000,      240000000 },
    { "Calibration ISink Chk",                             240000000,      250000000 },
    { "Bulk Ref Chk",                                      250000000,      260000000 }, 
    { "VProg IProg Chk",                                   260000000,      270000000 },
    { "Bulk HVEN Chk",                                     270000000,      280000000 },
    { "Sweep VProg Chk",                                   280000000,      290000000 },
    { "Source VRanges Chk",                                290000000,      300000000 },
    { "Meter Filter Chk",                                  300000000,      310000000 }, 
    { "Source Bandwidth Settings Chk",                     310000000,      320000000 },
    { "Integrator Out Chk",                                320000000,      330000000 },
    { "Source Bandwidth Risetime Chk",                     330000000,      340000000 },
    { "Source Bandwidth Falltime Chk",                     340000000,      350000000 },
    { "IClamp Enable Chk",                                 350000000,      360000000 },
    { "IClamp Gain Chk",                                   360000000,      370000000 },
    { "Current Measurement Chk",                           370000000,      380000000 },
    { "Current Ranges Chk",                                380000000,      390000000 },
    { "Ammeter Supply Stability Chk",                      390000000,      400000000 },
    { "Loopback Source and Voltmeter Chk",                 400000000,      410000000 },
    { "Loopback Bandwidth Settings Chk",                   410000000,      420000000 },
    { "Small Voltages Chk",                                420000000,      430000000 },
    { "Energy Reserve Chk",                                430000000,      440000000 },
    { "Energy Threshold Chk",                              440000000,      450000000 },
    { "DUT Interconnect Chk",                              500000000,      510000000 },

   //////////////////////////////////////////////////////////////////////////
   { "", 0, 0 } // Array terminator
};

