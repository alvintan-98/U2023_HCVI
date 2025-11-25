#pragma once
/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Description:
//            Test ID reservations for each Dlog Title
//
///////////////////////////////////////////////////////////////////////////

#include "diagRegistryClass.hxx"

static DiagRegistry PADPS1_cal_vrf_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                        First           Last
// ----------------------------------------------     -----           ------
   { "DMM Rear Terminals Cal",                        100000000u,      200000000u },
   { "Config Check - Setup Cal",                      200000000u,      300000000u },
   { "Force Voltage Cal",                             300000000u,      400000000u },
   { "Measure Voltage Cal",                           400000000u,      500000000u },
   { "Measure Current Cal",                           500000000u,      600000000u },
   { "Small Measure Current Cal",                     600000000u,      700000000u },
   { "Force Current Cal",                             700000000u,      800000000u },
   { "Small Force Current Cal",                       800000000u,      900000000u },

	 // It's okay to re-use test numbers here, because cal and verify log to
	 // separate STDF files.
   { "DMM Rear Terminals Vrf",                        100000000u,      200000000u },
   { "Config Check - Setup Vrf",                      200000000u,      300000000u },
   { "Force Voltage Vrf",                             300000000u,      350000000u },
   { "Four Channel Force Voltage Vrf",                350000000u,      400000000u },
   { "Measure Voltage Vrf",                           400000000u,      450000000u },
   { "Four Channel Measure Voltage Vrf",              450000000u,      500000000u },

   { "Force Current Vrf",                             600000000u,      700000000u },
   { "Four Channel Force Current Vrf",                700000000u,      800000000u },
   { "Small Force Current Vrf",                       800000000u,      900000000u },
   { "Four Channel Small Force Current Vrf",          900000000u,     1000000000u },
   { "Measure Current Vrf",                          1000000000u,     1100000000u },
   { "Four Channel Measure Current Vrf",             1100000000u,     1200000000u },
   { "Parallel Current Measure Vrf",                 1200000000u,     1300000000u },  // not needed?
   { "Small Measure Current Vrf",                    1300000000u,     1400000000u },
   { "Four Channel Small Measure Current Vrf",       1400000000u,     1500000000u },
   { "Differential Measure Vrf",                     1500000000u,     1600000000u },  // not needed?
   { "Eight Channel Voltage Clamps Vrf",             1600000000u,     1700000000u },  //FACTORY ONLY
   { "Four Channel Voltage Clamps Vrf",              1700000000u,     1800000000u },
   { "Eight Channel Current Clamps Vrf",             1800000000u,     1900000000u },  //FACTORY ONLY
   { "Four Channel Current Clamps Vrf",              1900000000u,     2000000000u },
   { "Parallel Bus Vrf",                             2000000000u,     2100000000u },
   { "Temperature Check Vrf",                        2100000000u,     2200000000u },
   { "Cleanup Vrf",                                  2200000000u,     2300000000u },
   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
