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
// EUT requires a unison_config with at least 2 PD3x boards.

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
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "vi/pd3x/pd3xDriver.h"
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument

// All SYS API tests
#define ENABLE_SysAPI                      1

// All tests in the 12.5V compliance mode
#define ENABLE_GlobalInit_12p5V             1
#define ENABLE_Defaults_12p5V               1
#define ENABLE_NoOp_12p5V                   1
#define ENABLE_Constraints_12p5V            1
#define ENABLE_NegativeTests_12p5V          1
#define ENABLE_AnalogPinBase_12p5V          1
#define ENABLE_Initialize_12p5V             1
#define ENABLE_Connect_12p5V                1
#define ENABLE_Trigger_12p5V                1
#define ENABLE_ForceV_12p5V                 1
#define ENABLE_ForceI_12p5V                 1
#define ENABLE_MeasureEngine_12p5V          1
#define ENABLE_VoltMeter_12p5V              1
#define ENABLE_CurrentClamps_12p5V          1
#define ENABLE_VoltageClamps_12p5V          1
#define ENABLE_MeasureIRange_12p5V          1
#define ENABLE_FVMV_FIMI_12p5V              1
#define ENABLE_FVMI_FIMV_12p5V              1
#define ENABLE_DCTest_12p5V                 1
#define ENABLE_DCTest_12p5V_MakeBeforeBreak 1
#define ENABLE_DCTest_12p5V_BreakBeforeMake 1
#define ENABLE_PathResistance_12p5V         1

// All tests in the 25V compliance mode
#define ENABLE_GlobalInit_25V               1
#define ENABLE_Defaults_25V                 1
#define ENABLE_NoOp_25V                     1
#define ENABLE_Constraints_25V              1
#define ENABLE_NegativeTests_25V            1
#define ENABLE_AnalogPinBase_25V            1
#define ENABLE_Initialize_25V               1
#define ENABLE_Connect_25V                  1
#define ENABLE_Trigger_25V                  1
#define ENABLE_ForceV_25V                   1
#define ENABLE_ForceI_25V                   1
#define ENABLE_MeasureEngine_25V            1
#define ENABLE_VoltMeter_25V                1
#define ENABLE_CurrentClamps_25V            1
#define ENABLE_VoltageClamps_25V            1
#define ENABLE_MeasureIRange_25V            1
#define ENABLE_FVMV_FIMI_25V                1
#define ENABLE_FVMI_FIMV_25V                1
#define ENABLE_DCTest_25V                   1
#define ENABLE_PathResistance_25V           1
#define ENABLE_PostUnload_25V               1

#define ENABLE_VmMode                       1

using namespace LTXC;
using namespace LTXC::PD3x;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using namespace UTL;

namespace {
    UTL_DRIVER_MANAGER* dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    UTL_DELAY_MANAGER* UTLDelayManager(UTL_DELAY_MANAGER::GetDelayManager());
    UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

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
    bool isSim()
    {
        static bool isSim =  LTXC::Core::TesterBusIf().isSimMode();
        return isSim;
    }

    int isDebug() {
        static int debug = !!::getenv("PD3x_DEBUG");
        return debug;
    }

    // bool isDebugTrig() {
    //     static bool debugTrig = !!::getenv("PD3x_DEBUG_TRIG");
    //     return debugTrig;
    // }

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

    void DumpDebug0(std::string const &str) {
        if (isDebug()) {
            static char const padding[] = "********************";
            std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
        }
     }

    void DumpDebug1(std::string const &str) {
        if (isDebug()) {
            static char const padding[] = "-----------";
            std::cout << padding << " " << str << " " << padding << std::endl;
        }
    }

    void DumpDebug1ML(std::string const &str) {
        if (isDebug()) {
            static char const padding[] = "----------";
            std::cout << padding << " " << str << " PinML " << padding << std::endl;
        }
    }
    // void DumpDebug1M(std::string const &str, PinM const &pin) {
    //     if (isDebug()) {
    //         static char const padding[] = "----------";
    //         std::cout << padding << " " << str << " PinM " << pin << " " << padding << std::endl;
    //     }
    // }

    // void DumpSamplesM1D(FloatM1D const &fresult1D) {
    //     if (isDebug() > 1)
    //         for (int pdx(0); pdx < fresult1D.GetSize(); ++pdx)
    //             std::cout<<"pin"<<std::setw(2)<<pdx+1<<": ("<<fresult1D[pdx]<<")"<<std::endl;
    // }

    // void DumpSamplesM1D(PinML &pin, FloatM1D const &fresult1D) {
    //     if (isDebug() > 1)
    //         for (int pdx(0); pdx < fresult1D.GetSize(); ++pdx)
    //             std::cout<<pin[pdx]<<": ("<<fresult1D[pdx]<<")"<<std::endl;
    // }

    // void DumpSamplesM2D(FloatM2D const &fresult2D) {
    //     if (isDebug() > 1) {
    //         for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
    //             std::cout<<"pin"<<std::setw(2)<<pdx+1<<": ";
    //             for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
    //                 std::cout<<"("<<fresult2D[pdx][idx]<<")";
    //             std::cout<<std::endl;
    //         }
    //     }
    // }

    // void DumpSamplesM2D(PinML &pin, FloatM2D const &fresult2D) {
    //     if (isDebug() > 1) {
    //         for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
    //             std::cout<<pin[pdx] <<": ";
    //             for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
    //                 std::cout<<"("<<fresult2D[pdx][idx]<<")";
    //             std::cout<<std::endl;
    //         }
    //     }
    // }

    // void DumpCapture(FloatM2D const &fresult2D, FloatM2D const &fresult2Dexp) {
    //     if (isDebug() > 1) {
    //         for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
    //             std::cout<<"pin"<<pdx+1<<std::endl;
    //             for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
    //                 std::cout<<" "<<idx<<":"<<fresult2D[pdx][idx]<<" vs exp "<<fresult2Dexp[pdx][idx]<<std::endl;
    //         }
    //     }
    // }

    //nans have odd behavior - nans is not equal to anything, including themselfs
    bool isNan(double x)
    {
        return x!=x;
    }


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
                        double lo = expected[siteNo][pinNo] - fabs(tolerance[siteNo][pinNo]);
                        double hi = expected[siteNo][pinNo] + fabs(tolerance[siteNo][pinNo]);

