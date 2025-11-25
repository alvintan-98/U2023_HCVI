// LTXC All Rights Reserved
// Author: Dennis Lia
// Date: Feb 18 2016
// File: xampleTestIDRegistry.h
// Description: DCV Cal ID Registry source file
// 

#pragma once

#include "diagRegistryClass.hxx"

static   DiagRegistry PADPS1_cal_task_Registry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    { "Save Cal",                                                  1000000000,  1100000000 },
    { "Cleanup Cal",                                               1100000000,  1200000000 },
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};
