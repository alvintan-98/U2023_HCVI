////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  ExpressionTest.cpp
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
#include <cxxabi.h>
#include <sys/time.h>

// IMPORT -- ENVISION LIBRARIES ************************************************


// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <utl_Expression.h>
#include <utl_PinML.h>

using namespace std;

// TESTINT IMPLEMENTATION ******************************************************

TEST(Expression)
{
    {
        const char* expr_str8V = "3V+5V";
        Expression ee( expr_str8V );
        CHECK_EQUAL(UTL_VOID, ee.GetName());
        CHECK_EQUAL( expr_str8V, (const char*)ee.GetInputString() );
        CHECK_EQUAL( "V",        (const char*)ee.GetUnits() );
        CHECK_EQUAL( "8V",       (const char*)ee.GetDisplayString() );
        CHECK_EQUAL( "8V",       (const char*)ee.GetDisplayString( SITE_1 ));
        CHECK_EQUAL( SV_FLOAT,   ee.GetType() );
        ExprAttributeInfo ee_att_expected = { false, false, false, false, false, false,
            false, false};
        ExprAttributeInfo ee_att = ee.GetAttributes();
        CHECK_EQUAL( ee_att_expected.IsJammed, ee_att.IsJammed );
        CHECK_EQUAL( ee_att_expected.IsVolatile, ee_att.IsVolatile );
        CHECK_EQUAL( ee_att_expected.HasBadString, ee_att.HasBadString );
        CHECK_EQUAL( ee_att_expected.IsRTV, ee_att.IsRTV );
        CHECK_EQUAL( ee_att_expected.IsOutput, ee_att.IsOutput );
        CHECK_EQUAL( ee_att_expected.IsSystemDefined, ee_att.IsSystemDefined );
        CHECK_EQUAL( ee_att_expected.IsMultiValued, ee_att.IsMultiValued );
        CHECK_EQUAL( ee_att_expected.HasFixedType, ee_att.HasFixedType );

        const char* expr_str4s = "1s+3s";
        Expression aa = expr_str4s;
        CHECK_EQUAL( expr_str4s, (const char*)aa.GetInputString() );
        CHECK_EQUAL( "s",        (const char*)aa.GetUnits() );
        CHECK_EQUAL( "4s",       (const char*)aa.GetDisplayString() );
        CHECK_EQUAL( "4s",       (const char*)aa.GetDisplayString( SITE_1 ));
        CHECK_EQUAL( SV_FLOAT,   aa.GetType() );

        const char* expr_strstr = "'this is a string'";
        Expression str( expr_strstr );
        CHECK_EQUAL( expr_strstr,        (const char*)str.GetInputString() );
        CHECK_EQUAL( "",                 (const char*)str.GetUnits() );
        CHECK_EQUAL( "this is a string", (const char*)str.GetDisplayString() );
        CHECK_EQUAL( "this is a string", (const char*)str.GetDisplayString( SITE_1 ));
        CHECK_EQUAL( SV_STRING,          str.GetType() );
    }

    Expression AD_bus( "AD_bus" );
    CHECK_EQUAL("AD_bus", AD_bus.GetName());
    CHECK_EQUAL(1, AD_bus.GetNumberOfAncestors());
    CHECK_EQUAL(1, AD_bus.GetNumberOfDescendants());
    CHECK_EQUAL(Expression("AD_bus.Value"), AD_bus.GetAncestor(0));
    CHECK_EQUAL(Expression("All_bids.Value"), AD_bus.GetDescendant(0));
    CHECK_EQUAL( SV_PIN, AD_bus.GetType() );
    Expression BB( "All_bids +AD_bus" );
    CHECK_EQUAL( SV_PIN, BB.GetType() );

    Expression cc;
    CHECK_EQUAL( UTL_VOID, cc );
    cc = BB;
    CHECK_EQUAL( BB, cc );
    ExprAttributeInfo cc_att_expected = { false, false, false, false, false, false,
        false, false};
    ExprAttributeInfo cc_att = cc.GetAttributes();
    CHECK_EQUAL( cc_att_expected.IsJammed, cc_att.IsJammed );
    CHECK_EQUAL( cc_att_expected.IsVolatile, cc_att.IsVolatile );
    CHECK_EQUAL( cc_att_expected.HasBadString, cc_att.HasBadString );
    CHECK_EQUAL( cc_att_expected.IsRTV, cc_att.IsRTV );
    CHECK_EQUAL( cc_att_expected.IsOutput, cc_att.IsOutput );
    CHECK_EQUAL( cc_att_expected.IsSystemDefined, cc_att.IsSystemDefined );
    CHECK_EQUAL( cc_att_expected.IsMultiValued, cc_att.IsMultiValued );
    CHECK_EQUAL( cc_att_expected.HasFixedType, cc_att.HasFixedType );

    Expression aa = Expression::Find( StringS("AD_bus") );
    CHECK_EQUAL("AD_bus", aa.GetName());
    CHECK_EQUAL( "AD_bus: PinML[16] = AD15..AD0", aa.GetValue().GetText() );

    aa = Expression::Find( "AD_bus" );
    CHECK_EQUAL( "AD_bus: PinML[16] = AD15..AD0", aa.GetValue().GetText() );

    Expression bb = Expression::Find( "Abus" );
    CHECK( UTL_VOID == bb );
    CHECK_EQUAL( "UTL_VOID", bb.GetValue().GetText() );

    bb = StringS("3V+5V");
    CHECK( bb.GetFloatValue() == 8 );
    CHECK_EQUAL( "V", (const char*)bb.GetUnits() );
    CHECK_EQUAL( "8V", bb.GetValue().GetText() );

    aa = "All_outs";
    CHECK_EQUAL( "All_outs: PinML[12] = QS1..RD", (const char*)aa.GetValue().GetText() );

    AD_bus = aa;

    aa = Expression();

    aa.SetValue( "AD_odd" );
    CHECK_EQUAL( "AD_odd: PinML[8] = AD15,AD13,AD11,AD9,AD7,AD5,AD3,AD1", (const char*)aa.GetValue().GetText() );

    aa.SetValue( "QS" );
    CHECK_EQUAL( "QS: PinML[2] = QS1,QS0", (const char*)aa.GetValue().GetText() );

    aa.SetValue( "-12" );
    CHECK_EQUAL( "-12", (const char*)aa.GetValue().GetText() );
    CHECK_EQUAL( SV_FLOAT, aa.GetType() );

    aa.SetValue( "int(12)" );
    CHECK_EQUAL( "12", (const char*)aa.GetValue().GetText() );
    CHECK_EQUAL( SV_INT, aa.GetType() );
    aa.SetValue( "-12" );
    CHECK_EQUAL( "-12", (const char*)aa.GetValue().GetText() );
    CHECK_EQUAL( SV_FLOAT, aa.GetType() );

    Expression bool1 = StringS("bool(1)");
    CHECK_EQUAL( "1, 1, 1, 1, 1", (const char*)bool1.GetBoolValue().GetText() );
    CHECK_EQUAL( SV_BOOL, bool1.GetType() );

    Expression exprVoid(UTL_VOID);
    CHECK(!exprVoid.Valid());
}

