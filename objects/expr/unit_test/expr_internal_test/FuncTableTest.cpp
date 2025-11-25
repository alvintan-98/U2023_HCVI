//
// Copyright (C) Cohu Inc 2022 ALL RIGHTS RESERVED
// FuncTableTest.ut
// This unit test is a lightweight test to validate basic operation of most of the extended functions of
// the Expression Processor. These functions can be found in /vobs/src/4gl/base/expr/func_table.cxx.
// There is existing tests for this functionality in func.as_tool but, func.as_tool tests in the GUI
// mode and it tests only a subset of the functions. This unit test is testing the runtime mode and
// most of the functions. I call it lightweight because it does not do do full truth table testing
// of the functions. This is intended to be used when a future refactor of the Expression Processor
// is done. In the mean time, it does increase the code coverage. I intentionally did not do negative
// testing in this unit test because I did not want to limit the negative reporting design of the
// new solution. Each function is identified with a preceeding comment with the function name so
// inventory can be taken in the future with the refactor happens.
//
// In the inital release of this unit test, it is going into U1909. Unfortunately multiple issues
// were found in the Expression Processor by these tests. Consulting with stake holders on the risk
// of fixing those issues, we concluded that we did not want the fixes in U1909 as it could cause a
// "Do No Harm" violation there. The decision was to put the fixes in the U2023 stream only. So some
// of the tests are removed via preprocessor rules below: 
// ArrayExprFuncs_cxx_FIX_IN_LINUX_NEXT - The fixes are also handled in ArrayExprFunctions.cxx with the same rule.
// func_table_cxx_FIX_IN_LINUX_NEXT - The fixes are also handled in func_table.cxx with the same rule.
// func_parm_stack_cxx_FIX_IN_LINUX_NEXT - The fixes are also handled in func_parm_stack.cxx with the same rule.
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

static std::vector<double> CalcSinePoints1(int npoints, double minv, double maxv, double dur, const std::vector<double> &tones, double filter_freq = TR_NO_FLOAT)
{
    double wp = dur / npoints;
    double filter_wp = (filter_freq != TR_NO_FLOAT) ? 1.0 / filter_freq : wp;
    double offs = minv + ((maxv - minv) / 2.0);
    double multi = (maxv - minv) / (2.0 * tones.size());
    double phase_step = M_PI / tones.size();
    double M_2PI = M_PI * 2.0;
    std::vector<double> rstep(tones.size());
    std::vector<double> phase(tones.size());
    std::vector<double> xoverx(tones.size());
    int ti = 0, ii = 0;
    for (ti = 0; ti < tones.size(); ti++) {
        rstep[ti] = M_2PI * wp * tones[ti];
        phase[ti] = 0.0 - ((ti * ti) * phase_step);
        double xval = M_PI * tones[ti] * filter_wp;
        xoverx[ti] = xval / sin(xval);
    }
    double ref_xoverx = 1.0;
    if (filter_freq != TR_NO_FLOAT) {
        ref_xoverx = xoverx[0];
        for (ti = 0; ti < tones.size(); ti++)
            xoverx[ti] = 1.0 + (xoverx[ti] - ref_xoverx);
    }
    double minval = 1e90, maxval = -1e90;
    std::vector<double> ret(npoints);
    for (ii = 0; ii < npoints; ii++) {
        double val = 0.0;
        for (ti = 0; ti < tones.size(); ti++)
            val += sin((ii * rstep[ti]) + phase[ti]) * multi * xoverx[ti];
        ret[ii] = val;
        if (val > maxval)
            maxval = val;
        if (val < minval)
            minval = val;
    }
    double factor = (fabs(minval) > fabs(maxval)) ? offs / fabs(minval) : offs / fabs(maxval);
    for (ii = 0; ii < npoints; ii++)
        ret[ii] = (factor * ret[ii] * ref_xoverx) + offs;
    return ret;
}

static std::vector<double> CalcSinePoints2(int npoints, double dur, const std::vector<double> &per_tones, double filter_freq = TR_NO_FLOAT)
{
    int nfreqs = per_tones.size() / 3;
    std::vector<double> mins(nfreqs);
    std::vector<double> maxs(nfreqs);
    std::vector<double> tones(nfreqs);
    for (int xx = 0; xx < nfreqs; xx++) {
        mins[xx] = per_tones[(xx * 3) + 0];
        maxs[xx] = per_tones[(xx * 3) + 1];
        tones[xx] = per_tones[(xx * 3) + 2];
    }
    double wp = dur / npoints;
    double filter_wp = (filter_freq != TR_NO_FLOAT) ? 1.0 / filter_freq : wp;
    double phase_step = M_PI / tones.size();
    double M_2PI = M_PI * 2.0;
    double min_total = 0.0, max_total = 0.0;
    std::vector<double> rstep(tones.size());
    std::vector<double> multi(tones.size());
    std::vector<double> phase(tones.size());
    std::vector<double> xoverx(tones.size());
    int ti = 0, ii = 0;
    for (ti = 0; ti < tones.size(); ti++) {
        rstep[ti] = M_2PI * wp * tones[ti];
        multi[ti] = (maxs[ti] - mins[ti]) / 2.0;
        min_total += mins[ti];
        max_total += maxs[ti];
        phase[ti] = 0.0 - ((ti * ti) * phase_step);
        double xval = M_PI * tones[ti] * filter_wp;
        xoverx[ti] = xval / sin(xval);
    }
    double offs = min_total + ((max_total - min_total) / 2.0);
    std::vector<double> ret(npoints);
    for (ii = 0; ii < npoints; ii++) {
        double val = 0.0;
        for (ti = 0; ti < tones.size(); ti++)
            val += sin((ii * rstep[ti]) + phase[ti]) * xoverx[ti] * multi[ti];
        ret[ii] = val + offs;
    }
    return ret;
}

std::vector<double> CalcSweepPoints(int nsetup, int npoints, double sample_freq, double minv, double maxv, double start_freq, double stop_freq, bool do_sine = true)
{
    std::vector<double> ret(nsetup+npoints);
    double multi = (maxv - minv) / 2.0;
    double ratio1 = (-2.0 * M_PI * start_freq) / sample_freq;
    double ratio2 = (stop_freq - start_freq) / ((npoints - 1) * sample_freq);
    double ratio3 = (2.0 * start_freq) / sample_freq;
    int ii = 0;
    if (do_sine) {
        for (ii = 0; ii < nsetup; ii++)
            ret[ii] = ((sin((nsetup - ii) * ratio1) + 1.0) * multi) + minv;
        for (ii = 0; ii < npoints; ii++) {
            ret[ii + nsetup] = ((sin(M_PI * ((ii * ii * ratio2) + (ii * ratio3))) + 1.0) * multi) + minv;
        }
    }
    else {
        for (ii = 0; ii < nsetup; ii++)
            ret[ii] = ((cos((nsetup - ii) * ratio1) + 1.0) * multi) + minv;
        for (ii = 0; ii < npoints; ii++)
            ret[ii + nsetup] = ((cos(M_PI * ((ii * ii * ratio2) + (ii * ratio3))) + 1.0) * multi) + minv;
    }
    return ret;
}

static std::string GetGlobalNamedExpr(const std::string &name, const std::string &units = "")
{
    static std::map<std::string, std::string> cache;
    if (name.size() > 0) {
        auto it1 = cache.find(name);
        if (it1 == cache.end()) {    // not created yet
            Expr *ee = EV_CURTP -> CreateUnisonExpr(BASE_SHARED_SHMINFO, name.c_str());
            if (ee != NULL) {
                if (units.size() > 0)
                    ee -> JamUnits(units.c_str());
                std::string ee_name("Unison." + name);
                cache[name] = ee_name;
                return ee_name;
            }
        }
        return it1 -> second;
    }
    return "";
}

static bool SetGlobalNamedExpr(const std::string &ee_name, const std::string &str)
{
    if (ee_name.size() > 0) {
        Expr *ee = BaseSymbol::ExprLookup(ee_name.c_str());
        if (ee != NULL) {
            ee -> Change(str.c_str());
            return true;
        }
    }
    return false;
}

static std::string FormatSiteValues(const std::vector<double> &vals)
{
    std::string ret("Site(");
    char buff2[32];
    int nvals = vals.size();
    for (int ii = 0; ii < nvals; ii++) {
        if (ii > 0)
            ret += ",";
        sprintf(buff2, "%fV", vals[ii]);
        ret += buff2;
    }
    ret += ")";
    return ret;
}

static std::vector<double> GetSiteExpectValues(const std::vector<double> &vals, const SITE *sites, int nsites)
{
    std::vector<double> ret;
    int nvals = vals.size();
    for (int ii = 0; ii < nsites; ii++)
        ret.push_back(vals[(sites[ii] - 1) % nvals]);
    return ret;
}

static std::string FormatSiteStrs(const std::string &func, const std::vector<std::string> &strs)
{
    std::string ret(func);
    ret += "(";
    int nstrs = strs.size();
    for (int ii = 0; ii < nstrs; ii++) {
        if (ii > 0)
            ret += ",";
        ret += strs[ii];
    }
    ret += ")";
    return ret;
}

double GetExpectedValue(const std::string &str)
{
    Expr ee(str.c_str());
    return ee.GetValue();
}

// Array of TESTs
// ************************************************************************************************

TEST(FuncTableANSI_C)
{
    int ii = 0;
    char buff1[1024];
    static double test1_values[] = { 0.525, 0.935, 0.125 };
    for (ii = 0; ii < sizeof(test1_values)/sizeof(test1_values[0]); ii++) {
        // sin
        sprintf(buff1, "sin(%f)", test1_values[ii]);
        Expr ee1(buff1);
        CHECK_CLOSE(ee1.GetValue(), sin(test1_values[ii]), gband);
        // cos
        sprintf(buff1, "cos(%f)", test1_values[ii]);
        Expr ee2(buff1);
        CHECK_CLOSE(cos(test1_values[ii]), ee2.GetValue(), gband);
        // tan
        sprintf(buff1, "tan(%f)", test1_values[ii]);
        Expr ee3(buff1);
        CHECK_CLOSE(tan(test1_values[ii]), ee3.GetValue(), gband);
        // asin
        sprintf(buff1, "asin(%f)", test1_values[ii]);
        ee1.Change(buff1);
        CHECK_CLOSE(asin(test1_values[ii]), ee1.GetValue(), gband);
        // acos
        sprintf(buff1, "acos(%f)", test1_values[ii]);
        ee2.Change(buff1);
        CHECK_CLOSE(acos(test1_values[ii]), ee2.GetValue(), gband);
        // atan
        sprintf(buff1, "atan(%f)", test1_values[ii]);
        ee3.Change(buff1);
        CHECK_CLOSE(atan(test1_values[ii]), ee3.GetValue(), gband);
        // atan2
        sprintf(buff1, "atan2(%f, 0.995)", test1_values[ii]);
        ee3.Change(buff1);
        CHECK_CLOSE(atan2(test1_values[ii], 0.995), ee3.GetValue(), gband);
        // sinh
        sprintf(buff1, "sinh(%f)", test1_values[ii]);
        ee1.Change(buff1);
        CHECK_CLOSE(sinh(test1_values[ii]), ee1.GetValue(), gband);
        // cosh
        sprintf(buff1, "cosh(%f)", test1_values[ii]);
        ee2.Change(buff1);
        CHECK_CLOSE(cosh(test1_values[ii]), ee2.GetValue(), gband);
        // tanh
        sprintf(buff1, "tanh(%f)", test1_values[ii]);
        ee3.Change(buff1);
        CHECK_CLOSE(tanh(test1_values[ii]), ee3.GetValue(), gband);
        // log
        sprintf(buff1, "log(%f)", test1_values[ii]);
        Expr ee4(buff1);
        CHECK_CLOSE(log(test1_values[ii]), ee4.GetValue(), gband);
        // log10
        sprintf(buff1, "log10(%f)", test1_values[ii]);
        ee4.Change(buff1);
        CHECK_CLOSE(log10(test1_values[ii]), ee4.GetValue(), gband);
        // pow
        sprintf(buff1, "pow(%f, 2.0)", test1_values[ii]);
        Expr ee5(buff1);
        CHECK_CLOSE(pow(test1_values[ii], 2.0), ee5.GetValue(), gband);
        // sqrt
        sprintf(buff1, "sqrt(%f)", test1_values[ii]);
        ee5.Change(buff1);
        CHECK_CLOSE(sqrt(test1_values[ii]), ee5.GetValue(), gband);
        // floor
        sprintf(buff1, "floor(%f)", test1_values[ii]);
        Expr ee6(buff1);
        CHECK_CLOSE(floor(test1_values[ii]), ee6.GetValue(), gband);
        // ceil
        sprintf(buff1, "ceil(%f)", test1_values[ii]);
        ee6.Change(buff1);
        CHECK_CLOSE(ceil(test1_values[ii]), ee6.GetValue(), gband);
        // fabs
        sprintf(buff1, "fabs(%f)", test1_values[ii]);
        ee6.Change(buff1);
        CHECK_CLOSE(fabs(test1_values[ii]), ee6.GetValue(), gband);
        // ldexp
        sprintf(buff1, "ldexp(%f, 2)", test1_values[ii]);
        Expr ee7(buff1);
        CHECK_CLOSE(ldexp(test1_values[ii], 2), ee7.GetValue(), gband);
        // fmod
        sprintf(buff1, "fmod(%f, 0.25)", test1_values[ii]);
        ee7.Change(buff1);
        CHECK_CLOSE(fmod(test1_values[ii], 0.25), ee7.GetValue(), gband);
    }
}

TEST(FuncTableStrs)
{
    int ii = 0;
    char buff1[1024];
    const char *strs[] = { "abc", "def", "ghi", "jkl", "mno", "pqr", "stu", "vwx", "yzA", "BCD", "EFG", "HIJ", "KLM", "NOP", "QRS", "TUV", "WXY" };
    // first time testing a VARIABLE input - give it a test drive
    for (ii = 0; ii < sizeof(strs)/sizeof(strs[0]); ii++) {
        // strcat
        std::string sin("strcat("), sout;
        for (int zz = 0; zz <= ii; zz++) {
            sout += strs[zz];
            sin += "'" + std::string(strs[zz]) + "'";
            if (zz < ii)
                sin += ",";
            else
                sin += ")";
        }
        Expr ee1(sin.c_str());
        CHECK_EQUAL(ee1.GetValue(NATURAL_FORMAT), sout.c_str());
    }
    // strcmp
    sprintf(buff1, "strcmp('%s', '%s')", strs[0], strs[1]);
    Expr ee2(buff1);
    CHECK_EQUAL(ee2.GetValue(), -3);
    sprintf(buff1, "strcmp('%s', '%s')", strs[2], strs[1]);
    ee2.Change(buff1);
    CHECK_EQUAL(ee2.GetValue(), 3);
    sprintf(buff1, "strcmp('%s', '%s')", strs[2], strs[2]);
    ee2.Change(buff1);
    CHECK_EQUAL(ee2.GetValue(), 0);
    // strncmp
    sprintf(buff1, "strncmp('%s', '%s', 1)", strs[0], strs[1]);
    ee2.Change(buff1);
    CHECK_EQUAL(ee2.GetValue(), -3);
    sprintf(buff1, "strncmp('%s', '%s', 1)", strs[2], strs[1]);
    ee2.Change(buff1);
    CHECK_EQUAL(ee2.GetValue(), 3);
    sprintf(buff1, "strncmp('%s', '%s', 1)", strs[2], strs[2]);
    ee2.Change(buff1);
    CHECK_EQUAL(ee2.GetValue(), 0);
    std::string bstr;
    for (ii = 0; ii < 4; ii++)
        bstr += strs[ii];
    for (ii = 0; ii < 4; ii++)
        bstr += strs[ii];
    for (ii = 3; ii < 5; ii++) {
        // strchr
        sprintf(buff1, "strchr('%s', '%s')", bstr.c_str(), strs[ii]);
        Expr ee3(buff1);
        CHECK_EQUAL(strlen(ee3.GetValue(NATURAL_FORMAT)), ii < 4 ? 15 : 0);
        // strrchr
        sprintf(buff1, "strrchr('%s', '%s')", bstr.c_str(), strs[ii]);
        ee3.Change(buff1);
        CHECK_EQUAL(strlen(ee3.GetValue(NATURAL_FORMAT)), ii < 4 ? 3 : 0);
        // strpbrk
        sprintf(buff1, "strpbrk('%s', '%s')", bstr.c_str(), strs[ii]);
        ee3.Change(buff1);
        CHECK_EQUAL(strlen(ee3.GetValue(NATURAL_FORMAT)), ii < 4 ? 15 : 0);
        // strstr
        sprintf(buff1, "strstr('%s', '%s')", bstr.c_str(), strs[ii]);
        ee3.Change(buff1);
        CHECK_EQUAL(strlen(ee3.GetValue(NATURAL_FORMAT)), ii < 4 ? 15 : 0);
// fprintf(stdout, "%s = %s\n", buff1, ee3.GetValue(NATURAL_FORMAT));
    }
    for (ii = 0; ii < 2; ii++) {
        // strspn
        sprintf(buff1, "strspn('%s', '%s')", bstr.c_str(), strs[ii == 0 ? 0 : 4]);
        Expr ee4(buff1);
        CHECK_EQUAL(ee4.GetValue(), ii == 0 ? 3 : 0);
        // strcspn
        sprintf(buff1, "strcspn('%s', '%s')", bstr.c_str(), strs[ii == 0 ? 3 : 4]);
        ee4.Change(buff1);
        CHECK_EQUAL(ee4.GetValue(), ii == 0 ? 9 : 24);
    }
    // strlen
    sprintf(buff1, "strlen('%s')", bstr.c_str());
    Expr ee5(buff1);
    CHECK_EQUAL(ee5.GetValue(), 24);
    sprintf(buff1, "strlen('%s')", strs[0]);
    ee5.Change(buff1);
    CHECK_EQUAL(ee5.GetValue(), 3);
    // strtok
    sprintf(buff1, "strtok('%s', '%s')", bstr.c_str(), strs[3]);
    Expr ee6(buff1);
    CHECK_EQUAL(strlen(ee6.GetValue(NATURAL_FORMAT)), 9);
// fprintf(stdout, "%s = %s\n", buff1, ee6.GetValue(NATURAL_FORMAT));
}

TEST(FuncTableKernel)
{
    int ii = 0;
    char buff1[1024];
    // atof
    double fval = 1.25;
    sprintf(buff1, "atof('%f')", fval);
    Expr ee1(buff1);
    CHECK_CLOSE(fval, ee1.GetValue(), gband);
    fval = 156.25;
    sprintf(buff1, "atof('%f')", fval);
    ee1.Change(buff1);
    CHECK_CLOSE(fval, ee1.GetValue(), gband);
    // system
    std::string tfile = "/tmp/FuncTableTest1_" + std::to_string(getpid());
    sprintf(buff1, "system('rm -f %s')", tfile.c_str());
    Expr ee2(buff1);
    CHECK_EQUAL(-1, access(tfile.c_str(), F_OK));
// fprintf(stdout, "%s = %f - access = %d\n", buff1, ee2.GetValue(), access(tfile.c_str(), F_OK));
    sprintf(buff1, "system('touch %s')", tfile.c_str());
    ee2.Change(buff1);
    (void)ee2.GetValue();
    CHECK_EQUAL(0, access(tfile.c_str(), F_OK));
// fprintf(stdout, "%s = %f - access = %d\n", buff1, ee2.GetValue(), access(tfile.c_str(), F_OK));
    sprintf(buff1, "system('rm -f %s')", tfile.c_str());
    ee2.Change(buff1);
    (void)ee2.GetValue();
    CHECK_EQUAL(-1, access(tfile.c_str(), F_OK));
// fprintf(stdout, "%s = %f - access = %d\n", buff1, ee2.GetValue(), access(tfile.c_str(), F_OK));
    // getenv
    setenv("FuncTableTestEnv", "Env1", 1);
    sprintf(buff1, "getenv('FuncTableTestEnv')");
    Expr ee3(buff1);
    CHECK_EQUAL("Env1", ee3.GetValue(NATURAL_FORMAT));
    unsetenv("FuncTableTestEnv");
    // getArchName
    sprintf(buff1, "getArchName()");
    Expr ee4(buff1);
// fprintf(stdout, "%s = %s\n", buff1, ee4.GetValue(NATURAL_FORMAT));
    // rand
    sprintf(buff1, "rand()");
    Expr ee5(buff1);
    double refval = ee5.GetValue();
    for (ii = 0; ii < 10; ii++) {
        double rval = ee5.GetValue();
        CHECK(rval != refval);
    }
    // date
    sprintf(buff1, "date()");
    Expr ee6(buff1);
    std::string refstr = ee6.GetValue(NATURAL_FORMAT);
    for (ii = 0; ii < 2; ii++) {
        sleep(1);
        CHECK(refstr != ee6.GetValue(NATURAL_FORMAT));
    }
}

