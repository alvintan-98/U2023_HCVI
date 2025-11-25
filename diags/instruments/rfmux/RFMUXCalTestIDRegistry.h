// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: Mar 20, 2023
// File: RFMUXCalTestIDRegistry.h
// Description: RF DCV header file
//

#pragma once

//static   DiagRegistry RFMUXCheckRegistry[] =
//{

    /////////////////////////////////////////////////////////////////////////////////////////////
    // Title                                                              First        Last+1
    // ------------------------------------------                         --------     --------

 //   { "RFMUXChkScalarSource_Path",                                          0,           2200000000 }, // Note separate stdf files are required
//    { "RFMUXChkScalarSource_dDSA",                                          0,           2200000000 },

    ///////////////////////////////////////////////////////////////////////////////////////
//    { "", 0, 0 } // Array terminator

//}; 

static   DiagRegistry RFMUXCalRegistry[] =
{

    /////////////////////////////////////////////////////////////////////////////////////////////
    // Title                                                              First        Last+1
    // ------------------------------------------                         --------     --------

    { "RFMUXCalScalarSource_Path",                                          0,           2200000000 }, // Note separate stdf files are required
    { "RFMUXCalScalarSource_DSAs",                                          0,           2200000000 },
    { "RFMUXCalScalarSource_dPA",                                           0,           2200000000 },
    { "RFMUXCalScalarMeasure_Path",                                         0,           2200000000 },
    { "RFMUXCalScalarMeasure_userDSA",                                         0,           2200000000 },
    { "RFMUXCalMeasure_RF_Scalar_DUT_DSA",                                  0,           2200000000 },
    { "RFMUXCalNoise",                                                      0,           2200000000 },
    { "RFMUXCalModulationAwg",                                              0,           2200000000 },
    { "RFMUXCalVector1Port",                                                0,           2200000000 },
    { "RFMUXCalVector2Port",                                                0,           2200000000 },
    { "RFMUXCalSwept1Port",                                                 0,           2200000000 },
    { "RFMUXCalSwept2Port",                                                 0,           2200000000 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator

}; 

static   DiagRegistry RFMUXVerifyRegistry[] =
{

    /////////////////////////////////////////////////////////////////////////////////////////////
    // Title                                                              First        Last+1
    // ------------------------------------------                         --------     --------

    { "RFMUXVrfScalarSource_Path",                                          0,           2200000000 }, // Note separate stdf files are required
    { "RFMUXVrfScalarSource_dDSA",                                          0,           2200000000 },
    { "RFMUXVrfScalarMeasure_Path",                                         0,           2200000000 },
    { "RFMUXVrfScalar",                                                     0,           2147483648 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator

}; 
