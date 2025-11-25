//
// Copyright (C) Cohu Inc 2022 ALL RIGHTS RESERVED
// Expr2SVTests.ut
// This unit test is a lightweight test to validate basic operation of the Expression Processor
// transform to and from Unison Variables
//
// The reference test program ExprInternal.una supports 32 Sites.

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

#if 0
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
#endif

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

// This function helps figure things out when you have a multisite issue
// static void show_site_info(int loop, const SITE *sites, int nsites)
// {
//     unsigned int mask = 0;
//     for (int si = 0; si < nsites; ++si)
//         mask |= (0x1 << (sites[si] - 1));
//     fprintf(stdout, "loop %4d, nsites %2d, mask 0x%08x\n", loop, nsites, mask);
// }

struct test_info_t {
    std::string param_name;
    Expr *ee;
    SV_TYPE type;
    SV_CONFIG config;
    int arr_size;
    Expr *out_ee;
};

static bool StuffTestInfo(test_info_t &tinfo, const std::string &pname, Expr *ee)
{
    if (ee != nullptr) {
        (void)ee->GetValue();	// force it to resolve
        tinfo.param_name = pname;
        tinfo.ee = ee;
        ExprFundementalType etype = ee -> GetFundementalType();
        bool is_multi = ee -> IsStatusFlagSet(MULTI_VALUED) ? true : false;
        switch(etype) {
        case EXPR_REAL:
        case EXPR_ANY_REAL:
            tinfo.type = SV_FLOAT;
            tinfo.config = is_multi ? SV_SCALAR_M : SV_SCALAR_S;
            tinfo.arr_size = 0; 
            break;
        case EXPR_BOOLEAN:
            tinfo.type = SV_BOOL;
            tinfo.config = is_multi ? SV_SCALAR_M : SV_SCALAR_S;
            tinfo.arr_size = 0; 
            break;
        case EXPR_STRING:
            tinfo.type = SV_STRING;
            tinfo.config = is_multi ? SV_SCALAR_M : SV_SCALAR_S;
            tinfo.arr_size = 0; 
            break;
        case EXPR_PIN:
            tinfo.type = SV_PIN;
            tinfo.config = SV_LIST_M;
            tinfo.arr_size = 0; 
            break;
        case EXPR_ENUM:
            tinfo.type = SV_ENUM;
            tinfo.config = is_multi ? SV_SCALAR_M : SV_SCALAR_S;
            tinfo.arr_size = 0; 
            break;
        case EXPR_INTEGER:
            tinfo.type = SV_INT;
            tinfo.config = is_multi ? SV_SCALAR_M : SV_SCALAR_S;
            tinfo.arr_size = 0; 
            break;
        case EXPR_UNSIGNED:
            tinfo.type = SV_UINT;
            tinfo.config = is_multi ? SV_SCALAR_M : SV_SCALAR_S;
            tinfo.arr_size = 0; 
            break;
        case EXPR_OBJECT_REF:
        case EXPR_ANY_OBJECT_REF:
            tinfo.type = SV_OBJECT;
            tinfo.config = is_multi ? SV_SCALAR_M : SV_SCALAR_S;
            tinfo.arr_size = 0; 
            break;
        case EXPR_ARRAY: {	// type comes from looking at array_id
                ev_ArrayId arrid = ee -> GetArrayId();
                tinfo.arr_size = arrid.GetNumPoints();
                tinfo.config = is_multi ? SV_ARRAY_M1D : SV_ARRAY_S1D;
                switch(arrid.GetPrimitiveDataType()) {
                case ev_ArrayId::FLOAT_DATA:
                    tinfo.type = SV_FLOAT;
                    break;
                case ev_ArrayId::INT_DATA:
                    tinfo.type = SV_INT;
                    break;
                case ev_ArrayId::UNSIGNED_DATA:
                    tinfo.type = SV_UINT;
                    break;
                default:
                    return false; 	// How does array of string, pin, etc. work?
                };
            }
            break;
        case EXPR_RATIO:
        case EXPR_EXP_RATIO:
        case EXPR_FS_RATIO:
        case EXPR_DB:
        case EXPR_DB_UNKNOWN_REFERENCE:
        case EXPR_PAT_LABEL:
        case EXPR_SHMPTR:
        case EXPR_NONE:
        case EXPR_ANY:
        case EXPR_BASIC_CPLUSPLUS:
        case EXPR_PARAMETRIC_TEST:
        case EXPR_FUNCTIONAL_TEST:
        default:
            return false;	// not instrumented yet
        }
        tinfo.out_ee = new(BASE_SHMINFO) Expr();
        tinfo.out_ee -> SetOutputExpr();
        tinfo.out_ee -> Change("#");
        return true;
    }
    return false;
}