// This needs to be done here so it can be used as a reference below. Specifically
// the Ramp syntax.
TEST(FuncTableArrays)
{
    int ii = 0;
    char buff1[1024];
    // SimpleArray
    sprintf(buff1, "SimpleArray(5, 1V)");
    Expr ee1(buff1);
    ev_ArrayId arr1 = ee1.GetArrayId();
    CHECK_EQUAL(5, arr1.GetNumPoints());
    CHECK_EQUAL(1, arr1.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr1.GetPrimitiveDataType());    
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    const ev_ArrayFloat *arr1_float = arr1.GetFloatArray();
    CHECK(arr1_float != nullptr);
    if ((arr1_float != nullptr) && (arr1.GetNumPoints() == 5))
        for (ii = 0; ii < 5; ii++)
            CHECK_CLOSE(1.0, arr1_float[ii], gband);
    // SimpleArray
    sprintf(buff1, "SimpleArray(6, 2V, 1ms)");
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(6, arr1.GetNumPoints());
    CHECK_EQUAL(1, arr1.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr1.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(0.001, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_float = arr1.GetFloatArray();
    CHECK(arr1_float != nullptr);
    if ((arr1_float != nullptr) && (arr1.GetNumPoints() == 6))
        for (ii = 0; ii < 6; ii++)
            CHECK_CLOSE(2.0, arr1_float[ii], gband);
    // SimpleIntArray
    sprintf(buff1, "SimpleIntArray(4, 22)");
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(4, arr1.GetNumPoints());
    CHECK_EQUAL(1, arr1.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1, arr1.GetIndexStep(0).GetValue(), gband);
    const ev_ArrayInt *arr1_int = arr1.GetIntArray();
    CHECK(arr1_int != nullptr);
    if ((arr1_int != nullptr) && (arr1.GetNumPoints() == 4))
        for (ii = 0; ii < 4; ii++)
            CHECK_EQUAL(22, arr1_int[ii]);
    // Array - empty
    sprintf(buff1, "Array()");
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(0, arr1.GetNumPoints());
    CHECK_EQUAL(1, arr1.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr1.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_float = arr1.GetFloatArray();
    CHECK(arr1_float == nullptr);
    // Array - single dimension
    sprintf(buff1, "Array(1V, 2V, 3V, 4V, 5V)");
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(5, arr1.GetNumPoints());
    CHECK_EQUAL(1, arr1.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr1.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_float = arr1.GetFloatArray();
    CHECK(arr1_float != nullptr);
    if ((arr1_float != nullptr) && (arr1.GetNumPoints() == 5))
        for (ii = 0; ii < 5; ii++)
            CHECK_CLOSE(1.0 + (ii * 1.0), arr1_float[ii], gband);
    // Array - multi-dimension
    sprintf(buff1, "Array(Array(-4V, -3V, -2V), Array(-1V, 0V, 1V), Array(2V, 3V, 4V), Array(5V, 6V, 7V))");
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(12, arr1.GetNumPoints());
    CHECK_EQUAL(2, arr1.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr1.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_float = arr1.GetFloatArray();
    CHECK(arr1_float != nullptr);
    if ((arr1_float != nullptr) && (arr1.GetNumPoints() == 12))
        for (ii = 0; ii < 12; ii++)
            CHECK_CLOSE(-4.0 + (ii * 1.0), arr1_float[ii], gband);
    // IntArray - empty
    sprintf(buff1, "IntArray()");
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(0, arr1.GetNumPoints());
    CHECK_EQUAL(1, arr1.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_int = arr1.GetIntArray();
    CHECK(arr1_int == nullptr);
    // IntArray - single dimension
    sprintf(buff1, "IntArray(1, 2, 3, 4, 5)");
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(5, arr1.GetNumPoints());
    CHECK_EQUAL(1, arr1.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_int = arr1.GetIntArray();
    CHECK(arr1_int != nullptr);
    if ((arr1_int != nullptr) && (arr1.GetNumPoints() == 5))
        for (ii = 0; ii < 5; ii++)
            CHECK_EQUAL(1 + (ii * 1), arr1_int[ii]);
    // UnsignedArray - empty
    sprintf(buff1, "UnsignedArray()");
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(0, arr1.GetNumPoints());
    CHECK_EQUAL(1, arr1.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, arr1.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    const ev_ArrayUnsigned *arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned == nullptr);
    // UnsignedArray - single dimension
    sprintf(buff1, "UnsignedArray(1, 2, 3, 4, 5)");
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(5, arr1.GetNumPoints());
    CHECK_EQUAL(1, arr1.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, arr1.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned != nullptr);
    if ((arr1_unsigned != nullptr) && (arr1.GetNumPoints() == 5))
        for (ii = 0; ii < 5; ii++)
            CHECK_EQUAL(1 + (ii * 1), arr1_unsigned[ii]);
    // Ramp - size, start, end, resolution
    sprintf(buff1, "Ramp(41, -3V, 1.1V, 100mV)");
    Expr ee2(buff1);
    ev_ArrayId arr2 = ee2.GetArrayId();
    CHECK_EQUAL(41, arr2.GetNumPoints());
    CHECK_EQUAL(1, arr2.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr2.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr2.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr2.GetIndexStep(0).GetValue(), gband);
    const ev_ArrayFloat *arr2_float = arr2.GetFloatArray();
    CHECK(arr2_float != nullptr);
    if ((arr2_float != nullptr) && (arr2.GetNumPoints() == 41))
        for (ii = 0; ii < 41; ii++)
            CHECK_CLOSE(-3.0 + (ii * 0.1), arr2_float[ii], gband);
    // Ramp - number of bits
    sprintf(buff1, "Ramp(8)");
    ee2.Change(buff1);
    arr2 = ee2.GetArrayId();
    CHECK_EQUAL(256, arr2.GetNumPoints());
    CHECK_EQUAL(1, arr2.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr2.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr2.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr2.GetIndexStep(0).GetValue(), gband);
    arr2_float = arr2.GetFloatArray();
    CHECK(arr2_float != nullptr);
    if ((arr2_float != nullptr) && (arr2.GetNumPoints() == 256))
        for (ii = 0; ii < 256; ii++)
            CHECK_CLOSE(ii, arr2_float[ii], gband);
    // Ramp - number of bits, number of precodes (zero), number of postcodes (max)
    sprintf(buff1, "Ramp(8, 8, 16)");
    ee2.Change(buff1);
    arr2 = ee2.GetArrayId();
    CHECK_EQUAL(280, arr2.GetNumPoints());
    CHECK_EQUAL(1, arr2.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr2.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr2.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr2.GetIndexStep(0).GetValue(), gband);
    arr2_float = arr2.GetFloatArray();
    CHECK(arr2_float != nullptr);
    if ((arr2_float != nullptr) && (arr2.GetNumPoints() == 280))
        for (ii = 0; ii < 280; ii++)
            CHECK_CLOSE((ii < 8) ? 0 : (ii < 264) ? ii - 8 : 255, arr2_float[ii], gband);
    // SineWave - num points, duration, min, max, num tones, frequencies
    int npoints = 256;
    sprintf(buff1, "SineWave(%d, 1ms, 0V, 1V, 1KHz)", npoints);
    ee2.Change(buff1);
    arr2 = ee2.GetArrayId();
    CHECK_EQUAL(npoints, arr2.GetNumPoints());
    CHECK_EQUAL(1, arr2.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr2.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr2.MultiSiteEnabled());
    CHECK_CLOSE(1e-3/npoints, arr2.GetIndexStep(0).GetValue(), gband);
    arr2_float = arr2.GetFloatArray();
    CHECK(arr2_float != nullptr);
    if ((arr2_float != nullptr) && (arr2.GetNumPoints() == npoints)) {
        std::vector<double> expect_wave = CalcSinePoints1(npoints, 0.0, 1.0, 1e-3, { 1e3 });
        for (ii = 0; ii < npoints; ii++)
            CHECK_CLOSE(expect_wave[ii], arr2_float[ii], gband);
    }
    npoints = 1024;
    sprintf(buff1, "SineWave(%d, 1ms, 0V, 1V, 1KHz, 4KHz)", npoints);
    ee2.Change(buff1);
    arr2 = ee2.GetArrayId();
    CHECK_EQUAL(npoints, arr2.GetNumPoints());
    CHECK_EQUAL(1, arr2.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr2.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr2.MultiSiteEnabled());
    CHECK_CLOSE(1e-3/npoints, arr2.GetIndexStep(0).GetValue(), gband);
    arr2_float = arr2.GetFloatArray();
    CHECK(arr2_float != nullptr);
    if ((arr2_float != nullptr) && (arr2.GetNumPoints() == npoints)) {
        std::vector<double> expect_wave = CalcSinePoints1(npoints, 0.0, 1.0, 1e-3, { 1e3, 4e3 });
        for (ii = 0; ii < npoints; ii++)
            CHECK_CLOSE(expect_wave[ii], arr2_float[ii], gband);
    }
    // SineWave - num points, duration, [ min, max, frequency ]
    npoints = 1024;
    sprintf(buff1, "SineWave(%d, 1ms, 0V, 600mV, 1KHz, 0V, 400mV, 4KHz)", npoints);
    ee2.Change(buff1);
    arr2 = ee2.GetArrayId();
    CHECK_EQUAL(npoints, arr2.GetNumPoints());
    CHECK_EQUAL(1, arr2.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr2.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr2.MultiSiteEnabled());
    CHECK_CLOSE(1e-3/npoints, arr2.GetIndexStep(0).GetValue(), gband);
    arr2_float = arr2.GetFloatArray();
    CHECK(arr2_float != nullptr);
    if ((arr2_float != nullptr) && (arr2.GetNumPoints() == npoints)) {
        std::vector<double> expect_wave = CalcSinePoints2(npoints, 1e-3, { 0.0, 0.6, 1e3, 0.0, 0.4, 4e3 });
        for (ii = 0; ii < npoints; ii++)
            CHECK_CLOSE(expect_wave[ii], arr2_float[ii], gband);
    }
    // SineWave - num points, duration, filter freq, min, max, num tones, frequencies
    npoints = 256;
    sprintf(buff1, "SineWave(%d, 1ms, 12KHz, 0V, 1V, 1KHz)", npoints);
    ee2.Change(buff1);
    arr2 = ee2.GetArrayId();
    CHECK_EQUAL(npoints, arr2.GetNumPoints());
    CHECK_EQUAL(1, arr2.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr2.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr2.MultiSiteEnabled());
    CHECK_CLOSE(1e-3/npoints, arr2.GetIndexStep(0).GetValue(), gband);
    arr2_float = arr2.GetFloatArray();
    CHECK(arr2_float != nullptr);
    if ((arr2_float != nullptr) && (arr2.GetNumPoints() == npoints)) {
        std::vector<double> expect_wave = CalcSinePoints1(npoints, 0.0, 1.0, 1e-3, { 1e3 }, 12e3);
        for (ii = 0; ii < npoints; ii++)
            CHECK_CLOSE(expect_wave[ii], arr2_float[ii], gband);
    }
    npoints = 1024;
    sprintf(buff1, "SineWave(%d, 1ms, 12KHz, 0V, 1V, 1KHz, 4KHz)", npoints);
    ee2.Change(buff1);
    arr2 = ee2.GetArrayId();
    CHECK_EQUAL(npoints, arr2.GetNumPoints());
    CHECK_EQUAL(1, arr2.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr2.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr2.MultiSiteEnabled());
    CHECK_CLOSE(1e-3/npoints, arr2.GetIndexStep(0).GetValue(), gband);
    arr2_float = arr2.GetFloatArray();
    CHECK(arr2_float != nullptr);
    if ((arr2_float != nullptr) && (arr2.GetNumPoints() == npoints)) {
        std::vector<double> expect_wave = CalcSinePoints1(npoints, 0.0, 1.0, 1e-3, { 1e3, 4e3 }, 12e3);
        for (ii = 0; ii < npoints; ii++)
            CHECK_CLOSE(expect_wave[ii], arr2_float[ii], gband);
    }
    // SineWave - num points, duration, filter freq, [ min, max, frequency ]
    npoints = 1024;
    sprintf(buff1, "SineWave(%d, 1ms, 12KHz, 0V, 600mV, 1KHz, 0V, 400mV, 4KHz)", npoints);
    ee2.Change(buff1);
    arr2 = ee2.GetArrayId();
    CHECK_EQUAL(npoints, arr2.GetNumPoints());
    CHECK_EQUAL(1, arr2.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr2.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr2.MultiSiteEnabled());
    CHECK_CLOSE(1e-3/npoints, arr2.GetIndexStep(0).GetValue(), gband);
    arr2_float = arr2.GetFloatArray();
    CHECK(arr2_float != nullptr);
    if ((arr2_float != nullptr) && (arr2.GetNumPoints() == npoints)) {
        std::vector<double> expect_wave = CalcSinePoints2(npoints, 1e-3, { 0.0, 0.6, 1e3, 0.0, 0.4, 4e3 }, 12e3);
        for (ii = 0; ii < npoints; ii++)
            CHECK_CLOSE(expect_wave[ii], arr2_float[ii], gband);
    }
    // SineSweep - num_setup_points, num_points, sample_freq, minv, maxv, start_freq, stop_freq
    Expr ee3;
    int nsetup = 3;
    npoints = 256;
    ev_ArrayId arr3;
    const ev_ArrayFloat *arr3_float = NULL;
#if ArrayExprFuncs_cxx_FIX_IN_LINUX_NEXT
    sprintf(buff1, "SineSweep(%d, %d, 8KHz, 0V, 1V, 1KHz, 4KHz)", nsetup, npoints);
    ee3.Change(buff1);
    arr3 = ee3.GetArrayId();
    CHECK_EQUAL(nsetup + npoints, arr3.GetNumPoints());
    CHECK_EQUAL(1, arr3.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr3.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr3.MultiSiteEnabled());
    CHECK_CLOSE(1.0/8e3, arr3.GetIndexStep(0).GetValue(), gband);
    arr3_float = arr3.GetFloatArray();
    CHECK(arr3_float != nullptr);
    if ((arr3_float != nullptr) && (arr3.GetNumPoints() == (nsetup + npoints))) {
        std::vector<double> expect_wave = CalcSweepPoints(nsetup, npoints, 8e3, 0.0, 1.0, 1e3, 4e3, true);
        for (ii = 0; ii < nsetup + npoints; ii++)
            CHECK_CLOSE(expect_wave[ii], arr3_float[ii], gband);
    }
#endif
    // CosineSweep
    sprintf(buff1, "CosineSweep(%d, %d, 8KHz, 0V, 1V, 1KHz, 4KHz)", nsetup, npoints);
    ee3.Change(buff1);
    arr3 = ee3.GetArrayId();
    CHECK_EQUAL(nsetup + npoints, arr3.GetNumPoints());
    CHECK_EQUAL(1, arr3.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr3.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr3.MultiSiteEnabled());
    CHECK_CLOSE(1.0/8e3, arr3.GetIndexStep(0).GetValue(), gband);
    arr3_float = arr3.GetFloatArray();
    CHECK(arr3_float != nullptr);
    if ((arr3_float != nullptr) && (arr3.GetNumPoints() == (nsetup + npoints))) {
        std::vector<double> expect_wave = CalcSweepPoints(nsetup, npoints, 8e3, 0.0, 1.0, 1e3, 4e3, false);
        for (ii = 0; ii < nsetup + npoints; ii++)
            CHECK_CLOSE(expect_wave[ii], arr3_float[ii], gband);
    }
    // ConvertArrayToFloat
    sprintf(buff1, "ConvertArrayToFloat(IntArray(-2, -1, 0, 1, 2))");
    Expr ee4f(buff1);
    ev_ArrayId arr4f = ee4f.GetArrayId();
    CHECK_EQUAL(5, arr4f.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr4f.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr4f.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr4f.GetIndexStep(0).GetValue(), gband);
    const ev_ArrayFloat *arr4_float = arr4f.GetFloatArray();
    CHECK(arr4_float != nullptr);
    if ((arr4_float != nullptr) && (arr4f.GetNumPoints() == 5)) {
        for (ii = 0; ii < 5; ii++)
            CHECK_CLOSE(-2 + ii, arr4_float[ii], gband);
    }
    sprintf(buff1, "ConvertArrayToFloat(UnsignedArray(2147483646, 2147483647, 2147483648, 2147483649, 2147483650))");
    ee4f.Change(buff1);
    arr4f = ee4f.GetArrayId();
    CHECK_EQUAL(5, arr4f.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr4f.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr4f.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr4f.GetIndexStep(0).GetValue(), gband);
    arr4_float = arr4f.GetFloatArray();
    CHECK(arr4_float != nullptr);
    if ((arr4_float != nullptr) && (arr4f.GetNumPoints() == 5)) {
        for (ii = 0; ii < 5; ii++)
            CHECK_CLOSE(0x7FFFFFFE + unsigned(ii), arr4_float[ii], gband);
    }
    // ConvertArrayToInt
    sprintf(buff1, "ConvertArrayToInt(Array(-2, -1.1, 0.2, 1.3, 2.4))");
    Expr ee4i(buff1);
    ev_ArrayId arr4i = ee4i.GetArrayId();
    CHECK_EQUAL(5, arr4i.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr4i.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr4i.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr4i.GetIndexStep(0).GetValue(), gband);
    const ev_ArrayInt *arr4_int = arr4i.GetIntArray();
    CHECK(arr4_int != nullptr);
    if ((arr4_int != nullptr) && (arr4i.GetNumPoints() == 5)) {
        for (ii = 0; ii < 5; ii++)
            CHECK_EQUAL(-2 + ii, arr4_int[ii]);
    }
    sprintf(buff1, "ConvertArrayToInt(UnsignedArray(2147483646, 2147483647, 2147483648, 2147483649, 2147483650))");
    ee4i.Change(buff1);
    arr4i = ee4i.GetArrayId();
    CHECK_EQUAL(5, arr4i.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr4i.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr4i.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr4i.GetIndexStep(0).GetValue(), gband);
    arr4_int = arr4i.GetIntArray();
    CHECK(arr4_int != nullptr);
    if ((arr4_int != nullptr) && (arr4i.GetNumPoints() == 5)) {
        for (ii = 0; ii < 5; ii++)
            CHECK_EQUAL((ii < 2) ? 0x7FFFFFFE + unsigned(ii) : 0x80000000, arr4_int[ii]);	// unsigned to int above INT_MAX returns INT_MIN
    }
    // ConvertArrayToUnsigned
    sprintf(buff1, "ConvertArrayToUnsigned(Array(2, 3.1, 4.2, 5.3, 6.4))");
    Expr ee4u(buff1);
    ev_ArrayId arr4u = ee4u.GetArrayId();
    CHECK_EQUAL(5, arr4u.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, arr4u.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr4u.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr4u.GetIndexStep(0).GetValue(), gband);
    const ev_ArrayUnsigned *arr4_unsigned = arr4u.GetUnsignedArray();
    CHECK(arr4_unsigned != nullptr);
    if ((arr4_unsigned != nullptr) && (arr4u.GetNumPoints() == 5)) {
        for (ii = 0; ii < 5; ii++)
            CHECK_EQUAL(2 + ii, arr4_unsigned[ii]);
    }
    sprintf(buff1, "ConvertArrayToUnsigned(IntArray(-2, -1, 0, 1, 2))");
    ee4u.Change(buff1);
    arr4u = ee4u.GetArrayId();
    CHECK_EQUAL(5, arr4u.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, arr4u.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr4u.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr4u.GetIndexStep(0).GetValue(), gband);
    arr4_unsigned = arr4u.GetUnsignedArray();
    CHECK(arr4_unsigned != nullptr);
    if ((arr4_unsigned != nullptr) && (arr4u.GetNumPoints() == 5)) {
        for (ii = 0; ii < 5; ii++)
            CHECK_EQUAL(unsigned(4294967294) + unsigned(ii), arr4_unsigned[ii]);	// cast equals same bit values
    }
    // OnesComp
    sprintf(buff1, "OnesComp(UnsignedArray(1,5,9,13,17,21,25,29), 6)");
    Expr ee5(buff1);
    ev_ArrayId arr5 = ee5.GetArrayId();
    CHECK_EQUAL(8, arr5.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, arr5.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr5.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr5.GetIndexStep(0).GetValue(), gband);
    const ev_ArrayUnsigned *arr5_unsigned = arr5.GetUnsignedArray();
    CHECK(arr5_unsigned != nullptr);
    if ((arr5_unsigned != nullptr) && (arr5.GetNumPoints() == 8)) {
        for (ii = 0; ii < 8; ii++)
            CHECK_EQUAL(~(1 + (ii * 4)) & 0x3F, arr5_unsigned[ii]);
    }
    sprintf(buff1, "OnesComp(IntArray(511,1023,2047,4095,8191,16383,32767,65535), 16)");
    ee5.Change(buff1);
    arr5 = ee5.GetArrayId();
    CHECK_EQUAL(8, arr5.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr5.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr5.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr5.GetIndexStep(0).GetValue(), gband);
    arr5_unsigned = arr5.GetUnsignedArray();
    CHECK(arr5_unsigned != nullptr);
    if ((arr5_unsigned != nullptr) && (arr5.GetNumPoints() == 8)) {
        for (ii = 0; ii < 8; ii++)
            CHECK_EQUAL(~((1 << (ii + 9)) - 1) & 0xFFFF, arr5_unsigned[ii]);
    }
    // TwosComp
    sprintf(buff1, "TwosComp(UnsignedArray(1,5,9,13,17,21,25,29), 6)");
    ee5.Change(buff1);
    arr5 = ee5.GetArrayId();
    CHECK_EQUAL(8, arr5.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, arr5.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr5.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr5.GetIndexStep(0).GetValue(), gband);
    arr5_unsigned = arr5.GetUnsignedArray();
    CHECK(arr5_unsigned != nullptr);
    if ((arr5_unsigned != nullptr) && (arr5.GetNumPoints() == 8)) {
        for (ii = 0; ii < 8; ii++)
            CHECK_EQUAL(((1 + (ii * 4)) ^ 0x20) & 0x3F, arr5_unsigned[ii]);
    }
    sprintf(buff1, "TwosComp(IntArray(511,-1023,2047,-4095,8191,-16383,32767,-65535), 16)");
    ee5.Change(buff1);
    arr5 = ee5.GetArrayId();
    CHECK_EQUAL(8, arr5.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr5.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr5.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr5.GetIndexStep(0).GetValue(), gband);
    arr5_unsigned = arr5.GetUnsignedArray();
    CHECK(arr5_unsigned != nullptr);
    if ((arr5_unsigned != nullptr) && (arr5.GetNumPoints() == 8)) {
        for (ii = 0; ii < 8; ii++) {
            int expect = ((1 << (ii + 9)) - 1) * ((ii & 1) ? -1 : 1);
            unsigned mask = (ii & 1) ? 0xFFFF8000 : 0x8000;
            CHECK_EQUAL((expect ^ mask) & 0xFFFF, arr5_unsigned[ii]);
        }
    }
    // Spread
    sprintf(buff1, "Spread(UnsignedArray(1,5,9,13,17,21,25,29), 6)");
    int expect_points = 8 * 6;
    ee5.Change(buff1);
    arr5 = ee5.GetArrayId();
    CHECK_EQUAL(expect_points, arr5.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, arr5.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr5.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr5.GetIndexStep(0).GetValue(), gband);
    arr5_unsigned = arr5.GetUnsignedArray();
    CHECK(arr5_unsigned != nullptr);
    if ((arr5_unsigned != nullptr) && (arr5.GetNumPoints() == expect_points)) {
        for (ii = 0; ii < 8; ii++)
            for (int sp = 0; sp < 6; sp++)
                CHECK_EQUAL(1 + (ii * 4), arr5_unsigned[(ii * 6) + sp]);
    }
    sprintf(buff1, "Spread(IntArray(511,1023,2047,4095,8191,16383,32767,65535), 5)");
    expect_points = 8 * 5;
    ee5.Change(buff1);
    arr5 = ee5.GetArrayId();
    CHECK_EQUAL(expect_points, arr5.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr5.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr5.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr5.GetIndexStep(0).GetValue(), gband);
    arr5_unsigned = arr5.GetUnsignedArray();
    CHECK(arr5_unsigned != nullptr);
    if ((arr5_unsigned != nullptr) && (arr5.GetNumPoints() == expect_points)) {
        for (ii = 0; ii < 8; ii++)
            for (int sp = 0; sp < 5; sp++)
                CHECK_EQUAL((1 << (ii + 9)) - 1, arr5_unsigned[(ii * 5) + sp]);
    }
    // SumElements
    sprintf(buff1, "SumElements(IntArray(1,2,3,4,5,6))");
    Expr ee6(buff1);
    CHECK_EQUAL(21, ee6.GetIntValue());
    CHECK_CLOSE(21.0, ee6.GetValue(), gband);
    sprintf(buff1, "SumElements(Array(1V,3V,5V,7V),Array(20V,2V,29V),Array(100mV,200mV,300mV))");
    ee6.Change(buff1);
    CHECK_CLOSE(67.6, ee6.GetValue(), gband);
    // MeanElements
    sprintf(buff1, "MeanElements(IntArray(1,2,3,4,5,6))");
    ee6.Change(buff1);
    CHECK_EQUAL(3, ee6.GetIntValue());
    CHECK_CLOSE(3.5, ee6.GetValue(), gband);
    sprintf(buff1, "MeanElements(Array(1V,3V,5V,7V),Array(20V,2V,29V),Array(100mV,200mV,300mV))");
    ee6.Change(buff1);
    CHECK_CLOSE(6.76, ee6.GetValue(), gband);
    // MinElements
    sprintf(buff1, "MinElements(IntArray(1,2,-3,4,-5,6))");
    ee6.Change(buff1);
    CHECK_EQUAL(-5, ee6.GetIntValue());
    CHECK_CLOSE(-5.0, ee6.GetValue(), gband);
    sprintf(buff1, "MinElements(Array(-1V,3V,5V,7V),Array(20V,2V,29V),Array(100mV,200mV,300mV))");
    ee6.Change(buff1);
    CHECK_CLOSE(-1.0, ee6.GetValue(), gband);
    // AbsMinElements
    sprintf(buff1, "AbsMinElements(IntArray(1,2,-3,4,-5,6))");
    ee6.Change(buff1);
    CHECK_EQUAL(1, ee6.GetIntValue());
    CHECK_CLOSE(1.0, ee6.GetValue(), gband);
    sprintf(buff1, "AbsMinElements(Array(-1V,3V,5V,7V),Array(20V,2V,29V),Array(100mV,200mV,300mV))");
    ee6.Change(buff1);
    CHECK_CLOSE(0.1, ee6.GetValue(), gband);
    // MaxElements
    sprintf(buff1, "MaxElements(IntArray(1,2,-3,4,-5,6))");
    ee6.Change(buff1);
    CHECK_EQUAL(6, ee6.GetIntValue());
    CHECK_CLOSE(6.0, ee6.GetValue(), gband);
    sprintf(buff1, "MaxElements(Array(-1V,3V,5V,7V),Array(20V,2V,-29V),Array(100mV,200mV,300mV))");
    ee6.Change(buff1);
    CHECK_CLOSE(20.0, ee6.GetValue(), gband);
    // AbsMaxElements
    sprintf(buff1, "AbsMaxElements(IntArray(1,2,-3,4,5,-6))");
    ee6.Change(buff1);
    CHECK_EQUAL(-6, ee6.GetIntValue());
    CHECK_CLOSE(-6.0, ee6.GetValue(), gband);
    sprintf(buff1, "AbsMaxElements(Array(-1V,3V,5V,7V),Array(20V,2V,-29V),Array(100mV,200mV,300mV))");
    ee6.Change(buff1);
    CHECK_CLOSE(-29.0, ee6.GetValue(), gband);
    // RangeElements
    sprintf(buff1, "RangeElements(IntArray(1,2,-3,4,-5,6))");
    ee6.Change(buff1);
    CHECK_EQUAL(11, ee6.GetIntValue());
    CHECK_CLOSE(11.0, ee6.GetValue(), gband);
    sprintf(buff1, "RangeElements(Array(-1V,3V,5V,7V),Array(20V,2V,-29V),Array(100mV,200mV,300mV))");
    ee6.Change(buff1);
    CHECK_CLOSE(49.0, ee6.GetValue(), gband);
    // IndexMinElements
    sprintf(buff1, "IndexMinElements(IntArray(1,2,-3,4,-5,6))");
    Expr ee7(buff1);
    CHECK_EQUAL(4, ee7.GetIntValue());
    sprintf(buff1, "IndexMinElements(Array(-1V,3V,5V,7V,20V,2V,-29V,100mV,200mV,300mV))");
    ee7.Change(buff1);
    CHECK_EQUAL(6, ee7.GetIntValue());
    // IndexMaxElements
    sprintf(buff1, "IndexMaxElements(IntArray(1,2,-3,4,-5,6))");
    ee7.Change(buff1);
    CHECK_EQUAL(5, ee7.GetIntValue());
    sprintf(buff1, "IndexMaxElements(Array(-1V,3V,5V,7V,20V,2V,-29V,100mV,200mV,300mV))");
    ee7.Change(buff1);
    CHECK_EQUAL(4, ee7.GetIntValue());
    // DFT
    npoints = 1024;
    sprintf(buff1, "DFT(SineWave(%d, 1ms, 12KHz, 0V, 600mV, 1KHz, 0V, 400mV, 4KHz))", npoints);
    Expr ee8(buff1);
    ev_ArrayId arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    const ev_ArrayFloat *arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            // DC degredation should be near zero, 1K should be around -4dB, and 4K should be around -6dB
            double lo_lim = (ii == 0) ? -0.1 : (ii == 1) ? -4.5 : (ii == 4) ? -6.4 : -350.0;
            double hi_lim = (ii == 0) ? 0.0 : (ii == 1) ? -4.4 : (ii == 4) ? -6.3 : -250.0;
            CHECK(arr8_float[ii] > lo_lim);
            CHECK(arr8_float[ii] < hi_lim);
// fprintf(stdout, "%3d - lo %f, val %f, hi %f\n", ii, lo_lim, arr8_float[ii], hi_lim);
        }
    }
    sprintf(buff1, "DFT(SineWave(%d, 1ms, 16KHz, 0V, 1V, 1KHz, 0V, 1V, 8KHz))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            // DC degredation should be around -2, 1K should be around -8dB, and 8K should be around -4dB
	    double lo_lim = (ii == 0) ? -2.1 : (ii == 1) ? -8.1 : (ii == 8) ? -4.2 : -350.0;
	    double hi_lim = (ii == 0) ? -2.0 : (ii == 1) ? -8.0 : (ii == 8) ? -4.1 : -250.0;
	    CHECK(arr8_float[ii] > lo_lim);
	    CHECK(arr8_float[ii] < hi_lim);
// fprintf(stdout, "%3d - lo %f, val %f, hi %f\n", ii, lo_lim, arr8_float[ii], hi_lim);
        }
    }
    // DFTV
    npoints = 1024;
    sprintf(buff1, "DFTV(SineWave(%d, 1ms, 12KHz, 0V, 600mV, 1KHz, 0V, 400mV, 4KHz))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            // DC value should be 500mV, 1K should be around 300mV, and 4K should be around 250mV
	    double expect = (ii == 0) ? 0.5 : (ii == 1) ? 0.303455 : (ii == 4) ? 0.241840 : 0.0;
            CHECK_CLOSE(expect, arr8_float[ii], 1e-6);
        }
    }
    sprintf(buff1, "DFTV(SineWave(%d, 1ms, 16KHz, 0V, 1V, 1KHz, 0V, 1V, 8KHz))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            // DC value should be 1V, 1K should be around 500mV, and 8K should be around 750mV
	    double expect = (ii == 0) ? 1.0 : (ii == 1) ? 0.503227 : (ii == 8) ? 0.785398 : 0.0;
            CHECK_CLOSE(expect, arr8_float[ii], 1e-6);
        }
    }
    // FFT
    npoints = 1024;
    std::set<int> ignores = { 128, 256, 384 };
    sprintf(buff1, "FFT(SineWave(%d, 1ms, 12KHz, 0V, 600mV, 1KHz, 0V, 400mV, 4KHz))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            if (ignores.find(ii) == ignores.end()) {
                // DC should be near 6dB, 1K should be around -4dB, and 4K should be around -6dB
                double lo_lim = (ii == 0) ? 5.9 : (ii == 1) ? -4.5 : (ii == 4) ? -6.4 : -400.0;
                double hi_lim = (ii == 0) ? 6.0 : (ii == 1) ? -4.4 : (ii == 4) ? -6.3 : -250.0;
                CHECK(arr8_float[ii] > lo_lim);
                CHECK(arr8_float[ii] < hi_lim);
// fprintf(stdout, "%3d - lo %f, val %f, hi %f\n", ii, lo_lim, arr8_float[ii], hi_lim);
            }
        }
    }
    sprintf(buff1, "FFT(SineWave(%d, 1ms, 16KHz, 0V, 1V, 1KHz, 0V, 1V, 8KHz))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            // DC should be around 4dB, 1K should be around -8dB, and 8K should be around -4dB
	    double lo_lim = (ii == 0) ? 3.9 : (ii == 1) ? -8.1 : (ii == 8) ? -4.2 : -400.0;
	    double hi_lim = (ii == 0) ? 4.0 : (ii == 1) ? -8.0 : (ii == 8) ? -4.1 : -250.0;
	    CHECK(arr8_float[ii] > lo_lim);
	    CHECK(arr8_float[ii] < hi_lim);
// fprintf(stdout, "%3d - lo %f, val %f, hi %f\n", ii, lo_lim, arr8_float[ii], hi_lim);
        }
    }
    // FFTV
    npoints = 1024;
    sprintf(buff1, "FFTV(SineWave(%d, 1ms, 12KHz, 0V, 600mV, 1KHz, 0V, 400mV, 4KHz))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            // DC value should be 1V, 1K should be around 300mV, and 4K should be around 250mV
	    double expect = (ii == 0) ? 1.0 : (ii == 1) ? 0.303455 : (ii == 4) ? 0.241840 : 0.0;
            CHECK_CLOSE(expect, arr8_float[ii], 1e-6);
        }
    }
    sprintf(buff1, "FFTV(SineWave(%d, 1ms, 16KHz, 0V, 1V, 1KHz, 0V, 1V, 8KHz))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            // DC value should be 2V, 1K should be around 500mV, and 8K should be around 750mV
	    double expect = (ii == 0) ? 2.0 : (ii == 1) ? 0.503227 : (ii == 8) ? 0.785398 : 0.0;
            CHECK_CLOSE(expect, arr8_float[ii], 1e-6);
        }
    }
    // FFTP
    npoints = 1024;
    sprintf(buff1, "FFTP(SineWave(%d, 1ms, 12KHz, 0V, 600mV, 1KHz, 0V, 400mV, 4KHz))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            // DC value should be 1V, 1K should be around 300mV squared, and 4K should be around 250mV squared
	    double expect = (ii == 0) ? 1.0 : (ii == 1) ? 0.0920847 : (ii == 4) ? 0.0584865 : 0.0;
            CHECK_CLOSE(expect, arr8_float[ii], 1e-6);
        }
    }
    sprintf(buff1, "FFTP(SineWave(%d, 1ms, 16KHz, 0V, 1V, 1KHz, 0V, 1V, 8KHz))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            // DC value should be 2V sqared, 1K should be around 500mV squared, and 8K should be around 750mV squared
	    double expect = (ii == 0) ? 4.0 : (ii == 1) ? 0.253238 : (ii == 8) ? 0.61685 : 0.0;
            CHECK_CLOSE(expect, arr8_float[ii], 1e-6);
        }
    }
    // InvFFT
    // The only way to test the InvFFT is to use the information from the tests above as a reference. The input to InvFFT
    // needs to be a set of frequency bins indexed by Hz and containing dB values. The output of InvFFT should generate
    // a comparable waveform but it will have different phase relationships making the direct test of the resulting waveform
    // not work. Rather than have some arbitrary test, running the result of the InvFFT through DFT should result in the
    // same frequency bin information and energy as just running the original sine wave through the DFT as it does with
    // this test sequence.
    npoints = 1024;
    sprintf(buff1, "DFT(InvFFT(DFT(SineWave(%d, 1ms, 12KHz, 0V, 600mV, 1KHz, 0V, 400mV, 4KHz))))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            double lo_lim = (ii == 0) ? -0.1 : (ii == 1) ? -4.5 : (ii == 4) ? -6.4 : -400.0;
            double hi_lim = (ii == 0) ? 0.0 : (ii == 1) ? -4.4 : (ii == 4) ? -6.3 : -250.0;
	    CHECK(arr8_float[ii] > lo_lim);
	    CHECK(arr8_float[ii] < hi_lim);
// fprintf(stdout, "%3d - lo %f, val %f, hi %f\n", ii, lo_lim, arr8_float[ii], hi_lim);
        }
    }
    npoints = 1024;
    sprintf(buff1, "DFT(InvFFT(DFT(SineWave(%d, 1ms, 16KHz, 0V, 1V, 1KHz, 0V, 1V, 8KHz))))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
	    double lo_lim = (ii == 0) ? -2.1 : (ii == 1) ? -8.1 : (ii == 8) ? -4.2 : -350.0;
	    double hi_lim = (ii == 0) ? -2.0 : (ii == 1) ? -8.0 : (ii == 8) ? -4.1 : -250.0;
	    CHECK(arr8_float[ii] > lo_lim);
	    CHECK(arr8_float[ii] < hi_lim);
// fprintf(stdout, "%3d - lo %f, val %f, hi %f\n", ii, lo_lim, arr8_float[ii], hi_lim);
        }
    }
    // InvFFTV
    npoints = 1024;
    sprintf(buff1, "FFTV(InvFFTV(FFTV(SineWave(%d, 1ms, 12KHz, 0V, 600mV, 1KHz, 0V, 400mV, 4KHz))))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            // DC value should be 1V, 1K should be around 300mV, and 4K should be around 250mV
	    double expect = (ii == 0) ? 2.0 : (ii == 1) ? 0.303455 : (ii == 4) ? 0.241840 : 0.0;
            CHECK_CLOSE(expect, arr8_float[ii], 1e-6);
        }
    }
    sprintf(buff1, "FFTV(InvFFTV(FFTV(SineWave(%d, 1ms, 16KHz, 0V, 1V, 1KHz, 0V, 1V, 8KHz))))", npoints);
    ee8.Change(buff1);
    arr8 = ee8.GetArrayId();
    CHECK_EQUAL(npoints/2, arr8.GetNumPoints());
    CHECK_EQUAL(1, arr8.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr8.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr8.MultiSiteEnabled());
    CHECK_CLOSE(1e3, arr8.GetIndexStep(0).GetValue(), gband);
    arr8_float = arr8.GetFloatArray();
    CHECK(arr8_float != nullptr);
    if ((arr8_float != nullptr) && (arr8.GetNumPoints() == npoints/2)) {
        for (ii = 0; ii < npoints/2; ii++) {
            // DC value should be 2V, 1K should be around 500mV, and 8K should be around 750mV
	    double expect = (ii == 0) ? 4.0 : (ii == 1) ? 0.503227 : (ii == 8) ? 0.785398 : 0.0;
            CHECK_CLOSE(expect, arr8_float[ii], 1e-6);
        }
    }
}

