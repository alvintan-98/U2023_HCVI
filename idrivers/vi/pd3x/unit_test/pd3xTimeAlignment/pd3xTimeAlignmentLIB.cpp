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
#define ENABLE_LoadboardInterConnect_12p5V        1
#define ENABLE_PinTrigFNMV_12p5V                  1
#define ENABLE_PatTrigFNMV_12p5V                  1
#define ENABLE_Comparator_12p5V                   1

// 25V compliance mode
#define ENABLE_GlobalInit_25V                     1
#define ENABLE_LoadboardInterConnect_25V          1
#define ENABLE_PinTrigFNMV_25V                    1
#define ENABLE_PatTrigFNMV_25V                    1
#define ENABLE_Comparator_25V                     1

/*
 * Environment variables:
 * Debug:
 * setenv PD3x_HUT_DBG "PinTrigFNMV"
 *
 * List of all tests:
 * "PinTrigFNMV PatTrigFNMV"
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

#ifdef UNUSED_CODE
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
#endif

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

#ifdef UNUSED_CODE
    bool getBoolVariable(const char* name)
    {
        BoolM result(false);
        OpVar OpVar = OpVar::Find(name);
        if (OpVar.Valid())
        {
            const Expression expr = OpVar.GetContent();
            if (expr.GetType() == SV_BOOL)
            {
                result = expr.GetBoolValue();
            }
        }
        return result == true;
    }
#endif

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
#ifdef UNUSED_CODE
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

#endif
    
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

#ifdef UNUSED_CODE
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
#endif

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

#ifdef UNUSED_CODE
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
#endif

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

    IMPORT_UT_CONTEXT();
    {
        const ComplianceModeS cpm(cpms[cpmIdx]);
        const bool isVtap(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
        std::string adapterName;

        if (!isMultiSlotTest()) {
            const int gx1OrDpin96SlotEnv(getGx1OrDpin96SlotEnv());
            // if env is not set, use default slot (14 or 4); otherwise, use the slot from env
            const int gx1Dpin96Slot(gx1OrDpin96SlotEnv == -1 ? (isVtap ? 4 : 14) : gx1OrDpin96SlotEnv);

            const int pd3xSlotEnv(getPd3xSlotEnv());
            // if env is not set, use default slot (5); otherwise, use the slot from env
            const int pd3xSlot(pd3xSlotEnv == -1 ? 5 : pd3xSlotEnv);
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
                if (isVtap)
                    adapterName += "_DxV";
            }
            else if ((isGx1Dpin96SlotValid && ((strcmp(gx1Dpin96Info.PartName, "PHX_DD1096_32") == 0) || (strcmp(gx1Dpin96Info.PartName, "PHX_DD1096_64") == 0))) &&
                     (isPd3xSlotValid && ((strcmp(pd3xInfo.PartName, "PHX_PD3x") == 0))))
            {
                isDpin96Installed = true;
                isPd3xInstalled = true;
                adapterName = (cpmIdx == cpmIdx12p5V ? "DPIN96_PD3x_4Sites_12p5V" : "DPIN96_PD3x_4Sites_25V");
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
    }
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
        PinML digPins("D01");
        CHECK(digPins.Valid());
        PinML pd3xPins("pin1");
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

// Force voltage from GX1 pins and measure voltage using pin trigger and a Volt Meter mode on PD3x pins
void DoPinTrigFNMV(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("PinTrigFNMV")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping PinTrigFNMV: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (loadboardInterConnectFail) {   
        std::cout << "Skipping PinTrigFNMV: Loadboard Connection test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaPinTrigFNMV"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping PinTrigFNMV" << endl;
        return;
    }

    /*
    The pattern period is 100ns or 0.1us
    Time between triggers = DEF_TRIG_PROP_DELAY (2us) + DEF_RESYNC_INT_DELAY (7.5us)
    This table is to calculate the time or repeat count between pattern triggers
    Column 1: 9.5us repeat = 9.5us / 0.1us = 95

    Here are the detailed steps:
    1.  Set up PD3x to measure GX1 pin
    2.  Program VIH to 3V, VIL to 0V, VTT(or VREF) = 1.5V
    3.  Create the pattern with trigger pin (GX1) and measure pin (GX1), default both pins to 0
    4.  Start pattern, create trigger on GX1 by putting a 1, GX1 measure pin is still 0
    5.  Do a repeat for the expected trigger delay with 0 on both pins
    6.  Set GX1 measure pin to 1 (which is 3V)
    7.  Repeat that 1 for repeat 100 ((pin is at 3V for 10uS) Keep at 3V for 1us plus (sample delay * number samples -1)
    8.  Set GX1 measure pin back to x (driver off in Vtt mode), maybe add 1000 repeats to fishing up the patter
    9.  Set up PD3x with avg 1
    10. Arm , start the pattern
    11. Check PD3x, did it get a measurement and was it 3V?  0V means early,  1.5V mean late

    Pattern
    Trig  Meas
    0     0    (Trigger off,  GX measure pin at 0V
    0     0    Repeat 100
    1     0    Generate trigger
    0     0    Repeat 95  (adjust as needed)
    0     1    (GX1 measure pin goes to 3V)
    0     1    Repeat 2 (total of 0.1us of 3V). Note if this passes some times and fails some times, then there is trigger delay uncertainty, increase as needed.
    0     Z    (where Z is GX1 measure pin going to Vtt level of 1.5)
    0     Z    Repeat 1000  (make sure everything is done)

    From experiment, the correct repeat count is 92.

    Repeats        Measurements (in V) on PD3x
    -------        ---------------------------
    88             1.49946     // mid
    89             1.49869
    90             2.9951      // high
    91             2.24933
    92             0.000572202 // low
    93            -0.000476835

    **/

    enum { numPats = 3, numLoops = 1000 };
    //                                    high                            low                            mid
    const double vExpects[numPats]    = { 3.0,                            0.0,                           1.5                    };
    const StringS startSyncs[numPats] = { "PatternBurstPinTrigStartHigh", "PatternBurstPinTrigStartLow", "PatternBurstPinTrigStartMid" };
    const int    sample(1);
    const int    avgCount(1);
    const double measDelay(10e-6);
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const ComplianceModeS cpm(cpms[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pin1+D01");
        PinML pinsMeas("pin1");
        PinML pinsForce("D01");
        CHECK(pins.Valid());
        CHECK(pinsMeas.Valid());
        CHECK(pinsForce.Valid());
        const int numPins(pinsMeas.GetNumPins());

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
        Core::Register &reg(hwc.getRegister());

        // check successful SyncTable sync line allocation
        UnitTestSetupObjects setupObjects("TestGroupSyncPin__0", "Mask1", "Levels1", "PatternSetupPin", "SyncTablePin");
        CHECK(setupObjects.Valid());
        UTL::PatternSetup psetup1 ("PatternSetupPin");
        CHECK(psetup1.Valid());

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // connect
        DIGITAL.Connect("P00+D01", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("P00+D01", DIGITAL_DRV_STATE_LOW);

        VI.InitializeMeasure(pins);

        VI.Connect(pinsMeas, VI_TO_DUT, VI_MODE_VM);


        const double mvRange(mvRanges[cpmIdx]);

        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM2D utlVoidM2D(numPins);
        utlVoidM2D = UTL_VOID;

        VI.SetMeasureDelay(pinsMeas, measDelay);

        VI.SetSamplesAverageCount(pinsMeas, avgCount);

        // connect measure start or step trigger
        VI.ConnectMeasureTrigger(pinsMeas, VI_TRIGGER_START, "Sync1");
        DIGITAL.ConnectSyncRefTrigger(
            "Sync1",
            "P00",
            DIGITAL_CMP_VOH, EDGE_RISING,
            DIGITAL_TRIGGER_PULSE);

        for (int loopIdx(0); loopIdx < numLoops; ++loopIdx) {
     
            for (int patIdx(0); patIdx < numPats; ++patIdx) {
                const double vExpect(isSim() ? 0.0 : vExpects[patIdx]);
                const StringS startSync(startSyncs[patIdx]);
                double tol(getPctErr(vExpect) + fvErr + mvErr);

                FloatM2D measM2D;
                FloatM2D expectM2D(numPins, sample, vExpect);

                // start measure average or sample
                VI.StartMeasure(
                    pinsMeas,
                    VI_MEASURE_V,
                    VI_MEASURE_SAMPLES,
                    mvRange,
                    sample,
                    measDelay);

                // generate pattern start trigger
                DIGITAL.TestPattern(startSync, false, TM_PASS);
                Breakpoint("after execute pattern");

                VI.ReadMeasureSamples(pinsMeas, measM2D, utlVoidM2D);
                VERBOSE_CHECK(checkClose(pinsMeas, expectM2D, measM2D, tol));
            }
        }

        // disconnect the measure start/step trigger
        VI.DisconnectMeasureTrigger(pinsMeas, VI_TRIGGER_START);
        DIGITAL.DisconnectSyncRef("Sync1");

        VI.ForceV(pinsForce, 0.0); 
        VI.Disconnect(pins);
        // This call is needed to clean up GX1; otherwise, it causes some fails in other tests (PerChanFVMV
        // or PerSiteFVMV) that share the some channels from this test.
        VI.Initialize(pinsForce);
    }
    // restore the debug flag per test
    dbgPerTest = false;
} // PinTrigFNMV

// Force voltage from GX1 pins and measure voltage using pattern trigger and a Volt Meter mode on PD3x pins
void DoPatTrigFNMV(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("PatTrigFNMV")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping PatTrigFNMV: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (loadboardInterConnectFail) {   
        std::cout << "Skipping PatTrigFNMV: Loadboard Connection test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaPatTrigFNMV"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping PatTrigFNMV" << endl;
        return;
    }

    /*
    The pattern period is 100ns or 0.1us
    Time between triggers = DEF_TRIG_PROP_DELAY (2us) + DEF_RESYNC_INT_DELAY (7.5us)
    This table is to calculate the time or repeat count between pattern triggers
    Column 1: 9.5us repeat = 9.5us / 0.1us = 95

    Here are the detailed steps:
    1.  Set up PD3x to measure GX1 pin
    2.  Program VIH to 3V, VIL to 0V, VTT(or VREF) = 1.5V
    3.  Create the pattern with pattern trigger (GX1) and measure pin (GX1), default both pins to 0
    4.  Start pattern, create trigger with , GX1 measure pin is still 0
    5.  Do a repeat for the expected trigger delay with 0 on both pins
    6.  Set GX1 measure pin to 1 (which is 3V)
    7.  Repeat that 1 for repeat 100 ((pin is at 3V for 10uS) Keep at 3V for 1us plus (sample delay * number samples -1)
    8.  Set GX1 measure pin back to x (driver off in Vtt mode), maybe add 1000 repeats to fishing up the patter
    9.  Set up PD3x with avg 1
    10. Arm , start the pattern
    11. Check PD3x, did it get a measurement and was it 3V?  0V means early,  1.5V mean late

    Pattern
    Meas
    0    (Trigger off,  GX measure pin at 0V
    0    Repeat 100
    0    [ TRIG ] = generate trigger
    0    Repeat 95  (adjust as needed)
    1    (GX1 measure pin goes to 3V)
    1    Repeat 2 (total of 0.1us of 3V). Note if this passes some times and fails some times, then there is trigger delay uncertainty, increase as needed.
    Z    (where Z is GX1 measure pin going to Vtt level of 1.5)
    Z    Repeat 1000  (make sure everything is done)

    From experiment, the correct repeat count is 92.

    Repeats        Measurements (in V) on PD3x
    -------        ---------------------------
    88             1.49946     // mid
    89             1.49869
    90             2.9951      // high
    91             2.24933
    92             0.000572202 // low
    93            -0.000476835

    */

    enum { numPats = 3, numLoops = 1000 };
    //                                    high                            low                            mid
    const double vExpects[numPats]    = { 3.0,                            0.0,                           1.5                    };
    const StringS startSyncs[numPats] = { "PatternBurstPatTrigStartHigh", "PatternBurstPatTrigStartLow", "PatternBurstPatTrigStartMid" };
    const int    sample(1);
    const int    avgCount(1);
    const double measDelay(10e-6);
    const double mvRanges[cpmSize] = { 12.5, 25.0 };
    const ComplianceModeS cpm(cpms[cpmIdx]);

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pin2+D02");
        PinML pinsMeas("pin2");
        PinML pinsForce("D02");
        CHECK(pins.Valid());
        CHECK(pinsMeas.Valid());
        CHECK(pinsForce.Valid());
        const int numPins(pinsMeas.GetNumPins());

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
        Core::Register &reg(hwc.getRegister());

        // check successful SyncTable sync line allocation
        UnitTestSetupObjects setupObjects("TestGroupSyncPat__0", "Mask1", "Levels1", "PatternSetupPat", "SyncTablePat");
        CHECK(setupObjects.Valid());
        UTL::PatternSetup psetup1 ("PatternSetupPat");
        CHECK(psetup1.Valid());
        StringS const sync1("SyncRowPat1");

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // connect
        DIGITAL.Connect(pinsForce, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(pinsForce, DIGITAL_DRV_STATE_LOW);

        VI.InitializeMeasure(pins);

        VI.Connect(pinsMeas, VI_TO_DUT, VI_MODE_VM);


        const double mvRange(mvRanges[cpmIdx]);

        VI.SetMeasureMethod(MEASURE_PARALLEL);

        FloatM2D utlVoidM2D(numPins);
        utlVoidM2D = UTL_VOID;

        VI.SetMeasureDelay(pinsMeas, measDelay);

        VI.SetSamplesAverageCount(pinsMeas, avgCount);

        for (int loopIdx(0); loopIdx < numLoops; ++loopIdx) {

            for (int patIdx(0); patIdx < numPats; ++patIdx) {
                const double vExpect(isSim() ? 0.0 : vExpects[patIdx]);
                const StringS startSync(startSyncs[patIdx]);
                double tol(getPctErr(vExpect) + fvErr + mvErr);

                FloatM2D measM2D;
                FloatM2D expectM2D(numPins, sample, vExpect);

                DIGITAL.ConnectSyncRefs(startSync);
                // connect measure start or step trigger
                VI.ConnectMeasureTrigger(pinsMeas, VI_TRIGGER_START, "SyncRowPat1");

                // start measure average or sample
                VI.StartMeasure(
                    pinsMeas,
                    VI_MEASURE_V,
                    VI_MEASURE_SAMPLES,
                    mvRange,
                    sample,
                    measDelay);

                // generate pattern start trigger
                DIGITAL.TestPattern(startSync, false, TM_PASS);
                Breakpoint("after execute pattern");

                VI.ReadMeasureSamples(pinsMeas, measM2D, utlVoidM2D);
                VERBOSE_CHECK(checkClose(pinsMeas, expectM2D, measM2D, tol));

                // disconnect the measure start/step trigger
                VI.DisconnectMeasureTrigger(pinsMeas, VI_TRIGGER_START);

                DIGITAL.DisconnectSyncRefs();
            }
        }

        VI.ForceV(pinsForce, 0.0); 
        VI.Disconnect(pins);
        // This call is needed to clean up GX1; otherwise, it causes some fails in other tests (PerChanFVMV
        // or PerSiteFVMV) that share the some channels from this test.
        VI.Initialize(pinsForce);
    }
    // restore the debug flag per test
    dbgPerTest = false;
} // PatTrigFNMV

void DoComparator(int cpmIdx)
{
    bool const isDebug(getDbgEnv().count(std::string("Comparator")));
    if (!isPd3x || !ABDone) {
        std::cout << "Skipping Comparator: no PD3x or GX1/DPIN96 instrument exists." << std::endl;
        return;
    }
    if (loadboardInterConnectFail) {   
        std::cout << "Skipping Comparator: Loadboard Connection test failed" << std::endl;
        return;
    }
    OpVar opVar(OpVar::Find("EnaComparator"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping Comparator" << endl;
        return;
    }

    enum { numLoops = 100 };
    const StringS patternBurst("PatternBurstComparator");

    dbgPerTest = isDebug ? true : false;

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pin3+D03");
        PinML pinsMeas("pin3");
        PinML pinsForce("D03");
        CHECK(pins.Valid());
        CHECK(pinsMeas.Valid());
        CHECK(pinsForce.Valid());
        const int numPins(pinsMeas.GetNumPins());

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
        Core::Register &reg(hwc.getRegister());

        // check successful SyncTable sync line allocation
        UnitTestSetupObjects setupObjects("TestGroupComparator__0", "Mask1", "Levels1", "PatternSetupComparator"/*, "SyncTablePat"*/);
        CHECK(setupObjects.Valid());
        UTL::PatternSetup psetup1 ("PatternSetupComparator");
        CHECK(psetup1.Valid());

        VI.SetTimeout(1.0); // 1 sec
        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        //DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);

        for (int loopIdx(0); loopIdx < numLoops; ++loopIdx) {

            // generate pattern start trigger
            TMResultM resultM = DIGITAL.TestPattern(patternBurst, false, TM_PASS);
            Breakpoint("after TestPattern DoComparator");
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                         << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                         << ".  Expected = TM_PASS" << endl;
                }
            }
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

        // This call is needed to clean up GX1; otherwise, it causes some fails in other tests (PerChanFVMV
        // or PerSiteFVMV) that share the some channels from this test.
    }
    // restore the debug flag per test
    dbgPerTest = false;
} // Comparator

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

#if ENABLE_LoadboardInterConnect_12p5V
TEST(LoadboardInterConnect_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoLoadboardInterConnect(cpmIdx12p5V);
}
#endif

#if ENABLE_PinTrigFNMV_12p5V
TEST(PinTrigFNMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPinTrigFNMV(cpmIdx12p5V);
}
#endif

#if ENABLE_PatTrigFNMV_12p5V
TEST(PatTrigFNMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPatTrigFNMV(cpmIdx12p5V);
}
#endif
#if ENABLE_Comparator_12p5V
TEST(Comparator_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoComparator(cpmIdx12p5V);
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

#if ENABLE_LoadboardInterConnect_25V
TEST(LoadboardInterConnect_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoLoadboardInterConnect(cpmIdx25V);
}
#endif

#if ENABLE_PinTrigFNMV_25V
TEST(PinTrigFNMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPinTrigFNMV(cpmIdx25V);
}
#endif

#if ENABLE_PatTrigFNMV_25V
TEST(PatTrigFNMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoPatTrigFNMV(cpmIdx25V);
}
#endif

#if ENABLE_Comparator_25V
TEST(Comparator_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));
    DoComparator(cpmIdx25V);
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

