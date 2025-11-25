//
// Copyright (C) LTX Corporation 2012
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprFinderTest.cpp
// Created: Jul 16, 2012
// Description:
//

#include <unit_test/LtxSutMacros.h>
#include <ExprFinderMetaData.h>
#include <UTL_BaseMid.h>
#include <UTL_UTest.h>
#include <PatSetup.hxx>

#include <dlfcn.h>
#include <unistd.h>
#include <iostream>

using namespace std; 


ExprFinderMetaObject *exprFinderMetaObject = NULL;


TEST(DoSetup)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}


TEST(MakeMetaObject)
{
  exprFinderMetaObject = new (BASE_SHMINFO) ExprFinderMetaObject;
}


TEST(FinderTypes)
{
  exprFinderMetaObject->PutFinder(ExprFinderMetaData::CALIBRATION);
  exprFinderMetaObject->PutFinder(ExprFinderMetaData::PATTERN_BURST);
  exprFinderMetaObject->PutFinder(ExprFinderMetaData::PATTERN);
  exprFinderMetaObject->PutFinder(ExprFinderMetaData::SYNC_REFERENCE);
  exprFinderMetaObject->PutFinder(ExprFinderMetaData::SPEC);

  exprFinderMetaObject->DebugDump(stdout);
  printf("\n\n\n\n\n\n");
}


TEST(CalFinder)
{
  // make some Calibration objects
  new(BASE_SHMINFO) EVO_Calibration("Cal1");
  new(BASE_SHMINFO) EVO_Calibration("Cal2");
  new(BASE_SHMINFO) EVO_Calibration("Cal3");


  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("MyFinderTestMethod", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  
  CHECK_EQUAL(1, myMethod->GetNumParamFinderTypes(0));
  CHECK_EQUAL(ExprFinderMetaData::CALIBRATION, myMethod->GetParamFinderType(0, 0));

  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaUTest");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest");
  UUT_Block *ublock = utest->AppendBlock();
  ublock->PutExecObject(*myMethod);
  ExprFinderMetaObject *argFinders = ublock->GetArgFinders(0);
  CHECK(argFinders != NULL);

  if (argFinders != NULL) {
    printf("Finder meta data from block expr with Calibration finder:\n");
    argFinders->DebugDump(stdout);
    printf("\n\n");
  }

  CHECK_EQUAL(1, argFinders->NumFinders());
  ExprFinderMetaData *finder = argFinders->GetFinderAtIndex(0);
  CHECK(finder != NULL);
  CHECK_EQUAL(1, finder->GetNumberOfLists());
  ExprFinderListEntryArray *entryArr = finder->GetListEntries(0, ublock->GetArg(0), utest);
  CHECK(entryArr != NULL);
  CHECK_EQUAL(3, entryArr->LargestDefined());
  CHECK_EQUAL("Cal1", (*entryArr)[0]->GetEntry());
  CHECK_EQUAL("Cal2", (*entryArr)[1]->GetEntry());
  CHECK_EQUAL("Cal3", (*entryArr)[2]->GetEntry());
  CHECK_EQUAL("StandardCalObject", (*entryArr)[3]->GetEntry());

  // nothing should be selected
  for (int i = 0; i < entryArr->LargestDefined() + 1; i++) 
    CHECK_EQUAL(false, (*entryArr)[i]->IsSelected());

  // now set a value 
  ublock->ChangeArgExpr("'Cal2'", 0);

  entryArr = finder->GetListEntries(0, ublock->GetArg(0), utest);
  CHECK_EQUAL(3, entryArr->LargestDefined());
  CHECK_EQUAL("Cal1", (*entryArr)[0]->GetEntry());
  CHECK_EQUAL("Cal2", (*entryArr)[1]->GetEntry());
  CHECK_EQUAL("Cal3", (*entryArr)[2]->GetEntry());
  CHECK_EQUAL("StandardCalObject", (*entryArr)[3]->GetEntry());

  // now its current value should be selected
  for (int i = 0; i < entryArr->LargestDefined() + 1; i++)
    if (i == 1)
      CHECK_EQUAL(true, (*entryArr)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArr)[i]->IsSelected());

  // now select something else
  finder->SetSelected(0, 3);
  for (int i = 0; i < entryArr->LargestDefined() + 1; i++)
    if (i == 3)
      CHECK_EQUAL(true, (*entryArr)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArr)[i]->IsSelected());

  const char* valStr = finder->ConvertSelectedForSetValue();
  CHECK_EQUAL("'StandardCalObject'", valStr);
}


