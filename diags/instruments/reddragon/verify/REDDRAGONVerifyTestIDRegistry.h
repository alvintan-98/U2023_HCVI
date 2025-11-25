// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONVerifyTestIDRegistry.h
// Description: REDDRAGON DCV source file
// 

#pragma once

#include "diagRegistryClass.hxx" // for DiagRegistry

static   DiagRegistry localRegistry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    { "REDDRAGONVerifySetup",                                              000000000,   100000000 },
	{ "REDDRAGONVerifyScalarSource",                                   100000000,   200000000 },
	{ "REDDRAGONVerifyScalarSource",                                   200000000,   300000000 },
	{ "REDDRAGONVerifyScalarMeasure_RF_Scalar",                        400000000,   1000000000 },
    { "REDDRAGONVerifyScalarMeasure_IF_DeltaFreq",                         1000000000,  1200000000 },
    { "REDDRAGONVerifyScalarMeasureHarmonic",                              1200000000,  1300000000},
    { "REDDRAGONVerifyNoise",                                              1500000000,  1700000000 },
    { "REDDRAGONVerifyModulationAwg",                                      1700000000,  1800000000 },
    { "REDDRAGONVerifyVector1Port",                                        1800000000,  1900000000 },
    { "REDDRAGONVerifyVector2Port",                                        1900000000,  2000000000 },
    { "REDDRAGONVerifySwept1Port",                                         1800000000,  1900000000 },
    { "REDDRAGONVerifySwept2Port",                                         1900000000,  2000000000 },
    { "REDDRAGONVerifyScalarSourcePa",                                     2000000000,  3000000000 },
    { "REDDRAGONVerifySystemEvm",                                         3000000000,  4000000000 },
    { "REDDRAGONVerifyCleanup",                                            4000000000,  4050000000 },
        
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};
             
