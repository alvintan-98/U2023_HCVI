// LTXC All Rights Reserved
// Author: Dennis Lia
// Date: Feb 18 2016
// File: xampleTestIDRegistry.h
// Description: DCV Verify ID Registry source file
// 

#pragma once

#include "diagRegistryClass.hxx"

static   DiagRegistry localRegistry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    { "VrfClamps",                                                    10000000,   20000000 },  
    { "Cleanup Vrf",                                                  90000000,  100000000 },  
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};
