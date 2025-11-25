// Copyright (C) LTX-Credence Corporation 2018
//               All Rights Reserved
// Author: Dennis Lia
// Date: Sept 12, 2016
// File: RFCalTestIDRegistry.h
// Description: RF DCV source file
//

#pragma once


//REDDRAGON
static   DiagRegistry REDDRAGONCalRegistry[] =
{

    /////////////////////////////////////////////////////////////////////////////////////////////
    // Title                                                              First        Last+1
    // ------------------------------------------                         --------     --------

    { "REDDRAGONCalScalarSource_Path_SinglePort",                         0,           2200000000 }, // Note separate stdf files are required
    { "REDDRAGONCalScalarSource_Path_MultiPort",                          0,           2200000000 }, // to avoid overlapping TestIDs
    { "REDDRAGONCalScalarSource_dDSA",                                    0,           2200000000 },
    { "REDDRAGONCalScalarSource_dPA",                                     0,           2200000000 },
    { "REDDRAGONCalScalarSource_dGen",                                    0,           2200000000 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator

}; 