static int GetArraySize(const BasicVar &sv)
{
    SV_TYPE type = sv.GetType();
    SV_CONFIG cfg = sv.GetConfig();
    if (cfg == SV_ARRAY_S1D)  {
        if (type == SV_FLOAT)
            return static_cast<const FloatS1D &>(sv).GetSize();
        else if (type == SV_INT)
            return static_cast<const IntS1D &>(sv).GetSize();
        else if (type == SV_UINT)
            return static_cast<const UnsignedS1D &>(sv).GetSize();
    }
    else if (cfg == SV_ARRAY_M1D) {
        if (type == SV_FLOAT)
            return static_cast<const FloatM1D &>(sv).GetSize();
        else if (type == SV_INT)
            return static_cast<const IntM1D &>(sv).GetSize();
        else if (type == SV_UINT)
            return static_cast<const UnsignedM1D &>(sv).GetSize();
    }
    return 0;
}

// Array of TESTs
// ************************************************************************************************

static const bool NotRunningPerformanceTests = true;		// This is here so this unit test can be used with Callgrind to improve performance - S/B set to true for normal operation

TEST(Expr2SVSitelessExec)
{
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_Spec *specTest = (EVO_Spec *)TR_FindSymbol("SpecTest", EV_SPEC);
    CHECK(specTest != nullptr);
    EVO_Mask *specMask = (EVO_Mask *) TR_FindSymbol("SpecTestMask", EV_MASK);
    CHECK(specMask != nullptr);
    if ((specTest != nullptr) && (specMask != nullptr)) {
        specTest -> SetActiveMask(specMask);
        CHECK(specTest -> GetActiveMask() == specMask);
        int num_cats = specTest -> NumberOfCategories();
        CHECK_EQUAL(2, num_cats);
        // Gather all the information
        std::vector<test_info_t> selected_info;
        int num_params = specTest -> NumberOfParameters();
        for (int ii = 0; ii < num_params; ++ii) {
            EVO_Parameter *param = specTest -> GetParameter(ii);
            CHECK(param != nullptr);
            if (param != nullptr) {
                std::string pname = param -> GetName();
                if ((pname.substr(0, 3) != "STM") && (pname.substr(0, 3) != "STR")) {
                    Expr *ee = param -> GetExpr(EVO_Parameter::SELECTED);
                    CHECK(ee != nullptr);
                    if (ee != nullptr) {
                        test_info_t tinfo;
                        if (StuffTestInfo(tinfo, pname, ee))
                            selected_info.push_back(tinfo);
                    }
                }
            }
        }
                
                
        static int nloops = NotRunningPerformanceTests ? 256 : 256 * 6;
        for (int loop = 0; loop < nloops; ++loop) {
            UpdateActiveSites(loop);
            int nsites = 0;
            const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
            for (int cati = 0; cati < num_cats; ++cati) {
                specTest -> SetActiveCategory(cati);
                CHECK_EQUAL(cati, specTest -> GetActiveCategory());

                for (int ii = 0; ii < selected_info.size(); ++ii) {
                    BasicVar sv;
                    CHECK_EQUAL(true, ExprToBasicVar(*selected_info[ii].ee, sv, nullptr, false, true));
                    CHECK_EQUAL(true, sv.Valid());
                    CHECK_EQUAL(selected_info[ii].type, sv.GetType());
                    CHECK_EQUAL(selected_info[ii].config, sv.GetConfig());
                    CHECK_EQUAL(selected_info[ii].arr_size, GetArraySize(sv));
                    CHECK_EQUAL(true, BasicVarToOutputExpr(sv, *(selected_info[ii].out_ee), true));
                    ExprFundementalType expect_ftype = selected_info[ii].ee -> GetFundementalType();
                    if (expect_ftype == EXPR_OBJECT_REF)
                        expect_ftype = EXPR_ANY_OBJECT_REF;							// BasicVarToOutputExpr differs on this rule, why?
                    CHECK_EQUAL(expect_ftype, selected_info[ii].out_ee -> GetFundementalType());
                    CHECK_EQUAL(false, selected_info[ii].out_ee -> IsStatusFlagSet(MULTI_VALUED));
                    CHECK_CLOSE(selected_info[ii].ee -> GetValue(sites[0]), selected_info[ii].out_ee -> GetValue(sites[0]), gband);
                        std::string units(selected_info[ii].ee -> GetUnit());
                        CHECK(units == selected_info[ii].out_ee -> GetUnit());
// std::cout << "param " << selected_info[ii].param_name << " = " << sv << std::endl;
                }
            }
        }
    }
}

