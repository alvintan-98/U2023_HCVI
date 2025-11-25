////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  TestTest.cpp
// Created: Tuesday January 29, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/29       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <dlfcn.h>
#include <unistd.h>
#include <iostream>

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <UTL_UTest.h>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <UTL_MidData.h>

using namespace std;

// TESTINT IMPLEMENTATION ******************************************************
TEST(TestGroup)
{
   UTL_UTest* utest = TR_FindTestGroupUTest("UTestWithFuncCall");
   CHECK( utest );

   StringS name( "UTestWithFuncCall" );
   UTL::TestGroup test( name );
   CHECK( test.Valid() );

   CHECK_EQUAL( 1, test.GetNumberOfMasks() );
   Mask mask( "Globals" );
   CHECK_EQUAL( mask, test.GetMask( 0 ));

   CHECK_EQUAL( 2, test.GetNumberOfEntryObjects() );
   UTL::Levels level1( "Entry0" );
   CHECK_EQUAL( level1, test.GetEntryObject( 0 ));
   level1 = UTL::Levels( "Entry1" );
   CHECK_EQUAL( level1, test.GetEntryObject( 1 ));

   CHECK_EQUAL( 1, test.GetNumberOfExitObjects() );
   level1 = UTL::Levels( "Exit0" );
   CHECK_EQUAL( level1, test.GetExitObject( 0 ));

   // 1 more than the real number because the last block is a dummy block.
   int num = utest->GetNumBlocks(); 
   CHECK_EQUAL( num, test.GetNumberOfBlocks() );
   CHECK_EQUAL( num, 6 );
   TMResultM tmm( TM_NOTEST );
   {
      BoolM true1( 1 );
      CHECK_EQUAL( "testBlock1", test.GetBlockTitle( 0 ));
      CHECK_EQUAL( true1, test.GetBlockEnable( 0 ));
      CHECK_EQUAL( tmm, test.GetBlockResult( 0 ));

      CHECK_EQUAL( 1, test.GetNumberOfArguments( 0 ));
      CHECK_EQUAL( "myFuncCall", test.GetArgumentName( 0, 0 ));
      BasicVar vv = test.GetArgument( 0, 0 );
      CHECK( vv.Valid() ); // it's an objectS
      ObjectS obs( "MyArithFuncCall" );
      CHECK( vv == obs );

      CHECK_EQUAL( "testBlock2", test.GetBlockTitle( 1 ));
      CHECK_EQUAL( true1, test.GetBlockEnable( 1 ));
      CHECK_EQUAL( tmm, test.GetBlockResult( 1 ));

      CHECK_EQUAL( 4, test.GetNumberOfArguments( 1 ));
      CHECK_EQUAL( "f1", test.GetArgumentName( 1, 0 ));
      CHECK_EQUAL( "f2", test.GetArgumentName( 1, 1 ));
      CHECK_EQUAL( "int1", test.GetArgumentName( 1, 2 ));
      CHECK_EQUAL( "int2", test.GetArgumentName( 1, 3 ));
      BasicVar ff = test.GetArgument( 1, 0 );
      CHECK( ff.Valid() );
      FloatS f5( 5 );
      CHECK_EQUAL( f5, ff.GetFloatS() );

      CHECK_EQUAL( "aaa", test.GetBlockTitle( 2 ));
      CHECK_EQUAL( true1, test.GetBlockEnable( 2 ));
      CHECK_EQUAL( tmm, test.GetBlockResult( 2 ));
      CHECK_EQUAL( 0, test.GetNumberOfArguments( 2 ));
   }
   Expr* expr = utest->GetResultPtr();
   CHECK( expr );
   expr->Jam( "TM_RESULT:TM_FAIL" );
   tmm = TM_FAIL;
   CHECK_EQUAL( tmm, test.GetTestResult() );

   IntM intm( -1 );
   CHECK_EQUAL( intm, test.GetExitedPorts() );
   CHECK_EQUAL( 2, test.GetNumberOfPorts() );
   expr = utest->GetPortPtr( 0 );
   CHECK( expr );
   Expression ee = test.GetPortExpression( 0 );
   CHECK( ee.Valid() );
   CHECK_EQUAL( expr->GetValue(NATURAL_FORMAT), ee.GetDisplayString() );

   CHECK_EQUAL( 1, test.GetNumberOfPortActions() );
   expr = utest->GetPortActionPtr( 0 );
   CHECK( expr );
   ee = test.GetPortActionExpression( 0 );
   CHECK( ee.Valid() );
   CHECK_EQUAL( expr->GetValue(NATURAL_FORMAT), ee.GetDisplayString() );

   IntM nnnn( UTL_VOID );
   CHECK_EQUAL( nnnn, test.GetPortCounts( 0 ));

   CHECK_EQUAL(TESTGROUP, test.GetTestGroupType());
   CHECK_EQUAL("1e+06",   test.GetMajorIdString());
   CHECK_EQUAL(1000000,   test.GetMajorId());
   test.SetMajorId(5);
   CHECK_EQUAL(5,         test.GetMajorId());

   // can't really execute, no tpa
//    EVO_Flow* flow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
//    flow->Execute__vtl();


   {
       const char * verifyNames[] = {"bob","fred","frank"};
       StringS1D tagNames = test.GetTagNames(3,"myArrayOf");
    
       CHECK_ARRAY_EQUAL(tagNames,verifyNames,3);
   }

   {
       const char * verifyNames[] = {"","",""};
       StringS1D tagNames = test.GetTagNames(4,"myArrayOf");

       CHECK_ARRAY_EQUAL(tagNames,verifyNames,3);
   }

   cout << "-- 2 expected errors --" << endl;
   {
       StringS1D tagNames = test.GetTagNames(4,"badArrayOfName");

       CHECK_EQUAL(UTL_VOID,tagNames);
   }

   {
       StringS1D tagNames = test.GetTagNames(5,"myArrayOf");

       CHECK_EQUAL(UTL_VOID,tagNames);
   }
   cout << "-----------------------" << endl;
}

