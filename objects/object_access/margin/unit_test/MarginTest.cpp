////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  MarginTest.cpp
// Created: Friday February 01, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/02/01       Initial implementation, rajanee_UTL_118654
//
////////////////////////////////////////////////////////////////////////////////
#include "UNO_Shmoo.h"
#include "unit_test/LtxSutMacros.h"
#include "Unison.h"

using namespace std;

void PRINT_ (const char * message)
{
//    #define MA_OA_DEBUG 1    // Uncomment this line to enable Margin ObjectAccess debug info

    #ifdef MA_OA_DEBUG
        cout << message << endl;
    #endif
}

// TESTINT IMPLEMENTATION ******************************************************

TEST(Margin)
{
    PRINT_ ("Testing Margin::SetIndependentAxis( const Axis& ) ...");
    EVO_Axis *ax = (EVO_Axis *)TR_FindSymbol("sramvmax_axis");
    if (ax == NULL) {
        cout << "Axis object not found" << endl;
    }
    Axis axis( "sramvmax_axis" );
    CHECK( axis.Valid() );

    BaseSymbol *mar = TR_FindSymbol("TheMarginator");
    if (mar== NULL) {
        cout << "Margin object not found" << endl;
    }
    Margin margin("TheMarginator");
    CHECK( margin.Valid() );
    
    PRINT_ ("Testing Margin::SetMarginMode( const MarginModeS&) ...");
    margin.SetMarginMode( MARGIN_SCAN );

    PRINT_ ("Testing Margin::GetMarginMode( ) ...");
    MarginModeS mode = margin.GetMarginMode();
    CHECK ( mode == MARGIN_SCAN );
    // This also works, CHECK_EQUAL ( MARGIN_SCAN, (MARGIN_MODE)mode );

    PRINT_ ("Testing Margin::SetMarginByPin( bool ByPin ) ...");
    margin.SetMarginByPin( false );

    PRINT_ ("Testing Margin::GetMarginByPin( ) ...");
    bool marginByPin = margin.GetMarginByPin();
    CHECK_EQUAL ( false, marginByPin );

    margin.SetMarginByPin( true );
    bool marginByPin2= margin.GetMarginByPin();
    CHECK_EQUAL ( true, marginByPin2);

    PRINT_ ("Testing Margin::GetNumberOfRows() ...");
    int numRows = margin.GetNumberOfRows();
    CHECK_EQUAL (3, numRows);

    PRINT_ ("Testing Margin::SetRowEnable( int Row, bool Enable ) ...");
    margin.SetRowEnable(0, false);

    PRINT_ ("Testing Margin::GetRowEnable( int Row ) const ...");
    bool enable = margin.GetRowEnable(0);
    CHECK_EQUAL ( false, enable );

    margin.SetRowEnable(0, true);
    bool enable2 = margin.GetRowEnable(0);
    CHECK_EQUAL ( true, enable2 );

    PRINT_ ("Testing Margin::SetAxis( int Row, const Axis& ) const ...");
    margin.SetAxis(0, axis);

    PRINT_ ("Testing Margin::GetAxis( int Row ) const ...");
    Axis axis0 = margin.GetAxis(0);
    CHECK ( axis0.Valid() );
    CHECK_EQUAL( "sramvmax_axis", axis0.GetName().GetText() );
    
    PRINT_ ("Testing Margin::Execute( ) ...");
    margin.SetMarginByPin( false );
    // Will generate advisory message since the unittest isn't within a valid test context
    BoolM exe = margin.Execute();
    CHECK_EQUAL( "0, 0", exe.GetText() );

    PRINT_ ("Testing Margin::Find( const char* ) ...");
    Margin margin2 = Margin::Find("TheMarginator");
    // This is also fine. Margin margin2 = margin.Find("TheMarginator");
    CHECK ( margin2.Valid() );

    // New behavior of SetAxis allowing addition
    Margin margin3 = Margin::Create("Margin3");
    margin3.SetAxis(0, axis);
    Axis axis2 = margin3.GetAxis(0);
    CHECK_EQUAL(true,            axis2.Valid());
    CHECK_EQUAL("sramvmax_axis", axis2.GetName().GetText());
}

//-----------------------------------------------------------------------------
TEST(Translated)
{
  Margin margin("TheMarginator");
  Shmoo  shmoo1 = margin.GetShmoo(0); CHECK(shmoo1.Valid());
  Shmoo  shmoo2 = margin.GetShmoo(1); CHECK(shmoo2.Valid());
  Shmoo  shmoo3 = margin.GetShmoo(2); CHECK(shmoo3.Valid());
  CHECK_EQUAL("TheMarginator_Shmoo1", shmoo1.GetName());
  CHECK_EQUAL("TheMarginator_Shmoo2", shmoo2.GetName());
  CHECK_EQUAL("TheMarginator_Shmoo3", shmoo3.GetName());
}