TEST(Bool)
{
    Expression bool1 = "bool(1)";
    CHECK_EQUAL( "1, 1, 1, 1, 1", (const char*)bool1.GetBoolValue().GetText() );
    CHECK_EQUAL( SV_BOOL, bool1.GetType() );
    CHECK(!bool1.GetAttributes().IsMultiValued);
    CHECK_EQUAL(UTL_VOID, bool1.GetName());

    BoolS bs( false );
    bool1.SetValue( "bool(0)" );
    CHECK_EQUAL( "0, 0, 0, 0, 0", (const char*)bool1.GetBoolValue().GetText() );
    CHECK_EQUAL( "bool(0)", (const char*)bool1.GetInputString() );
    CHECK_EQUAL( bs.GetText(), bool1.GetValue().GetText() );
    CHECK(!bool1.GetAttributes().IsMultiValued);

    bs = true;
    bool1.SetValue( "bool(1)" );
    CHECK_EQUAL( "1, 1, 1, 1, 1", (const char*)bool1.GetBoolValue().GetText() );
    CHECK_EQUAL( "bool(1)", (const char*)bool1.GetInputString() );
    CHECK_EQUAL( bs.GetText(), bool1.GetValue().GetText() );
    CHECK(!bool1.GetAttributes().IsMultiValued);

    BoolM bm;
    string str( "Site(" );
    int ii = 1;
    for ( SiteIter it = ActiveSites.Begin(); !it.End(); ++it, ++ii )
    {
        if ( ii != 1 )
            str += ",";

        if ( *it % 2 )
        {
            bm[*it] = BoolS( true );
            str += "bool(1)";
        }
        else
        {
            bm[*it] = BoolS( false );
            str += "bool(0)";
        }
    }
    str += ")";
    bool1.SetValue( str.c_str() );
    CHECK_EQUAL( (const char*)bm.GetText(), (const char*)bool1.GetBoolValue().GetText() );
    CHECK_EQUAL( str.c_str(), (const char*)bool1.GetInputString() );
    CHECK(bool1.GetAttributes().IsMultiValued);

    bool1.SetValue( "Site( bool(0),bool(1),bool(0),bool(1),bool(1))" );
    CHECK_EQUAL( "0, 1, 0, 1, 1", (const char*)bool1.GetBoolValue().GetText() );
    CHECK_EQUAL( "Site( bool(0),bool(1),bool(0),bool(1),bool(1))", (const char*)bool1.GetInputString() );
    CHECK(bool1.GetAttributes().IsMultiValued);

    Expression bb;
    CHECK_EQUAL( UTL_VOID, bb );
    bb.SetValue( "bool(0)" );
    CHECK(!bb.GetAttributes().IsMultiValued);
    CHECK_EQUAL( "0, 0, 0, 0, 0", (const char*)bb.GetBoolValue().GetText() );
    CHECK_EQUAL( "bool(0)", (const char*)bb.GetInputString() );
    bb.SetValue( str.c_str() );
    CHECK_EQUAL( bm.GetText(), bb.GetBoolValue().GetText() );
    CHECK_EQUAL( str.c_str(), (const char*)bb.GetInputString() );
    CHECK(bb.GetAttributes().IsMultiValued);
}

