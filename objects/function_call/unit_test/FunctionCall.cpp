////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      FunctionCall.cpp
// Created:     Monday March 10, 2008
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/10/08       Initial implementation, diana_UTL_119293
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <UTL_FunctionCall.h>
#include <object_load.hxx>


#include <dlfcn.h>
#include <unistd.h>

using namespace std;

TEST(FunctionCallTest)
{
  //printf ("\n\ntcid = %d \n\n", tr_sp->tcid);

  CHECK(UTL_MidData::InstallTableIntoSharedMemory());

  UTL_FunctionCall *funcCall = new(BASE_SHMINFO) UTL_FunctionCall("MyArithFuncCall");

  funcCall->PutFuncDescriptor("MyArithFunc");

  int numParams = funcCall->GetNumParams();
  CHECK_EQUAL(2, numParams);
  CHECK_EQUAL("arg1", funcCall->GetParamName(0));
  CHECK_EQUAL("arg2", funcCall->GetParamName(1));

  
  CHECK(funcCall->ChangeParamExpr("40", 0));
  funcCall->Execute();

  const Expr* retVal = funcCall->GetReturnValueExpr();
  CHECK_EQUAL(41, retVal->GetIntValue());

  // execute it again
  // originally, the output args retained their values from run to run, and the code
  // in this function increments arg2 so after the second run it was 2 and the second 
  // return value was 42  -- but not the output args are cleared, so now the return
  // should be 41 just like the first run now
  funcCall->Execute();
  //CHECK_EQUAL(42, retVal->GetIntValue());
  CHECK_EQUAL(41, retVal->GetIntValue());
}


TEST(FunctionCallCells)
{
  UTL_FunctionCall *funcCall = 
    (UTL_FunctionCall *)TR_FindSymbol("MyArithFuncCall", EV_FUNCTION_CALL);
  CHECK(funcCall != NULL);

  if (funcCall != NULL) {
    int rowsExpected = 4;
    int colsExpected = 3;
    CHECK_EQUAL(rowsExpected, funcCall->GetNumCellRows());
    CHECK_EQUAL(colsExpected, funcCall->GetMaxNumCellCols());
    CHECK_EQUAL(colsExpected, funcCall->GetNumCellCols(0));
    CHECK_EQUAL(colsExpected, funcCall->GetNumCellCols(1));

    // row 0, col 0 is the Exec label
    CHECK_EQUAL(UTL_ToolCellInfo::LABEL, funcCall->GetCellData(0,0).GetCellType());
    CHECK_EQUAL("Exec", funcCall->GetCellData(0,0).GetDisplayString());

    // row 0, col 1 is the Return Type label
    CHECK_EQUAL(UTL_ToolCellInfo::LABEL, funcCall->GetCellData(0,1).GetCellType());
    CHECK_EQUAL("Return Type", funcCall->GetCellData(0,1).GetDisplayString());

    // row 0, col 2 is the Value label
    CHECK_EQUAL(UTL_ToolCellInfo::LABEL, funcCall->GetCellData(0,2).GetCellType());
    CHECK_EQUAL("Value", funcCall->GetCellData(0,2).GetDisplayString());

    // row 1, col 0 is the Exec object
    CHECK_EQUAL(UTL_ToolCellInfo::OBJECT, funcCall->GetCellData(1,0).GetCellType());
    CHECK_EQUAL("MyArithFunc", funcCall->GetCellData(1,0).GetDisplayString());

    // row 1, col 1 is the Return Type string
    CHECK_EQUAL(UTL_ToolCellInfo::STRING, funcCall->GetCellData(1,1).GetCellType());
    CHECK_EQUAL("IntS", funcCall->GetCellData(1,1).GetDisplayString());

    // row 1, col 2 is the Value's value 
    CHECK_EQUAL(UTL_ToolCellInfo::EXPR, funcCall->GetCellData(1,2).GetCellType());
    CHECK_EQUAL("#", funcCall->GetCellData(1,2).GetDisplayString()); // default is ev_ShowExpr
    CHECK_EQUAL("41", funcCall->GetCellData(1,2).GetDisplayString(ev_ShowValue));


    // row 2, col 0 is the parameters label
    CHECK_EQUAL(UTL_ToolCellInfo::LABEL, funcCall->GetCellData(2,0).GetCellType());
    CHECK_EQUAL("Parameters", funcCall->GetCellData(2,0).GetDisplayString());
    
    // row 3, col 1 and 2 are the arg names
    CHECK_EQUAL(UTL_ToolCellInfo::LABEL, funcCall->GetCellData(2,1).GetCellType());
    CHECK_EQUAL("arg1", funcCall->GetCellData(2,1).GetDisplayString());
    CHECK_EQUAL("arg2", funcCall->GetCellData(2,2).GetDisplayString());

    CHECK(funcCall->SetCellValue(3, 1, "50"));
    Expr *expr = funcCall->GetCellData(3,1).GetExpr();
    CHECK(expr != NULL);
    if (expr != NULL)
      CHECK_EQUAL(50, expr->GetIntValue());

    funcCall->Execute();

    Expr *expr2 = funcCall->GetCellData(3,2).GetExpr();
    CHECK(expr2 != NULL);
    if (expr2 != NULL)
      // See note in prevous test -- output args are cleared now so this result should
      // be 1 all the time now
      //CHECK_EQUAL("3", expr2->GetValue(NATURAL_FORMAT));
      CHECK_EQUAL("1", expr2->GetValue(NATURAL_FORMAT));
  }
}