TEST(FuncTableMath)
{
    int ii = 0;
    char buff1[1024];
    Expr ee_single;
    Expr ee_ramp;
    std::string NoneV = GetGlobalNamedExpr("NoneV", "V");
    // min (array)
    sprintf(buff1, "min(Ramp(41, -3V, 1.1V, 100mV))");
    ee_ramp.Change(buff1);
    CHECK_CLOSE(-3.0, ee_ramp.GetValue(), gband);
    // min (single)
    sprintf(buff1, "min(%s)", "5.0");
    ee_single.Change(buff1);
    CHECK_CLOSE(5.0, ee_single.GetValue(), gband);
    // min (more than one)
    sprintf(buff1, "min(1V, 3V, -1V)");
    Expr ee1(buff1);
    CHECK_CLOSE(-1.0, ee1.GetValue(), gband);
    // AbsMin (array)
    sprintf(buff1, "AbsMin(Ramp(41, -3V, 1.1V, 100mV))");
    ee_ramp.Change(buff1);
    CHECK_CLOSE(0.0, ee_ramp.GetValue(), gband);		// AbsMin does abs on each point and then does the min of the abs values, thus the lowest possible value can only be zero
    // AbsMin (single)
    sprintf(buff1, "AbsMin(%s)", "5.0");
    ee_single.Change(buff1);
    CHECK_CLOSE(5.0, ee_single.GetValue(), gband);
    // AbsMin (more than one)
    sprintf(buff1, "AbsMin(1V, 3V, -1V)");
    ee1.Change(buff1);
// fprintf(stdout, "%s = %f\n", buff1, ee1.GetValue());
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    // max (array)
    sprintf(buff1, "max(Ramp(41, -3V, 1.1V, 100mV))");
    ee_ramp.Change(buff1);
    CHECK_CLOSE(1.0, ee_ramp.GetValue(), gband);
    // max (single)
    sprintf(buff1, "max(%s)", "5.0");
    ee_single.Change(buff1);
    CHECK_CLOSE(5.0, ee_single.GetValue(), gband);
    // max (more than one)
    sprintf(buff1, "max(1V, 3V, -1V)");
    ee1.Change(buff1);
    CHECK_CLOSE(3.0, ee1.GetValue(), gband);
    // AbsMax (array)
    sprintf(buff1, "AbsMax(Ramp(41, -3V, 1.1V, 100mV))");
    ee_ramp.Change(buff1);
// fprintf(stdout, "%s = %f\n", buff1, ee_ramp.GetValue());
    CHECK_CLOSE(-3.0, ee_ramp.GetValue(), gband);	// AbsMax will identify the value of the array that was the absolute max but not report the absolute value, the original value
    // AbsMax (single)
    sprintf(buff1, "AbsMax(%s)", "5.0");
    ee_single.Change(buff1);
    CHECK_CLOSE(5.0, ee_single.GetValue(), gband);
    // AbsMax (more than one)
    sprintf(buff1, "AbsMax(1V, 3V, -1V)");
    ee1.Change(buff1);
    CHECK_CLOSE(3.0, ee1.GetValue(), gband);
    // ValidRange (string)
    sprintf(buff1, "ValidRange('less', 'value', 'great')");
    Expr ee3(buff1);
    CHECK_EQUAL("value", ee3.GetValue(NATURAL_FORMAT));
    // ValidRange (object ref)
    sprintf(buff1, "ValidRange(&Vil, &Vcc, &Vih)");
    Expr ee4(buff1);
    CHECK_EQUAL("Vcc", ee4.GetValue(NATURAL_FORMAT));
    // ValidRange (value)
    sprintf(buff1, "ValidRange(-1V, 1V, 3V)");
    Expr ee2(buff1);
    CHECK_CLOSE(1.0, ee2.GetValue(), gband);
    sprintf(buff1, "ValidRange(-1V, -3V, 3V)");
    ee2.Change(buff1);
    CHECK_CLOSE(-1.0, ee2.GetValue(), gband);
    sprintf(buff1, "ValidRange(-1V, 4V, 3V)");
    ee2.Change(buff1);
    CHECK_CLOSE(3.0, ee2.GetValue(), gband);
    sprintf(buff1, "ValidRange(%s, -3V, 3V)", NoneV.c_str());	// reference of an expression equal to TR_NO_FLOAT returns TR_NO_FLOAT
    ee2.Change(buff1);
    CHECK_CLOSE(TR_NO_FLOAT, ee2.GetValue(), gband);
    sprintf(buff1, "ValidRange(-1V, 4V, %s)", NoneV.c_str());	// reference of an expression equal to TR_NO_FLOAT returns TR_NO_FLOAT
    ee2.Change(buff1);
    CHECK_CLOSE(TR_NO_FLOAT, ee2.GetValue(), gband);
    sprintf(buff1, "ValidRange(%fV, -3V, 3V)", TR_NO_FLOAT);	// test the function's logic
    ee2.Change(buff1);
    CHECK_CLOSE(-3.0, ee2.GetValue(), gband);
    sprintf(buff1, "ValidRange(-1V, 4V, %fV)", TR_NO_FLOAT); 	// test the function's logic
    ee2.Change(buff1);
    CHECK_CLOSE(4.0, ee2.GetValue(), gband);
    // ValidRange (array)
    sprintf(buff1, "ValidRange(10, Ramp(41, -3V, 1.1V, 100mV), 20)");
    Expr ee5(buff1);
    CHECK_EQUAL("EXPR_ARRAY", FundementalTypeName(ee5.GetFundementalType()));
    // mean (array)
    sprintf(buff1, "mean(Ramp(41, -3V, 1.1V, 100mV))");
    ee_ramp.Change(buff1);
    CHECK_CLOSE(-1.0, ee_ramp.GetValue(), gband);
    // mean (single)
    sprintf(buff1, "mean(%s)", "5.0");
    ee_single.Change(buff1);
    CHECK_CLOSE(5.0, ee_single.GetValue(), gband);
    // mean (more than one)
    sprintf(buff1, "mean(1V, 3V, -1V)");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    // sum (array)
    sprintf(buff1, "sum(Ramp(41, -3V, 1.1V, 100mV))");
    ee_ramp.Change(buff1);
    CHECK_CLOSE(-41.0, ee_ramp.GetValue(), gband);
    // sum (single)
    sprintf(buff1, "sum(%s)", "5.0");
    ee_single.Change(buff1);
    CHECK_CLOSE(5.0, ee_single.GetValue(), gband);
    // sum (more than one)
    sprintf(buff1, "sum(1V, 3V, -1V)");
    ee1.Change(buff1);
    CHECK_CLOSE(3.0, ee1.GetValue(), gband);
    // range (array)
    sprintf(buff1, "range(Ramp(41, -3V, 1.1V, 100mV))");
    ee_ramp.Change(buff1);
// fprintf(stdout, "%s = %f\n", buff1, ee_ramp.GetValue());
    CHECK_CLOSE(4.0, ee_ramp.GetValue(), gband);
    // range (single)
    sprintf(buff1, "range(%s)", "5.0");
    ee_single.Change(buff1);
    CHECK_CLOSE(5.0, ee_single.GetValue(), gband);
    // range (more than one)
    sprintf(buff1, "range(1V, 3V, -1V)");
    ee1.Change(buff1);
    CHECK_CLOSE(4.0, ee1.GetValue(), gband);
}

