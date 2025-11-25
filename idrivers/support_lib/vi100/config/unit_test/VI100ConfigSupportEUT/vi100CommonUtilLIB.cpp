#include <float.h>
#include <vector>
#include <limits>
#include <cmath>
#include "config/phx_vi100/VI100Globals.h"
#include "support_lib/vi100/vi100UnitTestDebug.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "core/testerbus/resource/RsrcItemIter.h"


#define VI100_COMMONUTIL_HWFVRANGEINFO_TEST 1
#define VI100_COMMONUTIL_HWMVRANGEINFO_TEST 1
#define VI100_COMMONUTIL_HWMVDRANGEINFO_TEST 1
#define VI100_COMMONUTIL_HWMIRANGEINFO_TEST 1
#define VI100_COMMONUTIL_GETIRNGINDEX_TEST 1
#define VI100_COMMONUTIL_CLAMPSV_TEST 1
#define VI100_COMMONUTIL_CLAMPSI_TEST 1
#define VI100_COMMONUTIL_GETACQTIME_TEST 1
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
#define VI100_COMMONUTIL_ACTIVESETTLECONTROL_TEST 1
#endif

using namespace LTXC::VI100_SUP_LIB;

static constexpr double DOUBLE_MAX = std::numeric_limits<double>::max();

namespace {
    double Higher(double val) {
        return std::nextafter(val, DOUBLE_MAX);
    }

    double Lower(double val) {
        return std::nextafter(val, -DOUBLE_MAX);
    }
}

#if VI100_COMMONUTIL_HWFVRANGEINFO_TEST
TEST(HwFVRangeInfoTest)
{
    struct {
        double userValue; // [in] user value
        bool valid;       // [out] valid Hw
        unsigned rng;     // [out] expected FCM_CSR:FV_RNG
        double promoted;  // [out] expected promoted range
    } const testFVPatterns[] = {
        {0.0                  , true, 0,   2.5},
        {1.5                  , true, 0,   2.5},
        {Higher(2.5)          , true, 0,   2.5},
        {-1.25                , true, 0,   2.5},
        {-2.15                , true, 0,   2.5},
        {-Higher(2.5)         , true, 0,   2.5},
        {Higher(Higher(2.5))  , true, 1,   5.0},
        {4.0                  , true, 1,   5.0},
        {Higher(5.0)          , true, 1,   5.0},
        {-Higher(Higher(2.5)) , true, 1,   5.0},
        {-3.25                , true, 1,   5.0},
        {-Higher(5.0)         , true, 1,   5.0},
        {Higher(Higher(5.0))  , true, 2,  10.0},
        {7.5                  , true, 2,  10.0},
        {Higher(10.0)         , true, 2,  10.0},
        {-Higher(Higher(5.0)) , true, 2,  10.0},
        {-9.0                 , true, 2,  10.0},
        {-Higher(10.0)        , true, 2,  10.0},
        {Higher(Higher(10.0)) , true, 3,  25.0},
        {12.5                 , true, 3,  25.0},
        {Higher(25.0)         , true, 3,  25.0},
        {-Higher(Higher(10.0)), true, 3,  25.0},
        {-20.5                , true, 3,  25.0},
        {-Higher(25.0)        , true, 3,  25.0},
        {Higher(Higher(25.0)) , true, 4,  50.0},
        {30.0                 , true, 4,  50.0},
        {Higher(50.0)         , true, 4,  50.0},
        {-Higher(Higher(25.0)), true, 4,  50.0},
        {-40.75               , true, 4,  50.0},
        {-Higher(50.0)        , true, 4,  50.0},
        {Higher(Higher(50.0)) , true, 5, 100.0},
        {75.5                 , true, 5, 100.0},
        {Higher(100.0)        , true, 5, 100.0},
        {-Higher(Higher(50.0)), true, 5, 100.0},
        {-75.0                , true, 5, 100.0},
        {-Higher(100.0)       , true, 5, 100.0},
    };

    for (auto testFVPattern: testFVPatterns) {
        HwFVRangeInfo info(testFVPattern.userValue);
        VERBOSE(fprintf(stdout, "userValue: %f\n", testFVPattern.userValue));

        CHECK_EQUAL( testFVPattern.valid, info.IsValid());
        CHECK_EQUAL(!testFVPattern.valid, info.IsInvalid());

        // debug
        VERBOSE(fprintf(stdout, "info.GetIndex(): %d, testFVPattern.rng: %d\n",
                info.GetIndex(), testFVPattern.rng));
        CHECK_EQUAL(true, info.GetIndex() == testFVPattern.rng);

        // debug
        fprintf(stdout, "[debug] info.GetRange(): %f, testFVPattern.promoted: %f\n",
                info.GetRange(), testFVPattern.promoted);
        CHECK_EQUAL(true, info.GetRange() == testFVPattern.promoted);
    }
}
#endif // VI100_COMMONUTIL_HWFVRANGEINFO_TEST