TEST(SpecFinder)
{
  // Be sure to test what happens if there are no specs 
  // I should get a NULL pointer for the list
  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("MyFinderTestMethod", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  
  CHECK_EQUAL(1, myMethod->GetNumParamFinderTypes(2));
  CHECK_EQUAL(ExprFinderMetaData::SPEC, myMethod->GetParamFinderType(2, 0));

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest");
  UUT_Block *ublock = utest->GetBlock(0);
  ExprFinderMetaObject *argFinders = ublock->GetArgFinders(2);
  CHECK(argFinders != NULL);

  if (argFinders != NULL) {
    printf("Finder meta data from block expr with Spec finder:\n");
    argFinders->DebugDump(stdout);
    printf("\n\n");
  }

  // the test program I am loading for the Pattern Finder has two specs in it
  // neither of them have any strings, but it will still make the second list because
  // there are parameters, but the list should be empty
  CHECK_EQUAL(1, argFinders->NumFinders());
  ExprFinderMetaData *finder = argFinders->GetFinderAtIndex(0);
  CHECK(finder != NULL);
  CHECK_EQUAL(2, finder->GetNumberOfLists());
  ExprFinderListEntryArray *entryArrSpec = finder->GetListEntries(0, ublock->GetArg(2), utest);
  CHECK(entryArrSpec != NULL);
  CHECK_EQUAL(1, entryArrSpec->LargestDefined());
  CHECK_EQUAL("ACSpec", (*entryArrSpec)[0]->GetEntry());
  CHECK_EQUAL("DCSpec", (*entryArrSpec)[1]->GetEntry());
  ExprFinderListEntryArray *entryArrPar = finder->GetListEntries(1, ublock->GetArg(2), utest);
  CHECK(entryArrPar != NULL);
  CHECK_EQUAL(-1, entryArrPar->LargestDefined());

  // now make a spec and we should have 3 specs in list 0, now list 1 will be NULL
  // because it is looking for the parameters in the selected spec and that is the
  // last one in the list, Spec1
  EVO_Spec *spec1 =  new(BASE_SHMINFO) EVO_Spec("Spec1");
  entryArrSpec = finder->GetListEntries(0, ublock->GetArg(2), utest);
  CHECK(entryArrSpec != NULL);
  CHECK_EQUAL(2, entryArrSpec->LargestDefined());
  CHECK_EQUAL("ACSpec", (*entryArrSpec)[0]->GetEntry());
  CHECK_EQUAL("DCSpec", (*entryArrSpec)[1]->GetEntry());
  CHECK_EQUAL("Spec1", (*entryArrSpec)[2]->GetEntry());
  CHECK_EQUAL(false, (*entryArrSpec)[0]->IsSelected());
  CHECK_EQUAL(false, (*entryArrSpec)[1]->IsSelected());
  CHECK_EQUAL(true, (*entryArrSpec)[2]->IsSelected());

  entryArrPar = finder->GetListEntries(1, ublock->GetArg(2), utest);
  CHECK(entryArrPar == NULL);

  // Now put in parameters and mask them
  EVO_Mask *mask = new(BASE_SHMINFO) EVO_Mask;
  EVO_Parameter *param = spec1->AllocParameter(0, "param1");
  param->ChangeExpr(1, "'fred'");
  mask->ChangeMask(param, EVO_Parameter::TYPICAL);
  printf("\nparam1: %s\n", 
         param->GetExpr(EVO_Parameter::SELECTED)->GetValue(NATURAL_FORMAT));
  param = spec1->AllocParameter(1, "param2");
  param->ChangeExpr(1, "5V");
  mask->ChangeMask(param, EVO_Parameter::TYPICAL);
  printf("\nparam2: %s\n", 
         param->GetExpr(EVO_Parameter::SELECTED)->GetValue(NATURAL_FORMAT));
  param = spec1->AllocParameter(2, "param3");
  param->ChangeExpr(1, "'wilma'");
  mask->ChangeMask(param, EVO_Parameter::TYPICAL);
  printf("\nparam3: %s\n", 
         param->GetExpr(EVO_Parameter::SELECTED)->GetValue(NATURAL_FORMAT));

  // now the 2 string params above should be in the list
  // since the expr does not have a value, the last spec should be selected and the
  // first param should be selected
  entryArrPar = finder->GetListEntries(1, ublock->GetArg(2), utest);
  CHECK(entryArrPar != NULL);
  CHECK_EQUAL(1, entryArrPar->LargestDefined());
  CHECK_EQUAL("param1     fred", (*entryArrPar)[0]->GetEntry());
  CHECK_EQUAL("param3     wilma", (*entryArrPar)[1]->GetEntry());
  CHECK_EQUAL(false, (*entryArrSpec)[0]->IsSelected());
  CHECK_EQUAL(false, (*entryArrSpec)[1]->IsSelected());
  CHECK_EQUAL(true, (*entryArrSpec)[2]->IsSelected());
  CHECK_EQUAL(true, (*entryArrPar)[0]->IsSelected());
  CHECK_EQUAL(false, (*entryArrPar)[1]->IsSelected());

  // now add another spec -- call it AASpec2 so it is first in the list
  EVO_Spec *spec2 =  new(BASE_SHMINFO) EVO_Spec("AASpec2");
  EVO_Mask *mask2 = new(BASE_SHMINFO) EVO_Mask;
  param = spec2->AllocParameter(0, "spec2param1");
  param->ChangeExpr(1, "3A");
  mask->ChangeMask(param, EVO_Parameter::TYPICAL);
  param = spec2->AllocParameter(1, "spec2param2");
  param->ChangeExpr(1, "'foo'");
  mask->ChangeMask(param, EVO_Parameter::TYPICAL);

  // verify that AASpec2 is in the list now but the last one Spec1 is still what
  // should be selected
  entryArrSpec = finder->GetListEntries(0, ublock->GetArg(2), utest);
  CHECK_EQUAL(3, entryArrSpec->LargestDefined());
  CHECK_EQUAL("AASpec2", (*entryArrSpec)[0]->GetEntry());
  CHECK_EQUAL("ACSpec", (*entryArrSpec)[1]->GetEntry());
  CHECK_EQUAL("DCSpec", (*entryArrSpec)[2]->GetEntry());
  CHECK_EQUAL("Spec1", (*entryArrSpec)[3]->GetEntry());
  CHECK_EQUAL(false, (*entryArrSpec)[0]->IsSelected());
  CHECK_EQUAL(false, (*entryArrSpec)[1]->IsSelected());
  CHECK_EQUAL(false, (*entryArrSpec)[2]->IsSelected());
  CHECK_EQUAL(true, (*entryArrSpec)[3]->IsSelected());

  entryArrPar = finder->GetListEntries(1, ublock->GetArg(2), utest);
  CHECK_EQUAL(1, entryArrPar->LargestDefined());
  CHECK_EQUAL("param1     fred", (*entryArrPar)[0]->GetEntry());
  CHECK_EQUAL("param3     wilma", (*entryArrPar)[1]->GetEntry());
  CHECK_EQUAL(true, (*entryArrPar)[0]->IsSelected());
  CHECK_EQUAL(false, (*entryArrPar)[1]->IsSelected());

  // Now set the value in the expr to one from AASpec2and make sure that spec/parameter 
  // are the selected ones.
  ublock->ChangeArgExpr("spec2param2", 2);
  entryArrSpec = finder->GetListEntries(0, ublock->GetArg(2), utest);
  CHECK_EQUAL(3, entryArrSpec->LargestDefined());
  CHECK_EQUAL("AASpec2", (*entryArrSpec)[0]->GetEntry());
  CHECK_EQUAL("ACSpec", (*entryArrSpec)[1]->GetEntry());
  CHECK_EQUAL("DCSpec", (*entryArrSpec)[2]->GetEntry());
  CHECK_EQUAL("Spec1", (*entryArrSpec)[3]->GetEntry());
  CHECK_EQUAL(true, (*entryArrSpec)[0]->IsSelected());
  CHECK_EQUAL(false, (*entryArrSpec)[1]->IsSelected());
  CHECK_EQUAL(false, (*entryArrSpec)[2]->IsSelected());
  CHECK_EQUAL(false, (*entryArrSpec)[3]->IsSelected());
  entryArrPar = finder->GetListEntries(1, ublock->GetArg(2), utest);
  CHECK_EQUAL(0, entryArrPar->LargestDefined());
  CHECK_EQUAL("spec2param2     foo", (*entryArrPar)[0]->GetEntry());

  // Now set the value in the expr to one from  Spec1 and make sure that
  // spec/parameter are the selected ones.
  ublock->ChangeArgExpr("param3", 2);
  entryArrSpec = finder->GetListEntries(0, ublock->GetArg(2), utest);
  CHECK_EQUAL(3, entryArrSpec->LargestDefined());
  CHECK_EQUAL("AASpec2", (*entryArrSpec)[0]->GetEntry());
  CHECK_EQUAL("ACSpec", (*entryArrSpec)[1]->GetEntry());
  CHECK_EQUAL("DCSpec", (*entryArrSpec)[2]->GetEntry());
  CHECK_EQUAL("Spec1", (*entryArrSpec)[3]->GetEntry());
  CHECK_EQUAL(false, (*entryArrSpec)[0]->IsSelected());
  CHECK_EQUAL(false, (*entryArrSpec)[1]->IsSelected());
  CHECK_EQUAL(false, (*entryArrSpec)[2]->IsSelected());
  CHECK_EQUAL(true, (*entryArrSpec)[3]->IsSelected());

  entryArrPar = finder->GetListEntries(1, ublock->GetArg(2), utest);
  CHECK_EQUAL(1, entryArrPar->LargestDefined());
  CHECK_EQUAL("param1     fred", (*entryArrPar)[0]->GetEntry());
  CHECK_EQUAL("param3     wilma", (*entryArrPar)[1]->GetEntry());
  CHECK_EQUAL(false, (*entryArrPar)[0]->IsSelected());
  CHECK_EQUAL(true, (*entryArrPar)[1]->IsSelected());

  const char* valStr = finder->ConvertSelectedForSetValue();
  CHECK_EQUAL("param3", valStr);
}


TEST(PatternFinder)
{
  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("MyFinderTestMethod", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);

  CHECK_EQUAL(1, myMethod->GetNumParamFinderTypes(3));
  CHECK_EQUAL(ExprFinderMetaData::PATTERN, myMethod->GetParamFinderType(3, 0));

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest");
  EVO_PatSetup *patSetup = (EVO_PatSetup*)TR_FindSymbol("MPSA");
  utest->PutSetupObject(EVT_ON_ENTRY, patSetup, 0);

  UUT_Block *ublock = utest->GetBlock(0);
  ExprFinderMetaObject *argFinders = ublock->GetArgFinders(3);
  CHECK(argFinders != NULL);

  printf("Finder meta data from block expr with Pattern finder:\n");
  argFinders->DebugDump(stdout);
  printf("\n\n");

  CHECK_EQUAL(1, argFinders->NumFinders());
  ExprFinderMetaData *finder = argFinders->GetFinderAtIndex(0);
  CHECK(finder != NULL);
  CHECK_EQUAL(2, finder->GetNumberOfLists());

  // make sure the PatSetup name gets appended to the caption
  const char *caption = finder->GetCaption(utest);
  CHECK_EQUAL("Choose either a pattern or pattern label from PatternSetup: MPSA.",
              caption);

  // There are 7 patterns in this PatSetup
  ExprFinderListEntryArray *entryArrPat = finder->GetListEntries(0, ublock->GetArg(3), utest);
  CHECK(entryArrPat != NULL);
  CHECK_EQUAL(7, entryArrPat->LargestDefined());
  CHECK_EQUAL("MPatA", (*entryArrPat)[0]->GetEntry());
  CHECK_EQUAL("MPatB", (*entryArrPat)[1]->GetEntry());
  CHECK_EQUAL("MPatC", (*entryArrPat)[2]->GetEntry());
  CHECK_EQUAL("MPat_Debug", (*entryArrPat)[3]->GetEntry());
  CHECK_EQUAL("MPat_Fail", (*entryArrPat)[4]->GetEntry());
  CHECK_EQUAL("MPat_JSR_Ext", (*entryArrPat)[5]->GetEntry());
  CHECK_EQUAL("MPat_JSR_Local", (*entryArrPat)[6]->GetEntry());
  CHECK_EQUAL("MPat_StrobeMidBand", (*entryArrPat)[7]->GetEntry());

  // since the cell does not have a value, the first pattern should be selected
  for (int i = 0; i < 8; i++) {
    if (i == 0)
      CHECK_EQUAL(true, (*entryArrPat)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArrPat)[i]->IsSelected());
  }
  CHECK_EQUAL("MPatA", finder->GetSelectedString());

  // The first pattern has only one label and it should not be selected
  // The label is only selected if it is part of the value in the expression
  ExprFinderListEntryArray *entryArrPatLab = finder->GetListEntries(1, ublock->GetArg(3), utest);
  CHECK(entryArrPatLab != NULL);
  CHECK_EQUAL(0, entryArrPatLab->LargestDefined());
  CHECK_EQUAL("func_pat_a1", (*entryArrPatLab)[0]->GetEntry());
  CHECK_EQUAL(false, (*entryArrPatLab)[0]->IsSelected());

  // now select MPatC and get the labels list again -- it has 5 entries
  finder->SetSelected(0, 2);
  for (int i = 0; i < 8; i++)
    if (i == 2)
      CHECK_EQUAL(true, (*entryArrPat)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArrPat)[i]->IsSelected());
  CHECK_EQUAL("MPatC", finder->GetSelectedString());

  entryArrPatLab = finder->GetListEntries(1, ublock->GetArg(3), utest);
  CHECK(entryArrPatLab != NULL);
  int numLabels = entryArrPatLab->LargestDefined() + 1;
  CHECK_EQUAL(5, numLabels);
  CHECK_EQUAL("func_pat_c1", (*entryArrPatLab)[0]->GetEntry());
  CHECK_EQUAL("func_pat_c2", (*entryArrPatLab)[1]->GetEntry());
  CHECK_EQUAL("func_pat_c3", (*entryArrPatLab)[2]->GetEntry());
  CHECK_EQUAL("func_pat_c4", (*entryArrPatLab)[3]->GetEntry());
  CHECK_EQUAL("func_pat_c5", (*entryArrPatLab)[4]->GetEntry());
  for (int i = 0; i < 5; i++)
    CHECK_EQUAL(false, (*entryArrPatLab)[i]->IsSelected()); // nothing should be selected

  // put a value in the cell, now this should be selected in list 1, and nothing in 2
  ublock->ChangeArgExpr("'MPat_Debug'", 3);
  entryArrPat = finder->GetListEntries(0, ublock->GetArg(3), utest);
  for (int i = 0; i < 8; i++)
    if (i == 3)
      CHECK_EQUAL(true, (*entryArrPat)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArrPat)[i]->IsSelected());
  CHECK_EQUAL("MPat_Debug", finder->GetSelectedString());

  entryArrPatLab = finder->GetListEntries(1, ublock->GetArg(3), utest);
  numLabels = entryArrPatLab->LargestDefined() + 1;
  CHECK_EQUAL(2, numLabels);
  CHECK_EQUAL("func_strobe_high", (*entryArrPatLab)[0]->GetEntry());
  CHECK_EQUAL("func_strobe_low", (*entryArrPatLab)[1]->GetEntry());

  for (int i = 0; i < numLabels; i++)
    CHECK_EQUAL(false, (*entryArrPatLab)[i]->IsSelected()); // nothing should be selected

  // now set the value to include a label
  ublock->ChangeArgExpr("'MPat_JSR_Local.local_sub1'", 3);
  entryArrPat = finder->GetListEntries(0, ublock->GetArg(3), utest);
  for (int i = 0; i < 8; i++)
    if (i == 6)
      CHECK_EQUAL(true, (*entryArrPat)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArrPat)[i]->IsSelected());

  entryArrPatLab = finder->GetListEntries(1, ublock->GetArg(3), utest);
  numLabels = entryArrPatLab->LargestDefined() + 1;
  CHECK_EQUAL(7, numLabels);
  CHECK_EQUAL("func_pat_c1", (*entryArrPatLab)[0]->GetEntry());
  CHECK_EQUAL("external_sub3", (*entryArrPatLab)[1]->GetEntry());
  CHECK_EQUAL("local_sub1", (*entryArrPatLab)[2]->GetEntry());
  CHECK_EQUAL("external_sub2", (*entryArrPatLab)[3]->GetEntry());
  CHECK_EQUAL("local_sub2", (*entryArrPatLab)[4]->GetEntry());
  CHECK_EQUAL("external_sub1", (*entryArrPatLab)[5]->GetEntry());
  CHECK_EQUAL("local_sub3", (*entryArrPatLab)[6]->GetEntry());
  for (int i = 0; i < numLabels; i++)
    if (i == 2)
      CHECK_EQUAL(true, (*entryArrPatLab)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArrPatLab)[i]->IsSelected());
  CHECK_EQUAL("MPat_JSR_Local.local_sub1", finder->GetSelectedString());
}


