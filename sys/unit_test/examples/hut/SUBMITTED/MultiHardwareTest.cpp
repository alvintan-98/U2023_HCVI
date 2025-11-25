////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      MultiHardwareTest.cpp
// Created:     Jul 06, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/06/07       Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <iostream>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <unit_test/LtxHutMacros.h>

// CONSTANT DECLARATION ********************************************************

const char* utso[] = { "./HardwareLib.utso", "AnotherHardwareLib.utso", NULL };

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

LOAD_RUN_APPLICATION_WITH_UTSO( "SimpleWithIBA.una", utso )