TEST(Int)
{
    Expression int1 = "int(14)";
    CHECK(!int1.GetAttributes().IsMultiValued);
    CHECK_EQUAL( "14, 14, 14, 14, 14", (const char*)int1.GetIntValue().GetText() );
    CHECK_EQUAL( SV_INT, int1.GetType() );
    CHECK_EQUAL( "int(14)", (const char*)int1.GetInputString() );

    string str( "Site(" );
    int zz = 1;
    IntS ints;
    IntM intm;
    for ( SiteIter it = ActiveSites.Begin(); !it.End(); ++it, ++zz )
    {
        ints = *it+3;
        intm[*it] = ints;

        if ( zz != 1 ) str += ",";
        str += (const char*)ints.GetText();
    }
    str += ")";
    int1.SetValue( str.c_str() );
    CHECK(int1.GetAttributes().IsMultiValued);
    CHECK_EQUAL( intm.GetText(), int1.GetFloatValue().GetText() );
    CHECK_EQUAL( str.c_str(), (const char*)int1.GetInputString() );

    Expression intA( "IntArray(3,4)" );
    CHECK_EQUAL( "S1D[2] = 3,4", (const char*)intA.GetValue().GetText() );
    CHECK(!intA.GetAttributes().IsMultiValued);
    BasicVar bv1 = intA.GetValue();
    CHECK_EQUAL(SV_INT,bv1.GetType());
    CHECK_EQUAL(SV_ARRAY_S1D,bv1.GetConfig());

    IntM1D mm( 4, intm );
    intA.SetValue( "Site(SimpleIntArray(4,4),SimpleIntArray(4,5),SimpleIntArray(4,6),SimpleIntArray(4,7),SimpleIntArray(4,8))" );
    CHECK_EQUAL( mm.GetText(), intA.GetValue().GetText() );
    CHECK(intA.GetAttributes().IsMultiValued);

    str = "Site(";
    zz = 1;
    for ( SiteIter it = ActiveSites.Begin(); !it.End(); ++it, ++zz )
    {
        if ( zz != 1 ) str += ",";
        str += "IntArray(";
        for ( int jj = 0; jj < 4; jj++ )
        {
            ints = *it+jj;
            mm[*it][jj] = ints;
            if ( jj != 0 ) str += ",";
            str += (const char*)ints.GetText();
        }
        str += ")";
    }
    str += ")";
    intA.SetValue( str.c_str() );
    CHECK(intA.GetAttributes().IsMultiValued);
    CHECK_EQUAL( mm.GetText(), intA.GetValue().GetText() );
}

TEST(Float)
{
    Expression f1 = "14";
    CHECK(!f1.GetAttributes().IsMultiValued);
    CHECK_EQUAL( "14, 14, 14, 14, 14", (const char*)f1.GetFloatValue().GetText() );
    CHECK_EQUAL( SV_FLOAT, f1.GetType() );
    CHECK_EQUAL( "14", (const char*)f1.GetInputString() );

    string str( "Site(" );
    int zz = 1;
    FloatS fs;
    FloatM fm;
    for ( SiteIter it = ActiveSites.Begin(); !it.End(); ++it, ++zz )
    {
        fs = +*it+3.5;
        fm[*it] = fs;

        if ( zz != 1 )
            str += ",";
        str += (const char*)fs.GetText();
    }
    str += ")";
    f1.SetValue( str.c_str() );
    CHECK(f1.GetAttributes().IsMultiValued);
    CHECK_EQUAL( fm.GetText(), f1.GetFloatValue().GetText() );
    CHECK_EQUAL( str.c_str(), (const char*)f1.GetInputString() );

    Expression floatA( "Array(3.2,4.2)" );
    CHECK(!floatA.GetAttributes().IsMultiValued);
    CHECK_EQUAL( "S1D[2] = 3.2,4.2", (const char*)floatA.GetValue().GetText() );

    FloatS1D ii(4,6);
    floatA.SetValue( "Array(6,6,6,6)" );
    CHECK(!floatA.GetAttributes().IsMultiValued);
    CHECK_EQUAL( ii.GetText(), floatA.GetValue().GetText() );

    FloatM1D mm( 4, fm );
    floatA.SetValue( "Site(SimpleArray(4,4.5),SimpleArray(4,5.5),SimpleArray(4,6.5),SimpleArray(4,7.5),SimpleArray(4,8.5))" );
    CHECK(floatA.GetAttributes().IsMultiValued);
    CHECK_EQUAL( mm.GetText(), floatA.GetValue().GetText() );

    zz = 1;
    str = "Site(";
    for ( SiteIter it = ActiveSites.Begin(); !it.End(); ++it, ++zz )
    {
        if ( zz != 1 ) str += ",";
        str += "Array(";
        for ( int jj = 0; jj < 4; jj++ )
        {
            fs = *it+jj+.1;
            mm[*it][jj] = fs;
            if ( jj != 0 ) str += ",";
            str += (const char*)fs.GetText();
        }
        str += ")";
    }
    str += ")";
    floatA.SetValue( str.c_str() );
    CHECK(floatA.GetAttributes().IsMultiValued);
    CHECK_EQUAL( mm.GetText(), floatA.GetValue().GetText() );
}

//------------------------------------------------------------------------------
TEST(Pin)
{
    Expression pin;
    pin.SetValue("All_outs");
    PinML ml = pin.GetValue().GetPinML();
    CHECK_EQUAL( "All_outs: PinML[12] = QS1..RD", (const char*)pin.GetValue().GetText() );

    PinML mm = "QS1";
    pin.SetValue( "QS1" );
    CHECK_EQUAL( mm.GetText(), pin.GetValue().GetText() );
}