TEST(EmptyPatSetup)
{
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "EmptyPatSetupTest");  
  flowNode->CreateTestGroup();

  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("MyFinderTestMethod", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);

  UTL_UTest *utest = TR_FindTestGroupUTest("EmptyPatSetupTest");
  UUT_Block *ublock = utest->AppendBlock();
  ublock->PutExecObject(*myMethod);

  EVO_PatSetup *patSetup = (EVO_PatSetup*)TR_FindSymbol("EmptyPatSetup");
  utest->PutSetupObject(EVT_ON_ENTRY, patSetup, 0);

  ExprFinderMetaObject *argFinders = ublock->GetArgFinders(3);
  CHECK(argFinders != NULL);
  ExprFinderMetaData *finder = argFinders->GetFinderAtIndex(0);
  CHECK(finder != NULL);
  CHECK_EQUAL(2, finder->GetNumberOfLists());
  ExprFinderListEntryArray *entryArr = finder->GetListEntries(0, ublock->GetArg(0), utest);

  CHECK(entryArr == NULL);

  entryArr = finder->GetListEntries(0, ublock->GetArg(0), utest);
  CHECK(entryArr == NULL);

  const char *caption = finder->GetCaption(utest);
  CHECK_EQUAL("Choose either a pattern or pattern label from PatternSetup: EmptyPatSetup.",
              caption);

  utest->DelSetupObject(EVT_ON_ENTRY, 0);
  caption = finder->GetCaption(utest);
  CHECK_EQUAL("Choose either a pattern or pattern label from PatternSetup: ",
              caption);

}


