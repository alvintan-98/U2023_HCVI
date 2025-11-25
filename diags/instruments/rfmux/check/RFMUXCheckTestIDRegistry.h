// Copyright (C) COHU 2023
// All Rights Reserved
// Author: MC
// Date: June 14, 2023
// File: RFMUXCheckTestIDRegistry.cpp
// Description: RFMUX DCV source file

#pragma once


static   DiagRegistry RFMUXCheckRegistry[] =
{

    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------

    { "RFMUXCheckSetup",                                              0,  2200000000 },   // Note separate stdf files are required
    { "RFMUXCheckMSB",                                                0,  2200000000 },   // Note separate stdf files are required
    { "RFMUXCheckSourcePath",                                         0,  2200000000 },   // Note separate stdf files are required
    { "RFMUXCheckSrcMsrPath",                                         0,  2200000000 },   // Note separate stdf files are required
    { "RFMUXCheckSrcDSA",                                             0,  2200000000 },   // Note separate stdf files are required
    { "RFMUXCheckNoise",                                              0,  2200000000 },   // Note separate stdf files are required
    { "RFMUXCheckCleanup",                                            0,  2200000000 },
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator

}; 


