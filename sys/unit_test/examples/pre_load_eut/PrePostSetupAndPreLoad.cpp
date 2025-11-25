//
// Copyright (C) LTX Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: PrePostSetupAndPreLoad.cpp
// Created: Dec 18, 2013
// Description:
//

#include <unit_test/LtxEutMacros.h>
#include <iostream>
#include <symtab.hxx>
#include <dev/UTLDriverManager.h>

using namespace std;

bool PreSetup()
{
  cout << "PreSetup called..." << endl;

  // PreSetup is called before the drivers are loaded, verify this by making sure
  // we have no drivers at this point
  UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();

  if (UTLDriverManager->GetDriversNum() > 0)
    return false;

  return true;
}

bool PreLoad()
{
  cout << "PreLoad called...\n" << endl;

  // PreLoad is called after the drivers are loaded, but before the test program loads
  // So now make sure we have drivers
  UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
  if (UTLDriverManager->GetDriversNum() <= 0)
    return false;

  // But I should not find the spec object in my uno file yet
  BaseSymbol *spec = TR_FindSymbol("expr_spec");
  if (spec != NULL)
    return false;

  return true;
}

bool PostSetup()
{
  cout << "PostSetup called...\n" << endl;

  // PostSetup is called after the test program is loaded, so my spec should be there
  BaseSymbol *spec = TR_FindSymbol("expr_spec");
  if (spec == NULL)
    return false;

  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP_AND_PRE_LOAD("PreLoadLib.utso", "Spec.uno", PreSetup, PostSetup, PreLoad)
