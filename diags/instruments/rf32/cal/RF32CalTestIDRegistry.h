// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalTestIDRegistry.h
// Description: RF32 DCV source file
// 

#ifndef RF32CALTESTIDREGISTRY_H
#define RF32CALTESTIDREGISTRY_H

#include <diagRegistryClass.hxx>

static   DiagRegistry localRegistry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    
    { "RF32CalSetup",                                               000000000,   50000000 },
	{ "RF32CalScalarSource_GenStep",                                50000000,    100000000 },
	{ "RF32CalScalarSource_Stage0",                                 100000000,   200000000 },
	{ "RF32CalScalarSource_Stage1",                                 200000000,   300000000 },
    { "RF32CalScalarSource_Stage2",                                 300000000,   400000000 },
    { "RF32CalScalarSource_Stage3",                                 400000000,   450000000 },
    { "RF32CalScalarSource_Stage4",                                 450000000,   550000000 },
	{ "RF32CalScalarSource_Stage5",                                 550000000,   650000000 },
	{ "RF32CalScalarSource_Stage6",                                 650000000,   700000000 },
	{ "RF32CalExternalScalarSource",                                700000000,   800000000 },
	{ "RF32CalScalarMeasure_RF",                                    800000000,   900000000 },
	{ "RF32CalScalarMeasureRFHF",                                   900000000,  1000000000 },
	{ "RF32CalScalarMeasure_IF_DeltaPath",                         1000000000,  1100000000 },
	{ "RF32CalScalarMeasure_IF_DeltaDig",                          1200000000,  1300000000 },
	{ "RF32CalScalarMeasure_IF_DeltaDet",                          1300000000,  1400000000 },
    { "RF32CalScalarMeasure_IF_DeltaFreq",                         1400000000,  1500000000 },
    { "RF32CalNoiseReceive",                                       1500000000,  1600000000 },
    { "RF32CalNoiseSource",                                        1600000000,  1700000000 },
    { "RF32CalModulationAwg",                                      1700000000,  1800000000 },
    { "RF32CalVector1Port",                                        1800000000,  1900000000 },
    { "RF32CalVector2Port",                                        1900000000,  2000000000 },
    { "RF32CalSwept1Port",                                         1800000000,  1900000000 },
    { "RF32CalSwept2Port",                                         1900000000,  2000000000 },
    { "RF32CalCleanup",                                            2000000000,  2050000000 },
        
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator

};

#endif // RF32CALTESTIDREGISTRY_H