#if VI100_COMMONUTIL_HWMVRANGEINFO_TEST
TEST(HwMVRangeInfoTest)
{
    auto &DIG_MV_DATA_DATA_LSB_arr = LTXC::PHX_VI100::SEG1::VIC::DIG_MV_DATA_DATA_LSB_arr;

    struct {
        double userValue; // [in] user value
        bool valid;       // [out] valid Hw
        unsigned rng;     // [out] expected FCM_CSR:MV_RNG
        double promoted;  // [out] expected promoted range
        double lsb;       // [out] expected DIG_MV_DATA:LSB
        std::vector<std::pair<double, int> > samples; // [out] expected measured samples
    } const testMVPatterns[] = {
        { 1.0, true, 0, 1.25, DIG_MV_DATA_DATA_LSB_arr[0],
            {{0.0  , int(0.0   / DIG_MV_DATA_DATA_LSB_arr[0])},
             {1.0  , int(1.0   / DIG_MV_DATA_DATA_LSB_arr[0])},
             {1.25 , int(1.25  / DIG_MV_DATA_DATA_LSB_arr[0])},
             {-0.5 , int(-0.5  / DIG_MV_DATA_DATA_LSB_arr[0])},
             {-1.25, int(-1.25 / DIG_MV_DATA_DATA_LSB_arr[0])}}},
        { 2.0, true, 1,  2.5, LTXC::PHX_VI100::SEG1::VIC::DIG_MV_DATA_DATA_LSB_arr[1],
            {{1.25 + EPSILON   , int((1.25 + EPSILON)  / DIG_MV_DATA_DATA_LSB_arr[1])},
             {2.0              , int(2.0               / DIG_MV_DATA_DATA_LSB_arr[1])},
             {2.5              , int(2.5               / DIG_MV_DATA_DATA_LSB_arr[1])},
             {-(1.25 + EPSILON), int(-(1.25 + EPSILON) / DIG_MV_DATA_DATA_LSB_arr[1])},
             {-2.15            , int(-2.15             / DIG_MV_DATA_DATA_LSB_arr[1])},
             {-2.5             , int(-2.5              / DIG_MV_DATA_DATA_LSB_arr[1])}}},
        { 3.0, true, 2,  5.0, LTXC::PHX_VI100::SEG1::VIC::DIG_MV_DATA_DATA_LSB_arr[2],
            {{2.5 + EPSILON   , int((2.5 + EPSILON)  / DIG_MV_DATA_DATA_LSB_arr[2])},
             {4.0             , int(4.0              / DIG_MV_DATA_DATA_LSB_arr[2])},
             {5.0             , int(5.0              / DIG_MV_DATA_DATA_LSB_arr[2])},
             {-(2.5 + EPSILON), int(-(2.5 + EPSILON) / DIG_MV_DATA_DATA_LSB_arr[2])},
             {-3.25           , int(-3.25            / DIG_MV_DATA_DATA_LSB_arr[2])},
             {-5.0            , int(-5.0             / DIG_MV_DATA_DATA_LSB_arr[2])}}},
        { 8.0, true, 3, 10.0, LTXC::PHX_VI100::SEG1::VIC::DIG_MV_DATA_DATA_LSB_arr[3],
            {{5.0 + EPSILON   , int((5.0 + EPSILON)  / DIG_MV_DATA_DATA_LSB_arr[3])},
             {7.5             , int(7.5              / DIG_MV_DATA_DATA_LSB_arr[3])},
             {10.0            , int(10.0             / DIG_MV_DATA_DATA_LSB_arr[3])},
             {-(5.0 + EPSILON), int(-(5.0 + EPSILON) / DIG_MV_DATA_DATA_LSB_arr[3])},
             {-9.0            , int(-9.0             / DIG_MV_DATA_DATA_LSB_arr[3])},
             {-10.0           , int(-10.0            / DIG_MV_DATA_DATA_LSB_arr[3])}}},
        {20.0, true, 4, 25.0, LTXC::PHX_VI100::SEG1::VIC::DIG_MV_DATA_DATA_LSB_arr[4],
            {{10.0 + EPSILON   , int((10.0 + EPSILON)  / DIG_MV_DATA_DATA_LSB_arr[4])},
             {12.5             , int(12.5              / DIG_MV_DATA_DATA_LSB_arr[4])},
             {25.0             , int(25.0              / DIG_MV_DATA_DATA_LSB_arr[4])},
             {-(10.0 + EPSILON), int(-(10.0 + EPSILON) / DIG_MV_DATA_DATA_LSB_arr[4])},
             {-20.5            , int(-20.5             / DIG_MV_DATA_DATA_LSB_arr[4])},
             {-25.0            , int(-25.0             / DIG_MV_DATA_DATA_LSB_arr[4])}}},
        {40.0, true, 5, 50.0, LTXC::PHX_VI100::SEG1::VIC::DIG_MV_DATA_DATA_LSB_arr[5],
            {{25.0 + EPSILON   , int((25.0 + EPSILON)   / DIG_MV_DATA_DATA_LSB_arr[5])},
             {30.0             , int(30.0               / DIG_MV_DATA_DATA_LSB_arr[5])},
             {50.0             , int(50.0               / DIG_MV_DATA_DATA_LSB_arr[5])},
             {-(25.0 + EPSILON), int(-(25.0 + EPSILON)  / DIG_MV_DATA_DATA_LSB_arr[5])},
             {-40.75           , int(-40.75             / DIG_MV_DATA_DATA_LSB_arr[5])},
             {-50.0            , int(-50.0              / DIG_MV_DATA_DATA_LSB_arr[5])}}},
        {80.0, true, 6, 100.0, LTXC::PHX_VI100::SEG1::VIC::DIG_MV_DATA_DATA_LSB_arr[6],
            {{50.0 + EPSILON   , int((50.0 + EPSILON)  / DIG_MV_DATA_DATA_LSB_arr[6])},
             {75.5             , int(75.5              / DIG_MV_DATA_DATA_LSB_arr[6])},
             {100.0            , int(100.0             / DIG_MV_DATA_DATA_LSB_arr[6])},
             {-(50.0 + EPSILON), int(-(50.0 + EPSILON) / DIG_MV_DATA_DATA_LSB_arr[6])},
             {-75.0            , int(-75.0             / DIG_MV_DATA_DATA_LSB_arr[6])},
             {-100.0           , int(-100.0            / DIG_MV_DATA_DATA_LSB_arr[6])}}},
    };

    for (auto testMVPattern: testMVPatterns) {
        HwMVRangeInfo info(testMVPattern.userValue);
        VERBOSE(fprintf(stdout, "userValue: %f\n", testMVPattern.userValue));

        CHECK_EQUAL( testMVPattern.valid, info.IsValid());
        CHECK_EQUAL(!testMVPattern.valid, info.IsInvalid());
        CHECK_EQUAL(true, info.GetIndex() == testMVPattern.rng);
        CHECK_EQUAL(true, info.GetLSB()   == testMVPattern.lsb);
        CHECK_EQUAL(true, info.GetRange() == testMVPattern.promoted);

        // floating-point computing difference should be less then LSB
        for (auto sample: testMVPattern.samples) {
            int maskExpected = sample.second & info.DefaultMask;
            int intConverted = info.ConvertDouble2Int(sample.first);
            double fltConverted = info.ConvertInt2Double(sample.second);

            // debug
            fprintf(stdout, "[debug]    compare: {0x%X, 0x%X}\n", maskExpected, intConverted);
            CHECK_CLOSE(maskExpected, intConverted, info.GetLSB());

            // debug
            fprintf(stdout, "[debug]    compare: {%.*f, %.*f}\n",
                    DECIMAL_DIG, sample.first, DECIMAL_DIG, fltConverted);
            CHECK_CLOSE(sample.first, fltConverted, info.GetLSB());
        }
    }
}
#endif // VI100_COMMONUTIL_HWMVRANGEINFO_TEST

#if VI100_COMMONUTIL_HWMVDRANGEINFO_TEST
TEST(HwMVDRangeInfoTest)
{
    auto &DIG_MV_DATA_DATA_LSB_arr = LTXC::PHX_VI100::SEG1::VIC::DIG_MV_DATA_DATA_LSB_arr;

    struct {
        double userValue;     // [in] user value
        VIAccuracyS accuracy; // [in] accuracy
        bool valid;       // [out] valid Hw
        unsigned rng;     // [out] expected FCM_CSR:MVD_RNG
        double promoted;  // [out] expected promoted range
        double lsb;       // [out] expected DIG_MV_DATA:LSB
        std::vector<std::pair<double, int> > samples; // [out] expected measured samples
    } const testMVDPatterns[] = {
        { 1.0, VI_ACCURACY_HIGH, true, 0, 3.0, DIG_MV_DATA_DATA_LSB_arr[7],
            {{0.0  , int(0.0 / DIG_MV_DATA_DATA_LSB_arr[7])},
             {1.0  , int(1.0 / DIG_MV_DATA_DATA_LSB_arr[7])},
             {3.0  , int(3.0 / DIG_MV_DATA_DATA_LSB_arr[7])}}},
        { 3.0, VI_ACCURACY_LOW, true, 1, 3.0, LTXC::PHX_VI100::SEG1::VIC::DIG_MV_DATA_DATA_LSB_arr[8],
            {{Higher(1.25)     , int(Higher(1.25)  / DIG_MV_DATA_DATA_LSB_arr[8])},
             {2.0              , int(2.0           / DIG_MV_DATA_DATA_LSB_arr[8])},
             {2.5              , int(2.5           / DIG_MV_DATA_DATA_LSB_arr[8])},
             {-Higher(1.25)    , int(-Higher(1.25) / DIG_MV_DATA_DATA_LSB_arr[8])},
             {-2.15            , int(-2.15         / DIG_MV_DATA_DATA_LSB_arr[8])},
             {-2.5             , int(-2.5          / DIG_MV_DATA_DATA_LSB_arr[8])}}},
        { 6.0, VI_ACCURACY_LOW, true, 2, 6.0, LTXC::PHX_VI100::SEG1::VIC::DIG_MV_DATA_DATA_LSB_arr[9],
            {{Higher(2.5)     , int(Higher(2.5)  / DIG_MV_DATA_DATA_LSB_arr[9])},
             {4.0             , int(4.0          / DIG_MV_DATA_DATA_LSB_arr[9])},
             {5.0             , int(5.0          / DIG_MV_DATA_DATA_LSB_arr[9])},
             {-Higher(2.5)    , int(-Higher(2.5) / DIG_MV_DATA_DATA_LSB_arr[9])},
             {-3.25           , int(-3.25        / DIG_MV_DATA_DATA_LSB_arr[9])},
             {-5.0            , int(-5.0         / DIG_MV_DATA_DATA_LSB_arr[9])}}},
    };

    for (auto testMVDPattern: testMVDPatterns) {
        HwMVDRangeInfo info(testMVDPattern.userValue, testMVDPattern.accuracy);
        VERBOSE(fprintf(stdout, "userValue: %f, accuracy: %s\n",
                        testMVDPattern.userValue,
                        (testMVDPattern.accuracy == VI_ACCURACY_HIGH)? "VI_ACCURACY_HIGH": "VI_ACCURACY_LOW"));

        CHECK_EQUAL( testMVDPattern.valid, info.IsValid());
        CHECK_EQUAL(!testMVDPattern.valid, info.IsInvalid());
        CHECK_EQUAL(true, info.GetIndex() == testMVDPattern.rng);
        CHECK_EQUAL(true, info.GetLSB()   == testMVDPattern.lsb);
        CHECK_EQUAL(true, info.GetRange() == testMVDPattern.promoted);

        // floating-point computing difference should be less then LSB
        for (auto sample: testMVDPattern.samples) {
            int maskExpected = sample.second & info.DefaultMask;
            int intConverted = info.ConvertDouble2Int(sample.first);
            double fltConverted = info.ConvertInt2Double(sample.second);

            // debug
            fprintf(stdout, "[debug]    compare: {0x%X, 0x%X}\n", maskExpected, intConverted);
            CHECK_CLOSE(maskExpected, intConverted, info.GetLSB());

            // debug
            fprintf(stdout, "[debug]    compare: {%.*f, %.*f}\n",
                    DECIMAL_DIG, sample.first, DECIMAL_DIG, fltConverted);
            CHECK_CLOSE(sample.first, fltConverted, info.GetLSB());
        }
    }
}
#endif // VI100_COMMONUTIL_HWMVDRANGEINFO_TEST