//-----------------------------------------------------------------------------
TEST(NewAPIs)
{
  Margin margin = Margin::Create("NewMargin"); CHECK(margin.Valid());

  Shmoo shmoo1("Voh_vrs_zt5"); CHECK(shmoo1.Valid());
  Shmoo shmoo2("Voh_vrs_st5"); CHECK(shmoo2.Valid());
  Shmoo shmoo3("freq_test");   CHECK(shmoo3.Valid());

  // add shmoo
  margin.SetShmoo(0, shmoo1);
  margin.SetShmoo(1, shmoo2);
  CHECK_EQUAL(2,             margin.GetNumberOfRows());
  CHECK_EQUAL("Voh_vrs_zt5", margin.GetShmoo(0).GetName());
  CHECK_EQUAL("Voh_vrs_st5", margin.GetShmoo(1).GetName());

  // set shmoo
  margin.SetShmoo(0, shmoo3);
  CHECK_EQUAL("freq_test",   margin.GetShmoo(0).GetName());

  // change enable expr
  margin.SetRowEnableExpression(1, "FALSE");
  Expression expr1 = margin.GetRowEnableExpression(0); CHECK(expr1.Valid());
  Expression expr2 = margin.GetRowEnableExpression(1); CHECK(expr2.Valid());
  CHECK_EQUAL(true,  expr1.GetBoolValue());
  CHECK_EQUAL(false, expr2.GetBoolValue());

  CHECK_EQUAL(SHMOO_CALLBACK,  margin.GetExecType());
  CHECK_EQUAL(SHMOO_CALLBACK,  shmoo2.GetExecType());
  margin.SetExecType(SHMOO_TESTGROUP); // change all rows
  CHECK_EQUAL(SHMOO_TESTGROUP, margin.GetExecType());
  CHECK_EQUAL(SHMOO_TESTGROUP, shmoo2.GetExecType());

  CHECK_EQUAL(0,               margin.GetTestGroup().Length());

  CHECK_EQUAL(MARGIN_SCAN,     margin.GetMarginMode()); // default
  CHECK_EQUAL("SCAN",          (const char *)margin.GetAlgorithm());
  margin.SetAlgorithm("LINEAR_SEARCH"); // change all rows
  CHECK_EQUAL("LINEAR_SEARCH", (const char *)margin.GetAlgorithm());
  CHECK_EQUAL("LINEAR_SEARCH", (const char *)shmoo2.GetAlgorithm());

  CHECK_EQUAL("ASCII_STDOUT",  (const char *)margin.GetFormatter()); // default
  margin.SetFormatter("ASCII_FILE"); // change all rows
  CHECK_EQUAL("ASCII_FILE",    (const char *)margin.GetFormatter());
  CHECK_EQUAL("ASCII_FILE",    (const char *)shmoo2.GetFormatter());

  CHECK_EQUAL(0,              margin.GetComment().Length());
  margin.SetComment("New Comment");
  CHECK_EQUAL("New Comment",  margin.GetComment());

  // legacy APIs
  CHECK_EQUAL(MARGIN_LINEAR_SEARCH,    margin.GetMarginMode());
  margin.SetMarginMode(MARGIN_BINARY_SEARCH); // change all rows
  CHECK_EQUAL(MARGIN_BINARY_SEARCH,    margin.GetMarginMode());
  CHECK_EQUAL("SERIAL_BINARY_SEARCH",  shmoo2.GetAlgorithm());
  margin.SetMarginMode(MARGIN_LINEAR_SEARCH);
  CHECK_EQUAL(MARGIN_LINEAR_SEARCH,    margin.GetMarginMode());
  margin.SetMarginMode(MARGIN_BINLIN_SEARCH);
  CHECK_EQUAL(MARGIN_BINLIN_SEARCH,    margin.GetMarginMode());
  margin.SetMarginMode(MARGIN_LINLIN_SEARCH);
  CHECK_EQUAL(MARGIN_LINLIN_SEARCH,    margin.GetMarginMode());

  margin.SetAlgorithm("MyAlgorithm");
  CHECK_EQUAL(MARGIN_CUSTOM_ALGORITHM, margin.GetMarginMode());

  CHECK_EQUAL(false, margin.GetMarginByPin());
  margin.SetMarginByPin(true); // change all rows
  CHECK_EQUAL(true, margin.GetMarginByPin());

  // check the bypin flag is set for all rows
  BaseSymbol *shmoo = TR_FindSymbol(margin.GetShmoo(0).GetName(), EV_SHMOO); CHECK(shmoo);
  CHECK_EQUAL(true, static_cast<UNO_Shmoo *>(shmoo)->GetByPin());
  shmoo = TR_FindSymbol(margin.GetShmoo(1).GetName(), EV_SHMOO); CHECK(shmoo);
  CHECK_EQUAL(true, static_cast<UNO_Shmoo *>(shmoo)->GetByPin());

  margin.SetTestGroup("MyTestGroup"); // negative
}