//------------------------------------------------------------------------------
TEST(String)
{
    Expression str = "'This is a string'";
    StringS ss = str.GetValue().GetStringS();
    CHECK_EQUAL( "This is a string", ss.GetText() );

    str.SetValue( "Site('string site 1','site 2', 'site3 string', 'site4444', 'site 5555' )" );
    StringM mm = str.GetValue().GetStringM();
    CHECK_EQUAL( "string site 1, site 2, site3 string, site4444, site 5555",
                 mm.GetText() );
}

//------------------------------------------------------------------------------
TEST(UnsignedInt)
{
    Expression uint( "int(14)" );

    uint.SetValue( "Site(int(4),int(5),int(6),int(7),int(8))" );
    CHECK_EQUAL( "4, 5, 6, 7, 8", (const char*)uint.GetIntValue().GetText() );
}

//------------------------------------------------------------------------------
#include <UTL_MidData.h>
enum COLOR
{
    RED, GREEN, BLUE
};

TEST(Enum)
{
    CHECK(UTL_MidData::InstallTableIntoSharedMemory());

    // TesterType isn't in the MidTable where all user enum are
    // so the BasicVar returned will be UTL_VOID
    Expression enum1( "GenEnum:Jump" );
    CHECK_EQUAL(0, enum1.GetNumberOfAncestors());
    CHECK_EQUAL(0, enum1.GetNumberOfDescendants());
    CHECK_EQUAL( "UTL_VOID", enum1.GetValue().GetText() );

    enum1.SetValue( "GenEnum:AllOnes" );
    CHECK_EQUAL( "UTL_VOID", enum1.GetValue().GetText() );

    Expression enum2( "COLOR:GREEN" );
    CHECK_EQUAL( "COLOR::GREEN", enum2.GetValue().GetText() );

    EnumS<COLOR> enums_color = RED;
    enum2.SetValue( "COLOR:RED" );
    CHECK_EQUAL( "COLOR::RED", enum2.GetValue().GetText() );
    CHECK_EQUAL( enums_color.GetText(), enum2.GetValue().GetText() );
}

//------------------------------------------------------------------------------
TEST(Error)
{
    cout << "-- 1 expected error --" << endl;
    Expression expr = CreateExpression( "abc" );
    expr.SetValue( "accc" );
    cout << "----------------------" << endl;
}

//------------------------------------------------------------------------------
TEST(Find)
{
    Expression aa = Expression::Find( "BID.Vil.Min" );
    CHECK_EQUAL(true, aa.Valid());
    CHECK_EQUAL("BID.Vil.Min", aa.GetName());
    CHECK_EQUAL(0, aa.GetNumberOfAncestors());
    CHECK_EQUAL(1, aa.GetNumberOfDescendants());

    CHECK_EQUAL( "-1V", aa.GetValue().GetText() );

    CHECK_EQUAL("BID.Vil.Min", aa.GetName());

    cout << "-- 1 expected error --" << endl;
    aa.SetValue( "-2V" );
    cout << "----------------------" << endl;
    Expr* ee = BaseSymbol::ExprLookup( "BID.Vil.Min" );
    CHECK_EQUAL( "-1V", aa.GetValue().GetText() );

    cout << "-- 1 expected error --" << endl;
    Expression exp("Unison.var1");
    cout << "----------------------" << endl;
    exp = Expression::Find("Unison.var1");
    CHECK_EQUAL(UTL_VOID, exp);
    CHECK_EQUAL(false, exp.Valid());
    exp = Expression::Create("var1");
    CHECK_EQUAL(true, exp.Valid());
}

TEST(MakeExpr)
{
    EV_TestProg *prog = EV_GetTestProgPtr(0);
    Expr *expr = prog->CreateGlobalExpr(BASE_SHMINFO, "Fred");
    expr->Change("5V");

    Expr expr2("evTP.Fred");
    CHECK_EQUAL("5V", expr2.GetValue(NATURAL_FORMAT));
}