                        if (!isNan(lo) || !isNan(val))
                            pass = pass && (lo <= val) && (val <= hi);
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 2)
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
                            double lo = expected[siteNo][pinNo] - fabs(tolerance[siteNo][pinNo]);
                            double hi = expected[siteNo][pinNo] + fabs(tolerance[siteNo][pinNo]);

                            const char* passFail[] = { "*F*", " P " };
                            bool result = true;

                            if (!isNan(lo) || !isNan(val))
                                result = (lo <= val) && (val <= hi);
                            const char* textResult = passFail[result];

                            dprintf("    %-12s%-15s%6d%14.6g%14.6g%10.2e%6s\n",
                                (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(),
                                siteNo, val, expected[siteNo][pinNo], tolerance[siteNo][pinNo], textResult);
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
                            double lo = expected[siteNo][pinNo][sampleNo] - fabs(tolerance[siteNo][pinNo][sampleNo]);
                            double hi = expected[siteNo][pinNo][sampleNo] + fabs(tolerance[siteNo][pinNo][sampleNo]);

                            if (!isNan(lo) || !isNan(val))
                                pass = pass && (lo <= val) && (val <= hi);
                        }
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 2)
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
                                double lo = expected[siteNo][pinNo][sampleNo] - fabs(tolerance[siteNo][pinNo][sampleNo]);
                                double hi = expected[siteNo][pinNo][sampleNo] + fabs(tolerance[siteNo][pinNo][sampleNo]);

                                const char* passFail[] = { "*F*", " P " };
                                int result = true;
                                if (!isNan(lo) || !isNan(val))
                                    result = (lo <= val) && (val <= hi);

                                const char* textResult = passFail[result];

                                dprintf("    %-12s%-15s%6d%6d%14.6g%14.6g%10.2e%6s\n",
                                    (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(),
                                    siteNo, sampleNo, val, expected[siteNo][pinNo][sampleNo],
                                    tolerance[siteNo][pinNo][sampleNo], textResult);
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
    // This section has the utility functions, debug, set, and read the PPMU registers
    //--------------------------------------------------------------------------------

    double const hwReadPct(0.15);

    // setenv PD3x_DEBUG_BITS <dec>
    typedef enum {
        DBG_MEAS_ENGINE = 0x0001, // dec = 1
        DBG_VM          = 0x0002, // dec = 2
        DBG_ICLAMP      = 0x0004, // dec = 4
        DBG_VCLAMP      = 0x0008, // dec = 8
        DBG_FVMV_FIMI   = 0x0010, // dec = 16
        DBG_FVMI_FIMV   = 0x0020, // dec = 32
        DBG_DC          = 0x0040, // dec = 64
        DBG_ALL         = DBG_MEAS_ENGINE | // dec = 127
                          DBG_VM          |
                          DBG_ICLAMP      |
                          DBG_VCLAMP      |
                          DBG_FVMV_FIMI   |
                          DBG_FVMI_FIMV   |
                          DBG_DC
    } DBG_FIELDS;

    int getDebugBits() {
        static char * debugStr(::getenv("PD3x_DEBUG_BITS"));
        static int debug(debugStr == NULL ? 0 : atoi(debugStr));
        return debug;
    }

    // percent used to calcuate tolerance or resolution from expected value or current measure range
    const double percent(0.10);
    // Pct_err = 5% (of value)
    // Note: fail when using 7.2% or less and pass when using 7.3% or more. Use 10% for now
    double const pctErr(0.10);
    double getPctErr(double value, double pct = pctErr) { return (pct * fabs(value)); }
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
    double getMiErr(double miRange)
    {
        double miErr(0.0);
        if (miRange <= MI_RANGE_4uA)
            miErr = 6e-9;
        else if (miRange <= MI_RANGE_40uA)
            miErr = 60e-9;
        else if (miRange <= MI_RANGE_400uA)
            miErr = 600e-9;
        else if (miRange <= MI_RANGE_4mA)
            miErr = 3e-6;
        return miErr;
    }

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

//     void setVoltage(
//         PinML const & pins,
//         int numOfPins,
//         const double vForces[],
//         FloatM1D & vExpectM1D,
//         FloatM1D & vfResoM1D)
//     {
//         utl_IPinMLIter ipinItr;
//         int pinIdx(0);
//         utl_IPinML iPins = UTL_GetInternalPinML(pins);
//         utl_IRWFloatM1DIter vExpectItr(vExpectM1D, ipinItr);
//         utl_IRWFloatM1DIter vfResoItr(vfResoM1D, ipinItr);
//         iPins.DisableInvalidPins();
//         Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
//         for (ipinItr = iPins.Begin(); !ipinItr.End() && pinIdx < numOfPins; ++ipinItr, ++pinIdx) {
//             *vExpectItr = isSim() ? 0.0 : vForces[pinIdx];
//             *vfResoItr = fabs(*vExpectItr) * hwReadPct;
// #if 0
//             std::cout << "site=" << ipinItr->GetSite()
//                 << ", forcePin=" << (*ipinItr).GetResourceName()
//                 << ", irsrc=" << (*ipinItr).GetTesterBusResourceItem()
//                 << ", vForce=" << (*vExpectItr) << std::endl;
// #endif
//             const Core::Resource &rsrc(ipinItr->GetTesterBusResourceItem());
//             // Push resource into the context for access.
//             Core::HWContext::ResourcePusher pushit(hwc, rsrc);
//             Core::Register &reg(hwc.getRegister());
//             reg.setResource(hwc.getResource().getFirstResourceItem());

//             reg.write(PE_DUT_CONNECT,
//                 PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));

//             unsigned int clamp(convertDouble2Int(MAX_ICLAMP, PE_ICLAMP_REF_VAL_LSB));
//             reg.write(PE_ICLAMP_REF, clamp);

//             unsigned int force(convertDouble2Int(*vExpectItr, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
//             reg.write(PE_FV_REF, force);
//         }
//     }

    void readPmuConnect(const PinML & pins, VIConnectPathM1D & connectPathM1D, VIConnectModeM1D & connectModeM1D)
    {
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

    void readPmuVForce(
        const PinML & pins,
        FloatM1D & forceM1D,
        FloatM1D & iClampM1D,
        BoolM1D & iSinkEnableM1D,
        BoolM1D & iSrcEnableM1D)
    {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Resource rsrc;
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter forceM1DItr(forceM1D, pinItr);
        utl_IRWFloatM1DIter iClampM1DItr(iClampM1D, pinItr);
        utl_IRWBoolM1DIter iSinkEnableM1DItr(iSinkEnableM1D, pinItr);
        utl_IRWBoolM1DIter iSrcEnableM1DItr(iSrcEnableM1D, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            rsrc = pinItr->GetTesterBusResourceItem();
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource().getFirstResourceItem());
            *forceM1DItr = convertSignInt2Double(reg.read(PE_FV_REF), PE_FV_REF_VAL_LSB, PE_FV_REF_VAL);
            *iClampM1DItr = convertInt2Double(reg.read(PE_ICLAMP_REF), PE_ICLAMP_REF_VAL_LSB);
            if (!isSim()) {
                double const isink(convertInt2Double(reg.read(PE_ISINK_REF), PE_ISINK_REF_VAL_LSB));
                double const isrc(convertInt2Double(reg.read(PE_ISOURCE_REF), PE_ISOURCE_REF_VAL_LSB));
                *iSinkEnableM1DItr = isink < 0.0 ? true : false;
                *iSrcEnableM1DItr = isrc >= 0.0 ? true : false;
            } else {
                double const force(convertSignInt2Double(reg.read(PE_FI_REF), PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
                *iSinkEnableM1DItr = force < 0.0 ? true : false;
                *iSrcEnableM1DItr = force >= 0.0 ? true : false;
            }
#if 0
            std::cout << "readPmuVForce: vForce=" << (*forceM1DItr)
                << ", iClamp=" << (*iClampM1DItr)
                << ", vForceHw=0x" << std::hex << (reg.read(PE_FV_REF) & PE_FV_REF_VAL)
                << ", iClampHw=0x" << (reg.read(PE_ICLAMP_REF) & PE_ICLAMP_REF_VAL) << std::dec
                << std::endl;
#endif
        }
    }

    void readPmuVForce(const PinML & pins, FloatM1D & forceM1D, FloatM1D & iClampM1D)
    {
        int const numPins(pins.GetNumPins());
        BoolM1D iSinkEnableM1D(numPins);
        BoolM1D iSrcEnableM1D(numPins);

        readPmuVForce(
            pins,
            forceM1D,
            iClampM1D,
            iSinkEnableM1D,
            iSrcEnableM1D);
    }

    void readPmuIForce(
        const PinML & pins,
        FloatM1D & forceM1D,
        FloatM1D & vClampLoM1D,
        FloatM1D & vClampHiM1D)
    {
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
            const int iForceHw(reg.read(PE_FI_REF));
            *forceM1DItr = convertSignInt2Double(iForceHw, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL);
            *vClampHiM1DItr = convertSignInt2Double(reg.read(PE_VCH_REF), PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL);
            *vClampLoM1DItr = convertSignInt2Double(reg.read(PE_VCL_REF), PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL);
#if 0
            std::cout << "readPmuIForce: iForce=" << (*forceM1DItr)
                << ", vClampHi=" << (*vClampHiM1DItr)
                << ", vClampLo=" << (*vClampLoM1DItr)
                << ", iForceHw=0x" << std::hex << iForceHw
                << ", PE_FI_REF_VAL=0x" << PE_FI_REF_VAL
                << ", vClampHiHw=0x" << reg.read(PE_VCH_REF)
                << ", vClampLoHw=0x" << reg.read(PE_VCL_REF) << std::dec
                << ", iForceLsb=" << PE_FI_REF_VAL_LSB
                << std::endl;
#endif
        }
    }

    void readPmuIrange(const PinML & pins, FloatM1D & mrangeM1D)
    {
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

    void readPmuVrange(const PinML & pins, const ComplianceModeS cpm, FloatM1D & mrangeM1D)
    {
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
        }
    }

    enum { cpmIdx12p5V = 0, cpmIdx25V = 1 };
    enum { cpmSize = 2, methodSize = 2, modeSize = 2, trigSize = 2 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};

} // namespace

//----------------------------------------------------------------------------
// Figure out what Adapterboard to be used based on compliance mode index
void DoGlobalInit(int cpmIdx)
{
    IMPORT_UT_CONTEXT();
    {
        std::string const adapterName(std::string("my_lb") + (cpmIdx == 0 ? "_12p5V" : "_25V"));
        //std::cout << "adapterName=" << adapterName << std::endl;

        bool ABDone(false);
        Loadboard* lb = (Loadboard *)TR_FindSymbol(adapterName.c_str(), EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            SharedMemory::lock shmLock; // get semaphore to access shared memory
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            CHECK(LoadedSites.GetLargestSite() == SITE_2);
            ABDone = true;
        }
        CHECK(ABDone == true);

        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        ComplianceModeM1D cMode(iPins.GetNumPins());
        RuntimeManager::Reference().getComplianceMode(iPins, cMode);
        CHECK_EQUAL(cpms[cpmIdx], cMode);
    }
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
void DoDefaults(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    enum { cpmSize = 2 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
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
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const double defConfigV(defConfigVs[cpmIdx]);
        const double defVclampMax(defVclampsMax[cpmIdx]);
        const double defVclampMin(defVclampsMin[cpmIdx]);
        const double defFVrange(defFVranges[cpmIdx]);
        const double defMVrange(defMVranges[cpmIdx]);
        const double defRailVMax(defRailVsMax[cpmIdx]);
        const double defRailVMin(defRailVsMin[cpmIdx]);

        // loop three times: first loop for default program load, second loop for PROGRAM_START,
        // and third loop for END_OF_TEST
        UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
        for (int cnt = 0; cnt <= 3; ++cnt) {
            // Config
            CHECK_EQUAL(defConfigV, VI.GetConfigV(pins));
            CHECK_EQUAL(MAX_FI_RANGE, VI.GetConfigI(pins));
            CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

            // Connect
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
            CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
            CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));

            // Trigger
            CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
            CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
            CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
            CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
            CHECK_EQUAL(DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins));

            // Clamp
            CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
            CHECK_CLOSE(-DEF_ICLAMP, VI.GetClampImin(pins), 1e-10);
            CHECK_EQUAL(defVclampMax, VI.GetClampVmax(pins));
            CHECK_EQUAL(defVclampMin, VI.GetClampVmin(pins));

            // Force
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
            CHECK_EQUAL(DEF_VOLTAGE, VI.GetForceV(pins));
            CHECK_EQUAL(defFVrange, VI.GetForceVRange(pins));
            CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
            CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));

            // Measure
            CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
            CHECK_EQUAL(defMVrange, VI.GetMeasureVRange(pins));
            CHECK_EQUAL(DEF_MI_RANGE, VI.GetMeasureIRange(pins));
            CHECK_EQUAL(DEF_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
            CHECK_EQUAL(DEF_MEASURE_SAMPLES_AVGCOUNT, VI.GetSamplesAverageCount(pins));
            CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
            CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
            CHECK_EQUAL(DEF_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));
            CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
            CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

            // Misc
            CHECK_EQUAL(DEF_TIMEOUT, VI.GetTimeout());
            CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
            CHECK_EQUAL(DEF_DUTY_CYCLE_CREDIT, VI.ReadDutyCycleCredit(pins));
            CHECK_EQUAL(defRailVMax, VI.GetRailVmax(pins));
            CHECK_EQUAL(defRailVMin, VI.GetRailVmin(pins));
            CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));

            // test the post load, sot, and eot events again after sot (first loop)
            // All 4 loops should have the same default setting
            UTL_DRIVER_EVENT driverEvent(
              cnt==0 ? UTL_DRIVER_EVENT_PROGRAM_POST_LOAD :
                       (cnt==1? UTL_DRIVER_EVENT_PROGRAM_START :
                                UTL_DRIVER_EVENT_END_OF_TEST));
            dvrMgr->ProcessEvent(driverEvent);
        }
    }
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
void DoNoOp(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    enum { cpmSize = 2 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const double defConfigVs  [cpmSize] = {  12.5,  25.0 };
    const double defRailVsMax [cpmSize] = {  12.5,  25.0 };
    const double defRailVsMin [cpmSize] = { -12.5, -2.0  };

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const ComplianceModeS cpm(cpms[cpmIdx]);

        const double defConfigV(defConfigVs[cpmIdx]);
        const double defRailVMax(defRailVsMax[cpmIdx]);
        const double defRailVMin(defRailVsMin[cpmIdx]);

        // Config
        VI.SetConfig(pins, 0.0, 0.0);
        CHECK_EQUAL(defConfigV, VI.GetConfigV(pins));
        CHECK_EQUAL(MAX_FI_RANGE, VI.GetConfigI(pins));
        CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

        VI.SetConfig(pins, 3.0, 1e-3, VI_CONFIG_PULSED);
        CHECK_EQUAL(defConfigV, VI.GetConfigV(pins));
        CHECK_EQUAL(MAX_FI_RANGE, VI.GetConfigI(pins));
        CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

        VI.SetConfigIndependent(pins);
        CHECK_EQUAL(defConfigV, VI.GetConfigV(pins));
        CHECK_EQUAL(MAX_FI_RANGE, VI.GetConfigI(pins));
        CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

        // Connect
        // test VI_MODE_LOCAL for LSMode
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
        // test VI_MODE_REMOTE for LSMode
        VI.ConnectDZ(pins, VI_MODE_REMOTE);
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
        // test VI_MODE_REMOTE fo HSMode, not supported default to VI_MODE_LOCAL
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        // test VI_GATE_OFF_LOZ
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins)); // constant
        // test VI_SWITCH_HOT
        VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
        CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
        // go to disconnect
        VI.Disconnect(pins);
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));

        // Trigger
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START);
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_STEP);

        // Clamps - none

        // Force - none

        // Measure
        VI.ClearMeasurements(pins);
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        CHECK_EQUAL(DEF_MI_RANGE, VI.GetMeasureIRange(pins));
        CHECK_EQUAL(UTL_VOID, VI.GetMeasureRefPins()); // always supported
        VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 1e6);
        CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins)); // constant
        FloatM resultM;
        VI.ReadMeasureGanged(pins, resultM, UTL_VOID); // internally calls readMeasureAverage thus no error

        // Ripple none

        // Ammeter and Load Compensation
        VI.SetDefaultBandwidth(pins);

        // Waveform none

        // Miscellaneous
        CHECK_EQUAL(DEF_DUTY_CYCLE_CREDIT, VI.ReadDutyCycleCredit(pins)); // constant
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins)); // constant
        VI.SetRailsV(pins, 6.0, -4.5, VI_RAILS_POSITIVE);
        CHECK_EQUAL(defRailVMax, VI.GetRailVmax(pins));
        CHECK_EQUAL(defRailVMin, VI.GetRailVmin(pins));
        VI.SetRailsV(pins, 0.0, -12.4, VI_RAILS_NEGATIVE);
        CHECK_EQUAL(defRailVMax, VI.GetRailVmax(pins));
        CHECK_EQUAL(defRailVMin, VI.GetRailVmin(pins));
        VI.SetRailsV(pins, 11.0, -11.5, VI_RAILS_BALANCED);
        CHECK_EQUAL(defRailVMax, VI.GetRailVmax(pins));
        CHECK_EQUAL(defRailVMin, VI.GetRailVmin(pins));
        CHECK_EQUAL(false, VI.WaitForCharge(pins)); // constant
    }
}

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
void DoConstraints(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    FloatS1D fmin, fmax;
    UnsignedS1D umin, umax;

    enum { cpmSize = 2 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const double configVsMax [cpmSize] = {  12.5,  25.0 };
    const double configVsMin [cpmSize] = { -12.5, -2.0 };
    const double vclampsMax  [cpmSize] = {  12.5,  25.0 };
    const double vclampsMin  [cpmSize] = { -12.5, -2.0  };
    const double fVrangesMax [cpmSize] = {  12.5,  25.0 };
    const double fVrangesMin [cpmSize] = { -12.5, -2.0 };
    const double mVrangesMax [cpmSize] = {  12.5,  25.0 };
    const double mVrangesMin [cpmSize] = { -12.5, -2.0  };

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const ComplianceModeS cpm(cpms[cpmIdx]);

        const double configVMax(configVsMax[cpmIdx]);
        const double configVMin(configVsMin[cpmIdx]);
        const double vclampMax(vclampsMax[cpmIdx]);
        const double vclampMin(vclampsMin[cpmIdx]);
        const double fVrangeMax(fVrangesMax[cpmIdx]);
        const double fVrangeMin(fVrangesMin[cpmIdx]);
        const double mVrangeMax(mVrangesMax[cpmIdx]);
        const double mVrangeMin(mVrangesMin[cpmIdx]);

        // Config
        VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
        CHECK_EQUAL(configVMin, fmin);
        CHECK_EQUAL(configVMax, fmax);
        VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
        CHECK_EQUAL(MAX_FI_RANGE, fmax);
        CHECK_EQUAL(MIN_FI_RANGE, fmin);

        // Connect none

        // Clamps none
        VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
        CHECK_EQUAL(vclampMin, fmin);
        CHECK_EQUAL(vclampMax, fmax);

        VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
        CHECK_EQUAL(vclampMin, fmin);
        CHECK_EQUAL(vclampMax, fmax);

        VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
        CHECK_EQUAL(MAX_ICLAMP_LO, fmin); // 0 A
        CHECK_EQUAL(MAX_ICLAMP_HI, fmax); // +4.096 mA

        VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
        CHECK_EQUAL(MIN_ICLAMP_LO, fmin); // -4.096 mA
        CHECK_EQUAL(MIN_ICLAMP_HI, fmax); // 0 A

        // Force
        // Force voltage range
        VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
        CHECK_EQUAL(fVrangeMin, fmin);
        CHECK_EQUAL(fVrangeMax, fmax);

        // Force current range
        VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin);
        CHECK_EQUAL(MIN_FI_RANGE, fmin);
        CHECK_EQUAL(MAX_FI_RANGE, fmax);

        // Measure
        VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
        CHECK_EQUAL(mVrangeMin, fmin);
        CHECK_EQUAL(mVrangeMax, fmax);

        VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin);
        CHECK_EQUAL(MIN_MI_RANGE, fmin);
        CHECK_EQUAL(MAX_MI_RANGE, fmax);

        VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, umax, umin);
        CHECK_EQUAL(MIN_MEASURE_SAMPLES, umin);
        CHECK_EQUAL(MAX_MEASURE_SAMPLES, umax);

        VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
        CHECK_EQUAL(MIN_MEASURE_SAMPLE_PERIOD_80_CHANNELS, fmin);
        CHECK_EQUAL(MAX_MEASURE_SAMPLE_PERIOD, fmax);

        // Trigger
        VI.GetConstraints(pins, VI_CONSTR_MEASURE_TRIGGER_DELAY, fmax, fmin);
        CHECK_EQUAL(MIN_MEASURE_TRIGGER_DELAY, fmin);
        CHECK_EQUAL(MAX_MEASURE_TRIGGER_DELAY, fmax);

        // Ripple none
        // Ammeter and Load Compensation none
        // Waveform none
        // Miscellaneous none
    }
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate viPD3xEUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   viPD3xEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
void DoNegativeTests(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    IMPORT_UT_CONTEXT();
    {

        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        FloatM1D fv;

        // Set to high accuracy mode before using 6.25V range
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
        // request for high speed license (any delay between 5us and 8.19us in the low sampling rate mode)
        VI.SetMeasureDelay(pins, 5.2e-6);

        if (cpmIdx == cpmIdx12p5V) {
            // Initialize
            // no negtest for dac/switch busy during init since unlikely scenario on hw

            // Config
            VI.EnableDynamicGanging(pins); // generic error message
            VI.DisableDynamicGanging(pins); // generic error message

            // Connect
            {
                std::vector<VI_CONNECT_MODE> const values{VI_MODE_REMOTE_HIZ, VI_MODE_THROUGH, VI_MODE_DISCHARGE};
                for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
                    VI.Connect(pins, VI_TO_DUT, *itr); // generic error message on connect mode
            }
            {
                std::vector<VI_CONNECT_PATH> const values{VI_TO_ABUS, VI_LOOPBACK};
                for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
                    VI.Connect(pins, *itr, VI_MODE_LOCAL); // generic error message on connect path
            }
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
            VI.ConnectMS(pins); // generic error message on connect measure sense
            { std::vector<VI_CONNECT_MS_MODE> const values{VI_CONNECT_MS_HS, VI_CONNECT_MS_LS, VI_CONNECT_MS_BOTH};
                for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
                    VI.ConnectMS(pins, *itr); // generic error message on connect measure sense
            }
            VIConnectMSModeM1D cmsv = VI.GetConnectMSMode(pins);
            CHECK(cmsv == (int)UTL_VOID_VALUE);
            ConnectStateM1D csv = VI.GetMSState(pins);
            CHECK(csv == (int)UTL_VOID_VALUE);
            VI.DisconnectMS(pins); // // generic error message on disconnect measure sense
            VI.Gate(pins, VI_GATE_OFF_HIZ); // generic error message on gate state
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
            { std::vector<VI_GATE_MODE> const values{VI_GATE_AUTO_OFF, VI_GATE_NO_AUTO_OFF, VI_GATE_TRIGGERED};
                for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
                    VI.SetGateMode(pins, *itr); // generic error message on gate mode
            }
            VIGateModeM1D gmv = VI.GetGateMode(pins);
            CHECK(gmv == (int)UTL_VOID_VALUE);
            VI.SetGateTime(pins, 0.0); // generic error message on gate time
            CHECK(VI.GetGateTime(pins) == UTL_VOID_VALUE);
            {
                std::vector<VI_GUARD_MODE> const values{VI_GUARD_FLOATING, VI_GUARD_GROUNDED};
                for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
                    VI.SetGuardDisconnectMode(pins, *itr); // generic error message on guard disconnect mode
            }
            VIGuardModeM1D grmv = VI.GetGuardDisconnectMode(pins);
            CHECK(grmv == (int)UTL_VOID_VALUE);

            // Trigger
            UnitTestSetupObjects setupObjects("SyncTable1");
            CHECK(setupObjects.Valid());
            {
                std::vector<VI_TRIGGER_TYPE> const values{VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE};
                for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
                    VI.ConnectSourceTrigger(pins, *itr, "Sync1"); // ErrMsg2
                    csv = VI.GetSourceTriggerConnectState(pins, *itr);
                    CHECK(csv == (int)UTL_VOID_VALUE);
                    StringS1D sv = VI.GetSourceTriggerSyncRef(pins, *itr);
                    CHECK(sv == "");
                }
            }
            VI.ConnectMeasureTrigger(pins, VI_TRIGGER_GATE, "Sync1"); // ErrMsg1
            VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, ""); // generic error message on sync ref line
            VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, ""); // generic error message on sync ref line
            VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_GATE); // ErrMsg1
            VI.SetMeasureTriggerDelay(pins, -1.0); // generic error message on measure trigger delay
            VI.SetMeasureTriggerDelay(pins, 82.0e-6); // generic error message on measure trigger delay
            { // invalid setup or param
                FloatM1D value(pins.GetNumPins(), DEF_MEASURE_TRIGGER_DELAY);
                value[SITE_1][1] = 10.0e-9;
                VI.SetMeasureTriggerDelay(pins, value); // ErrMsg3: must be same value per segment
                VI.SetMeasureTriggerDelay(pins, DEF_MEASURE_TRIGGER_DELAY); // set back the default
                CHECK_EQUAL(DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins));
            }

            // Clamps
            VI.SetClampsI(pins, 2.00e-3, 2.001e-3); // ErrMsg8
            CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
            VI.SetClampsI(pins, 1.1e-3, -1e-3); // ErrMsg8
            CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
            VI.SetClampsI(pins, -2e-3, 2e-3); // ErrMsg9
            CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
            VI.SetClampsI(pins, 4.2e-3, -4.2e-3); // ErrMsg10
            CHECK_CLOSE(-DEF_ICLAMP, VI.GetClampImin(pins), 1e-10);
            {
                FloatM1D iClampMax(pins.GetNumPins(), 3.00e-3);
                FloatM1D iClampMin(pins.GetNumPins(), 3.001e-3);
                iClampMax[SITE_1][1] = 2.0e-3;
                iClampMin[SITE_1][1] = -2.0e-3;
                VI.SetClampsI(pins, iClampMax, iClampMin); // ErrMsg11
                CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
            }
            {
                FloatM1D iClampMax(pins.GetNumPins(), 3.1e-3);
                FloatM1D iClampMin(pins.GetNumPins(), -3e-3);
                iClampMax[SITE_1][1] = 1.1e-3;
                iClampMin[SITE_1][1] = -1.1e-3;
                VI.SetClampsI(pins, iClampMax, iClampMin); // ErrMsg11
                CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
            }
            {
                FloatM1D iClampMax(pins.GetNumPins(), -3.00e-3);
                FloatM1D iClampMin(pins.GetNumPins(), 3.00e-3);
                iClampMax[SITE_1][1] = 2.00e-3;
                iClampMin[SITE_1][1] = -2.00e-3;
                VI.SetClampsI(pins, iClampMax, iClampMin); // ErrMsg12
                CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
            }
            {
                FloatM1D iClampMax(pins.GetNumPins(), 4.3e-3);
                FloatM1D iClampMin(pins.GetNumPins(), -4.3e-3);
                iClampMax[SITE_1][1] = 4.0e-3;
                iClampMin[SITE_1][1] = -4.0e-3;
                VI.SetClampsI(pins, iClampMax, iClampMin); // ErrMsg13
                CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
            }

            VI.SetClampsV(pins, 12.6, -12.5); // ErrMsg25
            CHECK_CLOSE(MAX_VCLAMP_CPM_12p5V, VI.GetClampVmax(pins), 1e-10);
            VI.SetClampsV(pins, 12.5, -12.7); // ErrMsg24
            CHECK_CLOSE(MIN_VCLAMP_CPM_12p5V, VI.GetClampVmin(pins), 1e-10);
            VI.SetClampsV(pins, 12.0, (12.0+400e-6)); // ErrMsg26
            CHECK_CLOSE(MIN_VCLAMP_CPM_12p5V, VI.GetClampVmin(pins), 1e-10);
            {
                FloatM1D vClampMax(pins.GetNumPins(), 11.0);
                FloatM1D vClampMin(pins.GetNumPins(), (11.0+400e-6));
                vClampMax[SITE_1][1] = 10.0;
                vClampMin[SITE_1][1] = -10.0;
                VI.SetClampsV(pins, vClampMax, vClampMin); // ErrMsg27
                CHECK_CLOSE(MAX_VCLAMP_CPM_12p5V, VI.GetClampVmax(pins), 1e-10);
            }

            // Force
            VI.ForceV(pins, 2.0, -1.9); // ErrMsg20: must comply with force <= range, imitate user constraints test
            CHECK_EQUAL(DEF_VOLTAGE, VI.GetForceV(pins));
            {
                FloatM1D vForce(pins.GetNumPins(), 12.1);
                FloatM1D vRange(pins.GetNumPins(), -12.0);
                vForce[SITE_1][1] = 5.0;
                vRange[SITE_1][1] = 6.0;
                VI.ForceV(pins, vForce, vRange); // ErrMsg21
                CHECK_EQUAL(DEF_VOLTAGE, VI.GetForceV(pins));
            }
            VI.ForceV(pins, 12.55); // generic error message on PrVForce->Validate()
            CHECK_EQUAL(DEF_VOLTAGE, VI.GetForceV(pins));
            VI.ForceI(pins, 4.1e-3, 4e-3); // generic error message on force I
            CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
            CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));
            // TODO: put back this line and remove the next line when FW supports power consumption
            //VI.ForceI(pins, 3e-3, 4.1e-3); // generic error message on force I range
            VI.ForceI(pins, 2e-3, 4.1e-3); // generic error message on force I range
            CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
            CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));
            // TODO: put back this line and remove the next line when FW supports power consumption
            //VI.ForceI(pins, 3e-3, 2.9e-3); // ErrMsg29: must comply with force <= range, imitate user constraints test
            VI.ForceI(pins, 2e-3, 1.9e-3); // ErrMsg29: must comply with force <= range, imitate user constraints test
            CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
            {
                FloatM1D iForce(pins.GetNumPins(), 2e-3);
                FloatM1D iRange(pins.GetNumPins(), 1.9e-3);
                iForce[SITE_1][1] = 3e-3;
                iRange[SITE_1][1] = 4e-3;
                VI.ForceI(pins, iForce, iRange); // ErrMsg30
                CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
            }
            VI.ForceV(pins, 10, 12.6); // generic error message force V range
            CHECK_EQUAL(MAX_FV_RANGE_CPM_12p5V, VI.GetForceVRange(pins));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

            // Force against connect VM
            VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
            VI.ForceV(pins, 1.0); // ErrMsg6
            VI.ForceI(pins, 1e-3); // ErrMsg28
            VI.Disconnect(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

            // In the normal user application, we do not support FV when changing the compliance mode
            // directly without changing adapterboard from 12.5V to 25V or vice versa.
            // We only support in the DCV. This tests the GCOV for the exception code
            RuntimeManager &runtimeManager(RuntimeManager::Reference());
            runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_25V);
            VI.ForceV(pins, 20.0, 25.0); // generic error message but only in the HUT (not EUT) environment
            runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V);

            // Measure
            {
                PinML loSampleRatePins("pgLoSampleRate");
                VI.SetMeasureDelay(loSampleRatePins, 5e-6, 4e-6); // ErrMsg47
                FloatM1D utlVoidM1D(loSampleRatePins.GetNumPins());
                utlVoidM1D = UTL_VOID;
                FloatM1D resultM1D;
                VI.MeasureVAverage(loSampleRatePins, resultM1D, utlVoidM1D); // supposed to test ErrMsg37 but it not reachable
            }
            {
                PinML loSampleRatePins("pgLoSampleRate");
                VI.SetMeasureDelay(loSampleRatePins, 4e-6); // ErrMsg49
            }
            {
                std::vector<VI_MEASURE_TYPE> const ivalues{
                    VI_MEASURE_RAIL_MAX,
                    VI_MEASURE_RAIL_MIN,
                    VI_MEASURE_MS_HS,
                    VI_MEASURE_MS_LS,
                    VI_MEASURE_MS_DIFF,
                    VI_MEASURE_V_I,
                    VI_MEASURE_GROUND,
                    VI_MEASURE_THEVENIN,
                    VI_MEASURE_VDIFF,
                    VI_MEASURE_VCHARGE,
                    VI_MEASURE_V_SEQUENTIAL_CONTINUITY,
                    VI_MEASURE_V_SEQUENTIAL_LEAKAGE};
                std::vector<VI_MEASURE_MODE> const jvalues{VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
                for (auto itr(ivalues.begin()), iEnd(ivalues.end()); itr != iEnd; ++itr) {
                    for (auto jtr(jvalues.begin()), jEnd(jvalues.end()); jtr != jEnd; ++jtr) {
                        VI.StartMeasure(pins, *itr, *jtr); // generic error message for measure type
                        VI.StartMeasure(pins, *itr, *jtr, 0.0, 0, 0.0); // generic error message for measure type/sample/delay
                        VI.StartMeasure(pins, *itr, *jtr, 0.0, 0, 0.0, 0); // generic error message for measure type/sample/delay/avgcount
                        VI.StartMeasureDiff(pins, UTL_VOID, *itr, *jtr); // ErrMsg42
                    }
                }
            }
            VI.StartMeasure(pins, VI_MEASURE_V, static_cast<VI_MEASURE_MODE>(-1)); // generic error message for measure mode
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DBL_MAX, MIN_MEASURE_SAMPLES, DEF_MEASURE_SAMPLE_PERIOD); // generic error message for measure vrange
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, -12.6, MIN_MEASURE_SAMPLES, DEF_MEASURE_SAMPLE_PERIOD); // generic error message for measure vrange
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 12.6, MIN_MEASURE_SAMPLES, DEF_MEASURE_SAMPLE_PERIOD); // generic error message for measure vrange
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DEF_MV_RANGE, -1, DEF_MEASURE_SAMPLE_PERIOD); // generic error message for measure sample
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DEF_MV_RANGE, MIN_MEASURE_SAMPLES, -1); // generic error message for measure delay
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DEF_MV_RANGE, MIN_MEASURE_SAMPLES, DEF_MEASURE_SAMPLE_PERIOD, -1); // generic error message for measure avgcount
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DEF_MV_RANGE, MIN_MEASURE_SAMPLES, 2.24e-6, 1); // generic error message for measure delay

            FloatM1D resultM1D;
            FloatM2D resultM2D;
            VI.MeasureVdiffAverage(pins, UTL_VOID, resultM1D, resultM1D); // ErrMsg42
            VI.MeasureVdiffSamples(pins, UTL_VOID, resultM2D, resultM2D); // ErrMsg42
            CHECK_EQUAL(DEF_MV_RANGE, VI.GetMeasureVRange(pins));
            { // invalid setup or param
                VI.SetMeasureSamples(pins, 3); // set sample to 3 and average count to 3 for all site to initialize before negative test
                VI.SetSamplesAverageCount(pins, 3);
                UnsignedM1D ivalue(pins.GetNumPins(), MIN_MEASURE_SAMPLES);
                ivalue[SITE_1][1] = 2;
                VI.SetMeasureSamples(pins, ivalue); // ErrMsg44: must be same value per segment
                VI.SetSamplesAverageCount(pins, ivalue); // ErrMsg45: must be same value per segment
                // Only channels in the first segment of each site are changed to 1 before the exception
                // but the rest of channels are still 3.
                CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins)[SITE_1][1]);
                CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetSamplesAverageCount(pins)[SITE_1][1]);
                CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins)[SITE_2][1]);
                CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetSamplesAverageCount(pins)[SITE_2][1]);

                CHECK_EQUAL(3, VI.GetMeasureSamples(pins)[SITE_1][80]);
                CHECK_EQUAL(3, VI.GetSamplesAverageCount(pins)[SITE_1][80]);
                CHECK_EQUAL(3, VI.GetMeasureSamples(pins)[SITE_2][80]);
                CHECK_EQUAL(3, VI.GetSamplesAverageCount(pins)[SITE_2][80]);

                FloatM1D fvalue(pins.GetNumPins(), 2.86e-6);
                Sites savedSites = ActiveSites;
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    RunTime.SetActiveSites(siteItr.GetValue());
                    VI.SetMeasureDelay(pins, fvalue); // generic error message: minimum sample delay is too low (< 5us) for Low Sample mode
                    RunTime.SetActiveSites(savedSites);
                }
                VI.SetMeasureDelay(pins, 129e-6); // generic error message: maximum sample delay is too high (> 128us) for Low Sample mode
                VI.SetMeasureSamples(pins, 0); // generic error message
                VI.SetMeasureSamples(pins, 131073); // generic error message
                VI.SetSamplesAverageCount(pins, 0); // generic error message
                VI.SetSamplesAverageCount(pins, 129); // generic error message
                VI.SetMeasureVRange(pins, -12.6); // generic error message
                VI.SetMeasureVRange(pins, 12.6); // generic error message
                VI.SetMeasureIRange(pins, -4.1); // generic error message
                VI.SetMeasureIRange(pins, 4.1); // generic error message
                VI.SetMeasureDelay(pins, 4.9e-6); // generic error message
                VI.SetMeasureDelay(pins, 129e-6); // generic error message

                FloatM1D rvalue(pins.GetNumPins(), 5.1e-6);
                VI.SetMeasureDelay(pins, rvalue); // ok
                CHECK_CLOSE(rvalue, VI.GetMeasureDelay(pins, false), 1e-10);
                fvalue[SITE_1][1] = 5.1e-6;
                VI.SetMeasureDelay(pins, fvalue, 2.86e-6); // generic error message: must be same sample delay value per segment
                VI.SetMeasureDelay(pins, rvalue); // ok
                VI.SetMeasureDelay(pins, rvalue, 3e-6);  // should be ok
                CHECK_CLOSE(rvalue, VI.GetMeasureDelay(pins, false), 1e-10);
                CHECK_CLOSE(3e-6, VI.GetMeasureDelay(pins, true), 1e-10);
                FloatM1D minDelay(pins.GetNumPins(), 5.0e-6 );
                minDelay[SITE_1][1] = 2.91e-6;
                VI.SetMeasureDelay(pins, rvalue, minDelay); // ErrMsg46: must be same minDelay value per segment
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    RunTime.SetActiveSites(siteItr.GetValue());
                    VI.SetMeasureDelay(pins, 100e-6, 2e-6); // ErrMsg48: minimum sample delay is too low (< 2.86us) for High Sample mode
                    RunTime.SetActiveSites(savedSites);
                }
                VI.SetMeasureDelay(pins, 100e-6, 5.01e-6); // ErrMsg48: maximum sample delay is too high (> 5us) for High Sample mode

                {
                    FloatM1D measDelay(pins.GetNumPins(), 6.1e-6);
                    measDelay [SITE_1][1] = 7.1e-6;
                    VI.SetMeasureDelay(pins, measDelay); // ErrMsg50
                }
            }

            // Ripple
            {
                std::vector<VI_RIPPLE_CONNECT_PATH> const ivalues{
                    VI_RIPPLE_TO_DUT,
                    VI_RIPPLE_TO_DUT_DIFF,
                    VI_RIPPLE_TO_ABUS,
                    VI_RIPPLE_TO_ABUS_DIFF,
                    VI_RIPPLE_SOURCE,
                    VI_RIPPLE_DISCONNECTED};
                std::vector<VI_RIPPLE_MODE> const jvalues{VI_RIPPLE_NONINVERTED, VI_RIPPLE_INVERTED};
                for (auto itr(ivalues.begin()), iEnd(ivalues.end()); itr != iEnd; ++itr)
                    for (auto jtr(jvalues.begin()), jEnd(jvalues.end()); jtr != jEnd; ++jtr)
                        VI.ConnectRipple(pins, *itr, *jtr); // generic error message
            }
            VI.DisconnectRipple(pins);
            VIRippleConnectPathM1D rcpv = VI.GetRippleConnectPath(pins);
            CHECK(rcpv == (int)UTL_VOID_VALUE);
            VIRippleModeM1D rmv = VI.GetRippleMode(pins);
            CHECK(rmv == (int)UTL_VOID_VALUE);
            VI.SetRippleGain(pins, 0.0); //gereric error message
            CHECK(VI.GetRippleGain(pins) == UTL_VOID_VALUE);

            // Ammeter and Load Compensation
            VI.SetAmmeterCompensation(pins, false); // generic error message
            BoolM1D bv = VI.GetAmmeterCompensationState(pins);
            CHECK(bv == (int)UTL_VOID_VALUE);
            VI.SetBandwidth(pins, 0.0); // generic error message
            VI.SetDefaultBandwidth(pins); // ok
            CHECK(VI.GetBandwidth(pins) == UTL_VOID_VALUE);
            VI.SetBandwidthFactors(pins, 0.0, 0.0, 0.0); // generic error message
            FloatM1D t1, t2, gain;
            VI.GetBandwidthFactors(pins, t1, t2, gain); // ok
            CHECK(t1 == UTL_VOID_VALUE);
            CHECK(t2 == UTL_VOID_VALUE);
            CHECK(gain == UTL_VOID_VALUE);
            {
                std::vector<VI_COMPENSATION_TYPE> const values{
                    VI_COMP_MIN_RISE_TIME, VI_COMP_MIN_SETTLING_TIME, VI_COMP_MIN_OVERSHOOT, VI_COMP_MIN_RESISTANCE};
                for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
                    VI.SetBandwidthV(pins, *itr, 0.0); // ok
            }

            // Waveform
            VI.DefineWaveform("dummy", pins); // ok
            {
                std::vector<VI_FORCE_TYPE> const values{VI_FORCE_V, VI_FORCE_I, VI_FORCE_R};
                for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
                    VI.DefineWaveform("dummy", pins, *itr); // generic error message
                    VI.DefineRampWaveform("dummy", pins, 0.0, 0.0, 0, *itr);
                    VI.DefineSineWaveform("dummy", pins, 0.0, 0.0, 0.0, 0.0, 0, *itr);
                    VI.DefineTriangleWaveform("dummy", pins, 0.0, 0.0, 0, *itr);
                }
            }
            VI.DefineRampWaveform("dummy", pins, 0.0, 0.0, 0);
            VI.DefineSineWaveform("dummy", pins, 0.0, 0.0, 0.0, 0.0, 0);
            VI.DefineTriangleWaveform("dummy", pins, 0.0, 0.0, 0);
            VI.GetWaveformType("");
            VI.GetWaveformForceType("");
            VI.GetRampWaveformStartLevel("");
            VI.GetRampWaveformStopLevel("");
            VI.GetSineWaveformAmplitude("");
            VI.GetSineWaveformFrequency("");
            VI.GetSineWaveformOffset("");
            VI.GetSineWaveformPhase("");
            VI.GetTriangleWaveformPeakLevel("");
            VI.GetTriangleWaveformStartLevel("");
            VI.SetWaveformLoopCount("", 0);
            VI.GetWaveformLoopCount("");
            VI.SetWaveformRange("", 0.0);
            VI.GetWaveformRange("", pins);
            VI.SetWaveformSampleRate("", 0.0);
            VI.GetWaveformSampleRate("", pins);
            VI.GetWaveformSamples("");

            VI.LoadWaveform("");
            VI.LoadWaveform("", FloatM1D());
            VI.SelectWaveform("", pins);
            VI.SelectWaveform("", pins, 0, 0);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);
            VI.StopWaveform(pins);
            VI.GetWaveformNames(pins[0]);
            VI.DeleteWaveform("");
            VI.DeleteAllWaveforms();

            // Miscellaneous
            VI.EnableAutomaticRails(pins);
            bv = VI.GetAutoRailsState(pins);
            CHECK(bv == (int)UTL_VOID_VALUE);
            VI.SetChargeWaitThreshold(pins, 0.0);
            fv = VI.GetChargeWaitThreshold(pins);
            CHECK(fv == UTL_VOID_VALUE);
            VIRailsModeM1D rlmv = VI.GetRailsMode(pins);
            {
                std::vector<VI_SOURCE_TYPE> const values{
                    VI_SOURCE_VIS,
                    VI_SOURCE_PAS,
                    VI_SOURCE_LOAD_CONTINUITY,
                    VI_SOURCE_LOAD_LEAKAGE};
                for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
                    VI.SetSource(pins, *itr); // generic error message
                }
            }
            VISourceM1D gs = VI.GetSource(pins);
            CHECK(gs == (int)UTL_VOID_VALUE);

        } else { // 25V compliance mode

            // Clamps

            VI.SetClampsV(pins, 25.1, -2.0); // ErrMsg25
            CHECK_CLOSE(MAX_VCLAMP_CPM_25V, VI.GetClampVmax(pins), 1e-10);
            VI.SetClampsV(pins, 25.0, -2.1); // ErrMsg24
            CHECK_CLOSE(MIN_VCLAMP_CPM_25V, VI.GetClampVmin(pins), 1e-10);

            // Force
            VI.ForceV(pins, -2.5, 2.6); // generic error message
            CHECK_EQUAL(DEF_VOLTAGE, VI.GetForceV(pins));
            CHECK_EQUAL(MAX_FV_RANGE_CPM_25V, VI.GetForceVRange(pins));
            VI.ForceV(pins, 2.0, -1.9); // ErrMsg20: must comply with force <= range, imitate user constraints test
            CHECK_EQUAL(MAX_FV_RANGE_CPM_25V, VI.GetForceVRange(pins));
            CHECK_EQUAL(DEF_VOLTAGE, VI.GetForceV(pins));

            // In the normal user application, we do not support FV when changing the compliance mode
            // directly without changing adapterboard from 12.5V to 25V or vice versa.
            // We only support in the DCV. This tests the GCOV for the exception code
            RuntimeManager &runtimeManager(RuntimeManager::Reference());
            runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_12p5V);
            VI.ForceV(pins, -10, 12.5); // generic error message but only in the HUT (not EUT) environment
            runtimeManager.setComplianceMode(iPins, COMPLIANCE_MODE_25V);

            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, -2.1, MIN_MEASURE_SAMPLES, DEF_MEASURE_SAMPLE_PERIOD); // generic error message
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 25.1, MIN_MEASURE_SAMPLES, DEF_MEASURE_SAMPLE_PERIOD); // generic error message
        }
    }
}