TEST(FunctionPragma)
{
  UTL_FuncDescriptor *myFunc = 
    (UTL_FuncDescriptor*)TR_FindSymbol("MyFinderFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  CHECK_EQUAL(2, myFunc->GetNumParamFinderTypes(0));
  CHECK_EQUAL(ExprFinderMetaData::PATTERN, myFunc->GetParamFinderType(0, 0));
  CHECK_EQUAL(ExprFinderMetaData::CALIBRATION, myFunc->GetParamFinderType(0, 1));

  CHECK_EQUAL(1, myFunc->GetNumParamFinderTypes(1));
  CHECK_EQUAL(ExprFinderMetaData::PATTERN_BURST, myFunc->GetParamFinderType(1, 0));

}


TEST(PatternBurstFinder)
{
  UTL_FuncDescriptor *myFunc = 
    (UTL_FuncDescriptor*)TR_FindSymbol("MyPatBurstFinderFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  CHECK_EQUAL(1, myFunc->GetNumParamFinderTypes(0));
  CHECK_EQUAL(ExprFinderMetaData::PATTERN_BURST, myFunc->GetParamFinderType(0, 0));

  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaUTest2");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest2");
  EVO_PatSetup *patSetup = (EVO_PatSetup*)TR_FindSymbol("MPSA");
  utest->PutSetupObject(EVT_ON_ENTRY, patSetup, 0);

  UUT_Block *ublock = utest->AppendBlock();
  ublock->PutExecObject(*myFunc);
  ExprFinderMetaObject *argFinders = ublock->GetArgFinders(0);
  CHECK(argFinders != NULL);

  CHECK_EQUAL(1, argFinders->NumFinders());
  ExprFinderMetaData *finder = argFinders->GetFinderAtIndex(0);
  CHECK(finder != NULL);
  CHECK_EQUAL(1, finder->GetNumberOfLists());

  // make sure the PatSetup name gets appended to the caption
  const char *caption = finder->GetCaption(utest);
  CHECK(caption);
  CHECK_EQUAL("Choose a pattern burst from PatternSetup: MPSA.", std::string(caption ? : ""));

  ExprFinderListEntryArray *entryArr = finder->GetListEntries(0, ublock->GetArg(0), utest);
  CHECK(entryArr != NULL);
  CHECK_EQUAL(3, entryArr->LargestDefined());
  CHECK_EQUAL("AnotherThread", (*entryArr)[0]->GetEntry());
  CHECK_EQUAL("Thread1", (*entryArr)[1]->GetEntry());
  CHECK_EQUAL("Thread2", (*entryArr)[2]->GetEntry());
  CHECK_EQUAL("Thread3", (*entryArr)[3]->GetEntry());

  // there is no value in the cell so the first entry should be selected
  for (int i = 0; i < entryArr->LargestDefined() + 1; i++)
    if (i == 0)
      CHECK_EQUAL(true, (*entryArr)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArr)[i]->IsSelected());

  // now give the cell a value and it should be selected
  ublock->ChangeArgExpr("'Thread1'", 0);
  entryArr = finder->GetListEntries(0, ublock->GetArg(0), utest);
  for (int i = 0; i < entryArr->LargestDefined() + 1; i++)
    if (i == 1)
      CHECK_EQUAL(true, (*entryArr)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArr)[i]->IsSelected());

  // now select something else, it should deselect everything else
  finder->SetSelected(0, 3);
  for (int i = 0; i < entryArr->LargestDefined() + 1; i++)
    if (i == 3)
      CHECK_EQUAL(true, (*entryArr)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArr)[i]->IsSelected());
}



