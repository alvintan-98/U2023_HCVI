// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32DevTestIDRegistry.h
// Description: RF32 DCV source file
// 

#ifndef RF32DEVTESTIDREGISTRY_H
#define RF32DEVTESTIDREGISTRY_H

#include "diagRegistryClass.hxx"

static   DiagRegistry localRegistry[] =
{
    
    //////////////////////////////////////////////////////////////////////////////////////
    // Title                                                          First     Last+1
    // ------------------------------------------                    --------  --------
    
    { "RF32DevSetup",                                               10000000,   20000000 },
    { "RF32DevDatalogger",                                          20000000,   30000000 },
    { "RF32DevCleanup",                                             30000000,   40000000 },
        
    ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};

#endif // RF32DEVTESTIDREGISTRY_H
