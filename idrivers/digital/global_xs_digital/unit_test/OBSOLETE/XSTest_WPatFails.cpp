////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shu-Fang Huoh
// Module:      XSTest_WPatSetup.cpp
// Created:     May 29, 2008
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <stdlib.h>
#include <unit_test/LtxHutMacros.h>

const char *utsoList[] = {
                   // Add more lib Tests here, e.g. "FX1TestLib.utso",
                   "XSTestFailLog.utso",
                   ""
};

// This is not ready, no HUT preset postset supports
bool PresetupPattern()
{
    char buff[4096];
    sprintf(buff, "$CUSTOMER_DIR/bin/epc -c XSTest_WPatFails.una");
    system(buff);
    return true;
}
                                                                                                 

LOAD_RUN_APPLICATION( "XSTest_WPatFails.una")

