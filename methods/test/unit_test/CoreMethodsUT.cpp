// *************************************************************************************
//  Module      : CoreMethodsUT.cpp
//  Description : Unit test for CoreMethods
//  History    :
//    05-21-2008  -GLM-  Created
//
//  Copyright (C) LTX-Credence Corporation 2008.  All rights reserved.
// *************************************************************************************
 
#include <stdio.h>
#include <unit_test/LtxHutMacros.h>
#include <TestProg.hxx>
 
const char* utso[] = { "CoreFamilyUTLib.utso", 
                       "BoardIDTestUTLib.utso",
                       "ConnectionsUTLib.utso",
                       "DCTestUTLib.utso",
                       "FocusCalibrationUTLib.utso",
                       "FreqTestUTLib.utso",
                       "FuncTestUTLib.utso",
                       "MarginTestUTLib.utso",
                       "MemoryTestUTLib.utso",
                       "PowerTestUTLib.utso",
                       "SearchTestUTLib.utso",
                       "XORCalibrationUTLib.utso",
                       NULL  };

LOAD_RUN_APPLICATION( "CoreMethodsUT.una")
