/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
// This unit tests all the functionality of the pd3x vi driver.
// HUT requires a tester with at least 1 PD3x board.

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "support_lib/pd3x/cal_support/SPIutil.h"
#include "vi/pd3x/pd3xDriver.h"
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument

// 12p5V compliance mode
#define ENABLE_GlobalInit_12p5V                   1
#define ENABLE_ExtendedValidation_12p5V           1
#define ENABLE_LoadboardInterConnect_12p5V        1
#define ENABLE_GetReference_12p5V                 1
#define ENABLE_CompareAdcDataWithHw_12p5V         1
#define ENABLE_CompareMasterDacDataWithHw_12p5V   1
#define ENABLE_CompareChannelDacsWithHw_12p5V     1
#define ENABLE_ComparePmuDataWithHw_12p5V         1
#define ENABLE_CalResistors_12p5V                 1
#define ENABLE_CpuFNMV_12p5V                      1
#define ENABLE_CpuMI_12p5V                        1
#define ENABLE_SysFNMV_12p5V                      1
#define ENABLE_PatFNMV_12p5V                      1
#define ENABLE_SampleRate_12p5V                   1
#define ENABLE_MeasureIRange_12p5V                1
#define ENABLE_FVMV_12p5V                         1
#define ENABLE_FVMI_12p5V                         1
#define ENABLE_FIMV_12p5V                         1
#define ENABLE_FIMI_12p5V                         1
#define ENABLE_IClamps_12p5V                      1
#define ENABLE_VClamps_12p5V                      1
#define ENABLE_VClampsOrFI_12p5V                  1
#define ENABLE_PerChanFVMV_12p5V                  1
#define ENABLE_PerChanFIMI_12p5V                  1
#define ENABLE_PerSiteFVMV_12p5V                  1
#define ENABLE_PerSiteFIMI_12p5V                  1
#define ENABLE_DcTestFIMV_12p5V                   1
#define ENABLE_DcTestFIMI_12p5V                   1
#define ENABLE_DcTestFVMI_12p5V                   1
#define ENABLE_DcTestFVMV_12p5V                   1
#define ENABLE_DcTestFIMV_12p5V_MakeBeforeBreak   1
#define ENABLE_DcTestFIMI_12p5V_MakeBeforeBreak   1
#define ENABLE_DcTestFVMI_12p5V_MakeBeforeBreak   1
#define ENABLE_DcTestFVMV_12p5V_MakeBeforeBreak   1
#define ENABLE_DcTestFIMV_12p5V_BreakBeforeMake   1
#define ENABLE_DcTestFIMI_12p5V_BreakBeforeMake   1
#define ENABLE_DcTestFVMI_12p5V_BreakBeforeMake   1
#define ENABLE_DcTestFVMV_12p5V_BreakBeforeMake   1
#define ENABLE_ConnectModeVM_12p5V                1
#define ENABLE_SequenceFVMV_12p5V                 1
//#define ENABLE_ResetTest_12p5V                    1 // TODO: wait for the design

#define ENABLE_CpuFNMV_12p5V_AltConnect           1

// These tests are used for experimenting the prime and cutoff current
#define ENABLE_PrimeFIMIMV_12p5V                  0
#define ENABLE_CutoffFIMIMV_12p5V                 0

// 25V compliance mode
#define ENABLE_GlobalInit_25V                     1
#define ENABLE_ExtendedValidation_25V             1
#define ENABLE_LoadboardInterConnect_25V          1
#define ENABLE_GetReference_25V                   1
#define ENABLE_CompareAdcDataWithHw_25V           1
#define ENABLE_CompareMasterDacDataWithHw_25V     1
#define ENABLE_CompareChannelDacsWithHw_25V       1
#define ENABLE_ComparePmuDataWithHw_25V           1
#define ENABLE_CalResistors_25V                   1
#define ENABLE_CpuFNMV_25V                        1
#define ENABLE_CpuMI_25V                          1
#define ENABLE_SysFNMV_25V                        1
#define ENABLE_PatFNMV_25V                        1
#define ENABLE_SampleRate_25V                     1
#define ENABLE_MeasureIRange_25V                  1
#define ENABLE_FVMV_25V                           1
#define ENABLE_FVMI_25V                           1
#define ENABLE_FIMV_25V                           1
#define ENABLE_FIMI_25V                           1
#define ENABLE_IClamps_25V                        1
#define ENABLE_VClamps_25V                        1
#define ENABLE_VClampsOrFI_25V                    1
#define ENABLE_PerChanFVMV_25V                    1
#define ENABLE_PerChanFIMI_25V                    1
#define ENABLE_PerSiteFVMV_25V                    1
#define ENABLE_PerSiteFIMI_25V                    1
#define ENABLE_DcTestFIMV_25V                     1
#define ENABLE_DcTestFIMI_25V                     1
#define ENABLE_DcTestFVMI_25V                     1
#define ENABLE_DcTestFVMV_25V                     1
#define ENABLE_ConnectModeVM_25V_0V               1
#define ENABLE_ConnectModeVM_25V_2V               1
#define ENABLE_SequenceFVMV_25V                   1
#define ENABLE_PostUnload_25V                     1
//#define ENABLE_ResetTest_25V                      1 // TODO: wait for the design

// These tests are used for experimenting the prime and cutoff current
#define ENABLE_PrimeFIMIMV_25V                    0
#define ENABLE_CutoffFIMIMV_25V                   0

/*
 * Environment variables:
 * Debug:
 * setenv PD3x_HUT_DBG "CalResistors CpuFNMV"
 *
 * List of all tests:
 * "ExtendedValidation GetReference CompareAdcDataWithHw CompareMasterDacDataWithHw CompareChannelDacsWithHw ComparePmuDataWithHw"
 * "CalResistors CpuFNMV SysFNMV PatFNMV SampleRate FVMV FVMI FIMV FIMI IClamps VClamps PerChanFVMV PerChanFIMI PerSiteFVMV PerSiteFIMI"
 * "DcTestFIMV DcTestFIMI DcTestFVMI DcTestFVMV"
 *
 * Post Unload Manual Voltmeter Reading:
 * setenv PD3x_HUT_MANUAL_POST_UNLOAD 1
 *
 * Mt. Evans:
 * setenv PD3x_HUT_MT_EVANS 1
 *
 * Guardband:
 * setenv CHECK_CLOSE_GUARDBAND 0.85
 *
 * Verbose:
 * setenv VERBOSE 2
 *
 */

using namespace LTXC;
using namespace LTXC::PD3x;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using namespace UTL;

#undef GENERATE_CAL_FILE
//#define GENERATE_CAL_FILE

namespace {
    using namespace LTXC::PD3x;

    UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());

    //--------------------------------------------------------------------------------
    // This section has the global constants and valuables to be used in all tests
    //--------------------------------------------------------------------------------

    bool ABDone(false);
    bool loadboardInterConnectFail(false);
    bool resistorCalFail(false);

    // percent used to calcuate tolerance or resolution from expected value or current measure range
    const double percent(0.10);
    // these resistor values are calculated using the CalResistors test and taking average of all resistors of 5 SQA jigs.
    const double r300(300.3757832);
    const double r3K(2985.781);
    const double r30K(30015.011);
    const double r300K(300579.595);

    // minimum tolerance for measure voltage at 0V is 50 mV
    //const double zeroVTol(50e-3);
    // minimum tolerance for measure voltage at 0V is 250 mV (changed from 50mV)
    // Note: 250mV is for the worst case of 25V swing; otherwise, need to wait 1.5ms for refresh loop to complete
    const double zeroVTol(250e-3);
    const double lbGain(8250.0/8000.0);
    const double calcSenseRes(350); // used for VClamps calculation
    enum { cpmIdx12p5V = 0, cpmIdx25V = 1 };
    enum { cpmSize = 2, sqaResSize = 4, methodSize = 2, modeSize = 2, trigSize = 2 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const char* sqaResPgs[sqaResSize] = { "pg300", "pg3K", "pg30K", "pg300K" };
    const MEASURE_METHOD measMethods[methodSize] = { MEASURE_PARALLEL,   MEASURE_SERIAL     };
    const VI_MEASURE_MODE measModes[modeSize]    = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    const VI_TRIGGER_TYPE trigTypes[trigSize]    = { VI_TRIGGER_START,   VI_TRIGGER_STEP    };

    // The voltage values measured at forcing 0V in the Loadboard test.
    // They can be used as reference voltages (per site and per channel) in other tests.
    FloatM1D vZeroRefM1Ds[cpmSize][sqaResSize];
    // The current values measured at forcing 0V in the Loadboard test.
    // They can be used as reference current (per site and per channel) in other tests.
    FloatM1D iZeroRefM1Ds[cpmSize][sqaResSize];
    // The resistor values calculated by dividing a forced voltage by a measured current in the Loadboard test.
    // They can be used for the actual resistor values (per site and per channel) in other tests.
    FloatM1D expectResistorM1Ds[cpmSize][sqaResSize];
    FloatM1D resistorM1Ds[cpmSize][sqaResSize];

    // TotalDelay = SwOverhead (=?) + SetMeasureMode (=1.5e-3s) + DEF_TRIG_PROP_DELAY (=2e-6s) + DEF_RESYNC_INT_DELAY (=7.5e-6s) + trigDelay + (measDelay * avgCount)
    const double baseDelay(1.87244e-3); // 1.87ms

    // Pct_err = 5% (of value)
    // Note: fail when using 7.2% or less and pass when using 7.3% or more. Use 10% for now
    double const pctErr(0.10);
    double getPctErr(double value, double pct = pctErr) { return (pct * fabs(value)); }
    // MV_err=5mV (spec is 1mV)
    double const mvErr(5e-3);
    // TODO: revisit when having the rev 03 PD3x
    // FV_err=12mV (spec is 4mV)
    double const fvErr(24e-3);
    // FI_err=35uA (spec is 4uA), pass at 33uA and fail at 32uA with 84% guardband
    double const fiErr(35e-6);
    // TODO: revisit when having the rev 03 PD3x
    // MI_err= 3uA (spec is 1uA)  4mA range
    // MI_err= 600nA (spec is 200nA)  400uA range
    // MI_err= 60nA (spec is 20nA)  40uA range
    // MI_err= 6nA (spec is 2nA)  4uA range
    double getMiErr(double miRange)
    {
        double miErr(0.0);
        if (miRange <= MI_RANGE_4uA)
            miErr = 20e-9;
        else if (miRange <= MI_RANGE_40uA)
            miErr = 200e-9;
        else if (miRange <= MI_RANGE_400uA)
            miErr = 2000e-9;
        else if (miRange <= MI_RANGE_4mA)
            miErr = 10e-6;
        return miErr;
    }

    double getFiErrGx1(double fiRange) // fiRange
    {
        double fiErr(0.0);
        const double iRange(fabs(fiRange));
        if (iRange <= 200e-6)
            fiErr = 4.5e-6; // 4.5uA error for 200uA range
        else if (iRange <= 2e-3)
            fiErr = 40e-6;  // 40uA error for 2mA range
        else if (iRange <= 50e-3)
            fiErr = 100e-6; // 100uA error for 50mA range
        return fiErr;
    }

    // initialize resource and instrument existent status
    const Core::Resource pd3xRsrc("PD3x");
    bool isPd3x(false);

    //--------------------------------------------------------------------------------
    // This section has the utility functions for the test tracing
    //--------------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    std::string TestName(const std::string& prettyFunction)
    {
        size_t colons = prettyFunction.find("::");
        if (colons == std::string::npos)
            return "::";
        size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
        size_t len = colons - begin;
        return (prettyFunction.substr(begin, len));
    }

    //--------------------------------------------------------------------------
    class TestMsg
    {
    private:
        const std::string _test;
        const LTXC::Cosmos::CpuTickTime startTime;

    public:
        TestMsg(const std::string &prettyFunction) : _test(TestName(prettyFunction)) {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _test << ")" << std::endl;
        }

        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
            std::cout << "Elapsed time = " << LTXC::Cosmos::CpuTickTime().time(startTime) << std::endl;
            std::cout << "-----------------------------" << std::endl;
        }
    };

    //--------------------------------------------------------------------------------
    // This section has the utility functions to get environment variables
    //--------------------------------------------------------------------------------

    static bool deepMemTestEnable = false;
    static bool readPerformanceTestEnable = false;

    // bool getBoolVariable(const char* name)
    // {
    //     BoolM result(false);
    //     OpVar OpVar = OpVar::Find(name);
    //     if (OpVar.Valid())
    //     {
    //         const Expression expr = OpVar.GetContent();
    //         if (expr.GetType() == SV_BOOL)
    //         {
    //             result = expr.GetBoolValue();
    //         }
    //     }
    //     return result == true;
    // }

    //------------------------------------------------------------------------------
    bool isSim()
    {
        static bool isSim =  LTXC::Core::TesterBusIf().isSimMode();
        return isSim;
    }

    // setenv PD3x_HUT_DBG "CalResistors CpuFNMV SysFNMV SampleRate FVMV FVMI FIMV FIMI ..."
    std::set<std::string> const & getDbgEnv() {
        static char * dbgEnvStr(::getenv("PD3x_HUT_DBG"));
        std::istringstream ss(dbgEnvStr != NULL ? std::string(dbgEnvStr) : std::string(""));
        std::string token;
        static std::set<std::string> dbgEnvSet;
        while(std::getline(ss, token, ' ')) {
            dbgEnvSet.insert(token);
        }
        return dbgEnvSet;
    }

    // setenv PD3x_HUT_MULTI_SLOT_TEST 1
    bool isMultiSlotTest() {
        static bool multiSlotTest = !!::getenv("PD3x_HUT_MULTI_SLOT_TEST");
        return multiSlotTest;
    }

    int getGx1OrDpin96SlotEnv() {
        static char * gx1OrDpin96SlotStr(::getenv("PD3x_HUT_GX1_OR_DPIN96_SLOT"));
        static int gx1OrDpin96Slot(gx1OrDpin96SlotStr != NULL ? atoi(gx1OrDpin96SlotStr) : -1);
        return gx1OrDpin96Slot;
    }

    int getPd3xSlotEnv() {
        static char * pd3xSlotStr(::getenv("PD3x_HUT_PD3x_SLOT"));
        static int pd3xSlot(pd3xSlotStr != NULL ? atoi(pd3xSlotStr) : -1);
        return pd3xSlot;
    }

    // setenv PD3x_HUT_MANUAL_POST_UNLOAD 1
    int isManualPostUnload() {
        static int postUnload = !!::getenv("PD3x_HUT_MANUAL_POST_UNLOAD");
        return postUnload;
    }

    // setenv CHECK_CLOSE_GUARDBAND 0.85
    double getGuardband() {
       static char * guardbandStr(::getenv("CHECK_CLOSE_GUARDBAND"));
       static double guardband(guardbandStr != NULL ? atof(guardbandStr) : 1.0);
       static bool isFirstTime(true);
       if (isFirstTime) {
           if (guardbandStr != NULL)
               std::cout << "CHECK_CLOSE_GUARDBAND changed to " << guardband << std::endl;
           isFirstTime = false;
       }
       return guardband;
    }

    void Breakpoint(char const *BPName) {
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }

    //--------------------------------------------------------------------------------
    // This section has the utility functions to compare results and datalog
    //--------------------------------------------------------------------------------

    //nans have odd behavior - nans is not equal to anything, including themselfs
    bool isNan(double x)
    {
        return x!=x;
    }

    ////////////////////////////////////////////////////////////////////////////////
    // A global flag to allow each test to turn on verbose (2) to print out the results
    // when a debug flag is set per test.
    bool dbgPerTest(false);

    ////////////////////////////////////////////////////////////////////////////////
    //
    int32_t verboseLevel()
    {
        static int32_t verboseLevel = 0;
        static char *tmp = getenv("VERBOSE");
        if (tmp)
            verboseLevel = max(verboseLevel, (int32_t) strtol(tmp, 0, 10));
        return verboseLevel;
    }

    ////////////////////////////////////////////////////////////////////////////////
    //
    void dprintf(const char* format, ...)
    {
        if (verboseLevel() >= 0)
        {
            va_list arglist;
            va_start(arglist, format);
            vprintf(format, arglist);
            va_end(arglist);
        }
    }

    ////////////////////////////////////////////////////////////////////////////////
    //
    #define dout if (verboseLevel()>=1) cout
    #define derr if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": error: "
    #define dinfo if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ <<": info: "
    #define dwarn if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": warning: "
    #define VERBOSE_CHECK(text) \
    do \
        {\
            if (verboseLevel() >= 1) \
                dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            CHECK(text);\
        } while (0)

    ////////////////////////////////////////////////////////////////////////////////
    //
    string getResourceName(PinM pin, SITE siteNo)
    {
        return (const char*) UTL_GetInternalPinML(PinML(pin)).GetPinRec(siteNo, 0).GetResourceName();
    }
    ////////////////////////////////////////////////////////////////////////////////
    //
    bool checkClose(PinML pins, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
    {
        bool pass = true;
        uint32_t numPins = pins.GetNumPins();
        double const guardband(getGuardband());

        if (numPins)
        {
            ////////////////////////////////////////////////////////////////////////////
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        double val = actual[siteNo][pinNo];
                        double lo = expected[siteNo][pinNo] - fabs(guardband * tolerance[siteNo][pinNo]);
                        double hi = expected[siteNo][pinNo] + fabs(guardband * tolerance[siteNo][pinNo]);

                        if (!isNan(lo) || !isNan(val))
                            pass = pass && (lo <= val) && (val <= hi);
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 2 || dbgPerTest)
            {
                dprintf("    %-12s%-15s%6s%14s%14s%10s%6s\n", "pin", "resource", "site", "actual", "expected", "+/-", "P/F");
                dprintf("    %-12s%-15s%6s%14s%14s%10s%6s\n", "----------", "--------------", "----", "--------", "--------", "--------", "----");

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();

                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        if (pins[pinNo].GetChannelName(siteNo) != "")
                        {
                            double val = actual[siteNo][pinNo];
                            double lo = expected[siteNo][pinNo] - fabs(guardband * tolerance[siteNo][pinNo]);
                            double hi = expected[siteNo][pinNo] + fabs(guardband * tolerance[siteNo][pinNo]);

                            const char* passFail[] = { "*F*", " P " };
                            bool result = true;

                            if (!isNan(lo) || !isNan(val))
                                result = (lo <= val) && (val <= hi);
                            const char* textResult = passFail[result];

                            dprintf("    %-12s%-15s%6d%14.6g%14.6g%10.2e%6s\n",
                                (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(),
                                siteNo, val, expected[siteNo][pinNo], guardband * tolerance[siteNo][pinNo], textResult);
                        }
                    }
                    if (numPins > 1) dprintf("\n");
                }
                if (numPins == 1 && ActiveSites.GetNumSites() > 1) dprintf("\n");
            }
        }
        return pass;
    }

    //------------------------------------------------------------------------------
    bool checkClose(PinML pins, FloatM1D expected, FloatM1D measure, double tolerance)
    {
        return checkClose(pins, expected, measure, FloatM1D(pins.GetNumPins(), tolerance));
    }

    ////////////////////////////////////////////////////////////////////////////////
    //
    bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, FloatM2D tolerance)
    {
        bool pass = true;
        uint32_t numPins = pins.GetNumPins();
        int numSamples = actual.GetSize(1);
        double const guardband(getGuardband());

        if (numPins)
        {
            ////////////////////////////////////////////////////////////////////////////
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                        {
                            double val = actual[siteNo][pinNo][sampleNo];
                            double lo = expected[siteNo][pinNo][sampleNo] - fabs(guardband * tolerance[siteNo][pinNo][sampleNo]);
                            double hi = expected[siteNo][pinNo][sampleNo] + fabs(guardband * tolerance[siteNo][pinNo][sampleNo]);

                            if (!isNan(lo) || !isNan(val))
                                pass = pass && (lo <= val) && (val <= hi);
                        }
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 2 || dbgPerTest)
            {
                dprintf("    %-12s%-15s%6s%6s%14s%14s%10s%6s\n", "pin", "resource", "site", "sample", "actual", "expected", "+/-", "P/F");
                dprintf("    %-12s%-15s%6s%6s%14s%14s%10s%6s\n", "----------", "--------------", "----", "----", "--------", "--------", "--------", "----");

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();

                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        if (pins[pinNo].GetChannelName(siteNo) != "")
                        {
                            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                            {
                                double val = actual[siteNo][pinNo][sampleNo];
                                double lo = expected[siteNo][pinNo][sampleNo] - fabs(guardband * tolerance[siteNo][pinNo][sampleNo]);
                                double hi = expected[siteNo][pinNo][sampleNo] + fabs(guardband * tolerance[siteNo][pinNo][sampleNo]);

                                const char* passFail[] = { "*F*", " P " };
                                int result = true;
                                if (!isNan(lo) || !isNan(val))
                                    result = (lo <= val) && (val <= hi);

                                const char* textResult = passFail[result];

                                dprintf("    %-12s%-15s%6d%6d%14.6g%14.6g%10.2e%6s\n",
                                    (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(),
                                    siteNo, sampleNo, val, expected[siteNo][pinNo][sampleNo],
                                    guardband * tolerance[siteNo][pinNo][sampleNo], textResult);
                            }
                            if (numSamples > 1) dprintf("\n");
                        }
                    }
                    if (numPins > 1) dprintf("\n");
                }
                if (numPins == 1 && ActiveSites.GetNumSites() > 1) dprintf("\n");
            }
        }
        return pass;
    }
    //------------------------------------------------------------------------------
    bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, double tolerance)
    {
        int numSamples = actual.GetSize(1);
        return checkClose(pins, expected, actual, FloatM2D(pins.GetNumPins(), numSamples, tolerance));
    }

    //--------------------------------------------------------------------------------
    // This section has the utility functions set and read the PPMU registers
    //--------------------------------------------------------------------------------

    bool waitForBusyStatus(
        Core::Register &reg,
        const std::string &statItem,
        Core::HwStatus::Condition status,
        int timeout,
        int delay = 0) // additional delay if needed, default to 0us
    {
        Core::HwStatus::ItemPtr reset(reg.getStatusItem(statItem).get());
        Core::HwStatus::TagPtr resetTag(reg.getTag(delay));
        if (!Core::TesterBusIf().isSimMode())
            resetTag->append(Core::HwStatus::Event(reset, status), timeout);
        reg.waitForTag(resetTag);
        return reset->isClear();
    }

    void waitForSettling(const PinML& pins, const std::string &statItem, int timeout=10000)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        bool status(true);
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);
            status &= waitForBusyStatus(reg, statItem, Core::HwStatus::IsClear, timeout);
        }
        if (!status)
            std::cout << "Timeout wait for settling";
    }

    // use to clear the FIFO queue (bit 31) for firmware debug
    void clearFifoQueue(const PinML& pins)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(PE_DEBUG2, PE_DEBUG2_PE_SLCQ_AF);
        }
    }

    // use to check if the FIFO queue is near full for firmware debug
    bool checkFifoQueue(const PinML& pins)
    {
        waitForSettling(pins, "PE_BUSY", 100000);

        bool isFifoFull(false);
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc;
        utl_IPinMLIter pinItr;
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            rsrc = pinItr->GetTesterBusResourceItem();
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());
            const int fifoStatus(reg.read(PE_DEBUG2) & PE_DEBUG2_PE_SLCQ_AF);
            if (fifoStatus)
                isFifoFull = true;
        }
        return isFifoFull;
    }

    // use to write the trace debug number on the FPGA_DIAG register for firmware debug
    void setTraceDbgNum(const PinML& pins, int dbgNum)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        Core::SegmentRsrcIter segItr(rsrc);
        if (!segItr.atEnd()) {
            reg.setResource(*segItr);
            reg.write(FPGA_DIAG, dbgNum);
        }
    }

    void getFvPerChan(
        PinML const & pins,
        int numChans,
        const double vForces[],
        FloatM1D & vForceM1D,
        FloatM1D & vfResoM1D,
        bool isDebug)
    {
        utl_IPinMLIter ipinItr;
        int pinIdx(0);
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        utl_IRWFloatM1DIter vForceItr(vForceM1D, ipinItr);
        utl_IRWFloatM1DIter vfResoItr(vfResoM1D, ipinItr);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        for (ipinItr = iPins.Begin(); !ipinItr.End() && pinIdx < numChans; ++ipinItr, ++pinIdx) {
            *vForceItr = isSim() ? 0.0 : vForces[pinIdx];
            *vfResoItr = getPctErr(vForces[pinIdx]) + fvErr + mvErr;
            if ((*vfResoItr) < zeroVTol)
                *vfResoItr = zeroVTol;
            if (isDebug)
                std::cout << "site=" << ipinItr->GetSite()
                    << ", forcePin=" << (*ipinItr).GetResourceName()
                    << ", irsrc="    << (*ipinItr).GetTesterBusResourceItem()
                    << ", vForce="   << vForces[pinIdx]
                    << ", vForceItr="<< (*vForceItr)
                    << ", vReso="    << (*vfResoItr)
                    << std::endl;
        }
    }

    void getFiPerChan(
        PinML const & pins,
        int numChans,
        const double iForces[],
        FloatM1D & iForceM1D,
        FloatM1D & ifResoM1D,
        bool isDebug,
        double miRange,
        double percent)
    {
        utl_IPinMLIter ipinItr;
        int pinIdx(0);
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        utl_IRWFloatM1DIter iForceItr(iForceM1D, ipinItr);
        utl_IRWFloatM1DIter ifResoItr(ifResoM1D, ipinItr);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        double const miErr(getMiErr(miRange));
        for (ipinItr = iPins.Begin(); !ipinItr.End() && pinIdx < numChans; ++ipinItr, ++pinIdx) {
            *iForceItr = isSim() ? 0.0 : iForces[pinIdx];
            *ifResoItr = getPctErr(iForces[pinIdx] == 0.0 ? miRange : iForces[pinIdx], percent) + fiErr + miErr;
            if (isDebug)
                std::cout << "site=" << ipinItr->GetSite()
                    << ", forcePin=" << (*ipinItr).GetResourceName()
                    << ", irsrc="    << (*ipinItr).GetTesterBusResourceItem()
                    << ", iForce="   << iForces[pinIdx]
                    << ", iForceItr="<< (*iForceItr)
                    << ", iReso="    << (*ifResoItr)
                    << std::endl;
        }
    }

    void readPmuConnect(const PinML & pins, VIConnectPathM1D & connectPathM1D, VIConnectModeM1D & connectModeM1D)
    {
        waitForSettling(pins, "PE_BUSY", 100000);

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc;
        utl_IPinMLIter pinItr;
        utl_IRWEnumM1DIter connectPathM1DItr(connectPathM1D, pinItr);
        utl_IRWEnumM1DIter connectModeM1DItr(connectModeM1D, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            rsrc = pinItr->GetTesterBusResourceItem();
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());
            // keep this code for the trace debug
            //std::cout << "PE_HW_CFG=0x" << std::hex << reg.read(PE_HW_CFG) << std::dec << std::endl;
            //std::cout << "PE_DEBUG1=0x" << std::hex << reg.read(PE_DEBUG1) << std::dec << std::endl;
            //std::cout << "PE_DEBUG2=0x" << std::hex << reg.read(PE_DEBUG2) << std::dec << std::endl;
            unsigned int const dutCon((reg.read(PE_DUT_CONNECT) & PE_DUT_CONNECT_PMU_CONNECT) >> PE_DUT_CONNECT_PMU_CONNECT_OFFSET);
            *connectModeM1DItr = VI_MODE_LOCAL; // default to local in case of the path is disconnted
            if (dutCon == 0) {
                *connectPathM1DItr = VI_DISCONNECTED;
            } else {
                *connectPathM1DItr = VI_TO_DUT;
                if (dutCon == 1)
                    *connectModeM1DItr = VI_MODE_LOCAL;
                else if (dutCon == 2)
                    *connectModeM1DItr = VI_MODE_VM;
            }
        }
    }

    // Read the PMU/DCL connect state
    void readConnectState(const PinML & pins, VIConnectPathM1D & pmuPathM1D, DigitalConnectPathM1D & dclPathM1D)
    {
        waitForSettling(pins, "PE_BUSY", 100000);

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc;
        utl_IPinMLIter pinItr;
        utl_IRWEnumM1DIter pmuPathM1DItr(pmuPathM1D, pinItr);
        utl_IRWEnumM1DIter dclPathM1DItr(dclPathM1D, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            rsrc = pinItr->GetTesterBusResourceItem();
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());
            unsigned int const dutCon(reg.read(PE_DUT_CONNECT));
            if (pmuPathM1D != UTL_VOID) {
                if (((dutCon & PE_DUT_CONNECT_PMU_CONNECT) >> PE_DUT_CONNECT_PMU_CONNECT_OFFSET) == 0)
                    *pmuPathM1DItr = VI_DISCONNECTED;
                else
                    *pmuPathM1DItr = VI_TO_DUT;
            }
            if (dclPathM1D != UTL_VOID) {
                if ((dutCon & PE_DUT_CONNECT_DCL_CONNECT) == PE_DUT_CONNECT_DCL_CONNECT)
                    *dclPathM1DItr = DIGITAL_DCL_TO_DUT;
                else
                    *dclPathM1DItr = DIGITAL_ALL_PATHS;
            }
        }
    }

    void readTriggerConnect(const PinML & pins, ConnectStateM1D & connectStateM1D, FloatM1D & trigDelayM1D)
    {
        waitForSettling(pins, "PE_BUSY", 100000);

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc;
        utl_IPinMLIter pinItr;
        utl_IRWEnumM1DIter connectStateM1DItr(connectStateM1D, pinItr);
        utl_IRWFloatM1DIter trigDelayM1DItr(trigDelayM1D, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            rsrc = pinItr->GetTesterBusResourceItem();
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());

            unsigned int const itrgCsrReg((reg.read(ITRG_CSR_P) & ITRG_CSR_P_ENEVA) >> ITRG_CSR_P_ENEVA_OFFSET);
            unsigned int const measSrcReg((reg.read(MEASURE_CSR) & MEASURE_CSR_HWTRIG_EN) >> MEASURE_CSR_HWTRIG_EN_OFFSET);
            if (itrgCsrReg && measSrcReg) {
                *connectStateM1DItr = CONNECT_ON;
            } else {
                *connectStateM1DItr = CONNECT_OFF;
            }
            unsigned int const trigDelayReg((reg.read(TRIG_DLY) & TRIG_DLY_VAL) >> TRIG_DLY_VAL_OFFSET);
            *trigDelayM1DItr = convertInt2Double(trigDelayReg, MEASURE_TRIGGER_DELAY_LSB);
        }
    }

    void readMeasEngine(
        const PinML & pins,
        VIMeasureTypeM1D & measTypeM1D,
        UnsignedM1D & sampleM1D,
        UnsignedM1D & avgCountM1D,
        FloatM1D & measDelayM1D)
    {
        waitForSettling(pins, "PE_BUSY", 100000);

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc;
        utl_IPinMLIter pinItr;
        utl_IRWEnumM1DIter measTypeM1DItr(measTypeM1D, pinItr);
        utl_IRWUnsignedM1DIter sampleM1DItr(sampleM1D, pinItr);
        utl_IRWUnsignedM1DIter avgCountM1DItr(avgCountM1D, pinItr);
        utl_IRWFloatM1DIter measDelayM1DItr(measDelayM1D, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            rsrc = pinItr->GetTesterBusResourceItem();
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());
            unsigned int const pmuMeasReg((reg.read(PE_DUT_CONNECT) & PE_DUT_CONNECT_MEASURE) >> PE_DUT_CONNECT_MEASURE_OFFSET);
            if (pmuMeasReg == 0)
                *measTypeM1DItr = VI_MEASURE_I;
            else if (pmuMeasReg == 1)
                *measTypeM1DItr = VI_MEASURE_V;
            unsigned int const measSizeReg((reg.read(MEASURE_SIZE) & MEASURE_SIZE_VAL) >> MEASURE_SIZE_VAL_OFFSET);
            *sampleM1DItr = measSizeReg;
            unsigned int const avgCountReg((reg.read(AVG_SIZE) & AVG_SIZE_VAL) >> AVG_SIZE_VAL_OFFSET);
            *avgCountM1DItr = avgCountReg;
            unsigned int const sampleIntReg((reg.read(SAMPLE_INT) & SAMPLE_INT_VAL) >> SAMPLE_INT_VAL_OFFSET);
            *measDelayM1DItr = convertInt2Double(sampleIntReg, MEASURE_SAMPLE_PERIOD_LSB);
        }
    }

    void readPmuVForce(
        const PinML & pins,
        FloatM1D & forceM1D,
        FloatM1D & iClampM1D,
        VIForceTypeM1D & forceTypeM1D)
    {
        waitForSettling(pins, "PE_BUSY", 100000);

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc;
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter forceM1DItr(forceM1D, pinItr);
        utl_IRWFloatM1DIter iClampM1DItr(iClampM1D, pinItr);
        utl_IRWEnumM1DIter forceTypeM1DItr(forceTypeM1D, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            rsrc = pinItr->GetTesterBusResourceItem();
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());
            *forceM1DItr = convertSignInt2Double(reg.read(PE_FV_REF), PE_FV_REF_VAL_LSB, PE_FV_REF_VAL);
            *iClampM1DItr = convertInt2Double(reg.read(PE_ICLAMP_REF), PE_ICLAMP_REF_VAL_LSB);
            unsigned int const dutConnReg((reg.read(PE_DUT_CONNECT) & PE_DUT_CONNECT_PMU_EN) >> PE_DUT_CONNECT_PMU_EN_OFFSET);
            if (dutConnReg == 1)
                *forceTypeM1DItr = VI_FORCE_V;
            else if (dutConnReg == 2)
                *forceTypeM1DItr = VI_FORCE_I;
#if 0
            std::cout << "readPmuVForce: vForce=" << (*forceM1DItr)
                << ", iClamp=" << (*iClampM1DItr)
                << ", vForceHw=0x" << std::hex << (reg.read(PE_FV_REF) & PE_FV_REF_VAL)
                << ", iClampHw=0x" << (reg.read(PE_ICLAMP_REF) & PE_ICLAMP_REF_VAL)
                << ", PE_ICLAMP_REF_VAL_LSB=" << PE_ICLAMP_REF_VAL_LSB
                << ", readHw(PE_FV_COR)=0x" << reg.read(PE_FV_COR)
                << ", readHw(PE_CSR)=0x" << reg.read(PE_CSR)
                << std::dec
                << std::endl;
#endif
        }
    }

    void readPmuVForce(const PinML & pins, FloatM1D & forceM1D, FloatM1D & iClampM1D)
    {
        int const numPins(pins.GetNumPins());
        VIForceTypeM1D forceTypeM1D(numPins);

        readPmuVForce(
            pins,
            forceM1D,
            iClampM1D,
            forceTypeM1D);
    }

    void readPmuIForce(
        const PinML & pins,
        FloatM1D & forceM1D,
        FloatM1D & vClampLoM1D,
        FloatM1D & vClampHiM1D)
    {
        waitForSettling(pins, "PE_BUSY", 100000);

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc;
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter forceM1DItr(forceM1D, pinItr);
        utl_IRWFloatM1DIter vClampLoM1DItr(vClampLoM1D, pinItr);
        utl_IRWFloatM1DIter vClampHiM1DItr(vClampHiM1D, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            rsrc = pinItr->GetTesterBusResourceItem();
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());
            *forceM1DItr = convertSignInt2Double(reg.read(PE_FI_REF), PE_FI_REF_VAL_LSB, PE_FI_REF_VAL);
            *vClampHiM1DItr = convertSignInt2Double(reg.read(PE_VCH_REF), PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL);
            *vClampLoM1DItr = convertSignInt2Double(reg.read(PE_VCL_REF), PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL);
#if 0
            std::cout << "readPmuIForce: vClampHi=" << (*vClampHiM1DItr)
                << ", vClampLo=" << (*vClampLoM1DItr)
                << ", vClampHiHw=0x" << std::hex << reg.read(PE_VCH_REF)
                << ", vClampLoHw=0x" << reg.read(PE_VCL_REF) << std::dec
                << std::endl;
#endif
        }
    }

    void readPmuIrange(const PinML & pins, FloatM1D & mrangeM1D)
    {
        waitForSettling(pins, "PE_BUSY", 100000);

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc;
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter mrangeM1DItr(mrangeM1D, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            rsrc = pinItr->GetTesterBusResourceItem();
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());
            int const rangeBit((reg.read(PE_RNG) & PE_RNG_MI) >> PE_RNG_MI_OFFSET);
            if (rangeBit == BIT_MI_RANGE_4uA)
                *mrangeM1DItr = MI_RANGE_4uA;
            else if (rangeBit == BIT_MI_RANGE_40uA)
                *mrangeM1DItr = MI_RANGE_40uA;
            else if (rangeBit == BIT_MI_RANGE_400uA)
                *mrangeM1DItr = MI_RANGE_400uA;
            else
                *mrangeM1DItr = MI_RANGE_4mA;
#if 0
            std::cout << "readPmuIrange: miRange=" << *mrangeM1DItr
                << ", rangehw=0x" << std::hex << (reg.read(PE_RNG) & PE_RNG_MI) << std::dec
                << std::endl;
#endif
        }
    }

    void readPmuVrange(const PinML & pins, FloatM1D & mrangeM1D)
    {
        waitForSettling(pins, "PE_BUSY", 100000);

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        ComplianceModeM1D complianceModeM1D;
        RuntimeManager::Reference().getComplianceMode(iPins, complianceModeM1D);
        Core::Resource rsrc;
        utl_IPinMLIter pinItr;
        utl_IREnumM1DIter  cpmItr(complianceModeM1D, pinItr);
        utl_IRWFloatM1DIter mrangeM1DItr(mrangeM1D, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const ComplianceModeS cpm(*cpmItr);
            rsrc = pinItr->GetTesterBusResourceItem();
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());
            if (cpm == COMPLIANCE_MODE_12p5V) {
                unsigned int const rangeBit((reg.read(PE_RNG) & PE_RNG_MV_LV_RNG) >> PE_RNG_MV_LV_RNG_OFFSET);
                if (rangeBit == 1)
                    *mrangeM1DItr = MV_RANGE_6p25V;
                else
                    *mrangeM1DItr = MV_RANGE_12p5V;
            } else {
                unsigned int const rangeBit((reg.read(PE_CSR) & PE_CSR_MV_HV_RNG) >> PE_CSR_MV_HV_RNG_OFFSET);
                if (rangeBit == 1)
                    *mrangeM1DItr = MV_RANGE_25V;
                else
                    *mrangeM1DItr = MV_RANGE_n2V;
            }
#if 0
            std::cout << "readPmuVrange: mvRange=" << (*mrangeM1DItr) << std::endl;
#endif
        }
    }

    TMResultM checkConnectionResistance(PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, FloatS FI2, int num)
    {
        IMPORT_UT_CONTEXT();

        TMResultM testResult(TM_PASS);
        TMResultM localResult(TM_PASS);

        DatalogFilterS savedDlogFilter(TestProg.GetDatalogFilter());
        if (savedDlogFilter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }

        IntS dlogMinorID = 100;
        if (num==2) {
            dlogMinorID = 200;
        }

        if (FI1 == UTL_VOID)
            FI1 = 1 mA;
        if (FI2 == UTL_VOID) {
            // TODO: put back this line and remove the next line when FW supports power consumption
            //FI2 = 3 mA;
            FI2 = 2 mA;
        }
        std::stringstream forceCurrentInfo;
        forceCurrentInfo << "checkConnectionResistance(FromPins = " << FromPins << ", ToPins = " << ToPins << ", LoLimit = " << LoLimit << ", HiLimit = " << HiLimit << ", FI1 = " << FI1 << ", FI2 = " << FI2 << ")";
        DLOG.DebugText(forceCurrentInfo.str().c_str());

        DIGITAL.Initialize(FromPins + ToPins);

        VI.Initialize(FromPins + ToPins);
        VI.Force(ToPins, VI_FORCE_V, 0 mV, 40 mV, MAX_ICLAMP);
        VI.Force(FromPins, VI_FORCE_I, 0 mA, 4 mA, 40 mV, -100 mV);

        // Connect the VI
        VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

        // Initialize all the pins, before the measurement
        VI.InitializeMeasure(FromPins + ToPins);

        // Set the measurement parameters
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureSamples(FromPins + ToPins, 128);

        // Set up for ToPins
        // Force 0V on 50 mA range. Do not measure
        VI.ForceV(ToPins, 0.0);
        VI.SetMeasureIRange(ToPins, 4e-3);
        VI.SetMeasureVRange(FromPins, -1.0); // using -2V range since some measured values can be negative

        // Setup for FromPins
        utl_IPinML iFromPins = UTL_GetInternalPinML (FromPins);
        const char *fromPinsHWTypeFamilyName = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(iFromPins.Begin()->GetHardwareType());

        // Setup for FromPins (1st measurement)
        // Force FI1 (1 mA) on 4mA range,  Measure Voltage, save M1
        if (fromPinsHWTypeFamilyName == LTXC::PHX_PD3x::UTL_PHX_DIGITAL_TYPE_PD)
            VI.Force(FromPins, VI_FORCE_I, FI1, FI1, 2.0 V, -2.0 V); // PD3x
        else
            VI.Force(FromPins, VI_FORCE_I, FI1, FI1, 2.0 V, -1.0 V); // GX1 or DPIN96

        TIME.Wait(200e-3);
        FloatM1D ResultsAtFI1;
        FloatM simValue1(8*FI1); // 8 Ohm * 1mA = 8mV
        VI.MeasureVAverage(FromPins, ResultsAtFI1, simValue1);
        FloatM1D expVminValAtFI1(FromPins.GetNumPins(), -0.25);
        FloatM1D expVmaxValAtFI1(FromPins.GetNumPins(), +0.25);
        localResult = DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "checkConnectionResistance() - ResultsAtFI1", UTL_VOID, UTL_VOID, dlogMinorID, ER_PASS, false);
        if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
            DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "checkConnectionResistance() - ResultsAtFI1", UTL_VOID, UTL_VOID, dlogMinorID, ER_PASS, true);
        CHECK_EQUAL(TM_PASS, localResult);
        testResult = DLOG.AccumulateResults(testResult, localResult);
        if ((RunTime.BreakpointActive("OnFail") && localResult.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"checkConnectionResistance - 1st Measurement");
        }

        // Setup for FromPins (2nd measurement)
        // Force FI2 (3 mA) on 4mA range,  Measure Voltage,  save M2
        if (fromPinsHWTypeFamilyName == LTXC::PHX_PD3x::UTL_PHX_DIGITAL_TYPE_PD)
            VI.Force(FromPins, VI_FORCE_I, FI2, FI2, 2.0 V, -2.0 V); // PD3x
        else
            VI.Force(FromPins, VI_FORCE_I, FI2, FI2, 2.0 V, -1.0 V); // GX1 or DPIN96

        TIME.Wait(200e-3);
        FloatM1D ResultsAtFI2;
        FloatM simValue2(8*FI2); // 8 Ohm * 3mA = 24mV
        VI.MeasureVAverage(FromPins, ResultsAtFI2, simValue2);
        FloatM1D expVminValAtFI2(FromPins.GetNumPins(), -0.25);
        FloatM1D expVmaxValAtFI2(FromPins.GetNumPins(), +0.25);
        localResult = DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "checkConnectionResistance() - ResultsAtFI2", UTL_VOID, UTL_VOID, dlogMinorID+10, ER_PASS, false);
        if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
            DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "checkConnectionResistance() - ResultsAtFI2", UTL_VOID, UTL_VOID, dlogMinorID+10, ER_PASS, true);
        CHECK_EQUAL(TM_PASS, localResult);
        testResult = DLOG.AccumulateResults(testResult, localResult);
        if ((RunTime.BreakpointActive("OnFail") && localResult.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"checkConnectionResistance - 2nd Measurement");
        }

        // Compute the resitance
        FloatM1D Resistance(FromPins.GetNumPins(), 0);
        Resistance = (ResultsAtFI2 - ResultsAtFI1) / (FI2 - FI1);
        FloatM1D expRminVal(FromPins.GetNumPins(), LoLimit);
        FloatM1D expRmaxVal(FromPins.GetNumPins(), HiLimit);
        localResult = DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "checkConnectionResistance() - Resistance", UTL_VOID, UTL_VOID, dlogMinorID+20, ER_PASS, false);
        if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
            DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "checkConnectionResistance() - Resistance", UTL_VOID, UTL_VOID, dlogMinorID+20, ER_PASS, true);
        CHECK_EQUAL(TM_PASS, localResult);
        testResult = DLOG.AccumulateResults(testResult, localResult);
        if ((RunTime.BreakpointActive("OnFail") && localResult.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"checkConnectionResistance - Resistance");
        }

        VI.Force(ToPins, VI_FORCE_V, 0 mV, 40 mV, MAX_ICLAMP);
        VI.Force(FromPins, VI_FORCE_I, 0 mA, 4 mA, 10 mV, -10 mV);

        // Disconnect the VI
        VI.Disconnect(FromPins + ToPins);

        TestProg.SetDatalogFilter(savedDlogFilter);

        return (testResult);
    } // checkConnectionResistance

    //--------------------------------------------------------------------------------
    // This section has untility functions and constants to support CalData structures
    //--------------------------------------------------------------------------------

    double const maxPmuCalRegIntCoeff =   32767;
    double const minPmuCalRegIntCoeff =  -32768;
    double const maxPmuCalRegIntGain =    65535;
    double const maxAdcCalRegIntCoeff =  262143;
    double const minAdcCalRegIntCoeff = -262144;
    double const maxAdcCalRegIntGain =   524287;

    // Convert floating-point coefficients to interger.
    // Clamps the result based on the min and max values passed as args
    // and return resulting interger.
    int convertFpToIntCoeffs(double fpCoeff, double clsb, int minIntVal, int maxIntVal)
    {
        int result(0);
        int intCoeff(0);

        intCoeff = lround(fpCoeff / clsb);

        if (intCoeff < minIntVal)
            result = minIntVal;
        else if (intCoeff > maxIntVal)
            result = maxIntVal;
        else
            result = intCoeff;

        return result;
    }

    // Return the full-scale voltage or current for the specified range.
    // Args:
    //    Rail     - 0 or 1 (low or high voltage rail)
    //    mIdx     - 0 = MV, 1 = MI
    //    rangeIdx - 0 or 1 for MV, or 0 to 3 for MI (4 current ranges)
    double getAdcFullScale(int rail, int mIdx, int rangeIdx)
    {
        double fs = 0.0;
        if (mIdx == 0) {
            // MV, see PD3x func spec, register ADC_CAL.
            if (rail == 0) {
                if (rangeIdx == 0)
                    fs = 25.0;
                else if (rangeIdx == 1)
                    fs = 6.25;
            }
            else if (rail == 1) {
                if (rangeIdx == 0)
                    fs = 27.0;
                else if (rangeIdx == 1)
                    fs = 25.0;
            }
        }
        else if (mIdx == 1) {  // MI
            // Full-scale current value is independent of rail
            // Ranges are 4uA, 40uA, 400uA or 4mA
            if ((rangeIdx >= 0) && (rangeIdx <= 3))
                fs = (pow(10.0, rangeIdx) * 4e-6);
        }

        return fs;
    }

#if 0
    // Return the full-scale voltage or current for the specified range.
    // Args:
    //    mIdx     - 0 = FV, 1 = Vref, etc.
    //    rangeIdx - 0 or 1 (low or high rail select)
    // Return:
    //    minVal   - min value for range
    //    maxVal   - max value for range
    void getPmuFullScale(int mIdx, unsigned rangeIdx,
        double &minVal, double &maxVal)
    {
        double const fvMinval[] = {-12.5, -2};
        double const fvMaxval[] = { 12.5, 25};
        minVal = 0.0;
        maxVal = 0.0;
        if (rangeIdx > 1) {
            return;   // unsupported range
        }

        switch (mIdx) {
        case 0:  // FV
        case 1:  // Vref
            minVal = fvMinval[rangeIdx];
            maxVal = fvMaxval[rangeIdx];
            break;
        default:
            cout << "Warning:  unhandled case in " << __FILE__ << " line " << __LINE__ << endl;
            break;
        }
        return;
    }
#endif

    // These are the LSB weights for C0.  C1 is always 1/(2**18), and C2 and
    // C3 are calculated relative to C0.
    const double local_ADC_CAL_CALDAT_LSB_arr[] = {
    // Rail 0
    ADC_CAL_CALDAT_LSB_arr[0],          // MV0
    ADC_CAL_CALDAT_LSB_arr[1],          // MV1
    ADC_CAL_CALDAT_LSB_arr[2],          // MI IR0
    ADC_CAL_CALDAT_LSB_arr[3],          // MI IR1
    ADC_CAL_CALDAT_LSB_arr[4],          // MI IR2
    ADC_CAL_CALDAT_LSB_arr[5],          // MI IR3
    ADC_CAL_CALDAT_LSB_arr[6],          // MI CMRR0
    ADC_CAL_CALDAT_LSB_arr[7],          // MI CMRR1
    ADC_CAL_CALDAT_LSB_arr[8],          // MI CMRR2
    ADC_CAL_CALDAT_LSB_arr[9],          // MI CMRR3
    // Rail 1
    ADC_CAL_CALDAT_LSB_arr[0] * 2.0,    // MV0
    ADC_CAL_CALDAT_LSB_arr[0],          // MV1
    ADC_CAL_CALDAT_LSB_arr[2],          // MI IR0
    ADC_CAL_CALDAT_LSB_arr[3],          // MI IR1
    ADC_CAL_CALDAT_LSB_arr[4],          // MI IR2
    ADC_CAL_CALDAT_LSB_arr[5],          // MI IR3
    ADC_CAL_CALDAT_LSB_arr[6],          // MI CMRR0
    ADC_CAL_CALDAT_LSB_arr[7],          // MI CMRR1
    ADC_CAL_CALDAT_LSB_arr[8],          // MI CMRR2
    ADC_CAL_CALDAT_LSB_arr[9],          // MI CMRR3
    };

    // These are the LSB weights for C0.  C1 is always 1/(2**17), and C2 and
    // C3 are calculated relative to C0.
    const double local_PE_CAL_VAL_LSB_arr[] = {
    // Rail 0
    PE_CAL_VAL_LSB_arr[1],      // FV
    PE_CAL_VAL_LSB_arr[1],      // VREF
    PE_CAL_VAL_LSB_arr[1],      // VclampHi
    PE_CAL_VAL_LSB_arr[1],      // VclampLo
    PE_CAL_VAL_LSB_arr[0],      // Isnk
    PE_CAL_VAL_LSB_arr[0],      // Isrc
    PE_CAL_VAL_LSB_arr[0],      // Iclamp+
    PE_CAL_VAL_LSB_arr[0],      // Iclamp-
    PE_CAL_VAL_LSB_arr[1],      // Voh
    PE_CAL_VAL_LSB_arr[1],      // Vol
    PE_CAL_VAL_LSB_arr[0],      // IsnkSubRng
    PE_CAL_VAL_LSB_arr[0],      // IsrcSubRng
    PE_CAL_VAL_LSB_arr[0],      // Iclamp+SubRng
    PE_CAL_VAL_LSB_arr[0],      // Iclamp-SubRng
    // Rail 1
    PE_CAL_VAL_LSB_arr[1],      // FV
    PE_CAL_VAL_LSB_arr[1],      // VREF
    PE_CAL_VAL_LSB_arr[1],      // VclampHi
    PE_CAL_VAL_LSB_arr[1],      // VclampLo
    PE_CAL_VAL_LSB_arr[0],      // Isnk
    PE_CAL_VAL_LSB_arr[0],      // Isrc
    PE_CAL_VAL_LSB_arr[0],      // Iclamp+
    PE_CAL_VAL_LSB_arr[0],      // Iclamp-
    PE_CAL_VAL_LSB_arr[1],      // Voh
    PE_CAL_VAL_LSB_arr[1],      // Vol
    PE_CAL_VAL_LSB_arr[0],      // IsnkSubRng
    PE_CAL_VAL_LSB_arr[0],      // IsrcSubRng
    PE_CAL_VAL_LSB_arr[0],      // Iclamp+SubRng
    PE_CAL_VAL_LSB_arr[0],      // Iclamp-SubRng
    };
}

//--------------------------------------------------------------------------------
// This section has the test functions to support both 12p5V and 25V compliance modes
//--------------------------------------------------------------------------------

// Required test that cannot be skipped.
// Figure out what Adapterboard to be used based on compliance mode selected and if SQA jig is used or not from the env.
// Initialize the global valuables (vZeroRefM1Ds, iZeroRefM1Ds, and resistorM1Ds) to default values in case
// the CalResistors test is not executed.
//
// For SQA test: PD3x slot 5 and GX1 or DPIN96 slot 14.
//     AdapterBoards: GX1_PD3x_4Sites_12p5V/GX1_PD3x_4Sites_25V or DPIN96_PD3x_4Sites_12p5V/DPIN96_PD3x_4Sites_25V
//
// For multi board test, here are the PD3x/GX1 slot pairs: 5/14, 2/3, 16/4, 12/10
//     AdaperBoards:
//         1 pair of PD3x/GX1  slots (5/14):                    GX1_PD3x_4Sites_12p5V/GX1_PD3x_4Sites_25V
//         2 pairs of PD3x/GX1 slots (5/14), 2/3):              GX1_PD3x_8Sites_12p5V/GX1_PD3x_8Sites_25V
//         3 pairs of PD3x/GX1 slots (5/14), 2/3, 16/4):        GX1_PD3x_12Sites_12p5V/GX1_PD3x_12Sites_25V
//         4 pairs of PD3x/GX1 slots (5/14), 2/3, 16/4, 12/10): GX1_PD3x_16Sites_12p5V/GX1_PD3x_16Sites_25V
// If the setup will have different pairs of slots, make sure the update the adapterboard accordingly.

bool isGx1Installed(false), isDpin96Installed(false), isPd3xInstalled(false);

void DoGlobalInit(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("GlobalInit")));

    isPd3x = pd3xRsrc.any();
    std::string adapterName("");
    if (!isPd3x) {
        std::cout << "No PD3x instrument exists." << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaGlobalInit"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping GlobalInit" << endl;
        return;
    }

    const double defConfigVs  [cpmSize] = {  12.5,  25.0 };
    const double defVclampsMax[cpmSize] = {  12.5,  25.0 };
    const double defVclampsMin[cpmSize] = { -12.5, -2.0  };
    const double defFVranges  [cpmSize] = {  12.5,  25.0 };
    const double defMVranges  [cpmSize] = {  12.5,  25.0 };
    const double defRailVsMax [cpmSize] = {  12.5,  25.0 };
    const double defRailVsMin [cpmSize] = { -12.5, -2.0  };

    IMPORT_UT_CONTEXT();
    {
        const ComplianceModeS cpm(cpms[cpmIdx]);
        const bool isVtap(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
        std::string adapterName;
        IntS imaMod(SYS.GetIMAModuleNumber());
        int numImas(SYS.GetNumberOfIMAModules());

        if (!isMultiSlotTest()) {
            const int gx1OrDpin96SlotEnv(getGx1OrDpin96SlotEnv());
            // if env is not set, use default slot (14 or 4); otherwise, use the slot from env
            const int gx1Dpin96Slot(gx1OrDpin96SlotEnv == -1 ? (isVtap ? (imaMod ? 36 : 4) : (imaMod ? 46 : 14)) : gx1OrDpin96SlotEnv);

            const int pd3xSlotEnv(getPd3xSlotEnv());
            // if env is not set, use default slot (5); otherwise, use the slot from env
            const int pd3xSlot(pd3xSlotEnv == -1 ? (imaMod ? 37 : 5) : pd3xSlotEnv);
            //std::cout << "gx1Dpin96Slot=" << gx1Dpin96Slot << ", pd3xSlot=" << pd3xSlot << std::endl;

            BoolS isGx1Dpin96SlotValid(false);
            BoolS isPd3xSlotValid(false);
            BoardInfoStruct gx1Dpin96Info = SYS.TesterBoardInfo(TESTHEAD_CRATE, gx1Dpin96Slot, isGx1Dpin96SlotValid);
            BoardInfoStruct pd3xInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, pd3xSlot, isPd3xSlotValid);

            if ((isGx1Dpin96SlotValid && ((strcmp(gx1Dpin96Info.PartName, "PHX_GX1") == 0) || (strcmp(gx1Dpin96Info.PartName, "PHX_GX1_256") == 0))) &&
                (isPd3xSlotValid && ((strcmp(pd3xInfo.PartName, "PHX_PD3x") == 0))))
            {
                isGx1Installed = true;
                isPd3xInstalled = true;
                adapterName = (cpmIdx == cpmIdx12p5V ? "GX1_PD3x_4Sites_12p5V" : "GX1_PD3x_4Sites_25V");
                if (numImas > 1)
                    adapterName += "_Mima";
                if (isVtap)
                    adapterName += "_DxV";
            }
            else if ((isGx1Dpin96SlotValid && ((strcmp(gx1Dpin96Info.PartName, "PHX_DD1096_32") == 0) || (strcmp(gx1Dpin96Info.PartName, "PHX_DD1096_64") == 0))) &&
                     (isPd3xSlotValid && ((strcmp(pd3xInfo.PartName, "PHX_PD3x") == 0))))
            {
                isDpin96Installed = true;
                isPd3xInstalled = true;
                adapterName = (cpmIdx == cpmIdx12p5V ? "DPIN96_PD3x_4Sites_12p5V" : "DPIN96_PD3x_4Sites_25V");
                if (numImas > 1)
                    adapterName += "_Mima";
                if (isVtap)
                    adapterName += "_DxV";
            }

            if (!isGx1Installed && !isDpin96Installed){
                CHECK(false);
                cout << endl << endl << "DoGlobalInit failed, no GX1 or DPIN96 installed" << endl;
                return;
            }
            if(!isPd3xInstalled){
                CHECK(false);
                cout << endl << endl << "DoGlobalInit failed, no PD3x installed" << endl;
                return;
            }
            std::cout << "not MUltiSlot adapterName = " << adapterName << std::endl;
        } else {
            const int numOfBoards(64);
            int numOfPd3xBoards(0);
            int numOfGx1Boards(0);
            BoardInfoStruct slotInfo;
            BoolS isSoltValid(false);
            for (int slot(1); slot < numOfBoards; ++slot){
                slotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, isSoltValid);
                if ((isSoltValid) && ((strcmp(slotInfo.PartName, "PHX_PD3x") == 0)))
                    ++numOfPd3xBoards;
                if ((isSoltValid) && ((strcmp(slotInfo.PartName, "PHX_GX1") == 0) || (strcmp(slotInfo.PartName, "PHX_GX1_256") == 0)))
                    ++numOfGx1Boards;
            }
            if (numOfPd3xBoards == 0 || numOfGx1Boards == 0) {
                cout << "No PD3x or GX1 board in the tester" << endl;
                ABDone = false;
                CHECK(ABDone == true);
                return;
            }
            const int numPairsOfBoards(numOfGx1Boards < numOfPd3xBoards ? numOfGx1Boards : numOfPd3xBoards);
            isGx1Installed = true;

            switch (numPairsOfBoards) {
            case 1:
                adapterName = (cpmIdx == cpmIdx12p5V ? "GX1_PD3x_4Sites_12p5V" : "GX1_PD3x_4Sites_25V");
                if (numImas > 1)
                    adapterName +="_Mima";
                if (isVtap)
                    adapterName += "_DxV";
            break;
            case 2:
                adapterName = (cpmIdx == cpmIdx12p5V ? "GX1_PD3x_8Sites_12p5V" : "GX1_PD3x_8Sites_25V");
                break;
            case 3:
                adapterName = (cpmIdx == cpmIdx12p5V ? "GX1_PD3x_12Sites_12p5V" : "GX1_PD3x_12Sites_25V");
                break;
            case 4:
            default:
                adapterName = (cpmIdx == cpmIdx12p5V ? "GX1_PD3x_16Sites_12p5V" : "GX1_PD3x_16Sites_25V");
                break;
            }
            std::cout << "MUltiSlot adapterName = " << adapterName << std::endl;

        }

        Loadboard* lb = (Loadboard *)TR_FindSymbol(adapterName.c_str(), EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            std::cout << "Adapter = " << adapterName << std::endl;
            SharedMemory::lock shmLock; // get semaphore to access shared memory
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            ABDone = true;
        }
        CHECK(ABDone == true);

        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        PinML pins6p25License("pgAllRes + pgFnmvMeas");
        CHECK(pins6p25License.Valid());
        utl_IPinML iPins(UTL_GetInternalPinML(pins));

        const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
            int const slotId(sItr->getSlotId());
            std::cout << "PD3x Slot = " << slotId
                << ", BoardRevision = " << RuntimeManager::Reference().getBoardRevision(slotId)
                << std::endl;
        }
#if 0
        // Keep this code for debugging
        IntM1D boardRevisionM1D;
        RuntimeManager::Reference().getBoardRevision(iPins, boardRevisionM1D);
        utl_IPinMLIter pinItr;
        utl_IRWIntM1DIter boardRevisionItr(boardRevisionM1D, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            std::cout << "PD3x Slot = " << pinItr->GetBoardSlot()
                << ", Chan = " << pinItr->GetBoardChannel()
                << ", BoardRevision = " << (*boardRevisionItr)
                << std::endl;
        }
#endif
        for (int resIdx = 0; resIdx < sqaResSize; ++resIdx) {
            PinML const resPins(sqaResPgs[resIdx]);
            // initialize voltage reference at forcing 0V
            FloatM1D vZeroRefM1D(resPins.GetNumPins(), 0.0);
            vZeroRefM1Ds[cpmIdx][resIdx] = vZeroRefM1D;

            // initialize current reference at forcing 0V
            FloatM1D iZeroRefM1D(resPins.GetNumPins(), 0.0);
            iZeroRefM1Ds[cpmIdx][resIdx] = iZeroRefM1D;

            // initiaize resistor default values
            FloatM1D expectResistorM1D(resPins.GetNumPins());
            FloatM1D resistorM1D(resPins.GetNumPins());
            switch (resIdx) {
            case 0:
                expectResistorM1D = r300; // 300 Ohms
                expectResistorM1Ds[cpmIdx][resIdx] = expectResistorM1D;
                resistorM1D = r300; // 300 Ohms
                resistorM1Ds[cpmIdx][resIdx] = resistorM1D;
                break;
            case 1:
                expectResistorM1D = r3K; // 3K Ohms
                expectResistorM1Ds[cpmIdx][resIdx] = expectResistorM1D;
                resistorM1D = r3K; // 3K Ohms
                resistorM1Ds[cpmIdx][resIdx] = resistorM1D;
                break;
            case 2:
                expectResistorM1D = r30K; // 30K Ohms
                expectResistorM1Ds[cpmIdx][resIdx] = expectResistorM1D;
                resistorM1D = r30K; // 30K Ohms
                resistorM1Ds[cpmIdx][resIdx] = resistorM1D;
                break;
            case 3:
                expectResistorM1D = r300K; // 300K Ohms
                expectResistorM1Ds[cpmIdx][resIdx] = expectResistorM1D;
                resistorM1D = r300K; // 300K Ohms
                resistorM1Ds[cpmIdx][resIdx] = resistorM1D;
                break;
            default:
                break;
            }
        }

        const double defConfigV(defConfigVs[cpmIdx]);
        const double defVclampMax(defVclampsMax[cpmIdx]);
        const double defVclampMin(defVclampsMin[cpmIdx]);
        const double defFVrange(defFVranges[cpmIdx]);
        const double defMVrange(defMVranges[cpmIdx]);
        const double defRailVMax(defRailVsMax[cpmIdx]);
        const double defRailVMin(defRailVsMin[cpmIdx]);

        // Test VI.Initialize section:

        if (isDebug) {
            clearFifoQueue(pins);
            setTraceDbgNum(pins, 1); // start trace
            Breakpoint("GlobalInit: 1. start trace");
        }
        VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
        UnitTestSetupObjects setupObjects("SyncTable1");
        CHECK(setupObjects.Valid());

        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync1");
        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync1");
        VI.SetMeasureTriggerDelay(pins, 1e-6);
        VI.SetMeasureVRange(pins, 7.0);
        VI.SetClampsI(pins, 1e-3, -1e-3);
        VI.SetClampsV(pins, 8.0, -1.0);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            setTraceDbgNum(pins, 2); // after connect local
            Breakpoint("GlobalInit: 2. after connect local");
        }
        VI.ForceV(pins, 5.0, 6.0);
        if (isDebug) {
            setTraceDbgNum(pins, 3); // after force 5V
            Breakpoint("GlobalInit: 3. after force 5V");
        }
        VI.ForceI(pins, 1e-3, 2e-3);
        VI.SetMeasureSamples(pins, 20);
        VI.SetSamplesAverageCount(pins, 10);
        VI.SetMeasureDelay(pins, 10e-6);
        VI.SetInvalidMeasureValue(pins, -9999.9);
        VI.SetMeasureMethod(MEASURE_SERIAL);
        VI.SetRailsV(pins, 15.0, -1.5);
        VI.SetTimeout(3.0);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        VI.Wait(pins); // wait for the measurement to be completed

        VI.Initialize(pins); // test Initialize API
        if (isDebug) {
            setTraceDbgNum(pins, 4); // after initialize
            Breakpoint("GlobalInit: 4. after initialize");
        }

        const int numPins(pins.GetNumPins());

        // Connect
        VIConnectPathM1D connectPathM1D(numPins);
        VIConnectModeM1D connectModeM1D(numPins);
        readPmuConnect(pins, connectPathM1D, connectModeM1D);
        if (isDebug) {
            setTraceDbgNum(pins, 5); // after read connect state
            Breakpoint("GlobalInit: 5. after read connect state");
        }
        CHECK_EQUAL(VI_DISCONNECTED, connectPathM1D);
        CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);

        // sync/trigger
        ConnectStateM1D connectStateM1D(numPins);
        FloatM1D trigDelayM1D(numPins);
        readTriggerConnect(pins, connectStateM1D, trigDelayM1D);
        if (isDebug) {
            setTraceDbgNum(pins, 6); // after read trigger connect
            Breakpoint("GlobalInit: 6. after read trigger connect");
        }
        CHECK_EQUAL(CONNECT_OFF, connectStateM1D);
        CHECK_CLOSE(DEF_MEASURE_TRIGGER_DELAY, trigDelayM1D, MEASURE_TRIGGER_DELAY_LSB);

        // Force/Clamps
        FloatM1D fvReadM1D(numPins);
        FloatM1D fiClampReadM1D(numPins);
        VIForceTypeM1D forceTypeM1D(numPins);
        readPmuVForce(pins, fvReadM1D, fiClampReadM1D, forceTypeM1D);
        if (isDebug) {
            setTraceDbgNum(pins, 7); // after read forceV
            Breakpoint("GlobalInit: 7. after read forceV");
        }

        CHECK_CLOSE(DEF_VOLTAGE, fvReadM1D, PE_FV_REF_VAL_LSB);
        CHECK_CLOSE(MAX_ICLAMP, fiClampReadM1D, PE_ICLAMP_REF_VAL_LSB);

        CHECK_EQUAL(VI_FORCE_V, forceTypeM1D);

        FloatM1D iForceReadM1D(numPins);
        FloatM1D vClampLoReadM1D(numPins);
        FloatM1D vClampHiReadM1D(numPins);
        readPmuIForce(pins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        CHECK_CLOSE(DEF_CURRENT, iForceReadM1D, PE_FI_REF_VAL_LSB);

        CHECK_CLOSE(defVclampMin, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
        CHECK_CLOSE(defVclampMax, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);

        // Measure
        FloatM1D mvRangeReadM1D(numPins);
        readPmuVrange(pins, mvRangeReadM1D);
        CHECK_CLOSE(defMVrange, mvRangeReadM1D, 1e-10);
        FloatM1D miRangeReadM1D(numPins);
        readPmuIrange(pins, miRangeReadM1D);
        CHECK_CLOSE(DEF_MI_RANGE, miRangeReadM1D, 1e-10);
        VIMeasureTypeM1D measTypeM1D(numPins);
        UnsignedM1D sampleM1D(numPins);
        UnsignedM1D avgCountM1D(numPins);
        FloatM1D measDelayM1D(numPins);
        readMeasEngine(pins, measTypeM1D, sampleM1D, avgCountM1D, measDelayM1D);
        CHECK_EQUAL(VI_MEASURE_I, measTypeM1D);
        CHECK_EQUAL(DEF_MEASURE_SAMPLES, sampleM1D);
        CHECK_EQUAL(DEF_MEASURE_SAMPLES_AVGCOUNT, avgCountM1D);
        CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, measDelayM1D, MEASURE_SAMPLE_PERIOD_LSB);

        // Test VI.InitializeMeasure section:

        // Set to high accuracy mode before using 6.25V range
        VI.SetAccuracy(pins6p25License, VI_ACCURACY_HIGH);

        VI.SetMeasureVRange(pins, 6.0);
        VI.SetMeasureSamples(pins, 30);
        VI.SetSamplesAverageCount(pins, 50);
        VI.SetMeasureDelay(pins, 20e-6);
        VI.SetInvalidMeasureValue(pins, -99999.9);
        VI.SetMeasureMethod(MEASURE_SERIAL);
        VI.SetMeasureTriggerDelay(pins, 2e-6);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
        VI.Wait(pins); // wait for the measurement to be completed

        VI.InitializeMeasure(pins); // test InitializeMeasure API

        readPmuVrange(pins, mvRangeReadM1D);
        CHECK_CLOSE(defMVrange, mvRangeReadM1D, 1e-10);
        readPmuIrange(pins, miRangeReadM1D);
        CHECK_CLOSE(DEF_MI_RANGE, miRangeReadM1D, 1e-10);
        readMeasEngine(pins, measTypeM1D, sampleM1D, avgCountM1D, measDelayM1D);
        CHECK_EQUAL(VI_MEASURE_I, measTypeM1D);
        CHECK_EQUAL(DEF_MEASURE_SAMPLES, sampleM1D);
        CHECK_EQUAL(DEF_MEASURE_SAMPLES_AVGCOUNT, avgCountM1D);
        CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, measDelayM1D, MEASURE_SAMPLE_PERIOD_LSB);
        readTriggerConnect(pins, connectStateM1D, trigDelayM1D);
        CHECK_CLOSE(DEF_MEASURE_TRIGGER_DELAY, trigDelayM1D, MEASURE_TRIGGER_DELAY_LSB);

        if (isDebug && checkFifoQueue(pins))
            std::cout << "FIFO queue is full or near full" << std::endl;
    }
}

// Enable extended validation for a pin/pingroup
void DoExtendedValidation(int cpmIdx)
{
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping GetReference: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaExtendedValidation"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping ExtendedValidation" << endl;
        return;
    }

    std::string const pinName("pgAllRes");
    char const IUname[] = "pd3x";
    char const drivername[] = "pd3x";

    int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
    UTL_AddValidationTypes(pinName.c_str(), &hwType, 1);
    dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

////////////////////////////////////////////////////////////////////////////////
// This HUT uses InterConnect_GX1_PD3x load board and relies on proper
//      connections between GX1/D96 and PD3x.
//      If this test fails (connections are not proper), do not execute other
//      tests that are using the loadboard inter connection
void DoLoadboardInterConnect(int cpmIdx)
{
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping LoadboardInterConnect: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaLoadboardInterConnect"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping LoadboardInterConnect" << endl;
        return;
    }
    loadboardInterConnectFail = false;

    IMPORT_UT_CONTEXT();
    {
        PinML digPins("pgFnmvForce"); // drv(GX1)
        CHECK(digPins.Valid());
        PinML pd3xPins("pgFnmvMeas"); // cmp(PD3x)
        CHECK(pd3xPins.Valid());

        // TODO: put back this line and remove the next line when FW supports power consumption
        //FloatM LoLimit(2), HiLimit(25);
        FloatM LoLimit(0), HiLimit(25);

        FloatS FI1(1 mA);
        // TODO: put back this line and remove the next line when FW supports power consumption
        //FloatS FI2(3 mA);
        FloatS FI2(2 mA);
        TMResultM CheckEven = checkConnectionResistance(digPins, pd3xPins, LoLimit, HiLimit, FI1, FI2, 1);
        CHECK(CheckEven == TM_PASS);
        TMResultM CheckOdd = checkConnectionResistance(pd3xPins, digPins, LoLimit, HiLimit, FI1, FI2, 2);
        CHECK(CheckOdd == TM_PASS);
        if ((CheckEven != TM_PASS) || (CheckOdd != TM_PASS))
            loadboardInterConnectFail = true;
    }
}

// Make sure that a cal data object can be instantiated for each PD3x board slot.
void DoGetReference(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("GetReference")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping GetReference: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaGetReference"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping GetReference" << endl;
        return;
    }

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins(UTL_GetInternalPinML(pins));
        iPins.DisableInvalidPins();
        Core::HWContext hwc;
        const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

        for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
            Core::ResourceItem const & firstRsrcItem(sItr->getFirstResourceItem());
            int const slotId(sItr->getSlotId());

            Core::HWContext::ResourcePusher pushit(hwc, *sItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*sItr);
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
            CHECK(instr != 0);
            if (instr) {
#ifdef GENERATE_CAL_FILE
                // Un-comment this block to generate an example cal file.
                PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(),
                    Core::InstrCal::FIELD_CAL, true /*isForceReload*/));
                calData.save();
                cout << "Save caldata for slot " << slotId << endl;   // delete this
#else
                PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(),
                    Core::InstrCal::READONLY_CAL, true /*isForceReload*/));
#endif
                cout << "Obtained caldata reference for slot " << slotId << endl;
            }
        }
    }
}

void DoCompareAdcDataWithHw(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("CompareAdcDataWithHw")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping CompareAdcDataWithHw: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaCompareAdcDataWithHw"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping CompareAdcDataWithHw" << endl;
        return;
    }

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins(UTL_GetInternalPinML(pins));
        iPins.DisableInvalidPins();
        Core::HWContext hwc;
        Core::Resource allRsrc("PD3x");
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        rsrc &= allRsrc;

        for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
            Core::ResourceItem const & firstRsrcItem(sItr->getFirstResourceItem());
            int const slotId(sItr->getSlotId());

            Core::HWContext::ResourcePusher pushit(hwc, *sItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*sItr);
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
            PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true));

            for (Core::RsrcItemIter itr(*sItr); !itr.atEnd(); ++itr) {
                int const chanId(itr.getInstrRelativeId());
                Core::HWContext::ResourcePusher pushit(hwc, *itr);
                reg.setResource(hwc.getResource());

                // MV, MI, and CMRR
                int const rail(cpmIdx);
                for (int mIdx(0); mIdx < 3; ++mIdx) {

                    const char * calNames[] = {"MV", "MI", "CMRR"};
                    const char * mCalName = calNames[mIdx];
                    // Offsets into ADC_CAL hydrant
                    int const offsets[] = {0, 8, 24};
                    int const mCalDataOffset = offsets[mIdx];
                    int const railOffset = 28;
                    int numMvRanges(0);
                    double fullScale(0);  // FS range of measurement, e.g. -2 to +25 = fullScale 27V
                    if (rail == 0) {
                        numMvRanges = PHX_PD3x::ADC_VRANGE_MAX_RAIL0;
                    }
                    else {
                        numMvRanges = PHX_PD3x::ADC_VRANGE_MAX_RAIL1;
                    }
                    int const numRanges = (mIdx == 0) ? numMvRanges : PHX_PD3x::MI_RANGE_MAX ;
                    int numCoeff  = Core::InstrCal::COEFF_MAX;
                    if (mIdx == 2)
                        numCoeff = 1;   // CMRR has only 1 coeff
                    int lsbOffset = 0;
                    // Where to find LSB values in the array
                    switch (mIdx) {
                    case 0:  // MV LSBs
                        lsbOffset = 0; break;
                    case 1:  // MI
                        lsbOffset = 2; break;
                    case 2:  // MI CMRR
                        lsbOffset = 6; break;
                    };
                    for (int rangeIdx(0); rangeIdx < numRanges; ++rangeIdx) {

                        double fullScale = getAdcFullScale(rail, mIdx, rangeIdx);
                        // 0-3 for C0,C1,C2,C3
                        unsigned int regValue((rangeIdx * numCoeff + mCalDataOffset) + (rail * railOffset));
                        reg.write(ADC_CAL_P, regValue); // auto-increment
                        Cosmos::ConstArrayOfDouble mCoeff;
                        if (rail == 0) {
                            switch (mIdx) {
                            case 0:
                                mCoeff = calData.adc.mvRail0.getElement()[rangeIdx][chanId].getDArray(); break;
                            case 1:
                                mCoeff = calData.adc.miRail0.getElement()[rangeIdx][chanId].getDArray(); break;
                            case 2:
                                mCoeff = calData.adc.miCmrrRail0.getElement()[rangeIdx][chanId].getDArray(); break;
                            }
                        }
                        else {  // rail1
                            switch (mIdx) {
                            case 0:
                                mCoeff = calData.adc.mvRail1.getElement()[rangeIdx][chanId].getDArray(); break;
                            case 1:
                                mCoeff = calData.adc.miRail1.getElement()[rangeIdx][chanId].getDArray(); break;
                            case 2:
                                mCoeff = calData.adc.miCmrrRail1.getElement()[rangeIdx][chanId].getDArray(); break;
                            }
                        }
                        // Get LSB 0 and 1 (offset, gain) from the bit charts.
                        // Calculate LSB 2 and 3 relative to LSB 0.
                        double ADC_CAL_LSB [4] = {0,0,0,0};
                        ADC_CAL_LSB[0] = local_ADC_CAL_CALDAT_LSB_arr[(rail*10) + rangeIdx + lsbOffset];
                        ADC_CAL_LSB[1] = 1.0 / (pow(2.0, 18));
                        ADC_CAL_LSB[2] = 1.0 / (pow(2.0,36) * ADC_CAL_LSB[0]);
                        ADC_CAL_LSB[3] = 1.0 / (pow(2.0,54) * (ADC_CAL_LSB[0] * ADC_CAL_LSB[0]));
                        for (int idx(0); idx < numCoeff; ++idx) {
                            unsigned int const hwValue(reg.read(ADC_CAL) & ADC_CAL_CALDAT);
                            double const coeff(mCoeff[idx]);
                            unsigned int value(0);
                            if (idx == 1) { // for C1 or gain, it is an unsigned number
                                value = static_cast<unsigned>(lround(coeff / ADC_CAL_LSB[idx]));
                                // handle overflow
                                if (value > maxAdcCalRegIntGain)
                                    value = maxAdcCalRegIntGain;
                                value &= ADC_CAL_CALDAT;
                            } else { // for C0, C2, C3, it is a 2s-comp number
                                double const adjCoeff(coeff);
                                value = convertFpToIntCoeffs(adjCoeff, ADC_CAL_LSB[idx], minAdcCalRegIntCoeff, maxAdcCalRegIntCoeff);
                                value &= ADC_CAL_CALDAT;
                            }
                            if (isDebug) {
                                cout.precision(5);
                                cout << mCalName
                                    << ": slot=" << slotId
                                    << ", chanId=" << chanId
                                    << ", rail=" << rail
                                    << ", " << mCalName
                                    << ", rangeIdx=" << rangeIdx
                                    << ", C" << idx
                                    << setw(6)
                                    << ", coeff=" << coeff
                                    << hex
                                    << ", swValue=0x" << value
                                    << ", hwValue=0x" << hwValue
                                    << dec << endl;
                            }
                            CHECK_EQUAL(value, hwValue);
                        } // for idx
                    }  // for rangeIdx
                }  // for mIdx
            }  // RsrcItemItr
        }
    }
}

void DoCompareMasterDacDataWithHw(int cpmIdx)
{
    using namespace LTXC::PD3x;

    bool const isDebug(getDbgEnv().count(std::string("CompareMasterDacDataWithHw")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping CompareMasterDacDataWithHw: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaCompareMasterDacDataWithHw"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping CompareMasterDacDataWithHw" << endl;
        return;
    }

    const int rail(cpmIdx);

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins(UTL_GetInternalPinML(pins));
        iPins.DisableInvalidPins();

        Core::HWContext hwc;
        Core::Resource allRsrc("PD3x");
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        rsrc &= allRsrc;

        for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
            int const slotId(sItr->getSlotId());

            Core::HWContext::ResourcePusher pushit(hwc, *sItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*sItr);
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
            PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true));

            utl_IPinML slotPins(iPins);
            slotPins.FilterToTesterBusRsrc(*sItr);
            for (utl_IPinMLIter iPinItr = slotPins.Begin(); !iPinItr.End(); ++iPinItr) {
                Core::Resource ritem((*iPinItr).GetTesterBusResourceItem());
                int chanId(ritem.getInstrRelativeId());
                if ((chanId % 8) != 0)
                    continue;   // Master DAC is 1 per 8 channels
                chanId = chanId / 8;
                Core::HWContext::ResourcePusher pushit(hwc, ritem);
                reg.setResource(ritem);

                {
                    using namespace PHX_PD3x;  // for SPIutil
                    const char * mCalName = "MasterDac";
                    int const numRanges = PHX_PD3x::VRANGE_MAX;
                    int const numCoeff  = 5;

                    unsigned const signBits[5] = {0x02, 0x04, 0x08, 0x10, 0x20};
                    // Read from cal data struct
                    Cosmos::ArrayOfInt iCoeff(5);
                    Cosmos::ArrayOfInt Coeff3Lsb(5);
                    iCoeff = calData.dac.masterDac.getElement()[rail][chanId].getIArray();
                    for (int idx(0); idx < numCoeff; ++idx) {
                        // If the value from calfile is greater than what the PEIC
                        // register can hold, limit the value.
                        int const maxVal[] = {3, 9, 21, 45, 93};
                        if (iCoeff[idx] > maxVal[idx])
                            iCoeff[idx] = maxVal[idx];
                        else if (iCoeff[idx] < (-1*maxVal[idx]))
                            iCoeff[idx] = (-1 * maxVal[idx]);

                        // Convert from 1-LSB weighted values (as saved in
                        // calfile) to 3-LSB weighted values (as stored in PEIC).
                        // Add 1 before division so 2 rounds to 3.
                        if (iCoeff[idx] >= 0) {
                            Coeff3Lsb[idx] = ((iCoeff[idx] + 1) / 3);
                        }
                        else {
                            // First convert to a positive 2s-comp number,
                            // then OR the sign bit.
                            Coeff3Lsb[idx]  = (((-1 * iCoeff[idx]) + 1) / 3);
                            Coeff3Lsb[idx] |= signBits[idx];
                        }
                    }
                    // Read from PEIC
                    unsigned spiCmd = PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
                        PMU_SEQUENTIAL, PMU_REGISTER, PMU_CENTRAL,
                        0/*channel*/, 0/*dacFunc*/, 5/*rsrcAddr*/);
                    unsigned data5 = PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd,
                        (Coeff3Lsb[3] << 7 | Coeff3Lsb[4]) /*simval*/);
                    spiCmd = PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
                        PMU_SEQUENTIAL, PMU_REGISTER, PMU_CENTRAL,
                        0/*channel*/, 0/*dacFunc*/, 6/*rsrcAddr*/);
                    unsigned data6 = PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd,
                        (Coeff3Lsb[0] << 9 | Coeff3Lsb[1] << 5 | Coeff3Lsb[2] << 0));
#if 0
                    cout << "data5 = 0x" << hex << data5 << dec << endl;
                    cout << "data6 = 0x" << hex << data6 << dec << endl;
#endif

                    // Unpack data from PEIC.  Hardware values are 2s-comp
                    // signed integers.  Refer to Triton / Mt Evans data
                    // sheet, central registers table.
                    int hwValue[5] = {0,0,0,0,0};
                    hwValue[0] = (data6 & 0x0600) >> 9;
                    hwValue[1] = (data6 & 0x00E0) >> 5;
                    hwValue[2] = (data6 & 0x000F) >> 0;
                    hwValue[3] = (data5 & 0x0F80) >> 7;
                    hwValue[4] = (data5 & 0x003F) >> 0;
                    //
                    for (int idx(0); idx < numCoeff; ++idx) {
                        // If it's a negative number (in sign-mag format), convert
                        // to a positive sign-mag number, and then convert to a
                        // negative number in 2s-comp format.  See tables 32-36 of
                        // the PEIC data sheet.
                        if (hwValue[idx] & signBits[idx]) {
                            hwValue[idx] = hwValue[idx] ^ signBits[idx];  // clear sign bit
                            hwValue[idx] *= -1;
                        }
                    }

                    for (int idx(0); idx < numCoeff; ++idx) {
                        if (isDebug)
                        {
                            cout << mCalName
                                << ": slot=" << slotId
                                << ", chanId%8=" << chanId
                                << ", rail=" << rail
                                << ", " << mCalName
                                << ", C" << idx
                                << ", calValue=" << iCoeff[idx]
                                << ", Coeff3Lsb=" << Coeff3Lsb[idx]
                                << ", hwValue=" << hwValue[idx]
                                << dec << endl;
                        }
                        if (iCoeff[idx] >= 0)
                            CHECK_EQUAL(Coeff3Lsb[idx], hwValue[idx]);
                        else
                            CHECK_EQUAL(-1 * (Coeff3Lsb[idx] ^ signBits[idx]), hwValue[idx]);
                    } // for idx
                }
            }  // RsrcItemIter

            for (utl_IPinMLIter iPinItr = slotPins.Begin(); !iPinItr.End(); ++iPinItr) {
                Core::Resource ritem((*iPinItr).GetTesterBusResourceItem());
                int chanId(ritem.getInstrRelativeId());
                if ((chanId % 8) != 0)
                    continue;   // Master DAC is 1 per 8 channels
                chanId = chanId / 8;
                Core::HWContext::ResourcePusher pushit(hwc, ritem);
                reg.setResource(ritem);

                {
                    using namespace PHX_PD3x;  // for SPIutil
                    const char * mCalName = "MasterDacLUT";
                    int const numRanges = PHX_PD3x::VRANGE_MAX;
                    int const numCoeff  = 2048;

                    // Read from cal data struct
                    Cosmos::ArrayOfInt iCoeff(numCoeff);
                    iCoeff = calData.dac.masterDacLUT.getElement()[rail][chanId].getIArray();

                    for (int idx(0); idx < numCoeff; idx+=0x10) {

                        unsigned int setAddr = PE_MSTR_DAC_LOOKUP_P_ADR_WE | (idx << PE_MSTR_DAC_LOOKUP_P_ADR_OFFSET);
                        reg.write(PE_MSTR_DAC_LOOKUP_P, setAddr);//auto-increment

                        unsigned int const value(reg.read(PE_MSTR_DAC_LOOKUP) & PE_MSTR_DAC_LOOKUP_VAL);

                        if (isDebug)
                        {
                            cout << mCalName
                                << ": slot=" << slotId
                                << ", chanId%8=" << chanId
                                << ", rail=" << rail
                                << ", " << mCalName
                                << ", C" << idx << hex
                                << ", calValue=" << iCoeff[idx]
                                << ", hwValue=" << value
                                << dec << endl;
                        }

                        CHECK_EQUAL(iCoeff[idx], value);
                    }
                }
            }  // RsrcItemIter

            for (utl_IPinMLIter iPinItr = slotPins.Begin(); !iPinItr.End(); ++iPinItr) {
                Core::Resource ritem((*iPinItr).GetTesterBusResourceItem());
                int chanId(ritem.getInstrRelativeId());
                if ((chanId % 8) != 0)
                    continue;   // Master DAC is 1 per 8 channels
                chanId = chanId / 8;
                Core::HWContext::ResourcePusher pushit(hwc, ritem);
                reg.setResource(ritem);

                {
                    using namespace PHX_PD3x;  // for SPIutil
                    const char * mCalName = "MasterDacLSB";
                    int const numRanges = PHX_PD3x::VRANGE_MAX;
                    int const numCoeff  = MDAC_LSB_DAC_MAX;

                    // Read from cal data struct
                    Cosmos::ArrayOfInt iCoeff(numCoeff);
                    Cosmos::ArrayOfInt swValue(numCoeff);
                    const int hwBitMask(0x7F);
                    iCoeff = calData.dac.masterDacLSB.getElement()[rail][chanId].getIArray();
                    for (int idx(0); idx < numCoeff; ++idx) {
                        // If the value from calfile is greater than what the PEIC
                        // register can hold, limit the value.
                        if (iCoeff[idx] > 63)
                            iCoeff[idx] = 63;
                        else if (iCoeff[idx] < -64)
                            iCoeff[idx] = -64;

                        swValue[idx] = iCoeff[idx] & hwBitMask;
                    }
                    // Read from PEIC
                    unsigned spiCmd = PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
                            PMU_SEQUENTIAL, PMU_REGISTER, PMU_CENTRAL,
                            0/*channel*/, 0/*dacFunc*/, 3/*rsrcAddr*/);
                    unsigned dataPN = PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd,
                            ((swValue[MDAC_LSB_DAC_N] << 8) | swValue[MDAC_LSB_DAC_P]) /*simval*/);
#if 0
                    cout << "dataPN = 0x" << hex << dataPN << dec << endl;
#endif

                    // Unpack data from PEIC.  Hardware values are 2s-comp
                    // signed integers.  Refer to Triton / Mt Evans data
                    // sheet, central registers table.
                    int hwValue[numCoeff] = {0,0};
                    hwValue[MDAC_LSB_DAC_N] = (dataPN >> 8) & hwBitMask;
                    hwValue[MDAC_LSB_DAC_P] = (dataPN >> 0) & hwBitMask;

                    for (int idx(0); idx < numCoeff; ++idx) {
                        if (isDebug)
                        {
                            cout << mCalName
                                << ": slot=" << slotId
                                << ", chanId%8=" << chanId
                                << ", rail=" << rail
                                << ", " << mCalName
                                << ", C" << idx
                                << ", calValue=" << iCoeff[idx]
                                << ", swValue=" << swValue[idx]
                                << ", hwValue=" << hwValue[idx]
                                << dec << endl;
                        }
                        CHECK_EQUAL(swValue[idx], hwValue[idx]);
                    } // for idx
                }
            }  // RsrcItemIter

        }  // SlotRsrcIter
    }  // compliance mode
}

void DoCompareChannelDacsWithHw(int cpmIdx)
{
    using namespace LTXC::PD3x;
    bool const isDebug(getDbgEnv().count(std::string("CompareChannelDacsWithHw")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping CompareChannelDacsWithHw: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaCompareChannelDacsWithHw"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping CompareChannelDacsWithHw" << endl;
        return;
    }

    const int rail(cpmIdx);

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins(UTL_GetInternalPinML(pins));
        iPins.DisableInvalidPins();

        Core::HWContext hwc;
        Core::Resource allRsrc("PD3x");
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        rsrc &= allRsrc;

        for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
            int const slotId(sItr->getSlotId());

            Core::HWContext::ResourcePusher pushit(hwc, *sItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*sItr);
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
            PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true));

            utl_IPinML slotPins(iPins);
            slotPins.FilterToTesterBusRsrc(*sItr);
            for (utl_IPinMLIter iPinItr = slotPins.Begin(); !iPinItr.End(); ++iPinItr) {
                Core::Resource ritem((*iPinItr).GetTesterBusResourceItem());
                int chanId(ritem.getInstrRelativeId());
                int peicChan = chanId % 8;
                Core::HWContext::ResourcePusher pushit(hwc, ritem);
                reg.setResource(ritem);

                std::vector<std::string> calNames = {"ChanDacFv0", "ChanDacFv1",
                    "ChanDacIol", "ChanDacIoh", "ChanDacVol", "ChanDacVoh"};
                int const numCalNames(calNames.size());
                // Address bits A0 - A4 for each of the above-named DACs.
                unsigned const dacRsrcAddr[] = {0, 1, 2, 3, 5, 4};

                for (int mIdx=0; mIdx < numCalNames; ++mIdx)
                {
                    using namespace PHX_PD3x;  // for SPIutil
                    std::string const & mCalName = calNames[mIdx];
                    int const numCoeff  = 2;

                    // Read from cal data struct
                    Cosmos::ArrayOfDouble dCoeff(numCoeff);
                    int iCoeff[numCoeff] = {0, 0};
                    int hwValue[numCoeff]  = {0, 0};
                    switch (mIdx) {
                    case 0:
                        dCoeff = calData.dac.chanDacFv0.getElement()[rail][chanId].getDArray(); break;
                    case 1:
                        dCoeff = calData.dac.chanDacFv1.getElement()[rail][chanId].getDArray(); break;  // currently unused
                    case 2:
                        dCoeff = calData.dac.chanDacIol.getElement()[rail][chanId].getDArray(); break;
                    case 3:
                        dCoeff = calData.dac.chanDacIoh.getElement()[rail][chanId].getDArray(); break;
                    case 4:
                        dCoeff = calData.dac.chanDacVol.getElement()[rail][chanId].getDArray(); break;  // Mt Evans only
                    case 5:
                        dCoeff = calData.dac.chanDacVoh.getElement()[rail][chanId].getDArray(); break;  // Mt Evans only
                    default:
                        cout << "Warning: unhandled case in " << __FILE__ << " line " << __LINE__ << endl;
                    }
                    for (int idx(0); idx < numCoeff; ++idx) {
                        // If the gain value from calfile is greater than what the PEIC register
                        // can hold, limit the value.
                        // Offset conversion:
                        if ((mIdx >1) && (mIdx < 4)) {
                            // current DAC
                            iCoeff[0] = static_cast<unsigned>(lround(32767 + (dCoeff[0] / FI_DAC_LSB_arr[0])));
                        }
                        else {
                            // voltage DAC
                            iCoeff[0] = static_cast<unsigned>(lround(32767 + (dCoeff[0] / FV_DAC_LSB_arr[0])));
                        }
                        if (iCoeff[0] > maxChanDacRegCode)
                            iCoeff[0] = maxChanDacRegCode;
                        else if (iCoeff[0] < minChanDacRegCode)
                            iCoeff[0] = minChanDacRegCode;

                        // Gain conversion:
                        if (dCoeff[1] > maxChanDacRegGain)
                            dCoeff[idx] = maxChanDacRegGain;
                        else if (dCoeff[1] < minChanDacRegGain)
                            dCoeff[idx] = minChanDacRegGain;
                        if ((mIdx >1) && (mIdx < 4)) {
                            // current DAC
                            iCoeff[1] = static_cast<unsigned>(lround(32767 + ((dCoeff[1]-1.0) / FI_DAC_LSB_arr[1])));
                        }
                        else {
                            // voltage DAC
                            iCoeff[1] = static_cast<unsigned>(lround(32767 + ((dCoeff[1]-1.0) / FV_DAC_LSB_arr[1])));
                        }
                    }

                    // Read from PEIC
                    unsigned spiCmd = PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
                        PMU_SEQUENTIAL, PMU_RAM, PMU_PERPIN,
                        peicChan, 1/*dacFunc = offset*/, dacRsrcAddr[mIdx]);
                    hwValue[0] = PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd, iCoeff[0] /*simval*/);
                    spiCmd = PHX_PD3x::SPIutil::buildPmuCmd(PMU_READ,
                        PMU_SEQUENTIAL, PMU_RAM, PMU_PERPIN,
                        peicChan, 2/*dacFunc = gain*/, dacRsrcAddr[mIdx]);
                    hwValue[1] = PHX_PD3x::SPIutil::setPmuCmdRead(ritem, spiCmd, iCoeff[1] /*simval*/);
#if 0
                    cout << "hwValue[0] = 0x" << hex << hwValue[0] << dec << endl;
                    cout << "hwValue[1] = 0x" << hex << hwValue[1] << dec << endl;
#endif
                    for (int idx(0); idx < numCoeff; ++idx) {
                        if (isDebug)
                        {
                            cout << mCalName
                                << ": slot=" << slotId
                                << ", chanId=" << chanId
                                << ", rail=" << rail
                                << ", " << mCalName
                                << ", C" << idx
                                << ", calValue=" << dCoeff[idx]
                                << ", iCoeff=" << iCoeff[idx]
                                << ", hwValue=" << hwValue[idx]
                                << dec << endl;
                        }
                        CHECK_EQUAL(iCoeff[idx], hwValue[idx]);
                    } // for idx
                }  // for mIdx
            }  // iPinItr
        }  // SlotRsrcIter
    }  // compliance mode
}

void DoComparePmuDataWithHw(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("ComparePmuDataWithHw")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping ComparePmuDataWithHw: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaComparePmuDataWithHw"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping ComparePmuDataWithHw" << endl;
        return;
    }

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins(UTL_GetInternalPinML(pins));
        iPins.DisableInvalidPins();

        Core::HWContext hwc;
        Core::Resource allRsrc("PD3x");
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        rsrc &= allRsrc;

        for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
            int const slotId(sItr->getSlotId());

            Core::HWContext::ResourcePusher pushit(hwc, *sItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*sItr);
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
            PHX_PD3x::PD3xCalData &calData(PHX_PD3x::PD3xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true));

            for (Core::RsrcItemIter itr(*sItr); !itr.atEnd(); ++itr) {
                Core::Resource const & ritem(itr->getFirstResourceItem());
                int const chanId(ritem.getInstrRelativeId());
                Core::HWContext::ResourcePusher pushit(hwc, ritem);
                reg.setResource(hwc.getResource());

                std::vector<std::string> calNames = {"FV", "Vref", "VclampHi", "VclampLo",
                    "Isnk", "Isrc", "IClamp+", "Iclamp-", "Voh", "Vol", "IsnkSubRng", "IsrcSubRng", "IClamp+SubRng", "Iclamp-SubRng" };
                int const numCalNames = calNames.size();

                for (int mIdx(0); mIdx < numCalNames; ++mIdx)
                {
                    std::string mCalName = calNames[mIdx];
                    // Offsets into ADC_CAL hydrant
                    // Offsets (as well as the names above) come from the func
                    // spec.  See register PE_CAL.
                    int const offsets[] = {0, 4, 8, 12, 20, 16, 24, 28, 32, 36, 60, 56, 64, 68};
                    int const calDataOffset = offsets[mIdx];
                    int const rangeOffset = PHX_PD3x::pmuCalRailModeOffset;
                    int const numRanges = PHX_PD3x::VRANGE_MAX ;
                    int numCoeff  = Core::InstrCal::COEFF_MAX;
                    // Where to find LSB values in the array?  There is one
                    // entry in the LSB array per measurement type.
                    int lsbOffset = mIdx;
                    int const rangeIdx(cpmIdx);

                    //double fsMin=0.0, fsMax=0.0;
                    //getPmuFullScale(mIdx, rangeIdx, fsMin, fsMax);
                    // 0-3 for C0,C1,C2,C3
                    unsigned int regValue((calDataOffset) + (rangeIdx * rangeOffset));
                    Cosmos::ConstArrayOfDouble mCoeff;
                    bool voltage = true;
                    switch (mIdx) {
                    case 0:
                        mCoeff = calData.ppmu.fv.getElement()[rangeIdx][chanId].getDArray(); break;
                    case 1:
                        mCoeff = calData.ppmu.vref.getElement()[rangeIdx][chanId].getDArray(); break;
                    case 2:
                        mCoeff = calData.ppmu.vClampH.getElement()[rangeIdx][chanId].getDArray(); break;
                    case 3:
                        mCoeff = calData.ppmu.vClampL.getElement()[rangeIdx][chanId].getDArray(); break;
                    case 4:
                        mCoeff = calData.ppmu.fisnk.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 5:
                        mCoeff = calData.ppmu.fisrc.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 6:
                        mCoeff = calData.ppmu.iClampSrc.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 7:
                        mCoeff = calData.ppmu.iClampSnk.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 8:
                        mCoeff = calData.ppmu.voh.getElement()[rangeIdx][chanId].getDArray(); break;
                    case 9:
                        mCoeff = calData.ppmu.vol.getElement()[rangeIdx][chanId].getDArray(); break;
                    case 10:
                        mCoeff = calData.ppmu.fisnkSubRng.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 11:
                        mCoeff = calData.ppmu.fisrcSubRng.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 12:
                        mCoeff = calData.ppmu.iClampSrcSubRng.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    case 13:
                        mCoeff = calData.ppmu.iClampSnkSubRng.getElement()[rangeIdx][chanId].getDArray(); voltage = false; break;
                    default:
                        cout << "Warning: unhandled case in " << __FILE__ << " line " << __LINE__ << endl;
                    }
                    // Get LSB 0 and 1 (offset, gain) from the bit charts.
                    // Calculate LSB 2 and 3 relative to LSB 0.
                    double PE_CAL_LSB [4] = {0,0,0,0};
                    PE_CAL_LSB[0] = local_PE_CAL_VAL_LSB_arr[(mIdx) +(rangeIdx*14)];
                    PE_CAL_LSB[1] = 1.0 / (pow(2.0, 15));
                    if (voltage) {
                        PE_CAL_LSB[2] = 1.0 / (pow(2.0, 31) * PE_CAL_LSB[0]);
                        PE_CAL_LSB[3] = 1.0 / (pow(2.0, 47) * (PE_CAL_LSB[0] * PE_CAL_LSB[0]));
                    }
                    else { // current
                        PE_CAL_LSB[0] = PE_CAL_VAL_LSB_arr[2];
                        PE_CAL_LSB[2] = 1.0 / (pow(2.0, 30) * PE_CAL_LSB[0]);
                        PE_CAL_LSB[3] = 1.0 / (pow(2.0, 45) * (PE_CAL_LSB[0] * PE_CAL_LSB[0]));
                    }
                    reg.write(PE_CAL_P, regValue); // auto-increment
                    waitForBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
                    for (int idx(0); idx < numCoeff; ++idx) {
                        unsigned int const hwValue(reg.read(PE_CAL) & PE_CAL_VAL);
                        double const coeff(mCoeff[idx]);
                        unsigned int value(0);
                        if (idx == 1) { // for C1 or gain, it is an unsigned number
                            value = static_cast<unsigned>(lround(coeff / PE_CAL_LSB[idx]));
                            // handle overflow
                            if (value > maxPmuCalRegIntGain)
                                value = maxPmuCalRegIntGain;
                            value &= PE_CAL_VAL;
                        } else { // for C0, C2, C3, it is a 2s-comp number
                            double const adjCoeff(coeff);
                            value = convertFpToIntCoeffs(adjCoeff, PE_CAL_LSB[idx], minPmuCalRegIntCoeff, maxPmuCalRegIntCoeff);
                            value &= PE_CAL_VAL;
                        }
                        if (isDebug)
                        {
                            cout.precision(5);
                            cout << mCalName
                                << ": slot=" << slotId
                                << ", chanId=" << chanId
                                << ", PE_CAL regValue=" << regValue
                                << ", rangeIdx=" << rangeIdx
                                << ", C" << idx
                                << setw(6)
                                << ", coeff=" << coeff
                                << hex
                                << ", swValue=0x" << value
                                << ", hwValue=0x" << hwValue
                                << dec << endl;
                        }
                        CHECK_EQUAL(value, hwValue);

                    } // for idx
                }  // for mIdx
            }  // RsrcItemItr
        }
    }  // SlotRsrcIter
}

// Test loadboard: force voltage and measure current to test each resistor
void DoCalResistors(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("CalResistors")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping CalResistors: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaCalResistors"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping CalResistors" << endl;
        return;
    }

    enum { pinSize = 20 };
    const char * pinNames[pinSize] = {
        "pin1",          "pin2",          "pin3",          "pin4",          "pin5",           "pin6",           "pin7",           "pin8",           "pin9",          "pin10",
        "pin11",         "pin12",         "pin13",         "pin14",         "pin15",          "pin16",          "pin17",          "pin18",          "pin19",         "pin20"          };
    const char * chans   [pinSize] = {
        "3,33,113,25",   "4,34,114,26",   "5,85,39,53",    "6,86,40,54",    "117,197,37,261", "118,198,38,262", "119,199,165,279","120,200,166,189","193,83,163,185","194,84,164,186",
        "195,35,115,188","196,36,116,276","265,270,277,51","266,274,278,52","263,275,268,108","264,269,280,109","211,57,137,131", "212,58,138,132", "213,59,139,133","214,60,140,134" };
    const double resVals [pinSize] = {
        r300,            r3K,             r30K,            r300K,           r300,             r3K,              r30K,             r300K,            r300,            r3K,
        r30K,            r300K,           r300,            r3K,             r30K,             r300K,            r300,             r3K,              r30K,            r300K            };
    const double vForces[cpmSize][pinSize] = {
        {
        1.0,             6.0,             12.0,            12.0,            1.0,              6.0,              12.0,             12.0,             1.0,             6.0,
        12.0,            12.0,            1.0,             6.0,             12.0,             12.0,             1.0,              6.0,              12.0,            12.0             },
        {
        0.8,             6.0,             24.0,            24.0,            0.8,              6.0,              24.0,             24.0,             0.8,             6.0,
        24.0,            24.0,            0.8,             6.0,             24.0,             24.0,             0.8,              6.0,              24.0,            24.0             }};
    const double miRanges[cpmSize][pinSize] = {
        {
        4e-3,            4e-3,            400e-6,          40e-6,           4e-3,             4e-3,             400e-6,           40e-6,            4e-3,            4e-3,
        400e-6,          40e-6,           4e-3,            4e-3,            400e-6,           40e-6,            4e-3,             4e-3,             400e-6,          40e-6            },
        {
        4e-3,            4e-3,            4e-3,            400e-6,          4e-3,             4e-3,             4e-3,             400e-6,           4e-3,            4e-3,
        4e-3,            400e-6,          4e-3,            4e-3,            4e-3,             400e-6,           4e-3,             4e-3,             4e-3,            400e-6           }};
    const char * resNames[pinSize] = {
        "300",           "3K",            "30K",           "300K",          "300",            "3K",             "30K",           "300K",            "300",           "3K",
        "30K",           "300K",          "300",           "3K",            "30K",            "300K",           "300",           "3K",              "30K",           "300K"           };
    const double vRanges      [cpmSize] = {  12.5,  25.0 };
    const double vClampsMax   [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin   [cpmSize] = { -12.5, -2.0  };
    const int sample = 512;
    const double measDelay(10e-6);

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double vRange(vRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);

    dbgPerTest = isDebug ? true : false;
    resistorCalFail = false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        VI.SetTimeout(1.0); // 1 sec

        // I. Validate each resistor on the loadboard

        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        rsrc &= pd3xRsrc;
        if (isDebug && rsrc.any()) {
            VI.SetMeasureMethod(MEASURE_SERIAL);

            VI.Force(pins, VI_FORCE_V, 0.0, vRange, MAX_ICLAMP);
            VI.Disconnect(pins);

            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

            // test using pinlist
            for (int pinIdx = 0; pinIdx < pinSize; ++pinIdx) {
                PinML const pin(pinNames[pinIdx]);
                utl_IPinML iPin = UTL_GetInternalPinML(pin);
                double const vForce(vForces[cpmIdx][pinIdx]);
                double const miRange(miRanges[cpmIdx][pinIdx]);
                double const resVal(resVals[pinIdx]);
                double vrefTolerance(fvErr + mvErr);
                double irefTolerance(vrefTolerance/resVal + getMiErr(miRange));
                double resTolerance(percent * resVal);

                // read measure count and average
                int const numPins(1);
                FloatM1D utlVoidM1D(numPins, UTL_VOID);
                FloatM1D vMeasM1D(numPins, 0.0);
                FloatM1D iMeasM1D(numPins, 0.0);
                FloatM1D vRefM1D(numPins, 0.0);
                FloatM1D iRefM1D(numPins, 0.0);
                UnsignedM1D unsignedResults;
                FloatM1D vrefExpectM1D(numPins, 0.0);
                FloatM1D irefExpectM1D(numPins, 0.0);
                FloatM1D vExpectM1D(numPins, isSim() ? 0.0 : vForce);
                FloatM1D iExpectM1D(numPins, isSim() ? 0.0 : vForce/resVal);
                FloatM1D resExpectM1D(numPins, isSim() ? 0.0 : resVal);
                FloatM1D resMeasM1D(numPins, isSim() ? 0.0 : resVal);

                // force 0V to measure the vRef and iRef
                VI.Force(pin, VI_FORCE_V, 0.0, vRange, MAX_ICLAMP);

                VI.StartMeasure(
                    pin,
                    VI_MEASURE_V,
                    VI_MEASURE_AVERAGE,
                    vRange,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(pin));
                Breakpoint("CalResistors: after start measure V at 0V");

                VI.ReadMeasureCount(pin, unsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, unsignedResults);
                VI.ReadMeasureAverage(pin, vRefM1D, utlVoidM1D);

                // start measure
                VI.StartMeasure(
                    pin,
                    VI_MEASURE_I,
                    VI_MEASURE_AVERAGE,
                    miRange,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(pin));
                Breakpoint("CalResistors: after start measure I at 0V");

                // read measure count and average
                VI.ReadMeasureCount(pin, unsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, unsignedResults);
                VI.ReadMeasureAverage(pin, iRefM1D, utlVoidM1D);

                std::cout << "CalResistors:"
                    << " pin="           << pinNames[pinIdx]
                    << ", cpm="          << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                    << ", chans="        << chans[pinIdx]
                    << ", vForce="       << vForce
                    << "V, ResName="     << resNames[pinIdx]
                    << ", ResVal="       << resVal
                    << " Ohms, fvRange=" << vRange
                    << "V, miRange="     << miRange
                    << "A"
                    << std::endl;

                VERBOSE_CHECK(checkClose(pin, vrefExpectM1D, vRefM1D, vrefTolerance));
                VERBOSE_CHECK(checkClose(pin, irefExpectM1D, iRefM1D, irefTolerance));

                // Clamp/Force setup
                VI.Force(pin, VI_FORCE_V, vForce, vRange, MAX_ICLAMP);

                Breakpoint("CalResistors: after force voltage");

                VI.StartMeasure(
                    pin,
                    VI_MEASURE_V,
                    VI_MEASURE_AVERAGE,
                    vRange,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(pin));
                Breakpoint("CalResistors: after start measure V");

                VI.ReadMeasureCount(pin, unsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, unsignedResults);
                VI.ReadMeasureAverage(pin, vMeasM1D, utlVoidM1D);

                // start measure
                VI.StartMeasure(
                    pin,
                    VI_MEASURE_I,
                    VI_MEASURE_AVERAGE,
                    miRange,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(pin));
                Breakpoint("CalResistors: after start measure I");

                // read measure count and average
                VI.ReadMeasureCount(pin, unsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, unsignedResults);
                VI.ReadMeasureAverage(pin, iMeasM1D, utlVoidM1D);

                VERBOSE_CHECK(checkClose(pin, vExpectM1D, vMeasM1D, percent * vExpectM1D));
                VERBOSE_CHECK(checkClose(pin, iExpectM1D, iMeasM1D, percent * iExpectM1D));

                if (!isSim())
                    resMeasM1D = (vMeasM1D - vRefM1D) / (iMeasM1D - iRefM1D);
                VERBOSE_CHECK(checkClose(pin, resExpectM1D, resMeasM1D, resTolerance));

                VI.ForceV(pin, 0.0);
            }
            std::cout << std::endl;
            VI.Disconnect(pins);
        }

        // II. save the resistor values to be used by the following tests: FVMI, FIMV, ...

        {
            TMResultM testResult(TM_PASS);
            TMResultM localResult(TM_PASS);

            const double resExpects [sqaResSize] =       {  r300,  r3K,    r30K,    r300K  };
            const double vForces [cpmSize][sqaResSize] = {{ 1.0,   6.0,    12.0,    12.0   },
                                                          { 0.8,   6.0,    24.0,    24.0   }};
            const double miRanges[cpmSize][sqaResSize] = {{ 4e-3,  4e-3,   400e-6,  40e-6  },
                                                          { 4e-3,  4e-3,   4e-3,    400e-6 }};

            const ComplianceModeS cpm(cpms[cpmIdx]);
            const double vRange(vRanges[cpmIdx]);
            const double vClampMax(vClampsMax[cpmIdx]);
            const double vClampMin(vClampsMin[cpmIdx]);

            DatalogFilterS savedDlogFilter(TestProg.GetDatalogFilter());
            if (savedDlogFilter == DATALOG_FILTER_OFF) {
                TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            }

            IntS dlogMinorID = 1000;

            VI.SetMeasureMethod(MEASURE_PARALLEL);

            VI.Force(pins, VI_FORCE_V, 0.0, vRange, MAX_ICLAMP);
            VI.Disconnect(pins);

            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

            for (int resIdx = 0; resIdx < sqaResSize; ++resIdx) {
                PinML const resPins(sqaResPgs[resIdx]);
                utl_IPinML resIPins(UTL_GetInternalPinML(resPins));
                int const numPins(resPins.GetNumPins());
                double const vForce(vForces[cpmIdx][resIdx]);
                double const miRange(miRanges[cpmIdx][resIdx]);
                double const resExpect(resExpects[resIdx]);
                FloatM1D const resToleranceM1D(numPins, percent * resExpect);
                FloatM1D const & expectResistorM1D(expectResistorM1Ds[cpmIdx][resIdx]);
                FloatM1D loLimitResM1D(expectResistorM1D - resToleranceM1D);
                FloatM1D hiLimitResM1D(expectResistorM1D + resToleranceM1D);
                FloatM1D & vZeroRefM1D(vZeroRefM1Ds[cpmIdx][resIdx]);
                FloatM1D & iZeroRefM1D(iZeroRefM1Ds[cpmIdx][resIdx]);
                FloatM1D & resistorM1D(resistorM1Ds[cpmIdx][resIdx]);

                FloatM1D utlVoidM1D(resPins.GetNumPins());
                utlVoidM1D = UTL_VOID;
                UnsignedM1D unsignedResults;
                FloatM1D vMeasM1D;
                FloatM1D iMeasM1D;

                // force 0V for reference vZeroRef and iZeroRef
                VI.Force(resPins, VI_FORCE_V, 0.0, vRange, MAX_ICLAMP);

                // start a voltage measure for vZeroRef
                VI.StartMeasure(
                    resPins,
                    VI_MEASURE_V,
                    VI_MEASURE_AVERAGE,
                    vRange,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(resPins));

                VI.ReadMeasureCount(resPins, unsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, unsignedResults);
                VI.ReadMeasureAverage(resPins, vZeroRefM1D, utlVoidM1D);

                // start a current measure for iZeroRef
                VI.StartMeasure(
                    resPins,
                    VI_MEASURE_I,
                    VI_MEASURE_AVERAGE,
                    miRange,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(resPins));

                // read measure count and average
                VI.ReadMeasureCount(resPins, unsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, unsignedResults);
                VI.ReadMeasureAverage(resPins, iZeroRefM1D, utlVoidM1D);

                // Clamp/Force setup
                VI.Force(resPins, VI_FORCE_V, vForce, vRange, MAX_ICLAMP);

                // start a voltage measure for vMeas on test point
                VI.StartMeasure(
                    resPins,
                    VI_MEASURE_V,
                    VI_MEASURE_AVERAGE,
                    vRange,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(resPins));

                VI.ReadMeasureCount(resPins, unsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, unsignedResults);
                VI.ReadMeasureAverage(resPins, vMeasM1D, utlVoidM1D);

                // start a current measure iMeas on test point
                VI.StartMeasure(
                    resPins,
                    VI_MEASURE_I,
                    VI_MEASURE_AVERAGE,
                    miRange,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(resPins));

                // read measure count and average
                VI.ReadMeasureCount(resPins, unsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, unsignedResults);
                VI.ReadMeasureAverage(resPins, iMeasM1D, utlVoidM1D);

                if (isSim()) {
                    vMeasM1D = vForce;
                    iMeasM1D = vForce / resExpect;
                    // make simulated value different from expect
                    resistorM1D = (vMeasM1D - vZeroRefM1D) / (iMeasM1D - iZeroRefM1D) + 0.1;
                } else {
                    resistorM1D = (vMeasM1D - vZeroRefM1D) / (iMeasM1D - iZeroRefM1D);
                }
                if (isDebug)
                {
                    std::cout << "CalResistors:"
                        << ", cpm="    << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                        << ", expect=" << resExpect << " Ohms"
                        << std::endl;
                    int numPins(resPins.GetNumPins());
                    for (int i = 0; i < numPins; ++i) {
                        std::cout << "pin=" << resPins[i];
                        for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                            SITE const site(*sItr);
                            std::cout << ", site=" << site
                                << ", vRef=" << vZeroRefM1D[site][i] << "V"
                                << ", iRef=" << iZeroRefM1D[site][i] << "A"
                                << ", Res="  << resistorM1D[site][i] << " Ohms";
                        }
                        std::cout << std::endl;
                    }
                }

                localResult = DLOG.Value(resPins, resistorM1D, loLimitResM1D, hiLimitResM1D, "Ohms", "resistor value", UTL_VOID, UTL_VOID, dlogMinorID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    DLOG.Value(resPins, resistorM1D, loLimitResM1D, hiLimitResM1D, "Ohms", "resistor value", UTL_VOID, UTL_VOID, dlogMinorID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);

                VERBOSE_CHECK(checkClose(resPins, expectResistorM1D, resistorM1D, resToleranceM1D));

                VI.ForceV(resPins, 0.0);

                dlogMinorID += 10;
            }
            if (isDebug)
                std::cout << std::endl;
            VI.Disconnect(pins);

            if (testResult != TM_PASS)
                resistorCalFail = true;
            TestProg.SetDatalogFilter(savedDlogFilter);
        }
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// Force voltage from GX1 pins and measure voltage using CPU trigger and a Volt Meter mode on PD3x pins
void DoCpuFNMV(int cpmIdx, bool altConnect = false)
{
    bool const isDebug(getDbgEnv().count(std::string("CpuFNMV")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping CpuFNMV: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (loadboardInterConnectFail) {
        std::cout << "Skipping CpuFNMV: Loadboard Connection test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaCpuFNMV"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping CpuFNMV" << endl;
        return;
    }

    enum { forceSize = 6 };
    // force/range for 12.5V and 25V compliance modes
    // GX1 voltage force is ranged from -1.4V to 5.7V
    const double vForces [cpmSize][forceSize] = {
                                            { 5.5,   -1.0,    0.1,   -0.1,    5.7,    0.0  },
                                            { 5.6,   -1.0,    0.2,   -0.2,    5.7,    0.0  }};
    double const mvRanges[cpmSize][forceSize] = {
                                            { 10.0,   12.2,   5.0,    12.4,   5.7,    7.0  },
                                            { 10.0,  -1.4,    20.5,  -0.5,    5.7,    7.0  }};
    double const mvRangeExpects[cpmSize][forceSize] = {
                                            { 12.5,   12.5,   6.25,   12.5,   6.25,   12.5 },
                                            { 25.0,  -2.0,    25.0,  -2.0,    25.0,   25.0 }};
    // set different sample for each different setup
    const int    samples      [forceSize] = { 16,     256,    1,      128,    127,    129  };
    // set different measure delays for each different setup
    const double measDelays   [forceSize] = { 6e-6,   10e-6,  50e-6,  100e-6, 5.5e-6, 5e-6 };

    const ComplianceModeS cpm(cpms[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgFnmv");
        PinML pinsMeas("pgFnmvMeas");   // measure voltae on PD3x pins
        PinML pinsForce("pgFnmvForce"); // force voltage from GX1 pins
        CHECK(pins.Valid());
        CHECK(pinsMeas.Valid());
        CHECK(pinsForce.Valid());

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        VI.InitializeMeasure(pins);

        VI.Connect(pinsForce, VI_TO_DUT,VI_MODE_LOCAL);
        UTL_PROPERTY_MANAGER *pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");

        if (altConnect)
        {
            VI.Disconnect(pinsMeas);
            pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT (UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, UTL_VOID, UTL_VOID));
        }
        else VI.Connect(pinsMeas, VI_TO_DUT, VI_MODE_VM);

        for (int forceIdx(0); forceIdx < forceSize; ++forceIdx) {
            const double vForce(vForces[cpmIdx][forceIdx]);
            const double vExpect(isSim() ? 0.0 : vForce);
            const double mvRange(mvRanges[cpmIdx][forceIdx]);
            const double mvRangeExpect(mvRangeExpects[cpmIdx][forceIdx]);
            const int sample(samples[forceIdx]);
            const double measDelay(measDelays[forceIdx]);
            const double tolerance(getPctErr(vForce) + fvErr + mvErr);

            VI.ForceV(pinsForce, vForce);
            Breakpoint("CpuFNMV: after force voltage");

            for (int methodIdx = 0; methodIdx < methodSize; ++methodIdx) {
                VI.SetMeasureMethod(measMethods[methodIdx]);

                for (int modeIdx(0); modeIdx < modeSize; ++modeIdx) {
                    VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                    int const countExpect(measMode == VI_MEASURE_AVERAGE ? 1 : sample);

                    int const numPins(pinsMeas.GetNumPins());
                    FloatM1D utlVoidM1D(numPins);
                    utlVoidM1D = UTL_VOID;
                    FloatM1D resultM1D;
                    FloatM1D expectM1D(numPins);
                    expectM1D = vExpect;
                    FloatM2D utlVoidM2D(numPins);
                    utlVoidM2D = UTL_VOID;
                    FloatM2D resultM2D;
                    FloatM2D expectM2D(numPins, sample, vExpect);
                    UnsignedM1D unsignedResults;

                    // start measure average
                    VI.StartMeasure(
                        pinsMeas,
                        VI_MEASURE_V,
                        measMode,
                        mvRange,
                        sample,
                        measDelay);
                    Breakpoint("CpuFNMV: after start measure");
                    CHECK_EQUAL(false, VI.Wait(pinsMeas));
                    CHECK_EQUAL(mvRangeExpect, VI.GetMeasureVRange(pinsMeas));

                    // read measure average
                    VI.ReadMeasureCount(pinsMeas, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(countExpect, unsignedResults);
                    if (measMode == VI_MEASURE_AVERAGE) {
                        VI.ReadMeasureAverage(pinsMeas, resultM1D, utlVoidM1D);
                        VERBOSE_CHECK(checkClose(pinsMeas, expectM1D, resultM1D, tolerance));
                    } else {
                        VI.ReadMeasureSamples(pinsMeas, resultM2D, utlVoidM2D);
                        VERBOSE_CHECK(checkClose(pinsMeas, expectM2D, resultM2D, tolerance));
                    }

                    // start atomic measure
                    VI.StartMeasure(pinsMeas, VI_MEASURE_I, measMode); // test consecutive StartMeasure without reading measure
                    VI.StartMeasure(pinsMeas, VI_MEASURE_V, measMode); // need to switch from MI to MV to see the problem (measure failures)
                    CHECK_EQUAL(false, VI.Wait(pinsMeas));
                    // read measure
                    VI.ReadMeasureCount(pinsMeas, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(countExpect, unsignedResults );
                    if (measMode == VI_MEASURE_AVERAGE) {
                        VI.ReadMeasureAverage(pinsMeas, resultM1D, utlVoidM1D);
                        VERBOSE_CHECK(checkClose(pinsMeas, expectM1D, resultM1D, tolerance));
                    } else {
                        VI.ReadMeasureSamples(pinsMeas, resultM2D, utlVoidM2D);
                        VERBOSE_CHECK(checkClose(pinsMeas, expectM2D, resultM2D, tolerance));
                    }

                    // Measure average/samples
                    if (measMode == VI_MEASURE_AVERAGE) {
                        VI.MeasureVAverage(pinsMeas, resultM1D, utlVoidM1D);
                        VERBOSE_CHECK(checkClose(pinsMeas, expectM1D, resultM1D, tolerance));
                    } else {
                        VI.MeasureVSamples(pinsMeas, resultM2D, utlVoidM2D);
                        VERBOSE_CHECK(checkClose(pinsMeas, expectM2D, resultM2D, tolerance));
                    }
                }
            }
        }
        VI.ForceV(pinsForce, 0.0);

        if (altConnect)
        {
            pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT (UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));
        }
        VI.Disconnect(pins);
        // This call is needed to clean up GX1; otherwise, it causes some fails in other tests (PerChanFVMV
        // or PerSiteFVMV) that share the some channels from this test.
        VI.Initialize(pinsForce);
    }
    // restore the debug flag per test
    dbgPerTest = false;
} // CpuFNMV

// Force current from GX1 pins and measure current on PD3x using CPU trigger
void DoCpuMI(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("CpuMI")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping CpuMI: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (loadboardInterConnectFail) {
        std::cout << "Skipping CpuMI: Loadboard Connection test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaCpuMI"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping CpuMI" << endl;
        return;
    }

    enum { forceSize = 16 };
    // GX1 FI ranges:  50mA, 2mA, 200uA
    // GX1 MI ranges:  50mA, 2mA, 200uA, 20uA, 2uA
    // PD3x MI ranges: 4mA, 400uA, 40uA, 4uA
    // TODO: put back these two lines and remove the next two lines when FW supports power consumption
    //const double iForces [forceSize] =
    //    { 3.5e-3,-3.5e-3,500e-6,-500e-6,390e-6,-390e-6,202e-6,-202e-6,39e-6,-39e-6,22e-6,-22e-6, 3.9e-6,-3.9e-6,2e-6,-2e-6 };
    const double iForces [forceSize] =
        { 2.0e-3,-2.0e-3,500e-6,-500e-6,390e-6,-390e-6,202e-6,-202e-6,39e-6,-39e-6,22e-6,-22e-6, 3.9e-6,-3.9e-6,2e-6,-2e-6 };
    double const miRangesExpect[forceSize] =
        { 4e-3,   4e-3,  4e-3,   4e-3,  400e-6, 400e-6,400e-6, 400e-6,40e-6, 40e-6,40e-6, 40e-6, 4e-6,   4e-6,  4e-6, 4e-6 };
    double const fiDelays[forceSize] =
        { 10e-3,  10e-3, 5e-3,   5e-3,  5e-3,   4e-3,  4e-3,   4e-3,  4e-3,  2e-3, 2e-3,  2e-3,  2e-3,   1e-3,  1e-3, 1e-3 };
    const int sample(8);
    const double measDelay(10e-6);
    const double vRanges [cpmSize] = {  12.5,  25.0 };

    const ComplianceModeS cpm(cpms[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgFnmv");
        PinML pinsMeas("pgFnmvMeas");   // measure voltae on PD3x pins
        PinML pinsForce("pgFnmvForce"); // force voltage from GX1 pins
        CHECK(pins.Valid());
        CHECK(pinsMeas.Valid());
        CHECK(pinsForce.Valid());

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        VI.InitializeMeasure(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(pinsMeas, VI_FORCE_V, 0.0, vRanges[cpmIdx], MAX_ICLAMP);

        for (int forceIdx(0); forceIdx < forceSize; ++forceIdx) {
            const double iForce(iForces[forceIdx]);
            const double iExpect(isSim() ? 0.0 : iForce);
            const double miRangeExpect(miRangesExpect[forceIdx]);
            const double miRange(iForce);
            const double fiRange(miRange);
            const double fiDelay(fiDelays[forceIdx]);
            // GX1 FI Spec: 0.5% of FI + 4.5uA for 200uA range (or 40uA for 2mA range, or 100uA for 50mA range)
            // For HUT, use 10% of FI to avoid any intermittent failures
            const double tolerance(getPctErr(iForce) + getFiErrGx1(iForce) + getMiErr(miRangeExpect));

            VI.SetMeasureIRange(pins, miRange); // GX1 MI is inaccurate when FI transition from 202uA to 39uA
            VI.ForceI(pinsForce, -iForce, fiRange);
            TIME.Wait(fiDelay);
            Breakpoint("CpuMI: after force current");

            for (int methodIdx = 0; methodIdx < methodSize; ++methodIdx) {
                VI.SetMeasureMethod(measMethods[methodIdx]);

                for (int modeIdx(0); modeIdx < modeSize; ++modeIdx) {
                    VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                    int const countExpect(measMode == VI_MEASURE_AVERAGE ? 1 : sample);

                    int const numPins(pinsMeas.GetNumPins());
                    FloatM1D utlVoidM1D(numPins);
                    utlVoidM1D = UTL_VOID;
                    FloatM1D resultM1D;
                    FloatM1D expectM1D(numPins);
                    expectM1D = iExpect;
                    FloatM2D utlVoidM2D(numPins);
                    utlVoidM2D = UTL_VOID;
                    FloatM2D resultM2D;
                    FloatM2D expectM2D(numPins, sample, iExpect);
                    UnsignedM1D unsignedResults;

                    if (measMode == VI_MEASURE_AVERAGE) {
                        VI.SetMeasureSamples(pinsForce, sample);
                        VI.SetMeasureDelay(pinsForce, measDelay);
                        VI.MeasureIAverage(pinsForce, resultM1D, utlVoidM1D);
                        VERBOSE_CHECK(checkClose(pinsForce, expectM1D, -1*resultM1D, tolerance));
                    }

                    // start measure average or sample
                    VI.StartMeasure(
                        pinsMeas,
                        VI_MEASURE_I,
                        measMode,
                        miRange,
                        sample,
                        measDelay);
                    Breakpoint("CpuMI: after start measure");
                    CHECK_EQUAL(false, VI.Wait(pinsMeas));
                    CHECK_EQUAL(miRangeExpect, VI.GetMeasureIRange(pinsMeas));

                    // read measure average or sample
                    VI.ReadMeasureCount(pinsMeas, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(countExpect, unsignedResults);
                    if (measMode == VI_MEASURE_AVERAGE) {
                        VI.ReadMeasureAverage(pinsMeas, resultM1D, utlVoidM1D);
                        VERBOSE_CHECK(checkClose(pinsMeas, expectM1D, resultM1D, tolerance));
                    } else {
                        VI.ReadMeasureSamples(pinsMeas, resultM2D, utlVoidM2D);
                        VERBOSE_CHECK(checkClose(pinsMeas, expectM2D, resultM2D, tolerance));
                    }

                    // start atomic measure
                    VI.StartMeasure(pinsMeas, VI_MEASURE_I, measMode);
                    CHECK_EQUAL(false, VI.Wait(pinsMeas));
                    // read measure average or sample
                    VI.ReadMeasureCount(pinsMeas, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(countExpect, unsignedResults );
                    if (measMode == VI_MEASURE_AVERAGE) {
                        VI.ReadMeasureAverage(pinsMeas, resultM1D, utlVoidM1D);
                        VERBOSE_CHECK(checkClose(pinsMeas, expectM1D, resultM1D, tolerance));
                    } else {
                        VI.ReadMeasureSamples(pinsMeas, resultM2D, utlVoidM2D);
                        VERBOSE_CHECK(checkClose(pinsMeas, expectM2D, resultM2D, tolerance));
                    }

                    // Measure average/samples
                    if (measMode == VI_MEASURE_AVERAGE) {
                        VI.MeasureIAverage(pinsMeas, resultM1D, utlVoidM1D);
                        VERBOSE_CHECK(checkClose(pinsMeas, expectM1D, resultM1D, tolerance));
                    } else {
                        VI.MeasureISamples(pinsMeas, resultM2D, utlVoidM2D);
                        VERBOSE_CHECK(checkClose(pinsMeas, expectM2D, resultM2D, tolerance));
                    }
                }
            }
        }
        VI.ForceI(pinsForce, 0.0);
        VI.Disconnect(pins);
        // This call is needed to clean up GX1; otherwise, it causes some fails in other tests (PerChanFVMV
        // or PerSiteFVMV) that share the some channels from this test.
        VI.Initialize(pinsForce);
    }
    // restore the debug flag per test
    dbgPerTest = false;
} // CpuMI

// Force voltage from GX1 pins and measure voltage using SYS trigger and a Volt Meter mode on PD3x pins
void DoSysFNMV(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("SysFNMV")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping SysFNMV: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (loadboardInterConnectFail) {
        std::cout << "Skipping SysFNMV: Loadboard Connection test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaSysFNMV"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping SysFNMV" << endl;
        return;
    }

    enum { forceSize = 5 };
    const double vForces [cpmSize][forceSize] = {
                                               { 5.7,   -1.0,    0.1,   -0.1,    0.0    },
                                               { 5.7,   -1.0,    0.2,   -0.2,    0.0    }};
    double const mvRanges[cpmSize][forceSize] = {
                                               { 10.0,   12.2,   6.0,    12.4,   7.0    },
                                               { 10.0,  -1.4,    20.5,  -0.5,    7.0    }};
    double const mvRangeExpects[cpmSize][forceSize] = {
                                               { 12.5,   12.5,   6.25,   12.5,   12.5   },
                                               { 25.0,  -2.0,    25.0,  -2.0,    25.0   }};
    const int    samples         [forceSize] = { 4,      256,    1,      128,    129    };
    const int    samplesChange   [forceSize] = { 8,      128,    512,    64,     127    };
    const int    avgCounts       [forceSize] = { 32,     128,    64,     2,      56     };
    const int    avgCountsChange [forceSize] = { 16,     8,      4,      32,     64     };
    const double measDelays      [forceSize] = { 6e-6,   10e-6,  50e-6,  110e-6, 7e-6   };
    const double measDelaysChange[forceSize] = { 8e-6,   16e-6,  60e-6,  100e-6, 5.5e-6 };
    const double trigDelay(1e-6);
    /*
    Time between triggers = DEF_TRIG_PROP_DELAY + DEF_RESYNC_INT_DELAY + trigDelay + (avgCount * measDelay)
    where DEF_TRIG_PROP_DELAY = 2us and DEF_RESYNC_INT_DELAY = 7.5us
    This table is to calculate the time between system triggers:
    Column 1: 10.5us + 32x6us   = 10.5us + 192us  = 202.5us
    Column 2: 10.5us + 128x10us = 10.5us + 1280us = 1,290.5us
    Column 3: 10.5us + 64x50us  = 10.5us + 3200us = 3,210.5us
    Column 4: 10.5us + 2x110us  = 10.5us + 220us  = 230.5us
    Column 5: 10.5us + 56x7us   = 10.5us + 392us  = 402.5us
    */

    const ComplianceModeS cpm(cpms[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgFnmv");
        PinML pinsMeas("pgFnmvMeas");
        PinML pinsForce("pgFnmvForce");
        PinML pinsTrig("trigOut");
        CHECK(pins.Valid());
        CHECK(pinsMeas.Valid());
        CHECK(pinsForce.Valid());
        CHECK(pinsTrig.Valid());

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());

        UnitTestSetupObjects setupObjects("SyncTable1");
        CHECK(setupObjects.Valid());

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        VI.InitializeMeasure(pins);

        VI.Connect(pinsForce, VI_TO_DUT,VI_MODE_LOCAL);
        VI.Connect(pinsMeas, VI_TO_DUT, VI_MODE_VM);

        double sysTrigDelays(0.0);
        for (int forceIdx(0); forceIdx < forceSize; ++forceIdx) {
            const double vForce(vForces[cpmIdx][forceIdx]);
            const double vExpect(isSim() ? 0.0 : vForce);
            const double mvRange(mvRanges[cpmIdx][forceIdx]);
            const double mvRangeExpect(mvRangeExpects[cpmIdx][forceIdx]);
            const int sample(samples[forceIdx]);
            const int sampleChange(samplesChange[forceIdx]);
            const int avgCount(avgCounts[forceIdx]);
            const int avgCountChange(avgCountsChange[forceIdx]);
            const double measDelay(measDelays[forceIdx]); // in sec
            const double measDelayChange(measDelaysChange[forceIdx]); // in sec
            const double tolerance(getPctErr(vForce) + fvErr + mvErr);
            double const sysTrigDelay(
                DEF_TRIG_PROP_DELAY +  // 2us for trigger prop delay
                DEF_RESYNC_INT_DELAY + // 7.5us for for RESYNC_INT
                trigDelay +
                (measDelay * avgCount));
            double const sysTrigDelayChange(
                DEF_TRIG_PROP_DELAY +  // 2us for trigger prop delay
                DEF_RESYNC_INT_DELAY + // 7.5us for for RESYNC_INT
                trigDelay +
                (measDelayChange * avgCountChange));

            VI.ForceV(pinsForce, vForce);
            Breakpoint("SysFNMV: after force voltage");

            for (int methodIdx = 0; methodIdx < methodSize; ++methodIdx) {
                VI.SetMeasureMethod(measMethods[methodIdx]);

                int const numPins(pinsMeas.GetNumPins());
                UnsignedM1D unsignedResults(numPins);
                FloatM1D utlVoidM1D(numPins);
                utlVoidM1D = UTL_VOID;
                FloatM1D resultM1D;
                FloatM1D expectM1D(numPins);
                expectM1D = vExpect;

                FloatM2D utlVoidM2D(numPins);
                utlVoidM2D = UTL_VOID;
                FloatM2D resultM2D;
                FloatM2D resultM2DChange;
                FloatM2D expectM2D(numPins, sample, vExpect);
                FloatM2D expectM2DChange(numPins, sampleChange, vExpect);

                VI.SetMeasureTriggerDelay(pinsMeas, trigDelay);

                for (int trigIdx(0); trigIdx < trigSize; ++trigIdx) {
                    VI_TRIGGER_TYPE trigType(trigTypes[trigIdx]);

                    // connect measure start or step trigger
                    VI.ConnectMeasureTrigger(pinsMeas, trigType, "Sync2");
                    SYS.ConnectSyncRef(pinsTrig, "Sync2");

                    for (int modeIdx(0); modeIdx < modeSize; ++modeIdx) {
                        VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                        int const countExpect(measMode == VI_MEASURE_AVERAGE ? 1 : sample);
                        int const countExpectChange(measMode == VI_MEASURE_AVERAGE ? 1 : sampleChange);

                        if (isDebug) {
                            std::cout << "SysFNMV: pins="  << pinsMeas
                                << ", vForce="             << vForce << "V"
                                << ", mvRange="            << mvRangeExpect << "V"
                                << ", trigType="           << (trigType == VI_TRIGGER_START ? "Start" : "Step")
                                << ", sample="             << sample
                                << ", sampleChange="       << sampleChange
                                << ", avgCount="           << avgCount
                                << ", avgCountChange="     << avgCountChange
                                << ", measDelay="          << (measDelay*1e6) << "us"
                                << ", measDelayChange="    << (measDelayChange*1e6) << "us"
                                << ", countExpect="        << countExpect
                                << ", countExpectChange="  << countExpectChange
                                << ", sysTrigDelay="       << (sysTrigDelay*1e6) << "us"
                                << ", sysTrigDelayChange=" << (sysTrigDelayChange*1e6) << "us"
                                << std::endl;
                        }

                        VI.SetMeasureDelay(pinsMeas, measDelay);
                        VI.SetSamplesAverageCount(pinsMeas, avgCount);

                        // start measure average
                        VI.StartMeasure(
                            pinsMeas,
                            VI_MEASURE_V,
                            measMode,
                            mvRange,
                            sample,
                            measDelay);
                        Breakpoint("SysFNMV: after start measure");
                        CHECK_EQUAL(mvRangeExpect, VI.GetMeasureVRange(pinsMeas));

                        // generate system start or step trigger
                        if (trigType == VI_TRIGGER_START) {
                            SYS.GenerateTrigger(pinsTrig);
                        } else {
                            for (int idx(0); idx < sample; ++idx) {
                                SYS.GenerateTrigger(pinsTrig);
                                sysTrigDelays += sysTrigDelay;
                                TIME.Wait(sysTrigDelay);
                            }
                        }
                        // wait for adc measurements to be done
                        CHECK_EQUAL(false, VI.Wait(pinsMeas));
                        // read measure average
                        VI.ReadMeasureCount(pinsMeas, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL(countExpect, unsignedResults);
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.ReadMeasureAverage(pinsMeas, resultM1D, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(pinsMeas, expectM1D, resultM1D, tolerance));
                        } else {
                            VI.ReadMeasureSamples(pinsMeas, resultM2D, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(pinsMeas, expectM2D, resultM2D, tolerance));
                        }

                        // start atomic measure
                        VI.StartMeasure(pinsMeas, VI_MEASURE_V, measMode);
                        // generate system start or step trigger
                        if (trigType == VI_TRIGGER_START) {
                            SYS.GenerateTrigger(pinsTrig);
                        } else {
                            for (int idx(0); idx < sample; ++idx) {
                                SYS.GenerateTrigger(pinsTrig);
                                sysTrigDelays += sysTrigDelay;
                                TIME.Wait(sysTrigDelay);
                            }
                        }
                        // wait for adc measurements to be done
                        CHECK_EQUAL(false, VI.Wait(pinsMeas));
                        // read measure average
                        VI.ReadMeasureCount(pinsMeas, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL(countExpect, unsignedResults );
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.ReadMeasureAverage(pinsMeas, resultM1D, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(pinsMeas, expectM1D, resultM1D, tolerance));
                        } else {
                            VI.ReadMeasureSamples(pinsMeas, resultM2D, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(pinsMeas, expectM2D, resultM2D, tolerance));
                        }

                        // change samples, average count, and measure delay
                        VI.SetMeasureSamples(pinsMeas, sampleChange);
                        VI.SetSamplesAverageCount(pinsMeas, avgCountChange);
                        VI.SetMeasureDelay(pinsMeas, measDelayChange);

                        // start atomic measure
                        VI.StartMeasure(pinsMeas, VI_MEASURE_V, measMode);
                        // generate system start or step trigger
                        if (trigType == VI_TRIGGER_START) {
                            SYS.GenerateTrigger(pinsTrig);
                        } else {
                            for (int idx(0); idx < sampleChange; ++idx) {
                                SYS.GenerateTrigger(pinsTrig);
                                sysTrigDelays += sysTrigDelayChange;
                                TIME.Wait(sysTrigDelayChange);
                            }
                        }
                        // wait for adc measurements to be done
                        CHECK_EQUAL(false, VI.Wait(pinsMeas));
                        // read measure average
                        VI.ReadMeasureCount(pinsMeas, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL(countExpectChange, unsignedResults);
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.ReadMeasureAverage(pinsMeas, resultM1D, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(pinsMeas, expectM1D, resultM1D, tolerance));
                        } else {
                            VI.ReadMeasureSamples(pinsMeas, resultM2DChange, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(pinsMeas, expectM2DChange, resultM2DChange, tolerance));
                        }
                    }
                    // disconnect the measure step trigger
                    VI.DisconnectMeasureTrigger(pinsMeas, trigType);
                    SYS.DisconnectSyncRef(pinsTrig);
                }
            }
        }
        std::cout << "sysTrigDelays = " << sysTrigDelays << "sec" << std::endl;
        VI.ForceV(pinsForce, 0.0);
        VI.Disconnect(pinsMeas);
        // This call is needed to clean up GX1; otherwise, it causes some fails in other tests (PerChanFVMV
        // or PerSiteFVMV) that share the some channels from this test.
        VI.Initialize(pinsForce);
    }
    // restore the debug flag per test
    dbgPerTest = false;
} // SysFNMV

// Force voltage from GX1 pins and measure voltage using pattern trigger and a Volt Meter mode on PD3x pins
void DoPatFNMV(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("PatFNMV")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping PatFNMV: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (loadboardInterConnectFail) {
        std::cout << "Skipping PatFNMV: Loadboard Connection test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaPatFNMV"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping PatFNMV" << endl;
        return;
    }

    const StringS stepSync1("PatternBurstStep1");
    const StringS stepSync2("PatternBurstStep2");
    const StringS stepSync3("PatternBurstStep3");
    const StringS stepSync4("PatternBurstStep4");
    const StringS stepSync5("PatternBurstStep5");
    const StringS startSync("PatternBurstStart");

    /*
    The pattern period is 100ns or 0.1us
    Time between triggers = DEF_TRIG_PROP_DELAY + DEF_RESYNC_INT_DELAY + trigDelay + (measDelay * avgCount)
    This table is to calculate the time or repeat count between pattern triggers
    Column 1: 10.5us + 16x6us   = 10.5us + 96us   = 106.5 us,  repeat = 106.5us   / 0.1us = 1065
    Column 2: 10.5us + 128x10us = 10.5us + 1280us = 1,290.5us, repeat = 1290.5us  / 0.1us = 12905
    Column 3: 10.5us + 64x50us  = 10.5us + 3200us = 3,210.5us, repeat = 3210.5us  / 0.1us = 32105
    Column 4: 10.5us + 32x110us = 10.5us + 3520us = 3,530.5us, repeat = 3,530.5us / 0.1us = 35305
    Column 5: 10.5us + 100x5us  = 10.5us + 500us  = 510.5us,   repeat = 510.5us   / 0.1us = 5105 -> 5110
    */
    enum { forceSize = 5 };
    const double vForces [cpmSize][forceSize] = {
                                            { 5.7,      -1.0,       0.1,      -0.1,       0.0      },
                                            { 5.7,      -1.0,       0.2,      -0.2,       0.0      }};
    double const mvRanges[cpmSize][forceSize] = {
                                            { 10.0,      12.2,      6.1,       12.4,      7.0      },
                                            { 15.0,     -1.4,       20.5,     -0.5,       7.0      }};
    double const mvRangeExpects[cpmSize][forceSize] = {
                                            { 12.5,      12.5,      6.25,      12.5,      12.5     },
                                            { 25.0,     -2.0,       25.0,     -2.0,       25.0     }};
    const int    samples      [forceSize] = { 4,         8,         16,        32,        64       };
    const int    avgCounts    [forceSize] = { 16,        128,       64,        32,        100      };
    const double measDelays   [forceSize] = { 6e-6,      10e-6,     50e-6,     110e-6,    5e-6     };
    const double patTrigDelays[forceSize] = { 106.5e-6,  1290.5e-6, 3210.5e-6, 3530.5e-6, 15.5e-6  };
    const int patTrigRepeats  [forceSize] = { 1065,      12905,     32105,     35305,     155      };
    const StringS stepSyncs   [forceSize] = { stepSync1, stepSync2, stepSync3, stepSync4, stepSync5};
    const double trigDelay(1e-6);
    const ComplianceModeS cpm(cpms[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgFnmv");
        PinML pinsMeas("pgFnmvMeas");
        PinML pinsForce("pgFnmvForce");
        CHECK(pins.Valid());
        CHECK(pinsMeas.Valid());
        CHECK(pinsForce.Valid());
        const int numPins(pinsMeas.GetNumPins());

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());

        // check successful SyncTable sync line allocation
        UnitTestSetupObjects setupObjects("TestGroupSync__0", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());
        UTL::PatternSetup psetup1 ("PatternSetup1");
        CHECK(psetup1.Valid());

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // connect
        DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("AllPins", DIGITAL_DRV_STATE_LOW);

        VI.InitializeMeasure(pins);

        VI.Connect(pinsForce, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Connect(pinsMeas, VI_TO_DUT, VI_MODE_VM);
        if (isDebug) {
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pinsMeas, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_VM, connectModeM1D);
        }

        double patTrigDelays(0.0);
        for (int forceIdx(0); forceIdx < forceSize; ++forceIdx) {
            const double vForce(vForces[cpmIdx][forceIdx]);
            const double vExpect(isSim() ? 0.0 : vForce);
            const double mvRange(mvRanges[cpmIdx][forceIdx]);
            const double mvRangeExpect(mvRangeExpects[cpmIdx][forceIdx]);
            const int sample(samples[forceIdx]);
            const int avgCount(avgCounts[forceIdx]);
            const double measDelay(measDelays[forceIdx]); // in sec
            const StringS stepSync(stepSyncs[forceIdx]);
            double tolerance(getPctErr(vExpect) + fvErr + mvErr);

            VI.ForceV(pinsForce, vForce);
            Breakpoint("after force voltage");

            for (int methodIdx(0); methodIdx < methodSize; ++methodIdx) {
                VI.SetMeasureMethod(measMethods[methodIdx]);

                UnsignedM1D unsignedResults(numPins);
                FloatM1D utlVoidM1D(numPins);
                utlVoidM1D = UTL_VOID;
                FloatM1D resultM1D;
                FloatM1D utlSimM1D(numPins);
                utlSimM1D = vExpect;

                FloatM2D utlVoidM2D(numPins);
                utlVoidM2D = UTL_VOID;
                FloatM2D resultM2D;
                FloatM2D utlSimM2D(numPins, sample, vExpect);

                VI.SetMeasureDelay(pinsMeas, measDelay);

                VI.SetMeasureTriggerDelay(pinsMeas, trigDelay);

                VI.SetSamplesAverageCount(pinsMeas, avgCount);

                for (int trigIdx(0); trigIdx < trigSize; ++trigIdx) {
                    VI_TRIGGER_TYPE trigType(trigTypes[trigIdx]);

                    // connect measure start or step trigger
                    VI.ConnectMeasureTrigger(pinsMeas, trigType, "Sync1");
                    DIGITAL.ConnectSyncRefTrigger(
                        "Sync1",
                        "P00",
                        DIGITAL_CMP_VOH, EDGE_RISING,
                        DIGITAL_TRIGGER_PULSE);

                    for (int modeIdx(0); modeIdx < modeSize; ++modeIdx) {
                        VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                        int const countExpect(measMode == VI_MEASURE_AVERAGE ? 1 : sample);

                        // start measure average or sample
                        VI.StartMeasure(
                            pinsMeas,
                            VI_MEASURE_V,
                            measMode,
                            mvRange,
                            sample,
                            measDelay);
                        if (vForce == 13.0)
                            Breakpoint("after start measure 13V");
                        else
                            Breakpoint("after start measure");

                        CHECK_EQUAL(mvRangeExpect, VI.GetMeasureVRange(pinsMeas));
                        FloatM1D mvRangeReadM1D(numPins);
                        readPmuVrange(pinsMeas, mvRangeReadM1D);
                        CHECK_CLOSE(mvRangeExpect, mvRangeReadM1D, 1e-10);

                        // generate pattern start or step trigger
                        TIME.StartTimer();
                        if (trigType == VI_TRIGGER_START) {
                            DIGITAL.TestPattern(startSync, false, TM_PASS);
                        } else {
                            DIGITAL.TestPattern(stepSync, false, TM_PASS);
                        }
                        patTrigDelays += TIME.StopTimer();
                        // wait for adc measurements to be done
                        CHECK_EQUAL(false, VI.Wait(pinsMeas));
                        // read measure average
                        VI.ReadMeasureCount(pinsMeas, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL(countExpect, unsignedResults);
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.ReadMeasureAverage(pinsMeas, resultM1D, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(pinsMeas, utlSimM1D, resultM1D, tolerance));
                        } else {
                            VI.ReadMeasureSamples(pinsMeas, resultM2D, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(pinsMeas, utlSimM2D, resultM2D, tolerance));
                        }

                        // start atomic measure
                        VI.StartMeasure(pinsMeas, VI_MEASURE_V, measMode);
                        // generate pattern start or step trigger
                        TIME.StartTimer();
                        if (trigType == VI_TRIGGER_START) {
                            DIGITAL.TestPattern(startSync, false, TM_PASS);
                        } else {
                            DIGITAL.TestPattern(stepSync, false, TM_PASS);
                        }
                        patTrigDelays += TIME.StopTimer();
                        // wait for adc measurements to be done
                        CHECK_EQUAL(false, VI.Wait(pinsMeas));
                        // read measure average
                        VI.ReadMeasureCount(pinsMeas, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL(countExpect, unsignedResults);
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.ReadMeasureAverage(pinsMeas, resultM1D, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(pinsMeas, utlSimM1D, resultM1D, tolerance));
                        } else {
                            VI.ReadMeasureSamples(pinsMeas, resultM2D, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(pinsMeas, utlSimM2D, resultM2D, tolerance));
                        }

                        // Since this is a negative test to test the time,
                        // reduce the timeout to be faster
                        VI.SetTimeout(0.1); // 100 mili sec timeout

                        // Disconnect sync triggers from digital
                        DIGITAL.DisconnectSyncRef("Sync1");

                        // start atomic measure
                        VI.StartMeasure(pinsMeas, VI_MEASURE_V, measMode);
                        // generate pattern start or step trigger
                        TIME.StartTimer();
                        if (trigType == VI_TRIGGER_START) {
                            DIGITAL.TestPattern(startSync, false, TM_PASS);
                        } else {
                            DIGITAL.TestPattern(stepSync, false, TM_PASS);
                        }
                        patTrigDelays += TIME.StopTimer();
                        // wait for adc measurements to be done
                        CHECK_EQUAL((isSim() ? false : true), VI.Wait(pinsMeas));
                        // read measure average
                        VI.ReadMeasureCount(pinsMeas, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL((isSim() ? countExpect : 0), unsignedResults);

                        // After done with a negative test, restore back the 2 second timeout
                        VI.SetTimeout(1.0); // 1 sec timeout

                        // reconnect back the sync trigger from digital
                        DIGITAL.ConnectSyncRefTrigger(
                            "Sync1",
                            "P00",
                            DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/,
                            DIGITAL_TRIGGER_PULSE);

                        // start atomic measure
                        VI.StartMeasure(pinsMeas, VI_MEASURE_V, measMode);
                        // generate pattern start or step trigger
                        TIME.StartTimer();
                        if (trigType == VI_TRIGGER_START) {
                            DIGITAL.TestPattern(startSync, false, TM_PASS);
                        } else {
                            DIGITAL.TestPattern(stepSync, false, TM_PASS);
                        }
                        patTrigDelays += TIME.StopTimer();
                        // wait for adc measurements to be done
                        CHECK_EQUAL(false, VI.Wait(pinsMeas));
                        // read measure average
                        VI.ReadMeasureCount(pinsMeas, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL(countExpect, unsignedResults);
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.ReadMeasureAverage(pinsMeas, resultM1D, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(pinsMeas, utlSimM1D, resultM1D, tolerance));
                        } else {
                            VI.ReadMeasureSamples(pinsMeas, resultM2D, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(pinsMeas, utlSimM2D, resultM2D, tolerance));
                        }
                    }
                    // disconnect the measure start/step trigger
                    VI.DisconnectMeasureTrigger(pinsMeas, trigType);
                    DIGITAL.DisconnectSyncRef("Sync1");
                }
            }
        }
        std::cout << "patTrigDelays = " << patTrigDelays << "sec" << std::endl;
        VI.ForceV(pinsForce, 0.0);
        VI.Disconnect(pins);
        // This call is needed to clean up GX1; otherwise, it causes some fails in other tests (PerChanFVMV
        // or PerSiteFVMV) that share the some channels from this test.
        VI.Initialize(pinsForce);
    }
    // restore the debug flag per test
    dbgPerTest = false;
} // PatFNMV

// Test Sample Rate Range or Measure Min Delay FVMV and using pattern triggers
void DoSampleRate(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("SampleRate")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping SampleRate: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping SampleRate: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaSampleRate"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping SampleRate" << endl;
        return;
    }

    const StringS loSamplePat("PatternBurstLoSample");
    const StringS hiSamplePat("PatternBurstHiSample");
    const StringS hiSamplePat2("PatternBurstHiSample2");

    // run both on simulator and tester
    PinML highSampleRatePins("pgHiSampleRate");
    PinML lowSampleRatePins ("pgLoSampleRate");
    PinML pins(highSampleRatePins + lowSampleRatePins);
    utl_IPinML iHighSampleRatePins = UTL_GetInternalPinML(highSampleRatePins);
    utl_IPinML iLowSampleRatePins = UTL_GetInternalPinML(lowSampleRatePins);
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    int const numPins(pins.GetNumPins());
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    const int numChans(rsrc.getNumResourceItems());

    double const mvRanges[cpmSize] = { 12.5, 25.0 };
    // TODO: put back these two lines and remove the next two lines when FW supports power consumption
    //double const loSampleRateForce(1.1);
    //double const hiSampleRateForce(0.5);
    double const loSampleRateForce(0.55);
    double const hiSampleRateForce(0.2);

    /*
    The pattern period is 100ns or 0.1us
    Time between triggers = DEF_TRIG_PROP_DELAY + DEF_RESYNC_INT_DELAY + trigDelay + (measDelay * avgCount)
    This table is to calculate the time or repeat count between pattern triggers
    LoSample:  10.5us + 16x6us    = 10.5us + 96us    = 106.5 us,  repeat = 106.5us / 0.1us = 1065
    HiSample:  10.5us + 16x2.86us = 10.5us + 45.76us = 56.26 us,  repeat = 56.26us / 0.1us = 562.6 -> 565
    HiSample2: 10.5us + 16x4us    = 10.5us + 64us    = 74.5 us,   repeat = 74.5us  / 0.1us = 745
    */
    int const sample(4);
    int const avgCount(16);
    double const measDelay(6e-6);
    double const minDelay(2.86e-6);
    double const minDelay2(4.0e-6);
    double const mvRange(mvRanges[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        // check successful SyncTable sync line allocation
        UnitTestSetupObjects setupObjects("TestGroupSync__0", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        double const tolHiSample(getPctErr(hiSampleRateForce) + fvErr + mvErr);
        double const tolLoSample(getPctErr(loSampleRateForce) + fvErr + mvErr);

        FloatM2D hiSampleMeasM2D(highSampleRatePins.GetNumPins(), sample, -1.0);
        FloatM2D expHiSampleM2D(highSampleRatePins.GetNumPins(), sample, hiSampleRateForce);
        FloatM2D expLoSampleM2D(pins.GetNumPins(),  sample, loSampleRateForce);
        FloatM1D expMixSampleM1D(numPins, loSampleRateForce);
        FloatM2D utlVoidM2D(numPins, sample, UTL_VOID);
        FloatM2D measM2D;
        FloatM2D expMixSampleM2D(numPins, sample, 0.0);

        utl_IPinMLIter ipinItr;
        int pinIdx(0);
        utl_IRWFloatM1DIter expMixSampleItr(expMixSampleM1D, ipinItr);
        for (ipinItr = iPins.Begin(); !ipinItr.End() && pinIdx < numChans; ++ipinItr, ++pinIdx) {
            Core::Resource const &rsrc(ipinItr->GetTesterBusResourceItem());
            int const chanIdx(rsrc.getInstrRelativeId());
            *expMixSampleItr = ((chanIdx % 8) < 4) ? hiSampleRateForce : loSampleRateForce;
            if (isDebug)
                std::cout << "Site=" << ipinItr->GetSite()
                    << ", chan="     << (chanIdx+1)
                    << ", pinIdx="   << pinIdx
                    << ", force="    << (*expMixSampleItr)
                    << ", rsrc="     << rsrc
                    << std::endl;
        }
        for ( SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr ) {
            SITE const site(*sItr);
            for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
                double const exp(expMixSampleM1D[site][pinIdx]);
                for (int samIdx(0); samIdx < sample; ++samIdx) {
                    expMixSampleM2D[site][pinIdx][samIdx] = exp;
                }
            }
        }

        // connect
        DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("AllPins", DIGITAL_DRV_STATE_LOW);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        // Low Sample Rate Range Test"
        VI.ForceV(pins, loSampleRateForce);

        if (isDebug) {
            int const lsrNumPins(pins.GetNumPins());
            FloatM1D fvLsrReadM1D(lsrNumPins);
            FloatM1D fiClampLsrReadM1D(lsrNumPins);
            readPmuVForce(pins, fvLsrReadM1D, fiClampLsrReadM1D);
            CHECK_CLOSE(loSampleRateForce, fvLsrReadM1D, PE_FV_REF_VAL_LSB);
            CHECK_CLOSE(MAX_ICLAMP, fiClampLsrReadM1D, PE_ICLAMP_REF_VAL_LSB);
        }

        // test boundaries (5us and 128us) of measure delays in the low sample rate
        FloatM1D measDelayLower(pins.GetNumPins(), 5e-6);
        FloatM1D measDelayUpper(pins.GetNumPins(), 128e-6);
        VI.SetMeasureDelay(pins, measDelayLower);
        CHECK_CLOSE(measDelayLower, VI.GetMeasureDelay(pins), 1e-10);
        VI.SetMeasureDelay(pins, measDelayUpper);
        CHECK_CLOSE(measDelayUpper, VI.GetMeasureDelay(pins), 1e-10);

        // connect measure step trigger
        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync1");
        DIGITAL.ConnectSyncRefTrigger(
            "Sync1",
            "P00",
            DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/,
            DIGITAL_TRIGGER_PULSE);

        VI.SetMeasureVRange(pins, mvRange);
        VI.SetMeasureSamples(pins, sample);
        VI.SetSamplesAverageCount(pins, avgCount);

        // low sample rate
        VI.SetMeasureDelay(pins, measDelay);
        // start measure sample
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        Breakpoint("after start measure for low sample");

        DIGITAL.TestPattern(loSamplePat, false, TM_PASS);
        // wait for adc measurements to be done
        CHECK_EQUAL(false, VI.Wait(pins));
        Breakpoint("after trigger for low sample");

        VI.ReadMeasureSamples(pins, measM2D, utlVoidM2D);
        if (isSim())
            measM2D = expLoSampleM2D;
        VERBOSE_CHECK(checkClose(pins, expLoSampleM2D, measM2D, tolLoSample));

        VI.ForceV(highSampleRatePins, hiSampleRateForce);
        if (isDebug) {
            int const hsrNumPins(highSampleRatePins.GetNumPins());
            FloatM1D fvHsrReadM1D(hsrNumPins);
            FloatM1D fiClampHsrReadM1D(hsrNumPins);
            readPmuVForce(highSampleRatePins, fvHsrReadM1D, fiClampHsrReadM1D);
            CHECK_CLOSE(hiSampleRateForce, fvHsrReadM1D, PE_FV_REF_VAL_LSB);
            CHECK_CLOSE(MAX_ICLAMP, fiClampHsrReadM1D, PE_ICLAMP_REF_VAL_LSB);
        }

        // high sample rate
        VI.SetMeasureDelay(highSampleRatePins, measDelay, minDelay);
        VI.StartMeasure(highSampleRatePins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        Breakpoint("after start measure for high sample");

        DIGITAL.TestPattern(hiSamplePat, false, TM_PASS);
        // wait for adc measurements to be done
        CHECK_EQUAL(false, VI.Wait(highSampleRatePins));
        Breakpoint("after trigger for high sample");

        VI.ReadMeasureSamples(highSampleRatePins, hiSampleMeasM2D, utlVoidM2D);
        if (isSim())
            hiSampleMeasM2D = expHiSampleM2D;
        VERBOSE_CHECK(checkClose(highSampleRatePins, expHiSampleM2D, hiSampleMeasM2D, tolHiSample));

        FloatM1D getMinDelay = VI.GetMeasureDelay(highSampleRatePins, true);
        CHECK_CLOSE(getMinDelay, 2.86e-6, 1e-10);

        // low sample rate
        VI.SetMeasureDelay(pins, measDelay);
        // start measure sample
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

        DIGITAL.TestPattern(loSamplePat, false, TM_PASS);
        // wait for adc measurements to be done
        CHECK_EQUAL(false, VI.Wait(pins));

        VI.ReadMeasureSamples(pins, measM2D, utlVoidM2D);
        if (isSim())
            measM2D = expMixSampleM2D;
        VERBOSE_CHECK(checkClose(pins, expMixSampleM2D, measM2D, tolLoSample));

        getMinDelay = VI.GetMeasureDelay(highSampleRatePins, true);
        CHECK_CLOSE(getMinDelay, 5e-6, 1e-10);

        // high sample rate
        VI.SetMeasureDelay(highSampleRatePins, measDelay, minDelay2);
        VI.StartMeasure(highSampleRatePins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

        DIGITAL.TestPattern(hiSamplePat2, false, TM_PASS);
        // wait for adc measurements to be done
        CHECK_EQUAL(false, VI.Wait(highSampleRatePins));

        VI.ReadMeasureSamples(highSampleRatePins, hiSampleMeasM2D, utlVoidM2D);
        if (isSim())
            hiSampleMeasM2D = expHiSampleM2D;
        VERBOSE_CHECK(checkClose(highSampleRatePins, expHiSampleM2D, hiSampleMeasM2D, tolHiSample));

        // low sample rate
        VI.SetMeasureDelay(pins, measDelay);
        // start measure sample
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

        DIGITAL.TestPattern(loSamplePat, false, TM_PASS);
        // wait for adc measurements to be done
        CHECK_EQUAL(false, VI.Wait(pins));

        VI.ReadMeasureSamples(pins, measM2D, utlVoidM2D);
        if (isSim())
            measM2D = expMixSampleM2D;
        VERBOSE_CHECK(checkClose(pins, expMixSampleM2D, measM2D, tolLoSample));

        // disconnect the measure step trigger
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
        DIGITAL.DisconnectSyncRef("Sync1");

        VI.ForceV(pins, 0.0);
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
} // SampleRate

// Test the MI range that will be changed to follow the FI range (4mA) in the FI mode.
// In FV mode, MI range can be programmed to other range; for example 400uA, 40uA, or 4uA.
void DoMeasureIRange(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureIRange")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping MeasureIRange: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping MeasureIRange: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaMeasureIRange"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping MeasureIRange" << endl;
        return;
    }
    const double vClampsHi[] = { 12.5,  25.0};
    const double vClampsLo[] = {-12.5, -2.0};
    const double vClampHi(vClampsHi[cpmIdx]);
    const double vClampLo(vClampsLo[cpmIdx]);
    const double measDelay(10e-6);
    const int sample(16);
    const double iPercent(0.15);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        const int resIdx(1); // use pg3K resistor
        PinML pins(sqaResPgs[resIdx]);
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const int numPins(pins.GetNumPins());
        FloatM1D miRangeM1D(numPins, 0.0);
        FloatM1D iMeasM1D(numPins, 0.0);
        FloatM1D resM1D(expectResistorM1Ds[cpmIdx][resIdx]);
        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID;

        VI.InitializeMeasure(pins);
        VI.Disconnect(pins);

        VI.SetMeasureSamples(pins, sample);
        VI.SetMeasureDelay(pins, measDelay);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        // Test FVMI with MI range set to 400uA
        double vForce(1.2);
        double miRange(400e-6);
        double miErr(getMiErr(miRange));
        FloatM1D iExpectFvmiM1D(numPins);
        FloatM1D iTolFvmiM1D(numPins);
        for ( SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr ) {
            SITE const site(*sItr);
            for (int i = 0; i < numPins; ++i) {
                iExpectFvmiM1D[site][i] = isSim() ? 0.0 : (vForce/resM1D[site][i]);
                iTolFvmiM1D[site][i] = getPctErr(iExpectFvmiM1D[site][i], iPercent) + fvErr/resM1D[site][i] + miErr;
            }
        }
        if (isDebug) {
            std::cout << "MeasureIRange: FVMI, pins=" << (sqaResPgs[resIdx])
                << ", vForce="  << vForce  << "V"
                << ", miRange=" << miRange << "A"
                << std::endl;
        }
        VI.ForceV(pins, vForce);
        VI.SetMeasureIRange(pins, miRange);
        readPmuIrange(pins, miRangeM1D);
        CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        readPmuIrange(pins, miRangeM1D);
        CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        VI.ReadMeasureAverage(pins, iMeasM1D, utlVoidM1D);
        VERBOSE_CHECK(checkClose(pins, iExpectFvmiM1D, iMeasM1D, iTolFvmiM1D));

        // Test FIMI and MI range will be changed to 4mA by driver
        // TODO: put back this line and remove the next line when FW supports power consumption
        //const double iForce(3e-3);
        const double iForce(2e-3);
        miRange = DEF_MI_RANGE; // 4ma
        FloatM1D iExpectFimiM1D(numPins, isSim() ? 0.0 : iForce);
        const double iTolFimi(getPctErr(iForce) + fiErr + getMiErr(miRange));
        if (isDebug) {
            std::cout << "MeasureIRange: FIMI, pins=" << (sqaResPgs[resIdx])
                << ", iForce="  << iForce  << "A"
                << ", read miRange=" << miRange << "A"
                << std::endl;
        }
        VI.ForceI(pins, iForce);
        VI.SetClampsV(pins, vClampHi, vClampLo);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        readPmuIrange(pins, miRangeM1D);
        CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        VI.ReadMeasureAverage(pins, iMeasM1D, utlVoidM1D);
        VERBOSE_CHECK(checkClose(pins, iExpectFimiM1D, iMeasM1D, iTolFimi));

        // Test FVMI without changing MI range and MI range should still be 4mA
        vForce = 1.0;
        miRange = DEF_MI_RANGE; // 4mA
        miErr = getMiErr(miRange);
        for ( SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr ) {
            SITE const site(*sItr);
            for (int i = 0; i < numPins; ++i) {
                iExpectFvmiM1D[site][i] = isSim() ? 0.0 : (vForce/resM1D[site][i]);
                iTolFvmiM1D[site][i] = getPctErr(iExpectFvmiM1D[site][i], iPercent) + fvErr/resM1D[site][i] + miErr;
            }
        }
        if (isDebug) {
            std::cout << "MeasureIRange: FVMI (reforce V but MI range not changed) pins=" << (sqaResPgs[resIdx])
                << ", vForce="  << vForce  << "V"
                << ", miRange=" << miRange << "A"
                << std::endl;
        }
        VI.ForceV(pins, vForce);
        readPmuIrange(pins, miRangeM1D);
        CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        readPmuIrange(pins, miRangeM1D);
        CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        VI.ReadMeasureAverage(pins, iMeasM1D, utlVoidM1D);
        VERBOSE_CHECK(checkClose(pins, iExpectFvmiM1D, iMeasM1D, iTolFvmiM1D));

        // Test FVMI without re-forcing voltage but changing MI range to 400uA
        miRange = 400e-6; // changing MI range to 400uA
        miErr = getMiErr(miRange);
        for ( SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr ) {
            SITE const site(*sItr);
            for (int i = 0; i < numPins; ++i) {
                iExpectFvmiM1D[site][i] = isSim() ? 0.0 : (vForce/resM1D[site][i]);
                iTolFvmiM1D[site][i] = getPctErr(iExpectFvmiM1D[site][i], iPercent) + fvErr/resM1D[site][i] + miErr;
            }
        }
        if (isDebug) {
            std::cout << "MeasureIRange: FVMI (no re-force V but MI range changed) pins=" << (sqaResPgs[resIdx])
                << ", vForce="  << vForce  << "V"
                << ", miRange=" << miRange << "A"
                << std::endl;
        }
        VI.StartMeasure(
            pins,
            VI_MEASURE_I,
            VI_MEASURE_AVERAGE,
            miRange, // program MI range to 400uA
            sample,
            measDelay);
        readPmuIrange(pins, miRangeM1D);
        CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        VI.ReadMeasureAverage(pins, iMeasM1D, utlVoidM1D);
        VERBOSE_CHECK(checkClose(pins, iExpectFvmiM1D, iMeasM1D, iTolFvmiM1D));
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
void DoFVMV(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("FVMV")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping FVMV: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping FVMV: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaFVMV"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping FVMV" << endl;
        return;
    }

    enum { forceSize = 7 };

    // TODO: put back these two lines and removes the next two lines when FW supports power consumption
    //const double vForces       [cpmSize][forceSize] = {{ 12.0,  0.5,  0.05,  0.0,  -0.05, -0.5,  -12.0 },
    //                                                   { 24.0,  0.5,  0.05,  0.0,  -0.05, -0.5,  -1.8  }};
    const double vForces       [cpmSize][forceSize] = {{ 6.0,   0.5,  0.05,  0.0,  -0.05, -0.5,  -6.0  },
                                                       { 6.0,   0.5,  0.05,  0.0,  -0.05, -0.5,  -1.8  }};
    const double mvRanges      [cpmSize][forceSize] = {{ 12.2,  6.5,  4.6,   9.0,   7.0,   8.0,   12.4 },
                                                       { 24.2,  15.5, 2.1,   1.9,  -1.1,  -1.8,  -1.9  }};
    const double mvRangesChange[cpmSize][forceSize] = {{ 12.4,  6.9,  5.0,   7.0,   7.5,   6.26,  12.1 },
                                                       { 24.4,  5.0,  2.0,   3.5,  -1.3,  -1.5,  -1.8  }};
    const double mvRangesExpect[cpmSize][forceSize] = {{ 12.5,  12.5, 6.25,  12.5,  12.5,  12.5,  12.5 },
                                                       { 25.0,  25.0, 25.0,  25.0, -2.0,  -2.0,  -2.0  }};
    const int    samples                [forceSize] =  { 4,     256,  1,     128,   129,   10,    32   };
    const int    samplesChange          [forceSize] =  { 8,     128,  512,   64,    127,   20,    16   };
    const int    avgCounts              [forceSize] =  { 16,    128,  64,    32,    20,    13,    2    };
    const double measDelays             [forceSize] =  { 6e-6,  9e-6, 8e-6,  8e-6,  7e-6,  8e-6,  5e-6 };
    const char* fvmvPgs[cpmSize][forceSize] = {
        {
        "pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg3K+pg30K+pg300K"},
        {
        "pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg3K+pg30K+pg300K"}};

    const double fvDefRanges[cpmSize] = { 12.5, 25.0 };
    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        VI.SetTimeout(1.0); // 1 sec

        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // Initialize imeasure range to max range
        VI.SetMeasureIRange(pins, MAX_MI_RANGE);

        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Disconnect(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            const int numPins(pins.GetNumPins());
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pins, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        }

        for (int forceIdx = 0; forceIdx < forceSize; ++forceIdx) {
            const PinML fvmvPins(fvmvPgs[cpmIdx][forceIdx]);
            const double vForce(vForces[cpmIdx][forceIdx]);
            const double mvRange(mvRanges[cpmIdx][forceIdx]);
            const double mvRangeChange(mvRangesChange[cpmIdx][forceIdx]);
            const double mvRangeExpect(mvRangesExpect[cpmIdx][forceIdx]);
            const int sample(samples[forceIdx]);
            const int sampleChange(samplesChange[forceIdx]);
            const int avgCount(avgCounts[forceIdx]);
            const double measDelay(measDelays[forceIdx]); // in sec
            const double vExpect(isSim() ? 0.0 : vForce);
            double tolerance(getPctErr(vForce) + fvErr + mvErr);
            if (tolerance < zeroVTol)
                tolerance = zeroVTol;
            const int numPins(fvmvPins.GetNumPins());
            if (isDebug) {
                std::cout << "FVMV: pins=" << (fvmvPgs[cpmIdx][forceIdx])
                    << ", vForce="         << vForce << "V"
                    << ", mvRange="        << mvRange << "V"
                    << ", vExpect="        << vForce << "V"
                    << ", mvRangeExpect="  << mvRangeExpect << "V"
                    << ", tolerance="      << tolerance
                    << ", sample="         << sample
                    << ", measDelay="      << measDelay << "s"
                    << std::endl;
            }

            VI.InitializeMeasure(fvmvPins);

            // Clamp/Force setup
            VI.Force(fvmvPins, VI_FORCE_V, vForce, fvDefRange, MAX_ICLAMP);
            Breakpoint("FVMV: after force voltage");

            if (isDebug) {
                FloatM1D fvReadM1D(numPins);
                FloatM1D fiClampReadM1D(numPins);
                readPmuVForce(fvmvPins, fvReadM1D, fiClampReadM1D);
                CHECK_CLOSE(vForce, fvReadM1D, PE_FV_REF_VAL_LSB);
                CHECK_CLOSE(MAX_ICLAMP, fiClampReadM1D, PE_ICLAMP_REF_VAL_LSB);
            }

            for (int methodIdx = 0; methodIdx < methodSize; ++methodIdx) {
                MEASURE_METHOD const measMethod(measMethods[methodIdx]);
                VI.SetMeasureMethod(measMethod);

                for (int modeIdx(0); modeIdx < modeSize; ++modeIdx) {
                    VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                    int const countExpect(measMode == VI_MEASURE_AVERAGE ? 1 : sample);

                    FloatM1D utlVoidM1D(numPins);
                    utlVoidM1D = UTL_VOID;
                    FloatM1D resultM1D;
                    FloatM1D resultM1DChange;
                    FloatM1D expectM1D(numPins);
                    expectM1D = vExpect;
                    FloatM2D utlVoidM2D(numPins);
                    utlVoidM2D = UTL_VOID;
                    FloatM2D resultM2D;
                    FloatM2D resultM2DChange;
                    FloatM2D expectM2D(numPins, sample, vExpect);
                    FloatM2D expectM2DChange(numPins, sampleChange, vExpect);
                    UnsignedM1D unsignedResults;

                    VI.SetSamplesAverageCount(fvmvPins, avgCount);

                    // start measure
                    VI.StartMeasure(
                        fvmvPins,
                        VI_MEASURE_V,
                        measMode,
                        mvRange,
                        sample,
                        measDelay);
                    CHECK_EQUAL(false, VI.Wait(fvmvPins));

                    Breakpoint("FVMV: after start measure");

                    CHECK_EQUAL(mvRangeExpect, VI.GetMeasureVRange(fvmvPins));
                    FloatM1D mvRangeReadM1D(numPins);
                    readPmuVrange(fvmvPins, mvRangeReadM1D);
                    CHECK_CLOSE(mvRangeExpect, mvRangeReadM1D, 1e-10);

                    // read measure
                    VI.ReadMeasureCount(fvmvPins, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(countExpect, unsignedResults);
                    if (measMode == VI_MEASURE_AVERAGE) {
                        VI.ReadMeasureAverage(fvmvPins, resultM1D, utlVoidM1D);
                        VERBOSE_CHECK(checkClose(fvmvPins, expectM1D, resultM1D, tolerance));
                    } else {
                        VI.ReadMeasureSamples(fvmvPins, resultM2D, utlVoidM2D);
                        VERBOSE_CHECK(checkClose(fvmvPins, expectM2D, resultM2D, tolerance));
                    }

                    // start atomic measure
                    VI.StartMeasure(fvmvPins, VI_MEASURE_V, measMode);
                    CHECK_EQUAL(false, VI.Wait(fvmvPins));
                    // read measure
                    VI.ReadMeasureCount(fvmvPins, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(countExpect, unsignedResults );
                    if (measMode == VI_MEASURE_AVERAGE) {
                        VI.ReadMeasureAverage(fvmvPins, resultM1D, utlVoidM1D);
                        VERBOSE_CHECK(checkClose(fvmvPins, expectM1D, resultM1D, tolerance));
                    } else {
                        VI.ReadMeasureSamples(fvmvPins, resultM2D, utlVoidM2D);
                        VERBOSE_CHECK(checkClose(fvmvPins, expectM2D, resultM2D, tolerance));
                    }

                    // change measure range
                    VI.SetMeasureVRange(fvmvPins, mvRangeChange);

                    VI.SetMeasureSamples(fvmvPins, sampleChange);

                    // start and read measure
                    if (measMode == VI_MEASURE_AVERAGE) {
                        VI.MeasureVAverage(fvmvPins, resultM1DChange, utlVoidM1D);
                        VERBOSE_CHECK(checkClose(fvmvPins, expectM1D, resultM1DChange, tolerance));
                    } else {
                        VI.MeasureVSamples(fvmvPins, resultM2DChange, utlVoidM2D);
                        VERBOSE_CHECK(checkClose(fvmvPins, expectM2DChange, resultM2DChange, tolerance));
                    }
                }
            }
        }
        VI.ForceV(pins, 0.0);
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// Test the Measure Rountines: force voltage and measure current with CPU trigger
void DoFVMI(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("FVMI")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping FVMI: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping FVMI: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaFVMI"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping FVMI" << endl;
        return;
    }

    enum { forceSize =  8 };

    // 1. Cannot force too close to 0V in the 12.5V compliance mode with 300 Ohms and 4uA/40uA range.
    // 2. Cannot force too close to -2V in the 25V compliance mode with big current range (4mA)
    // since it will clamp.
    // TODO: put back this array when FW supports power consumption
#if 0
    const double vForces [cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        {  1.2,   -1.2,    0.15,  -0.15,   0.12,  -0.12,   0.08,  -0.08   },    // 300
        { -6.0,    6.0,   -0.6,    0.6,   -0.12,   0.12,  -0.08,   0.08   },    // 3K
        {  12.5,  -12.5,   3.0,   -3.0,    0.3,   -0.3,    0.08,  -0.08   },    // 30K
        { -12.5,   12.5,  -1.35,   1.35,  -1.2,    1.2,   -0.3,    0.3    }},   // 300K
        { // 25V
        {  1.2,   -0.6,    1.0,   -0.4,    0.5,   -0.3,    0.3,   -0.2    },    // 300
        {  9.0,    6.0,   -0.6,    1.0,   -0.5,    0.5,   -0.25,   0.25   },    // 3K
        {  25.0,   12.2,   2.0,   -2.0,    0.3,   -0.3,    0.12,  -0.12   },    // 30K
        {  25.0,   12.5,   12.0,   1.35,  -1.2,    1.2,   -0.3,    0.3    }}};  // 300K
#endif
    // TODO: remove this array when FW supports power consumption
#if 1
    const double vForces [cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        {  0.6,   -0.6,    0.15,  -0.15,   0.12,  -0.12,   0.08,  -0.08   },    // 300
        { -6.0,    6.0,   -0.6,    0.6,   -0.12,   0.12,  -0.08,   0.08   },    // 3K
        {  12.5,  -12.5,   3.0,   -3.0,    0.3,   -0.3,    0.08,  -0.08   },    // 30K
        { -12.5,   12.5,  -1.35,   1.35,  -1.2,    1.2,   -0.3,    0.3    }},   // 300K
        { // 25V
        {  0.6,   -0.6,    0.5,   -0.4,    0.4,   -0.3,    0.3,   -0.2    },    // 300
        {  6.0,    4.0,   -0.6,    1.0,   -0.5,    0.5,   -0.25,   0.25   },    // 3K
        {  25.0,   12.2,   2.0,   -2.0,    0.3,   -0.3,    0.12,  -0.12   },    // 30K
        {  25.0,   12.5,   12.0,   1.35,  -1.2,    1.2,   -0.3,    0.3    }}};  // 300K
#endif
    // TODO: put back this array when FW supports power consumption
#if 0
    const double iValues [cpmSize][sqaResSize][forceSize] = { // not used but give estimate the expect current values
        { // 12p5V
        {  4e-3,  -4e-3,   500e-6,-500e-6, 400e-6,-400e-6, 267e-6,-267e-6 },    // 300
        { -2e-3,   2e-3,  -200e-6, 200e-6,-67e-6,  67e-6, -50e-6,  50e-6  },    // 3K
        {  417e-6,-417e-6, 100e-6,-100e-6, 10e-6, -10e-6,  2.7e-6,-2.7e-6 },    // 30K
        { -42e-6,  42e-6, -4.5e-6, 4.5e-6,-4e-6,   4e-6,  -1e-6,   1e-6   }},   // 300K
        { // 25V
        {  4e-3,  -2e-3,   3.3e-3,-1.3e-3, 1.7e-3,-1e-3,   1.0e-3,-667e-6 },    // 300
        {  3e-3,   2e-3,  -200e-6, 333e-6,-167e-6, 167e-6,-83e-6,  83e-6  },    // 3K
        {  833e-6, 407e-6, 67e-6, -67e-6,  10e-6, -10e-6,  4e-6,  -4e-6   },    // 30K
        {  83e-6,  42e-6,  40e-6,  4.5e-6,-4e-6,   4e-6,  -1e-6,   1e-6   }}};  // 300K
#endif
    // TODO: remove this array when FW supports power consumption
#if 1
    const double iValues [cpmSize][sqaResSize][forceSize] = { // not used but give estimate the expect current values
        { // 12p5V
        {  2e-3,  -2e-3,   500e-6,-500e-6, 400e-6,-400e-6, 267e-6,-267e-6 },    // 300
        { -2e-3,   2e-3,  -200e-6, 200e-6,-67e-6,  67e-6, -50e-6,  50e-6  },    // 3K
        {  417e-6,-417e-6, 100e-6,-100e-6, 10e-6, -10e-6,  2.7e-6,-2.7e-6 },    // 30K
        { -42e-6,  42e-6, -4.5e-6, 4.5e-6,-4e-6,   4e-6,  -1e-6,   1e-6   }},   // 300K
        { // 25V
        {  2e-3,  -2e-3,   1.7e-3,-1.3e-3, 1.3e-3,-1e-3,   1.0e-3,-667e-6 },    // 300
        {  2e-3,   1.3e-3,-200e-6, 333e-6,-167e-6, 167e-6,-83e-6,  83e-6  },    // 3K
        {  833e-6, 407e-6, 67e-6, -67e-6,  10e-6, -10e-6,  4e-6,  -4e-6   },    // 30K
        {  83e-6,  42e-6,  40e-6,  4.5e-6,-4e-6,   4e-6,  -1e-6,   1e-6   }}};  // 300K
#endif
    const double mvRanges[cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        {  12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5   },    // 300
        {  12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5   },    // 3K
        {  12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5   },    // 30K
        {  12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5   }},   // 300K
        { // 25V
        {  25.0,  -2.0,    25.0,  -2.0,    25.0,  -2.0,    25.0,  -2.0    },    // 300
        {  25.0,   25.0,  -2.0,    25.0,  -2.0,    25.0,  -2.0,    25.0   },    // 3K
        {  25.0,   25.0,   25.0,  -2.0,    25.0,  -2.0,    25.0,  -2.0    },    // 30K
        {  25.0,   25.0,   25.0,   25.0,  -2.0,    25.0,  -2.0,    25.0   }}};  // 300K
    const double miRanges [cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        {  3.5e-3, 2.7e-3, 450e-6, 460e-6, 300e-6, 200e-6, 350e-6, 360e-6 },    // 300
        {  3.5e-3, 2.7e-3, 350e-6, 360e-6, 30e-6,  20e-6,  35e-6,  36e-6  },    // 3K
        {  2e-3,   1e-3,   370e-6, 350e-6, 30e-6,  20e-6,  3.5e-6, 3.6e-6 },    // 30K
        {  90e-6,  85e-6,  30e-6,  39e-6,  3e-6,   2e-6,   3.9e-6, 3.8e-6 }},   // 300K
        { // 25V
        {  3.5e-3, 2.7e-3, 3.4e-3, 1.6e-3, 2.5e-3, 1.1e-3, 1.2e-3, 700e-6 },    // 300
        {  3.5e-3, 2.7e-3, 350e-6, 360e-6, 200e-6, 180e-6, 100e-6, 90e-6  },    // 3K
        {  2e-3,   1e-3,   370e-6, 350e-6, 30e-6,  20e-6,  3.5e-6, 3.6e-6 },    // 30K
        {  90e-6,  85e-6,  30e-6,  39e-6,  3e-6,   2e-6,   3.9e-6, 3.8e-6 }}};  // 300K
    const double miRangesChange [cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        {  3.7e-3, 2.9e-3, 470e-6, 490e-6, 350e-6, 250e-6, 370e-6, 390e-6 },    // 300
        {  3.7e-3, 2.9e-3, 370e-6, 390e-6, 35e-6,  25e-6,  37e-6,  39e-6  },    // 3K
        {  490e-6, 500e-6, 380e-6, 385e-6, 32e-6,  25e-6,  3.7e-6, 3.9e-6 },    // 30K
        {  100e-6, 80e-6,  35e-6,  38e-6,  2e-6,   3e-6,   3.7e-6, 3.9e-6 }},   // 300K
        { // 25V
        {  3.7e-3, 2.8e-3, 3.5e-3, 1.7e-3, 2.6e-3, 1.2e-3, 1.3e-3, 800e-6 },    // 300
        {  3.8e-3, 2.9e-3, 360e-6, 370e-6, 300e-6, 190e-6, 110e-6, 95e-6  },    // 3K
        {  490e-6, 500e-6, 380e-6, 385e-6, 32e-6,  25e-6,  3.7e-6, 3.9e-6 },    // 30K
        {  100e-6, 80e-6,  35e-6,  38e-6,  2e-6,   3e-6,   3.7e-6, 3.9e-6 }}};  // 300K
    const double miRangesExpect [cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        {  4e-3,   4e-3,   4e-3,   4e-3,   400e-6, 400e-6, 400e-6, 400e-6 },    // 300
        {  4e-3,   4e-3,   400e-6, 400e-6, 40e-6,  40e-6,  40e-6,  40e-6  },    // 3K
        {  4e-3,   4e-3,   400e-6, 400e-6, 40e-6,  40e-6,  4e-6,   4e-6   },    // 30K
        {  400e-6, 400e-6, 40e-6,  40e-6,  4e-6,   4e-6,   4e-6,   4e-6   }},   // 300K
        { // 25V
        {  4e-3,   4e-3,   4e-3,   4e-3,   4e-3,   4e-3,   4e-3,   4e-3   },    // 300
        {  4e-3,   4e-3,   400e-6, 400e-6, 400e-6, 400e-6, 400e-6, 400e-6 },    // 3K
        {  4e-3,   4e-3,   400e-6, 400e-6, 40e-6,  40e-6,  4e-6,   4e-6   },    // 30K
        {  400e-6, 400e-6, 40e-6,  40e-6,  4e-6,   4e-6,   4e-6,   4e-6   }}};  // 300K
    const int    samples         [forceSize] =
        {  40,     256,    400,    508,    450,    100,    124,    124    };
    const int    samplesChange   [forceSize] =
        {  80,     128,    512,    640,    460,    101,    100,    120    };
    const int    avgCounts       [forceSize] =
        {  16,     128,    64,     32,     20,     13,     2,      6      };
    const double measDelays      [forceSize] =
        {  10e-6,  12e-6,  50e-6,  100e-6, 17e-6,  18e-6,  55e-6,  50e-6  };
    const double fvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double vClampsMax [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin [cpmSize] = { -12.5, -2.0  };
    const double percents   [cpmSize] = {  0.10,  0.15 };

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);
    const double percent(percents[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // Initialize imeasure range to max range
        VI.SetMeasureIRange(pins, MAX_MI_RANGE);

        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Disconnect(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            const int numPins(pins.GetNumPins());
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pins, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        }

        for (int resIdx = 0; resIdx < sqaResSize; ++resIdx) {
            const PinML fvmiPins(sqaResPgs[resIdx]);
            utl_IPinML fvmiIPins = UTL_GetInternalPinML(fvmiPins);
            const FloatM1D & resistorM1D(resistorM1Ds[cpmIdx][resIdx]);
            const int numPins(fvmiPins.GetNumPins());

            for (int forceIdx = 0; forceIdx < forceSize; ++forceIdx) {
                const double vForce(vForces[cpmIdx][resIdx][forceIdx]);
                const double iValue(iValues[cpmIdx][resIdx][forceIdx]);
                const double mvRange(mvRanges[cpmIdx][resIdx][forceIdx]);
                const double miRange(miRanges[cpmIdx][resIdx][forceIdx]);
                const double miRangeChange(miRangesChange[cpmIdx][resIdx][forceIdx]);
                const double miRangeExpect(miRangesExpect[cpmIdx][resIdx][forceIdx]);
                const int sample(samples[forceIdx]);
                const int sampleChange(samplesChange[forceIdx]);
                const int avgCount(avgCounts[forceIdx]);
                const double measDelay(measDelays[forceIdx]); // in sec
                FloatM1D vExpectM1D(numPins, isSim() ? 0.0 : vForce);
                FloatM1D iExpectM1D(numPins, 0.0);
                iExpectM1D = vExpectM1D / resistorM1D;
                FloatM1D vMeasM1D(numPins, vForce);
                const double vTolerance(getPctErr(vForce) + fvErr + mvErr);
                const double iTolerance(percent * miRangeExpect);
                FloatM1D iTolM1D(numPins, iTolerance);
                FloatM1D utlVoidM1D(numPins);
                utlVoidM1D = UTL_VOID;

                FloatM1D iMeasM1D;
                FloatM1D iMeasM1DChange;
                FloatM2D utlVoidM2D(numPins);
                utlVoidM2D = UTL_VOID;
                FloatM2D iMeasM2D;
                FloatM2D iMeasM2DChange;
                UnsignedM1D unsignedResults;

                FloatM2D iExpectM2D(numPins, sample);
                FloatM2D iTolM2D(numPins, sample);
                FloatM2D iExpectM2DChange(numPins, sampleChange);
                FloatM2D iTolM2DChange(numPins, sampleChange);

                VI.InitializeMeasure(fvmiPins);

                // Clamp/Force setup
                VI.Force(fvmiPins, VI_FORCE_V, vForce, fvDefRange, MAX_ICLAMP, -MAX_ICLAMP);
                Breakpoint("FVMI: after force voltage");

                // start a voltage measure
                VI.StartMeasure(
                    fvmiPins,
                    VI_MEASURE_V,
                    VI_MEASURE_AVERAGE,
                    mvRange,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(fvmiPins));
                VI.ReadMeasureAverage(fvmiPins, vMeasM1D, utlVoidM1D);

                if (!isSim()) {
                    // Formulas:
                    // FVMI into R   Target_I =MV/R_meas,   Error terms = MV_err/R_meas  + MI_err
                    // MaxLim=Target_I + (Target_I*Pct_err) + ( MV_err/R_meas) + MI_err
                    // MinLim=Target_I - (Target_I*Pct_err) - ( MV_err/R_meas) - MI_err
                    // iTolerance = (abs(Target_I)*Pct_err) + ( MV_err/R_meas) + MI_err

                    const double miErr(getMiErr(miRangeExpect));
                    for ( SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr ) {
                        SITE const site(*sItr);
                        for (int i = 0; i < numPins; ++i) {
                            iTolM1D[site][i] = getPctErr(iExpectM1D[site][i], percent) + fvErr/resistorM1D[site][i] + miErr;
                            double const iExp(iExpectM1D[site][i]);
                            double const iTol(iTolM1D[site][i]);
                            for (int j(0); j < sample; ++j) {
                                iExpectM2D[site][i][j] = iExp;
                                iTolM2D[site][i][j] = iTol;
                            }
                            for (int k(0); k < sampleChange; ++k) {
                                iExpectM2DChange[site][i][k] = iExp;
                                iTolM2DChange[site][i][k] = iTol;
                            }
                        }
                    }
                }
                if (isDebug) {
                    std::cout << "FVMI:"
                        << " cpm="    << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                        << ", vForce=" << vForce << "V"
                        << ", iValue=" << iValue << "A"
                        << ", iRange=" << miRangeExpect << "A"
                        << ", sample=" << sample
                        << ", measDelay=" << measDelay << "sec"
                        << std::endl;
                    for (int i = 0; i < numPins; ++i) {
                        std::cout << "pin=" << fvmiPins[i];
                        for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                            SITE const site(*sItr);
                            std::cout << ", site=" << site
                                << ", vExpect=" << vExpectM1D[site][i]  << "V"
                                << ", vMeas="   << vMeasM1D[site][i]    << "V"
                                << ", Res="     << resistorM1D[site][i] << " Ohms"
                                << ", iExp="    << iExpectM1D[site][i]  << "A";
                        }
                        std::cout << std::endl;
                    }
                }
                VERBOSE_CHECK(checkClose(fvmiPins, vExpectM1D, vMeasM1D, vTolerance));

                if (isDebug) {
                    FloatM1D fvReadM1D(numPins);
                    FloatM1D iClampReadM1D(numPins);
                    readPmuVForce(fvmiPins, fvReadM1D, iClampReadM1D);
                    CHECK_CLOSE(vForce, fvReadM1D, PE_FV_REF_VAL_LSB);
                    CHECK_CLOSE(MAX_ICLAMP, iClampReadM1D, PE_ICLAMP_REF_VAL_LSB);
                }

                for (int methodIdx = 0; methodIdx < methodSize; ++ methodIdx) {
                    MEASURE_METHOD const measMethod(measMethods[methodIdx]);
                    VI.SetMeasureMethod(measMethod);

                    for (int modeIdx(0); modeIdx < modeSize; ++modeIdx) {
                        VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                        int const countExpect(measMode == VI_MEASURE_AVERAGE ? 1 : sample);

                        VI.SetSamplesAverageCount(fvmiPins, avgCount);
                        // start measure
                        VI.StartMeasure(
                            fvmiPins,
                            VI_MEASURE_I,
                            measMode,
                            miRange,
                            sample,
                            measDelay);
                        CHECK_EQUAL(false, VI.Wait(fvmiPins));
                        Breakpoint("FVMI: after start measure");

                        if (isDebug) {
                            FloatM1D miRangeReadM1D(numPins);
                            readPmuIrange(fvmiPins, miRangeReadM1D);
                            CHECK_CLOSE(miRangeExpect, miRangeReadM1D, 1e-10);
                        }

                        // read measure
                        VI.ReadMeasureCount(fvmiPins, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL(countExpect, unsignedResults);
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.ReadMeasureAverage(fvmiPins, iMeasM1D, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(fvmiPins, iExpectM1D, iMeasM1D, iTolM1D));
                        } else {
                            VI.ReadMeasureSamples(fvmiPins, iMeasM2D, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(fvmiPins, iExpectM2D, iMeasM2D, iTolM2D));
                        }

                        // start atomic measure
                        VI.StartMeasure(fvmiPins, VI_MEASURE_I, measMode);
                        CHECK_EQUAL(false, VI.Wait(fvmiPins));
                        // read measure
                        VI.ReadMeasureCount(fvmiPins, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL(countExpect, unsignedResults );
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.ReadMeasureAverage(fvmiPins, iMeasM1D, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(fvmiPins, iExpectM1D, iMeasM1D, iTolM1D));
                        } else {
                            VI.ReadMeasureSamples(fvmiPins, iMeasM2D, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(fvmiPins, iExpectM2D, iMeasM2D, iTolM2D));
                        }

                        // change measure range
                        VI.SetMeasureIRange(fvmiPins, miRangeChange);

                        VI.SetMeasureSamples(fvmiPins, sampleChange);

                        // start and read measure
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.MeasureIAverage(fvmiPins, iMeasM1DChange, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(fvmiPins, iExpectM1D, iMeasM1DChange, iTolM1D));
                        } else {
                            VI.MeasureISamples(fvmiPins, iMeasM2DChange, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(fvmiPins, iExpectM2DChange, iMeasM2DChange, iTolM2DChange));
                        }
                    }
                }
            }
        }
        VI.ForceV(pins, 0.0);
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// Test the Measure Rountines: force current and measure voltage with CPU trigger
void DoFIMV(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("FIMV")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping FIMV: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping FIMV: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaFIMV"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping FIMV" << endl;
        return;
    }

    enum { forceSize =  8 };
    const double iForces       [cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        // TODO: put back this line and remove the next line when FW supports power consumption
        //{  4e-3,   -4e-3,   500e-6, -500e-6,  400e-6,-400e-6, 200e-6, -200e-6 },    // 300
        {  2e-3,   -2e-3,   500e-6, -500e-6,  400e-6,-400e-6, 200e-6, -200e-6 },    // 300
        { -2e-3,    2e-3,  -200e-6,  200e-6, -40e-6,  40e-6, -20e-6,   20e-6  },    // 3K
        {  367e-6, -367e-6, 200e-6, -200e-6,  20e-6, -20e-6,  10e-6,  -10e-6  },    // 30K
        { -37e-6,   37e-6, -32e-6,   32e-6,  -22e-6,  22e-6, -12e-6,   12e-6  }},   // 300K
        { // 25V
        // TODO: put back these two lines and remove the next two lines when FW supports power consumption
        //{  4e-3,   -2.0e-3, 500e-6, -500e-6,  400e-6,-400e-6, 200e-6, -200e-6 },    // 300
        //{  3e-3,    2e-3,  -200e-6,  200e-6, -40e-6,  40e-6, -20e-6,   20e-6  },    // 3K
        {  2e-3,   -2.0e-3, 500e-6, -500e-6,  400e-6,-400e-6, 200e-6, -200e-6 },    // 300
        {  2e-3,    2e-3,  -200e-6,  200e-6, -40e-6,  40e-6, -20e-6,   20e-6  },    // 3K
        {  800e-6,  407e-6, 50e-6,  -50e-6,   20e-6, -20e-6,  12e-6,  -12e-6  },    // 30K
        {  80e-6,   42e-6,  40e-6,   35e-6,   30e-6,  25e-6,  20e-6,   10e-6  }}};  // 300K
    const double vValues       [cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        // TODO: put back this line and remove the next line when FW supports power consumption
        //{  1.2,    -1.2,    0.15,   -0.15,    0.12,  -0.12,   0.06,   -0.06   },    // 300
        {  0.6,    -0.6,    0.15,   -0.15,    0.12,  -0.12,   0.06,   -0.06   },    // 300
        { -6.0,     6.0,   -0.6,     0.6,    -0.12,   0.12,  -0.06,    0.06   },    // 3K
        {  11.0,   -11.0,   6.0,    -6.0,     0.6,   -0.6,    0.3,    -0.3    },    // 30K
        { -11.0,    11.0,  -9.6,     9.6,    -6.6,    6.6,   -3.6,     3.6    }},   // 300K
        { // 25V
        // TODO: put back these two lines and remove the next two lines when FW supports power consumption
        //{  1.2,    -0.60,   0.15,   -0.15,    0.12,  -0.12,   0.06,   -0.06   },    // 300
        //{  9.0,     6.0,   -0.6,     0.6,    -0.12,   0.12,  -0.06,    0.06   },    // 3K
        {  0.6,    -0.60,   0.15,   -0.15,    0.12,  -0.12,   0.06,   -0.06   },    // 300
        {  6.0,     6.0,   -0.6,     0.6,    -0.12,   0.12,  -0.06,    0.06   },    // 3K
        {  24.0,    12.2,   1.5,    -1.5,     0.6,   -0.6,    0.36,   -0.36   },    // 30K
        {  24.0,    12.5,   12.0,    10.5,    9.0,    7.5,    6.0,     3.0    }}};  // 300K
    const double miRanges       [cpmSize][sqaResSize][forceSize] = { // these miRanges will be promoted to fiRange (4mA) when in FI mode, keep this code for testing this situation
        { // 12p5V
        {  4e-3,    4e-3,   4e-3,    4e-3,    400e-6, 400e-6, 400e-6,  400e-6 },    // 300
        {  4e-3,    4e-3,   400e-6,  400e-6,  40e-6,  40e-6,  40e-6,   40e-6  },    // 3K
        {  4e-3,    4e-3,   400e-6,  400e-6,  40e-6,  40e-6,  4e-6,    4e-6   },    // 30K
        {  400e-6,  400e-6, 40e-6,   40e-6,   4e-6,   4e-6,   4e-6,    4e-6   }},   // 300K
        { // 25V
        {  4e-3,    4e-3,   4e-3,    4e-3,    400e-6, 400e-6, 400e-6,  400e-6 },    // 300
        {  4e-3,    4e-3,   400e-6,  400e-6,  40e-6,  40e-6,  40e-6,   40e-6  },    // 3K
        {  4e-3,    4e-3,   400e-6,  400e-6,  40e-6,  40e-6,  4e-6,    4e-6   },    // 30K
        {  400e-6,  400e-6, 40e-6,   40e-6,   4e-6,   4e-6,   4e-6,    4e-6   }}};  // 300K
    const double mvRanges      [cpmSize][sqaResSize][forceSize] = {
        {
        {  1.5,     11.5,   11.5,    11.5,    11.5,   11.5,   1.5,     11.5   },   // 300
        {  11.5,    11.5,   11.5,    1.5,     11.5,   1.5,    11.5,    11.5   },   // 3K
        {  11.5,    11.5,   3.5,     11.5,    3.5,    11.5,   11.5,    11.5   },   // 30K
        {  11.5,    11.5,   11.5,    11.5,    11.5,   11.5,   11.5,    4.5    }},  // 300K
        {
        {  1.9,    -1.9,    1.5,    -1.5,     1.0,   -1.0,    0.5,    -0.5    },   // 300
        {  12.0,    11.0,  -1.5,     1.5,    -1.0,    1.0,   -0.5,     0.5    },   // 3K
        {  24.5,    24.0,   12.5,   -2.0,     1.3,   -1.3,    0.5,    -0.5    },   // 30K
        {  24.5,    24.0,   20.0,    12.5,    10,     7.9,    6.5,     3.5    }}}; // 300K
    const double mvRangesChange[cpmSize][sqaResSize][forceSize] = {
        {
        {  2.5,     10.5,   10.5,    10.5,    10.5,   10.5,   2.5,     10.5   },   // 300
        {  10.5,    10.5,   10.5,    2.5,     10.5,   2.5,    10.5,    10.5   },   // 3K
        {  10.5,    10.5,   4.5,     10.5,    4.5,    10.5,   10.5,    10.5   },   // 30K
        {  10.5,    10.5,   10.5,    10.5,    10.5,   10.5,   10.5,    5.5    }},  // 300K
        {
        {  1.8,    -1.8,    1.6,    -1.6,     1.2,   -1.2,    0.6,    -0.6    },   // 300
        {  12.5,    11.5,  -1.7,     1.7,    -1.2,    1.2,   -0.6,     0.6    },   // 3K
        {  24.7,    24.3,   13.5,   -1.4,     1.4,   -1.4,    0.6,    -0.6    },   // 30K
        {  24.7,    24.3,   22.5,    14.5,    10.0,   8.8,    7.6,     3.6    }}}; // 300K
    const double mvRangesExpect[cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        {  6.25,    12.5,   12.5,    12.5,    12.5,   12.5,   6.25,    12.5   },    // 300
        {  12.5,    12.5,   12.5,    6.25,    12.5,   6.25,   12.5,    12.5   },    // 3K
        {  12.5,    12.5,   6.25,    12.5,    6.25,   12.5,   12.5,    12.5   },    // 30K
        {  12.5,    12.5,   12.5,    12.5,    12.5,   12.5,   12.5,    6.25   }},   // 300K
        { // 25V
        {  25.0,   -2.0,    25.0,   -2.0,     25.0,  -2.0,    25.0,   -2.0    },    // 300
        {  25.0,    25.0,  -2.0,     25.0,   -2.0,    25.0,  -2.0,     25.0   },    // 3K
        {  25.0,    25.0,   25.0,   -2.0,     25.0,  -2.0,    25.0,   -2.0    },    // 30K
        {  25.0,    25.0,   25.0,    25.0,    25.0,   25.0,   25.0,    25.0   }}};  // 300K
    const int    samples         [forceSize] =
        {  4,       256,    1,       128,     129,    10,     32,      24     };
    const int    samplesChange   [forceSize] =
        {  8,       128,    512,     64,      127,    20,     16,      12     };
    const int    avgCounts       [forceSize] =
        {  16,      128,    64,      32,      20,     13,     2,       6      };
    const double measDelays      [forceSize] =
        {  16e-6,   19e-6,  50e-6,   100e-6,  17e-6,  18e-6,  55e-6,   50e-6  };

    const double fvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double mvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double vClampsMax [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin [cpmSize] = { -12.5, -2.0  };

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double mvDefRange(mvDefRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // Initialize imeasure range to max range
        VI.SetMeasureIRange(pins, MAX_MI_RANGE);

        VI.SetMeasureVRange(pins, mvDefRange);

        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Disconnect(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            const int numPins(pins.GetNumPins());
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pins, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        }

        for (int resIdx = 0; resIdx < sqaResSize; ++resIdx) {
            const PinML fimvPins(sqaResPgs[resIdx]);
            const int numPins(fimvPins.GetNumPins());
            const FloatM1D & resistorM1D(resistorM1Ds[cpmIdx][resIdx]);

            for (int forceIdx = 0; forceIdx < forceSize; ++forceIdx) {
                const double iForce(iForces[cpmIdx][resIdx][forceIdx]);
                const double vValue(vValues[cpmIdx][resIdx][forceIdx]);
                const double miRange(miRanges[cpmIdx][resIdx][forceIdx]);
                const double mvRange(mvRanges[cpmIdx][resIdx][forceIdx]);
                const double mvRangeChange(mvRangesChange[cpmIdx][resIdx][forceIdx]);
                const double mvRangeExpect(mvRangesExpect[cpmIdx][resIdx][forceIdx]);
                const int sample(samples[forceIdx]);
                const int sampleChange(samplesChange[forceIdx]);
                const int avgCount(avgCounts[forceIdx]);
                const double measDelay(measDelays[forceIdx]); // in sec

                FloatM1D utlVoidM1D(numPins);
                utlVoidM1D = UTL_VOID;
                FloatM1D iMeasM1D(numPins, 0.0);
                FloatM1D vExpectM1D(numPins, 0.0);
                FloatM1D iExpectM1D(numPins, isSim() ? 0.0 : iForce);
                const double miErr(getMiErr(miRange));
                const double iTolerance(getPctErr(iForce) + fiErr + miErr);

                FloatM1D vMeasM1D;
                FloatM1D vMeasM1DChange;
                FloatM2D utlVoidM2D(numPins);
                utlVoidM2D = UTL_VOID;
                FloatM2D vMeasM2D;
                FloatM2D vMeasM2DChange;
                UnsignedM1D unsignedResults;

                FloatM1D vTolM1D(numPins);
                FloatM2D vTolM2D(numPins, sample);
                FloatM2D vTolM2DChange(numPins, sampleChange);
                FloatM2D vExpectM2D(numPins, sample);
                FloatM2D vExpectM2DChange(numPins, sampleChange);

                VI.InitializeMeasure(fimvPins);

                if (isDebug) {
                    // To work around hardware/firmware issue that the expected voltage (current * resistor) across
                    // resistor must be written to the PE_FV_REF register before measure current (using common mode
                    // calibration) so that the current can be measured accurately.
                    VI.ForceV(fimvPins, vValue);
                }

                VI.Force(fimvPins, VI_FORCE_I, iForce, DEF_FI_RANGE, vClampMax, vClampMin);

                Breakpoint("FIMV: after force current");

                if (isDebug) {
                    FloatM1D iForceReadM1D(numPins);
                    FloatM1D vClampLoReadM1D(numPins);
                    FloatM1D vClampHiReadM1D(numPins);
                    readPmuIForce(fimvPins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
                    CHECK_CLOSE(iForce, iForceReadM1D, PE_FI_REF_VAL_LSB);

                    CHECK_CLOSE(vClampMin, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
                    CHECK_CLOSE(vClampMax, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);
                }

                if (isDebug) {
                    // put a measure current in debug mode since we have hardware/firmware issue with
                    // MI accuracy when the voltage across big registor (ex. 300K Ohms) is bigger than 3.0V
                    Breakpoint("FIMV: before StartMeasureI");
                    VI.StartMeasure(
                        fimvPins,
                        VI_MEASURE_I,
                        VI_MEASURE_AVERAGE,
                        miRange,
                        sample,
                        measDelay);
                    CHECK_EQUAL(false, VI.Wait(fimvPins));
                    Breakpoint("FIMV: after StartMeasureI");
                    VI.ReadMeasureAverage(fimvPins, iMeasM1D, utlVoidM1D);
                }

                if (!isSim()) {
                    // Formulas:
                    // FIMV in R,     Target_V =MI*R_meas,   Error terms = MI_err*R_meas  + MV_err
                    // MaxLim=Target_V + (Target_V*Pct_err) + ( MI_err*R_meas) + MV_err
                    // MinLim=Target_V - (Target_V*Pct_err) - ( MI_err*R_meas) - MV_err
                    // vTolerance = (abs(Target_V)*Pct_err) + ( MI_err*R_meas) + MV_err

                    vExpectM1D = (iExpectM1D * resistorM1D);

                    for ( SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr ) {
                        SITE const site(*sItr);
                        for (int i(0); i < numPins; ++i) {
                            vTolM1D[site][i] = getPctErr(vExpectM1D[site][i]) + fiErr*resistorM1D[site][i] + mvErr;
                            const double vExp(vExpectM1D[site][i]);
                            const double vTol(vTolM1D[site][i]);
                            for (int j(0); j < sample; ++j) {
                                vExpectM2D[site][i][j] = vExp;
                                vTolM2D[site][i][j] = vTol;
                            }
                            for (int k(0); k < sampleChange; ++k) {
                                vExpectM2DChange[site][i][k] = vExp;
                                vTolM2DChange[site][i][k] = vTol;
                            }
                        }
                    }
                }
                if (isDebug)
                {
                    std::cout << "FIMV:"
                        << ", cpm="      << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                        << ", iForce="   << iForce   << "A"
                        << ", vValue="   << vValue   << "V"
                        << ", miRange="  << miRange  << "A"
                        << ", mvRange="  << mvRangeExpect << "V"
                        << ", sample="   << sample
                        << ", avgCount=" << avgCount
                        << ", measDelay="<< measDelay<< "sec"
                        << std::endl;
                    for (int i = 0; i < numPins; ++i) {
                        std::cout << "pin=" << fimvPins[i];
                        for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                            SITE const site(*sItr);
                            std::cout << ", site=" << site
                                << ", iMeas=" << iMeasM1D[site][i]    << "A"
                                << ", Res="   << resistorM1D[site][i] << " Ohms"
                                << ", vExp="  << vExpectM1D[site][i]  << "V";
                        }
                        std::cout << std::endl;
                    }
                    // put in debug mode since we have hardware/firmware issue with MI accuracy when the voltage
                    // across big registor (ex. 300K Ohms) is bigger than 3.0V
                    VERBOSE_CHECK(checkClose(fimvPins, iExpectM1D, iMeasM1D, iTolerance));
                }

                for (int methodIdx = 0; methodIdx < methodSize; ++ methodIdx) {
                    MEASURE_METHOD const measMethod(measMethods[methodIdx]);
                    VI.SetMeasureMethod(measMethod);

                    for (int modeIdx(0); modeIdx < modeSize; ++modeIdx) {
                        VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                        int const countExpect(measMode == VI_MEASURE_AVERAGE ? 1 : sample);

                        VI.SetSamplesAverageCount(fimvPins, avgCount);
                        // start measure
                        Breakpoint("FIMV: before StartMeasureV");
                        VI.StartMeasure(
                            fimvPins,
                            VI_MEASURE_V,
                            measMode,
                            mvRange,
                            sample,
                            measDelay);
                        Breakpoint("FIMV: after StartMeasureV");
                        CHECK_EQUAL(false, VI.Wait(fimvPins));

                        CHECK_EQUAL(mvRangeExpect, VI.GetMeasureVRange(fimvPins));
                        FloatM1D mvRangeReadM1D(numPins);
                        readPmuVrange(fimvPins, mvRangeReadM1D);
                        CHECK_CLOSE(mvRangeExpect, mvRangeReadM1D, 1e-10);

                        // read measure
                        VI.ReadMeasureCount(fimvPins, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL(countExpect, unsignedResults);
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.ReadMeasureAverage(fimvPins, vMeasM1D, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(fimvPins, vExpectM1D, vMeasM1D, vTolM1D));
                        } else {
                            VI.ReadMeasureSamples(fimvPins, vMeasM2D, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(fimvPins, vExpectM2D, vMeasM2D, vTolM2D));
                        }

                        // start atomic measure
                        VI.StartMeasure(fimvPins, VI_MEASURE_V, measMode);
                        CHECK_EQUAL(false, VI.Wait(fimvPins));
                        // read measure
                        VI.ReadMeasureCount(fimvPins, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL(countExpect, unsignedResults );
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.ReadMeasureAverage(fimvPins, vMeasM1D, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(fimvPins, vExpectM1D, vMeasM1D, vTolM1D));
                        } else {
                            VI.ReadMeasureSamples(fimvPins, vMeasM2D, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(fimvPins, vExpectM2D, vMeasM2D, vTolM2D));
                        }

                        // change measure range
                        VI.SetMeasureVRange(fimvPins, mvRangeChange);

                        VI.SetMeasureSamples(fimvPins, sampleChange);
                        CHECK_EQUAL(sampleChange, VI.GetMeasureSamples(fimvPins));

                        // start and read measure
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.MeasureVAverage(fimvPins, vMeasM1DChange, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(fimvPins, vExpectM1D, vMeasM1DChange, vTolM1D));
                        } else {
                            VI.MeasureVSamples(fimvPins, vMeasM2DChange, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(fimvPins, vExpectM2DChange, vMeasM2DChange, vTolM2DChange));
                        }
                    }
                }
            }
        }
        VI.ForceI(pins, 0.0);
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// Test the Measure Rountines: force current and measure current with CPU trigger
void DoFIMI(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("FIMI")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping FIMI: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping FIMI: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaFIMI"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping FIMI" << endl;
        return;
    }

    enum { forceSize =  8 };
    const double iForces       [cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        // TODO: put back this line and remove the next line when FW supports power consumption
        //{  4e-3,   -4e-3,   500e-6, -500e-6,  400e-6,-400e-6, 200e-6, -200e-6 },    // 300
        {  2e-3,   -2e-3,   500e-6, -500e-6,  400e-6,-400e-6, 200e-6, -200e-6 },    // 300
        { -2e-3,    2e-3,  -200e-6,  200e-6, -40e-6,  40e-6, -20e-6,   20e-6  },    // 3K
        {  367e-6, -367e-6, 200e-6, -200e-6,  20e-6, -20e-6,  10e-6,  -10e-6  },    // 30K
        { -37e-6,   37e-6, -32e-6,   32e-6,  -22e-6,  22e-6, -12e-6,   12e-6  }},   // 300K
        { // 25V
        // TODO: put back these two lines and remove the next two lines when FW supports power consumption
        //{  4e-3,   -2.0e-3, 500e-6, -500e-6,  400e-6,-400e-6, 200e-6, -200e-6 },    // 300
        //{  3e-3,    2e-3,  -200e-6,  200e-6, -40e-6,  40e-6, -20e-6,   20e-6  },    // 3K
        {  2e-3,   -2.0e-3, 500e-6, -500e-6,  400e-6,-400e-6, 200e-6, -200e-6 },    // 300
        {  2e-3,    2e-3,  -200e-6,  200e-6, -40e-6,  40e-6, -20e-6,   20e-6  },    // 3K
        {  800e-6,  407e-6, 50e-6,  -50e-6,   20e-6, -20e-6,  12e-6,  -12e-6  },    // 30K
        {  80e-6,   42e-6,  40e-6,   35e-6,   30e-6,  25e-6,  20e-6,   10e-6  }}};  // 300K
    const double vValues       [cpmSize][sqaResSize][forceSize] = { // this calculated voltages value will be used in FV to work around the hardware/firmware MI issue (using common mode cal)
        { // 12p5V
        // TODO: put back this line and remove the next line when FW supports power consumption
        //{  1.2,    -1.2,    0.15,   -0.15,    0.12,  -0.12,   0.06,   -0.06   },    // 300
        {  0.6,    -0.6,    0.15,   -0.15,    0.12,  -0.12,   0.06,   -0.06   },    // 300
        { -6.0,     6.0,   -0.6,     0.6,    -0.12,   0.12,  -0.06,    0.06   },    // 3K
        {  11.0,   -11.0,   6.0,    -6.0,     0.6,   -0.6,    0.3,    -0.3    },    // 30K
        { -11.0,    11.0,  -9.6,     9.6,    -6.6,    6.6,   -3.6,     3.6    }},   // 300K
        { // 25V
        // TODO: put back these two lines and remove the next two lines when FW supports power consumption
        //{  1.2,    -0.60,   0.15,   -0.15,    0.12,  -0.12,   0.06,   -0.06   },    // 300
        //{  9.0,     6.0,   -0.6,     0.6,    -0.12,   0.12,  -0.06,    0.06   },    // 3K
        {  0.6,    -0.60,   0.15,   -0.15,    0.12,  -0.12,   0.06,   -0.06   },    // 300
        {  6.0,     6.0,   -0.6,     0.6,    -0.12,   0.12,  -0.06,    0.06   },    // 3K
        {  24.0,    12.2,   1.5,    -1.5,     0.6,   -0.6,    0.36,   -0.36   },    // 30K
        {  24.0,    12.5,   12.0,    10.5,    9.0,    7.5,    6.0,     3.0    }}};  // 300K
    const double miRanges       [cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        {  3.9e-3, -3.9e-3, 3.7e-3, -3.7e-3,  3.5e-3,-3.5e-3, 390e-6, -390e-6 },   // 300
        {  3.9e-3, -3.9e-3, 3.7e-3, -3.7e-3,  3.5e-3,-3.5e-3, 390e-6, -390e-6 },   // 300
        {  390e-6, -390e-6, 370e-6, -370e-6,  350e-6,-350e-6, 330e-6, -330e-6 },   // 30K
        {  39e-6,  -39e-6,  37e-6,  -37e-6,   35e-6, -35e-6,  33e-6,  -33e-6  }},  // 300K
        { // 25V
        {  4e-3,    4e-3,   400e-6,  400e-6,  400e-6, 400e-6, 40e-6,   40e-6  },   // 300
        {  4e-3,    4e-3,   400e-6,  400e-6,  400e-6, 400e-6, 40e-6,   40e-6  },   // 3K
        {  4e-3,    4e-3,   400e-6,  400e-6,  40e-6,  40e-6,  40e-6,   40e-6  },   // 30K
        {  400e-6,  400e-6, 400e-6,  40e-6,   40e-6,  40e-6,  40e-6,   40e-6   }}}; // 300K
    const double miRangesChange [cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        { -3.8e-3,  3.8e-3,-3.6e-3,  3.6e-3, -3.4e-3, 3.4e-3,-380e-6,  380e-6 },   // 300
        { -3.8e-3,  3.8e-3,-3.6e-3,  3.6e-3, -3.4e-3, 3.4e-3,-380e-6,  380e-6 },   // 300
        { -380e-6,  380e-6,-360e-6,  360e-6, -340e-6, 340e-6,-320e-6,  320e-6 },   // 30K
        { -38e-6,   38e-6, -36e-6,   36e-6,  -34e-6,  34e-6, -32e-6,   32e-6  }},  // 300K
        { // 25V
        {  4e-3,    4e-3,   400e-6,  400e-6,  61e-6,  61e-6,  20e-6,   20e-6  },   // 300
        {  4e-3,    4e-3,   400e-6,  400e-6,  51e-6,  51e-6,  20e-6,   20e-6  },   // 3K
        {  4e-3,    4e-3,   400e-6,  400e-6,  41e-6,  41e-6,  15e-6,   15e-6  },   // 30K
        {  400e-6,  400e-6, 400e-6,  41e-6,   41e-6,  40e-6,  14e-6,   14e-6  }}}; // 300K
    const double miRangesExpect [cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        {  4e-3,    4e-3,   4e-3,    4e-3,    4e-3,   4e-3,   4e-3,    4e-3   },   // 300
        {  4e-3,    4e-3,   4e-3,    4e-3,    4e-3,   4e-3,   4e-3,    4e-3   },   // 3K
        {  4e-3,    4e-3,   4e-3,    4e-3,    4e-3,   4e-3,   4e-3,    4e-3   },   // 30K
        {  4e-3,    4e-3,   4e-3,    4e-3,    4e-3,   4e-3,   4e-3,    4e-3   }},  // 300K
        { // 25V
        {  4e-3,    4e-3,   4e-3,    4e-3,    4e-3,   4e-3,   4e-3,    4e-3   },   // 300
        {  4e-3,    4e-3,   4e-3,    4e-3,    4e-3,   4e-3,   4e-3,    4e-3   },   // 3K
        {  4e-3,    4e-3,   4e-3,    4e-3,    4e-3,   4e-3,   4e-3,    4e-3   },   // 30K
        {  4e-3,    4e-3,   4e-3,    4e-3,    4e-3,   4e-3,   4e-3,    4e-3   }}}; // 300K
    const int    samples                [forceSize] =
        {  4,       256,    1,       128,     129,    10,     32,      64     };
    const int    samplesChange          [forceSize] =
        {  8,       128,    512,     64,      127,    20,     16,      512    };
    const int    avgCounts              [forceSize] =
        {  16,      128,    64,      32,      20,     13,     2,       3      };
    const double measDelays             [forceSize] =
        {  6e-6,    9e-6,   50e-6,   100e-6,  7e-6,   8e-6,   5e-6,    16e-6  };

    const double fvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double mvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double vClampsMax [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin [cpmSize] = { -12.5, -2.0  };

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double mvDefRange(mvDefRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // Initialize Measure Ranges, Clamp, Force, and Disconnect
        VI.SetMeasureIRange(pins, DEF_MI_RANGE);

        VI.SetMeasureVRange(pins, mvDefRange);
        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Force(pins, VI_FORCE_I, 0.0, DEF_FI_RANGE, vClampMax, vClampMin);
        VI.Disconnect(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            const int numPins(pins.GetNumPins());
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pins, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        }

        for (int resIdx = 0; resIdx < sqaResSize; ++resIdx) {
            const PinML fimiPins(sqaResPgs[resIdx]);
            const int numPins(fimiPins.GetNumPins());

            for (int forceIdx = 0; forceIdx < forceSize; ++forceIdx) {
                const double iForce(iForces[cpmIdx][resIdx][forceIdx]);
                const double vValue(vValues[cpmIdx][resIdx][forceIdx]);
                const double miRange(miRanges[cpmIdx][resIdx][forceIdx]);
                const double miRangeChange(miRangesChange[cpmIdx][resIdx][forceIdx]);
                const double miRangeExpect(miRangesExpect[cpmIdx][resIdx][forceIdx]);
                const int sample(samples[forceIdx]);
                const int sampleChange(samplesChange[forceIdx]);
                const int avgCount(avgCounts[forceIdx]);
                const double measDelay(measDelays[forceIdx]); // in sec
                const double iExpect(isSim() ? 0.0 : iForce);
                const double miErr(getMiErr(miRangeExpect));
                const double tolerance(getPctErr(iForce, percent) + fiErr + miErr);
                const FloatM1D iExpectM1D(numPins, iExpect);

                if (isDebug) {
                    std::cout << "FIMI: pins=" << sqaResPgs[resIdx]
                        << ", cpm="            << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                        << ", iForce="        << iForce        << "A"
                        << ", miRange="       << miRange       << "A"
                        << ", iExpect="       << iForce        << "A"
                        << ", miRangeExpect=" << miRangeExpect << "A"
                        << ", sample="        << sample
                        << ", avgCount="      << avgCount
                        << ", measDelay="     << measDelay     << "s"
                        << std::endl;
                }
                VI.InitializeMeasure(fimiPins);

                // To work around hardware/firmware issue that the expected voltage (current * resistor) across
                // resistor must be written to the PE_FV_REF register before measure current (using common mode
                // calibration) so that the current can be measured accurately.
                VI.ForceV(fimiPins, vValue);

                // Clamp/Force setup
                VI.Force(fimiPins, VI_FORCE_I, iForce, DEF_FI_RANGE, vClampMax, vClampMin);
                Breakpoint("FIMI: after force current");

                if (isDebug) {
                    FloatM1D iForceReadM1D(numPins);
                    FloatM1D vClampLoReadM1D(numPins);
                    FloatM1D vClampHiReadM1D(numPins);
                    readPmuIForce(fimiPins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
                    CHECK_CLOSE(iForce, iForceReadM1D, PE_FI_REF_VAL_LSB);

                    CHECK_CLOSE(vClampMin, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
                    CHECK_CLOSE(vClampMax, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);
                }

                for (int methodIdx = 0; methodIdx < methodSize; ++methodIdx) {
                    MEASURE_METHOD const measMethod(measMethods[methodIdx]);
                    VI.SetMeasureMethod(measMethod);

                    for (int modeIdx(0); modeIdx < modeSize; ++modeIdx) {
                        VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                        int const countExpect(measMode == VI_MEASURE_AVERAGE ? 1 : sample);

                        FloatM1D utlVoidM1D(numPins);
                        utlVoidM1D = UTL_VOID;
                        FloatM1D resultM1D;
                        FloatM1D resultM1DChange;
                        FloatM2D utlVoidM2D(numPins);
                        utlVoidM2D = UTL_VOID;
                        FloatM2D resultM2D;
                        FloatM2D resultM2DChange;
                        FloatM2D iExpectM2D(numPins, sample, iExpect);
                        FloatM2D iExpectM2DChange(numPins, sampleChange, iExpect);
                        UnsignedM1D unsignedResults;

                        VI.SetSamplesAverageCount(fimiPins, avgCount);
                        // start measure
                        VI.StartMeasure(
                            fimiPins,
                            VI_MEASURE_I,
                            measMode,
                            miRange,
                            sample,
                            measDelay);
                        Breakpoint("FIMI: after start measure");
                        CHECK_EQUAL(false, VI.Wait(fimiPins));

                        if (isDebug) {
                            FloatM1D miRangeReadM1D(numPins);
                            readPmuIrange(fimiPins, miRangeReadM1D);
                            CHECK_CLOSE(miRangeExpect, miRangeReadM1D, 1e-10);
                        }

                        // read measure
                        VI.ReadMeasureCount(fimiPins, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL(countExpect, unsignedResults);
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.ReadMeasureAverage(fimiPins, resultM1D, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(fimiPins, iExpectM1D, resultM1D, tolerance));
                        } else {
                            VI.ReadMeasureSamples(fimiPins, resultM2D, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(fimiPins, iExpectM2D, resultM2D, tolerance));
                        }

                        // start atomic measure
                        VI.StartMeasure(fimiPins, VI_MEASURE_I, measMode);
                        CHECK_EQUAL(false, VI.Wait(fimiPins));
                        // read measure
                        VI.ReadMeasureCount(fimiPins, unsignedResults, utlVoidM1D);
                        CHECK_EQUAL(countExpect, unsignedResults );
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.ReadMeasureAverage(fimiPins, resultM1D, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(fimiPins, iExpectM1D, resultM1D, tolerance));
                        } else {
                            VI.ReadMeasureSamples(fimiPins, resultM2D, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(fimiPins, iExpectM2D, resultM2D, tolerance));
                        }

                        // change measure range
                        VI.SetMeasureIRange(fimiPins, miRangeChange);

                        VI.SetMeasureSamples(fimiPins, sampleChange);

                        // start and read measure
                        if (measMode == VI_MEASURE_AVERAGE) {
                            VI.MeasureIAverage(fimiPins, resultM1DChange, utlVoidM1D);
                            VERBOSE_CHECK(checkClose(fimiPins, iExpectM1D, resultM1DChange, tolerance));
                        } else {
                            VI.MeasureISamples(fimiPins, resultM2DChange, utlVoidM2D);
                            VERBOSE_CHECK(checkClose(fimiPins, iExpectM2DChange, resultM2DChange, tolerance));
                        }
                    }
                }
            }
        }
        VI.ForceI(pins, 0.0);
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// Test the IClamps: force voltage and measure current to test current clamps
void DoIClamps(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("IClamps")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping IClamps: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping IClamps: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaIClamps"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping IClamps" << endl;
        return;
    }

    enum { forceSize = 8 };
    const double vForces[cpmSize][sqaResSize][forceSize]  = {
        {
        { 1.2,     1.2,     1.2,     1.2,    -1.2,    -1.2,    -1.2,    -1.2      }, // 300
        { 12.0,    12.0,    12.0,    12.0,   -12.0,   -12.0,   -12.0,   -12.0     }, // 3K
        { 12.5,    12.5,    12.5,    12.5,   -12.5,   -12.5,   -12.5,   -12.5     }, // 30K
        { 12.5,    12.5,    12.5,    12.5,   -12.5,   -12.5,   -12.5,   -12.5     }},// 30K
        {
        { 1.2,     1.2,     1.2,     1.2,    -1.0,    -1.0,    -1.0,    -1.0      }, // 300
        { 12.0,    12.0,    12.0,    12.0,    12.0,    12.0,   -2.0,    -2.0      }, // 3K
        { 25.0,    25.0,    25.0,    25.0,    25.0,    25.0,   -2.0,    -2.0      }, // 30K
        { 25.0,    25.0,    25.0,    25.0,    25.0,    25.0,    25.0,    25.0     }} // 300K
        };
    const double mvRanges[cpmSize][sqaResSize][forceSize] = {
        { // 12p5V
        { 12.5,    12.5,    12.5,    12.5,    12.5,    12.5,    12.5,    12.5     }, // 300
        { 12.5,    12.5,    12.5,    12.5,    12.5,    12.5,    12.5,    12.5     }, // 3K
        { 12.5,    12.5,    12.5,    12.5,    12.5,    12.5,    12.5,    12.5     }, // 30K
        { 12.5,    12.5,    12.5,    12.5,    12.5,    12.5,    12.5,    12.5     }},// 300K
        { // 25V
        { 25.0,    25.0,    25.0,    25.0,   -2.0,    -2.0,    -2.0,    -2.0      }, // 300
        { 25.0,    25.0,    25.0,    25.0,    25.0,    25.0,   -2.0,    -2.0      }, // 3K
        { 25.0,    25.0,    25.0,    25.0,    25.0,    25.0,   -2.0,    -2.0      }, // 30K
        { 25.0,    25.0,    25.0,    25.0,    25.0,    25.0,    25.0,    25.0     }} // 300K
        };
    const double iValues[cpmSize][sqaResSize][forceSize] = { // current value without iclamps
        { // 12.5V
        { 4e-3,    4e-3,    4e-3,    4e-3,   -4e-3,   -4e-3,   -4e-3,   -4e-3     }, // 300
        { 4e-3,    4e-3,    4e-3,    4e-3,   -4e-3,   -4e-3,   -4e-3,   -4e-3     }, // 3K
        { 416e-6,  416e-6,  416e-6,  416e-6, -416e-6, -416e-6, -416e-6, -416e-6   }, // 30K
        { 41.6e-6, 41.6e-6, 41.6e-6, 41.6e-6,-41.6e-6,-41.6e-6,-41.6e-6,-41.6e-6  }},// 300K
        { // 25V
        { 4e-3,    4e-3,    4e-3,    4e-3,   -3.3e-3, -3.3e-3, -3.3e-3, -3.3e-3   }, // 300
        { 4e-3,    4e-3,    4e-3,    4e-3,    4e-3,    4e-3,   -666e-6, -666e-6   }, // 3K
        { 833e-6,  833e-6,  833e-6,  833e-6,  833e-6,  833e-6, -66e-6,  -66e-6    }, // 30K
        { 83e-6,   83e-6,   83e-6,   83e-6,   83e-6,   83e-6,   83e-6,   83e-6    }} // 300K
        };
     const double iClamps[cpmSize][sqaResSize][forceSize] = {
        { // 12.5V
        // TODO: put back these lines and remove the next two lines when FW supports power consumption
        //{ 3.5e-3,  1.5e-3,  600e-6,  300e-6,  3.5e-3,  1.5e-3,  600e-6,  300e-6   }, // 300
        //{ 3.6e-3,  1e-3,    400e-6,  200e-6,  2.8e-3,  1e-3,    400e-6,  200e-6   }, // 3K
        { 2.0e-3,  1.5e-3,  600e-6,  300e-6,  2.0e-3,  1.5e-3,  600e-6,  300e-6   }, // 300
        { 2.0e-3,  1e-3,    400e-6,  200e-6,  2.0e-3,  1e-3,    400e-6,  200e-6   }, // 3K
        { 300e-6,  100e-6,  60e-6,   50e-6,   300e-6,  100e-6,  60e-6,   50e-6    }, // 30K
        { 35e-6,   33e-6,   32e-6,   31e-6,   35e-6,   33e-6,   32e-6,   31e-6    }},// 300K
        { //25V
        // TODO: put back these lines and remove the next two lines when FW supports power consumption
        //{ 3.5e-3,  1.5e-3,  600e-6,  400e-6,  2.5e-3,  1.5e-3,  600e-6,  400e-6   }, // 300
        //{ 3.7e-3,  2.7e-3,  1.7e-3,  700e-6,  500e-6,  300e-6,  400e-6,  300e-6   }, // 3K
        { 2.0e-3,  1.5e-3,  600e-6,  400e-6,  2.0e-3,  1.5e-3,  600e-6,  400e-6   }, // 300
        { 2.0e-3,  1.9e-3,  1.7e-3,  700e-6,  500e-6,  300e-6,  400e-6,  300e-6   }, // 3K
        { 700e-6,  600e-6,  500e-6,  400e-6,  300e-6,  200e-6,  50e-6,   40e-6    }, // 30K
        { 70e-6,   65e-6,   55e-6,   45e-6,   35e-6,   25e-6,   20e-6,   15e-6    }} // 300K
        };
    const double miRanges[cpmSize][sqaResSize][forceSize] = {
        { // 12.5V
        { 4e-3,    4e-3,    4e-3,    400e-6,  4e-3,    4e-3,    4e-3,    400e-6   }, // 300
        { 4e-3,    4e-3,    400e-6,  400e-6,  4e-3,    4e-3,    400e-6,  400e-6   }, // 3K
        { 400e-6,  400e-6,  400e-6,  400e-6,  400e-6,  400e-6,  400e-6,  400e-6   }, // 30K
        { 40e-6,   40e-6,   40e-6,   40e-6,   40e-6,   40e-6,   40e-6,   40e-6    }},// 300K
        { // 25V
        { 4e-3,    4e-3,    4e-3,    400e-6,  4e-3,    4e-3,    4e-3,    400e-6   }, // 300
        { 4e-3,    4e-3,    4e-3,    4e-3,    4e-3,    400e-6,  400e-6,  400e-6   }, // 3K
        { 4e-3,    4e-3,    4e-3,    400e-6,  400e-6,  400e-6,  400e-6,  40e-6    }, // 30K
        { 400e-6,  400e-6,  400e-6,  400e-6,  40e-6,   40e-6,   40e-6,   40e-6    }} // 300K
        };
    const double fvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double vClampsMax [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin [cpmSize] = { -12.5, -2.0  };
    const int sample(256);
    const double measDelay(10e-6);

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // Initialize Clamp/Force
        VI.SetMeasureIRange(pins, MAX_MI_RANGE);
        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Force(pins, VI_FORCE_I, 0.0, DEF_FI_RANGE, vClampMax, vClampMin);
        VI.Disconnect(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            const int numPins(pins.GetNumPins());
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pins, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
       }

        for (int resIdx = 0; resIdx < sqaResSize; ++resIdx) {
            const PinML fvmiPins(sqaResPgs[resIdx]);
            const int numPins(fvmiPins.GetNumPins());

            FloatM1D utlVoidM1D(numPins);
            utlVoidM1D = UTL_VOID;

            double prevMiRange(DEF_MI_RANGE);
            for (int forceIdx = 0; forceIdx < forceSize; ++forceIdx) {
                double const vForce(vForces[cpmIdx][resIdx][forceIdx]);
                const double mvRange(mvRanges[cpmIdx][resIdx][forceIdx]);
                double const sign(vForce >= 0.0 ? 1.0 : -1.0);
                double const iValue(iValues[cpmIdx][resIdx][forceIdx]);
                double const iClamp(iClamps[cpmIdx][resIdx][forceIdx]);
                double const iExpect(sign * iClamp);
                double const miRange(miRanges[cpmIdx][resIdx][forceIdx]);
                FloatM1D const & resistorM1D(resistorM1Ds[cpmIdx][resIdx]);
                const double miErr(getMiErr(miRange));
                FloatM1D vMeasM1D(numPins, vForce);
                const double vTolerance(getPctErr(vForce, percent) + fvErr + mvErr);
                const double iTolerance(percent * iExpect);
                FloatM1D vExpectM1D(numPins, 0.0);
                FloatM1D vTolM1D(numPins, vTolerance);
                FloatM1D iTolM1D(numPins, iTolerance);
                UnsignedM1D unsignedResults;
                FloatM1D iMeasM1D;
                FloatM1D iExpectM1D(numPins, isSim() ? 0.0 : iExpect);

                if (!isSim()) {
                    for ( SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr ) {
                        SITE const site(*sItr);
                        for (int i(0); i < numPins; ++i) {
                            vExpectM1D[site][i] = sign * iClamp * resistorM1D[site][i];
                            vTolM1D[site][i] = getPctErr(vExpectM1D[site][i], percent) + fvErr + mvErr + fiErr*resistorM1D[site][i];
                            iTolM1D[site][i] = getPctErr(iExpectM1D[site][i], percent) + fvErr/resistorM1D[site][i] + miErr + fiErr;
                        }
                    }
                }
                if (isDebug)
                {
                    std::cout << "IClamps:"
                        << ", cpm="      << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                        << ", vForce="   << vForce   << "V"
                        << ", iValue="   << iValue   << "A"
                        << ", miRange="  << miRange  << "A"
                        << ", iClamp="   << iClamp   << "A"
                        << ", iExpect="  << iExpect  << "A"
                        << ", sample="   << sample
                        << ", measDelay="<< measDelay<< "sec"
                        << std::endl;
                    for (int i = 0; i < numPins; ++i) {
                        std::cout << "pin=" << fvmiPins[i];
                        for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                            SITE const site(*sItr);
                            std::cout << ", site=" << site
                                << ", Res="  << resistorM1D[site][i] << " Ohms"
                                << ", iTol=" << iTolM1D[site][i]     << "A";
                        }
                        std::cout << std::endl;
                    }
                }
                // Clamp/Force setup
                VI.Force(
                    fvmiPins,
                    VI_FORCE_V,
                    vForce,
                    fvDefRange,
                    iClamp,
                    -iClamp);
                Breakpoint("IClamps: after force voltage");

                if (isDebug) {
                    FloatM1D fvReadM1D(numPins);
                    FloatM1D iClampReadM1D(numPins);
                    readPmuVForce(fvmiPins, fvReadM1D, iClampReadM1D);
                    CHECK_CLOSE(vForce, fvReadM1D, PE_FV_REF_VAL_LSB);
                    CHECK_CLOSE(iClamp, iClampReadM1D, PE_ICLAMP_REF_VAL_LSB);
                }
                // if previous MI range is smaller than the new MI range, set the new MI range
                // to open up current before measure voltage
                if (fabs(miRange) > prevMiRange) {
                    VI.SetMeasureIRange(fvmiPins, miRange);
                }
                // start a voltage measure
                VI.StartMeasure(
                    fvmiPins,
                    VI_MEASURE_V,
                    VI_MEASURE_AVERAGE,
                    mvRange,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(fvmiPins));
                Breakpoint("IClamps: after start measure voltage");
                VI.ReadMeasureAverage(fvmiPins, vMeasM1D, utlVoidM1D);
                VERBOSE_CHECK(checkClose(fvmiPins, vExpectM1D, vMeasM1D, vTolM1D));

                for (int methodIdx = 0; methodIdx < methodSize; ++ methodIdx) {
                    MEASURE_METHOD const measMethod(measMethods[methodIdx]);
                    VI.SetMeasureMethod(measMethod);

                    // start measure
                    VI.StartMeasure(
                        fvmiPins,
                        VI_MEASURE_I,
                        VI_MEASURE_AVERAGE,
                        miRange,
                        sample,
                        measDelay);
                    CHECK_EQUAL(false, VI.Wait(fvmiPins));
                    Breakpoint("IClamps: after start measure current");

                    if (isDebug) {
                        FloatM1D miRangeReadM1D(numPins);
                        readPmuIrange(fvmiPins, miRangeReadM1D);
                        CHECK_CLOSE(miRange, miRangeReadM1D, 1e-10);
                    }

                    // read measure
                    VI.ReadMeasureCount(fvmiPins, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(1, unsignedResults);
                    VI.ReadMeasureAverage(fvmiPins, iMeasM1D, utlVoidM1D);
                    VERBOSE_CHECK(checkClose(fvmiPins, iExpectM1D, iMeasM1D, iTolM1D));
                }
                prevMiRange = miRange;
            }
            VI.ForceV(fvmiPins, 0.0);
        }
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// Test the VClamps: force current and measure voltage to test voltage clamps
void DoVClamps(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("VClamps")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping VClamps: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping VClamps: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaVClamps"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping VClamps" << endl;
        return;
    }

    enum { forceSize = 8 };
    const double iForces[cpmSize][sqaResSize][forceSize] = {
        {
        // TODO: put back these lines and remove the next two lines when FW supports power consumption
        //{ 4e-3,   4e-3,   4e-3,   4e-3,   -4e-3,   -4e-3,   -4e-3,   -4e-3   }, // 300
        //{ 4e-3,   4e-3,   4e-3,   4e-3,   -4e-3,   -4e-3,   -4e-3,   -4e-3   }, // 3K
        { 2e-3,   2e-3,   2e-3,   2e-3,   -2e-3,   -2e-3,   -2e-3,   -2e-3   }, // 300
        { 2e-3,   2e-3,   2e-3,   2e-3,   -2e-3,   -2e-3,   -2e-3,   -2e-3   }, // 3K
        { 400e-6, 400e-6, 400e-6, 400e-6, -400e-6, -400e-6, -400e-6, -400e-6 }, // 30K
        { 40e-6,  40e-6,  40e-6,  40e-6,  -40e-6,  -40e-6,  -40e-6,  -40e-6  }},// 300K
        {
        // TODO: put back these lines and remove the next two lines when FW supports power consumption
        //{ 4e-3,   4e-3,   4e-3,   4e-3,   -4e-3,   -4e-3,   -4e-3,   -4e-3   }, // 300
        //{ 4e-3,   4e-3,   4e-3,   4e-3,   -666e-6, -666e-6, -666e-6, -666e-6 }, // 3K
        { 2e-3,   2e-3,   2e-3,   2e-3,   -2e-3,   -2e-3,   -2e-3,   -2e-3   }, // 300
        { 2e-3,   2e-3,   2e-3,   2e-3,   -666e-6, -666e-6, -666e-6, -666e-6 }, // 3K
        { 800e-6, 800e-6, 800e-6, 800e-6, -66e-6,  -66e-6,  -66e-6,  -66e-6  }, // 30K
        { 80e-6,  80e-6,  80e-6,  80e-6,  -10e-6,  -10e-6,  -10e-6,  -10e-6  }} // 300K
        };
    const double mvRanges[cpmSize][sqaResSize][forceSize] = {
        {
        { 12.5,   12.5,   12.5,   12.5,    12.5,    12.5,    12.5,    12.5   }, // 300
        { 12.5,   12.5,   12.5,   12.5,    12.5,    12.5,    12.5,    12.5   }, // 3K
        { 12.5,   12.5,   12.5,   12.5,    12.5,    12.5,    12.5,    12.5   }, // 30K
        { 12.5,   12.5,   12.5,   12.5,    12.5,    12.5,    12.5,    12.5   }},// 300K
        {
        { 25.0,   25.0,   25.0,   25.0,   -2.0,    -2.0,    -2.0,    -2.0    }, // 300
        { 25.0,   25.0,   25.0,   25.0,   -2.0,    -2.0,    -2.0,    -2.0    }, // 3K
        { 25.0,   25.0,   25.0,   25.0,   -2.0,    -2.0,    -2.0,    -2.0    }, // 30K
        { 25.0,   25.0,   25.0,   25.0,   -2.0,    -2.0,    -2.0,    -2.0    }} // 300K
        };
    const double vClampsHi[cpmSize][sqaResSize][forceSize] = {
        {
        // TODO: put back these lines and remove the next two lines when FW supports power consumption
        //{ 1.1,    0.7,    0.4,    0.2,     12.5,    12.5,    12.5,    12.5   }, // 300
        //{ 10.0,   6.0,    2.0,    1.0,     12.5,    12.5,    12.5,    12.5   }, // 3K
        { 0.5,    0.45,   0.4,    0.2,     12.5,    12.5,    12.5,    12.5   }, // 300
        { 5.0,    4.0,    2.0,    1.0,     12.5,    12.5,    12.5,    12.5   }, // 3K
        { 9.0,    5.0,    1.0,    0.5,     12.5,    12.5,    12.5,    12.5   }, // 30K
        { 10.5,   6.5,    1.2,    1.0,     12.5,    12.5,    12.5,    12.5   }},// 300K
        {
        // TODO: put back these lines and remove the next two lines when FW supports power consumption
        //{ 1.1,    0.7,    0.5,    0.3,     25.0,    25.0,    25.0,    25.0   }, // 300
        //{ 11.0,   9.0,    7.0,    6.0,     25.0,    25.0,    25.0,    25.0   }, // 3K
        { 0.5,    0.45,   0.4,    0.3,     25.0,    25.0,    25.0,    25.0   }, // 300
        { 5.0,    4.0,    3.0,    2.0,     25.0,    25.0,    25.0,    25.0   }, // 3K
        { 22.0,   18.0,   14.0,   12.0,    25.0,    25.0,    25.0,    25.0   }, // 30K
        { 23.0,   19.0,   15.0,   13.0,    25.0,    25.0,    25.0,    25.0   }} // 300K
        };
    const double vClampsLo[cpmSize][sqaResSize][forceSize] = {
        {
        // TODO: put back these lines and remove the next two lines when FW supports power consumption
        //{-12.5,  -12.5,  -12.5,  -12.5,   -0.8,    -0.7,    -0.4,    -0.2    }, // 300
        //{-12.5,  -12.5,  -12.5,  -12.5,   -10.0,   -6.0,    -2.0,    -1.0    }, // 3K
        {-12.5,  -12.5,  -12.5,  -12.5,   -0.5,    -0.4,    -0.3,    -0.2    }, // 300
        {-12.5,  -12.5,  -12.5,  -12.5,   -5.0,    -4.0,    -2.0,    -1.0    }, // 3K
        {-12.5,  -12.5,  -12.5,  -12.5,   -9.0,    -5.0,    -1.0,    -0.5    }, // 30K
        {-12.5,  -12.5,  -12.5,  -12.5,   -10.5,   -6.5,    -1.2,    -1.0    }},// 300K
        {
        // TODO: put back this line and remove the next line when FW supports power consumption
        //{-2.0,   -2.0,   -2.0,   -2.0,    -0.8,    -0.7,    -0.4,    -0.2    }, // 300
        {-2.0,   -2.0,   -2.0,   -2.0,    -0.5,    -0.4,    -0.3,    -0.2    }, // 300
        {-2.0,   -2.0,   -2.0,   -2.0,    -1.5,    -1.3,    -1.1,    -0.9    }, // 3K
        {-2.0,   -2.0,   -2.0,   -2.0,    -1.6,    -1.4,    -1.2,    -1.0    }, // 30K
        {-2.0,   -2.0,   -2.0,   -2.0,    -1.7,    -1.4,    -1.1,    -0.8    }} // 300K
        };
    // FI >= 0, expect = vClampHi; otherwise, vClampLo
    //
    // How to calculate vExpect and iExpect values using the equations from the PD3xHutVclampCalculator.xlsx spreadsheet:
    // B = VclampH
    // C = VclampL
    // Vclamp = (FI >= 0 ? B : C)
    // D = Load res
    // E = Load term V (= 0 or not used, remove to simplify equations)
    // F = FI (pos or neg)
    // G = MI range
    // H = calc sense res
    // I (V in FI mode) = F * D
    // J (Clmp Mode V at FI) = F * (D + H)
    // K (V in Vclamp mode) = Vclamp * D / (D + H)
    // L (Effective mode) = J > Vclamp ? "VC" : "FI"
    // vExpect = M (Calc Vload) = (L == "VC" ? K : I)
    // iExpect = N (Calc I) = M / D
    // See the spreatsheet for the complete calculation of expected values
    const double vExpects[cpmSize][sqaResSize][forceSize] = { // ideal vExpect values based on ideal resistors
        {
        { 0.508,  0.323,  0.185,  0.0923, -0.369,  -0.323,  -0.185,  -0.0923 }, // 300
        { 8.96,   5.37,   1.79,   0.896,  -8.96,   -5.37,   -1.79,   -0.896  }, // 3K
        { 8.90,   4.94,   0.988,  0.494,  -8.90,   -4.94,   -0.988,  -0.494  }, // 30K
        { 10.5,   6.49,   1.20,   0.999,  -10.5,   -6.49,   -1.2,    -0.999  }},// 300K
        {
        { 0.508,  0.323,  0.231,  0.138,  -0.369,  -0.323,  -0.185,  -0.0923 }, // 300
        { 9.85,   8.06,   6.27,   5.37,   -1.34,   -1.16,   -0.985,  -0.806  }, // 3K
        { 21.7,   17.8,   13.8,   11.9,   -1.58,   -1.38,   -1.19,   -0.988  }, // 30K
        { 23.0,   19.0,   15.0,   13.0,   -1.70,   -1.40,   -1.10,   -0.799  }} // 300K
        };
    const double iExpects[cpmSize][sqaResSize][forceSize] = { // ideal iExpect values based on ideal resistors
        {
        { 1.7e-3, 1.1e-3, 615e-6, 308e-6, -1.2e-3, -1.1e-3, -615e-6, -308e-6 }, // 300
        { 3e-3,   1.8e-3, 597e-6, 299e-6, -3e-3,   -1.8e-3, -597e-6, -299e-6 }, // 3K
        { 297e-6, 165e-6, 32.9e-6,16.5e-6,-297e-6, -165e-6, -32.9e-6,-16.5e-6}, // 30K
        { 35e-6,  21.6e-6,4e-6,   3.3e-6, -35e-6,  -21.6e-6,-4e-6,   -3.3e-6 }},// 300K
        {
        { 1.7e-3, 1.1e-3, 769e-6, 462e-6, -1.2e-3, -1.1e-3, -615e-6, -308e-6 }, // 300
        { 3.3e-3, 2.7e-3, 2.1e-3, 1.8e-3, -448e-6, -388e-6, -328e-6, -269e-6 }, // 3K
        { 725e-6, 593e-6, 461e-6, 395e-6, -52.7e-6,-46.1e-6,-39.5e-6,-32.9e-6}, // 30K
        { 76.6e-6,63.3e-6,49.9e-6,43.3e-6,-5.7e-6, -4.7e-6, -3.7e-6, -2.7e-6 }} // 300K
        };

    const double fvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double vClampsMax [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin [cpmSize] = { -12.5, -2.0  };
    const double miRange(MAX_MI_RANGE);
    const int sample(256);
    const double measDelay(10e-6);
    double const mvErr(10e-3); // 10 mV error around 0V

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // Initialize Clamp/Force
        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Force(pins, VI_FORCE_I, 0.0, DEF_FI_RANGE, vClampMax, vClampMin);
        VI.Disconnect(pins);
        VI.InitializeMeasure(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            const int numPins(pins.GetNumPins());
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pins, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        }

        for (int resIdx = 0; resIdx < sqaResSize; ++resIdx) {
            const PinML fimvPins(sqaResPgs[resIdx]);
            const utl_IPinML fimvIPins(UTL_GetInternalPinML(fimvPins));
            const int numPins(fimvPins.GetNumPins());

            FloatM1D utlVoidM1D(numPins);
            utlVoidM1D = UTL_VOID;

            for (int forceIdx = 0; forceIdx < forceSize; ++forceIdx) {
                double const iForce(iForces[cpmIdx][resIdx][forceIdx]);
                double const mvRange(mvRanges[cpmIdx][resIdx][forceIdx]);
                double const vClampHi(vClampsHi[cpmIdx][resIdx][forceIdx]);
                double const vClampLo(vClampsLo[cpmIdx][resIdx][forceIdx]);

                // Calculate vExpect and iExpect values:
                double const vClamp(iForce >= 0.0 ? vClampHi : vClampLo); // Vclamp = (FI >= 0 ? B : C)
                FloatM1D const & resistorM1D(resistorM1Ds[cpmIdx][resIdx]); // D = Load res
                FloatM1D const vInFiModeM1D(iForce * resistorM1D); // I (V in FI mode) = F * D
                FloatM1D const clmpModeVatFIM1D(iForce * (resistorM1D + calcSenseRes)); // J (Clmp Mode V at FI) = F * (D + H)
                FloatM1D const vInVclampModeM1D(vClamp * (resistorM1D / (resistorM1D + calcSenseRes))); // K (V in Vclamp mode = Vclamp) * D / (D + H)
                StringM1D effectiveModeM1D(numPins, ""); // L (Effective mode) = J > Vclamp ? "VC" : "FI"
                FloatM1D vExpectM1D(numPins, 0.0); // vExpect = M (Calc Vload) = (L == "VC" ? K : I)
                FloatM1D iExpectM1D(numPins, 0.0); // iExpect = N (Calc I) = M / D
                FloatM1D vTolM1D(numPins, 0.0);
                FloatM1D iTolM1D(numPins, 0.0);
                double const miErr(getMiErr(miRange));
                for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                    SITE const site(*sItr);
                    for (int i = 0; i < numPins; ++i) {
                        bool const isVclamp(fabs(clmpModeVatFIM1D[site][i]) > fabs(vClamp));
                        // L (Effective mode) = J > Vclamp ? "VC" : "FI"
                        effectiveModeM1D[site][i] = isVclamp ? "VC" : "FI";
                        // vExpect = M (Calc Vload) = (L == "VC" ? K : I)
                        vExpectM1D[site][i] = isSim() ? 0.0 : (isVclamp ? vInVclampModeM1D[site][i] : vInFiModeM1D[site][i]);
                        // iExpect = N (Calc I) = M / D
                        iExpectM1D[site][i] = isSim() ? 0.0 : (vExpectM1D[site][i] / resistorM1D[site][i]);
                        vTolM1D[site][i] = getPctErr(vExpectM1D[site][i], percent) + mvErr + fvErr + fiErr*resistorM1D[site][i];
                        iTolM1D[site][i] = getPctErr(iExpectM1D[site][i], percent) + fiErr + miErr + fvErr/resistorM1D[site][i];
                    }
                }
                CHECK_EQUAL("VC", effectiveModeM1D); // expect the setup to generate vclamp; otherwise, issue error

                FloatM1D iMeasM1D(numPins, iForce);
                UnsignedM1D unsignedResults;
                FloatM1D vMeasM1D;

                // use for debugging
                if (isDebug) {
                    std::cout << "VClamps:"
                        << ", cpm="       << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                        << ", iForce="    << iForce    << "A"
                        << ", miRange="   << miRange   << "A"
                        << ", mvRange="   << mvRange   << "V"
                        << ", vClampHi="  << vClampHi  << "V"
                        << ", vClampLo="  << vClampLo  << "V"
                        << ", sample="    << sample
                        << ", measDelay=" << measDelay << "sec"
                        << std::endl;
                    for (int i = 0; i < numPins; ++i) {
                        std::cout << "pin=" << fimvPins[i];
                        for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                            SITE const site(*sItr);
                            std::cout << ", site=" << site
                                << ", EffMode=" << effectiveModeM1D[site][i]
                                << ", iExpect=" << iExpectM1D[site][i]  << "A"
                                << ", vExpect=" << vExpectM1D[site][i]  << "V"
                                << ", iTol="    << iTolM1D[site][i]     << "A"
                                << ", vTol="    << vTolM1D[site][i]     << "V"
                                << ", Res="     << resistorM1D[site][i] << " Ohms";
                        }
                        std::cout << std::endl;
                    }
                }

                // Clamp/Force setup
                VI.Force(fimvPins, VI_FORCE_I, iForce, DEF_FI_RANGE, vClampHi, vClampLo);
                Breakpoint("VClamps: after force current");

                if (isDebug) {
                    FloatM1D iForceReadM1D(numPins);
                    FloatM1D vClampLoReadM1D(numPins);
                    FloatM1D vClampHiReadM1D(numPins);
                    readPmuIForce(fimvPins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
                    CHECK_CLOSE(iForce, iForceReadM1D, PE_FI_REF_VAL_LSB);

                    CHECK_CLOSE(vClampLo, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
                    CHECK_CLOSE(vClampHi, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);
                }

                for (int methodIdx = 0; methodIdx < methodSize; ++ methodIdx) {
                    MEASURE_METHOD const measMethod(measMethods[methodIdx]);
                    VI.SetMeasureMethod(measMethod);

                    VI.StartMeasure(
                        fimvPins,
                        VI_MEASURE_V,
                        VI_MEASURE_AVERAGE,
                        mvRange,
                        sample,
                        measDelay);
                    CHECK_EQUAL(false, VI.Wait(fimvPins));
                    Breakpoint("VClamps: after StartMeasure voltage");

                    if (isDebug) {
                        FloatM1D mvRangeReadM1D(numPins);
                        readPmuVrange(fimvPins, mvRangeReadM1D);
                        CHECK_CLOSE(mvRange, mvRangeReadM1D, 1e-10);
                    }

                    // read measure
                    VI.ReadMeasureCount(fimvPins, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(1, unsignedResults );
                    VI.ReadMeasureAverage(fimvPins, vMeasM1D, utlVoidM1D);
                    VERBOSE_CHECK(checkClose(fimvPins, vExpectM1D, vMeasM1D, vTolM1D));
                }
            }
            VI.ForceI(fimvPins, 0.0);
            VI.Disconnect(fimvPins);
        }
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// Test the VClamps or force current mode: force current and measure voltage to test voltage clamps or FI (not in clamp condition)
void DoVClampsOrFI(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("VClampsOrFI")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping VClampsOrFI: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping VClampsOrFI: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaVClampsOrFI"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping VClampsOrFI" << endl;
        return;
    }

    enum { testPointSize = 11, clampSize = 2 };
    const int sqaResIdxs[clampSize][testPointSize] = {
        //"pg300","pg300","pg300","pg3K", "pg300","pg300","pg3K", "pg3K", "pg300","pg300","pg300"
        { 0,      0,      0,      1,      0,      0,      1,      1,      0,      0,      0       }, // pos vclamp
        //"pg300","pg300","pg3K", "pg3K", "pg300","pg300","pg3K", "pg3K", "pg300","pg300","pg300"
        { 0,      0,      1,      1,      0,      0,      1,      1,      0,      0,      0       }  // neg vclamp
        };
    // TODO: put back this iForces array when FW supports power consumption
#if 0
    const double iForces[cpmSize][clampSize][testPointSize] = {
        {
        { 4e-3,   1e-3,   4e-3,   1e-3,   400e-6, 100e-6, 400e-6, 100e-6, 4e-3,   4e-3,   4e-3    }, // pos vclamp
        {-4e-3,  -1e-3,  -3e-3,  -1e-3,  -400e-6,-100e-6,-400e-6,-200e-6,-4e-3,  -4e-3,  -4e-3    }},// neg vclamp
        {
        { 4e-3,   1e-3,   4e-3,   1e-3,   400e-6, 100e-6, 400e-6, 100e-6, 4e-3,   4e-3,   4e-3    }, // pos vclamp
        {-4e-3,  -1e-3,  -3e-3,  -1e-3,  -400e-6,-100e-6,-400e-6,-200e-6,-4e-3,  -4e-3,  -4e-3    }} // neg vclamp
        };
#endif
    // TODO remove this iForces array when FW supports power consumption
#if 1
    const double iForces[cpmSize][clampSize][testPointSize] = {
        {
        { 2e-3,   1e-3,   2e-3,   1e-3,   400e-6, 100e-6, 400e-6, 100e-6, 2e-3,   2e-3,   2e-3    }, // pos vclamp
        {-2e-3,  -1e-3,  -1.9e-3,-1e-3,  -400e-6,-100e-6,-400e-6,-200e-6,-2e-3,  -2e-3,  -2e-3    }},// neg vclamp
        {
        { 2e-3,   1e-3,   2e-3,   1e-3,   400e-6, 100e-6, 400e-6, 100e-6, 2e-3,   2e-3,   2e-3    }, // pos vclamp
        {-2e-3,  -1e-3,  -1.9e-3,-1e-3,  -400e-6,-100e-6,-400e-6,-200e-6,-2e-3,  -2e-3,  -2e-3    }} // neg vclamp
        };
#endif
    const double mvRanges[cpmSize][clampSize][testPointSize] = {
        {
        { 12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5    }, // pos vclamp
        { 12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5    }},// neg vclamp
        {
        { 25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0    }, // pos vclamp
        {-2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0     }} // neg vclamp
        };
    // TODO: put back this vClampsHi array when FW supports power consumption
#if 0
    const double vClampsHi[cpmSize][clampSize][testPointSize] = {
        {
        { 1.0,    1.0,    2.0,    5.0,    1.0,    1.0,    5.0,    5.0,    1.5,    2.0,    3.0     }, // pos vclamp
        { 12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5    }},// neg vclamp
        {
        { 1.0,    1.0,    2.0,    5.0,    1.0,    1.0,    5.0,    5.0,    1.5,    2.0,    3.0     }, // pos vclamp
        { 25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0    }} // neg vclamp
        };
#endif
    // TODO: remove this vClampsHi array when FW supports power consumption
#if 1
    const double vClampsHi[cpmSize][clampSize][testPointSize] = {
        {
        { 0.5,    1.0,    0.8,    5.0,    1.0,    1.0,    5.0,    5.0,    0.6,    0.7,    3.0     }, // pos vclamp
        { 12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5,   12.5    }},// neg vclamp
        {
        { 0.5,    1.0,    0.8,    5.0,    1.0,    1.0,    5.0,    5.0,    0.6,    0.8,    3.0     }, // pos vclamp
        { 25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0,   25.0    }} // neg vclamp
        };
#endif
    // TODO: put back this vClampsLo array when FW supports power consumption
#if 0
    const double vClampsLo[cpmSize][clampSize][testPointSize] = {
        {
        {-12.5,  -12.5,  -12.5,  -12.5,  -12.5,  -12.5,  -12.5,  -12.5,  -12.5,  -12.5,  -12.5    }, // pos vclamp
        {-1.0,   -1.0,   -5.0,   -5.0,   -1.0,   -1.0,   -5.0,   -5.0,   -1.5,   -2.0,   -3.0     }},// neg vclamp
        {
        {-2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0     }, // pos vclamp
        {-1.0,   -1.0,   -1.5,   -1.1,   -1.0,   -1.0,   -1.9,   -1.9,   -1.5,   -1.7,   -1.8     }} // neg vclamp
        };
#endif
    // TODO: remove this vClampsLo array when FW supports power consumption
#if 1
    const double vClampsLo[cpmSize][clampSize][testPointSize] = {
        {
        {-12.5,  -12.5,  -12.5,  -12.5,  -12.5,  -12.5,  -12.5,  -12.5,  -12.5,  -12.5,  -12.5    }, // pos vclamp
        {-0.5,   -1.0,   -3.0,   -5.0,   -1.0,   -1.0,   -5.0,   -5.0,   -0.3,   -0.6,   -3.0     }},// neg vclamp
        {
        {-2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0,   -2.0     }, // pos vclamp
        {-0.5,   -1.0,   -1.2,   -1.1,   -1.0,   -1.0,   -1.9,   -1.9,   -0.3,   -0.4,   -0.6     }} // neg vclamp
        };
#endif
    // FI >= 0, expect = vClampHi; otherwise, vClampLo
    //
    // How to calculate vExpect and iExpect values:
    // B = VclampH
    // C = VclampL
    // Vclamp = (FI >= 0 ? B : C)
    // D = Load res
    // E = Load term V (= 0 or not used, remove to simplify equations)
    // F = FI (pos or neg)
    // G = MI range
    // H = calc sense res
    // I (V in FI mode) = F * D
    // J (Clmp Mode V at FI) = F * (D + H)
    // K (V in Vclamp mode) = Vclamp * D / (D + H)
    // L (Effective mode) = J > Vclamp ? "VC" : "FI"
    // vExpect = M (Calc Vload) = (L == "VC" ? K : I)
    // iExpect = N (Calc I) = M / D
    // See the spreatsheet (PD3xHutVclampCalculator.xlsx) for the complete calculation of expected values
    // TODO: put back this vExpects array when FW supports power consumption
#if 0
    const double vExpects[cpmSize][clampSize][testPointSize] = { // ideal vExpect values based on ideal resistors
        {
        { 0.462,  0.3,    0.923,  3.0,    0.120,  0.03,   1.2,   0.3,     0.692,  0.923,  1.2     }, // pos vclamp
        {-0.462, -0.3,   -4.48,  -3.0,   -0.120, -0.03,  -1.2,  -0.6,    -0.692, -0.923, -1.2     }},// neg vclamp
        {
        { 0.462,  0.3,    0.923,  3.0,    0.120,  0.03,   1.2,   0.3,     0.692,  0.923,  1.2     }, // pos vclamp
        {-0.462, -0.3,   -1.343, -0.985, -0.120, -0.03,  -1.2,  -0.6,    -0.692, -0.785, -0.831   }} // neg vclamp
        };
#endif
    // TODO: remove this vExpects array when FW supports power consumption
#if 1
    const double vExpects[cpmSize][clampSize][testPointSize] = { // ideal vExpect values based on ideal resistors
        {
        { 0.231,  0.3,    0.369,  3.0,    0.120,  0.03,   1.2,   0.3,     0.277,  0.323,  0.6     }, // pos vclamp
        {-0.231, -0.3,   -2.687, -3.0,   -0.120, -0.03,  -1.2,  -0.6,    -0.138, -0.277, -0.6     }},// neg vclamp
        {
        { 0.231,  0.3,    0.369,  3.0,    0.120,  0.03,   1.2,   0.3,     0.277,  0.323,  0.6     }, // pos vclamp
        {-0.231, -0.3,   -1.075, -0.985, -0.120, -0.03,  -1.2,  -0.6,    -0.138, -0.185, -0.277   }} // neg vclamp
        };
#endif
    // TODO: put back this iExpects array when FW supports power consumption
#if 0
    const double iExpects[cpmSize][clampSize][testPointSize] = { // ideal iExpect values based on ideal resistors
        {
        { 1.5e-3, 1e-3,   3.1e-3, 1e-3,   400e-6, 100e-6, 400e-6, 100e-6, 2.3e-3, 3.1e-3, 4e-3    }, // pos vclamp
        {-1.5e-3,-1e-3,  -1.5e-3,-1e-3,  -400e-6,-100e-6,-400e-6,-200e-6,-2.3e-3,-3.1e-3,-4e-3    }},// neg vclamp
        {
        { 1.5e-3, 1e-3,   3.1e-3, 1e-3,   400e-6, 100e-6, 400e-6, 100e-6, 2.3e-3, 3.1e-3, 4e-3    }, // pos vclamp
        {-1.5e-3,-1e-3,  -448e-6,-328e-6,-400e-6,-100e-6,-400e-6,-200e-6,-2.3e-3,-2.6e-3,-2.8e-3  }} // neg vclamp
        };
#endif
    // TODO: remove thsi iExpects array when FW supports power consumption
#if 1
    const double iExpects[cpmSize][clampSize][testPointSize] = { // ideal iExpect values based on ideal resistors
        {
        { 769e-6, 1e-3,   1.2e-3, 1e-3,   400e-6, 100e-6, 400e-6, 100e-6, 923e-6, 1.1e-3, 2e-3    }, // pos vclamp
        {-769e-6,-1e-3,  -896e-6,-1e-3,  -400e-6,-100e-6,-400e-6,-200e-6,-462e-6,-923e-6,-2e-3    }},// neg vclamp
        {
        { 769e-6, 1e-3,   1.5e-3, 1e-3,   400e-6, 100e-6, 400e-6, 100e-6, 923e-6, 1.1e-3, 2e-3    }, // pos vclamp
        {-769e-6,-1e-3,  -358e-6,-328e-6,-400e-6,-100e-6,-400e-6,-200e-6,-462e-6,-615e-6,-923e-6  }} // neg vclamp
        };
#endif
    const std::string vClampOrFIs[cpmSize][clampSize][testPointSize] = {
        {
        { "VC",   "FI",   "VC",   "FI",   "FI",   "FI",   "FI",  "FI",    "VC",   "VC",   "FI"    }, // pos vclamp
        { "VC",   "FI",   "VC",   "FI",   "FI",   "FI",   "FI",  "FI",    "VC",   "VC",   "FI"    }},// neg vclamp
        {
        { "VC",   "FI",   "VC",   "FI",   "FI",   "FI",   "FI",  "FI",    "VC",   "VC",   "FI"    }, // pos vclamp
        { "VC",   "FI",   "VC",   "VC",   "FI",   "FI",   "FI",  "FI",    "VC",   "VC",   "VC"    }} // neg vclamp
        };

    const double fvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double vClampsMax [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin [cpmSize] = { -12.5, -2.0  };
    const double miRange(MAX_MI_RANGE);
    const int sample(256);
    const double measDelay(10e-6);
    double const mvErr(10e-3);
    double const percent(0.20); // 20% of expected value since some channels are inaccurate in the 25V compliance mode

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // Initialize Clamp/Force
        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Force(pins, VI_FORCE_I, 0.0, DEF_FI_RANGE, vClampMax, vClampMin);
        VI.Disconnect(pins);
        VI.InitializeMeasure(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            const int numPins(pins.GetNumPins());
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pins, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        }

        for (int clampIdx = 0; clampIdx < clampSize; ++clampIdx) { // pos/neg vclamps
            for (int testPtIdx = 0; testPtIdx < testPointSize; ++testPtIdx) {
                const int sqaResIdx(sqaResIdxs[clampIdx][testPtIdx]);
                const PinML fimvPins(sqaResPgs[sqaResIdx]);
                double const iForce(iForces[cpmIdx][clampIdx][testPtIdx]);
                double const mvRange(mvRanges[cpmIdx][clampIdx][testPtIdx]);
                double const vClampHi(vClampsHi[cpmIdx][clampIdx][testPtIdx]);
                double const vClampLo(vClampsLo[cpmIdx][clampIdx][testPtIdx]);
                const int numPins(fimvPins.GetNumPins());

                // Calculate vExpect and iExpect values:
                double const vClamp(iForce >= 0.0 ? vClampHi : vClampLo); // Vclamp = (FI >= 0 ? B : C)
                FloatM1D const & resistorM1D(resistorM1Ds[cpmIdx][sqaResIdx]); // D = Load res
                FloatM1D const vInFiModeM1D(iForce * resistorM1D); // I (V in FI mode) = F * D
                FloatM1D const clmpModeVatFIM1D(iForce * (resistorM1D + calcSenseRes)); // J (Clmp Mode V at FI) = F * (D + H)
                FloatM1D const vInVclampModeM1D(vClamp * (resistorM1D / (resistorM1D + calcSenseRes))); // K (V in Vclamp mode = Vclamp) * D / (D + H)
                StringM1D effectiveModeM1D(numPins, ""); // L (Effective mode) = J > Vclamp ? "VC" : "FI"
                FloatM1D vExpectM1D(numPins, 0.0); // vExpect = M (Calc Vload) = (L == "VC" ? K : I)
                FloatM1D iExpectM1D(numPins, 0.0); // iExpect = N (Calc I) = M / D
                FloatM1D vTolM1D(numPins, 0.0);
                FloatM1D iTolM1D(numPins, 0.0);
                double const miErr(getMiErr(miRange));
                for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                    SITE const site(*sItr);
                    for (int i = 0; i < numPins; ++i) {
                        bool const isVclamp(fabs(clmpModeVatFIM1D[site][i]) > fabs(vClamp));
                        // L (Effective mode) = J > Vclamp ? "VC" : "FI"
                        effectiveModeM1D[site][i] = isVclamp ? "VC" : "FI";
                        // vExpect = M (Calc Vload) = (L == "VC" ? K : I)
                        vExpectM1D[site][i] = isSim() ? 0.0 : (isVclamp ? vInVclampModeM1D[site][i] : vInFiModeM1D[site][i]);
                        // iExpect = N (Calc I) = M / D
                        iExpectM1D[site][i] = isSim() ? 0.0 : (vExpectM1D[site][i] / resistorM1D[site][i]);
                        vTolM1D[site][i] = getPctErr(vExpectM1D[site][i], percent) + mvErr;
                        iTolM1D[site][i] = getPctErr(iExpectM1D[site][i], percent) + fiErr + miErr;
                    }
                }

                FloatM1D utlVoidM1D(numPins);
                utlVoidM1D = UTL_VOID;
                FloatM1D iMeasM1D(numPins, iForce);
                UnsignedM1D unsignedResults;
                FloatM1D vMeasM1D;

                // use for debugging
                if (isDebug) {
                    std::cout << "VClampsOrFI:"
                        << ", cpm="       << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                        << ", iForce="    << iForce    << "A"
                        << ", miRange="   << miRange   << "A"
                        << ", mvRange="   << mvRange   << "V"
                        << ", vClampHi="  << vClampHi  << "V"
                        << ", vClampLo="  << vClampLo  << "V"
                        << ", sample="    << sample
                        << ", measDelay=" << measDelay << "sec"
                        << std::endl;
                    for (int i = 0; i < numPins; ++i) {
                        std::cout << "pin=" << fimvPins[i];
                        for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                            SITE const site(*sItr);
                            std::cout << ", site=" << site
                                << ", EffMode=" << effectiveModeM1D[site][i]
                                << ", iExpect=" << iExpectM1D[site][i]  << "A"
                                << ", vExpect=" << vExpectM1D[site][i]  << "V"
                                << ", iTol="    << iTolM1D[site][i]     << "A"
                                << ", vTol="    << vTolM1D[site][i]     << "V"
                                << ", Res=" << resistorM1D[site][i] << " Ohms";
                        }
                        std::cout << std::endl;
                    }
                }

                // Clamp/Force setup
                VI.Force(fimvPins, VI_FORCE_I, iForce, DEF_FI_RANGE, vClampHi, vClampLo);
                Breakpoint("VClampsOrFI: after force current");

                if (isDebug) {
                    FloatM1D iForceReadM1D(numPins);
                    FloatM1D vClampLoReadM1D(numPins);
                    FloatM1D vClampHiReadM1D(numPins);
                    readPmuIForce(fimvPins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
                    CHECK_CLOSE(iForce, iForceReadM1D, PE_FI_REF_VAL_LSB);

                    CHECK_CLOSE(vClampLo, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
                    CHECK_CLOSE(vClampHi, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);
                }

                VI.StartMeasure(
                    fimvPins,
                    VI_MEASURE_I,
                    VI_MEASURE_AVERAGE,
                    miRange,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(fimvPins));
                Breakpoint("VClampsOrFI: after StartMeasure current");

                VI.ReadMeasureAverage(fimvPins, iMeasM1D, utlVoidM1D);
                VERBOSE_CHECK(checkClose(fimvPins, iExpectM1D, iMeasM1D, iTolM1D));

                for (int methodIdx = 0; methodIdx < 1/*methodSize*/; ++methodIdx) {
                    MEASURE_METHOD const measMethod(measMethods[methodIdx]);
                    VI.SetMeasureMethod(measMethod);

                    VI.StartMeasure(
                        fimvPins,
                        VI_MEASURE_V,
                        VI_MEASURE_AVERAGE,
                        mvRange,
                        sample,
                        measDelay);
                    CHECK_EQUAL(false, VI.Wait(fimvPins));
                    Breakpoint("VClampsOrFI: after StartMeasure voltage");

                    if (isDebug) {
                        FloatM1D mvRangeReadM1D(numPins);
                        readPmuVrange(fimvPins, mvRangeReadM1D);
                        CHECK_CLOSE(mvRange, mvRangeReadM1D, 1e-10);
                    }

                    // read measure
                    VI.ReadMeasureCount(fimvPins, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(1, unsignedResults );
                    VI.ReadMeasureAverage(fimvPins, vMeasM1D, utlVoidM1D);
                    VERBOSE_CHECK(checkClose(fimvPins, vExpectM1D, vMeasM1D, vTolM1D));
                }
            }
        }
        VI.ForceI(pins, 0.0);
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// Test per pin force voltage and measure voltage
void DoPerChanFVMV(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("PerChanFVMV")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping PerChanFVMV: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping PerChanFVMV: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaPerChanFVMV"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping PerChanFVMV" << endl;
        return;
    }

    enum { forceSize = 2 };
    double const vForcesMin[cpmSize] = { -12.45, 0.0   };
    double const vForcesMax[cpmSize] = {  12.45, 24.95 };

    const double fvDefRanges[cpmSize] = { 12.5,  25.0 };
    const double mvRanges   [cpmSize] = { 12.5,  25.0  };
    const double vClampsMax [cpmSize] = { 12.5,  25.0 };
    const double vClampsMin [cpmSize] = {-12.5, -2.0  };
    const int sample(128);
    double const measDelay(10e-6);

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double vForceMin(vForcesMin[cpmIdx]);
    const double vForceMax(vForcesMax[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double mvRange(mvRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pg30K+pg300K");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const int numPins(pins.GetNumPins());
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        const int numChans(rsrc.getNumResourceItems());

        VI.SetTimeout(1.0); // 1 sec

        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        double const vDelta((vForceMax-vForceMin) / (numChans-1));
        double vForces[forceSize][numChans];
        double vZeros[numChans];
        double vForceForward(vForceMin);
        double vForceBackward(vForceMax);
        for (int idx(0); idx < numChans; ++idx) {
            vForces[0][idx] = vForceForward;
            vForces[1][idx] = vForceBackward;
            vZeros[idx] = 0.0;
            vForceForward  += vDelta;
            vForceBackward -= vDelta;
            if (cpm == COMPLIANCE_MODE_25V && vForceBackward < 0.0)
                vForceBackward = 0.0;
        }

        // Initialize imeasure range to max range
        VI.SetMeasureIRange(pins, MAX_MI_RANGE);

        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Disconnect(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pins, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        }

        for (int forceIdx(0); forceIdx < forceSize; ++forceIdx) {

            // use for debugging
            if (isDebug) {
                std::cout << "PerChanFVMV"
                    << ": pins="       << pins
                    << ", cpm="        << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                    << (forceIdx == 0 ? ", from vForceMin to vForceMax" : ", from vForceMax to vForceMin")
                    << ", vForceMin="  << vForceMin
                    << ", vForceMax="  << vForceMax
                    << ", mvRange="    << mvRange
                    << ", sample="     << sample
                    << ", measDelay="  << measDelay
                    << std::endl;
            }

            FloatM1D vForceM1D(numPins);
            FloatM1D vResoM1D(numPins);

            getFvPerChan(pins, numChans, vForces[forceIdx], vForceM1D, vResoM1D, isDebug);
            VI.ForceV(pins, vForceM1D);

            FloatM1D vForceReadM1D(numPins);
            FloatM1D iClampReadM1D(numPins);
            if (isDebug) {
                readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
                CHECK_CLOSE(vForceM1D, vForceReadM1D, vResoM1D);
                CHECK_CLOSE(MAX_ICLAMP, iClampReadM1D, PE_ICLAMP_REF_VAL_LSB);
            }

            // read measure on force pins
            FloatM1D utlVoidM1D(numPins);
            utlVoidM1D = UTL_VOID;
            FloatM1D resultM1D;
            UnsignedM1D unsignedResults;

            for (int methodIdx = 0; methodIdx < methodSize; ++methodIdx) {
                VI.SetMeasureMethod(measMethods[methodIdx]);

                // start measure
                VI.StartMeasure(
                    pins,
                    VI_MEASURE_V,
                    VI_MEASURE_AVERAGE,
                    mvRange,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(pins));

                Breakpoint("PerChanFVMV: after start measure");

                VI.ReadMeasureCount(pins, unsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, unsignedResults );
                VI.ReadMeasureAverage(pins, resultM1D, utlVoidM1D);
                VERBOSE_CHECK(checkClose(pins, vForceM1D, resultM1D, vResoM1D));
            }

            getFvPerChan(pins, numChans, vZeros, vForceM1D, vResoM1D, isDebug);
            VI.ForceV(pins, vForceM1D);
            if (isDebug) {
                readPmuVForce(pins, vForceReadM1D, iClampReadM1D);
                CHECK_CLOSE(vForceM1D, vForceReadM1D, vResoM1D);
                CHECK_CLOSE(MAX_ICLAMP, iClampReadM1D, PE_ICLAMP_REF_VAL_LSB);
            }

            // start measure
            VI.StartMeasure(
                pins,
                VI_MEASURE_V,
                VI_MEASURE_AVERAGE,
                mvRange,
                sample,
                measDelay);
            CHECK_EQUAL(false, VI.Wait(pins));
            VI.ReadMeasureCount(pins, unsignedResults, utlVoidM1D);
            CHECK_EQUAL(1, unsignedResults );
            VI.ReadMeasureAverage(pins, resultM1D, utlVoidM1D);
            VERBOSE_CHECK(checkClose(pins, vForceM1D, resultM1D, vResoM1D));
        }
        VI.ForceV(pins, 0.0);
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// Test per pin force voltage and measure voltage
void DoPerChanFIMI(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("PerChanFIMI")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping PerChanFIMI: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping PerChanFIMI: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaPerChanFIMI"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping PerChanFIMI" << endl;
        return;
    }

    enum { forceSize = 2 }; // index 0 for going forward, index 1 for going backward
    // For 12.5V compliance, test both negative and positive test points
    // For 25V compliance, only test positive test points
    // TODO: put back this line and remove the next line when FW supports power consumption
    //double const iNegForceMin(-3.98e-3);
    double const iNegForceMin(-2e-3);
    double const iNegForceMax(-10e-6);
    double const iPosForceMin(10e-6);
    // TODO: put back this line and remove the next line when FW supports power consumption
    //double const iPosForceMax(3.98e-3);
    double const iPosForceMax(2e-3);

    const double fvDefRanges[cpmSize] = { 12.5,  25.0 };
    const double mvRanges   [cpmSize] = { 12.5,  25.0 };
    const double vClampsMax [cpmSize] = { 12.5,  25.0 };
    const double vClampsMin [cpmSize] = {-12.5, -2.0  };
    const int sample(128);
    const double measDelay(10e-6);

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double mvRange(mvRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pg300+pg3K");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        // start with a negative test point for 12.5V compliance but positive test point for 25V compliance
        const double iForceMin(cpm == COMPLIANCE_MODE_12p5V ? iNegForceMin : iPosForceMin);
        const double iForceMax(iPosForceMax);

        const int numPins(pins.GetNumPins());

        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        const int numChans(rsrc.getNumResourceItems());

        VI.SetTimeout(1.0); // 1 sec

        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // include both negative and positive test points for 12.5V compliance but only positive test points for 25V compliance
        double const iDelta((cpm == COMPLIANCE_MODE_12p5V ? ((iPosForceMax-iPosForceMin) + (iNegForceMax-iNegForceMin)) : (iPosForceMax-iPosForceMin)) / (numChans-1));
        double iForces[forceSize][numChans];
        double iZeros[numChans];
        double iForceForward(iForceMin);
        double iForceBackward(iForceMax);
        for (int idx(0); idx < numChans; ++idx) {
            iForces[0][idx] = iForceForward; // index 0 for going forward
            // going forward by incrementing
            iForceForward += iDelta;
            if (iForceForward > iNegForceMax && iForceForward < iPosForceMin)
                iForceForward = iPosForceMin;

            // going backward by decrementing
            iForces[1][idx] = iForceBackward; // index 1 for going backward
            iForceBackward -= iDelta;
            if (iForceBackward < iPosForceMin && iForceBackward > iNegForceMax)
                iForceBackward = iNegForceMax;

            // keep this code for debug
#if 0
            std::cout << "iForces[0][" << idx << "]=" << iForces[0][idx]
                << ", iForces[1][" << idx << "]=" << iForces[1][idx]
                << std::endl;
#endif
            iZeros[idx] = 0.0;
        }

        // Initialize Measure Ranges, Clamp, Force, and Disconnect
        VI.SetMeasureIRange(pins, DEF_MI_RANGE);

        VI.SetMeasureVRange(pins, mvRange);
        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Force(pins, VI_FORCE_I, 0.0, DEF_FI_RANGE, vClampMax, vClampMin);
        VI.Disconnect(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pins, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        }

        // read measure on force pins
        FloatM1D utlVoidM1D(numPins);
        utlVoidM1D = UTL_VOID;
        FloatM1D resultM1D;
        UnsignedM1D unsignedResults;
        FloatM1D iForceM1D(numPins);
        FloatM1D iResoM1D(numPins);

        for (int forceIdx(0); forceIdx < forceSize; ++forceIdx) {

            // use for debugging
            if (isDebug) {
                std::cout << "PerChanFIMI"
                    << ": pins="       << pins
                    << ", cpm="        << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                    << (forceIdx == 0 ? ", from iForceMin to iForceMax" : ", from iForceMax to iForceMin")
                    << ", iForceMin="  << iForceMin
                    << ", iForceMax="  << iForceMax
                    << ", miRange="    << DEF_MI_RANGE
                    << ", measDelay="  << measDelay
                    << std::endl;
            }

            getFiPerChan(pins, numChans, iForces[forceIdx], iForceM1D, iResoM1D, isDebug, DEF_MI_RANGE, percent);
            VI.ForceI(pins, iForceM1D);

            FloatM1D iForceReadM1D(numPins);
            FloatM1D vClampLoReadM1D(numPins);
            FloatM1D vClampHiReadM1D(numPins);
            if (isDebug) {
                readPmuIForce(pins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
                CHECK_CLOSE(iForceM1D, iForceReadM1D, PE_FI_REF_VAL_LSB);

                CHECK_CLOSE(vClampMin, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
                CHECK_CLOSE(vClampMax, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);
            }

            for (int methodIdx = 0; methodIdx < methodSize; ++methodIdx) {
                VI.SetMeasureMethod(measMethods[methodIdx]);

                // start measure
                VI.StartMeasure(
                    pins,
                    VI_MEASURE_I,
                    VI_MEASURE_AVERAGE,
                    DEF_MI_RANGE,
                    sample,
                    measDelay);
                CHECK_EQUAL(false, VI.Wait(pins));

                Breakpoint("PerChanFIMI: after start measure");

                VI.ReadMeasureCount(pins, unsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, unsignedResults );
                VI.ReadMeasureAverage(pins, resultM1D, utlVoidM1D);
                VERBOSE_CHECK(checkClose(pins, iForceM1D, resultM1D, iResoM1D));
            }

            getFiPerChan(pins, numChans, iZeros, iForceM1D, iResoM1D, isDebug, DEF_MI_RANGE, percent);
            VI.ForceI(pins, iForceM1D);

            if (isDebug) {
                readPmuIForce(pins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
                CHECK_CLOSE(iForceM1D, iForceReadM1D, PE_FI_REF_VAL_LSB);

                CHECK_CLOSE(vClampMin, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
                CHECK_CLOSE(vClampMax, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);
            }

            // start measure
            VI.StartMeasure(
                pins,
                VI_MEASURE_I,
                VI_MEASURE_AVERAGE,
                DEF_MI_RANGE,
                sample,
                measDelay);
            CHECK_EQUAL(false, VI.Wait(pins));
            VI.ReadMeasureCount(pins, unsignedResults, utlVoidM1D);
            CHECK_EQUAL(1, unsignedResults );
            VI.ReadMeasureAverage(pins, resultM1D, utlVoidM1D);
            VERBOSE_CHECK(checkClose(pins, iForceM1D, resultM1D, iResoM1D));
        }
        VI.ForceV(pins, 0.0);
        VI.ForceI(pins, 0.0);
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

void DoPerSiteFVMV(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("PerSiteFVMV")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping PerSiteFVMV: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping PerSiteFVMV: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaPerSiteFVMV"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping PerSiteFVMV" << endl;
        return;
    }

    // TODO: put back these two lines and remove the next two lines when FW supports power consumption
    //const double vForceMin(0.5);
    //const double vForceMax(1.1);
    const double vForceMin(0.1);
    const double vForceMax(0.6);

    std::vector<double> vForces;
    const int numSites(ActiveSites.GetNumSites());
    const double vForceDelta((vForceMax-vForceMin) / (numSites > 1 ? (numSites-1) : numSites));
    double vForce(vForceMax);
    for (int sIdx(0); sIdx < numSites; ++sIdx) {
        vForces.push_back(vForce);
        vForce -= vForceDelta;
    }
    //std::cout << "vForce=" << vForce << std::endl;
    FloatM vForceM;
    const double fvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double mvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double vClampsMax [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin [cpmSize] = { -12.5, -2.0  };
    const int sample(4);
    const double measDelay(10e-6);

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double mvDefRange(fvDefRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const int numPins(pins.GetNumPins());
        FloatM1D vForceM1D(numPins);
        FloatM1D toleranceM1D(numPins);

        int j=0;
        for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr, ++j) {
            SITE const site(*sItr);
            vForceM[site] = vForces[j];
            for (int i = 0; i < numPins; ++i) {
                vForceM1D[site][i] = vForceM[site];
                toleranceM1D[site][i] = getPctErr(vForceM[site]) + fvErr + mvErr;
            }
            if (isDebug)
                cout << "Site="     << site
                    << ", vforce="   << vForceM[site]
                    << std::endl;
        }

        FloatM1D utlVoidM1D(numPins);
        utlVoidM1D = UTL_VOID;

        // Initialize imeasure range to max range
        VI.SetMeasureIRange(pins, MAX_MI_RANGE);

        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Disconnect(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pins, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        }

        VI.ForceV(pins, vForceM, fvDefRange);
        if (isDebug) {
            FloatM1D fvReadM1D(numPins);
            FloatM1D iClampReadM1D(numPins);
            readPmuVForce(pins, fvReadM1D, iClampReadM1D);
            CHECK_CLOSE(vForceM1D, fvReadM1D, PE_FV_REF_VAL_LSB);
            CHECK_CLOSE(MAX_ICLAMP, iClampReadM1D, PE_ICLAMP_REF_VAL_LSB);
        }

        VI.SetMeasureVRange(pins, mvDefRange);
        if (isDebug) {
            CHECK_CLOSE(mvDefRange, VI.GetMeasureVRange(pins), 1e-10);
            FloatM1D mvRangeReadM1D(numPins);
            readPmuVrange(pins, mvRangeReadM1D);
            CHECK_CLOSE(mvDefRange, mvRangeReadM1D, 1e-10);
        }

        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D resultM1D;
        FloatM1D vExpectM1D(numPins, 0.0);
        if (!isSim())
            vExpectM1D = vForceM1D;
        VI.MeasureVAverage(pins, resultM1D, utlVoidM1D);
        VERBOSE_CHECK(checkClose(pins, vExpectM1D, resultM1D, toleranceM1D));

        VI.StartMeasure(
            pins,
            VI_MEASURE_V,
            VI_MEASURE_AVERAGE,
            mvDefRange,
            sample,
            measDelay);
        CHECK_EQUAL(false, VI.Wait(pins));

        VI.ReadMeasureAverage(pins, resultM1D, utlVoidM1D);
        VERBOSE_CHECK(checkClose(pins, vExpectM1D, resultM1D, toleranceM1D));

        VI.ForceV(pins, 0.0, fvDefRange);
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

void DoPerSiteFIMI(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("PerSiteFIMI")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping PerSiteFIMI: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping PerSiteFIMI: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaPerSiteFIMI"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping PerSiteFIMI" << endl;
        return;
    }

    // TODO: put back these two lines and remove the next two lines when FW supports power consumption
    //const double iForceMin(2e-3);
    //const double iForceMax(3.5e-3);
    const double iForceMin(1.5e-3);
    const double iForceMax(2.0e-3);
    std::vector<double> iForces;
    const int numSites(ActiveSites.GetNumSites());
    const double iForceDelta((iForceMax-iForceMin) / (numSites > 1 ? (numSites-1) : numSites));
    double iForce(iForceMax);
    for (int sIdx(0); sIdx < numSites; ++sIdx) {
        iForces.push_back(iForce);
        iForce -= iForceDelta;
    }
    //std::cout << "iForce=" << iForce << std::endl;
    const double miRange(4e-3);
    FloatM iForceM;
    FloatM miRangeM;
    const double fvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double mvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double vClampsMax [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin [cpmSize] = { -12.5, -2.0  };
    const int sample(129);
    const double measDelay(10e-6);

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double mvDefRange(fvDefRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pg300+pg3K");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const int numPins(pins.GetNumPins());
        FloatM1D iForceM1D(numPins);
        FloatM1D miRangeM1D(numPins);
        FloatM1D toleranceM1D(numPins);

        int j=0;
        for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr, ++j) {
            SITE const site(*sItr);
            iForceM[site] = iForces[j];
            miRangeM[site] = miRange;
            const double miErr(getMiErr(miRange));
            for (int i = 0; i < numPins; ++i) {
                iForceM1D[site][i] = iForceM[site];
                miRangeM1D[site][i] = miRangeM[site];
                toleranceM1D[site][i] = getPctErr(iForceM[site]) + fiErr + miErr;
            }
            if (isDebug)
                cout << "Site="     << site
                    << ", iforce="  << iForceM[site]
                    << ", miRange=" << miRangeM[site]
                    << std::endl;
        }

        FloatM1D utlVoidM1D(numPins);
        utlVoidM1D = UTL_VOID;

        // Initialize Measure Ranges, Clamp, Force, and Disconnect
        VI.SetMeasureIRange(pins, DEF_MI_RANGE);

        VI.SetMeasureVRange(pins, mvDefRange);
        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Force(pins, VI_FORCE_I, 0.0, DEF_FI_RANGE, vClampMax, vClampMin);
        VI.Disconnect(pins);

        VI.SetMeasureSamples(pins, sample);
        VI.SetMeasureDelay(pins, measDelay);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        VI.ForceI(pins, iForceM, DEF_FI_RANGE);

        if (isDebug) {
            FloatM1D iForceReadM1D(numPins);
            FloatM1D vClampLoReadM1D(numPins);
            FloatM1D vClampHiReadM1D(numPins);
            readPmuIForce(pins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
            CHECK_CLOSE(iForceM1D, iForceReadM1D, PE_FI_REF_VAL_LSB);

            CHECK_CLOSE(vClampMin, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
            CHECK_CLOSE(vClampMax, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);
        }

        VI.SetMeasureIRange(pins, miRangeM);
        if (isDebug) {
            CHECK_CLOSE(miRangeM1D, VI.GetMeasureIRange(pins), 1e-10);
            FloatM1D miRangeReadM1D(numPins);
            readPmuIrange(pins, miRangeReadM1D);
            CHECK_CLOSE(miRangeM1D, miRangeReadM1D, 1e-10);
        }

        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM1D resultM1D;
        FloatM1D iExpectM1D(numPins, 0.0);
        if (!isSim())
            iExpectM1D = iForceM1D;
        VI.MeasureIAverage(pins, resultM1D, utlVoidM1D);
        VERBOSE_CHECK(checkClose(pins, iExpectM1D, resultM1D, toleranceM1D));

        VI.StartMeasure(
            pins,
            VI_MEASURE_I,
            VI_MEASURE_AVERAGE,
            miRangeM,
            8,
            5e-6);
        CHECK_EQUAL(false, VI.Wait(pins));

        VI.ReadMeasureAverage(pins, resultM1D, utlVoidM1D);
        VERBOSE_CHECK(checkClose(pins, iExpectM1D, resultM1D, toleranceM1D));

        VI.ForceI(pins, 0.0, DEF_FI_RANGE);
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

void DoDcTest(std::string const &method, int cpmIdx = cpmIdx12p5V, UTL::VI_CONNECT_SEQUENCE viConnectSequence= VI_NO_BREAK)
{
    bool const isDebug(getDbgEnv().count(std::string("DcTest")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping DcTest: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping DcTest: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaDcTest"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping DcTest" << endl;
        return;
    }

    // datalog
    TMResultM localResult(TM_PASS);
    TMResultM testResult(TM_PASS);
    DatalogFilterS savedDlogFilter(TestProg.GetDatalogFilter());
    if (savedDlogFilter == DATALOG_FILTER_OFF) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
    }

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pg300Pins("pg300");
        CHECK(pg300Pins.Valid());
        PinML pg3KPins("pg3K");
        CHECK(pg3KPins.Valid());
        PinML pg30KPins("pg30K");
        CHECK(pg30KPins.Valid());
        PinML pins = pg300Pins + pg3KPins + pg30KPins;
        CHECK(pins.Valid());
        int pg300Pins_begin = 0;
        int pg300Pins_end = pg300Pins_begin + pg300Pins.GetNumPins()-1;

        int pg3KPins_begin = pg300Pins_end+1;
        int pg3KPins_end = pg3KPins_begin + pg3KPins.GetNumPins()-1;

        int pg30KPins_begin = pg3KPins_end+1;
        int pg30KPins_end = pg30KPins_begin + pg30KPins.GetNumPins()-1;

        VI.Initialize(pins);

        VI.SetTimeout(1.0); // 1 sec

        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // Initialize Clamp/Force
        const double vClampsMax[cpmSize] = {  12.5,  25.0 };
        const double vClampsMin[cpmSize] = { -12.5, -2.0  };
        const double vClampMax(vClampsMax[cpmIdx]);
        const double vClampMin(vClampsMin[cpmIdx]);

        // Initialize measure range to def range
        VI.SetMeasureIRange(pins, DEF_MI_RANGE);

        VI.SetMeasureVRange(pins, DEF_MV_RANGE);

        if (viConnectSequence == VI_NO_BREAK)  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        else
        {
            VI.Disconnect(pins);
            DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        }

        int const numPins(pins.GetNumPins());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        // TODO: put back this line and remove the next line when FW supports power consumption
        //FloatM1D iForceM1D(numPins, 4 mA);
        FloatM1D iForceM1D(numPins, 2 mA);
        FloatM1D iForceRangeM1D(numPins, DEF_FI_RANGE);
        FloatM1D vClampMaxM1D(numPins, vClampMax);
        FloatM1D vClampMinM1D(numPins, vClampMin);

        FloatM1D vExpectM1D(numPins, 0 V);
        FloatM1D vMeasRangeM1D(numPins, DEF_MV_RANGE);
        FloatM1D vHiLimitM1D(numPins, 0 V);
        FloatM1D vLoLimitM1D(numPins, 0 V);
        FloatM1D vToleranceM1D(numPins, 0 V);

        FloatM1D vForceM1D(numPins, 0 V);
        FloatM1D vForceRangeM1D(numPins, DEF_FV_RANGE);
        FloatM1D iClampMaxM1D(numPins, MAX_ICLAMP);
        FloatM1D iClampMinM1D(numPins, -MAX_ICLAMP);

        FloatM1D iExpectM1D(numPins, 0 A);
        FloatM1D iMeasRangeM1D(numPins, DEF_MI_RANGE);
        FloatM1D iHiLimitM1D(numPins, 0 A);
        FloatM1D iLoLimitM1D(numPins, 0 A);
        FloatM1D iToleranceM1D(numPins, 0 A);

        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter iForceItr(iForceM1D, pinItr);
        utl_IRWFloatM1DIter vForceItr(vForceM1D, pinItr);

        utl_IRWFloatM1DIter vForceRangeItr(vForceRangeM1D, pinItr);
        utl_IRWFloatM1DIter vMeasRangeItr(vMeasRangeM1D, pinItr);
        utl_IRWFloatM1DIter iMeasRangeItr(iMeasRangeM1D, pinItr);

        utl_IRWFloatM1DIter vExpectItr(vExpectM1D, pinItr);
        utl_IRWFloatM1DIter vHiLimitItr(vHiLimitM1D, pinItr);
        utl_IRWFloatM1DIter vLoLimitItr(vLoLimitM1D, pinItr);
        utl_IRWFloatM1DIter vToleranceItr(vToleranceM1D, pinItr);

        utl_IRWFloatM1DIter iExpectItr(iExpectM1D, pinItr);
        utl_IRWFloatM1DIter iHiLimitItr(iHiLimitM1D, pinItr);
        utl_IRWFloatM1DIter iLoLimitItr(iLoLimitM1D, pinItr);
        utl_IRWFloatM1DIter iToleranceItr(iToleranceM1D, pinItr);

        for (pinItr = iPins.Begin() ; !pinItr.End() ; pinItr++) {
            if ( pg300Pins >= pins[pinItr->GetPinIndex()]) {
                if (method == "FIMV") {
                    // TODO: put back these two lines and remove the next two lines when FW supports power consumption
                    //*iForceItr  = 0.0036;
                    //*vExpectItr = 1.08; // 300 Ohms * 3.6mA
                    *iForceItr  = 0.0016;
                    *vExpectItr = 0.48; // 300 Ohms * 1.6mA
                    *vMeasRangeItr = cpmIdx == cpmIdx12p5V ? 12.5 : 25.0;
                    *vToleranceItr = getPctErr(*vExpectItr) + fiErr + mvErr;
                    *vHiLimitItr = (*vExpectItr + (*vToleranceItr));
                    *vLoLimitItr = (*vExpectItr - (*vToleranceItr));
                }
                else if (method == "FIMI") {
                    if (cpmIdx == cpmIdx12p5V) {
                        // TODO: put back this line and remove the next line when FW supports power consumption
                        //*iForceItr = *iExpectItr = -0.0036;
                        *iForceItr = *iExpectItr = -0.0016;
                    } else {
                        *iForceItr = *iExpectItr = -0.002;
                    }
                    *iMeasRangeItr = 4e-3;
                    *iToleranceItr = getPctErr(*iExpectItr) + fiErr + getMiErr(*iExpectItr);
                    *iHiLimitItr = (*iExpectItr + (*iToleranceItr));
                    *iLoLimitItr = (*iExpectItr - (*iToleranceItr));
                }
                else if (method == "FVMI") {
                    if (cpmIdx == cpmIdx12p5V) {
                        // TODO: put back these two lines and remove the next two lines when FW supports power consumption
                        //*vForceItr  = -1.08;
                        //*iExpectItr = -0.0036; // -1.08V / 300 Ohms
                        *vForceItr  = -0.4;
                        *iExpectItr = -0.00133; // -0.4V / 300 Ohms
                        *vForceRangeItr = 12.5;
                    } else {
                        *vForceItr  = -0.6;
                        *iExpectItr = -0.002; // -0.6V / 300 Ohms
                        *vForceRangeItr = -2.0;
                    }
                    *iMeasRangeItr = 4e-3;
                    *iToleranceItr = getPctErr(*iExpectItr) + fvErr/300.0 + getMiErr(*iExpectItr);
                    *iHiLimitItr = (*iExpectItr + (*iToleranceItr));
                    *iLoLimitItr = (*iExpectItr - (*iToleranceItr));
                }
                else if (method == "FVMV") {
                    if (cpmIdx == cpmIdx12p5V) {
                        // TODO: put back this line and remove the next line when FW supports power consumption
                        //*vForceItr = *vExpectItr = -1.08;
                        *vForceItr = *vExpectItr = -0.4;
                        *vForceRangeItr = *vMeasRangeItr = 12.5;
                    } else {
                        *vForceItr = *vExpectItr = 0.6;
                        *vForceRangeItr = *vMeasRangeItr = 25.0;
                    }
                    *vToleranceItr = getPctErr(*vExpectItr) + fvErr + mvErr;
                    *vHiLimitItr = (*vExpectItr + (*vToleranceItr));
                    *vLoLimitItr = (*vExpectItr - (*vToleranceItr));
                }
            } // pg300Pins
            else if ( pg3KPins >= pins[pinItr->GetPinIndex()]) {
                if (method == "FIMV") {
                    *iForceItr  = 0.0015;
                    *vExpectItr = 4.5; // 3000 Ohms * 1.5mA
                    *vMeasRangeItr = cpmIdx == cpmIdx12p5V ? 12.5 : 25.0;
                    *vToleranceItr = getPctErr(*vExpectItr) + fiErr * 3000.0 + mvErr;
                    *vHiLimitItr = (*vExpectItr + (*vToleranceItr));
                    *vLoLimitItr = (*vExpectItr - (*vToleranceItr));
                }
                else if (method == "FIMI") {
                    if (cpmIdx == cpmIdx12p5V) {
                        *iForceItr = *iExpectItr = -0.0015;
                    } else {
                        *iForceItr = *iExpectItr = -0.0003;
                    }
                    *iMeasRangeItr = 4e-3;
                    *iToleranceItr = getPctErr(*iExpectItr) + fiErr + getMiErr(*iExpectItr);
                    *iHiLimitItr = (*iExpectItr + (*iToleranceItr));
                    *iLoLimitItr = (*iExpectItr - (*iToleranceItr));
                }
                else if (method == "FVMI") {
                    if (cpmIdx == cpmIdx12p5V) {
                        *vForceItr  = -4.5;
                        *iExpectItr = -0.0015; // -4.5V / 3000 Ohms
                        *vForceRangeItr = 12.5;
                    } else {
                        *vForceItr  = 4.5;
                        *iExpectItr = 0.0015; // 4.5V / 3000 Ohms
                        *vForceRangeItr = 25.0;
                    }
                    *iMeasRangeItr = 4e-3;
                    *iToleranceItr = getPctErr(*iExpectItr) + fvErr/3000.0 + getMiErr(*iExpectItr);
                    *iHiLimitItr = (*iExpectItr + (*iToleranceItr));
                    *iLoLimitItr = (*iExpectItr - (*iToleranceItr));
                }
                else if (method == "FVMV") {
                    if (cpmIdx == cpmIdx12p5V) {
                        *vForceItr = *vExpectItr = -4.5;
                        *vForceRangeItr = *vMeasRangeItr = 12.5;
                    } else {
                        *vForceItr = *vExpectItr = 4.5;
                        *vForceRangeItr = *vMeasRangeItr = 25.0;
                    }
                    *vToleranceItr = getPctErr(*vExpectItr) + fvErr + mvErr;
                    *vHiLimitItr = (*vExpectItr + (*vToleranceItr));
                    *vLoLimitItr = (*vExpectItr - (*vToleranceItr));
                }
            } // pg3KPins
            else if ( pg30KPins >= pins[pinItr->GetPinIndex()]) {
                if (method == "FIMV") {
                    if (cpmIdx == cpmIdx12p5V) {
                        *iForceItr  = 0.0003;
                        *vExpectItr = 9.0; // 30000 Ohms* 300uA
                        *vMeasRangeItr = 12.5;
                    } else {
                        *iForceItr  = 0.0004;
                        *vExpectItr = 12.0; // 30000 Ohms* 400uA
                        *vMeasRangeItr = 25.0;
                    }
                    *vToleranceItr = getPctErr(*vExpectItr) + fiErr*30000.0 + mvErr;
                    *vHiLimitItr = (*vExpectItr + (*vToleranceItr));
                    *vLoLimitItr = (*vExpectItr - (*vToleranceItr));
                }
                else if (method == "FIMI") {
                    if (cpmIdx == cpmIdx12p5V) {
                        *iForceItr = *iExpectItr = -0.0003;
                    } else {
                        *iForceItr = *iExpectItr = -0.00003;
                    }
                    *iMeasRangeItr = 4e-3;
                    *iToleranceItr = getPctErr(*iExpectItr) + fiErr + getMiErr(*iExpectItr);
                    *iHiLimitItr = (*iExpectItr + (*iToleranceItr));
                    *iLoLimitItr = (*iExpectItr - (*iToleranceItr));
                }
                else if (method == "FVMI") {
                    if (cpmIdx == cpmIdx12p5V) {
                        *vForceItr  = -9.0;
                        *iExpectItr = -0.0003; // -9V / 30000 Ohms (=300uA)
                        *vForceRangeItr = 12.5;
                    } else {
                        *vForceItr  = 9.0;
                        *iExpectItr = 0.0003; // 9V / 30000 Ohms (=300uA)
                        *vForceRangeItr = 25.0;
                    }
                    *iMeasRangeItr = 400e-6;
                    *iToleranceItr = getPctErr(*iExpectItr) + fvErr/30000.0 + getMiErr(*iExpectItr);
                    *iHiLimitItr = (*iExpectItr + (*iToleranceItr));
                    *iLoLimitItr = (*iExpectItr - (*iToleranceItr));
                }
                else if (method == "FVMV") {
                    if (cpmIdx == cpmIdx12p5V) {
                        *vForceItr = *vExpectItr = -9.0;
                        *vForceRangeItr = *vMeasRangeItr = 12.5;
                    } else {
                        *vForceItr = *vExpectItr = 9.0;
                        *vForceRangeItr = *vMeasRangeItr = 25.0;
                    }
                    *vToleranceItr = getPctErr(*vExpectItr) + fvErr + mvErr;
                    *vHiLimitItr = (*vExpectItr + (*vToleranceItr));
                    *vLoLimitItr = (*vExpectItr - (*vToleranceItr));
                }
            } // pg30KPins
        } // for pinItr

        FloatM1D measurements;
        FloatM1D utlVoidM1D(numPins, UTL_VOID);
        std::stringstream ss;
        if (method == "FIMV") {
            // Parameters: Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue, HighLimit, LowLimit
            DCTEST.Setup ( pins, VI_FORCE_I, iForceM1D, iForceRangeM1D, VI_MEASURE_V, vMeasRangeM1D, vClampMaxM1D, vClampMinM1D, vHiLimitM1D, vLoLimitM1D);
            RunTime.Breakpoint("AfterSetup", "");
            Breakpoint("DcTestFIMV: after setup");

            //// Test parallel:
            // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, Results, SimulatedValue
            DCTEST.Measure ( pins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, viConnectSequence, 0 sec, 5e-6 sec, 512, measurements, iForceM1D);
            if (isSim()) {
                measurements = vExpectM1D;
            }

            // datalog separately for each resister type
            ss.str("");
            ss << "FIMV-MEASURE_PARALLEL (R=300 Ohms I=" << (iForceM1D[pg300Pins_begin])[ActiveSites.Begin().GetValue()] << " A)";
            localResult = DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), vLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), vHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3111, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), vLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), vHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3111, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(testResult == TM_PASS);

            ss.str("");
            ss << "FIMV-MEASURE_PARALLEL (R=3K Ohms I=" << (iForceM1D[pg3KPins_begin])[ActiveSites.Begin().GetValue()] << " A)";
            localResult = DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), vLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), vHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3112, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), vLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), vHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3112, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(testResult == TM_PASS);

            ss.str("");
            ss << "FIMV-MEASURE_PARALLEL (R=30K Ohms I=" << (iForceM1D[pg30KPins_begin])[ActiveSites.Begin().GetValue()] << " A)";
            localResult = DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), vLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), vHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3113, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), vLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), vHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3113, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(testResult == TM_PASS);

            Breakpoint("DcTestFIMV: after Parallel test");

            //// Test serial:
            // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, Results, SimulatedValue
            DCTEST.Measure ( pins, MEASURE_SERIAL, OPTIMIZE_FOR_ACCURACY, viConnectSequence, 0 sec, 128e-6 sec, 512, measurements, iForceM1D);
            if (isSim()) {
                measurements = vExpectM1D;
            }

            // datalog separately for each resister type
            ss.str("");
            ss << "FIMV-MEASURE_SERIAL (R=300 Ohms I=" << (iForceM1D[pg300Pins_begin])[ActiveSites.Begin().GetValue()] << " A)";
            localResult = DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), vLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), vHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3121, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), vLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), vHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3121, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(testResult == TM_PASS);

            ss.str("");
            ss << "FIMV-MEASURE_SERIAL (R=3K Ohms I=" << (iForceM1D[pg3KPins_begin])[ActiveSites.Begin().GetValue()] << " A)";
            localResult = DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), vLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), vHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3122, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), vLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), vHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3122, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(testResult == TM_PASS);

            ss.str("");
            ss << "FIMV-MEASURE_SERIAL (R=30K Ohms I=" << (iForceM1D[pg30KPins_begin])[ActiveSites.Begin().GetValue()] << " A)";
            localResult = DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), vLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), vHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3123, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), vLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), vHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3123, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(testResult == TM_PASS);

            Breakpoint("DcTestFIMV: after Serial test");
        }
        else if (method == "FIMI") {
            // Parameters: Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue, HighLimit, LowLimit
            DCTEST.Setup ( pins, VI_FORCE_I, iForceM1D, iForceRangeM1D, VI_MEASURE_I, iMeasRangeM1D, vClampMaxM1D, vClampMinM1D, iHiLimitM1D, iLoLimitM1D);
            Breakpoint("DcTestFIMI: after setup");

            //// Test parallel:
            // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, Results, SimulatedValue
            DCTEST.Measure ( pins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, viConnectSequence, 0 sec, 6e-6 sec, 512, measurements, iForceM1D);
            if (isSim()) {
                measurements = iExpectM1D;
            }

            // datalog separately for each resister type
            ss.str("");
            ss << "FIMI-MEASURE_PARALLEL (R=300 Ohms I=" << (iForceM1D[pg300Pins_begin])[ActiveSites.Begin().GetValue()] << " A)";
            localResult = DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), iLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), iHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3211, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), iLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), iHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3211, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            ss.str("");
            ss << "FIMI-MEASURE_PARALLEL (R=3K Ohms I=" << (iForceM1D[pg3KPins_begin])[ActiveSites.Begin().GetValue()] << " A)";
            localResult = DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), iLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), iHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3212, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), iLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), iHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3212, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            ss.str("");
            ss << "FIMI-MEASURE_PARALLEL (R=30K Ohms I=" << (iForceM1D[pg30KPins_begin])[ActiveSites.Begin().GetValue()] << " A)";
            localResult = DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), iLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), iHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3213, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), iLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), iHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3213, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            Breakpoint("DcTestFIMI: after Parallel test");

            //// Test serial:
            // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, Results, SimulatedValue
            DCTEST.Measure ( pins, MEASURE_SERIAL, OPTIMIZE_FOR_ACCURACY, viConnectSequence, 0 sec, 10e-6 sec, 512, measurements, iForceM1D);
            if (isSim()) {
                measurements = iExpectM1D;
            }

            // datalog separately for each resister type
            ss.str("");
            ss << "FIMI-MEASURE_SERIAL (R=300 Ohms I=" << (iForceM1D[pg300Pins_begin])[ActiveSites.Begin().GetValue()] << " A)";
            localResult = DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), iLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), iHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3221, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), iLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), iHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3221, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            ss.str("");
            ss << "FIMI-MEASURE_SERIAL (R=3K Ohms I=" << (iForceM1D[pg3KPins_begin])[ActiveSites.Begin().GetValue()] << " A)";
            localResult = DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), iLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), iHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3222, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), iLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), iHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3222, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            ss.str("");
            ss << "FIMI-MEASURE_SERIAL (R=30K Ohms I=" << (iForceM1D[pg30KPins_begin])[ActiveSites.Begin().GetValue()] << " A)";
            localResult = DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), iLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), iHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3223, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), iLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), iHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3223, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            Breakpoint("DcTestFIMI: after Serial test");
        }
        else if (method == "FVMI") {
            // Parameters: Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue, HighLimit, LowLimit
            DCTEST.Setup ( pins, VI_FORCE_V, vForceM1D, vForceRangeM1D, VI_MEASURE_I, iMeasRangeM1D, iClampMaxM1D, iClampMinM1D, iHiLimitM1D, iLoLimitM1D);
            Breakpoint("DcTestFVMI: after setup");

            //// Test parallel:
            // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, Results, SimulatedValue
            DCTEST.Measure ( pins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, viConnectSequence, 0 sec, 5e-6 sec, 512, measurements, vForceM1D);
            if (isSim()) {
                measurements = iExpectM1D;
            }

            // datalog separately for each resister type
            ss.str("");
            ss << "FVMI-MEASURE_PARALLEL (R=300 Ohms V=" << (vForceM1D[pg300Pins_begin])[ActiveSites.Begin().GetValue()] << " V)";
            localResult = DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), iLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), iHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3311, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), iLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), iHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3311, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            ss.str("");
            ss << "FVMI-MEASURE_PARALLEL (R=3K Ohms V=" << (vForceM1D[pg3KPins_begin])[ActiveSites.Begin().GetValue()] << " V)";
            localResult = DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), iLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), iHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3312, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), iLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), iHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3312, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            ss.str("");
            ss << "FVMI-MEASURE_PARALLEL (R=30K Ohms V=" << (vForceM1D[pg30KPins_begin])[ActiveSites.Begin().GetValue()] << " V)";
            localResult = DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), iLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), iHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3313, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), iLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), iHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3313, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            Breakpoint("DcTestFVMI: after Parallel test");

            //// Test serial:
            // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, Results, SimulatedValue

            // datalog separately for each resister type
            ss.str("");
            ss << "FVMI-MEASURE_SERIAL (R=300 Ohms V=" << (vForceM1D[pg300Pins_begin])[ActiveSites.Begin().GetValue()] << " V)";
            localResult = DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), iLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), iHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3321, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), iLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), iHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3321, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            ss.str("");
            ss << "FVMI-MEASURE_SERIAL (R=3K Ohms V=" << (vForceM1D[pg3KPins_begin])[ActiveSites.Begin().GetValue()] << " V)";
            localResult = DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), iLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), iHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3322, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), iLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), iHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3322, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            ss.str("");
            ss << "FVMI-MEASURE_SERIAL (R=30K Ohms V=" << (vForceM1D[pg30KPins_begin])[ActiveSites.Begin().GetValue()] << " V)";
            localResult = DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), iLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), iHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3323, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), iLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), iHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "A", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3323, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            Breakpoint("DcTestFVMI: after Serial test");
        }
        else if (method == "FVMV") {
            // Parameters: Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue, ClampMinValue, HighLimit, LowLimit
            DCTEST.Setup ( pins, VI_FORCE_V, vForceM1D, vForceRangeM1D, VI_MEASURE_V, vMeasRangeM1D, iClampMaxM1D, iClampMinM1D, vHiLimitM1D, vLoLimitM1D);
            Breakpoint("DcTestFVMV: after setup");

            //// Test parallel:
            // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, Results, SimulatedValue
            DCTEST.Measure ( pins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, viConnectSequence, 0 sec, 10e-6 sec, 512, measurements, vForceM1D);
            if (isSim()) {
                measurements = vExpectM1D;
            }

            // datalog separately for each resister type
            ss.str("");
            ss << "FVMV-MEASURE_PARALLEL (R=300 Ohms V=" << (vForceM1D[pg300Pins_begin])[ActiveSites.Begin().GetValue()] << " V)";
            localResult = DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), vLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), vHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3411, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), vLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), vHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3411, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            ss.str("");
            ss << "FVMV-MEASURE_PARALLEL (R=3K Ohms V=" << (vForceM1D[pg3KPins_begin])[ActiveSites.Begin().GetValue()] << " V)";
            localResult = DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), vLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), vHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3412, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), vLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), vHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3412, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            ss.str("");
            ss << "FVMV-MEASURE_PARALLEL (R=30K Ohms V=" << (vForceM1D[pg30KPins_begin])[ActiveSites.Begin().GetValue()] << " V)";
            localResult = DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), vLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), vHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3413, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), vLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), vHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3413, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            Breakpoint("DcTestFVMV: after Parallel test");

            //// Test serial:
            // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, Results, SimulatedValue
            DCTEST.Measure ( pins, MEASURE_SERIAL, OPTIMIZE_FOR_SPEED, viConnectSequence, 0 sec, UTL_VOID, 512, measurements, vForceM1D);
            if (isSim()) {
                measurements = vExpectM1D;
            }

            // datalog separately for each resister type
            ss.str("");
            ss << "FVMV-MEASURE_SERIAL (R=300 Ohms V=" << (vForceM1D[pg300Pins_begin])[ActiveSites.Begin().GetValue()] << " V)";
            localResult = DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), vLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), vHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3421, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg300Pins, measurements.Slice(pg300Pins_begin,pg300Pins_end), vLoLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), vHiLimitM1D.Slice(pg300Pins_begin,pg300Pins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3421, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            ss.str("");
            ss << "FVMV-MEASURE_SERIAL (R=3K Ohms V=" << (vForceM1D[pg3KPins_begin])[ActiveSites.Begin().GetValue()] << " V)";
            localResult = DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), vLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), vHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3422, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg3KPins, measurements.Slice(pg3KPins_begin,pg3KPins_end), vLoLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), vHiLimitM1D.Slice(pg3KPins_begin,pg3KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3422, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            ss.str("");
            ss << "FVMV-MEASURE_SERIAL (R=30K Ohms V=" << (vForceM1D[pg30KPins_begin])[ActiveSites.Begin().GetValue()] << " V)";
            localResult = DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), vLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), vHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3423, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pg30KPins, measurements.Slice(pg30KPins_begin,pg30KPins_end), vLoLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), vHiLimitM1D.Slice(pg30KPins_begin,pg30KPins_end), "V", (ss.str().c_str()), UTL_VOID, UTL_VOID, 3423, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(localResult == TM_PASS);

            Breakpoint("DcTestFVMV: after Serial test");
        }
        // The above tests are actual tests (DC_TEST).  The following block is to print input values for debug. While doing that, we are also double checking
        // the input values by reading back and testing from DC_TEST struct (GetInfo()).
        if (testResult == TM_FAIL) {
            // Test the info structure parameters:
            DCTESTInfoStruct info = DCTEST.GetInfo (pins);

            typedef EnumM1D< VI_RESOURCE_TYPE > VIResourceTypeM1D;
            VIResourceTypeM1D expResourceTypes(numPins, VI_RESOURCE_LOCAL);
            localResult = DLOG.Value(pins, (VIResourceTypeM1D)(info.ResourceTypes), expResourceTypes, expResourceTypes, UTL_VOID, "GetInfo()-ResourceTypes (0:LOCAL; 1:CENTRAL)", UTL_VOID, UTL_VOID, 4000, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pins, (VIResourceTypeM1D)(info.ResourceTypes), expResourceTypes, expResourceTypes, UTL_VOID, "GetInfo()-ResourceTypes (0:LOCAL; 1:CENTRAL)", UTL_VOID, UTL_VOID, 4000, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(testResult == TM_PASS);

            VIConnectSequenceM1D expSequence(numPins, viConnectSequence);
            VIConnectSequenceM1D retSequence(numPins, (info.Sequence).GetScalarValue());
            localResult = DLOG.Value(pins, retSequence, expSequence, expSequence, UTL_VOID, "GetInfo()-Sequence (0:MAKE_BEF_BREAK, 1:BREAK_BEF_MAKE; 2:NO_BREAK)", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pins, retSequence, expSequence, expSequence, UTL_VOID, "GetInfo()-Sequence (0:MAKE_BEF_BREAK, 1:BREAK_BEF_MAKE; 2:NO_BREAK)", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(testResult == TM_PASS);

            FloatM1D expSettlingMinDelay(numPins, 0 usec);
            FloatM1D expSettlingMaxDelay(numPins, 1 usec);
            FloatM1D retSettlingDelay(numPins, (info.SettlingDelay).GetScalarValue());
            if (isSim())
                retSettlingDelay = expSettlingMaxDelay;
            localResult = DLOG.Value(pins, retSettlingDelay, expSettlingMinDelay, expSettlingMaxDelay, "s", "GetInfo()-SettlingDelay", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pins, retSettlingDelay, expSettlingMinDelay, expSettlingMaxDelay, "s", "GetInfo()-SettlingDelay", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(testResult == TM_PASS);

            FloatM1D expMeasureMinDelays(numPins, 0);
            FloatM1D expMeasureMaxDelays(numPins, 10.0 ); // (>=0)
            FloatM1D retMeasureDelays(info.MeasureDelays);
            if (isSim())
                retMeasureDelays = expMeasureMaxDelays;
            localResult = DLOG.Value(pins, retMeasureDelays, expMeasureMinDelays, expMeasureMaxDelays, "s", "GetInfo()-MeasureDelays", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
            if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                DLOG.Value(pins, retMeasureDelays, expMeasureMinDelays, expMeasureMaxDelays, "s", "GetInfo()-MeasureDelays", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
            testResult = DLOG.AccumulateResults(testResult, localResult);
            CHECK(testResult == TM_PASS);

            if ((method == "FIMV") || (method == "FIMI")) { // FI
                VIForceTypeM1D expForceTypes(numPins, VI_FORCE_I);
                localResult = DLOG.Value(pins, (VIForceTypeM1D)(info.ForceTypes), expForceTypes, expForceTypes, UTL_VOID, "GetInfo()-ForceTypes (0:FORCE_V; 1:FORECE_I)", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    DLOG.Value(pins, (VIForceTypeM1D)(info.ForceTypes), expForceTypes, expForceTypes, UTL_VOID, "GetInfo()-ForceTypes (0:FORCE_V; 1:FORECE_I)", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);
                CHECK(localResult == TM_PASS);

                FloatM1D tolClampMinValues(numPins, PE_VCL_REF_VAL_LSB); // 1 uV
                localResult = DLOG.Value(pins, (info.ClampMinValues), (vClampMinM1D-tolClampMinValues), (vClampMinM1D+tolClampMinValues), "V", "GetInfo()-ClampMinValues", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    DLOG.Value(pins, (info.ClampMinValues), (vClampMinM1D-tolClampMinValues), (vClampMinM1D+tolClampMinValues), "V", "GetInfo()-ClampMinValues", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);
                CHECK(localResult == TM_PASS);

                FloatM1D tolClampMaxValues(numPins, PE_VCH_REF_VAL_LSB); // 1 uV
                localResult = DLOG.Value(pins, (info.ClampMaxValues), (vClampMaxM1D-tolClampMaxValues), (vClampMaxM1D+tolClampMaxValues), "V", "GetInfo()-ClampMaxValues", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    DLOG.Value(pins, (info.ClampMaxValues), (vClampMaxM1D-tolClampMaxValues), (vClampMaxM1D+tolClampMaxValues), "V", "GetInfo()-ClampMaxValues", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);
                CHECK(localResult == TM_PASS);

                FloatM1D toliForceValues(numPins, PE_FI_REF_VAL_LSB); // 1 uA

                localResult = DLOG.Value(pins, (info.ForceValues), (iForceM1D-toliForceValues), (iForceM1D+toliForceValues), "A", "GetInfo()-ForceValues", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    DLOG.Value(pins, (info.ForceValues), (iForceM1D-toliForceValues), (iForceM1D+toliForceValues), "A", "GetInfo()-ForceValues", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);
                CHECK(localResult == TM_PASS);

                FloatM1D toliForceRanges(numPins, 1 uV);
                localResult = DLOG.Value(pins, (info.ForceRanges), (iForceRangeM1D-toliForceRanges), (iForceRangeM1D+toliForceRanges), "A", "GetInfo()-ForceRanges", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    DLOG.Value(pins, (info.ForceRanges), (iForceRangeM1D-toliForceRanges), (iForceRangeM1D+toliForceRanges), "A", "GetInfo()-ForceRanges", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);
                CHECK(localResult == TM_PASS);
            } // FI
            else if ((method == "FVMI") || (method == "FVMV")) { // FV
                VIForceTypeM1D expForceTypes(numPins, VI_FORCE_V);
                localResult = DLOG.Value(pins, (VIForceTypeM1D)(info.ForceTypes), expForceTypes, expForceTypes, UTL_VOID, "GetInfo()-ForceTypes (0:FORCE_V; 1:FORECE_I)", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    DLOG.Value(pins, (VIForceTypeM1D)(info.ForceTypes), expForceTypes, expForceTypes, UTL_VOID, "GetInfo()-ForceTypes (0:FORCE_V; 1:FORECE_I)", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);
                CHECK(localResult == TM_PASS);

                FloatM1D tolClampMinValues(numPins, PE_ICLAMP_REF_VAL_LSB); // ?A

                localResult = DLOG.Value(pins, (info.ClampMinValues), (iClampMinM1D-tolClampMinValues), (iClampMinM1D+tolClampMinValues), "A", "GetInfo()-ClampMinValues", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    DLOG.Value(pins, (info.ClampMinValues), (iClampMinM1D-tolClampMinValues), (iClampMinM1D+tolClampMinValues), "A", "GetInfo()-ClampMinValues", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);
                CHECK(localResult == TM_PASS);

                FloatM1D tolClampMaxValues(numPins, PE_ICLAMP_REF_VAL_LSB); // ?A

                localResult = DLOG.Value(pins, (info.ClampMaxValues), (iClampMaxM1D-tolClampMaxValues), (iClampMaxM1D+tolClampMaxValues), "A", "GetInfo()-ClampMaxValues", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    DLOG.Value(pins, (info.ClampMaxValues), (iClampMaxM1D-tolClampMaxValues), (iClampMaxM1D+tolClampMaxValues), "A", "GetInfo()-ClampMaxValues", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);
                CHECK(localResult == TM_PASS);

                FloatM1D tolvForceValues(numPins, PE_FV_REF_VAL_LSB); // ?);
                localResult = DLOG.Value(pins, (info.ForceValues), (vForceM1D-tolvForceValues), (vForceM1D+tolvForceValues), "V", "GetInfo()-ForceValues", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    DLOG.Value(pins, (info.ForceValues), (vForceM1D-tolvForceValues), (vForceM1D+tolvForceValues), "V", "GetInfo()-ForceValues", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);
                CHECK(localResult == TM_PASS);

                FloatM1D tolvForceRanges(numPins, 1 uV);
                localResult = DLOG.Value(pins, (info.ForceRanges), (vForceRangeM1D-tolvForceRanges), (vForceRangeM1D+tolvForceRanges), "V", "GetInfo()-ForceRanges", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    DLOG.Value(pins, (info.ForceRanges), (vForceRangeM1D-tolvForceRanges), (vForceRangeM1D+tolvForceRanges), "V", "GetInfo()-ForceRanges", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);
                CHECK(localResult == TM_PASS);
            } // FV

            if ((method == "FIMV") || (method == "FVMV")) { // MV
                VIMeasureTypeM1D expMeasureTypes(numPins, VI_MEASURE_V);
                localResult = DLOG.Value(pins, (VIMeasureTypeM1D)(info.MeasureTypes), expMeasureTypes, expMeasureTypes, UTL_VOID, "GetInfo()-MeasureTypes (1:MEASURE_I; 2:MEASURE_V)", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    DLOG.Value(pins, (VIMeasureTypeM1D)(info.MeasureTypes), expMeasureTypes, expMeasureTypes, UTL_VOID, "GetInfo()-MeasureTypes (1:MEASURE_I; 2:MEASURE_V)", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);
                CHECK(localResult == TM_PASS);
            }
            else if ((method == "FIMI") || (method == "FVMI")) { // MI
                VIMeasureTypeM1D expMeasureTypes(numPins, VI_MEASURE_I);
                localResult = DLOG.Value(pins, (VIMeasureTypeM1D)(info.MeasureTypes), expMeasureTypes, expMeasureTypes, UTL_VOID, "GetInfo()-MeasureTypes (1:MEASURE_I; 2:MEASURE_V)", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
                if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
                    localResult = DLOG.Value(pins, (VIMeasureTypeM1D)(info.MeasureTypes), expMeasureTypes, expMeasureTypes, UTL_VOID, "GetInfo()-MeasureTypes (1:MEASURE_I; 2:MEASURE_V)", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);
                testResult = DLOG.AccumulateResults(testResult, localResult);
                CHECK(localResult == TM_PASS);
            }
        } // (testResult == TM_FAIL)

        if (viConnectSequence == VI_NO_BREAK)  VI.Disconnect(pins);
        else DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);


        // datalog
        TestProg.SetDatalogFilter(savedDlogFilter);
        CHECK(testResult == TM_PASS);

    } // IMPORT_UT_CONTEXT

    // restore the debug flag per test
    dbgPerTest = false;

} // DoDcTest

// This test sets the hardware values different from the default values, read the register values to confirm the setting,
// call the RESET_TEST process event, and read the registers and confirm the values are the same as the default values.
// These are channels used in 4 different pin groups:
// FI channels    : 300 : 3,83,163,261,33,113,193,270,37,117,197,277,25,185,265,51,131,211,57,137
// FV Neg channels: 3K  : 4,84,164,262,34,114,194,274,38,118,198,278,26,186,266,52,132,212,58,138
// FV Pos Channels: 30K : 5,85,165,263,35,115,195,275,39,119,199,279,108,188,268,53,133,213,59,139
// DCL Channels   : 300K: 6,86,40,54,120,200,166,189,196,36,116,276,264,269,280,109,214,60,140,134
void DoResetTest(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("ResetTest")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping ResetTest: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaResetTest"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping ResetTest" << endl;
        return;
    }

    const ComplianceModeS cpm(cpms[cpmIdx]);
    double const vForceNeg(-1.8); // -1.8V
    double const vForcePos(6.0);  // 6V
    double const iForce(3e-3);    // 3mA
    double const mvRangesNeg[cpmSize] = { 12.5, -2.0  };
    double const mvRangesPos[cpmSize] = { 6.25, -2.0  };
    double const mvRangeNeg(mvRangesNeg[cpmIdx]);
    double const mvRangePos(mvRangesPos[cpmIdx]);
    double const miRange(DEF_MI_RANGE);
    const double fvDefRanges[cpmSize] = { 12.5, 25.0 };
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double mvDefRanges[cpmSize] = { 12.5, 25.0 };
    const double mvDefRange(mvDefRanges[cpmIdx]);
    const double vClampsMax [cpmSize] = {  12.0,  25.0 };
    const double vClampsMin [cpmSize] = { -12.0, -2.0  };
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);
    int const sample(10);
    double const meadDelay(10e-6);
    double const vTolNeg(getPctErr(vForceNeg) + fvErr + mvErr);
    double const vTolPos(getPctErr(vForcePos) + fvErr + mvErr);
    double const miErr(getMiErr(miRange));
    double const iTol(getPctErr(iForce, (cpm == COMPLIANCE_MODE_12p5V ? percent : 0.20)) + fiErr + miErr);
    double const dclTol(0.01);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pinsI("pg300");
        PinML pinsVneg("pg3K");
        PinML pinsVpos("pg30K");
        PinML pinsV(pinsVneg + pinsVpos);
        PinML pins(pinsV + pinsI);
        PinML pinsDcl("pg300K");

        if (isDebug) {
           std::cout << "Before Reset Test: set hardware values to be different from default state." << std::endl;
        }

        VIConnectPathM1D pmuPathM1D(pins.GetNumPins());
        DigitalConnectPathM1D dclPathM1D(pinsDcl.GetNumPins());

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        readConnectState(pins, pmuPathM1D, UTL_VOID);
        CHECK_EQUAL(VI_TO_DUT, pmuPathM1D);

        DIGITAL.Connect(pinsDcl, DIGITAL_DCL_TO_DUT);
        readConnectState(pinsDcl, UTL_VOID, dclPathM1D);
        CHECK_EQUAL(DIGITAL_DCL_TO_DUT, dclPathM1D);

        DIGITAL.SetLoadMode(pinsDcl, DIGITAL_LD_MODE_RLOAD);
        CHECK_EQUAL(DIGITAL_LD_MODE_RLOAD, DIGITAL.GetLoadMode(pinsDcl)); // read from hardware
        FloatM1D vohM1D(pinsDcl.GetNumPins(), 1.5 V);
        FloatM1D volM1D(pinsDcl.GetNumPins(), 1.0 V);
        DIGITAL.SetVohVol(pinsDcl, vohM1D, volM1D);
        if (isDebug)
            std::cout << "VohPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, vohM1D, DIGITAL.GetVoh(pinsDcl), dclTol));
        if (isDebug)
            std::cout << "VolPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, volM1D, DIGITAL.GetVol(pinsDcl), dclTol));

        FloatM1D iohM1D(pinsDcl.GetNumPins(), -2.0 mA);
        FloatM1D iolM1D(pinsDcl.GetNumPins(), 1.0 mA);
        FloatM1D vrefM1D(pins.GetNumPins(), 3.0 V);
        DIGITAL.SetIohIol(pinsDcl, iohM1D, iolM1D, vrefM1D);
        if (isDebug)
            std::cout << "IohPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, iohM1D, DIGITAL.GetIoh(pinsDcl), dclTol));
        if (isDebug)
            std::cout << "IolPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, iolM1D, DIGITAL.GetIol(pinsDcl), dclTol));
        if (isDebug)
            std::cout << "VrefPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, vrefM1D, DIGITAL.GetVref(pinsDcl), dclTol));

        VI.Force(pinsVneg, VI_FORCE_V, vForceNeg, fvDefRange, MAX_ICLAMP);
        const int numPinsNeg(pinsVneg.GetNumPins());
        FloatM1D fvNegReadM1D(numPinsNeg);
        FloatM1D iClampNegReadM1D(numPinsNeg);
        readPmuVForce(pinsVneg, fvNegReadM1D, iClampNegReadM1D);
        FloatM1D vForceNegM1D(numPinsNeg, vForceNeg);
        if (isDebug)
            std::cout << "FvPinsVneg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, vForceNegM1D, fvNegReadM1D, PE_FV_REF_VAL_LSB));

        FloatM1D iClampNegM1D(numPinsNeg, MAX_ICLAMP);
        if (isDebug)
            std::cout << "IClampPinsVneg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, iClampNegM1D, iClampNegReadM1D, PE_ICLAMP_REF_VAL_LSB));

        VI.Force(pinsVpos, VI_FORCE_V, vForcePos, fvDefRange, MAX_ICLAMP);
        const int numPinsPos(pinsVpos.GetNumPins());
        FloatM1D fvPosReadM1D(numPinsPos);
        FloatM1D iClampPosReadM1D(numPinsPos);
        readPmuVForce(pinsVpos, fvPosReadM1D, iClampPosReadM1D);
        FloatM1D vForcePosM1D(numPinsPos, vForcePos);
        if (isDebug)
            std::cout << "FvPinsVpos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, vForcePosM1D, fvPosReadM1D, PE_FV_REF_VAL_LSB));
        FloatM1D iClampPosM1D(numPinsPos, MAX_ICLAMP);
        if (isDebug)
            std::cout << "IClampPinsVpos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, iClampPosM1D, iClampPosReadM1D, PE_ICLAMP_REF_VAL_LSB));

        VI.Force(pinsI, VI_FORCE_I, iForce, DEF_FI_RANGE, vClampMax, vClampMin);
        const int numPinsI(pinsI.GetNumPins());
        FloatM1D fiReadM1D(numPinsI);
        FloatM1D vClampLoReadM1D(numPinsI);
        FloatM1D vClampHiReadM1D(numPinsI);
        readPmuIForce(pinsI, fiReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        FloatM1D iForceM1D(numPinsI, iForce);
        if (isDebug)
            std::cout << "FiPinsI:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, iForceM1D, fiReadM1D, PE_FI_REF_VAL_LSB));

        FloatM1D vClampMinM1D(numPinsI, vClampMin);
        FloatM1D vClampMaxM1D(numPinsI, vClampMax);
        if (isDebug)
            std::cout << "VClampMinPinsI:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, vClampMinM1D, vClampLoReadM1D, PE_VCL_REF_VAL_LSB));
        if (isDebug)
            std::cout << "VClampMaxPinsI:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, vClampMaxM1D, vClampHiReadM1D, PE_VCH_REF_VAL_LSB));

        VI.StartMeasure(pinsVneg, VI_MEASURE_V, VI_MEASURE_AVERAGE, mvRangeNeg, sample, meadDelay);
        VI.StartMeasure(pinsVpos, VI_MEASURE_V, VI_MEASURE_AVERAGE, mvRangePos, sample, meadDelay);
        VI.StartMeasure(pinsI, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, meadDelay);
        VI.StartMeasure(pinsDcl, VI_MEASURE_V, VI_MEASURE_AVERAGE, mvRangeNeg, sample, meadDelay);

        FloatM1D mvRangeNegM1D(numPinsNeg, mvRangeNeg);
        FloatM1D mvRangeNegReadM1D(numPinsNeg);
        readPmuVrange(pinsVneg, mvRangeNegReadM1D);
        if (isDebug)
            std::cout << "MvRangePinsVneg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, mvRangeNegM1D, mvRangeNegReadM1D, 1e-10));

        FloatM1D mvRangePosM1D(numPinsPos, mvRangePos);
        FloatM1D mvRangePosReadM1D(numPinsPos);
        readPmuVrange(pinsVpos, mvRangePosReadM1D);
        if (isDebug)
            std::cout << "MvRangePinsVpos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, mvRangePosM1D, mvRangePosReadM1D, 1e-10));

        const int numPinsV(pinsV.GetNumPins());
        VI.SetMeasureIRange(pinsV, 400e-6);
        FloatM1D miRangeM1D(numPinsV, 400e-6);
        FloatM1D miRangeReadM1D(numPinsV);
        readPmuIrange(pinsV, miRangeReadM1D);
        if (isDebug)
            std::cout << "MiRangePinsV:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsV, miRangeM1D, miRangeReadM1D, 1e-10));

        // confirm the -1.8V force by measuring voltage
        FloatM1D vMeasNegM1D;
        VI.ReadMeasureAverage(pinsVneg, vMeasNegM1D, vForceNeg);
        if (isDebug)
            std::cout << "MvPinsVneg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, vForceNegM1D, vMeasNegM1D, vTolNeg));

        // confirm the 6V force by measuring voltage
        FloatM1D vMeasPosM1D;
        VI.ReadMeasureAverage(pinsVpos, vMeasPosM1D, vForcePos);
        if (isDebug)
            std::cout << "MvPinsVpos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, vForcePosM1D, vMeasPosM1D, vTolPos));

        // confirm the 3mA force by measuring current
        FloatM1D iMeasM1D;
        VI.ReadMeasureAverage(pinsI, iMeasM1D, iForce);
        if (isDebug)
            std::cout << "MiPinsI:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, iForceM1D, iMeasM1D, iTol));

        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_RESET_TEST);

        if (isDebug) {
           std::cout << "\nAfter Reset Test, verify hardware values in default state." << std::endl;
        }

        readConnectState(pins, pmuPathM1D, UTL_VOID);
        CHECK_EQUAL(VI_DISCONNECTED, pmuPathM1D);

        readConnectState(pinsDcl, UTL_VOID, dclPathM1D);
        CHECK_EQUAL(DIGITAL_ALL_PATHS, dclPathM1D);
        CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pinsDcl)); // read from hardware
        vohM1D = cpm == COMPLIANCE_MODE_12p5V ? -12.5 : -2.0;
        volM1D = cpm == COMPLIANCE_MODE_12p5V ? -12.5 : -2.0;
        if (isDebug)
            std::cout << "VohPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, vohM1D, DIGITAL.GetVoh(pinsDcl), dclTol));
        if (isDebug)
            std::cout << "VolPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, volM1D, DIGITAL.GetVol(pinsDcl), dclTol));

        iohM1D = 0.0;
        iolM1D = 0.0;
        vrefM1D = 0.0;
        if (isDebug)
            std::cout << "IohPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, iohM1D, DIGITAL.GetIoh(pinsDcl), dclTol));
        if (isDebug)
            std::cout << "IolPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, iolM1D, DIGITAL.GetIol(pinsDcl), dclTol));
        if (isDebug)
            std::cout << "VrefPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, vrefM1D, DIGITAL.GetVref(pinsDcl), dclTol));

        readPmuVForce(pinsVneg, fvNegReadM1D, iClampNegReadM1D);
        vForceNegM1D = 0.0;
        if (isDebug)
            std::cout << "FvpinsVneg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, vForceNegM1D, fvNegReadM1D, PE_FV_REF_VAL_LSB));
        // default iClamp in config is changed from 4.096mA to 2mA to reduce power consumption
        iClampNegM1D = DEF_ICLAMP; // 2mA default iclamp
        if (isDebug)
            std::cout << "IClampPinsVneg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, iClampNegM1D, iClampNegReadM1D, PE_ICLAMP_REF_VAL_LSB));

        readPmuVForce(pinsVpos, fvPosReadM1D, iClampPosReadM1D);
        vForcePosM1D = 0.0;
        if (isDebug)
            std::cout << "FvPinsVpos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, vForcePosM1D, fvPosReadM1D, PE_FV_REF_VAL_LSB));
        // default iClamp in config is changed from 4.096mA to 2mA to reduce power consumption
        iClampPosM1D = DEF_ICLAMP; // 2mA default iclamp
        if (isDebug)
            std::cout << "IClampPinsVpos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, iClampPosM1D, iClampPosReadM1D, PE_ICLAMP_REF_VAL_LSB));

        readPmuIForce(pinsI, fiReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        iForceM1D = 0.0;
        if (isDebug)
            std::cout << "FiPinsI:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, iForceM1D, fiReadM1D, PE_FI_REF_VAL_LSB));

        vClampMinM1D = cpm == COMPLIANCE_MODE_12p5V ? MIN_VCLAMP_CPM_12p5V : MIN_VCLAMP_CPM_25V;
        vClampMaxM1D = cpm == COMPLIANCE_MODE_12p5V ? MAX_VCLAMP_CPM_12p5V : MAX_VCLAMP_CPM_25V;
        if (isDebug)
            std::cout << "VClampMinPinsI:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, vClampMinM1D, vClampLoReadM1D, PE_VCL_REF_VAL_LSB));
         if (isDebug)
            std::cout << "VClampMaxPinsI:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, vClampMaxM1D, vClampHiReadM1D, PE_VCH_REF_VAL_LSB));

        mvRangeNegM1D = mvDefRange;
        readPmuVrange(pinsVneg, mvRangeNegReadM1D);
        CHECK_CLOSE(mvDefRange, mvRangeNegReadM1D, 1e-10);
        if (isDebug)
            std::cout << "MvRangePinsVneg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, mvRangeNegM1D, mvRangeNegReadM1D, 1e-10));

        mvRangePosM1D = mvDefRange;
        readPmuVrange(pinsVpos, mvRangePosReadM1D);
        if (isDebug)
            std::cout << "MvRangePinsVpos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, mvRangePosM1D, mvRangePosReadM1D, 1e-10));

        miRangeM1D = 4e-3;
        readPmuIrange(pinsV, miRangeReadM1D);
        if (isDebug)
            std::cout << "MiRangePinsV:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsV, miRangeM1D, miRangeReadM1D, 1e-10));
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// This test sets up to test the POST_UNLOAD in the PD3x VI driver. Force -1.8V, 10V, 3mA and measure -1.8V, 10V, and 3mA.
// To verify the TP Unload, purposely leaving channels connected and forcing voltage and current for manual debug
// so that we can use Voltmeter to manually measure voltage on these channels' pogos.
// Or we can hook the Voltmeter and execute the command to display the voltage from the meter:
// /usr/local/natinst/ni4882/bin/gpibintctrl < /csc/proj/Phoenix/GPIB/HP34401/Meas_V_DC_addr20.txt
// FI channels    : 300 : 3,83,163,261,33,113,193,270,37,117,197,277,25,185,265,51,131,211,57,137
// FV Neg channels: 3K  : 4,84,164,262,34,114,194,274,38,118,198,278,26,186,266,52,132,212,58,138
// FV Pos Channels: 30K : 5,85,165,263,35,115,195,275,39,119,199,279,108,188,268,53,133,213,59,139
// DCL Channels   : 300K: 6,86,40,54,120,200,166,189,196,36,116,276,264,269,280,109,214,60,140,134
// For manual debug or scope on channels:
//     setenv PD3x_HUT_MANUAL_POST_UNLOAD 1
//     setenv PD3x_HUT_DBG "PostUnload"
void DoPostUnload(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("PostUnload")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping PostUnload: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaPostUnload"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping PostUnload" << endl;
        return;
    }

    const ComplianceModeS cpm(cpms[cpmIdx]);
    double const vForceNeg(-1.8); // -1.8V
    double const vForcePos(6.0);  // 6V
    // TODO: put back this line and remove the next line when FW supports power consumption
    //double const iForce(3e-3);    // 3mA
    double const iForce(2e-3);    // 2mA
    double const mvRangesNeg[cpmSize] = { 12.5, -2.0  };
    double const mvRangesPos[cpmSize] = { 6.25, -2.0  };
    double const mvRangeNeg(mvRangesNeg[cpmIdx]);
    double const mvRangePos(mvRangesPos[cpmIdx]);
    double const miRange(DEF_MI_RANGE);
    const double fvDefRanges[cpmSize] = { 12.5, 25.0 };
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double mvDefRanges[cpmSize] = { 12.5, 12.5 };
    const double mvDefRange(mvDefRanges[cpmIdx]);
    const double vClampsMax [cpmSize] = {  12.0,  25.0 };
    const double vClampsMin [cpmSize] = { -12.0, -2.0  };
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);
    int const sample(10);
    double const meadDelay(10e-6);
    double const vTolNeg(getPctErr(vForceNeg) + fvErr + mvErr);
    double const vTolPos(getPctErr(vForcePos) + fvErr + mvErr);
    double const miErr(getMiErr(miRange));
    double const iTol(getPctErr(iForce, (cpm == COMPLIANCE_MODE_12p5V ? percent : 0.20)) + fiErr + miErr);
    double const dclTol(0.01);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pinsI("pg300");
        PinML pinsVneg("pg3K");
        PinML pinsVpos("pg30K");
        PinML pinsV(pinsVneg + pinsVpos);
        PinML pins(pinsV + pinsI);
        PinML pinsDcl("pg300K");

        if (isDebug) {
           std::cout << "Before TP unload: set hardware values to be different from default state." << std::endl;
        }

        VIConnectPathM1D pmuPathM1D(pins.GetNumPins());
        DigitalConnectPathM1D dclPathM1D(pinsDcl.GetNumPins());

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        readConnectState(pins, pmuPathM1D, UTL_VOID);
        CHECK_EQUAL(VI_TO_DUT, pmuPathM1D);

        DIGITAL.Connect(pinsDcl, DIGITAL_DCL_TO_DUT);
        readConnectState(pinsDcl, UTL_VOID, dclPathM1D);
        CHECK_EQUAL(DIGITAL_DCL_TO_DUT, dclPathM1D);

        DIGITAL.SetLoadMode(pinsDcl, DIGITAL_LD_MODE_RLOAD);
        CHECK_EQUAL(DIGITAL_LD_MODE_RLOAD, DIGITAL.GetLoadMode(pinsDcl)); // read from hardware
        FloatM1D vohM1D(pinsDcl.GetNumPins(), 1.5 V);
        FloatM1D volM1D(pinsDcl.GetNumPins(), 1.0 V);
        DIGITAL.SetVohVol(pinsDcl, vohM1D, volM1D);
        if (isDebug)
            std::cout << "VohPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, vohM1D, DIGITAL.GetVoh(pinsDcl), dclTol));
        if (isDebug)
            std::cout << "VolPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, volM1D, DIGITAL.GetVol(pinsDcl), dclTol));

        FloatM1D iohM1D(pinsDcl.GetNumPins(), -2.0 mA);
        FloatM1D iolM1D(pinsDcl.GetNumPins(), 1.0 mA);
        FloatM1D vrefM1D(pins.GetNumPins(), 3.0 V);
        DIGITAL.SetIohIol(pinsDcl, iohM1D, iolM1D, vrefM1D);
        if (isDebug)
            std::cout << "IohPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, iohM1D, DIGITAL.GetIoh(pinsDcl), dclTol));
        if (isDebug)
            std::cout << "IolPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, iolM1D, DIGITAL.GetIol(pinsDcl), dclTol));
        if (isDebug)
            std::cout << "VrefPinsDcl:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, vrefM1D, DIGITAL.GetVref(pinsDcl), dclTol));

        VI.Force(pinsVneg, VI_FORCE_V, vForceNeg, fvDefRange, MAX_ICLAMP);
        const int numPinsNeg(pinsVneg.GetNumPins());
        FloatM1D fvNegReadM1D(numPinsNeg);
        FloatM1D iClampNegReadM1D(numPinsNeg);
        readPmuVForce(pinsVneg, fvNegReadM1D, iClampNegReadM1D);
        FloatM1D vForceNegM1D(numPinsNeg, vForceNeg);
        if (isDebug)
            std::cout << "FvPinsVneg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, vForceNegM1D, fvNegReadM1D, PE_FV_REF_VAL_LSB));

        FloatM1D iClampNegM1D(numPinsNeg, MAX_ICLAMP);
        if (isDebug)
            std::cout << "IClampPinsVneg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, iClampNegM1D, iClampNegReadM1D, PE_ICLAMP_REF_VAL_LSB));

        VI.Force(pinsVpos, VI_FORCE_V, vForcePos, fvDefRange, MAX_ICLAMP);
        const int numPinsPos(pinsVpos.GetNumPins());
        FloatM1D fvPosReadM1D(numPinsPos);
        FloatM1D iClampPosReadM1D(numPinsPos);
        readPmuVForce(pinsVpos, fvPosReadM1D, iClampPosReadM1D);
        FloatM1D vForcePosM1D(numPinsPos, vForcePos);
        if (isDebug)
            std::cout << "FvPinsVpos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, vForcePosM1D, fvPosReadM1D, PE_FV_REF_VAL_LSB));
        FloatM1D iClampPosM1D(numPinsPos, MAX_ICLAMP);
        if (isDebug)
            std::cout << "IClampPinsVpos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, iClampPosM1D, iClampPosReadM1D, PE_ICLAMP_REF_VAL_LSB));

        VI.Force(pinsI, VI_FORCE_I, iForce, DEF_FI_RANGE, vClampMax, vClampMin);
        const int numPinsI(pinsI.GetNumPins());
        FloatM1D fiReadM1D(numPinsI);
        FloatM1D vClampLoReadM1D(numPinsI);
        FloatM1D vClampHiReadM1D(numPinsI);
        readPmuIForce(pinsI, fiReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        FloatM1D iForceM1D(numPinsI, iForce);
        if (isDebug)
            std::cout << "FiPinsI:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, iForceM1D, fiReadM1D, PE_FI_REF_VAL_LSB));

        FloatM1D vClampMinM1D(numPinsI, vClampMin);
        FloatM1D vClampMaxM1D(numPinsI, vClampMax);
        if (isDebug)
            std::cout << "VClampMinPinsI:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, vClampMinM1D, vClampLoReadM1D, PE_VCL_REF_VAL_LSB));
        if (isDebug)
            std::cout << "VClampMaxPinsI:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, vClampMaxM1D, vClampHiReadM1D, PE_VCH_REF_VAL_LSB));

        VI.StartMeasure(pinsVneg, VI_MEASURE_V, VI_MEASURE_AVERAGE, mvRangeNeg, sample, meadDelay);
        VI.StartMeasure(pinsVpos, VI_MEASURE_V, VI_MEASURE_AVERAGE, mvRangePos, sample, meadDelay);
        VI.StartMeasure(pinsI, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, meadDelay);
        VI.StartMeasure(pinsDcl, VI_MEASURE_V, VI_MEASURE_AVERAGE, mvRangeNeg, sample, meadDelay);

        FloatM1D mvRangeNegM1D(numPinsNeg, mvRangeNeg);
        FloatM1D mvRangeNegReadM1D(numPinsNeg);
        readPmuVrange(pinsVneg, mvRangeNegReadM1D);
        if (isDebug)
            std::cout << "MvRangePinsVneg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, mvRangeNegM1D, mvRangeNegReadM1D, 1e-10));

        FloatM1D mvRangePosM1D(numPinsPos, mvRangePos);
        FloatM1D mvRangePosReadM1D(numPinsPos);
        readPmuVrange(pinsVpos, mvRangePosReadM1D);
        if (isDebug)
            std::cout << "MvRangePinsVpos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, mvRangePosM1D, mvRangePosReadM1D, 1e-10));

        const int numPinsV(pinsV.GetNumPins());
        VI.SetMeasureIRange(pinsV, 400e-6);
        FloatM1D miRangeM1D(numPinsV, 400e-6);
        FloatM1D miRangeReadM1D(numPinsV);
        readPmuIrange(pinsV, miRangeReadM1D);
        if (isDebug)
            std::cout << "MiRangePinsV:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsV, miRangeM1D, miRangeReadM1D, 1e-10));

        // confirm the -1.8V force by measuring voltage
        FloatM1D vMeasNegM1D;
        VI.ReadMeasureAverage(pinsVneg, vMeasNegM1D, vForceNeg);
        if (isDebug)
            std::cout << "MvPinsVneg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, vForceNegM1D, vMeasNegM1D, vTolNeg));

        // confirm the 6V force by measuring voltage
        FloatM1D vMeasPosM1D;
        VI.ReadMeasureAverage(pinsVpos, vMeasPosM1D, vForcePos);
        if (isDebug)
            std::cout << "MvPinsVpos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, vForcePosM1D, vMeasPosM1D, vTolPos));

        // confirm the 3mA force by measuring current
        FloatM1D iMeasM1D;
        VI.ReadMeasureAverage(pinsI, iMeasM1D, iForce);
        if (isDebug)
            std::cout << "MiPinsI:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, iForceM1D, iMeasM1D, iTol));

        // skip this part of automatic test on post unload if the manual enviromnent is set
        if (!isManualPostUnload()) {
            dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD);

            if (isDebug) {
               std::cout << "\nAfter TP unload, verify hardware values in default state." << std::endl;
            }

            readConnectState(pins, pmuPathM1D, UTL_VOID);
            CHECK_EQUAL(VI_DISCONNECTED, pmuPathM1D);

            readConnectState(pinsDcl, UTL_VOID, dclPathM1D);
            CHECK_EQUAL(DIGITAL_ALL_PATHS, dclPathM1D);
            CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pinsDcl)); // read from hardware
            vohM1D = -12.5;
            volM1D = -12.5;
            if (isDebug)
                std::cout << "VohPinsDcl:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsDcl, vohM1D, DIGITAL.GetVoh(pinsDcl), dclTol));
            if (isDebug)
                std::cout << "VolPinsDcl:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsDcl, volM1D, DIGITAL.GetVol(pinsDcl), dclTol));

            iohM1D = 0.0;
            iolM1D = 0.0;
            vrefM1D = 0.0;
            if (isDebug)
                std::cout << "IohPinsDcl:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsDcl, iohM1D, DIGITAL.GetIoh(pinsDcl), dclTol));
            if (isDebug)
                std::cout << "IolPinsDcl:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsDcl, iolM1D, DIGITAL.GetIol(pinsDcl), dclTol));
            if (isDebug)
                std::cout << "VrefPinsDcl:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsDcl, vrefM1D, DIGITAL.GetVref(pinsDcl), dclTol));

            readPmuVForce(pinsVneg, fvNegReadM1D, iClampNegReadM1D);
            vForceNegM1D = 0.0;
            if (isDebug)
                std::cout << "FvPinsVneg:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsVneg, vForceNegM1D, fvNegReadM1D, PE_FV_REF_VAL_LSB));
            // default iClamp in config is changed from 4.096mA to 2mA to reduce power consumption
            iClampNegM1D = DEF_ICLAMP; // 2mA default iclamp
            if (isDebug)
                std::cout << "IClampPinsVneg:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsVneg, iClampNegM1D, iClampNegReadM1D, PE_ICLAMP_REF_VAL_LSB));

            readPmuVForce(pinsVpos, fvPosReadM1D, iClampPosReadM1D);
            vForcePosM1D = 0.0;
            if (isDebug)
                std::cout << "FvPinsVpos:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsVpos, vForcePosM1D, fvPosReadM1D, PE_FV_REF_VAL_LSB));
            // default iClamp in config is changed from 4.096mA to 2mA to reduce power consumption
            iClampPosM1D = DEF_ICLAMP; // 2mA default iclamp
            if (isDebug)
                std::cout << "IClampPinsVpos:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsVpos, iClampPosM1D, iClampPosReadM1D, PE_ICLAMP_REF_VAL_LSB));

            readPmuIForce(pinsI, fiReadM1D, vClampLoReadM1D, vClampHiReadM1D);
            iForceM1D = DEF_CURRENT;
            if (isDebug)
                std::cout << "FiPinsI:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsI, iForceM1D, fiReadM1D, PE_FI_REF_VAL_LSB));

            vClampMinM1D = MIN_VCLAMP_CPM_12p5V;
            vClampMaxM1D = MAX_VCLAMP_CPM_12p5V;
            if (isDebug)
                std::cout << "VClampMinPinsI:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsI, vClampMinM1D, vClampLoReadM1D, PE_VCL_REF_VAL_LSB));
            if (isDebug)
                std::cout << "VClampMaxPinsI:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsI, vClampMaxM1D, vClampHiReadM1D, PE_VCH_REF_VAL_LSB));

            mvRangeNegM1D = mvDefRange;
            readPmuVrange(pinsVneg, mvRangeNegReadM1D);
            CHECK_CLOSE(mvDefRange, mvRangeNegReadM1D, 1e-10);
            if (isDebug)
                std::cout << "MvRangePinsVneg:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsVneg, mvRangeNegM1D, mvRangeNegReadM1D, 1e-10));

            mvRangePosM1D = mvDefRange;
            readPmuVrange(pinsVpos, mvRangePosReadM1D);
            if (isDebug)
                std::cout << "MvRangePinsVpos:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsVpos, mvRangePosM1D, mvRangePosReadM1D, 1e-10));

            miRangeM1D = 4e-3;
            readPmuIrange(pinsV, miRangeReadM1D);
            if (isDebug)
                std::cout << "MiRangePinsV:" << std::endl;
            VERBOSE_CHECK(checkClose(pinsV, miRangeM1D, miRangeReadM1D, 1e-10));
        } else {
            const Core::Resource rsrcVneg(UTL_GetInternalPinML(pinsVneg).GetFilteredTesterBusResource());
            const Core::Resource rsrcVpos(UTL_GetInternalPinML(pinsVpos).GetFilteredTesterBusResource());
            const Core::Resource rsrcI(UTL_GetInternalPinML(pinsI).GetFilteredTesterBusResource());
            const Core::Resource rsrcDcl(UTL_GetInternalPinML(pinsDcl).GetFilteredTesterBusResource());

            std::cout << "After TP unload, scope to verify hardware values in default state on the following channels:" << std::endl;

            std::cout << "pinsVneg channels:";
            for (Core::RsrcItemIter rItr(rsrcVneg); !rItr.atEnd(); ++rItr)
                std::cout << " " << (rItr.getInstrRelativeId() + 1);
            std::cout << std::endl;

            std::cout << "pinsVpos channels:";
            for (Core::RsrcItemIter rItr(rsrcVpos); !rItr.atEnd(); ++rItr)
                std::cout << " " << (rItr.getInstrRelativeId() + 1);
            std::cout << std::endl;

            std::cout << "pinsI channels:";
            for (Core::RsrcItemIter rItr(rsrcI); !rItr.atEnd(); ++rItr)
                std::cout << " " << (rItr.getInstrRelativeId() + 1);
            std::cout << std::endl;

            std::cout << "pinsDcl channels:";
            for (Core::RsrcItemIter rItr(rsrcDcl); !rItr.atEnd(); ++rItr)
                std::cout << " " << (rItr.getInstrRelativeId() + 1);
            std::cout << std::endl;
        }
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

void DoConnectModeVM(int cpmIdx, int rangeIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("ConnectModeVM")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping ConnectModeVM: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (loadboardInterConnectFail) {
        std::cout << "Skipping ConnectModeVM: Loadboard Connection test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaConnectModeVM"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping ConnectModeVM" << endl;
        return;
    }

    // datalog
    TMResultM localResult(TM_PASS);
    TMResultM testResult(TM_PASS);
    DatalogFilterS savedDlogFilter(TestProg.GetDatalogFilter());
    if (savedDlogFilter == DATALOG_FILTER_OFF) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
    }

    IMPORT_UT_CONTEXT();
    {
        PinML pgFnmvForcePins("pgFnmvForce");
        PinML pgFnmvMeasPins("pgFnmvMeas");
        CHECK(pgFnmvForcePins.Valid());
        CHECK(pgFnmvMeasPins.Valid());

        PinML pins = pgFnmvForcePins + pgFnmvMeasPins;
        CHECK(pins.Valid());

        // Force Setup(GX1 ins)
        DIGITAL.Connect(pgFnmvForcePins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetInstrumentMode (pgFnmvForcePins, "GX1:PWRMODE:HIVOLTAGE");

        int num_test_pins(10);

        CHECK_EQUAL(num_test_pins, pgFnmvForcePins.GetNumPins());
        CHECK_EQUAL(num_test_pins, pgFnmvMeasPins.GetNumPins());


        FloatM1D forceV(num_test_pins, 0.0);
        FloatM1D simResult(num_test_pins, 0.0);
        FloatM1D vExpectM1D(num_test_pins, 0.0);
        FloatM1D exp_measV_lo(num_test_pins, 0.0);
        FloatM1D exp_measV_hi(num_test_pins, 0.0);
        double dforceV[] = { -1.0, -0.750, -0.500, -0.250, -0.125, 4.0, 3.750, 3.500, 3.250, 3.125};
        for (int ii = 0; ii <num_test_pins; ++ii) {
            forceV.SetValue(ii, dforceV[ii]);
            simResult.SetValue(ii, dforceV[ii]);
            const double dtol = getPctErr(dforceV[ii]) + fvErr + mvErr;
            exp_measV_lo.SetValue(ii, (dforceV[ii] - dtol));
            exp_measV_hi.SetValue(ii, (dforceV[ii] + dtol));
            vExpectM1D.SetValue(ii, ((dforceV[ii] - dtol) + (dforceV[ii] + dtol)) / 2);

            // with SetMeasureVRange(-2V) in 25V compliance mode, -vforce values will be ~0V
            if (cpmIdx==cpmIdx25V && rangeIdx==0 && ii<5){
                simResult.SetValue(ii, 0.0);
                const double dtol = getPctErr(0.0) + fvErr + mvErr;
                exp_measV_lo.SetValue(ii, (0.0 - dtol));
                exp_measV_hi.SetValue(ii, (0.0 + dtol));
                vExpectM1D.SetValue(ii, ((0.0 - dtol) + (0.0 + dtol)) / 2);
            }
        }

        DIGITAL.SetVih(pgFnmvForcePins, forceV);
        DIGITAL.SetDriveMode(pgFnmvForcePins, DIGITAL_DRV_MODE_HIGH);
        TIME.Wait(1e-3); // wait 1ms for GX1 settling delay

        VI.Initialize(pgFnmvMeasPins);
        VI.SetTimeout(1.0); // 1 sec

        // Invalid measure value
        VI.SetInvalidMeasureValue(pgFnmvMeasPins, 2e32);
        VI.SetMeasureSamples(pgFnmvMeasPins, 100);
        // low/high precision: for high precision, 12.5V will be promoted to 25V in the 25V compliance mode.
        // Note: cannot use 6.25V range since some measured values can be negative in this test.
        double const dVRange((cpmIdx==cpmIdx25V && rangeIdx==1) ? -2.0 : 12.5);
        VI.SetMeasureVRange(pgFnmvMeasPins, dVRange);

        VI.Connect(pgFnmvMeasPins, VI_TO_DUT, VI_MODE_VM);

        VI.ClearMeasurements (pgFnmvMeasPins);
        FloatM1D MeasResult(num_test_pins, 0.0);
        VI.MeasureVAverage(pgFnmvMeasPins, MeasResult, forceV);
        if (isSim())
            MeasResult = vExpectM1D;
        localResult = DLOG.Value(pgFnmvMeasPins, MeasResult, exp_measV_lo, exp_measV_hi, "V", "MeasV", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, false);
        if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
            DLOG.Value(pgFnmvMeasPins, MeasResult, exp_measV_lo, exp_measV_hi, "V", "MeasV", UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, true);

        VI.Disconnect(pgFnmvMeasPins);
        DIGITAL.Disconnect(pgFnmvForcePins, DIGITAL_DCL_TO_DUT);
        testResult = DLOG.AccumulateResults(testResult, localResult);
        CHECK(localResult == TM_PASS);
    }
    TestProg.SetDatalogFilter(savedDlogFilter);
} // DoConnectModeVM

void DoSequenceFVMV(int cpmIdx)
{
    if (isSim())
        return; // not supported in simulator

    bool const isDebug(getDbgEnv().count(std::string("SequenceFVMV")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping SequenceFVMV: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (resistorCalFail) {
        std::cout << "Skipping SequenceFVMV: Resistor calibration test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaSequenceFVMV"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping SequenceFVMV" << endl;
        return;
    }
    enum { forceSize = 7 };

    // TODO: put back these lines and remove the next two lines when FW supports power consumption
    //const double vForces       [cpmSize][forceSize] = {{ 12.0,  4.0,  1.2,   0.0,   -1.2, -4.0,  -12.0 },
    //                                                   { 24.0,  10.0, 1.0,   0.0,   -0.5, -1.0,  -1.8  }};
    const double vForces       [cpmSize][forceSize] = {{ 6.0,   4.0,  0.6,   0.0,   -0.6, -4.0,  -6.0  },
                                                       { 6.0,   5.0,  0.6,   0.0,   -0.5, -1.0,  -1.8  }};
    const double mvRanges      [cpmSize][forceSize] = {{ 12.2,  6.5,  4.6,   9.0,    7.0,  8.0,   12.4 },
                                                       { 24.2,  15.5, 2.1,   1.9,   -1.1, -1.8,  -1.9  }};
    const double mvRangesChange[cpmSize][forceSize] = {{ 12.4,  6.9,  5.0,   7.0,    7.5,  6.26,  12.1 },
                                                       { 24.4,  5.0,  2.0,   3.5,   -1.3, -1.5,  -1.8  }};
    const double mvRangesExpect[cpmSize][forceSize] = {{ 12.5,  12.5, 6.25,  12.5,   12.5, 12.5,  12.5 },
                                                       { 25.0,  25.0, 25.0,  25.0,  -2.0, -2.0,  -2.0  }};
    const int    samples                [forceSize] =  { 4,     256,  1,     128,    129,  10,    32   };
    const int    samplesChange          [forceSize] =  { 8,     128,  512,   64,     127,  20,    16   };
    const int    avgCounts              [forceSize] =  { 16,    128,  64,    32,     20,   13,    2    };
    const double measDelays             [forceSize] =  { 6e-6,  9e-6, 8e-6,  8e-6,   7e-6, 8e-6,  5e-6 };
    const char* fvmvPgs[cpmSize][forceSize] = {
        {
        "pg3K+pg30K+pg300K",
        "pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg3K+pg30K+pg300K",
        "pg3K+pg30K+pg300K"},
        {
        "pg30K+pg300K",
        "pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg300+pg3K+pg30K+pg300K",
        "pg3K+pg30K+pg300K",
        "pg3K+pg30K+pg300K"}};

    const double fvDefRanges[cpmSize] = { 12.5, 25.0 };
    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        VI.SetTimeout(0.5); // 0.5 sec

        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        for (int methodIdx = 0; methodIdx < methodSize; ++methodIdx) {
            MEASURE_METHOD const measMethod(measMethods[methodIdx]);
            VI.SetMeasureMethod(measMethod);

            for (int modeIdx(0); modeIdx < modeSize; ++modeIdx) {
                VI_MEASURE_MODE const measMode(measModes[modeIdx]);

                for (int forceIdx = 0; forceIdx < forceSize; ++forceIdx) {
                    const PinML fvmvPins(fvmvPgs[cpmIdx][forceIdx]);
                    const double vForce(vForces[cpmIdx][forceIdx]);
                    const double mvRange(mvRanges[cpmIdx][forceIdx]);
                    const double mvRangeChange(mvRangesChange[cpmIdx][forceIdx]);
                    const double mvRangeExpect(mvRangesExpect[cpmIdx][forceIdx]);
                    const int sample(samples[forceIdx]);
                    const int sampleChange(samplesChange[forceIdx]);
                    const int avgCount(avgCounts[forceIdx]);
                    const double measDelay(measDelays[forceIdx]); // in sec
                    const double vExpect(isSim() ? 0.0 : vForce);
                    double tolerance(getPctErr(vForce) + fvErr + mvErr);
                    if (tolerance < zeroVTol)
                        tolerance = zeroVTol;
                    int const countExpect(measMode == VI_MEASURE_AVERAGE ? 1 : sample);
                    const int numPins(fvmvPins.GetNumPins());

                    SEQ.DeleteAll();

                    // start recording
                    SEQ.BeginRecording("SequenceFVMV");

                    // Initialize imeasure range to max range
                    VI.SetMeasureIRange(pins, MAX_MI_RANGE);

                    VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
                    VI.Disconnect(pins);

                    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

                    // Clamp/Force setup
                    VI.Force(fvmvPins, VI_FORCE_V, vForce, fvDefRange, MAX_ICLAMP);

                    FloatM1D utlVoidM1D(numPins);
                    utlVoidM1D = UTL_VOID;
                    FloatM1D resultM1D;
                    FloatM1D resultM1DChange;
                    FloatM1D expectM1D(numPins);
                    expectM1D = vExpect;
                    FloatM2D utlVoidM2D(numPins);
                    utlVoidM2D = UTL_VOID;
                    FloatM2D resultM2D;
                    FloatM2D resultM2DChange;
                    FloatM2D expectM2D(numPins, sample, vExpect);
                    FloatM2D expectM2DChange(numPins, sampleChange, vExpect);
                    UnsignedM1D unsignedResults;

                    VI.SetSamplesAverageCount(fvmvPins, avgCount);

                    // start measure
                    VI.StartMeasure(
                        fvmvPins,
                        VI_MEASURE_V,
                        measMode,
                        mvRange,
                        sample,
                        measDelay);
                    SEQ.Wait(measDelay * (sample+1) * 1.1);

                    VI.ForceV(pins, 0.0);
                    VI.Disconnect(pins);

                    // end recording
                    SEQ.EndRecording();

                    // play back the sequencer
                    SEQ.Start("SequenceFVMV");
                    if (SEQ.Wait()) {
                        SEQ.Stop();
                    }

                    CHECK_EQUAL(mvRangeExpect, VI.GetMeasureVRange(fvmvPins));
                    FloatM1D mvRangeReadM1D(numPins);
                    readPmuVrange(fvmvPins, mvRangeReadM1D);
                    CHECK_CLOSE(mvRangeExpect, mvRangeReadM1D, 1e-10);

                    // read measure
                    VI.ReadMeasureCount(fvmvPins, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(countExpect, unsignedResults);
                    if (measMode == VI_MEASURE_AVERAGE) {
                        VI.ReadMeasureAverage(fvmvPins, resultM1D, utlVoidM1D);
                        VERBOSE_CHECK(checkClose(fvmvPins, expectM1D, resultM1D, tolerance));
                    } else {
                        VI.ReadMeasureSamples(fvmvPins, resultM2D, utlVoidM2D);
                        VERBOSE_CHECK(checkClose(fvmvPins, expectM2D, resultM2D, tolerance));
                    }
                }
            }
        }
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// Force current, measure current and voltage to confirm the voltage drop across the resistor.
// The prime current is a current to cause a turn-on if it was cut off previously or the first FI.
// Move the prime currents from high to low until the prime current cannot turn on anymore to determine the lowest prime current.
// The test current is low current to cause a cutoff. Keep the test currents constant and low. The test current should cause the cutoff if there is cutoff.
// The accurate current is used to determine if it has been cut off. If the current is measured accurately, there is no cutoff.
// Note: If there is a cutoff, the accurate current will not cause to turn on and the measured current is still bad.
void DoPrimeFIMIMV(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("PrimeFIMIMV")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping PrimeFIMIMV: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }

    enum { resSize = 3, signSize = 2, forceSize =  42 };
    // prm = prime current, test = test current, acc = accurate current
    const double iForces[cpmSize][resSize][signSize][forceSize] = {
        { // 12.5V
        { //   300 Ohms
        { //     pos
        //prm     test    test    acc     prm     test    test   acc     prm     test    test   acc     prm     test    test    acc     prm     test    test   acc     prm     acc
          3e-3,   0.5e-6, 1e-6,   200e-6, 1.1e-3, 0.5e-6, 1e-6,  200e-6, 500e-6, 0.5e-6, 1e-6,  200e-6, 250e-6, 0.5e-6, 1e-6,   200e-6, 100e-6, 0.5e-6, 1e-6,  200e-6,
          50e-6,  0.5e-6, 1e-6,   200e-6, 20e-6,  0.5e-6, 1e-6,  200e-6, 10e-6,  0.5e-6, 1e-6,  200e-6, 3e-6,   0.5e-6, 1e-6,   200e-6, 1.5e-6, 0.5e-6, 1e-6,  200e-6, 3e-3,   200e-6
        },
        { //     neg
        //prm     test    test    acc     prm     test    test   acc     prm     test    test   acc     prm     test    test    acc     prm     test    test   acc     prm     acc
         -3e-3,  -0.5e-6,-1e-6,  -200e-6,-1.1e-3,-0.5e-6,-1e-6, -200e-6,-500e-6,-0.5e-6,-1e-6, -200e-6,-250e-6,-0.5e-6,-1e-6,  -200e-6,-100e-6,-0.5e-6,-1e-6, -200e-6,
         -50e-6, -0.5e-6,-1e-6,  -200e-6,-20e-6, -0.5e-6,-1e-6, -200e-6,-10e-6, -0.5e-6,-1e-6, -200e-6,-3e-6,  -0.5e-6,-1e-6,  -200e-6,-1.5e-6,-0.5e-6,-1e-6, -200e-6,-3e-3,  -200e-6
        }
        },
        { //   3 KOhms
        { //     pos
        //prm     test    test    acc     prm     test    test   acc     prm     test    test   acc     prm     test    test    acc     prm     test    test   acc     prm     acc
          3e-3,   0.5e-6, 1e-6,   200e-6, 1.1e-3, 0.5e-6, 1e-6,  200e-6, 500e-6, 0.5e-6, 1e-6,  200e-6, 250e-6, 0.5e-6, 1e-6,   200e-6, 100e-6, 0.5e-6, 1e-6,  200e-6,
          50e-6,  0.5e-6, 1e-6,   200e-6, 20e-6,  0.5e-6, 1e-6,  200e-6, 10e-6,  0.5e-6, 1e-6,  200e-6, 3e-6,   0.5e-6, 1e-6,   200e-6, 1.5e-6, 0.5e-6, 1e-6,  200e-6, 3e-3,   200e-6
        },
        { //     neg
        //prm     test    test    acc     prm     test    test   acc     prm     test    test   acc     prm     test    test    acc     prm     test    test   acc     prm     acc
         -3e-3,  -0.5e-6,-1e-6,  -200e-6,-1.1e-3,-0.5e-6,-1e-6, -200e-6,-500e-6,-0.5e-6,-1e-6, -200e-6,-250e-6,-0.5e-6,-1e-6,  -200e-6,-100e-6,-0.5e-6,-1e-6, -200e-6,
         -50e-6, -0.5e-6,-1e-6,  -200e-6,-20e-6, -0.5e-6,-1e-6, -200e-6,-10e-6, -0.5e-6,-1e-6, -200e-6,-3e-6,  -0.5e-6,-1e-6,  -200e-6,-1.5e-6,-0.5e-6,-1e-6, -200e-6,-3e-3,  -200e-6
        }
        },
        { //   30 KOhms
        { //     pos
        //prm     test    test    acc     prm     test    test   acc     prm     test    test   acc     prm     test    test    acc     prm     test    test   acc     prm     acc
          400e-6, 0.5e-6, 1e-6,   200e-6, 300e-6, 0.5e-6, 1e-6,  200e-6, 150e-6, 0.5e-6, 1e-6,  200e-6, 100e-6, 0.5e-6, 1e-6,   200e-6, 50e-6,  0.5e-6, 1e-6,  200e-6,
          30e-6,  0.5e-6, 1e-6,   200e-6, 15e-6,  0.5e-6, 1e-6,  200e-6, 10e-6,  0.5e-6, 1e-6,  200e-6, 3e-6,   0.5e-6, 1e-6,   200e-6, 1.5e-6, 0.5e-6, 1e-6,  200e-6, 3e-3,   200e-6
        },
        { //     neg
        //prm     test    test    acc     prm     test    test   acc     prm     test    test   acc     prm     test    test    acc     prm     test    test   acc     prm     acc
         -400e-6,-0.5e-6,-1e-6,  -200e-6,-300e-6,-0.5e-6,-1e-6, -200e-6,-150e-6,-0.5e-6,-1e-6, -200e-6,-100e-6,-0.5e-6,-1e-6,  -200e-6,-50e-6, -0.5e-6,-1e-6, -200e-6,
         -30e-6, -0.5e-6,-1e-6,  -200e-6,-15e-6, -0.5e-6,-1e-6, -200e-6,-10e-6, -0.5e-6,-1e-6, -200e-6,-3e-6,  -0.5e-6,-1e-6,  -200e-6,-1.5e-6,-0.5e-6,-1e-6, -200e-6,-3e-3,  -200e-6
        }
        }
        },
        { // 25V
        { //   300 Ohms
        { //     pos
        //prm     test    test    acc     prm     test    test   acc     prm     test    test   acc     prm     test    test    acc     prm     test    test   acc     prm     acc
          3e-3,   0.5e-6, 1e-6,   200e-6, 1.1e-3, 0.5e-6, 1e-6,  200e-6, 500e-6, 0.5e-6, 1e-6,  200e-6, 250e-6, 0.5e-6, 1e-6,   200e-6, 100e-6, 0.5e-6, 1e-6,  200e-6,
          50e-6,  0.5e-6, 1e-6,   200e-6, 20e-6,  0.5e-6, 1e-6,  200e-6, 10e-6,  0.5e-6, 1e-6,  200e-6, 3e-6,   0.5e-6, 1e-6,   200e-6, 1.5e-6, 0.5e-6, 1e-6,  200e-6, 3e-3,   200e-6
        },
        { //     neg
        //prm     test    test    acc     prm     test    test   acc     prm     test    test   acc     prm     test    test    acc     prm     test    test   acc     prm     acc
         -2e-3,  -0.5e-6,-1e-6,  -200e-6,-1e-3,  -0.5e-6,-1e-6, -200e-6,-500e-6,-0.5e-6,-1e-6, -200e-6,-250e-6,-0.5e-6,-1e-6,  -200e-6,-125e-6,-0.5e-6,-1e-6, -200e-6,
         -62e-6, -0.5e-6,-1e-6,  -200e-6,-32e-6, -0.5e-6,-1e-6, -200e-6,-16e-6, -0.5e-6,-1e-6, -200e-6,-3e-6,  -0.5e-6,-1e-6,  -200e-6,-1.5e-6,-0.5e-6,-1e-6, -200e-6,-2e-3,  -200e-6
        }
        },
        { //   3 KOhms
        { //     pos
        //prm     test    test    acc     prm     test    test   acc     prm     test    test   acc     prm     test    test    acc     prm     test    test   acc     prm     acc
          3e-3,   0.5e-6, 1e-6,   200e-6, 1.1e-3, 0.5e-6, 1e-6,  200e-6, 500e-6, 0.5e-6, 1e-6,  200e-6, 250e-6, 0.5e-6, 1e-6,   200e-6, 100e-6, 0.5e-6, 1e-6,  200e-6,
          50e-6,  0.5e-6, 1e-6,   200e-6, 20e-6,  0.5e-6, 1e-6,  200e-6, 10e-6,  0.5e-6, 1e-6,  200e-6, 3e-6,   0.5e-6, 1e-6,   200e-6, 1.5e-6, 0.5e-6, 1e-6,  200e-6, 3e-3,   200e-6
        },
        { //     neg
        //prm     test    test    acc     prm     test    test   acc     prm     test    test   acc     prm     test    test    acc     prm     test    test   acc     prm     acc
         -600e-6,-0.5e-6,-1e-6,  -200e-6,-300e-6,-0.5e-6,-1e-6, -200e-6,-150e-6,-0.5e-6,-1e-6, -200e-6,-100e-6,-0.5e-6,-1e-6,  -200e-6,-50e-6, -0.5e-6,-1e-6, -200e-6,
         -25e-6, -0.5e-6,-1e-6,  -200e-6,-15e-6, -0.5e-6,-1e-6, -200e-6,-10e-6, -0.5e-6,-1e-6, -200e-6,-3e-6,  -0.5e-6,-1e-6,  -200e-6,-1.5e-6,-0.5e-6,-1e-6, -200e-6,-600e-6,-200e-6
        }
        },
        { //   30 KOhms
        { //     pos
        //prm     test    test    acc     prm     test    test   acc     prm     test    test   acc     prm     test    test    acc     prm     test    test   acc     prm     acc
          800e-6, 0.5e-6, 1e-6,   200e-6, 400e-6, 0.5e-6, 1e-6,  200e-6, 100e-6, 0.5e-6, 1e-6,  200e-6, 50e-6,  0.5e-6, 1e-6,   200e-6, 30e-6,  0.5e-6, 1e-6,  200e-6,
          20e-6,  0.5e-6, 1e-6,   200e-6, 10e-6,  0.5e-6, 1e-6,  200e-6, 5e-6,   0.5e-6, 1e-6,  200e-6, 3e-6,   0.5e-6, 1e-6,   200e-6, 1.5e-6, 0.5e-6, 1e-6,  200e-6, 800e-6, 200e-6
        },
        { //     neg
        //prm     test    test    acc     prm     test    test   acc     prm     test    test   acc     prm     test    test    acc     prm     test    test   acc     prm     acc
         -60e-6, -0.5e-6,-1e-6,  -50e-6, -40e-6, -0.5e-6,-1e-6, -50e-6, -20e-6, -0.5e-6,-1e-6, -50e-6, -10e-6, -0.5e-6,-1e-6,  -50e-6, -8e-6,  -0.5e-6,-1e-6, -50e-6,
         -7e-6,  -0.5e-6,-1e-6,  -50e-6, -6e-6,  -0.5e-6,-1e-6, -50e-6, -5e-6,  -0.5e-6,-1e-6, -50e-6, -3e-6,  -0.5e-6,-1e-6,  -50e-6, -1.5e-6,-0.5e-6,-1e-6, -50e-6, -60e-6, -50e-6
        }
        }
        }
        };
    const std::string actions[forceSize] =
        {"prm",  "test", "test", "acc",  "prm",  "test", "test","acc",  "prm",  "test", "test","acc",  "prm",  "test", "test", "acc",  "prm",  "test", "test","acc",
         "prm",  "test", "test", "acc",  "prm",  "test", "test","acc",  "prm",  "test", "test","acc",  "prm",  "test", "test", "acc",  "prm",  "test", "test","acc",  "prm",  "acc"};

    const int sample(256);
    const double measDelay(10e-6);
    const double miRange(4e-3);

    const double fvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double mvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double vClampsMax [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin [cpmSize] = { -12.5, -2.0  };

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double mvDefRange(mvDefRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        VI.SetMeasureMethod(MEASURE_PARALLEL);

        // Initialize imeasure range to max range
        VI.SetMeasureIRange(pins, MAX_MI_RANGE);

        VI.SetMeasureVRange(pins, mvDefRange);

        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Disconnect(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            const int numPins(pins.GetNumPins());
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pins, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        }

        for (int resIdx = 0; resIdx < resSize; ++resIdx) {
            const PinML fimvPins(sqaResPgs[resIdx]);
            const int numPins(fimvPins.GetNumPins());
            const FloatM1D & vZeroRefM1D(vZeroRefM1Ds[cpmIdx][resIdx]);
            const FloatM1D & resistorM1D(resistorM1Ds[cpmIdx][resIdx]);

            for (int signIdx(0); signIdx < signSize; ++signIdx) {
                double const sign(signIdx == 0 ? 1.0 : -1.0);
                const double mvRange((sign < 0.0 && cpm == COMPLIANCE_MODE_25V) ? MV_RANGE_n2V : mvDefRange);

                for (int forceIdx = 0; forceIdx < forceSize; ++forceIdx) {
                    const double iForce(iForces[cpmIdx][resIdx][signIdx][forceIdx]);
                    const std::string action(actions[forceIdx]);

                    FloatM1D utlVoidM1D(numPins);
                    utlVoidM1D = UTL_VOID;
                    FloatM1D iMeasM1D(numPins, 0.0);
                    FloatM1D vExpectM1D(numPins, 0.0);
                    FloatM1D iExpectM1D(numPins, 0.0);
                    if (!isSim()) {
                        iExpectM1D = iForce;
                    }

                    const double miErr(getMiErr(iForce));
                    const double iTolerance(getPctErr(iForce) + fiErr + miErr);

                    FloatM1D vMeasM1D;
                    UnsignedM1D unsignedResults;
                    FloatM1D vTolM1D(numPins);

                    if (isDebug)
                    {
                        std::cout << "PrimeFIMIMV:"
                            << ", cpm="      << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                            << ", action="   << action
                            << ", forceIdx=" << forceIdx
                            << ", iForce="   << iForce    << "A"
                            << ", miRange="  << miRange   << "A"
                            << ", mvRange="  << mvRange   << "V"
                            << ", sample="   << sample
                            << ", measDelay="<< measDelay << "sec"
                            << std::endl;
                        for (int i = 0; i < numPins; ++i) {
                            std::cout << "pin=" << fimvPins[i];
                            for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                                SITE const site(*sItr);
                                std::cout << ", site=" << site
                                    << ", iExpect=" << iExpectM1D[site][i]  << "A"
                                    << ", Res="     << resistorM1D[site][i] << " Ohms"
                                    << ", vExp="    << vExpectM1D[site][i]  << "V";
                            }
                            std::cout  << std::endl;
                        }
                    }

                    // Clamp/Force setup
                    VI.Force(fimvPins, VI_FORCE_I, iForce, DEF_FI_RANGE, vClampMax, vClampMin);
                    Breakpoint("PrimeFIMIMV: after force current");

                    if (isDebug) {
                        FloatM1D iForceReadM1D(numPins);
                        FloatM1D vClampLoReadM1D(numPins);
                        FloatM1D vClampHiReadM1D(numPins);
                        readPmuIForce(fimvPins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
                        CHECK_CLOSE(iForce, iForceReadM1D, PE_FI_REF_VAL_LSB);

                        CHECK_CLOSE(vClampMin, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
                        CHECK_CLOSE(vClampMax, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);
                    }
                    Breakpoint("PrimeFIMIMV: before start current measure");
                    // start a current measure
                    VI.StartMeasure(
                        fimvPins,
                        VI_MEASURE_I,
                        VI_MEASURE_AVERAGE,
                        miRange,
                        sample,
                        measDelay);
                    CHECK_EQUAL(false, VI.Wait(fimvPins));
                    Breakpoint("PrimeFIMIMV: after start current measure");
                    VI.ReadMeasureAverage(fimvPins, iMeasM1D, utlVoidM1D);
                    VERBOSE_CHECK(checkClose(fimvPins, iExpectM1D, iMeasM1D, iTolerance));

                    if (!isSim()) {
                        // Formulas:
                        // FIMV in R,     Target_V =MI*R_meas,   Error terms = MI_err*R_meas  + MV_err
                        // MaxLim=Target_V + (Target_V*Pct_err) + ( MI_err*R_meas) + MV_err
                        // MinLim=Target_V - (Target_V*Pct_err) - ( MI_err*R_meas) - MV_err
                        // vTolerance = (abs(Target_V)*Pct_err) + ( MI_err*R_meas) + MV_err

                        //vExpectM1D = (iMeasM1D * resistorM1D);
                        vExpectM1D = (iExpectM1D * resistorM1D);

                        for ( SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr ) {
                            SITE const site(*sItr);
                            for (int i(0); i < numPins; ++i) {
                                vTolM1D[site][i] = getPctErr(vExpectM1D[site][i]) + fiErr*resistorM1D[site][i] + mvErr;
                            }
                        }
                    }

                    // start measure
                    VI.StartMeasure(
                        fimvPins,
                        VI_MEASURE_V,
                        VI_MEASURE_AVERAGE,
                        mvRange,
                        sample,
                        measDelay);
                    CHECK_EQUAL(false, VI.Wait(fimvPins));
                    Breakpoint("PrimeFIMIMV: after start voltage measure");
                    CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(fimvPins));

                    if (isDebug) {
                        FloatM1D mvRangeReadM1D(numPins);
                        readPmuVrange(fimvPins, mvRangeReadM1D);
                        CHECK_CLOSE(mvRange, mvRangeReadM1D, 1e-10);
                    }

                    // read measure
                    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(fimvPins));
                    VI.ReadMeasureCount(fimvPins, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(1, unsignedResults);
                    VI.ReadMeasureAverage(fimvPins, vMeasM1D, utlVoidM1D);
                    VERBOSE_CHECK(checkClose(fimvPins, vExpectM1D, vMeasM1D, vTolM1D));
                }
            }
        }
        VI.ForceI(pins, 0.0);
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// Force current, measure current and then voltage to confirm the voltage drop across resistor.
// The prime current is a high current and used to turn on if there is a cutoff. Keep the prime current constant for the cutoff test.
// The test currents are used to determine if they cause a cutoff. Move the test currents from high to low until they cause a cutoff.
// The accurate current is used to determine if it has been cut off. If the current is measured accurately, there is no cutoff.
// Note: If there is a cutoff, the accurate current will not cause to turn on and the measured current is still bad.
void DoCutoffFIMIMV(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("CutoffFIMIMV")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping CutoffFIMIMV: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }

    enum { resSize = 3, signSize = 2, forceSize =  42 };
    // prm = prime current, test = test current, acc = accurate current
    const double iForces[cpmSize][resSize][signSize][forceSize] = {
        { // 12.5V
        { //   300 Ohms
        { //     pos
        //prm     test    test    acc     prm     test   test    acc     prm     test   test    acc     prm     test   test     acc     prm     test    test   acc     prm     acc
          3e-3,   100e-6, 101e-6, 200e-6, 3e-3,   80e-6, 81e-6,  200e-6, 3e-3,   70e-6, 71e-6,  200e-6, 3e-3,   60e-6, 61e-6,   200e-6, 3e-3,   50e-6,  51e-6, 200e-6,
          3e-3,   40e-6,  41e-6,  200e-6, 3e-3,   20e-6, 21e-6,  200e-6, 3e-3,   10e-6, 11e-6,  200e-6, 3e-3,   3e-6,  2e-6,    200e-6, 3e-3,   0.5e-6, 1e-6,  200e-6, 3e-3,   200e-6
        },
        { //     neg
        //prm     test    test    acc     prm     test   test    acc     prm     test   test    acc     prm     test   test     acc     prm     test    test   acc     prm     acc
         -3e-3,  -100e-6,-101e-6,-200e-6,-3e-3,  -80e-6,-81e-6, -200e-6,-3e-3,  -70e-6,-71e-6, -200e-6,-3e-3,  -60e-6,-61e-6,  -200e-6,-3e-3,  -50e-6, -51e-6,-200e-6,
         -3e-3,  -40e-6, -41e-6, -200e-6,-3e-3,  -20e-6,-21e-6, -200e-6,-3e-3,  -10e-6,-11e-6, -200e-6,-3e-3,  -3e-6, -2e-6,   -200e-6,-3e-3,  -0.5e-6,-1e-6, -200e-6,-3e-3,  -200e-6
        }
        },
        { //   3 KOhms
        { //     pos
        //prm     test    test    acc     prm     test   test    acc     prm     test   test    acc     prm     test   test     acc     prm     test    test   acc     prm     acc
          3e-3,   100e-6, 101e-6, 200e-6, 3e-3,   80e-6, 81e-6,  200e-6, 3e-3,   70e-6, 71e-6,  200e-6, 3e-3,   60e-6, 61e-6,   200e-6, 3e-3,   50e-6,  51e-6, 200e-6,
          3e-3,   40e-6,  41e-6,  200e-6, 3e-3,   20e-6, 21e-6,  200e-6, 3e-3,   10e-6, 11e-6,  200e-6, 3e-3,   3e-6,  2e-6,    200e-6, 3e-3,   0.5e-6, 1e-6,  200e-6, 3e-3,   200e-6
        },
        { //     neg
        //prm     test    test    acc     prm     test   test    acc     prm     test   test    acc     prm     test   test     acc     prm     test    test   acc     prm     acc
         -3e-3,  -100e-6,-101e-6,-200e-6,-3e-3,  -80e-6,-81e-6, -200e-6,-3e-3,  -70e-6,-71e-6, -200e-6,-3e-3,  -60e-6,-61e-6,  -200e-6,-3e-3,  -50e-6, -51e-6,-200e-6,
         -3e-3,  -40e-6, -41e-6, -200e-6,-3e-3,  -20e-6,-21e-6, -200e-6,-3e-3,  -10e-6,-11e-6, -200e-6,-3e-3,  -3e-6, -2e-6,   -200e-6,-3e-3,  -0.5e-6,-1e-6, -200e-6,-3e-3,  -200e-6
        }
        },
        { //   30 KOhms
        { //     pos
        //prm     test    test    acc     prm     test   test    acc     prm     test   test    acc     prm     test   test     acc     prm     test    test   acc     prm     acc
          400e-6, 100e-6, 101e-6, 200e-6, 400e-6, 80e-6, 81e-6,  200e-6, 400e-6, 70e-6, 71e-6,  200e-6, 400e-6, 60e-6, 61e-6,   200e-6, 400e-6, 50e-6,  51e-6, 200e-6,
          400e-6, 40e-6,  41e-6,  200e-6, 400e-6, 20e-6, 21e-6,  200e-6, 400e-6, 10e-6, 11e-6,  200e-6, 400e-6, 3e-6,  2e-6,    200e-6, 400e-6, 0.5e-6, 1e-6,  200e-6, 400e-6, 200e-6
        },
        { //     neg
        //prm     test    test    acc     prm     test   test    acc     prm     test   test    acc     prm     test   test     acc     prm     test    test   acc     prm     acc
         -400e-6,-100e-6,-101e-6,-200e-6,-400e-6,-80e-6,-81e-6, -200e-6,-400e-6,-70e-6,-71e-6, -200e-6,-400e-6,-60e-6,-61e-6,  -200e-6,-400e-6,-50e-6, -51e-6,-200e-6,
         -400e-6,-40e-6, -41e-6, -200e-6,-400e-6,-20e-6,-21e-6, -200e-6,-400e-6,-10e-6,-11e-6, -200e-6,-400e-6,-3e-6, -2e-6,   -200e-6,-400e-6,-0.5e-6,-1e-6, -200e-6,-400e-6,-200e-6
        }
        }
        },
        { // 25V
        { //   300 Ohms
        { //     pos
        //prm     test    test    acc     prm     test   test    acc     prm     test   test    acc     prm     test    test    acc     prm     test    test   acc     prm     acc
          3e-3,   100e-6, 101e-6, 200e-6, 3e-3,   80e-6, 81e-6,  200e-6, 3e-3,   70e-6, 71e-6,  200e-6, 3e-3,   60e-6,  61e-6,  200e-6, 3e-3,   50e-6,  51e-6, 200e-6,
          3e-3,   40e-6,  41e-6,  200e-6, 3e-3,   20e-6, 21e-6,  200e-6, 3e-3,   10e-6, 11e-6,  200e-6, 3e-3,   3e-6,   2e-6,   200e-6, 3e-3,   0.5e-6, 1e-6,  200e-6, 3e-3,   200e-6
        },
        { //     neg
        //prm     test    test    acc     prm     test   test    acc     prm     test   test    acc     prm     test    test    acc     prm     test    test   acc     prm     acc
         -2e-3,  -100e-6,-101e-6,-200e-6,-2e-3,  -80e-6,-81e-6, -200e-6,-2e-3,  -70e-6,-71e-6, -200e-6,-2e-3,  -60e-6, -61e-6, -200e-6,-2e-3,  -50e-6, -51e-6,-200e-6,
         -2e-3,  -40e-6, -41e-6, -200e-6,-2e-3,  -20e-6,-21e-6, -200e-6,-2e-3,  -10e-6,-11e-6, -200e-6,-2e-3,  -1.5e-6,-2e-6,  -200e-6,-2e-3,  -0.5e-6,-1e-6, -200e-6,-2e-3,  -200e-6
        }
        },
        { //   3 KOhms
        { //     pos
        //prm     test    test    acc     prm     test   test    acc     prm     test   test    acc     prm     test    test    acc     prm     test    test   acc     prm     acc
          3e-3,   100e-6, 101e-6, 200e-6, 3e-3,   80e-6, 81e-6,  200e-6, 3e-3,   70e-6, 71e-6,  200e-6, 3e-3,   60e-6,  61e-6,  200e-6, 3e-3,   50e-6,  51e-6, 200e-6,
          3e-3,   40e-6,  41e-6,  200e-6, 3e-3,   20e-6, 21e-6,  200e-6, 3e-3,   10e-6, 11e-6,  200e-6, 3e-3,   3e-6,   2e-6,   200e-6, 3e-3,   0.5e-6, 1e-6,  200e-6, 3e-3,   200e-6
        },
        { //     neg
        //prm     test    test    acc     prm     test   test    acc     prm     test   test    acc     prm     test    test    acc     prm     test    test   acc     prm     acc
         -600e-6,-100e-6,-101e-6,-200e-6,-600e-6,-80e-6,-81e-6, -200e-6,-600e-6,-70e-6,-71e-6, -200e-6,-600e-6,-60e-6, -61e-6, -200e-6,-600e-6,-50e-6, -51e-6,-200e-6,
         -600e-6,-40e-6, -41e-6, -200e-6,-600e-6,-20e-6,-21e-6, -200e-6,-600e-6,-10e-6,-11e-6, -200e-6,-600e-6,-1.5e-6,-2e-6,  -200e-6,-600e-6,-0.5e-6,-1e-6, -200e-6,-600e-6,-200e-6
        }
        },
        { //   30 KOhms
        { //     pos
        //prm     test    test    acc     prm     test   test    acc     prm     test   test    acc     prm     test    test    acc     prm     test    test   acc     prm     acc
          800e-6, 100e-6, 101e-6, 200e-6, 800e-6, 80e-6, 81e-6,  200e-6, 800e-6, 70e-6, 71e-6,  200e-6, 800e-6, 60e-6,  61e-6,  200e-6, 800e-6, 50e-6,  51e-6, 200e-6,
          800e-6, 40e-6,  41e-6,  200e-6, 800e-6, 20e-6, 21e-6,  200e-6, 800e-6, 10e-6, 11e-6,  200e-6, 800e-6, 3e-6,   2e-6,   200e-6, 800e-6, 0.5e-6, 1e-6,  200e-6, 800e-6, 200e-6
        },
        { //     neg
        //prm     test    test    acc     prm     test   test    acc     prm     test   test    acc     prm     test    test    acc     prm     test    test   acc     prm     acc
         -60e-6, -40e-6, -41e-6, -50e-6, -60e-6, -30e-6,-31e-6, -50e-6, -60e-6, -20e-6,-21e-6, -50e-6, -60e-6, -15e-6, -16e-6, -50e-6, -60e-6, -10e-6, -11e-6,-50e-6,
         -60e-6, -7e-6,  -8e-6,  -50e-6, -60e-6, -5e-6, -6e-6,  -50e-6, -60e-6, -3e-6, -4e-6,  -50e-6, -60e-6, -1.5e-6,-2e-6,  -50e-6, -60e-6, -0.5e-6,-1e-6, -50e-6, -60e-6, -50e-6
        }
        }
        }
        };
    const std::string actions[forceSize] =
        {"prm",  "test", "test", "acc",  "prm",  "test","test", "acc",  "prm",  "test","test", "acc",  "prm",  "test", "test", "acc",  "prm",  "test", "test","acc",
         "prm",  "test", "test", "acc",  "prm",  "test","test", "acc",  "prm",  "test","test", "acc",  "prm",  "test", "test", "acc",  "prm",  "test", "test","acc",  "prm",  "acc"   };

    const int sample(256);
    const double measDelay(10e-6);
    const double miRange(4e-3);

    const double fvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double mvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double vClampsMax [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin [cpmSize] = { -12.5, -2.0  };

    const ComplianceModeS cpm(cpms[cpmIdx]);
    const double fvDefRange(fvDefRanges[cpmIdx]);
    const double mvDefRange(mvDefRanges[cpmIdx]);
    const double vClampMax(vClampsMax[cpmIdx]);
    const double vClampMin(vClampsMin[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAllRes");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        VI.SetMeasureMethod(MEASURE_PARALLEL);

        // Initialize imeasure range to max range
        VI.SetMeasureIRange(pins, MAX_MI_RANGE);

        VI.SetMeasureVRange(pins, mvDefRange);

        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Disconnect(pins);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        if (isDebug) {
            const int numPins(pins.GetNumPins());
            VIConnectPathM1D connectPathM1D(numPins);
            VIConnectModeM1D connectModeM1D(numPins);
            readPmuConnect(pins, connectPathM1D, connectModeM1D);
            CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
            CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        }

        for (int resIdx = 0; resIdx < resSize; ++resIdx) {
            const PinML fimvPins(sqaResPgs[resIdx]);
            const int numPins(fimvPins.GetNumPins());
            const FloatM1D & vZeroRefM1D(vZeroRefM1Ds[cpmIdx][resIdx]);
            const FloatM1D & resistorM1D(resistorM1Ds[cpmIdx][resIdx]);

            for (int signIdx(0); signIdx < signSize; ++signIdx) {
                double const sign(signIdx == 0 ? 1.0 : -1.0);
                const double mvRange((sign < 0.0 && cpm == COMPLIANCE_MODE_25V) ? MV_RANGE_n2V : mvDefRange);

                for (int forceIdx = 0; forceIdx < forceSize; ++forceIdx) {
                    const double iForce(iForces[cpmIdx][resIdx][signIdx][forceIdx]);
                    const std::string action(actions[forceIdx]);

                    FloatM1D utlVoidM1D(numPins);
                    utlVoidM1D = UTL_VOID;
                    FloatM1D iMeasM1D(numPins, 0.0);
                    FloatM1D vExpectM1D(numPins, 0.0);
                    FloatM1D iExpectM1D(numPins, 0.0);
                    if (!isSim()) {
                        iExpectM1D = iForce;
                    }

                    const double miErr(getMiErr(iForce));
                    const double iTolerance(getPctErr(iForce) + fiErr + miErr);

                    FloatM1D vMeasM1D;
                    UnsignedM1D unsignedResults;
                    FloatM1D vTolM1D(numPins);

                    if (isDebug)
                    {
                        std::cout << "CutoffFIMIMV:"
                            << ", cpm="      << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                            << ", action="   << action
                            << ", forceIdx=" << forceIdx
                            << ", iForce="   << iForce    << "A"
                            << ", miRange="  << miRange   << "A"
                            << ", mvRange="  << mvRange   << "V"
                            << ", sample="   << sample
                            << ", measDelay="<< measDelay << "sec"
                            << std::endl;
                        for (int i = 0; i < numPins; ++i) {
                            std::cout << "pin=" << fimvPins[i];
                            for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                                SITE const site(*sItr);
                                std::cout << ", site=" << site
                                    << ", iExpect=" << iExpectM1D[site][i]  << "A"
                                    << ", Res="     << resistorM1D[site][i] << " Ohms"
                                    << ", vExp="    << vExpectM1D[site][i]  << "V";
                            }
                            std::cout << std::endl;
                        }
                    }

                    // Clamp/Force setup
                    VI.Force(fimvPins, VI_FORCE_I, iForce, DEF_FI_RANGE, vClampMax, vClampMin);
                    Breakpoint("CutoffFIMIMV: after force current");

                    if (isDebug) {
                        FloatM1D iForceReadM1D(numPins);
                        FloatM1D vClampLoReadM1D(numPins);
                        FloatM1D vClampHiReadM1D(numPins);
                        readPmuIForce(fimvPins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
                        CHECK_CLOSE(iForce, iForceReadM1D, PE_FI_REF_VAL_LSB);

                        CHECK_CLOSE(vClampMin, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
                        CHECK_CLOSE(vClampMax, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);
                    }
                    Breakpoint("CutoffFIMIMV: before start current measure");
                    // start a current measure
                    VI.StartMeasure(
                        fimvPins,
                        VI_MEASURE_I,
                        VI_MEASURE_AVERAGE,
                        miRange,
                        sample,
                        measDelay);
                    CHECK_EQUAL(false, VI.Wait(fimvPins));
                    Breakpoint("CutoffFIMIMV: after start current measure");
                    VI.ReadMeasureAverage(fimvPins, iMeasM1D, utlVoidM1D);
                    VERBOSE_CHECK(checkClose(fimvPins, iExpectM1D, iMeasM1D, iTolerance));

                    if (!isSim()) {
                        // Formulas:
                        // FIMV in R,     Target_V =MI*R_meas,   Error terms = MI_err*R_meas  + MV_err
                        // MaxLim=Target_V + (Target_V*Pct_err) + ( MI_err*R_meas) + MV_err
                        // MinLim=Target_V - (Target_V*Pct_err) - ( MI_err*R_meas) - MV_err
                        // vTolerance = (abs(Target_V)*Pct_err) + ( MI_err*R_meas) + MV_err

                        //vExpectM1D = (iMeasM1D * resistorM1D);
                        vExpectM1D = (iExpectM1D * resistorM1D);

                        for ( SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr ) {
                            SITE const site(*sItr);
                            for (int i(0); i < numPins; ++i) {
                                vTolM1D[site][i] = getPctErr(vExpectM1D[site][i]) + fiErr*resistorM1D[site][i] + mvErr;
                            }
                        }
                    }

                    // start measure
                    VI.StartMeasure(
                        fimvPins,
                        VI_MEASURE_V,
                        VI_MEASURE_AVERAGE,
                        mvRange,
                        sample,
                        measDelay);
                    CHECK_EQUAL(false, VI.Wait(fimvPins));
                    Breakpoint("CutoffFIMIMV: after start voltage measure");
                    CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(fimvPins));

                    if (isDebug) {
                        FloatM1D mvRangeReadM1D(numPins);
                        readPmuVrange(fimvPins, mvRangeReadM1D);
                        CHECK_CLOSE(mvRange, mvRangeReadM1D, 1e-10);
                    }

                    // read measure
                    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(fimvPins));
                    VI.ReadMeasureCount(fimvPins, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(1, unsignedResults);
                    VI.ReadMeasureAverage(fimvPins, vMeasM1D, utlVoidM1D);
                    VERBOSE_CHECK(checkClose(fimvPins, vExpectM1D, vMeasM1D, vTolM1D));
                }
            }
        }
        VI.ForceI(pins, 0.0);
        VI.Disconnect(pins);
    }
    // restore the debug flag per test
    dbgPerTest = false;
}

// must be the first test
TEST(LoadBoardCheck)
{
    //setenv("FAIL_ON_LOADBOARD_MISMATCH", "1", 1);
    if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP") {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1677, 00, 01))); // LTXC_PHX_MAINSTREET_VTAP5
    } else {
        // The PD3x SQA Finger Board (part # 974-1841) is assembled in the DMDx 50 OHM Fixture Board for SQA testing
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6436, 0, 100))); // LTXC_50 OHM Fixture Board
    }
}

//--------------------------------------------------------------------------------
// This section has the 12p5V compliance mode tests
//--------------------------------------------------------------------------------

// Required test that cannot be skipped.
// Figure out what Adapterboard to be used based on compliance mode selected and if SQA jig is used or not from the env.
// Initialize the global valuables (vZeroRefM1Ds, iZeroRefM1Ds, and resistorM1Ds) to default values in case
// the CalResistors test is not executed.
#if ENABLE_GlobalInit_12p5V
TEST(GlobalInit_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoGlobalInit(cpmIdx12p5V);
}
#endif

// Enable extended validation for a pin/pingroup
#if ENABLE_ExtendedValidation_12p5V
TEST(ExtendedValidation_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoExtendedValidation(cpmIdx12p5V);
}
#endif

#if ENABLE_LoadboardInterConnect_12p5V
TEST(LoadboardInterConnect_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoLoadboardInterConnect(cpmIdx12p5V);
}
#endif

// Make sure that a cal data object can be instantiated for each PD3x board slot.
#if ENABLE_GetReference_12p5V
TEST(GetReference_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoGetReference(cpmIdx12p5V);
}
#endif

#if ENABLE_CompareAdcDataWithHw_12p5V
TEST(CompareAdcDataWithHw_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCompareAdcDataWithHw(cpmIdx12p5V);
}
#endif

#if ENABLE_CompareMasterDacDataWithHw_12p5V
TEST(CompareMasterDacDataWithHw_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCompareMasterDacDataWithHw(cpmIdx12p5V);
}
#endif

#if ENABLE_CompareChannelDacsWithHw_12p5V
TEST(CompareChannelDacsWithHw_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCompareChannelDacsWithHw(cpmIdx12p5V);
}
#endif

#if ENABLE_ComparePmuDataWithHw_12p5V
TEST(ComparePmuDataWithHw_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoComparePmuDataWithHw(cpmIdx12p5V);
}
#endif

// Test loadboard: force voltage and measure current to test each resistor
#if ENABLE_CalResistors_12p5V
TEST(CalResistors_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCalResistors(cpmIdx12p5V);
}
#endif

#if ENABLE_CpuFNMV_12p5V
TEST(CpuFNMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCpuFNMV(cpmIdx12p5V);
}
#endif

#if ENABLE_CpuFNMV_12p5V_AltConnect
TEST(CpuFNMV_12p5V_AltConnect)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCpuFNMV(cpmIdx12p5V, true);
}
#endif

#if ENABLE_CpuMI_12p5V
TEST(CpuMI_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCpuMI(cpmIdx12p5V);
}
#endif

#if ENABLE_SysFNMV_12p5V
TEST(SysFNMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoSysFNMV(cpmIdx12p5V);
}
#endif

#if ENABLE_PatFNMV_12p5V
TEST(PatFNMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPatFNMV(cpmIdx12p5V);
}
#endif

// test Sample Rate Range or Measure Min Delay
#if ENABLE_SampleRate_12p5V
TEST(SampleRate_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoSampleRate(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureIRange_12p5V
TEST(MeasureIRange_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoMeasureIRange(cpmIdx12p5V);
}
#endif

// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
#if ENABLE_FVMV_12p5V
TEST(FVMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoFVMV(cpmIdx12p5V);
}
#endif

// Test the Measure Rountines: force voltage and measure current with CPU trigger
#if ENABLE_FVMI_12p5V
TEST(FVMI_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoFVMI(cpmIdx12p5V);
}
#endif

// Test the Measure Rountines: force current and measure voltage with CPU trigger
#if ENABLE_FIMV_12p5V
TEST(FIMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoFIMV(cpmIdx12p5V);
}
#endif

// Test the Measure Rountines: force current and measure current with CPU trigger
#if ENABLE_FIMI_12p5V
TEST(FIMI_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoFIMI(cpmIdx12p5V);
}
#endif

// Test the Measure Rountines: force voltage and measure current to test current clamps
#if ENABLE_IClamps_12p5V
TEST(IClamps_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoIClamps(cpmIdx12p5V);
}
#endif

// Test the Measure Rountines: force current and measure voltage to test voltage clamps
#if ENABLE_VClamps_12p5V
TEST(VClamps_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoVClamps(cpmIdx12p5V);
}
#endif

#if ENABLE_VClampsOrFI_12p5V
TEST(VClampsOrFI_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoVClampsOrFI(cpmIdx12p5V);
}
#endif

// Test per pin force voltage and measure voltage
#if ENABLE_PerChanFVMV_12p5V
TEST(PerChanFVMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPerChanFVMV(cpmIdx12p5V);
}
#endif

// Test per pin force voltage and measure voltage
#if ENABLE_PerChanFIMI_12p5V
TEST(PerChanFIMI_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPerChanFIMI(cpmIdx12p5V);
}
#endif

#if ENABLE_PerSiteFVMV_12p5V
TEST(PerSiteFVMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPerSiteFVMV(cpmIdx12p5V);
}
#endif

#if ENABLE_PerSiteFIMI_12p5V
TEST(PerSiteFIMI_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPerSiteFIMI(cpmIdx12p5V);
}
#endif

#if ENABLE_DcTestFIMV_12p5V
TEST(DcTestFIMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FIMV", cpmIdx12p5V);
}
#endif

#if ENABLE_DcTestFIMI_12p5V
TEST(DcTestFIMI_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FIMI", cpmIdx12p5V);
}
#endif

#if ENABLE_DcTestFVMI_12p5V
TEST(DcTestFVMI_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FVMI", cpmIdx12p5V);
}
#endif

#if ENABLE_DcTestFVMV_12p5V
TEST(DcTestFVMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FVMV", cpmIdx12p5V);
}
#endif


#if ENABLE_DcTestFIMV_12p5V_MakeBeforeBreak
TEST(DcTestFIMV_12p5V_MakeBeforeBreak)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FIMV", cpmIdx12p5V, VI_MAKE_BEFORE_BREAK);
}
#endif

#if ENABLE_DcTestFIMI_12p5V_MakeBeforeBreak
TEST(DcTestFIMI_12p5V_MakeBeforeBreak)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FIMI", cpmIdx12p5V, VI_MAKE_BEFORE_BREAK);
}
#endif

#if ENABLE_DcTestFVMI_12p5V_MakeBeforeBreak
TEST(DcTestFVMI_12p5V_MakeBeforeBreak)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FVMI", cpmIdx12p5V, VI_MAKE_BEFORE_BREAK);
}
#endif

#if ENABLE_DcTestFVMV_12p5V_MakeBeforeBreak
TEST(DcTestFVMV_12p5V_MakeBeforeBreak)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FVMV", cpmIdx12p5V, VI_MAKE_BEFORE_BREAK);
}
#endif

#if ENABLE_DcTestFIMV_12p5V_BreakBeforeMake
TEST(DcTestFIMV_12p5V_BreakBeforeMake)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FIMV", cpmIdx12p5V, VI_BREAK_BEFORE_MAKE);
}
#endif

#if ENABLE_DcTestFIMI_12p5V_BreakBeforeMake
TEST(DcTestFIMI_12p5V_BreakBeforeMake)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FIMI", cpmIdx12p5V, VI_BREAK_BEFORE_MAKE);
}
#endif

#if ENABLE_DcTestFVMI_12p5V_BreakBeforeMake
TEST(DcTestFVMI_12p5V_BreakBeforeMake)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FVMI", cpmIdx12p5V, VI_BREAK_BEFORE_MAKE);
}
#endif

#if ENABLE_DcTestFVMV_12p5V_BreakBeforeMake
TEST(DcTestFVMV_12p5V_BreakBeforeMake)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FVMV", cpmIdx12p5V, VI_BREAK_BEFORE_MAKE);
}
#endif



#if ENABLE_ConnectModeVM_12p5V
TEST(ConnectModeVM_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoConnectModeVM(cpmIdx12p5V, 0); // rangeIdx=0
}
#endif

#if ENABLE_SequenceFVMV_12p5V
TEST(SequenceFVMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoSequenceFVMV(cpmIdx12p5V);
}
#endif

#if ENABLE_ResetTest_12p5V
TEST(ResetTest_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoResetTest(cpmIdx12p5V);
}
#endif

// Test the Measure Rountines: force current and measure voltage with CPU trigger
#if ENABLE_PrimeFIMIMV_12p5V
TEST(PrimeFIMIMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPrimeFIMIMV(cpmIdx12p5V);
}
#endif

// Test the Measure Rountines: force current and measure voltage with CPU trigger
#if ENABLE_CutoffFIMIMV_12p5V
TEST(CutoffFIMIMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCutoffFIMIMV(cpmIdx12p5V);
}
#endif

// In unit test environment, END_OF_TEST event is not called between multiple executions of the test, this leaves
// certain objects and setups uncleared. This test is added to avoid that.
TEST(EndOfTest_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

//--------------------------------------------------------------------------------
// This section has the 25V compliance mode tests
//--------------------------------------------------------------------------------

// Required test that cannot be skipped.
// Figure out what Adapterboard to be used based on compliance mode selected and if SQA jig is used or not from the env.
// Initialize the global valuables (vZeroRefM1Ds, iZeroRefM1Ds, and resistorM1Ds) to default values in case
// the CalResistors test is not executed.
#if ENABLE_GlobalInit_25V
TEST(GlobalInit_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoGlobalInit(cpmIdx25V);
}
#endif

// Enable extended validation for a pin/pingroup
#if ENABLE_ExtendedValidation_25V
TEST(ExtendedValidation_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoExtendedValidation(cpmIdx25V);
}
#endif

#if ENABLE_LoadboardInterConnect_25V
TEST(LoadboardInterConnect_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoLoadboardInterConnect(cpmIdx25V);
}
#endif

// Make sure that a cal data object can be instantiated for each PD3x board slot.
#if ENABLE_GetReference_25V
TEST(GetReference_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoGetReference(cpmIdx25V);
}
#endif

#if ENABLE_CompareAdcDataWithHw_25V
TEST(CompareAdcDataWithHw_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCompareAdcDataWithHw(cpmIdx25V);
}
#endif

#if ENABLE_CompareMasterDacDataWithHw_25V
TEST(CompareMasterDacDataWithHw_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCompareMasterDacDataWithHw(cpmIdx25V);
}
#endif

#if ENABLE_CompareChannelDacsWithHw_25V
TEST(CompareChannelDacsWithHw_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCompareChannelDacsWithHw(cpmIdx25V);
}
#endif

#if ENABLE_ComparePmuDataWithHw_25V
TEST(ComparePmuDataWithHw_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoComparePmuDataWithHw(cpmIdx25V);
}
#endif

// Test loadboard: force voltage and measure current to test each resistor
#if ENABLE_CalResistors_25V
TEST(CalResistors_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCalResistors(cpmIdx25V);
}
#endif

#if ENABLE_CpuFNMV_25V
TEST(CpuFNMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCpuFNMV(cpmIdx25V);
}
#endif

#if ENABLE_CpuMI_25V
TEST(CpuMI_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCpuMI(cpmIdx25V);
}
#endif

#if ENABLE_SysFNMV_25V
TEST(SysFNMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoSysFNMV(cpmIdx25V);
}
#endif

#if ENABLE_PatFNMV_25V
TEST(PatFNMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPatFNMV(cpmIdx25V);
}
#endif

// test Sample Rate Range or Measure Min Delay
#if ENABLE_SampleRate_25V
TEST(SampleRate_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoSampleRate(cpmIdx25V);
}
#endif

#if ENABLE_MeasureIRange_25V
TEST(MeasureIRange_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoMeasureIRange(cpmIdx25V);
}
#endif

// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
#if ENABLE_FVMV_25V
TEST(FVMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoFVMV(cpmIdx25V);
}
#endif

// Test the Measure Rountines: force voltage and measure current with CPU trigger
#if ENABLE_FVMI_25V
TEST(FVMI_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoFVMI(cpmIdx25V);
}
#endif

// Test the Measure Rountines: force current and measure voltage with CPU trigger
#if ENABLE_FIMV_25V
TEST(FIMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoFIMV(cpmIdx25V);
}
#endif

// Test the Measure Rountines: force current and measure current with CPU trigger
#if ENABLE_FIMI_25V
TEST(FIMI_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoFIMI(cpmIdx25V);
}
#endif

// Test the Measure Rountines: force voltage and measure current to test current clamps
#if ENABLE_IClamps_25V
TEST(IClamps_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoIClamps(cpmIdx25V);
}
#endif

// Test the Measure Rountines: force current and measure voltage to test voltage clamps
#if ENABLE_VClamps_25V
TEST(VClamps_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoVClamps(cpmIdx25V);
}
#endif

#if ENABLE_VClampsOrFI_25V
TEST(VClampsOrFI_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoVClampsOrFI(cpmIdx25V);
}
#endif

// Test per pin force voltage and measure voltage
#if ENABLE_PerChanFVMV_25V
TEST(PerChanFVMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPerChanFVMV(cpmIdx25V);
}
#endif

// Test per pin force voltage and measure voltage
#if ENABLE_PerChanFIMI_25V
TEST(PerChanFIMI_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPerChanFIMI(cpmIdx25V);
}
#endif

#if ENABLE_PerSiteFVMV_25V
TEST(PerSiteFVMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPerSiteFVMV(cpmIdx25V);
}
#endif

#if ENABLE_PerSiteFIMI_25V
TEST(PerSiteFIMI_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPerSiteFIMI(cpmIdx25V);
}
#endif

#if ENABLE_DcTestFIMV_25V
TEST(DcTestFIMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FIMV", cpmIdx25V);
}
#endif

#if ENABLE_DcTestFIMI_25V
TEST(DcTestFIMI_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FIMI", cpmIdx25V);
}
#endif

#if ENABLE_DcTestFVMI_25V
TEST(DcTestFVMI_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FVMI", cpmIdx25V);
}
#endif

#if ENABLE_DcTestFVMV_25V
TEST(DcTestFVMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoDcTest("FVMV", cpmIdx25V);
}
#endif

#if ENABLE_ConnectModeVM_25V_0V
TEST(ConnectModeVM_25V_0V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoConnectModeVM(cpmIdx25V, 0); // rangeIdx=0
}
#endif

#if ENABLE_ConnectModeVM_25V_2V
TEST(ConnectModeVM_25V_2V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoConnectModeVM(cpmIdx25V, 1); // rangeIdx=1
}
#endif

#if ENABLE_SequenceFVMV_25V
TEST(SequenceFVMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoSequenceFVMV(cpmIdx25V);
}
#endif

#if ENABLE_ResetTest_25V
TEST(ResetTest_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoResetTest(cpmIdx25V);
}
#endif

// Test the Measure Rountines: force current and measure voltage with CPU trigger
#if ENABLE_PrimeFIMIMV_25V
TEST(PrimeFIMIMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPrimeFIMIMV(cpmIdx25V);
}
#endif

// Test the Measure Rountines: force current and measure voltage with CPU trigger
#if ENABLE_CutoffFIMIMV_25V
TEST(CutoffFIMIMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoCutoffFIMIMV(cpmIdx25V);
}
#endif

// In unit test environment, END_OF_TEST event is not called between multiple executions of the test, this leaves
// certain objects and setups uncleared. This test is added to avoid that.
TEST(EndOfTest_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

#if ENABLE_PostUnload_25V
TEST(PostUnload_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPostUnload(cpmIdx25V);
}
#endif