#if VI100_COMMONUTIL_HWMIRANGEINFO_TEST
TEST(HwMIRangeInfoTest)
{
    auto &DIG_MI_DATA_DATA_LSB_arr = LTXC::PHX_VI100::SEG1::VIC::DIG_MI_DATA_DATA_LSB_arr;

    struct {
        double userValue; // [in] user value
        bool valid;       // [out] valid Hw
        unsigned rng;     // [out] expected FCM_CSR:IRNG
        double promoted;  // [out] expected promoted range
        double lsb;       // [out] expected DIG_MI_DATA:LSB
        std::vector<std::pair<double, int> > samples; // [out] expected measured samples
    } const testIPatterns[] = {
        { 450.0e-9, true, 0, 500.0e-9, DIG_MI_DATA_DATA_LSB_arr[0],
            {{EPSILON  , int(EPSILON   / DIG_MI_DATA_DATA_LSB_arr[0])},
             {250.0e-9 , int(250.0e-9  / DIG_MI_DATA_DATA_LSB_arr[0])},
             {500.0e-9 , int(500.0e-9  / DIG_MI_DATA_DATA_LSB_arr[0])},
             {-EPSILON , int(-EPSILON  / DIG_MI_DATA_DATA_LSB_arr[0])},
             {-125.0e-9, int(-125.0e-9 / DIG_MI_DATA_DATA_LSB_arr[0])},
             {-500.0e-9, int(-500.0e-9 / DIG_MI_DATA_DATA_LSB_arr[0])}}},
        {   4.5e-6, true, 1,   5.0e-6, DIG_MI_DATA_DATA_LSB_arr[1],
            {{500.0e-9 + EPSILON   , int((500.0e-9 + EPSILON)  / DIG_MI_DATA_DATA_LSB_arr[1])},
             {1.0e-6               , int(1.0e-6                / DIG_MI_DATA_DATA_LSB_arr[1])},
             {5.0e-6               , int(5.0e-6                / DIG_MI_DATA_DATA_LSB_arr[1])},
             {-(500.0e-9 + EPSILON), int(-(500.0e-9 + EPSILON) / DIG_MI_DATA_DATA_LSB_arr[1])},
             {-4.0e-6              , int(-4.0e-6               / DIG_MI_DATA_DATA_LSB_arr[1])},
             {-5.0e-6              , int(-5.0e-6               / DIG_MI_DATA_DATA_LSB_arr[1])}}},
        {  45.0e-6, true, 2,  50.0e-6, DIG_MI_DATA_DATA_LSB_arr[2],
            {{5.0e-6 + EPSILON   , int((5.0e-6 + EPSILON)  / DIG_MI_DATA_DATA_LSB_arr[2])},
             {10.0e-6            , int(10.0e-6             / DIG_MI_DATA_DATA_LSB_arr[2])},
             {50.0e-6            , int(50.0e-6             / DIG_MI_DATA_DATA_LSB_arr[2])},
             {-(5.0e-6 + EPSILON), int(-(5.0e-6 + EPSILON) / DIG_MI_DATA_DATA_LSB_arr[2])},
             {-40.0e-6           , int(-40.0e-6             / DIG_MI_DATA_DATA_LSB_arr[2])},
             {-50.0e-6           , int(-50.0e-6            / DIG_MI_DATA_DATA_LSB_arr[2])}}},
        { 450.0e-6, true, 3, 500.0e-6, DIG_MI_DATA_DATA_LSB_arr[3],
            {{50.0e-6 + EPSILON   , int((50.0e-6 + EPSILON)  / DIG_MI_DATA_DATA_LSB_arr[3])},
             {100.0e-6            , int(100.0e-6             / DIG_MI_DATA_DATA_LSB_arr[3])},
             {500.0e-6            , int(500.0e-6             / DIG_MI_DATA_DATA_LSB_arr[3])},
             {-(50.0e-6 + EPSILON), int(-(50.0e-6 + EPSILON) / DIG_MI_DATA_DATA_LSB_arr[3])},
             {-400.0e-6           , int(-400.0e-6            / DIG_MI_DATA_DATA_LSB_arr[3])},
             {-500.0e-6           , int(-500.0e-6            / DIG_MI_DATA_DATA_LSB_arr[3])}}},
        {   4.5e-3, true, 4,   5.0e-3, DIG_MI_DATA_DATA_LSB_arr[4],
            {{500.0e-6 + EPSILON   , int((500.0e-6 + EPSILON)  / DIG_MI_DATA_DATA_LSB_arr[4])},
             {1.0e-3               , int(1.0e-3                / DIG_MI_DATA_DATA_LSB_arr[4])},
             {5.0e-3               , int(5.0e-3                / DIG_MI_DATA_DATA_LSB_arr[4])},
             {-(500.0e-6 + EPSILON), int(-(500.0e-6 + EPSILON) / DIG_MI_DATA_DATA_LSB_arr[4])},
             {-4.0e-3              , int(-4.0e-3               / DIG_MI_DATA_DATA_LSB_arr[4])},
             {-5.0e-3              , int(-5.0e-3               / DIG_MI_DATA_DATA_LSB_arr[4])}}},
        {  45.0e-3, true, 5,  50.0e-3, DIG_MI_DATA_DATA_LSB_arr[5],
            {{5.0e-3 + EPSILON   , int((5.0e-3 + EPSILON)  / DIG_MI_DATA_DATA_LSB_arr[5])},
             {10.0e-3            , int(10.0e-3             / DIG_MI_DATA_DATA_LSB_arr[5])},
             {50.0e-3            , int(50.0e-3             / DIG_MI_DATA_DATA_LSB_arr[5])},
             {-(5.0e-3 + EPSILON), int(-(5.0e-3 + EPSILON) / DIG_MI_DATA_DATA_LSB_arr[5])},
             {-40.0e-3           , int(-40.0e-3            / DIG_MI_DATA_DATA_LSB_arr[5])},
             {-50.0e-3           , int(-50.0e-3            / DIG_MI_DATA_DATA_LSB_arr[5])}}},
        { 450.0e-3, true, 6, 500.0e-3, DIG_MI_DATA_DATA_LSB_arr[6],
            {{50.0e-3 + EPSILON   , int((50.0e-3 + EPSILON)  / DIG_MI_DATA_DATA_LSB_arr[6])},
             {100.0e-3            , int(100.0e-3             / DIG_MI_DATA_DATA_LSB_arr[6])},
             {500.0e-3            , int(500.0e-3             / DIG_MI_DATA_DATA_LSB_arr[6])},
             {-(50.0e-3 + EPSILON), int(-(50.0e-3 + EPSILON) / DIG_MI_DATA_DATA_LSB_arr[6])},
             {-400.0e-3           , int(-400.0e-3            / DIG_MI_DATA_DATA_LSB_arr[6])},
             {-500.0e-3           , int(-500.0e-3            / DIG_MI_DATA_DATA_LSB_arr[6])}}},
    };

    for (auto testIPattern: testIPatterns) {
        HwMIRangeInfo info(testIPattern.userValue);
        VERBOSE(fprintf(stdout, "userValue: %f\n", testIPattern.userValue));

        CHECK_EQUAL( testIPattern.valid, info.IsValid());
        CHECK_EQUAL(!testIPattern.valid, info.IsInvalid());
        CHECK_EQUAL(true, info.GetIndex() == testIPattern.rng);
        CHECK_EQUAL(true, info.GetLSB()   == testIPattern.lsb);
        CHECK_EQUAL(true, info.GetRange() == testIPattern.promoted);
        CHECK_EQUAL(true, info.GetGangFactor() == 1);
        CHECK_EQUAL(true, info.GetGangRange() == info.GetRange());

        for (unsigned gang = 2; gang < 5; ++gang) {
            HwMIRangeInfo infoGanged(testIPattern.userValue, gang);

            CHECK_EQUAL(true, infoGanged.GetGangFactor() == gang);
            CHECK_EQUAL(true, infoGanged.GetGangRange() == (infoGanged.GetRange() * gang));
        }

        // floating-point computing difference should be less then LSB
        for (auto sample: testIPattern.samples) {
            int maskExpected = sample.second & info.DefaultMask;
            int intConverted = info.ConvertDouble2Int(sample.first);
            double fltConverted = info.ConvertInt2Double(sample.second);

            // debug
            fprintf(stdout, "[debug]    compare: {0x%X, 0x%X}\n", maskExpected, intConverted);
            CHECK_CLOSE(maskExpected, intConverted, info.GetLSB());

            // debug
            fprintf(stdout, "[debug]    compare: {%.*f, %.*f}\n",
                    DECIMAL_DIG, sample.first, DECIMAL_DIG, fltConverted);
            CHECK_CLOSE(sample.first, fltConverted, info.GetLSB());
        }
    }
}
#endif // VI100_COMMONUTIL_HWMIRANGEINFO_TEST