TEST(Create)
{
    {
        Expression expr = Expression::Create();
        CHECK(!expr.Valid()); // No value so no Expr made
        Object obj = expr, obj2, obj3;
        obj2 = expr;
        obj3 = obj;
        CHECK_EQUAL(UTL_VOID,obj);
        CHECK_EQUAL(UTL_VOID,obj2);
        CHECK_EQUAL(UTL_VOID,obj3);
        expr = obj;
        Expression expr2(obj);
        CHECK_EQUAL(UTL_VOID,expr);
        CHECK_EQUAL(UTL_VOID,expr2);
    }
    {
        Expression expr = Expression::Create(StringS("MyCreate"));
        CHECK(expr.Valid());
        Object obj = expr, obj2, obj3;
        obj2 = expr;
        obj3 = obj;
        CHECK_EQUAL(expr,obj);
        CHECK_EQUAL(expr,obj2);
        CHECK_EQUAL(expr,obj3);
        expr = obj;
        Expression expr2(obj);
        CHECK_EQUAL(Expression("MyCreate"),expr);
        CHECK_EQUAL(Expression("MyCreate"),expr2);
    }
    {
        Expression expr = Expression::Create("MyCreate2");
        CHECK_EQUAL("Unison.MyCreate2", expr.GetName());
        CHECK(expr.Valid());
        Object obj = expr, obj2, obj3;
        obj2 = expr;
        obj3 = obj;
        CHECK_EQUAL(expr,obj);
        CHECK_EQUAL(expr,obj2);
        CHECK_EQUAL(expr,obj3);
        expr = obj;
        Expression expr2(obj);
        CHECK_EQUAL(Expression("MyCreate2"),expr);
        CHECK_EQUAL(Expression("MyCreate2"),expr2);
    }
    {
        Expression expr = CreateExpression();
        CHECK(!expr.Valid()); // No value so no Expr made
        Object obj = expr, obj2, obj3;
        obj2 = expr;
        obj3 = obj;
        CHECK_EQUAL(UTL_VOID,obj);
        CHECK_EQUAL(UTL_VOID,obj2);
        CHECK_EQUAL(UTL_VOID,obj3);
        expr = obj;
        Expression expr2(obj);
        CHECK_EQUAL(UTL_VOID,expr);
        CHECK_EQUAL(UTL_VOID,expr2);
    }
    {
        Expression expr = CreateExpression(StringS("MyCreateExpression"));
        CHECK_EQUAL("Unison.MyCreateExpression", expr.GetName());
        CHECK(expr.Valid());
        Object obj = expr, obj2, obj3;
        obj2 = expr;
        obj3 = obj;
        CHECK_EQUAL(expr,obj);
        CHECK_EQUAL(expr,obj2);
        CHECK_EQUAL(expr,obj3);
        expr = obj;
        Expression expr2(obj);
        CHECK_EQUAL(Expression("MyCreateExpression"),expr);
        CHECK_EQUAL(Expression("MyCreateExpression"),expr2);
    }
    {
        Expression expr = CreateExpression("MyCreateExpression2");
        CHECK_EQUAL("Unison.MyCreateExpression2", expr.GetName());
        CHECK(expr.Valid());
        Object obj = expr, obj2, obj3;
        obj2 = expr;
        obj3 = obj;
        CHECK_EQUAL(expr,obj);
        CHECK_EQUAL(expr,obj2);
        CHECK_EQUAL(expr,obj3);
        expr = obj;
        Expression expr2(obj);
        CHECK_EQUAL(Expression("MyCreateExpression2"),expr);
        CHECK_EQUAL(Expression("MyCreateExpression2"),expr2);
    }
    {
        Expression expr = CreateExpression("MyCreateExpression");
        CHECK(expr.Valid());
        CHECK_EQUAL(Expression("Unison.MyCreateExpression"),expr);
    }

}

TEST(ModifyExpr)
{
    Expression exprAccess = Expression::Find("evTP.Fred");
    Expression expr( "evTP.Fred" );

    CHECK_EQUAL("5V", exprAccess.GetDisplayString());

    cout << "-- 2 expected errors --" << endl;
    exprAccess.SetValue("10V");

    CHECK_EQUAL("5V", exprAccess.GetDisplayString());
    CHECK_EQUAL("5V", expr.GetDisplayString());

    expr.SetValue("5V + 4V");
    cout << "-----------------------" << endl;

    CHECK_EQUAL("5V", expr.GetDisplayString());
    CHECK_EQUAL("5V", exprAccess.GetDisplayString());

    Expression exprCreate( "3V+5V" );
    exprCreate.SetValue("15V - 3V");
    CHECK_EQUAL("12V",exprCreate.GetDisplayString());
}