// Analog pins are one-based
void DoAnalogPinBase(int cpmIdx)
{

    int pinIdx(0);
    // VI channels (1 based number)
    // pins                         {pin1  }, {pin2  }
    // sites:                       {s1, s2}, {s1, s2}
    int adapterChanExpect[2][2] = { {1,  1 }, {2,  2 } };

    IMPORT_UT_CONTEXT();
    {
        PinM pin("pin1");
        IntM chans(pin.GetSlotChannel());
        CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
        CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
        //std::cout << "PD3x GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

        PinML pins("pin1+pin2");
        CHECK(pins.Valid());
        for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
            PinM pin(*pItr);
            IntM chans(pin.GetSlotChannel());
            CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
            CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
            //std::cout << "PD3x GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
        }

        // Board channels (0 base number):
        // pins              {pin1,   pin2  }
        // sites:            {s1, s2, s1, s2}
        int chanExpects[4] = {0,  0,  1,  1 };
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.DisableInvalidPins();
        utl_IPinMLIter ipinItr;
        int chanId(0);
        for (ipinItr = iPins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
            int chan = (*ipinItr).GetBoardChannel();
            CHECK_EQUAL(chanExpects[chanId], chan);
            //std::cout << "PD3x GetBoardChannel, IPinML: chan = " << chan << std::endl;
        }
    }
}

void DoInitialize(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    enum { cpmSize = 2 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const double defConfigVs  [cpmSize] = {  12.5,  25.0 };
    const double defVclampsMax[cpmSize] = {  12.5,  25.0 };
    const double defVclampsMin[cpmSize] = { -12.5, -2.0  };
    const double defFVranges  [cpmSize] = {  12.5,  25.0 };
    const double defMVranges  [cpmSize] = {  12.5,  25.0 };
    const double defRailVsMax [cpmSize] = {  12.5,  25.0 };
    const double defRailVsMin [cpmSize] = { -12.5, -2.0  };

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const ComplianceModeS cpm(cpms[cpmIdx]);

        const double defConfigV(defConfigVs[cpmIdx]);
        const double defVclampMax(defVclampsMax[cpmIdx]);
        const double defVclampMin(defVclampsMin[cpmIdx]);
        const double defFVrange(defFVranges[cpmIdx]);
        const double defMVrange(defMVranges[cpmIdx]);
        const double defRailVMax(defRailVsMax[cpmIdx]);
        const double defRailVMin(defRailVsMin[cpmIdx]);

        // change values per site/pin
        FloatM fvalueM(5.0);
        fvalueM[SITE_1] = 2.5;
        VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
        UnitTestSetupObjects setupObjects("SyncTable1");
        CHECK(setupObjects.Valid());
        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync1");
        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync1");
        VI.SetMeasureTriggerDelay(pins, 1e-6);
        VI.SetMeasureVRange(pins, 7.0);
        VI.SetClampsI(pins, 1e-3, -1e-3);
        VI.SetClampsV(pins, 8.0, -1.0);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceV(pins, 5.0, 6.0);
        VI.ForceI(pins, 1e-3, 2e-3);
        VI.SetMeasureSamples(pins, 20);
        VI.SetSamplesAverageCount(pins, 10);
        VI.SetMeasureDelay(pins, 10e-6);
        VI.SetInvalidMeasureValue(pins, -9999.9);
        VI.SetMeasureMethod(MEASURE_SERIAL);
        VI.SetRailsV(pins, 15.0, -1.5);
        VI.SetTimeout(3.0);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);

        VI.Initialize(pins);

        // Config
        CHECK_EQUAL(defConfigV, VI.GetConfigV(pins));
        CHECK_EQUAL(MAX_FI_RANGE, VI.GetConfigI(pins));
        CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

        // Connect
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
        CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));

        // Trigger
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
        CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
        CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
        CHECK_EQUAL(DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins));

        // Clamp
        CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
        CHECK_CLOSE(-DEF_ICLAMP, VI.GetClampImin(pins), 1e-10);
        CHECK_EQUAL(defVclampMax, VI.GetClampVmax(pins));
        CHECK_EQUAL(defVclampMin, VI.GetClampVmin(pins));

        // Force
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(DEF_VOLTAGE, VI.GetForceV(pins));
        CHECK_EQUAL(defFVrange, VI.GetForceVRange(pins));
        CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
        CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));

        // Measure
        CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
        CHECK_EQUAL(defMVrange, VI.GetMeasureVRange(pins));
        CHECK_EQUAL(DEF_MI_RANGE, VI.GetMeasureIRange(pins));
        CHECK_EQUAL(DEF_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(DEF_MEASURE_SAMPLES_AVGCOUNT, VI.GetSamplesAverageCount(pins));
        CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
        CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
        CHECK_EQUAL(DEF_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));
        CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

        // Misc
        CHECK_EQUAL(DEF_TIMEOUT, VI.GetTimeout());
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
        CHECK_EQUAL(DEF_DUTY_CYCLE_CREDIT, VI.ReadDutyCycleCredit(pins));
        CHECK_EQUAL(defRailVMax, VI.GetRailVmax(pins));
        CHECK_EQUAL(defRailVMin, VI.GetRailVmin(pins));
    }
}

// Below are test blocks categorized as in the syntax document
// Test the Connect routines
void DoConnect(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    enum { cpmSize = 2 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    // have to test connect before disconnect, because of cached defaults
    enum { VIConnectPathSize = 1, VIConnectModeSize = 4 };
    VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
    VI_CONNECT_MODE modes[VIConnectModeSize]    = { VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM, VI_MODE_LOCAL };
    VI_CONNECT_MODE expModes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_LOCAL,  VI_MODE_VM, VI_MODE_LOCAL };

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const ComplianceModeS cpm(cpms[cpmIdx]);

        const int numPins(pins.GetNumPins());
        VIConnectPathM1D connectPathM1D(numPins);
        VIConnectModeM1D connectModeM1D(numPins);

        for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) {
            const VI_CONNECT_PATH path(paths[pdx]);
            for (int mdx = 0; mdx < VIConnectModeSize; ++mdx) {
                const VI_CONNECT_MODE mode(modes[mdx]);
                const VI_CONNECT_MODE expMode(expModes[mdx]);
                // test VI.Connect(PinML, path, mode)
                Breakpoint("Before_Connect");

                VI.Connect(pins, path, mode);
                readPmuConnect(pins, connectPathM1D, connectModeM1D);
                CHECK_EQUAL(path, connectPathM1D);
                CHECK_EQUAL(expMode, connectModeM1D);

                Breakpoint("After_Connect");
                CHECK_EQUAL(paths[pdx], VI.GetConnectPath(pins));
                CHECK_EQUAL(expModes[mdx], VI.GetConnectMode(pins));
                // test VI.ConnectDZ(PinML, mode)
                if (modes[mdx] != VI_MODE_VM) {
                    VI.ConnectDZ(pins, modes[mdx]);
                    CHECK_EQUAL(expModes[mdx], VI.GetConnectDZMode(pins));
                }
            }
        }

        // test Disconnect
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        VI.Disconnect(pins);
        readPmuConnect(pins, connectPathM1D, connectModeM1D);
        CHECK_EQUAL(VI_DISCONNECTED, connectPathM1D);
        CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));

        // Test multiple site values
        VIConnectPathM1D pathM1D(pins.GetNumPins(), VI_TO_DUT);
        VIConnectModeM1D modeM1D(pins.GetNumPins());
        VIConnectModeM1D expModeM1D(pins.GetNumPins());

        modeM1D[SITE_1] = VI_MODE_LOCAL;
        modeM1D[SITE_2] = VI_MODE_REMOTE;

        expModeM1D[SITE_1] = VI_MODE_LOCAL;
        expModeM1D[SITE_2] = VI_MODE_LOCAL;

        // test VI.Connect(PinM, path, mode) for multiple site values
        VI.Connect(pins, pathM1D, modeM1D);
        readPmuConnect(pins, connectPathM1D, connectModeM1D);
        CHECK_EQUAL(pathM1D, connectPathM1D);
        CHECK_EQUAL(expModeM1D, connectModeM1D);
        CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
        CHECK_EQUAL(expModeM1D, VI.GetConnectMode(pins));

        // test VI.ConnectDZ(PinM, mode) for multiple site values
        VI.ConnectDZ(pins, modeM1D);
        CHECK_EQUAL(expModeM1D, VI.GetConnectDZMode(pins));

        modeM1D[SITE_1] = VI_MODE_LOCAL;
        modeM1D[SITE_2] = VI_MODE_VM;

        expModeM1D[SITE_1] = VI_MODE_LOCAL;
        expModeM1D[SITE_2] = VI_MODE_VM;

        // test VI.Connect(PinM, path, mode) for multiple site values
        VI.Connect(pins, pathM1D, modeM1D);
        readPmuConnect(pins, connectPathM1D, connectModeM1D);
        CHECK_EQUAL(pathM1D, connectPathM1D);
        CHECK_EQUAL(expModeM1D, connectModeM1D);
        CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
        CHECK_EQUAL(expModeM1D, VI.GetConnectMode(pins));

        // test Disconnect
        VI.ConnectDZ(pins, VI_MODE_LOCAL);
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));

        VI.Disconnect(pins);
        readPmuConnect(pins, connectPathM1D, connectModeM1D);
        CHECK_EQUAL(VI_DISCONNECTED, connectPathM1D);
        CHECK_EQUAL(VI_MODE_LOCAL, connectModeM1D);
        Breakpoint("After_Disconnect");
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    }
}

void DoTrigger(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    enum { cpmSize = 2 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        UnitTestSetupObjects setupObjects("SyncTable1");
        CHECK(setupObjects.Valid());
        std::vector<VI_TRIGGER_TYPE> const values{VI_TRIGGER_START, VI_TRIGGER_STEP};

        const ComplianceModeS cpm(cpms[cpmIdx]);

        for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
            DumpDebug1ML("ConnectMeasureTrigger");
            VI.ConnectMeasureTrigger(pins, *itr, "Sync1");
            auto jtr(itr);
            if (++jtr == iEnd)
                jtr = values.begin();
            CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pins, *itr));
            CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, *jtr));
            CHECK_EQUAL("Sync1", VI.GetMeasureTriggerSyncRef(pins, *itr));
            CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, *jtr));

            DumpDebug1ML("DisconnectMeasureTrigger");
            VI.DisconnectMeasureTrigger(pins, *itr);
            CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, *itr));
            CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, *jtr));
            CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, *itr));
            CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, *jtr));
        }

        DumpDebug1ML("SetMeasureTriggerDelay");
        VI.SetMeasureTriggerDelay(pins, 1e-6);
        CHECK_EQUAL(1e-6, VI.GetMeasureTriggerDelay(pins));
        VI.SetMeasureTriggerDelay(pins, FloatS(UTL_VOID));
        CHECK_EQUAL(DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins));
    }
}

