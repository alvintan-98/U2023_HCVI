//
// Copyright (C) Cohu Inc 2022 ALL RIGHTS RESERVED
// ExprMisc.ut
// This unit test is a lightweight test to validate basic operation of the Expression Processor
// primitive structures and less common features. Many of these tests are testing the internal
// solutions of the current Expression and may not determine the design going forward as they
// do not necessarily reach the end user. I will add comments at the head of each that identifies
// what I find that can reach the end user behavioral usage. At present, Unison user capability
// of Expressions comes from GUI tools (and saved in the .una) or from the UTL::Expression object
// access class. Both of which support the input string only. The internal system software has
// access to more capability through Jam(), FixType(), and JamType() which are used for Output
// Expressions and Expression variance (Shmoo).
//
// The reference test program ExprInternal.una supports 32 Sites.


// Expression (Expr) is a class designed in the model of Lotus 123. It was designed and implemented
// in 1989 and was used is used as the main object value holder for both enVision and Unison. It
// supports multiple operators for doing calcuations, supports Engineering units, and a large set
// of features. The Expr has two types of input, strings (Change) and values (Jam) and an Expression
// can temporarily change from string mode to value mode and then back. The Expr has two configurations
// of output, siteless (same value applied to all sites) and multisite (unique values per site).
// The Expr supports two main concepts, input parameters (values used to program the tester) and
// output values (values returned from the tester, measurements and test results). Input values are
// siteless by default but can be promoted to multisite using specific syntax. All output Expressions 
// are typically multisite but can be siteless depending on programming. Output Expressions are
// programmed by value (Jam).
// Internal to the Expression is Input, Type resolution (part of Parse), and Values resolution
// (Evaluate). The Parse stage resolves all typing, resolves all references, and creates an RPN
// (Reverse Polish Notation) list to be used by the Evaluate stage. The Evaluate stage computes
// new values based on a dirty system (change of Expression or reference). The Expression has
// a list of dependents that register themselves as part of their Parse stage (key to the dirty
// system).
// The Expression has a ton of features. Too many to enumerate.
// In Unison, the Expression is used by the use model objects (stored in shared memory) and then 
// translated to Unison Variables (virtual memory) as part of the Test Block execution. Results
// from the Test Block are then transferred back to Output Expressions on the Test Block.

// Note: I probably should have designed a unit test for the ExprTypeConverter class and all its
// derived classes, but it was more learning curve than I had at this time. The gist of that design
// is that the ExprType class provides the conversion instances and the Expr class will convert
// input values to an internal representation so standard operations can work and then values going
// back to the customer will convert from internal value to external value. Most of this is needed
// for the ratio types.
#include <unit_test/LtxSutMacros.h>

#include <UnisonVars.h>
#include <TestProg.hxx>

#include <Axis.hxx>
#include <Device.hxx>
#include <EVO_Mask.hxx>
#include <EVO_Search.hxx>
#include <EVO_Spec.hxx>
#include <MemoryBitMap.hxx>
#include <PatternGroup.hxx>
#include <TIPattern.hxx>
#include <WaferDescriptor.hxx>
#include <UNO_WaveformTable.h>
#include "UNO_Margin.h"
#include <EVO_Parameter.hxx>
#include <dev/VarSites.h>
#include <etic/EVe_Sites.hxx>

// there is no accessor for this -- this is to make sure translation of this into
// Object gives me UTL_VOID
#include <PatternDebug.hxx>

#include <UTL_MidData.h>
#include <UTL_FunctionCall.h>
#include <UTL_UTest.h>

#include <BasicVarInterface.h>
//for dlopen
#include <dlfcn.h>
#include <unistd.h>
#include <templates/Traits.h>

using namespace std;
using namespace UTL;

const double gband = 1e-12;

// Support functions
// ************************************************************************************************

static Expr *GetCatExpr(const std::string &param_name, int cat)
{
    EVO_Parameter *param = (EVO_Parameter *)TR_FindSymbol(param_name.c_str(), EV_PARAM);
    if (param != nullptr) {
        int slot = (cat >= 0) ? EVO_Parameter::START_EXTERNAL_EXPRS + (cat * 3) + 1 : cat;
        Expr *ee = param -> GetExpr(slot);
        return ee;
    }
    return nullptr;
}

static bool IsRatioExprType(const ExprFundementalType &type)
{
    if ((type == EXPR_DB_UNKNOWN_REFERENCE) || (type == EXPR_DB) || (type == EXPR_FS_RATIO) || (type == EXPR_RATIO) || (type == EXPR_EXP_RATIO))
        return true;
    return false;
}

static std::string GetUnitStr(double scale)
{
     if (scale <= 1.1e-18)
         return "a";
     if ((scale > 0.9e-15) && (scale <= 1.1e-15))
         return "f";
     if ((scale > 0.9e-12) && (scale <= 1.1e-12))
         return "p";
     if ((scale > 0.9e-9) && (scale <= 1.1e-9))
         return "n";
     if ((scale > 0.9e-6) && (scale <= 1.1e-6))
         return "u";
     if ((scale > 0.9e-3) && (scale <= 1.1e-3))
         return "m";
     if ((scale > 0.9) && (scale <= 1.1))
         return "";
     if ((scale > 0.9e3) && (scale <= 1.1e3))
         return "K";
     if ((scale > 0.9e6) && (scale <= 1.1e6))
         return "M";
     if ((scale > 0.9e9) && (scale <= 1.1e9))
         return "G";
     if ((scale > 0.9e12) && (scale <= 1.1e12))
         return "T";
     if ((scale > 0.9e15) && (scale <= 1.1e15))
         return "P";
     return "E";
}

static std::string GetFloatingFormat(int val, double scale, int reso)
{
    char buff[1024];
    if (scale == 0.0)
        sprintf(buff, "%d", val);
    else {
        if ((reso == 0) && (scale > 0.9e-3) && (scale < 1.1e-3))	// GetExponentFormat will forward m, K, and none here for formatting with reso = 0. sprintf does not deal with m correctly
           sprintf(buff, "%*.*f", 0, 3, val * scale);
        else
           sprintf(buff, "%*.*f", 0, reso, val * scale);
    }
    return buff;
}

// Supports integer val between -10000 and +10000, scale on engineering boundary (3, 6, 9, etc.)
static std::string GetExponentFormat(int val, double scale, int reso, bool use_floating)
{
    if (use_floating && (scale > 0.9999e-3) && (scale < 1.0001e3))	// use %f formatting for scale = 1e-3, 0.0, or 1e3
        return GetFloatingFormat(val, scale, reso);
    char buff[1024];
    int real_reso = reso;
    if (reso == 0) {
        if ((val >= 1000) || (val <= -1000))
            real_reso = 3;
        else if ((val >= 100) || (val <= -100))
            real_reso = 2;
        else if ((val >= 10) || (val <= -10))
            real_reso = 1;
    }
    sprintf(buff, "%*.*e", 0, real_reso, val * scale);
    return buff;
}

#if 0
static void setup_active_sites(unsigned int mask)
{
    ev_SiteInfo sinfo;
    for (int ii = 0; ii < 32; ii++)
        if (mask & (1 << ii))
            sinfo.AddSite(ii + 1);
    set_active_sites(sinfo);
}

static void UpdateActiveSites(int site_choice = 0)
{
    // 0 = All 32 sites (default)
    // 1 - 32 = just that site
    // 33 - 48 = groups of 2 contiguous sites
    // 49 - 56 = groups of 4 contiguous sites
    // 57 - 60 = groups of 8 contiguous sites
    // 61 = odd sites
    // 62 = even sites
    // 63 = All 32 sites
    int key = site_choice & 0x3F;
    if ((key == 0) || (key == 63))
        setup_active_sites(0xFFFFFFFF);
    else if ((key >= 1) && (key <= 32))
        setup_active_sites(0x1 << (key - 1));
    else if ((key >= 33) && (key <= 48))
        setup_active_sites(0x3 << ((key - 33) * 2));
    else if ((key >= 49) && (key <= 56))
        setup_active_sites(0xF << ((key - 49) * 4));
    else if ((key >= 57) && (key <= 60))
        setup_active_sites(0xFF << ((key - 57) * 8));
    else if (key == 61)
        setup_active_sites(0x55555555);
    else if (key == 62)
        setup_active_sites(0xAAAAAAAA);
}
#endif

// This function helps figure things out when you have a multisite issue
// static void show_site_info(int loop, const SITE *sites, int nsites)
// {
//     unsigned int mask = 0;
//     for (int si = 0; si < nsites; ++si)
//         mask |= (0x1 << (sites[si] - 1));
//     fprintf(stdout, "loop %4d, nsites %2d, mask 0x%08x\n", loop, nsites, mask);
// }

static const SharedString *SubmitSS(const char *str)
{
    return EV_CURTP -> GetSharedStringTable().Submit(EV_TEST_PROG, str);
}

// Array of TESTs
// ************************************************************************************************

static const bool NotRunningPerformanceTests = true;		// This is here so this unit test can be used with Callgrind to improve performance - S/B set to true for normal operation

