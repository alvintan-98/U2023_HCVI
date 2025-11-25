#pragma once

////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      LtxUnitTestUtils.h
// Created:     Jul 12, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/12/07       Initial implementation by juliet
//              07/12/07       Move from sut/Utilities.cpp into here
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/sys/unit_test/utils/EnvSetup.cpp
//
////////////////////////////////////////////////////////////////////////////////

#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include <stdlib.h>
#include "evxa/EVX_Types.hxx"


//
// This first set of functions are utilities that unit test writers may have need
// to call from there own unit test code, e.g. from their PreSetup function.
//

// The unit test environment sets up a unison session type by default -- this is a
// EVX_SESSION_TYPE of EVX_UNISON_SESSION_TYPE.  If an eva or evo file is loaded into
// the test then a legacy session will be set up --  this is a EVX_SESSION_TYPE of
// EVX_CADENCE_SESSION_TYPE. If a legacy session is needed, and no test program files
// are needed by the test, then the test writer will need to call this utility from a
// PreSetup function to set the session type to EVX_CADENCE_SESSION_TYPE.
void UTSetSessionType(EVX_SESSION_TYPE sessionType);

// this will stop the automatic load of Unison drivers if called in pre setup.
void UTOverrideDriverLoad();


//
// The remaining utilities are used internally by the unit test environment.
// Unit test writers who are making use of the "MAIN" macros will generally not need
// to call any of these functions directly.
//

bool UTSetupEnvision( const char *UTName,
		      const char *evoFilesToLoad[] = NULL,
                      UnitTestSetupFunc preSetupFunc = NULL,
                      UnitTestSetupFunc postSetupFunc = NULL,
                      UnitTestSetupFunc preLoadFunc = NULL);

void UTLoadExprEnums();

void UTInitializeEvTs();

// return the session type that corresponds to the given filename extension
// if extension is not recognized, defaults to a unison session 
EVX_SESSION_TYPE UTGetSessionType(const char* fileToLoad);

// this version expects that it is loading only a partial program, i.e. an evo file
bool UTLoadEvoFile( const char* fileToLoad );


void UTCleanupEnvision();


//------------------------------------------------------------------------------


