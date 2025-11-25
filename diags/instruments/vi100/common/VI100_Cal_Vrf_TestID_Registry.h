#pragma once
/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                     *
*   This computer program includes Confidential, Proprietary Information *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
*   writing by Cohu, you have no license to use or exploit this          *
*   program, and all use, disclosure, and/or reproduction is prohibited  *
*   unless authorized in writing by an officer of Cohu.                  *
*   All Rights Reserved.                                                 *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Description:
//            Test ID reservations for each Dlog Title
//
///////////////////////////////////////////////////////////////////////////

#include "diagRegistryClass.hxx"

// ---------------------------------------------------------------------------

static DiagRegistry VI100_cal_vrf_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                                                        First           Last
    // ----------------------------------------------                     -----           ------
    { "LB Present Bypass",                                                  1000000u,       1010000u },
    { "HVAUTHZD Enable",                                                   10000000u,      10010000u },
    { "Temperature Monitor Cal",                                           10020000u,      10030000u },
    { "Temperature Monitor Vrf",                                           10030000u,      10040000u },
    { "Resistor Cal",                                                      20000000u,      30000000u },
    { "Resistor Vrf",                                                      30000000u,      40000000u },
    { "Current Clamps Cal",                                               100000000u,     105000000u },
    { "Current Clamps Vrf",                                               105000000u,     110000000u },
    { "Voltage Clamp Cal",                                                110000000u,     115000000u },
    { "Voltage Clamp Vrf",                                                115000000u,     120000000u },
    { "Differential Measure Voltage Cal",                                 120000000u,     130000000u },
    { "Differential Measure Voltage Vrf (High-Precision) 24 Hours",       130000000u,     140000000u },
    { "Differential Measure Voltage Cmrr Cal",                            140000000u,     150000000u },
    { "Differential Measure Voltage Cmrr Vrf (High-Precision) 24 Hours",  150000000u,     160000000u },
    { "Ganging Vrf",                                                      160000000u,     170000000u },
    
    { "Force Voltage Measure Voltage Cal",                                170000000u,     180000000u },
    { "Force Voltage Measure Voltage Vrf",                                180000000u,     190000000u },
    { "Force Voltage Measure Voltage Vrf 30 Days",                        190000000u,     200000000u },
    { "Force Voltage Measure Voltage Vrf (High-Precision) 30 Days",       200000000u,     210000000u },
    { "Force Voltage Measure Voltage Vrf (High-Precision) 24 Hours",      210000000u,     220000000u },
    
    { "Measure Current Cmrr Cal",                                         220000000u,     230000000u },
    { "Measure Current Cmrr Vrf",                                         230000000u,     240000000u },
    { "Measure Current Cmrr Vrf 30 Days",                                 240000000u,     250000000u },
    { "Measure Current Cmrr Vrf (High-Precision) 30 Days",                250000000u,     260000000u },
    { "Measure Current Cmrr Vrf (High-Precision) 24 Hours",               260000000u,     270000000u },
    
    { "Force Current Measure Current Cal",                                270000000u,     280000000u },
    { "Force Current Measure Current Vrf",                                280000000u,     290000000u },
    { "Force Current Measure Current Vrf 30 Days",                        290000000u,     300000000u },
    { "Force Current Measure Current Vrf (High-Precision) 30 Days",       300000000u,     310000000u },
    { "Force Current Measure Current Vrf (High-Precision) 24 Hours",      310000000u,     320000000u },
    
    { "Force Current Cmrr Vrf",                                           330000000u,     340000000u },
    { "Current Clamp Cmrr Vrf",                                           350000000u,     351000000u },
    { "Current Clamp Cmrr Vrf 30 Days",                                   351000000u,     352000000u },
    { "Current Clamp Cmrr Vrf (High-Precision) 30 Days",                  352000000u,     353000000u },
    { "Current Clamp Cmrr Vrf (High-Precision) 24 Hours",                 353000000u,     354000000u },
    { "IV Channel Corner Vrf",                                            360000000u,     361000000u },  
    { "IV Channel Corner Vrf 30 Days",                                    361000000u,     362000000u },  
    { "IV Channel Corner Vrf (High-Precision) 30 Days",                   362000000u,     363000000u },  
    { "IV Channel Corner Vrf (High-Precision) 24 Hours",                  363000000u,     364000000u },  
    
    { "Rail Cal",                                                         370000000u,     380000000u }, 
    { "Rail Vrf",                                                         380000000u,     390000000u },
    
    { "Differential Measure Voltage Vrf",                                 410000000u,     420000000u },
    { "Differential Measure Voltage Vrf 30 Days",                         420000000u,     430000000u },
    { "Differential Measure Voltage Vrf (High-Precision) 30 Days",        430000000u,     440000000u },

    { "Differential Measure Voltage Cmrr Vrf",                            440000000u,     450000000u },
    { "Differential Measure Voltage Cmrr Vrf 30 Days",                    450000000u,     460000000u },
    { "Differential Measure Voltage Cmrr Vrf (High-Precision) 30 Days",   460000000u,     470000000u },
    { "Low Sense Quality Screen Vrf",                                     470000000u,     480000000u },
    { "Leakage Vrf",                                                      480000000u,     490000000u },
    { "Leakage Vrf 30 Days",                                              490000000u,     500000000u },
    { "Leakage Vrf (High-Precision) 30 Days",                             500000000u,     510000000u },
    { "Leakage Vrf (High-Precision) 24 Hours",                            510000000u,     520000000u },
    { "Force Voltage Measure Current Vrf",                                520000000u,     530000000u },
    { "Force Voltage Measure Current Vrf 30 Days",                        530000000u,     540000000u },
    { "Force Voltage Measure Current Vrf (High-Precision) 30 Days",       540000000u,     550000000u },
    { "Force Voltage Measure Current Vrf (High-Precision) 24 Hours",      550000000u,     560000000u },

    { "Task 6.1 - Force Current Accuracy",                                600000000,      610000000 },
    { "Task 6.2 - Force Current Ganging Accuracy",                        610000000,      620000000 },
    { "Task 6.3 - Force Voltage Ganging Accuracy",                        620000000,      630000000 },

    { "Differential Measure Voltage Stack Voltage Vrf",                   630000000u,     640000000u },
    { "Differential Measure Voltage Stack Voltage Vrf 30 Days",                   640000000u,     650000000u },
    { "Differential Measure Voltage Stack Voltage Vrf (High-Precision) 30 Days",  650000000u,     660000000u },
    { "Differential Measure Voltage Stack Voltage Vrf (High-Precision) 24 Hours", 660000000u,     670000000u },
    { "Differential Measure Voltage Simultaneous Vrf",                    670000000u,     680000000u },
    { "Differential Measure Voltage Simultaneous Vrf 30 Days",                    680000000u,     690000000u },
    { "Differential Measure Voltage Simultaneous Vrf (High-Precision) 30 Days",   690000000u,     700000000u },
    { "Differential Measure Voltage Simultaneous Vrf (High-Precision) 24 Hours",  700000000u,     710000000u },
    { "Ganging Vrf",                                                      710000000u,     720000000u },
    { "Ganging Vrf 30 Days",                                              720000000u,     730000000u },
    { "Ganging Vrf (High-Precision) 30 Days",                             730000000u,     740000000u },
    { "Ganging Vrf (High-Precision) 24 Hours",                            740000000u,     750000000u },

    { "Load Calfile",                                                     960000000u,     971000000u },
    { "Save Calfile",                                                     971000000u,     972000000u },
    { "HVAUTHZD Disable",                                                 990000000u,     991000000u },
    { "LB Present Reset",                                                 991000000u,     992000000u },
    { "Cleanup",                                                          992000000u,     993000000u },

    ///////////////////////////////////////////////////////////////////////

    { "", 0, 0 } // Array terminator
};