// *****************************************************************************
TEST(CallConstructors)
{
    const char * name = "UTestWithFuncCall";
    const StringS s1(name);
    UTL::TestGroup o1;
    UTL::TestGroup o2(name);
    UTL::TestGroup o3(s1);
    Object obj(name);
    o1 = o2;
    CHECK_EQUAL(o1,o2);
    o1 = obj;
    CHECK_EQUAL(o1,obj);

    UTL::TestGroup o4(UTL::TestGroup::Find(name));
    UTL::TestGroup o5(UTL::TestGroup::Find(s1));

    CHECK_EQUAL(o4,o2);
    CHECK_EQUAL(o5,o2);

    UTL::TestGroup o6(UTL_VOID);
    CHECK(!o6.Valid());
}

// *****************************************************************************
TEST(Test)
{
   UTL::Test test("UTestWithFuncCall");
   CHECK(test.Valid());

   CHECK_EQUAL(1, test.GetNumberOfMasks());
   Mask mask("Globals");
   CHECK_EQUAL(mask, test.GetMask(0));

   CHECK_EQUAL(2, test.GetNumberOfEntryObjects());
   UTL::Levels level1("Entry0");
   CHECK_EQUAL(level1, test.GetEntryObject(0));
   level1 = UTL::Levels("Entry1");
   CHECK_EQUAL(level1, test.GetEntryObject(1));

   // constructor tests
   const char * name = "UTestWithFuncCall";
   const StringS s1(name);
   UTL::Test o1;
   UTL::Test o2(name);
   UTL::Test o3(s1);
   Object obj(name);
   o1 = o2;
   CHECK_EQUAL(o1,o2);
   o1 = obj;
   CHECK_EQUAL(o1,obj);

   UTL::Test o4(UTL::Test::Find(name));
   UTL::Test o5(UTL::Test::Find(s1));

   CHECK_EQUAL(o4,o2);
   CHECK_EQUAL(o5,o2);

   UTL::Test o6(UTL_VOID);
   CHECK(!o6.Valid());
}

// *****************************************************************************
TEST(GetBlockExecName) //new API for SPR146169
{
  TestGroup test("UTestWithFuncCall");

  StringS blockName = test.GetBlockExecName(0);
  CHECK_EQUAL("FunctionCallUser", (const char*)blockName);
  blockName = test.GetBlockExecName(1);
  CHECK_EQUAL("MyFunc2", (const char*)blockName);
  blockName = test.GetBlockExecName(2);
  CHECK_EQUAL("", (const char*)blockName);
  blockName = test.GetBlockExecName(3);
  CHECK_EQUAL("GetArrayOfIntS1DElem", (const char*)blockName);
  blockName = test.GetBlockExecName(3);
  CHECK_EQUAL("GetArrayOfIntS1DElem", (const char*)blockName);

}

TEST(RegisterLimitStruct)
{
   UTL::TestGroup test("UTestWithFuncCall");
   test.RegisterLimitStruct(0, LimitStruct(10));

   UTL_UTest *utest = TR_FindTestGroupUTest("UTestWithFuncCall"); CHECK(utest);
   const boost::container::flat_set<int> &numbers = utest->GetTestNumbers();
   CHECK_EQUAL(1,  numbers.size());
   CHECK_EQUAL(10, *numbers.begin());
}