// Any of the ExprFundamentalTypes below that use GetCatExpr to retrieve an Expr are in the user domain
// All others may be non-user and thus ** possibly ** removed in the refactor.
TEST(ExprFundamentalType)
{
    if (NotRunningPerformanceTests == false)
        return;
   Expr::SetProcessType(EXPR_PROC_UI);		// So I don't have to ask for the value to get it to parse and evaluate
   Expr *ee = nullptr;        
   // EXPR_REAL
   ee = GetCatExpr("STV", 1);
   CHECK_EQUAL(EXPR_REAL, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_ANY_REAL 
   // I believe this is not in the user syntax
   Expr ee1("1e-3");
   ee1.FixType(EXPR_ANY_REAL);
   CHECK_EQUAL(EXPR_ANY_REAL, ee1.GetFundementalType());
   // EXPR_RATIO
   ee = GetCatExpr("STxRatio", 1);
   CHECK_EQUAL(EXPR_RATIO, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_EXP_RATIO
   ee = GetCatExpr("STERatio", 1);
   CHECK_EQUAL(EXPR_EXP_RATIO, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_FS_RATIO
   ee = GetCatExpr("STFRatio", 1);
   CHECK_EQUAL(EXPR_FS_RATIO, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_DB
   ee = GetCatExpr("STDB", 1);
   CHECK_EQUAL(EXPR_DB, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_DB_UNKNOWN_REFERENCE
   ee = GetCatExpr("STDBUR", 1);
   CHECK_EQUAL(EXPR_DB_UNKNOWN_REFERENCE, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_BOOLEAN
   ee = GetCatExpr("STBool", 1);
   CHECK_EQUAL(EXPR_BOOLEAN, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_STRING
   ee = GetCatExpr("STStr", 1);
   CHECK_EQUAL(EXPR_STRING, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_PIN
   ee = GetCatExpr("STPin", 1);
   CHECK_EQUAL(EXPR_PIN, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_ENUM
   ee = GetCatExpr("STEnum", 1);
   CHECK_EQUAL(EXPR_ENUM, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_INTEGER
   ee = GetCatExpr("STI", 1);
   CHECK_EQUAL(EXPR_INTEGER, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_UNSIGNED
   ee = GetCatExpr("STU", 1);
   CHECK_EQUAL(EXPR_UNSIGNED, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_ARRAY
   ee = GetCatExpr("STArr1", 1);
   CHECK_EQUAL(EXPR_ARRAY, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_SHMPTR
   ee = GetCatExpr("STShmptr", 1);
   CHECK_EQUAL(EXPR_SHMPTR, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_OBJECT_REF
   ee = GetCatExpr("STObj", 1);
   CHECK_EQUAL(EXPR_OBJECT_REF, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_ANY_OBJECT_REF
   // I believe this is not in the user syntax
   Expr ee2("&DLOGValueLS_FM}");
   ee2.FixType(EXPR_ANY_OBJECT_REF);
   CHECK_EQUAL(EXPR_ANY_OBJECT_REF, ee2.GetFundementalType());
   // EXPR_NONE
   ee = GetCatExpr("STNone", EVO_Parameter::SELECTED);
   CHECK_EQUAL(EXPR_NONE, (ee != nullptr) ? ee -> GetFundementalType() : EXPR_ILLEGAL_TYPE);
   // EXPR_ANY
   	// Cannot figure out how to set this type up through the Expression syntax or FixType
   // EXPR_BASIC_CPLUSPLUS
   // This is not in the user syntax
   Expr ee4;
   ee4.FixType(EXPR_BASIC_CPLUSPLUS);
   CHECK_EQUAL(EXPR_BASIC_CPLUSPLUS, ee4.GetFundementalType());
   // EXPR_PARAMETRIC_TEST
   // This is not in the user syntax
   Expr ee5;
   ee5.FixType(EXPR_PARAMETRIC_TEST);
   CHECK_EQUAL(EXPR_PARAMETRIC_TEST, ee5.GetFundementalType());
   // EXPR_FUNCTIONAL_TEST
   // This is not in the user syntax
   Expr ee6;
   ee6.FixType(EXPR_FUNCTIONAL_TEST);
   CHECK_EQUAL(EXPR_FUNCTIONAL_TEST, ee6.GetFundementalType());
   // EXPR_ILLEGAL_TYPE
   // EXPR_PAT_LABEL - this appears to have been basically killed as part of UDIG
}

// Older GUIs may still use this and the Expression object access uses GetValue(NATURAL__FORMAT) in GetDisplayString()
TEST(ValueDisplayType)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_UI);		// Used for GUI
    EVO_Spec *specTest = (EVO_Spec *)TR_FindSymbol("SpecTest", EV_SPEC);
    CHECK(specTest != nullptr);
    EVO_Mask *specMask = (EVO_Mask *) TR_FindSymbol("SpecTestMask", EV_MASK);
    CHECK(specMask != nullptr);
    if ((specTest != nullptr) && (specMask != nullptr)) {
#if 0
fprintf(stdout, "        static const char *value_display_vals[][7] = {\n");
#endif
        static const char *value_display_vals[][7] = {
            { "STArr1", "120 .. 160[5]", "120 .. 160[5]", "120 .. 160[5]", "120 .. 160[5]", "120 .. 160[5]", "120 .. 160[5]" },
            { "STStr", "String3", "String3", "String3", "String3", "String3", "String3" },
            { "STObj", "DLOGValueLS_FM", "DLOGValueLS_FM", "DLOGValueLS_FM", "DLOGValueLS_FM", "DLOGValueLS_FM", "DLOGValueLS_FM" },
            { "STV", "2.333333V", "2.333333e+00V", "2.333333V", "2.33333V", "2.333333V", "2.333333V" },
            { "STs", "300ns", "3.000000e-07s", "0.000000s", "3e-07s", "300ns", "300ns" },
            { "STI", "21845", "21845", "21845", "21845", "21845", "21845" },
            { "STU", "21845", "21845", "21845", "21845", "21845", "21845" },
            { "STPin", "OUT2", "OUT2", "OUT2", "OUT2", "OUT2", "OUT2" },
            { "STEnum", "TM_RESULT:TM_PASS", "TM_RESULT:TM_PASS", "TM_RESULT:TM_PASS", "TM_RESULT:TM_PASS", "TM_RESULT:TM_PASS", "TM_RESULT:TM_PASS" },
            { "STArr2", "-4.00V .. 6.00V[1001]", "-4.00V .. 6.00V[1001]", "-4.00V .. 6.00V[1001]", "-4.00V .. 6.00V[1001]", "-4.00V .. 6.00V[1001]", "-4.00V .. 6.00V[1001]" },
            { "STArrInv", "5.00 .. 8.00[4]", "5.00 .. 8.00[4]", "5.00 .. 8.00[4]", "5.00 .. 8.00[4]", "5.00 .. 8.00[4]", "5.00 .. 8.00[4]" },
            { "STStrInv", "String4", "String4", "String4", "String4", "String4", "String4" },
            { "STObjInv", "STV", "STV", "STV", "STV", "STV", "STV" },
            { "STVInv", "3V", "3.000000e+00V", "3.000000V", "3V", "3V", "3V" },
            { "STPinInv", "IN3", "IN3", "IN3", "IN3", "IN3", "IN3" },
            { "STEnumInv", "TM_RESULT:TM_FAIL", "TM_RESULT:TM_FAIL", "TM_RESULT:TM_FAIL", "TM_RESULT:TM_FAIL", "TM_RESULT:TM_FAIL", "TM_RESULT:TM_FAIL" },
            { "STLev1s", "19ns", "1.900000e-08s", "0.000000s", "1.9e-08s", "19ns", "19ns" },
            { "STLev2s", "32ns", "3.200000e-08s", "0.000000s", "3.2e-08s", "32ns", "32ns" },
            { "STLev3s", "112ns", "1.120000e-07s", "0.000000s", "1.12e-07s", "112ns", "112ns" },
            { "STLev4s", "56ns", "5.600000e-08s", "0.000000s", "5.6e-08s", "56ns", "56ns" },
            { "STLev5s", "51ns", "5.100000e-08s", "0.000000s", "5.1e-08s", "51ns", "51ns" },
            { "STLev6s", "229.5ns", "2.295000e-07s", "0.000000s", "2.295e-07s", "229.5ns", "229.5ns" },
            { "STLev7s", "76.5ns", "7.650000e-08s", "0.000000s", "7.65e-08s", "76.5ns", "76.5ns" },
            { "STMLev1s", "10ns", "1.000000e-08s", "0.000000s", "1e-08s", "10ns", "10ns" },
            { "STMLev2s", "43ns", "4.300000e-08s", "0.000000s", "4.3e-08s", "43ns", "43ns" },
            { "STMLev3s", "0s", "0.000000e+00s", "0.000000s", "0s", "0s", "0s" },
            { "STxRatio", "???", "???", "???", "???", "10%", "10%" },
            { "STERatio", "???", "???", "???", "???", "7octave", "7octave" },
            { "STFRatio", "???", "???", "???", "???", "20%FS", "20%FS" },
            { "STDB", "???", "???", "???", "???", "-8dB", "-8dB" },
            { "STDBUR", "???", "???", "???", "???", "3dBrnC0", "3dBrnC0" },
            { "STBool", "TRUE", "TRUE", "TRUE", "TRUE", "TRUE", "TRUE" },
            { "STShmptr", "shm:0:0:", "shm:0:0:", "shm:0:0:", "shm:0:0:", "shm:0:0:", "shm:0:0:" },
        };
        specTest -> SetActiveMask(specMask);
        CHECK(specTest -> GetActiveMask() == specMask);
        int num_cats = specTest -> NumberOfCategories();
        CHECK_EQUAL(2, num_cats);
        int num_params = specTest -> NumberOfParameters();
        for (int ii = 0; ii < num_params; ++ii) {
            EVO_Parameter *param = specTest -> GetParameter(ii);
            CHECK(param != nullptr);
            if (param != nullptr) {
                std::string pname = param -> GetName();
                if (pname.substr(0, 3) != "STR") {		// Don't need to hassle with RTV parameters
                    Expr *ee = GetCatExpr(pname.c_str(), 1);	// Pull from Cat1 where everything is defined
                    if (ee != nullptr) {
                        bool found = false;
                        for (int e1 = 0; e1 < sizeof(value_display_vals)/sizeof(value_display_vals[0]); ++e1) {
                            if (pname == value_display_vals[e1][0]) {
                                // ENGINEERING
                                std::string show_eng = ee -> GetValue(ENGINEERING);
                                CHECK_EQUAL(value_display_vals[e1][1], show_eng);
                                // EXPONENTIAL
                                std::string show_exp = ee -> GetValue(EXPONENTIAL);
                                CHECK_EQUAL(value_display_vals[e1][2], show_exp);
                                // FLOATING
                                std::string show_float = ee -> GetValue(FLOATING);
                                CHECK_EQUAL(value_display_vals[e1][3], show_float);
                                // G_FORMAT
                                std::string show_gformat = ee -> GetValue(G_FORMAT);
                                CHECK_EQUAL(value_display_vals[e1][4], show_gformat);
                                // NATURAL_FORMAT
                                std::string show_natural = ee -> GetValue(NATURAL_FORMAT);
                                CHECK_EQUAL(value_display_vals[e1][5], show_natural);
                                // USER_FORMAT
                                std::string show_user = ee -> GetValue(USER_FORMAT);
                                CHECK_EQUAL(value_display_vals[e1][6], show_user);
                                found = true;
                                break;
                            }
                        }
                        CHECK_EQUAL(true, found);
#if 0
fprintf(stdout, "            { \"%s\", \"%s\", \"%s\", \"%s\", \"%s\", \"%s\", \"%s\" },\n", pname.c_str(), ee -> GetValue(ENGINEERING), ee -> GetValue(EXPONENTIAL), ee -> GetValue(FLOATING), ee -> GetValue(G_FORMAT), ee -> GetValue(NATURAL_FORMAT), ee -> GetValue(USER_FORMAT));
#endif
                    }
                }
            }
        }
#if 0
fprintf(stdout, "        };\n");
#endif
    }

    char buff[1024];
    std::string expect;
    // Check the standard unit types
    for (int f1 = 0; f1 < sizeof(ExprType::FloatUnitNames)/sizeof(ExprType::FloatUnitNames[0]); ++f1) {
        static int et_vals[] = { 3, -7, 0 };
        if (ExprType::FloatUnitNames[f1] != nullptr) {
            std::string act_unit(ExprType::FloatUnitNames[f1]);
            if ((act_unit == "SCALAR") || (act_unit == "EXPR_ANY_REAL") || (act_unit == "ANY_REAL"))
                act_unit = "";		// These are directives that resolve to no unit string
            else if (act_unit == "C")
                act_unit = "Cel";
            for (int ii = 0; ii < sizeof(et_vals)/sizeof(et_vals[0]); ++ii) {
                sprintf(buff, "%d%s", et_vals[ii], ExprType::FloatUnitNames[f1]);
                Expr ee1(buff);
                ExprFundementalType etype = ee1.GetFundementalType();
                // ENGINEERING
                if (IsRatioExprType(etype))
                    expect = "???";
                else {
                    sprintf(buff, "%d%s", et_vals[ii], act_unit.c_str());
                    expect = buff;
                }
                CHECK_EQUAL(expect, ee1.GetValue(ENGINEERING));
                // EXPONENTIAL
                if (IsRatioExprType(etype))
                    expect = "???";
                else {
                    sprintf(buff, "%d.000000e+00%s", et_vals[ii], act_unit.c_str());
                    expect = buff;
                }
                CHECK_EQUAL(expect, ee1.GetValue(EXPONENTIAL));
                // FLOATING
                if (IsRatioExprType(etype))
                    expect = "???";
                else {
                    sprintf(buff, "%d.000000%s", et_vals[ii], act_unit.c_str());
                    expect = buff;
                }
                CHECK_EQUAL(expect, ee1.GetValue(FLOATING));
                // G_FORMAT
                if (IsRatioExprType(etype))
                    expect = "???";
                else {
                    sprintf(buff, "%d%s", et_vals[ii], act_unit.c_str());
                    expect = buff;
                }
                CHECK_EQUAL(expect, ee1.GetValue(G_FORMAT));
                // NATURAL_FORMAT
                sprintf(buff, "%d%s", et_vals[ii], act_unit.c_str());
                expect = buff;
                CHECK_EQUAL(expect, ee1.GetValue(NATURAL_FORMAT));
                // USER_FORMAT
                sprintf(buff, "%d%s", et_vals[ii], act_unit.c_str());
                expect = buff;
                CHECK_EQUAL(expect, ee1.GetValue(USER_FORMAT));
            }
        }
    }
    // Check the custom user types (see PostSetup below)
    int num_user_units = EV_CURTP -> GetNumUserDefinedUnits();
    for (int f2 = 0; f2 < num_user_units; ++f2) {
        UTL_UserDefinedUnit *user_unit = EV_CURTP -> GetUserDefinedUnit(f2);
        if (user_unit != nullptr) {
            sprintf(buff, "11%s", user_unit -> getUnitStr());
            Expr ee1(buff);
            // ENGINEERING
            std::string unit_str = GetUnitStr(user_unit -> getScale());
            sprintf(buff, "11%s", unit_str.c_str());
            expect = buff;
            CHECK_EQUAL(expect, ee1.GetValue(ENGINEERING));
            // EXPONENTIAL
            expect = GetExponentFormat(11, user_unit -> getScale(), 6, false);
            CHECK_EQUAL(expect, ee1.GetValue(EXPONENTIAL));
            // FLOATING
            expect = GetFloatingFormat(11, user_unit -> getScale(), 6);
            CHECK_EQUAL(expect, ee1.GetValue(FLOATING));
            // G_FORMAT
            expect = GetExponentFormat(11, user_unit -> getScale(), 0, true);
            CHECK_EQUAL(expect, ee1.GetValue(G_FORMAT));
            // NATURAL_FORMAT
            expect = GetExponentFormat(11, user_unit -> getScale(), 0, true);
            CHECK_EQUAL(expect, ee1.GetValue(NATURAL_FORMAT));
            // USER_FORMAT
            sprintf(buff, "11%s", user_unit -> getUnitStr());
            expect = buff;
            CHECK_EQUAL(expect, ee1.GetValue(USER_FORMAT));
        }
    }
}

// This makes it to the end user through GUI but is questionable if it has to be 100% the same going forward
TEST(DisplayCell)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_UI);		// Used for GUI
    static const char *display_cell_vals[][7] = {
        { "STArr1", "Array(120, 130, 140, 150, 160)", "120 .. 160[5]", "120 .. 160[5]", "120 .. 160[5]", "STArr1.Typ.Cat2", "" },
        { "STStr", "'String3'", "String3", "String3", "String3", "STStr.Typ.Cat2", "" },
        { "STObj", "&DLOGValueLS_FM", "DLOGValueLS_FM", "DLOGValueLS_FM", "DLOGValueLS_FM", "STObj.Typ.Cat2", "" },
        { "STV", "7V / 3", "2.333333V", "2.333333V", "2.333333V", "STV.Typ.Cat2", "V" },
        { "STs", "300ns", "300ns", "300ns", "300ns", "STs.Typ.Cat2", "s" },
        { "STI", "0x5555", "21845", "21845", "21845", "STI.Typ.Cat2", "" },
        { "STU", "unsigned(0x5555)", "21845", "21845", "21845", "STU.Typ.Cat2", "" },
        { "STPin", "OUT2", "OUT2", "OUT2", "OUT2", "STPin.Typ.Cat2", "" },
        { "STEnum", "TM_RESULT:TM_PASS", "TM_RESULT:TM_PASS", "TM_RESULT:TM_PASS", "TM_RESULT:TM_PASS", "STEnum.Typ.Cat2", "" },
        { "STArr2", "Ramp(1001, -4V, 6.001V, 1mV)", "-4.00V .. 6.00V[1001]", "-4.00V .. 6.00V[1001]", "-4.00V .. 6.00V[1001]", "STArr2.Typ.Cat2", "" },
        { "STArrInv", "Array(5,6,7,8)", "5.00 .. 8.00[4]", "5.00 .. 8.00[4]", "5.00 .. 8.00[4]", "STArrInv.Typ.Cat2", "" },
        { "STStrInv", "'String4'", "String4", "String4", "String4", "STStrInv.Typ.Cat2", "" },
        { "STObjInv", "&STV", "STV", "STV", "STV", "STObjInv.Typ.Cat2", "" },
        { "STVInv", "3V", "3V", "3V", "3V", "STVInv.Typ.Cat2", "V" },
        { "STPinInv", "IN3", "IN3", "IN3", "IN3", "STPinInv.Typ.Cat2", "" },
        { "STEnumInv", "TM_RESULT:TM_FAIL", "TM_RESULT:TM_FAIL", "TM_RESULT:TM_FAIL", "TM_RESULT:TM_FAIL", "STEnumInv.Typ.Cat2", "" },
        { "STLev1s", "19ns", "19ns", "19ns", "19ns", "STLev1s.Typ.Cat2", "s" },
        { "STLev2s", "STLev1s + 13ns", "32ns", "32ns", "32ns", "STLev2s.Typ.Cat2", "s" },
        { "STLev3s", "STLev2s * 3.5", "112ns", "112ns", "112ns", "STLev3s.Typ.Cat2", "s" },
        { "STLev4s", "STLev3s / 2", "56ns", "56ns", "56ns", "STLev4s.Typ.Cat2", "s" },
        { "STLev5s", "STLev1s + STLev2s", "51ns", "51ns", "51ns", "STLev5s.Typ.Cat2", "s" },
        { "STLev6s", "STLev5s * 4.5", "229.5ns", "229.5ns", "229.5ns", "STLev6s.Typ.Cat2", "s" },
        { "STLev7s", "STLev6s / 3", "76.5ns", "76.5ns", "76.5ns", "STLev7s.Typ.Cat2", "s" },
        { "STMLev1s", "Site(10ns,20ns,30ns,40ns)", "10ns", "10ns,20ns,30ns,40ns,10ns,20ns,30ns,40ns,10ns,20ns,30ns,40ns,10ns,20ns,30ns,40ns,10ns,20ns,30ns,40ns,10ns,20ns,30ns,40ns,10ns,20ns,30ns,40ns,10ns,20ns,30ns,40ns", "10ns..40ns", "STMLev1s.Typ.Cat2", "s" },
        { "STMLev2s", "STMLev1s + 33ns", "43ns", "43ns,53ns,63ns,73ns,43ns,53ns,63ns,73ns,43ns,53ns,63ns,73ns,43ns,53ns,63ns,73ns,43ns,53ns,63ns,73ns,43ns,53ns,63ns,73ns,43ns,53ns,63ns,73ns,43ns,53ns,63ns,73ns", "43ns..73ns", "STMLev2s.Typ.Cat2", "s" },
        { "STMLev3s", "STMLev2s - 43ns", "0s", "0s,10ns,20ns,30ns,0s,10ns,20ns,30ns,0s,10ns,20ns,30ns,0s,10ns,20ns,30ns,0s,10ns,20ns,30ns,0s,10ns,20ns,30ns,0s,10ns,20ns,30ns,0s,10ns,20ns,30ns", "0s..30ns", "STMLev3s.Typ.Cat2", "s" },
        { "STxRatio", "10%", "10%", "10%", "10%", "STxRatio.Typ.Cat2", "%" },
        { "STERatio", "7octave", "7octave", "7octave", "7octave", "STERatio.Typ.Cat2", "octave" },
        { "STFRatio", "20%FS", "20%FS", "20%FS", "20%FS", "STFRatio.Typ.Cat2", "%FS" },
        { "STDB", "-8dB", "-8dB", "-8dB", "-8dB", "STDB.Typ.Cat2", "dB" },
        { "STDBUR", "3dBrnC0", "3dBrnC0", "3dBrnC0", "3dBrnC0", "STDBUR.Typ.Cat2", "dBrnC0" },
        { "STBool", "TRUE", "TRUE", "TRUE", "TRUE", "STBool.Typ.Cat2", "" },
        { "STShmptr", "shm:0:0:", "shm:0:0:", "shm:0:0:", "shm:0:0:", "STShmptr.Typ.Cat2", "" },
    };
    EVO_Spec *specTest = (EVO_Spec *)TR_FindSymbol("SpecTest", EV_SPEC);
    CHECK(specTest != nullptr);
    EVO_Mask *specMask = (EVO_Mask *) TR_FindSymbol("SpecTestMask", EV_MASK);
    CHECK(specMask != nullptr);
    if ((specTest != nullptr) && (specMask != nullptr)) {
        specTest -> SetActiveMask(specMask);
        CHECK(specTest -> GetActiveMask() == specMask);
        int num_cats = specTest -> NumberOfCategories();
        CHECK_EQUAL(2, num_cats);
        int num_params = specTest -> NumberOfParameters();
        for (int ii = 0; ii < num_params; ++ii) {
            EVO_Parameter *param = specTest -> GetParameter(ii);
            CHECK(param != nullptr);
            if (param != nullptr) {
                std::string pname = param -> GetName();
                if (pname.substr(0, 3) != "STR") {		// Don't need to hassle with RTV parameters
                    Expr *ee = GetCatExpr(pname.c_str(), 1);	// Pull from Cat1 where everything is defined
                    if (ee != nullptr) {
                        bool found = false;
                        for (int e1 = 0; e1 < sizeof(display_cell_vals)/sizeof(display_cell_vals[0]); ++e1) {
                            if (pname == display_cell_vals[e1][0]) {
                                // ev_ShowExpr,
                                std::string show_expr = ee -> DisplayCell(ev_ShowExpr);
                                CHECK_EQUAL(display_cell_vals[e1][1], show_expr);
                                // ev_ShowValue,
                                std::string show_value = ee -> DisplayCell(ev_ShowValue);
                                CHECK_EQUAL(display_cell_vals[e1][2], show_value);
                                // ev_ShowMultiValue,
                                std::string show_mvalue = ee -> DisplayCell(ev_ShowMultiValue);
                                CHECK_EQUAL(display_cell_vals[e1][3], show_mvalue);
                                // ev_ShowMultiRange,
                                std::string show_mrange = ee -> DisplayCell(ev_ShowMultiRange);
                                CHECK_EQUAL(display_cell_vals[e1][4], show_mrange);
                                // ev_ShowExprName,
                                std::string show_name = ee -> DisplayCell(ev_ShowExprName);
                                CHECK_EQUAL(display_cell_vals[e1][5], show_name);
                                // ev_ShowUnits
                                std::string show_units = ee -> DisplayCell(ev_ShowUnits);
                                CHECK_EQUAL(display_cell_vals[e1][6], show_units);
                                found = true;
                                break;
                            }
                        }
                        CHECK_EQUAL(true, found);
                    }
                }
            }
        }
    }
    char buff[1024];
    std::string expect;
    // Check the standard unit types
    for (int f1 = 0; f1 < sizeof(ExprType::FloatUnitNames)/sizeof(ExprType::FloatUnitNames[0]); ++f1) {
        static int et_vals[] = { 3, -7, 0 };
        if (ExprType::FloatUnitNames[f1] != nullptr) {
            std::string act_unit(ExprType::FloatUnitNames[f1]);
            if ((act_unit == "SCALAR") || (act_unit == "EXPR_ANY_REAL") || (act_unit == "ANY_REAL"))
                act_unit = "";          // These are directives that resolve to no unit string
            else if (act_unit == "C")
                act_unit = "Cel";
            for (int ii = 0; ii < sizeof(et_vals)/sizeof(et_vals[0]); ++ii) {
                sprintf(buff, "%d%s", et_vals[ii], ExprType::FloatUnitNames[f1]);
                Expr ee1(buff);
                ExprFundementalType etype = ee1.GetFundementalType();
                // ev_ShowExpr
                sprintf(buff, "%d%s", et_vals[ii], ExprType::FloatUnitNames[f1]);
                expect = buff;
                CHECK_EQUAL(expect,  ee1.DisplayCell(ev_ShowExpr));
                // ev_ShowValue
                sprintf(buff, "%d%s", et_vals[ii], act_unit.c_str());
                expect = buff;
                CHECK_EQUAL(expect,  ee1.DisplayCell(ev_ShowValue));
                // ev_ShowMultiValue
                sprintf(buff, "%d%s", et_vals[ii], act_unit.c_str());
                expect = buff;
                CHECK_EQUAL(expect,  ee1.DisplayCell(ev_ShowMultiValue));
                // ev_ShowMultiRange
                sprintf(buff, "%d%s", et_vals[ii], act_unit.c_str());
                expect = buff;
                CHECK_EQUAL(expect,  ee1.DisplayCell(ev_ShowMultiValue));
                // ev_ShowExprName
                expect = "shm:0:0:";		// I have not named ee1 above, so it should show SHMNULL, name is tested with Spec Expressions
                CHECK_EQUAL(expect,  ee1.DisplayCell(ev_ShowExprName));
                // ev_ShowUnits
                CHECK_EQUAL(act_unit, ee1.DisplayCell(ev_ShowUnits));
            }
        }
    }
    // Check the custom user types (see PostSetup below)
    int num_user_units = EV_CURTP -> GetNumUserDefinedUnits();
    for (int f2 = 0; f2 < num_user_units; ++f2) {
        UTL_UserDefinedUnit *user_unit = EV_CURTP -> GetUserDefinedUnit(f2);
        if (user_unit != nullptr) {
            sprintf(buff, "11%s", user_unit -> getUnitStr());
            Expr ee1(buff);
            expect = buff;
            // ev_ShowExpr
            CHECK_EQUAL(expect,  ee1.DisplayCell(ev_ShowExpr));
            // ev_ShowValue
            CHECK_EQUAL(expect,  ee1.DisplayCell(ev_ShowValue));
            // ev_ShowMultiValue
            CHECK_EQUAL(expect,  ee1.DisplayCell(ev_ShowMultiValue));
            // ev_ShowMultiRange
            CHECK_EQUAL(expect,  ee1.DisplayCell(ev_ShowMultiValue));
            // ev_ShowExprName
            expect = "shm:0:0:";		// I have not named ee1 above, so it should show SHMNULL
            CHECK_EQUAL(expect,  ee1.DisplayCell(ev_ShowExprName));
            // ev_ShowUnits
            CHECK_EQUAL("", ee1.DisplayCell(ev_ShowUnits));	// Custom units do not show here, probably should
        }
    }
}

// None of this gets to the end user but the behavior makes it to error messaging
TEST(ExprType)
{
    // ExprType is subclass to Expr that deals with all the type knowledge and enforcement. It has a Parse
    // responsibility to resolve propagation of type and operation of type (i.e. Volts / Ohms = Amps). ExprType
    // contains a resolved ExprFundementalType. Each Expression contains multiple ExprType objects for the
    // various stages of operation (Input, Parse, Evaluate, etc).
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_UI);
    // Test using Spec Expressions
    static const char *spec_expr_type_vals[][4] = {
        { "STArr1", "EXPR_ARRAY", "SCALAR[INTEGER]", "SCALAR[INTEGER]" },
        { "STStr", "EXPR_STRING", "STRING", "STRING" },
        { "STObj", "EXPR_OBJECT_REF", "EXPR_OBJECT_REF<LimitStruct>", "OBJECT_REF" },
        { "STV", "EXPR_REAL", "V", "V" },
        { "STs", "EXPR_REAL", "s", "s" },
        { "STI", "EXPR_INTEGER", "INTEGER", "INTEGER" },
        { "STU", "EXPR_UNSIGNED", "UNSIGNED", "UNSIGNED" },
        { "STPin", "EXPR_PIN", "PIN", "PIN" },
        { "STEnum", "EXPR_ENUM", "TM_RESULT:", "TM_RESULT:" },
        { "STArr2", "EXPR_ARRAY", "V[INTEGER]", "V[INTEGER]" },
        { "STArrInv", "EXPR_ARRAY", "SCALAR[INTEGER]", "SCALAR[INTEGER]" },
        { "STStrInv", "EXPR_STRING", "STRING", "STRING" },
        { "STObjInv", "EXPR_OBJECT_REF", "EXPR_OBJECT_REF<Param>", "OBJECT_REF" },
        { "STVInv", "EXPR_REAL", "V", "V" },
        { "STPinInv", "EXPR_PIN", "PIN", "PIN" },
        { "STEnumInv", "EXPR_ENUM", "TM_RESULT:", "TM_RESULT:" },
        { "STLev1s", "EXPR_REAL", "s", "s" },
        { "STLev2s", "EXPR_REAL", "s", "s" },
        { "STLev3s", "EXPR_REAL", "s", "s" },
        { "STLev4s", "EXPR_REAL", "s", "s" },
        { "STLev5s", "EXPR_REAL", "s", "s" },
        { "STLev6s", "EXPR_REAL", "s", "s" },
        { "STLev7s", "EXPR_REAL", "s", "s" },
        { "STMLev1s", "EXPR_REAL", "s", "s" },
        { "STMLev2s", "EXPR_REAL", "s", "s" },
        { "STMLev3s", "EXPR_REAL", "s", "s" },
        { "STxRatio", "EXPR_RATIO", "%", "%" },
        { "STERatio", "EXPR_EXP_RATIO", "octave", "octave" },
        { "STFRatio", "EXPR_FS_RATIO", "%FS", "%FS" },
        { "STDB", "EXPR_DB", "dB", "dB" },
        { "STDBUR", "EXPR_DB_UNKNOWN_REFERENCE", "dBrnC0", "dBrnC0" },
        { "STBool", "EXPR_BOOLEAN", "BOOLEAN", "BOOLEAN" },
        { "STShmptr", "EXPR_SHMPTR", "SHMPTR", "SHMPTR" },
    };
    EVO_Spec *specTest = (EVO_Spec *)TR_FindSymbol("SpecTest", EV_SPEC);
    CHECK(specTest != nullptr);
    EVO_Mask *specMask = (EVO_Mask *) TR_FindSymbol("SpecTestMask", EV_MASK);
    CHECK(specMask != nullptr);
    if ((specTest != nullptr) && (specMask != nullptr)) {
        specTest -> SetActiveMask(specMask);
        CHECK(specTest -> GetActiveMask() == specMask);
        int num_cats = specTest -> NumberOfCategories();
        CHECK_EQUAL(2, num_cats);
        int num_params = specTest -> NumberOfParameters();
        for (int ii = 0; ii < num_params; ++ii) {
            EVO_Parameter *param = specTest -> GetParameter(ii);
            CHECK(param != nullptr);
            if (param != nullptr) {
                std::string pname = param -> GetName();
                if (pname.substr(0, 3) != "STR") {		// Don't need to hassle with RTV parameters
                    Expr *ee = GetCatExpr(pname.c_str(), 1);	// Pull from Cat1 where everything is defined
                    if (ee != nullptr) {
                        bool found = false;
                        for (int e1 = 0; e1 < sizeof(spec_expr_type_vals)/sizeof(spec_expr_type_vals[0]); ++e1) {
                           if (pname == spec_expr_type_vals[e1][0]) {
                               // Input
                               const ExprType &main_type = ee -> GetExprType();
                               CHECK_EQUAL(spec_expr_type_vals[e1][1], FundementalTypeName(main_type.GetType()));
                               CHECK_EQUAL(spec_expr_type_vals[e1][2], main_type.PrintType());
                               CHECK_EQUAL(spec_expr_type_vals[e1][3], main_type.PrintAnyUnit());
                               const ExprType &jam_type = ee -> GetJamType();
                               CHECK_EQUAL(EXPR_NONE, jam_type.GetType());	// The type was not Jammed, should be default
                               CHECK_EQUAL("NONE", jam_type.PrintType());
                               CHECK_EQUAL("NONE", jam_type.PrintAnyUnit());
                               // Parse
                               const ExprType &parse_type = ee -> GetExprTypeParse();
                               CHECK_EQUAL(main_type.GetType(), parse_type.GetType());
                               CHECK_EQUAL(main_type.PrintType(), parse_type.PrintType());
                               CHECK_EQUAL(main_type.PrintAnyUnit(), parse_type.PrintAnyUnit());
                               // Evaluate
                               const ExprType &eval_type = ee -> GetExprTypeEvaluate();
                               CHECK_EQUAL(main_type.GetType(), eval_type.GetType());
                               CHECK_EQUAL(main_type.PrintType(), eval_type.PrintType());
                               CHECK_EQUAL(main_type.PrintAnyUnit(), eval_type.PrintAnyUnit());
                               // FixType (enforcement)
                               int num_fix_types = ee -> GetNumFixedTypes();
                               CHECK_EQUAL(1, num_fix_types);
                               const ExprTypeArray &fix_types = ee -> GetFixedTypes();
                               for (int ii = 0; ii < num_fix_types; ++ii) {
                                   const ExprType *xfix_type = fix_types[ii].dref();
                                   CHECK_EQUAL(main_type.GetType(), xfix_type -> GetType());
                                   CHECK_EQUAL(main_type.PrintType(), xfix_type -> PrintType());
                                   CHECK_EQUAL(main_type.PrintAnyUnit(), xfix_type -> PrintAnyUnit());
                               }   
                               found = true;
                               break;
                            }
                        }
                        CHECK_EQUAL(true, found);
                    }
                }
            }
        }
    }

    // Test floating point units
    char buff[1024];
    std::string expect;
    // Check the standard unit types
    std::set<std::string> not_real_types = { "dBrnC0", "dBm0p", "dBm0C", "dBm0", "dBc", "dBC", "dB", "%FS", "%", "ppm", "octave", "decade" };
    for (int f1 = 0; f1 < sizeof(ExprType::FloatUnitNames)/sizeof(ExprType::FloatUnitNames[0]); ++f1) {
        if (ExprType::FloatUnitNames[f1] != nullptr) {
            std::string unit(ExprType::FloatUnitNames[f1]);
            ExprType et1(ExprType::FloatUnitNames[f1]);
            ExprFundementalType etype = et1.GetType();
            CHECK(etype != EXPR_NONE);
            CHECK(etype != EXPR_ILLEGAL_TYPE);
            CHECK_EQUAL(true, et1.ValidFundementalType()); 
            CHECK_EQUAL(true, et1.HasFloatData()); 
            bool expect = (not_real_types.find(unit) != not_real_types.end()) ? false : true;
            CHECK_EQUAL(expect, et1.IsaRealType()); 
        }
    }
}

// Some of these make it out to user in Expression object access (GetAttributes()) and ExprTool.
// I marked the ones that are currently in the Expression object access. Most of the behavior
// in this TEST is not required for compatibility as long as the result is correct. This test
// is run in EXPR_PROC_EXEC which uses the Lazy mode in support of StoredStates (I don't pay
// the performance price of Evaluate if the Expression value is not asked for). If a new solution
// is much faster for Evaluate, then Lazy versus Eager mode does not matter and can be collapsed. 
TEST(ExprStatusType)
{
    // HELP - It appears that these were deprecated decades ago. The RUN_TIME_VARIANT flag was replaced by a method (Expr::IsRunTimeVariant())
    // because of Spec Parameters. The RTV status can (and does) change as a function of the Mask assignment. With the static flag it broke
    // StoredStates using Spec parameters in typical usage of the MEASURE column. The flags are still here but nobody is setting them. The
    // bad news is I specified the RUN_TIME_VARIANT flag in the Expression object access:
    // RUN_TIME_VARIANT - in Expression object access
    // FIXED_RUNTIME_VARIANT

    // Also appears to be deprecated:
    // COUNT_MARK      (renamed to EXPR_STATUS_SPARE1)
    // VALUE_PROMOTION (renamed to HAS_VALUE_REF)

    // The MARK attributes are used to check for circular loops through the Expression dependencies. They are difficult (and dangerous) to
    // test as these are only used encapsulated in operations. Therefor, I have chosen to not test them.
    // ATTRIBUTE_MARK
    // CYCLE_MARK
    // EVAL_CYCLE_MARK
 
    // This is tested elsewhere and the setup it too high to invest in here. This is all about Privacy for Encrypted test programs (Bronze project)
    // FORCE_PUBLIC_DISPLAY
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_Spec *specTest = (EVO_Spec *)TR_FindSymbol("SpecTest", EV_SPEC);
    CHECK(specTest != nullptr);
    EVO_Mask *specMask = (EVO_Mask *) TR_FindSymbol("SpecTestMask", EV_MASK);
    CHECK(specMask != nullptr);
    if ((specTest != nullptr) && (specMask != nullptr)) {
        specTest -> SetActiveMask(specMask);
        CHECK(specTest -> GetActiveMask() == specMask);
    }
    Expr ee1;
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(JAMMED));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(JAM_ONLY));
    CHECK_EQUAL(true, ee1.IsStatusFlagSet(NEEDS_EVAL));			// incomplete Expr should be dirty
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(VOLATILE_EXPR));
    CHECK_EQUAL(true, ee1.IsStatusFlagSet(NEEDS_PARSE));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(BAD_STRING));		// incomplete Expr should be dirty
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(UNRESOLVED));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(RUN_TIME_VARIANT));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(CYCLE_MARK));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(ATTRIBUTE_MARK));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(EXPR_STATUS_SPARE1));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(FIXED_TYPE));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(OUTPUT_EXPR));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(FORCE_PUBLIC_DISPLAY));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(REDUCIBLE));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(SYSTEM_DEFINED_TYPE));
    CHECK_EQUAL(true, ee1.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE));	// Will clear as soon as a value is computed
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(FIXED_VALUE));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(HAS_POUND));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(LIMITED_PERSISTANCE));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(JAMMED_TYPE));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(JAMMED_TYPE));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(REDUCE_MARK));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(HAS_ASSIGN_TO));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(HAS_VALUE_REF));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(EVAL_CYCLE_MARK));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(DEFINED_MULTI_VALUED));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(MULTI_VALUED));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(INHERITED));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(FIXED_LIMITED_PERSISTANCE));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(SELECTED_SPEC_EXPR));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(USER_SPEC_EXPR));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(FIXED_RUNTIME_VARIANT));

    // Jam Expression - not an Output Expression
    // JAMMED - in Expression object access
    // JAM_ONLY
    // JAMMED_TYPE
    // NEEDS_EVAL - Jam NeedsEval
    // NEEDS_PARSE
    CHECK_EQUAL(true, ee1.SetJamOnly());				// This will make the Expr fail if Change is called on it
    CHECK_EQUAL(true, ee1.IsStatusFlagSet(JAM_ONLY));
    CHECK_EQUAL(false, ee1.Change("1V"));				// This causes error (.err file)
    CHECK_EQUAL(true, ee1.IsStatusFlagSet(JAM_ONLY));			// Make sure Change did not do something wrong
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(JAMMED));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(JAMMED_TYPE));
    ee1.JamType(EXPR_REAL);
    CHECK_EQUAL(true, ee1.IsStatusFlagSet(JAMMED_TYPE));
    CHECK_EQUAL(EXPR_NONE, ee1.GetFundementalType());
    CHECK_EQUAL(EXPR_REAL, ee1.GetJamType().GetType());			// JamType is separate.
    ee1.Jam(1.0);
    CHECK_EQUAL(true, ee1.IsStatusFlagSet(JAMMED));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(NEEDS_PARSE));		// Parse only needed if Change is called?
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(NEEDS_EVAL));		// Evaluate only needed if Parse does something or dependents change
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(NEEDS_PARSE));
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(NEEDS_EVAL));

    // Jam Expression - Output Expression
    // OUTPUT_EXPR - in Expression object access
    // JAMMED - in Expression object access
    // JAM_ONLY
    // JAMMED_TYPE
    // NEEDS_EVAL - Jam NeedsEval
    // NEEDS_PARSE
    Expr ee2;
    ee2.SetOutputExpr();
    CHECK_EQUAL(true, ee2.IsStatusFlagSet(OUTPUT_EXPR));
    CHECK_EQUAL(true, ee2.SetJamOnly());				// This will make the Expr fail if Change is called on it
    CHECK_EQUAL(true, ee2.IsStatusFlagSet(JAM_ONLY));
    CHECK_EQUAL(false, ee2.IsStatusFlagSet(JAMMED));
    CHECK_EQUAL(false, ee2.IsStatusFlagSet(JAMMED_TYPE));
    ee2.JamType(EXPR_REAL);
    CHECK_EQUAL(true, ee2.IsStatusFlagSet(JAMMED_TYPE));
    CHECK_EQUAL(EXPR_NONE, ee2.GetFundementalType());
    CHECK_EQUAL(EXPR_REAL, ee2.GetJamType().GetType());			// JamType is separate.
    ee2.Jam(2.0);
    CHECK_EQUAL(true, ee2.IsStatusFlagSet(JAMMED));
    CHECK_EQUAL(false, ee2.IsStatusFlagSet(NEEDS_PARSE));
    CHECK_EQUAL(false, ee2.IsStatusFlagSet(NEEDS_EVAL));
    CHECK_CLOSE(2.0, ee2.GetValue(), gband);
    CHECK_EQUAL(false, ee2.IsStatusFlagSet(NEEDS_PARSE));
    CHECK_EQUAL(false, ee2.IsStatusFlagSet(NEEDS_EVAL));

    // Jam Expression - Output Expression with #
    // OUTPUT_EXPR - in Expression object access
    // HAS_POUND
    // JAMMED - in Expression object access
    // JAM_ONLY
    // JAMMED_TYPE
    // NEEDS_EVAL - Jam NeedsEval
    // NEEDS_PARSE
    Expr ee3;
    ee3.SetOutputExpr();
    CHECK_EQUAL(true, ee3.IsStatusFlagSet(OUTPUT_EXPR));
    CHECK_EQUAL(true, ee3.Change("#"));
    CHECK_EQUAL(false, ee3.IsStatusFlagSet(NEEDS_PARSE));
    CHECK_EQUAL(true, ee3.IsStatusFlagSet(NEEDS_EVAL));
    CHECK_EQUAL(true, ee3.IsStatusFlagSet(HAS_POUND));
    CHECK_EQUAL(false, ee3.SetJamOnly());				// Change and JamOnly are mutually exclusive
    CHECK_EQUAL(false, ee3.IsStatusFlagSet(JAM_ONLY));
    CHECK_EQUAL(false, ee3.IsStatusFlagSet(JAMMED));
    CHECK_EQUAL(false, ee3.IsStatusFlagSet(JAMMED_TYPE));
    ee3.JamType(EXPR_REAL);
    CHECK_EQUAL(true, ee3.IsStatusFlagSet(JAMMED_TYPE));
    CHECK_EQUAL(EXPR_NONE, ee3.GetFundementalType());
    CHECK_EQUAL(EXPR_REAL, ee3.GetJamType().GetType());			// JamType is separate.
    ee3.Jam(2.0);
    CHECK_EQUAL(true, ee3.IsStatusFlagSet(JAMMED));
    CHECK_EQUAL(false, ee3.IsStatusFlagSet(NEEDS_PARSE));
    CHECK_EQUAL(false, ee3.IsStatusFlagSet(NEEDS_EVAL));
    CHECK_CLOSE(2.0, ee3.GetValue(), gband);
    CHECK_EQUAL(false, ee3.IsStatusFlagSet(NEEDS_PARSE));
    CHECK_EQUAL(false, ee3.IsStatusFlagSet(NEEDS_EVAL));

    // HAS_ASSIGN_TO
    // VOLATILE_EXPR - in Expression object access
    // NEEDS_EVAL
    // NEEDS_PARSE
    // SELECTED_SPEC_EXPR
    // USER_SPEC_EXPR
    // INHERITED
    Expr *strlev1s = GetCatExpr("STRLev1s", EVO_Parameter::MEASURED);	// Use Spec Parameter Measure (RTV)
    Expr *strlev2s = GetCatExpr("STRLev2s", EVO_Parameter::ISELECTED);	// Use Spec Parameter Output
    Expr *stshmptr = GetCatExpr("STShmptr", 1);				// Inherited cell expression
    CHECK(strlev1s != nullptr);
    CHECK(strlev2s != nullptr);
    CHECK(stshmptr != nullptr);
    if ((strlev1s != nullptr) && (strlev2s != nullptr) && (stshmptr != nullptr)) {
        CHECK_EQUAL(false, strlev1s -> IsStatusFlagSet(SELECTED_SPEC_EXPR));
        CHECK_EQUAL(false, strlev1s -> IsStatusFlagSet(USER_SPEC_EXPR));
        CHECK_EQUAL(false, strlev1s -> IsStatusFlagSet(INHERITED));
        CHECK_EQUAL(true, strlev2s -> IsStatusFlagSet(SELECTED_SPEC_EXPR));
        CHECK_EQUAL(true, strlev2s -> IsStatusFlagSet(USER_SPEC_EXPR));
        CHECK_EQUAL(false, strlev2s -> IsStatusFlagSet(INHERITED));
        CHECK_EQUAL(false, stshmptr -> IsStatusFlagSet(SELECTED_SPEC_EXPR));
        CHECK_EQUAL(false, stshmptr -> IsStatusFlagSet(USER_SPEC_EXPR));
        CHECK_EQUAL(true, stshmptr -> IsStatusFlagSet(INHERITED));
        
        ee3.SetOutputExpr();
        ee3.JamType("s");
        ee3.Change("# -> STRLev1s");
        CHECK_EQUAL(false, ee3.IsStatusFlagSet(NEEDS_PARSE));
        CHECK_EQUAL(true, ee3.IsStatusFlagSet(NEEDS_EVAL));
        CHECK_EQUAL(true, ee3.IsStatusFlagSet(HAS_ASSIGN_TO));
        CHECK_EQUAL(true, ee3.IsStatusFlagSet(VOLATILE_EXPR));

        CHECK_EQUAL(true, strlev1s -> IsRunTimeVariant(TRUE));
        CHECK_EQUAL(true, strlev2s -> IsRunTimeVariant(TRUE));

        ee3.Jam(1e-9, EV_CURTP -> GetActiveSites());
        CHECK_CLOSE(34e-9, strlev2s -> GetValue(SITE_1), gband);	// STRLev2s for Cat1 = StrLev1s + 33ns
        CHECK_EQUAL(true, strlev1s -> IsStatusFlagSet(MULTI_VALUED));
        CHECK_EQUAL(true, strlev2s -> IsStatusFlagSet(MULTI_VALUED));

        Expr ee4;
        ee4.Change("STRLev2s");
        CHECK_CLOSE(34e-9, ee4.GetValue(SITE_1), gband);
        CHECK_EQUAL(false, ee4.IsRunTimeVariant());			// By default, IsRunTimeVariant does not go into Specs so this will only be true on VOLATILE_EXPR
        CHECK_EQUAL(true, ee4.IsRunTimeVariant(TRUE));

        Expr ee5;
        ee5.Change("GetTime()");					// The should make a volatile expression
        CHECK_EQUAL(true, ee5.IsStatusFlagSet(VOLATILE_EXPR));
        CHECK_EQUAL(true, ee5.IsRunTimeVariant());
    }


    // FIXED_TYPE - in Expression object access
    // FIXED_VALUE
    // MULTI_VALUED - in Expression object access
    // DEFINED_MULTI_VALUED
    // SYSTEM_DEFAULTED_VALUE - in Expression object access
    // SYSTEM_DEFINED_TYPE
    Expr ee6;
    CHECK_EQUAL(true, ee6.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE));
    CHECK_EQUAL(false, ee6.IsStatusFlagSet(FIXED_TYPE));
    CHECK_EQUAL(false, ee6.IsStatusFlagSet(SYSTEM_DEFINED_TYPE));
    ee6.FixType(EXPR_STRING);
    CHECK_EQUAL(false, ee6.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE));
    CHECK_EQUAL(true, ee6.IsStatusFlagSet(FIXED_TYPE));
    CHECK_EQUAL(false, ee6.IsStatusFlagSet(MULTI_VALUED));
    CHECK_EQUAL(false, ee6.IsStatusFlagSet(SYSTEM_DEFINED_TYPE));
    CHECK_EQUAL(false, ee6.IsStatusFlagSet(FIXED_VALUE));
    CHECK_EQUAL(true, ee6.Change("Site('site1', 'site2', 'site3', 'site4')"));
    ee6.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE | FIXED_VALUE));
    CHECK_EQUAL(true, ee6.IsStatusFlagSet(MULTI_VALUED));
    CHECK_EQUAL(true, ee6.IsStatusFlagSet(SYSTEM_DEFINED_TYPE));
    CHECK_EQUAL(true, ee6.IsStatusFlagSet(FIXED_VALUE));
    
    
    // BAD_STRING - in Expression object access
    Expr ee7("8.3Marks");		// Anything that does not resolve to a valid ExprType
    CHECK_EQUAL(true, ee7.IsStatusFlagSet(BAD_STRING));
    CHECK_EQUAL(EXPR_NONE, ee7.GetFundementalType());
    // UNRESOLVED
    Expr ee8("TestProgData.Mark1");
    CHECK_EQUAL(true, ee8.IsStatusFlagSet(UNRESOLVED));
    CHECK_EQUAL(EXPR_NONE, ee7.GetFundementalType());
    // LIMITED_PERSISTANCE
    // FIXED_LIMITED_PERSISTANCE
    // REDUCE_MARK
    // REDUCIBLE
    BaseSymbol *rt = TR_FindSymbol(EV_TP_RUNTIME_REC_NAME);
    CHECK(rt != nullptr);
    char buff[1024];
    if (rt != nullptr) {
	// Dependents only register if they are in shared memory. Cannot use Expr on stack
        Expr *rtMark1 = new(BASE_SHMINFO) Expr(*rt, EV_CURTP->GetSharedStringTable().Submit (EV_TEST_PROG, "Mark1"));
        Expr *rtMark2 = new(BASE_SHMINFO) Expr(*rt, EV_CURTP->GetSharedStringTable().Submit (EV_TEST_PROG, "Mark2"));
        CHECK(rtMark1 != nullptr);
        CHECK(rtMark2 != nullptr);
        if ((rtMark1 != nullptr) && (rtMark2 != nullptr)) {
            rtMark1 -> SetStatusFlag(FIXED_LIMITED_PERSISTANCE);
            rtMark1 -> Change("1V");
            CHECK_EQUAL(true, rtMark1 -> IsStatusFlagSet(FIXED_LIMITED_PERSISTANCE));
            CHECK_EQUAL(false, rtMark1 -> IsStatusFlagSet(LIMITED_PERSISTANCE));
            
            CHECK_EQUAL(false, rtMark2 -> IsStatusFlagSet(FIXED_LIMITED_PERSISTANCE));
            CHECK_EQUAL(false, rtMark2 -> IsStatusFlagSet(LIMITED_PERSISTANCE));
            sprintf(buff, "%s.Mark1 + 2V", EV_TP_RUNTIME_REC_NAME);
            rtMark2 -> Change(buff);
            CHECK_EQUAL(false, rtMark2 -> IsStatusFlagSet(FIXED_LIMITED_PERSISTANCE));
            CHECK_EQUAL(true, rtMark2 -> IsStatusFlagSet(LIMITED_PERSISTANCE));
            CHECK_CLOSE(3.0, rtMark2 -> GetValue(), gband);

            CHECK_EQUAL(false, rtMark1 -> IsStatusFlagSet(REDUCE_MARK));
            CHECK_EQUAL(false, rtMark2 -> IsStatusFlagSet(REDUCE_MARK));
            rtMark1 -> MarkForReduce();
            CHECK_EQUAL(true, rtMark1 -> IsStatusFlagSet(REDUCE_MARK));
            CHECK_EQUAL(true, rtMark2 -> IsStatusFlagSet(REDUCE_MARK));
            rtMark1 -> UnmarkForReduce();
            CHECK_EQUAL(false, rtMark1 -> IsStatusFlagSet(REDUCE_MARK));
            CHECK_EQUAL(false, rtMark2 -> IsStatusFlagSet(REDUCE_MARK));

            CHECK_EQUAL(false, rtMark1 -> IsStatusFlagSet(REDUCIBLE));
            CHECK_EQUAL(false, rtMark2 -> IsStatusFlagSet(REDUCIBLE));
            rtMark1 -> MarkReducible();
            CHECK_EQUAL(true, rtMark1 -> IsStatusFlagSet(REDUCIBLE));
            CHECK_EQUAL(true, rtMark2 -> IsStatusFlagSet(REDUCIBLE));
            rtMark1 -> UnMarkReducible();
            CHECK_EQUAL(false, rtMark1 -> IsStatusFlagSet(REDUCIBLE));
            CHECK_EQUAL(false, rtMark2 -> IsStatusFlagSet(REDUCIBLE));
        }
    }
}