TEST(SyncReferenceFinder)
{
  UTL_FuncDescriptor *myFunc = 
    (UTL_FuncDescriptor*)TR_FindSymbol("MySyncRefFinderFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  CHECK_EQUAL(1, myFunc->GetNumParamFinderTypes(0));
  CHECK_EQUAL(ExprFinderMetaData::SYNC_REFERENCE, myFunc->GetParamFinderType(0, 0));

  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "SyncRefUTest");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("SyncRefUTest");
  EVO_SyncReference *syncRef = (EVO_SyncReference *)TR_FindSymbol("SyncTable_0");
  utest->PutSetupObject(EVT_ON_ENTRY, syncRef, 0);

  UUT_Block *ublock = utest->AppendBlock();
  ublock->PutExecObject(*myFunc);
  ExprFinderMetaObject *argFinders = ublock->GetArgFinders(0);
  CHECK(argFinders != NULL);

  CHECK_EQUAL(1, argFinders->NumFinders());
  ExprFinderMetaData *finder = argFinders->GetFinderAtIndex(0);
  CHECK(finder != NULL);
  CHECK_EQUAL(1, finder->GetNumberOfLists());

  // make sure the SyncRef name gets appended to the caption
  const char *caption = finder->GetCaption(utest);
  CHECK(caption);
  CHECK_EQUAL("Choose a SyncReference from Sync Table: SyncTable_0.", std::string(caption ?: ""));

  ExprFinderListEntryArray *entryArr = finder->GetListEntries(0, ublock->GetArg(0), utest);
  CHECK(entryArr != NULL);
  CHECK_EQUAL(3, entryArr->LargestDefined());
  CHECK_EQUAL("synca", (*entryArr)[0]->GetEntry());
  CHECK_EQUAL("syncb", (*entryArr)[1]->GetEntry());
  CHECK_EQUAL("syncq", (*entryArr)[2]->GetEntry());
  CHECK_EQUAL("syncz", (*entryArr)[3]->GetEntry());

  // there is no value in the cell so the first entry should be selected
  for (int i = 0; i < entryArr->LargestDefined() + 1; i++)
    if (i == 0)
      CHECK_EQUAL(true, (*entryArr)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArr)[i]->IsSelected());

  // now give the cell a value and it should be selected
  ublock->ChangeArgExpr("'syncq'", 0);
  entryArr = finder->GetListEntries(0, ublock->GetArg(0), utest);
  for (int i = 0; i < entryArr->LargestDefined() + 1; i++)
    if (i == 2)
      CHECK_EQUAL(true, (*entryArr)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArr)[i]->IsSelected());

  // now select something else, it should deselect everything else
  finder->SetSelected(0, 3);
  for (int i = 0; i < entryArr->LargestDefined() + 1; i++)
    if (i == 3)
      CHECK_EQUAL(true, (*entryArr)[i]->IsSelected());
    else
      CHECK_EQUAL(false, (*entryArr)[i]->IsSelected());
}