TEST(Expr2SVMultisiteExec)
{
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_Spec *specTest = (EVO_Spec *)TR_FindSymbol("SpecTest", EV_SPEC);
    CHECK(specTest != nullptr);
    EVO_Mask *specMask = (EVO_Mask *) TR_FindSymbol("SpecTestMask", EV_MASK);
    CHECK(specMask != nullptr);
    if ((specTest != nullptr) && (specMask != nullptr)) {
        specTest -> SetActiveMask(specMask);
        CHECK(specTest -> GetActiveMask() == specMask);
        int num_cats = specTest -> NumberOfCategories();
        CHECK_EQUAL(2, num_cats);
        // Gather all the information
        std::vector<test_info_t> selected_info;
        int num_params = specTest -> NumberOfParameters();
        for (int ii = 0; ii < num_params; ++ii) {
            EVO_Parameter *param = specTest -> GetParameter(ii);
            CHECK(param != nullptr);
            if (param != nullptr) {
                std::string pname = param -> GetName();
                if (pname.substr(0, 3) == "STM") {
                    Expr *ee = param -> GetExpr(EVO_Parameter::SELECTED);
                    CHECK(ee != nullptr);
                    if (ee != nullptr) {
                        test_info_t tinfo;
                        if (StuffTestInfo(tinfo, pname, ee))
                            selected_info.push_back(tinfo);
                    }
                }
            }
        }
                
                
        static int nloops = NotRunningPerformanceTests ? 256 : 256 * 24;
        for (int loop = 0; loop < nloops; ++loop) {
            UpdateActiveSites(loop);
            int nsites = 0;
            const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
            for (int cati = 0; cati < num_cats; ++cati) {
                specTest -> SetActiveCategory(cati);
                CHECK_EQUAL(cati, specTest -> GetActiveCategory());

                for (int ii = 0; ii < selected_info.size(); ++ii) {
                    BasicVar sv;
                    CHECK_EQUAL(true, ExprToBasicVar(*selected_info[ii].ee, sv, nullptr, false, true));
                    CHECK_EQUAL(true, sv.Valid());
                    CHECK_EQUAL(selected_info[ii].type, sv.GetType());
                    CHECK_EQUAL(selected_info[ii].config, sv.GetConfig());
                    CHECK_EQUAL(selected_info[ii].arr_size, GetArraySize(sv));
                    CHECK_EQUAL(true, BasicVarToOutputExpr(sv, *(selected_info[ii].out_ee), true));
                    ExprFundementalType expect_ftype = selected_info[ii].ee -> GetFundementalType();
                    if (expect_ftype == EXPR_OBJECT_REF)
                        expect_ftype = EXPR_ANY_OBJECT_REF;
                    CHECK_EQUAL(expect_ftype, selected_info[ii].out_ee -> GetFundementalType());
                    CHECK_EQUAL(true, selected_info[ii].out_ee -> IsStatusFlagSet(MULTI_VALUED));
                    for (int si = 0; si < nsites; ++si) {
                        CHECK_CLOSE(selected_info[ii].ee -> GetValue(sites[si]), selected_info[ii].out_ee -> GetValue(sites[si]), gband);
                    }
                    if ((expect_ftype != EXPR_ANY_OBJECT_REF) && (selected_info[ii].ee -> GetUnit() != nullptr)) {
                        std::string units(selected_info[ii].ee -> GetUnit());
                        CHECK(units == selected_info[ii].out_ee -> GetUnit());
                    }
// std::cout << "param " << selected_info[ii].param_name << " = " << sv << std::endl;
                }
            }
        }
    }
}