// The effects of this makes it to the end user but I do not believe the syntax
// makes it to the user. The main use of this feature is to ensure that expressions
// that are shared between instances of shared objects persist only when the instance
// is in context. The main objects that use this feature are per Lot variables, per
// execution variables, and per Testnode / Flownode variables.
TEST(ExprPersistanceType)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_EXEC);
    Expr ee1;
    ee1.JamType("A");
    ee1.SetRunTimeVariant();
    ee1.SetStatusFlag(VOLATILE_EXPR);
    ee1.SetStatusFlag(FIXED_LIMITED_PERSISTANCE);
    ee1.Jam(0.5);
    CHECK_EQUAL(true, ee1.IsStatusFlagSet(FIXED_LIMITED_PERSISTANCE));
    // PERSIST_TEST_OBJECT
    ee1.SetPersistance(PERSIST_TEST_OBJECT);
    CHECK_EQUAL(true, ee1.IsStatusFlagSet(LIMITED_PERSISTANCE));
    CHECK_EQUAL(PERSIST_TEST_OBJECT, ee1.GetPersistance());
    CHECK_CLOSE(0.5, ee1.GetValue(), gband);
    ee1.StrobePersistance(PERSIST_TEST_OBJECT);
    CHECK_CLOSE(TR_NO_FLOAT, ee1.GetValue(), gband);
    // PERSIST_DEVICE
    ee1.SetPersistance(PERSIST_DEVICE);
    ee1.Jam(0.5);
    CHECK_EQUAL(true, ee1.IsStatusFlagSet(LIMITED_PERSISTANCE));
    CHECK_EQUAL(PERSIST_DEVICE, ee1.GetPersistance());
    CHECK_CLOSE(0.5, ee1.GetValue(), gband);
    ee1.StrobePersistance(PERSIST_DEVICE);
    CHECK_CLOSE(TR_NO_FLOAT, ee1.GetValue(), gband);
    // PERSIST_LOT
    ee1.SetPersistance(PERSIST_LOT);
    ee1.Jam(0.5);
    CHECK_EQUAL(true, ee1.IsStatusFlagSet(LIMITED_PERSISTANCE));
    CHECK_EQUAL(PERSIST_LOT, ee1.GetPersistance());
    CHECK_CLOSE(0.5, ee1.GetValue(), gband);
    ee1.StrobePersistance(PERSIST_LOT);
    CHECK_CLOSE(TR_NO_FLOAT, ee1.GetValue(), gband);
    // PERSIST_NONE
    ee1.SetPersistance(PERSIST_NONE);
    ee1.Jam(0.5);
    CHECK_EQUAL(false, ee1.IsStatusFlagSet(LIMITED_PERSISTANCE));
    CHECK_EQUAL(PERSIST_NONE, ee1.GetPersistance());
    CHECK_CLOSE(0.5, ee1.GetValue(), gband);
    ee1.StrobePersistance(PERSIST_TEST_OBJECT);
    ee1.StrobePersistance(PERSIST_DEVICE);
    ee1.StrobePersistance(PERSIST_LOT);
    CHECK_CLOSE(0.5, ee1.GetValue(), gband);
}