// Test the ForceV/ClampsI routines
void DoForceV(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    int const forceControlLen(6);
    VIForceControlS forceControls[forceControlLen] = {
        VI_FORCE_APPLY,
        VI_FORCE_CONNECT,
        VI_FORCE_ENABLE,
        VI_FORCE_REMOVE,
        VI_FORCE_DISABLE,
        UTL_VOID};

    enum { cpmSize = 2, vrangeLen = 4, iclampLen = 2 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const double vforces[cpmSize][vrangeLen] = {{ -11.5, 0.0,  11.5, 7.0  }, { 12.5, 0.0,  23.5, 16.5 }};
    const double vranges[cpmSize][vrangeLen] = {{ -11.6, 0.1,  11.6, 7.1  }, { 12.7, 0.2,  23.7, 16.7 }};
    const double vrangeshw[cpmSize] = { 12.5, 25.0     };
    const double iclamps[iclampLen] = { DEF_ICLAMP, MAX_ICLAMP };
    const double imRange(3.5e-3);

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID;

        const ComplianceModeS cpm(cpms[cpmIdx]);
        double const vrangehw(vrangeshw[cpmIdx]);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        // Seq 1:

        // Test forcing voltage for scalar values

        for (int vdx = 0; vdx < vrangeLen; ++vdx) {
            double const force(vforces[cpmIdx][vdx]);
            double const vrange(vranges[cpmIdx][vdx]);

            VI.SetClampsI (pins, iclamps[0]);
            VI.ForceV(pins, force);
            CHECK_EQUAL(force, VI.GetForceV(pins));
            CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
            CHECK_EQUAL(iclamps[0], VI.GetClampImax(pins));
            CHECK_EQUAL(-iclamps[0], VI.GetClampImin(pins));

            if (force > 0 && force <= 1.5) {
                VI.ForceV(pins, -force);
                CHECK_EQUAL(-force, VI.GetForceV(pins));
                CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
            }

            // Test ForceV(PinML, FloatM1D, FloatM1D)
            VI.SetClampsI (pins, iclamps[1], -iclamps[1]);
            VI.ForceV(pins, force, vrange);
            CHECK_EQUAL(force, VI.GetForceV(pins));
            CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
            CHECK_EQUAL(iclamps[1], VI.GetClampImax(pins));
            CHECK_EQUAL(-iclamps[1], VI.GetClampImin(pins));

            // since the force range is not symetrical, we only can test a negative
            // force if the force is bigger than 0 and less than or equal to 4.4.
            if (force > 0 && force <= 1.5) {
                VI.ForceV(pins, -force, -force - 0.4);
                CHECK_EQUAL(-force, VI.GetForceV(pins));
                CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
            }

            for (int idx = 0; idx < iclampLen; ++idx) {
                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
                VI.Force(pins, VI_FORCE_V, force, vrange, iclamps[idx]);
                CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
                CHECK_EQUAL(force, VI.GetForceV(pins));
                CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
                CHECK_EQUAL(iclamps[idx], VI.GetClampImax(pins));
                CHECK_EQUAL(-iclamps[idx], VI.GetClampImin(pins));

                for (int jdx = 0; jdx < iclampLen; ++jdx) {
                    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
                    VI.Force(pins, VI_FORCE_V, force, vrange, iclamps[jdx], -iclamps[jdx]);
                    CHECK_EQUAL(force, VI.GetForceV(pins));
                    CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
                    CHECK_EQUAL(iclamps[jdx], VI.GetClampImax(pins));
                    CHECK_EQUAL(-iclamps[jdx], VI.GetClampImin(pins));

                    for (int kdx = 0; kdx < forceControlLen; ++kdx) {
                        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
                        VI.Force(
                            pins,
                            VI_FORCE_V,
                            force,
                            vrange, // voltage force range
                            imRange, // current measure range
                            iclamps[jdx],
                            -iclamps[jdx],
                            forceControls[kdx]);
                        CHECK_EQUAL(force, VI.GetForceV(pins));
                        CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
                        CHECK_EQUAL(iclamps[jdx], VI.GetClampImax(pins));
                        CHECK_EQUAL(-iclamps[jdx], VI.GetClampImin(pins));
                    }
                    // restore back the default values before the next loop
                    VI.Force(
                        pins,
                        VI_FORCE_V,
                        force,
                        vrangehw, // voltage force range
                        DEF_MI_RANGE, // current measure range
                        MAX_ICLAMP,
                        -MAX_ICLAMP,
                        forceControls[0]);
                }
            }
        }

        // Seq 2:
        // Test forcing voltage for multisite values

        FloatM1D vforceM1D(pins.GetNumPins());
        FloatM1D vrangeM1D(pins.GetNumPins());
        FloatM1D irangeM1D(pins.GetNumPins());
        FloatM1D iclampM1D(pins.GetNumPins());
        vforceM1D[SITE_1] = cpm == COMPLIANCE_MODE_12p5V ? -11.5 : 1.5;
        vforceM1D[SITE_2] = cpm == COMPLIANCE_MODE_12p5V ?  11.5 : 23.5;

        vrangeM1D[SITE_1] = cpm == COMPLIANCE_MODE_12p5V ? 12.4 : 10.5;
        vrangeM1D[SITE_2] = cpm == COMPLIANCE_MODE_12p5V ? 11.9 : 24.5;

        irangeM1D[SITE_1] = 0.0024;
        irangeM1D[SITE_2] = 0.0025;

        // TODO: put back these two lines and remove the next two lines when FW supports power consumption
        //iclampM1D[SITE_1] = 0.0025;
        //iclampM1D[SITE_2] = 0.0026;
        iclampM1D[SITE_1] = 0.0015;
        iclampM1D[SITE_2] = 0.0016;
        VIForceControlS forceControl(VI_FORCE_APPLY);

        // Test ForceV(PinML, FloatM1D)
        VI.SetClampsI(pins, iclampM1D);
        VI.ForceV(pins, vforceM1D);
        CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
        CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
        CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
        VI.ForceV(pins, DEF_VOLTAGE);

        // Test ForceV(PinML, FloatM1D, FloatM1D)
        VI.ForceV(pins, vforceM1D, vrangeM1D);
        CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
        CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
        CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
        VI.ForceV(pins, DEF_VOLTAGE, MAX_FV_RANGE_CPM_12p5V);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D);
        CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
        CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
        CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
        VI.Force(pins, VI_FORCE_V, DEF_VOLTAGE, MAX_FV_RANGE_CPM_12p5V, MAX_ICLAMP);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D, -iclampM1D);
        CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
        CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
        CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
        VI.Force(pins, VI_FORCE_V, DEF_VOLTAGE, MAX_FV_RANGE_CPM_12p5V, MAX_ICLAMP);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
        VI.Force(
            pins,
            VI_FORCE_V,
            vforceM1D,
            vrangeM1D, // voltage force range
            irangeM1D, // current measure range
            iclampM1D,
            -iclampM1D,
            forceControl);
        CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
        CHECK_EQUAL(vrangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
        CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));

        VI.Disconnect(pins);

    }
}

// Test the ForceI/ClampsV routines
void DoForceI(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    int const forceControlLen(6);
    VIForceControlS forceControls[forceControlLen] = {
        VI_FORCE_APPLY,
        VI_FORCE_CONNECT,
        VI_FORCE_ENABLE,
        VI_FORCE_REMOVE,
        VI_FORCE_DISABLE,
        UTL_VOID};

    enum { cpmSize = 2, irangeLen = 3 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    // TODO: put back this line and remove the next line when FW supports power consumption
    //double iforces[irangeLen] =      {-2e-6,    3e-3,     0.0  };
    double iforces[irangeLen] =      {-2e-6,    1.8e-3,     0.0  };
    double irangeshw[irangeLen] =    { 4e-6,    3.1e-3,     MAX_FI_RANGE};
    // TODO: put back this line and remove the next line when FW supports power consumption
    //double expectForces[irangeLen] = {-10e-6,   3e-3,     10e-6};
    double expectForces[irangeLen] = {-10e-6,   1.8e-3,     10e-6};
    double expectRanges[irangeLen] = { 4e-3,    4e-3,     4e-3 };
    const double defVclampsMax[cpmSize] = {  12.5,  25.0 };
    const double defVclampsMin[cpmSize] = { -12.5, -2.0  };
    const double defVranges[cpmSize]    = {  12.5,  25.0 };

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const int numPins(pins.GetNumPins());
        FloatM1D utlVoidM1D(numPins);
        utlVoidM1D = UTL_VOID;

        const ComplianceModeS cpm(cpms[cpmIdx]);
        const double defVclampMax(defVclampsMax[cpmIdx]);
        const double defVclampMin(defVclampsMin[cpmIdx]);
        const double defVrange(defVranges[cpmIdx]);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        // Test forcing current for scalar values

        for (int idx = 0; idx < irangeLen; ++idx) {
            double force = iforces[idx];
            double rangehw = irangeshw[idx];
            double expectForce = promoteIValue(expectForces[idx]);
            double expectRange = expectRanges[idx];

            // Test SetClampsV and ForceI(PinML, FloatM1D)
            VI.SetClampsV(pins, defVclampMax, defVclampMin);
            VI.ForceI(pins, force, rangehw);
            CHECK_EQUAL(expectForce, VI.GetForceI(pins));
            CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
            CHECK_EQUAL(defVclampMax, VI.GetClampVmax(pins));
            CHECK_EQUAL(defVclampMin, VI.GetClampVmin(pins));

            int const numPins(pins.GetNumPins());
            FloatM1D iForceReadM1D(numPins);
            FloatM1D vClampLoReadM1D(numPins);
            FloatM1D vClampHiReadM1D(numPins);
            readPmuIForce(pins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
            CHECK_CLOSE(expectForce, iForceReadM1D, PE_FI_REF_VAL_LSB);
            CHECK_CLOSE(defVclampMin, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
            CHECK_CLOSE(defVclampMax, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);

            // Test SetClampsV and ForceI (PinML, FloatM1D)
            double vclampMax(cpm == COMPLIANCE_MODE_12p5V ? 7.5 : 15.5);
            double vclampMin(cpm == COMPLIANCE_MODE_12p5V ? -11.5 : -1.5);
            VI.SetClampsV(pins, vclampMax, UTL_VOID);
            VI.ForceI(pins, force, rangehw);
            CHECK_EQUAL(expectForce, VI.GetForceI(pins));
            CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
            CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
            CHECK_EQUAL(defVclampMin, VI.GetClampVmin(pins));

            // Test SetClampsV and ForceI (PinML, FloatM1D)
            VI.SetClampsV(pins, UTL_VOID, vclampMin);
            VI.ForceI(pins, force, rangehw);
            CHECK_EQUAL(expectForce, VI.GetForceI(pins));
            CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
            CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
            CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

            // Test SetClampsV and ForceI (PinML, FloatM1D)
            VI.SetClampsV(pins, utlVoidM1D, utlVoidM1D);
            VI.ForceI(pins, force, rangehw);
            CHECK_EQUAL(expectForce, VI.GetForceI(pins));
            CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
            CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
            CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

            if (force) { // no need to test -0, it is the same as 0
                VI.ForceI(pins, -force);
                CHECK_EQUAL(-expectForce, VI.GetForceI(pins));
                CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
            }

            for (int vdx = 1; --vdx >= 0;) { // inverse: no clampV restore
                int jdx = (vdx == 0 && idx == irangeLen - 2) ? irangeLen - 1 : idx;
                force = iforces[jdx];
                rangehw = irangeshw[jdx];
                double expectForce = promoteIValue(expectForces[jdx]);
                double expectRange = expectRanges[jdx];

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
                vclampMax = cpm == COMPLIANCE_MODE_12p5V ? 6.5 : 1.8;
                vclampMin = cpm == COMPLIANCE_MODE_12p5V ? -6.5 : -1.8;
                double const ifrange(force >= 0.0 ? (force + 10e-9) : (force - 10e-9));
                VI.Force(pins, VI_FORCE_I, force, ifrange, vclampMax);
                CHECK_EQUAL(expectForce, VI.GetForceI(pins));
                CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
                CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
                CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
                vclampMax = cpm == COMPLIANCE_MODE_12p5V ? 5.5 : 13.5;
                vclampMin = cpm == COMPLIANCE_MODE_12p5V ? -10.5 : -1.0;
                VI.Force(pins, VI_FORCE_I, force, ifrange, vclampMax, vclampMin);
                CHECK_EQUAL(expectForce, VI.GetForceI(pins));
                CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
                CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
                CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
                vclampMax = cpm == COMPLIANCE_MODE_12p5V ? 4.5 : 12.5;
                VI.Force(pins, VI_FORCE_I, force, ifrange, vclampMax, UTL_VOID);
                CHECK_EQUAL(expectForce, VI.GetForceI(pins));
                CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
                CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
                CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
                vclampMin = cpm == COMPLIANCE_MODE_12p5V ? -9.5 : -0.5;
                VI.Force(pins, VI_FORCE_I, force, ifrange, UTL_VOID, vclampMin);
                CHECK_EQUAL(expectForce, VI.GetForceI(pins));
                CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
                CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
                CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

                // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
                VI.Force(pins, VI_FORCE_I, force, ifrange, UTL_VOID, UTL_VOID);
                CHECK_EQUAL(expectForce, VI.GetForceI(pins));
                CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
                CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
                CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));

                vclampMax = cpm == COMPLIANCE_MODE_12p5V ? 11.5 : 24.5;
                for (int kdx = 0; kdx < forceControlLen; ++kdx) {
                    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
                    VI.Force(
                        pins,
                        VI_FORCE_I,
                        force,
                        ifrange, // current force range
                        3.5,     // voltage measure range
                        vclampMax,
                        UTL_VOID,
                        forceControls[kdx]);

                    CHECK_EQUAL(expectForce, VI.GetForceI(pins));
                    CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
                    CHECK_EQUAL(vclampMax, VI.GetClampVmax(pins));
                    CHECK_EQUAL(vclampMin, VI.GetClampVmin(pins));
                }
            }
        }

        // Test forcing current for multsite values

        int const numOfPins(pins.GetNumPins());
        FloatM1D iforceM1D(numOfPins);
        FloatM1D irangeM1D(numOfPins);
        FloatM1D vrangeM1D(numOfPins);
        FloatM1D vclampM1D(numOfPins);
        // TODO: put back these two lines and remove the next two lines when FW supports power consumption
        //iforceM1D[SITE_1] = -2.2e-6;
        //iforceM1D[SITE_2] = 2.5e-3;
        iforceM1D[SITE_1] = -1.2e-6;
        iforceM1D[SITE_2] = 1.5e-3;

        irangeM1D[SITE_1] = 4.096e-6;
        irangeM1D[SITE_2] = MAX_FI_RANGE;

        vrangeM1D[SITE_1] = defVrange;
        vrangeM1D[SITE_2] = defVrange;

        vclampM1D[SITE_1] = cpm == COMPLIANCE_MODE_12p5V ? 11.6 : 1.6;
        vclampM1D[SITE_2] = cpm == COMPLIANCE_MODE_12p5V ? 11.9 : 1.9;
        FloatM1D iExpectForceM1D(numOfPins);
        FloatM1D iExpectRangeM1D(numOfPins);
        // TODO: put back these two lines and remove the next two lines when FW supports power consumption
        //iExpectForceM1D[SITE_1] = promoteIValue(-2.2e-6);
        //iExpectForceM1D[SITE_2] = promoteIValue(2.5e-3);
        iExpectForceM1D[SITE_1] = promoteIValue(-1.2e-6);
        iExpectForceM1D[SITE_2] = promoteIValue(1.5e-3);

        iExpectRangeM1D[SITE_1] = MAX_FI_RANGE;
        iExpectRangeM1D[SITE_2] = MAX_FI_RANGE;
        VIForceControlS forceControl(VI_FORCE_APPLY);

        // Test ForceI(PinML, FloatM1D, FloatM1D)
        VI.SetClampsV(pins, vclampM1D, -vclampM1D);
        VI.ForceI(pins, iforceM1D);
        CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
        CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
        CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
        CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));
        VI.ForceI(pins, DEF_CURRENT);
        VI.SetClampsV(pins, vclampM1D, -vclampM1D);

        // Test ForceI(PinML, FloatM1D, FloatM1D)
        VI.ForceI(pins, iforceM1D, irangeM1D);
        CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
        CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
        CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
        VI.ForceI(pins, DEF_CURRENT, DEF_FI_RANGE);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        // Cannot test this VI statement since the vclamp is not symetrical
        //VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D);

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D, -vclampM1D);
        CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
        CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
        CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
        CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
        VI.Force(
            pins,
            VI_FORCE_I,
            iforceM1D,
            irangeM1D, // voltage force range
            vrangeM1D, // current measure range
            vclampM1D,
            -vclampM1D,
            forceControl);
        CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
        CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
        CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
        CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));

        VI.Force(pins, VI_FORCE_V, 0.0, defVrange, MAX_ICLAMP);
        VI.Disconnect(pins);
        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    }
}

