/*************************************************************************\
* (c) Copyright 2020-2021, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
// This unit tests the pattern trigger functionality of the pd3x vi driver.
// HUT requires a tester with at least 1 PD3x board and 1 DPIN96 (or GX1).

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "vi/pd3x/pd3xDriver.h"
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument

using namespace LTXC;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using namespace UTL;

// 12p5V compliance mode
#define ENABLE_GlobalInit_12p5V                          1
#define ENABLE_FVMV_12p5V                                1
#define ENABLE_FVMI_12p5V                                1
#define ENABLE_Connect_LOCAL_FVMI_4mA_sSwing_12p5V       1
#define ENABLE_Connect_LOCAL_FVMI_4mA_lSwing_12p5V       1
#define ENABLE_Connect_LOCAL_FVMI_4uA_sSwing_12p5V       1
#define ENABLE_Connect_LOCAL_FVMI_4uA_lSwing_12p5V       1
#define ENABLE_Connect_VM_12p5V                          1
#define ENABLE_Force_FORCE_I_Mi4mA_sSwing_12p5V          1
#define ENABLE_Force_FORCE_I_Mi4mA_lSwing_12p5V          1
#define ENABLE_Force_FORCE_I_Mi4uA_sSwing_12p5V          1
#define ENABLE_Force_FORCE_I_Mi4uA_lSwing_12p5V          1
#define ENABLE_ForceI_sSwing_12p5V                       1
#define ENABLE_ForceI_lSwing_12p5V                       1
#define ENABLE_Force_FORCE_V_Mi4mA_sSwing_12p5V          1
#define ENABLE_Force_FORCE_V_Mi4mA_lSwing_12p5V          1
#define ENABLE_Force_FORCE_V_Mi4uA_sSwing_12p5V          1
#define ENABLE_Force_FORCE_V_Mi4uA_lSwing_12p5V          1
#define ENABLE_ForceV_sSwing_12p5V                       1
#define ENABLE_ForceV_lSwing_12p5V                       1
#define ENABLE_MeasureVAverage_FIMV_1spl_12p5V           1
#define ENABLE_MeasureVAverage_FIMV_128spl_12p5V         1
#define ENABLE_MeasureVAverage_FIMV_1000spl_12p5V        1
#define ENABLE_MeasureVAverage_FIMV_10000spl_12p5V       1
#define ENABLE_MeasureIAverage_FVMI_Mi4mA_1spl_12p5V     1
#define ENABLE_MeasureIAverage_FVMI_Mi4mA_128spl_12p5V   1
#define ENABLE_MeasureIAverage_FVMI_Mi4mA_1000spl_12p5V  1
#define ENABLE_MeasureIAverage_FVMI_Mi4mA_10000spl_12p5V 1
#define ENABLE_MeasureIAverage_FVMI_Mi4uA_1spl_12p5V     1
#define ENABLE_MeasureIAverage_FVMI_Mi4uA_128spl_12p5V   1
#define ENABLE_MeasureIAverage_FVMI_Mi4uA_1000spl_12p5V  1
#define ENABLE_MeasureIAverage_FVMI_Mi4uA_10000spl_12p5V 1
#define ENABLE_MeasureVSamples_FIMV_1spl_12p5V           1
#define ENABLE_MeasureVSamples_FIMV_128spl_12p5V         1
#define ENABLE_MeasureVSamples_FIMV_1000spl_12p5V        1
#define ENABLE_MeasureVSamples_FIMV_10000spl_12p5V       1
#define ENABLE_StartMeasure_FVMI_Mi4uA_1spl_12p5V        1
#define ENABLE_StartMeasure_FVMI_Mi4uA_128spl_12p5V      1
#define ENABLE_StartMeasure_FVMI_Mi4uA_1000spl_12p5V     1
#define ENABLE_StartMeasure_FVMI_Mi4uA_10000spl_12p5V    1

// 25V compliance mode
#define ENABLE_GlobalInit_25V                            1
#define ENABLE_FVMV_25V                                  1
#define ENABLE_FVMI_25V                                  1
#define ENABLE_Connect_LOCAL_FVMI_4mA_sSwing_25V         1
#define ENABLE_Connect_LOCAL_FVMI_4mA_lSwing_25V         1
#define ENABLE_Connect_LOCAL_FVMI_4uA_sSwing_25V         1
#define ENABLE_Connect_LOCAL_FVMI_4uA_lSwing_25V         1
#define ENABLE_Connect_VM_25V                            1
#define ENABLE_Force_FORCE_I_Mi4mA_sSwing_25V            1
#define ENABLE_Force_FORCE_I_Mi4mA_lSwing_25V            1
#define ENABLE_Force_FORCE_I_Mi4uA_sSwing_25V            1
#define ENABLE_Force_FORCE_I_Mi4uA_lSwing_25V            1
#define ENABLE_ForceI_sSwing_25V                         1
#define ENABLE_ForceI_lSwing_25V                         1
#define ENABLE_Force_FORCE_V_Mi4mA_sSwing_25V            1
#define ENABLE_Force_FORCE_V_Mi4mA_lSwing_25V            1
#define ENABLE_Force_FORCE_V_Mi4uA_sSwing_25V            1
#define ENABLE_Force_FORCE_V_Mi4uA_lSwing_25V            1
#define ENABLE_ForceV_sSwing_25V                         1
#define ENABLE_ForceV_lSwing_25V                         1
#define ENABLE_MeasureVAverage_FIMV_1spl_25V             1
#define ENABLE_MeasureVAverage_FIMV_128spl_25V           1
#define ENABLE_MeasureVAverage_FIMV_1000spl_25V          1
#define ENABLE_MeasureVAverage_FIMV_10000spl_25V         1
#define ENABLE_MeasureIAverage_FVMI_Mi4mA_1spl_25V       1
#define ENABLE_MeasureIAverage_FVMI_Mi4mA_128spl_25V     1
#define ENABLE_MeasureIAverage_FVMI_Mi4mA_1000spl_25V    1
#define ENABLE_MeasureIAverage_FVMI_Mi4mA_10000spl_25V   1
#define ENABLE_MeasureIAverage_FVMI_Mi4uA_1spl_25V       1
#define ENABLE_MeasureIAverage_FVMI_Mi4uA_128spl_25V     1
#define ENABLE_MeasureIAverage_FVMI_Mi4uA_1000spl_25V    1
#define ENABLE_MeasureIAverage_FVMI_Mi4uA_10000spl_25V   1
#define ENABLE_MeasureVSamples_FIMV_1spl_25V             1
#define ENABLE_MeasureVSamples_FIMV_128spl_25V           1
#define ENABLE_MeasureVSamples_FIMV_1000spl_25V          1
#define ENABLE_MeasureVSamples_FIMV_10000spl_25V         1
#define ENABLE_StartMeasure_FVMI_Mi4uA_1spl_25V          1
#define ENABLE_StartMeasure_FVMI_Mi4uA_128spl_25V        1
#define ENABLE_StartMeasure_FVMI_Mi4uA_1000spl_25V       1
#define ENABLE_StartMeasure_FVMI_Mi4uA_10000spl_25V      1

/*
 * Environment variables:
 * Debug:
 * setenv PD3x_HUT_DBG "FVMV FVMI"
 * Note: each test can be selected for the debug printing
 *
 * Verbose:
 * setenv VERBOSE 2
 *
 */
namespace {
    using namespace LTXC::PD3x;

    UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());

    //--------------------------------------------------------------------------------
    // This section has the global constants and valuables to be used in all tests
    //--------------------------------------------------------------------------------

    // percent used to calcuate tolerance or resolution from expected value or current measure range 
    double const percent(0.10);
    const double zeroVTol(100e-3); // minimum tolerance for measure voltage near 0V is 100 mV
    const double lbGain(8250.0/8000.0);
    enum { cpmIdx12p5V = 0, cpmIdx25V = 1 };
    enum { cpmSize = 2, methodSize = 2, modeSize = 2, trigSize = 2, pinSize = 8, pinSizeMeas = 4, loopSize = 3 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const MEASURE_METHOD measMethods[methodSize] = { MEASURE_PARALLEL,   MEASURE_SERIAL     };
    const VI_MEASURE_MODE measModes[modeSize]    = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    const VI_TRIGGER_TYPE trigTypes[trigSize]    = { VI_TRIGGER_START,   VI_TRIGGER_STEP    };
    const char* pinNames[pinSize] = {"PG1_S1", "PG2_S1", "PG4_S1", "PG8_S1", "PG1_S1+PG1_S2", "PG2_S1+PG2_S2", "PG4_S1+PG4_S2", "PG8_S1+PG8_S2"};
    const char* pinNamesMeas[pinSizeMeas] = {"PG1_S1", "PG8_S1", "PG1_S1+PG1_S2+PG1_S3+PG1_S4", "PG8_S1+PG8_S2+PG8_S3+PG8_S4"};

    // adapterboard selected for the 12p5V and 25V mode based on loadboard (SQA or NoLb)
    std::string adapterNames[cpmSize];
    Loadboard* adapterPtrs[cpmSize];

    // Pct_err = 5% (of value)
    // Note: fail when using 7.2% or less and pass when using 7.3% or more. Use 10% for now
    double const pctErr(0.10);
    // double getPctErr(double value, double pct = pctErr) { return (pct * fabs(value)); }
    // MV_err=5mV (spec is 1mV)
    double const mvErr(5e-3);
    // FV_err=12mV (spec is 4mV)
    double const fvErr(12e-3);
    // FI_err=50uA (spec is 4uA)
    double const fiErr(50e-6);
    // MI_err= 3uA (spec is 1uA)  4mA range
    // MI_err= 600nA (spec is 200nA)  400uA range
    // MI_err= 60nA (spec is 20nA)  40uA range
    // MI_err= 6nA (spec is 2nA)  4uA range
    // double getMiErr(double miRange)
    // {
    //     double miErr(0.0);
    //     if (miRange <= MI_RANGE_4uA)
    //         miErr = 6e-9;
    //     else if (miRange <= MI_RANGE_40uA)
    //         miErr = 60e-9;
    //     else if (miRange <= MI_RANGE_400uA)
    //         miErr = 600e-9;
    //     else if (miRange <= MI_RANGE_4mA)
    //         miErr = 3e-6;
    //     return miErr;
    // }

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
        size_t end = colons - begin;
        return prettyFunction.substr(begin, end);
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
    // bool isSim()
    // {
    //     static bool isSim =  LTXC::Core::TesterBusIf().isSimMode();
    //     return isSim;
    // }

    // setenv PD3x_HUT_DBG "FVMV FVMI"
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
    // bool checkClose(PinML pins, FloatM1D expected, FloatM1D measure, double tolerance)
    // {
    //     return checkClose(pins, expected, measure, FloatM1D(pins.GetNumPins(), tolerance));
    // }
    
    ////////////////////////////////////////////////////////////////////////////////
    //
    // bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, FloatM2D tolerance)
    // {
    //     bool pass = true;
    //     uint32_t numPins = pins.GetNumPins();
    //     int numSamples = actual.GetSize(1);
    //     double const guardband(getGuardband());
    
    //     if (numPins)
    //     {
    //         ////////////////////////////////////////////////////////////////////////////
    //         for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    //         {
    //             SITE siteNo = it.GetValue();
    
    //             for (int pinNo = 0; pinNo < numPins; pinNo++)
    //             {
    //                 if (pins[pinNo].GetChannelName(siteNo) != "")
    //                 {
    //                     for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
    //                     {
    //                         double val = actual[siteNo][pinNo][sampleNo];
    //                         double lo = expected[siteNo][pinNo][sampleNo] - fabs(guardband * tolerance[siteNo][pinNo][sampleNo]);
    //                         double hi = expected[siteNo][pinNo][sampleNo] + fabs(guardband * tolerance[siteNo][pinNo][sampleNo]);
    
    //                         if (!isNan(lo) || !isNan(val))
    //                             pass = pass && (lo <= val) && (val <= hi);
    //                     }
    //                 }
    //             }
    //         }
    
    //         ////////////////////////////////////////////////////////////////////////////
    //         if (!pass || verboseLevel() >= 2 || dbgPerTest)
    //         {
    //             dprintf("    %-12s%-15s%6s%6s%14s%14s%10s%6s\n", "pin", "resource", "site", "sample", "actual", "expected", "+/-", "P/F");
    //             dprintf("    %-12s%-15s%6s%6s%14s%14s%10s%6s\n", "----------", "--------------", "----", "----", "--------", "--------", "--------", "----");
    
    //             for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    //             {
    //                 SITE siteNo = it.GetValue();
    
    //                 for (int pinNo = 0; pinNo < numPins; pinNo++)
    //                 {
    //                     if (pins[pinNo].GetChannelName(siteNo) != "")
    //                     {
    //                         for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
    //                         {
    //                             double val = actual[siteNo][pinNo][sampleNo];
    //                             double lo = expected[siteNo][pinNo][sampleNo] - fabs(guardband * tolerance[siteNo][pinNo][sampleNo]);
    //                             double hi = expected[siteNo][pinNo][sampleNo] + fabs(guardband * tolerance[siteNo][pinNo][sampleNo]);
    
    //                             const char* passFail[] = { "*F*", " P " };
    //                             int result = true;
    //                             if (!isNan(lo) || !isNan(val))
    //                                 result = (lo <= val) && (val <= hi);
    
    //                             const char* textResult = passFail[result];
    
    //                             dprintf("    %-12s%-15s%6d%6d%14.6g%14.6g%10.2e%6s\n",
    //                                 (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(),
    //                                 siteNo, sampleNo, val, expected[siteNo][pinNo][sampleNo],
    //                                 guardband * tolerance[siteNo][pinNo][sampleNo], textResult);
    //                         }
    //                         if (numSamples > 1) dprintf("\n");
    //                     }
    //                 }
    //                 if (numPins > 1) dprintf("\n");
    //             }
    //             if (numPins == 1 && ActiveSites.GetNumSites() > 1) dprintf("\n");
    //         }
    //     }
    //     return pass;
    // }
    //------------------------------------------------------------------------------
    // bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, double tolerance)
    // {
    //     int numSamples = actual.GetSize(1);
    //     return checkClose(pins, expected, actual, FloatM2D(pins.GetNumPins(), numSamples, tolerance));
    // }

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

    void readPmuHwCfg(const PinML& pins, bool isDebug = false)
    {
        waitForSettling(pins, "PE_BUSY", 100000);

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
            const int peHwCfg(reg.read(PE_HW_CFG));
            const int peDebug1(reg.read(PE_DEBUG1));
            const int peDebug2(reg.read(PE_DEBUG2));
            if (isDebug) {
                std::cout << "PE_HW_CFG=0x" << std::hex << peHwCfg << std::dec << std::endl;
                std::cout << "PE_DEBUG1=0x" << std::hex << peDebug1 << std::dec << std::endl;
                std::cout << "PE_DEBUG2=0x" << std::hex << peDebug2 << std::dec << std::endl;
            }
        }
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

    // void getFvPerChan(
    //     PinML const & pins,
    //     int numOfPins,
    //     const double vForces[],
    //     FloatM1D & vForceM1D,
    //     FloatM1D & vfResoM1D,
    //     bool isDebug,
    //     const double percent = 0.10,
    //     const double gain = 1.0)
    // {
    //     utl_IPinMLIter ipinItr;
    //     int pinIdx(0);
    //     utl_IPinML iPins = UTL_GetInternalPinML(pins);
    //     utl_IRWFloatM1DIter vForceItr(vForceM1D, ipinItr);
    //     utl_IRWFloatM1DIter vfResoItr(vfResoM1D, ipinItr);
    //     iPins.DisableInvalidPins();
    //     Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    //     for (ipinItr = iPins.Begin(); !ipinItr.End() && pinIdx < numOfPins; ++ipinItr, ++pinIdx) {
    //         *vForceItr = isSim() ? 0.0 : vForces[pinIdx];
    //         *vfResoItr = getPctErr(vForces[pinIdx]) + fvErr + mvErr;
    //         if (isDebug)
    //             std::cout << "site=" << ipinItr->GetSite()
    //                 << ", forcePin=" << (*ipinItr).GetResourceName()
    //                 << ", irsrc="    << (*ipinItr).GetTesterBusResourceItem()
    //                 << ", vForce="   << vForces[pinIdx]
    //                 << ", vForceItr="<< (*vForceItr)
    //                 << ", vReso="    << (*vfResoItr)
    //                 << std::endl;
    //     }
    // }

    // void readPmuConnect(const PinML & pins, VIConnectPathM1D & connectPathM1D, VIConnectModeM1D & connectModeM1D)
    // {
    //     utl_IPinML iPins = UTL_GetInternalPinML(pins);
    //     iPins.DisableInvalidPins();
    //     Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    //     Core::Resource rsrc;
    //     utl_IPinMLIter pinItr;
    //     utl_IRWEnumM1DIter connectPathM1DItr(connectPathM1D, pinItr);
    //     utl_IRWEnumM1DIter connectModeM1DItr(connectModeM1D, pinItr);
    //     for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
    //         rsrc = pinItr->GetTesterBusResourceItem();
    //         // Push resource into the context for access.
    //         Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    //         Core::Register &reg(hwc.getRegister());
    //         reg.setResource(hwc.getResource().getFirstResourceItem());
    //         unsigned int const dutCon(reg.read(PE_DUT_CONNECT));
    //         if ((dutCon & PE_DUT_CONNECT_PMU_CONNECT) == PE_DUT_CONNECT_PMU_CONNECT)
    //             *connectPathM1DItr = VI_TO_DUT;
    //         else
    //             *connectPathM1DItr = VI_DISCONNECTED;
    //         unsigned int const enVal((dutCon & PE_DUT_CONNECT_PMU_EN) >> PE_DUT_CONNECT_PMU_EN_OFFSET);
    //         *connectModeM1DItr = VI_MODE_LOCAL; // default to local in case of the path is disconnted
    //         if (enVal == 0)
    //             *connectModeM1DItr = VI_MODE_VM;
    //         else
    //             *connectModeM1DItr = VI_MODE_LOCAL;
    //     }
    // }

//     void readPmuVForce(
//         const PinML & pins,
//         FloatM1D & forceM1D,
//         FloatM1D & iClampM1D,
//         BoolM1D & iSinkEnableM1D,
//         BoolM1D & iSrcEnableM1D)
//     {
//         utl_IPinML iPins = UTL_GetInternalPinML(pins);
//         iPins.DisableInvalidPins();
//         Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
//         Core::Resource rsrc;
//         utl_IPinMLIter pinItr;
//         utl_IRWFloatM1DIter forceM1DItr(forceM1D, pinItr);
//         utl_IRWFloatM1DIter iClampM1DItr(iClampM1D, pinItr);
//         utl_IRWBoolM1DIter iSinkEnableM1DItr(iSinkEnableM1D, pinItr);
//         utl_IRWBoolM1DIter iSrcEnableM1DItr(iSrcEnableM1D, pinItr);
//         for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
//             rsrc = pinItr->GetTesterBusResourceItem();
//             // Push resource into the context for access.
//             Core::HWContext::ResourcePusher pushit(hwc, rsrc);
//             Core::Register &reg(hwc.getRegister());
//             reg.setResource(hwc.getResource().getFirstResourceItem());
//             *forceM1DItr = convertSignInt2Double(reg.read(PE_FV_REF), PE_FV_REF_VAL_LSB, PE_FV_REF_VAL);
//             *iClampM1DItr = convertInt2Double(reg.read(PE_ICLAMP_REF), PE_ICLAMP_REF_VAL_LSB);
//             if (!isSim()) {
//                 double const isink(convertInt2Double(reg.read(PE_ISINK_REF), PE_ISINK_REF_VAL_LSB));
//                 double const isrc(convertInt2Double(reg.read(PE_ISOURCE_REF), PE_ISOURCE_REF_VAL_LSB));
//                 *iSinkEnableM1DItr = isink < 0.0 ? true : false;
//                 *iSrcEnableM1DItr = isrc >= 0.0 ? true : false;
//             } else {
//                 double const force(convertSignInt2Double(reg.read(PE_FI_REF), PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
//                 *iSinkEnableM1DItr = force < 0.0 ? true : false;
//                 *iSrcEnableM1DItr = force >= 0.0 ? true : false;
//             }
// #if 0
//             std::cout << "readPmuVForce: vForce=" << (*forceM1DItr)
//                 << ", iClamp=" << (*iClampM1DItr)
//                 << ", vForceHw=0x" << std::hex << (reg.read(PE_FV_REF) & PE_FV_REF_VAL)
//                 << ", iClampHw=0x" << (reg.read(PE_ICLAMP_REF) & PE_ICLAMP_REF_VAL)
//                 << ", readHw(PE_FV_COR)=0x" << reg.read(PE_FV_COR)
//                 << ", readHw(PE_CSR)=0x" << reg.read(PE_CSR)
//                 << std::dec
//                 << std::endl;
// #endif
//         }
//     }

    // void readPmuVForce(const PinML & pins, FloatM1D & forceM1D, FloatM1D & iClampM1D)
    // {
    //     int const numPins(pins.GetNumPins());
    //     BoolM1D iSinkEnableM1D(numPins);
    //     BoolM1D iSrcEnableM1D(numPins);

    //     readPmuVForce(
    //         pins,
    //         forceM1D,
    //         iClampM1D,
    //         iSinkEnableM1D,
    //         iSrcEnableM1D);
    // }

//     void readPmuIForce(
//         const PinML & pins,
//         FloatM1D & forceM1D,
//         FloatM1D & vClampLoM1D,
//         FloatM1D & vClampHiM1D)
//     {
//         utl_IPinML iPins = UTL_GetInternalPinML(pins);
//         iPins.DisableInvalidPins();
//         Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
//         Core::Resource rsrc;
//         utl_IPinMLIter pinItr;
//         utl_IRWFloatM1DIter forceM1DItr(forceM1D, pinItr);
//         utl_IRWFloatM1DIter vClampLoM1DItr(vClampLoM1D, pinItr);
//         utl_IRWFloatM1DIter vClampHiM1DItr(vClampHiM1D, pinItr);
//         for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
//             rsrc = pinItr->GetTesterBusResourceItem();
//             // Push resource into the context for access.
//             Core::HWContext::ResourcePusher pushit(hwc, rsrc);
//             Core::Register &reg(hwc.getRegister());
//             reg.setResource(hwc.getResource().getFirstResourceItem());
//             *forceM1DItr = convertSignInt2Double(reg.read(PE_FI_REF), PE_FI_REF_VAL_LSB, PE_FI_REF_VAL);
//             *vClampHiM1DItr = convertSignInt2Double(reg.read(PE_VCH_REF), PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL);
//             *vClampLoM1DItr = convertSignInt2Double(reg.read(PE_VCL_REF), PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL);
// #if 0
//             std::cout << "readPmuIForce: vClampHi=" << (*vClampHiM1DItr)
//                 << ", vClampLo=" << (*vClampLoM1DItr)
//                 << ", vClampHiHw=0x" << std::hex << reg.read(PE_VCH_REF)
//                 << ", vClampLoHw=0x" << reg.read(PE_VCL_REF) << std::dec
//                 << std::endl;
// #endif
//         }
//     }

//     void readPmuIrange(const PinML & pins, FloatM1D & mrangeM1D)
//     {
//         utl_IPinML iPins = UTL_GetInternalPinML(pins);
//         iPins.DisableInvalidPins();
//         Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
//         Core::Resource rsrc;
//         utl_IPinMLIter pinItr;
//         utl_IRWFloatM1DIter mrangeM1DItr(mrangeM1D, pinItr);
//         for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
//             rsrc = pinItr->GetTesterBusResourceItem();
//             // Push resource into the context for access.
//             Core::HWContext::ResourcePusher pushit(hwc, rsrc);
//             Core::Register &reg(hwc.getRegister());
//             reg.setResource(hwc.getResource().getFirstResourceItem());
//             int const rangeBit((reg.read(PE_RNG) & PE_RNG_MI) >> PE_RNG_MI_OFFSET);
//             if (rangeBit == BIT_MI_RANGE_4uA)
//                 *mrangeM1DItr = MI_RANGE_4uA;
//             else if (rangeBit == BIT_MI_RANGE_40uA)
//                 *mrangeM1DItr = MI_RANGE_40uA;
//             else if (rangeBit == BIT_MI_RANGE_400uA)
//                 *mrangeM1DItr = MI_RANGE_400uA;
//             else
//                 *mrangeM1DItr = MI_RANGE_4mA;
// #if 0
//             std::cout << "readPmuIrange: miRange=" << *mrangeM1DItr
//                 << ", rangehw=0x" << std::hex << (reg.read(PE_RNG) & PE_RNG_MI) << std::dec
//                 << std::endl;
// #endif
//         }
//     }

//     void readPmuVrange(const PinML & pins, const ComplianceModeS cpm, FloatM1D & mrangeM1D)
//     {
//         utl_IPinML iPins = UTL_GetInternalPinML(pins);
//         iPins.DisableInvalidPins();
//         Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
//         Core::Resource rsrc;
//         utl_IPinMLIter pinItr;
//         utl_IRWFloatM1DIter mrangeM1DItr(mrangeM1D, pinItr);
//         for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
//             rsrc = pinItr->GetTesterBusResourceItem();
//             // Push resource into the context for access.
//             Core::HWContext::ResourcePusher pushit(hwc, rsrc);
//             Core::Register &reg(hwc.getRegister());
//             reg.setResource(hwc.getResource().getFirstResourceItem());
//             if (cpm == COMPLIANCE_MODE_12p5V) {
//                 unsigned int const rangeBit((reg.read(PE_RNG) & PE_RNG_MV_LV_RNG) >> PE_RNG_MV_LV_RNG_OFFSET);
//                 if (rangeBit == 1)
//                     *mrangeM1DItr = MV_RANGE_6p25V;
//                 else
//                     *mrangeM1DItr = MV_RANGE_12p5V;
//             } else {
//                 unsigned int const rangeBit((reg.read(PE_CSR) & PE_CSR_MV_HV_RNG) >> PE_CSR_MV_HV_RNG_OFFSET);
//                 if (rangeBit == 1)
//                     *mrangeM1DItr = MV_RANGE_25V;
//                 else
//                     *mrangeM1DItr = MV_RANGE_n2V;
//             }
// #if 0
//             std::cout << "readPmuVrange: mvRange=" << (*mrangeM1DItr) << std::endl;
// #endif
//         }
//     }

}; // namespace