//-----------------------------------------------------------------------------
TEST(Constructors)
{
  const char   *name = "TheMarginator";
  const StringS mname(name);

  Margin o1;
  Margin o2(name);
  Margin o3(mname);
  Object obj(name);
  o1 = o2;

  CHECK(o1.Valid());
  CHECK(o2.Valid());
  CHECK(o3.Valid());

  CHECK_EQUAL(o1, o2);
  o1 = obj;
  CHECK_EQUAL(o1, obj);

  Margin o4(Margin::Find(name));
  Margin o5(Margin::Find(mname));

  CHECK_EQUAL(o4, o2);
  CHECK_EQUAL(o5, o2);

  Margin o6(UTL_VOID);
  CHECK(!o6.Valid());

  Margin o7 = Margin::Create("NewMargin1");
  CHECK(o7.Valid());
  Margin o8(Margin::Create(StringS("NewMargin2")));
  CHECK(o8.Valid());

  Margin o9(o1);
  CHECK(o9.Valid());
  CHECK_EQUAL(o9, o1);
}

//-----------------------------------------------------------------------------
TEST(Negative)
{
  Object obj;
  Margin margin, margin1;

  Margin s1(obj); // pass in object is local
  margin = obj;   // pass in object is local

  // object not found & no object
  CHECK_EQUAL(MARGIN_NO_ALGORITHM, margin.GetMarginMode());
  CHECK_EQUAL(false,               margin.GetRowEnable(0));
  CHECK_EQUAL(UTL_VOID,            margin.GetAxis(0));
  CHECK_EQUAL(UTL_VOID,            margin.GetShmoo(0));
  CHECK_EQUAL(UTL_VOID,            margin.GetRowEnableExpression(0));
  CHECK_EQUAL(UTL_VOID,            margin.GetExecType());
  CHECK_EQUAL(UTL_VOID,            margin.GetTestGroup());
  CHECK_EQUAL(UTL_VOID,            margin.GetAlgorithm());
  CHECK_EQUAL(UTL_VOID,            margin.GetFormatter());
  CHECK_EQUAL(UTL_VOID,            margin.GetComment());
  margin.SetMarginMode(MARGIN_SCAN);
  margin.SetMarginByPin(true);
  margin.SetRowEnable(0, false);
  margin.SetAxis(0, UTL_VOID);
  margin.SetShmoo(0, UTL_VOID);
  margin.SetRowEnableExpression(0, UTL_VOID);
  margin.SetExecType(SHMOO_TESTGROUP);
  margin.SetTestGroup("name");
  margin.SetAlgorithm("algorithm");
  margin.SetFormatter("formatter");

  // invalid parameter errors
  margin = Margin::Find("NewMargin"); CHECK(margin.Valid());
  margin.SetMarginMode(UTL_VOID);                           // invalid Mode
  CHECK_EQUAL(false, margin.GetRowEnable(5));               // invalid Row
  margin.SetRowEnable(6, false);                            // invalid Row
  CHECK_EQUAL(UTL_VOID, margin.GetAxis(7));                 // invalid Row
  margin.SetAxis(8, UTL_VOID);                              // invalid Row
  margin.SetAxis(0, UTL_VOID);                              // no Axis object
  CHECK_EQUAL(UTL_VOID, margin.GetShmoo(9));                // invalid Row
  margin.SetShmoo(10, UTL_VOID);                            // invalid Row
  margin.SetShmoo(0, UTL_VOID);                             // no Shmoo object
  CHECK_EQUAL(UTL_VOID, margin.GetRowEnableExpression(11)); // invalid Row
  margin.SetRowEnableExpression(12, UTL_VOID);              // invalid Row
  margin.SetRowEnableExpression(0, UTL_VOID);               // no Expression
  margin.SetExecType(UTL_VOID);                             // invalid Mode

  // to prevent valgrind memory leakage
  margin = Margin::Find("TheMarginator"); CHECK(margin.Valid());
  TR_FindSymbol(margin.GetShmoo(0).GetName(), EV_SHMOO)->Destruct();
  TR_FindSymbol(margin.GetShmoo(0).GetName(), EV_SHMOO)->Destruct();
  TR_FindSymbol(margin.GetShmoo(0).GetName(), EV_SHMOO)->Destruct();
}

// ***************************************************************************** 
LOAD_OBJECTS_RUN_ALL("PatternSetup.uno")