void DoMeasureEngine(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    enum { cpmSize = 2 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        PinML pinsTrig("trigOut");
        CHECK(pins.Valid());
        CHECK(pinsTrig.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const ComplianceModeS cpm(cpms[cpmIdx]);

        DumpDebug1ML("SetMeasureSamples");
        UnsignedM1D ivalue(pins.GetNumPins(), 16);
        ivalue[SITE_1] = 32;

        // Set to high accuracy mode before using 6.25V range
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);

        VI.SetMeasureSamples(pins[0],  ivalue[0]); // set chan 1 on seg 1
        VI.SetMeasureSamples(pins[80], ivalue[0]); // set chan 81 on seg 2
        VI.SetMeasureSamples(pins[86], ivalue[0]); // set chan 161 on seg 3
        VI.SetMeasureSamples(pins[89], ivalue[0]); // set chan 241 on seg 4
        CHECK_EQUAL(ivalue, VI.GetMeasureSamples(pins));

        DumpDebug1ML("SetSamplesAverageCount");
        VI.SetSamplesAverageCount(pins[0],  ivalue[0]); // set chan 1 on seg 1
        VI.SetSamplesAverageCount(pins[80], ivalue[0]); // set chan 81 on seg 2
        VI.SetSamplesAverageCount(pins[86], ivalue[0]); // set chan 161 on seg 3
        VI.SetSamplesAverageCount(pins[89], ivalue[0]); // set chan 241 on seg 4
        CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));

        DumpDebug1ML("SetMeasureDelay");
        VI.SetMeasureDelay(pins, static_cast<FloatM>(UTL_VOID));
        CHECK_CLOSE(MIN_MEASURE_SAMPLE_PERIOD_80_CHANNELS, VI.GetMeasureDelay(pins), 1e-10);
        CHECK_CLOSE(DEF_MEASURE_MIN_DELAY, VI.GetMeasureDelay(pins, true), 1e-10);
        VI.SetMeasureDelay(pins, static_cast<FloatM>(UTL_VOID), static_cast<FloatM>(UTL_VOID));
        CHECK_CLOSE(MIN_MEASURE_SAMPLE_PERIOD_80_CHANNELS, VI.GetMeasureDelay(pins), 1e-10);
        CHECK_CLOSE(DEF_MEASURE_MIN_DELAY, VI.GetMeasureDelay(pins, true), 1e-10);

        FloatM1D fvalue(pins.GetNumPins(), 10e-6);
        fvalue[SITE_1] = 20e-6;
        VI.SetMeasureDelay(pins[0],  fvalue[0]); // set chan 1 on seg 1
        VI.SetMeasureDelay(pins[80], fvalue[0]); // set chan 81 on seg 2
        VI.SetMeasureDelay(pins[86], fvalue[0]); // set chan 161 on seg 3
        VI.SetMeasureDelay(pins[89], fvalue[0]); // set chan 241 on seg 4
        CHECK_CLOSE(fvalue, VI.GetMeasureDelay(pins), 1e-10);
        VI.SetMeasureDelay(pins, DEF_MEASURE_SAMPLE_PERIOD, MAX_MEASURE_MIN_DELAY); // set per segment
        CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);

        // measure current range
        VI.SetMeasureIRange(pins, 2e-6);
        CHECK_EQUAL(MI_RANGE_4uA, VI.GetMeasureIRange(pins));

        // Set to high accuracy mode before using 6.25V range
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
        CHECK_EQUAL((cpm == COMPLIANCE_MODE_12p5V ? VI_ACCURACY_HIGH : VI_ACCURACY_LOW), VI.GetAccuracy(pins));

        // measure voltage range
        VI.SetMeasureVRange(pins, 6.0);
        CHECK_EQUAL((cpm == COMPLIANCE_MODE_12p5V ? MV_RANGE_6p25V : MAX_MV_RANGE_25V), VI.GetMeasureVRange(pins));

        // Test SetInvalidMeasureValue here to validate effects on results from ReadXxx
        DumpDebug1ML("SetInvalidMeasureValue");
        FloatM1D finvalid(pins.GetNumPins(), UTL_FAIL_VALUE);
        finvalid[SITE_1][0]= -9999.9;
        VI.SetInvalidMeasureValue(pins, finvalid);
        DumpDebug1ML("GetInvalidMeasureValue");
        CHECK_CLOSE(finvalid, VI.GetInvalidMeasureValue(pins), 1e-10);

        // Testing Measure action following valid VI Measure models
        UnsignedM isamples(200); // hw sampling, sw avg
        isamples[SITE_1] = 10; // hw avg
        DumpDebug1ML("MeasureVAverage");
        VI.SetMeasureSamples(pins, isamples);
        FloatM1D fresult1D(pins.GetNumPins(), -1.0);
        VI.MeasureVAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(0.0, fresult1D);
        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
        CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));

        DumpDebug1ML("MeasureVSamples");
        // retrieve 12 samples, with numsamples (SITE1 10, SITE2 200) from previous test
        FloatM2D fresult2D(pins.GetNumPins(), 12, -1.0);
        // invalid (-9999.9) is set for SITE_1 and pin index 0 only
        // sample (10) is set for SITE_1 and all pins
        // result pin size is set to 12
        // Expect Result:
        // pinIdx=0, sampleIdx=0, S1Val = 0, S2Val = 0
        // pinIdx=0, sampleIdx=1, S1Val = 0, S2Val = 0
        // ...
        // pinIdx=0, sampleIdx=9, S1Val = 0, S2Val = 0
        // pinIdx=0, sampleIdx=10, S1Val = -9999.9, S2Val = 0
        // pinIdx=0, sampleIdx=11, S1Val = -9999.9, S2Val = 0
        //
        // pinIdx=1, sampleIdx=0, S1Val = 0, S2Val = 0
        // pinIdx=1, sampleIdx=1, S1Val = 0, S2Val = 0
        // ...
        // pinIdx=1, sampleIdx=9, S1Val = 0, S2Val = 0
        // pinIdx=1, sampleIdx=10, S1Val = 3.40282e+38, S2Val = 0
        // pinIdx=1, sampleIdx=11, S1Val = 3.40282e+38, S2Val = 0
        //
        // pinIdx=2, sampleIdx=0, S1Val = 0, S2Val = 0
        // ...
        VI.MeasureVSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
        FloatM2D fresult2Dexp(pins.GetNumPins(), 12, 0.0);
        FloatM fresultPadded(0.0);
        fresultPadded[SITE_1] = UTL_FAIL_VALUE; // SITE1 padded, SITE2 non-padded
        for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
            fresult2Dexp.SetValue(pdx, 10, fresultPadded);
            fresult2Dexp.SetValue(pdx, 11, fresultPadded);
        }
        fresultPadded[SITE_1] = finvalid[SITE_1][0]; // SITE1 padded, SITE2 non-padded
        fresult2Dexp.SetValue(0, 10, fresultPadded);
        fresult2Dexp.SetValue(0, 11, fresultPadded);
        //DumpCapture(fresult2D, fresult2Dexp);
        CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
        CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));

        DumpDebug1ML("StartMeasure average atomic no trigger");
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        DumpDebug1ML("ReadMeasureCount");
        UnsignedM1D iresult1D(pins.GetNumPins(), 0);
        VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(1, iresult1D);
        DumpDebug1ML("ReadMeasureAverage");
        VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(0.0, fresult1D);
        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
        CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
        CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);

        DumpDebug1ML("StartMeasure samples atomic no trigger");
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        DumpDebug1ML("ReadMeasureCount");
        VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(isamples, iresult1D);
        DumpDebug1ML("ReadMeasureSamples");
        VI.ReadMeasureSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
        CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
        DumpDebug1ML("ReadMeasureAverage");
        VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
        CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
        CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);

        UnitTestSetupObjects setupObjects("SyncTable1");
        CHECK(setupObjects.Valid());
        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync1");
        SYS.ConnectSyncRef(pinsTrig, "Sync1");
        DumpDebug1ML("StartMeasure average trigger start");
        VI.SetMeasureSamples(pins, MIN_MEASURE_SAMPLES); // set per segment
        CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
        FloatM fdelay(20e-6);
        fdelay[SITE_1] = 10e-6;
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, MV_RANGE_12p5V, isamples, fdelay);
        SYS.GenerateTrigger(pinsTrig);
        DumpDebug1ML("ReadMeasureCount");
        VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(1, iresult1D);
        DumpDebug1ML("ReadMeasureAverage");
        VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(0.0, fresult1D);
        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
        CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
        CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pins), 1e-10);

        DumpDebug1ML("StartMeasure samples trigger start");
        VI.SetMeasureSamples(pins, MIN_MEASURE_SAMPLES); // set per segment
        CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
        VI.SetMeasureDelay(pins, DEF_MEASURE_SAMPLE_PERIOD, MAX_MEASURE_MIN_DELAY);
        CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
        CHECK_CLOSE(MAX_MEASURE_MIN_DELAY, VI.GetMeasureDelay(pins, true), 1e-10);
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, MV_RANGE_12p5V, isamples, fdelay);
        SYS.GenerateTrigger(pinsTrig);
        DumpDebug1ML("ReadMeasureCount");
        VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(isamples, iresult1D);
        DumpDebug1ML("ReadMeasureSamples");
        VI.ReadMeasureSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
        CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
        DumpDebug1ML("ReadMeasureAverage");
        VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
        CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
        CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pins), 1e-10);

        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync1");
        DumpDebug1ML("StartMeasure average trigger step");
        VI.SetMeasureSamples(pins, MIN_MEASURE_SAMPLES); // set per segment
        CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
        VI.SetSamplesAverageCount(pins, MIN_MEASURE_SAMPLES_AVGCOUNT); // set per segment
        CHECK_EQUAL(MIN_MEASURE_SAMPLES_AVGCOUNT, VI.GetSamplesAverageCount(pins));
        VI.SetMeasureDelay(pins, DEF_MEASURE_SAMPLE_PERIOD, MAX_MEASURE_MIN_DELAY);
        CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, MV_RANGE_12p5V, isamples, fdelay, ivalue[0]);
        for (int idx(0); idx < isamples[SITE_2]; ++idx)
            SYS.GenerateTrigger(pinsTrig);
        DumpDebug1ML("ReadMeasureCount");
        VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(1, iresult1D);
        DumpDebug1ML("ReadMeasureAverage");
        VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(0.0, fresult1D);
        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
        CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
        CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pins), 1e-10);

        DumpDebug1ML("StartMeasure samples trigger step");
        VI.SetMeasureSamples(pins, MIN_MEASURE_SAMPLES); // set per segment
        CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
        VI.SetSamplesAverageCount(pins, MIN_MEASURE_SAMPLES_AVGCOUNT); // set per segment
        CHECK_EQUAL(MIN_MEASURE_SAMPLES_AVGCOUNT, VI.GetSamplesAverageCount(pins));
        VI.SetMeasureDelay(pins, DEF_MEASURE_SAMPLE_PERIOD, MAX_MEASURE_MIN_DELAY);
        CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, MV_RANGE_12p5V, isamples, fdelay, ivalue[0]);
        for (int idx(0); idx < isamples[SITE_2]; ++idx)
            SYS.GenerateTrigger(pinsTrig);
        DumpDebug1ML("ReadMeasureCount");
        VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(isamples, iresult1D);
        DumpDebug1ML("ReadMeasureSamples");
        VI.ReadMeasureSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
        CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
        DumpDebug1ML("ReadMeasureAverage");
        VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
        CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
        CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pins), 1e-10);

        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
        SYS.DisconnectSyncRef(pinsTrig);
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));

        DumpDebug1ML("InitializeMeasure");
        VI.InitializeMeasure(pins);
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
        CHECK_EQUAL((cpm == COMPLIANCE_MODE_12p5V ? MAX_MV_RANGE_12p5V : MAX_MV_RANGE_25V), VI.GetMeasureVRange(pins));
        CHECK_EQUAL(DEF_MI_RANGE, VI.GetMeasureIRange(pins));
        CHECK_EQUAL(DEF_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(DEF_MEASURE_SAMPLES_AVGCOUNT, VI.GetSamplesAverageCount(pins));
        CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
        CHECK_CLOSE(DEF_MEASURE_MIN_DELAY, VI.GetMeasureDelay(pins, true), 1e-10);
        CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
        CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
        CHECK_EQUAL(DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins));
    }
}

// Test the Measure Rountines: voltage meter with CPU trigger
void DoVoltMeter(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    enum { cpmSize = 2, pgSize = 2, forceSize = 4, measMethodSize = 2 };

    const char * forcePinNames[pgSize] = {"pgOdd",  "pgEven"};
    const char * measPinNames [pgSize] = {"pgEven", "pgOdd" };

    // force/range for 12.5V and 25V compliance modes
    const double vForces [cpmSize][forceSize] = { { 2.0, -12.5, 0.0,  12.5 }, { -2.0, 25.0, 12.5, 0.0  } };
    const double vExpects[cpmSize][forceSize] = { { 2.0, -12.5, 0.0,  12.5 }, { -2.0, 25.0, 12.5, 0.0  } };
    const double mvRanges[cpmSize][forceSize] = { { 6.25, 12.5, 12.5, 12.5 }, { -2.0, 25.0, 25.0, 25.0 } };

    const double resolutions [forceSize] = { 50e-3,   50e-3,   50e-3};
    // set compliance modes
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const double fvRanges     [cpmSize] = {  12.5,  25.0 };
    const double vClampsMax   [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin   [cpmSize] = { -12.5, -2.0  };
    int const measSample(512);
    MEASURE_METHOD const measMethods[measMethodSize] = { MEASURE_PARALLEL, MEASURE_SERIAL };

    VI.SetTimeout(1.0); // 1 sec

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const ComplianceModeS cpm(cpms[cpmIdx]);
        const double fvRange(fvRanges[cpmIdx]);
        const double vClampMax(vClampsMax[cpmIdx]);
        const double vClampMin(vClampsMin[cpmIdx]);

        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);
        CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

        VI.Disconnect(pins);

        // Initialize Measure/Clamp/Force
        VI.InitializeMeasure(pins);
        VI.Force(pins, VI_FORCE_V, 0.0, fvRange, MAX_ICLAMP);
        VI.Force(pins, VI_FORCE_I, 0.0, MAX_FI_RANGE, vClampMax, vClampMin);

        // Initialize imeasure range to max range
        VI.SetMeasureIRange(pins, MAX_MI_RANGE);

        for (int pgIdx = 0; pgIdx < pgSize; ++pgIdx) {
            PinML const forcePins(forcePinNames[pgIdx]);
            PinML const measPins(measPinNames[pgIdx]);
            PinML const bothPins(forcePins + measPins);

            for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
                VI.SetMeasureMethod(measMethods[methodIdx]);
                CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

                for (int forceIdx(0); forceIdx < forceSize; ++forceIdx) {
                    const double vForce(vForces[cpmIdx][forceIdx]);
                    const double vExpect(vExpects[cpmIdx][forceIdx]);
                    const double mvRange(mvRanges[cpmIdx][forceIdx]);
                    const double resolution(resolutions[forceIdx]);

                    FloatM1D vExpectM1D(measPins.GetNumPins());
                    vExpectM1D = isSim() ? 0.0 : vExpect;
                    FloatM1D resolutionM1D(measPins.GetNumPins());
                    resolutionM1D = resolution;

                    VI.Gate(bothPins, VI_GATE_OFF_LOZ);
                    VI.Connect(forcePins, VI_TO_DUT, VI_MODE_LOCAL);
                    VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM);
                    VI.Gate(bothPins, VI_GATE_ON);

                    VI.Force(forcePins, VI_FORCE_V, vForce, fvRange, MAX_ICLAMP);
                    CHECK_EQUAL(vForce, VI.GetForceV(forcePins));
                    CHECK_EQUAL(fvRange, VI.GetForceVRange(forcePins));
                    CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(forcePins));
                    CHECK_EQUAL(MIN_ICLAMP, VI.GetClampImin(forcePins));

                    int const forceNumPins(forcePins.GetNumPins());
                    FloatM1D fvReadM1D(forceNumPins);
                    FloatM1D ifClampReadM1D(forceNumPins);
                    readPmuVForce(forcePins, fvReadM1D, ifClampReadM1D);
                    CHECK_CLOSE(vForce, fvReadM1D, PE_FV_REF_VAL_LSB);
                    CHECK_CLOSE(MAX_ICLAMP, ifClampReadM1D, PE_ICLAMP_REF_VAL_LSB);

                    int const measNumPins(measPins.GetNumPins());
                    FloatM1D mvReadM1D(measNumPins);
                    FloatM1D imClampReadM1D(measNumPins);
                    readPmuVForce(measPins, mvReadM1D, imClampReadM1D);
                    CHECK_CLOSE(0.0, mvReadM1D, PE_FV_REF_VAL_LSB);
                    CHECK_CLOSE(MAX_ICLAMP, imClampReadM1D, PE_ICLAMP_REF_VAL_LSB);

                    // start measure
                    VI.StartMeasure(
                        measPins,
                        VI_MEASURE_V,
                        VI_MEASURE_AVERAGE,
                        mvRange,
                        measSample,
                        5e-6);
                    CHECK_EQUAL(false, VI.Wait(measPins));
                    CHECK_EQUAL(mvRange, VI.GetMeasureVRange(measPins));
                    CHECK_EQUAL(measSample, VI.GetMeasureSamples(measPins));

                    FloatM1D mvRangeReadM1D(measNumPins);
                    readPmuVrange(measPins, cpm, mvRangeReadM1D);
                    CHECK_CLOSE(mvRange, mvRangeReadM1D, 1e-10);

                    FloatM1D utlVoidM1D(measPins.GetNumPins());
                    utlVoidM1D = UTL_VOID;
                    FloatM1D Results;
                    UnsignedM1D UnsignedResults;

                    Breakpoint("Before_ReadMeasure");

                    // read measure
                    VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                    CHECK_EQUAL(1, UnsignedResults );
                    VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                    CHECK_CLOSE(vExpectM1D, Results, resolution);

                    VI.Force(forcePins, VI_FORCE_V, 0.0, fvRange, MAX_ICLAMP);
                    VI.Disconnect(bothPins);
                    VI.Gate(bothPins, VI_GATE_OFF_LOZ);
                }
            }
        }
    }
}

// Test the current clamps:
void DoCurrentClamps(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    enum { cpmSize = 2, vforceSize = 2, iclampSize = 2 };

    double vForces[vforceSize]              =  {  1.5,    -1.5    };
    double fvRanges[vforceSize]             =  {  2.4,     2.4    };
    double miRanges[vforceSize]             =  {  300e-6, -300e-6 };
    double iClamps[iclampSize][vforceSize]  = {{  75e-6,   75e-6  },  // no clamping
                                               {  25e-6,   25e-6  }}; // clamping at 25uA or -25uA
    double iExpects[iclampSize][vforceSize] = {{  50e-6,  -50e-6  },  // load = 30 KOhms (1.5V/50uA)
                                               {  25e-6,  -25e-6  }}; // measure the clamp value (25uA or -25uA)
    double miRangeExpects[vforceSize]       =  {  400e-6,  400e-6 };

    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const double fvDefRanges  [cpmSize] = {  12.5,  25.0 };
    const double vClampsMax   [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin   [cpmSize] = { -12.5, -2.0  };
    const double resistor(30000); // 30 KOhms

    int const measSample(128);
    const MEASURE_METHOD measMethod(MEASURE_PARALLEL);
    double const percent(0.30); // 30 % of expected value

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const ComplianceModeS cpm(cpms[cpmIdx]);
        const double fvDefRange(fvDefRanges[cpmIdx]);
        const double vClampMax(vClampsMax[cpmIdx]);
        const double vClampMin(vClampsMin[cpmIdx]);

        VI.SetTimeout(1.0); // 1 sec
        CHECK_EQUAL(1.0, VI.GetTimeout());

        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethod, VI.GetMeasureMethod());

        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);
        CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

        // Initialize Clamp/Force
        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP, -MAX_ICLAMP);
        VI.Force(pins, VI_FORCE_I, 0.0, MAX_FI_RANGE, vClampMax, vClampMin);

        VI.Disconnect(pins);

        const int numPins(pins.GetNumPins());
        FloatM1D iUtlVoidM1D(numPins);
        iUtlVoidM1D = UTL_VOID;

        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);

        for (int iclampIdx = 0; iclampIdx < iclampSize; ++iclampIdx) {
            for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
                const double vForce(vForces[forceIdx]);
                const double fvRange(fvRanges[forceIdx]);
                const double miRange(miRanges[forceIdx]);
                const double miRangeExpect(miRangeExpects[forceIdx]);
                const double iClamp(iClamps[iclampIdx][forceIdx]);

                VI.InitializeMeasure(pins);
                // Clamp/Force setup
                VI.Force(pins, VI_FORCE_V, vForce, fvRange, iClamp, -iClamp);
                FloatM1D vExpect(numPins);
                vExpect = isSim() ? 0.0 : vForce;
                FloatM1D iExpect(numPins);
                iExpect = isSim() ? 0.0 : iExpects[iclampIdx][forceIdx];

                // start measure voltage
                VI.StartMeasure(
                    pins,
                    VI_MEASURE_I,
                    VI_MEASURE_AVERAGE,
                    miRange,
                    measSample,
                    10e-6);
                CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
                CHECK_EQUAL(false, VI.Wait(pins));

                int const numVForcePins(numPins);
                FloatM1D vForceM1D(numVForcePins);
                FloatM1D miRangeM1D(numVForcePins);
                FloatM1D iClampM1D(numVForcePins);
                BoolM1D iSinkEnableM1D(numVForcePins);
                BoolM1D iSrcEnableM1D(numVForcePins);

                readPmuVForce(pins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
                CHECK_CLOSE(vForce, vForceM1D, PE_FV_REF_VAL_LSB);
                CHECK_CLOSE(iClamp, iClampM1D, PE_ICLAMP_REF_VAL_LSB);
                if (!isSim()) {
                    if (vForce < 0.0) {
                        CHECK_EQUAL(false, iSrcEnableM1D);
                        CHECK_EQUAL(true, iSinkEnableM1D);
                    } else {
                        CHECK_EQUAL(true, iSrcEnableM1D);
                        CHECK_EQUAL(false, iSinkEnableM1D);
                    }
                }
                readPmuIrange(pins, miRangeM1D);
                CHECK_CLOSE(miRangeExpect, miRangeM1D, 1e-10);

                // 30% of the force current
                FloatM1D iResolution(numPins);
                iResolution = fabs(vForce/resistor) * percent;

                FloatM1D iResults;
                UnsignedM1D iResultsUnsigned;

                // read measure current
                VI.ReadMeasureCount(pins, iResultsUnsigned, iUtlVoidM1D);
                CHECK_EQUAL(1, iResultsUnsigned);
                VI.ReadMeasureAverage(pins, iResults, iUtlVoidM1D);
                CHECK_CLOSE(iExpect, iResults, iResolution);

                VI.Force(pins, VI_FORCE_V, 0.0, fvRange, MAX_ICLAMP);
            }
        }
        VI.Disconnect(pins);
        VI.Gate(pins, VI_GATE_OFF_LOZ);
    }
}

// Test the Measure Rountines: force current and measure voltage (FIMV) to test voltage clamps
void DoVoltageClamps(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    enum { cpmSize = 2, vforceSize = 2, iclampSize = 2 };

    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const double iForces               [vforceSize] =  {  50e-6, -50e-6 };
    // TODO: put back this line and remove the next line when FW supports power consumption
    //const double fiRanges              [vforceSize] =  {  3e-3,   3e-3  };
    const double fiRanges              [vforceSize] =  {  2e-3,   2e-3  };
    const double maxVClamps[iclampSize][vforceSize] = {{  1.9,    1.9   },  // no clamping
                                                       {  1.0,    1.0   }}; // clamping at 1V
    const double minVClamps[iclampSize][vforceSize] = {{ -1.9,   -1.9   },  // no clamping
                                                       { -1.0,   -1.0   }}; // clamping at -1V
    const double mvRanges              [vforceSize] =  {  2.0,    2.0   };
    // iforce >= 0, expect = maxVClamp
    // iforce < 0,  expect = minVClamp
    const double vExpects[iclampSize][vforceSize]   = {{  1.5,   -1.5   },  // no clamping, measure 1.5V (50uA*30KOhms) or -1.5V
                                                       {  1.0,   -1.0   }}; // clamping at 1V or -1V
    double const resolutionVal(2 * 100e-3); // 2 times the spec
    const double fvDefRanges[cpmSize] = {  12.5,  25.0 };
    const double mvDefRanges[cpmSize] = {  6.25,  25.0 };
    const double vClampsMax [cpmSize] = {  12.5,  25.0 };
    const double vClampsMin [cpmSize] = { -12.5, -2.0  };
    const double resistor(30000.0); // 30 KOhms

    const int measSample(51);
    const MEASURE_METHOD measMethod(MEASURE_SERIAL);

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        const int numPins(pins.GetNumPins());

        const ComplianceModeS cpm(cpms[cpmIdx]);
        const double fvDefRange(fvDefRanges[cpmIdx]);
        const double mvDefRange(mvDefRanges[cpmIdx]);
        const double vClampMax(vClampsMax[cpmIdx]);
        const double vClampMin(vClampsMin[cpmIdx]);

        VI.SetTimeout(1.0); // 1 sec

        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);
        CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

        // Initialize Clamp/Force
        VI.Force(pins, VI_FORCE_V, 0.0, fvDefRange, MAX_ICLAMP);
        VI.Force(pins, VI_FORCE_I, 0.0, MAX_FI_RANGE, vClampMax, vClampMin);

        VI.Disconnect(pins);

        FloatM1D utlVoidM1D(numPins);
        utlVoidM1D = UTL_VOID;

        VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);

        VI.InitializeMeasure(pins);

        for (int iclampIdx = 0; iclampIdx < iclampSize; ++iclampIdx) {
            for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
                double const iForce(iForces[forceIdx]);
                double const fiRange(fiRanges[forceIdx]);
                double const mvRange(mvRanges[forceIdx]);
                double const maxVClamp(maxVClamps[iclampIdx][forceIdx]);
                double const minVClamp(minVClamps[iclampIdx][forceIdx]);
                double const vExpect(vExpects[iclampIdx][forceIdx]);

                // Clamp/Force setup
                VI.Force(
                    pins,
                    VI_FORCE_I,
                    iForce,
                    fiRange,
                    maxVClamp,
                    minVClamp);
                if (!isSim())
                    delayMgr.Wait(0.1);

                FloatM1D iForceReadM1D(numPins);
                FloatM1D vClampLoReadM1D(numPins);
                FloatM1D vClampHiReadM1D(numPins);
                readPmuIForce(pins, iForceReadM1D, vClampLoReadM1D, vClampHiReadM1D);
                CHECK_CLOSE(iForce, iForceReadM1D, PE_FI_REF_VAL_LSB);

                CHECK_CLOSE(minVClamp, vClampLoReadM1D, PE_VCL_REF_VAL_LSB);
                CHECK_CLOSE(maxVClamp, vClampHiReadM1D, PE_VCH_REF_VAL_LSB);

                Breakpoint("After_ForceI");

                FloatM1D vExpectM1D(numPins);
                vExpectM1D = isSim() ? 0.0 : vExpect;
                FloatM1D resolutionM1D(numPins);
                resolutionM1D = resolutionVal;

                VI.SetMeasureMethod(measMethod);
                CHECK_EQUAL(measMethod, VI.GetMeasureMethod());

                // start measure
                //Breakpoint("Before_StartMeasure");

                VI.StartMeasure(
                    pins,
                    VI_MEASURE_V,
                    VI_MEASURE_AVERAGE,
                    mvRange,
                    measSample,
                    10e-6);
                CHECK_EQUAL(false, VI.Wait(pins));
                CHECK_EQUAL(mvDefRange, VI.GetMeasureVRange(pins));

                FloatM1D Results;
                FloatM ResultsM;
                UnsignedM1D UnsignedResults;

                // read measure
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, UnsignedResults );
                VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
                CHECK_CLOSE(vExpectM1D, Results, resolutionM1D);
            }
        }
        VI.ForceI(pins, 0.0);
        VI.Disconnect(pins);
        VI.Gate(pins, VI_GATE_OFF_LOZ);
    }
}

