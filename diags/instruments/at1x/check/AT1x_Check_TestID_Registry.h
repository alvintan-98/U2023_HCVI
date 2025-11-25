#pragma once
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2017 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Adel Sawaya
// Module : N/A
// Created: 10/03/2017
// Description:
//            Test ID reservations for each Dlog Title
//
// History:
//           10/03/2017   -asawaya- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "diagRegistryClass.hxx"

static DiagRegistry AT1x_ck_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                 First           Last
// ---------------------------------------     -----           ------
   { "HVAUTHZD Enable",                        100000000u,     105000000u },
   { "Temperature",                            105000000u,     110000000u },
   { "Register",                               110000000u,     120000000u },
   { "Power Monitor",                          120000000u,     125000000u },
   { "Power Monitor: HV_MON Off",              125000000u,     130000000u },
   { "Databus",                                130000000u,     140000000u },
   { "Cal Switches Chk",                       140000000u,     150000000u },
   { "LIN Digital Chk",                        150000000u,     160000000u },
   { "CAN Resistor Switches Chk",              160000000u,     170000000u },
   { "Central Attenuator Chk",                 170000000u,     180000000u },
   { "SLMS FV Chk",                            180000000u,     190000000u },
   { "SLMS MI Chk",                            190000000u,     200000000u },
   { "WFMS MV Chk",                            200000000u,     210000000u },
   { "Transient Detect Chk",                   210000000u,     220000000u },
   { "DUT IO Connect Chk",                     220000000u,     230000000u },
   { "LIN Drive Chk",                          230000000u,     240000000u },
   { "LIN Capacitance Chk",                    240000000u,     250000000u },
   { "CAN Capacitor Chk",                      250000000u,     260000000u },
   { "Clamp Voltage Chk",                      260000000u,     270000000u },
   { "HVAUTHZD Connect Chk",                   270000000u,     280000000u },
   { "Special LIN Supply Step Chk",            280000000u,     290000000u },
   { "SLMS Shared Bus Chk",                    290000000u,     300000000u },
   { "Event Bus Chk",                          300000000u,     310000000u },
   { "HVAUTHZD Disable",                       900000000u,     910000000u },
   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
