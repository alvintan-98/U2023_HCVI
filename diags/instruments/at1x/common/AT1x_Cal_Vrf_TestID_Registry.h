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

static DiagRegistry AT1x_cal_vrf_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                        First           Last
// ----------------------------------------------     -----           ------
   { "HVAUTHZD Enable",                               100000000u,      105000000u },
   { "Config Check - Setup Cal",                      105000000u,      110000000u },
   { "Load Calfile",                                  110000000u,      120000000u },
   { "Load Default Path Resistance",                  120000000u,      130000000u },
   { "Save Calfile",                                  130000000u,      140000000u },
   { "DMM Rear Terminals Cal",                        140000000u,      150000000u },
   { "Central Attenuator Cal",                        150000000u,      160000000u },
   { "SLMS FV Cal",                                   160000000u,      170000000u },
   { "SLMS MI Cal",                                   170000000u,      180000000u },
   { "LIN Drive Cal",                                 180000000u,      190000000u },
   { "WFMS MV HW Offset PreCal",                      190000000u,      200000000u },
   { "WFMS MV Input Voltage PreCal",                  200000000u,      210000000u },
   { "WFMS MV Cal",                                   210000000u,      220000000u },
   { "SLMS MI Common-mode Cal",                       220000000u,      230000000u },
   { "Timing Cal",                                    230000000u,      240000000u },
   { "HVAUTHZD Disable",                              400000000u,      410000000u },
   { "Cleanup Cal",                                   480000000u,      490000000u },

	 // It's okay to re-use test numbers here, because cal and verify log to
	 // separate STDF files.
   { "HVAUTHZD Enable",                               490000000u,      500000000u },
   { "Config Check - Setup Vrf",                      500000000u,      510000000u },
   { "DMM Rear Terminals Vrf",                        510000000u,      520000000u },
   { "Central Attenuator Vrf",                        520000000u,      530000000u },
   { "SLMS FV Vrf",                                   530000000u,      540000000u },
   { "SLMS MI Vrf",                                   540000000u,      550000000u },
   { "WFMS MV Vrf",                                   550000000u,      560000000u },
   { "SLMS MI Common-mode Vrf",                       560000000u,      570000000u },
   { "Transient Detect Vrf",                          570000000u,      580000000u },
   { "Timing Vrf",                                    580000000u,      590000000u },
   { "LIN Drive Vrf",                                 590000000u,      600000000u },
   { "LIN and CAN Resistance Vrf",                    600000000u,      610000000u },
   { "SLMS Leakage Vrf",                              610000000u,      620000000u },
   { "R and Leakage Vrf",                             620000000u,      630000000u },
   { "HVAUTHZD Disable",                              900000000u,      910000000u },
   { "Cleanup Vrf",                                   980000000u,      990000000u },
   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
