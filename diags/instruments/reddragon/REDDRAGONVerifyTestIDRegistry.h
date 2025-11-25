// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RFVrfTestIDRegistry.h
// Description: RF DCV source file
// 

#pragma once

#include "diagRegistryClass.hxx" // for DiagRegistry
   
   
// REDDRAGON       
static   DiagRegistry REDDRAGONVerifyRegistry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                  First     Last+1
    // ------------------------------------------             --------  --------

    { "REDDRAGONVrfScalarSource_SinglePort",                  200000000,   250000000 },
    { "REDDRAGONVrfScalarSource_MultiPort",                   250000000,   300000000 },

    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};
              