#if VI100_COMMONUTIL_GETIRNGINDEX_TEST
TEST(GetIrngIndexTest)
{
    struct {
        double Range; // [in] user IRange
        uint32_t Index;  // [out] expected index
    } const TestValues[] = {
        { Lower(500e-9)         , 0},
        { 500e-9                , 0},
        { Higher(500e-9)        , 0},
        { Higher(Higher(500e-9)), 1},
        { (500e-9 + 5e-6) / 2   , 1},
        { Lower(5e-6)           , 1},
        { 5e-6                  , 1},
        { Higher(5e-6)          , 1},
        { Higher(Higher(5e-6))  , 2},
        { (5e-6 + 50e-6) / 2    , 2},
        { Lower(50e-6)          , 2},
        { 50e-6                 , 2},
        { Higher(50e-6)         , 2},
        { Higher(Higher(50e-6)) , 3},
        { (50e-6 + 500e-6) / 2  , 3},
        { Lower(500e-6)         , 3},
        { 500e-6                , 3},
        { Higher(500e-6)        , 3},
        { Higher(Higher(500e-6)), 4},
        { (500e-6 + 5e-3) / 2   , 4},
        { Lower(5e-3)           , 4},
        { 5e-3                  , 4},
        { Higher(5e-3)          , 4},
        { Higher(Higher(5e-3))  , 5},
        { (5e-3 + 50e-3) / 2    , 5},
        { Lower(50e-3)          , 5},
        { 50e-3                 , 5},
        { Higher(50e-3)         , 5},
        { Higher(Higher(50e-3)) , 6},
        { (50e-3 + 500e-3) / 2  , 6},
        { Lower(500e-3)         , 6},
        { 500e-3                , 6},
        { Higher(500e-3)        , 6},
        { Higher(Higher(500e-3)), 6},
    };

    for(auto TestValue: TestValues) 
    {
        for(double Factor = 1.0; Factor < 5; ++Factor)
        {
            uint32_t Index = GetIrngIndex(TestValue.Range * Factor, Factor);
            CHECK_EQUAL(true, Index == TestValue.Index);
        }
    }
}
#endif // VI100_COMMONUTIL_GETIRNGINDEX_TEST