TEST(FuncTableSelect)
{
    // All these functions were moved into the parse stage (versus evaluate)
    int ii = 0;
    char buff1[1024];
    std::string ee_true = GetGlobalNamedExpr("ConstTrue");
    CHECK(ee_true.size() > 0);
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_true, "TRUE"));
    std::string ee_false = GetGlobalNamedExpr("ConstFalse");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_false, "FALSE"));
    std::string ee_zero = GetGlobalNamedExpr("ConstZero");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_zero, "0"));
    std::string ee_one = GetGlobalNamedExpr("ConstOne");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_one, "1"));
    std::string ee_two = GetGlobalNamedExpr("ConstTwo");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_two, "2"));
    std::string ee_three = GetGlobalNamedExpr("ConstThree");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_three, "3"));
    std::string ee_four = GetGlobalNamedExpr("ConstFour");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_four, "4"));
    std::string ee_five = GetGlobalNamedExpr("ConstFive");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_five, "5"));

    // if (same_type)
    sprintf(buff1, "if(%s, 5V, 3V)", ee_true.c_str());
    Expr ee1(buff1);
    CHECK_CLOSE(5.0, ee1.GetValue(), gband);
    sprintf(buff1, "if(%s, 5V, 3V)", ee_false.c_str());
    ee1.Change(buff1);
    CHECK_CLOSE(3.0, ee1.GetValue(), gband);
    // if (array)
    sprintf(buff1, "min(if(%s, Ramp(41, -3V, 1.1V, 100mV), Ramp(41, -1V, 3.1V, 100mV)))", ee_true.c_str());	// since min on array is tested above, use it as a reference
    ee1.Change(buff1);
    CHECK_CLOSE(-3.0, ee1.GetValue(), gband);
    sprintf(buff1, "min(if(%s, Ramp(41, -3V, 1.1V, 100mV), Ramp(41, -1V, 3.1V, 100mV)))", ee_false.c_str());
    ee1.Change(buff1);
    CHECK_CLOSE(-1.0, ee1.GetValue(), gband);
    // select (same_type)
    sprintf(buff1, "select(%s, 1V, 2V)", ee_one.c_str());	// index starts at 1, not zero
    Expr ee2(buff1);
    CHECK_CLOSE(1.0, ee2.GetValue(), gband);
    sprintf(buff1, "select(%s, 1V, 2V)", ee_two.c_str());
    ee2.Change(buff1);
    CHECK_CLOSE(2.0, ee2.GetValue(), gband);
    sprintf(buff1, "select(%s, 1V, 2V, 3V, 4V)", ee_three.c_str());
    ee2.Change(buff1);
    CHECK_CLOSE(3.0, ee2.GetValue(), gband);
    sprintf(buff1, "select(%s, 1V, 2V, 3V, 4V)", ee_four.c_str());
    ee2.Change(buff1);
    CHECK_CLOSE(4.0, ee2.GetValue(), gband);
    // select (array)
    sprintf(buff1, "min(select(%s, Ramp(5, -3V, 1V, 1V), Ramp(5, -2V, 2V, 1V)))", ee_one.c_str());
    ee2.Change(buff1);
    CHECK_CLOSE(-3.0, ee2.GetValue(), gband);
    sprintf(buff1, "min(select(%s, Ramp(5, -3V, 1V, 1V), Ramp(5, -2V, 2V, 1V)))", ee_two.c_str());
    ee2.Change(buff1);
    CHECK_CLOSE(-2.0, ee2.GetValue(), gband);
    sprintf(buff1, "min(select(%s, Ramp(5, -3V, 1V, 1V), Ramp(5, -2V, 2V, 1V), Ramp(5, -1V, 3V, 1V), Ramp(5, 0V, 4V, 1V)))", ee_three.c_str());
    ee2.Change(buff1);
    CHECK_CLOSE(-1.0, ee2.GetValue(), gband);
    sprintf(buff1, "min(select(%s, Ramp(5, -3V, 1V, 1V), Ramp(5, -2V, 2V, 1V), Ramp(5, -1V, 3V, 1V), Ramp(5, 0V, 4V, 1V)))", ee_four.c_str());
    ee2.Change(buff1);
    CHECK_CLOSE(0.0, ee2.GetValue(), gband);
    // selectx (same_type)
    sprintf(buff1, "selectx(%s, 1V, 2V)", ee_zero.c_str());	// index starts at 1, not zero
    Expr ee3(buff1);
    CHECK_CLOSE(1.0, ee3.GetValue(), gband);
    sprintf(buff1, "selectx(%s, 1V, 2V)", ee_one.c_str());
    ee3.Change(buff1);
    CHECK_CLOSE(2.0, ee3.GetValue(), gband);
    sprintf(buff1, "selectx(%s, 1V, 2V, 3V, 4V)", ee_two.c_str());
    ee3.Change(buff1);
    CHECK_CLOSE(3.0, ee3.GetValue(), gband);
    sprintf(buff1, "selectx(%s, 1V, 2V, 3V, 4V)", ee_three.c_str());
    ee3.Change(buff1);
    CHECK_CLOSE(4.0, ee3.GetValue(), gband);
    sprintf(buff1, "selectx(%s, 1V, 2V, 3V, 4V)", ee_four.c_str());	// test wrap-around - not sure if this was intended as select does not have this behavior
    ee3.Change(buff1);
    CHECK_CLOSE(1.0, ee3.GetValue(), gband);
    // selectx (array)
    sprintf(buff1, "min(selectx(%s, Ramp(5, -3V, 1V, 1V), Ramp(5, -2V, 2V, 1V)))", ee_zero.c_str());
    ee3.Change(buff1);
    CHECK_CLOSE(-3.0, ee3.GetValue(), gband);
    sprintf(buff1, "min(selectx(%s, Ramp(5, -3V, 1V, 1V), Ramp(5, -2V, 2V, 1V)))", ee_one.c_str());
    ee3.Change(buff1);
    CHECK_CLOSE(-2.0, ee3.GetValue(), gband);
    sprintf(buff1, "min(selectx(%s, Ramp(5, -3V, 1V, 1V), Ramp(5, -2V, 2V, 1V), Ramp(5, -1V, 3V, 1V), Ramp(5, 0V, 4V, 1V)))", ee_two.c_str());
    ee3.Change(buff1);
    CHECK_CLOSE(-1.0, ee3.GetValue(), gband);
    sprintf(buff1, "min(selectx(%s, Ramp(5, -3V, 1V, 1V), Ramp(5, -2V, 2V, 1V), Ramp(5, -1V, 3V, 1V), Ramp(5, 0V, 4V, 1V)))", ee_three.c_str());
    ee3.Change(buff1);
    CHECK_CLOSE(0.0, ee3.GetValue(), gband);
    sprintf(buff1, "min(selectx(%s, Ramp(5, -3V, 1V, 1V), Ramp(5, -2V, 2V, 1V), Ramp(5, -1V, 3V, 1V), Ramp(5, 0V, 4V, 1V)))", ee_four.c_str());	// this also supports wrap-around
    ee3.Change(buff1);
    CHECK_CLOSE(-3.0, ee3.GetValue(), gband);
    // switch (same_type)
    sprintf(buff1, "switch(%s, 'one')", ee_true.c_str());
    Expr ee4(buff1);
    CHECK_EQUAL("one", ee4.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switch(%s, 'one')", ee_false.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("", ee4.GetValue(NATURAL_FORMAT));
    // switch (same_type 2)
    sprintf(buff1, "switch(%s, 'one', %s, 'two')", ee_true.c_str(), ee_false.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("one", ee4.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switch(%s, 'one', %s, 'two')", ee_false.c_str(), ee_true.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("two", ee4.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switch(%s, 'one', %s, 'two')", ee_false.c_str(), ee_false.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("", ee4.GetValue(NATURAL_FORMAT));
    // switch (same_type 3)
    sprintf(buff1, "switch(%s, 'one', %s, 'two', %s, 'three')", ee_true.c_str(), ee_false.c_str(), ee_false.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("one", ee4.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switch(%s, 'one', %s, 'two', %s, 'three')", ee_false.c_str(), ee_true.c_str(), ee_false.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("two", ee4.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switch(%s, 'one', %s, 'two', %s, 'three')", ee_false.c_str(), ee_false.c_str(), ee_true.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("three", ee4.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switch(%s, 'one', %s, 'two', %s, 'three')", ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("", ee4.GetValue(NATURAL_FORMAT));
    // switch (same_type variable)
    sprintf(buff1, "switch(%s, 'one', %s, 'two', %s, 'three', %s, 'four')", ee_true.c_str(), ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("one", ee4.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switch(%s, 'one', %s, 'two', %s, 'three', %s, 'four')", ee_false.c_str(), ee_true.c_str(), ee_false.c_str(), ee_false.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("two", ee4.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switch(%s, 'one', %s, 'two', %s, 'three', %s, 'four')", ee_false.c_str(), ee_false.c_str(), ee_true.c_str(), ee_false.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("three", ee4.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switch(%s, 'one', %s, 'two', %s, 'three', %s, 'four')", ee_false.c_str(), ee_false.c_str(), ee_false.c_str(), ee_true.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("four", ee4.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switch(%s, 'one', %s, 'two', %s, 'three', %s, 'four')", ee_false.c_str(), ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee4.Change(buff1);
    CHECK_EQUAL("", ee4.GetValue(NATURAL_FORMAT));
    // switch (array)
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V)))", ee_true.c_str());
    Expr ee5(buff1);
    CHECK_CLOSE(-3.0, ee5.GetValue(), gband);
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V)))", ee_false.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(BAD_FLOAT_NUMBER, ee5.GetValue(), gband);
    // switch (array 2)
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V)))", ee_true.c_str(), ee_false.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(-3.0, ee5.GetValue(), gband);
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V)))", ee_false.c_str(), ee_true.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(-2.0, ee5.GetValue(), gband);
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V)))", ee_false.c_str(), ee_false.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(BAD_FLOAT_NUMBER, ee5.GetValue(), gband);
    // switch (array 3)
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V)))", ee_true.c_str(), ee_false.c_str(), ee_false.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(-3.0, ee5.GetValue(), gband);
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V)))", ee_false.c_str(), ee_true.c_str(), ee_false.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(-2.0, ee5.GetValue(), gband);
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V)))", ee_false.c_str(), ee_false.c_str(), ee_true.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(-1.0, ee5.GetValue(), gband);
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V)))", ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(BAD_FLOAT_NUMBER, ee5.GetValue(), gband);
    // switch (array variable)
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V)))", ee_true.c_str(), ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(-3.0, ee5.GetValue(), gband);
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V)))", ee_false.c_str(), ee_true.c_str(), ee_false.c_str(), ee_false.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(-2.0, ee5.GetValue(), gband);
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V)))", ee_false.c_str(), ee_false.c_str(), ee_true.c_str(), ee_false.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(-1.0, ee5.GetValue(), gband);
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V)))", ee_false.c_str(), ee_false.c_str(), ee_false.c_str(), ee_true.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(0.0, ee5.GetValue(), gband);
    sprintf(buff1, "min(switch(%s, Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V)))", ee_false.c_str(), ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee5.Change(buff1);
    CHECK_CLOSE(BAD_FLOAT_NUMBER, ee5.GetValue(), gband);
    // switchx (same_type)
    sprintf(buff1, "switchx('one', %s, 'two')", ee_false.c_str());
    Expr ee6(buff1);
    CHECK_EQUAL("one", ee6.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switchx('one', %s, 'two')", ee_true.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("two", ee6.GetValue(NATURAL_FORMAT));
    // switchx (same_type 3)
    sprintf(buff1, "switchx('one', %s, 'two', %s, 'three')", ee_false.c_str(), ee_false.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("one", ee6.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switchx('one', %s, 'two', %s, 'three')", ee_true.c_str(), ee_false.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("two", ee6.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switchx('one', %s, 'two', %s, 'three')", ee_false.c_str(), ee_true.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("three", ee6.GetValue(NATURAL_FORMAT));
    // switchx (same_type 4)
    sprintf(buff1, "switchx('one', %s, 'two', %s, 'three', %s, 'four')", ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("one", ee6.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switchx('one', %s, 'two', %s, 'three', %s, 'four')", ee_true.c_str(), ee_false.c_str(), ee_false.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("two", ee6.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switchx('one', %s, 'two', %s, 'three', %s, 'four')", ee_false.c_str(), ee_true.c_str(), ee_false.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("three", ee6.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switchx('one', %s, 'two', %s, 'three', %s, 'four')", ee_false.c_str(), ee_false.c_str(), ee_true.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("four", ee6.GetValue(NATURAL_FORMAT));
    // switchx (same_type variable)
    sprintf(buff1, "switchx('one', %s, 'two', %s, 'three', %s, 'four', %s, 'five')", ee_false.c_str(), ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("one", ee6.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switchx('one', %s, 'two', %s, 'three', %s, 'four', %s, 'five')", ee_true.c_str(), ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("two", ee6.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switchx('one', %s, 'two', %s, 'three', %s, 'four', %s, 'five')", ee_false.c_str(), ee_true.c_str(), ee_false.c_str(), ee_false.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("three", ee6.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switchx('one', %s, 'two', %s, 'three', %s, 'four', %s, 'five')", ee_false.c_str(), ee_false.c_str(), ee_true.c_str(), ee_false.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("four", ee6.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "switchx('one', %s, 'two', %s, 'three', %s, 'four', %s, 'five')", ee_false.c_str(), ee_false.c_str(), ee_false.c_str(), ee_true.c_str());
    ee6.Change(buff1);
    CHECK_EQUAL("five", ee6.GetValue(NATURAL_FORMAT));
    // switchx (array)
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V)))", ee_false.c_str());
    Expr ee7(buff1);
    CHECK_CLOSE(-3.0, ee7.GetValue(), gband);
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V)))", ee_true.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(-2.0, ee7.GetValue(), gband);
    // switchx (array 3)
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V)))", ee_false.c_str(), ee_false.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(-3.0, ee7.GetValue(), gband);
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V)))", ee_true.c_str(), ee_false.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(-2.0, ee7.GetValue(), gband);
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V)))", ee_false.c_str(), ee_true.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(-1.0, ee7.GetValue(), gband);
    // switchx (array 4)
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V)))", ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(-3.0, ee7.GetValue(), gband);
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V)))", ee_true.c_str(), ee_false.c_str(), ee_false.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(-2.0, ee7.GetValue(), gband);
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V)))", ee_false.c_str(), ee_true.c_str(), ee_false.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(-1.0, ee7.GetValue(), gband);
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V)))", ee_false.c_str(), ee_false.c_str(), ee_true.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(0.0, ee7.GetValue(), gband);
    // switchx (array variable)
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V), %s, Ramp(5, 1V, 5V, 1V)))", ee_false.c_str(), ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(-3.0, ee7.GetValue(), gband);
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V), %s, Ramp(5, 1V, 5V, 1V)))", ee_true.c_str(), ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(-2.0, ee7.GetValue(), gband);
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V), %s, Ramp(5, 1V, 5V, 1V)))", ee_false.c_str(), ee_true.c_str(), ee_false.c_str(), ee_false.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(-1.0, ee7.GetValue(), gband);
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V), %s, Ramp(5, 1V, 5V, 1V)))", ee_false.c_str(), ee_false.c_str(), ee_true.c_str(), ee_false.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(0.0, ee7.GetValue(), gband);
    sprintf(buff1, "min(switchx(Ramp(5, -3V, 1V, 1V), %s, Ramp(5, -2V, 2V, 1V), %s, Ramp(5, -1V, 3V, 1V), %s, Ramp(5, 0V, 4V, 1V), %s, Ramp(5, 1V, 5V, 1V)))", ee_false.c_str(), ee_false.c_str(), ee_false.c_str(), ee_true.c_str());
    ee7.Change(buff1);
    CHECK_CLOSE(1.0, ee7.GetValue(), gband);
    // old_if
    sprintf(buff1, "old_if(%s, 5V, 3V)", ee_true.c_str());
    Expr ee8(buff1);
    CHECK_CLOSE(5.0, ee8.GetValue(), gband);
    sprintf(buff1, "old_if(%s, 5V, 3V)", ee_false.c_str());
    ee8.Change(buff1);
    CHECK_CLOSE(3.0, ee8.GetValue(), gband);
    // old_select
    sprintf(buff1, "old_select(%s, 1V, 2V)", ee_one.c_str());	// index starts at 1, not zero
    ee8.Change(buff1);
    CHECK_CLOSE(1.0, ee8.GetValue(), gband);
    sprintf(buff1, "old_select(%s, 1V, 2V)", ee_two.c_str());
    ee8.Change(buff1);
    CHECK_CLOSE(2.0, ee8.GetValue(), gband);
    sprintf(buff1, "old_select(%s, 1V, 2V, 3V, 4V)", ee_three.c_str());
    ee8.Change(buff1);
    CHECK_CLOSE(3.0, ee8.GetValue(), gband);
    sprintf(buff1, "old_select(%s, 1V, 2V, 3V, 4V)", ee_four.c_str());
    ee8.Change(buff1);
    CHECK_CLOSE(4.0, ee8.GetValue(), gband);
    // old_selectx
    sprintf(buff1, "old_selectx(%s, 1V, 2V)", ee_zero.c_str());	// index starts at 1, not zero
    ee8.Change(buff1);
    CHECK_CLOSE(1.0, ee8.GetValue(), gband);
    sprintf(buff1, "old_selectx(%s, 1V, 2V)", ee_one.c_str());
    ee8.Change(buff1);
    CHECK_CLOSE(2.0, ee8.GetValue(), gband);
    sprintf(buff1, "old_selectx(%s, 1V, 2V, 3V, 4V)", ee_two.c_str());
    ee8.Change(buff1);
    CHECK_CLOSE(3.0, ee8.GetValue(), gband);
    sprintf(buff1, "old_selectx(%s, 1V, 2V, 3V, 4V)", ee_three.c_str());
    ee8.Change(buff1);
    CHECK_CLOSE(4.0, ee8.GetValue(), gband);
    sprintf(buff1, "old_selectx(%s, 1V, 2V, 3V, 4V)", ee_four.c_str());	// test wrap-around - not sure if this was intended as select does not have this behavior
    ee8.Change(buff1);
    CHECK_CLOSE(1.0, ee8.GetValue(), gband);
    // old_switch
    sprintf(buff1, "old_switch(%s, 'one', %s, 'two', %s, 'three')", ee_true.c_str(), ee_false.c_str(), ee_false.c_str());
    ee8.Change(buff1);
    CHECK_EQUAL("one", ee8.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "old_switch(%s, 'one', %s, 'two', %s, 'three')", ee_false.c_str(), ee_true.c_str(), ee_false.c_str());
    ee8.Change(buff1);
    CHECK_EQUAL("two", ee8.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "old_switch(%s, 'one', %s, 'two', %s, 'three')", ee_false.c_str(), ee_false.c_str(), ee_true.c_str());
    ee8.Change(buff1);
    CHECK_EQUAL("three", ee8.GetValue(NATURAL_FORMAT));
