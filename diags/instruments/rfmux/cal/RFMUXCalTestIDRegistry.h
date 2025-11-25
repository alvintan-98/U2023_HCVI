// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: Mar 22, 2023
// File: RFMUXCalTestIDRegistry.h
// Description: RFMUX DCV source file
//

#pragma once


static   DiagRegistry localRegistry[] =
{

    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------

    { "RFMUXCalSetup",                                              0,  2200000000 },   // Note separate stdf files are required
    { "RFMUXCalCleanup",                                            0,  2200000000 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator

}; 