#if VI100_COMMONUTIL_CLAMPSV_TEST
TEST(ClampsVTest)
{
    double constexpr COERCION_RATIO(1.0025);
    double constexpr COERCION_OFFSET(0.25);
    uint32_t constexpr VCL_REF_HI_LO(0x3fff);
    double constexpr VCL_REF_HI_LSB(6.424753e-3);
    double constexpr VCL_REF_LO_LSB(-VCL_REF_HI_LSB);

    struct {
        double Value; // [in] test value
        double AdjustedVMax; // [out] expected adjusted VMax
        double AdjustedVMin; // [out] expected adjusted VMin
    } const TestValues[] = {
        {   0.0, COERCION_RATIO * (  0.0) + COERCION_OFFSET,  COERCION_RATIO * (  0.0) - COERCION_OFFSET},
        {   1.0, COERCION_RATIO * (  1.0) + COERCION_OFFSET,  COERCION_RATIO * (  1.0) - COERCION_OFFSET},
        {   1.5, COERCION_RATIO * (  1.5) + COERCION_OFFSET,  COERCION_RATIO * (  1.5) - COERCION_OFFSET},
        {   5.0, COERCION_RATIO * (  5.0) + COERCION_OFFSET,  COERCION_RATIO * (  5.0) - COERCION_OFFSET},
        {  15.0, COERCION_RATIO * ( 15.0) + COERCION_OFFSET,  COERCION_RATIO * ( 15.0) - COERCION_OFFSET},
        {  45.0, COERCION_RATIO * ( 45.0) + COERCION_OFFSET,  COERCION_RATIO * ( 45.0) - COERCION_OFFSET},
        { 100.0, COERCION_RATIO * (100.0) + COERCION_OFFSET,  COERCION_RATIO * (100.0) - COERCION_OFFSET},
        {  -1.0, COERCION_RATIO * ( -1.0) + COERCION_OFFSET,  COERCION_RATIO * ( -1.0) - COERCION_OFFSET},
        {  -1.5, COERCION_RATIO * ( -1.5) + COERCION_OFFSET,  COERCION_RATIO * ( -1.5) - COERCION_OFFSET},
        {  -5.0, COERCION_RATIO * ( -5.0) + COERCION_OFFSET,  COERCION_RATIO * ( -5.0) - COERCION_OFFSET},
        { -15.0, COERCION_RATIO * (-15.0) + COERCION_OFFSET,  COERCION_RATIO * (-15.0) - COERCION_OFFSET},
        { -45.0, COERCION_RATIO * (-45.0) + COERCION_OFFSET,  COERCION_RATIO * (-45.0) - COERCION_OFFSET},
    };

    for(auto TestValue: TestValues) 
    {
        uint32_t VCLHi = (uint32_t)llround(TestValue.AdjustedVMax / VCL_REF_HI_LSB);
        uint32_t VCLLo = (uint32_t)llround(TestValue.AdjustedVMin / VCL_REF_LO_LSB);
        uint32_t VCLHiExpected = (VCLHi < VCL_REF_HI_LO)? VCLHi: VCL_REF_HI_LO;
        uint32_t VCLLoExpected = (VCLLo < VCL_REF_HI_LO)? VCLLo: VCL_REF_HI_LO;

        double AdjustedVMax = ClampsV::GetAdjustedClampVmax(TestValue.Value);
        double AdjustedVMin = ClampsV::GetAdjustedClampVmin(TestValue.Value);
        double UnadjustedVMax = ClampsV::GetUnadjustedClampVmax(AdjustedVMax);
        double UnadjustedVMin = ClampsV::GetUnadjustedClampVmin(AdjustedVMin);
        uint32_t VCLHi1 = ClampsV::CalVclHiDac(AdjustedVMax);
        uint32_t VCLLo1 = ClampsV::CalVclLoDac(AdjustedVMin);
        uint32_t VCLHi2 = ClampsV::GetVclHi(TestValue.Value);
        uint32_t VCLLo2 = ClampsV::GetVclLo(TestValue.Value);
#if 0
        // debug
        fprintf(stdout, "[debug] TestValue : [%f, %f, %f]\n"
                        "[debug] Adjusted  : [%f, %f]\n"
                        "[debug] Unadjusted: [%f, %f]\n"
                        "[debug] VCL: [%d, %d] [%d, %d] [%d, %d]\n",
                TestValue.Value, TestValue.AdjustedVMax, TestValue.AdjustedVMin,
                AdjustedVMax, AdjustedVMin, UnadjustedVMax, UnadjustedVMin,
                VCLHiExpected, VCLLoExpected, VCLHi1, VCLLo1, VCLHi2, VCLLo2);
#endif
        CHECK_EQUAL(true, AdjustedVMax == TestValue.AdjustedVMax);
        CHECK_EQUAL(true, AdjustedVMin == TestValue.AdjustedVMin);
        CHECK_EQUAL(true, UnadjustedVMax == (TestValue.Value < 0? 0.0: TestValue.Value));
        CHECK_EQUAL(true, UnadjustedVMin == (TestValue.Value > 0? 0.0: TestValue.Value));
        CHECK_EQUAL(true, VCLHi1 == VCLHiExpected);
        CHECK_EQUAL(true, VCLLo1 == VCLLoExpected);
        CHECK_EQUAL(true, VCLHi1 == VCLHi2);
        CHECK_EQUAL(true, VCLLo1 == VCLLo2);
    }
}
#endif // VI100_COMMONUTIL_CLAMPSV_TEST

