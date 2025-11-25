//
// Copyright (C) LTX Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: EnumRefCountTest.cpp
// Created: May 07, 2009
// Description:
//

#include <unit_test/LtxSutMacros.h>
#include <UTL_ApplicationLibrary.h>

#include <TestProg.hxx>
#include <object_load.hxx>


TEST(EnumRefCount)
{
  // this is so overlay will just do it and not ask the question
  // I used this in my enum loading to automatically replace the enum as well
  EV_CURTP->GetSymbolTable().SetSymbolOverlay(TRUE);

  // I wanted to use ObjectProcess to load in each appl lib object in turn,
  // The first one works, but the rest cause the loading to go into wait loops
  // because all the libraries that have been loaded are in some list and that thinks 
  // some are not loaded and keeps trying -- it probably has something to do wwith
  // the fact that in this context we will go through the I_am_ghost part of the
  // logic. Regardless I don't have time to try and get past that problem, so I am
  // going to load in the first two in a more manual way, and then only use
  // ObjectProcess below for the second load of the first library
  UTL_ApplicationLibrary* appl = new(BASE_SHMINFO) UTL_ApplicationLibrary;
  appl->setLibraryName( "EnumSource1" );
  appl->setLibraryPath( "." );
  CHECK(appl->loadLibrary());

  Expr *myEnumExpr = new(BASE_SHMINFO) Expr;

  // This enum should have been created in expr land as a result of loading in the uno
  myEnumExpr->Change("COLOR:RED");
  CHECK_EQUAL(0, myEnumExpr->GetIntValue());

  myEnumExpr->Change("COLOR:ORANGE");
  CHECK_EQUAL(1, myEnumExpr->GetIntValue());

  myEnumExpr->Change("COLOR:BLUE");
  CHECK_EQUAL(2, myEnumExpr->GetIntValue());

  // SPR143056 - updates so supersets don't ask questions and the superset always
  // wins whether it is the existing version or the new version
  // This enum is a superset of what will come in in the next library
  Expr *myEnumExpr2 = new(BASE_SHMINFO) Expr;
  myEnumExpr2->Change("COLOR_FOR_SUPERSET1:RED1");
  CHECK_EQUAL(0, myEnumExpr2->GetIntValue());
  myEnumExpr2->Change("COLOR_FOR_SUPERSET1:ORANGE1");
  CHECK_EQUAL(1, myEnumExpr2->GetIntValue());
  myEnumExpr2->Change("COLOR_FOR_SUPERSET1:BLUE1");
  CHECK_EQUAL(2, myEnumExpr2->GetIntValue());

  // And this enum is a subset of what will come in in the next library
  Expr *myEnumExpr3 = new(BASE_SHMINFO) Expr;
  myEnumExpr3->Change("COLOR_FOR_SUPERSET2:RED2");
  CHECK_EQUAL(0, myEnumExpr3->GetIntValue());
  myEnumExpr3->Change("COLOR_FOR_SUPERSET2:ORANGE2");
  CHECK_EQUAL(1, myEnumExpr3->GetIntValue());



  // With this load orange is gone and blue should be 1 in COLOR
  // And the supersets should behave as expected
  UTL_ApplicationLibrary* appl2 = new(BASE_SHMINFO) UTL_ApplicationLibrary;
  appl2->setLibraryName( "EnumSource2" );
  appl2->setLibraryPath( "." );
  CHECK(appl2->loadLibrary());

  // Do the superset checking first because we destroy the appilcation libraries as
  // part of the ref count checking
  //
  // This one should still be the original from library one because it was the
  // superset
  myEnumExpr2->Change("COLOR_FOR_SUPERSET1:RED1");
  CHECK_EQUAL(0, myEnumExpr2->GetIntValue());
  myEnumExpr2->Change("COLOR_FOR_SUPERSET1:ORANGE1");
  CHECK_EQUAL(1, myEnumExpr2->GetIntValue());
  myEnumExpr2->Change("COLOR_FOR_SUPERSET1:BLUE1");
  CHECK_EQUAL(2, myEnumExpr2->GetIntValue());

  // And this one should have been replaced because the superset was in library2
  myEnumExpr3->Change("COLOR_FOR_SUPERSET2:RED2");
  CHECK_EQUAL(0, myEnumExpr3->GetIntValue());
  myEnumExpr3->Change("COLOR_FOR_SUPERSET2:ORANGE2");
  CHECK_EQUAL(1, myEnumExpr3->GetIntValue());
  myEnumExpr3->Change("COLOR_FOR_SUPERSET2:BLUE2"); // now we should have BLUE
  CHECK_EQUAL(2, myEnumExpr3->GetIntValue());


  // No test COLOR changes
  // With this load orange is gone and blue should be 1 in COLOR
  myEnumExpr->Change("COLOR:BLUE");
  CHECK_EQUAL(1, myEnumExpr->GetIntValue());

  // bring the first library in again -- this is effectively an overlay of an object
  // that is already loaded -- the SetSymbolOverlay call above will make this behave
  // as if it asked me the question and I answered yes
  ObjectProcess::StandAloneLoading("./EnumLib1.uno");

  // Now blue should be back to 2 and ORANGE should be back
  CHECK_EQUAL(2, myEnumExpr->GetIntValue());
  myEnumExpr->Change("COLOR:ORANGE");
  CHECK_EQUAL(1, myEnumExpr->GetIntValue());


  // now destroy both libraries
  appl->Destruct();
  appl2->Destruct();

  // I should not have the enum anymore ...  
  myEnumExpr->Change("COLOR:ORANGE");
  CHECK_EQUAL("???", myEnumExpr->GetValue(NATURAL_FORMAT));

}


LOAD_OBJECTS_RUN_ALL("AdapterBoard5Sites.uno")