// Totally internal - container for the values (both siteless and multsite) and
// is stored in shared memory so it can be seen by all processes in the session.
// ExprValueType stores anything not requiring a constructor in the "f" variable
// which is a double that is unioned with a virtual pointer that is used for passing
// virtual pointers around between routines internal to the Expr class. The objects
// that can be stored in here (and thus not part of the f variable) are ev_ArrayId,
// BaseSymbolPtr (objects), and sm_chrptr (shared memory strings). The accessors
// can be very dangerous as they assume how they were programmed. This is intentional
// as it is internal to Expr and performance is always an issue.
TEST(ExprValueType)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_UI);
    ExprValueType et1;
    CHECK_CLOSE(TR_NO_FLOAT, et1.GetValue(), gband);
    CHECK_EQUAL(true, et1.IsCharPtrNull());
    CHECK_EQUAL(false, et1.MultiSiteEnabled());
    et1.SetMultiSiteFlag(true);
    CHECK_EQUAL(true, et1.MultiSiteEnabled());
    et1.ClearAllFlags();
    CHECK_EQUAL(false, et1.MultiSiteEnabled());
    // double - stored in f
    ExprValueType et2(23.45);
    CHECK_CLOSE(23.45, et2.GetValue(), gband);
    et2.SetValue(-44.3);
    CHECK_CLOSE(-44.3, et2.GetValue(), gband);
    // char pointer - stored in ptr
    std::string str1("ThisIsATest");
    ExprValueType et3(str1.c_str());
    CHECK_EQUAL(false, et3.IsCharPtrNull());
    CHECK_EQUAL(str1.c_str(), et3.GetCharPtr());
    et3.SetCharPtr(NULL);
    CHECK_EQUAL(true, et3.IsCharPtrNull());
    // void pointer - stored in ptr
    ExprValueType et4((void *)str1.c_str());
    CHECK_EQUAL(str1.c_str(), et4.GetTempPtr());
    // double pointer - stored in ptr
    double val1 = 22.3e-3;
    ExprValueType et5(&val1);
    CHECK_EQUAL(&val1, et5.GetFloatPtr());
    CHECK_EQUAL(val1, *et5.GetFloatPtr());
    // int - stored in f
    int ival1 = -73;
    ExprValueType et6(ival1);
    CHECK_EQUAL(ival1, et6.GetIntValue(EXPR_INTEGER));
    // unsigned - stored in f
    unsigned int uval1 = 0xF0000000;
    ExprValueType et7(uval1);
    CHECK_EQUAL(uval1, et7.GetUnsignedValue());
    // PLid (Pattern Label Id) - stored in f
    EV_Plid lid1;
    ExprValueType et8(lid1);
    CHECK_EQUAL(double(lid1), et8.GetValue());
    // ev_ArrayId - stored in array_id (both siteless and multisite)
    Expr ee1("Array(1.0, 2.0, 3.0)");
    ev_ArrayId arr1 = ee1.GetArrayId();
    CHECK_EQUAL(3, arr1.GetNumPoints());
    ExprValueType et9(arr1);
    CHECK(arr1 == et9.GetArrayId());
    CHECK_EQUAL(false, et9.MultiSiteEnabled());
    Expr ee2("Site(Array(1.0, 2.0, 3.0), Array(2.0, 3.0, 4.0), Array(3.0, 4.0, 5.0))");
    ev_ArrayId arr2 = ee2.GetArrayId();
    ExprValueType eta(arr2);
    CHECK(arr2 == eta.GetArrayId());
    CHECK_EQUAL(true, eta.MultiSiteEnabled());
    // sm_chrptr - stored in stringVal
    sm_chrptr str2( "AnotherTest", BASE_SHMINFO );
    ExprValueType etb(str2);
    CHECK_EQUAL(str2.dref(), etb.GetString());
    CHECK_EQUAL(false, etb.IsStringNull());
    etb.SetStringNull();
    CHECK_EQUAL(true, etb.IsStringNull());
    etb.SetString("TestAgain");
    CHECK_EQUAL(false, etb.IsStringNull());
    CHECK_EQUAL("TestAgain", etb.GetString());
    etb.FreeString(); 
    CHECK_EQUAL(true, etb.IsStringNull());
    // BaseSymbol pointer - stored in object
    BaseSymbol *sym1 = TR_FindSymbol("SpecTest", EV_SPEC);
    CHECK(sym1 != nullptr);
    BaseSymbolPtr bsym1(sym1);
    ExprValueType etc(sym1);
    CHECK(bsym1 == etc.GetBaseSymbolPtr());
    CHECK(sym1 == etc.GetBaseSymbolPtr().dref());
    etc.SetBaseSymbolPtr(NULL);
    CHECK(nullptr == etc.GetBaseSymbolPtr().dref());
    etc.SetBaseSymbolPtr(sym1);
    CHECK(bsym1 == etc.GetBaseSymbolPtr());
}