#if VI100_COMMONUTIL_CLAMPSI_TEST
TEST(ClampsITest)
{
    double constexpr COERCION_MIN_RATIO(0.04);
    double constexpr COERCION_RATIO(1.0025);
    double constexpr COERCION_OFFSET[] = { 0.040, 0.008, 0.004, 0.004, 0.004, 0.004, 0.004 }; // for each range

    struct {
        unsigned IRangeIndex; // [in] IRange index
        double IRange; // [in] test IRange
        double IClampAdjustedCriticalMax; // [in] IClamp adjusted max critical value
        double IClampAdjustedCriticalMin; // [in] IClamp adjusted min critical value
        double IClampUnadjustedCriticalMax; // [in] IClamp unadjusted max critical value
        double IClampUnadjustedCriticalMin; // [in] IClamp unadjusted min critical value
    } TestValues[] = {
        {
            0,
            500e-9,
            (COERCION_MIN_RATIO - COERCION_OFFSET[0]) / COERCION_RATIO * 500e-9,
          - (COERCION_MIN_RATIO - COERCION_OFFSET[0]) / COERCION_RATIO * 500e-9,
            VI100_ICLAMPS_COERCION_OFFSET[0] * 500e-9,
          - VI100_ICLAMPS_COERCION_OFFSET[0] * 500e-9,
        },
        {
            1,
            5e-6,
            (COERCION_MIN_RATIO - COERCION_OFFSET[1]) / COERCION_RATIO * 5e-6,
          - (COERCION_MIN_RATIO - COERCION_OFFSET[1]) / COERCION_RATIO * 5e-6,
            VI100_ICLAMPS_COERCION_OFFSET[1] * 5e-6,
          - VI100_ICLAMPS_COERCION_OFFSET[1] * 5e-6,
        },
        {
            2,
            50e-6,
            (COERCION_MIN_RATIO - COERCION_OFFSET[2]) / COERCION_RATIO * 50e-6,
          - (COERCION_MIN_RATIO - COERCION_OFFSET[2]) / COERCION_RATIO * 50e-6,
            VI100_ICLAMPS_COERCION_OFFSET[2] * 50e-6,
          - VI100_ICLAMPS_COERCION_OFFSET[2] * 50e-6,
        },
        {
            3,
            500e-6,
            (COERCION_MIN_RATIO - COERCION_OFFSET[3]) / COERCION_RATIO * 500e-6,
          - (COERCION_MIN_RATIO - COERCION_OFFSET[3]) / COERCION_RATIO * 500e-6,
            VI100_ICLAMPS_COERCION_OFFSET[3] * 500e-6,
          - VI100_ICLAMPS_COERCION_OFFSET[3] * 500e-6,
        },
        {
            4,
            5e-3,
            (COERCION_MIN_RATIO - COERCION_OFFSET[4]) / COERCION_RATIO * 5e-3,
          - (COERCION_MIN_RATIO - COERCION_OFFSET[4]) / COERCION_RATIO * 5e-3,
            VI100_ICLAMPS_COERCION_OFFSET[4] * 5e-3,
          - VI100_ICLAMPS_COERCION_OFFSET[4] * 5e-3,
        },
        {
            5,
            50e-3,
            (COERCION_MIN_RATIO - COERCION_OFFSET[5]) / COERCION_RATIO * 50e-3,
          - (COERCION_MIN_RATIO - COERCION_OFFSET[5]) / COERCION_RATIO * 50e-3,
            VI100_ICLAMPS_COERCION_OFFSET[5] * 50e-3,
          - VI100_ICLAMPS_COERCION_OFFSET[5] * 50e-3,
        },
        {
            6,
            500e-3,
            (COERCION_MIN_RATIO - COERCION_OFFSET[6]) / COERCION_RATIO * 500e-3,
          - (COERCION_MIN_RATIO - COERCION_OFFSET[6]) / COERCION_RATIO * 500e-3,
            VI100_ICLAMPS_COERCION_OFFSET[6] * 500e-3,
          - VI100_ICLAMPS_COERCION_OFFSET[6] * 500e-3,
        },
    };

    for(auto TestValue: TestValues) 
    {
        double ExpectedAdjustedIMax1 = COERCION_MIN_RATIO * TestValue.IRange;
        double ExpectedAdjustedIMax2 = COERCION_MIN_RATIO * TestValue.IRange;
        double ExpectedAdjustedIMax3 = COERCION_RATIO * (TestValue.IClampAdjustedCriticalMax + EPSILON) + COERCION_OFFSET[TestValue.IRangeIndex] * TestValue.IRange;
        double ExpectedAdjustedIMin1 = COERCION_RATIO * (TestValue.IClampAdjustedCriticalMin - EPSILON) - COERCION_OFFSET[TestValue.IRangeIndex] * TestValue.IRange;
        double ExpectedAdjustedIMin2 = - COERCION_MIN_RATIO * TestValue.IRange;
        double ExpectedAdjustedIMin3 = - COERCION_MIN_RATIO * TestValue.IRange;
        double ExpectedUnadjustedIMax1 = 0.0;
        double ExpectedUnadjustedIMax2 = 0.0;
        double ExpectedUnadjustedIMax3 = EPSILON / COERCION_RATIO;
        double ExpectedUnadjustedIMin1 =  - EPSILON / COERCION_RATIO;
        double ExpectedUnadjustedIMin2 =  - EPSILON / COERCION_RATIO;
        double ExpectedUnadjustedIMin3 = 0.0;
        double ExpectedUnadjustedIMax21 = ExpectedUnadjustedIMax1;
        double ExpectedUnadjustedIMax22 = ExpectedUnadjustedIMax2;
        double ExpectedUnadjustedIMax23 = ExpectedUnadjustedIMax3;
        double ExpectedUnadjustedIMin21 = ExpectedUnadjustedIMin1;
        double ExpectedUnadjustedIMin22 = ExpectedUnadjustedIMin2;
        double ExpectedUnadjustedIMin23 = ExpectedUnadjustedIMin3;
        const size_t rngIndex(GetIrngIndex(TestValue.IRange, 1.0));
        uint32_t ExpectedICLSrc1 = static_cast<uint32_t>(lround(ExpectedAdjustedIMax1 / LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB_arr[rngIndex]));
        uint32_t ExpectedICLSrc2 = static_cast<uint32_t>(lround(ExpectedAdjustedIMax2 / LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB_arr[rngIndex]));
        uint32_t ExpectedICLSrc3 = static_cast<uint32_t>(lround(ExpectedAdjustedIMax3 / LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SRC_LSB_arr[rngIndex]));
        uint32_t ExpectedICLSnk1 = static_cast<uint32_t>(lround(ExpectedAdjustedIMin1 / LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB_arr[rngIndex]));
        uint32_t ExpectedICLSnk2 = static_cast<uint32_t>(lround(ExpectedAdjustedIMin2 / LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB_arr[rngIndex]));
        uint32_t ExpectedICLSnk3 = static_cast<uint32_t>(lround(ExpectedAdjustedIMin3 / LTXC::PHX_VI100::SEG1::VIC::ICL_REF_SNK_LSB_arr[rngIndex]));

        double AdjustedIMax1 = ClampsI::GetAdjustedClampImax(TestValue.IClampAdjustedCriticalMax - EPSILON, TestValue.IRange);
        double AdjustedIMax2 = ClampsI::GetAdjustedClampImax(TestValue.IClampAdjustedCriticalMax          , TestValue.IRange);
        double AdjustedIMax3 = ClampsI::GetAdjustedClampImax(TestValue.IClampAdjustedCriticalMax + EPSILON, TestValue.IRange);
        double AdjustedIMin1 = ClampsI::GetAdjustedClampImin(TestValue.IClampAdjustedCriticalMin - EPSILON, TestValue.IRange);
        double AdjustedIMin2 = ClampsI::GetAdjustedClampImin(TestValue.IClampAdjustedCriticalMin          , TestValue.IRange);
        double AdjustedIMin3 = ClampsI::GetAdjustedClampImin(TestValue.IClampAdjustedCriticalMin + EPSILON, TestValue.IRange);

        double UnadjustedIMax1 = ClampsI::GetUnadjustedClampImax(TestValue.IClampUnadjustedCriticalMax - EPSILON, TestValue.IRange);
        double UnadjustedIMax2 = ClampsI::GetUnadjustedClampImax(TestValue.IClampUnadjustedCriticalMax          , TestValue.IRange);
        double UnadjustedIMax3 = ClampsI::GetUnadjustedClampImax(TestValue.IClampUnadjustedCriticalMax + EPSILON, TestValue.IRange);
        double UnadjustedIMin1 = ClampsI::GetUnadjustedClampImin(TestValue.IClampUnadjustedCriticalMin - EPSILON, TestValue.IRange);
        double UnadjustedIMin2 = ClampsI::GetUnadjustedClampImin(TestValue.IClampUnadjustedCriticalMin          , TestValue.IRange);
        double UnadjustedIMin3 = ClampsI::GetUnadjustedClampImin(TestValue.IClampUnadjustedCriticalMin + EPSILON, TestValue.IRange);

        double UnadjustedIMax21 = ClampsI::GetUnadjustedClampImax((TestValue.IClampUnadjustedCriticalMax - EPSILON) * 2.0, TestValue.IRange * 2.0, 2.0);
        double UnadjustedIMax22 = ClampsI::GetUnadjustedClampImax((TestValue.IClampUnadjustedCriticalMax          ) * 2.0, TestValue.IRange * 2.0, 2.0);
        double UnadjustedIMax23 = ClampsI::GetUnadjustedClampImax((TestValue.IClampUnadjustedCriticalMax + EPSILON) * 2.0, TestValue.IRange * 2.0, 2.0);
        double UnadjustedIMin21 = ClampsI::GetUnadjustedClampImin((TestValue.IClampUnadjustedCriticalMin - EPSILON) * 2.0, TestValue.IRange * 2.0, 2.0);
        double UnadjustedIMin22 = ClampsI::GetUnadjustedClampImin((TestValue.IClampUnadjustedCriticalMin          ) * 2.0, TestValue.IRange * 2.0, 2.0);
        double UnadjustedIMin23 = ClampsI::GetUnadjustedClampImin((TestValue.IClampUnadjustedCriticalMin + EPSILON) * 2.0, TestValue.IRange * 2.0, 2.0);

        uint32_t ICLSrc1 = ClampsI::GetIclSrc(TestValue.IClampAdjustedCriticalMax - EPSILON, TestValue.IRange, 1.0);
        uint32_t ICLSrc2 = ClampsI::GetIclSrc(TestValue.IClampAdjustedCriticalMax          , TestValue.IRange, 1.0);
        uint32_t ICLSrc3 = ClampsI::GetIclSrc(TestValue.IClampAdjustedCriticalMax + EPSILON, TestValue.IRange, 1.0);
        uint32_t ICLSnk1 = ClampsI::GetIclSnk(TestValue.IClampAdjustedCriticalMin - EPSILON, TestValue.IRange, 1.0);
        uint32_t ICLSnk2 = ClampsI::GetIclSnk(TestValue.IClampAdjustedCriticalMin          , TestValue.IRange, 1.0);
        uint32_t ICLSnk3 = ClampsI::GetIclSnk(TestValue.IClampAdjustedCriticalMin + EPSILON, TestValue.IRange, 1.0);
#if 0
        // debug
        fprintf(stdout, "[debug] AdjustedIMax1  : [%.*f, %.*f]\n"
                        "[debug] AdjustedIMax2  : [%.*f, %.*f]\n"
                        "[debug] AdjustedIMax3  : [%.*f, %.*f]\n"
                        "[debug] AdjustedIMin1  : [%.*f, %.*f]\n"
                        "[debug] AdjustedIMin2  : [%.*f, %.*f]\n"
                        "[debug] AdjustedIMin3  : [%.*f, %.*f]\n"
                        "[debug] UnadjustedIMax1: [%.*f, %.*f]\n"
                        "[debug] UnadjustedIMax2: [%.*f, %.*f]\n"
                        "[debug] UnadjustedIMax3: [%.*f, %.*f]\n"
                        "[debug] UnadjustedIMin1: [%.*f, %.*f]\n"
                        "[debug] UnadjustedIMin2: [%.*f, %.*f]\n"
                        "[debug] UnadjustedIMin3: [%.*f, %.*f]\n"
                        "[debug] ICLSrc1: [%d, %d]\n"
                        "[debug] ICLSrc2: [%d, %d]\n"
                        "[debug] ICLSrc3: [%d, %d]\n"
                        "[debug] ICLSnk1: [%d, %d]\n"
                        "[debug] ICLSnk2: [%d, %d]\n"
                        "[debug] ICLSnk3: [%d, %d]\n",
                        DECIMAL_DIG, ExpectedAdjustedIMax1, DECIMAL_DIG, AdjustedIMax1,
                        DECIMAL_DIG, ExpectedAdjustedIMax2, DECIMAL_DIG, AdjustedIMax2,
                        DECIMAL_DIG, ExpectedAdjustedIMax3, DECIMAL_DIG, AdjustedIMax3,
                        DECIMAL_DIG, ExpectedAdjustedIMin1, DECIMAL_DIG, AdjustedIMin1,
                        DECIMAL_DIG, ExpectedAdjustedIMin2, DECIMAL_DIG, AdjustedIMin2,
                        DECIMAL_DIG, ExpectedAdjustedIMin3, DECIMAL_DIG, AdjustedIMin3,
                        DECIMAL_DIG, ExpectedUnadjustedIMax1, DECIMAL_DIG, UnadjustedIMax1,
                        DECIMAL_DIG, ExpectedUnadjustedIMax2, DECIMAL_DIG, UnadjustedIMax2,
                        DECIMAL_DIG, ExpectedUnadjustedIMax3, DECIMAL_DIG, UnadjustedIMax3,
                        DECIMAL_DIG, ExpectedUnadjustedIMin1, DECIMAL_DIG, UnadjustedIMin1,
                        DECIMAL_DIG, ExpectedUnadjustedIMin2, DECIMAL_DIG, UnadjustedIMin2,
                        DECIMAL_DIG, ExpectedUnadjustedIMin3, DECIMAL_DIG, UnadjustedIMin3,
                        ExpectedICLSrc1, ICLSrc1,
                        ExpectedICLSrc2, ICLSrc2,
                        ExpectedICLSrc3, ICLSrc3,
                        ExpectedICLSnk1, ICLSnk1,
                        ExpectedICLSnk2, ICLSnk2,
                        ExpectedICLSnk3, ICLSnk3);
#endif
        CHECK_CLOSE(ExpectedAdjustedIMax1, AdjustedIMax1, EPSILON);
        CHECK_CLOSE(ExpectedAdjustedIMax2, AdjustedIMax2, EPSILON);
        CHECK_CLOSE(ExpectedAdjustedIMax3, AdjustedIMax3, EPSILON);
        CHECK_CLOSE(ExpectedAdjustedIMin1, AdjustedIMin1, EPSILON);
        CHECK_CLOSE(ExpectedAdjustedIMin2, AdjustedIMin2, EPSILON);
        CHECK_CLOSE(ExpectedAdjustedIMin3, AdjustedIMin3, EPSILON);
        CHECK_CLOSE(ExpectedUnadjustedIMax1, UnadjustedIMax1, EPSILON);
        CHECK_CLOSE(ExpectedUnadjustedIMax2, UnadjustedIMax2, EPSILON);
        CHECK_CLOSE(ExpectedUnadjustedIMax3, UnadjustedIMax3, EPSILON);
        CHECK_CLOSE(ExpectedUnadjustedIMin1, UnadjustedIMin1, EPSILON);
        CHECK_CLOSE(ExpectedUnadjustedIMin2, UnadjustedIMin2, EPSILON);
        CHECK_CLOSE(ExpectedUnadjustedIMin3, UnadjustedIMin3, EPSILON);
        CHECK_CLOSE(ExpectedUnadjustedIMax21, UnadjustedIMax21, EPSILON);
        CHECK_CLOSE(ExpectedUnadjustedIMax22, UnadjustedIMax22, EPSILON);
        CHECK_CLOSE(ExpectedUnadjustedIMax23, UnadjustedIMax23, EPSILON);
        CHECK_CLOSE(ExpectedUnadjustedIMin21, UnadjustedIMin21, EPSILON);
        CHECK_CLOSE(ExpectedUnadjustedIMin22, UnadjustedIMin22, EPSILON);
        CHECK_CLOSE(ExpectedUnadjustedIMin23, UnadjustedIMin23, EPSILON);
        CHECK_EQUAL(ExpectedICLSrc1, ICLSrc1);
        CHECK_EQUAL(ExpectedICLSrc2, ICLSrc2);
        CHECK_EQUAL(ExpectedICLSrc3, ICLSrc3);
        CHECK_EQUAL(ExpectedICLSnk1, ICLSnk1);
        CHECK_EQUAL(ExpectedICLSnk2, ICLSnk2);
        CHECK_EQUAL(ExpectedICLSnk3, ICLSnk3);
    }

    // negative test
    {
        double AdjustedIMax = ClampsI::GetAdjustedClampImax(500e-10, 0.0); // IRange = 0.0
        double AdjustedIMin = ClampsI::GetAdjustedClampImax(500e-8, 500e-9); // IClamp > IRange
#if 0
        // debug
        fprintf(stdout, "[debug] (negative) IRange: 0, AdjustedIMax: %.*f\n"
                        "[debug] (negative) IClamp(500e-8) > IRange(500e-9), AdjustedIMax: %.*f\n",
                DECIMAL_DIG, AdjustedIMax, DECIMAL_DIG, AdjustedIMin);
#endif
        CHECK_EQUAL(false, AdjustedIMax < 0.0);
        CHECK_EQUAL(false, AdjustedIMin < 500e-9);
    }
}
#endif // VI100_COMMONUTIL_CLAMPSI_TEST