#if CRASHES_IN_DEBUG_BUILDS
    sprintf(buff1, "old_switch(%s, 'one', %s, 'two', %s, 'three')", ee_false.c_str(), ee_false.c_str(), ee_false.c_str());
    ee8.Change(buff1);
    CHECK_EQUAL("", ee8.GetValue(NATURAL_FORMAT));
#endif
}

TEST(FuncTableMisc1)
{
    int ii = 0;
    char buff1[1024];
    // pi
    sprintf(buff1, "pi()");
    Expr ee1(buff1);
#if func_table_cxx_FIX_IN_LINUX_NEXT
    CHECK_CLOSE(M_PI, ee1.GetValue(), 1e-19);	// The implementation in func_table.cxx was way off, diff is 4.102070e-10. Decision was to fix it.
#endif
    // true
    sprintf(buff1, "true");
    ee1.Change(buff1);
    CHECK_CLOSE(true, ee1.GetValue(), gband);
    // false
    sprintf(buff1, "false");
    ee1.Change(buff1);
    CHECK_CLOSE(false, ee1.GetValue(), gband);
    // clip
    sprintf(buff1, "clip(-3V, -1V, 1V)");
    ee1.Change(buff1);
    CHECK_CLOSE(-1.0, ee1.GetValue(), gband);
    sprintf(buff1, "clip(-3V, -4V, 1V)");
    ee1.Change(buff1);
    CHECK_CLOSE(-3.0, ee1.GetValue(), gband);
    sprintf(buff1, "clip(-3V, 2V, 1V)");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    // round (with resolution)
    sprintf(buff1, "round(-2.8V, 500mV)");
    ee1.Change(buff1);
    CHECK_CLOSE(-3.0, ee1.GetValue(), gband);
    sprintf(buff1, "round(-2.7V, 500mV)");
    ee1.Change(buff1);
    CHECK_CLOSE(-2.5, ee1.GetValue(), gband);
    // round
    sprintf(buff1, "round(-2.6V)");
    ee1.Change(buff1);
    CHECK_CLOSE(-3.0, ee1.GetValue(), gband);
    sprintf(buff1, "round(-2.4V)");
    ee1.Change(buff1);
    CHECK_CLOSE(-2.0, ee1.GetValue(), gband);
    // value
    sprintf(buff1, "value(-2.6V)");
    ee1.Change(buff1);
    CHECK_CLOSE(-2.6, ee1.GetValue(), gband);
    sprintf(buff1, "value(true)");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    sprintf(buff1, "value(false)");
    ee1.Change(buff1);
    CHECK_CLOSE(0.0, ee1.GetValue(), gband);
    // int (array)
    sprintf(buff1, "min(int(Ramp(5, -2.3V, -0.3V, 500mV)))");
    Expr ee2(buff1);
    CHECK_CLOSE(-2.0, ee2.GetValue(), gband);
    sprintf(buff1, "max(int(Ramp(5, -2.3V, -0.3V, 500mV)))");
    ee2.Change(buff1);
    CHECK_CLOSE(0.0, ee2.GetValue(), gband);
    // int (untyped)
    sprintf(buff1, "int(-2.6V)");
    ee1.Change(buff1);
    CHECK_CLOSE(-2.0, ee1.GetValue(), gband);
    sprintf(buff1, "int(2.6V)");
    ee1.Change(buff1);
    CHECK_CLOSE(2.0, ee1.GetValue(), gband);
    sprintf(buff1, "int(true)");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    sprintf(buff1, "int(false)");
    ee1.Change(buff1);
    CHECK_CLOSE(0.0, ee1.GetValue(), gband);
    // unsigned (array)
    sprintf(buff1, "min(unsigned(Ramp(5, 2.3V, 4.8V, 500mV)))");
    ee2.Change(buff1);
    CHECK_CLOSE(2.0, ee2.GetValue(), gband);
    sprintf(buff1, "max(unsigned(Ramp(5, 2.3V, 4.8V, 500mV)))");
    ee2.Change(buff1);
    CHECK_CLOSE(4.0, ee2.GetValue(), gband);
    // unsigned (untyped)
    sprintf(buff1, "unsigned(2.6V)");
    ee1.Change(buff1);
    CHECK_CLOSE(2.0, ee1.GetValue(), gband);
    sprintf(buff1, "unsigned(4.9V)");
    ee1.Change(buff1);
    CHECK_CLOSE(4.0, ee1.GetValue(), gband);
    sprintf(buff1, "unsigned(true)");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    sprintf(buff1, "unsigned(false)");
    ee1.Change(buff1);
    CHECK_CLOSE(0.0, ee1.GetValue(), gband);
    // bool
    sprintf(buff1, "bool(1.4V)");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    sprintf(buff1, "bool(0V)");
    ee1.Change(buff1);
    CHECK_CLOSE(0.0, ee1.GetValue(), gband);
    // cast (int)
    sprintf(buff1, "cast(1.4V, int(0.0))");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    sprintf(buff1, "cast(-2.4V, int(0.0))");
    ee1.Change(buff1);
    CHECK_CLOSE(-2.0, ee1.GetValue(), gband);
    // cast (bool)
    sprintf(buff1, "cast(1.4V, true)");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    sprintf(buff1, "cast(0.0V, true)");
    ee1.Change(buff1);
    CHECK_CLOSE(0.0, ee1.GetValue(), gband);
    // cast (sametype)
    sprintf(buff1, "cast(int(3), 1V)");
    ee1.Change(buff1);
    CHECK_CLOSE(3.0, ee1.GetValue(), gband);
    CHECK_EQUAL("V", ee1.GetType());
    sprintf(buff1, "cast(1V, int(0))");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    CHECK_EQUAL("INTEGER", ee1.GetType());
    // loop
    sprintf(buff1, "loop(3)");
    Expr ee3(buff1);
    CHECK_EQUAL(1.0, ee3.GetValue());
    CHECK_EQUAL(1.0, ee3.GetValue());
    CHECK_EQUAL(0.0, ee3.GetValue());
    CHECK_EQUAL(1.0, ee3.GetValue());
    sprintf(buff1, "loop(10)");
    ee3.Change(buff1);
    for (ii = 0; ii < 9; ii++)
        CHECK_EQUAL(1.0, ee3.GetValue());
    CHECK_EQUAL(0.0, ee3.GetValue());
    for (ii = 0; ii < 9; ii++)
        CHECK_EQUAL(1.0, ee3.GetValue());
    CHECK_EQUAL(0.0, ee3.GetValue());
    // valid
    std::string NoneV = GetGlobalNamedExpr("NoneV", "V");
    sprintf(buff1, "valid(2.3333V)");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    sprintf(buff1, "valid(%s)", NoneV.c_str());
    ee1.Change(buff1);
    CHECK_CLOSE(0.0, ee1.GetValue(), gband);
    // test_value
    sprintf(buff1, "test_value(2.3333V, 2V, 3V)");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    sprintf(buff1, "test_value(1.3333V, 2V, 3V)");
    ee1.Change(buff1);
    CHECK_CLOSE(0.0, ee1.GetValue(), gband);
    sprintf(buff1, "test_value(3.3333V, 2V, 3V)");
    ee1.Change(buff1);
    CHECK_CLOSE(0.0, ee1.GetValue(), gband);
    // ptoi
    sprintf(buff1, "ptoi(IN2)");
    ee1.Change(buff1);
    CHECK_CLOSE(2.0, ee1.GetValue(), gband);
    sprintf(buff1, "ptoi(OUT2)");
    ee1.Change(buff1);
    CHECK_CLOSE(3.0, ee1.GetValue(), gband);
    // etoi
// At this point, I don't believe ENUM in the parameters for func_table works. There are only two
// methods that use this. I will return here if the other works (which it didn't).
//    sprintf(buff1, "TM_RESULT:TM_PASS");
//    ee1.Change(buff1);
//    sprintf(buff1, "etoi(TM_RESULT:TM_PASS)");
//    ee1.Change(buff1);
//    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    // scalar
    sprintf(buff1, "scalar(IN2)");
    ee1.Change(buff1);
    CHECK_CLOSE(2.0, ee1.GetValue(), gband);
    sprintf(buff1, "scalar(TM_RESULT:TM_PASS)");
    ee1.Change(buff1);
    CHECK_CLOSE(0.0, ee1.GetValue(), gband);
}

TEST(FuncTableCounters)
{
    int ii = 0;
    char buff1[1024];
    int max_counter = EV_CURTP -> GetMaxCounterIndex() - 1;
    // SetCounter - initialize the counter to specified value, check return
    sprintf(buff1, "SetCounter(0, 0)");
    Expr ee1(buff1);
    CHECK_CLOSE(0, ee1.GetValue(), gband);
    sprintf(buff1, "SetCounter(%d, 20)", max_counter);
    Expr ee2(buff1);
    CHECK_CLOSE(20.0, ee2.GetValue(), gband);
    // GetCounter - just return the counter value on GetValue, no update
    sprintf(buff1, "GetCounter(0)");
    Expr ee3(buff1);
    CHECK_CLOSE(0, ee3.GetValue(), gband);
    sprintf(buff1, "GetCounter(%d)", max_counter);
    Expr ee4(buff1);
    CHECK_CLOSE(20, ee4.GetValue(), gband);
    // IncCounter - increments on GetValue
    sprintf(buff1, "IncCounter(0)");
    ee1.Change(buff1);
    // DecCounter - decrements on GetValue
    sprintf(buff1, "DecCounter(%d)", max_counter);
    ee2.Change(buff1);
    for (ii = 0; ii < 20; ii++) {
       CHECK_CLOSE(ii + 1, ee1.GetValue(), gband);   // Inc(0)
       CHECK_CLOSE(ii + 1, ee3.GetValue(), gband);   // Get(0)
       CHECK_CLOSE(19 - ii, ee2.GetValue(), gband);  // Dec(max_counter)
       CHECK_CLOSE(19 - ii, ee4.GetValue(), gband);  // Get(max_counter)
    }
    // ResetCounter - always resets to zero
    sprintf(buff1, "ResetCounter(%d)", 0);
    ee1.Change(buff1);
    CHECK_CLOSE(0.0, ee1.GetValue(), gband);
    sprintf(buff1, "ResetCounter(%d)", max_counter);
    ee2.Change(buff1);
    CHECK_CLOSE(0.0, ee2.GetValue(), gband);
    // skip - return the first expression in the variable array, execute the others
    // This was moved here so counters could be used to verify the execution
    sprintf(buff1, "skip(1V, IncCounter(0), IncCounter(%d))", max_counter);
    Expr ee5(buff1);
    for (ii = 0; ii < 10; ii++) {
       CHECK_CLOSE(1.0, ee5.GetValue(), gband);     // execute skip, return 1V
       CHECK_CLOSE(ii + 1, ee3.GetValue(), gband);  // Get(0)
       CHECK_CLOSE(ii + 1, ee4.GetValue(), gband);  // Get(max_counter)
    }
}

TEST(FuncTableTimers)
{
    int ii = 0;
    char buff1[1024];
    int max_timer = EV_CURTP -> GetMaxTimerIndex() - 1;
    // GetTime
    sprintf(buff1, "GetTime()");
    Expr ee1(buff1);
    // ResetTimer
    sprintf(buff1, "ResetTimer(%d)", 0);
    Expr ee2(buff1);
    sprintf(buff1, "ResetTimer(%d)", max_timer);
    Expr ee3(buff1);
    // ReadTimer
    sprintf(buff1, "ReadTimer(%d)", 0);
    Expr ee4(buff1);
    sprintf(buff1, "ReadTimer(%d)", max_timer);
    Expr ee5(buff1);
    // execute the timers
    double tval1 = ee1.GetValue();
    double tval2 = ee1.GetValue();
    double tval3 = ev_GetTime();
    double tval4 = ee2.GetValue();
    double tval5 = ee3.GetValue();
    usleep(100000);
    double timer1 = ee4.GetValue();
    usleep(100000);
    double timer2 = ee5.GetValue();
    // test the results
    const double unit_test_slack = 1.5;	// Because multiple builds can run at the same time, this needs to be pretty loose to not intermittently fail
    double tdiff1 = tval2 - tval1;	// delta between first two GetTime expressions
    CHECK_CLOSE(unit_test_slack, tdiff1, unit_test_slack);
    double tdiff2 = tval3 - tval2;	// delta between second GetTime expression to internal ev_GetTime (used by expression)
    CHECK_CLOSE(unit_test_slack, tdiff2, unit_test_slack);
    double tdiff3 = tval4 - tval3;	// delta between ev_GetTime value and start of timer1
    CHECK_CLOSE(unit_test_slack, tdiff3, unit_test_slack);
    double tdiff4 = tval5 - tval4;	// delta between start of timer1 and timer2
    CHECK_CLOSE(unit_test_slack, tdiff4, unit_test_slack);
    CHECK_CLOSE(0.1 + unit_test_slack, timer1, unit_test_slack);	// should be atleast the sleep time
    CHECK_CLOSE(0.2 + unit_test_slack, timer2, unit_test_slack);	// should be atleast the sleep time
    // TimerToDate
    sprintf(buff1, "TimerToDate(%fs)", tval1);
    Expr ee6(buff1);
    std::string ref_time(ev_GetTime(tval1));
    CHECK_EQUAL(ref_time, ee6.GetValue(NATURAL_FORMAT));
}