TEST(Expr2SVRTVExec)
{
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_Spec *specTest = (EVO_Spec *)TR_FindSymbol("SpecTest", EV_SPEC);
    CHECK(specTest != nullptr);
    EVO_Mask *specMask = (EVO_Mask *) TR_FindSymbol("SpecTestMask", EV_MASK);
    CHECK(specMask != nullptr);
    if ((specTest != nullptr) && (specMask != nullptr)) {
        int si = 0;
        specTest -> SetActiveMask(specMask);
        CHECK(specTest -> GetActiveMask() == specMask);
        int num_cats = specTest -> NumberOfCategories();
        CHECK_EQUAL(2, num_cats);
	// setup way to program .MEAS
        Expr *src_ee1 = new(BASE_SHMINFO) Expr();
        CHECK(src_ee1 != nullptr);
        src_ee1 -> SetOutputExpr();
        src_ee1 -> JamType("s");
        src_ee1 -> Change("# -> STRLev1s");
        src_ee1 -> Jam(0.0, EV_CURTP -> GetActiveSites());
        Expr *src_ee2 = new(BASE_SHMINFO) Expr();
        CHECK(src_ee2 != nullptr);
        src_ee2 -> SetOutputExpr();
        src_ee2 -> JamType(EXPR_INTEGER);
        src_ee2 -> Change("# -> STRLev1i");
        src_ee2 -> Jam(0, EV_CURTP -> GetActiveSites());
        // Gather all the information
        std::vector<test_info_t> selected_info;
        int num_params = specTest -> NumberOfParameters();
        for (int ii = 0; ii < num_params; ++ii) {
            EVO_Parameter *param = specTest -> GetParameter(ii);
            CHECK(param != nullptr);
            if (param != nullptr) {
                std::string pname = param -> GetName();
                if (pname.substr(0, 3) == "STR") {
                    Expr *ee = param -> GetExpr(EVO_Parameter::SELECTED);
                    CHECK(ee != nullptr);
                    if (ee != nullptr) {
                        test_info_t tinfo;
                        if (StuffTestInfo(tinfo, pname, ee))
                            selected_info.push_back(tinfo);
                    }
                }
            }
        }
                
                
        static int nloops = NotRunningPerformanceTests ? 256 : 256 * 13;
        for (int loop = 0; loop < nloops; ++loop) {
            UpdateActiveSites(loop);
            int nsites = 0;
            const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
            for (int cati = 0; cati < num_cats; ++cati) {
                specTest -> SetActiveCategory(cati);
                CHECK_EQUAL(cati, specTest -> GetActiveCategory());
                for (si = 0; si < nsites; ++si) {
                    src_ee1 -> Jam(+sites[si] * 1e-9, sites[si]);
                    src_ee2 -> Jam(sites[si], sites[si]);
                }
                for (int ii = 0; ii < selected_info.size(); ++ii) {
                    BasicVar sv;
                    CHECK_EQUAL(true, ExprToBasicVar(*selected_info[ii].ee, sv, nullptr, false, true));
                    CHECK_EQUAL(true, sv.Valid());
                    CHECK_EQUAL(selected_info[ii].type, sv.GetType());
                    CHECK_EQUAL(selected_info[ii].config, sv.GetConfig());
                    CHECK_EQUAL(selected_info[ii].arr_size, GetArraySize(sv));
                    CHECK_EQUAL(true, BasicVarToOutputExpr(sv, *(selected_info[ii].out_ee), true));
                    ExprFundementalType expect_ftype = selected_info[ii].ee -> GetFundementalType();
                    if (expect_ftype == EXPR_OBJECT_REF)
                        expect_ftype = EXPR_ANY_OBJECT_REF;
                    CHECK_EQUAL(expect_ftype, selected_info[ii].out_ee -> GetFundementalType());
                    CHECK_EQUAL(true, selected_info[ii].out_ee -> IsStatusFlagSet(MULTI_VALUED));
                    for (si = 0; si < nsites; ++si) {
                        CHECK_CLOSE(selected_info[ii].ee -> GetValue(sites[si]), selected_info[ii].out_ee -> GetValue(sites[si]), gband);
                    }
                    if ((expect_ftype != EXPR_ANY_OBJECT_REF) && (selected_info[ii].ee -> GetUnit() != nullptr)) {
                        std::string units(selected_info[ii].ee -> GetUnit());
                        CHECK(units == selected_info[ii].out_ee -> GetUnit());
                    }
// std::cout << "param " << selected_info[ii].param_name << " = " << sv << std::endl;
                }
            }
        }
    }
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
    return true;
}


LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("ExprInternal.una", PreSetup, PostSetup)