// The behavior of these make it to the end user but not the syntax. 
TEST(Constructors)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_EXEC);			// Object Processor is now in utlrt
    BaseSymbol *rt = TR_FindSymbol(EV_TP_RUNTIME_REC_NAME);	// This is a ReservedWord object stored in the TestProg object to provide Expr namespace for Unison Runtime software
    CHECK(rt != nullptr);
    char buff[1024];
    if (rt != nullptr) {
        std::vector<Expr *> expr_cache;
        int num_expr = EV_CURTP -> GetNumberOfExpressions();
        CHECK_EQUAL(num_expr, Expr::GetNumberOfExpressions());
        // Expr () - anonymous Expr
        Expr *ee1 = new(BASE_SHMINFO) Expr();
        CHECK(ee1 != nullptr);
        if (ee1 != nullptr) {
            expr_cache.push_back(ee1);
            CHECK_EQUAL(++num_expr, Expr::GetNumberOfExpressions());
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(JAMMED));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(JAM_ONLY));
            CHECK_EQUAL(true, ee1 -> IsStatusFlagSet(NEEDS_EVAL));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(VOLATILE_EXPR));
            CHECK_EQUAL(true, ee1 -> IsStatusFlagSet(NEEDS_PARSE));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(BAD_STRING));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(UNRESOLVED));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(RUN_TIME_VARIANT));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(CYCLE_MARK));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(ATTRIBUTE_MARK));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(EXPR_STATUS_SPARE1));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(FIXED_TYPE));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(OUTPUT_EXPR));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(FORCE_PUBLIC_DISPLAY));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(REDUCIBLE));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(SYSTEM_DEFINED_TYPE));
            CHECK_EQUAL(true, ee1 -> IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(FIXED_VALUE));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(HAS_POUND));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(LIMITED_PERSISTANCE));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(JAMMED_TYPE));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(JAMMED_TYPE));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(REDUCE_MARK));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(HAS_ASSIGN_TO));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(HAS_VALUE_REF));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(EVAL_CYCLE_MARK));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(DEFINED_MULTI_VALUED));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(MULTI_VALUED));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(INHERITED));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(FIXED_LIMITED_PERSISTANCE));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(SELECTED_SPEC_EXPR));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(USER_SPEC_EXPR));
            CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(FIXED_RUNTIME_VARIANT));
            CHECK_EQUAL(EXPR_NONE, ee1 -> GetFundementalType());
            CHECK_EQUAL(0, ee1 -> NumNames());			// anonymous configuration
            CHECK_EQUAL("<An Unnamed Expression>", ee1 -> GetName());
            CHECK(nullptr == ee1 -> GetBaseSymbol());
            // SetBasePointer
            ee1 -> SetBasePointer(*rt);
            CHECK(rt == ee1 -> GetBaseSymbol());
            
        }
        // Expr (const char *expression_string) - anonymous Expr
        Expr *ee2 = new(BASE_SHMINFO) Expr("10ms");
        CHECK(ee2 != nullptr);
        if (ee2 != nullptr) {
            expr_cache.push_back(ee2);
            CHECK_EQUAL(++num_expr, Expr::GetNumberOfExpressions());
            CHECK_EQUAL(EXPR_REAL, ee2 -> GetFundementalType());
            CHECK_CLOSE(10e-3, ee2 -> GetValue(), gband);
            CHECK_EQUAL(0, ee2 -> NumNames());			// anonymous configuration
            CHECK_EQUAL("<An Unnamed Expression>", ee2 -> GetName());
            CHECK(nullptr == ee2 -> GetBaseSymbol());
        }
        // Expr(const char *expression_string, const BaseSymbolPtr &base_ptr, const SharedString* s1 = NULL, ... const SharedString* s5 = NULL)
        Expr *ee3 = new(BASE_SHMINFO) Expr("2ms", *rt, SubmitSS("Level1"));
        CHECK(ee3 != nullptr);
        if (ee3 != nullptr) {
            expr_cache.push_back(ee3);
            CHECK_EQUAL(++num_expr, Expr::GetNumberOfExpressions());
            CHECK_EQUAL(EXPR_REAL, ee3 -> GetFundementalType());
            CHECK_CLOSE(2e-3, ee3 -> GetValue(), gband);
            CHECK_EQUAL(1, ee3 -> NumNames());
            sprintf(buff, "%s.Level1", EV_TP_RUNTIME_REC_NAME);
            CHECK_EQUAL(buff, ee3 -> GetName());
            CHECK(rt == ee3 -> GetBaseSymbol());
            Expr *lookup = BaseSymbol::ExprLookup(buff);
            CHECK(lookup == ee3);
        }
    
        // Expr(const BaseSymbolPtr &base_ptr, const SharedString* s1 = NULL, const SharedString* s2 = NULL, ... const SharedString* s5 = NULL)
        Expr *ee4 = new(BASE_SHMINFO) Expr(*rt, SubmitSS("Level1"), SubmitSS("Level2"));
        CHECK(ee4 != nullptr);
        if (ee4 != nullptr) {
            expr_cache.push_back(ee4);
            CHECK_EQUAL(++num_expr, Expr::GetNumberOfExpressions());
            CHECK_EQUAL(EXPR_NONE, ee4 -> GetFundementalType());
            CHECK_EQUAL(1, ee4 -> NumNames());
            sprintf(buff, "%s.Level1.Level2", EV_TP_RUNTIME_REC_NAME);
            CHECK_EQUAL(buff, ee4 -> GetName());
            CHECK(rt == ee4 -> GetBaseSymbol());
            Expr *lookup = BaseSymbol::ExprLookup(buff);
            CHECK(lookup == ee4);
        }
    
        // Expr(const BaseSymbolPtr &base_ptr, const char* file, int line)
        Expr *ee5 = new(BASE_SHMINFO) Expr(*rt, __FILE__, __LINE__);
        CHECK(ee5 != nullptr);
        if (ee5 != nullptr) {
            expr_cache.push_back(ee5);
            CHECK_EQUAL(++num_expr, Expr::GetNumberOfExpressions());
            CHECK_EQUAL(EXPR_NONE, ee5 -> GetFundementalType());
            CHECK_EQUAL(0, ee5 -> NumNames());
            sprintf(buff, "Unnamed expression in %s", EV_TP_RUNTIME_REC_NAME);
            CHECK_EQUAL(buff, ee5 -> GetName());
            CHECK(rt == ee5 -> GetBaseSymbol());
        }
    
        // Expr(const Expr &, const BaseSymbolPtr &base_ptr, const SharedString* s1=NULL, ... const SharedString* s5=NULL)
        Expr *ee6 = new(BASE_SHMINFO) Expr(*ee2, *rt, SubmitSS("Level1"), SubmitSS("Level2"), SubmitSS("Level3"));
        CHECK(ee6 != nullptr);
        if (ee6 != nullptr) {
            expr_cache.push_back(ee6);
            CHECK_EQUAL(++num_expr, Expr::GetNumberOfExpressions());
            CHECK_EQUAL(EXPR_REAL, ee6 -> GetFundementalType());
            CHECK_CLOSE(10e-3, ee6 -> GetValue(), gband);
            CHECK_EQUAL(1, ee6 -> NumNames());
            sprintf(buff, "%s.Level1.Level2.Level3", EV_TP_RUNTIME_REC_NAME);
            CHECK_EQUAL(buff, ee6 -> GetName());
            CHECK(rt == ee6 -> GetBaseSymbol());
            Expr *lookup = BaseSymbol::ExprLookup(buff);
            CHECK(lookup == ee6);
        }
    
        // Expr(const Expr&, const BaseSymbolPtr&,const char* file, int line)
        Expr *ee7 = new(BASE_SHMINFO) Expr(*ee2, *rt, __FILE__, __LINE__);
        CHECK(ee7 != nullptr);
        if (ee7 != nullptr) {
            expr_cache.push_back(ee7);
            CHECK_EQUAL(++num_expr, Expr::GetNumberOfExpressions());
            CHECK_EQUAL(EXPR_REAL, ee7 -> GetFundementalType());
            CHECK_CLOSE(10e-3, ee7 -> GetValue(), gband);
            CHECK_EQUAL(0, ee7 -> NumNames());
            sprintf(buff, "Unnamed expression in %s", EV_TP_RUNTIME_REC_NAME);
            CHECK_EQUAL(buff, ee7 -> GetName());
            CHECK(rt == ee7 -> GetBaseSymbol());
        }
    
        // Expr(Expr &userExpr, Expr &patExpr, const BaseSymbolPtr &base_ptr = BaseSymbolPtr::SHMNULL(), const SharedString* s1=NULL, ... const SharedString* s5=NULL)
        Expr *ee8 = new(BASE_SHMINFO) Expr(*ee2, *ee3, *rt, SubmitSS("Level1"), SubmitSS("Level2"), SubmitSS("Level3"), SubmitSS("Level4"));
        CHECK(ee8 != nullptr);
        if (ee8 != nullptr) {
            expr_cache.push_back(ee8);
            CHECK_EQUAL(++num_expr, Expr::GetNumberOfExpressions());
            CHECK_EQUAL(EXPR_REAL, ee8 -> GetFundementalType());
            CHECK_CLOSE(1.0, ee8 -> GetValue(), gband);		// HELP? This should be 10ms (value of ee2) - not sure this is used in Unison 
                                                                // This happens because the Expr constructor is adding a F_CONST node with a 
                                                                // value of 1.0 as the first expr in the skip function: skip(1.0, userExpr, patExpr)
            CHECK_EQUAL(1, ee8 -> NumNames());
            sprintf(buff, "%s.Level1.Level2.Level3.Level4", EV_TP_RUNTIME_REC_NAME);
            CHECK_EQUAL(buff, ee8 -> GetName());
            CHECK_EQUAL(buff, ee8 -> GetLastAliasName());
            CHECK(rt == ee8 -> GetBaseSymbol());
            Expr *lookup = BaseSymbol::ExprLookup(buff);
            CHECK(lookup == ee8);
            // ReName
            char buff2[1024];
            CHECK_EQUAL(true, ee8 -> ReName(*rt, SubmitSS("Level1"), SubmitSS("Level2"), SubmitSS("Level3"), SubmitSS("Level4"), SubmitSS("Level5")));
            sprintf(buff2, "%s.Level1.Level2.Level3.Level4.Level5", EV_TP_RUNTIME_REC_NAME);
            CHECK_EQUAL(1, ee8 -> NumNames());
            CHECK_EQUAL(buff2, ee8 -> GetName());
            CHECK_EQUAL(buff2, ee8 -> GetLastAliasName());
            CHECK(rt == ee8 -> GetBaseSymbol());
            lookup = BaseSymbol::ExprLookup(buff);
            CHECK(lookup == nullptr);
            lookup = BaseSymbol::ExprLookup(buff2);
            CHECK(lookup == ee8);
            ee8 -> SetAlias(SubmitSS("Level1"), SubmitSS("Level2"), SubmitSS("Level3"), SubmitSS("Level4"));
            CHECK_EQUAL(3, ee8 -> NumNames());
            lookup = BaseSymbol::ExprLookup(buff);
            CHECK(lookup == ee8);
            CHECK_EQUAL(buff, ee8 -> GetLastAliasName());
        }
        // Expr (const Expr &) 
        Expr *ee9 = new(BASE_SHMINFO) Expr(*ee2);
        CHECK(ee9 != nullptr);
        if (ee9 != nullptr) {
            expr_cache.push_back(ee9);
            CHECK_EQUAL(++num_expr, Expr::GetNumberOfExpressions());
            CHECK_EQUAL(EXPR_REAL, ee9 -> GetFundementalType());
            CHECK_CLOSE(10e-3, ee9 -> GetValue(), gband);
            CHECK_EQUAL(0, ee9 -> NumNames());			// anonymous configuration
            CHECK_EQUAL("<An Unnamed Expression>", ee9 -> GetName());
            CHECK(nullptr == ee9 -> GetBaseSymbol());
        // Expr& operator = (const Expr &)
            *ee9 = *ee3;
            CHECK_EQUAL(EXPR_REAL, ee9 -> GetFundementalType());
            CHECK_CLOSE(2e-3, ee9 -> GetValue(), gband);
            CHECK_EQUAL(0, ee9 -> NumNames());			// anonymous configuration
            CHECK_EQUAL("<An Unnamed Expression>", ee9 -> GetName());
            CHECK(nullptr == ee9 -> GetBaseSymbol());
        }
    
        // ~Expr ()
        for (int ii = expr_cache.size() - 1; ii >= 0; --ii) {
            if (expr_cache[ii] != nullptr) {
                delete expr_cache[ii];
                CHECK_EQUAL(--num_expr, Expr::GetNumberOfExpressions());
            }
        }
        CHECK_EQUAL(num_expr, Expr::GetNumberOfExpressions());
    }
}

// The behavior of JamString is in the use model but not the syntax
TEST(JamString)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_EXEC);

    // JamString(const char *string, ev_SiteNumber sn)
    Expr ee1("'str1'");			// Siteless expression
    CHECK_EQUAL("str1", ee1.GetValue(NATURAL_FORMAT));
    ee1.JamString("str2");		// uses ev_AllSites by default
    CHECK_EQUAL("str2", ee1.GetValue(NATURAL_FORMAT));
    ee1.UnJam();
    CHECK_EQUAL("str1", ee1.GetValue(NATURAL_FORMAT));

    Expr ee2("Site('str1')");		// multisite Expr
    ee2.JamString("str1");		// The transition from non jammed to jammed sets all unused sites to TR_NO_FLOAT
    const ev_SiteNumber *site_list = nullptr;
    for (site_list = EV_CURTP -> GetActiveSites().GetSiteList(); *site_list != ev_NoSite; site_list++)
        if ((*site_list == SITE_2) || (*site_list == SITE_5))
            ee2.JamString("str2", *site_list);
    for (site_list = EV_CURTP -> GetActiveSites().GetSiteList(); *site_list != ev_NoSite; site_list++) {
        if ((*site_list == SITE_2) || (*site_list == SITE_5)) {
            CHECK_EQUAL("str2", ee2.GetValue(NATURAL_FORMAT, 0, *site_list));
        }
        else {
            CHECK_EQUAL("str1", ee2.GetValue(NATURAL_FORMAT, 0, *site_list));
        }
    }
    ee2.UnJam();
    for (site_list = EV_CURTP -> GetActiveSites().GetSiteList(); *site_list != ev_NoSite; site_list++) {
        CHECK_EQUAL("str1", ee2.GetValue(NATURAL_FORMAT, 0, *site_list));
    }
    // JamString(const char*, const ev_SiteInfo& sites)
    ev_multi_str mstr;
    ev_SiteInfo info1(EV_CURTP -> GetActiveSites());
    info1.RemoveSite(SITE_1);
    info1.RemoveSite(SITE_7);
    ee2.JamString("str3", info1);
    for (site_list = EV_CURTP -> GetActiveSites().GetSiteList(); *site_list != ev_NoSite; site_list++) {
        if ((*site_list == SITE_1) || (*site_list == SITE_7)) {
            CHECK_EQUAL("str1", ee2.GetValue(NATURAL_FORMAT, 0, *site_list));
            mstr[*site_list] = "str4";
        }
        else {
            CHECK_EQUAL("str3", ee2.GetValue(NATURAL_FORMAT, 0, *site_list));
            mstr[*site_list] = "str5";
        }
    }
    ee2.UnJam();
    for (site_list = EV_CURTP -> GetActiveSites().GetSiteList(); *site_list != ev_NoSite; site_list++) {
       CHECK_EQUAL("str1", ee2.GetValue(NATURAL_FORMAT, 0, *site_list));
    }
    // JamString(const ev_multi_str& the_str, const ev_SiteInfo& the_site 
    Expr ee3("Site('str6')");
    ee3.JamString(mstr, EV_CURTP -> GetActiveSites());
    for (site_list = EV_CURTP -> GetActiveSites().GetSiteList(); *site_list != ev_NoSite; site_list++) {
        if ((*site_list == SITE_1) || (*site_list == SITE_7)) {
            CHECK_EQUAL("str4", ee3.GetValue(NATURAL_FORMAT, 0, *site_list));
        }
        else {
            CHECK_EQUAL("str5", ee3.GetValue(NATURAL_FORMAT, 0, *site_list));
        }
    }
    ee3.UnJam();
    for (site_list = EV_CURTP -> GetActiveSites().GetSiteList(); *site_list != ev_NoSite; site_list++) {
       CHECK_EQUAL("str6", ee3.GetValue(NATURAL_FORMAT, 0, *site_list));
    }
}

