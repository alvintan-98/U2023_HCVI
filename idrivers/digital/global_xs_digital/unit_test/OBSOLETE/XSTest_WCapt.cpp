////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shu-Fang Huoh
// Module:      XSTest_WCapt.cpp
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
                   "XSTestCapt.utso",
                   ""
};


bool PresetupPattern()
{
    char buff[4096];
    sprintf(buff, "$CUSTOMER_DIR/bin/epc -v -f -c XSTest_Capt.una");
    system(buff);
    return true;
}
                                                                                                 

// LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("XSTest_Capt.una", PresetupPattern)


LOAD_RUN_APPLICATION( "XSTest_Capt.una")