TEST(NoFinderSpecified)
{
  // The default when there is no finder specified on a string arg is to only make
  // the spec finder available

  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("MyFinderTestMethod", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  
  CHECK_EQUAL(1, myMethod->GetNumParamFinderTypes(4));
  CHECK_EQUAL(ExprFinderMetaData::SPEC, myMethod->GetParamFinderType(4, 0));

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTest");
  UUT_Block *ublock = utest->GetBlock(0);
  ExprFinderMetaObject *argFinders = ublock->GetArgFinders(4);
  CHECK(argFinders != NULL);

  if (argFinders != NULL) {
    printf("Finder meta data from block expr with no finder specified:\n");
    argFinders->DebugDump(stdout);
    printf("\n\n");
  }

  // I know the Spec finder works from unit test above, so I don't think it is
  // necessary to test the finder contents again. There's no difference in the logic
  // of the meta data from asking for spec or defaulting to spec because it doesn't know
  // that information.
}


TEST(ErrorConditions)
{
  // Error: no Test passed to asking for Pattern/PatternBurst without a test
  // Pattern
  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("MyFinderTestMethod", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaUTestErrors");  
  flowNode->CreateTestGroup();

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaUTestErrors");
  UUT_Block *ublock = utest->AppendBlock();
  ublock->PutExecObject(*myMethod);

  ExprFinderMetaObject *argFinders = ublock->GetArgFinders(3);
  CHECK(argFinders != NULL);
  //ExprFinderMetaData *finder = argFinders->GetFinderAtIndex(0);

  // FIXME - add back when I add an err file
  //ExprFinderListEntryArray *entryArr = finder->GetListEntries(0, ublock->GetArg(3), NULL);

  // PatternBurst
  UTL_FuncDescriptor *myFunc = 
    (UTL_FuncDescriptor*)TR_FindSymbol("MyPatBurstFinderFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  ublock = utest->AppendBlock();
  ublock->PutExecObject(*myFunc);

  argFinders = ublock->GetArgFinders(0);
  CHECK(argFinders != NULL);
  //finder = argFinders->GetFinderAtIndex(0);

  // FIXME - add back when I add an err file
  //entryArr = finder->GetListEntries(0, ublock->GetArg(0), NULL);

  // Finish adding tests for error conditions...
  //    putting attribute on something other than String
  //    putting attribute on an output expression
}


TEST(HideFunction)
{
  BaseSymbol *hidden = TR_FindSymbol("MyHideMeFunction");
  CHECK(hidden == NULL);
}


bool MyPreSetup()
{
  return CompilePatterns("ExprFinderTest.una", "FX");
}


bool LoadMyUnso()
{
  const char* sourceFile = "./libExprFinderTestSource.un.so";

  bool dlstat = true;

  if (access(sourceFile, F_OK) == 0) {
    void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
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


//SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(MyPreSetup, LoadMyUnso);

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("./ExprFinderTest.una",MyPreSetup, LoadMyUnso);


