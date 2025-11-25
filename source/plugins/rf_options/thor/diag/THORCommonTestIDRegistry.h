// Copyright (C) Cohu Inc. 2019
//               All Rights Reserved
// Author: Anthony Thongkham
// Date: Sep 24, 2019
// File: THORCommonTestIDRegistry.h
// Description: THOR DCV utility description file
//

#pragma once

static   DiagRegistry localRegistry[] =
{

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Title                                                                       First       Last+1
    // ------------------------------------------                                  -------     --------

    { "Setup",                                                                     10000000,   10100000 },
    { "Cal Setup",                                                                 10100000,   10200000 },
    { "Harmonic Chk",                                                              10200000,   20200000 },
    { "ThorRF Chk for Rack 1 Enclosure 1",                                         20600000,   20700000 },
    { "ThorRF Cal for Rack 1 Enclosure 1",                                         20700000,   30800000 },
    { "ThorRF Vrf for Rack 1 Enclosure 1",                                         30800000,   30900000 },
    { "ThorRF Chk for Rack 1 Enclosure 2",                                         20600000,   20700000 },
    { "ThorRF Cal for Rack 1 Enclosure 2",                                         20700000,   30800000 },
    { "ThorRF Vrf for Rack 1 Enclosure 2",                                         30800000,   30900000 },
    { "ThorRF Chk for Rack 1 Enclosure 3",                                         20600000,   20700000 },
    { "ThorRF Cal for Rack 1 Enclosure 3",                                         20700000,   30800000 },
    { "ThorRF Vrf for Rack 1 Enclosure 3",                                         30800000,   30900000 },
    { "ThorRF Chk for Rack 1 Enclosure 4",                                         20600000,   20700000 },
    { "ThorRF Cal for Rack 1 Enclosure 4",                                         20700000,   30800000 },
    { "ThorRF Vrf for Rack 1 Enclosure 4",                                         30800000,   30900000 },
    { "Cleanup",                                                                   39800000,   39900000 },

    { "Setup Utility",                                                             50000000,   50100000 },
    { "Reset Switch Counters for Rack 1 Enclosure 1 Switch 1",                     50600000,   50700000 },
    { "Reset Switch Counters for Rack 1 Enclosure 1 Switch 2",                     50700000,   50800000 },
    { "Reset Switch Counters for Rack 1 Enclosure 1 Switch 3",                     50800000,   50900000 },
    { "Reset Switch Counters for Rack 1 Enclosure 2 Switch 1",                     50900000,   51000000 },
    { "Reset Switch Counters for Rack 1 Enclosure 2 Switch 2",                     51000000,   51100000 },
    { "Reset Switch Counters for Rack 1 Enclosure 2 Switch 3",                     51100000,   51200000 },
    { "Reset Switch Counters for Rack 1 Enclosure 3 Switch 1",                     51200000,   51300000 },
    { "Reset Switch Counters for Rack 1 Enclosure 3 Switch 2",                     51300000,   51400000 },
    { "Reset Switch Counters for Rack 1 Enclosure 3 Switch 3",                     51400000,   51500000 },
    { "Reset Switch Counters for Rack 1 Enclosure 4 Switch 1",                     51500000,   51600000 },
    { "Reset Switch Counters for Rack 1 Enclosure 4 Switch 2",                     51600000,   51700000 },
    { "Reset Switch Counters for Rack 1 Enclosure 4 Switch 3",                     51700000,   51800000 },
    { "Display Switch Counter Values",                                             88000000,   88100000 },
    { "Cleanup Utility",                                                           99800000,   99900000 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
}; 

