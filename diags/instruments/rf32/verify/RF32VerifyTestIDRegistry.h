// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyTestIDRegistry.h
// Description: RF32 DCV source file
// 

#ifndef RF32VERIFYTESTIDREGISTRY_H
#define RF32VERIFYTESTIDREGISTRY_H

#include "diagRegistryClass.hxx" // for DiagRegistry

static   DiagRegistry localRegistry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    
    { "RF32VerifySetup",                                               000000000,   100000000 },
	{ "RF32VerifyScalarSource",                                        100000000,   200000000 },
	{ "RF32VerifyScalarSource_Stage1",                                 200000000,   300000000 },
    { "RF32VerifyScalarSource_Stage2",                                 300000000,   400000000 },
    { "RF32VerifyScalarSource_Stage3",                                 400000000,   500000000 },
    { "RF32VerifyScalarSource_Stage4",                                 500000000,   600000000 },
    { "RF32VerifyScalarSource_Stage5",                                 600000000,   700000000 },
	{ "RF32VerifyScalarMeasure_RF_Scalar",                             700000000,   800000000 },
	{ "RF32VerifyScalarMeasure_RF_Incident",                           800000000,   900000000 },
	{ "RF32VerifyScalarMeasureRFHF",                                   900000000,  1000000000 },
	{ "RF32VerifyScalarMeasure_IF_Path",                              1000000000,  1100000000 },
	{ "RF32VerifyScalarMeasure_IF_Dig",                               1100000000,  1200000000 },
	{ "RF32VerifyScalarMeasure_IF_Det",                               1200000000,  1300000000 },
	{ "RF32VerifyScalarMeasure_IF_DigFreq",                           1300000000,  1400000000 },
	{ "RF32VerifyScalarMeasure_IF_DetFreq",                           1400000000,  1500000000 },
    { "RF32VerifyNoiseReceive",                                       1500000000,  1600000000 },
    { "RF32VerifyNoiseSource",                                        1600000000,  1700000000 },
    { "RF32VerifyModulationAwg",                                      1700000000,  1800000000 },
    { "RF32VerifyVector1Port",                                        1800000000,  1900000000 },
    { "RF32VerifyVector2Port",                                        1900000000,  2000000000 },
    { "RF32VerifySwept1Port",                                        1800000000,  1900000000 },
    { "RF32VerifySwept2Port",                                        1900000000,  2000000000 },
    { "RF32VerifyP1dB",                                                       0,  2000000000 },
    { "RF32VerifyCleanup",                                            2000000000,  2050000000 },
        
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};

#endif // RF32VerifyTESTIDREGISTRY_H             