TEST(FuncTablePattern)
{
    int ii = 0;
    char buff1[1024];
    std::string ee_laba1 = GetGlobalNamedExpr("LabA1");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_laba1, "DigPatLargeP.Start"));
    std::string ee_laba2 = GetGlobalNamedExpr("LabA2");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_laba2, "DigPatLargeP.Lab1"));
    std::string ee_laba3 = GetGlobalNamedExpr("LabA3");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_laba3, "DigPatLargeP.Lab2"));
    // SuperPatName
    sprintf(buff1, "SuperPatName(%s)", ee_laba1.c_str());
    Expr ee1(buff1);
    CHECK_EQUAL("", ee1.GetValue(NATURAL_FORMAT));	// I do not believe this has worked since start of U5
    // PatName
    sprintf(buff1, "PatName(%s)", ee_laba1.c_str());
    ee1.Change(buff1);
    CHECK_EQUAL("", ee1.GetValue(NATURAL_FORMAT));	// I do not believe this has worked since start of U5
    // LabelName
    sprintf(buff1, "LabelName(%s)", ee_laba1.c_str());
    ee1.Change(buff1);
    CHECK_EQUAL("Start", ee1.GetValue(NATURAL_FORMAT));
    // PatObjName
    sprintf(buff1, "PatObjName(%s)", ee_laba1.c_str());
    ee1.Change(buff1);
    CHECK_EQUAL("DigPatLargeP", ee1.GetValue(NATURAL_FORMAT));
    // Cycles
    sprintf(buff1, "Cycles(%s)", ee_laba3.c_str());
    Expr ee2(buff1);
    CHECK_CLOSE(36.0, ee2.GetValue(), gband);
    // Cycles
    sprintf(buff1, "Cycles(%s, %s)", ee_laba3.c_str(), ee_laba2.c_str());
    ee2.Change(buff1);
    CHECK_CLOSE(24.0, ee2.GetValue(), gband);
    // RptCount
    sprintf(buff1, "RptCount(%s)", ee_laba3.c_str());
    ee2.Change(buff1);
    CHECK_CLOSE(20.0, ee2.GetValue(), gband);
    // Vector
    sprintf(buff1, "Vector(%s)", ee_laba3.c_str());
    ee2.Change(buff1);
    CHECK_CLOSE(6.0, ee2.GetValue(), gband);
    // LabelOffset
    sprintf(buff1, "LabelOffset(%s)", ee_laba2.c_str());
    ee2.Change(buff1);
    CHECK_CLOSE(0.0, ee2.GetValue(), gband);	// Not sure this works as I can't make a label in an expression with an offsetyy
    // Pid
    sprintf(buff1, "Pid(%s)", ee_laba2.c_str());
    ee2.Change(buff1);
    CHECK_CLOSE(0.0, ee2.GetValue(), gband);
}

TEST(FuncTableBitwise)
{
    // This test found Expr bugs in casting (using int instead of unsigned). The decision was to fix the
    // Expr code and leave this as is.
    std::string ee_bitF = GetGlobalNamedExpr("BitWordF");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_bitF, "0xFFFFFFFF"));
    std::string ee_bit5 = GetGlobalNamedExpr("BitWord5");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_bit5, "0x55555555"));
    std::string ee_bitA = GetGlobalNamedExpr("BitWordA");
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_bitA, "0xAAAAAAAA"));
    int ii = 0;
    char buff1[1024];
    // Check global vars
    sprintf(buff1, "%s", ee_bitF.c_str());
    Expr ee1(buff1);
    CHECK_CLOSE(0xFFFFFFFF, ee1.GetValue(), gband);
    sprintf(buff1, "%s", ee_bit5.c_str());
    ee1.Change(buff1);
    CHECK_CLOSE(0x55555555, ee1.GetValue(), gband);
    sprintf(buff1, "%s", ee_bitA.c_str());
    ee1.Change(buff1);
    CHECK_CLOSE(0xAAAAAAAA, ee1.GetValue(), gband);
    // Bit
    for (int ii = 0; ii < 32; ii++) {
        sprintf(buff1, "Bit(%d)", ii);
        Expr ee1(buff1);
        CHECK_CLOSE(unsigned(1 << ii), ee1.GetValue(), gband);
    }
    // BitAnd
#if func_table_cxx_FIX_IN_LINUX_NEXT
    sprintf(buff1, "BitAnd(%s, %s)", ee_bitF.c_str(), ee_bitA.c_str());
    ee1.Change(buff1);
    CHECK_CLOSE(0xAAAAAAAA, ee1.GetValue(), gband);
    sprintf(buff1, "BitAnd(%s, %s)", ee_bitF.c_str(), ee_bit5.c_str());
    ee1.Change(buff1);
    CHECK_CLOSE(0x55555555, ee1.GetValue(), gband);
    // BitOr
    sprintf(buff1, "BitOr(%s, %s)", ee_bit5.c_str(), ee_bitA.c_str());
    ee1.Change(buff1);
    CHECK_CLOSE(0xFFFFFFFF, ee1.GetValue(), gband);
    // BitXor
    sprintf(buff1, "BitXor(%s, %s)", ee_bit5.c_str(), ee_bitA.c_str());
    ee1.Change(buff1);
    CHECK_CLOSE(0xFFFFFFFF, ee1.GetValue(), gband);
    sprintf(buff1, "BitXor(%s, %s)", ee_bitF.c_str(), ee_bitA.c_str());
    ee1.Change(buff1);
    CHECK_CLOSE(0x55555555, ee1.GetValue(), gband);
#endif
    // BitComplement
    sprintf(buff1, "BitComplement(%s)", ee_bit5.c_str());
    ee1.Change(buff1);
    CHECK_CLOSE(0xAAAAAAAA, ee1.GetValue(), gband);
    sprintf(buff1, "BitComplement(%s)", ee_bitF.c_str());
    ee1.Change(buff1);
#if func_table_cxx_FIX_IN_LINUX_NEXT
    CHECK_CLOSE(0x0, ee1.GetValue(), gband);
#endif
}

TEST(FuncTableTestId)
{
    int ii = 0;
    char buff1[1024];
    // TestIdInt
    sprintf(buff1, "TestIdInt()");
    Expr ee1(buff1);
    // TestIdString
    sprintf(buff1, "TestIdString()");
    Expr ee2(buff1);
    // MajorIdInt
    sprintf(buff1, "MajorIdInt()");
    Expr ee3(buff1);
    // MajorIdString
    sprintf(buff1, "MajorIdString()");
    Expr ee4(buff1);
    // MinorIdInt
    sprintf(buff1, "MinorIdInt()");
    Expr ee5(buff1);
    // MinorIdString
    sprintf(buff1, "MinorIdString()");
    Expr ee6(buff1);
    // MajorIdType
    sprintf(buff1, "MajorIdType()");
    Expr ee7(buff1);
    // MinorIdType
    sprintf(buff1, "MinorIdType()");
    Expr ee8(buff1);
    // test both int type
    EV_CURTP -> SetMajorId(1000);
    EV_CURTP -> SetMinorId(100);
    CHECK_CLOSE(false, ee7.GetValue(), gband);
    CHECK_CLOSE(false, ee8.GetValue(), gband);
    CHECK_CLOSE(1100.0, ee1.GetValue(), gband);
    CHECK_EQUAL("1000:100", ee2.GetValue(NATURAL_FORMAT));
    CHECK_CLOSE(1000.0, ee3.GetValue(), gband);
    CHECK_EQUAL("1000", ee4.GetValue(NATURAL_FORMAT));
    CHECK_CLOSE(100.0, ee5.GetValue(), gband);
    CHECK_EQUAL("100", ee6.GetValue(NATURAL_FORMAT));
    EV_CURTP -> SetMinorId(50);
    CHECK_CLOSE(1050.0, ee1.GetValue(), gband);
    EV_CURTP -> SetMajorId(2000);	// Always zeros minor id
    CHECK_CLOSE(2000.0, ee1.GetValue(), gband);
    // test both string type
    EV_CURTP -> SetMajorId("11");
    EV_CURTP -> SetMinorId("010");
    CHECK_CLOSE(true, ee7.GetValue(), gband);
#if func_table_cxx_FIX_IN_LINUX_NEXT
    CHECK_CLOSE(true, ee8.GetValue(), gband);
#endif
    CHECK_CLOSE(0.0, ee1.GetValue(), gband);	// When type is not Int it returns zero
    CHECK_EQUAL("11:010", ee2.GetValue(NATURAL_FORMAT));
    CHECK_CLOSE(0.0, ee3.GetValue(), gband);	// When type is not Int it returns zero
    CHECK_EQUAL("11", ee4.GetValue(NATURAL_FORMAT));
    CHECK_CLOSE(0.0, ee5.GetValue(), gband);	// When type is not Int it returns zero
    CHECK_EQUAL("010", ee6.GetValue(NATURAL_FORMAT));
    EV_CURTP -> SetMinorId("111");
    CHECK_CLOSE(true, ee7.GetValue(), gband);
#if func_table_cxx_FIX_IN_LINUX_NEXT
    CHECK_CLOSE(true, ee8.GetValue(), gband);
#endif
    CHECK_EQUAL("11:111", ee2.GetValue(NATURAL_FORMAT));
    EV_CURTP -> SetMajorId("01");		// Always zeros minor id and sets it type to Int
    CHECK_CLOSE(true, ee7.GetValue(), gband);
    CHECK_CLOSE(false, ee8.GetValue(), gband);
    CHECK_EQUAL("01:0", ee2.GetValue(NATURAL_FORMAT));
    CHECK_CLOSE(0.0, ee5.GetValue(), gband);
    // test major string, minor int
    EV_CURTP -> SetMajorId("abc");
    EV_CURTP -> SetMinorId(35);
    CHECK_CLOSE(true, ee7.GetValue(), gband);
    CHECK_CLOSE(false, ee8.GetValue(), gband);
    CHECK_CLOSE(0.0, ee1.GetValue(), gband);	// When type is not Int it returns zero
    CHECK_EQUAL("abc:35", ee2.GetValue(NATURAL_FORMAT));
    CHECK_CLOSE(0.0, ee3.GetValue(), gband);	// When type is not Int it returns zero
    CHECK_EQUAL("abc", ee4.GetValue(NATURAL_FORMAT));
    CHECK_CLOSE(35.0, ee5.GetValue(), gband);
    CHECK_EQUAL("35", ee6.GetValue(NATURAL_FORMAT));
    EV_CURTP -> SetMinorId(40);
    CHECK_CLOSE(true, ee7.GetValue(), gband);
    CHECK_CLOSE(false, ee8.GetValue(), gband);
    CHECK_EQUAL("abc:40", ee2.GetValue(NATURAL_FORMAT));
    CHECK_EQUAL("40", ee6.GetValue(NATURAL_FORMAT));
}


TEST(FuncTableTestProg)
{
    int ii = 0;
    char buff1[1024];
    // SerialNumber
    EV_CURTP -> SetCurSerial(23);
    sprintf(buff1, "SerialNumber()");
    Expr ee1(buff1);
    CHECK_CLOSE(23.0, ee1.GetValue(), gband);
    EV_CURTP -> SetCurSerial(59);
    sprintf(buff1, "SerialNumber()");
    ee1.Change(buff1);
    CHECK_CLOSE(59.0, ee1.GetValue(), gband);
    // GetTesterName
    sprintf(buff1, "GetTesterName()");
    Expr ee2(buff1);
    CHECK_EQUAL(EV_CURTP -> GetTesterType(), ee2.GetValue(NATURAL_FORMAT));	// This looks wrong in GetTesterType()
    // BuildId
    sprintf(buff1, "BuildId()");
    ee2.Change(buff1);
    CHECK_EQUAL(ev_GetBuildId(), ee2.GetValue(NATURAL_FORMAT));			// This looks wrong in ev_GetBuildId()
    // LibraryRevision
    sprintf(buff1, "LibraryRevision()");
    ee2.Change(buff1);
    extern const char* ev_GetLibraryRevision();
    CHECK_EQUAL(ev_GetLibraryRevision(), ee2.GetValue(NATURAL_FORMAT));		// This looks wrong in ev_GetLibraryRevision()
    // TargetRoot
    sprintf(buff1, "TargetRoot()");
    ee2.Change(buff1);
    const char *envision = getenv("ENVISION");
    if (envision != nullptr) 	// not guarenteed to be set
        CHECK_EQUAL(ev_GetTargetRoot(), ee2.GetValue(NATURAL_FORMAT));		// This looks wrong in ev_GetTargetRoot()
}

TEST(FuncTablePins)
{
    int ii = 0;
    char buff1[1024];
    // NumPins
    sprintf(buff1, "NumPins(AllIns)");
    Expr ee1(buff1);
    CHECK_CLOSE(6.0, ee1.GetValue(), gband);
    sprintf(buff1, "NumPins(AllDigital)");
    ee1.Change(buff1);
    CHECK_CLOSE(12.0, ee1.GetValue(), gband);
    // PinSelect
    sprintf(buff1, "PinSelect(AllIns, 2)");
    Expr ee2(buff1);
    CHECK_EQUAL("IN3", ee2.GetValue(NATURAL_FORMAT));
    sprintf(buff1, "PinSelect(AllIns, 4)");
    ee2.Change(buff1);
    CHECK_EQUAL("IN5", ee2.GetValue(NATURAL_FORMAT));
    // ConnectTo
       // This functionality was basically hidden by the U5 update to Adapterboard
    // PinOfChannel
    sprintf(buff1, "NumPins(PinOfChannel(%d, %d))", 1024, 2047);		// PinOfChannel used by diags on X-Series, we are on DMDx - this should catch 12 digital pins
    ee1.Change(buff1);
    CHECK_CLOSE(12.0, ee1.GetValue(), gband);
    sprintf(buff1, "NumPins(PinOfChannel(%d, %d))", 2048, 3071);		// PinOfChannel used by diags on X-Series, we are on DMDx - this should catch 2 VI pins
    ee1.Change(buff1);
    CHECK_CLOSE(2.0, ee1.GetValue(), gband);
    // DigitalPinsOf
#if func_table_cxx_FIX_IN_LINUX_NEXT
    sprintf(buff1, "NumPins(DigitalPinsOf(AllPins))");
    ee1.Change(buff1);
    CHECK_CLOSE(12.0, ee1.GetValue(), gband);
    sprintf(buff1, "NumPins(DigitalPinsOf(AllOuts))");
    ee1.Change(buff1);
    CHECK_CLOSE(6.0, ee1.GetValue(), gband);
    // Pair16DigitalPinsOf - needs a different Adapterboard solution - will be tested elsewhere
    // Pair64DigitalPinsOf - needs a different Adapterboard solution - will be tested elsewhere
    // PPMUPinsOf
    sprintf(buff1, "NumPins(PPMUPinsOf(AllPins))");
    ee1.Change(buff1);
    CHECK_CLOSE(12.0, ee1.GetValue(), gband);
    sprintf(buff1, "NumPins(PPMUPinsOf(AllOuts))");
    ee1.Change(buff1);
    CHECK_CLOSE(6.0, ee1.GetValue(), gband);
#endif
    // PECFX_DigitalPinsOf - needs a different Adapterboard solution on X-Series - will be tested elsewhere
    // PECFX2_DigitalPinsOf - needs a different Adapterboard solution on X-Series - will be tested elsewhere
    // PECHS_DigitalPinsOf - needs a different Adapterboard solution on X-Series - will be tested elsewhere
    // PECHV_DigitalPinsOf - needs a different Adapterboard solution on X-Series - will be tested elsewhere
}

TEST(FuncTableSites)
{
    int ii = 0;
    char buff1[1024];
    int num_sites = 0;
    const SITE *sites =  UTL_SiteInfo::GetSelectedSites(num_sites);
    // Site - PatternLabel
    std::string lab1 = GetGlobalNamedExpr("LabA1");
    std::string lab2 = GetGlobalNamedExpr("LabA2");
    std::string lab3 = GetGlobalNamedExpr("LabA3");
    std::vector<std::string> labels1 = { lab1, lab2, lab3 };
    double lid1 = GetExpectedValue(lab1);
    CHECK((lid1 >= -gband) && (lid1 <= 100.0));
    double lid2 = GetExpectedValue(lab2);
    CHECK((lid2 >= -gband) && (lid2 <= 100.0));
    double lid3 = GetExpectedValue(lab3);
    CHECK((lid3 >= -gband) && (lid3 <= 100.0));
    std::vector<double> label_ids1 = { lid1, lid2, lid3 };
    std::string input = FormatSiteStrs("Site", labels1);
    Expr ee1(input.c_str());
    std::vector<double> expected = GetSiteExpectValues(label_ids1, sites, num_sites);
#if func_table_cxx_FIX_IN_LINUX_NEXT
    for (ii = 0; ii < num_sites; ii++)
        CHECK_CLOSE(expected[ii], ee1.GetValue(sites[ii]), gband);
#endif
    std::vector<std::string> labels2 = { lab1, lab2, lab3, lab2 };
    std::vector<double> label_ids2 = { lid1, lid2, lid3, lid2 };
    input = FormatSiteStrs("Site", labels2);
    ee1.Change(input.c_str());
    expected = GetSiteExpectValues(label_ids2, sites, num_sites);
#if func_table_cxx_FIX_IN_LINUX_NEXT
    for (ii = 0; ii < num_sites; ii++)
        CHECK_CLOSE(expected[ii], ee1.GetValue(sites[ii]), gband);
#endif
    // Site - sametype
    std::vector<double> site_vals1 = { 1.0, 2.0, 3.0, 4.0 };
    input = FormatSiteValues(site_vals1);
    Expr ee2(input.c_str());
    expected = GetSiteExpectValues(site_vals1, sites, num_sites);
    for (ii = 0; ii < num_sites; ii++)
        CHECK_CLOSE(expected[ii], ee2.GetValue(sites[ii]), gband);
    std::vector<double> site_vals2 = { 1.1, 2.2, 3.2, 4.4, 5.5 };
    input = FormatSiteValues(site_vals2);
    ee2.Change(input.c_str());
    expected = GetSiteExpectValues(site_vals2, sites, num_sites);
    for (ii = 0; ii < num_sites; ii++)
        CHECK_CLOSE(expected[ii], ee2.GetValue(sites[ii]), gband);
// fprintf(stdout, "%s = %f\n", input.c_str(), ee2.GetValue(2));
// fprintf(stdout, "%s = %s\n", input.c_str(), ee2.GetValue(NATURAL_FORMAT));
    // Site - array
    sprintf(buff1, "min(Site(Ramp(5, -3V, 1V, 1V),Ramp(5, -2V, 2V, 1V),Ramp(5, -1V, 3V, 1V)))");
    Expr ee3(buff1);
    site_vals1 = { -3.0, -2.0, -1.0 };
    expected = GetSiteExpectValues(site_vals1, sites, num_sites);
    for (ii = 0; ii < num_sites; ii++)
        CHECK_CLOSE(expected[ii], ee3.GetValue(sites[ii]), gband);
    sprintf(buff1, "min(Site(Ramp(5, -3V, 1V, 1V),Ramp(5, -2V, 2V, 1V),Ramp(5, -1V, 3V, 1V),Ramp(5, 0V, 4V, 1V),Ramp(5, 1V, 5V, 1V)))");
    ee3.Change(buff1);
    site_vals2 = { -3.0, -2.0, -1.0, 0.0, 1.0 };
    expected = GetSiteExpectValues(site_vals2, sites, num_sites);
    for (ii = 0; ii < num_sites; ii++)
        CHECK_CLOSE(expected[ii], ee3.GetValue(sites[ii]), gband);
    // SiteLoaded
    sprintf(buff1, "SiteLoaded(1, 3, 5, 7)");
    Expr ee4(buff1);
    CHECK_CLOSE(true, ee4.GetValue(), gband);
    sprintf(buff1, "SiteLoaded(1, 3, 5, 7, 57)");
    ee4.Change(buff1);
    CHECK_CLOSE(false, ee4.GetValue(), gband);
    // SiteSelected
    sprintf(buff1, "SiteSelected(1, 3, 5, 7)");
    ee4.Change(buff1);
    CHECK_CLOSE(true, ee4.GetValue(), gband);
    sprintf(buff1, "SiteSelected(1, 3, 5, 7, 57)");
    ee4.Change(buff1);
    CHECK_CLOSE(false, ee4.GetValue(), gband);
    // SiteEnabled
    sprintf(buff1, "SiteEnabled(1, 3, 5, 7)");
    ee4.Change(buff1);
    CHECK_CLOSE(true, ee4.GetValue(), gband);
    sprintf(buff1, "SiteEnabled(1, 3, 5, 7, 57)");
    ee4.Change(buff1);
    CHECK_CLOSE(false, ee4.GetValue(), gband);
    // NumSitesLoaded
    sprintf(buff1, "NumSitesLoaded()");
    Expr ee5(buff1);
    CHECK_CLOSE(num_sites, ee5.GetValue(), gband);
    // NumSitesSelected
    sprintf(buff1, "NumSitesSelected()");
    ee5.Change(buff1);
    CHECK_CLOSE(num_sites, ee5.GetValue(), gband);
    // NumSitesEnabled
    sprintf(buff1, "NumSitesEnabled()");
    ee5.Change(buff1);
    CHECK_CLOSE(num_sites, ee5.GetValue(), gband);
    // SiteValues - sametype
    sprintf(buff1, "SiteValues(1V, 100mV)");
    Expr ee6(buff1);
    for (ii = 0; ii < num_sites; ii++)
        CHECK_CLOSE(1.0 + ((sites[ii] - 1) * 0.1), ee6.GetValue(sites[ii]), gband);
    sprintf(buff1, "SiteValues(100ns, 200ns)");
    ee6.Change(buff1);
    for (ii = 0; ii < num_sites; ii++)
        CHECK_CLOSE(1e-7 + ((sites[ii] - 1) * 2e-7), ee6.GetValue(sites[ii]), 1e-12);
    // SiteValues - array 1
    sprintf(buff1, "min(SiteValues(Ramp(5, -3V, 1V, 1V), 1V))");
    Expr ee7(buff1);
    for (ii = 0; ii < num_sites; ii++)
        CHECK_CLOSE(-3.0 + ((sites[ii] - 1) * 1.0), ee7.GetValue(sites[ii]), gband);
    sprintf(buff1, "max(SiteValues(Ramp(5, -3V, 1V, 1V), 1V))");
    ee7.Change(buff1);
    for (ii = 0; ii < num_sites; ii++)
        CHECK_CLOSE(1.0 + ((sites[ii] - 1) * 1.0), ee7.GetValue(sites[ii]), gband);
    // SiteValues - array 2 - I don't understand the ratio aspect in this version.
    sprintf(buff1, "min(SiteValues(Ramp(5, -3V, 1V, 1V),SiteValues(SimpleArray(5, 0V), 100mV)))");
    ee7.Change(buff1);
    for (ii = 0; ii < num_sites; ii++) {
        double ratio = sites[ii] - 1;
        CHECK_CLOSE(-3.0 + (ratio * ratio * 0.1), ee7.GetValue(sites[ii]), gband);
    }
    sprintf(buff1, "max(SiteValues(Ramp(5, -3V, 1V, 1V),SiteValues(SimpleArray(5, 0V), 100mV)))");
    ee7.Change(buff1);
    for (ii = 0; ii < num_sites; ii++) {
        double ratio = sites[ii] - 1;
        CHECK_CLOSE(1.0 + (ratio * ratio * 0.1), ee7.GetValue(sites[ii]), gband);
    }
    Expr ee8;
    ev_SiteNumber save_display = Expr::GetDisplaySite();
    ev_SiteNumber save_displayable = EV_CURTP -> GetDisplayableSite();
    for (ii = 0; ii < num_sites; ii++) {
    // DisplaySite
        sprintf(buff1, "DisplaySite(%d)", sites[ii]);
        ee8.Change(buff1);
        CHECK_CLOSE(static_cast<double>(sites[ii]), ee8.GetValue(), gband);
        CHECK_CLOSE(Expr::GetDisplaySite(), ee8.GetValue(), gband);
    // DisplayableSite
        sprintf(buff1, "DisplayableSite(%d)", sites[ii]);
        ee8.Change(buff1);
        CHECK_CLOSE(static_cast<double>(sites[ii]), ee8.GetValue(), gband);
        CHECK_CLOSE(EV_CURTP -> GetDisplayableSite(), ee8.GetValue(), gband);
    }
    Expr::SetDisplaySite(save_display);
    EV_CURTP -> SetDisplayableSite(save_displayable);
}

