////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Peter Reiter
// Module:  BifGroupTest.cpp
// Created: Friday February 27, 2012
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <dlfcn.h>
#include <unistd.h>
#include "BIFGroup.h"

// IMPORT -- ENVISION LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>

using namespace std;


// *****************************************************************************
bool LoadMyUnso()
{
  void *dlOpenPtr1 = NULL;
  const char* sourceFile = "./libBIFGroupTestLib.un.so";

  bool dlstat = true;

  if (access(sourceFile, F_OK) == 0) {
    dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
    if (dlOpenPtr1 == NULL) {
      cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
           << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
    dlstat = false;
  }

  return dlstat;
}

LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("AdapterBoard5Sites.uno", LoadMyUnso)


