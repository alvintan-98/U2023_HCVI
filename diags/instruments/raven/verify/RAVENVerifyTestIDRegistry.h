// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENVerifyTestIDRegistry.h
// Description: RAVEN DCV source file
// 

#pragma once

#include "diagRegistryClass.hxx" // for DiagRegistry

static   DiagRegistry localRegistry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    
    { "RAVENVerifySetup",                                               000000000,   100000000 },
	{ "RAVENVerifyScalarSource",                                        100000000,   200000000 },
	{ "RAVENVerifyScalarSource",                                        200000000,   300000000 },
	{ "RAVENVerifyScalarMeasure_RF_Scalar",                             400000000,   500000000 },
	{ "RAVENVerifyScalarMeasure_RF_Incident",                           500000000,   600000000 },
	{ "RAVENVerifyScalarMeasure_RF_Reflected",                          600000000,   700000000 },
	{ "RAVENVerifyScalarMeasure_IF_Path",                              1000000000,  1100000000 },
	{ "RAVENVerifyScalarMeasure_IF_Dig",                               1100000000,  1200000000 },
	{ "RAVENVerifyScalarMeasure_IF_Det",                               1200000000,  1300000000 },
	{ "RAVENVerifyScalarMeasure_IF_DigFreq",                           1300000000,  1400000000 },
	{ "RAVENVerifyScalarMeasure_IF_DetFreq",                           1400000000,  1500000000 },
    { "RAVENVerifyNoiseReceive",                                       1500000000,  1600000000 },
    { "RAVENVerifyNoiseSource",                                        1600000000,  1700000000 },
    { "RAVENVerifyModulationAwg",                                      1700000000,  1800000000 },
    { "RAVENVerifyVector1Port",                                        1800000000,  1900000000 },
    { "RAVENVerifyVector2Port",                                        1900000000,  2000000000 },
    { "RAVENVerifyCleanup",                                            2000000000,  2050000000 },
        
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};
             
