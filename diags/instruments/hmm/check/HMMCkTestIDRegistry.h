// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Jul 17 2014
// File: HMMCkHarmTestIDRegistry.h
// Description: HMM DCV source file
// 

#pragma once

#include "diagRegistryClass.hxx"

static   DiagRegistry localRegistry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    
    { "HMMCkSetup",                                                  000000000,   100000000 },
	{ "HMMCkFirmwareRevision",                                       100000000,   200000000 },
	{ "HMMCkModuleController_SCBBus_DataBus",                        200000000,   300000000 },
	{ "HMMCkModuleController_SCBBus_AddressBus",                     210000000,   300000000 },
	{ "HMMCkModuleController_FPGAtoCPLD_DataBoundary",               220000000,   300000000 },
	{ "HMMCkModuleController_FPGAtoCPLD_CrossCoupling",              230000000,   300000000 },
	{ "HMMCkTemperature",                                            300000000,   400000000 },
	{ "HMMCkPowerMonitors",                                          400000000,   500000000 },
	{ "HMMCkRFConnections",                                          500000000,   600000000 },
	{ "HMMCkIF",                                                     600000000,   700000000 },
    { "HMMCkCleanup",                                                900000000,  1000000000 },
        
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator

};