// Used by Expression object access (GetInputString())
TEST(GetString)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_UI);
    std::string str1("100us");
    Expr ee1(str1.c_str());
    CHECK_EQUAL(str1, ee1.GetString());
    str1 = "Site(Array(1.0, 2.0, 3.0), Array(2.0, 3.0, 4.0), Array(3.0, 4.0, 5.0))";
    Expr ee2(str1.c_str());
    CHECK_EQUAL(str1, ee2.GetString());
}

// The effects of this make it to the end user but not the code. The behavior of
// IsScalar for EXPR_REAL is that the value does not have any exponents. The 
// behavior of IsIntegerScalar for EXPR_INTENGER and EXPR_UNSIGNED is that it
// does not have any exponents and that when the value is cast to an integer,
// it is equal to the double value. This solution is because all integers are
// stored as a double in the ExprValueType.
TEST(IsScalar)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_UI);
    // IsScalar
    // IsIntegerScalar
    Expr ee1;
    ee1.FixType(EXPR_REAL);
    ee1.Change("1.0");
    CHECK_EQUAL(true, ee1.IsScalar());
    CHECK_EQUAL(true, ee1.IsIntegerScalar());
    ee1.Change("2.34565");
    CHECK_EQUAL(true, ee1.IsScalar());
    CHECK_EQUAL(false, ee1.IsIntegerScalar());
    ee1.Change("1e-3");
    CHECK_EQUAL(true, ee1.IsScalar());
    CHECK_EQUAL(false, ee1.IsIntegerScalar());
    ee1.Change("1e3");
    CHECK_EQUAL(true, ee1.IsScalar());
    CHECK_EQUAL(true, ee1.IsIntegerScalar());
    Expr ee2;
    ee2.FixType(EXPR_INTEGER);
    ee2.Change("11");
    CHECK_EQUAL(true, ee2.IsScalar());
    CHECK_EQUAL(true, ee2.IsIntegerScalar());
    CHECK_EQUAL(true, ev_IsUnsigned(ee2.GetValue()));
    ee2.Change("-13");
    CHECK_EQUAL(true, ee2.IsScalar());
    CHECK_EQUAL(true, ee2.IsIntegerScalar());
    CHECK_EQUAL(false, ev_IsUnsigned(ee2.GetValue()));
    ee2.Change("0xFF555123");
    CHECK_EQUAL(true, ee2.IsScalar());			// true because type is EXPR_INTEGER
    CHECK_EQUAL(false, ee2.IsIntegerScalar());
    CHECK_EQUAL(true, ev_IsUnsigned(ee2.GetValue()));
    Expr ee3;
    ee3.FixType(EXPR_UNSIGNED);
    ee3.Change("13");
    CHECK_EQUAL(true, ee3.IsScalar());
    CHECK_EQUAL(true, ee3.IsIntegerScalar());
    CHECK_EQUAL(true, ev_IsUnsigned(ee3.GetValue()));
    ee3.Change("0xFF555123");
    CHECK_EQUAL(true, ee3.IsScalar());
    CHECK_EQUAL(false, ee3.IsIntegerScalar());		// HELP. Need an IsUnsignedScalar method - this behavior is correct for Integer
    CHECK_EQUAL(true, ev_IsUnsigned(ee3.GetValue()));
    ee3.Change("-11");
    CHECK_EQUAL(true, ee3.IsScalar());			// true because type is EXPR_UNSIGNED
    CHECK_EQUAL(true, ee3.IsIntegerScalar());		// HELP. Need an IsUnsignedScalar method - this behavior is correct for IsInteger
    CHECK_EQUAL(false, ev_IsUnsigned(ee3.GetValue()));
}

// These services are used by the GUI tools. They provide a programmic
// way for the GUI tool to isolate on an Expr and see all the attributes
// of that Expr including it's Ancesstors and Decendents that are in the
// same pool of Expr (typically shown in the same GUI tool).
// From my perspective, there are two groups of the ExprAttributeType, a 
// control group used to show information outside the Expression and a
// test group used to show information inside the Expr.


TEST(ExprAttributeTypeServices)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_UI);
    std::vector<std::pair<std::string, Expr *> > params;
    EVO_Spec *specTest = (EVO_Spec *)TR_FindSymbol("SpecTest", EV_SPEC);
    CHECK(specTest != nullptr);
    EVO_Mask *specMask = (EVO_Mask *) TR_FindSymbol("SpecTestMask", EV_MASK);
    CHECK(specMask != nullptr);
    if ((specTest != nullptr) && (specMask != nullptr)) {
        specTest -> SetActiveMask(specMask);
        CHECK(specTest -> GetActiveMask() == specMask);
        int num_cats = specTest -> NumberOfCategories();
        CHECK_EQUAL(2, num_cats);
        int num_params = specTest -> NumberOfParameters();
        for (int l1 = 0; l1 < num_params; ++l1) {
            EVO_Parameter *param = specTest -> GetParameter(l1);
            if (param != nullptr) {
                std::string pname = param -> GetName();
                if (pname.substr(0, 6) == "STMLev") {
                    Expr *ee = GetCatExpr(pname.c_str(), 1);
                    if (ee != nullptr) {
                        params.push_back(make_pair(ee -> GetName(), ee));
                    }
                }
            }
        }
    }
    BaseSymbol *rt = TR_FindSymbol(EV_TP_RUNTIME_REC_NAME);
    Expr *ee1 = new(BASE_SHMINFO) Expr("skip(GetTime(), STLev1s)", *rt, SubmitSS("GetTime1"));
    if (ee1 != nullptr)
        params.push_back(std::make_pair(ee1 -> GetName(), ee1));
    Expr *ee2 = new(BASE_SHMINFO) Expr("", *rt, SubmitSS("Jams"));
    if (ee2 != nullptr) {
        ee2 -> FixType("V");
        ee2 -> SetJamOnly();
        ee2 -> Jam(1.2);
        params.push_back(std::make_pair(ee2 -> GetName(), ee2));
    }
    Expr *ee3 = new(BASE_SHMINFO) Expr("20x3y3aas", *rt, SubmitSS("Error"));
    if (ee3 != nullptr)
        params.push_back(std::make_pair(ee3 -> GetName(), ee3));
    Expr *ee4 = new(BASE_SHMINFO) Expr("Site(1ns,2ns,3ns,4ns)", *rt, SubmitSS("DefMulti"));
    if (ee4 != nullptr) {
        ee4 -> SetStatusFlag(DEFINED_MULTI_VALUED);
        params.push_back(std::make_pair(ee4 -> GetName(), ee4));
    }
    char buff[1024];
    sprintf(buff, "%s.DefMulti+12ns", EV_TP_RUNTIME_REC_NAME);
    Expr *ee5 = new(BASE_SHMINFO) Expr(buff, *rt, SubmitSS("Dec1"));
    if (ee5 != nullptr)
        params.push_back(std::make_pair(ee5 -> GetName(), ee5));
    

    static ExprAttributeType test_attrs[] = { EXPR_JAMMED, EXPR_ERROR, EXPR_VOLATILE_EXPR, EXPR_RUN_TIME_VARIANT, EXPR_CONSTANT, EXPR_RESOLVED, EXPR_UNPARSED, 
                                              EXPR_RUN_TIME_INVARIANT, EXPR_JAM_ONLY, EXPR_MULTI_VALUED, EXPR_DEFINED_MULTI_VALUED };
    static ExprAttributeType control_attrs[] = { EXPR_DESCENDENTS, EXPR_ANCESTORS, EXPR_TOOL_EXPR };
    CHECK(params.size() > 0);
    if (params.size() > 1) {
        int p1 = 0;
        static const char *expr_decs[][3] = {
            { "STMLev1s.Typ.Cat2", "STMLev2s.Typ.Cat2", "STMLev3s.Typ.Cat2" },
            { "STMLev2s.Typ.Cat2", "STMLev3s.Typ.Cat2", "" },
            { "STMLev3s.Typ.Cat2", "", "" },
            { "evRT.GetTime1", "", "" },
            { "evRT.Jams", "", "" },
            { "evRT.Error", "", "" },
            { "evRT.DefMulti", "evRT.Dec1", "" },
            { "evRT.Dec1", "", "" },
        };
        int num_expr_recs = sizeof(expr_decs)/sizeof(expr_decs[0]);
        for (p1 = 0; p1 < params.size(); ++p1) {
            params[p1].second -> SetAttribute(EXPR_DESCENDENTS);
            int loc = 0;
            for (loc = 0; loc < num_expr_recs; ++loc)
                if (params[p1].first == expr_decs[loc][0])
                    break;
            CHECK(loc < num_expr_recs);
            if (loc < num_expr_recs) {
                for (int p2 = 0; p2 < params.size(); ++p2) {
                    if (params[p2].second -> IsAttributeSet()) {
                        CHECK((params[p2].first == expr_decs[loc][1]) || (params[p2].first == expr_decs[loc][2]));
                    }
                    else {
                        CHECK((params[p2].first != expr_decs[loc][1]) || (params[p2].first != expr_decs[loc][2]));
                    }
                }
            }
            params[p1].second -> ResetAttribute(FALSE);
        }
        for (p1 = 0; p1 < params.size(); ++p1) {
            params[p1].second -> SetAttribute(EXPR_TOOL_EXPR);
            CHECK_EQUAL(true, params[p1].second -> IsAttributeSet());
            for (int p2 = 0; p2 < params.size(); ++p2) {
                if (p2 != p1) {
                     CHECK_EQUAL(false, params[p2].second -> IsAttributeSet());
                }
            }
            params[p1].second -> ResetAttribute(FALSE);
        }
        static const char *expr_ancs[][3] = {
            { "STMLev1s.Typ.Cat2", "", "" },
            { "STMLev2s.Typ.Cat2", "", "" },
            { "STMLev3s.Typ.Cat2", "", "" },
            { "evRT.GetTime1", "", "" },
            { "evRT.Jams", "", "" },
            { "evRT.Error", "", "" },
            { "evRT.DefMulti", "", "" },
            { "evRT.Dec1", "evRT.DefMulti", "" },
        };
        for (p1 = 0; p1 < params.size(); ++p1) {
            params[p1].second -> SetAttribute(EXPR_ANCESTORS);
            int loc = 0;
            for (loc = 0; loc < num_expr_recs; ++loc)
                if (params[p1].first == expr_ancs[loc][0])
                    break;
            CHECK(loc < num_expr_recs);
            if (loc < num_expr_recs) {
                for (int p2 = 0; p2 < params.size(); ++p2) {
                    if (params[p2].second -> IsAttributeSet()) {
                        CHECK((params[p2].first == expr_ancs[loc][1]) || (params[p2].first == expr_ancs[loc][2]));
                    }
                    else {
                        CHECK((params[p2].first != expr_ancs[loc][1]) || (params[p2].first != expr_ancs[loc][2]));
                    }
                }
            }
            params[p1].second -> ResetAttribute(FALSE);
        }
    
        struct utl_ui_attribute_struct {
            ExprAttributeType attr;
            const char *names[8];
        };
        static const utl_ui_attribute_struct attrs[] = {
            { EXPR_JAMMED, {  "evRT.Jams", "", "", "", "", "", "", "" } },
            { EXPR_ERROR, {  "evRT.Error", "", "", "", "", "", "", "" } },
            { EXPR_VOLATILE_EXPR, {  "evRT.GetTime1", "", "", "", "", "", "", "" } },
            { EXPR_RUN_TIME_VARIANT, {  "evRT.GetTime1", "", "", "", "", "", "", "" } },
            { EXPR_CONSTANT, {  "STMLev1s.Typ.Cat2",  "STMLev2s.Typ.Cat2",  "STMLev3s.Typ.Cat2",  "evRT.Jams",  "evRT.DefMulti",  "evRT.Dec1", "", "" } },
            { EXPR_RESOLVED, {  "STMLev1s.Typ.Cat2",  "STMLev2s.Typ.Cat2",  "STMLev3s.Typ.Cat2",  "evRT.GetTime1",  "evRT.Jams",  "evRT.DefMulti",  "evRT.Dec1", "" } },
            { EXPR_UNPARSED, {  "evRT.Error", "", "", "", "", "", "", "" } },
            { EXPR_RUN_TIME_INVARIANT, {  "STMLev1s.Typ.Cat2",  "STMLev2s.Typ.Cat2",  "STMLev3s.Typ.Cat2",  "evRT.Jams",  "evRT.Error",  "evRT.DefMulti",  "evRT.Dec1", "" } },
            { EXPR_JAM_ONLY, {  "evRT.Jams", "", "", "", "", "", "", "" } },
            { EXPR_MULTI_VALUED, {  "STMLev1s.Typ.Cat2",  "STMLev2s.Typ.Cat2",  "STMLev3s.Typ.Cat2",  "evRT.DefMulti",  "evRT.Dec1", "", "", "" } },
            { EXPR_DEFINED_MULTI_VALUED, {  "evRT.DefMulti", "", "", "", "", "", "", "" } },
        };
        for (int ai = 0; ai < sizeof(attrs)/sizeof(attrs[0]); ++ai) {
            params[0].second -> SetAttribute(attrs[ai].attr);
            bool found = false;
            for (p1 = 0; p1 < params.size(); ++p1) {
                int nfound = 0;
                for (int p2 = 0; p2 < sizeof(attrs[0].names)/sizeof(attrs[0].names[0]); ++p2)
                    if (attrs[ai].names[p2] == params[p1].first)
                        nfound++;
                if (params[p1].second -> IsAttributeSet()) {
                    CHECK_EQUAL(1, nfound);
                }
                else {
                    CHECK_EQUAL(0, nfound);
                }
            }
            params[0].second -> ResetAttribute(FALSE);
        }
	// Cleanup
        if (ee1 != nullptr)
	    delete ee1;
        if (ee2 != nullptr)
	    delete ee2;
        if (ee3 != nullptr)
	    delete ee3;
        if (ee4 != nullptr)
	    delete ee4;
        if (ee5 != nullptr)
	    delete ee5;
    }
}

// The inherit feature is part of the Spec, WaveformTable, and Test use model. 
TEST(InheritServices)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_UI);
    // Basic Spec operation was tested above in the StatusFlag TEST
    // This will test just the Expr Inherit feature
    BaseSymbol *rt = TR_FindSymbol(EV_TP_RUNTIME_REC_NAME);
    Expr *ee1 = new(BASE_SHMINFO) Expr("", *rt, SubmitSS("ee1"));
    CHECK(ee1 != nullptr);
    Expr *ee2 = new(BASE_SHMINFO) Expr("", *rt, SubmitSS("ee2"));
    CHECK(ee2 != nullptr);
    Expr *ee3 = new(BASE_SHMINFO) Expr("", *rt, SubmitSS("ee3"));
    CHECK(ee3 != nullptr);
    Expr *ee4 = new(BASE_SHMINFO) Expr("", *rt, SubmitSS("ee4"));
    CHECK(ee4 != nullptr);
    if ((ee1 != nullptr) && (ee2 != nullptr) && (ee3 != nullptr) && (ee4 != nullptr)) {
        CHECK_EQUAL(false, ee1 -> IsInherited());
        CHECK_EQUAL(false, ee2 -> IsInherited());
        CHECK_EQUAL(false, ee3 -> IsInherited());
        CHECK_EQUAL(false, ee4 -> IsInherited());
        CHECK_EQUAL(true, ee1 -> IsValueLocal());
        CHECK_EQUAL(true, ee2 -> IsValueLocal());
        CHECK_EQUAL(true, ee3 -> IsValueLocal());
        CHECK_EQUAL(true, ee4 -> IsValueLocal());
        CHECK_EQUAL(0, ee1 -> NumInheritsFromMe());
        CHECK_EQUAL(0, ee2 -> NumInheritsFromMe());
        CHECK_EQUAL(0, ee3 -> NumInheritsFromMe());
        CHECK_EQUAL(0, ee4 -> NumInheritsFromMe());

        CHECK_EQUAL(true, ee1 -> Change("1V"));
        ee4 -> Inherit(ee3);
        ee3 -> Inherit(ee2);
        ee2 -> Inherit(ee1);
        CHECK_EQUAL(1, ee1 -> NumInheritsFromMe());
        CHECK_EQUAL(ee2, ee1 -> GetInheritsFromMe(0));
        CHECK_EQUAL(1, ee2 -> NumInheritsFromMe());
        CHECK_EQUAL(ee3, ee2 -> GetInheritsFromMe(0));
        CHECK_EQUAL(1, ee3 -> NumInheritsFromMe());
        CHECK_EQUAL(ee4, ee3 -> GetInheritsFromMe(0));
        CHECK_EQUAL(0, ee4 -> NumInheritsFromMe());
        CHECK_EQUAL(false, ee1 -> IsInherited());
        CHECK_EQUAL(true, ee2 -> IsInherited());
        CHECK_EQUAL(true, ee3 -> IsInherited());
        CHECK_EQUAL(true, ee4 -> IsInherited());
        CHECK(nullptr == ee1 -> GetInheritsFrom());
        CHECK_EQUAL(ee1, ee2 -> GetInheritsFrom());
        CHECK_EQUAL(ee2, ee3 -> GetInheritsFrom());
        CHECK_EQUAL(ee3, ee4 -> GetInheritsFrom());
        CHECK_EQUAL(true, ee1 -> IsValueLocal());
        CHECK_EQUAL(false, ee2 -> IsValueLocal());
        CHECK_EQUAL(false, ee3 -> IsValueLocal());
        CHECK_EQUAL(false, ee4 -> IsValueLocal());
        CHECK_CLOSE(1.0, ee1 -> GetValue(), gband);
        CHECK_CLOSE(1.0, ee2 -> GetValue(), gband);
        CHECK_CLOSE(1.0, ee3 -> GetValue(), gband);
        CHECK_CLOSE(1.0, ee4 -> GetValue(), gband);

        ee4 -> MakeInheritedValueLocal();
        CHECK_EQUAL(true, ee4 -> IsValueLocal());
        ee4 -> Change("2V");
        CHECK_CLOSE(2.0, ee4 -> GetValue(), gband);
    }
    // Cleanup
    if (ee4 != nullptr)
        delete ee4;
    if (ee3 != nullptr)
        delete ee3;
    if (ee2 != nullptr)
        delete ee2;
    if (ee1 != nullptr)
        delete ee1;
    
}