#if VI100_COMMONUTIL_GETACQTIME_TEST
TEST(GetAcqTimeTest)
{
    PrintTestName();
    
    std::stringstream ss;

    subTestHeader("TEST1: Sample count == 1");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 1"
           << ", MeasureAverageCount: 1"
           << ", MeasureDelay: 0.5us"
           << ", ShouldConsiderOptimization: false";
        subTestHeader(ss.str());

        // act
        const double actualValue = GetAcqTime(1, 1, 0.5e-6, false, true);

        // check
        const double expectedValue = 50.5e-6;
        CHECK_CLOSE(actualValue, expectedValue, EPSILON);
    }

    subTestHeader("TEST2: Sample count > 1 and no gap between samples");
    {
        // arrange
         ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 5"
           << ", MeasureAverageCount: 50"
           << ", MeasureDelay: 250us"
           << ", ShouldConsiderOptimization: false";
        subTestHeader(ss.str());

        // act
        const double actualValue = GetAcqTime(5, 50, 250e-6, false, true);

        // check
        const double expectedValue = 1.075e-3;
        CHECK_CLOSE(actualValue, expectedValue, EPSILON);
    }

    subTestHeader("TEST3: Sample count > 1 and gap between samples");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 10"
           << ", MeasureAverageCount: 100"
           << ", MeasureDelay: 5us"
           << ", ShouldConsiderOptimization: false";
        subTestHeader(ss.str());

        // act
        const double actualValue = GetAcqTime(10, 100, 5e-6, false, true);

        // check
        const double expectedValue = 0.55e-3;
        CHECK_CLOSE(actualValue, expectedValue, EPSILON);
    }

    subTestHeader("TEST4: Sample count > 1 and without optimization");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 5"
           << ", MeasureAverageCount: 20"
           << ", MeasureDelay: 10.5us"
           << ", ShouldConsiderOptimization: false";
        subTestHeader(ss.str());

        // act
        const double actualValue = GetAcqTime(5, 20, 10.5e-6, false, true);

        // check
        const double expectedValue = 102e-6;
        CHECK_CLOSE(actualValue, expectedValue, EPSILON);
    }

    subTestHeader("TEST5: Sample count > 1 and need optimization");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 5"
           << ", MeasureAverageCount: 20"
           << ", MeasureDelay: 10.5us"
           << ", ShouldConsiderOptimization: true";
        subTestHeader(ss.str());

        // act
        const double actualValue = GetAcqTime(5, 20, 10.5e-6, true, true);

        // check
        const double expectedValue = 100e-6;
        CHECK_CLOSE(actualValue, expectedValue, EPSILON);
    }

    subTestHeader("TEST5: Sample count > 1 and need optimization");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 5"
           << ", MeasureAverageCount: 20"
           << ", MeasureDelay: 10.5us"
           << ", ShouldConsiderOptimization: true";
        subTestHeader(ss.str());

        // act
        const double actualValue = GetAcqTime(5, 20, 10.5e-6, true, true);

        // check
        const double expectedValue = 100e-6;
        CHECK_CLOSE(actualValue, expectedValue, EPSILON);
    }

    subTestHeader("TEST6: print message when calculated time > 3s");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 8191"
           << ", MeasureAverageCount: 4096"
           << ", MeasureDelay: 2.1ms"
           << ", ShouldConsiderOptimization: true";
        subTestHeader(ss.str());

        // act
        const double actualValue = GetAcqTime(8191, 4096, 2.1e-3, false, true);

        // check
        const double expectedValue = 17.201098;
        CHECK_CLOSE(actualValue, expectedValue, EPSILON);
    }

    subTestHeader("TEST7: not print message when calculated time > 3s");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 8191"
           << ", MeasureAverageCount: 4096"
           << ", MeasureDelay: 2.1ms"
           << ", ShouldConsiderOptimization: true";
        subTestHeader(ss.str());

        // act
        const double actualValue = GetAcqTime(8191, 4096, 2.1e-3, false, false);

        // check
        const double expectedValue = 17.201098;        
        CHECK_CLOSE(actualValue, expectedValue, EPSILON);
    }

    subTestHeader("TEST8: Use MVDSampleInt");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 1"
           << ", MeasureAverageCount: 1"
           << ", MeasureDelay: 1uss"
           << ", MVDSampleInt: 445"
           << ", ShouldConsiderOptimization: false";
        subTestHeader(ss.str());

        // act
        const double actualValue = GetAcqTime(1, 1, 1e-6, 445, false, true);

        // check
        const double expectedValue =  5.445e-05;        
        CHECK_CLOSE(actualValue, expectedValue, EPSILON);
    }
}

