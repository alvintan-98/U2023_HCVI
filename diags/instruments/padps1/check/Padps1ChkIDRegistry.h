// LTXC All Rights Reserved
// Author: Dennis Lia
// Date: Feb 18 2016
// File: xampleTestIDRegistry.h
// Description: DCV Check ID Registry source file
// 

#pragma once

#include "diagRegistryClass.hxx"

static   DiagRegistry PADPS1_ck_Registry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    { "EEPROM Chk",                                       10000000,   20000000 },
    { "Temperature Chk",                                  20000000,   30000000 },
    { "FPGA Chk",                                         30000000,   40000000 },
    { "DiagRegisters Chk",                                40000000,   50000000 },  
    { "Gate On Off Chk",                                  50000000,   60000000 },  
    { "Cal Bus Relay Chk",                                60000000,   70000000 },  
    { "Analog Bus Relay Chk",                             70000000,   80000000 },  
    { "ForceV MeasureV",                                  80000000,   90000000 },  
    { "MeasureV IRange Chk",                              90000000,  100000000 },  
    { "MeasureV VRange Chk",                             100000000,  110000000 },  
    { "ForceV MeasureI Zero Chk",                        140000000,  150000000 },  
    { "ForceI MeasureI Chk",                             150000000,  160000000 },  
    { "VClamp Chk",                                      180000000,  190000000 },  
    { "IClamp Chk",                                      190000000,  200000000 },  
    { "Clamp Alarm Chk",                                 200000000,  210000000 },  
    { "Sync Bus Chk",                                    210000000,  220000000 },  
    { "Compensation Chk",                                220000000,  230000000 },  

#if 0
    { "ChkAdc",                                                      50000000,   60000000 },  
    { "ChkCalRelay",                                                 60000000,   70000000 },  
    { "ChkDiagRestisters",                                           50000000,   60000000 },  
    { "ChkFIFO",                                                     70000000,   80000000 },  
    { "ChkGate",                                                     80000000,   90000000 },  
    { "ChkIClamp",                                                   90000000,  100000000 },  
    { "ChkParallelBus",                                             100000000,  110000000 },   
    { "ChkZout",                                                    110000000,  120000000 },   
#endif
    { "Setup Chk",                                                  120000000,  125000000 },  
    { "Cleanup Chk",                                                125000000,  130000000 },  
    { "DUTIO",                                                      600000000,  650000000 },   
    { "X DUTIO",                                                    650000000,  700000000 },   

    // This section of the registry is reserved for tasks that share source
    // code with cal and verify.
    { "Force Voltage Chk",                                          700000000,  710000000 },
    { "Measure Voltage Chk",                                        710000000,  720000000 },
    { "Measure Voltage Parallel Chk",                               720000000,  730000000 },

    { "Force Current Chk",                                          740000000,  750000000 },
    { "Small Force Current Chk",                                    750000000,  760000000 },
    { "Measure Current Chk",                                        760000000,  770000000 },
    { "Parallel Current Measure Chk",                               770000000,  780000000 },
    { "Small Measure Current Chk",                                  780000000,  790000000 },
    { "Differential Measure Chk",                                   790000000,  800000000 },
    { "VClamp Vrf",                                                 800000000,  810000000 },
    { "IClamp Vrf",                                                 810000000,  820000000 },
    { "Parallel Bus Chk",                                           820000000,  830000000 },

    { "Parallel Current Measure Chk",                               850000000,  860000000 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};