// The behavior is seen by the user in the Variance features but I
// do not believe the user directly uses this.
// The SaveSate will capture the input string, the Jammed state,
// and if Jammed, the Jammed value. It is assumed the that caller will use
// Jam to update the Expr. The RestoreState will check if the saved state
// was Jammed and if so, Jam over the top of the caller's Jam, otherwise
// it will UnJam the Expr.
TEST(SaveRestoreState)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_EXEC);
    BaseSymbol *rt = TR_FindSymbol(EV_TP_RUNTIME_REC_NAME);
    Expr *ee1 = new(BASE_SHMINFO) Expr("250ns", *rt, SubmitSS("SomeTimeVal1"));
    CHECK(ee1 != nullptr);
    if (ee1 != nullptr) {
        CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(JAMMED));
        CHECK_CLOSE(250e-9, ee1 -> GetValue(), gband);

        ev_ExprSaveDataPtr save1 = ee1 -> SaveState(BASE_SHMINFO);
        ee1 -> Jam(300e-9);
        CHECK_EQUAL(true, ee1 -> IsStatusFlagSet(JAMMED));
        CHECK_CLOSE(300e-9, ee1 -> GetValue(), gband);

        ee1 -> RestoreState(save1);
        CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(JAMMED));
        CHECK_CLOSE(250e-9, ee1 -> GetValue(), gband);

        ee1 -> Jam(350e-9);
        CHECK_EQUAL(true, ee1 -> IsStatusFlagSet(JAMMED));
        CHECK_CLOSE(350e-9, ee1 -> GetValue(), gband);

        ev_ExprSaveDataPtr save2 = ee1 -> SaveState(BASE_SHMINFO);
        ee1 -> Jam(300e-9);
        CHECK_EQUAL(true, ee1 -> IsStatusFlagSet(JAMMED));
        CHECK_CLOSE(300e-9, ee1 -> GetValue(), gband);

        ee1 -> RestoreState(save2);
        CHECK_EQUAL(true, ee1 -> IsStatusFlagSet(JAMMED));
        CHECK_CLOSE(350e-9, ee1 -> GetValue(), gband);

        ee1 -> UnJam();
        CHECK_EQUAL(false, ee1 -> IsStatusFlagSet(JAMMED));
        CHECK_CLOSE(250e-9, ee1 -> GetValue(), gband);
    }

    if (ee1 != NULL)
         delete ee1;
}

// Used for internal purposes
TEST(MiscServices)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_UI);
    // ExprLookup
    // GetExprString
    Expr *ee1 = Expr::ExprLookup("DcLevels.Vih.Dig");
    CHECK(ee1 != nullptr);
    Expr *ee2 = Expr::ExprLookup("AllIns");
    CHECK(ee2 != nullptr);
    if ((ee1 != nullptr) && (ee2 != nullptr)) {
         CHECK_EQUAL("Vih", ee1 -> GetExprString(ee1 -> GetFundementalType()));
         CHECK_EQUAL("AllIns", ee2 -> GetExprString(ee2 -> GetFundementalType()));
    }
}

// Used to identify if the uniqueness of an Expr. It creates a string
// based on the RPN but it walks all the Ancestors up to the entry into
// any Parameter objects. The PWT (digital use model) uses this to do
// compression of resources which is very important. This is also used
// for the Expression::SameComposition() method (user use model).
TEST(FlattenRPN)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_EXEC);
    BaseSymbol *rt = TR_FindSymbol(EV_TP_RUNTIME_REC_NAME);
    Expr *ee1 = new(BASE_SHMINFO) Expr("(STLev4s+STLev7s)-0s", *rt, SubmitSS("Flatten1"));
    CHECK(ee1 != nullptr);
    Expr *ee2 = new(BASE_SHMINFO) Expr("(STLev4s+STLev7s)+0s", *rt, SubmitSS("Flatten1"));
    CHECK(ee2 != nullptr);
    Expr *ee3 = new(BASE_SHMINFO) Expr("(STLev4s+STLev7s)-0ps", *rt, SubmitSS("Flatten1"));
    CHECK(ee3 != nullptr);
    Expr *ee4 = new(BASE_SHMINFO) Expr("(STLev7s+STLev4s)-0s", *rt, SubmitSS("Flatten1"));
    CHECK(ee4 != nullptr);
    if ((ee1 != nullptr) && (ee2 != nullptr) && (ee3 != nullptr) && (ee4 != nullptr)) {
        char buff1[4096];
        unsigned int check_sum1, check_sum2, check_sum3, check_sum4;
        int size1 = ee1 -> FlattenRPN(buff1, sizeof(buff1), check_sum1);
        std::string str1(buff1);
        int size2 = ee2 -> FlattenRPN(buff1, sizeof(buff1), check_sum2);
        std::string str2(buff1);
        int size3 = ee3 -> FlattenRPN(buff1, sizeof(buff1), check_sum3);
        std::string str3(buff1);
        int size4 = ee4 -> FlattenRPN(buff1, sizeof(buff1), check_sum4);
        std::string str4(buff1);
        CHECK(check_sum1 != check_sum2);
        CHECK(str1 != str2);
        CHECK_EQUAL(check_sum1, check_sum3);
        CHECK_EQUAL(str1, str3);
        CHECK_EQUAL(check_sum1, check_sum4);	// ee4 will checksum the same, but the string will be different due to associative rules
        CHECK(str1 != str4);
        CHECK(check_sum2 != check_sum3);
        CHECK(str2 != str3);
        CHECK(check_sum2 != check_sum4);
        CHECK(str2 != str4);
        CHECK_EQUAL(check_sum3, check_sum4);	// ee4 will checksum the same, but the string will be different due to associative rules
        CHECK(str3 != str4);
        delete ee1;
        delete ee2;
        delete ee3;
        delete ee4;
    }
}

// This is a user level feature. The customer can call functions from their applications
// code simply by putting it into the expression string. The problem is, all variables must
// be siteless ("S" variables), must be input parameters (only the returned value can be an
// output), and a set of standard types. The Expr GetValue will set the ActiveSites down to 
// the specified SITE and call the user function for each site. This is not the best performance 
// as ExprToBasicVar is called for each parameter and BasicVarToExpr is called for the returned
// value (for each site).
TEST(UserFunctions)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_EXEC);
    BaseSymbol *rt = TR_FindSymbol(EV_TP_RUNTIME_REC_NAME);
    Expr *ee1 = new(BASE_SHMINFO) Expr("GetFloatValP(2V, 1V)", *rt, SubmitSS("UserFunc1"));
    CHECK(ee1 != nullptr);
    Expr *ee2 = new(BASE_SHMINFO) Expr("GetFloatValM(Site(1.9V,2.0V,2.1V,2.2V), 1V)", *rt, SubmitSS("UserFunc2"));
    CHECK(ee2 != nullptr);
    if ((ee1 != nullptr) && (ee2 != nullptr)) {
        CHECK_EQUAL(true, ee1 -> IsStatusFlagSet(VOLATILE_EXPR));
        CHECK_EQUAL(true, ee2 -> IsStatusFlagSet(VOLATILE_EXPR));
        int nsites = 0;
        const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        for (int si = 0; si < nsites; ++si) {
            CHECK_CLOSE(3.0, ee1 -> GetValue(sites[si]), gband);
            double expect = 0.9 + (((sites[si] - 1) & 3) * 0.1);
            CHECK_CLOSE(expect, ee2 -> GetValue(sites[si]), gband);
        }
        delete ee1;
        delete ee2;
    }
}

// Internal primitive container used to store arrays of Expr objects that are related in some manner. Used
// in EVO_Parameter, EVO_ETest, MID, ExprTable, etc.
TEST(ev_ArrayOfExpr)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_UI);
    char buff1[1024], buff2[1024];
    BaseSymbol *rt = TR_FindSymbol(EV_TP_RUNTIME_REC_NAME);
    ev_ArrayOfExpr *ea1 = new(BASE_SHMINFO) ev_ArrayOfExpr(0, 4, "V", rt, SubmitSS("EALev1"));
    CHECK(ea1 != nullptr);
    if (ea1 != nullptr) {
        sprintf(buff1, "%s.EALev1", EV_TP_RUNTIME_REC_NAME);
        ev_ArrayOfExpr *ea2 = BaseSymbol::ExprArrayLookup(buff1);
        CHECK(ea2 != nullptr);
        CHECK_EQUAL(0, ea1 -> GetMin());
        CHECK_EQUAL(4, ea1 -> GetLen());
        CHECK_EQUAL("V", ea1 -> GetType().PrintType());
        CHECK_EQUAL(rt, ea1 -> GetBaseSymbol());
        for (int ii = 0; ii < ea1 -> GetLen(); ++ii) {
            Expr *ee = ea1 -> GetElement(ii);
            CHECK(ee == nullptr);
            CHECK_EQUAL(ii - 1, ea1 -> LargestDefined());
            sprintf(buff1, "EALev1_%d", ii);
            if (ii == 0)
                sprintf(buff2, "1V");
            else
                sprintf(buff2, "%s.EALev1_%d + 100mV", EV_TP_RUNTIME_REC_NAME, ii - 1);
            ee = new(BASE_SHMINFO) Expr(buff2, *rt, SubmitSS(buff1));
            CHECK(ee != nullptr);
            ea1 -> SetElement(ii, ee);
            if (ee != nullptr) {
                CHECK_CLOSE(1.0 + (ii * 0.1), ea1 -> GetElement(ii) -> GetValue(), gband);
                CHECK_EQUAL(ii, ea1 -> LargestDefined());
            }
        }
        ea1 -> InsertElement(2, nullptr);
        CHECK_EQUAL(4, ea1 -> LargestDefined());
        CHECK(ea1 -> GetElement(2) == nullptr);
        CHECK(ea1 -> GetElement(0) != nullptr);
        CHECK(ea1 -> GetElement(1) != nullptr);
        CHECK(ea1 -> GetElement(3) != nullptr);
        CHECK(ea1 -> GetElement(4) != nullptr);
        ea1 -> Resize(8);
        CHECK_EQUAL(4, ea1 -> LargestDefined());
        ea1 -> DeleteElement(2);
        CHECK_EQUAL(3, ea1 -> LargestDefined());
        ea1 -> SetElement(5, ea1 -> GetElement(2));
        CHECK(ea1 -> GetElement(2) != nullptr);
        CHECK(ea1 -> GetElement(5) != nullptr);
        CHECK_EQUAL(ea1 -> GetElement(2), ea1 -> GetElement(5));
        CHECK_EQUAL(5, ea1 -> LargestDefined());
        ea1 -> InsertElement(4, ea1 -> GetElement(3));
        CHECK(ea1 -> GetElement(5) == nullptr);
        CHECK(ea1 -> GetElement(3) != nullptr);
        CHECK(ea1 -> GetElement(4) != nullptr);
        CHECK_EQUAL(ea1 -> GetElement(3), ea1 -> GetElement(4));
        CHECK_EQUAL(6, ea1 -> LargestDefined());
        CHECK_EQUAL(ea1 -> GetElement(2), ea1 -> GetElement(6));
        ea1 -> RemoveElement(6);
        ea1 -> DeleteElement(6);
        ea1 -> RemoveElement(4);
        ea1 -> DeleteElement(4);
        ea1 -> DeleteElement(5);
        ea1 -> DeleteElement(4);
        CHECK_EQUAL(3, ea1 -> LargestDefined());
        CHECK_EQUAL("V", ea1 -> GetType().PrintType());
        ea1 -> ChangeType("s");
        CHECK_EQUAL("s", ea1 -> GetType().PrintType());
        CHECK(ea1 -> GetElement(3) != nullptr);
        delete ea1 -> GetElement(3);
        CHECK(ea1 -> GetElement(2) != nullptr);
        delete ea1 -> GetElement(2);
        CHECK(ea1 -> GetElement(1) != nullptr);
        delete ea1 -> GetElement(1);
        CHECK(ea1 -> GetElement(0) != nullptr);
        delete ea1 -> GetElement(0);
        delete ea1;
    }
    ev_ArrayOfExpr *ea3 = new(BASE_SHMINFO) ev_ArrayOfExpr(-10, 4, EXPR_PIN, rt, SubmitSS("EALev3"));
    CHECK(ea3 != nullptr);
    if (ea3 != nullptr) {
        CHECK_EQUAL(-1, ea3 -> LargestDefined());	// Only returns -1 when empty, otherwise GetMin() is applied
        CHECK_EQUAL(-10, ea3 -> GetMin());
        CHECK_EQUAL(4, ea3 -> GetLen());
        for (int ii = 0; ii < 4; ii++) {
            CHECK(ea3 -> GetElement(-10 + ii) == nullptr);	// This will fault if out of range
        }
    }
    delete ea3;
}

// Used internally for MID (Method Interface Description)
TEST(EV_ExprParamCache)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_UI);
    char buff1[1024], buff2[1024];
    BaseSymbol *rt = TR_FindSymbol(EV_TP_RUNTIME_REC_NAME);
    ev_ArrayOfExpr *ea1 = new(BASE_SHMINFO) ev_ArrayOfExpr(0, 4, "s", rt, SubmitSS("PCLev1"));
    CHECK(ea1 != nullptr);
    if (ea1 != nullptr) {
        int ii = 0;
        for (ii = 0; ii < ea1 -> GetLen(); ++ii) {
            sprintf(buff1, "PCLev1_%d", ii);
            if (ii == 0)
                sprintf(buff2, "10ns");
            else
                sprintf(buff2, "%s.PCLev1_%d + 1ns", EV_TP_RUNTIME_REC_NAME, ii - 1);
            Expr *ee = new(BASE_SHMINFO) Expr(buff2, *rt, SubmitSS(buff1));
            CHECK(ee != nullptr);
            ea1 -> SetElement(ii, ee);
        }
        Expr *ee1 = new(BASE_SHMINFO) Expr("300ns", *rt, SubmitSS("PCLev1_4"));
        CHECK(ee1 != nullptr);
        Expr *ee2 = new(BASE_SHMINFO) Expr("400ns", *rt, SubmitSS("PCLev1_5"));
        CHECK(ee2 != nullptr);
        if ((ee1 != nullptr) && (ee2 != nullptr)) {
            for (ii = 0; ii < 6; ++ii) {
                sprintf(buff1, "%s.PCLev1_%d", EV_TP_RUNTIME_REC_NAME, ii);
                CHECK(BaseSymbol::ExprLookup(buff1) != nullptr);
            }
            EV_ExprParamCache *ecache1 = new(BASE_SHMINFO) EV_ExprParamCache();
            CHECK(ecache1 != nullptr);
            if (ecache1 != nullptr) {
                ecache1 -> SetParamIsExpr(0);
                CHECK_EQUAL(1, ecache1 -> GetNumEntries());
                CHECK_EQUAL(true, ecache1 -> ParamIsExpr(0));
                CHECK_EQUAL(false, ecache1 -> ParamIsArray(0));
                CHECK(ecache1 -> GetExpr(0) == nullptr);
                ecache1 -> SetParamIsArray(1);
                CHECK_EQUAL(2, ecache1 -> GetNumEntries());
                CHECK_EQUAL(false, ecache1 -> ParamIsExpr(1));
                CHECK_EQUAL(true, ecache1 -> ParamIsArray(1));
                CHECK(ecache1 -> GetArrayOfExpr(1) == nullptr);
                ecache1 -> SetParamIsExpr(2);
                CHECK_EQUAL(3, ecache1 -> GetNumEntries());
                CHECK_EQUAL(true, ecache1 -> ParamIsExpr(2));
                CHECK_EQUAL(false, ecache1 -> ParamIsArray(2));
                CHECK(ecache1 -> GetExpr(2) == nullptr);

                ecache1 -> PutExpr(ee1, 0);
                CHECK(ecache1 -> GetExpr(0) == ee1);
                ecache1 -> PutExpr(ee2, 2);
                CHECK(ecache1 -> GetExpr(2) == ee2);
                ecache1 -> PutArrayOfExpr(ea1, 1);
                CHECK(ecache1 -> GetArrayOfExpr(1) == ea1);
                CHECK_EQUAL(3, ecache1 -> GetNumEntries());
                ecache1 -> Zap(true);
                for (ii = 0; ii < 6; ++ii) {
                    sprintf(buff1, "%s.PCLev1_%d", EV_TP_RUNTIME_REC_NAME, ii);
                    CHECK(BaseSymbol::ExprLookup(buff1) == nullptr);
                }
                delete ecache1;
            } 
        }
    }
}

