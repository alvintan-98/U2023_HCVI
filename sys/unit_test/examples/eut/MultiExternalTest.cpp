////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      MultiExternalTest.cpp
// Created:     Jul 12, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/12/07       Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <iostream>
using namespace std;

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <unit_test/LtxEutMacros.h>

const char* utso[] = { "./ExternalLib.utso", "AnotherExternalLib.utso", NULL };

bool MySetupFunction()
{
   cout << "This is my setup function." << endl;
   return true;
}

RUN_UTSO_WITH_SETUP( utso, MySetupFunction );
