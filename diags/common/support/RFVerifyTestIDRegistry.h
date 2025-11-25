// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RFVrfTestIDRegistry.h
// Description: RF DCV source file
// 

#pragma once

#include "diagRegistryClass.hxx" // for DiagRegistry

// RavenHVM
static   DiagRegistry localRegistry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    
    { "RFVrfSetup",                                               000000000,   100000000 },
/*	{ "RFVrfScalarSource",                                        200000000,   300000000 },
	{ "RFVrfScalarMeasure",                                       300000000,  1500000000 }, See RFCalIDRegistrry.h */
    { "RFVrfNoiseReceive",                                       1500000000,  1600000000 },
    { "RFVrfNoiseSource",                                        1600000000,  1700000000 },
    { "RFVrfModulationAwg",                                      1700000000,  1800000000 },
    { "RFVrfVector1Port",                                        1800000000,  1900000000 },
    { "RFVrfVector2Port",                                        1900000000,  2000000000 },
    { "RFVrfCleanup",                                            2000000000,  2050000000 },
        
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};
   
 