// Test the mi range that will be changed to follow the fi range (4mA) in the FI mode.
// In FV mode, mi range can be programmed to other range; for example 400uA, 40uA, or 4uA.
void DoMeasureIRange(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    const double vClampsHi[] = { 12.5,  25.0};
    const double vClampsLo[] = {-12.5, -2.0};
    const double vClampHi(vClampsHi[cpmIdx]);
    const double vClampLo(vClampsLo[cpmIdx]);
    // TODO: put back this line and remove the next line when FW supports power consumption
    //const double iForce(3e-3);
    const double iForce(2e-3);
    const double measDelay(10e-6);
    const double percent(0.10);
    const int sample(16);

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const int numPins(pins.GetNumPins());
        FloatM1D miRangeM1D(numPins, 0.0);
        FloatM1D iMeasM1D(numPins, 0.0);
        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID;

        VI.InitializeMeasure(pins);
        VI.Disconnect(pins);

        VI.SetMeasureSamples(pins, sample);
        VI.SetMeasureDelay(pins, measDelay);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        // Test FVMI with mi range set to 400uA
        double vForce(1.0);
        double miRange(400e-6);
        FloatM1D iExpectFvmiM1D(numPins, 0.0);
        VI.ForceV(pins, vForce);
        VI.SetMeasureIRange(pins, miRange);
        CHECK_EQUAL(miRange, VI.GetMeasureIRange(pins));
        readPmuIrange(pins, miRangeM1D);
        CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        CHECK_EQUAL(miRange, VI.GetMeasureIRange(pins));
        readPmuIrange(pins, miRangeM1D);
        CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        VI.ReadMeasureAverage(pins, iMeasM1D, utlVoidM1D);
        CHECK_CLOSE(iExpectFvmiM1D, iMeasM1D, percent);

        // Test FIMI and mi range will be changed to default max FI by driver
        miRange = DEF_MI_RANGE;
        FloatM1D iExpectFimiM1D(numPins, 0.0);
        VI.ForceI(pins, iForce);
        VI.SetClampsV(pins, vClampHi, vClampLo);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        CHECK_EQUAL(miRange, VI.GetMeasureIRange(pins));
        readPmuIrange(pins, miRangeM1D);
        CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        VI.ReadMeasureAverage(pins, iMeasM1D, utlVoidM1D);
        CHECK_CLOSE(iExpectFimiM1D, iMeasM1D, percent);

        // Test FVMI without changing mi range and mi range should still be 4mA
        vForce = 1.1;
        miRange = DEF_MI_RANGE; // 4mA
        VI.ForceV(pins, vForce);
        CHECK_EQUAL(miRange, VI.GetMeasureIRange(pins));
        readPmuIrange(pins, miRangeM1D);
        CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
        CHECK_EQUAL(miRange, VI.GetMeasureIRange(pins));
        readPmuIrange(pins, miRangeM1D);
        CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        VI.ReadMeasureAverage(pins, iMeasM1D, utlVoidM1D);
        CHECK_CLOSE(iExpectFvmiM1D, iMeasM1D, percent);

        // Test FVMI without re-forcing voltage but changing mi range to 400uA
        miRange = 400e-6; // changing mi range to 400uA
        VI.StartMeasure(
            pins,
            VI_MEASURE_I,
            VI_MEASURE_AVERAGE,
            miRange, // program mi range to 400uA
            sample,
            measDelay);
        CHECK_EQUAL(miRange, VI.GetMeasureIRange(pins));
        readPmuIrange(pins, miRangeM1D);
        CHECK_CLOSE(miRange, miRangeM1D, 1e-10);
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        VI.ReadMeasureAverage(pins, iMeasM1D, utlVoidM1D);
        CHECK_CLOSE(iExpectFvmiM1D, iMeasM1D, percent);
    }
}

// Test the Measure Rountines:
// - force voltage and measure voltage on one pin group with CPU trigger
// - force current and measure current on other pin group with CPU Trigger
void DoFVMV_FIMI(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    enum { cpmSize = 2, pgSize = 1/*2*/, vforceSize = 5, measSampleSize = 2, measMethodSize = 2, modeSize = 2 };

    // this is taking too long (about 70 sec) to test both combinations
    const char * fvmvPinNames[pgSize] = {"pgOdd"/*,  "pgEven"*/};
    const char * fimiPinNames[pgSize] = {"pgEven"/*, "pgOdd"*/ };

    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const double vForces       [cpmSize][vforceSize] = {{ 10.0,   1.0,   -1.0,   5.0,    0.0    },  // 12.5V cpm
                                                        { 12.0,  -1.5,    1.5,  -0.5,    0.0    }}; // 25V cpm
    const double fvRanges      [cpmSize][vforceSize] = {{ 10.5,   2.4,    11.4,  5.4,    3.4    },  // 12.5V cpm
                                                        { 24.1,  -1.6,    12.6, -0.6,    10.0   }}; // 25V cpm
    const double mvRanges      [cpmSize][vforceSize] = {{ 10.2,   3.0,    11.5,  5.9,    7.5    },  // 12.5V cpm
                                                        { 24.5,  -1.7,    12.7, -0.7,    20.0   }}; // 25V cpm
    const double mvRangesChange[cpmSize][vforceSize] = {{ 10.8,   3.5,    11.8,  6.2,    6.5    },  // 12.5 cpm
                                                        { 24.9,  -1.9,    13.0, -1.0,    24.0   }}; // 25V cpm
    const double mvExpectRanges[cpmSize][vforceSize] = {{ 12.5,   6.25,   12.5,  6.25,   12.5   },  // 12.5 cpm
                                                        { 25.0,  -2.0,    25.0, -2.0,    25.0   }}; // 25V cpm
    // TODO: put back this line and remove the next line when FW supports power consumption
    //const double iForces                [vforceSize] =  {-3e-3,  -300e-6,-20e-6, 1e-6,   3e-3   };
    const double iForces                [vforceSize] =  {-1.9e-3,-300e-6,-20e-6, 1e-6,   1.9e-3 };
    const double fiRanges               [vforceSize] =  { 3.2e-3, 320e-6, 25e-6, 1.5e-6, 3.1e-3 };
    const double miRanges               [vforceSize] =  { 3.5e-3, 350e-6, 30e-6, 3.6e-6, 3.4e-3 };
    const double miRangesChange         [vforceSize] =  { 3.9e-3, 390e-6, 35e-6, 3.7e-6, 3.8e-3 };
    const double miExpectRanges         [vforceSize] =  { 4e-3,   4e-3,   4e-3,  4e-3,   4e-3   };
    const double resistor(3000.0); // 3 KOhms

    const double vClampsMax[cpmSize] = {  12.5,  25.0 };
    const double vClampsMin[cpmSize] = { -12.5, -2.0  };

    int measSamples[measSampleSize] = { 128, 512 };
    int measSamplesChange[measSampleSize] = { 256, 1024 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    VI_MEASURE_MODE measModes[modeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    double const percent(hwReadPct); // 15 % of expected value

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        const ComplianceModeS cpm(cpms[cpmIdx]);

        const double vClampMax(vClampsMax[cpmIdx]);
        const double vClampMin(vClampsMin[cpmIdx]);

        // Set to high accuracy mode before using 6.25V range
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);

        VI.SetTimeout(1.0); // 1 sec
        CHECK_EQUAL(1.0, VI.GetTimeout());

        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);
        CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

        VI.Disconnect(pins);

        for (int pgIdx = 0; pgIdx < pgSize; ++pgIdx) {
            PinML const fvmvPins(fvmvPinNames[pgIdx]);
            PinML const fimiPins(fimiPinNames[pgIdx]);
            PinML const bothPins(fvmvPins + fimiPins);

            FloatM1D vUtlVoidM1D(fvmvPins.GetNumPins());
            vUtlVoidM1D = UTL_VOID;
            FloatM2D vUtlVoidM2D(fvmvPins.GetNumPins());
            vUtlVoidM2D = UTL_VOID;
            FloatM1D iUtlVoidM1D(fimiPins.GetNumPins());
            iUtlVoidM1D = UTL_VOID;
            FloatM2D iUtlVoidM2D(fimiPins.GetNumPins());
            iUtlVoidM2D = UTL_VOID;

            VI.Gate(bothPins, VI_GATE_OFF_LOZ);
            VI.Connect(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Gate(bothPins, VI_GATE_ON);

            for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
                MEASURE_METHOD const measMethod(measMethods[methodIdx]);
                VI.SetMeasureMethod(measMethod);
                CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

                for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
                    const double vForce(vForces[cpmIdx][forceIdx]);
                    const double fvRange(fvRanges[cpmIdx][forceIdx]);
                    const double mvRange(mvRanges[cpmIdx][forceIdx]);
                    const double mvRangeChange(mvRangesChange[cpmIdx][forceIdx]);
                    const double vExpect(isSim() ? 0.0 : vForce);
                    const double mvExpectRange(mvExpectRanges[cpmIdx][forceIdx]);
                    const double iForce(iForces[forceIdx]);
                    const double fiExpect(promoteIValue(iForce));
                    const double fiRange(fiRanges[forceIdx]);
                    const double miRange(miRanges[forceIdx]);
                    const double miRangeChange(miRangesChange[forceIdx]);
                    const double miExpect(isSim() ? 0.0 : iForce);
                    const double miExpectRange(miExpectRanges[forceIdx]);
                    const double iForcezero((vForce < 0.0 ? -1 : 1) * (fiRange*2.5/100.0)); // 2.5% of fiRange

                    // use for debugging
                    if (getDebugBits() & DBG_FVMV_FIMI) {
                        std::cout << "FVMV_FIMI"
                            << ": fvmvPins = "      << fvmvPins
                            << ", fimiPins = "      << fimiPins
                            << ", vForce = "        << vForce
                            << ", fvRange = "       << fvRange
                            << ", mvRange = "       << mvRange
                            << ", mvRangeChange = " << mvRangeChange
                            << ", iForce = "        << iForce
                            << ", fiRange = "       << fiRange
                            << ", miRange = "       << miRange
                            << ", miRangeChange = " << miRangeChange
                            << std::endl;
                    }
                    VI.InitializeMeasure(bothPins);
                    // Clamp/Force setup
                    VI.Force(fvmvPins, VI_FORCE_I, iForcezero, fiRange, vClampMax, vClampMin);
                    VI.Force(fimiPins, VI_FORCE_I, iForce, fiRange, vClampMax, vClampMin);
                    VI.Force(fvmvPins, VI_FORCE_V, vForce, fvRange, MAX_ICLAMP);
                    if (!isSim())
                        delayMgr.Wait(0.1);

                    for (int modeIdx(0); modeIdx < modeSize; ++modeIdx) {
                        VI_MEASURE_MODE const measMode(measModes[modeIdx]);

                        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
                            int const measSample(measSamples[sampleIdx]);
                            int const measSampleChange(measSamplesChange[sampleIdx]);
                            int const countExpect(measMode == VI_MEASURE_AVERAGE ? 1 : measSample);

                            // start measure voltage
                            VI.StartMeasure(
                                fvmvPins,
                                VI_MEASURE_V,
                                measMode,
                                mvRange,
                                measSample,
                                10e-6);
                            CHECK_EQUAL(false, VI.Wait(fvmvPins));
                            CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(fvmvPins));
                            CHECK_EQUAL(measMode, VI.GetMeasureMode(fvmvPins));
                            CHECK_EQUAL(mvExpectRange, VI.GetMeasureVRange(fvmvPins));
                            CHECK_EQUAL(measSample, VI.GetMeasureSamples(fvmvPins));

                            // start measure voltage
                            VI.StartMeasure(
                                fimiPins,
                                VI_MEASURE_I,
                                measMode,
                                miRange,
                                measSample,
                                10e-6);
                            CHECK_EQUAL(false, VI.Wait(fimiPins));
                            CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(fimiPins));
                            CHECK_EQUAL(measMode, VI.GetMeasureMode(fimiPins));
                            CHECK_EQUAL(miExpectRange, VI.GetMeasureIRange(fimiPins));
                            CHECK_EQUAL(measSample, VI.GetMeasureSamples(fimiPins));

                            int const numVForcePins(fvmvPins.GetNumPins());
                            FloatM1D vForceM1D(numVForcePins);
                            FloatM1D iClampM1D(numVForcePins);
                            BoolM1D iSinkEnableM1D(numVForcePins);
                            BoolM1D iSrcEnableM1D(numVForcePins);
                            int const numIForcePins(fimiPins.GetNumPins());
                            FloatM1D iForceReadM1D(numIForcePins);
                            FloatM1D iRangeM1D(numIForcePins);
                            FloatM1D fiRangeM1D(numIForcePins);
                            FloatM1D miRangeM1D(numIForcePins);
                            FloatM1D vClampLoM1D(numIForcePins);
                            FloatM1D vClampHiM1D(numIForcePins);

                            Breakpoint("Before_ReadMeasure");

                            readPmuVForce(fvmvPins, vForceM1D, iClampM1D);
                            CHECK_CLOSE(vForce, vForceM1D, PE_FV_REF_VAL_LSB);
                            CHECK_CLOSE(MAX_ICLAMP, iClampM1D, PE_ICLAMP_REF_VAL_LSB);

                            readPmuVForce(fimiPins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
                            bool iClampExpect(true);
                            if (iForce < 0.0) {
                                CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
                            } else {
                                CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
                            }

                            readPmuIForce(fimiPins, iForceReadM1D, vClampLoM1D, vClampHiM1D);
                            CHECK_CLOSE(fiExpect, iForceReadM1D, PE_FI_REF_VAL_LSB);

                            CHECK_CLOSE(vClampMin, vClampLoM1D, PE_VCL_REF_VAL_LSB);
                            CHECK_CLOSE(vClampMax, vClampHiM1D, PE_VCH_REF_VAL_LSB);

                            readPmuIrange(fimiPins, miRangeM1D);
                            CHECK_CLOSE(miExpectRange, miRangeM1D, 1e-10);

                            FloatM1D vResolution(fvmvPins.GetNumPins());
                            // if the voltage force is less than 200 mV, set the resoluation to 200 mV
                            vResolution = fabs(vForce) < 0.200 ? 0.200 : fabs(vForce) * percent;
                            FloatM1D iResolution(fimiPins.GetNumPins());
                            iResolution = fabs(fiExpect) * percent;

                            FloatM1D vResultM1D;
                            FloatM2D vResultM2D;
                            FloatM2D vExpectM2D(fvmvPins.GetNumPins(), measSample, vExpect);
                            UnsignedM1D vResultsUnsigned;

                            FloatM1D iResultM1D;
                            FloatM2D iResultM2D;
                            FloatM2D miExpectM2D(fimiPins.GetNumPins(), measSample, miExpect);
                            UnsignedM1D iResultsUnsigned;

                            // read measure voltage
                            VI.ReadMeasureCount(fvmvPins, vResultsUnsigned, vUtlVoidM1D);
                            CHECK_EQUAL(countExpect, vResultsUnsigned);
                            if (measMode == VI_MEASURE_AVERAGE) {
                                VI.ReadMeasureAverage(fvmvPins, vResultM1D, vUtlVoidM1D);
                                CHECK_CLOSE(vExpect, vResultM1D, vResolution);
                            } else {
                                VI.ReadMeasureSamples(fvmvPins, vResultM2D, vUtlVoidM2D);
                                VERBOSE_CHECK(checkClose(fvmvPins, vExpectM2D, vResultM2D, percent));
                            }

                            // read measure current
                            VI.ReadMeasureCount(fimiPins, iResultsUnsigned, iUtlVoidM1D);
                            CHECK_EQUAL(countExpect, iResultsUnsigned);
                            if (measMode == VI_MEASURE_AVERAGE) {
                                VI.ReadMeasureAverage(fimiPins, iResultM1D, iUtlVoidM1D);
                                CHECK_CLOSE(miExpect, iResultM1D, iResolution);
                            } else {
                                VI.ReadMeasureSamples(fimiPins, iResultM2D, iUtlVoidM2D);
                                VERBOSE_CHECK(checkClose(fimiPins, miExpectM2D, iResultM2D, percent));
                            }

                            // start auto measure
                            VI.StartMeasure(fvmvPins, VI_MEASURE_V, measMode);
                            CHECK_EQUAL(false, VI.Wait(fvmvPins));
                            // read measure voltage
                            VI.ReadMeasureCount(fvmvPins, vResultsUnsigned, vUtlVoidM1D);
                            CHECK_EQUAL(countExpect, vResultsUnsigned);
                            if (measMode == VI_MEASURE_AVERAGE) {
                                VI.ReadMeasureAverage(fvmvPins, vResultM1D, vUtlVoidM1D);
                                CHECK_CLOSE(vExpect, vResultM1D, vResolution);
                            } else {
                                VI.ReadMeasureSamples(fvmvPins, vResultM2D, vUtlVoidM2D);
                                VERBOSE_CHECK(checkClose(fvmvPins, vExpectM2D, vResultM2D, percent));
                            }

                            // start auto measure
                            VI.StartMeasure(fimiPins, VI_MEASURE_I, measMode);
                            CHECK_EQUAL(false, VI.Wait(fimiPins));
                            // read measure current
                            VI.ReadMeasureCount(fimiPins, iResultsUnsigned, iUtlVoidM1D);
                            CHECK_EQUAL(countExpect, iResultsUnsigned);
                            if (measMode == VI_MEASURE_AVERAGE) {
                                VI.ReadMeasureAverage(fimiPins, iResultM1D, iUtlVoidM1D);
                                CHECK_CLOSE(miExpect, iResultM1D, iResolution);
                            } else {
                                VI.ReadMeasureSamples(fimiPins, iResultM2D, iUtlVoidM2D);
                                VERBOSE_CHECK(checkClose(fimiPins, miExpectM2D, iResultM2D, percent));
                            }

                            if (mvRangeChange > 0 && fabs(mvRangeChange) <= 6.25) {
                                // Set to high accuracy mode before using 6.25V range
                                VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
                                CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
                            }

                            // change voltage measure range
                            VI.SetMeasureVRange(fvmvPins, mvRangeChange);
                            CHECK_EQUAL(mvExpectRange, VI.GetMeasureVRange(fvmvPins));

                            VI.SetMeasureSamples(fvmvPins, measSampleChange);
                            CHECK_EQUAL(measSampleChange, VI.GetMeasureSamples(fvmvPins));

                            // start and read measure voltage
                            if (measMode == VI_MEASURE_AVERAGE) {
                                VI.MeasureVAverage(fvmvPins, vResultM1D, vUtlVoidM1D);
                                CHECK_CLOSE(vExpect, vResultM1D, vResolution);
                            } else {
                                VI.MeasureVSamples(fvmvPins, vResultM2D, vUtlVoidM2D);
                                VERBOSE_CHECK(checkClose(fvmvPins, vExpectM2D, vResultM2D, percent));
                            }

                            // change current measure range
                            VI.SetMeasureIRange(fimiPins, miRangeChange);
                            CHECK_EQUAL(miExpectRange, VI.GetMeasureIRange(fimiPins));

                            VI.SetMeasureSamples(fimiPins, measSampleChange);
                            CHECK_EQUAL(measSampleChange, VI.GetMeasureSamples(fimiPins));

                            // start and read measure voltage
                            if (measMode == VI_MEASURE_AVERAGE) {
                                VI.MeasureIAverage(fimiPins, iResultM1D, iUtlVoidM1D);
                                CHECK_CLOSE(miExpect, iResultM1D, iResolution);
                            } else {
                                VI.MeasureISamples(fimiPins, iResultM2D, iUtlVoidM2D);
                                VERBOSE_CHECK(checkClose(fimiPins, miExpectM2D, iResultM2D, percent));
                            }
                        }
                    }
                    VI.Force(fvmvPins, VI_FORCE_V, 0.0, fvRange, MAX_ICLAMP);
                    VI.Force(fimiPins, VI_FORCE_I, 0.0, fiRange, vClampMax, vClampMin);
                }
            }
            VI.Disconnect(bothPins);
            VI.Gate(bothPins, VI_GATE_OFF_LOZ);
        }
    }
}