//--------------------------------------------------------------------------------
// This section has the test functions to support both 12p5V and 25V compliance modes
//--------------------------------------------------------------------------------

// Required test that cannot be skipped.
// Figure out what Adapterboard to be used based what instrument is selected and SQA jig is used or not from the env.
void DoGlobalInit(int cpmIdx)
{
    // only one of the boards can be set at a time
    isPd3x  = pd3xRsrc.any();
    std::string adapterName("");
    if (isPd3x) {
        adapterName = "no_lb";
    } else {
        std::cout << "No PD3x instrument exists or PD3x_HUT_INST is not set." << std::endl;
    }

    IMPORT_UT_CONTEXT();
    {
        adapterNames[cpmIdx] = adapterName + (cpmIdx == 0 ? "_12p5V" : "_25V");
        //if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP")
        //    adapterNames[cpmIdx] += "_DxV";
        adapterPtrs[cpmIdx] = NULL;

        bool ABDone(false);
        Loadboard* lb = (Loadboard *)TR_FindSymbol(adapterNames[cpmIdx].c_str(), EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            std::cout << "Loadboard = NoLb"
                << ", Adapter = " << adapterNames[cpmIdx]
                << std::endl;
            SharedMemory::lock shmLock; // get semaphore to access shared memory
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            //CHECK(LoadedSites.GetLargestSite() == SITE_8); // 8 or 64 sites
            ABDone = true;
            adapterPtrs[cpmIdx] = lb;
        }
        CHECK(ABDone == true);
    }
}