TEST(WillMeasureAcquisitionBeOptimized) 
{
    PrintTestName();
    
    std::stringstream ss;

    subTestHeader("TEST1-1: Not be optimized, measureSamples * samplesAvgCount > 4096");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 4096"
           << ", MeasureAverageCount: 2"
           << ", MeasureDelay: 0.5us";
        subTestHeader(ss.str());

        // act
        const bool actualValue = WillMeasureAcquisitionBeOptimized(4096, 2, 0.5e-6);

        // check
        const bool expectedValue = false;
        CHECK_EQUAL(actualValue, expectedValue);
    }

    subTestHeader("TEST1-2: Not be optimized, measureDelay > (samplesAvgCount+1) * 500ns");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 1024"
           << ", MeasureAverageCount: 2"
           << ", MeasureDelay: 2us";
        subTestHeader(ss.str());

        // act
        const bool actualValue = WillMeasureAcquisitionBeOptimized(1024, 2, 2.0e-6);

        // check
        const bool expectedValue = false;
        CHECK_EQUAL(actualValue, expectedValue);
    }

    subTestHeader("TEST2: Be optimized, samplesAvgCount * 500ns <= measureDelay <= (samplesAvgCount+1) * 500ns");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 1024"
           << ", MeasureAverageCount: 1"
           << ", MeasureDelay: 1us";
        subTestHeader(ss.str());

        // act
        const bool actualValue = WillMeasureAcquisitionBeOptimized(1024, 1, 1e-6);

        // check
        const bool expectedValue = true;
        CHECK_EQUAL(actualValue, expectedValue);
    }

    subTestHeader("TEST3: Not be optimized, use MVD_SAMPLE_INT rate and measureDelay > (samplesAvgCount+1) * MVD_SAMPLE_INT rate");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 1024"
           << ", MeasureAverageCount: 2"
           << ", MeasureDelay: 14us"
           << ", MVD_SAMPLE_INT: 445";
        subTestHeader(ss.str());

        // act
        const bool actualValue = WillMeasureAcquisitionBeOptimized(1024, 2, 14e-6, 445);

        // check
        const bool expectedValue = false;
        CHECK_EQUAL(actualValue, expectedValue);
    }

    subTestHeader("TEST4: Be optimized, use MVD_SAMPLE_INT rate and samplesAvgCount * MVD_SAMPLE_INT rate <= measureDelay <= (samplesAvgCount+1) * MVD_SAMPLE_INT rate");
    {
        // arrange
        ss.str(""); ss.clear();
        ss << "GetAcqTime: "
           << ", MeasureSampleCount: 1024"
           << ", MeasureAverageCount: 2"
           << ", MeasureDelay: 9.5us"
           << ", MVD_SAMPLE_INT: 445";
        subTestHeader(ss.str());

        // act
        const bool actualValue = WillMeasureAcquisitionBeOptimized(1024, 2, 9.5e-6, 445);

        // check
        const bool expectedValue = true;
        CHECK_EQUAL(actualValue, expectedValue);
    }
}
#endif // VI100_COMMONUTIL_GETACQTIME_TEST

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
#if VI100_COMMONUTIL_ACTIVESETTLECONTROL_TEST
TEST(ActiveSettleControl)
{
    PrintTestName();

    using namespace LTXC::PHX_VI100::SEG1::VIC;

    constexpr uint32_t actSettleTimeLsb(4);

    // EUT so Active Settle will be enabled.
    ActiveSettleControl::GetInstance().SetIsUnitTestProgram(true);
    ActiveSettleControl::GetInstance().SetActiveSettle();

    //Read ACT_SETTLE and should be set to default reset value
    Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    Core::Resource rsrc("Slot4.VI_1_A");
    unsigned expDefaultVal(10);
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) 
    {
        reg.setResource(*rItr);
        unsigned actVal = reg.read(ACT_SETTLE);
        CHECK_EQUAL(expDefaultVal, actVal);
    }
    CHECK_EQUAL(true, ActiveSettleControl::GetInstance().IsActiveSettleEnabled());

    // Note cannot send invalid time_us value. 
    // Send max value for settle time.
    unsigned settleMaxTime_us(0xFFFFFFFF-3);
    unsigned expMaxVal(0x3FFFFFFF);
    bool result = ActiveSettleControl::GetInstance().SetActiveSettle(settleMaxTime_us);
    CHECK_EQUAL(true, result);

    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) 
    {
        reg.setResource(*rItr);
        unsigned actVal = reg.read(ACT_SETTLE);
        CHECK_EQUAL(expMaxVal, actVal);
    }
    CHECK_EQUAL(true, ActiveSettleControl::GetInstance().IsActiveSettleEnabled());

    // Send min value for settle time.
    unsigned settleMinTime_us(0);
    unsigned expMinVal(0);
    result = ActiveSettleControl::GetInstance().SetActiveSettle(settleMinTime_us);
    CHECK_EQUAL(true, result);

    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) 
    {
        reg.setResource(*rItr);
        unsigned actVal = reg.read(ACT_SETTLE);
        CHECK_EQUAL(expMinVal, actVal);
    }
    CHECK_EQUAL(false, ActiveSettleControl::GetInstance().IsActiveSettleEnabled());

    // Send default value for settle time.
    unsigned settleDefaultTime_us(40);
    result = ActiveSettleControl::GetInstance().SetActiveSettle(settleDefaultTime_us);
    CHECK_EQUAL(true, result);

    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) 
    {
        reg.setResource(*rItr);
        unsigned actVal = reg.read(ACT_SETTLE);
        CHECK_EQUAL(expDefaultVal, actVal);
    }
    CHECK_EQUAL(true, ActiveSettleControl::GetInstance().IsActiveSettleEnabled());
}
#endif // VI100_COMMONUTIL_ACTIVESETTLECONTROL_TEST
#endif
