/*
 * @file RFMUXVerifyTestIDRegistry.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          04/27/2023           Created.
 *
 */

#pragma once

static   DiagRegistry localRegistry[] =
{

    ///////////////////////////////////////////////////////////////////////////////////////////////
    // Title                                                                    First     Last+1
    // ------------------------------------------                              --------  --------

    { "RFMUXVerifySetup",                                                        0,  2200000000 },   // Note separate stdf files are required
                                                                                                    // to avoid overlapping TestIDs
    { "RFMUXVerifyScalarSourceMeasure",                                          0,  2200000000 },
    { "RFMUXVerifyScalarSourceMultiPort",                                        0,  2200000000 },
    { "RFMUXVerifyScalarMeasureHarmonic",                               1200000000,  1300000000 },
    { "RFMUXVerifyNoise",                                               1300000000,  1400000000 },
    { "RFMUXVerifyVector1Port",                                         1400000000,  1500000000 },
    { "RFMUXVerifySwept1Port",                                          1500000000,  1600000000 },
    { "RFMUXVerifyVector2Port",                                         1600000000,  1700000000 },
    { "RFMUXVerifySwept2Port",                                                   0,  2200000000 },
    { "RFMUXVerifySystemEvm",                                           1700000000,  1800000000 },
    { "RFMUXVerifyNoise",                                               1900000000,  2000000000 },
    { "RFMUXVerifySourceMeasureDSA",                                    2100000000,  2200000000 },
    { "RFMUXVerifyP1dB",                                                         0,  2200000000 },
    { "RFMUXVerifyCleanup",                                                      0,  2200000000 },

    ///////////////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator

}; 