void DoFVMV(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("FVMV")));

    if (!isPd3x) {
        std::cout << "Skipping FVMV: no PD3x instrument exists." << std::endl;
        return;
    }

    const double miRange(4e-3); // 4mA
    //const double miRange(4e-6); // 4uA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);

    if (isDebug)
        dbgPerTest = true;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("PG32");
        PinML oddPins("PG16_ODD");
        PinML evenPins("PG16_EVEN");
        CHECK(pins.Valid());
        CHECK(oddPins.Valid());
        CHECK(evenPins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        const int numPins(pins.GetNumPins());
        FloatM1D utlVoidAllM1D(numPins);
        utlVoidAllM1D = UTL_VOID;
        FloatM1D iMeasAllM1D(numPins);
        FloatM1D iExpectM1D(numPins, 0.0);
        FloatM1D iTolM1D(numPins, 0.10 * miRange); // 10% of miRange
        FloatM1D vTolM1D(numPins, 0.10 * mvRange); // 10% of mvRange

        for (int ii=0; ii < 2; ++ii) {
            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, 1); // 1. start trace

            // Group All, FV 0V, MI range 4mA, IClamp 2mA, 8 samples
            VI.Force(pins, VI_FORCE_V, 10e-3, 5.0, 2e-3);
            setTraceDbgNum(pins, 2); // 2. after Force 10mV and IClamp 2mA
            VI.SetMeasureIRange(pins, miRange);

            if (mvRange <= 6.25) {
                // Set to high accuracy mode before using 6.25V range
                VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
            }

            VI.SetMeasureVRange(pins, mvRange);
            setTraceDbgNum(pins, 3); // 3. after SetMeasureIRange
            VI.SetMeasureSamples(pins, 8);
            setTraceDbgNum(pins, 4); // 4. after SetMeasureSamples
            // Connect Group All,  for FV/MI
            Breakpoint("BeforeConnect");
            VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
            Breakpoint("AfterConnect");
            setTraceDbgNum(pins, 5); // 5. after Connect
            // MV on Group All
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            Breakpoint("AfterStartMeasure");
            setTraceDbgNum(pins, 6); // 6. after StartMeasure
            VI.ReadMeasureAverage(pins, iMeasAllM1D, utlVoidAllM1D);
            setTraceDbgNum(pins, 7); // 7. after ReadMeasureAverage
            if (isDebug) {
                VERBOSE_CHECK(checkClose(pins, iExpectM1D, iMeasAllM1D, iTolM1D));
            }
            // Group Even, FV 2V, IClamp 1mA
            VI.Force(evenPins, VI_FORCE_V, 2.0, 5.0, 1e-3);
            setTraceDbgNum(pins, 8); // 8. after Force 2V and IClamp 1mA on EvenPins
            // MV on Group All
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            setTraceDbgNum(pins, 9); // 9. after StartMeasure
            VI.ReadMeasureAverage(pins, iMeasAllM1D, utlVoidAllM1D);
            setTraceDbgNum(pins, 10); // 10. after ReadMeasureAverage
            if (isDebug) {
                VERBOSE_CHECK(checkClose(pins, iExpectM1D, iMeasAllM1D, iTolM1D));
            }
            // Group Even, FV 0V, IClamp 1mA
            VI.Force(evenPins, VI_FORCE_V, 0.0, 5.0, 1e-3);
            setTraceDbgNum(pins, 11); // 11. after Force 0V and IClamp 1mA on EvenPins
            // MV on Group All
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            setTraceDbgNum(pins, 12); // 12. after StartMeasure
            VI.ReadMeasureAverage(pins, iMeasAllM1D, utlVoidAllM1D);
            setTraceDbgNum(pins, 13); // 13. after ReadMeasureAverage
            if (isDebug) {
                VERBOSE_CHECK(checkClose(pins, iExpectM1D, iMeasAllM1D, iTolM1D));
            }
            // Group Odd, FV 2V, IClamp 2mA
            VI.Force(oddPins, VI_FORCE_V, 2.0, 5.0, 2e-3);
            setTraceDbgNum(pins, 14); // 14. after Force 2V and IClamp 2mA on OddPins
            // MV on Group All
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            setTraceDbgNum(pins, 15); // 15. after StartMeasure
            VI.ReadMeasureAverage(pins, iMeasAllM1D, utlVoidAllM1D);
            setTraceDbgNum(pins, 16); // 16. after ReadMeasureAverage
            if (isDebug) {
                VERBOSE_CHECK(checkClose(pins, iExpectM1D, iMeasAllM1D, iTolM1D));
            }
            // Group All FV 0V, IClamp 2mA
            VI.Force(pins, VI_FORCE_V, 0.0, 5.0, 2e-3);;
            setTraceDbgNum(pins, 17); // 17. after Force 0V and IClamp 2mA
            // Disconnect Group All
            VI.Disconnect(pins);
            setTraceDbgNum(pins, 18); // 18. after Disconnect
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoFVMI(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("FVMI")));

    if (!isPd3x) {
        std::cout << "Skipping FVMI: no PD3x instrument exists." << std::endl;
        return;
    }

    const double miRange(4e-3); // 4mA
    //const double miRange(4e-6); // 4uA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);

    if (isDebug)
        dbgPerTest = true;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("PG32");
        PinML oddPins("PG16_ODD");
        PinML evenPins("PG16_EVEN");
        CHECK(pins.Valid());
        CHECK(oddPins.Valid());
        CHECK(evenPins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        const int numPins(pins.GetNumPins());
        FloatM1D utlVoidAllM1D(numPins);
        utlVoidAllM1D = UTL_VOID;
        FloatM1D iMeasAllM1D(numPins);
        FloatM1D iExpectM1D(numPins, 0.0);
        FloatM1D iTolM1D(numPins, 0.10 * miRange); // 10% of miRange
        FloatM1D vTolM1D(numPins, 0.10 * mvRange); // 10% of mvRange

        for (int ii=0; ii < 2; ++ii) {
            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, 1); // 1. start trace

            // Group All, FV 0V, MI range 4mA, IClamp 1mA, 8 samples
            VI.Force(pins, VI_FORCE_V, 10e-3, 5.0, 1e-3);
            setTraceDbgNum(pins, 2); // 2. after Force 10mV and IClamp 1mA
            VI.SetMeasureIRange(pins, miRange);

            if (mvRange <= 6.25) {
                // Set to high accuracy mode before using 6.25V range
                VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
            }

            VI.SetMeasureVRange(pins, mvRange);
            setTraceDbgNum(pins, 3); // 3. after SetMeasureIRange
            VI.SetMeasureSamples(pins, 8);
            setTraceDbgNum(pins, 4); // 4. after SetMeasureSamples
            // Connect Group All,  for FV/MI
            Breakpoint("BeforeConnect");
            VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
            Breakpoint("AfterConnect");
            setTraceDbgNum(pins, 5); // 5. after Connect
            // MI on Group All
            VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            Breakpoint("AfterStartMeasure");
            setTraceDbgNum(pins, 6); // 6. after StartMeasure
            VI.ReadMeasureAverage(pins, iMeasAllM1D, utlVoidAllM1D);
            setTraceDbgNum(pins, 7); // 7. after ReadMeasureAverage
            if (isDebug) {
                VERBOSE_CHECK(checkClose(pins, iExpectM1D, iMeasAllM1D, iTolM1D));
            }
            // Group Even, FV 2V, IClamp 2mA
            VI.Force(evenPins, VI_FORCE_V, 2.0, 5.0, 2e-3);
            setTraceDbgNum(pins, 8); // 8. after Force 2V and IClamp 2mA on EvenPins
            // MI on Group All
            VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            setTraceDbgNum(pins, 9); // 9. after StartMeasure
            VI.ReadMeasureAverage(pins, iMeasAllM1D, utlVoidAllM1D);
            setTraceDbgNum(pins, 10); // 10. after ReadMeasureAverage
            if (isDebug) {
                VERBOSE_CHECK(checkClose(pins, iExpectM1D, iMeasAllM1D, iTolM1D));
            }
            // Group Even, FV 0V, IClamp 1mA
            VI.Force(evenPins, VI_FORCE_V, 0.0, 5.0, 1e-3);
            setTraceDbgNum(pins, 11); // 11. after Force 0V and IClamp 1mA on EvenPins
            // MI on Group All
            VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            setTraceDbgNum(pins, 12); // 12. after StartMeasure
            VI.ReadMeasureAverage(pins, iMeasAllM1D, utlVoidAllM1D);
            setTraceDbgNum(pins, 13); // 13. after ReadMeasureAverage
            if (isDebug) {
                VERBOSE_CHECK(checkClose(pins, iExpectM1D, iMeasAllM1D, iTolM1D));
            }
            // Group Odd, FV 2V, IClamp 2mA
            VI.Force(oddPins, VI_FORCE_V, 2.0, 5.0, 2e-3);
            setTraceDbgNum(pins, 14); // 14. after Force 2V and IClamp 2mA on OddPins
            // MI on Group All
            VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            setTraceDbgNum(pins, 15); // 15. after StartMeasure
            VI.ReadMeasureAverage(pins, iMeasAllM1D, utlVoidAllM1D);
            setTraceDbgNum(pins, 16); // 16. after ReadMeasureAverage
            if (isDebug) {
                VERBOSE_CHECK(checkClose(pins, iExpectM1D, iMeasAllM1D, iTolM1D));
            }
            // Group All FV 0V, IClamp 2mA
            VI.Force(pins, VI_FORCE_V, 0.0, 5.0, 2e-3);;
            setTraceDbgNum(pins, 17); // 17. after Force 0V and IClamp 2mA
            // Disconnect Group All
            VI.Disconnect(pins);
            setTraceDbgNum(pins, 18); // 18. after Disconnect
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoConnect_LOCAL_FVMI_4mA_sSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Connect_LOCAL_FVMI_4mA_sSwing")));

    if (!isPd3x) {
        std::cout << "Skipping Connect_LOCAL_FVMI_4mA_sSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double vForce(0.4); // small swing
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double iClamp(0.0);
    const double measDelay(10e-6);
    const double miRange(4e-3); // 4mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.Force(pins, VI_FORCE_V, 0.0_V, fvRange, iClamp);
            VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, measDelay);
            VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
            VI.Force(pins, VI_FORCE_V, 0.1_V, fvRange, iClamp);
            VI.Disconnect(pins);
            VI.Wait(pins); // add VI.Wait here to avoid reporting TIME.WaitForAllDelays for VI.Disconnect
            TIME.WaitForAllDelays();
            readPmuHwCfg(pins);
            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Force(pins, VI_FORCE_V, vForce, fvRange, iClamp); // small swing 0.4V
                TIME.WaitForAllDelays();
                {
                    // testing
                    Profiler p("VI.Connect_LOCAL_FVMI_4mA_sSwing");
                    VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.Force(pins, VI_FORCE_V, 0.0, fvRange, iClamp);
                TIME.WaitForAllDelays();
                {
                    // testing
                    Profiler p("VI.Disconnect_LOCAL_FVMI_4mA_sSwing");
                    VI.Disconnect(pins);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoConnect_LOCAL_FVMI_4mA_lSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Connect_LOCAL_FVMI_4mA_lSwing")));

    if (!isPd3x) {
        std::cout << "Skipping Connect_LOCAL_FVMI_4mA_lSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double vForce(2.0); // large swing
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double iClamp(0.0);
    const double measDelay(10e-6);
    const double miRange(4e-3); // 4mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.Force(pins, VI_FORCE_V, 0.0_V, fvRange, iClamp);
            VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, measDelay);
            VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
            VI.Force(pins, VI_FORCE_V, 0.1_V, fvRange, iClamp);
            VI.Disconnect(pins);
            VI.Wait(pins); // add VI.Wait here to avoid reporting TIME.WaitForAllDelays for VI.Disconnect
            TIME.WaitForAllDelays();
            readPmuHwCfg(pins);
            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Force(pins, VI_FORCE_V, vForce, fvRange, iClamp); // large swing 2V
                TIME.WaitForAllDelays();
                {
                    // testing
                    Profiler p("VI.Connect_LOCAL_FVMI_4mA_lSwing");
                    VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.Force(pins, VI_FORCE_V, 0.0, fvRange, iClamp);
                TIME.WaitForAllDelays();
                {
                    // testing
                    Profiler p("VI.Disconnect_LOCAL_FVMI_4mA_lSwing");
                    VI.Disconnect(pins);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoConnect_LOCAL_FVMI_4uA_sSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Connect_LOCAL_FVMI_4uA_sSwing")));

    if (!isPd3x) {
        std::cout << "Skipping Connect_LOCAL_FVMI_4uA_sSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double vForce(0.4); // small swing
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double iClamp(0.0);
    const double measDelay(10e-6);
    const double miRange(4e-6); // 4uA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.Force(pins, VI_FORCE_V, 0.0_V, fvRange, iClamp);
            VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, measDelay);
            VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
            VI.Force(pins, VI_FORCE_V, 0.1_V, fvRange, iClamp);
            VI.Disconnect(pins);
            VI.Wait(pins); // add VI.Wait here to avoid reporting TIME.WaitForAllDelays for VI.Disconnect
            TIME.WaitForAllDelays();
            readPmuHwCfg(pins);
            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Force(pins, VI_FORCE_V, vForce, fvRange, iClamp); // small swing 0.4V
                TIME.WaitForAllDelays();
                {
                    // testing
                    Profiler p("VI.Connect_LOCAL_FVMI_4uA_sSwing");
                    VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.Force(pins, VI_FORCE_V, 0.0, fvRange, iClamp);
                TIME.WaitForAllDelays();
                {
                    // testing
                    Profiler p("VI.Disconnect_LOCAL_FVMI_4uA_sSwing");
                    VI.Disconnect(pins);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoConnect_LOCAL_FVMI_4uA_lSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Connect_LOCAL_FVMI_4uA_lSwing")));

    if (!isPd3x) {
        std::cout << "Skipping Connect_LOCAL_FVMI_4uA_lSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double vForce(2.0); // large swing
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double iClamp(0.0);
    const double measDelay(10e-6);
    const double miRange(4e-6); // 4uA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.Force(pins, VI_FORCE_V, 0.0_V, fvRange, iClamp);
            VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, measDelay);
            VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
            VI.Force(pins, VI_FORCE_V, 0.1_V, fvRange, iClamp);
            VI.Disconnect(pins);
            VI.Wait(pins); // add VI.Wait here to avoid reporting TIME.WaitForAllDelays for VI.Disconnect
            TIME.WaitForAllDelays();
            readPmuHwCfg(pins);
            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Force(pins, VI_FORCE_V, vForce, fvRange, iClamp); // large swing 2V
                TIME.WaitForAllDelays();
                {
                    // testing
                    Profiler p("VI.Connect_LOCAL_FVMI_4uA_lSwing");
                    VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.Force(pins, VI_FORCE_V, 0.0, fvRange, iClamp);
                TIME.WaitForAllDelays();
                {
                    // testing
                    Profiler p("VI.Disconnect_LOCAL_FVMI_4uA_lSwing");
                    VI.Disconnect(pins);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoConnect_VM(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Connect_VM")));

    if (!isPd3x) {
        std::cout << "Skipping Connect_VM: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double vForce(0.01); // small swing
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double iClamp(0.0);
    const double measDelay(10e-6);
    const double miRange(4e-6); // 4uA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.Force(pins, VI_FORCE_V, vForce, fvRange, iClamp);
            VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, measDelay);
            VI.Wait(pins);
            TIME.WaitForAllDelays();
            readPmuHwCfg(pins);
            for (int ii=0; ii<loopSize; ++ii)
            {
                {
                    // testing
                    Profiler p("VI.Connect_VM");
                    VI.Connect(pins,VI_TO_DUT,VI_MODE_VM);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                {
                    // testing
                    Profiler p("VI.Disconnect_VM");
                    VI.Disconnect(pins);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoForce_FORCE_I_Mi4mA_sSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Force_FORCE_I_Mi4mA_sSwing")));

    if (!isPd3x) {
        std::cout << "Skipping Force_FORCE_I_Mi4mA_sSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double iForce(0.4e-3);  // small swing 0.4mA
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double vClamp(0.0);
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.ForceI(pins, 0.0_mA, fiRange);
            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.ForceV(pins, 0.0_V, fvRange);
                VI.SetMeasureIRange(pins, miRange);
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    // testing
                    Profiler p("VI.Force_FORCE_I_Mi4mA_sSwing");
                    VI.Force(pins, VI_FORCE_I, iForce, fiRange, vClamp); // small swing 0.4mA
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceI(pins, 0.0_mA, fiRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoForce_FORCE_I_Mi4mA_lSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Force_FORCE_I_Mi4mA_lSwing")));

    if (!isPd3x) {
        std::cout << "Skipping Force_FORCE_I_Mi4mA_lSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double iForce(2e-3);  // large swing 2mA
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double vClamp(0.0);
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.ForceI(pins, 0.0_mA, fiRange);
            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.ForceV(pins, 0.0_V, fvRange);
                VI.SetMeasureIRange(pins, miRange);
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    // testing
                    Profiler p("VI.Force_FORCE_I_Mi4mA_lSwing");
                    VI.Force(pins, VI_FORCE_I, iForce, fiRange, vClamp); // large swing 2mA
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceI(pins, 0.0_mA, fiRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoForce_FORCE_I_Mi4uA_sSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Force_FORCE_I_Mi4uA_sSwing")));

    if (!isPd3x) {
        std::cout << "Skipping Force_FORCE_I_Mi4uA_sSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double iForce(0.4e-3);  // small swing 0.4mA
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-6); // 4uA
    const double vClamp(0.0);
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.ForceI(pins, 0.0_mA, fiRange);
            TIME.WaitForAllDelays();

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.ForceV(pins, 0.0_V, fvRange);
                VI.SetMeasureIRange(pins, miRange);
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    // testing
                    Profiler p("VI.Force_FORCE_I_Mi4uA_sSwing");
                    VI.Force(pins, VI_FORCE_I, iForce, fiRange, vClamp); // small swing 0.4uA
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceI(pins, 0.0_mA, fiRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoForce_FORCE_I_Mi4uA_lSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Force_FORCE_I_Mi4uA_lSwing")));

    if (!isPd3x) {
        std::cout << "Skipping Force_FORCE_I_Mi4uA_lSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double iForce(2e-3);  // large swing 2mA
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-6); // 4uA
    const double vClamp(0.0);
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.ForceI(pins, 0.0_mA, fiRange);
            TIME.WaitForAllDelays();

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.ForceV(pins, 0.0_V, fvRange);
                VI.SetMeasureIRange(pins, miRange);
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    // testing
                    Profiler p("VI.Force_FORCE_I_Mi4uA_lSwing");
                    VI.Force(pins, VI_FORCE_I, iForce, fiRange, vClamp); // large swing 2uA
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceI(pins, 0.0_mA, fiRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoForceI_sSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("ForceI_sSwing")));

    if (!isPd3x) {
        std::cout << "Skipping ForceI_sSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double iForce(0.4e-3);  // small swing 0.4mA
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double vClamp(0.0);
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.Force(pins, VI_FORCE_I, 0.0_mA, fiRange, vClamp);
            TIME.WaitForAllDelays();

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, measDelay);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    // testing
                    Profiler p("VI.ForceI_sSwing");
                    VI.ForceI(pins, iForce, fiRange); // small swing 0.4mA
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.Force(pins, VI_FORCE_I, 0.0_mA, fiRange, vClamp);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoForceI_lSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("ForceI_lSwing")));

    if (!isPd3x) {
        std::cout << "Skipping ForceI_lSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double iForce(2e-3);  // large swing 2mA
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double vClamp(0.0);
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.Force(pins, VI_FORCE_I, 0.0_mA, fiRange, vClamp);
            TIME.WaitForAllDelays();

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, measDelay);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    // testing
                    Breakpoint("ForceI_lSwing: before ForceI");
                    Profiler p("VI.ForceI_lSwing");
                    VI.ForceI(pins, iForce, fiRange); // large swing 2mA
                    TIME.WaitForAllDelays();
                    Breakpoint("ForceI_lSwing: after ForceI");
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.Force(pins, VI_FORCE_I, 0.0_mA, fiRange, vClamp);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoForce_FORCE_V_Mi4mA_sSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Force_FORCE_V_Mi4mA_sSwing")));

    if (!isPd3x) {
        std::cout << "Skipping Force_FORCE_V_Mi4mA_sSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double vForce(0.4);  // small swing 0.4V
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double iClamp(0.0);   // 0mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.SetClampsI(pins, iClamp, iClamp);
            VI.ForceV(pins, 0.0_V, fvRange);
            TIME.WaitForAllDelays();

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.SetMeasureIRange(pins, miRange);
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    Breakpoint("Force_FORCE_V_Mi4mA_sSwing: before Force");
                    Profiler p("VI.Force_FORCE_V_Mi4mA_sSwing");
                    VI.Force(pins, VI_FORCE_V, vForce, fvRange, iClamp); // small swing 0.4V
                    TIME.WaitForAllDelays();
                    Breakpoint("Force_FORCE_V_Mi4mA_sSwing: after Force");
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0_V, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoForce_FORCE_V_Mi4mA_lSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Force_FORCE_V_Mi4mA_lSwing")));

    if (!isPd3x) {
        std::cout << "Skipping Force_FORCE_V_Mi4mA_lSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double vForce(2.0);  // large swing 2V
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double iClamp(0.0);   // 0mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.SetClampsI(pins, iClamp, iClamp);
            VI.ForceV(pins, 0.0_V, fvRange);
            TIME.WaitForAllDelays();

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.SetMeasureIRange(pins, miRange);
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    // testing
                    Breakpoint("Force_FORCE_V_Mi4mA_lSwing: before Force");
                    Profiler p("VI.Force_FORCE_V_Mi4mA_lSwing");
                    VI.Force(pins, VI_FORCE_V, vForce, fvRange, iClamp); // large swing 2V
                    TIME.WaitForAllDelays();
                    Breakpoint("Force_FORCE_V_Mi4mA_lSwing: after Force");
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0_V, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoForce_FORCE_V_Mi4uA_sSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Force_FORCE_V_Mi4uA_sSwing")));

    if (!isPd3x) {
        std::cout << "Skipping Force_FORCE_V_Mi4uA_sSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double vForce(0.4);  // small swing 0.4V
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-6); // 4uA
    const double iClamp(0.0);   // 0mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.SetClampsI(pins, iClamp, iClamp);
            VI.ForceV(pins, 0.0_V, fvRange);
            TIME.WaitForAllDelays();

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.SetMeasureIRange(pins, miRange);
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    Breakpoint("Force_FORCE_V_Mi4uA_sSwing: before Force");
                    Profiler p("VI.Force_FORCE_V_Mi4uA_sSwing");
                    VI.Force(pins, VI_FORCE_V, vForce, fvRange, iClamp); // small swing 0.4V
                    TIME.WaitForAllDelays();
                    Breakpoint("Force_FORCE_V_Mi4uA_sSwing: after Force");
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0_V, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoForce_FORCE_V_Mi4uA_lSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Force_FORCE_V_Mi4uA_lSwing")));

    if (!isPd3x) {
        std::cout << "Skipping Force_FORCE_V_Mi4uA_lSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double vForce(2.0);  // large swing 2V
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-6); // 4uA
    const double iClamp(0.0);   // 0mA
    //const double miRange(4e-6); // 4uA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.SetClampsI(pins, iClamp, iClamp);
            VI.ForceV(pins, 0.0_V, fvRange);
            TIME.WaitForAllDelays();

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.SetMeasureIRange(pins, miRange);
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    // testing
                    Breakpoint("Force_FORCE_V_Mi4uA_lSwing: before Force");
                    Profiler p("VI.Force_FORCE_V_Mi4uA_lSwing");
                    VI.Force(pins, VI_FORCE_V, vForce, fvRange, iClamp); // large swing 2V
                    TIME.WaitForAllDelays();
                    Breakpoint("Force_FORCE_V_Mi4uA_lSwing: after Force");
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0_V, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoForceV_sSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("ForceV_sSwing")));

    if (!isPd3x) {
        std::cout << "Skipping ForceV_sSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double vForce(0.4);  // small swing 0.4V
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double vClamp(0.0);   // 0V
    const double iClamp(0.0);   // 0mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.Force(pins, VI_FORCE_V, 0.0_V, fvRange, iClamp);
            TIME.WaitForAllDelays();

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, measDelay);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    Profiler p("VI.ForceV_sSwing");
                    VI.ForceV(pins, vForce, fvRange); // small swing 0.4V
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.Force(pins, VI_FORCE_V, 0.0_V, fvRange, iClamp);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

void DoForceV_lSwing(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("ForceV_lSwing")));

    if (!isPd3x) {
        std::cout << "Skipping ForceV_lSwing: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(100);
    const double vForce(2.0);  // large swing 2V
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double vClamp(0.0);   // 0V
    const double iClamp(0.0);   // 0mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            // pre-condition
            VI.Force(pins, VI_FORCE_V, 0.0_V, fvRange, iClamp);
            TIME.WaitForAllDelays();

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, measDelay);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    Profiler p("VI.ForceV_lSwing");
                    VI.ForceV(pins, vForce, fvRange); // large swing 2V
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.Force(pins, VI_FORCE_V, 0.0_V, fvRange, iClamp);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }
            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MI to MV
void DoMeasureVAverage_FIMV_1spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureVAverage_FIMV_1spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureVAverage_FIMV_1spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(1);
    const double vForce(1.5);
    const double iForce(2e-3);
    const double fvRange(5.0);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceI(pins, iForce);
                VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM1D MeasResult;
                {
                    Profiler p("VI.MeasureVAverage_FIMV_1spl");
                    // testing: switching from MI to MV
                    VI.MeasureVAverage(pins, MeasResult, 2.0);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);

                // post-condition
                VI.ForceI(pins, 0.0);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// No switching from MI to MV
void DoMeasureVAverage_FIMV_128spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureVAverage_FIMV_128spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureVAverage_FIMV_128spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(128);
    const double vForce(1.5);
    const double iForce(2e-3);
    const double fvRange(5.0);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceI(pins, iForce);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM1D MeasResult;
                {
                    Profiler p("VI.MeasureVAverage_FIMV_128spl");
                    // testing: no switching from MI to MV
                    VI.MeasureVAverage(pins, MeasResult, 2.0);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceI(pins, 0.0);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// No switching from MI to MV
void DoMeasureVAverage_FIMV_1000spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureVAverage_FIMV_1000spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureVAverage_FIMV_1000spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(1000);
    const double vForce(1.5);
    const double iForce(2e-3);
    const double fvRange(5.0);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceI(pins, iForce);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM1D MeasResult;
                {
                    Profiler p("VI.MeasureVAverage_FIMV_1000spl");
                    // testing: no switching from MI to MV
                    VI.MeasureVAverage(pins, MeasResult, 2.0);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceI(pins, 0.0);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// No switching from MI to MV
void DoMeasureVAverage_FIMV_10000spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureVAverage_FIMV_10000spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureVAverage_FIMV_10000spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(10000);
    const double vForce(1.5);
    const double iForce(2e-3);
    const double fvRange(5.0);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceI(pins, iForce);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM1D MeasResult;
                {
                    Profiler p("VI.MeasureVAverage_FIMV_10000spl");
                    // testing: no switching from MI to MV
                    VI.MeasureVAverage(pins, MeasResult, 2.0);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceI(pins, 0.0);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MV to MI
void DoMeasureIAverage_FVMI_Mi4mA_1spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureIAverage_FVMI_Mi4mA_1spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureIAverage_FVMI_Mi4mA_1spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(1);
    const double vForce(0.1);
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double miRange(4e-3); // 4mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceV(pins, vForce, fvRange);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM1D MeasResult;
                {
                    Profiler p("VI.MeasureIAverage_FVMI_Mi4mA_1spl");
                    // testing: switching from MV to IM
                    VI.MeasureIAverage(pins, MeasResult, 2_mA);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MV to MI
void DoMeasureIAverage_FVMI_Mi4mA_128spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureIAverage_FVMI_Mi4mA_128spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureIAverage_FVMI_Mi4mA_128spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(128);
    const double vForce(0.1);
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double miRange(4e-3); // 4mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceV(pins, vForce, fvRange);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM1D MeasResult;
                {
                    Profiler p("VI.MeasureIAverage_FVMI_Mi4mA_128spl");
                    // testing: switching from MV to IM
                    VI.MeasureIAverage(pins, MeasResult, 2_mA);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MV to MI
void DoMeasureIAverage_FVMI_Mi4mA_1000spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureIAverage_FVMI_Mi4mA_1000spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureIAverage_FVMI_Mi4mA_1000spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(1000);
    const double vForce(0.1);
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double miRange(4e-3); // 4mA
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceV(pins, vForce, fvRange);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM1D MeasResult;
                {
                    Profiler p("VI.MeasureIAverage_FVMI_Mi4mA_1000spl");
                    // testing: switching from MV to IM
                    VI.MeasureIAverage(pins, MeasResult, 2_mA);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MV to MI
void DoMeasureIAverage_FVMI_Mi4mA_10000spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureIAverage_FVMI_Mi4mA_10000spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureIAverage_FVMI_Mi4mA_10000spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(10000);
    const double vForce(0.1);
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double miRange(4e-3); // 4mA
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceV(pins, vForce, fvRange);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM1D MeasResult;
                {
                    Profiler p("VI.MeasureIAverage_FVMI_Mi4mA_10000spl");
                    // testing: switching from MV to IM
                    VI.MeasureIAverage(pins, MeasResult, 2_mA);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MV to MI
void DoMeasureIAverage_FVMI_Mi4uA_1spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureIAverage_FVMI_Mi4uA_1spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureIAverage_FVMI_Mi4uA_1spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(1);
    const double vForce(0.1);
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double miRange(4e-6); // 4uA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceV(pins, vForce, fvRange);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM1D MeasResult;
                {
                    Breakpoint("ForceI_lSwing: before MeasureIAverage");
                    Profiler p("VI.MeasureIAverage_FVMI_Mi4uA_1spl");
                    // testing: switching from MV to IM
                    VI.MeasureIAverage(pins, MeasResult, 2_mA);
                    TIME.WaitForAllDelays();
                    Breakpoint("ForceI_lSwing: after MeasureIAverage");
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MV to MI
void DoMeasureIAverage_FVMI_Mi4uA_128spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureIAverage_FVMI_Mi4uA_128spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureIAverage_FVMI_Mi4uA_128spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(128);
    const double vForce(0.1);
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double miRange(4e-6); // 4uA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceV(pins, vForce, fvRange);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM1D MeasResult;
                {
                    Profiler p("VI.MeasureIAverage_FVMI_Mi4uA_128spl");
                    // testing: switching from MV to IM
                    VI.MeasureIAverage(pins, MeasResult, 2_mA);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MV to MI
void DoMeasureIAverage_FVMI_Mi4uA_1000spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureIAverage_FVMI_Mi4uA_1000spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureIAverage_FVMI_Mi4uA_1000spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(1000);
    const double vForce(0.1);
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double miRange(4e-6); // 4uA
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceV(pins, vForce, fvRange);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM1D MeasResult;
                {
                    Profiler p("VI.MeasureIAverage_FVMI_Mi4uA_1000spl");
                    // testing: switching from MV to IM
                    VI.MeasureIAverage(pins, MeasResult, 2_mA);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MV to MI
void DoMeasureIAverage_FVMI_Mi4uA_10000spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureIAverage_FVMI_Mi4uA_10000spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureIAverage_FVMI_Mi4uA_10000spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(10000);
    const double vForce(0.1);
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double miRange(4e-6); // 4uA
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceV(pins, vForce, fvRange);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM1D MeasResult;
                {
                    Profiler p("VI.MeasureIAverage_FVMI_Mi4uA_10000spl");
                    // testing: switching from MV to IM
                    VI.MeasureIAverage(pins, MeasResult, 2_mA);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// No switching from MI to MV
void DoMeasureVSamples_FIMV_1spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureVSamples_FIMV_1spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureVSamples_FIMV_1spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(1);
    const double vForce(1.5);
    const double iForce(2e-3);
    const double fvRange(5.0);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceI(pins, iForce);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM2D MeasResult;
                {
                    Profiler p("VI.MeasureVSamples_FIMV_1spl");
                    // testing: no switching from MI to MV
                    VI.MeasureVSamples(pins, MeasResult, 2.0);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);

                // post-condition
                VI.ForceI(pins, 0.0);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// No switching from MI to MV
void DoMeasureVSamples_FIMV_128spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureVSamples_FIMV_128spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureVSamples_FIMV_128spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(128);
    const double vForce(1.5);
    const double iForce(2e-3);
    const double fvRange(5.0);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceI(pins, iForce);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM2D MeasResult;
                {
                    Profiler p("VI.MeasureVSamples_FIMV_128spl");
                    // testing: no switching from MI to MV
                    VI.MeasureVSamples(pins, MeasResult, 2.0);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceI(pins, 0.0);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// No switching from MI to MV
void DoMeasureVSamples_FIMV_1000spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureVSamples_FIMV_1000spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureVSamples_FIMV_1000spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(1000);
    const double vForce(1.5);
    const double iForce(2e-3);
    const double fvRange(5.0);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceI(pins, iForce);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM2D MeasResult;
                {
                    Profiler p("VI.MeasureVSamples_FIMV_1000spl");
                    // testing: no switching from MI to MV
                    VI.MeasureVSamples(pins, MeasResult, 2.0);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceI(pins, 0.0);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// No switching from MI to MV
void DoMeasureVSamples_FIMV_10000spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("MeasureVSamples_FIMV_10000spl")));

    if (!isPd3x) {
        std::cout << "Skipping MeasureVSamples_FIMV_10000spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(10000);
    const double vForce(1.5);
    const double iForce(2e-3);
    const double fvRange(5.0);
    const double measDelay(10e-6);
    const double fiRange(4e-3); // 4mA
    const double miRange(4e-3); // 4mA
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const double mvRange(mvRanges[cpmIdx]);
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSizeMeas; ++pinIdx)
        {
            const PinML pins(pinNamesMeas[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<loopSize; ++ii)
            {
                // pre-condition
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceI(pins, iForce);
                VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                FloatM2D MeasResult;
                {
                    Profiler p("VI.MeasureVSamples_FIMV_10000spl");
                    // testing: no switching from MI to MV
                    VI.MeasureVSamples(pins, MeasResult, 2.0);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceI(pins, 0.0);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MV to MI
void DoStartMeasure_FVMI_Mi4uA_1spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("StartMeasure_FVMI_Mi4uA_1spl")));

    if (!isPd3x) {
        std::cout << "Skipping StartMeasure_FVMI_Mi4uA_1spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(1);
    const double vForce(0.1);
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double miRange(4e-6); // 4uA
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<1/*loopSize*/; ++ii)
            {
                // pre-condition
                FloatM1D MeasResult;
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceV(pins, vForce, fvRange);
                VI.MeasureVAverage(pins, MeasResult, 2_mA);
                //VI.MeasureIAverage(pins, MeasResult, 2_mA);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    Profiler p("VI.StartMeasure_FVMI_Mi4uA_1spl");
                    // testing: switching from MV to IM
                    VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                    TIME.WaitForAllDelays();
                    VI.ReadMeasureAverage(pins, MeasResult, 2_mA);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MV to MI
void DoStartMeasure_FVMI_Mi4uA_128spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("StartMeasure_FVMI_Mi4uA_128spl")));

    if (!isPd3x) {
        std::cout << "Skipping StartMeasure_FVMI_Mi4uA_128spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(128);
    const double vForce(0.1);
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double miRange(4e-6); // 4uA
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<1/*loopSize*/; ++ii)
            {
                // pre-condition
                FloatM1D MeasResult;
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceV(pins, vForce, fvRange);
                VI.MeasureVAverage(pins, MeasResult, 2_mA);
                //VI.MeasureIAverage(pins, MeasResult, 2_mA);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    Profiler p("VI.StartMeasure_FVMI_Mi4uA_128spl");
                    // testing: switching from MV to IM
                    VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                    TIME.WaitForAllDelays();
                    VI.ReadMeasureAverage(pins, MeasResult, 2_mA);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MV to MI
void DoStartMeasure_FVMI_Mi4uA_1000spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("StartMeasure_FVMI_Mi4uA_1000spl")));

    if (!isPd3x) {
        std::cout << "Skipping StartMeasure_FVMI_Mi4uA_1000spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(1000);
    const double vForce(0.1);
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double miRange(4e-6); // 4uA
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<1/*loopSize*/; ++ii)
            {
                // pre-condition
                FloatM1D MeasResult;
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceV(pins, vForce, fvRange);
                VI.MeasureVAverage(pins, MeasResult, 2_mA);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    Profiler p("VI.StartMeasure_FVMI_Mi4uA_1000spl");
                    // testing: switching from MV to IM
                    VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                    TIME.WaitForAllDelays();
                    VI.ReadMeasureAverage(pins, MeasResult, 2_mA);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

// Switching from MV to MI
void DoStartMeasure_FVMI_Mi4uA_10000spl(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("StartMeasure_FVMI_Mi4uA_10000spl")));

    if (!isPd3x) {
        std::cout << "Skipping StartMeasure_FVMI_Mi4uA_10000spl: no PD3x instrument exists." << std::endl;
        return;
    }

    const int sample(10000);
    const double vForce(0.1);
    const double fvRanges[cpmSize] = { 12.5, 25.0 };
    const double fvRange(fvRanges[cpmIdx]);
    const double measDelay(10e-6);
    const double miRange(4e-6); // 4uA
    int traceNum(0);

    IMPORT_UT_CONTEXT();
    {
        for (int pinIdx(0); pinIdx < pinSize; ++pinIdx)
        {
            const PinML pins(pinNames[pinIdx]);
            CHECK(pins.Valid());

            clearFifoQueue(pins); // clean FIFO queue status bit (31)
            setTraceDbgNum(pins, ++traceNum); // start trace

            for (int ii=0; ii<1/*loopSize*/; ++ii)
            {
                // pre-condition
                FloatM1D MeasResult;
                VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
                VI.SetMeasureSamples(pins, sample);
                VI.SetMeasureDelay(pins, measDelay);
                VI.SetMeasureIRange(pins, miRange);
                VI.ForceV(pins, vForce, fvRange);
                VI.MeasureVAverage(pins, MeasResult, 2_mA);
                VI.Wait(pins);
                TIME.WaitForAllDelays();
                readPmuHwCfg(pins);
                {
                    Profiler p("VI.StartMeasure_FVMI_Mi4uA_10000spl");
                    // testing: switching from MV to IM
                    VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                    TIME.WaitForAllDelays();
                    VI.ReadMeasureAverage(pins, MeasResult, 2_mA);
                    TIME.WaitForAllDelays();
                }
                readPmuHwCfg(pins);
                // post-condition
                VI.ForceV(pins, 0.0, fvRange);
                VI.Disconnect(pins);
                TIME.WaitForAllDelays();
            }

            if (checkFifoQueue(pins))
                std::cout << "FIFO queue is full or near full" << std::endl;
        }
    }
}

//--------------------------------------------------------------------------------
// This section has the 12p5V compliance mode tests
//--------------------------------------------------------------------------------

// Required test that cannot be skipped for the 12p5 compliance mode.
// Figure out what Adapterboard to be used based what instrument is selected and SQA jig is used or not from the env.
#if ENABLE_GlobalInit_12p5V
TEST(GlobalInit_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoGlobalInit(cpmIdx12p5V);
}
#endif

#if ENABLE_FVMV_12p5V
TEST(FVMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoFVMV(cpmIdx12p5V);
}
#endif

#if ENABLE_FVMI_12p5V
TEST(FVMI_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoFVMI(cpmIdx12p5V);
}
#endif

#if ENABLE_Connect_LOCAL_FVMI_4mA_sSwing_12p5V
TEST(Connect_LOCAL_FVMI_4mA_sSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConnect_LOCAL_FVMI_4mA_sSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_Connect_LOCAL_FVMI_4mA_lSwing_12p5V
TEST(Connect_LOCAL_FVMI_4mA_lSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConnect_LOCAL_FVMI_4mA_lSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_Connect_LOCAL_FVMI_4uA_sSwing_12p5V
TEST(Connect_LOCAL_FVMI_4uA_sSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConnect_LOCAL_FVMI_4uA_sSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_Connect_LOCAL_FVMI_4uA_lSwing_12p5V
TEST(Connect_LOCAL_FVMI_4uA_lSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConnect_LOCAL_FVMI_4uA_lSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_Connect_VM_12p5V
TEST(Connect_VM_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConnect_VM(cpmIdx12p5V);
}
#endif

#if ENABLE_Force_FORCE_I_Mi4mA_sSwing_12p5V
TEST(Force_FORCE_I_Mi4mA_sSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_I_Mi4mA_sSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_Force_FORCE_I_Mi4mA_lSwing_12p5V
TEST(Force_FORCE_I_Mi4mA_lSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_I_Mi4mA_lSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_Force_FORCE_I_Mi4uA_sSwing_12p5V
TEST(Force_FORCE_I_Mi4uA_sSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_I_Mi4uA_sSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_Force_FORCE_I_Mi4uA_lSwing_12p5V
TEST(Force_FORCE_I_Mi4uA_lSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_I_Mi4uA_lSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_ForceI_sSwing_12p5V
TEST(ForceI_sSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForceI_sSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_ForceI_lSwing_12p5V
TEST(ForceI_lSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForceI_lSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_Force_FORCE_V_Mi4mA_sSwing_12p5V
TEST(Force_FORCE_V_Mi4mA_sSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_V_Mi4mA_sSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_Force_FORCE_V_Mi4mA_lSwing_12p5V
TEST(Force_FORCE_V_Mi4mA_lSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_V_Mi4mA_lSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_Force_FORCE_V_Mi4uA_sSwing_12p5V
TEST(Force_FORCE_V_Mi4uA_sSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_V_Mi4uA_sSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_Force_FORCE_V_Mi4uA_lSwing_12p5V
TEST(Force_FORCE_V_Mi4uA_lSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_V_Mi4uA_lSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_ForceV_sSwing_12p5V
TEST(ForceV_sSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForceV_sSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_ForceV_lSwing_12p5V
TEST(ForceV_lSwing_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForceV_lSwing(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureVAverage_FIMV_1spl_12p5V
TEST(MeasureVAverage_FIMV_1spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVAverage_FIMV_1spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureVAverage_FIMV_128spl_12p5V
TEST(MeasureVAverage_FIMV_128spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVAverage_FIMV_128spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureVAverage_FIMV_1000spl_12p5V
TEST(MeasureVAverage_FIMV_1000spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVAverage_FIMV_1000spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureVAverage_FIMV_10000spl_12p5V
TEST(MeasureVAverage_FIMV_10000spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVAverage_FIMV_10000spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4mA_1spl_12p5V
TEST(MeasureIAverage_FVMI_Mi4mA_1spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4mA_1spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4mA_128spl_12p5V
TEST(MeasureIAverage_FVMI_Mi4mA_128spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4mA_128spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4mA_1000spl_12p5V
TEST(MeasureIAverage_FVMI_Mi4mA_1000spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4mA_1000spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4mA_10000spl_12p5V
TEST(MeasureIAverage_FVMI_Mi4mA_10000spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4mA_10000spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4uA_1spl_12p5V
TEST(MeasureIAverage_FVMI_Mi4uA_1spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4uA_1spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4uA_128spl_12p5V
TEST(MeasureIAverage_FVMI_Mi4uA_128spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4uA_128spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4uA_1000spl_12p5V
TEST(MeasureIAverage_FVMI_Mi4uA_1000spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4uA_1000spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4uA_10000spl_12p5V
TEST(MeasureIAverage_FVMI_Mi4uA_10000spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4uA_10000spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureVSamples_FIMV_1spl_12p5V
TEST(MeasureVSamples_FIMV_1spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVSamples_FIMV_1spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureVSamples_FIMV_128spl_12p5V
TEST(MeasureVSamples_FIMV_128spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVSamples_FIMV_128spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureVSamples_FIMV_1000spl_12p5V
TEST(MeasureVSamples_FIMV_1000spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVSamples_FIMV_1000spl(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureVSamples_FIMV_10000spl_12p5V
TEST(MeasureVSamples_FIMV_10000spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVSamples_FIMV_10000spl(cpmIdx12p5V);
}
#endif

#if ENABLE_StartMeasure_FVMI_Mi4uA_1spl_12p5V
TEST(StartMeasure_FVMI_Mi4uA_1spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoStartMeasure_FVMI_Mi4uA_1spl(cpmIdx12p5V);
}
#endif

#if ENABLE_StartMeasure_FVMI_Mi4uA_128spl_12p5V
TEST(StartMeasure_FVMI_Mi4uA_128spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoStartMeasure_FVMI_Mi4uA_128spl(cpmIdx12p5V);
}
#endif

#if ENABLE_StartMeasure_FVMI_Mi4uA_1000spl_12p5V
TEST(StartMeasure_FVMI_Mi4uA_1000spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoStartMeasure_FVMI_Mi4uA_1000spl(cpmIdx12p5V);
}
#endif

#if ENABLE_StartMeasure_FVMI_Mi4uA_10000spl_12p5V
TEST(StartMeasure_FVMI_Mi4uA_10000spl_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoStartMeasure_FVMI_Mi4uA_10000spl(cpmIdx12p5V);
}
#endif

// In unit test environment, END_OF_TEST event is not called between multiple executions of the test, this leaves
// certain objects and setups uncleared. This test is added to avoid that.
TEST(EndOfTest_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

//--------------------------------------------------------------------------------
// This section has the 25V compliance mode tests
//--------------------------------------------------------------------------------

// Required test that cannot be skipped for the 25V compliance mode.
// Figure out what Adapterboard to be used based what instrument is selected and SQA jig is used or not from the env.
#if ENABLE_GlobalInit_25V
TEST(GlobalInit_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoGlobalInit(cpmIdx25V);
}
#endif

#if ENABLE_FVMV_25V
TEST(FVMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoFVMV(cpmIdx25V);
}
#endif

#if ENABLE_FVMI_25V
TEST(FVMI_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoFVMI(cpmIdx25V);
}
#endif

#if ENABLE_Connect_LOCAL_FVMI_4mA_sSwing_25V
TEST(Connect_LOCAL_FVMI_4mA_sSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConnect_LOCAL_FVMI_4mA_sSwing(cpmIdx25V);
}
#endif

#if ENABLE_Connect_LOCAL_FVMI_4mA_lSwing_25V
TEST(Connect_LOCAL_FVMI_4mA_lSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConnect_LOCAL_FVMI_4mA_lSwing(cpmIdx25V);
}
#endif

#if ENABLE_Connect_LOCAL_FVMI_4uA_sSwing_25V
TEST(Connect_LOCAL_FVMI_4uA_sSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConnect_LOCAL_FVMI_4uA_sSwing(cpmIdx25V);
}
#endif

#if ENABLE_Connect_LOCAL_FVMI_4uA_lSwing_25V
TEST(Connect_LOCAL_FVMI_4uA_lSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConnect_LOCAL_FVMI_4uA_lSwing(cpmIdx25V);
}
#endif

#if ENABLE_Connect_VM_25V
TEST(Connect_VM_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConnect_VM(cpmIdx25V);
}
#endif

#if ENABLE_Force_FORCE_I_Mi4mA_sSwing_25V
TEST(Force_FORCE_I_Mi4mA_sSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_I_Mi4mA_sSwing(cpmIdx25V);
}
#endif

#if ENABLE_Force_FORCE_I_Mi4mA_lSwing_25V
TEST(Force_FORCE_I_Mi4mA_lSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_I_Mi4mA_lSwing(cpmIdx25V);
}
#endif

#if ENABLE_Force_FORCE_I_Mi4uA_sSwing_25V
TEST(Force_FORCE_I_Mi4uA_sSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_I_Mi4uA_sSwing(cpmIdx25V);
}
#endif

#if ENABLE_Force_FORCE_I_Mi4uA_lSwing_25V
TEST(Force_FORCE_I_Mi4uA_lSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_I_Mi4uA_lSwing(cpmIdx25V);
}
#endif

#if ENABLE_ForceI_sSwing_25V
TEST(ForceI_sSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForceI_sSwing(cpmIdx25V);
}
#endif

#if ENABLE_ForceI_lSwing_25V
TEST(ForceI_lSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForceI_lSwing(cpmIdx25V);
}
#endif

#if ENABLE_Force_FORCE_V_Mi4mA_sSwing_25V
TEST(Force_FORCE_V_Mi4mA_sSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_V_Mi4mA_sSwing(cpmIdx25V);
}
#endif

#if ENABLE_Force_FORCE_V_Mi4mA_lSwing_25V
TEST(Force_FORCE_V_Mi4mA_lSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_V_Mi4mA_lSwing(cpmIdx25V);
}
#endif

#if ENABLE_Force_FORCE_V_Mi4uA_sSwing_25V
TEST(Force_FORCE_V_Mi4uA_sSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_V_Mi4uA_sSwing(cpmIdx25V);
}
#endif

#if ENABLE_Force_FORCE_V_Mi4uA_lSwing_25V
TEST(Force_FORCE_V_Mi4uA_lSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForce_FORCE_V_Mi4uA_lSwing(cpmIdx25V);
}
#endif

#if ENABLE_ForceV_sSwing_25V
TEST(ForceV_sSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForceV_sSwing(cpmIdx25V);
}
#endif

#if ENABLE_ForceV_lSwing_25V
TEST(ForceV_lSwing_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForceV_lSwing(cpmIdx25V);
}
#endif

#if ENABLE_MeasureVAverage_FIMV_1spl_25V
TEST(MeasureVAverage_FIMV_1spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVAverage_FIMV_1spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureVAverage_FIMV_128spl_25V
TEST(MeasureVAverage_FIMV_128spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVAverage_FIMV_128spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureVAverage_FIMV_1000spl_25V
TEST(MeasureVAverage_FIMV_1000spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVAverage_FIMV_1000spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureVAverage_FIMV_10000spl_25V
TEST(MeasureVAverage_FIMV_10000spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVAverage_FIMV_10000spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4mA_1spl_25V
TEST(MeasureIAverage_FVMI_Mi4mA_1spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4mA_1spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4mA_128spl_25V
TEST(MeasureIAverage_FVMI_Mi4mA_128spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4mA_128spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4mA_1000spl_25V
TEST(MeasureIAverage_FVMI_Mi4mA_1000spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4mA_1000spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4mA_10000spl_25V
TEST(MeasureIAverage_FVMI_Mi4mA_10000spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4mA_10000spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4uA_1spl_25V
TEST(MeasureIAverage_FVMI_Mi4uA_1spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4uA_1spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4uA_128spl_25V
TEST(MeasureIAverage_FVMI_Mi4uA_128spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4uA_128spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4uA_1000spl_25V
TEST(MeasureIAverage_FVMI_Mi4uA_1000spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4uA_1000spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureIAverage_FVMI_Mi4uA_10000spl_25V
TEST(MeasureIAverage_FVMI_Mi4uA_10000spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIAverage_FVMI_Mi4uA_10000spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureVSamples_FIMV_1spl_25V
TEST(MeasureVSamples_FIMV_1spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVSamples_FIMV_1spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureVSamples_FIMV_128spl_25V
TEST(MeasureVSamples_FIMV_128spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVSamples_FIMV_128spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureVSamples_FIMV_1000spl_25V
TEST(MeasureVSamples_FIMV_1000spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVSamples_FIMV_1000spl(cpmIdx25V);
}
#endif

#if ENABLE_MeasureVSamples_FIMV_10000spl_25V
TEST(MeasureVSamples_FIMV_10000spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureVSamples_FIMV_10000spl(cpmIdx25V);
}
#endif

#if ENABLE_StartMeasure_FVMI_Mi4uA_1spl_25V
TEST(StartMeasure_FVMI_Mi4uA_1spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoStartMeasure_FVMI_Mi4uA_1spl(cpmIdx25V);
}
#endif

#if ENABLE_StartMeasure_FVMI_Mi4uA_128spl_25V
TEST(StartMeasure_FVMI_Mi4uA_128spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoStartMeasure_FVMI_Mi4uA_128spl(cpmIdx25V);
}
#endif

#if ENABLE_StartMeasure_FVMI_Mi4uA_1000spl_25V
TEST(StartMeasure_FVMI_Mi4uA_1000spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoStartMeasure_FVMI_Mi4uA_1000spl(cpmIdx25V);
}
#endif

#if ENABLE_StartMeasure_FVMI_Mi4uA_10000spl_25V
TEST(StartMeasure_FVMI_Mi4uA_10000spl_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoStartMeasure_FVMI_Mi4uA_10000spl(cpmIdx25V);
}
#endif

// In unit test environment, END_OF_TEST event is not called between multiple executions of the test, this leaves
// certain objects and setups uncleared. This test is added to avoid that.
TEST(EndOfTest_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}