bool CheckEdges(UTL_ToolCellData cellData, bool top, bool bottom, bool left, bool right)
{
  bool ok = true;
  if (top) 
    ok = ((cellData.GetCellAttributes() & UTL_ToolCellInfo::HAS_TOP_EDGE) != 0);
  if (ok && bottom)
    ok = ((cellData.GetCellAttributes() & UTL_ToolCellInfo::HAS_BOTTOM_EDGE) != 0);
  if (ok && left)
    ok = ((cellData.GetCellAttributes() & UTL_ToolCellInfo::HAS_LEFT_EDGE) != 0);
  if (ok && right)
    ok = ((cellData.GetCellAttributes() & UTL_ToolCellInfo::HAS_RIGHT_EDGE) != 0);
  return ok;
}


TEST(FunctionCallArrayOf) 
{
  UTL_FunctionCall *funcCall = new(BASE_SHMINFO) UTL_FunctionCall("MyArrayFuncCall");

  CHECK(funcCall->PutFuncDescriptor("MultipleArrayOfGroups2"));

  // at this point we should have empty arrays with one cell
  int rowsExpected = 4;
  int paramColsExpected = 7;
  CHECK_EQUAL(rowsExpected, funcCall->GetNumCellRows());
  CHECK_EQUAL(paramColsExpected, funcCall->GetNumCellCols(2));
  CHECK_EQUAL(paramColsExpected, funcCall->GetNumCellCols(3));

  // before I set any values make sure the array-of borders are correct 
  // even though the arrays have zero length there is one empty cell and for the
  // purposes of the border we consider it part of the array-of
  // intArray1 
  CHECK(CheckEdges(funcCall->GetCellData(2,1), true, false, true, false));
  CHECK(CheckEdges(funcCall->GetCellData(3,1), false, true, true, false));

  // intArray2
  CHECK(CheckEdges(funcCall->GetCellData(2,2), true, false, false, true));
  CHECK(CheckEdges(funcCall->GetCellData(3,2), false, true, false, true));

  // stringArray1
  CHECK(CheckEdges(funcCall->GetCellData(2,4), true, false, true, false));
  CHECK(CheckEdges(funcCall->GetCellData(3,4), false, true, true, false));

  // stringArray2
  CHECK(CheckEdges(funcCall->GetCellData(2,5), true, false, false, true));
  CHECK(CheckEdges(funcCall->GetCellData(3,5), false, true, false, true));


  // row 3, col 1 is the empty cell for the first array-of
  // Under this scenario, the user can type in that cell, a SetCellData can be
  // called, and it will create the expr, also cell matrix will insert an empty row at the end
  // so now we have 5 rows
  funcCall->SetCellValue(3, 1, "1");    //intArray1 (arg index 0), array index 0
  Expr *expr = funcCall->GetParam(0,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("1", expr->GetValue(NATURAL_FORMAT));

  // the insertion of the value in the first array-of should size the other one in
  // its group
  int otherInGroupLen = funcCall->GetParamArrayLen(1);
  CHECK_EQUAL(1, otherInGroupLen);

  // the number of rows in the cell matrix should be 5 because of 
  // blank row at the end
  CHECK_EQUAL(5, funcCall->GetNumCellRows());

  // row 3, col 1 is the first data row of the first array
  // as before the should size the second array as well, check them both
  funcCall->AppendArrayOfElem(3, 1);
  int arrLen = funcCall->GetParamArrayLen(0);
  CHECK_EQUAL(2, arrLen);
  otherInGroupLen = funcCall->GetParamArrayLen(1);
  CHECK_EQUAL(2, otherInGroupLen);

  // but now I should have 6 rows
  CHECK_EQUAL(6, funcCall->GetNumCellRows());

  // put values in the new cells and make sure the lengths are still the same
  funcCall->SetCellValue(4, 1, "11");  //intArray1, index 1
  expr = funcCall->GetParam(0,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("11", expr->GetValue(NATURAL_FORMAT));  

  funcCall->SetCellValue(3, 2, "2");   // intArray2 (arg index 1), array index 0
  expr = funcCall->GetParam(1,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("2", expr->GetValue(NATURAL_FORMAT));  

  funcCall->SetCellValue(4, 2, "22");  // intArray2 (arg index 1), array index 1
  expr = funcCall->GetParam(1,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("22", expr->GetValue(NATURAL_FORMAT)); 

  arrLen = funcCall->GetParamArrayLen(0);
  CHECK_EQUAL(2, arrLen);
  otherInGroupLen = funcCall->GetParamArrayLen(1);
  CHECK_EQUAL(2, otherInGroupLen); 

  // now insert between the two elems
  funcCall->InsertArrayOfElem(4, 1);
  arrLen = funcCall->GetParamArrayLen(0);
  CHECK_EQUAL(3, arrLen);
  otherInGroupLen = funcCall->GetParamArrayLen(1);
  CHECK_EQUAL(3, otherInGroupLen); 

  // and now I should have 7 rows
  CHECK_EQUAL(7, funcCall->GetNumCellRows());

  funcCall->SetCellValue(4, 1, "111");  //intArray1, index 1
  funcCall->SetCellValue(4, 2, "222");  // intArray2 (arg index 1), array index 1

  expr = funcCall->GetParam(0,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("1", expr->GetValue(NATURAL_FORMAT));
  expr = funcCall->GetParam(0,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("111", expr->GetValue(NATURAL_FORMAT));
  expr = funcCall->GetParam(0,2);
  CHECK(expr != NULL);
  CHECK_EQUAL("11", expr->GetValue(NATURAL_FORMAT));
  expr = funcCall->GetParam(1,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("2", expr->GetValue(NATURAL_FORMAT));  
  expr = funcCall->GetParam(1,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("222", expr->GetValue(NATURAL_FORMAT));  
  expr = funcCall->GetParam(1,2);
  CHECK(expr != NULL);
  CHECK_EQUAL("22", expr->GetValue(NATURAL_FORMAT));  

  funcCall->SetCellValue(3, 3, "3");  //simpleInt1
  expr = funcCall->GetParam(2);
  CHECK(expr != NULL);
  CHECK_EQUAL("3", expr->GetValue(NATURAL_FORMAT));

  funcCall->SetCellValue(3, 4, "'string1'");  //stringArray1
  expr = funcCall->GetParam(3, 0);
  CHECK(expr != NULL);
  CHECK_EQUAL("string1", expr->GetValue(NATURAL_FORMAT));

  funcCall->SetCellValue(3, 5, "'string2'");  //stringArray2
  expr = funcCall->GetParam(4, 0);
  CHECK(expr != NULL);
  CHECK_EQUAL("string2", expr->GetValue(NATURAL_FORMAT));

  // insert before first elem of second string array, below make sure first one nas
  // new cell also
  funcCall->InsertArrayOfElem(3, 5); // insert elem before the first
  funcCall->SetCellValue(3, 5, "'string2a'");  //stringArray2
  expr = funcCall->GetParam(4, 0);
  CHECK(expr != NULL);
  CHECK_EQUAL("string2a", expr->GetValue(NATURAL_FORMAT));
  expr = funcCall->GetParam(4, 1);
  CHECK(expr != NULL);
  CHECK_EQUAL("string2", expr->GetValue(NATURAL_FORMAT));

  funcCall->SetCellValue(3, 4, "'string1a'");  //stringArray1
  expr = funcCall->GetParam(3, 0);
  CHECK(expr != NULL);
  CHECK_EQUAL("string1a", expr->GetValue(NATURAL_FORMAT));
  expr = funcCall->GetParam(3, 1);
  CHECK(expr != NULL);
  CHECK_EQUAL("string1", expr->GetValue(NATURAL_FORMAT));

  funcCall->SetCellValue(3, 6, "'mySimpleString'");  //simpleString
  expr = funcCall->GetParam(5);
  CHECK(expr != NULL);
  CHECK_EQUAL("mySimpleString", expr->GetValue(NATURAL_FORMAT));

  // the insertions into the other arrays should not have created additional rows
  rowsExpected = 7;
  CHECK_EQUAL(rowsExpected, funcCall->GetNumCellRows());

  // make sure the border attributes are correct
  // note that the labels have top edge
  // intArray1 
  CHECK(CheckEdges(funcCall->GetCellData(2,1), true, false, true, false));
  CHECK(CheckEdges(funcCall->GetCellData(3,1), false, false, true, false));
  CHECK(CheckEdges(funcCall->GetCellData(4,1), false, false, true, false));
  CHECK(CheckEdges(funcCall->GetCellData(5,1), false, false, true, false));
  CHECK(CheckEdges(funcCall->GetCellData(6,1), false, true, true, false));

  // intArray2
  CHECK(CheckEdges(funcCall->GetCellData(2,2), true, false, false, true));
  CHECK(CheckEdges(funcCall->GetCellData(3,2), false, false, false, true));
  CHECK(CheckEdges(funcCall->GetCellData(4,2), false, false, false, true));
  CHECK(CheckEdges(funcCall->GetCellData(5,2), false, false, false, true));
  CHECK(CheckEdges(funcCall->GetCellData(6,2), false, true, false, true));

  // stringArray1
  CHECK(CheckEdges(funcCall->GetCellData(2,4), true, false, true, false));
  CHECK(CheckEdges(funcCall->GetCellData(3,4), false, false, true, false));
  CHECK(CheckEdges(funcCall->GetCellData(4,4), false, false, true, false));
  CHECK(CheckEdges(funcCall->GetCellData(5,4), false, true, true, false));

  // stringArray2
  CHECK(CheckEdges(funcCall->GetCellData(2,5), true, false, false, true));
  CHECK(CheckEdges(funcCall->GetCellData(3,5), false, false, false, true));
  CHECK(CheckEdges(funcCall->GetCellData(4,5), false, false, false, true));
  CHECK(CheckEdges(funcCall->GetCellData(5,5), false, true, false, true));


  // Delete the first elem row in group1
  funcCall->DeleteArrayOfElem(3, 1);

  // the array len in this group should be 2 and there should be a total of 6 rows
  arrLen = funcCall->GetParamArrayLen(0);
  CHECK_EQUAL(2, arrLen);
  otherInGroupLen = funcCall->GetParamArrayLen(1);
  CHECK_EQUAL(2, otherInGroupLen); 
  CHECK_EQUAL(6, funcCall->GetNumCellRows());

  // check the values
  expr = funcCall->GetParam(0,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("111", expr->GetValue(NATURAL_FORMAT));
  expr = funcCall->GetParam(0,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("11", expr->GetValue(NATURAL_FORMAT));
  expr = funcCall->GetParam(1,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("222", expr->GetValue(NATURAL_FORMAT));  
  expr = funcCall->GetParam(1,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("22", expr->GetValue(NATURAL_FORMAT));  

  // now put it back so my ascii test works
  funcCall->InsertArrayOfElem(3, 1);
  funcCall->SetCellValue(3, 1, "1");
  funcCall->SetCellValue(3, 2, "2");

  // delete everything from the second group and then make sure that the empty cell
  // is still there
  funcCall->DeleteArrayOfElem(4, 4); // second row in group
  arrLen = funcCall->GetParamArrayLen(3);
  CHECK_EQUAL(1, arrLen);
  otherInGroupLen = funcCall->GetParamArrayLen(4);
  CHECK_EQUAL(1, otherInGroupLen); 
  CHECK_EQUAL(7, funcCall->GetNumCellRows()); // we should still have 7 rows

  funcCall->DeleteArrayOfElem(3, 5); // first and only row in group
  arrLen = funcCall->GetParamArrayLen(3);
  CHECK_EQUAL(0, arrLen);
  otherInGroupLen = funcCall->GetParamArrayLen(4);
  CHECK_EQUAL(0, otherInGroupLen); 
  CHECK_EQUAL(7, funcCall->GetNumCellRows()); // we should still have 7 rows

  // even though the array length is 0, we should have an empty cell for those arrays
  UTL_ToolCellData cellData = funcCall->GetCellData(3, 4);
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR, cellData.GetCellType());
  cellData = funcCall->GetCellData(3, 5);
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR, cellData.GetCellType());

  // my ascii test doesn't look at this array-of, but put back one row anyway
  funcCall->InsertArrayOfElem(3, 4);
  funcCall->SetCellValue(3, 4, "'string1'");  //stringArray1
  funcCall->SetCellValue(3, 5, "'string2'");  //stringArray2

  // give the rows in the first group tag names and make sure their expr uses that name
  funcCall->SetArrayOfGroupTagName(0, 0, "int1");
  funcCall->SetArrayOfGroupTagName(0, 1, "int2");
  funcCall->SetArrayOfGroupTagName(0, 2, "int3");
  Expr *nameCheck = new(BASE_SHMINFO) Expr;
  nameCheck->Change("MyArrayFuncCall.intArray1.int1");

  // if the expression's value is correct, then the name lookup worked
  CHECK_EQUAL("1", nameCheck->GetValue(NATURAL_FORMAT));

  // make sure the second element in the group is also named
  nameCheck->Change("MyArrayFuncCall.intArray2.int1");
  CHECK_EQUAL("2", nameCheck->GetValue(NATURAL_FORMAT));


  funcCall->SetArrayOfGroupTagName(0, 0, "newint1");
  nameCheck->Change("MyArrayFuncCall.intArray1.newint1");
  CHECK_EQUAL("1", nameCheck->GetValue(NATURAL_FORMAT));

  // make sure the second element in the group got the new name
  nameCheck->Change("MyArrayFuncCall.intArray2.newint1");
  CHECK_EQUAL("2", nameCheck->GetValue(NATURAL_FORMAT));

}


TEST(FunctionCallAsArg) 
{
  UTL_FunctionCall *funcCall = new(BASE_SHMINFO) UTL_FunctionCall("MyFuncCallUser");

  CHECK(funcCall->PutFuncDescriptor("FunctionCallUser"));


  Expr expr("&MyArithFuncCall");
  expr.GetValue();
  printf("my expr object ref type: %s\n", expr.GetType());
  printf("my expr object ref expr format: %s\n", expr.DisplayCell(ev_ShowExpr));
  printf("my expr object ref expr format: %s\n", expr.DisplayCell(ev_ShowValue));

  CHECK(funcCall->ChangeParamExpr("&MyArithFuncCall", 0));
  funcCall->Execute();

  // The function FunctionCallUser returns the number of args its passed in function
  // call contains... whis is 2 in the case of MyArithFuncCall
  const Expr* retVal = funcCall->GetReturnValueExpr();
  CHECK_EQUAL(2, retVal->GetIntValue());

}


TEST(TestAsciiAndCopyCtor)
{
  UTL_FunctionCall *funcCall = 
    (UTL_FunctionCall *)TR_FindSymbol("MyArithFuncCall", EV_FUNCTION_CALL);
  CHECK(funcCall != NULL);

  funcCall->TurnWrappingOn();

  if (funcCall != NULL) {
    FILE *funcOutput = fopen("MyArithFuncCall.uno", "w");
    CHECK(funcOutput != NULL);
    if (funcOutput != NULL)
      ObjectProcess::StandAloneSaving("MyArithFuncCall.uno", funcCall, true);
  }

  funcCall->Rename("MyArithFuncCallRenamed");
  CHECK_EQUAL("MyArithFuncCallRenamed", funcCall->GetName());

  // make a copy and give it the same name as the original, then its saved file
  // should have no diffs...
  UTL_FunctionCall *fcallCopy = new(BASE_SHMINFO) UTL_FunctionCall(*funcCall);
  fcallCopy->Rename("MyArithFuncCall");
  FILE *funcOutput = fopen("MyArithFuncCallCopy.uno", "w");
  CHECK(funcOutput != NULL);
  if (funcOutput != NULL)
    ObjectProcess::StandAloneSaving("MyArithFuncCallCopy.uno", fcallCopy, true);

  int diffStat = system("diff MyArithFuncCall.uno MyArithFuncCallCopy.uno");
  CHECK_EQUAL(0, diffStat);

  // now rename the copy so I can load in the evo
  fcallCopy->Rename("MyArithFuncCallCopy");

  /*bool loadStatus =*/ UTLoadEvoFile("MyArithFuncCall.uno");
  funcCall = 
    (UTL_FunctionCall *)TR_FindSymbol("MyArithFuncCall", EV_FUNCTION_CALL);
  CHECK(funcCall != NULL);

  if (funcCall != NULL) {
    CHECK_EQUAL("MyArithFunc", funcCall->GetFunctionName());
    CHECK_EQUAL(2, funcCall->GetNumParams());
    CHECK_EQUAL(50, funcCall->GetParam(0)->GetIntValue());
    CHECK(funcCall->WrappingIsOn());
  }
  
  funcCall = 
    (UTL_FunctionCall *)TR_FindSymbol("MyArrayFuncCall", EV_FUNCTION_CALL);
  CHECK(funcCall != NULL);
  if (funcCall != NULL) {
    FILE *funcOutput = fopen("MyArrayFuncCall.uno", "w");
    CHECK(funcOutput != NULL);
    if (funcOutput != NULL)
      ObjectProcess::StandAloneSaving("MyArrayFuncCall.uno", funcCall, true);
  }
  funcCall->Rename("MyArrayFuncCallRenamed");
  CHECK_EQUAL("MyArrayFuncCallRenamed", funcCall->GetName());

  /*loadStatus =*/ UTLoadEvoFile("MyArrayFuncCall.uno");
  funcCall = 
    (UTL_FunctionCall *)TR_FindSymbol("MyArrayFuncCall", EV_FUNCTION_CALL);
  CHECK(funcCall != NULL);

  if (funcCall != NULL) {
    CHECK_EQUAL("MultipleArrayOfGroups2", funcCall->GetFunctionName());
    CHECK_EQUAL(6, funcCall->GetNumParams());
    CHECK_EQUAL(1, funcCall->GetParam(0, 0)->GetIntValue());
    CHECK_EQUAL(2, funcCall->GetParam(1, 0)->GetIntValue());
    CHECK_EQUAL(111, funcCall->GetParam(0, 1)->GetIntValue());
    CHECK_EQUAL(222, funcCall->GetParam(1, 1)->GetIntValue());
    CHECK_EQUAL(11, funcCall->GetParam(0, 2)->GetIntValue());
    CHECK_EQUAL(22, funcCall->GetParam(1, 2)->GetIntValue());
  }
  
}


TEST(FuncInNamespace)
{
  UTL_FunctionCall *funcCall = new(BASE_SHMINFO) UTL_FunctionCall("DianaNSFuncCall");

  CHECK(funcCall->PutFuncDescriptor("Diana_MTS_NS::MyIntAddFunc"));
  CHECK(funcCall->ChangeParamExpr("40", 0));
  CHECK(funcCall->ChangeParamExpr("2", 1));
  funcCall->Execute();
  const Expr* retVal = funcCall->GetReturnValueExpr();
  CHECK_EQUAL(42, retVal->GetIntValue());

  FILE *funcOutput = fopen("DianaNSFuncCall.uno", "w");
  CHECK(funcOutput != NULL);
  if (funcOutput != NULL)
    ObjectProcess::StandAloneSaving("DianaNSFuncCall.uno", funcCall, true);

  funcCall->Rename("DianaNSFuncCallRenamed");

  bool loadStatus = UTLoadEvoFile("DianaNSFuncCall.uno");
  funcCall = 
    (UTL_FunctionCall *)TR_FindSymbol("DianaNSFuncCall", EV_FUNCTION_CALL);
  CHECK(funcCall != NULL);

  if (funcCall != NULL)
    CHECK_EQUAL("Diana_MTS_NS::MyIntAddFunc", funcCall->GetFunctionName());
}


#include <dev/UTLDriverManager.h>
bool MyPreSetup()
{
#if 0
  // Got this code from Mark for faster startup

  UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();
  pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );

  //      these are the only physical drivers we need
  //
  //		dmd_system must be loaded first
  //
  pDM->LoadDriver("dmd_system");
  if (pDM->GetDriver("dmd_system") == NULL) 
        fprintf(stdout, "\n    Driver dmd_system failed to load\n");
  pDM->LoadDriver("global_dmd_digital");
  if (pDM->GetDriver("global_dmd_digital") == NULL)
    fprintf(stdout, "\n    Driver global_dmd_digital failed to load\n");
  pDM->LoadDriver("dpin96_digital");
  if (pDM->GetDriver("dpin96_digital") == NULL)
    fprintf(stdout, "\n    Driver dpin96_digital failed to load\n");

  pDM->Initialize();
#endif

  return true;
}


#include "expr/unit_test/getUNSOFile.h"
bool LoadMyUnso()
{
  const char *sourceFile = getUnso();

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

// I don't need this adapter board, but Shirley thinks loading in a uno
//  will make the object access array get setup
// 4/22/08 -- see notes in 119854 about why this is being done as a post setup
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("AdapterBoard5Sites.uno", MyPreSetup,LoadMyUnso)
//==============================================================================