TEST(TestGroupCharacterizationResultEnables)
{
    const int test_cc_cnt = 4;
    const char test_cc_names[test_cc_cnt][30] = {"testBlock1.cchar1 here","testBlock1.cchar2","testBlock1.cchar3","testBlock1.cchar4"};
    const bool test_cc_enables[test_cc_cnt] = {false, true, true, false};
    const int test_cc1_cnt = 5;
    const char test_cc1_names[test_cc1_cnt][30] = {"testBlock1.cchar1 here","testBlock1.cchar2", "testBlock1.cchar3", "testBlock1.cchar4","testBlock1.cchar5"};
    const bool test_cc1_enables[test_cc1_cnt] = {false, true, true, false, true};
    const int test_cc2_cnt = 6;
    const char test_cc2_names[test_cc2_cnt][30] = {"testBlock1.cchar1 here","testBlock1.cchar2", "testBlock1.cchar3", "testBlock1.cchar4","testBlock1.cchar5", "testBlock1.cchar6"};
    const bool test_cc2_enables[test_cc2_cnt] = {false, true, true, false, true, false};
    const int test_cc3_cnt = 4;
    const char test_cc3_names[test_cc3_cnt][20] = {"testBlock2.cchar1","testBlock2.cchar2", "testBlock2.cchar4","testBlock2.cchar5"};
    const bool test_cc3_enables[test_cc3_cnt] = {false, true,false, true};
    const int test_cc4_cnt = 5;
    const char test_cc4_names[test_cc4_cnt][20] = {"testBlock2.cchar1","testBlock2.cchar2", "testBlock2.cchar3", "testBlock2.cchar4","testBlock2.cchar5"};
    const bool test_cc4_enables[test_cc4_cnt] = {false, true, true, false, true};

    const char * name = "UTestWithFuncCall";
    UTL::TestGroup tg(UTL::TestGroup::Find(name));
    // UTL::TestGroup tg;
    CHECK(tg.Valid());

    //Use Register to set enables in Block1
    for (int ii=0; ii<test_cc_cnt; ii++) {
	tg.RegisterCharacterizationResult(test_cc_names[ii], test_cc_enables[ii]);
    }

    // Compare enables
    bool result = false;
    for (int ii=0; ii<test_cc_cnt; ii++) {
	result = tg.GetCharacterizationResultEnable(test_cc_names[ii]);
	CHECK_EQUAL(result, test_cc_enables[ii]);
    }  

    // Add enable with Get and set the Enable with Register.
    result = tg.GetCharacterizationResultEnable(test_cc1_names[4]);
    CHECK_EQUAL(result, false);
    tg.RegisterCharacterizationResult(test_cc1_names[4], test_cc1_enables[4]);
    result = tg.GetCharacterizationResultEnable(test_cc1_names[4]);
    CHECK_EQUAL(result, true);

    // Check the list of Names
    StringS1D names = tg.GetCharacterizationResultNames();
    CHECK_EQUAL(test_cc1_cnt, names.GetSize());	
    for (int ii=0; ii<test_cc1_cnt; ii++) {    
	CHECK_EQUAL(test_cc1_names[ii], names[ii]);
    }

    // add enables to Block2
    for (int ii=0; ii<test_cc4_cnt; ii++) {
	tg.RegisterCharacterizationResult(test_cc4_names[ii], test_cc4_enables[ii]);
    }

    // Compare enables
    for (int ii=0; ii<test_cc4_cnt; ii++) {
	result = tg.GetCharacterizationResultEnable(test_cc4_names[ii]);
	CHECK_EQUAL(result, test_cc4_enables[ii]);
    }  

    // delete an enable
    tg.DeleteCharacterizationResult(test_cc4_names[2]);
    for (int ii=0; ii<test_cc3_cnt; ii++) {
	result = tg.GetCharacterizationResultEnable(test_cc3_names[ii]);
	CHECK_EQUAL(result, test_cc3_enables[ii]);
    }  

    // Check the list of Names for 2 blocks.
    names = tg.GetCharacterizationResultNames();
    CHECK_EQUAL(test_cc1_cnt + test_cc3_cnt, names.GetSize());

    for(int ii=0; ii < test_cc1_cnt + test_cc3_cnt; ii++) {
	if (ii <  test_cc1_cnt) {
	    CHECK_EQUAL(names[ii], test_cc1_names[ii]);
	    bool result = tg.GetCharacterizationResultEnable(test_cc1_names[ii]);
	    CHECK_EQUAL( test_cc1_enables[ii], result);
	}
	else {
	    CHECK_EQUAL(names[ii], test_cc3_names[ii - test_cc1_cnt]);
	    bool result = tg.GetCharacterizationResultEnable(test_cc3_names[ii - test_cc1_cnt]);
	    CHECK_EQUAL( test_cc3_enables[ii - test_cc1_cnt], result);
	}
    }

    // Check error for unkown name
    tg.DeleteCharacterizationResult("testBlock1.NoName");
}


TEST (EmptyTestGroup)
{
  TestGroup test("EmptyTG");

  int num = test.GetNumberOfMasks();
  CHECK(num==0);
}


// *****************************************************************************
// This is needed for UTest
#include "expr/unit_test/getUNSOFile.h"
bool LoadUnso() // should be in PreSetup()
{
    bool status = true;
    const char* sourceFile = getUnso();

    if (access(sourceFile, F_OK) == 0) {
        void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
        if (dlOpenPtr1 == NULL) {
            cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
                 << dlerror() << endl;
            status = false;
        }
    }
    else {
        cout << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
        status = false;
    }

    if (status)
        status = UTL_MidData::InstallTableIntoSharedMemory();

    return status;
}

//==============================================================================
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP( "Test.uno", LoadUnso );
