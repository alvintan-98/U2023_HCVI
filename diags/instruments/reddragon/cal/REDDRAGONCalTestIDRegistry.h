// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCalTestIDRegistry.h
// Description: REDDRAGON DCV source file
//

#pragma once


static   DiagRegistry localRegistry[] =
{

    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------

    { "REDDRAGONCalSetup",                                              0,  2200000000 },   // Note separate stdf files are required
                                                                                            // to avoid overlapping TestIDs
    //{ "REDDRAGONCalScalarSource_Abs",                                   0,  2200000000 }, 
    //{ "REDDRAGONCalScalarSource_dDSA",                                  0,  2200000000 },
    //{ "REDDRAGONCalScalarSource_dPA",                                   0,  2200000000 }, // superceded by /vobs/diags/common/support/REDDRAGONCalTestIDRegistry.h
    //{ "REDDRAGONCalScalarSource_dGen",                                  0,  2200000000 },
    //{ "REDDRAGONVrfScalarSource_SPort",                                 0,  2200000000 },
    //{ "REDDRAGONVrfScalarSource_MPort",                                 0,  2200000000 },

    { "REDDRAGONCalMeasure_RF_Scalar_RF_ABS",                           0,  2200000000 },   
    { "REDDRAGONCalMeasure_RF_Scalar_RF_DSA",                           0,  2200000000 },   
    { "REDDRAGONCalMeasure_IF_DeltaDSAGain",                            0,  2200000000 },
    { "REDDRAGONCalScalarMeasure_IF_DeltaFreq",                         0,  2200000000 },

    { "REDDRAGONCalNoise",                                              0,  2200000000 },
    { "REDDRAGONCalNoiseSource",                                        0,  2200000000 },
    { "REDDRAGONCalNoiseGamma",                                         0,  2200000000 },
    { "REDDRAGONCalModulationAwg",                                      0,  2200000000 },
    { "REDDRAGONCalModSrcCW",                                           0,  2200000000 },
    { "REDDRAGONCalVector1Port",                                        0,  2200000000 },
    { "REDDRAGONCalVector2Port",                                        0,  2200000000 },
    { "REDDRAGONCalSwept1Port",                                         0,  2200000000 },
    { "REDDRAGONCalSwept2Port",                                         0,  2200000000 },
    { "REDDRAGONCalCleanup",                                            0,  2200000000 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator

}; 