double ev_GetTime ()
{
    struct timeval value;
    double Ret = 0.0;
    if ( gettimeofday(&value, NULL) == 0 )
    {
        Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return Ret;
}

TEST(myExpr)
{
    Expression expr1("1V");
    CHECK_EQUAL("1V", expr1.GetDisplayString());
    {

        Expression expr2("2V");
        CHECK_EQUAL("2V", expr2.GetDisplayString());
        Expression expr3;
        expr3 = expr2;
        CHECK_EQUAL("2V", expr3.GetDisplayString());
        Expression expr4(expr2);
        CHECK_EQUAL("2V", expr4.GetDisplayString());
        Expression expr5(expr4);
        expr5 = UTL_VOID;
        Expression expr6("evTP.Fred");
        if ( EV_CURTP )
        {
            IntArray & arr = EV_CURTP->getUTLFreedExpressionIds();
            arr[0] = (*(const utl_StdHdr*)&expr6).EO.PtrIndex;
        }
        CHECK_EQUAL("5V", expr6.GetDisplayString());
        cout << "-- 1 expected error --" << endl;
        expr6.SetValue("10V");
        cout << "----------------------" << endl;
        CHECK_EQUAL("5V", expr6.GetDisplayString());
    }
    Expression expr3("3V");
    CHECK_EQUAL("3V", expr3.GetDisplayString());


    {
        Expression expr; // Create a blank local Expression
        CHECK(!expr.Valid());
        expr.SetValue("10V");
        CHECK(expr.Valid());
        CHECK_EQUAL("10V", expr.GetDisplayString());

        Expression expr1("evTP.Fred"); // Create a ref Expression to "evTP.Fred"
        CHECK_EQUAL("5V", expr1.GetDisplayString());

        Expression expr2(Expression::Find("evTP.Fred")); // Reference evTP.Fred directly, allow changes if OutputExpr
        CHECK_EQUAL("5V", expr2.GetDisplayString());
        Expression expr3(expr2); // References evTP.Fred directly, allow changes if OutputExpr
        CHECK_EQUAL("5V", expr3.GetDisplayString());
        Expression expr4 = expr2; // References evTP.Fred directly, allow changes if OutputExpr
        CHECK_EQUAL("5V", expr4.GetDisplayString());

        Expression expr5(expr1); // Smart copy of expr1
        CHECK_EQUAL("5V", expr5.GetDisplayString());

        expr1 = expr2; // expr1 now references evTP.Fred
        CHECK_EQUAL("5V", expr1.GetDisplayString());

        expr2 = expr3; // expr2 continues to reference evTP.Fred
        CHECK_EQUAL("5V", expr2.GetDisplayString());

        expr2 = expr5; // expr2 smart copies expr5
        CHECK_EQUAL("5V", expr2.GetDisplayString());

        Expression expr6("4V"); // Create local expression whose value is "4V"
        CHECK_EQUAL("4V", expr6.GetDisplayString());

        Expression expr7("1V"); // Create local expression whose value is "1V"
        CHECK_EQUAL("1V", expr7.GetDisplayString());

        Expression expr8(expr6); // Create a local Expression that is a smart copy of expr6
        CHECK_EQUAL("4V", expr8.GetDisplayString());

        expr6 = expr7; // expr6 smart copies expr7
        CHECK_EQUAL("1V", expr6.GetDisplayString());

        expr8 = expr7; // expr8 smart copies expr7, Expr* expr8 was referencing returns to the free list
        CHECK_EQUAL("1V", expr8.GetDisplayString());

        expr6.SetValue("5V"); // expr6 creates a new Expr* whose value is "5V" and stops referencing expr7
        CHECK_EQUAL("5V", expr6.GetDisplayString());
        CHECK_EQUAL("1V", expr7.GetDisplayString());
        CHECK_EQUAL("1V", expr8.GetDisplayString());

        expr7.SetRuntimeVariant();
        CHECK(expr7.GetRuntimeVariant());
        hdr_index_type id6 = (*(const utl_StdHdr*)&expr6).EO.PtrIndex;
        hdr_index_type id7 = (*(const utl_StdHdr*)&expr7).EO.PtrIndex;
        hdr_index_type id8 = (*(const utl_StdHdr*)&expr8).EO.PtrIndex;
        CHECK(id6 != id7 && id6 != id8 && id7 != id8);

        Expression expr9(Expression::Create("Testing123"));

        expr9.SetValue("100V");
        CHECK(expr9.Valid());
        CHECK_EQUAL("100V", expr9.GetDisplayString());

	Expression expr10(Expression::Create());
	expr10.SetValue("1V+2V/3");
	Expression expr11(Expression::Create());
	expr11.SetValue("1V+2V/3");
	Expression expr12(Expression::Create());
	expr12.SetValue("2V/3+1V");
	Expression expr13;
 	CHECK(expr10.SameComposition(expr11) == true);
 	CHECK(expr10.SameComposition(expr12) == false);
 	CHECK(expr10.SameComposition(expr13) == false);
    }
}

TEST(ExprInterface)
{
    {
        Expression temp(ObtainUTLExpression(NULL));
        CHECK(!temp.Valid());
        CHECK_EQUAL(UTL_VOID, temp);
    
        Expr* ee = BaseSymbol::ExprLookup( "BID.Vil.Min" );
    
        temp = ObtainUTLExpression(ee);
        CHECK_EQUAL("-1V", temp.GetDisplayString());
    
        Expression tempVerify("BID.Vil.Min");
        const utl_StdHdr * tempHd = reinterpret_cast<utl_StdHdr*>(&temp);
        const utl_StdHdr * verHd = reinterpret_cast<utl_StdHdr*>(&tempVerify);
    
        CHECK_EQUAL(verHd->EO.PtrIndex, tempHd->EO.PtrIndex);
    }
    {
        Expression tempVerify("Testing123");
        tempVerify.SetValue("100V");
        CHECK_EQUAL("100V", tempVerify.GetDisplayString());

        Expr* ee = BaseSymbol::ExprLookup( "Unison.Testing123" );
        CHECK(ee != NULL);
    
        Expression temp = ObtainUTLExpression(ee);
        CHECK_EQUAL("100V", temp.GetDisplayString());
    
        const utl_StdHdr * tempHd = reinterpret_cast<utl_StdHdr*>(&temp);
        const utl_StdHdr * verHd = reinterpret_cast<utl_StdHdr*>(&tempVerify);
    
        CHECK_EQUAL(verHd->EO.PtrIndex, tempHd->EO.PtrIndex);
    }
    {
        EV_TestProg *prog = EV_GetTestProgPtr(0);
        Expr *expr = prog->CreateUnisonExpr(BASE_SHMINFO, "SomeExpr");
        CHECK(expr != NULL);
        expr->Change("5V");

        Expression temp = ObtainUTLExpression(expr);
        CHECK_EQUAL("5V", temp.GetDisplayString());
    
        Expression tempVerify("Unison.SomeExpr");
        CHECK_EQUAL("5V", tempVerify.GetDisplayString());

        const utl_StdHdr * tempHd = reinterpret_cast<utl_StdHdr*>(&temp);
        const utl_StdHdr * verHd = reinterpret_cast<utl_StdHdr*>(&tempVerify);
    
        CHECK_EQUAL(verHd->EO.PtrIndex, tempHd->EO.PtrIndex);
    }
    {
        Expr * expr = new(BASE_SHMINFO) Expr();
        expr->Change("15V");
        Expression temp = ObtainUTLExpression(expr);
        CHECK_EQUAL("15V", temp.GetDisplayString());
        delete expr;

        CHECK(!temp.Valid());
        cout << "-- 1 expected error --" << endl;
        CHECK_EQUAL(UTL_VOID, temp.GetDisplayString());
        cout << "----------------------" << endl;
    }
}

template<class T>
string getTypeName()
{
    int status;
    char * realname = abi::__cxa_demangle( typeid(T).name(), 0, 0, &status );
    string ret;
    if ( status == 0 )
    {
        ret = realname;
        free (realname);
    }
    return ret;
}

template <class T>
string FormatName(string func)
{
    return func + "  " + getTypeName<T>() + " ";
}

template <class T>
void PrintResult(const char * name, size_t count, double elapsed)
{
    printf("%-20s  %-20s  %10.5fS  %15.5fns each  %zi runs\n",name,getTypeName<T>().c_str(),elapsed, 1e9 * (elapsed/count),count);
    flush(cout);
}

template<class T>
class MyTimer
{
public:
    MyTimer(size_t num, const char * PF = NULL) : start(clock()),name(PF),count(num)
    {
    }
    ~MyTimer()
    {
        PrintResult<T>(name, count, (double)(clock() - start) / CLOCKS_PER_SEC);
    }
private:
    const char * name;
    clock_t start;
    size_t count;
};



TEST(ExprPerf)
{
    return;
    size_t num = 100000;
    Expression exp1("evTP.Fred");
    Expression exp2("evTP.Fred");

    {
        MyTimer<Expression> t1(num, "t1");
        for ( int it = 0; it < num; ++it )
            exp1.GetRuntimeVariant();
    }
    {
        MyTimer<Expression> t1(num, "t1");
        for ( int it = 0; it < num; ++it )
            exp2.GetRuntimeVariant();
    }
    {
        Expression exp("5V");
        MyTimer<Expression> t1(num, "t2");
        for ( int it = 0; it < num; ++it )
            exp.SetValue("10V");
    }
    {
        Expression exp("5V");
        MyTimer<Expression> t1(num, "t2");
        for ( int it = 0; it < num; ++it )
            exp.SetValue("10V");
    }

}

// *****************************************************************************

TEST(CallConstructors)
{
    const char * name = "BID.Vil.Min";
    const StringS s1(name);
    Expression o1;
    Expression o2(name);
    Expression o3(s1);

    Expression o4(Expression::Find(name));
    Expression o5(Expression::Find(s1));

    CHECK_EQUAL("-1V", o2.GetDisplayString());
    CHECK_EQUAL("-1V", o3.GetDisplayString());
    CHECK_EQUAL("-1V", o4.GetDisplayString());
    CHECK_EQUAL("-1V", o5.GetDisplayString());

    Object obj(o2);
    Expression o6(obj);
    CHECK_EQUAL("-1V", o6.GetDisplayString());
    o1 = o2;
    CHECK_EQUAL("-1V", o1.GetDisplayString());
    o1 = obj;
    CHECK_EQUAL("-1V", o1.GetDisplayString());

    o1 = UTL_VOID;
    CHECK_EQUAL(false, o1.Valid());
}

// *****************************************************************************

struct ExprEnumStruct {
    const char *Name;
    int NElems;
    const char *ElemName[4];
    int ElemVal[4];
};

static ExprEnumStruct EnumDefs[] = {
    { "FirstEnum", 	3, { "One1st", "Two1st", "Three1st", "" }, { 2, 4, 6, 8 } },
    { "SecondEnum", 	4, { "One2nd", "Two2nd", "Three2nd", "Four2nd" }, { 0, 1, 2, 3 } },
    { "ThirdEnum", 	2, { "One3rd", "Two3rd", "", "" }, { 0x10, 0x100, 0x1000, 0x10000 } },
    { "ForthEnum", 	3, { "One4th", "Two4th", "Three4th", "" }, { 7, 5, 3, 1 } },
};

const int NEnums = sizeof(EnumDefs)/sizeof(EnumDefs[0]);

TEST(ExprEnums)
{
    int ii;
    for (ii = 0; ii < NEnums; ii++) {
	CHECK(Expression::IsEnumTypeDefined(EnumDefs[ii].Name) == false);
	for (int zz = 0; zz < EnumDefs[ii].NElems; zz++) {
	    std::string fenum = EnumDefs[ii].Name;
	    fenum += ":";
            fenum += EnumDefs[ii].ElemName[zz];
	    CHECK(Expression::GetEnumValue(fenum.c_str()) < 0);
	}
    }

    for (ii = 0; ii < NEnums; ii++) {
	CHECK(Expression::CreateEnumType(EnumDefs[ii].Name, EnumDefs[ii].NElems) == true);
	for (int zz = 0; zz < EnumDefs[ii].NElems; zz++)
	    CHECK(Expression::AddEnumValue(EnumDefs[ii].Name, EnumDefs[ii].ElemName[zz], EnumDefs[ii].ElemVal[zz]) == true);
    }

    for (ii = 0; ii < NEnums; ii++) {
	CHECK(Expression::IsEnumTypeDefined(EnumDefs[ii].Name) == true);
	for (int zz = 0; zz < EnumDefs[ii].NElems; zz++) {
	    std::string fenum = EnumDefs[ii].Name;
	    fenum += ":";
            fenum += EnumDefs[ii].ElemName[zz];
	    CHECK(Expression::GetEnumValue(fenum.c_str()) == EnumDefs[ii].ElemVal[zz]);
	}
    }
}

TEST(SetValueMultiSite)
{
    Expression xcoord("TestProgData.XWaferCoords");
    Expression ycoord("TestProgData.YWaferCoords");

    StringM xval("1");
    xval[SITE_2] = "2";
    xval[SITE_3] = "3";
    xval[SITE_4] = "4";
    xval[SITE_5] = "5";
    xcoord.SetValue(xval);
    CHECK_EQUAL("1, 2, 3, 4, 5", xcoord.GetIntValue().GetText());

    StringM yval;
    yval[SITE_2] = "12";
    yval[SITE_4] = "14";
    ycoord.SetValue(yval);

    // build expected string: ev_NoWaferCoord is the initial default value
    char expect[256];
    snprintf(expect, 256, "%d, 12, %d, 14, %d", ev_NoWaferCoord, ev_NoWaferCoord, ev_NoWaferCoord);

    CHECK_EQUAL(expect, ycoord.GetIntValue().GetText());

    // verify global expression values
    CHECK_EQUAL(1, EV_CURTP->GetWaferXCoord(1));
    CHECK_EQUAL(2, EV_CURTP->GetWaferXCoord(2));
    CHECK_EQUAL(3, EV_CURTP->GetWaferXCoord(3));
    CHECK_EQUAL(4, EV_CURTP->GetWaferXCoord(4));
    CHECK_EQUAL(5, EV_CURTP->GetWaferXCoord(5));

    CHECK_EQUAL(ev_NoWaferCoord, EV_CURTP->GetWaferYCoord(1));
    CHECK_EQUAL(12,              EV_CURTP->GetWaferYCoord(2));
    CHECK_EQUAL(ev_NoWaferCoord, EV_CURTP->GetWaferYCoord(3));
    CHECK_EQUAL(14,              EV_CURTP->GetWaferYCoord(4));
    CHECK_EQUAL(ev_NoWaferCoord, EV_CURTP->GetWaferYCoord(5));

    // test string type expr
    Expression temp("TestProgData.TestTemp");
    StringM sval;
    sval[SITE_1] = "'temp1'";
    sval[SITE_2] = "'temp2'";
    sval[SITE_3] = UTL_VOID;
    sval[SITE_4] = "'temp4'";
    temp.SetValue(sval);
    CHECK_EQUAL("temp1, temp2, UTL_VOID, temp4, UTL_VOID", temp.GetStringValue().GetText());
}

TEST(SetValueMultiSiteLocal)
{
    Expression local;

    StringM val("1V");
    val[SITE_3] = "3V";
    local.SetValue(val);
    CHECK_EQUAL("Site(1V,1V,3V,1V,1V)", local.GetInputString());
    CHECK_EQUAL(SV_FLOAT,               local.GetType());
    CHECK_EQUAL(SV_SCALAR_M,            local.GetConfig());
    CHECK_EQUAL("1, 1, 3, 1, 1",        local.GetFloatValue().GetText());

    // verify always all loaded site values are set
    {
    // change active sites to site 2
    SitesContext(ACTIVE_SITES_TYPE);
    RunTime.SetActiveSites(SITE_2);

    // use the first value for any sites which have no value defined
    StringM sval;
    sval[SITE_2] = "'str'";
    local.SetValue(sval);
    CHECK_EQUAL("Site('str','str','str','str','str')", local.GetInputString());
    CHECK_EQUAL("str",                                 local.GetStringValue().GetText());

    val[SITE_2] = "2V";
    local.SetValue(val);
    CHECK_EQUAL("Site(1V,2V,3V,1V,1V)", local.GetInputString());
    CHECK_EQUAL("2",                    local.GetFloatValue().GetText());
    }

    // negative tests
    Expression::Find("BID.Vil.Min").SetValue(StringM("0V")); // not an output or local expr
    local.SetValue(StringM(UTL_VOID));                       // invalid parameter
}

// *****************************************************************************
// Needing this for enum type info

#include "expr/unit_test/getUNSOFile.h"
bool LoadMyUnso()
{
#if 0
    // unison managers
    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
    //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL )
    {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();
#endif

    bool dlstat = true;
    string sourceFile = getUnso();
    if ( access( sourceFile.c_str(), F_OK ) != 0 )
        sourceFile = "../../method_interface/libMidTestSource.un.so";

    if ( access( sourceFile.c_str(), F_OK ) != 0 )
    {
        string path = getenv("TRILLIUM_DIR");
        sourceFile = path + "/unit_test/SUT/objects/method_interface/libMidTestSource.un.so";
    }

    if ( access(sourceFile.c_str(), F_OK) == 0 )
    {
        void *dlOpenPtr1 = dlopen(sourceFile.c_str(), RTLD_NOW);
        if ( dlOpenPtr1 == NULL )
        {
            cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): " << dlerror() << endl;
            dlstat = false;
        }
    }
    else
    {
        cout << "FAILED: access(sourceFile, F_OK)" << endl;
        dlstat = false;
    }

    return dlstat;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("expr.uno", LoadMyUnso);
