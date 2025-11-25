// Copyright (C) LTX-Credence Corporation 2018
//               All Rights Reserved
// Author: Dennis Lia
// Date: Sept 12, 2016
// File: RFCalTestIDRegistry.h
// Description: RF DCV source file
//

#pragma once

// RavenHVM
static   DiagRegistry localRegistry[] =
{

    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------

    { "RFCalSetup",                                                000000000,   100000000 },   

    { "RFCalScalarSource_Absol",                                   200000000,   250000000 },
    { "RFCalScalarSource_Delta",                                   250000000,   300000000 },

    { "RFVrfScalarSource",                                         200000000,   300000000 },

    { "RFCalMeasure_RF_Scalar",                                    300000000,   400000000 }, 
      
    { "RFVrfMeasure_RF_Scalar_Combo1",                             300000000,   400000000 },   
    { "RFVrfMeasure_RF_Scalar_Combo2",                             300000000,   400000000 },   
    { "RFVrfMeasure_RF_Scalar_Combo3",                             300000000,   400000000 },   
    { "RFVrfMeasure_RF_Scalar_Combo4",                             300000000,   400000000 },   
    { "RFVrfMeasure_RF_Scalar_Combo5",                             300000000,   400000000 },   
    { "RFVrfMeasure_RF_Scalar_Combo6",                             300000000,   400000000 },   
    { "RFVrfMeasure_RF_Scalar_Combo7",                             300000000,   400000000 },   
    { "RFVrfMeasure_IFF_Scalar_Combo1",                            320000000,   400000000 },   
    { "RFVrfMeasure_IFF_Scalar_Combo2",                            320000000,   400000000 },   
    { "RFVrfMeasure_IFF_Scalar_Combo3",                            320000000,   400000000 },   
    { "RFVrfMeasure_IFF_Scalar_Combo4",                            320000000,   400000000 },   
    { "RFVrfMeasure_IFF_Scalar_Combo5",                            320000000,   400000000 },   
    { "RFVrfMeasure_IFF_Scalar_Combo6",                            320000000,   400000000 },   
    { "RFVrfMeasure_IFF_Scalar_Combo7",                            320000000,   400000000 },   

    { "RFCalMeasure_RF_Incident",                                  400000000,   500000000 },

    { "RFVrfMeasure_RF_Incident_Combo1",                           400000000,   500000000 },   
    { "RFVrfMeasure_RF_Incident_Combo2",                           40000000,   500000000 },   
    { "RFVrfMeasure_RF_Incident_Combo3",                           400000000,   500000000 },   
    { "RFVrfMeasure_RF_Incident_Combo4",                           400000000,   500000000 },   
    { "RFVrfMeasure_RF_Incident_Combo5",                           400000000,   500000000 },   
    { "RFVrfMeasure_RF_Incident_Combo6",                           400000000,   500000000 },   
    { "RFVrfMeasure_RF_Incident_Combo7",                           400000000,   500000000 },   
    { "RFVrfMeasure_IFF_Incident_Combo1",                          420000000,   500000000 },   
    { "RFVrfMeasure_IFF_Incident_Combo2",                          420000000,   500000000 },   
    { "RFVrfMeasure_IFF_Incident_Combo3",                          420000000,   500000000 },   
    { "RFVrfMeasure_IFF_Incident_Combo4",                          420000000,   500000000 },   
    { "RFVrfMeasure_IFF_Incident_Combo5",                          420000000,   500000000 },   
    { "RFVrfMeasure_IFF_Incident_Combo6",                          420000000,   500000000 },   
    { "RFVrfMeasure_IFF_Incident_Combo7",                          420000000,   500000000 },   

    { "RFCalMeasure_RF_Reflected",                                 500000000,   600000000 },

    { "RFVrfMeasure_RF_Reflected_Combo1",                          500000000,   600000000 },   
    { "RFVrfMeasure_RF_Reflected_Combo2",                          500000000,   600000000 },   
    { "RFVrfMeasure_RF_Reflected_Combo3",                          500000000,   600000000 },   
    { "RFVrfMeasure_RF_Reflected_Combo4",                          500000000,   600000000 },   
    { "RFVrfMeasure_RF_Reflected_Combo5",                          500000000,   600000000 },   
    { "RFVrfMeasure_RF_Reflected_Combo6",                          500000000,   600000000 },   
    { "RFVrfMeasure_RF_Reflected_Combo7",                          500000000,   600000000 },   
    { "RFVrfMeasure_IFF_Reflected_Combo1",                         520000000,   600000000 },   
    { "RFVrfMeasure_IFF_Reflected_Combo2",                         520000000,   600000000 },   
    { "RFVrfMeasure_IFF_Reflected_Combo3",                         520000000,   600000000 },   
    { "RFVrfMeasure_IFF_Reflected_Combo4",                         520000000,   600000000 },   
    { "RFVrfMeasure_IFF_Reflected_Combo5",                         520000000,   600000000 },   
    { "RFVrfMeasure_IFF_Reflected_Combo6",                         520000000,   600000000 },   
    { "RFVrfMeasure_IFF_Reflected_Combo7",                         520000000,   600000000 },   

    { "RFCalMeasure_IF_DeltaPath",                                1000000000,  1100000000 },
    { "RFCalMeasure_IF_DeltaDig",                                 1200000000,  1300000000 },
    { "RFCalMeasure_IF_DeltaDet",                                 1300000000,  1400000000 },
    { "RFCalScalarMeasure_IF_DeltaFreq",                          1400000000,  1500000000 },

    { "RFCalNoiseReceive",                                        1500000000,  1600000000 },
    { "RFCalNoiseSource",                                         1600000000,  1700000000 },
    { "RFCalModulationAwg",                                       1700000000,  1800000000 },
    { "RFCalVector1Port",                                         1800000000,  1900000000 },
    { "RFCalVector2Port",                                         1900000000,  2000000000 },

    { "RFCalCleanup",                                             2000000000,  2050000000 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator

}; 