// Test the Measure Rountines:
// - force voltage and measure current on one pin group with CPU Trigger
// - force current and measure voltage on other pin group with CPU trigger
void DoFVMI_FIMV(int cpmIdx)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    enum { cpmSize = 2, pgSize = 1/*2*/, vforceSize = 5, measSampleSize = 3, measMethodSize = 2, modeSize = 2 };

    // this is taking too long (about 70 sec) to test both combinations
    const char * fimvPinNames[pgSize] = {/*"pgOdd",*/  "pgEven"};
    const char * fvmiPinNames[pgSize] = {/*"pgEven",*/ "pgOdd" };

    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const double vForces                [vforceSize] =  {  9.0,  -0.9,    0.06, -0.03,   3.0    };
    const double fvRanges      [cpmSize][vforceSize] = {{ 10.5,   2.4,    11.4,  5.4,    3.4    },  // 12.5V cpm
                                                        { 24.1,  -1.6,    12.6, -0.6,    10.0   }}; // 25V cpm
    const double mvRanges      [cpmSize][vforceSize] = {{ 10.2,   3.0,    11.5,  5.9,    7.5    },  // 12.5V cpm
                                                        { 24.5,  -1.7,    12.7, -0.7,    20.0   }}; // 25V cpm
    const double mvRangesChange[cpmSize][vforceSize] = {{ 10.8,   3.5,    11.8,  6.2,    6.5    },  // 12.5 cpm
                                                        { 24.9,  -1.9,    13.0, -1.0,    24.0   }}; // 25V cpm
    const double mvExpectRanges[cpmSize][vforceSize] = {{ 12.5,   6.25,   12.5,  6.25,   12.5   },  // 12.5 cpm
                                                        { 25.0,  -2.0,    25.0, -2.0,    25.0   }}; // 25V cpm
    // TODO: put back this line and remove the next line when FW supports power consumption
    //const double iForces                [vforceSize] =  { 3e-3,  -300e-6, 20e-6,-10e-6,  1e-3   };
    const double iForces                [vforceSize] =  { 1.9e-3,-300e-6, 20e-6,-10e-6,  1e-3   };
    const double fiRanges               [vforceSize] =  { 3.2e-3, 320e-6, 25e-6, 15e-6,  3.1e-3 };
    const double miRanges               [vforceSize] =  { 3.5e-3, 350e-6, 30e-6, 3.6e-6, 3.4e-3 };
    const double miRangesChange         [vforceSize] =  { 3.9e-3, 390e-6, 35e-6, 3.7e-6, 3.8e-3 };
    const double miExpectRanges         [vforceSize] =  { 4e-3,   400e-6, 40e-6, 4e-6,   4e-3   };
    const double resistor(3000.0); // 3 KOhms

    const double vClampsMax[cpmSize] = {  12.5,  25.0 };
    const double vClampsMin[cpmSize] = { -12.5, -2.0  };

    int measSamples[measSampleSize] = { 1, 128, 512 };
    int measSamplesChange[measSampleSize] = { 2, 256, 1024 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    VI_MEASURE_MODE measModes[modeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    double const percent(hwReadPct); // 15 % of expected value

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);

        const ComplianceModeS cpm(cpms[cpmIdx]);

        const double vClampMax(vClampsMax[cpmIdx]);
        const double vClampMin(vClampsMin[cpmIdx]);

        VI.SetTimeout(1.0); // 1 sec
        CHECK_EQUAL(1.0, VI.GetTimeout());

        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);
        CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

        VI.Disconnect(pins);

        for (int pgIdx = 0; pgIdx < pgSize; ++pgIdx) {
            PinML const fimvPins(fimvPinNames[pgIdx]);
            PinML const fvmiPins(fvmiPinNames[pgIdx]);
            PinML const bothPins(fimvPins + fvmiPins);

            FloatM1D vUtlVoidM1D(fimvPins.GetNumPins());
            vUtlVoidM1D = UTL_VOID;
            FloatM2D vUtlVoidM2D(fimvPins.GetNumPins());
            vUtlVoidM2D = UTL_VOID;
            FloatM1D iUtlVoidM1D(fvmiPins.GetNumPins());
            iUtlVoidM1D = UTL_VOID;
            FloatM2D iUtlVoidM2D(fimvPins.GetNumPins());
            iUtlVoidM2D = UTL_VOID;

            VI.Gate(bothPins, VI_GATE_OFF_LOZ);
            VI.Connect(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Gate(bothPins, VI_GATE_ON);

            for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
                MEASURE_METHOD const measMethod(measMethods[methodIdx]);
                VI.SetMeasureMethod(measMethod);
                CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

                for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
                    const double vForce(vForces[forceIdx]);
                    const double fvRange(fvRanges[cpmIdx][forceIdx]);
                    const double mvRange(mvRanges[cpmIdx][forceIdx]);
                    const double mvRangeChange(mvRangesChange[cpmIdx][forceIdx]);
                    const double iForce(iForces[forceIdx]);
                    const double fiExpect(promoteIValue(iForce));
                    const double fiRange(fiRanges[forceIdx]);
                    const double miRange(miRanges[forceIdx]);
                    const double miRangeChange(miRangesChange[forceIdx]);
                    const double vExpect(isSim() ? 0.0 : iForce * resistor);
                    const double mvExpectRange(mvExpectRanges[cpmIdx][forceIdx]);
                    const double miExpect(isSim() ? 0.0 : vForce / resistor);
                    const double miExpectRange(miExpectRanges[forceIdx]);

                    // use for debugging
                    if (getDebugBits() & DBG_FVMI_FIMV) {
                        std::cout << "FVMI_FIMV"
                            << ": fimvPins = "      << fimvPins
                            << ", fvmiPins = "      << fvmiPins
                            << ", vForce = "        << vForce
                            << ", fvRange = "       << fvRange
                            << ", mvRange = "       << mvRange
                            << ", mvExpectRange = " << mvExpectRange
                            << ", iForce = "        << iForce
                            << ", fiRange = "       << fiRange
                            << ", miRange = "       << miRange
                            << ", miExpectRange = " << miExpectRange
                            << std::endl;
                    }
                    VI.InitializeMeasure(bothPins);
                    // Clamp/Force setup
                    VI.Force(fvmiPins, VI_FORCE_I, (vForce < 0.0 ? -1 : 1) * (fiRange*2.5/100.0), fiRange, vClampMax, vClampMin);
                    VI.Force(fimvPins, VI_FORCE_I, iForce, fiRange, vClampMax, vClampMin);
                    VI.Force(fvmiPins, VI_FORCE_V, vForce, fvRange, MAX_ICLAMP);
                    if (!isSim())
                        delayMgr.Wait(0.1);

                    for (int modeIdx(0); modeIdx < modeSize; ++modeIdx) {
                        VI_MEASURE_MODE const measMode(measModes[modeIdx]);

                        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
                            int const measSample(measSamples[sampleIdx]);
                            int const measSampleChange(measSamplesChange[sampleIdx]);
                            int const countExpect(measMode == VI_MEASURE_AVERAGE ? 1 : measSample);

                            // start measure voltage
                            VI.StartMeasure(
                                fimvPins,
                                VI_MEASURE_V,
                                measMode,
                                mvRange,
                                measSample,
                                10e-6);
                            CHECK_EQUAL(false, VI.Wait(fimvPins));
                            CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(fimvPins));
                            CHECK_EQUAL(measMode, VI.GetMeasureMode(fimvPins));
                            CHECK_EQUAL(mvExpectRange, VI.GetMeasureVRange(fimvPins));
                            CHECK_EQUAL(measSample, VI.GetMeasureSamples(fimvPins));

                            // start measure voltage
                            VI.StartMeasure(
                                fvmiPins,
                                VI_MEASURE_I,
                                measMode,
                                miRange,
                                measSample,
                                10e-6);
                            CHECK_EQUAL(false, VI.Wait(fvmiPins));
                            CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(fvmiPins));
                            CHECK_EQUAL(measMode, VI.GetMeasureMode(fvmiPins));
                            CHECK_EQUAL(miExpectRange, VI.GetMeasureIRange(fvmiPins));
                            CHECK_EQUAL(measSample, VI.GetMeasureSamples(fvmiPins));

                            int const numVForcePins(fvmiPins.GetNumPins());
                            FloatM1D vForceM1D(numVForcePins);
                            FloatM1D iClampM1D(numVForcePins);
                            BoolM1D iSinkEnableM1D(numVForcePins);
                            BoolM1D iSrcEnableM1D(numVForcePins);
                            int const numIForcePins(fimvPins.GetNumPins());
                            FloatM1D iForceReadM1D(numIForcePins);
                            FloatM1D iRangeM1D(numIForcePins);
                            FloatM1D fiRangeM1D(numIForcePins);
                            FloatM1D miRangeM1D(numIForcePins);
                            FloatM1D vClampLoM1D(numIForcePins);
                            FloatM1D vClampHiM1D(numIForcePins);

                            readPmuVForce(fvmiPins, vForceM1D, iClampM1D);
                            CHECK_CLOSE(vForce, vForceM1D, PE_FV_REF_VAL_LSB);
                            CHECK_CLOSE(MAX_ICLAMP, iClampM1D, PE_ICLAMP_REF_VAL_LSB);

                            readPmuIrange(fvmiPins, miRangeM1D);
                            CHECK_CLOSE(miExpectRange, miRangeM1D, 1e-10);

                            readPmuVForce(fimvPins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
                            bool iClampExpect(true);
                            if (iForce < 0.0) {
                                CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
                            } else {
                                CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
                            }

                            readPmuIForce(fimvPins, iForceReadM1D, vClampLoM1D, vClampHiM1D);
                            CHECK_CLOSE(fiExpect, iForceReadM1D, PE_FI_REF_VAL_LSB);

                            // ifrange is same as imrange for this setup
                            CHECK_CLOSE(vClampMin, vClampLoM1D, PE_VCL_REF_VAL_LSB);
                            CHECK_CLOSE(vClampMax, vClampHiM1D, PE_VCH_REF_VAL_LSB);

                            FloatM1D vResolution(fimvPins.GetNumPins());
                            // if the voltage force is less than 200 mV, set the resoluation to 200 mV
                            vResolution = fabs(vForce) < 0.200 ? 0.200 : fabs(vForce) * percent;
                            // 15% of the force current
                            FloatM1D iResolution(fvmiPins.GetNumPins());
                            iResolution = fabs(fiExpect) * percent;

                            FloatM1D vResultM1D;
                            FloatM2D vResultM2D;
                            FloatM2D vExpectM2D(fimvPins.GetNumPins(), measSample, vExpect);
                            UnsignedM1D vResultsUnsigned;

                            FloatM1D iResultM1D;
                            FloatM2D iResultM2D;
                            FloatM2D miExpectM2D(fvmiPins.GetNumPins(), measSample, miExpect);
                            UnsignedM1D iResultsUnsigned;

                            // read measure voltage
                            VI.ReadMeasureCount(fimvPins, vResultsUnsigned, vUtlVoidM1D);
                            CHECK_EQUAL(countExpect, vResultsUnsigned);
                            if (measMode == VI_MEASURE_AVERAGE) {
                                VI.ReadMeasureAverage(fimvPins, vResultM1D, vUtlVoidM1D);
                                CHECK_CLOSE(vExpect, vResultM1D, vResolution);
                            } else {
                                VI.ReadMeasureSamples(fimvPins, vResultM2D, vUtlVoidM2D);
                                VERBOSE_CHECK(checkClose(fimvPins, vExpectM2D, vResultM2D, percent));
                            }

                            // read measure current
                            VI.ReadMeasureCount(fvmiPins, iResultsUnsigned, iUtlVoidM1D);
                            CHECK_EQUAL(countExpect, iResultsUnsigned);
                            if (measMode == VI_MEASURE_AVERAGE) {
                                VI.ReadMeasureAverage(fvmiPins, iResultM1D, iUtlVoidM1D);
                                CHECK_CLOSE(miExpect, iResultM1D, iResolution);
                            } else {
                                VI.ReadMeasureSamples(fvmiPins, iResultM2D, iUtlVoidM2D);
                                VERBOSE_CHECK(checkClose(fvmiPins, miExpectM2D, iResultM2D, percent));
                            }

                            // start auto measure
                            VI.StartMeasure(fimvPins, VI_MEASURE_V, measMode);
                            CHECK_EQUAL(false, VI.Wait(fimvPins));
                            // read measure voltage
                            VI.ReadMeasureCount(fimvPins, vResultsUnsigned, vUtlVoidM1D);
                            CHECK_EQUAL(countExpect, vResultsUnsigned);
                            if (measMode == VI_MEASURE_AVERAGE) {
                                VI.ReadMeasureAverage(fimvPins, vResultM1D, vUtlVoidM1D);
                                CHECK_CLOSE(vExpect, vResultM1D, vResolution);
                            } else {
                                VI.ReadMeasureSamples(fimvPins, vResultM2D, vUtlVoidM2D);
                                VERBOSE_CHECK(checkClose(fimvPins, vExpectM2D, vResultM2D, percent));
                            }

                            // start auto measure
                            VI.StartMeasure(fvmiPins, VI_MEASURE_I, measMode);
                            CHECK_EQUAL(false, VI.Wait(fvmiPins));
                            // read measure current
                            VI.ReadMeasureCount(fvmiPins, iResultsUnsigned, iUtlVoidM1D);
                            CHECK_EQUAL(countExpect, iResultsUnsigned);
                            if (measMode == VI_MEASURE_AVERAGE) {
                                VI.ReadMeasureAverage(fvmiPins, iResultM1D, iUtlVoidM1D);
                                CHECK_CLOSE(miExpect, iResultM1D, iResolution);
                            } else {
                                VI.ReadMeasureSamples(fvmiPins, iResultM2D, iUtlVoidM2D);
                                VERBOSE_CHECK(checkClose(fvmiPins, miExpectM2D, iResultM2D, percent));
                            }

                            if (mvRangeChange > 0 && fabs(mvRangeChange) <= 6.25) {
                                // Set to high accuracy mode before using 6.25V range
                                VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
                                CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
                            }

                            // change voltage measure range
                            VI.SetMeasureVRange(fimvPins, mvRangeChange);
                            CHECK_EQUAL(mvExpectRange, VI.GetMeasureVRange(fimvPins));

                            VI.SetMeasureSamples(fimvPins, measSampleChange);
                            CHECK_EQUAL(measSampleChange, VI.GetMeasureSamples(fimvPins));

                            // start and read measure voltage
                            if (measMode == VI_MEASURE_AVERAGE) {
                                VI.MeasureVAverage(fimvPins, vResultM1D, vUtlVoidM1D);
                                CHECK_CLOSE(vExpect, vResultM1D, vResolution);
                            } else {
                                VI.MeasureVSamples(fimvPins, vResultM2D, vUtlVoidM2D);
                                VERBOSE_CHECK(checkClose(fimvPins, vExpectM2D, vResultM2D, percent));
                            }

                            // change current measure range
                            VI.SetMeasureIRange(fvmiPins, miRangeChange);
                            CHECK_EQUAL(miExpectRange, VI.GetMeasureIRange(fvmiPins));

                            VI.SetMeasureSamples(fvmiPins, measSampleChange);
                            CHECK_EQUAL(measSampleChange, VI.GetMeasureSamples(fvmiPins));

                            // start and read measure voltage
                            if (measMode == VI_MEASURE_AVERAGE) {
                                VI.MeasureIAverage(fvmiPins, iResultM1D, iUtlVoidM1D);
                                CHECK_CLOSE(miExpect, iResultM1D, iResolution);
                            } else {
                                VI.MeasureISamples(fvmiPins, iResultM2D, iUtlVoidM2D);
                                VERBOSE_CHECK(checkClose(fvmiPins, miExpectM2D, iResultM2D, percent));
                            }
                        }
                    }
                    VI.Force(fvmiPins, VI_FORCE_V, 0.0, fvRange, MAX_ICLAMP);
                    VI.Force(fimvPins, VI_FORCE_I, 0.0, fiRange, vClampMax, vClampMin);
                }
            }
            VI.Disconnect(bothPins);
            VI.Gate(bothPins, VI_GATE_OFF_LOZ);
        }
    }
}

void DoDCTest(int cpmIdx,  UTL::VI_CONNECT_SEQUENCE viConnectSequence = VI_NO_BREAK)
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    if (getDebugBits() & DBG_DC)
        printf ("\nVFVM DC Test...\n");

    enum { cpmSize = 2, pgSize = 2 };

    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V, COMPLIANCE_MODE_25V};
    const double vForces      [cpmSize] = {  1.2,     12.0 };
    const double fvRanges     [cpmSize] = {  12.0,    24.0 };
    const double mvRanges     [cpmSize] = {  6.25,    25.0 };
    const double miRanges     [cpmSize] = {  400e-6,  4e-3 };
    const double vClampsMax   [cpmSize] = {  12.5,    25.0 };
    const double vClampsMin   [cpmSize] = { -12.5,   -2.0  };
    const double fiRange(MAX_FI_RANGE);
    const double iClamp(MAX_ICLAMP);
    const double resistor(3000.0); // 3 KOhms

    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        CHECK(pins.Valid());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        int const numPins(pins.GetNumPins());

        const ComplianceModeS cpm(cpms[cpmIdx]);
        const double vForce(vForces[cpmIdx]);
        const double fvRange(fvRanges[cpmIdx]);
        const double mvRange(mvRanges[cpmIdx]);
        const double miRange(miRanges[cpmIdx]);
        const double vClampMax(vClampsMax[cpmIdx]);
        const double vClampMin(vClampsMin[cpmIdx]);
        double const resolutionVal(hwReadPct * vForce);
        double const highLimit(vForce + resolutionVal);
        double const lowLimit(vForce - resolutionVal);

        VI.SetTimeout(1.0); // 1 sec

        // Invalid measure value
        VI.SetInvalidMeasureValue(pins, 2e32);
        CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

        // Initialize Clamp/Force
        VI.Force(pins, VI_FORCE_V, 0.0, fvRange, iClamp);
        VI.Force(pins, VI_FORCE_I, 0.0, fiRange, vClampMax, vClampMin);

        VI.Disconnect(pins);

        // Setup an initial condition
        VI.SetMeasureIRange (pins, miRange);
        VI.ForceV(pins, 0.0);

        if (viConnectSequence == VI_NO_BREAK)
        {
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Gate(pins, VI_GATE_ON);
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        }
        else
        {
            VI.Disconnect(pins);
            DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        }


        {
            // Parameters: Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange,
            //             ClampMaxValue, ClampMinValue, HighLimit, LowLimit
            DCTEST.Setup (
                pins,
                VI_FORCE_V,
                vForce,
                fvRange,
                VI_MEASURE_V,
                mvRange,
                iClamp,
                -iClamp,
                highLimit,
                lowLimit);

            // Test parallel:
            // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay,
            //             MeasureDelay, Average, Results, SimulatedValue
            FloatM1D measurements;

            DCTEST.Measure (
                pins,
                MEASURE_PARALLEL,
                OPTIMIZE_FOR_SPEED,
                viConnectSequence,
                0 sec,
                UTL_VOID,
                512,
                measurements,
                vForce);

            FloatM1D vForceM1D(numPins);
            FloatM1D iClampM1D(numPins);
            BoolM1D iSinkEnableM1D(numPins);
            BoolM1D iSrcEnableM1D(numPins);
            readPmuVForce(pins, vForceM1D, iClampM1D, iSinkEnableM1D, iSrcEnableM1D);
            CHECK_CLOSE(vForce, vForceM1D, PE_FV_REF_VAL_LSB);
            CHECK_CLOSE(iClamp, iClampM1D, PE_ICLAMP_REF_VAL_LSB);

            bool iClampExpect(true); // iclamp enable when forcing current
            if (vForce < 0.0) {
                CHECK_EQUAL(iClampExpect, iSinkEnableM1D);
            } else {
                CHECK_EQUAL(iClampExpect, iSrcEnableM1D);
            }
            FloatM1D mvRangeReadM1D(numPins);
            readPmuVrange(pins, cpm, mvRangeReadM1D);
            CHECK_CLOSE(mvRange, mvRangeReadM1D, 1e-10);

            if (getDebugBits() & DBG_DC)
                IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(vForce), measurements);
            CHECK(measurements > DCTEST.GetLowLimits(pins) && measurements < DCTEST.GetHighLimits(pins));

            // Test serial:
            DCTEST.Measure (
                pins,
                MEASURE_SERIAL,
                OPTIMIZE_FOR_ACCURACY,
                viConnectSequence,
                0 sec,
                UTL_VOID,
                512,
                measurements,
                vForce);

            if (getDebugBits() & DBG_DC)
                IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(vForce), measurements);
            CHECK(measurements > DCTEST.GetLowLimits(pins) && measurements < DCTEST.GetHighLimits(pins));


            if (viConnectSequence == VI_NO_BREAK)
            {
                CHECK_EQUAL(VI_TO_DUT , VI.GetConnectPath(pins));
                CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
                VI.Gate(pins, VI_GATE_OFF_LOZ);
                VI.Disconnect(pins);
            }
            else
            {
                CHECK_EQUAL(VI_DISCONNECTED , VI.GetConnectPath(pins));
                CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
                DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
            }

            // Test the info structure parameters:
            DCTESTInfoStruct info = DCTEST.GetInfo (pins);
            CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
            CHECK(info.ForceTypes == VI_FORCE_V);
            CHECK(info.MeasureTypes == VI_MEASURE_V);
            CHECK(info.Sequence == viConnectSequence);
            CHECK_CLOSE(vForce, info.ForceValues, 1 uV);
            CHECK_CLOSE(fvRange, info.ForceRanges, 1 uV);
            CHECK_CLOSE(mvRange, info.MeasureRanges, 1 uV);
            CHECK_CLOSE(-iClamp, info.ClampMinValues, 1 uA);
            CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1 uA);
            CHECK_CLOSE(iClamp, info.ClampMaxValues, 1 uA);
            CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1 uA);
            CHECK_CLOSE(0 sec, info.SettlingDelay, 1 usec);
            CHECK(info.MeasureDelays >= 0);
        }
    }
}

