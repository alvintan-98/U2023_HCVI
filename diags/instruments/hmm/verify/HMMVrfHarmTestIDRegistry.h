// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Jul 17 2014
// File: HMMVrfHarmTestIDRegistry.h
// Description: HMM DCV source file
// 

#pragma once

#include "diagRegistryClass.hxx"

static   DiagRegistry localRegistry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    
    { "HMMVrfHarmSetup",                                           000000000,   100000000 },
	{ "HMMVrfHarmRF_HighLIN"             ,                         100000000,   150000000 },
	{ "HMMVrfHarmRF_HighSNR"             ,                         150000000,   200000000 },
    { "HMMVrfHarmIF_Path",                                         200000000,   230000000 },
    { "HMMVrfHarmIF_Dig",                                          230000000,   260000000 },
    { "HMMVrfHarmIF_Det",                                          260000000,   300000000 },
    { "HMMVrfHarmIFF_Dig",                                         300000000,   350000000 },
    { "HMMVrfHarmIFF_Det",                                         350000000,   400000000 },
    { "HMMVrfHarmCleanup",                                         400000000,   500000000 },
    { "HMMVrfFundRF",                                              500000000,   600000000 },
        
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator

};


