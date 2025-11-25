// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalTestIDRegistry.h
// Description: RAVEN DCV source file
//

#pragma once


static   DiagRegistry localRegistry[] =
{

    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------

    { "RAVENCalSetup",                                               000000000,   100000000 },   

    { "RAVENCalScalarSource",                                        200000000,   300000000 },
    { "RAVENVrfScalarSource",                                        210000000,   300000000 },

    { "RAVENCalMeasure_RF_Scalar",                                   300000000,   400000000 },   
    { "RAVENVrfMeasure_RF_Scalar_Combo1",                            310000000,   400000000 },   
    { "RAVENVrfMeasure_RF_Scalar_Combo2",                            310000000,   400000000 },   
    { "RAVENVrfMeasure_RF_Scalar_Combo3",                            310000000,   400000000 },   
    { "RAVENVrfMeasure_RF_Scalar_Combo4",                            310000000,   400000000 },   
    { "RAVENVrfMeasure_RF_Scalar_Combo5",                            310000000,   400000000 },   
    { "RAVENVrfMeasure_RF_Scalar_Combo6",                            310000000,   400000000 },   
    { "RAVENVrfMeasure_RF_Scalar_Combo7",                            310000000,   400000000 },   
    { "RAVENVrfMeasure_IFF_Scalar_Combo1",                            320000000,   400000000 },   
    { "RAVENVrfMeasure_IFF_Scalar_Combo2",                            320000000,   400000000 },   
    { "RAVENVrfMeasure_IFF_Scalar_Combo3",                            320000000,   400000000 },   
    { "RAVENVrfMeasure_IFF_Scalar_Combo4",                            320000000,   400000000 },   
    { "RAVENVrfMeasure_IFF_Scalar_Combo5",                            320000000,   400000000 },   
    { "RAVENVrfMeasure_IFF_Scalar_Combo6",                            320000000,   400000000 },   
    { "RAVENVrfMeasure_IFF_Scalar_Combo7",                            320000000,   400000000 },   

    { "RAVENCalMeasure_RF_Incident",                                 400000000,   500000000 },
    { "RAVENVrfMeasure_RF_Incident_Combo1",                          410000000,   500000000 },   
    { "RAVENVrfMeasure_RF_Incident_Combo2",                          410000000,   500000000 },   
    { "RAVENVrfMeasure_RF_Incident_Combo3",                          410000000,   500000000 },   
    { "RAVENVrfMeasure_RF_Incident_Combo4",                          410000000,   500000000 },   
    { "RAVENVrfMeasure_RF_Incident_Combo5",                          410000000,   500000000 },   
    { "RAVENVrfMeasure_RF_Incident_Combo6",                          410000000,   500000000 },   
    { "RAVENVrfMeasure_RF_Incident_Combo7",                          410000000,   500000000 },   
    { "RAVENVrfMeasure_IFF_Incident_Combo1",                         420000000,   500000000 },   
    { "RAVENVrfMeasure_IFF_Incident_Combo2",                         420000000,   500000000 },   
    { "RAVENVrfMeasure_IFF_Incident_Combo3",                         420000000,   500000000 },   
    { "RAVENVrfMeasure_IFF_Incident_Combo4",                         420000000,   500000000 },   
    { "RAVENVrfMeasure_IFF_Incident_Combo5",                         420000000,   500000000 },   
    { "RAVENVrfMeasure_IFF_Incident_Combo6",                         420000000,   500000000 },   
    { "RAVENVrfMeasure_IFF_Incident_Combo7",                         420000000,   500000000 },   

    { "RAVENCalMeasure_RF_Reflected",                                500000000,   600000000 },

    { "RAVENVrfMeasure_RF_Reflected_Combo1",                         510000000,   600000000 },   
    { "RAVENVrfMeasure_RF_Reflected_Combo2",                         510000000,   600000000 },   
    { "RAVENVrfMeasure_RF_Reflected_Combo3",                         510000000,   600000000 },   
    { "RAVENVrfMeasure_RF_Reflected_Combo4",                         510000000,   600000000 },   
    { "RAVENVrfMeasure_RF_Reflected_Combo5",                         510000000,   600000000 },   
    { "RAVENVrfMeasure_RF_Reflected_Combo6",                         510000000,   600000000 },   
    { "RAVENVrfMeasure_RF_Reflected_Combo7",                         510000000,   600000000 },   
    { "RAVENVrfMeasure_IFF_Reflected_Combo1",                        520000000,   600000000 },   
    { "RAVENVrfMeasure_IFF_Reflected_Combo2",                        520000000,   600000000 },   
    { "RAVENVrfMeasure_IFF_Reflected_Combo3",                        520000000,   600000000 },   
    { "RAVENVrfMeasure_IFF_Reflected_Combo4",                        520000000,   600000000 },   
    { "RAVENVrfMeasure_IFF_Reflected_Combo5",                        520000000,   600000000 },   
    { "RAVENVrfMeasure_IFF_Reflected_Combo6",                        520000000,   600000000 },   
    { "RAVENVrfMeasure_IFF_Reflected_Combo7",                        520000000,   600000000 },   

    { "RAVENCalMeasure_IF_DeltaPath",                               1000000000,  1100000000 },
    { "RAVENCalMeasure_IF_DeltaDig",                                1200000000,  1300000000 },
    { "RAVENCalMeasure_IF_DeltaDet",                                1300000000,  1400000000 },
    { "RAVENCalScalarMeasure_IF_DeltaFreq",                         1400000000,  1500000000 },

    { "RAVENCalNoiseReceive",                                       1500000000,  1600000000 },
    { "RAVENCalNoiseSource",                                        1600000000,  1650000000 },
    { "RAVENCalNoiseGamma",                                         1650000000,  1700000000 },
    { "RAVENCalModulationAwg",                                      1700000000,  1800000000 },
    { "RAVENCalVector1Port",                                        1800000000,  1900000000 },
    { "RAVENCalVector2Port",                                        1900000000,  2000000000 },

    { "RAVENCalCleanup",                                            2000000000,  2050000000 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};

// Two-tone cal has a separate registry,  because the existing RAVENCal has
// used up all available test ID numbers (0 - 2**31).  A separate STDF file is
// required.
static   DiagRegistry twoToneRegistry[] =
{
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------   ---------
    { "RAVENCalTwoTone",                                                     0,  100000000 },

    { "", 0, 0 } // Array terminator
}; 