// Check DUT pin path resistance from cal data object vs. path resistance
// reported by the user API VI.ReadOutputResistance. They should be the same.
void DoPathResistance(int cpmIdx)
{
    IMPORT_UT_CONTEXT();
    {
        PinML pins("pgAll");
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        ipins.DisableInvalidPins();

        FloatM1D calExpectM1D(pins.GetNumPins());
        utl_IPinMLIter pinItr;
        utl_IRWFloatM1DIter calExpectItr(calExpectM1D, pinItr);
        for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
            Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
            unsigned int chan = (*pinItr).GetBoardChannel(); // 0 based number
            SITE site = (*pinItr).GetSite();
            const Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
            // Obtaining the caldata reference inside the for loop is inefficient.
            // Okay for a unit test, but would not be okay for driver code.
            PHX_PD3x::PD3xCalData &caldata(PHX_PD3x::PD3xCalData::reference(rsrc.getInstrInfo(),
                Core::InstrCal::PREVIOUS_CALMODE));
            const double calExpect(caldata.pathRes.getDefault(chan));
            *calExpectItr = calExpect;
            const PinM pin(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
            const FloatM outputResM(VI.ReadOutputResistance(pin));
            // keep this code for debugging
#if 0
            unsigned int slot = (*pinItr).GetBoardSlot();
            cout << " Expected path resistance for (slot,chan,site) ("
                << slot << "," << chan << "," << site << ") = " << calExpect
                << ", VI.ReadOutputResistance(pin) = " << outputResM[site]
                << endl;
#endif
            CHECK_CLOSE(calExpect, outputResM[site], 1e-10);
        }

        const FloatM1D outputResM1D(VI.ReadOutputResistance(pins));
        CHECK_CLOSE(calExpectM1D, outputResM1D, 1e-10);
    }
}

// This test sets up to test the POST_UNLOAD in the PD3x VI driver. Force -1.8V, 10V, 3mA and measure -1.8V, 10V, and 3mA.
// Call the POST_UNLOAD proces event and verify the register values are in the default state.
void DoPostUnload(int cpmIdx)
{
    const ComplianceModeS cpm(cpms[cpmIdx]);
    double const vForceNeg(-1.8); // -1.8V
    double const vForcePos(10.0); // 10V
    // TODO: put back this line and remove the next line when FW supports power consumption
    //double const iForce(3e-3);    // 3mA
    double const iForce(2e-3);    // 2mA
    double const mvRanges[cpmSize] = { 12.5, -2.0  };;
    double const mvRange(mvRanges[cpmIdx]);
    double const miRange(DEF_MI_RANGE);
    const double fvDefRanges[cpmSize] = { 12.5, 25.0 };
    const double fvDefRange(fvDefRanges[cpmIdx]);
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

    IMPORT_UT_CONTEXT();
    {
        PinML pinsI("pin1+pin2");
        PinML pinsVneg("pin3+pin4");
        PinML pinsVpos("pin5+pin6");
        PinML pinsV(pinsVneg + pinsVpos);
        PinML pins(pinsV + pinsI);
        PinML pinsDcl("pin6+pin7");

        if (isDebug()) {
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
        if (isDebug())
            std::cout << "Voh:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, vohM1D, DIGITAL.GetVoh(pinsDcl), dclTol));
        if (isDebug())
            std::cout << "Vol:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, volM1D, DIGITAL.GetVol(pinsDcl), dclTol));

        VI.Force(pinsVneg, VI_FORCE_V, vForceNeg, fvDefRange, MAX_ICLAMP);
        const int numPinsNeg(pinsVneg.GetNumPins());
        FloatM1D fvNegReadM1D(numPinsNeg);
        FloatM1D iClampNegReadM1D(numPinsNeg);
        readPmuVForce(pinsVneg, fvNegReadM1D, iClampNegReadM1D);
        FloatM1D vForceNegM1D(numPinsNeg, vForceNeg);
        if (isDebug())
            std::cout << "FvNeg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, vForceNegM1D, fvNegReadM1D, PE_FV_REF_VAL_LSB));

        FloatM1D iClampNegM1D(numPinsNeg, MAX_ICLAMP);
        if (isDebug())
            std::cout << "IClampNeg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, iClampNegM1D, iClampNegReadM1D, PE_ICLAMP_REF_VAL_LSB));

        VI.Force(pinsVpos, VI_FORCE_V, vForcePos, fvDefRange, MAX_ICLAMP);
        const int numPinsPos(pinsVpos.GetNumPins());
        FloatM1D fvPosReadM1D(numPinsPos);
        FloatM1D iClampPosReadM1D(numPinsPos);
        readPmuVForce(pinsVpos, fvPosReadM1D, iClampPosReadM1D);
        FloatM1D vForcePosM1D(numPinsPos, vForcePos);
        if (isDebug())
            std::cout << "FvPos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, vForcePosM1D, fvPosReadM1D, PE_FV_REF_VAL_LSB));
        FloatM1D iClampPosM1D(numPinsPos, MAX_ICLAMP);
        if (isDebug())
            std::cout << "IClampPos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, iClampPosM1D, iClampPosReadM1D, PE_ICLAMP_REF_VAL_LSB));

        VI.Force(pinsI, VI_FORCE_I, iForce, DEF_FI_RANGE, vClampMax, vClampMin);
        const int numPinsI(pinsI.GetNumPins());
        FloatM1D fiReadM1D(numPinsI);
        FloatM1D vClampLoReadM1D(numPinsI);
        FloatM1D vClampHiReadM1D(numPinsI);
        readPmuIForce(pinsI, fiReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        FloatM1D iForceM1D(numPinsI, iForce);
        if (isDebug())
            std::cout << "Fi:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, iForceM1D, fiReadM1D, PE_FI_REF_VAL_LSB));

        FloatM1D vClampMinM1D(numPinsI, vClampMin);
        FloatM1D vClampMaxM1D(numPinsI, vClampMax);
        if (isDebug())
            std::cout << "VClampMin:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, vClampMinM1D, vClampLoReadM1D, PE_VCL_REF_VAL_LSB));
        if (isDebug())
            std::cout << "VClampMax:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, vClampMaxM1D, vClampHiReadM1D, PE_VCH_REF_VAL_LSB));

        VI.StartMeasure(pinsV, VI_MEASURE_V, VI_MEASURE_AVERAGE, mvRange, sample, meadDelay);
        VI.StartMeasure(pinsI, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, meadDelay);
        VI.StartMeasure(pinsDcl, VI_MEASURE_V, VI_MEASURE_AVERAGE, mvRange, sample, meadDelay);
        // confirm the -1.8V force by measuring voltage
        FloatM1D vMeasNegM1D;
        VI.ReadMeasureAverage(pinsVneg, vMeasNegM1D, vForceNeg);
        if (isDebug())
            std::cout << "MvNeg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, vForceNegM1D, vMeasNegM1D, vTolNeg));

        // confirm the 10V force by measuring voltage
        FloatM1D vMeasPosM1D;
        VI.ReadMeasureAverage(pinsVpos, vMeasPosM1D, vForcePos);
        if (isDebug())
            std::cout << "MvPos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, vForcePosM1D, vMeasPosM1D, vTolPos));

        // confirm the 3mA force by measuring current
        FloatM1D iMeasM1D;
        VI.ReadMeasureAverage(pinsI, iMeasM1D, iForce);
        if (isDebug())
            std::cout << "Mi:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, iForceM1D, iMeasM1D, iTol));

        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD);

        if (isDebug()) {
           std::cout << "\nAfter TP unload, verify hardware values in default state." << std::endl;
        }

        readConnectState(pins, pmuPathM1D, UTL_VOID);
        CHECK_EQUAL(VI_DISCONNECTED, pmuPathM1D);

        readConnectState(pinsDcl, UTL_VOID, dclPathM1D);
        CHECK_EQUAL(DIGITAL_ALL_PATHS, dclPathM1D);
        CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pinsDcl)); // read from hardware
        vohM1D = -12.5;
        volM1D = -12.5;
        if (isDebug())
            std::cout << "Voh:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, vohM1D, DIGITAL.GetVoh(pinsDcl), dclTol));
        if (isDebug())
            std::cout << "Vol:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsDcl, volM1D, DIGITAL.GetVol(pinsDcl), dclTol));

        readPmuVForce(pinsVneg, fvNegReadM1D, iClampNegReadM1D);
        vForceNegM1D = 0.0;
        if (isDebug())
            std::cout << "FvNeg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, vForceNegM1D, fvNegReadM1D, PE_FV_REF_VAL_LSB));
        // default iClamp in config is changed from 4.096mA to 2mA to reduce power consumption
        iClampNegM1D = DEF_ICLAMP; // 2mA default iclamp
        if (isDebug())
            std::cout << "IClampNeg:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVneg, iClampNegM1D, iClampNegReadM1D, PE_ICLAMP_REF_VAL_LSB));

        readPmuVForce(pinsVpos, fvPosReadM1D, iClampPosReadM1D);
        vForcePosM1D = 0.0;
        if (isDebug())
            std::cout << "FvPos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, vForcePosM1D, fvPosReadM1D, PE_FV_REF_VAL_LSB));
        // default iClamp in config is changed from 4.096mA to 2mA to reduce power consumption
        iClampPosM1D = DEF_ICLAMP; // 2mA default iclamp
        if (isDebug())
            std::cout << "IClampPos:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsVpos, iClampPosM1D, iClampPosReadM1D, PE_ICLAMP_REF_VAL_LSB));

        readPmuIForce(pinsI, fiReadM1D, vClampLoReadM1D, vClampHiReadM1D);
        iForceM1D = DEF_CURRENT;
        if (isDebug())
            std::cout << "Fi:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, iForceM1D, fiReadM1D, PE_FI_REF_VAL_LSB));

        vClampMinM1D = MIN_VCLAMP_CPM_12p5V;
        vClampMaxM1D = MAX_VCLAMP_CPM_12p5V;
        if (isDebug())
            std::cout << "VClampMin:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, vClampMinM1D, vClampLoReadM1D, PE_VCL_REF_VAL_LSB));
        if (isDebug())
            std::cout << "VClampMax:" << std::endl;
        VERBOSE_CHECK(checkClose(pinsI, vClampMaxM1D, vClampHiReadM1D, PE_VCH_REF_VAL_LSB));
    }
}

void DoSysAPI()
{
    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0 ) {
        DumpDebug0("Skipping SYS");
        return;
    } else {
        DumpDebug0("SYS");
    }

    struct Test_SysInfo {
        //  public:
        //    Test_SysInfo(IntS slot, IntS prefix, IntS partNumber, IntS variation) :
        //      slot(slot), prefix(prefix), partNumber(partNumber), variation(variation) {}
        //    ~Test_SysInfo() {}
    
        int  slot;
        int  prefix;
        int  partNumber;
        int  variation;
    };

    // Test_SysInfo[] needs to match the unison_config PHX_PD3x content
    std::vector<Test_SysInfo> const values {
        {  3, 979, 1816, 0 },
        {  6, 979, 1816, 2 },
        { 33, 979, 1816, 0 },
        { 36, 979, 1816, 2 }
    };

    IMPORT_UT_CONTEXT();
    {
        DumpDebug1("SYS.GetHardwareType");
        for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
            Test_SysInfo const &tsi(*itr);
            BoolS slotValid(false);
            StringS1D Info = SYS.GetHardwareType(tsi.slot, slotValid);
            CHECK_EQUAL(true, slotValid);
            if ( slotValid ) {
                CHECK_EQUAL(   1, Info.GetSize());
                CHECK_EQUAL(true, Info.AnyEqual("PD3x"));
            }
        }

        DumpDebug1("SYS.TesterBoardInfo");
        for ( auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr ) {
            Test_SysInfo const &tsi(*itr);
            BoolS slotValid(false);
            BoardInfoStruct Info = SYS.TesterBoardInfo(TESTHEAD_CRATE, tsi.slot, slotValid);
            CHECK_EQUAL(true, slotValid);
            if ( slotValid ) {
                if ( isDebug() ) {
                    std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << tsi.slot << ", Instrument: " << Info.PartName
                              << " " << std::setw(3) << Info.Prefix << "-" << std::setw(4) << Info.PartNumber << "-" << std::setw(2) << std::setfill('0') << Info.Variation << " Rev(" << Info.Revision
                              << "), Serial# : " << std::setw(8) << Info.SerialNumber << ", EEPROM Last Updated : \'" << Info.Date << "\'"
                              << std::endl;
                }
                CHECK_EQUAL("PHX_PD3x", Info.PartName);
                CHECK_EQUAL(tsi.prefix, Info.Prefix);
                CHECK_EQUAL(tsi.partNumber, Info.PartNumber);
                CHECK_EQUAL(tsi.variation, Info.Variation);
                // Skip checking of Info.Revision, it isn't available in simulation mode
                CHECK_EQUAL("0", Info.SerialNumber);
                // Skip checking of Info.Date, it isn't available in simulation mode
            }
        }
    }
}

//--------------------------------------------------------------------------------
// This section has the SYSTEM API tests
//--------------------------------------------------------------------------------

#if ENABLE_SysAPI
TEST(SysAPI)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoSysAPI();
}
#endif

//--------------------------------------------------------------------------------
// This section has the 12p5V compliance mode tests
//--------------------------------------------------------------------------------

// Required test that cannot be skipped for the 12p5V compliance mode.
// Figure out what Adapterboard to be used based the compliance mode selected.
#if ENABLE_GlobalInit_12p5V
TEST(GlobalInit_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoGlobalInit(cpmIdx12p5V);
}
#endif

// The test checks  implemantation of UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK and  UTL_VI_RESTORE_SAVED_STATE_TASK tasks of  VI_PR_CONNECT_SETUP property
// The UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task is supposed to connect dsiconnected pins in VI_MODE_VM
// The UTL_VI_RESTORE_SAVED_STATE_TASK is supposed to dsiconnected pins that have been connected in VI_MODE_VM mode by UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task.
#if ENABLE_VmMode
TEST(VmMode)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    PinML pgOdd("pgOdd");
    PinML pgEven("pgEven");
    PinML pins = pgOdd + pgEven;

    VI.Disconnect(pins);
    VI.Connect(pgOdd, VI_TO_DUT, VI_MODE_LOCAL );
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pgOdd));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pgEven));

    UTL_PROPERTY_MANAGER *pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");

    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT(UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, UTL_VOID, UTL_VOID));

    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pgOdd));
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pgEven));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pgOdd));
    CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pgEven));

    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));

    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pgOdd));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pgEven));

    VI.Disconnect(pins);
}
#endif

#if ENABLE_Defaults_12p5V
TEST(Defaults_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoDefaults(cpmIdx12p5V);
}
#endif

#if ENABLE_NoOp_12p5V
TEST(NoOp_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoNoOp(cpmIdx12p5V);
}
#endif

#if ENABLE_Constraints_12p5V
TEST(Constraints_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConstraints(cpmIdx12p5V);
}
#endif

#if ENABLE_NegativeTests_12p5V
TEST(NegativeTests_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoNegativeTests(cpmIdx12p5V);
}
#endif

#if ENABLE_AnalogPinBase_12p5V
TEST(AnalogPinBase_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoAnalogPinBase(cpmIdx12p5V);
}
#endif

#if ENABLE_Initialize_12p5V
TEST(Initialize_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoInitialize(cpmIdx12p5V);
}
#endif

#if ENABLE_Connect_12p5V
TEST(Connect_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConnect(cpmIdx12p5V);
}
#endif

#if ENABLE_Trigger_12p5V
TEST(Trigger_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoTrigger(cpmIdx12p5V);
}
#endif

#if ENABLE_ForceV_12p5V
TEST(ForceV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForceV(cpmIdx12p5V);
}
#endif

#if ENABLE_ForceI_12p5V
TEST(ForceI_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForceI(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureEngine_12p5V
TEST(MeasureEngine_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureEngine(cpmIdx12p5V);
}
#endif

#if ENABLE_VoltMeter_12p5V
TEST(VoltMeter_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoVoltMeter(cpmIdx12p5V);
}
#endif

#if ENABLE_CurrentClamps_12p5V
TEST(CurrentClamps_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoCurrentClamps(cpmIdx12p5V);
}
#endif

#if ENABLE_VoltageClamps_12p5V
TEST(VoltageClamps_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoVoltageClamps(cpmIdx12p5V);
}
#endif

#if ENABLE_MeasureIRange_12p5V
TEST(MeasureIRange_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIRange(cpmIdx12p5V);
}
#endif

#if ENABLE_FVMV_FIMI_12p5V
TEST(FVMV_FIMI_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoFVMV_FIMI(cpmIdx12p5V);
}
#endif

#if ENABLE_FVMI_FIMV_12p5V
TEST(FVMI_FIMV_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoFVMI_FIMV(cpmIdx12p5V);
}
#endif

#if ENABLE_DCTest_12p5V
TEST(DCTest_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoDCTest(cpmIdx12p5V);
}
#endif

#if ENABLE_DCTest_12p5V_MakeBeforeBreak
TEST(DCTest_12p5V_MakeBeforeBreak)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoDCTest(cpmIdx12p5V,VI_MAKE_BEFORE_BREAK);
}
#endif

#if ENABLE_DCTest_12p5V_BreakBeforeMake
TEST(DCTest_12p5V_BreakBeforeMake)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoDCTest(cpmIdx12p5V,VI_BREAK_BEFORE_MAKE);
}
#endif


#if ENABLE_PathResistance_12p5V
TEST(PathResistance_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoPathResistance(cpmIdx12p5V);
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
// Figure out what Adapterboard to be used based the compliance mode selected.
#if ENABLE_GlobalInit_25V
TEST(GlobalInit_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoGlobalInit(cpmIdx25V);
}
#endif

#if ENABLE_Defaults_25V
TEST(Defaults_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoDefaults(cpmIdx25V);
}
#endif

#if ENABLE_NoOp_25V
TEST(NoOp_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoNoOp(cpmIdx25V);
}
#endif

#if ENABLE_Constraints_25V
TEST(Constraints_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConstraints(cpmIdx25V);
}
#endif

#if ENABLE_NegativeTests_25V
TEST(NegativeTests_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoNegativeTests(cpmIdx25V);
}
#endif

#if ENABLE_AnalogPinBase_25V
TEST(AnalogPinBase_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoAnalogPinBase(cpmIdx25V);
}
#endif

#if ENABLE_Initialize_25V
TEST(Initialize_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoInitialize(cpmIdx25V);
}
#endif

#if ENABLE_Connect_25V
TEST(Connect_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoConnect(cpmIdx25V);
}
#endif

#if ENABLE_Trigger_25V
TEST(Trigger_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoTrigger(cpmIdx25V);
}
#endif

#if ENABLE_ForceV_25V
TEST(ForceV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForceV(cpmIdx25V);
}
#endif

#if ENABLE_ForceI_25V
TEST(ForceI_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoForceI(cpmIdx25V);
}
#endif

#if ENABLE_MeasureEngine_25V
TEST(MeasureEngine_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureEngine(cpmIdx25V);
}
#endif

#if ENABLE_VoltMeter_25V
TEST(VoltMeter_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoVoltMeter(cpmIdx25V);
}
#endif

#if ENABLE_CurrentClamps_25V
TEST(CurrentClamps_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoCurrentClamps(cpmIdx25V);
}
#endif

#if ENABLE_VoltageClamps_25V
TEST(VoltageClamps_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoVoltageClamps(cpmIdx25V);
}
#endif

#if ENABLE_MeasureIRange_25V
TEST(MeasureIRange_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoMeasureIRange(cpmIdx25V);
}
#endif

#if ENABLE_FVMV_FIMI_25V
TEST(FVMV_FIMI_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoFVMV_FIMI(cpmIdx25V);
}
#endif

#if ENABLE_FVMI_FIMV_25V
TEST(FVMI_FIMV_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoFVMI_FIMV(cpmIdx25V);
}
#endif

#if ENABLE_DCTest_25V
TEST(DCTest_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoDCTest(cpmIdx25V);
}
#endif

#if ENABLE_PathResistance_25V
TEST(PathResistance_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoPathResistance(cpmIdx25V);
}
#endif

// In unit test environment, END_OF_TEST event is not called between multiple executions of the test, this leaves
// certain objects and setups uncleared. This test is added to avoid that.
TEST(EndOfTest_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

#if ENABLE_PostUnload_25V
TEST(PostUnload_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    DoPostUnload(cpmIdx25V);
}
#endif