// These functions should probably not survive long term as they are dangerous
// The comment in func_table.cxx is that they were put in for development reasons,
// not for customer reasons.
TEST(FuncTableShouldBeDeleted)
{
    int ii = 0;
    char buff1[1024];
    int num_sites = 0;
    const SITE *sites =  UTL_SiteInfo::GetSelectedSites(num_sites);
    // SetLoadedSites - too atomic to test
    // SetSelectedSites
    ev_SiteInfo save_selected = EV_CURTP -> GetSelectedSites();
    sprintf(buff1, "SetSelectedSites(1, 3, 5, 7, 9)");
    Expr ee1(buff1);
    CHECK_CLOSE(5, ee1.GetValue(), gband);
    CHECK_CLOSE(5, EV_CURTP -> GetSelectedSites().NumberOfSites(), gband);
    std::set<int> sel_sites = { 1, 3, 5, 7, 9 };
    for (ii = 0; ii < num_sites; ii++) {
        if (sel_sites.find(sites[ii]) == sel_sites.end())
            CHECK_CLOSE(false, EV_CURTP -> GetSelectedSites().IsSiteSet(sites[ii]), gband);
        else
            CHECK_CLOSE(true, EV_CURTP -> GetSelectedSites().IsSiteSet(sites[ii]), gband);
    }
    EV_CURTP -> GetSelectedSites() = save_selected;
    // SetEnabledSites
    ev_SiteInfo save_enabled = EV_CURTP -> GetEnabledSites();
    sprintf(buff1, "SetEnabledSites(1, 3, 5, 7, 9)");
    ee1.Change(buff1);
    CHECK_CLOSE(5, ee1.GetValue(), gband);
    CHECK_CLOSE(5, EV_CURTP -> GetEnabledSites().NumberOfSites(), gband);
    std::set<int> ena_sites = { 1, 3, 5, 7, 9 };
    for (ii = 0; ii < num_sites; ii++) {
        if (ena_sites.find(sites[ii]) == ena_sites.end())
            CHECK_CLOSE(false, EV_CURTP -> GetEnabledSites().IsSiteSet(sites[ii]), gband);
        else
            CHECK_CLOSE(true, EV_CURTP -> GetEnabledSites().IsSiteSet(sites[ii]), gband);
    }
    EV_CURTP -> GetEnabledSites() = save_enabled;
}

TEST(FuncTableBitwiseArray)
{
    int ii = 0;
    char buff1[1024];
    // Bit
    sprintf(buff1, "Bit(UnsignedArray(0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32))");
    int npoints = 33;
    Expr ee1(buff1);
    ev_ArrayId arr1 = ee1.GetArrayId();
    CHECK_EQUAL(npoints, arr1.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    const ev_ArrayUnsigned *arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned != nullptr);
    if ((arr1_unsigned != nullptr) && (arr1.GetNumPoints() == npoints)) {
        for (ii = 0; ii < npoints; ii++)
            CHECK_EQUAL(1U << ii, arr1_unsigned[ii]);
    }
    // BitAnd (array, array)
    sprintf(buff1, "BitAnd(UnsignedArray(0xF,0xFF,0xFFF,0xFFFF),UnsignedArray(0xFFFF,0xFFF0,0xFF00,0xF000))");
    npoints = 4;
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(npoints, arr1.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned != nullptr);
    if ((arr1_unsigned != nullptr) && (arr1.GetNumPoints() == npoints)) {
        unsigned expect[] = { 0x000F, 0x00F0, 0x0F00, 0xF000 };
        for (ii = 0; ii < npoints; ii++)
            CHECK_EQUAL(expect[ii], arr1_unsigned[ii]);
    }
    // BitAnd (value, array)
    sprintf(buff1, "BitAnd(0xFF0,UnsignedArray(0xFFFF,0xFFF0,0xFF00,0xF000))");
    npoints = 4;
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(npoints, arr1.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned != nullptr);
    if ((arr1_unsigned != nullptr) && (arr1.GetNumPoints() == npoints)) {
        unsigned expect[] = { 0x0FF0, 0x0FF0, 0x0F00, 0x0000 };
        for (ii = 0; ii < npoints; ii++)
            CHECK_EQUAL(expect[ii], arr1_unsigned[ii]);
    }
    // BitAnd (array, value)
    sprintf(buff1, "BitAnd(UnsignedArray(0xF,0xFF,0xFFF,0xFFFF),0xFF0)");
    npoints = 4;
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(npoints, arr1.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned != nullptr);
    if ((arr1_unsigned != nullptr) && (arr1.GetNumPoints() == npoints)) {
        unsigned expect[] = { 0x0000, 0x00F0, 0x0FF0, 0x0FF0 };
        for (ii = 0; ii < npoints; ii++)
            CHECK_EQUAL(expect[ii], arr1_unsigned[ii]);
    }
    // BitOr (array, array)
    sprintf(buff1, "BitOr(UnsignedArray(0xF,0xF0,0xF00,0xF000),UnsignedArray(0xF000,0xFF0,0xFF00,0xF000))");
    npoints = 4;
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(npoints, arr1.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned != nullptr);
    if ((arr1_unsigned != nullptr) && (arr1.GetNumPoints() == npoints)) {
        unsigned expect[] = { 0xF00F, 0x0FF0, 0xFF00, 0xF000 };
        for (ii = 0; ii < npoints; ii++)
            CHECK_EQUAL(expect[ii], arr1_unsigned[ii]);
    }
    // BitOr (value, array)
    sprintf(buff1, "BitOr(0xFF,UnsignedArray(0xF000,0xFF0,0xFF00,0xF000))");
    npoints = 4;
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(npoints, arr1.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned != nullptr);
    if ((arr1_unsigned != nullptr) && (arr1.GetNumPoints() == npoints)) {
        unsigned expect[] = { 0xF0FF, 0x0FFF, 0xFFFF, 0xF0FF };
        for (ii = 0; ii < npoints; ii++)
            CHECK_EQUAL(expect[ii], arr1_unsigned[ii]);
    }
    // BitOr (array, value)
    sprintf(buff1, "BitOr(UnsignedArray(0xF,0xF0,0xF00,0xF000),0xFF00)");
    npoints = 4;
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(npoints, arr1.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned != nullptr);
    if ((arr1_unsigned != nullptr) && (arr1.GetNumPoints() == npoints)) {
        unsigned expect[] = { 0xFF0F, 0xFFF0, 0xFF00, 0xFF00 };
        for (ii = 0; ii < npoints; ii++)
            CHECK_EQUAL(expect[ii], arr1_unsigned[ii]);
    }
    // BitXor (array, array)
    sprintf(buff1, "BitXor(UnsignedArray(0xF,0xF0,0xF00,0xF000),UnsignedArray(0xF000,0xFF0,0xFF00,0xF000))");
    npoints = 4;
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(npoints, arr1.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned != nullptr);
    if ((arr1_unsigned != nullptr) && (arr1.GetNumPoints() == npoints)) {
        unsigned expect[] = { 0xF00F, 0x0F00, 0xF000, 0x0000 };
        for (ii = 0; ii < npoints; ii++)
            CHECK_EQUAL(expect[ii], arr1_unsigned[ii]);
    }
    // BitXor (value, array)
    sprintf(buff1, "BitXor(0xFF,UnsignedArray(0xF000,0xFF0,0xFF00,0xF000))");
    npoints = 4;
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(npoints, arr1.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned != nullptr);
    if ((arr1_unsigned != nullptr) && (arr1.GetNumPoints() == npoints)) {
        unsigned expect[] = { 0xF0FF, 0x0F0F, 0xFFFF, 0xF0FF };
        for (ii = 0; ii < npoints; ii++)
            CHECK_EQUAL(expect[ii], arr1_unsigned[ii]);
    }
    // BitXor (array, value)
    sprintf(buff1, "BitXor(UnsignedArray(0xF,0xF0,0xF00,0xF000),0xFF00)");
    npoints = 4;
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(npoints, arr1.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned != nullptr);
    if ((arr1_unsigned != nullptr) && (arr1.GetNumPoints() == npoints)) {
        unsigned expect[] = { 0xFF0F, 0xFFF0, 0xF000, 0x0F00 };
        for (ii = 0; ii < npoints; ii++)
            CHECK_EQUAL(expect[ii], arr1_unsigned[ii]);
    }
    // BitComplement
    sprintf(buff1, "BitComplement(UnsignedArray(0xF000,0xFF0,0xFF00,0xF000))");
    npoints = 4;
    ee1.Change(buff1);
    arr1 = ee1.GetArrayId();
    CHECK_EQUAL(npoints, arr1.GetNumPoints());
    CHECK_EQUAL(ev_ArrayId::INT_DATA, arr1.GetPrimitiveDataType());
    CHECK_EQUAL(false, arr1.MultiSiteEnabled());
    CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
    arr1_unsigned = arr1.GetUnsignedArray();
    CHECK(arr1_unsigned != nullptr);
    if ((arr1_unsigned != nullptr) && (arr1.GetNumPoints() == npoints)) {
        unsigned expect[] = { 0xFFFF0FFF, 0xFFFFF00F, 0xFFFF00FF, 0xFFFF0FFF };
        for (ii = 0; ii < npoints; ii++)
            CHECK_EQUAL(expect[ii], arr1_unsigned[ii]);
    }
}

TEST(FuncTableInternal)
{
    int ii = 0;
    char buff1[1024];
    // Mandelbrot - is used for simulate mode plot testing
    Expr ee1;
    std::set<int> uniques;
    for (ii = 0; ii < 100; ii++) {
        double xc = 0.30 + (0.05 * (ii % 5));
        double yc = 0.35 + (0.015 * (ii / 10));
        sprintf(buff1, "Mandelbrot(%f, %f, 127)", xc, yc);
        ee1.Change(buff1);
        int value = ee1.GetIntValue();
        CHECK(value > 0);
        CHECK(value <= 127);
        uniques.insert(value);
    }
    CHECK(uniques.size() == 23);
    // The remaining functions are marked as internal and when searched, do not appear to be used
    // in context with Expr. But searching does not cover customers actually finding the syntax though
    // they are not documented.
        // pin - too terse to search so it will be tested
        // strobe - not usedx?
        // WhereStack - appears to be used but cannot be tested here
        // XGetWindowId - not used
        // XUnmapWindow - not used
        // XUnmapWindow - not used
        // XMapWindow - not used
        // XMapWindow - not used
        // XUnmapSubwindows - not used
        // XUnmapSubwindows - not used
        // XMapSubwindows - not used
        // XMapSubwindows - not used
        // XSelectInput - not used
        // XSelectInput - not used
        // XSetPointerMapping - not used
        // DLCall - not used
}

TEST(FuncTableSpec)
{
    // MEASURED        = -1
    // SELECTED        = -2
    // MAXIMUM         = -3
    // TYPICAL         = -4
    // MINIMUM         = -5
    // MAX_CONSTRAINT  = -6
    // MIN_CONSTRAINT  = -7
    // MASK            = -8
    // ISELECTED       = -9
    // VOUT            = -10
    // NO_PARAM_EXPR   = -11
    int ii = 0;
    char buff1[1024];
    int num_sites = 0;
    const SITE *sites =  UTL_SiteInfo::GetSelectedSites(num_sites);
    int test_slots[] = { EVO_Parameter::VOUT, EVO_Parameter::ISELECTED, EVO_Parameter::TYPICAL, EVO_Parameter::SELECTED, 1 };
    std::string ee_arr1 = GetGlobalNamedExpr("FTSArr");
    CHECK(ee_arr1.size() > 0);
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_arr1, "Array(0, 1, 2)"));
    std::string ee_str = GetGlobalNamedExpr("FTSStr");
    CHECK(ee_str.size() > 0);
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_str, "'dummy_str'"));
    std::string ee_obj = GetGlobalNamedExpr("FTSObj");
    CHECK(ee_obj.size() > 0);
    CHECK_EQUAL(true, SetGlobalNamedExpr(ee_obj, "&DLOGValueLS_UM"));
    
    // EVP_GetParamValue (array)
    Expr ee1;
    const EVO_Parameter *param1 = (const EVO_Parameter *)TR_FindSymbol("STArr1", EV_PARAM);
    CHECK(param1 != nullptr);
    if (param1 != nullptr) {
        double expect[] = { 20.0, 30.0, 40.0, 50.0, 60.0 };
        int nexpect = sizeof(expect)/sizeof(expect[0]);
        for (ii = 0; ii < sizeof(test_slots)/sizeof(test_slots[0]); ++ii) {
            sprintf(buff1, "EVP_GetParamValue(%d, %s, %s)", test_slots[ii], ee_arr1.c_str(), param1 -> to_cmd_line());
            ee1.Change(buff1);
            ev_ArrayId arr1 = ee1.GetArrayId();
            CHECK_EQUAL(nexpect, arr1.GetNumPoints());
            CHECK_EQUAL(1, arr1.GetNumDimensions());
            CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr1.GetPrimitiveDataType());
            CHECK_CLOSE(1.0, arr1.GetIndexStep(0).GetValue(), gband);
            CHECK_EQUAL(false, arr1.MultiSiteEnabled());
            const ev_ArrayFloat *arr1_float = arr1.GetFloatArray();
            CHECK(arr1_float != nullptr);
            if ((arr1_float != nullptr) && (arr1.GetNumPoints() == nexpect))
                for (int zz = 0; zz < nexpect; zz++)
                    CHECK_CLOSE(expect[zz], arr1_float[zz], gband);
// fprintf(stdout, "index %3d - num points = %d\n", test_slots[ii], arr1.GetNumPoints());
        }
    }
    // EVP_GetParamValue (string)
    Expr ee2;
    param1 = (const EVO_Parameter *)TR_FindSymbol("STStr", EV_PARAM);
    CHECK(param1 != nullptr);
    if (param1 != nullptr) {
        for (ii = 0; ii < sizeof(test_slots)/sizeof(test_slots[0]); ++ii) {
            sprintf(buff1, "EVP_GetParamValue(%d, %s, %s)", test_slots[ii], ee_str.c_str(), param1 -> to_cmd_line());
            ee2.Change(buff1);
            CHECK_EQUAL("String1", ee2.GetValue(NATURAL_FORMAT));
        }
    }
    // EVP_GetParamValue (object)
    Expr ee3;
    param1 = (const EVO_Parameter *)TR_FindSymbol("STObj", EV_PARAM);
    CHECK(param1 != nullptr);
    if (param1 != nullptr) {
        for (ii = 0; ii < sizeof(test_slots)/sizeof(test_slots[0]); ++ii) {
            sprintf(buff1, "EVP_GetParamValue(%d, %s, %s)", test_slots[ii], ee_obj.c_str(), param1 -> to_cmd_line());
            ee3.Change(buff1);
            CHECK_EQUAL("DLOGValueLS_FM", ee3.GetValue(NATURAL_FORMAT));
        }
    }
    // EVP_GetParamValue (sametype)
    Expr ee4;
    param1 = (const EVO_Parameter *)TR_FindSymbol("STV", EV_PARAM);
    CHECK(param1 != nullptr);
    if (param1 != nullptr) {
        for (ii = 0; ii < sizeof(test_slots)/sizeof(test_slots[0]); ++ii) {
            sprintf(buff1, "EVP_GetParamValue(%d, 0V, %s)", test_slots[ii], param1 -> to_cmd_line());
            ee4.Change(buff1);
            CHECK_CLOSE(1.33333333333333333, ee4.GetValue(), gband);
        }
    }
    param1 = (const EVO_Parameter *)TR_FindSymbol("STs", EV_PARAM);
    CHECK(param1 != nullptr);
    if (param1 != nullptr) {
        for (ii = 0; ii < sizeof(test_slots)/sizeof(test_slots[0]); ++ii) {
            sprintf(buff1, "EVP_GetParamValue(%d, 0s, %s)", test_slots[ii], param1 -> to_cmd_line());
            ee4.Change(buff1);
            CHECK_CLOSE(100e-9, ee4.GetValue(), gband);
        }
    }
    param1 = (const EVO_Parameter *)TR_FindSymbol("STI", EV_PARAM);
    CHECK(param1 != nullptr);
    if (param1 != nullptr) {
        for (ii = 0; ii < sizeof(test_slots)/sizeof(test_slots[0]); ++ii) {
            sprintf(buff1, "EVP_GetParamValue(%d, 0x0, %s)", test_slots[ii], param1 -> to_cmd_line());
            ee4.Change(buff1);
            CHECK_EQUAL(0x777, ee4.GetIntValue());
        }
    }
    param1 = (const EVO_Parameter *)TR_FindSymbol("STPin", EV_PARAM);
    CHECK(param1 != nullptr);
    if (param1 != nullptr) {
        for (ii = 0; ii < sizeof(test_slots)/sizeof(test_slots[0]); ++ii) {
            sprintf(buff1, "EVP_GetParamValue(%d, IN3, %s)", test_slots[ii], param1 -> to_cmd_line());
            ee4.Change(buff1);
            if (test_slots[ii] == EVO_Parameter::VOUT)
                CHECK(IS_PGID(int(ee4.GetPgid())));	// VOUT is an allocated pin group
            else
                CHECK_EQUAL(1, int(ee4.GetPgid()));	// OUT1 is Pgid 1 (second in Adapterboard)
        }
    }
    param1 = (const EVO_Parameter *)TR_FindSymbol("STEnum", EV_PARAM);
    CHECK(param1 != nullptr);
    if (param1 != nullptr) {
        for (ii = 0; ii < sizeof(test_slots)/sizeof(test_slots[0]); ++ii) {
            sprintf(buff1, "EVP_GetParamValue(%d, TM_RESULT:TM_NOTEST, %s)", test_slots[ii], param1 -> to_cmd_line());
            ee4.Change(buff1);
            CHECK_EQUAL(int(TM_PASS), ee4.GetIntValue());
        }
    }
    // EVP_GetParamIndex
    Expr ee5;
    for (ii = -4; ii < 9; ++ii) {
        // mask should point to MAXIMUM, TYPICAL, MAXIMUM, or MEASURED (all negative numbers) or if positive, should be category index.
        // category is ignored for MEASURED or positive mask value, otherwise should be the category index.
        int expect = (ii < -1) ? -2 - ii : (ii == -1) ? -1 : ((ii / 3) * 3) + (ii % 3);
        int mask = (ii < -1) ? -2 - ii : (ii == -1) ? ii : EVO_Parameter::MINIMUM + (ii % 3);
        int category = ii / 3;
        sprintf(buff1, "EVP_GetParamIndex(%d, %d)", mask, category);
        ee5.Change(buff1);
        CHECK_EQUAL(expect, ee5.GetIntValue()); 
    }
    // EVP_CalcValueRatio (array)
    Expr ee6;
    sprintf(buff1, "EVP_CalcValueRatio(%s, 0.5)", ee_arr1.c_str());
    ee6.Change(buff1);
    ev_ArrayId arr2 = ee6.GetArrayId();
    CHECK_EQUAL(3, arr2.GetNumPoints());
    CHECK_EQUAL(1, arr2.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr2.GetPrimitiveDataType());
    CHECK_CLOSE(1.0, arr2.GetIndexStep(0).GetValue(), gband);
    CHECK_EQUAL(false, arr2.MultiSiteEnabled());
    const ev_ArrayFloat *arr2_float = arr2.GetFloatArray();
    CHECK(arr2_float != nullptr);
    if ((arr2_float != nullptr) && (arr2.GetNumPoints() == 3))
        for (ii = 0; ii < 3; ii++)
           CHECK_CLOSE(ii, arr2_float[ii], gband);
    // EVP_CalcValueRatio (string)
    Expr ee7;
    sprintf(buff1, "EVP_CalcValueRatio('String3', 0.5)");
    ee7.Change(buff1);
    CHECK_EQUAL("String3", ee7.GetValue(NATURAL_FORMAT));
    // EVP_CalcValueRatio (enum)
