// LTXC All Rights Reserved
// Author: Dennis Lia
// Date: Feb 18 2016
// File: xampleTestIDRegistry.h
// Description: DCV Check ID Registry source file
// 

#pragma once

#include "diagRegistryClass.hxx"

static   DiagRegistry HPRF_DI_ck_Registry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    { "EEPROM Chk",                                                 10000000,   20000000 },
    { "Setup",                                                      20000000,   30000000 },  
    { "Cleanup",                                                    30000000,   40000000 },  
    { "ECBit Chk",                                                  40000000,   50000000 },
    { "Connections Chk",                                            50000000,   60000000 },
    { "EVM Chk",                                                    60000000,   70000000 },
    { "Harmonic Chk",                                               70000000,   80000000 },
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};

