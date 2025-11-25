// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Jul 17 2014
// File: HMMCalHarmTestIDRegistry.h
// Description: HMM DCV source file
// 

#pragma once

#include "diagRegistryClass.hxx"

static DiagRegistry localRegistry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    
    { "HMMCalHarmSetup",                                           000000000,   100000000 },
	{ "HMMCalHarmRF"             ,                                 100000000,   200000000 },
	{ "HMMCalHarmIF",                                              200000000,   300000000 },
    { "HMMCalHarmIFF",                                             300000000,   400000000 },
    { "HMMCalFundRF",                                              500000000,   600000000 },
        { "HMMCalHarmCleanup",                                         400000000,   500000000 },
        
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator

};