// Just like above, the ENUM type in func_table is not working. I did not try to fix it and I did not
// remove these two functions from the table. This is getting grabbed by the SAMETYPE version of the function.
//    sprintf(buff1, "EVP_CalcValueRatio(TM_RESULT:TM_NOTEST, 0.5)");
//    ee7.Change(buff1);
//    CHECK_EQUAL(int(TM_NOTEST), ee7.GetIntValue());
    // EVP_CalcValueRatio (pin)
    sprintf(buff1, "EVP_CalcValueRatio(IN3, 0.5)");
    ee7.Change(buff1);
    CHECK(IS_PGID(int(ee7.GetPgid())));
    // EVP_CalcValueRatio (sametype)
    sprintf(buff1, "EVP_CalcValueRatio(2V, 0.5)");
    ee7.Change(buff1);
    CHECK_CLOSE(1.0, ee7.GetValue(), gband);
    sprintf(buff1, "EVP_CalcValueRatio(100ns, 0.5)");
    ee7.Change(buff1);
    CHECK_CLOSE(50e-9, ee7.GetValue(), gband);
    // SelectCalID
}

TEST(FuncTableConv)
{
    int ii = 0;
    char buff1[1024];
    ExprType eet;
    eet.SetType("ppm");

    // dB - Volts
    sprintf(buff1, "dB(2V, 200mV)");
    Expr ee1(buff1);
    CHECK_CLOSE(-20.0, ee1.GetValue(), gband);
    // dB - Amps
    sprintf(buff1, "dB(1A, 10mA)");
    ee1.Change(buff1);
    CHECK_CLOSE(-40.0, ee1.GetValue(), gband);
    // dB - watts
    sprintf(buff1, "dB(10W, 10mW)");
    ee1.Change(buff1);
    CHECK_CLOSE(-30.0, ee1.GetValue(), gband);
    // dB - Volts squared
    sprintf(buff1, "dB(4VV, 40mVV)");
    ee1.Change(buff1);
    CHECK_CLOSE(-20.0, ee1.GetValue(), gband);
    // dB - percent Volts
#if func_parm_stack_cxx_FIX_IN_LINUX_NEXT
    Expr ee2;
    sprintf(buff1, "dB(20%%, 20mV)");
    ee2.Change(buff1);
    CHECK_CLOSE(1.5836249209524964, ee2.GetValue(), gband);
    // dB - ppm Volts
    sprintf(buff1, "dB(150000ppm, 2mV)");
    ee2.Change(buff1);
    CHECK_CLOSE(1.2139568070722331, ee2.GetValue(), gband);
    // dB - percent Watts
    sprintf(buff1, "dB(40%%, 20mW)");
    ee2.Change(buff1);
    CHECK_CLOSE(1.4612803567823800, ee2.GetValue(), gband);
    // dB - ppm Watts
    sprintf(buff1, "dB(300000ppm, 2mW)");
    ee2.Change(buff1);
    CHECK_CLOSE(1.1394335230683676, ee2.GetValue(), gband);
    // dBrnC0
    Expr ee3;
    sprintf(buff1, "dBrnC0(20dBm0C)");
    ee3.Change(buff1);
    CHECK_CLOSE(-70.0, ee3.GetValue(), gband);
    // dBm0C
    Expr ee4;
    sprintf(buff1, "dBm0C(-70dBrnC0)");
    ee4.Change(buff1);
    CHECK_CLOSE(20.0, ee4.GetValue(), gband);
#endif
    // dBm
    Expr ee5;
    sprintf(buff1, "dBm(2.4V)");
    ee5.Change(buff1);
    CHECK_CLOSE(0.1152, ee5.GetValue(), gband);
    // dBm
    sprintf(buff1, "dBm(4.2W)");
    ee5.Change(buff1);
    CHECK_CLOSE(4.2, ee5.GetValue(), gband);
    // Watts
#if func_parm_stack_cxx_FIX_IN_LINUX_NEXT
    Expr ee6;
    sprintf(buff1, "Watts(23.3W)");
    ee6.Change(buff1);
    CHECK_CLOSE(23.3, ee6.GetValue(), gband);
#endif
    // Voltage - Watts, Ohms
    Expr ee7;
    sprintf(buff1, "Voltage(4W, 2Ohm)");
    ee7.Change(buff1);
    CHECK_CLOSE(2.8284271247461903, ee7.GetValue(), gband);
    // Voltage - db Volts
#if func_parm_stack_cxx_FIX_IN_LINUX_NEXT
    sprintf(buff1, "Voltage(2dBV)");
    ee7.Change(buff1);
    CHECK_CLOSE(1.2589254117941673, ee7.GetValue(), gband);
    // Voltage - db mV
    sprintf(buff1, "Voltage(20dBmV)");
    ee7.Change(buff1);
    CHECK_CLOSE(0.01, ee7.GetValue(), gband);
    // Voltage - db uV
    sprintf(buff1, "Voltage(200dBuV)");
    ee7.Change(buff1);
    CHECK_CLOSE(10000.0, ee7.GetValue(), gband);
#endif
    // dBV
    Expr ee8;
    sprintf(buff1, "dBV(2V)");
    ee8.Change(buff1);
    CHECK_CLOSE(2.0, ee8.GetValue(), gband);
    // dBmV
    sprintf(buff1, "dBmV(200mV)");
    ee8.Change(buff1);
    CHECK_CLOSE(0.2, ee8.GetValue(), gband);
    // dBuV
    sprintf(buff1, "dBuV(300uV)");
    ee8.Change(buff1);
    CHECK_CLOSE(0.0003, ee8.GetValue(), gband);
    // ppm - percent
#if func_parm_stack_cxx_FIX_IN_LINUX_NEXT
    Expr ee9;
    sprintf(buff1, "ppm(40%%)");
    ee9.Change(buff1);
    CHECK_CLOSE(0.4, ee9.GetValue(), gband);	// This is wrong with ImprovedUnitScaling enabled
    // ppm - dB, Volts
    sprintf(buff1, "ppm(5dB, 2V)");
    ee9.Change(buff1);
    CHECK_CLOSE(0.7782794100389228, ee9.GetValue(), gband);
    // ppm - dB, Watts
    sprintf(buff1, "ppm(10dB, 4W)");
    ee9.Change(buff1);
    CHECK_CLOSE(9.0, ee9.GetValue(), gband);
    // Percent - ppm
    Expr ee10;
    sprintf(buff1, "Percent(10000ppm)");
    ee10.Change(buff1);
    CHECK_CLOSE(0.01, ee10.GetValue(), gband);	// This is wrong with ImprovedUnitScaling enabled
    // Percent - db, Volts
    sprintf(buff1, "Percent(5dB, 2V)");
    ee10.Change(buff1);
    CHECK_CLOSE(0.7782794100389228, ee10.GetValue(), gband);	// This is wrong with ImprovedUnitScaling enabled
    // Percent - db, Watts
    sprintf(buff1, "Percent(10dB, 4W)");
    ee10.Change(buff1);
    CHECK_CLOSE(9.0, ee10.GetValue(), gband);	// This is wrong with ImprovedUnitScaling enabled
#endif
}

TEST(FuncTableDlog)
{
    int ii = 0;
    char buff1[1024];
    // evDlogBits
    int filter_modes[] = { EV_FILTER_ON, EV_FILTER_FAIL_ONLY, EV_FILTER_AS_TRIG, EV_FILTER_OFF };
    int filter_expects[] = { EV_DO_DLOG | EV_DLOG_ON_ALL, EV_DO_DLOG | EV_DLOG_FAIL_ONLY | EV_DLOG_NO_ENGR, EV_DLOG_DO_TRIG, EV_DO_NOTHING };
    CHECK_EQUAL(sizeof(filter_modes)/sizeof(int), sizeof(filter_expects)/sizeof(int));
    Expr ee1;
    for (ii = 0; ii < sizeof(filter_modes)/sizeof(int); ++ii) {
        sprintf(buff1, "evDlogBits(%d)", filter_modes[ii]);
        ee1.Change(buff1);
        CHECK_EQUAL(filter_expects[ii], ee1.GetIntValue());
    }
    // GetDatalogState
    Expr ee2;
    for (ii = 0; ii < sizeof(filter_modes)/sizeof(int); ++ii) {
        EV_CURTP -> SetDlogFilter(EV_FILTER_TYPE(filter_modes[ii]));
        sprintf(buff1, "GetDatalogState(TRUE)");
        ee2.Change(buff1);
        CHECK_EQUAL(filter_modes[ii] == EV_FILTER_OFF ? 0 : 1, ee2.GetIntValue());
    }
    // GetDatalogState
    const char *filter_strs[] = { "Dlog:FilterOn", "Dlog:FailOnly", "Dlog:FilterOff" };
    for (int slot = 0; slot < 10; ++slot) {
        for (ii = 0; ii < sizeof(filter_strs)/sizeof(filter_strs[0]); ++ii) {
            EV_CURTP -> SetDLogFilterExpr(slot, filter_strs[ii]);
            sprintf(buff1, "GetDatalogState(TRUE, %d)", slot);
            ee2.Change(buff1);
            CHECK_EQUAL((strcmp(filter_strs[ii], "Dlog:FilterOff") == 0) ? 0 : 1, ee2.GetIntValue());
        }
    }
    // dlog_text - too difficult to test here, requires full dlog system running - look in /vobs/objects/datalog/unit_test
    // debug_text - too difficult to test here, requires full dlog system running - look in /vobs/objects/datalog/unit_test
    // CheckOverride
    int override_filters[] = { EV_FILTER_ON, EV_FILTER_OFF };
    Expr ee3;
    for (ii = 0; ii < sizeof(override_filters)/sizeof(int); ++ii) {
        EV_CURTP -> SetFailOverRideFilter(EV_FILTER_TYPE(override_filters[ii]));
        sprintf(buff1, "CheckOverride()");
        ee3.Change(buff1);
        CHECK_EQUAL(override_filters[ii] == EV_FILTER_OFF ? 0 : 1, ee3.GetIntValue());
    }
    // CategoryLookup
    Expr ee4;
    sprintf(buff1, "CategoryLookup('SpecTest', 'Cat1')");
    ee4.Change(buff1);
    CHECK_EQUAL(0, ee4.GetIntValue());
    sprintf(buff1, "CategoryLookup('SpecTest', 'Cat2')");
    ee4.Change(buff1);
    CHECK_EQUAL(1, ee4.GetIntValue());
}

TEST(FuncTableApps)
{
    int ii = 0;
    char buff1[1024];
    // Print - too difficult to test here
    // Prompt - too difficult to test here
}

TEST(FuncTableStuff1)
{
    int ii = 0;
    char buff1[1024];
    std::string ee_arr1 = GetGlobalNamedExpr("FTSArr");
    // VoltElement
    Expr ee1;
    sprintf(buff1, "VoltElement(Array(0V, 1V, 2V, 3V), 2)");
    ee1.Change(buff1);
    CHECK_CLOSE(2.0, ee1.GetValue(), gband);
    // AmpElement
    sprintf(buff1, "AmpElement(Array(0A, 1A, 2A, 3A), 1)");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    // TimeElement
    sprintf(buff1, "TimeElement(Array(0s, 1s, 2s, 3s), 3)");
    ee1.Change(buff1);
    CHECK_CLOSE(3.0, ee1.GetValue(), gband);
    // FreqElement
    sprintf(buff1, "FreqElement(Array(1Hz, 10Hz, 100Hz, 1kHz), 0)");
    ee1.Change(buff1);
    CHECK_CLOSE(1.0, ee1.GetValue(), gband);
    // NumElements
    sprintf(buff1, "NumElements(Array(1Hz, 10Hz, 100Hz, 1kHz))");
    ee1.Change(buff1);
    CHECK_CLOSE(4, ee1.GetIntValue(), gband);
    // GetElement
    sprintf(buff1, "GetElement(Array(-10dB, -20dB, -30dB, -40dB), 2)");
    ee1.Change(buff1);
    CHECK_CLOSE(-30.0, ee1.GetValue(), gband);
    // SetElement
    sprintf(buff1, "SetElement(%s, 1, 4)", ee_arr1.c_str());
    ee1.Change(buff1);
    CHECK_EQUAL(4, ee1.GetIntValue());
    sprintf(buff1, "GetElement(%s, 1)", ee_arr1.c_str());
    ee1.Change(buff1);
    CHECK_EQUAL(4, ee1.GetIntValue());
    // SetIndexStep
    Expr ee2;
    sprintf(buff1, "SimpleArray(6, 2V, 1ms)");
    ee2.Change(buff1);
    ev_ArrayId arr2 = ee2.GetArrayId();
    CHECK_EQUAL(6, arr2.GetNumPoints());
    CHECK_EQUAL(1, arr2.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr2.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr2.MultiSiteEnabled());
    CHECK_CLOSE(0.001, arr2.GetIndexStep(0).GetValue(), gband);
    CHECK_CLOSE(0.000, arr2.GetIndexOffset(0).GetValue(), gband);
    sprintf(buff1, "SetIndexStep(SimpleArray(6, 2V, 1ms), 5ms, 10ms)");
    ee2.Change(buff1);
    arr2 = ee2.GetArrayId();
    CHECK_EQUAL(6, arr2.GetNumPoints());
    CHECK_EQUAL(1, arr2.GetNumDimensions());
    CHECK_EQUAL(ev_ArrayId::FLOAT_DATA, arr2.GetPrimitiveDataType());    
    CHECK_EQUAL(false, arr2.MultiSiteEnabled());
    CHECK_CLOSE(0.005, arr2.GetIndexStep(0).GetValue(), gband);
    CHECK_CLOSE(0.01, arr2.GetIndexOffset(0).GetValue(), gband);
    // NonNullPins
    Expr ee3;
    sprintf(buff1, "AllPins");
    ee3.Change(buff1);
    EV_Pgid pgid1 = ee3.GetPgid();
    int pgid1_size = pgid1.NumPins();
    sprintf(buff1, "NonNullPins(AllPins)");
    ee3.Change(buff1);
    EV_Pgid pgid2 = ee3.GetPgid();
    int pgid2_size = pgid2.NumPins();
    CHECK_EQUAL(pgid2_size + 1, pgid1_size);
    if ((pgid2_size + 1) == pgid1_size) {
        int pgid2_ii = 0;
        for (ii = 0; ii < pgid1_size; ++ii) {
            std::string pin_name = pgid1.GetPgid(ii).GetName();
            if (pin_name != "NULL1") {
                CHECK_EQUAL(pin_name.c_str(), pgid2.GetPgid(pgid2_ii).GetName());
                pgid2_ii++;
            }
        }
    }
    // Configured
    sprintf(buff1, "Configured(AllPins)");
    ee3.Change(buff1);
    pgid2 = ee3.GetPgid();
    pgid2_size = pgid2.NumPins();
    CHECK_EQUAL(pgid2_size + 1, pgid1_size);
    if ((pgid2_size + 1) == pgid1_size) {
        int pgid2_ii = 0;
        for (ii = 0; ii < pgid1_size; ++ii) {
            std::string pin_name = pgid1.GetPgid(ii).GetName();
            if (pin_name != "NULL1") {
                CHECK_EQUAL(pin_name.c_str(), pgid2.GetPgid(pgid2_ii).GetName());
                pgid2_ii++;
            }
        }
    }
    // The following are support for PinType operation - tested there
        // evDefPower
        // evDefVcc
        // evSafeT1
        // evSafeT2
        // evSafeGain
        // evSafeGain
    // FailingMinorId - old enVision stuff
    // FLMIndex - old enVision stuff
    // The following is used for Base Period support - tested there
        // GCD
        // LCM
        // HardwarePeriodOf
        // AutoRelatePeriodOfFrame
        // MasterClock
        // ActualPeriod
        // MinPer
        // MasterClockPeriod
        // MasterClockFrequency
    // The following is part of the MTD feature in digital - tested there
        // PeriodOfFrame
        // MTDMasterClock
        // MTDActualPeriod
    // The following is support for SERDES - tested there
        // evHsioClkPeriod
        // evHsioMNSubRate
        // evHsioHardwarePeriod
        // evHsioRatioPeriod
        // evSerdesProcessSyncWord
    // The following is support for expressions in digital drivers - tested there
        // DriverBasedExpr
        // WFCDriverBasedExpr
    // evMaxTerminationClamp - old enVision stuff
    // evMinTerminationClamp - old enVision stuff
    // PassingSites - old enVision stuff
    // ContinueOnFail - old enVision stuff
    // ContinueOnFail - old enVision stuff
    // The following is support for PatternSetup object - tested there
        // evConvertToFrequency
        // evConvertToPeriod
        // SameTimingValues
}

TEST(FuncTableDiag)
{
    // If these are still used, they are tested regularly by the DCV runs
        // DiagPinOfFreqMode
        // DiagAnyOfFreqMode
        // EvenChannelOf
        // OddChannelOf
        // GetDigitalType
        // GetDigitalType
        // GetClampLoMin
        // GetClampLoMin
        // GetClampHiMax
        // GetClampHiMax
        // GetHWBaseline
        // GetHWBaseline
        // PinGroupOf
}

TEST(FuncTableInternal2)
{
    // These do not go to user - used for unit testing
        // is_volatile
        // isnt_volatile
        // all_variable
        // v_to_a_variable
        // fixed_variable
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