// This is a simple feature used internally in a few places. It could be accomplished using
// an Expr on the stack as seen all over this unit test. It would be more valuable if the
// InstantExpr feature suppressed the error processing.
TEST(InstantExpr)
{
    double value = 0.0;
    char buff1[1024];
    CHECK_EQUAL(true, InstantExpr("3V", "V", value));
    CHECK_CLOSE(3.0, value, gband);
    CHECK_EQUAL(false, InstantExpr("abcdefg", EXPR_ANY, value));
    CHECK_EQUAL(true, InstantExpr("'hello'", EXPR_STRING, value, buff1, sizeof(buff1)));
    CHECK_EQUAL("hello", buff1);
    // This is kindof dumb from a performance perspective but, it proves the site number is used
    CHECK_EQUAL(true, InstantExpr("Site(1,2,3,4)", EXPR_INTEGER, value, nullptr, 0, SITE_6));
    CHECK_EQUAL(2, value);
}

// This is an internal construct used to store the multisite values and transaction
// counters. This is tested fairly strong in the DependentTest unit test in this directory
// at a higher level. This testing is basically truth table testing.
TEST(ev_SiteExprValues)
{
    ExprValueType vt1(1.0);
    ExprValueType vt2(2.0);
    ExprValueType vt3(1.0);
    ev_SiteExprValues sv1;
    int nsites = 0;
    const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
    int si = 0;
    // The TransAndValues storage class is created in shared memory upon call of a non-const method.
    // Before starting to use sv1, I am checking the protection on each const method
    CHECK(((const ev_SiteExprValues *)&sv1) -> GetValue(SITE_1) == ExprValueType::NIL);
    CHECK(((const ev_SiteExprValues *)&sv1) -> GetValue(NO_SITES) == TR_NO_FLOAT);		// NO_SITES = 0
    CHECK(((const ev_SiteExprValues *)&sv1) -> GetValue(ev_NoSite) == TR_NO_FLOAT);		// ev_NoSite = ev_MaxSite + 2 (1026)
    CHECK_EQUAL(false, sv1.IsValidSite(SITE_1));
    CHECK_EQUAL(false, sv1.Valid(SITE_1));
    CHECK_EQUAL(true, sv1.NeedsEval(SITE_1));
    CHECK_EQUAL(true, sv1.AllSitesNeedEval());
    CHECK_EQUAL(false, sv1.ValuesCompare(SITE_1, vt1));
    CHECK_EQUAL(true, sv1.AllSitesNeedEval());
    for (si = 0; si < nsites; ++si) {
        CHECK_EQUAL(true, sv1.NeedsEval(sites[si]));
    }
    // SetNeedsEval is the first non-const call
    sv1.SetNeedsEval(ev_AllSites);
    CHECK_EQUAL(true, sv1.NeedsEval(ev_AllSites));
    CHECK_EQUAL(false, sv1.NeedsEval(NO_SITES));
    CHECK_EQUAL(false, sv1.NeedsEval(ev_NoSite));
    CHECK_EQUAL(true, sv1.AllSitesNeedEval());
    for (si = 0; si < nsites; ++si) {
        CHECK_EQUAL(true, sv1.NeedsEval(sites[si]));
    }
    sv1.SetValue(ev_AllSites, vt3);		// Same value to all sites
    for (si = 0; si < nsites; ++si) {
        CHECK_EQUAL(false, sv1.NeedsEval(sites[si]));
        CHECK(sv1.GetValue(sites[si]) == vt3);
        CHECK_EQUAL(true, sv1.ValuesCompare(sites[si], vt1));
        CHECK_EQUAL(false, sv1.ValuesCompare(sites[si], vt2));
        CHECK_EQUAL(true, sv1.ValuesCompare(sites[si], vt3));
    }
    // Normally the per site programming is used. The Expr has another ExprValueType for siteless expressions. 
    for (si = 0; si < nsites; ++si) {
        sv1.SetNeedsEval(sites[si]);
        CHECK_EQUAL(true, sv1.NeedsEval(sites[si]));
        sv1.SetValue(sites[si], (si & 1) ? vt2 : vt1);
        CHECK_EQUAL(false, sv1.NeedsEval(sites[si]));
        if (si & 1) {
            CHECK_EQUAL(false, sv1.NeedsEval(sites[si]));
            CHECK(sv1.GetValue(sites[si]) == vt2);
            CHECK_EQUAL(false, sv1.ValuesCompare(sites[si], vt1));
            CHECK_EQUAL(true, sv1.ValuesCompare(sites[si], vt2));
            CHECK_EQUAL(false, sv1.ValuesCompare(sites[si], vt3));
        }
        else {
            CHECK_EQUAL(false, sv1.NeedsEval(sites[si]));
            CHECK(sv1.GetValue(sites[si]) == vt1);
            CHECK_EQUAL(true, sv1.ValuesCompare(sites[si], vt1));
            CHECK_EQUAL(false, sv1.ValuesCompare(sites[si], vt2));
            CHECK_EQUAL(true, sv1.ValuesCompare(sites[si], vt3));
        }
    }
    ev_SiteExprValues sv2(sv1);		// copy constructor calls operator =
    for (si = 0; si < nsites; ++si) {
        if (si & 1) {
            CHECK(sv2.GetValue(sites[si]) == vt2);
            CHECK_EQUAL(false, sv2.ValuesCompare(sites[si], vt1));
            CHECK_EQUAL(true, sv2.ValuesCompare(sites[si], vt2));
            CHECK_EQUAL(false, sv2.ValuesCompare(sites[si], vt3));
        }
        else {
            CHECK(sv2.GetValue(sites[si]) == vt1);
            CHECK_EQUAL(true, sv2.ValuesCompare(sites[si], vt1));
            CHECK_EQUAL(false, sv2.ValuesCompare(sites[si], vt2));
            CHECK_EQUAL(true, sv2.ValuesCompare(sites[si], vt3));
        }
    }
}

// These services are behaviorly part of the use model. Currently a customer introduces their custom
// Expr enums by defining an enum in their application library, making an Enum class definition of the
// Enum, and then using that enum in the API for a function. The Unison pre-compiler will pick out the
// need for the Enum to be available in the Expr so they can be assigned to the calls to and from the
// function and add it to the MID definition. The MID definition will then load the Enum into the
// Expr using the functions below.
TEST(ExprEnumServices)
{
    if (NotRunningPerformanceTests == false)
        return;
    Expr::SetProcessType(EXPR_PROC_EXEC);
    char buff1[1024];
    int num_enum_types = 0;
    //                 file_name    lib_name     type             array of              elem name    value
    typedef std::tuple<std::string, std::string, ev_ExprEnumType, std::vector<std::pair<std::string, int> > > cache_info;
    std::map<std::string, cache_info> cache;
      // ExprEnumArray* GetExprEnumList();
    ExprEnumArray *enum_list = Expr::GetExprEnumList();
    CHECK(enum_list != nullptr);	// cannot directly test the internal of this as the ev_ExprEnum class is private (defined in expr_enum.cxx)
    if (enum_list != nullptr) {
        bool my_enum_found = false;
        num_enum_types = enum_list -> LargestDefined() + 1;
        // ev_EnumNumberOfTypes
        CHECK_EQUAL(num_enum_types, ev_EnumNumberOfTypes());
        for (int et = 0; et < num_enum_types; ++et) {
            // ev_EnumTypeName
            const char *type_name = ev_EnumTypeName(et);
            CHECK(type_name != nullptr);
            if (type_name != nullptr) {
                std::string tname(type_name);
                cache[tname] = cache_info(ev_EnumGetFileName(et), ev_EnumGetLibName(et), ev_EnumGetType(et), std::vector<std::pair<std::string, int> >());
                // ev_EnumTypeLookup
                CHECK_EQUAL(et, ev_EnumTypeLookup(tname.c_str()));
                bool is_valid = false;
                CHECK_EQUAL(et, ev_EnumTypeLookup(tname.c_str(), is_valid));
                CHECK_EQUAL(true, is_valid);
                if (tname == "ExprInternalEnum:") {	// Enum introduced via the unit test Apps library
                    // ev_EnumGetFileName
                    const char *file_name = ev_EnumGetFileName(et);
                    CHECK(file_name != nullptr);
                    if (file_name != nullptr) {
                        CHECK(strstr(file_name, "ExprInternalApp.cpp") != nullptr);
                    }
                    // ev_EnumGetLibName
                    const char *lib_name = ev_EnumGetLibName(et);
                    CHECK(lib_name != nullptr);
                    if (lib_name != nullptr) {
                        CHECK(strstr(lib_name, "libExprInternalApp.un.so") != nullptr);
                    }
                }
                // ev_EnumNumberOfElements
                int num_elems = ev_EnumNumberOfElements(et);
                CHECK(num_elems > 0);
                for (int ei = 0; ei < num_elems; ++ei) {
                    // ev_EnumGetElement
                    const char *elem_name = ev_EnumGetElement(et, ei);
                    CHECK(elem_name != nullptr);
                    if (elem_name != nullptr) {
                        std::string ename(elem_name);
                        std::string fname = tname + ename;
                        // ev_EnumGetFullElement
                        const char *full_name = ev_EnumGetFullElement(et, ei);
                        CHECK(full_name != nullptr);
                        if (full_name != nullptr) {
                            CHECK_EQUAL(fname, full_name);
                        }
                        // ev_EnumGetValue
                        int evalue = ev_EnumGetValue(et, ei);
                        std::get<3>(cache[tname]).push_back(make_pair(ename, evalue));
                        if (tname == "ExprInternalEnum:") {	// Enum introduced via the unit test Apps library
                            my_enum_found = true;
                            CHECK_EQUAL(ei, evalue);
                            sprintf(buff1, "EIEnum%d", ei);
                            CHECK_EQUAL(buff1, ename);
                        }
                        // ev_EnumElementLookup
                        int elem_index = 0;
                        CHECK_EQUAL(evalue, ev_EnumElementLookup(et, ename.c_str(), elem_index));
                        CHECK_EQUAL(ei, elem_index);
                        // ev_EnumLookup
                        int type_index = 0;
                        CHECK_EQUAL(evalue, ev_EnumLookup(fname.c_str(), type_index));
                        CHECK_EQUAL(et, type_index);
                        // ev_EnumValueLookup
                        if ((tname != "CompModeEnum:") && (tname != "PINTYPE_TYPE:")) {		// These two enums have redundant element values
                            CHECK_EQUAL(ei, ev_EnumValueLookup(et, evalue));
                        }
                    }
                }
            } 
        }
        CHECK_EQUAL(true, my_enum_found);
    }
    struct my_enum_elem_struct {
        const char *elem_name;
        int elem_value;
    };
    struct my_enum_struct {
        const char *type_name;
        const char *file_name;
        const char *lib_name;
        struct my_enum_elem_struct elems[4];
        struct my_enum_elem_struct alt_elems[2];
    };
    my_enum_struct my_enums[] = {
        { "CusEnumA:", "CusEnumA.cpp", "CusEnumA.un.so", { { "EnumAVal0", 3 }, { "EnumAVal1", 2 }, { "EnumAVal2", 1 }, { "EnumAVal3", 0 } }, { { "EnumAVal10", 10 }, { "EnumAVal20", 20 } } },
        { "CusEnumB:", "CusEnumB.cpp", "CusEnumB.un.so", { { "EnumBVal0", 0 }, { "EnumBVal1", 1 }, { "EnumBVal2", 2 }, { "EnumBVal3", 3 } }, { { "EnumBVal30", 30 }, { "EnumBVal40", 40 } } },
        { "CusEnumC:", "CusEnumC.cpp", "CusEnumC.un.so", { { "EnumCVal0", 4 }, { "EnumCVal1", 5 }, { "EnumCVal2", 6 }, { "EnumCVal3", 7 } }, { { "EnumCVal50", 50 }, { "EnumCVal60", 60 } } } };
    int ii = 0;
    for (ii = 0; ii < sizeof(my_enums)/ sizeof(my_enums[0]); ++ii) {
        int nelems = sizeof(my_enums[ii].elems)/sizeof(my_enums[ii].elems[0]);
        // ev_EnumCreateType
        int loc = ev_EnumCreateType(my_enums[ii].type_name, nelems, UserDefined, my_enums[ii].file_name, my_enums[ii].lib_name);
        CHECK_EQUAL(num_enum_types + ii, loc);
        CHECK_EQUAL(num_enum_types + ii + 1, ev_EnumNumberOfTypes());
        CHECK_EQUAL(my_enums[ii].type_name, ev_EnumTypeName(loc));
        // ev_EnumGetType
        CHECK_EQUAL(UserDefined, ev_EnumGetType(loc));
        for (int ei = 0; ei < nelems; ++ei) {
            // ev_EnumAddElement
            ev_EnumAddElement(loc, my_enums[ii].elems[ei].elem_name, my_enums[ii].elems[ei].elem_value);
            CHECK_EQUAL(my_enums[ii].elems[ei].elem_name, ev_EnumGetElement(loc, ei));
            CHECK_EQUAL(my_enums[ii].elems[ei].elem_value, ev_EnumGetValue(loc, ei));
        }
        CHECK_EQUAL(nelems, ev_EnumNumberOfElements(loc));
        bool is_valid = false;
        CHECK_EQUAL(loc, ev_EnumTypeLookup(my_enums[ii].type_name, is_valid));
        CHECK_EQUAL(true, is_valid);

        std::string tname(my_enums[ii].type_name);
        for (int ei = 0; ei < nelems; ++ei) {
            std::string fname = tname + my_enums[ii].elems[ei].elem_name;
            Expr ee1(fname.c_str());
            CHECK_EQUAL(my_enums[ii].elems[ei].elem_value, ee1.GetIntValue());
        }
        
        // ev_EnumRemoveType
        ev_EnumRemoveType(loc);
        CHECK_EQUAL(loc, ev_EnumTypeLookup(my_enums[ii].type_name, is_valid));
        CHECK_EQUAL(false, is_valid);
    }
    int num_enum_types2 = ev_EnumNumberOfTypes();
    for (ii = 0; ii < sizeof(my_enums)/ sizeof(my_enums[0]); ++ii) {
        bool is_valid = false;
        int loc = ev_EnumTypeLookup(my_enums[ii].type_name, is_valid);
        CHECK_EQUAL(false, is_valid);
        CHECK_EQUAL(num_enum_types + ii, loc);
        int nelems = sizeof(my_enums[ii].alt_elems)/sizeof(my_enums[ii].alt_elems[0]);
        // ev_EnumReloadType
        CHECK_EQUAL(true, ev_EnumReloadType(loc, nelems, UserDefined, my_enums[ii].file_name, my_enums[ii].lib_name, true));
        CHECK_EQUAL(num_enum_types2, ev_EnumNumberOfTypes()); 	// The reload should not change the number of types
        CHECK_EQUAL(my_enums[ii].type_name, ev_EnumTypeName(loc));
        // ev_EnumGetType
        CHECK_EQUAL(UserDefined, ev_EnumGetType(loc));
        for (int ei = 0; ei < nelems; ++ei) {
            // ev_EnumAddElement
            ev_EnumAddElement(loc, my_enums[ii].alt_elems[ei].elem_name, my_enums[ii].alt_elems[ei].elem_value);
            CHECK_EQUAL(my_enums[ii].alt_elems[ei].elem_name, ev_EnumGetElement(loc, ei));
            CHECK_EQUAL(my_enums[ii].alt_elems[ei].elem_value, ev_EnumGetValue(loc, ei));
        }
        CHECK_EQUAL(nelems, ev_EnumNumberOfElements(loc));
        CHECK_EQUAL(loc, ev_EnumTypeLookup(my_enums[ii].type_name, is_valid));
        CHECK_EQUAL(true, is_valid);
    }
    // DestructEnumList();
    Expr::DestructEnumList();	// Not sure what this will do to my program, so please leave this TEST at the end
    CHECK_EQUAL(0, ev_EnumNumberOfTypes());
    // Try to put it back together using cache. If there are no errors with the program going down, then the system
    // is pretty robust (as all existing Expr objects are marked for reparse). At the time of programming, errors about
    // TM_RESULT: came out as the unit test went down.
    for (auto it1 = cache.begin(); it1 != cache.end(); ++it1) {
        std::vector<std::pair<std::string, int> > &elems = std::get<3>(it1 -> second);   
        int nelems = elems.size();
        int loc = ev_EnumCreateType(it1 -> first.c_str(), nelems, std::get<2>(it1 -> second), std::get<0>(it1 -> second).c_str(), std::get<1>(it1 -> second).c_str());
        CHECK(loc >= 0);
        for (ii = 0; ii < nelems; ii++)
            ev_EnumAddElement(loc, elems[ii].first.c_str(), elems[ii].second);
    }
    CHECK_EQUAL(cache.size(), ev_EnumNumberOfTypes());

    // Don't know how to test the following as they are enclosed inside the Expr world
    // ev_EnumInit
    // ev_EnumIncrRefCount
    // ev_EnumDecrRefCount
    // ev_EnumAddClientExpr
    // ev_EnumRemoveClientExpr
}

// Startup
// ************************************************************************************************

#include <dev/UTLDriverManager.h>
bool PreSetup()
{
    return CompilePatterns("ExprInternal.una", "DMDx");
}


bool PostSetup()
{
    Expr::SetProcessType(EXPR_PROC_EXEC);
    TestProg.DefineBaseUnitString("b1b");
    TestProg.DefineBaseUnitString("b2b");
    TestProg.DefineBaseUnitString("b3b");
    return true;
}


LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("ExprInternal.una", PreSetup, PostSetup)
