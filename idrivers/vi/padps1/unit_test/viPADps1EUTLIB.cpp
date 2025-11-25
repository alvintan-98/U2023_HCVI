/*************************************************************************\
* (c) Copyright 2016-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// viPADps1EUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the PADPS1 drivers.
// Requires a tester with at least 2 PADPS1 boards, in order to pass.
// The viPADPS1.uno file must be adjusted to match the PADPS1 boards in the particular tester.
// 
// This is a 2 site program.
//-----------------------------------------------------------------------------

//#define TEST_Initialize

#define TEST_NegativeTestsUnsupported
#define TEST_NegativeTestsMeasureSequence
#define TEST_Config
#define TEST_Connect
#define TEST_RailsSetGetM
#define TEST_RailsSetGetML
#define TEST_Timeout
#define TEST_Clamps
#define TEST_ForceV
#define TEST_ForceI
#define ForceRailTesting
#define TEST_ConnectMeasureTrigger
#define TEST_Measure
#define TEST_Compensation
#if 0
#define TEST_Alarms
#define TEST_Misc
#define TEST_NoFaultStatements
#define TEST_Validation
#define TEST_ParallelChannels_IIA
#if 0
#define TEST_ParallelChannels_IIB
#endif
#define TEST_ConnectDisconnectSetGetM
#define TEST_ConnectDisconnectSetGetML
#define TEST_MeasureSenseSetGetM
#define TEST_MeasureSenseSetGetML
#define TEST_GateOnOffSetGetM
#define TEST_GateOnOffSetGetML
#define TEST_GateControlSetGetM
#define TEST_GateControlSetGetML
#define TEST_ConnectForceMeasureOnePin
#endif
#define TEST_ConnectForceMeasureAcrossAnalogBus
#if 0
#define TEST_MeasureSetGetM
#define TEST_MeasureSetGetML
#define TEST_ForceClampsSetGetM
#define TEST_ForceClampsSetGetML
#define TEST_MeasureParallelAndSerial
#define TEST_MeasureDifferential
#define TEST_MeasureTimeout
#define TEST_MeasureInvalidData
#define TEST_MeasureAndRead
#define TEST_ClampsAndAlarms
#define TEST_RippleSetGetM
#define TEST_RippleSetGetML
#define TEST_RailsSetGetM
#define TEST_RailsSetGetML
#define TEST_NegativeTestsGangStatic //TODO turned off due to pintype/adapterboard issues
#endif
#define Test_InitializeMeasure

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"
#include "utl_PinML.h"

//#include "dev/UTLDelayManager.h"
//#include "dev/UTLDriverManager.h"
//#include "dev/UTLDriver.h"

namespace {
  int const PINS_BY_GANG_MULT_MAX(5);
  PinML pinsByGangMult[PINS_BY_GANG_MULT_MAX] = {
    "", // gangmultiplier= 0, dummy entry
    "pgGang1",
    "pgGang2",
    "pinGang3",
    "pinGang4"
  };

  UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  double gangMultiplier(1.0);
  double const PADPS1_DOUBLE_LSB(1e-12); // tolerance for double value (16 digits)

  double const PADPS1_CLAMPI_SINK_MAX(0.0);
  double const PADPS1_CLAMPI_SINK_MIN(-2.04); // user channel min
  double const PADPS1_CLAMPI_SINK_DEF(PADPS1_CLAMPI_SINK_MIN);
  double const PADPS1_CLAMPI_SRC_MAX(2.04); // user channel max
  double const PADPS1_CLAMPI_SRC_MIN(0.0); // sw min
  double const PADPS1_CLAMPI_SRC_DEF(PADPS1_CLAMPI_SRC_MAX);
  double const PADPS1_CLAMPV_MIN_MIN(- 2.32);
  double const PADPS1_CLAMPV_MIN_MAX(  0.0);
  double const PADPS1_CLAMPV_MAX_MIN(  0.0);
  double const PADPS1_CLAMPV_MAX_MAX( 16.32);
  double const PADPS1_CLAMPV_MAX_DEF(  8.0); // 8V and 4V range

  double const PADPS1_MAX_VOLTAGE_HI(16.0); // 16V range or > 0.5 amps
  double const PADPS1_MIN_VOLTAGE_HI(-2.0);
  double const PADPS1_MAX_VOLTAGE_LO(8.0); // 8V and 4V range
  double const PADPS1_MIN_VOLTAGE_LO(-2.0);
  double const PADPS1_MAX_CURRENT_LO(2.0); // user channel max, 8V and 4V range
  double const PADPS1_MAX_CURRENT_HI(PADPS1_MAX_CURRENT_LO / 4.0); // user channel max, 16V range
  double const PADPS1_CONFIGI_MAX(PADPS1_MAX_CURRENT_LO * 4.0);
  double const PADPS1_CONFIGI_MIN(-PADPS1_CONFIGI_MAX);

  double const PADPS1_FORCEV_DEF(0.0);
  double const PADPS1_FORCEI_DEF(0.0);
  double const PADPS1_MAX_IRANGE(2.0);
  double const PADPS1_MIN_IRANGE(10e-6);
  double const PADPS1_MAX_VRANGE(16.0);

  unsigned const PADPS1_MEASURE_AVGCOUNT_DEF(1);
  unsigned const PADPS1_MEASURE_SAMPLES_MIN(1);
  unsigned const PADPS1_MEASURE_SAMPLES_MAX(4095);
  double const PADPS1_MEASURE_SAMPLE_PERIOD_MIN(4.0e-6); // OK hardcode because it's multiple of LSB
  double const PADPS1_MEASURE_SAMPLE_PERIOD_MAX(4.0e-6 * 65536); // OK hardcode because it's multiple of LSB
  double const PADPS1_MEASURE_SAMPLE_PERIOD_DEF(PADPS1_MEASURE_SAMPLE_PERIOD_MIN);
  double const PADPS1_MEASURE_FILTER_FREQ_DEF(60e3); // hw measure bandwidth

  double const PADPS1_COMP_MIN(0.0);
  double const PADPS1_COMP_MAX(DBL_MAX);
  double const PADPS1_COMP_DEF(PADPS1_COMP_MIN);

  double const PADPS1_RAILV_MAX_HI(20.0); // 16V range
  double const PADPS1_RAILV_MIN_HI(-5.0);
  double const PADPS1_RAILV_MAX_LO(12.0); // 8V and 4V range
  double const PADPS1_RAILV_MIN_LO(-5.0);

  // return true is on simulator
  bool isSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
  }
  // dump helper to debug on tester
  int isDebug() {
    static int debug = 0;
    char *tmp = getenv("PADPS1_DEBUG");
    if (tmp)
      debug = ('\0' == *tmp) ? 1 : strtol(tmp, 0, 10);
//    debug = 2;
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinML " << padding << std::endl;
    }
  }
  void DumpCaptureM1D(FloatM1D const &fresult1D, FloatM1D const &fresult1Dexp) {
    if (isDebug() > 1)
      for (int pdx(0); pdx < fresult1D.GetSize(); ++pdx)
        std::cout<<"P"<<std::setw(2)<<pdx<<": ("<<fresult1D[pdx]<<") vs exp ("<<fresult1Dexp[pdx]<<")"<<std::endl;
  }
  void DumpCaptureM2D(FloatM2D const &fresult2D, FloatM2D const &fresult2Dexp) {
    if (isDebug() > 1)
      for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
        std::cout<<"P"<<pdx<<std::endl;
        for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
          std::cout<<" "<<idx<<":"<<fresult2D[pdx][idx]<<" vs exp "<<fresult2Dexp[pdx][idx]<<std::endl;
      }
  }

////////////////////////////////////////////////////////////////////////////////
//
static int verboseLevel()
{
    return max(0, isDebug());
}

static bool isLearnMode()
{
    static char *tmp = getenv("LTX_UT_ERROR_HANDLER");
    if (tmp)
        return true;
    return false;
}
////////////////////////////////////////////////////////////////////////////////
//
static void dprintf(const char* format, ...)
{
    if (verboseLevel() >=4)
    {
        va_list arglist;
        va_start(arglist, format);
        vprintf(format, arglist);
        va_end(arglist);
    }
}

using namespace std;

#define dout if (verboseLevel() >=4) cout
#define derr if (verboseLevel() >=4) cout<<__FILE__ << ":" << __LINE__ << ": error: "
#define dinfo if (verboseLevel() >=4) cout<<__FILE__ << ":" << __LINE__ <<":" <<__FUNCTION__<<": info: "
#define dwarn if (verboseLevel() >=4) cout<<__FILE__ << ":" << __LINE__ << ": warning: "

////////////////////////////////////////////////////////////////////////////////
#if 1
#define VERBOSE(text) \
    do \
    {\
        if (verboseLevel() >=4) \
            printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
        text;\
    } while (0)


#define VERBOSE_CHECK(text) \
    do \
        {\
            if (verboseLevel() >=4) \
                printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            CHECK(text);\
        } while (0)


////////////////////////////////////////////////////////////////////////////////
//  The NEGATIVE macro is useful for qualifying error messages.
//  When environment variable LTX_UT_ERROR_HANDLER is set to Learn the macro prints
//  out its argument before it's execution.
//  for example: the line
//      NEGATIVE(VI.SetGuardDisconnectMode(pins, VI_GUARD_FLOATING));
// produces output:
//
//  viPADps1EUTLIB.cpp:1124: error: VI.SetGuardDisconnectMode(pins, VI_GUARD_FLOATING)
//
//  Warning: Property not found
//  Property: Guard Disconnect Mode
//  Driver: padps1

#define NEGATIVE(text) \
    do \
    {\
        if (isLearnMode()) \
            printf("\n%s:%d: error: %s\n", __FILE__, __LINE__, #text); \
        text;\
    } while (0)

#else
#define VERBOSE
#define NEGATIVE
#undef  CHECK
#define CHECK
#define VERBOSE_CHECK
#endif

////////////////////////////////////////////////////////////////////////////////
//
string resourceName(PinM pin, SITE siteNo)
{
#if 0
    return (const char*) UTL_GetInternalPinML(PinML(pin)).GetPinRec(siteNo, 0).GetResourceName();
#else
    char text[1024];
    sprintf(text,"Slot%d_%d",UTL_GetInternalPinML(PinML(pin)).GetPinRec(siteNo, 0).GetBoardSlot() ,UTL_GetInternalPinML(PinML(pin)).GetPinRec(siteNo, 0).GetBoardChannel());
    return text;
#endif
}


////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_CLOSE. Prints results in more readable form than CHECK_CLOSE. Returns true/false.
static bool checkClose(PinML pins, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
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
                double val = actual[siteNo][pinNo];
                double lo = expected[siteNo][pinNo] - tolerance[siteNo][pinNo];
                double hi = expected[siteNo][pinNo] + tolerance[siteNo][pinNo];

                pass = pass && (lo <= val) && (val <= hi);
            }
        }

        ////////////////////////////////////////////////////////////////////////////
        if (!pass || verboseLevel() >= 4)
        {
            printf("%4s %-12s%-15s%6s%14s%14s%10s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "+/-", "P/F");
            printf("%4s %-12s%-15s%6s%14s%14s%10s%6s\n", "----", "----------", "--------------", "----", "--------", "--------", "--------", "----");

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    double val = actual[siteNo][pinNo];
                    double lo = expected[siteNo][pinNo] - tolerance[siteNo][pinNo];
                    double hi = expected[siteNo][pinNo] + tolerance[siteNo][pinNo];

                    const char* passFail[] = { "*F*", " P " };

                    const char* result = passFail[(lo <= val) && (val <= hi)];

                    printf("%4d %-12s%-15s%6d%14.6g%14.6g%10.3e%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str(), siteNo, val, expected[siteNo][pinNo], tolerance[siteNo][pinNo], result);

                }
                if (numPins > 1) printf("\n");
            }
            if (numPins == 1) printf("\n");
        }
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkClose(PinML pins, FloatM1D expected, FloatM1D measure, double tolerance)
{
    return checkClose(pins, expected, measure, FloatM1D(pins.GetNumPins(), tolerance));
}

//------------------------------------------------------------------------------
static bool checkClose(PinML pins, double expected, FloatM1D measure, double tolerance)
{
    return checkClose(pins, FloatM1D(pins.GetNumPins(), expected), measure, FloatM1D(pins.GetNumPins(), tolerance));
}


////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_CLOSE. Prints results in more readable form than CHECK_CLOSE. Returns true/false.
static bool checkClose(FloatM expected, FloatM actual, FloatM tolerance)
{
    bool pass = true;
    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        double val = actual[siteNo];
        double lo = expected[siteNo] - tolerance[siteNo];
        double hi = expected[siteNo] + tolerance[siteNo];
        pass = pass && (lo <= val) && (val <= hi);
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%6s%14s%14s%10s%6s\n", "site", "actual", "expected", "+/-", "P/F");
        printf("%6s%14s%14s%10s%6s\n", "----", "--------", "--------", "--------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            double val = actual[siteNo];
            double lo = expected[siteNo] - tolerance[siteNo];
            double hi = expected[siteNo] + tolerance[siteNo];

            const char* passFail[] = { "*F*", " P " };

            const char* result = passFail[(lo <= val) && (val <= hi)];

            printf("%6d%14.6g%14.6g%10.3e%6s\n", siteNo, (double) val, (double) expected[siteNo], (double) tolerance[siteNo], result);
        }
    }
    return pass;
}


//------------------------------------------------------------------------------
static bool checkClose(double expected, FloatS measure, double tolerance)
{
    return checkClose(FloatM(expected), FloatM(measure), FloatM(tolerance));
}


////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_CLOSE. Prints results in more readable form than CHECK_CLOSE. Returns true/false.
static bool checkEqual(PinML pins, UnsignedM1D expected, UnsignedM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (actual[siteNo][pinNo] == expected[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%14s%14s%6s\n","No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%14s%14s%6s\n","----", "----------", "--------------", "----", "--------", "--------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };

                const char* result = passFail[ actual[siteNo][pinNo] == expected[siteNo][pinNo]];

                printf("%4d %-12s%-15s%6d%14d%14d%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str() , siteNo, actual[siteNo][pinNo], expected[siteNo][pinNo], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }

    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, int expected, UnsignedM1D actual)
{
    return checkEqual(pins, UnsignedM1D(pins.GetNumPins(), expected), actual);
}


//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VIForceTypeM1D expected, VIForceTypeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%14s%14s%6s\n","No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%14s%14s%6s\n","----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* forceType[] = { "VI_FORCE_V", "VI_FORCE_I", "VI_FORCE_R" };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo] ];

                printf("%4d %-12s%-15s%6d%14s%14s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str(), siteNo, forceType[actual[siteNo][pinNo]], forceType[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_FORCE_TYPE expected, VIForceTypeM1D actual)
{
    return checkEqual(pins, VIForceTypeM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_EQUAL. Prints results in more readable form than CHECK_EQUAL. Returns true/false.
static bool checkEqual(PinML pins, VIConnectPathM1D expected, VIConnectPathM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%16s%16s%6s\n","No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%16s%16s%6s\n","----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* viConnectPath[] = { "VI_TO_DUT", "VI_TO_ABUS", "VI_LOOPBACK", "VI_DISCONNECTED" };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo] ];

                printf("%4d %-12s%-15s%6d%16s%16s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str() , siteNo, viConnectPath[actual[siteNo][pinNo]], viConnectPath[expected[siteNo][pinNo]],  result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_CONNECT_PATH expected, VIConnectPathM1D actual)
{
    return checkEqual(pins, VIConnectPathM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_EQUAL. Prints results in more readable form than CHECK_EQUAL. Returns true/false.
static bool checkEqual(PinML pins, VISwitchModeM1D expected, VISwitchModeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%16s%16s%6s\n","No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%16s%16s%6s\n","----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* viSwitchMode[] = { "VI_SWITCH_AUTO", "VI_SWITCH_HOT", };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo] ];

                printf("%4d %-12s%-15s%6d%16s%16s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str() , siteNo, viSwitchMode[actual[siteNo][pinNo]], viSwitchMode[expected[siteNo][pinNo]],  result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, UTL::VI_SWITCH_MODE expected, VISwitchModeM1D actual)
{
    return checkEqual(pins, VISwitchModeM1D(pins.GetNumPins(), expected), actual);
}


////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_EQUAL. Prints results in more readable form than CHECK_EQUAL. Returns true/false.
static bool checkEqual(PinML pins, VIGateStateM1D expected, VIGateStateM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%16s%16s%6s\n","No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%16s%16s%6s\n","----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* viGateState[] = { "VI_GATE_ON", "VI_GATE_OFF_LOZ", "VI_GATE_OFF_HIZ", };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo] ];

                printf("%4d %-12s%-15s%6d%16s%16s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str() , siteNo,  viGateState[actual[siteNo][pinNo]], viGateState[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_GATE_STATE expected, VIGateStateM1D actual)
{
    return checkEqual(pins, VIGateStateM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_EQUAL. Prints results in more readable form than CHECK_EQUAL. Returns true/false.
static bool checkEqual(PinML pins, VIConnectModeM1D expected, VIConnectModeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%18s%18s%6s\n","No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%18s%18s%6s\n","----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "VI_MODE_LOCAL", "VI_MODE_REMOTE", "VI_MODE_REMOTE_HIZ", "VI_MODE_VM", "VI_MODE_THROUGH" };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo] ];

                printf("%4d %-12s%-15s%6d%18s%18s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str() , siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_CONNECT_MODE expected, VIConnectModeM1D actual)
{
    return checkEqual(pins, VIConnectModeM1D(pins.GetNumPins(), expected), actual);
}

//////////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, VIConfigModeM1D expected, VIConfigModeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {

        printf("%4s %-12s%-15s%6s%18s%18s%6s\n","No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%18s%18s%6s\n","----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "VI_CONFIG_PULSED", "VI_CONFIG_CONTINUOUS"};

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo] ];

                printf("%4d %-12s%-15s%6d%18s%18s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str() , siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_CONFIG_MODE expected, VIConfigModeM1D actual)
{
    return checkEqual(pins, VIConfigModeM1D(pins.GetNumPins(), expected), actual);
}

//////////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, VIAccuracyM1D expected, VIAccuracyM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {

        printf("%4s %-12s%-15s%6s%18s%18s%6s\n","No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%18s%18s%6s\n","----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "VI_ACCURACY_HIGH", "VI_ACCURACY_LOW"};

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo] ];

                printf("%4d %-12s%-15s%6d%18s%18s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str() , siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_ACCURACY_MODE expected, VIAccuracyM1D actual)
{
    return checkEqual(pins, VIAccuracyM1D(pins.GetNumPins(), expected), actual);
}


//////////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, ConnectStateM1D expected, ConnectStateM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {

        printf("%4s %-12s%-15s%6s%18s%18s%6s\n","No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%18s%18s%6s\n","----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "CONNECT_OFF", "CONNECT_ON"};

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo] ];

                printf("%4d %-12s%-15s%6d%18s%18s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str() , siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, CONNECT_STATE expected, ConnectStateM1D actual)
{
    return checkEqual(pins, ConnectStateM1D(pins.GetNumPins(), expected), actual);
}

//////////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, VICompensationTypeM1D expected, VICompensationTypeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {

        printf("%4s %-12s%-15s%6s%24s%24s%6s\n","No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%24s%24s%6s\n","----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "VI_COMP_MIN_RISE_TIME", "VI_COMP_MIN_SETTLING_TIME", "VI_COMP_MIN_OVERSHOOT", "VI_COMP_MIN_RESISTANCE" };
                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo] ];

                printf("%4d %-12s%-15s%6d%24s%24s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str() , siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_COMPENSATION_TYPE expected, VICompensationTypeM1D actual)
{
    return checkEqual(pins, VICompensationTypeM1D(pins.GetNumPins(), expected), actual);
}


//////////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, VIFilterTypeM1D expected, VIFilterTypeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {

        printf("%4s %-12s%-15s%6s%18s%18s%6s\n","No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%18s%18s%6s\n","----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "VI_FILTER_BYPASS", "VI_FILTER_LOW_PASS" };
                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo] ];
                printf("%4d %-12s%-15s%6d%18s%18s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str() , siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_FILTER_TYPE expected, VIFilterTypeM1D actual)
{
    return checkEqual(pins, VIFilterTypeM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_EQUAL. Prints results in more readable form than CHECK_EQUAL. Returns true/false.
static bool checkEqual(MeasureMethodS expected, MeasureMethodS actual)
{
    bool pass = expected == actual;
    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%18s%18s%6s\n", "actual", "expected", "P/F");
        printf("%18s%18s%6s\n", "-------", "---------", "----");

        const char* passFail[] = { "*F*", " P " };
        const char* name[] = { "MEASURE_PARALLEL", "MEASURE_SERIAL"};

        const char* result = passFail[pass];

        printf("%18s%18s%6s\n", name[actual], name[expected], result);
    }
    return pass;
}

static bool checkEqual(UTL::MEASURE_METHOD expected, MeasureMethodS actual)
{
    return checkEqual(MeasureMethodS(expected),  actual);
}

}

//-----------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-----------------------------------------------------------------------------
#define VOLTAGE_EPSILON 0.5 // uncalibrated - 
//#define TRACE_MODE 0

//----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------
// Test the default status values
// Defaults are tested after test program load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
TEST(Defaults)
{
  DumpDebug0("Defaults");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  // test using pinlist
  PinML pins("pgAll");
  CHECK(pins.Valid());
  for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult)
    CHECK(pinsByGangMult[mult].Valid());

  // loops: 1st for POST_LOAD, 2nd for PROGRAM_START and 3rd for END_OF_TEST
  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
  for (int cnt = 0; cnt < 3; ++cnt) {
    // Config
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
    CHECK_EQUAL(PADPS1_MAX_VOLTAGE_LO, VI.GetConfigV(pins));
    for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult)
      CHECK_EQUAL(PADPS1_MAX_CURRENT_LO * mult, VI.GetConfigI(pinsByGangMult[mult]));

    // Connect
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pins));

    // Trigger
    // Not valid for Source
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));

    // Clamp
    for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult) {
      CHECK_EQUAL(PADPS1_CLAMPI_SRC_DEF * mult, VI.GetClampImax(pinsByGangMult[mult]));
      CHECK_EQUAL(PADPS1_CLAMPI_SINK_DEF * mult, VI.GetClampImin(pinsByGangMult[mult]));
    }

    // Force
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(PADPS1_FORCEV_DEF, VI.GetForceV(pins));
    CHECK_EQUAL(PADPS1_MAX_VOLTAGE_LO, VI.GetForceVRange(pins));
    CHECK_EQUAL(PADPS1_MIN_IRANGE, VI.GetForceI(pins)); //TODO correct def value?
    for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult)
      CHECK_EQUAL(PADPS1_MAX_IRANGE * mult, VI.GetForceIRange(pinsByGangMult[mult]));

    // Measure
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
    CHECK_EQUAL(PADPS1_MEASURE_AVGCOUNT_DEF, VI.GetSamplesAverageCount(pins));
    CHECK_EQUAL(PADPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins));
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
    CHECK_EQUAL(PADPS1_MEASURE_FILTER_FREQ_DEF, VI.GetMeasureFilterFrequency(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult)
      CHECK_EQUAL(PADPS1_MAX_IRANGE * mult, VI.GetMeasureIRange(pinsByGangMult[mult]));
    CHECK_EQUAL(PADPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(PADPS1_MAX_VOLTAGE_HI, VI.GetMeasureVRange(pins));

    // Ripple - none

    // Ammeter and Load Compensation
    for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult)
      CHECK_EQUAL(PADPS1_COMP_DEF * mult, VI.GetCompensationVCload(pinsByGangMult[mult]));
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
    FloatM1D timeT1, timeT2, gain;
    VI.GetBandwidthFactors(pins, timeT1, timeT2, gain);
    CHECK_EQUAL(PADPS1_COMP_DEF, timeT1);
    CHECK_EQUAL(PADPS1_COMP_DEF, timeT2);
    CHECK_EQUAL(PADPS1_COMP_DEF, gain);

    // Waveform - none

    // Transient Detect - none

    // Misc
    CHECK_EQUAL(1.0, VI.GetTimeout());
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
//    CHECK_EQUAL(FALSE, VI.GetAutoRailsState(pins));
    // TODO - Should compare values for GetRailVmax & GetRailVmin be dependent on adapterboard object pintype constraints
    CHECK_EQUAL(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins));
    CHECK_EQUAL(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins));
    CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
    CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins));

    // test again after sot and eot
    dvrMgr->ProcessEvent((!cnt) ? UTL_DRIVER_EVENT_PROGRAM_START : UTL_DRIVER_EVENT_END_OF_TEST);
  }
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  DumpDebug0("NoOp");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pgAll");
  PinML pinsG1("pgGang1");
  CHECK(pinsG1.Valid());

  // Config
  DumpDebug1("Config");
  VI.SetConfig(pinsG1, 0.1, 0.1, VI_CONFIG_PULSED); // 4th param is noop
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
  CHECK_EQUAL(PADPS1_MAX_VOLTAGE_LO, VI.GetConfigV(pins));
  for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult)
    CHECK_EQUAL(PADPS1_MAX_CURRENT_LO * mult, VI.GetConfigI(pinsByGangMult[mult]));

  // Measure
  DumpDebug1("Measure");
  VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 50e6);
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
  CHECK_EQUAL(PADPS1_MEASURE_FILTER_FREQ_DEF, VI.GetMeasureFilterFrequency(pins));
  VI.SetSamplesAverageCount(pins, UnsignedM1D(pins.GetNumPins(), 0)); // avg is noop
  CHECK_EQUAL(PADPS1_MEASURE_AVGCOUNT_DEF, VI.GetSamplesAverageCount(pins));
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 0.0, 1, 0.0001, 0); // avg is noop
  CHECK_EQUAL(PADPS1_MEASURE_AVGCOUNT_DEF, VI.GetSamplesAverageCount(pins));

  // Ripple - none

  // Ammeter and Load Compensation
  DumpDebug1("Compensation");
  VI.SetBandwidthFactors(pins, 1e9, PADPS1_COMP_DEF, PADPS1_COMP_DEF); // T1 is noop
  FloatM1D t1, t2, gain;
  VI.GetBandwidthFactors(pins, t1, t2, gain);
  CHECK_EQUAL(PADPS1_COMP_DEF, t1);
  CHECK_EQUAL(PADPS1_COMP_DEF, t2);
  CHECK_EQUAL(PADPS1_COMP_DEF, gain);
  VI.SetBandwidthV(pins, VI_COMP_MIN_RISE_TIME, PADPS1_COMP_DEF); // VI_COMP_MIN_RISE_TIME is noop
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
  VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, PADPS1_COMP_DEF); // VI_COMP_MIN_SETTLING_TIME is noop
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));

  // Waveform - none
  // Transient Detect - none

  // Miscellaneous
  DumpDebug1("Miscellaneous");
  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  enum { VIRailModeSize=3 };
  VI_RAILS_MODE const railModes[VIRailModeSize] = {VI_RAILS_POSITIVE, VI_RAILS_NEGATIVE, VI_RAILS_BALANCED};
  for (int idx(0); idx < VIRailModeSize; ++idx) {
    VI.SetRailsV(pins, PADPS1_RAILV_MAX_LO, PADPS1_RAILV_MIN_LO, railModes[idx]);
    CHECK_EQUAL(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins));
    CHECK_EQUAL(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins));
  }
  CHECK_EQUAL(false, VI.WaitForCharge(pins));
}

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
TEST(Constraints)
{
  DumpDebug0("Constraints");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  // test using pinlist
  PinML pins("pgAll");

  FloatS1D fmin, fmax;
  UnsignedS1D umin, umax;

  // Initialize - none

  // Config
  DumpDebug1("Config");
  VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
  CHECK_EQUAL(PADPS1_MAX_VOLTAGE_HI, fmax);
  CHECK_EQUAL(PADPS1_MIN_VOLTAGE_HI, fmin);

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
  CHECK_EQUAL(PADPS1_CONFIGI_MAX, fmax);
  CHECK_EQUAL(PADPS1_CONFIGI_MIN, fmin);

  // Connect - none

  // Trigger - none

  // Clamps
  DumpDebug1("Clamps");
  for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult) {
    VI.GetConstraints(pinsByGangMult[mult], VI_CONSTR_ICLAMP_MIN, fmax, fmin);
    CHECK_EQUAL(PADPS1_CLAMPI_SINK_MIN * mult, fmin);
    CHECK_EQUAL(PADPS1_CLAMPI_SINK_MAX * mult, fmax);
    VI.GetConstraints(pinsByGangMult[mult], VI_CONSTR_ICLAMP_MAX, fmax, fmin);
    CHECK_EQUAL(PADPS1_CLAMPI_SRC_MIN * mult, fmin);
    CHECK_EQUAL(PADPS1_CLAMPI_SRC_MAX * mult, fmax);
  }
  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(PADPS1_CLAMPV_MIN_MIN, fmin);
  CHECK_EQUAL(PADPS1_CLAMPV_MIN_MAX, fmax);
  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(PADPS1_CLAMPV_MAX_MIN, fmin);
  CHECK_EQUAL(PADPS1_CLAMPV_MAX_MAX, fmax);

  // Force
  DumpDebug1("Force");
  VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
  CHECK_EQUAL(PADPS1_MIN_VOLTAGE_HI, fmin);
  CHECK_EQUAL(PADPS1_MAX_VOLTAGE_HI, fmax);
  for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult) {
    VI.GetConstraints(pinsByGangMult[mult], VI_CONSTR_IFORCE, fmax, fmin);
    CHECK_EQUAL(-PADPS1_MAX_IRANGE * mult, fmin);
    CHECK_EQUAL(PADPS1_MAX_IRANGE * mult, fmax);
  }

  // Measure
  DumpDebug1("Measure");
  VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
  CHECK_EQUAL(PADPS1_MIN_VOLTAGE_HI, fmin);
  CHECK_EQUAL(PADPS1_MAX_VOLTAGE_HI, fmax);
  for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult) {
    VI.GetConstraints(pinsByGangMult[mult], VI_CONSTR_IMEASURE, fmax, fmin);
    CHECK_EQUAL(-PADPS1_MAX_IRANGE * mult, fmin);
    CHECK_EQUAL(PADPS1_MAX_IRANGE * mult, fmax);
  }
  VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, umax, umin);
  CHECK_EQUAL(PADPS1_MEASURE_SAMPLES_MIN, umin);
  CHECK_EQUAL(PADPS1_MEASURE_SAMPLES_MAX, umax);
  VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
  CHECK_EQUAL(PADPS1_MEASURE_SAMPLE_PERIOD_MIN, fmin);
  CHECK_EQUAL(PADPS1_MEASURE_SAMPLE_PERIOD_MAX, fmax);

  // Ripple - none

  // Ammeter and Load Compensation
  DumpDebug1("Ammeter and Load Compensation");
  VI.GetConstraints(pins, VI_CONSTR_COMP_T1, fmax, fmin);
  CHECK_EQUAL(PADPS1_COMP_MIN, fmin);
  CHECK_EQUAL(PADPS1_COMP_MAX, fmax);
  VI.GetConstraints(pins, VI_CONSTR_COMP_T2, fmax, fmin);
  CHECK_EQUAL(PADPS1_COMP_MIN, fmin);
  CHECK_EQUAL(PADPS1_COMP_MAX, fmax);
  VI.GetConstraints(pins, VI_CONSTR_COMP_GAIN, fmax, fmin);
  CHECK_EQUAL(PADPS1_COMP_MIN, fmin);
  CHECK_EQUAL(PADPS1_COMP_MAX, fmax);
  VI.GetConstraints(pins, VI_CONSTR_CLOAD, fmax, fmin);
  CHECK_EQUAL(PADPS1_COMP_MIN, fmin);
  CHECK_EQUAL(PADPS1_COMP_MAX, fmax);

  // Waveform - none
  // Transient Detect - none
  // Miscellaneous - none
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// Running viDPS1EUT.ut generate the error. Error gold file is copy of it.
// to generate EUT.err gold files
//   setenv LTX_UT_ERROR_HANDLER Learn
#ifdef TEST_NegativeTestsUnsupported
TEST(NegativeTestsUnsupported)
{
    DumpDebug0("NegativeTestsUnsupported");
    PinML pins("pgAll");  // run with non ganged

    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    if (0)
    {
        // no negative tests for dac/switch busy during init since unlikely scenario on hw
    }

    ////////////////////////////////////////////////////////////////////////////
    // Config - none
    if (0)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    // Connect
    if (1)
    {
        DumpDebug1("Connect");

        NEGATIVE(VI.ConnectMS(pins));
        NEGATIVE(VI.DisconnectMS(pins));
        { std::vector<VI_CONNECT_MS_MODE> const values{VI_CONNECT_MS_HS, VI_CONNECT_MS_LS, VI_CONNECT_MS_BOTH};
          for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
            NEGATIVE(VI.ConnectMS(pins, *itr));
        }
        CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetConnectMSMode(pins));
        CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetMSState(pins));

        { std::vector<VI_GATE_MODE> const values{VI_GATE_AUTO_OFF, VI_GATE_NO_AUTO_OFF, VI_GATE_TRIGGERED};
          for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
            NEGATIVE(VI.SetGateMode(pins, *itr));
        }
        CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetGateMode(pins));

        NEGATIVE(VI.SetGateTime(pins, 0.0));
        CHECK_EQUAL(UTL_VOID_VALUE, VI.GetGateTime(pins));

        { std::vector<VI_GUARD_MODE> const values{VI_GUARD_FLOATING, VI_GUARD_GROUNDED, VI_GUARD_DRIVEN};
          for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
            NEGATIVE(VI.SetGuardDisconnectMode(pins, *itr));
        }
        CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetGuardDisconnectMode(pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Trigger
    if (1)
    {
        DumpDebug1("Trigger");

        // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
        UnitTestSetupObjects setupObjects("MySyncTable");
        CHECK(setupObjects.Valid());

        std::vector<VI_TRIGGER_TYPE> const values{VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE};
        for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
          NEGATIVE(VI.ConnectSourceTrigger(pins, *itr, "Sync0"));
          NEGATIVE(VI.DisconnectSourceTrigger(pins, *itr));
          CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetSourceTriggerConnectState(pins, *itr));
          CHECK_EQUAL("", VI.GetSourceTriggerSyncRef(pins, *itr));
        }
        VI.SetMeasureTriggerDelay(pins, FloatS(UTL_VOID));
        CHECK_EQUAL(UTL_VOID_VALUE, VI.GetMeasureTriggerDelay(pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Clamps - none
    if (0)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    // Force - none
    if (0)
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    if (1)
    {
        DumpDebug1("Measure");

        FloatM1D resultM1D;
        FloatM2D resultM2D;

        NEGATIVE(VI.MeasureVdiffAverage(pins, UTL_VOID, resultM1D, resultM1D));
        NEGATIVE(VI.MeasureVdiffSamples(pins, UTL_VOID, resultM2D, resultM2D));

        std::vector<VI_MEASURE_TYPE> const ivalues{ VI_MEASURE_I, VI_MEASURE_V, VI_MEASURE_VDIFF, VI_MEASURE_V_I, VI_MEASURE_RAIL_MAX, VI_MEASURE_RAIL_MIN, VI_MEASURE_MS_HS, VI_MEASURE_MS_LS, VI_MEASURE_VCHARGE, VI_MEASURE_GROUND, VI_MEASURE_THEVENIN, VI_MEASURE_MS_DIFF };
        std::vector<VI_MEASURE_MODE> const jvalues{ VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };

        double range = -100.0;
        unsigned samples = 0;
        double period = -1.0;
        for (auto itr(ivalues.begin()), iEnd(ivalues.end()); itr != iEnd; ++itr)
          for (auto jtr(jvalues.begin()), jEnd(jvalues.end()); jtr != jEnd; ++jtr) {
            NEGATIVE(VI.StartMeasureDiff(pins, UTL_VOID, *itr, *jtr));
            NEGATIVE(VI.StartMeasureDiff(pins, UTL_VOID, *itr, *jtr, range, samples, period));
            NEGATIVE(VI.StartMeasureDiff(pins, UTL_VOID, *itr, *jtr, range, samples, period, samples));
          }
    }

    ////////////////////////////////////////////////////////////////////////////
    //Ripple
    if (1)
    {
        DumpDebug1("Ripple");

        std::vector<VI_RIPPLE_CONNECT_PATH> const ivalues{ VI_RIPPLE_TO_DUT, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_TO_ABUS, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_SOURCE, VI_RIPPLE_DISCONNECTED };
        std::vector<VI_RIPPLE_MODE> const jvalues{ VI_RIPPLE_NONINVERTED, VI_RIPPLE_INVERTED };
        for (auto itr(ivalues.begin()), iEnd(ivalues.end()); itr != iEnd; ++itr)
          for (auto jtr(jvalues.begin()), jEnd(jvalues.end()); jtr != jEnd; ++jtr) {
            NEGATIVE(VI.ConnectRipple(pins, *itr, *jtr));
          }

        NEGATIVE(VI.DisconnectRipple(pins));
        CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetRippleConnectPath(pins));
        CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetRippleMode(pins));
        NEGATIVE(VI.SetRippleGain(pins, 0.0));
        CHECK_EQUAL(UTL_VOID_VALUE, VI.GetRippleGain(pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Ammeter and Load Compensation
    if (1)
    {
        DumpDebug1("Ammeter and Load Compensation");

        NEGATIVE(VI.SetAmmeterCompensation(pins, false));
        CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetAmmeterCompensationState(pins));
        NEGATIVE(VI.SetBandwidth(pins, 0.0));
        CHECK_EQUAL(UTL_VOID_VALUE, VI.GetBandwidth(pins));
    }


    ////////////////////////////////////////////////////////////////////////////
    // Waveform
    if (1)
    {
        DumpDebug1("Waveform");

        VI.DefineWaveform("dummy", pins);  // This API does not generate an error, it sets up a condition for testing the other waveform API's

        { std::vector<VI_FORCE_TYPE> const values{ VI_FORCE_V, VI_FORCE_I, VI_FORCE_R };
          for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
            NEGATIVE(VI.DefineWaveform("dummy", pins, *itr));
            NEGATIVE(VI.DefineRampWaveform("dummy", pins, 0.0, 0.0, 0, *itr));
            NEGATIVE(VI.DefineSineWaveform("dummy", pins, 0.0, 0.0, 0.0, 0.0, 0, *itr));
            NEGATIVE(VI.DefineTriangleWaveform("dummy", pins, 0.0, 0.0, 0, *itr));
          }
        }

        NEGATIVE(VI.DefineRampWaveform("dummy", pins, 0.0, 0.0, 0));
        NEGATIVE(VI.DefineSineWaveform("dummy", pins, 0.0, 0.0, 0.0, 0.0, 0));
        NEGATIVE(VI.DefineTriangleWaveform("dummy", pins, 0.0, 0.0, 0));
        NEGATIVE(VI.GetWaveformType(""));
        NEGATIVE(VI.GetWaveformForceType(""));
        NEGATIVE(VI.GetRampWaveformStartLevel(""));
        NEGATIVE(VI.GetRampWaveformStopLevel(""));
        NEGATIVE(VI.GetSineWaveformAmplitude(""));
        NEGATIVE(VI.GetSineWaveformFrequency(""));
        NEGATIVE(VI.GetSineWaveformOffset(""));
        NEGATIVE(VI.GetSineWaveformPhase(""));
        NEGATIVE(VI.GetTriangleWaveformPeakLevel(""));
        NEGATIVE(VI.GetTriangleWaveformStartLevel(""));
        NEGATIVE(VI.SetWaveformLoopCount("", 0));
        NEGATIVE(VI.GetWaveformLoopCount(""));
        NEGATIVE(VI.SetWaveformRange("", 0.0));
        NEGATIVE(VI.GetWaveformRange("", pins));
        NEGATIVE(VI.SetWaveformSampleRate("", 0.0));
        NEGATIVE(VI.GetWaveformSampleRate("", pins));
        NEGATIVE(VI.GetWaveformSamples(""));
        NEGATIVE(VI.LoadWaveform(""));
        NEGATIVE(VI.LoadWaveform("", FloatM1D()));
        NEGATIVE(VI.SelectWaveform("", pins));
        NEGATIVE(VI.SelectWaveform("", pins, 0, 0));
        NEGATIVE(VI.PrepareWaveform());
        NEGATIVE(VI.StartWaveform(pins));
        NEGATIVE(VI.StopWaveform(pins));
        NEGATIVE(VI.DeleteWaveform(""));
        NEGATIVE(VI.DeleteAllWaveforms());
        // VI.GetWaveformNames(pins[0]);
    }


    ////////////////////////////////////////////////////////////////////////////
    // Transient Detect
    if (1)
    {
        DumpDebug1("Transient Detect");

        VI.EnableTransientDetect(pins);
        VI.DisableTransientDetect(pins);
        CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetTransientEnable(pins));
        CHECK_EQUAL(UTL_VOID_VALUE, VI.GetTransientHighLimit(pins));
        CHECK_EQUAL(UTL_VOID_VALUE, VI.GetTransientLowLimit(pins));
        CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetTransientMode(pins));
        CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetTransientType(pins));
        VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 6.0, 0.0);
    }


    ////////////////////////////////////////////////////////////////////////////
    // Miscellaneous
    if (1)
    {
        DumpDebug1("Miscellaneous");

        NEGATIVE(VI.SetChargeWaitThreshold(pins, 0.0));
        CHECK_EQUAL(UTL_VOID_VALUE, VI.GetChargeWaitThreshold(pins));
        CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetRailsMode(pins));

        std::vector<VI_SOURCE_TYPE> const values{VI_SOURCE_VIS, VI_SOURCE_PAS, VI_SOURCE_LOAD_CONTINUITY, VI_SOURCE_LOAD_LEAKAGE};
        for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr)
          NEGATIVE(VI.SetSource(pins, *itr));
        CHECK_EQUAL(static_cast<int>(UTL_VOID_VALUE), VI.GetSource(pins));
    }

  // SYS.Connect
  DumpDebug1("SYS.Connect");
  PinML pin1("pin1");
  PinML pin2("pin2");
  NEGATIVE(SYS.Connect(pin1, SYS_PATH_DUT, SYS_VI_MODE_LOCAL, pin2, SYS_PATH_RIPPLE, SYS_VI_MODE_LOCAL));
  NEGATIVE(SYS.Connect(pin1, SYS_PATH_LOCAL, SYS_VI_MODE_LOCAL, pin2, SYS_PATH_LOCAL, SYS_VI_MODE_LOCAL));

  // interleave DMM modes to avoid hitting "Invalid DVM to DVM connection"
  {SYS_CONNECT_MODE sysConnectMode[] = { SYS_DSP_MODE_SE, SYS_DSP_MODE_SE_SHORTED, SYS_DSP_MODE_DIFF, SYS_DSP_MODE_DIFF_SHORTED, SYS_DSP_MODE_DIFF_AC, SYS_DSP_MODE_DIFF_AC_SHORTED, SYS_DSP_MODE_PSEUDO_DIFF, SYS_VI_MODE_SE, SYS_DMM_MODE_MEASURE_V, SYS_VI_MODE_DIFF, SYS_DMM_MODE_MEASURE_I, SYS_DIGITAL_MODE_SE_SHORTED, SYS_DMM_MODE_MEASURE_R2W, SYS_MODE_ABUS, SYS_DMM_MODE_MEASURE_R4W, SYS_DIGITAL_MODE_LOCAL };
  for (int idx(sizeof(sysConnectMode) / sizeof(sysConnectMode[0])-1); idx>=0; idx-=2)
    NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, sysConnectMode[idx], pin2, SYS_PATH_INSTRUMENT, sysConnectMode[(idx<1) ? SYS_VI_MODE_LOCAL : (idx-1)]));
  }
  PinML pin3("pin3");
  PinML pin4("pin4");
  {SYS_CONNECT_MODE sysConnectMode[] = { SYS_VI_MODE_REMOTE, SYS_VI_MODE_REMOTE_HIZ, SYS_VI_MODE_VM, SYS_VI_MODE_SE };
  for (int idx(sizeof(sysConnectMode) / sizeof(sysConnectMode[0])-1); idx>=0; idx-=2)
    NEGATIVE(SYS.Connect(pin3, SYS_PATH_INSTRUMENT, sysConnectMode[idx], pin4, SYS_PATH_INSTRUMENT, sysConnectMode[(idx<1) ? SYS_VI_MODE_LOCAL : (idx-1)]));
  }
}
#endif


#if 1
TEST (Initialize)
{
    DumpDebug0("Initialize");

    PinML pin1("pin1");
    CHECK(pin1.Valid());
    PinML pin2("pin2");
    CHECK(pin2.Valid());
    PinML pin3("pgGang2");
    CHECK(pin3.Valid());

    PinML dynamicGangGroup(pin1 + pin2);
    CHECK(dynamicGangGroup.Valid());

    PinML pins("pgAll");
    CHECK(pins.Valid());

    // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK(setupObjects.Valid());

    Sites savedSites = ActiveSites;
//    RunTime.SetActiveSites(Sites(SITE_1));

    ////////////////////////////////////////////////////////////////////////////
    // Dynamic ganging
    if (1)
    {
        int caseNo = 0;
        for (int caseNo = 0; caseNo < 1; caseNo++)
        {
            PinML gang1 = pin1 + pin2;
            PinML gang2 = pin3;
            PinML masters1;
            PinML masters2;

            VI.Gate(dynamicGangGroup, VI_GATE_OFF_LOZ);
            VI.Disconnect(dynamicGangGroup);
            VI.SetConfigIndependent(dynamicGangGroup);

            switch (caseNo)
            {
                default:
                    case 0:
                    // no ganging
                    dprintf("\n-- pin1 + pin2 + (pin3)     --------------------------------------------------------\n", caseNo);
                    masters1 = pin1 + pin2;
                    masters2 = pin3;
                    break;

                case 1:
                    // dynamic ganging: (pin1+pin2), pin3, pin4
                    dprintf("\n-- (pin1+pin2), (pin2)      --------------------------------------------------------\n", caseNo);
                    VI.SetConfig(pin1, 8.0, 4.0);
                    masters2 = pin1+pin3;
                    break;
            }

            //mess all related to initialize properties
            {
                PinML pins = masters1+masters2;
                VERBOSE(VI.SetSwitchMode(pins,VI_SWITCH_HOT));
                VERBOSE(VI.SetClampsI (gang1, PADPS1_CLAMPI_SRC_MAX * 1/3, PADPS1_CLAMPI_SINK_MIN * 1/3));
                VERBOSE(VI.SetClampsI (gang2, PADPS1_CLAMPI_SRC_MAX * 2/3, PADPS1_CLAMPI_SINK_MIN * 2/3));
                VERBOSE(VI.SetClampsV (pins, PADPS1_CLAMPV_MAX_DEF/3, PADPS1_CLAMPV_MIN_MIN/3));
                VERBOSE(VI.ForceV (pins, 0.01));
                VERBOSE(VI.ForceI (pins, 0.01));
                VERBOSE(VI.SetBandwidthV (pins, VI_COMP_MIN_SETTLING_TIME, 20e-9));
                VERBOSE(VI.SetBandwidthFactors (pins, 1.1, 0.0, PADPS1_COMP_MAX));
                VERBOSE(VI.SetMeasureVRange (pins,12));
                VERBOSE(VI.SetMeasureSamples(pins,7));
                VERBOSE(VI.SetMeasureFilter(pins,VI_FILTER_LOW_PASS,0));
                VERBOSE(VI.SetInvalidMeasureValue(pins,NAN));
                VERBOSE(VI.SetAccuracy(pins,VI_ACCURACY_LOW));
                VERBOSE(VI.SetMeasureDelay(pins,PADPS1_MEASURE_SAMPLE_PERIOD_MIN*2));
                VERBOSE(VI.ConnectDZ(pins, VI_MODE_LOCAL));
                VERBOSE(VI.SetMeasureMethod(MEASURE_SERIAL));
                VERBOSE(VI.SetTimeout(2.0));
                VERBOSE(VI.Connect(pins,VI_TO_DUT,VI_MODE_REMOTE));
                VERBOSE(VI.Gate(pins, VI_GATE_ON));
            }

            VI.Initialize(masters1+masters2);

            //verify
            {
                PinML pins = masters1+masters2;
                //    * Configuration - independent
                VERBOSE_CHECK(checkClose(pins, 8.0, VI.GetConfigV (pins),1e-9));
                VERBOSE_CHECK(checkClose(gang1, 2.0, VI.GetConfigI (gang1),1e-9));
                VERBOSE_CHECK(checkClose(gang2, 4.0, VI.GetConfigI (gang2),1e-9));
                // U  * Source selection (HDVI only) - VI_SOURCE_VIS
                //    * Configuration mode - VI_CONFIG_PULSED for pulse power supplies, otherwise VI_CONFIG_CONTINUOUS
                VERBOSE_CHECK(checkEqual(pins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins)));
                // U  * Rails range - minimum, balanced
                //    * Connect path - VI_DISCONNECTED
                VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
                // U  * Guard disconnect mode - VI_GUARD_FLOATING
                //    * Switch mode - VI_SWITCH_AUTO
                VERBOSE_CHECK(checkEqual(pins, VI_SWITCH_AUTO, VI.GetSwitchMode(pins)));
                // U  * Measure sense state - CONNECT_OFF
                // U  * Gate state - VI_GATE_OFF_LOZ
                VERBOSE_CHECK(checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
                // U  * Gate mode - VI_GATE_NO_AUTO_OFF
                // U   * Gate time - 0sec
                //    * Trigger connection - disconnected
                VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START)));
                VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP)));
                CHECK(VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START)=="");
                CHECK(VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP)=="");
                //    * Voltage and current clamps - maximum open
                VERBOSE_CHECK(checkClose(gang1, PADPS1_CLAMPI_SINK_MIN * 1, VI.GetClampImin(gang1), 1e-9));
                VERBOSE_CHECK(checkClose(gang1, PADPS1_CLAMPI_SRC_MAX * 1, VI.GetClampImax(gang1), 1e-9));
                VERBOSE_CHECK(checkClose(gang2, PADPS1_CLAMPI_SINK_MIN * 2, VI.GetClampImin(gang2), 1e-9));
                VERBOSE_CHECK(checkClose(gang2, PADPS1_CLAMPI_SRC_MAX * 2, VI.GetClampImax(gang2), 1e-9));

                VERBOSE_CHECK(checkClose(pins, PADPS1_CLAMPV_MIN_MIN, VI.GetClampVmin(pins), 1e-9));
                VERBOSE_CHECK(checkClose(pins, PADPS1_CLAMPV_MAX_DEF, VI.GetClampVmax(pins), 1e-9));
                //    * Force value - 0A or 0V (if there is no force current capability) in the minimum range
                VERBOSE_CHECK(checkClose(pins, 0, VI.GetForceV(pins), 1e-9));
                VERBOSE_CHECK(checkClose(pins, 0, VI.GetForceI(pins), 1e-9));
                VERBOSE_CHECK(checkEqual(pins, PADPS1_MAX_VOLTAGE_LO, VI.GetForceVRange(pins)));
                //    * Bandwidth - as specified in Package Tool; minimum overshoot otherwise

                VERBOSE_CHECK(checkEqual(pins, VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins)));
                FloatM1D timeT1, timeT2, gain;
                VERBOSE(VI.GetBandwidthFactors(pins, timeT1, timeT2, gain));
                VERBOSE_CHECK(checkEqual(pins, PADPS1_COMP_DEF, timeT1));
                VERBOSE_CHECK(checkEqual(pins, PADPS1_COMP_DEF, timeT2));
                VERBOSE_CHECK(checkEqual(pins, PADPS1_COMP_DEF, gain));
                //    * Load capacitance - as specified in Package Tool; 0F otherwise
                VERBOSE_CHECK(checkEqual(pins, PADPS1_COMP_DEF, VI.GetCompensationVCload(pins)));
                // U  * Ammeter compensation - disconnected
                // U  * Ripple connect path (if applicable) -
                // U  * Ripple gain (if applicable) - maximum
                // U  * Ripple mode (if applicable) - VI_RIPPLE_NONINVERTED, for QFVI - VI_RIPPLE_INVERTED
                //    * Measure range - maximum open
                VERBOSE_CHECK(checkEqual(pins, PADPS1_MAX_VRANGE, VI.GetMeasureVRange (pins)));
                VERBOSE_CHECK(checkEqual(gang1, PADPS1_MAX_IRANGE *1, VI.GetMeasureIRange (gang1)));
                VERBOSE_CHECK(checkEqual(gang2, PADPS1_MAX_IRANGE *2, VI.GetMeasureIRange (gang2)));
                //    * Number of measure samples - 1
                VERBOSE_CHECK(checkEqual(pins, 1, VI.GetMeasureSamples(pins)));
                //    * Inter-sample measure delay - minimum constraint value
                //    * Measure filter mode - VI_FILTER_BYPASS, for QFVI - VI_FILTER_LOW_PASS
                VERBOSE_CHECK(checkEqual(pins, VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins)));
                //    * Invalid measure value - UTL_FAIL_VALUE
                VERBOSE_CHECK(checkClose(pins, UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1e-9));
                //    * Accuracy mode - VI_ACCURACY_HIGH
                VERBOSE_CHECK(checkEqual(pins, VI_ACCURACY_HIGH, VI.GetAccuracy(pins)));
                //    * Alarm status - cleared
                VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));
                //    * MeasureDelay - 0sec
                VERBOSE_CHECK(checkClose(pins, PADPS1_MEASURE_SAMPLE_PERIOD_MIN, VI.GetMeasureDelay(pins), 1e-9));
                //    * Low sense connection - VI_MODE_REMOTE
                VERBOSE_CHECK(checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectDZMode(pins)));
                //    * MeasureMethod - MEASURE_PARALLEL
                VERBOSE_CHECK(checkEqual(MEASURE_PARALLEL, VI.GetMeasureMethod()));
                //    * Timeout - 1s
                VERBOSE_CHECK(checkClose(1.0, VI.GetTimeout(),1e-9));
            }
        }
    }

    RunTime.SetActiveSites(ActiveSites);

    ////////////////////////////////////////////////////////////////////////////
    // Restore defaults, Cleanup
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.SetConfigIndependent(dynamicGangGroup);
}
#endif


#ifdef Test_InitializeMeasure
TEST (InitializeMeasure)
{
    DumpDebug0("InitializeMeasure");

    PinML pin1("pin1");
    PinML pin2("pin2");
    PinML pin3("pin3");
    PinML pin4("pin4");
    PinML dynamicGang(pin1+pin2+pin3+pin4);

    PinML pgGang1("pgGang1");
    PinML pgGang2("pgGang2");
    PinML pinGang3("pinGang3");
    PinML pinGang4("pinGang4");
    PinML pins(pgGang1+pgGang2+pinGang3+pinGang4);

    CHECK(pin1.Valid());
    CHECK(pin2.Valid());
    CHECK(pin3.Valid());
    CHECK(pin4.Valid());
    CHECK(dynamicGang.Valid());

    CHECK(pgGang1.Valid());
    CHECK(pgGang2.Valid());
    CHECK(pinGang3.Valid());
    CHECK(pinGang4.Valid());
    CHECK(pins.Valid());


    ////////////////////////////////////////////////////////////////////////////
    // Save
    FloatM1D defaultForceV = VI.GetForceV(pins);
    FloatM1D defaultForceVRange = VI.GetForceVRange(pins);
    FloatM1D defaultMeasIRange = VI.GetMeasureIRange(pins);
    FloatM1D defaultClampImin = VI.GetClampImin(pins);
    FloatM1D defaultClampImax = VI.GetClampImax(pins);
    int numPins = pins.GetNumPins();


    Sites savedSites = ActiveSites;
    //RunTime.SetActiveSites(Sites(SITE_1));

    ////////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {
        for (int caseNo = 0; caseNo < 6; caseNo++)
        {
            PinML masterPins1;  // no ganged
            PinML masterPins2;  // 2 ganged pins
            PinML masterPins3;  // 3 ganged pins
            PinML masterPins4;  // 4 ganged pins

            PinML slavePins1;
            PinML slavePins2;
            PinML slavePins3;
            PinML slavePins4;

            PinML masterPins;
            PinML slavePins;

            VI.Gate(dynamicGang, VI_GATE_OFF_LOZ);
            VI.Disconnect(dynamicGang);
            VI.SetConfigIndependent(dynamicGang);
            VI.Disconnect(dynamicGang);

            switch (caseNo)
            {
                case 0:
                    masterPins1 = pgGang1;
                    // static ganging
                    masterPins2 = pgGang2;
                    masterPins3 = pinGang3;
                    masterPins4 = pinGang4;
                    break;

                case 1:
                    // dynamic ganging: (pin1+pin2), pin3, pin4
                    VI.SetConfig(pin1, 8.0, 4.0);
                    masterPins1 = pin3+pin4;
                    masterPins2 = pin1;
                    slavePins2  = pin2;
                    VI.ClearMeasurements(masterPins2);
                    break;

                case 2:
                    // dynamic ganging: (pin1+pin2+pin3), pin4
                    VI.SetConfig(pin1, 8.0, 6.0);
                    masterPins1 = pin4;
                    masterPins3 = pin1;
                    slavePins3 = pin2+pin3;
                    break;

                case 3:
                    // dynamic ganging: (pin1+pin2+pin3+pin4)
                    VI.SetConfig(pin1, 8.0, 8.0);
                    masterPins4 = pin1;
                    slavePins4  = pin2+pin3+pin4;
                    break;

                case 4:
                    // dynamic ganging: pin1, pin2, (pin3+pin4)
                    VI.SetConfig(pin3, 8.0, 4.0);
                    masterPins1 = pin1+pin2;
                    masterPins2 = pin3;
                    slavePins2 = pin4;
                    break;

                case 5:
                    // dynamic ganging: (pin1+pin2) and  (pin3+pin4)
                    VI.SetConfig(pin3, 8.0, 4.0);
                    VI.SetConfig(pin1, 8.0, 4.0);
                    masterPins2 = pin1+pin3;
                    slavePins2 = pin2+pin4;
                    break;

                default:
                    continue;
            }

            masterPins = masterPins1 + masterPins2 + masterPins3 + masterPins4;
            slavePins  = slavePins1  + slavePins2  + slavePins3 + slavePins4;

            // VI.InitializeMeasure
            if (1)
            {
                ////////////////////////////////////////////////////////////////
                // Initialize and check properties
                if (caseNo == 0)
                { // no dynamic ganging
                    VI.InitializeMeasure(masterPins);
                    CHECK(checkEqual(MEASURE_PARALLEL, VI.GetMeasureMethod()));
                    CHECK(checkClose(pins, UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1e-9));
                    CHECK(checkClose(pins, PADPS1_MEASURE_SAMPLE_PERIOD_MIN, VI.GetMeasureDelay(pins), 1e-9));
                    CHECK(checkEqual(pins, 1, VI.GetMeasureSamples(pins)));

                    CHECK(checkClose(masterPins1, 1 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(masterPins1), 1e-9));
                    CHECK(checkClose(masterPins2, 2 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(masterPins2), 1e-9));
                    CHECK(checkClose(masterPins3, 3 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(masterPins3), 1e-9));
                    CHECK(checkClose(masterPins4, 4 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(masterPins4), 1e-9));

                    CHECK(checkClose(slavePins1, 1 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(slavePins1), 1e-9));
                    CHECK(checkClose(slavePins2, 2 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(slavePins2), 1e-9));
                    CHECK(checkClose(slavePins3, 3 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(slavePins3), 1e-9));
                    CHECK(checkClose(slavePins4, 4 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(slavePins4), 1e-9));

                    CHECK(checkClose(pins, PADPS1_MAX_VOLTAGE_HI, VI.GetMeasureVRange(pins), 1e-9));
                }

                ////////////////////////////////////////////////////////////////
                // Change all of related properties
                {
                    VI.SetInvalidMeasureValue(masterPins, 999);
                    VI.SetMeasureDelay(masterPins, 0.1);
                    VI.ForceV(masterPins,0);
                    VI.SetMeasureIRange(masterPins, 50.0e-6);
                    VI.SetMeasureVRange(masterPins, 2.15);
                    VI.SetMeasureSamples(masterPins, 55);

                    CHECK(checkClose(masterPins, 999, VI.GetInvalidMeasureValue(masterPins), 1e-9));
                    CHECK(checkClose(masterPins, 0.1, VI.GetMeasureDelay(masterPins), 1e-9));
                    CHECK(checkEqual(masterPins, 55, VI.GetMeasureSamples(masterPins)));
                    CHECK(checkEqual(masterPins, 4.0, VI.GetMeasureVRange(masterPins)));

                    if (0) //fail
                        CHECK(checkClose(slavePins, 999, VI.GetInvalidMeasureValue(slavePins), 1e-9));
                    CHECK(checkClose(slavePins, 0.1, VI.GetMeasureDelay(slavePins), 1e-9));
                    CHECK(checkEqual(slavePins, 55, VI.GetMeasureSamples(slavePins)));

                    CHECK(checkClose(masterPins1, 2 * 50.0e-6, VI.GetMeasureIRange(masterPins1), 1e-9));
                    CHECK(checkClose(masterPins2, 4 * 50.0e-6, VI.GetMeasureIRange(masterPins2), 1e-9));
                    CHECK(checkClose(masterPins3, 6 * 50.0e-6, VI.GetMeasureIRange(masterPins3), 1e-9));
                    CHECK(checkClose(masterPins4, 8 * 50.0e-6, VI.GetMeasureIRange(masterPins4), 1e-9));

                    CHECK(checkClose(slavePins1, 2 * 50.0e-6, VI.GetMeasureIRange(slavePins1), 1e-9));
                    CHECK(checkClose(slavePins2, 4 * 50.0e-6, VI.GetMeasureIRange(slavePins2), 1e-9));
                    CHECK(checkClose(slavePins3, 6 * 50.0e-6, VI.GetMeasureIRange(slavePins3), 1e-9));
                    CHECK(checkClose(slavePins4, 8 * 50.0e-6, VI.GetMeasureIRange(slavePins4), 1e-9));
                }

                ////////////////////////////////////////////////////////////////
                // Initialize and check again
                {
                    VI.InitializeMeasure(masterPins);
                    CHECK(checkEqual(MEASURE_PARALLEL, VI.GetMeasureMethod()));
                    CHECK(checkClose(masterPins, UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(masterPins), 1e-9));
                    CHECK(checkClose(masterPins, PADPS1_MEASURE_SAMPLE_PERIOD_MIN, VI.GetMeasureDelay(masterPins), 1e-9));
                    CHECK(checkEqual(masterPins, 1, VI.GetMeasureSamples(masterPins)));
                    CHECK(checkClose(masterPins1, 1 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(masterPins1), 1e-9));
                    CHECK(checkClose(masterPins2, 2 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(masterPins2), 1e-9));
                    CHECK(checkClose(masterPins3, 3 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(masterPins3), 1e-9));
                    CHECK(checkClose(masterPins4, 4 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(masterPins4), 1e-9));
                    CHECK(checkClose(masterPins, PADPS1_MAX_VOLTAGE_HI, VI.GetMeasureVRange(masterPins), 1e-9));

                    CHECK(checkClose(slavePins, UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(slavePins), 1e-9));
                    CHECK(checkClose(slavePins, PADPS1_MEASURE_SAMPLE_PERIOD_MIN, VI.GetMeasureDelay(slavePins), 1e-9));
                    CHECK(checkEqual(slavePins, 1, VI.GetMeasureSamples(slavePins)));
                    CHECK(checkClose(slavePins1, 1 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(slavePins1), 1e-9));
                    CHECK(checkClose(slavePins2, 2 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(slavePins2), 1e-9));
                    CHECK(checkClose(slavePins3, 3 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(slavePins3), 1e-9));
                    CHECK(checkClose(slavePins4, 4 * PADPS1_MAX_IRANGE, VI.GetMeasureIRange(slavePins4), 1e-9));

                    CHECK(checkClose(slavePins, PADPS1_MAX_VOLTAGE_HI, VI.GetMeasureVRange(slavePins), 1e-9));
                }

            }
        }
    }

    RunTime.SetActiveSites(ActiveSites);
    ////////////////////////////////////////////////////////////////////////////
    // Restore defaults, Cleanup
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.SetConfigIndependent(dynamicGang);

    VI.SetMeasureIRange(pins, defaultMeasIRange);
    VI.SetClampsI(pins, defaultClampImax, defaultClampImin);
    VI.ForceV(pins, defaultForceV, defaultForceVRange);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
}
#endif


#if 0
// The following code should call supported API's with invalid parameters
// or when the instrument is in an invalid state for doing the action
// to confirm that appropriate error messages are generated
// These APIs do not depend on gang thus just test them in unganged mode only
TEST(NegativeTestsInvalidUnganged)
{
  DumpDebug0("NegativeTestsInvalidUnganged");
  // run with non ganged and on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0 || gangMultiplier != 1.0)
    return;

  PinML pins("pgAll");

  // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
  UnitTestSetupObjects setupObjects("MySyncTable");
  CHECK(setupObjects.Valid());

  // Initialize - none
  // Config - none

  // Connect
  DumpDebug1("Connect");
  { // Test the one legal connect path with all illegal connect modes.
    // Each Connect call should generate an error.
    std::vector<VI_CONNECT_MODE> const values{VI_MODE_LOCAL,
      VI_MODE_REMOTE_HIZ,
      VI_MODE_VM,
      VI_MODE_THROUGH};  // UTL_VOID?
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
      VI.Connect(pins, VI_TO_DUT, *itr);
      VI.ConnectDZ(pins, *itr);
    }
  }
  VI.Connect(pins, VI_LOOPBACK, VI_MODE_REMOTE);
  VI.Connect(pins, VI_TO_ABUS, VI_MODE_REMOTE);
  // Make sure the current state still == the initial state after all the illegal calls.
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

  DumpDebug1("Gate");
  VI.Gate(pins, VI_GATE_OFF_HIZ);

  // Trigger
  DumpDebug1("Trigger");
  // Skip testing of invalid syncref names, these are caught in the VI generic layer
  VI.ConnectMeasureTrigger(pinsDps1, VI_TRIGGER_GATE, "Sync1");
  VI.DisconnectMeasureTrigger(pinsDps1, VI_TRIGGER_GATE);
  // Note: VI Generic Layer does not correctly handle VI_TRIGGER_GATE for the GetMeasureTriggerXxx() API's
  //       it causes VI_TRIGGER_STEP behavior to be performed
  //VI.GetMeasureTriggerConnectState(pinsDps1, VI_TRIGGER_GATE);
  //VI.GetMeasureTriggerSyncRef(pinsDps1, VI_TRIGGER_GATE);

  VI.ConnectMeasureTrigger(pinsDps16Compa, VI_TRIGGER_START, "Sync3_bad");  // Confirm multiple errors are reported (Invalid Pin and non-scalar SyncRefLines)
  VI.ConnectMeasureTrigger(pinsDps16Compa, VI_TRIGGER_STEP, "Sync3_bad");  // Confirm multiple errors are reported (Invalid Pin and non-scalar SyncRefLines)
  VI.ConnectMeasureTrigger(pinsDps16Compa, VI_TRIGGER_GATE, "Sync3_bad");  // Confirm multiple errors are reported (Invalid Pin, Invalid Trigger Type and non-scalar SyncRefLines)
  VI.GetMeasureTriggerConnectState(pinsDps16Compa, VI_TRIGGER_START);
  VI.GetMeasureTriggerConnectState(pinsDps16Compa, VI_TRIGGER_STEP);
  VI.GetMeasureTriggerConnectState(pinsDps16Compa, VI_TRIGGER_GATE);
  VI.GetMeasureTriggerSyncRef(pinsDps16Compa, VI_TRIGGER_START);
  VI.GetMeasureTriggerSyncRef(pinsDps16Compa, VI_TRIGGER_STEP);
  VI.GetMeasureTriggerSyncRef(pinsDps16Compa, VI_TRIGGER_GATE);

  // Clamps
  // Clamps are always limited to current measure range thus clamps are never in an invalid setup

  // Force
  DumpDebug1("Force");
  // unsupported apis
  VI.Force(pins, VI_FORCE_I, 0.0, 0.0, 0.0);
  VI.Force(pins, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0);
  { std::vector<VIForceControlS> const jvalues{VI_FORCE_APPLY, VI_FORCE_CONNECT, VI_FORCE_ENABLE, VI_FORCE_REMOVE, VI_FORCE_DISABLE};  // UTL_VOID?
    for (auto jtr(jvalues.begin()), jEnd(jvalues.end()); jtr != jEnd; ++jtr)
      VI.Force(pins, VI_FORCE_I, 0.0, 0.0, DPS1_MEASURE_VRANGE_DEF, 0.0, 0.0, *jtr); // err
  }
  VI.ForceV(pins, 2.0, 1.9); // must comply with force <= range, imitate user constraints test
  {
    FloatM1D value(pins.GetNumPins(), 1.0);
    value[SITE_1][1] = 2.0;
    VI.ForceV(pins, value, FloatM1D(pins.GetNumPins(), 1.9)); // must comply with force <= range, imitate user constraints test
    CHECK_EQUAL(DPS1_FORCEV_DEF, VI.GetForceV(pins));
  }

 // Measure
  DumpDebug1("StartMeasure");
  { std::vector<VI_MEASURE_TYPE> const ivalues{VI_MEASURE_VDIFF, VI_MEASURE_V_I, VI_MEASURE_RAIL_MAX, VI_MEASURE_RAIL_MIN, VI_MEASURE_MS_HS, VI_MEASURE_MS_LS, VI_MEASURE_VCHARGE, VI_MEASURE_GROUND, VI_MEASURE_THEVENIN, VI_MEASURE_MS_DIFF};
    std::vector<VI_MEASURE_MODE> const jvalues{VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES};
    for (auto itr(ivalues.begin()), iEnd(ivalues.end()); itr != iEnd; ++itr)
      for (auto jtr(jvalues.begin()), jEnd(jvalues.end()); jtr != jEnd; ++jtr) {
        VI.StartMeasure(pins, *itr, *jtr);
        // Test to see if property validate flags multiple erroneous arguments.
        VI.StartMeasure(pins, *itr, *jtr, 0.0, 0, 0.0);
        VI.StartMeasure(pins, *itr, *jtr, 0.0, 0, 0.0, 0);
      }
  }

  // # samples = 0 is an error.  Range = 0.0 is okay:  driver will choose
  // closest available range.
  DumpDebug1("# samples = 0");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 0.0, 0, 0.0001);
  // Delay = 0 is an error
  DumpDebug1("Delay = 0");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 0.0, 1, 0.0);
  DumpDebug1("MEASURE_MODE = -1");
  VI.StartMeasure(pinsDps1, VI_MEASURE_V, static_cast<VI_MEASURE_MODE>(-1));
  DumpDebug1("Out of Range");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DBL_MAX, DPS1_MEASURE_SAMPLES_MIN, DPS16_MEASURE_SAMPLE_PERIOD_DEF);
  DumpDebug1("# samples = -1");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DPS1_FORCEV_MAX, -1, DPS16_MEASURE_SAMPLE_PERIOD_DEF);
  DumpDebug1("sample period = -1");
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, DPS1_FORCEV_MAX, DPS1_MEASURE_SAMPLES_MIN, -1);

  { // invalid setup or param
    FloatM1D fvalue(pins.GetNumPins(), 1.1);
    fvalue[SITE_1][1] = 2.2;
    UnsignedM1D ivalue(pins.GetNumPins(), DPS1_MEASURE_SAMPLES_MIN);
    ivalue[SITE_1][1] = 2;
    VI.SetMeasureSamples(pins, ivalue); // must be same value per instr
    CHECK_EQUAL(DPS1_MEASURE_SAMPLES_MIN, VI.GetMeasureSamples(pins));
    fvalue = DPS16_MEASURE_SAMPLE_PERIOD_DEF;
    fvalue[SITE_1][1] = 2.4 * DPS16_MEASURE_SAMPLE_PERIOD_DEF;
    VI.SetMeasureDelay(pins, fvalue); // must be same value per instr
    CHECK_EQUAL(DPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps1));
    CHECK_EQUAL(DPS16_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pinsDps16Compa));
  }

  // Ripple - none

  // Ammeter & Load Compensation - none

  // Waveform - none
  // Transient Detect - none

  // Miscellaneous API's - No negative tests needed
}
#endif
// The following code should call supported API's with invalid parameters
// or when the instrument is in an invalid state for doing the action
// to confirm that appropriate error messages are generated
// These APIs depend on gang thus just test them in unganged and ganged modes
TEST(NegativeTestsInvalid)
{
  DumpDebug0("NegativeTestsInvalid");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  PinML pins("pgAll");
  PinML pinsG1("pgGang1");
  PinM pin1("pin1");
  PinM pin3("pin3");

  DumpDebug1("Config");
  VI.Connect(pin3, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(pin3, VI_GATE_ON);
  NEGATIVE(VI.SetConfigIndependent(pinsG1));
  NEGATIVE(VI.SetConfig(pin1, PADPS1_MAX_VOLTAGE_LO, PADPS1_CONFIGI_MAX));
  VI.Disconnect(pin3);
  VI.Gate(pin3, VI_GATE_OFF_LOZ);
  NEGATIVE(VI.SetConfig(pin3, PADPS1_MAX_VOLTAGE_LO, PADPS1_MAX_CURRENT_LO * 3.0));
  VI.SetConfig(pin3, PADPS1_MAX_VOLTAGE_LO, PADPS1_MAX_CURRENT_LO * 2.0); // Should not throw
  NEGATIVE(VI.SetConfig(pin1, PADPS1_MAX_VOLTAGE_LO, PADPS1_CONFIGI_MAX));
  VI.SetConfig(pin1, PADPS1_MAX_VOLTAGE_LO, PADPS1_MAX_CURRENT_LO * 2.0); // Should not throw
  VI.SetConfigIndependent(pinsG1); // cleanup, Should not throw

  // Force
  DumpDebug1("Force");
  VI.ForceV(pins, PADPS1_FORCEV_DEF, PADPS1_MAX_VOLTAGE_HI); // set to railV = 20V
  CHECK_EQUAL(PADPS1_MAX_VOLTAGE_HI, VI.GetForceVRange(pins));
  CHECK_EQUAL(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pins));
  int const numPins(pins.GetNumPins());
  int const pdxGangBy4(numPins - 1);
  FloatM1D fvalue(numPins, PADPS1_MAX_CURRENT_LO);
  fvalue[SITE_2] = -PADPS1_MAX_CURRENT_LO;
  fvalue[SITE_1][pdxGangBy4] *= 1.5;
  fvalue[SITE_2][pdxGangBy4] *= 1.1;
  VI.ForceV(pins, PADPS1_FORCEV_DEF, PADPS1_MAX_VOLTAGE_LO); // restore
  VI.Force(pin1, VI_FORCE_I, 0.6, PADPS1_MAX_IRANGE, 8.1, PADPS1_CLAMPV_MIN_MIN); // cannot force > 0.5A when cv > 8V requiring railV = 20V
  CHECK_EQUAL(PADPS1_FORCEV_DEF, VI.GetForceV(pins));
  CHECK_EQUAL(PADPS1_MAX_VOLTAGE_LO, VI.GetForceVRange(pins));
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_EQUAL(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins));
  CHECK_EQUAL(PADPS1_CLAMPV_MIN_MIN, VI.GetClampVmin(pins));
  CHECK_EQUAL(PADPS1_CLAMPV_MAX_DEF, VI.GetClampVmax(pins));
  for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult) {
    CHECK_EQUAL(PADPS1_CLAMPI_SINK_MIN * mult, VI.GetClampImin(pinsByGangMult[mult]));
    CHECK_EQUAL(PADPS1_CLAMPI_SRC_MAX * mult, VI.GetClampImax(pinsByGangMult[mult]));
  }
}
#ifdef TEST_Initialize
TEST(Initialize)
{ 
  DumpDebug0("Initialize");
  // run both on simulator and tester

  PinML pins("pgAll");

  // initialize
  VI.Initialize(pgAll);

  // check Initialization values
  FloatM1D voltage = VI.GetConfigV(pgAll);
  FloatM1D current = VI.GetConfigI(pgAll);

  // mode should be VI_CONFIG_CONTINUOUS; only supported mode for PA-DPS1
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pgAll));
  // accuracy should be VI_ACCURACY_HIGH; only supported mode for PA-DPS1
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pgAll));
  CHECK_EQUAL(1.0, VI.GetTimeout());
  CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
  CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pgAll));
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pgAll));
  CHECK_CLOSE(5.04e-6, VI.GetMeasureDelay(pgAll), 0.00000001);
  CHECK_EQUAL(1, VI.GetMeasureSamples(pgAll));
  CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pgAll));
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pgAll));
  CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pgAll));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pgAll, VI_TRIGGER_START));
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pgAll, VI_TRIGGER_STEP));
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pgAll));
  CHECK_EQUAL(PADPS1_COMP_DEF, VI.GetCompensationVCload(pgAll));
  FloatM1D timeT1, timeT2, gain;
  VI.GetBandwidthFactors(pins, timeT1, timeT2, gain);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT1);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT2);
  CHECK_EQUAL(PADPS1_COMP_DEF, gain);
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pgAll));
  CHECK_CLOSE(-1.0, VI.GetClampImin(pgAll), 1e-9);
  CHECK_CLOSE( 1.0, VI.GetClampImax(pgAll), 1e-9);
  CHECK_CLOSE(-8.0, VI.GetClampVmin(pgAll), 1e-9);
  CHECK_CLOSE( 8.0, VI.GetClampVmax(pgAll), 1e-9);
}
#endif

#ifdef TEST_Config
TEST(Config)
{
  DumpDebug0("Config");

  PinML pins("pgAll");
  PinML pinsG1("pgGang1");
  PinM pin("pin1");
  CHECK(pin.Valid());

  int mult(1);
  // TODO test no change, g2, g3, g4
  // TODO test maxV
  DumpDebug1("SetConfig no ganging");
  double configIVal(PADPS1_MAX_CURRENT_LO * mult);
  mult = 1;
  VI.SetConfig(pin, 1.0, 0.01);
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
  CHECK_EQUAL(PADPS1_MAX_VOLTAGE_LO, VI.GetConfigV(pins));
  for (; mult < PINS_BY_GANG_MULT_MAX; ++mult)
    CHECK_EQUAL(PADPS1_MAX_CURRENT_LO * mult, VI.GetConfigI(pinsByGangMult[mult]));

  DumpDebug1("SetConfig gang by 2");
  PinML pinsG2("pin3");
  pinsG2 += pin;
  mult = 2;
  configIVal = PADPS1_MAX_CURRENT_LO * mult;
  VI.SetConfig(pinsG2, PADPS1_MAX_VOLTAGE_LO, PADPS1_MAX_CURRENT_LO*(mult-1)+0.01);
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
  CHECK_EQUAL(PADPS1_MAX_VOLTAGE_LO, VI.GetConfigV(pins));
  CHECK_EQUAL(configIVal, VI.GetConfigI(pinsG2));
  for (; mult < PINS_BY_GANG_MULT_MAX; ++mult)
    CHECK_EQUAL(PADPS1_MAX_CURRENT_LO * mult, VI.GetConfigI(pinsByGangMult[mult]));
  VI.SetConfigIndependent(pinsG1);

  DumpDebug1("SetConfig gang by 3");
  mult = 3;
  configIVal = PADPS1_MAX_CURRENT_LO * mult;
  VI.SetConfig(pin, PADPS1_MAX_VOLTAGE_LO, PADPS1_MAX_CURRENT_LO*(mult-1)+0.01);
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
  CHECK_EQUAL(PADPS1_MAX_VOLTAGE_LO, VI.GetConfigV(pins));
  CHECK_EQUAL(configIVal, VI.GetConfigI(pin));
  CHECK_EQUAL(configIVal, VI.GetConfigI(PinM("pin2")));
  CHECK_EQUAL(configIVal, VI.GetConfigI(PinM("pin3")));
  CHECK_EQUAL(PADPS1_MAX_CURRENT_LO, VI.GetConfigI(PinM("pin4")));
  for (; mult < PINS_BY_GANG_MULT_MAX; ++mult)
    CHECK_EQUAL(PADPS1_MAX_CURRENT_LO * mult, VI.GetConfigI(pinsByGangMult[mult]));
  VI.SetConfigIndependent(pinsG1);

  DumpDebug1("SetConfig gang by 4");
  mult = 4;
  configIVal = PADPS1_MAX_CURRENT_LO * mult;
  VI.SetConfig(pin, PADPS1_MAX_VOLTAGE_LO, PADPS1_MAX_CURRENT_LO*(mult-1)+0.01);
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
  CHECK_EQUAL(PADPS1_MAX_VOLTAGE_LO, VI.GetConfigV(pins));
  CHECK_EQUAL(configIVal, VI.GetConfigI(pinsG1));
  for (; mult < PINS_BY_GANG_MULT_MAX; ++mult)
    CHECK_EQUAL(PADPS1_MAX_CURRENT_LO * mult, VI.GetConfigI(pinsByGangMult[mult]));

  DumpDebug1("SetConfigIndependent");
  VI.SetConfigIndependent(pin);
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
  CHECK_EQUAL(PADPS1_MAX_VOLTAGE_LO, VI.GetConfigV(pins));
  for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult)
    CHECK_EQUAL(PADPS1_MAX_CURRENT_LO * mult, VI.GetConfigI(pinsByGangMult[mult]));
}
#endif

#ifdef TEST_Connect
TEST(Connect)
{
    DumpDebug0("Connect");
    PinML pins("pgAll");
    CHECK(pins.Valid());

    enum { VIConnectModeSize=4, VIGateStateSize=3 };
    DumpDebug1("Connect");
    VI_CONNECT_MODE connectModes[VIConnectModeSize] = {VI_MODE_REMOTE, VI_MODE_REMOTE_HIZ, VI_MODE_VM, VI_MODE_LOCAL};
    for (int idx(0); idx < VIConnectModeSize; ++idx) {
        VI.Connect(pins, VI_TO_DUT, connectModes[idx]);
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(connectModes[idx], VI.GetConnectMode(pins));
    }

    DumpDebug1("Disconnect");
    VI.Disconnect(pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));

    DumpDebug1("SetSwitchMode");
    VI.SetSwitchMode(pins, VI_SWITCH_HOT);
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
    VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pins));

    DumpDebug1("Gate");
    VI_GATE_STATE gateStates[VIGateStateSize] = {VI_GATE_ON, VI_GATE_OFF_LOZ, VI_GATE_OFF_HIZ};
    for (int idx(0); idx < VIGateStateSize; ++idx) {
        VI.Gate(pins, gateStates[idx]);
        CHECK_EQUAL(gateStates[idx], VI.GetGateState(pins));
    }

    DumpDebug1("ConnectDZ");
    VI.ConnectDZ(pins, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
    VI.ConnectDZ(pins, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

    VI.SetSwitchMode(pins, VI_SWITCH_HOT);
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
    VI.Gate(pins, VI_GATE_ON);
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
    VI.Disconnect(pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));

    VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pins));
    VI.Gate(pins, VI_GATE_ON);
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
    VI.Disconnect(pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));

    ////////////////////////////////////////////////////////////////////////////
    // Dynamic ganging
    if (1)
    {
        PinML gang = "pgGang1";
        PinML pins = gang;

        for (int caseNo=0; caseNo< 5 ; caseNo++)
        {
            PinML masterPins;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);

            switch (caseNo)
            {
                case 0:
                    // pin1+pin2
                    VI.SetConfig("pin1", 8.0, 4.0);
                    masterPins = "pin1+pin3+pin4";
                    break;
                case 1:
                    // pin1+pin2+pin3
                    VI.SetConfig("pin1", 8.0, 6.0);
                    masterPins = "pin1+pin4";
                    break;

                case 2:
                    // pin1+pin2+pin3+pin4
                    VI.SetConfig("pin1", 8.0, 8.0);
                    masterPins = "pin1";
                    break;

                case 3:
                    // pin3+pin4
                    VI.SetConfig("pin3", 8.0, 4.0);
                    masterPins = "pin1+pin2+pin3";
                    break;

                case 4:
                    // (pin1+pin2) and  (pin3+pin4)
                    VI.SetConfig("pin3", 8.0, 4.0);
                    VI.SetConfig("pin1", 8.0, 4.0);
                    masterPins = "pin1+pin3";
                    break;
            }

            //dinfo << "masterPins = " << masterPins << endl;

            VI.Connect(masterPins, VI_TO_DUT, VI_MODE_REMOTE);
            CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));

            VI.Connect(masterPins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
            CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(checkEqual(pins, VI_MODE_REMOTE_HIZ, VI.GetConnectMode(pins)));

            VI.Connect(masterPins, VI_TO_DUT, VI_MODE_VM);
            CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(checkEqual(pins, VI_MODE_VM, VI.GetConnectMode(pins)));

            VI.Connect(masterPins, VI_TO_DUT, VI_MODE_LOCAL);
            CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

            VI.Disconnect(masterPins);
            CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

            VI.SetSwitchMode(masterPins, VI_SWITCH_HOT);
           // CHECK(checkEqual(pins, VI_SWITCH_HOT, VI.GetSwitchMode(pins)));

            VI.SetSwitchMode(masterPins, VI_SWITCH_AUTO);
            CHECK(checkEqual(pins, VI_SWITCH_AUTO, VI.GetSwitchMode(pins)));

            VI.Gate(masterPins, VI_GATE_ON);
            CHECK(checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));

            VI.Gate(masterPins, VI_GATE_OFF_LOZ);
            CHECK(checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));

            VI.Gate(masterPins, VI_GATE_OFF_HIZ);
            CHECK(checkEqual(pins, VI_GATE_OFF_HIZ, VI.GetGateState(pins)));

            VI.ConnectDZ(masterPins, VI_MODE_LOCAL);
            CHECK(checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectDZMode(pins)));

            VI.ConnectDZ(masterPins, VI_MODE_REMOTE);
            CHECK(checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectDZMode(pins)));

            VI.SetSwitchMode(masterPins, VI_SWITCH_HOT);
            // CHECK(checkEqual(pins, VI_SWITCH_HOT, VI.GetSwitchMode(pins)));

            VI.Gate(masterPins, VI_GATE_ON);
            CHECK(checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));

            VI.Connect(masterPins, VI_TO_DUT, VI_MODE_REMOTE);
            CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));

            VI.Gate(masterPins, VI_GATE_OFF_LOZ);
            CHECK(checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));

            VI.Disconnect(masterPins);
            CHECK(checkEqual(pins,VI_DISCONNECTED, VI.GetConnectPath(pins)));

            VI.SetSwitchMode(masterPins, VI_SWITCH_AUTO);
            CHECK(checkEqual(pins, VI_SWITCH_AUTO, VI.GetSwitchMode(pins)));

            VI.Gate(masterPins, VI_GATE_ON);
            CHECK(checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));

            VI.Connect(masterPins, VI_TO_DUT, VI_MODE_REMOTE);
            CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));

            VI.Disconnect(masterPins);
            CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));

            VI.Gate(masterPins, VI_GATE_OFF_LOZ);
            CHECK(checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));


        }
        ////////////////////////////////////////////////////////////////////////
        // Restore defaults, Cleanup
        VI.Gate(gang, VI_GATE_OFF_LOZ);
        VI.Disconnect(gang);
        VI.SetConfigIndependent(gang);
    }
}
#endif

#ifdef TEST_ConnectMeasureTrigger
TEST(ConnectMeasureTrigger)
{
  DumpDebug0("ConnectMeasureTrigger");

  // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
  UnitTestSetupObjects setupObjects("MySyncTable");
  CHECK(setupObjects.Valid());

  PinML pins = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
  CHECK(pins.Valid());

  // connect VI_TRIGGER_START to syncRef
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "MySyncRef1");

  // verify that VI_TRIGGER_START is connected
  CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
  CHECK_EQUAL("MySyncRef1", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));

  // verify that VI_TRIGGER_STEP is NOT connected
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));

  // disconnect VI_TRIGGER_START
  VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);

  // verify that VI_TRIGGER_START is disconnected
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));

  // verify that VI_TRIGGER_STEP is still NOT connected
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));

  // connect  VI_TRIGGER_STEP to syncref
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "MySyncRef1");

  // verify that VI_TRIGGER_STEP is connected
  CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
  CHECK_EQUAL("MySyncRef1", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));

  // verify that VI_TRIGGER_START is NOT connected
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));

  // disconnect VI_TRIGGER_STEP
  VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);

  // verify that VI_TRIGGER_STEP is disconnected
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));

  // verify that VI_TRIGGER_START is still NOT connected
  CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
  CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
}
#endif


#ifdef TEST_Clamps
TEST(ClampsI)
{
    DumpDebug0("ClampsI");

    ////////////////////////////////////////////////////////////////////////////
    // Save
    PinML pins("pgAll");
    PinML gang("pgGang1");
    CHECK(pins.Valid());

    FloatM1D defaultForceV = VI.GetForceV(pins);
    FloatM1D defaultForceVRange = VI.GetForceVRange(pins);
    FloatM1D defaultMeasIRange = VI.GetMeasureIRange(pins);
    FloatM1D defaultClampImin = VI.GetClampImin(pins);
    FloatM1D defaultClampImax = VI.GetClampImax(pins);

    ////////////////////////////////////////////////////////////////////////////
    // All pins, no dynamic ganging
    if (1)
    {
        int const numPins(pins.GetNumPins());
        int const pdxGangBy4(numPins - 1);
        int const pdxGangBy3(pdxGangBy4 - 1);
        int const pdxGangBy2(pdxGangBy3 - 2);

        FloatM1D clampMax(numPins, 2.04);  // max value for unganged pins
        // set max values for SITE_1
        clampMax[SITE_1][pdxGangBy2] = 2.04 * 2;   // ganged 2 pins
        clampMax[SITE_1][pdxGangBy3] = 2.04 * 3;   // ganged 3 pins
        clampMax[SITE_1][pdxGangBy4] = 2.04 * 4;  // ganged 3 pins
        FloatM1D clampMin(-clampMax / 2.0);  // min value for unganged pins

        // set different values  SITE_2
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            SITE siteNo = SITE_2;
            clampMax[siteNo][pinNo] = +(0.5 + double(pinNo) / 3);
            clampMin[siteNo][pinNo] = -(0.1 + double(pinNo) / 4);
        }

        // clamp the clamp values for SITE_2 if the ones are out of range
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            clampMax[SITE_2][pinNo] = min(clampMax[SITE_1][pinNo], clampMax[SITE_2][pinNo]);
            clampMin[SITE_2][pinNo] = max(clampMin[SITE_1][pinNo], clampMin[SITE_2][pinNo]);
        }

//        DUMP(pins, clampMax);
//        DUMP(pins, clampMin);

        VI.SetClampsI(pins, clampMax, clampMin);
        CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins),1e-9));
        CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins),1e-9));


        ////////////////////////////////////////////////////////////////////
        if (1)
        {
            FloatM1D clampMax(numPins, 2);  // max value for unganged pins
            FloatM1D clampMin(numPins, -2); // min value for unganged pins

            // set max values for SITE_1
            clampMax[SITE_1][pdxGangBy2] = 2 * 2;   // ganged 2 pins
            clampMax[SITE_1][pdxGangBy3] = 2 * 3;   // ganged 3 pins
            clampMax[SITE_1][pdxGangBy4] = 2 * 4;  // ganged 3 pins

            clampMax[SITE_2][pdxGangBy2] = 3.0;
            clampMax[SITE_2][pdxGangBy3] = 5.0;
            clampMax[SITE_2][pdxGangBy4] = 7.0;

            clampMax = clampMax - 1;
            //DUMP(pins, clampMax);
            VI.SetClampsI(pins, clampMax);
            VI.SetMeasureIRange(pins, clampMax); // qqq fails without VI.SetClampsI(pins, clampMax)

            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins),1e-9));
            CHECK(checkClose(pins, -clampMax, VI.GetClampImin(pins),1e-9));
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    // Restore defaults, Cleanup
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.SetConfigIndependent(gang);

    VI.SetMeasureIRange(pins, defaultMeasIRange);
    VI.SetClampsI(pins, defaultClampImax, defaultClampImin);
    VI.ForceV(pins, defaultForceV, defaultForceVRange);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    ////////////////////////////////////////////////////////////////////////////
    // Dynamic ganging
    if (1)
    {
        PinML gang = "pgGang1";

        // ganging (pin1+pin2)
        if (1)
        {
            PinML master = "pin1";
            PinML pins = master + PinML("pin3+pin4");
            int numPins = pins.GetNumPins();

            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            clampMax[SITE_1][0] = 2.04 * 2;
            clampMax[SITE_1][1] = 2.04 * 1;
            clampMax[SITE_1][2] = 2.04 * 1;

            clampMax[SITE_2][0] = 3.00;
            clampMax[SITE_2][1] = 1.00;
            clampMax[SITE_2][2] = 2.00;

            clampMin = -clampMax;

            if (1)
            {
                clampMin[SITE_2][0] = -3.50;
                clampMin[SITE_2][1] = -0.50;
                clampMin[SITE_2][2] = -1.50;

                VI.Gate(gang, VI_GATE_OFF_LOZ);
                VI.Disconnect(gang);
                VI.SetConfigIndependent(gang);
                VI.SetConfig(master, 8.0, 4.0);

                //DUMP(pins, VI.GetClampImax(pins));
                //DUMP(pins, VI.GetClampImin(pins));

                //DUMP(pins, clampMax);
                //DUMP(pins, clampMin);

                VI.SetClampsI(pins, clampMax, clampMin);

                CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins),1e-9));
                CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins),1e-9));
            }
        }

        // ganging (pin3+pin4)
        if (1)
        {
            PinML master = "pin3";
            PinML pins = master + PinML("pin1+pin2");
            int numPins = gang.GetNumPins();

            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            clampMax[SITE_1][0] = 2.04 * 2;
            clampMax[SITE_1][1] = 2.04 * 1;
            clampMax[SITE_1][2] = 2.04 * 1;

            clampMax[SITE_2][0] = 3.00;
            clampMax[SITE_2][1] = 1.00;
            clampMax[SITE_2][2] = 2.00;

            clampMin = -clampMax;

            clampMin[SITE_2][0] = -3.50;
            clampMin[SITE_2][1] = -0.50;
            clampMin[SITE_2][2] = -1.50;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);
            VI.SetConfig(master, 8.0, 4.0);

            //DUMP(pins, VI.GetClampImax(pins));
            //DUMP(pins, VI.GetClampImin(pins));

            //DUMP(pins, clampMax);
            //DUMP(pins, clampMin);

            VI.SetClampsI(pins, clampMax, clampMin);

            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins),1e-9));
        }

        // ganging (pin1+pin2) and (pin3+pin4)
        if (1)
        {
            PinML master1 = "pin1";
            PinML master2 = "pin3";
            PinML pins = master1 + master2;
            int numPins = gang.GetNumPins();

            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            clampMax[SITE_1][0] = 2.04 * 2;
            clampMax[SITE_1][1] = 2.04 * 2;

            clampMax[SITE_2][0] = 4.00;
            clampMax[SITE_2][1] = 2.00;

            clampMin[SITE_1] = -clampMax[SITE_1];

            clampMin[SITE_2][0] = -3.25;
            clampMin[SITE_2][1] = -3.50;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);
            VI.SetConfig(master1, 8.0, 4.0);
            VI.SetConfig(master2, 8.0, 4.0);

            //DUMP(pins, VI.GetClampImax(pins));
            //DUMP(pins, VI.GetClampImin(pins));
            //DUMP(pins, clampMax);
            //DUMP(pins, clampMin);

            VI.SetClampsI(pins, clampMax, clampMin);

            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins),1e-9));
        }

        // ganging (pin1+pin2+pin3)
        if (1)
        {

            PinML master = "pin1";
            PinML pins = master + PinML("pin4");
            int numPins = gang.GetNumPins();

            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            clampMax[SITE_1][0] = 2.04 * 3;
            clampMax[SITE_1][1] = 2.04 * 1;

            clampMax[SITE_2][0] = 5.00;
            clampMax[SITE_2][1] = 2.00;

            clampMin[SITE_1] = -clampMax[SITE_1];

            clampMin[SITE_2][0] = -5.50;
            clampMin[SITE_2][1] = -1.50;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);
            VI.SetConfig(master, 8.0, 6.0);

            //DUMP(pins, VI.GetClampImax(pins));
            //DUMP(pins, VI.GetClampImin(pins));
            //DUMP(pins, clampMax);
            //DUMP(pins, clampMin);

            VI.SetClampsI(pins, clampMax, clampMin);

            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins),1e-9));
        }

        // ganging (pin1+pin2+pin3+p4)
        if (1)
        {

            PinML master = "pin1";
            PinML pins = master;
            int numPins = gang.GetNumPins();

            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            clampMax[SITE_1][0] = 2.04 * 4;
            clampMin[SITE_1] = -clampMax[SITE_1];

            clampMin[SITE_2][0] = -7.50;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);
            VI.SetConfig(master, 8.0, 8.0);

            //DUMP(pins, VI.GetClampImax(pins));
            //DUMP(pins, VI.GetClampImin(pins));
            //DUMP(pins, clampMax);
            //DUMP(pins, clampMin);

            VI.SetClampsI(pins, clampMax, clampMin);

            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins),1e-9));
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    // Restore defaults, Cleanup
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.SetConfigIndependent(gang);

    VI.SetMeasureIRange(pins, defaultMeasIRange);
    VI.SetClampsI(pins, defaultClampImax, defaultClampImin);
    VI.ForceV(pins, defaultForceV, defaultForceVRange);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
}
#endif

#ifdef TEST_Clamps
TEST(ClampsV)
{
    DumpDebug0("ClampsV");

    ////////////////////////////////////////////////////////////////////////////
    // Save
    PinML pins("pgAll");
    PinML gang("pgGang1");
    CHECK(pins.Valid());

    FloatM1D defaultForceV = VI.GetForceV(pins);
    FloatM1D defaultForceVRange = VI.GetForceVRange(pins);
    FloatM1D defaultMeasIRange = VI.GetMeasureIRange(pins);
    FloatM1D defaultClampImin = VI.GetClampImin(pins);
    FloatM1D defaultClampImax = VI.GetClampImax(pins);

    ////////////////////////////////////////////////////////////////////////////
    // All pins, no dynamic ganging
    if (1)
    {
        PinML pins = "pgAll";

        CHECK(pins.Valid());
        int numPins = pins.GetNumPins();

        FloatM1D clampMax(numPins, PADPS1_CLAMPV_MAX_MAX);   // max value for unganged pins
        FloatM1D clampMin(numPins, PADPS1_CLAMPV_MIN_MIN);  // min value for unganged pins

        // set different values  SITE_2
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {

            SITE siteNo = SITE_2;
            clampMax[siteNo][pinNo] = +(0.5 + double(pinNo) / 3);
            clampMin[siteNo][pinNo] = -(0.1 + double(pinNo) / 4);
        }

        // clamp the clamp values for SITE_2 if the ones are out of range
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            clampMax[SITE_2][pinNo] = min(clampMax[SITE_1][pinNo], clampMax[SITE_2][pinNo]);
            clampMin[SITE_2][pinNo] = max(clampMin[SITE_1][pinNo], clampMin[SITE_2][pinNo]);
        }

        //DUMP(pins,VI.GetClampVmax(pins));
        //DUMP(pins,VI.GetClampVmin(pins));

        //DUMP(pins, clampMax);
        //DUMP(pins, clampMin);

        VI.SetClampsV(pins, clampMax, clampMin);
        CHECK(checkClose(pins, clampMax, VI.GetClampVmax(pins),1e-9));
        CHECK(checkClose(pins, clampMin, VI.GetClampVmin(pins),1e-9));


    }

    ////////////////////////////////////////////////////////////////////////////
    // Restore defaults, Cleanup
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.SetConfigIndependent(gang);

    VI.SetMeasureIRange(pins, defaultMeasIRange);
    VI.SetClampsI(pins, defaultClampImax, defaultClampImin);
    VI.ForceV(pins, defaultForceV, defaultForceVRange);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    ////////////////////////////////////////////////////////////////////////////
    // Dynamic ganging
    if (1)
    {
        PinML gang = "pgGang1";

        // ganging (pin1+pin2)
        if (1)
        {
            PinML master = "pin1";
            PinML pins = master + PinML("pin3+pin4");
            int numPins = pins.GetNumPins();

            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            clampMax[SITE_1][0] = 2.04 * 2;
            clampMax[SITE_1][1] = 2.04 * 1;
            clampMax[SITE_1][2] = 2.04 * 1;

            clampMax[SITE_2][0] = 3.00;
            clampMax[SITE_2][1] = 1.00;
            clampMax[SITE_2][2] = 2.00;

            clampMin = -clampMax / 2.0;

            if (1)
            {
                clampMin[SITE_2][0] = -2.20;
                clampMin[SITE_2][1] = -0.50;
                clampMin[SITE_2][2] = -1.50;

                VI.Gate(gang, VI_GATE_OFF_LOZ);
                VI.Disconnect(gang);
                VI.SetConfigIndependent(gang);
                VI.SetConfig(master, 8.0, 4.0);

                //DUMP(pins,VI.GetClampVmax(pins));
                //DUMP(pins,VI.GetClampVmin(pins));

                //DUMP(pins, clampMax);
                //DUMP(pins, clampMin);

                VI.SetClampsV(pins, clampMax, clampMin);

                CHECK(checkClose(pins, clampMax, VI.GetClampVmax(pins),1e-9));
                CHECK(checkClose(pins, clampMin, VI.GetClampVmin(pins),1e-9));
            }
        }

        // ganging (pin3+pin4)
        if (1)
        {
            PinML master = "pin3";
            PinML pins = master + PinML("pin1+pin2");
            int numPins = gang.GetNumPins();

            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            clampMax[SITE_1][0] = 2.04 * 2;
            clampMax[SITE_1][1] = 2.04 * 1;
            clampMax[SITE_1][2] = 2.04 * 1;

            clampMax[SITE_2][0] = 3.00;
            clampMax[SITE_2][1] = 1.00;
            clampMax[SITE_2][2] = 2.00;

            clampMin = -clampMax / 2.0;

            clampMin[SITE_2][0] = -2.20;
            clampMin[SITE_2][1] = -0.50;
            clampMin[SITE_2][2] = -1.50;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);
            VI.SetConfig(master, 8.0, 4.0);

            //DUMP(pins,VI.GetClampVmax(pins));
            //DUMP(pins,VI.GetClampVmin(pins));

            //DUMP(pins, clampMax);
            //DUMP(pins, clampMin);

            VI.SetClampsV(pins, clampMax, clampMin);

            CHECK(checkClose(pins, clampMax, VI.GetClampVmax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampVmin(pins),1e-9));
        }

        // ganging (pin1+pin2) and (pin3+pin4)
        if (1)
        {
            PinML master1 = "pin1";
            PinML master2 = "pin3";
            PinML pins = master1 + master2;
            int numPins = gang.GetNumPins();

            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            clampMax[SITE_1][0] = 2.04 * 2;
            clampMax[SITE_1][1] = 2.04 * 2;

            clampMax[SITE_2][0] = 4.00;
            clampMax[SITE_2][1] = 2.00;

            clampMin[SITE_1] = -clampMax[SITE_1] / 2.0;

            clampMin[SITE_2][0] = -2.25;
            clampMin[SITE_2][1] = -2.11;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);
            VI.SetConfig(master1, 8.0, 4.0);
            VI.SetConfig(master2, 8.0, 4.0);

            //DUMP(pins,VI.GetClampVmax(pins));
            //DUMP(pins,VI.GetClampVmin(pins));

            //DUMP(pins, clampMax);
            //DUMP(pins, clampMin);

            VI.SetClampsV(pins, clampMax, clampMin);

            CHECK(checkClose(pins, clampMax, VI.GetClampVmax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampVmin(pins),1e-9));        }

        // ganging (pin1+pin2+pin3)
        if (1)
        {

            PinML master = "pin1";
            PinML pins = master + PinML("pin4");
            int numPins = gang.GetNumPins();

            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            clampMax[SITE_1][0] = 2.04 * 3;
            clampMax[SITE_1][1] = 2.04 * 1;

            clampMax[SITE_2][0] = 5.00;
            clampMax[SITE_2][1] = 2.00;

            clampMin[SITE_1] = -clampMax[SITE_1] / 3.0;

            clampMin[SITE_2][0] = -2.10;
            clampMin[SITE_2][1] = -1.50;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);
            VI.SetConfig(master, 8.0, 6.0);

            //DUMP(pins,VI.GetClampVmax(pins));
            //DUMP(pins,VI.GetClampVmin(pins));

            //DUMP(pins, clampMax);
            //DUMP(pins, clampMin);

            VI.SetClampsV(pins, clampMax, clampMin);

            CHECK(checkClose(pins, clampMax, VI.GetClampVmax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampVmin(pins),1e-9));
        }

        // ganging (pin1+pin2+pin3+p4)
        if (1)
        {

            PinML master = "pin1";
            PinML pins = master;
            int numPins = gang.GetNumPins();

            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            clampMax[SITE_1][0] = 2.04 * 4;
            clampMin[SITE_1] = -clampMax[SITE_1] / 4.0;

            clampMin[SITE_2][0] = -2.30;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);
            VI.SetConfig(master, 8.0, 8.0);

            //DUMP(pins, VI.GetClampImax(pins));
            //DUMP(pins, VI.GetClampImin(pins));
            //DUMP(pins, clampMax);
            //DUMP(pins, clampMin);

            VI.SetClampsV(pins, clampMax, clampMin);

            CHECK(checkClose(pins, clampMax, VI.GetClampVmax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampVmin(pins),1e-9));
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    // Restore defaults, Cleanup
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.SetConfigIndependent(gang);

    VI.SetMeasureIRange(pins, defaultMeasIRange);
    VI.SetClampsI(pins, defaultClampImax, defaultClampImin);
    VI.ForceV(pins, defaultForceV, defaultForceVRange);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
}
#endif

#ifdef TEST_Compensation
TEST(Compensation)
{
  DumpDebug0("Compensation");
  PinML pins("pgAll");
  CHECK(pins.Valid());
  int const numPins(pins.GetNumPins());
  int const pdxGangBy4(numPins - 1);
  int const pdxGangBy3(pdxGangBy4 - 1);
  int const pdxGangBy2(pdxGangBy3 - 2);
  FloatM1D timeT1, timeT2, gain;
  FloatM1D timeT1Exp(numPins, PADPS1_COMP_DEF);

  DumpDebug1("SetBandwidthV");
  FloatM1D gainExp(numPins, PADPS1_COMP_DEF); // always gain 0
  VICompensationTypeM1D compType(numPins, VI_COMP_MIN_OVERSHOOT);
  FloatM1D cload(numPins, 3e-3); // ganged value
  VI.SetBandwidthV(pins, compType, cload);
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
  CHECK_CLOSE(cload, VI.GetCompensationVCload(pins), 1e-9);
  DumpDebug1("GetBandwidthFactors @R2A");
  VI.GetBandwidthFactors(pins, timeT1, timeT2, gain);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT1);
  FloatM1D timeT2Exp(numPins, 1e-3);
  for (int idx(pdxGangBy2); idx < numPins; ++idx)
    timeT2Exp.SetValue(idx, 1e-6);
//  DumpCaptureM1D(timeT2,timeT2Exp);
  CHECK_CLOSE(timeT2Exp, timeT2, 1e-12);
  CHECK_CLOSE(gainExp, gain, 1e-12);

  // different MI range
  DumpDebug1("GetBandwidthFactors @R100mA");
  VI.SetMeasureIRange(pins, 1e-1);
  CHECK_CLOSE(cload, VI.GetCompensationVCload(pins), 1e-9);
  VI.GetBandwidthFactors(pins, timeT1, timeT2, gain);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT1);
  timeT2Exp = 1e-3;
  for (int idx(pdxGangBy2); idx < numPins; ++idx)
    timeT2Exp.SetValue(idx, 1e-5);
  timeT2Exp.SetValue(pdxGangBy3, 1e-5);
//  DumpCaptureM1D(timeT2,timeT2Exp);
  CHECK_CLOSE(timeT2Exp, timeT2, 1e-12);
  CHECK_CLOSE(gainExp, gain, 1e-12);

  DumpDebug1("SetBandwidthV @R100mA");
  cload = 3e-4; // ganged value
  VI.SetBandwidthV(pins, compType, cload);
  CHECK_CLOSE(cload, VI.GetCompensationVCload(pins), 1e-9);
  VI.GetBandwidthFactors(pins, timeT1, timeT2, gain);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT1);
  timeT2Exp = 1e-5;
  timeT2Exp.SetValue(pdxGangBy3, 1e-5);
//  DumpCaptureM1D(timeT2,timeT2Exp);
  CHECK_CLOSE(timeT2Exp, timeT2, 1e-12);
  CHECK_CLOSE(gainExp, gain, 1e-12);

  // in FI cache update only
  DumpDebug1("GetBandwidthFactors FI @R100mA");
  VI.ForceI(pins, 0.0);
  CHECK_CLOSE(cload, VI.GetCompensationVCload(pins), 1e-9); // unchanged, out of sync with bandwidth factors
  VI.GetBandwidthFactors(pins, timeT1, timeT2, gain);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT1);
//  DumpSamplesM1D(timeT2);
  CHECK_CLOSE(timeT2Exp, timeT2, 1e-12); // unchanged, out of sync with hw
  CHECK_CLOSE(gainExp, gain, 1e-12); // unchanged, out of sync with hw

  // in FI cache update only
  DumpDebug1("GetBandwidthFactors FI @R2A");
  VI.ForceI(pins, 0.0, 1.0);
  CHECK_CLOSE(cload, VI.GetCompensationVCload(pins), 1e-9); // unchanged, out of sync with bandwidth factors
  VI.GetBandwidthFactors(pins, timeT1, timeT2, gain);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT1);
//  DumpCaptureM1D(timeT2,timeT2Exp);
  CHECK_CLOSE(timeT2Exp, timeT2, 1e-12); // unchanged, out of sync with hw
  CHECK_CLOSE(gainExp, gain, 1e-12); // unchanged, out of sync with hw
  //TODO test with dyngang

  // FI->FV, revert to cached settings
  DumpDebug1("GetBandwidthFactors FV @R2A");
  VI.ForceV(pins, 0.0);
  CHECK_CLOSE(cload, VI.GetCompensationVCload(pins), 1e-9); // unchanged, back in sync with bandwidth factors
  VI.GetBandwidthFactors(pins, timeT1, timeT2, gain);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT1);
//  DumpSamplesM1D(timeT2);
  CHECK_CLOSE(timeT2Exp, timeT2, 1e-12); // unchanged, back in sync with hw
  CHECK_CLOSE(gainExp, gain, 1e-12); // unchanged, back in sync with hw

  // in FI cache update only, this time change is modified
  DumpDebug1("SetBandwidthV FI @R2A");
  VI.ForceI(pins, 0.0, 1.0);
  cload = 3e-3;
  VI.SetBandwidthV(pins, compType, cload);
  CHECK_CLOSE(cload, VI.GetCompensationVCload(pins), 1e-9); // cache changed, out of sync with bandwidth factors
  VI.GetBandwidthFactors(pins, timeT1, timeT2, gain);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT1);
  timeT2Exp = 1e-3;
  for (int idx(pdxGangBy2); idx < numPins; ++idx)
    timeT2Exp.SetValue(idx, 1e-6);
//  DumpCaptureM1D(timeT2,timeT2Exp);
  CHECK_CLOSE(timeT2Exp, timeT2, 1e-12); // cache changed, out of sync with hw
  CHECK_CLOSE(gainExp, gain, 1e-12); // cache changed, out of sync with hw

  // FI->FV, revert to cached settings
  DumpDebug1("GetBandwidthFactors FV @R2A");
  VI.ForceV(pins, 0.0, PADPS1_MAX_VOLTAGE_LO);
  CHECK_CLOSE(cload, VI.GetCompensationVCload(pins), 1e-9); // unchanged, back in sync with bandwidth factors
  VI.GetBandwidthFactors(pins, timeT1, timeT2, gain);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT1);
//  DumpSamplesM1D(timeT2);
  CHECK_CLOSE(timeT2Exp, timeT2, 1e-12); // unchanged, back in sync with hw
  CHECK_CLOSE(gainExp, gain, 1e-12); // unchanged, back in sync with hw

  DumpDebug1("SetBandwidthFactors"); // independent of force type
  timeT2Exp = 3.77e-6;
  gainExp = 5121.0;
  VI.SetBandwidthFactors(pins, timeT1Exp, timeT2Exp, gainExp);
  CHECK_CLOSE(cload, VI.GetCompensationVCload(pins), 1e-9); // warning: not changed
  VI.GetBandwidthFactors(pins, timeT1, timeT2, gain);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT1);
  CHECK_CLOSE(timeT2Exp, timeT2, 1e-12);
  CHECK_CLOSE(gainExp, gain, 1e-12);

  DumpDebug1("SetDefaultBandwidth");
  VI.SetDefaultBandwidth(pins);
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
  for (int mult(1); mult < PINS_BY_GANG_MULT_MAX; ++mult)
    CHECK_EQUAL(PADPS1_COMP_DEF * mult, VI.GetCompensationVCload(pinsByGangMult[mult]));
  VI.GetBandwidthFactors(pins, timeT1, timeT2, gain);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT1);
  CHECK_EQUAL(PADPS1_COMP_DEF, timeT2);
  CHECK_EQUAL(PADPS1_COMP_DEF, gain);
}
#endif

#ifdef TEST_ForceV
TEST (ForceV)
{
    DumpDebug0("ForceV");

    PinML pins("pgAll");
    PinML gang  = "pgGang1";
    CHECK(pins.Valid());
    int const numPins(pins.GetNumPins());
    int const pdxGangBy4(numPins - 1);
    int const pdxGangBy3(pdxGangBy4 - 1);
    int const pdxGangBy2(pdxGangBy3 - 2);

    ////////////////////////////////////////////////////////////////////////////
    // Save
    FloatM1D defaultForceV = VI.GetForceV(pins);
    FloatM1D defaultForceVRange = VI.GetForceVRange(pins);
    FloatM1D defaultMeasIRange = VI.GetMeasureIRange(pins);
    FloatM1D defaultClampImin = VI.GetClampImin(pins);
    FloatM1D defaultClampImax = VI.GetClampImax(pins);

    ////////////////////////////////////////////////////////////////////////////
    // All pins no dynamic ganging
    if (1)
    {
        FloatM1D forceValue(pins.GetNumPins(), 0);
        FloatM1D forceRange(pins.GetNumPins(), 0);
        FloatM1D measRange(pins.GetNumPins(), 0);
        FloatM1D clampMax(pins.GetNumPins(), 0);
        FloatM1D clampMin(pins.GetNumPins(), 0);
        FloatM1D railVmax(pins.GetNumPins(), 0);

        // Initialize voltage and range
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();
            double forceValueOffset = (siteNo - 1) * 0.1;

            forceValue[siteNo][0] = 0.0;
            forceValue[siteNo][1] = 2.0;
            forceValue[siteNo][2] = 4.0;

            forceValue[siteNo][3] = 8.0;
            forceValue[siteNo][4] = 0.0;
            forceValue[siteNo][5] = 0.0;
            forceValue[siteNo][6] = 5.0;

            forceValue[siteNo][pdxGangBy2] = 9.0;
            forceValue[siteNo][pdxGangBy2+1] = 3.0;
            forceValue[siteNo][pdxGangBy3] = 6.0;
            forceValue[siteNo][pdxGangBy4] = 15.0;

            forceValue[siteNo] += forceValueOffset;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (forceValue[pinNo] <= 4.0) forceRange[siteNo][pinNo] = 4.0;
                else if (forceValue[pinNo] <= 8.0) forceRange[siteNo][pinNo] = 8.0;
                else forceRange[siteNo][pinNo] = 16.0;
            }

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (forceValue[pinNo] <= 12.0) railVmax[siteNo][pinNo] = 12.0;
                else railVmax[siteNo][pinNo] = 20.0;
            }
        }

        // just set force voltage and driver should auto range
        if (1)
        {
            VI.SetMeasureIRange(pins, 0.1);
            VI.ForceV(pins, forceValue);

            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
          //  CHECK(checkClose(pins, railVmax, VI.GetRailVmax(pins), 1e-9)); // qqq fail
            CHECK(checkClose(pins, -5.0, VI.GetRailVmin(pins), 1e-9));

            VI.SetMeasureIRange(pins, 2);
        }

        // specify force voltage and voltage range, permuted pins
        if (1)
        {
            VI.SetMeasureIRange(pins, 0.099 );
            VI.ForceV(pins, forceValue, forceRange);

            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));

            VI.SetMeasureIRange(pins, 2);
        }


        ////////////////////////////////////////////////////////////////////////////
        // force(pins,       type,       forceValue, forceRange, clampMax, clampMin)
        if (1)
        {
            // Initialize voltage and range
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();
                double forceValueOffset = (+siteNo) * 0.2;

                forceValue[siteNo][0] = 0.0;
                forceValue[siteNo][1] = 2.0;
                forceValue[siteNo][2] = 4.0;

                forceValue[siteNo][3] = 13.0;
                forceValue[siteNo][4] = 1.0;
                forceValue[siteNo][5] = 3.0;
                forceValue[siteNo][6] = 5.0;

                forceValue[siteNo][pdxGangBy2] = 14.0;
                forceValue[siteNo][pdxGangBy2+1] = 3.0;
                forceValue[siteNo][pdxGangBy3] = 6.0;
                forceValue[siteNo][pdxGangBy4] = 15.0;

                forceValue[siteNo] += forceValueOffset;

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (forceValue[pinNo] <= 4.0) forceRange[siteNo][pinNo] = 4.0;
                    else if (forceValue[pinNo] <= 8.0) forceRange[siteNo][pinNo] = 8.0;
                    else forceRange[siteNo][pinNo] = 16.0;
                }

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    clampMax[siteNo][pinNo] = +(0.1 + double(pinNo) / 40 + double(siteNo) / 8);
                    clampMin[siteNo][pinNo] = -(0.1 + double(pinNo) / 50 + double(siteNo) / 8);
                }
            }


            VI.SetMeasureIRange(pins, 0.1 );
            VI.Force(pins, VI_FORCE_V, forceValue, forceRange, clampMax, clampMin);

            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));

            VI.SetMeasureIRange(pins, 2);
        }

        ////////////////////////////////////////////////////////////////////////////
        // force(pins, type, forceValue, forceRange, msrRange, clampMax,clampMin, forceControl)
        if (1)
        {
            // Initialize voltage and range
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();
                double forceValueOffset = (+siteNo) * 0.2;

                forceValue[siteNo][0] = 0.2;    measRange[siteNo][0]  = 0.1;
                forceValue[siteNo][1] = 2.2;    measRange[siteNo][1]  = 0.1;
                forceValue[siteNo][2] = 4.2;    measRange[siteNo][2]  = 0.1;

                forceValue[siteNo][3] = 13.2;   measRange[siteNo][3]  = 0.1;
                forceValue[siteNo][4] = 1.2;    measRange[siteNo][4]  = 0.1;
                forceValue[siteNo][5] = 3.0;    measRange[siteNo][5]  = 0.1;
                forceValue[siteNo][6] = 5.2;    measRange[siteNo][6]  = 0.1;

                forceValue[siteNo][pdxGangBy2] = 14.2;  measRange[siteNo][pdxGangBy2]  = 0.2;
                forceValue[siteNo][pdxGangBy2+1] = 3.0; measRange[siteNo][pdxGangBy2+1]  = 0.2;
                forceValue[siteNo][pdxGangBy3] = 6.2;   measRange[siteNo][pdxGangBy3]  = 0.3;
                forceValue[siteNo][pdxGangBy4] = 14.2;  measRange[siteNo][pdxGangBy4] = 0.4;

                forceValue[siteNo] += forceValueOffset;

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (forceValue[pinNo] <= 4.0) forceRange[siteNo][pinNo] = 4.0;
                    else if (forceValue[pinNo] <= 8.0) forceRange[siteNo][pinNo] = 8.0;
                    else forceRange[siteNo][pinNo] = 16.0;
                }

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    clampMax[siteNo][pinNo] = +(0.1 + double(pinNo) / 40 + double(siteNo) / 8);
                    clampMin[siteNo][pinNo] = -(0.1 + double(pinNo) / 50 + double(siteNo) / 8);
                }
            }

            VI.SetMeasureIRange(pins, 0.1 );
            VI.Force(pins, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, VI_FORCE_APPLY);

            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkClose(pins, measRange, VI.GetMeasureIRange(pins), 1e-9));
            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));

            forceValue += 0.1; clampMin -= 0.1; clampMax += 0.1;
            VI.Force(pins, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, VI_FORCE_REMOVE);

            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkClose(pins, measRange, VI.GetMeasureIRange(pins), 1e-9));
            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));

            forceValue += 0.1; clampMin -= 0.1; clampMax += 0.1;
            VI.Force(pins, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, VI_FORCE_CONNECT);

            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkClose(pins, measRange, VI.GetMeasureIRange(pins), 1e-9));
            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));

            forceValue += 0.1; clampMin -= 0.1; clampMax += 0.1;
            VI.Force(pins, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, VI_FORCE_ENABLE);

            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkClose(pins, measRange, VI.GetMeasureIRange(pins), 1e-9));
            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));

            forceValue += 0.1; clampMin -= 0.1; clampMax += 0.1;
            VI.Force(pins, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, VI_FORCE_DISABLE);

            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkClose(pins, measRange, VI.GetMeasureIRange(pins), 1e-9));
            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));


            forceValue += 0.1; clampMin -= 0.1; clampMax += 0.1;
            VI.Force(pins, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, UTL_VOID);

            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkClose(pins, measRange, VI.GetMeasureIRange(pins), 1e-9));
            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));


            VI.SetMeasureIRange(pins, 2);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    // Restore defaults, Cleanup
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.SetConfigIndependent("pgGang1");

    VI.SetMeasureIRange(pins, defaultMeasIRange);
    VI.SetClampsI(pins, defaultClampImax, defaultClampImin);
    VI.ForceV(pins, defaultForceV, defaultForceVRange);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    ////////////////////////////////////////////////////////////////////////////
    // Dynamic ganging
    if (1)
    {
        // gang pin1+pin2
        if (1)
        {
            PinML master = "pin1";
            PinML pins = master + PinML("pin3+pin4");
            int numPins = pins.GetNumPins();

            FloatM1D forceValue(numPins, 0);
            FloatM1D forceRange(numPins, 0);
            FloatM1D measRange(numPins, 0);
            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                forceValue[siteNo][0] = 1.0;
                forceValue[siteNo][1] = 4.0;
                forceValue[siteNo][2] = 15.0;

                measRange[siteNo][0] = 0.2;
                measRange[siteNo][1] = 0.1;
                measRange[siteNo][2] = 0.1;

                clampMax[siteNo][0] = 4.0;
                clampMax[siteNo][1] = 2.0;
                clampMax[siteNo][2] = 2.0;

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (forceValue[pinNo] <= 4.0) forceRange[siteNo][pinNo] = 4.0;
                    else if (forceValue[pinNo] <= 8.0) forceRange[siteNo][pinNo] = 8.0;
                    else forceRange[siteNo][pinNo] = 16.0;
                }
            }

            clampMin = -clampMax;

            VI.Gate(pins, VI_GATE_OFF_LOZ);
            VI.Disconnect(pins);
            VI.SetConfigIndependent(pins);
            VI.SetConfig(master, 8.0, 4.0);

            //DUMP(pins, VI.GetConfigI(pins));
            //DUMP(pins, VI.GetClampImax(pins));

            VI.SetMeasureIRange(pins, 0.1);
            VI.Force(pins, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, UTL_VOID);

            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins),1e-9));
            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkClose(pins, measRange, VI.GetMeasureIRange(pins), 1e-9));
            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        }

        // gang pin3+pin4
        if (1)
        {
            PinML master = "pin3";
            PinML pins = master + PinML("pin1+pin2");
            int numPins = pins.GetNumPins();

            FloatM1D forceValue(numPins, 0);
            FloatM1D forceRange(numPins, 0);
            FloatM1D measRange(numPins, 0);
            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                forceValue[siteNo][0] = 1.0;
                forceValue[siteNo][1] = 4.0;
                forceValue[siteNo][2] = 15.0;

                measRange[siteNo][0] = 0.2;
                measRange[siteNo][1] = 0.1;
                measRange[siteNo][2] = 0.1;

                clampMax[siteNo][0] = 4.0;
                clampMax[siteNo][1] = 2.0;
                clampMax[siteNo][2] = 2.0;

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (forceValue[pinNo] <= 4.0) forceRange[siteNo][pinNo] = 4.0;
                    else if (forceValue[pinNo] <= 8.0) forceRange[siteNo][pinNo] = 8.0;
                    else forceRange[siteNo][pinNo] = 16.0;
                }
            }

            clampMin = -clampMax;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);
            VI.SetConfig(master, 8.0, 4.0);

            //DUMP(pins, VI.GetConfigI(pins));
            //DUMP(pins, VI.GetClampImax(pins));

            VI.SetMeasureIRange(pins, 0.1);
            VI.Force(pins, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, UTL_VOID);

            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins),1e-9));
            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkClose(pins, measRange, VI.GetMeasureIRange(pins), 1e-9));
            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        }

        // gangs (pin1+pin2) and  (pin3+pin4)
        if (1)
        {
            PinML master1 = "pin1";
            PinML master2 = "pin3";
            PinML pins = master1 + master2;
            int numPins = pins.GetNumPins();

            FloatM1D forceValue(numPins, 0);
            FloatM1D forceRange(numPins, 0);
            FloatM1D measRange(numPins, 0);
            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                forceValue[siteNo][0] = 4.0;
                forceValue[siteNo][1] = 9.0;

                measRange[siteNo][0] = 0.2;
                measRange[siteNo][1] = 0.2;

                clampMax[siteNo][0] = 4.0;
                clampMax[siteNo][1] = 4.0;

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (forceValue[pinNo] <= 4.0) forceRange[siteNo][pinNo] = 4.0;
                    else if (forceValue[pinNo] <= 8.0) forceRange[siteNo][pinNo] = 8.0;
                    else forceRange[siteNo][pinNo] = 16.0;
                }
            }

            clampMin = -clampMax;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);
            VI.SetConfig(master1, 8.0, 4.0);
            VI.SetConfig(master2, 8.0, 4.0);

            //DUMP(pins, VI.GetConfigI(pins));
            //DUMP(pins, VI.GetClampImax(pins));

            VI.SetMeasureIRange(pins, 0.1);
            VI.Force(pins, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, UTL_VOID);

            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins),1e-9));
            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkClose(pins, measRange, VI.GetMeasureIRange(pins), 1e-9));
            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        }

        // gangs (pin1+pin2+pin3)
        if (1)
        {
            PinML master = "pin1";

            PinML pins = master + PinML("pin4");
            int numPins = pins.GetNumPins();

            FloatM1D forceValue(numPins, 0);
            FloatM1D forceRange(numPins, 0);
            FloatM1D measRange(numPins, 0);
            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                forceValue[siteNo][0] = 4.0;
                forceValue[siteNo][1] = 9.0;

                measRange[siteNo][0] = 0.3;
                measRange[siteNo][1] = 0.1;

                clampMax[siteNo][0] = 6.0;
                clampMax[siteNo][1] = 2.0;

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (forceValue[pinNo] <= 4.0) forceRange[siteNo][pinNo] = 4.0;
                    else if (forceValue[pinNo] <= 8.0) forceRange[siteNo][pinNo] = 8.0;
                    else forceRange[siteNo][pinNo] = 16.0;
                }
            }

            clampMin = -clampMax;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);
            VI.SetConfig(master, 8.0, 6.0);

            //DUMP(pins, VI.GetConfigI(pins));
            //DUMP(pins, VI.GetClampImax(pins));

            VI.SetMeasureIRange(pins, 0.1);
            VI.Force(pins, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, UTL_VOID);

            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins),1e-9));
            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkClose(pins, measRange, VI.GetMeasureIRange(pins), 1e-9));
            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        }
        // gang pin1+pin2+pin3+pin4
        if (1)
        {
            PinML master = "pin1";
            PinML pins = master;
            int numPins = pins.GetNumPins();

            FloatM1D forceValue(numPins, 0);
            FloatM1D forceRange(numPins, 0);
            FloatM1D measRange(numPins, 0);
            FloatM1D clampMax(numPins, 0);
            FloatM1D clampMin(numPins, 0);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                forceValue[siteNo][0] = 1.0;
                measRange[siteNo][0] = 0.4;
                clampMax[siteNo][0] = 8.0;


                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (forceValue[pinNo] <= 4.0) forceRange[siteNo][pinNo] = 4.0;
                    else if (forceValue[pinNo] <= 8.0) forceRange[siteNo][pinNo] = 8.0;
                    else forceRange[siteNo][pinNo] = 16.0;
                }
            }

            clampMin = -clampMax;

            VI.Gate(gang, VI_GATE_OFF_LOZ);
            VI.Disconnect(gang);
            VI.SetConfigIndependent(gang);
            VI.SetConfig(master, 8.0, 8.0);

            //DUMP(pins, VI.GetConfigI(pins));
            //DUMP(pins, VI.GetClampImax(pins));

            VI.SetMeasureIRange(pins, 0.1);
            VI.Force(pins, VI_FORCE_V, forceValue, forceRange, measRange, clampMax, clampMin, UTL_VOID);

            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins),1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins),1e-9));
            CHECK(checkClose(pins, forceValue, VI.GetForceV(pins), 1e-9));
            CHECK(checkClose(pins, forceRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(checkClose(pins, measRange, VI.GetMeasureIRange(pins), 1e-9));
            CHECK(checkClose(pins, clampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(checkClose(pins, clampMin, VI.GetClampImin(pins), 1e-9));
            CHECK(checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    // Restore defaults, Cleanup
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
    VI.SetConfigIndependent("pgGang1");

    VI.SetMeasureIRange(pins, defaultMeasIRange);
    VI.SetClampsI(pins, defaultClampImax, defaultClampImin);
    VI.ForceV(pins, defaultForceV, defaultForceVRange);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
}

#endif


#ifdef TEST_ForceI
TEST (ForceI)
{
  DumpDebug0("ForceI");
//  PinML pins("pgAll");
  PinML pins("pinb1c12");
  CHECK(pins.Valid());

  // TBD: need turn off the gate and disconnect before calling SetConfig
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);

  VI.SetConfig(pins, 1.0, 1.0);

  VI.ForceI(pins, 1.0);
  CHECK_CLOSE(1.0, VI.GetForceI(pins),      1e-9);
  CHECK_CLOSE(2.0, VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  VI.ForceI(pins, 50e-3);
  CHECK_CLOSE(50e-3, VI.GetForceI(pins),      1e-9);
  CHECK_CLOSE(100e-3, VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  VI.ForceI(pins, 5e-3);
  CHECK_CLOSE(5e-3, VI.GetForceI(pins),      1e-9);
  CHECK_CLOSE(10e-3, VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  VI.ForceI(pins, 500e-6);
  CHECK_CLOSE(500e-6, VI.GetForceI(pins),      1e-9);
  CHECK_CLOSE(1000e-6, VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  VI.ForceI(pins, 50e-6);
  CHECK_CLOSE(50e-6, VI.GetForceI(pins),      1e-9);
  CHECK_CLOSE(100e-6, VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  VI.ForceI(pins, 5.2e-6);
  CHECK_CLOSE(5.2e-6, VI.GetForceI(pins),      1e-9);
  CHECK_CLOSE(10e-6, VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  // force < 0.5A when railV = 20V
  VI.ForceV(pins, PADPS1_FORCEV_DEF, PADPS1_MAX_VOLTAGE_HI); // set to railV = 20V
  FloatM1D value1MD(pins.GetNumPins(), 0.5);
  value1MD[SITE_2] = -0.5;
  VI.ForceI(pins, value1MD);
  CHECK_CLOSE(value1MD, VI.GetForceI(pins), 1e-9);
  CHECK_CLOSE(2.0, VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  VI.ForceV(pins, PADPS1_FORCEV_DEF, PADPS1_MAX_VOLTAGE_LO); // restore

  // just set force voltage and driver should auto range
  VI.ForceI(pins, 1.0, 2.0);
  CHECK_CLOSE(1.0, VI.GetForceI(pins),      1e-9);
  CHECK_CLOSE(2.0, VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  VI.ForceI(pins, 50e-3, 2.0);
  CHECK_CLOSE(50e-3, VI.GetForceI(pins),      1e-9);
  CHECK_CLOSE(2.0,   VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  VI.ForceI(pins, 5e-3, 100e-3);
  CHECK_CLOSE( 5e-3, VI.GetForceI(pins),      1e-9);
  CHECK_CLOSE(100e-3, VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  VI.ForceI(pins, 500e-6, 10e-3);
  CHECK_CLOSE(500e-6, VI.GetForceI(pins),      1e-9);
  CHECK_CLOSE(  10e-3, VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  VI.ForceI(pins, 50e-6, 1000e-6);
  CHECK_CLOSE( 50e-6, VI.GetForceI(pins),      1e-9);
  CHECK_CLOSE(1000e-6, VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  VI.ForceI(pins, 5e-6, 50e-6);
  CHECK_CLOSE( 5e-6, VI.GetForceI(pins),      1e-9);
  CHECK_CLOSE(100e-6, VI.GetForceIRange(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  // force(pins,       type,       forceI,  forceRange, clamps)
  VI.Force(pins, VI_FORCE_I, 1.0,     2.0,        0.77);
  CHECK_CLOSE(1.0, VI.GetForceI(pins), 1e-9);
  CHECK_CLOSE(2.0, VI.GetForceIRange(pins), 1e-9);
  CHECK_CLOSE( 0.77, VI.GetClampVmax(pins), 1e-9);
  CHECK_CLOSE(-0.77, VI.GetClampVmin(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  // force(pins,       type,       forceValue, forceRange, clampMax, clampMin)
  VI.Force(pins, VI_FORCE_I, 0.4,        500e-3,     0.88,     -0.66);
  CHECK_CLOSE(0.4, VI.GetForceI(pins), 1e-9);
  CHECK_CLOSE(2, VI.GetForceIRange(pins), 1e-9);
  CHECK_CLOSE( 0.88, VI.GetClampVmax(pins), 1e-9);
  CHECK_CLOSE(-0.66, VI.GetClampVmin(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  // force(pins,       type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
  VI.Force(pins, VI_FORCE_I, 5e-3,        100e-3,     2.0,   0.77,     -0.55,     VI_FORCE_APPLY);
  CHECK_CLOSE(5e-3, VI.GetForceI(pins), 1e-9);
  CHECK_CLOSE(100e-3, VI.GetForceIRange(pins), 1e-9);
  CHECK_CLOSE(4.0, VI.GetMeasureVRange(pins), 1e-9);
  CHECK_CLOSE( 0.77, VI.GetClampVmax(pins), 1e-9);
  CHECK_CLOSE(-0.55, VI.GetClampVmin(pins), 1e-9);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

  // back to default states
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);
  VI.SetConfigIndependent(pins);
  VI.Force(pins, VI_FORCE_I, 0.0, PADPS1_MAX_IRANGE, PADPS1_CLAMPV_MAX_DEF, PADPS1_CLAMPV_MIN_MIN);
  VI.ForceV(pins, 0.0);
}
#endif

#ifdef ForceRailTesting
TEST(ForceRails) 
{
  PinML pins("pgGang1");

  double vforce(4.0);
  double vrange(8.0);
  double iclampMax(100e-3);
  double iclampMin(-100e-3);
  VI.Force(pins, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);  
  CHECK_CLOSE(vforce, VI.GetForceV(pins), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1.e-9);

  vforce = 10.0;
  vrange = 16.0;
  VI.Force(pins, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);
  CHECK_CLOSE(vforce, VI.GetForceV(pins), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_HI, VI.GetRailVmin(pins), 1.e-9);

  vforce = 2.0;
  vrange = 4.0;
  VI.Force(pins, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);
  CHECK_CLOSE(vforce, VI.GetForceV(pins), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1.e-9);

  vforce = 9.0;
  vrange = 16.0;
  VI.Force(pins, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);
  CHECK_CLOSE(vforce, VI.GetForceV(pins), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_HI, VI.GetRailVmin(pins), 1.e-9);

  double iforce(0.8);
  double irange(2.0);
  double vclampMax(4.0);
  double vclampMin(-2.0);
  VI.Force(pins, VI_FORCE_I, iforce, irange, vclampMax, vclampMin);
  CHECK_CLOSE(iforce, VI.GetForceI(pins), 1e-9);
  CHECK_CLOSE(irange, VI.GetForceIRange(pins), 1e-9);
  CHECK_CLOSE(vclampMax, VI.GetClampVmax(pins), 1e-9);
  CHECK_CLOSE(vclampMin, VI.GetClampVmin(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1.e-9);

  iforce = 0.0;
  irange = 100e-3;
  vclampMax = 8.0;
  VI.Force(pins, VI_FORCE_I, iforce, irange, vclampMax, vclampMin);
  CHECK_CLOSE(iforce, VI.GetForceI(pins), 1e-9);
  CHECK_CLOSE(irange, VI.GetForceIRange(pins), 1e-9);
  CHECK_CLOSE(vclampMax, VI.GetClampVmax(pins), 1e-9);
  CHECK_CLOSE(vclampMin, VI.GetClampVmin(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1.e-9);

  vforce = 8.5;
  vrange = 16.0;
  VI.Force(pins, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);
  CHECK_CLOSE(vforce, VI.GetForceV(pins), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_HI, VI.GetRailVmin(pins), 1.e-9);

  iforce = 0.5;
  irange = 2.0;
  vclampMax = 16.0;
  VI.Force(pins, VI_FORCE_I, iforce, irange, vclampMax, vclampMin);
  CHECK_CLOSE(iforce, VI.GetForceI(pins), 1e-9);
  CHECK_CLOSE(irange, VI.GetForceIRange(pins), 1e-9);
  CHECK_CLOSE(vclampMax, VI.GetClampVmax(pins), 1e-9);
  CHECK_CLOSE(vclampMin, VI.GetClampVmin(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_HI, VI.GetRailVmin(pins), 1.e-9);

  iforce = 0.0;
  vclampMax = 8.0;
  VI.Force(pins, VI_FORCE_I, iforce, irange, vclampMax, vclampMin);
  CHECK_CLOSE(iforce, VI.GetForceI(pins), 1e-9);
  CHECK_CLOSE(irange, VI.GetForceIRange(pins), 1e-9);
  CHECK_CLOSE(vclampMax, VI.GetClampVmax(pins), 1e-9);
  CHECK_CLOSE(vclampMin, VI.GetClampVmin(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1.e-9);

  vforce = 0.0;
  vrange = 8.0;
  VI.Force(pins, VI_FORCE_V, vforce, vrange, iclampMax, iclampMin);
  CHECK_CLOSE(vforce, VI.GetForceV(pins), 1e-9);
  CHECK_CLOSE(vrange, VI.GetForceVRange(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins), 1.e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1.e-9);
}
#endif

#ifdef TEST_Measure
TEST (Measure)
{
  DumpDebug0("Measure");
    
  PinML pins("pgAll");
  PinML pinsG1("pgGang1");
  PinM pin1("pin1");
  PinML pinsGangDyn(pins); // only use master channels
  pinsGangDyn -= "pin2";
  pinsGangDyn -= "pin3";
  CHECK(pins.Valid());
  CHECK(pinsG1.Valid());
  CHECK(pin1.Valid());
  CHECK(pinsGangDyn.Valid());

  int const numPins(pins.GetNumPins());
  int const pdxGangBy4(numPins - 1);
  int const pdxGangBy3(pdxGangBy4 - 1);
  int const pdxGangBy2(pdxGangBy3 - 2);
  int const pdxGangDyn(pdxGangBy2 - 4);

  int const numPinsDyn(pinsGangDyn.GetNumPins());
  int const pdxGangBy4Dyn(numPinsDyn - 1);
  int const pdxGangBy3Dyn(pdxGangBy4Dyn - 1);
  int const pdxGangBy2Dyn(pdxGangBy3Dyn - 2);
  int const pdxGangDynDyn(pdxGangBy2Dyn - 2);

  int const gangDynMult(3); // dynamic gang by 3
  VI.SetConfig(pin1, PADPS1_MAX_VOLTAGE_LO, PADPS1_MAX_CURRENT_LO * gangDynMult);

  DumpDebug1("Set/Get MeasureMethod API's");

  DumpDebug1("GetMeasureRefPins");
  VI.GetMeasureRefPins();

  // Test serial before parallel due to cache default state and ending up back in the default state
  enum { VIMeasureMethodSize=2 };
  MEASURE_METHOD methods[VIMeasureMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  for (int idx(0); idx < VIMeasureMethodSize; ++idx) {
    VI.SetMeasureMethod(methods[idx]);
    CHECK_EQUAL(methods[idx], VI.GetMeasureMethod());
  }

  // Test SetInvalidMeasureValue here to validate effects on results from ReadXxx
  DumpDebug1("SetInvalidMeasureValue");
  FloatM1D finvalid(numPins, UTL_FAIL_VALUE);
  finvalid[SITE_1][0]= -9999.9;
  VI.SetInvalidMeasureValue(pins, finvalid);
  DumpDebug1("GetInvalidMeasureValue");
  CHECK_CLOSE(finvalid, VI.GetInvalidMeasureValue(pins), 1e-10);
  VI.SetInvalidMeasureValue(pins, UTL_FAIL_VALUE);
  CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1e-10);

  DumpDebug1("SetMeasureVRange");
  FloatM1D fvalue(numPins, 1.0);
  fvalue[SITE_1] = 5.0;
  fvalue[SITE_1][0] = 3.0;
  fvalue[SITE_2][0] = 9.0;
  fvalue[SITE_2][1] = -1.0;
  FloatM1D fvalueM1Dexp(numPins, 4.0);
  fvalueM1Dexp[SITE_1] = 8.0;
  fvalueM1Dexp[SITE_1][0] = 4.0;
  fvalueM1Dexp[SITE_2][0] = 16.0;
  VI.SetMeasureVRange(pins, fvalue);
  CHECK_EQUAL(fvalueM1Dexp, VI.GetMeasureVRange(pins));
  VI.SetMeasureVRange(pins, PADPS1_MAX_VOLTAGE_HI); // default
  CHECK_EQUAL(PADPS1_MAX_VOLTAGE_HI, VI.GetMeasureVRange(pins));

  DumpDebug1("SetMeasureIRange");
  DumpDebug1("SetMeasureIRange without dynamic ganging");
  VI.SetConfigIndependent(pin1);
  fvalue = 0.11;
  fvalue[SITE_2] = 0.011;
  fvalue[SITE_1][0] = -1.1e-3;
  fvalue[SITE_2][0] = 101e-6;
  fvalue[SITE_1][1] = 11e-6;
  fvalue[SITE_2][1] = 6e-6;
//  fvalue[SITE_1][2] = 1e-6; // 5uA not supported
  fvalue[SITE_1][pdxGangBy2] = 1.5 * 2.0;
  fvalue[SITE_2][pdxGangBy2] = 0.02 * 2.0;
  fvalue[SITE_1][pdxGangBy2+1] = 0.002 * 2.0;
  fvalue[SITE_2][pdxGangBy2+1] = 20e-6 * 2.0;
  fvalue[SITE_1][pdxGangBy3] = 0.9 * 3.0;
  fvalue[SITE_2][pdxGangBy3] = 6e-6 * 3.0;
  fvalue[SITE_1][pdxGangBy4] = 0.5 * 4.0;
  fvalue[SITE_2][pdxGangBy4] = 2e-6 * 4.0;
  fvalueM1Dexp = PADPS1_MAX_IRANGE;
  fvalueM1Dexp[SITE_2] = 0.1;
  fvalueM1Dexp[SITE_1][0] = 0.01;
  fvalueM1Dexp[SITE_2][0] = 1e-3;
  fvalueM1Dexp[SITE_1][1] = 100e-6;
  fvalueM1Dexp[SITE_2][1] = 10e-6;
//  fvalueM1Dexp[SITE_1][2] = 5e-6; // 5uA not supported
  fvalueM1Dexp[SITE_1][pdxGangBy2] = 2.0 * 2.0;
  fvalueM1Dexp[SITE_2][pdxGangBy2] = 0.1 * 2.0;
  fvalueM1Dexp[SITE_1][pdxGangBy2+1] = 0.01 * 2.0;
  fvalueM1Dexp[SITE_2][pdxGangBy2+1] = 100e-6 * 2.0;
  fvalueM1Dexp[SITE_1][pdxGangBy3] = 2.0 * 3.0;
  fvalueM1Dexp[SITE_2][pdxGangBy3] = 10e-6 * 3.0;
  fvalueM1Dexp[SITE_1][pdxGangBy4] = 2.0 * 4.0;
  fvalueM1Dexp[SITE_2][pdxGangBy4] = /*5*/10e-6 * 4.0; // 5uA not supported
  FloatM fvalueMexp(PADPS1_MAX_IRANGE);
  VI.SetMeasureIRange(pins, fvalue);
  CHECK_EQUAL(fvalueM1Dexp, VI.GetMeasureIRange(pins));
  CHECK_EQUAL(fvalueM1Dexp, VI.GetForceIRange(pins));
  DumpCaptureM1D(VI.GetMeasureIRange(pins), fvalueM1Dexp);

  DumpDebug1("SetMeasureIRange with dynamic ganging");
  VI.SetConfig(pin1, PADPS1_MAX_VOLTAGE_LO, PADPS1_MAX_CURRENT_LO * gangDynMult);
  for (int idx(pdxGangDyn); idx < (pdxGangDyn + gangDynMult); ++idx) {
    fvalueM1Dexp[SITE_1][idx] = 2.0 * gangDynMult;
    fvalueM1Dexp[SITE_2][idx] = 1e-3 * gangDynMult;
  }
  {
    FloatM1D fvalue(numPinsDyn, 0.11);
    fvalue[SITE_2] = 0.011;
    fvalue[SITE_1][0] = 1.1e-3;
    fvalue[SITE_2][0] = 101e-6;
    fvalue[SITE_1][1] = 11e-6;
    fvalue[SITE_2][1] = 6e-6;
    //fvalue[SITE_1][2] = 1e-6; // 5uA not supported
    fvalue[SITE_1][pdxGangDynDyn] = 1.0 * gangDynMult;
    fvalue[SITE_2][pdxGangDynDyn] = 0.2e-3 * gangDynMult;
    fvalue[SITE_1][pdxGangBy2Dyn] = 1.5 * 2.0;
    fvalue[SITE_2][pdxGangBy2Dyn] = 0.02 * 2.0;
    fvalue[SITE_1][pdxGangBy2Dyn+1] = 0.002 * 2.0;
    fvalue[SITE_2][pdxGangBy2Dyn+1] = 20e-6 * 2.0;
    fvalue[SITE_1][pdxGangBy3Dyn] = 0.9 * 3.0;
    fvalue[SITE_2][pdxGangBy3Dyn] = 6e-6 * 3.0;
    fvalue[SITE_1][pdxGangBy4Dyn] = 0.5 * 4.0;
    fvalue[SITE_2][pdxGangBy4Dyn] = 2e-6 * 4.0;
    //DumpSamplesM1D(fvalue);
    VI.SetMeasureIRange(pinsGangDyn, fvalue);
    CHECK_EQUAL(fvalueM1Dexp, VI.GetMeasureIRange(pins));
    CHECK_EQUAL(fvalueM1Dexp, VI.GetForceIRange(pins));
    DumpCaptureM1D(VI.GetMeasureIRange(pins), fvalueM1Dexp);
    // back to default
    VI.SetMeasureIRange(pinsGangDyn, PADPS1_MAX_IRANGE);
  }
  fvalueM1Dexp = PADPS1_MAX_IRANGE;
  for (int idx(pdxGangDyn); idx < (pdxGangDyn + gangDynMult); ++idx)
    fvalueM1Dexp.SetValue(idx, fvalueMexp * gangDynMult);
  fvalueM1Dexp.SetValue(pdxGangBy2, fvalueMexp * 2.0);
  fvalueM1Dexp.SetValue(pdxGangBy2+1, fvalueMexp * 2.0);
  fvalueM1Dexp.SetValue(pdxGangBy3, fvalueMexp * 3.0);
  fvalueM1Dexp.SetValue(pdxGangBy4, fvalueMexp * 4.0);
  CHECK_EQUAL(fvalueM1Dexp, VI.GetMeasureIRange(pins));
  CHECK_EQUAL(fvalueM1Dexp, VI.GetForceIRange(pins));

  DumpDebug1("SetMeasureSamples");
  UnsignedM1D ivalue(numPins, 1);
  ivalue[SITE_1] = 16;
  VI.SetMeasureSamples(pins, ivalue);
  CHECK_EQUAL(ivalue, VI.GetMeasureSamples(pins));

  DumpDebug1("SetMeasureDelay");
  fvalue[SITE_1] = 22e-6;
  fvalue[SITE_1][0] = 33e-6;
  fvalue[SITE_2] = 11e-6;
  fvalue[SITE_2][0] = 4.1e-6;
  fvalueM1Dexp = fvalue;
  VI.SetMeasureDelay(pins, fvalue);
  CHECK_EQUAL(fvalueM1Dexp, VI.GetMeasureDelay(pins));
  VI.SetMeasureDelay(pins, PADPS1_MEASURE_SAMPLE_PERIOD_DEF);
  CHECK_EQUAL(PADPS1_MEASURE_SAMPLE_PERIOD_DEF, VI.GetMeasureDelay(pins));

  DumpDebug1ML("StartMeasure average atomic no trigger");
  UnsignedM1D isamples1D(numPins, 4); // sw avg
  isamples1D[SITE_1][0] = 20; // sw avg
  isamples1D[SITE_2] = 10; // sw avg
  VI.SetMeasureSamples(pins, isamples1D);
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
  CHECK_EQUAL(false, VI.Wait(pins));  // should not timeout in sim.
  DumpDebug1ML("ReadMeasureCount");
  UnsignedM1D iresult1D(numPins, 0);
  VI.ReadMeasureCount(pins, iresult1D, static_cast<UnsignedM>(UTL_VOID));
  CHECK_EQUAL(isSim() ? 0 : 1, iresult1D);
  DumpDebug1ML("ReadMeasureAverage V");
  FloatM1D fresult1D(numPins+2, -1.0);
  FloatM1D fresult1Dexp(numPins+2, 0.0);
  fresult1Dexp.SetValue(numPins, -1.0);
  fresult1Dexp.SetValue(numPins+1, -1.0);
  VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(fresult1Dexp, fresult1D, 1e-10);
  DumpCaptureM1D(fresult1D, fresult1Dexp);
  DumpDebug1ML("ReadMeasureSamples V");
  FloatM2D fresult2D(numPins, 12, -1.0);
  FloatM2D fresult2Dexp(numPins, 12, 0.0);
  for (int idx(1); idx < numPins; ++idx) {
    fvalueMexp = UTL_FAIL_VALUE;
    fresult2Dexp.SetValue(idx, 10, fvalueMexp);
    fresult2Dexp.SetValue(idx, 11, fvalueMexp);
    fvalueMexp[SITE_2] = 0.0;
    for (int jdx(4); jdx < 10; ++jdx)
      fresult2Dexp.SetValue(idx, jdx, fvalueMexp);
  }
  fvalueMexp = UTL_FAIL_VALUE;
  fvalueMexp[SITE_1] = 0.0;
  fresult2Dexp.SetValue(0, 10, fvalueMexp);
  fresult2Dexp.SetValue(0, 11, fvalueMexp);
  VI.ReadMeasureSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
  CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
  DumpCaptureM2D(fresult2D, fresult2Dexp);
  { // must use pinsGangDyn (without slave pins for any I related APIs
    DumpDebug1ML("ReadMeasureAverage I");
    VI.StartMeasure(pinsGangDyn, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    CHECK_EQUAL(false, VI.Wait(pins));  // should not timeout in sim.
    FloatM1D fresult1D(numPinsDyn+2, -1.0);
    FloatM1D fresult1Dexp(numPinsDyn+2, 0.0);
    fresult1Dexp.SetValue(numPinsDyn, -1.0);
    fresult1Dexp.SetValue(numPinsDyn+1, -1.0);
    VI.ReadMeasureAverage(pinsGangDyn, fresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_CLOSE(fresult1Dexp, fresult1D, 1e-10);
    DumpCaptureM1D(fresult1D, fresult1Dexp);
    DumpDebug1ML("ReadMeasureSamples I");
    FloatM2D fresult2D(numPinsDyn, 12, -1.0);
    FloatM2D fresult2Dexp(numPinsDyn, 12, 0.0);
    for (int idx(1); idx < numPinsDyn; ++idx) {
      fvalueMexp = UTL_FAIL_VALUE;
      fresult2Dexp.SetValue(idx, 10, fvalueMexp);
      fresult2Dexp.SetValue(idx, 11, fvalueMexp);
      fvalueMexp[SITE_2] = 0.0;
      if (idx == pdxGangDynDyn) fvalueMexp[SITE_2] *= gangDynMult;
      if (idx == pdxGangBy2Dyn || idx == pdxGangBy2Dyn+1)  fvalueMexp[SITE_2] *= 2.0;
      if (idx == pdxGangBy3Dyn) fvalueMexp[SITE_2] *= 3.0;
      if (idx == pdxGangBy4Dyn) fvalueMexp[SITE_2] *= 4.0;
      for (int jdx(4); jdx < 10; ++jdx)
        fresult2Dexp.SetValue(idx, jdx, fvalueMexp);
    }
    fvalueMexp = UTL_FAIL_VALUE;
    fvalueMexp[SITE_1] = 0.0;
    fresult2Dexp.SetValue(0, 10, fvalueMexp);
    fresult2Dexp.SetValue(0, 11, fvalueMexp);
    VI.ReadMeasureSamples(pinsGangDyn, fresult2D, static_cast<FloatM2D>(UTL_VOID));
    CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
    DumpCaptureM2D(fresult2D, fresult2Dexp);
  }
#if 0
  VI.InitializeMeasure(pins);
  CHECK_EQUAL(1, VI.GetMeasureSamples(pins));
  CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
  CHECK_CLOSE(5.04e-6, VI.GetMeasureDelay(pins), 1e-9);
  CHECK_CLOSE(1.0, VI.GetMeasureIRange(pins), 1e-9);
  CHECK_CLOSE(8.0, VI.GetMeasureVRange(pins), 1e-9);
  CHECK_CLOSE(2e33,VI.GetInvalidMeasureValue(pins), 1e-9);

  ////////////////////////////////////////////////
  // following APIs need additional tests in HUT 
  ////////////////////////////////////////////////
  FloatM1D dataM1D(numPins, 1);
  FloatM1D simDataM1D(numPins, 3.1415926);
  VI.MeasureVAverage(pins, dataM1D, simDataM1D);

  FloatM2D dataM2D;
  FloatM2D simDataM2D;
  VI.MeasureVSamples(pins, dataM2D, simDataM2D);
    
  VI.MeasureIAverage(pins, dataM1D, simDataM1D);
  VI.MeasureISamples(pins, dataM2D, simDataM2D);

  VI.ClearMeasurements(pins);

  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
#endif
  VI.SetConfigIndependent(pin1);
}
#endif

#ifdef TEST_Timeout
TEST (Timeout)
{
  DumpDebug0("Timeout");

  PinML pins("pgAll");
  CHECK(pins.Valid());

  double const timeoutOri(VI.GetTimeout()); // store original timeout value
  double const timeout(10.0);
  VI.SetTimeout(timeout);
  CHECK_CLOSE(timeout, VI.GetTimeout(), 1e-9);
  TIME.StartTimer();
  CHECK_EQUAL(false, VI.Wait(pins)); // further testing in HUT
  CHECK(timeout > TIME.StopTimer());

  VI.SetTimeout(timeoutOri); // restore original timeout value
  CHECK_CLOSE(timeoutOri, VI.GetTimeout(), 1e-9);
}
#endif

#ifdef TEST_Alarms
TEST (Alarms)
{
  DumpDebug0("Alarms");

  PinML pins("pgAll");
  CHECK(pins.Valid());

  IntM1D alarms = VI.ReadAlarms(pins);   // needs testing in HUT
}
#endif

#ifdef TEST_Misc
TEST (Misc)
{
  DumpDebug0("Misc");

  PinML pins("pgAll");
  CHECK(pins.Valid());

  int numPins = pins.GetNumPins();

  // ReadDutyCycleCredit() always returns 1.0 for pa-dps1
  CHECK_CLOSE(1.0, VI.ReadDutyCycleCredit(pins), 1e-9);

//  VI.EnableAutomaticRails(pins);
//  VI.GetAutoRailsState(pins);
  // SetRailsV()
  VI.SetRailsV(pins, 0.77, 0.11);
  CHECK_CLOSE(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pins), 1e-9);
  CHECK_CLOSE(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins), 1e-9);
}
#endif



#ifdef TEST_NoFaultStatements
TEST (NoFaultStatements)
{
  DumpDebug0("NoFault Statements");

  PinML pins("pgAll");
  CHECK(pins.Valid());

  int numPins  = pinb1c12.GetNumPins();

  // VI_ACCURACY_LOW doesn't fault 
  VI.SetAccuracy(pinb1c12, VI_ACCURACY_LOW);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pinb1c12));

  VI.SetAccuracy(pinb1c12, VI_ACCURACY_HIGH);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pinb1c12));

  // VI_CONFIG_PULSED doesn't fault
  VI.SetConfig(pinb1c12, 0.5, 0.5, VI_CONFIG_PULSED);
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinb1c12));

  VI.SetConfig(pinb1c12, 0.5, 0.5, VI_CONFIG_CONTINUOUS);
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinb1c12));
}
#endif


#ifdef TEST_Validation
TEST(Validation)
{
  DumpDebug0("Validation");

  PinML pins("pgAll");
  CHECK(pins.Valid());

  VI.Initialize(pins);

  FloatM1D        maxV(pins.GetNumPins(), 0.0);
  FloatM1D        maxI(pins.GetNumPins(), 0.0);
  VIConfigModeM1D mode(pins.GetNumPins(), VI_CONFIG_PULSED);

  maxV = VI.GetConfigV(pins);
  maxI = VI.GetConfigI(pins);
  mode = VI.GetConfigMode(pins);

  DumpDebug1("SetConfig maxV out of range - should cause fault");
  VI.SetConfig(pins, 8.1, 0.81, VI_CONFIG_CONTINUOUS);
    
  // check Cache didn't change
  CHECK_CLOSE(maxV, VI.GetConfigV(pins), 1e-6);
  CHECK_CLOSE(maxI, VI.GetConfigI(pins), 1e-6);
  CHECK_EQUAL(mode, VI.GetConfigMode(pins));


  VIConnectPathM1D connectPath = VI.GetConnectPath(pins);
  VIConnectModeM1D connectMode = VI.GetConnectMode(pins);

  DumpDebug1("Connect invalid mode VI_MODE_THROUGH - should cause fault");
  VI.Connect(pins, VI_TO_DUT, VI_MODE_THROUGH);

  // verify 'invalid' Connect() did not change the cache
  CHECK_EQUAL(connectPath, VI.GetConnectPath(pins));
  CHECK_EQUAL(connectMode, VI.GetConnectMode(pins));


  DumpDebug1("Connect invalid path VI_LOOPBACK - should cause fault");
  VI.Connect(pins, VI_LOOPBACK, VI_MODE_THROUGH);

  // verify 'invalid' Connect() did not change the cache
  CHECK_EQUAL(connectPath, VI.GetConnectPath(pins));
  CHECK_EQUAL(connectMode, VI.GetConnectMode(pins));

  VIConnectModeM1D dzConnectMode = VI.GetConnectDZMode(pins);

  DumpDebug1("ConnectDZ invalid mode VI_MODE_REMOTE_HIZ - should cause fault");
  VI.ConnectDZ(pins, VI_MODE_REMOTE_HIZ);

  DumpDebug1("ConnectDZ invalid mode VI_MODE_VM - should cause fault");
  VI.ConnectDZ(pins, VI_MODE_VM);
  CHECK_EQUAL(dzConnectMode, VI.GetConnectDZMode(pins));

  DumpDebug1("ConnectMeasureTrigger non existing syncref specified - should cause fault");
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "NonExisting");

  DumpDebug1("ConnectMeasureTrigger non existing syncref specified - should cause fault");
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "NonExisting");

  DumpDebug1("SetClampsI clamps out of range - should cause fault");
  VI.SetClampsI(pins, 1.1);

  DumpDebug1("SetClampsI Imax out of range - should cause fault");
  VI.SetClampsI(pins, 1.1, -1.0);

  DumpDebug1("SetClampsI Imin out of range - should cause fault");
  VI.SetClampsI(pins, 1.0, -1.1);
    
  DumpDebug1("ForceV force value greater than PADPS1_MAX_VOLTAGE - should cause fault");
  VI.ForceV(pins,  8.1);

  DumpDebug1("ForceV force value less than PADPS1_MIN_VOLTAGE - should cause fault");
  VI.ForceV(pins, -2.1);

  DumpDebug1("ForceV force value greater than the range - should cause fault");
  VI.ForceV(pins,  2.0, 1.0);

  DumpDebug1("ForceI force value greater than PADPS1_MAX_CURRENT - should cause fault");
  VI.ForceI(pins,  1.1);

  DumpDebug1("ForceI force value less than PADPS1_MIN_CURRENT - should cause fault");
  VI.ForceI(pins,  -1.1);

  DumpDebug1("ForceI force value greater than the range - should cause fault");
  VI.ForceI(pins,  0.9, 500e-3);

  DumpDebug1("SetMeasureDelay delay value greater than 5mS - should cause fault");
  VI.SetMeasureDelay(pins, 5.1e-3);

  DumpDebug1("StartMeasure invalid measure mode VI_MEASURE_RAIL_MAX should cause fault");
  VI.StartMeasure(pins, VI_MEASURE_RAIL_MAX, VI_MEASURE_SAMPLES);

  DumpDebug1("StartMeasure invalid measure mode VI_MEASURE_RAIL_MIN should cause fault");
  VI.StartMeasure(pins, VI_MEASURE_RAIL_MIN, VI_MEASURE_SAMPLES);

  DumpDebug1("StartMeasure invalid measure mode VI_MEASURE_MS_HS should cause fault");
  VI.StartMeasure(pins, VI_MEASURE_MS_HS, VI_MEASURE_SAMPLES);

  DumpDebug1("StartMeasure invalid measure mode VI_MEASURE_MS_LS should cause fault");
  VI.StartMeasure(pins, VI_MEASURE_MS_LS, VI_MEASURE_SAMPLES);

  DumpDebug1("StartMeasure invalid measure mode VI_MEASURE_VCHARGE should cause fault");
  VI.StartMeasure(pins, VI_MEASURE_VCHARGE, VI_MEASURE_SAMPLES);
}
#endif

#ifdef TEST_ParallelChannels_IIA
TEST (ParallelChannels_IIA)
{
  DumpDebug0("Parallel Channels IIA (using .uno)");

  // 2 channels ganged
  PinML padps1Gang2Pin = "padps1Gang2";
  CHECK(padps1Gang2Pin.Valid());

  // 3 channels ganged (master chan 1)
  PinML padps1Gang3APin = "padps1Gang3A";
  CHECK(padps1Gang3APin.Valid());

  // 3 channels ganged (master chan 5)
  PinML padps1Gang3BPin = "padps1Gang3B";
  CHECK(padps1Gang3BPin.Valid());

  // 4 channels ganged (master chan 1)
  PinML padps1Gang4APin = "padps1Gang4A";
  CHECK(padps1Gang4APin.Valid());

  // 4 channels ganged (master chan 5)
  PinML padps1Gang4BPin = "padps1Gang4B";
  CHECK(padps1Gang4BPin.Valid());

  // 5 channels ganged (master chan 1)
  PinML padps1Gang5Pin = "padps1Gang5";
  CHECK(padps1Gang5Pin.Valid());

  // 6 channels ganged (master chan 1)
  PinML padps1Gang6Pin = "padps1Gang6";
  CHECK(padps1Gang6Pin.Valid());

  // 7 channels ganged (master chan 1)
  PinML padps1Gang7Pin = "padps1Gang7";
  CHECK(padps1Gang7Pin.Valid());

  // 8 channels ganged (master chan 1)
  PinML padps1Gang8Pin = "padps1Gang8";
  CHECK(padps1Gang8Pin.Valid());


  FloatS1D min, max;

  VI.GetConstraints(padps1Gang2Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-2.0, min, 0.001);
  CHECK_CLOSE( 2.0, max, 0.001);

  VI.ForceI(padps1Gang2Pin, 1.5);

  FloatM1D result  (padps1Gang2Pin.GetNumPins(), 0.00);
  FloatM1D simValue(padps1Gang2Pin.GetNumPins(), 1.48);
  VI.MeasureIAverage(padps1Gang2Pin, result, simValue);

  VI.GetConstraints(padps1Gang3APin, VI_CONSTR_IMEASURE, max, min);
  CHECK_CLOSE( 3.0, max, 0.001);
  CHECK_CLOSE(-3.0, min, 0.001);

  VI.ForceI(padps1Gang3APin, 2.5);

  VI.GetConstraints(padps1Gang3BPin, VI_CONSTR_IMEASURE, max, min);
  CHECK_CLOSE( 3.0, max, 0.001);
  CHECK_CLOSE(-3.0, min, 0.001);

  VI.GetConstraints(padps1Gang4APin, VI_CONSTR_IMEASURE, max, min);
  CHECK_CLOSE( 4.0, max, 0.001);
  CHECK_CLOSE(-4.0, min, 0.001);

  VI.ForceI(padps1Gang4APin, 3.5);

  VI.GetConstraints(padps1Gang4BPin, VI_CONSTR_IMEASURE, max, min);
  CHECK_CLOSE( 4.0, max, 0.001);
  CHECK_CLOSE(-4.0, min, 0.001);

  VI.GetConstraints(padps1Gang5Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE( 5.0, max, 0.001);
  CHECK_CLOSE(-5.0, min, 0.001);

  VI.ForceI(padps1Gang5Pin, 4.5);

  VI.GetConstraints(padps1Gang6Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE( 6.0, max, 0.001);
  CHECK_CLOSE(-6.0, min, 0.001);

  VI.ForceI(padps1Gang6Pin, 5.5);

  VI.GetConstraints(padps1Gang7Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE( 7.0, max, 0.001);
  CHECK_CLOSE(-7.0, min, 0.001);

  VI.ForceI(padps1Gang7Pin, 6.5);

  VI.GetConstraints(padps1Gang8Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE( 8.0, max, 0.001);
  CHECK_CLOSE(-8.0, min, 0.001);

  VI.ForceI(padps1Gang8Pin, 7.5);
}
#endif

#ifdef TEST_ParallelChannels_IIB
TEST (ParallelChannels_IIB)
{
  DumpDebug0("Parallel Channels IIB (using .uno)");

  FloatS1D min, max;

  // 2 channels ganged
  PinML padps1Gang2Pin = "padps1Gang2";
  CHECK(padps1Gang2Pin.Valid());
  CHECK_EQUAL(2, GetNumParallelChannels(padps1Gang2Pin));
  VI.GetConstraints(padps1Gang2Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-2.0, min, 0.001);
  CHECK_CLOSE( 2.0, max, 0.001);
  VI.SetConfigIndependent(padps1Gang2Pin);
  CHECK_EQUAL(1, GetNumParallelChannels(padps1Gang2Pin));
  VI.GetConstraints(padps1Gang2Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-1.0, min, 0.001);
  CHECK_CLOSE( 1.0, max, 0.001);


  // 3 channels ganged (master chan 1)
  PinML padps1Gang3APin = "padps1Gang3A";
  CHECK(padps1Gang3APin.Valid());
  VI.GetConstraints(padps1Gang3APin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-3.0, min, 0.001);
  CHECK_CLOSE( 3.0, max, 0.001);
  CHECK_EQUAL(3, GetNumParallelChannels(padps1Gang3APin));
  VI.SetConfigIndependent(padps1Gang3APin);
  CHECK_EQUAL(1, GetNumParallelChannels(padps1Gang3APin));
  VI.GetConstraints(padps1Gang3APin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-1.0, min, 0.001);
  CHECK_CLOSE( 1.0, max, 0.001);

  // 3 channels ganged (master chan 5)
  PinML padps1Gang3BPin = "padps1Gang3B";
  CHECK(padps1Gang3BPin.Valid());
  VI.GetConstraints(padps1Gang3BPin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-3.0, min, 0.001);
  CHECK_CLOSE( 3.0, max, 0.001);
  CHECK_EQUAL(3, GetNumParallelChannels(padps1Gang3BPin));
  VI.SetConfigIndependent(padps1Gang3BPin);
  CHECK_EQUAL(1, GetNumParallelChannels(padps1Gang3BPin));
  VI.GetConstraints(padps1Gang3BPin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-1.0, min, 0.001);
  CHECK_CLOSE( 1.0, max, 0.001);

  // 4 channels ganged (master chan 1)
  PinML padps1Gang4APin = "padps1Gang4A";
  CHECK(padps1Gang4APin.Valid());
  VI.GetConstraints(padps1Gang4APin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-4.0, min, 0.001);
  CHECK_CLOSE( 4.0, max, 0.001);
  CHECK_EQUAL(4, GetNumParallelChannels(padps1Gang4APin));
  VI.SetConfigIndependent(padps1Gang4APin);
  CHECK_EQUAL(1, GetNumParallelChannels(padps1Gang4APin));
  VI.GetConstraints(padps1Gang4APin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-1.0, min, 0.001);
  CHECK_CLOSE( 1.0, max, 0.001);

  // 4 channels ganged (master chan 5)
  PinML padps1Gang4BPin = "padps1Gang4B";
  CHECK(padps1Gang4BPin.Valid());
  VI.GetConstraints(padps1Gang4BPin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-4.0, min, 0.001);
  CHECK_CLOSE( 4.0, max, 0.001);
  CHECK_EQUAL(4, GetNumParallelChannels(padps1Gang4BPin));
  VI.SetConfigIndependent(padps1Gang4BPin);
  CHECK_EQUAL(1, GetNumParallelChannels(padps1Gang4BPin));
  VI.GetConstraints(padps1Gang4BPin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-1.0, min, 0.001);
  CHECK_CLOSE( 1.0, max, 0.001);

  // 5 channels ganged (master chan 1)
  PinML padps1Gang5Pin = "padps1Gang5";
  CHECK(padps1Gang5Pin.Valid());
  VI.GetConstraints(padps1Gang5Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-5.0, min, 0.001);
  CHECK_CLOSE( 5.0, max, 0.001);
  CHECK_EQUAL(5, GetNumParallelChannels(padps1Gang5Pin));
  VI.SetConfigIndependent(padps1Gang5Pin);
  CHECK_EQUAL(1, GetNumParallelChannels(padps1Gang5Pin));
  VI.GetConstraints(padps1Gang5Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-1.0, min, 0.001);
  CHECK_CLOSE( 1.0, max, 0.001);

  // 6 channels ganged (master chan 1)
  PinML padps1Gang6Pin = "padps1Gang6";
  CHECK(padps1Gang6Pin.Valid());
  VI.GetConstraints(padps1Gang6Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-6.0, min, 0.001);
  CHECK_CLOSE( 6.0, max, 0.001);
  CHECK_EQUAL(6, GetNumParallelChannels(padps1Gang6Pin));
  VI.SetConfigIndependent(padps1Gang6Pin);
  CHECK_EQUAL(1, GetNumParallelChannels(padps1Gang6Pin));
  VI.GetConstraints(padps1Gang6Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-1.0, min, 0.001);
  CHECK_CLOSE( 1.0, max, 0.001);

  // 7 channels ganged (master chan 1)
  PinML padps1Gang7Pin = "padps1Gang7";
  CHECK(padps1Gang7Pin.Valid());
  VI.GetConstraints(padps1Gang7Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-7.0, min, 0.001);
  CHECK_CLOSE( 7.0, max, 0.001);
  CHECK_EQUAL(7, GetNumParallelChannels(padps1Gang7Pin));
  VI.SetConfigIndependent(padps1Gang7Pin);
  CHECK_EQUAL(1, GetNumParallelChannels(padps1Gang7Pin));
  VI.GetConstraints(padps1Gang7Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-1.0, min, 0.001);
  CHECK_CLOSE( 1.0, max, 0.001);

  // 8 channels ganged (master chan 1)
  PinML padps1Gang8Pin = "padps1Gang8";
  CHECK(padps1Gang8Pin.Valid());
  VI.GetConstraints(padps1Gang8Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-8.0, min, 0.001);
  CHECK_CLOSE( 8.0, max, 0.001);
  CHECK_EQUAL(8, GetNumParallelChannels(padps1Gang8Pin));
  VI.SetConfigIndependent(padps1Gang8Pin);
  CHECK_EQUAL(1, GetNumParallelChannels(padps1Gang8Pin));
  VI.GetConstraints(padps1Gang8Pin, VI_CONSTR_IMEASURE, max,  min);
  CHECK_CLOSE(-1.0, min, 0.001);
  CHECK_CLOSE( 1.0, max, 0.001);
}
#endif


#define ORIGINAL_UNIT_TEST_FROM_droth_xxxxx_view
#ifdef ORIGINAL_UNIT_TEST_FROM_droth_xxxxx_view

#ifdef TEST_ConnectDisconnectSetGetM
TEST(ConnectDisconnectSetGetM)
{   // Legal and illegal analog bus connections, et al.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("ConnectDisconnectSetGetM");

  // Connect Execute
  VI.Connect         (pinb1c12, VI_TO_DUT, VI_MODE_REMOTE);
  VI.SetSwitchMode   (pinb1c12, VI_SWITCH_AUTO);
  VI.ConnectTrigger  (pinb1c12, "syncRef1");
  // Connect Get
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pinb1c12));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectHSMode(pinb1c12));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectLSMode(pinb1c12));
  CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pinb1c12));
  CHECK_EQUAL("syncRef1", VI.GetTriggerSyncRef(pinb1c12));
  VI.ConnectTrigger  (pinb1c12, "syncRef2");
  CHECK_EQUAL("syncRef2", VI.GetTriggerSyncRef(pinb1c12));
  // One board different channels.
  VI.Disconnect (pinb1c12);
  VI.Connect    (pinb1c12, VI_TO_ABUS, VI_MODE_LOCAL, VI_MODE_LOCAL);
  CHECK_EQUAL(VI_TO_ABUS1, VI.GetConnectPath(pinb1c12));  // Sites are different
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectHSMode(pinb1c12));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectLSMode(pinb1c12));

#ifdef DO_BOARD_2_TESTS
  // Two boards, same channel.
  VI.Disconnect (pinb1c12);
  VI.Connect    (pinb12c1, VI_TO_ABUS, VI_MODE_LOCAL, VI_MODE_LOCAL);
  CHECK_EQUAL(VI_TO_ABUS1, VI.GetConnectPath(pinb12c1));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectHSMode(pinb12c1));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectLSMode(pinb12c1));
#endif // DO_BOARD_2_TESTS

  VI.DisconnectTrigger (pinb1c12);
  VI.Disconnect      (pinb1c12);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pinb1c12));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectHSMode(pinb1c12)); // Random choice on disconnect.
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectLSMode(pinb1c12));
  CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pinb1c12));
  CHECK_EQUAL("", VI.GetTriggerSyncRef(pinb1c12));

  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_ConnectDisconnectSetGetML
TEST(ConnectDisconnectSetGetML)
{   // Legal and illegal analog bus connections, et al.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("ConnectDisconnectSetGetML");

  // Connect Execute
  VI.Connect         (pinb1c12, VI_TO_DUT, VI_MODE_REMOTE);
  VI.SetSwitchMode   (pinb1c12, VI_SWITCH_AUTO);
  VI.ConnectTrigger  (pinb1c12, "syncRef1");
  // Connect Get
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pinb1c12));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectHSMode(pinb1c12));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectLSMode(pinb1c12));
  CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pinb1c12));
  CHECK_EQUAL("syncRef1", VI.GetTriggerSyncRef(pinb1c12[0]));
  VI.ConnectTrigger  (pinb1c12, "syncRef2");
  CHECK_EQUAL("syncRef2", VI.GetTriggerSyncRef(pinb1c12[0]));

  // One board different channels.
  VI.Disconnect (pinb1c12);
  VI.Connect    (pinb1c12, VI_TO_ABUS, VI_MODE_LOCAL, VI_MODE_LOCAL);
  CHECK_EQUAL(VI_TO_ABUS1, VI.GetConnectPath(pinb1c12));  // Sites are different
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectHSMode(pinb1c12));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectLSMode(pinb1c12));

#ifdef DO_BOARD_2_TESTS
  // Two boards, same channel.
  VI.Disconnect (pinb1c12);
  VI.Connect    (pinb12c1, VI_TO_ABUS, VI_MODE_LOCAL, VI_MODE_LOCAL);
  CHECK_EQUAL(VI_TO_ABUS1, VI.GetConnectPath(pinb12c1));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectHSMode(pinb12c1));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectLSMode(pinb12c1));
#endif // DO_BOARD_2_TESTS

  VI.DisconnectTrigger (pinb1c12);
  VI.Disconnect      (pinb1c12);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pinb1c12));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectHSMode(pinb1c12)); // Random choice on disconnect.
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectLSMode(pinb1c12));
  CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pinb1c12));
  CHECK_EQUAL("", VI.GetTriggerSyncRef(pinb1c12[0]));

  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_MeasureSenseSetGetM
TEST(MeasureSenseSetGetM)
{   // Measure sense sets and gets.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("MeasureSenseSetGetM");

  //    VI.ConnectMS    (pinb1c12);
  //    ConnectStateM connected    = VI.GetMSState (pinb1c12);
  //    VI.DisconnectMS (pinb1c12);
  //    ConnectStateM disconnected = VI.GetMSState (pinb1c12);
  // 
  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_MeasureSenseSetGetML
TEST(MeasureSenseSetGetML)
{   // Measure sense sets and gets.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("MeasureSenseSetGetML");

  //    VI.ConnectMS    (pinb1c12);
  //    ConnectStateM1D connected    = VI.GetMSState (pinb1c12);
  //    VI.DisconnectMS (pinb1c12);
  //    ConnectStateM1D disconnected = VI.GetMSState (pinb1c12);
  // 
  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_GateOnOffSetGetM
TEST(GateOnOffSetGetM)
{   // Hot switch and gate switch.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("GateOnOffSetGetM");

  VI.Gate(pinb1c12, VI_GATE_ON);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pinb1c12));
  VI.Gate(pinb1c12, VI_GATE_OFF_LOZ);
  CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pinb1c12));
  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_GateOnOffSetGetML
TEST(GateOnOffSetGetML)
{   // Hot switch and gate switch.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("GateOnOffSetGetML");

  VI.Gate(pinb1c12, VI_GATE_ON);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pinb1c12));
  VI.Gate(pinb1c12, VI_GATE_OFF_LOZ);
  CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pinb1c12));
  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_GateControlSetGetM
TEST(GateControlSetGetM)
{   // Hot switch and gate switch.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("GateControlSetGetM");

  VI.Gate            (pinb1c12, VI_GATE_ON);
  //    VI.SetGateMode     (pinb1c12, VI_GATE_TRIGGERED);
  //    VI.SetGateTime     (pinb1c12, 0.0010);
  VI.Gate            (pinb1c12, VI_GATE_OFF_LOZ);
  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_GateControlSetGetML
TEST(GateControlSetGetML)
{   // Hot switch and gate switch.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("GateControlSetGetML");

  VI.Gate            (pinb1c12, VI_GATE_ON);
  //    VI.SetGateMode     (pinb1c12, VI_GATE_TRIGGERED);
  //    VI.SetGateTime     (pinb1c12, 0.0010);
  VI.Gate            (pinb1c12, VI_GATE_OFF_LOZ);
  VI.SetDebugTrace (0);
}
#endif

FloatM1D TestM2DToM1D ()
{
  FloatM2D test1 (1, 2, 15.0);
  double x11M = test1[SITE_1][0][0];
  double x21M = test1[SITE_2][0][1];
  double x12M = test1[SITE_1][0][0];
  double x22M = test1[SITE_2][0][1];
  return test1[0];
}

//TEST(M2DToM1DConversion)
//{
//    FloatM2D test1 (1, 2, 18.0);
//    double x11M = test1[SITE_1][0][0];
//    double x21M = test1[SITE_2][0][1];
//    double x12M = test1[SITE_1][0][0];
//    double x22M = test1[SITE_2][0][1];
//    FloatM1D test2 = test1[0];
//    double xx11M = test2[SITE_1][0];
//    double xx12M = test2[SITE_2][0];
//    double xx21M = test2[SITE_1][1];
//    double xx22M = test2[SITE_2][1];
//    FloatM1D test3 = TestM2DToM1D();
//    double xxx11M = test3[SITE_1][0];
//    double xxx12M = test3[SITE_2][0];
//    double xxx21M = test3[SITE_1][1];
//    double xxx22M = test3[SITE_2][1];
//}

#ifdef TEST_ConnectForceMeasureOnePin
TEST(ConnectForceMeasureOnePin)
{
  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("ConnectForceMeasureOnePin");

  VI.Connect(pinb1c12ML, VI_TO_DUT, VI_MODE_REMOTE);
  myDM.Wait(0.1);
  VI.Gate (pinb1c12ML, VI_GATE_ON);
  VI.ForceV (pinb1c12ML, 5.0, 5.0);
  myDM.Wait(0.1);
  VI.SetMeasureSamples (pinb1c12ML, 2);
  VI.SetMeasureDelay   (pinb1c12ML, 0.0006);
  FloatM   measuredVoltageAverageM = VI.MeasureVAverage (pinb1c12M, 5.0);
  VI.ForceV (pinb1c12ML, 6.0, 10.0);
  myDM.Wait(0.1);
  FloatM1D measuredVoltageSamplesM = VI.MeasureVSamples (pinb1c12M, FloatM1D (2, 6.0));
  double xxx11M = measuredVoltageSamplesM[SITE_1][0];
  double xxx12M = measuredVoltageSamplesM[SITE_2][0];
  double xxx21M = measuredVoltageSamplesM[SITE_1][1];
  double xxx22M = measuredVoltageSamplesM[SITE_2][1];
  VI.ForceV (pinb1c12ML, 7.0, 10.0);
  myDM.Wait(0.1);
  FloatM1D measuredVoltageAverageML = VI.MeasureVAverage (pinb1c12ML, FloatM1D (pinb1c12ML.GetNumPins(), 7.0));
  VI.ForceV (pinb1c12ML, 8.0, 10.0);
  myDM.Wait(0.1);
  FloatM2D measuredVoltageSamplesML = VI.MeasureVSamples (pinb1c12ML, FloatM2D (pinb1c12ML.GetNumPins(), 2, 8.0));
  VI.Gate (pinb1c12ML, VI_GATE_OFF_LOZ);
  VI.Disconnect (pinb1c12ML);
  VI.SetDebugTrace (0);

  myDM.Wait(0.1);
  CHECK(measuredVoltageAverageM  > (5.0 - VOLTAGE_EPSILON) && measuredVoltageAverageM  < 5.0 + VOLTAGE_EPSILON);
  CHECK(measuredVoltageSamplesM  > (6.0 - VOLTAGE_EPSILON) && measuredVoltageSamplesM  < 6.0 + VOLTAGE_EPSILON);
  CHECK(measuredVoltageAverageML > (7.0 - VOLTAGE_EPSILON) && measuredVoltageAverageML < 7.0 + VOLTAGE_EPSILON);
  CHECK(measuredVoltageSamplesML > (8.0 - VOLTAGE_EPSILON) && measuredVoltageSamplesML < 8.0 + VOLTAGE_EPSILON);
}
#endif

#ifdef TEST_ConnectForceMeasureAcrossAnalogBus
// Force from board 1 and measure on board 2 through the analog bus.
TEST(ConnectForceMeasureAcrossAnalogBus)
{
  DumpDebug0("ConnectForceMeasureAcrossAnalogBus");

  PinML pinDmm("pinDmm");
  PinML abus1("abus1");
  PinML abus3("abus3");
  PinML abus12("abus12");
  PinML abus34("abus34");
  PinML pin1("pin1"); // channel 1, HF connects to analog 1, HS connects to analog 2
  PinML pin2("pin2"); // channel 2, HF connects to analog 3, HS connects to analog 4
  PinML pin3("pin3"); // channel 3, HF connects to DMM via calbus //todo loop through all, another board?
  PinML pins(pin1 + pin2);
  PinML pin13(pin1 + pin3);
  PinML pinsG1("pgGang1");

  DumpDebug1("pinsG1 -> calbus -> DMM");
  SYS_CONNECT_MODE sysConnectMode[] = { SYS_VI_MODE_LOCAL, SYS_VI_MODE_REMOTE, SYS_VI_MODE_REMOTE_HIZ, SYS_VI_MODE_VM };
  VI_CONNECT_MODE  viConnectMode[]  = {     VI_MODE_LOCAL,     VI_MODE_REMOTE,     VI_MODE_REMOTE_HIZ,     VI_MODE_VM };
  int const SYSConnectModeSize(sizeof(sysConnectMode) / sizeof(sysConnectMode[0])-1); //TODO test SYS_VI_MODE_VM
  Sites sitesSaved = ActiveSites; 
LTXC::Core::Resource rsrc("PADPS1_53");
LTXC::Core::RegisterBus &rbus(rsrc.getRegisterBus());
  for (int pdx(0); pdx < pinsG1.GetNumPins(); ++pdx) {
    PinM pin(pinsG1[pdx]);
    for (SiteIter str = sitesSaved.Begin(); !str.End(); ++str) {
      RunTime.SetActiveSites(*str);
      for (int idx(0); idx < ((pdx<2) ? SYSConnectModeSize : 1); ++idx) {
        std::ostringstream stm;
        stm<<pdx<<" "<<pin<< " "<<str<<" i="<<idx<<" "<<viConnectMode[idx];
        rbus.tracerMark(stm.str());
//        std::cout<<pdx<<" "<<pin<< " "<<str<<" i="<<idx<<" "<<viConnectMode[idx]<<std::endl;
        SYS.Connect(pin, SYS_PATH_INSTRUMENT, sysConnectMode[idx], pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
        CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinDmm));
        CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pin));
        CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath(pin)); // VI_TO_ABUS means to abus or calbus
        CHECK_EQUAL(viConnectMode[idx], VI.GetConnectMode(pin));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins)); // per slot
        SYS.Disconnect(pin, pinDmm);
        CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinDmm));
        CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pin));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pin));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins)); // per slot
      }
    }
  }
  RunTime.SetActiveSites(sitesSaved);
  CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinDmm));
  CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pins));
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

  DumpDebug1("pin1 -> calbus -> pin2");
  SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pins));
  CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins)); // per slot
  SYS.Disconnect(pin1, pin2);

  DumpDebug1("pin1 -> abus1 -> pinb1c12");
  PinML pinb1c12("pinb1c12"); // channel 1, HF connects to analog 1, HS connects to analog 2
  RunTime.SetActiveSites(*(sitesSaved.Begin()));
  SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pinb1c12, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pin1));
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinb1c12));
  CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath(pin1));
  CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath(pinb1c12));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin1));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pinb1c12));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins)); // per slot //TODO correct?
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pinb1c12)); // per slot //TODO correct?
  RunTime.SetActiveSites(sitesSaved);
  SYS.DisconnectAll();

  // cannot connect abus1(2) to abus3(4)
  DumpDebug1("pin1 -> abus1(2) -> dmm; pin2 -> abus3(4)");
rbus.tracerMark("pin1 -> abus1(2) -> dmm; pin2 -> abus3(4)");
  RunTime.SetActiveSites(*(sitesSaved.Begin()));
  SYS.Connect(abus1, SYS_PATH_DUT, SYS_MODE_ABUS, pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  RunTime.SetActiveSites(sitesSaved);
  SYS.Connect(abus1, SYS_PATH_DUT, SYS_MODE_ABUS, pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
  SYS.Connect(abus3, SYS_PATH_DUT, SYS_MODE_ABUS, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(abus1));
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(abus3));
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pins));
  CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins)); //TODO correct?

rbus.tracerMark("DisconnectAll");
  SYS.DisconnectAll();
  CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(abus1));
  CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(abus3));
  CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pins));
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
}
#endif

#ifdef TEST_MeasureSetGetM
TEST(MeasureSetGetM)
{   // Measure sets and gets to verify properties.
    // No hardware required.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("MeasureSetGetM");

  VI.InitializeMeasure    (pinb1c12);
  VI.SetInvalidMeasureValue (pinb1c12, 123456789.0);
  VI.SetMeasureVRange     (pinb1c12, 10.0);
  VI.SetMeasureIRange     (pinb1c12, 1.0);
  VI.SetMeasureSamples    (pinb1c12, 4);
  VI.SetMeasureDelay      (pinb1c12, 0.0007);
  VI.SetMeasureTriggerMode(pinb1c12, VI_TRIGGER_START);
  //    VI.SetMeasureMode       (pinb1c12, VI_MEASURE_AVERAGE);
  VI.ClearMeasurements    (pinb1c12);
  // Measure Get
  //    PinML       x27 = VI.GetMeasureRefPins   ();
  CHECK_EQUAL(123456789.0, VI.GetInvalidMeasureValue(pinb1c12));
  CHECK_EQUAL(10.0, VI.GetMeasureVRange(pinb1c12)); // Should this be rounded ?
  CHECK_EQUAL(1.0, VI.GetMeasureIRange(pinb1c12));
  CHECK_EQUAL(4, VI.GetMeasureSamples(pinb1c12));
  CHECK_EQUAL(0.0007, VI.GetMeasureDelay(pinb1c12));
  CHECK_EQUAL(VI_TRIGGER_START, VI.GetMeasureTriggerMode(pinb1c12));
  CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pinb1c12)); // Not set by initalize, left over from last test.
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinb1c12));

  VI.ClearMeasurements (pinb1c12);
  // After measurement
  VI.SetClampsI   (pinb1c12, 0.004);  // This actually sets the measure range ?
  VI.ForceV       (pinb1c12, 3.5);
  VI.StartMeasure (pinb1c12, VI_MEASURE_I, 0.0004, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
  // Measure Get
  CHECK_EQUAL(123456789.0, VI.GetInvalidMeasureValue(pinb1c12));
  CHECK_EQUAL(16.0, VI.GetMeasureVRange(pinb1c12)); // Rounded by execute ?
  CHECK_EQUAL(0.005, VI.GetMeasureIRange(pinb1c12));
  CHECK_EQUAL(2, VI.GetMeasureSamples(pinb1c12));
  CHECK_EQUAL(0.0005, VI.GetMeasureDelay(pinb1c12));
  CHECK_EQUAL(VI_TRIGGER_NOW, VI.GetMeasureTriggerMode(pinb1c12));
  CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pinb1c12));
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinb1c12));
  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_MeasureSetGetML
TEST(MeasureSetGetML)
{   // Measure sets and gets to verify properties.
    // No hardware required.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("MeasureSetGetML");

  VI.InitializeMeasure    (pinb1c12);
  VI.SetInvalidMeasureValue (pinb1c12, 123456789.0);
  VI.SetMeasureVRange     (pinb1c12, 10.0);
  VI.SetMeasureIRange     (pinb1c12, 1.0);
  VI.SetMeasureSamples    (pinb1c12, 4);
  VI.SetMeasureDelay      (pinb1c12, 0.0007);
  VI.SetMeasureTriggerMode(pinb1c12, VI_TRIGGER_START);
  //    VI.SetMeasureMode       (pinb1c12, VI_MEASURE_AVERAGE);
  // Measure Get
  //    PinML       x27 = VI.GetMeasureRefPins   ();
  VI.ClearMeasurements (pinb1c12);
  CHECK_EQUAL(123456789.0, VI.GetInvalidMeasureValue(pinb1c12));
  CHECK_EQUAL(10.0, VI.GetMeasureVRange(pinb1c12)); // Should this be rounded ?
  CHECK_EQUAL(1.0, VI.GetMeasureIRange(pinb1c12));
  CHECK_EQUAL(4, VI.GetMeasureSamples(pinb1c12));
  CHECK_EQUAL(0.0007, VI.GetMeasureDelay(pinb1c12));
  CHECK_EQUAL(VI_TRIGGER_START, VI.GetMeasureTriggerMode(pinb1c12));
  CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pinb1c12)); // Not set by initalize, left over from last test.
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinb1c12));

  VI.ClearMeasurements    (pinb1c12);
  // After measurement
  VI.SetClampsI   (pinb1c12, 0.004);  // This actually sets the measure range ?
  VI.ForceV       (pinb1c12, 3.5);
  VI.StartMeasure (pinb1c12, VI_MEASURE_I, 0.0004, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
  // Measure Get
  CHECK_EQUAL(123456789.0, VI.GetInvalidMeasureValue(pinb1c12));
  CHECK_EQUAL(16.0, VI.GetMeasureVRange(pinb1c12)); // Rounded by execute ?
  CHECK_EQUAL(0.005, VI.GetMeasureIRange(pinb1c12));
  CHECK_EQUAL(2, VI.GetMeasureSamples(pinb1c12));
  CHECK_EQUAL(0.0005, VI.GetMeasureDelay(pinb1c12));
  CHECK_EQUAL(VI_TRIGGER_NOW, VI.GetMeasureTriggerMode(pinb1c12));
  CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pinb1c12));
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinb1c12));
  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_ForceClampsSetGetM
TEST(ForceClampsSetGetM)
{   // Measure sets and gets to verify properties.
    // No hardware required.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("ForceSetGetM");

  BoolM r1 = VI.SetClampsI  (pinb1c12, 0.004);
  BoolM r2 = VI.SetClampsI  (pinb1c12, 0.04, -0.04);
  BoolM r3 = VI.SetClampsV  (pinb1c12, 2.0, -2.0);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12)); // From previous test ?
  CHECK_EQUAL(3.5, VI.GetForceV(pinb1c12));           // From previous test ?
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));     // From previous test ?
  CHECK_EQUAL(0.0, VI.GetForceI(pinb1c12));           // Initial values
  CHECK_EQUAL(0.0005, VI.GetForceIRange(pinb1c12));   // Initial values
  CHECK_EQUAL( 0.04, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.04, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 2.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

  VI.ForceI   (pinb1c12, 0.44, 0.50);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));     // From previous test ?
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));
  CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.04, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.04, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 2.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

  // Force Execute
  VI.Force    (pinb1c12, VI_FORCE_V, 5.5,  12.0, 0.0004);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(5.5, VI.GetForceV(pinb1c12));
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));     // From previous test ?
  CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 2.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

  VI.Force    (pinb1c12, VI_FORCE_I, 0.023, 0.05, 4, -2);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(5.5, VI.GetForceV(pinb1c12));     // From previous test ?
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.023, VI.GetForceI(pinb1c12));
  CHECK_EQUAL(0.05, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

  VI.ForceV   (pinb1c12, 6.6,  13.0);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(6.6, VI.GetForceV(pinb1c12));
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.023, VI.GetForceI(pinb1c12));     // From previous test ?
  CHECK_EQUAL(0.05, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

  VI.ForceI   (pinb1c12, 0.44, 0.44);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(6.6, VI.GetForceV(pinb1c12));     // From previous test ?
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));
  CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

  VI.ForceV   (pinb1c12, 6.8);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));     // From previous test ?
  CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

  VI.ForceI   (pinb1c12, 0.42);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));     // From previous test ?
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.42, VI.GetForceI(pinb1c12));
  CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_ForceClampsSetGetML
TEST(ForceClampsSetGetML)
{   // Measure sets and gets to verify properties.
    // No hardware required.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("ForceSetGetML");

  BoolM1D x50 = VI.SetClampsI  (pinb1c12, 0.004);
  BoolM1D x51 = VI.SetClampsI  (pinb1c12, 0.04, -0.04);
  BoolM1D x52 = VI.SetClampsV  (pinb1c12, 2.0, -2.0);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12)); // From previous test ?
  CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));           // From previous test ?
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));     // From previous test ?
  CHECK_EQUAL(0.42, VI.GetForceI(pinb1c12));          // From previous test ?
  CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));      // From previous test ?
  CHECK_EQUAL( 0.04, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.04, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 2.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

  VI.ForceI   (pinb1c12, 0.44, 0.50);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));     // From previous test ?
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));
  CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.04, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.04, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 2.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

  // Force Execute
  VI.Force    (pinb1c12, VI_FORCE_V, 5.5,  12.0, 0.0004);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(5.5, VI.GetForceV(pinb1c12));
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));     // From previous test ?
  CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 2.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

  VI.Force    (pinb1c12, VI_FORCE_I, 0.023, 0.05, 4, -1);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(5.5, VI.GetForceV(pinb1c12));     // From previous test ?
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.023, VI.GetForceI(pinb1c12));
  CHECK_EQUAL(0.05, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-1.0, VI.GetClampVMin(pinb1c12));

  VI.ForceV   (pinb1c12, 6.6,  13.0);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(6.6, VI.GetForceV(pinb1c12));
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.023, VI.GetForceI(pinb1c12));     // From previous test ?
  CHECK_EQUAL(0.05, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-1.0, VI.GetClampVMin(pinb1c12));

  VI.ForceI   (pinb1c12, 0.44, 0.44);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(6.6, VI.GetForceV(pinb1c12));     // From previous test ?
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));
  CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-1.0, VI.GetClampVMin(pinb1c12));

  VI.ForceV   (pinb1c12, 6.8);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));     // From previous test ?
  CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-1.0, VI.GetClampVMin(pinb1c12));

  VI.ForceI   (pinb1c12, 0.42);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
  CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));     // From previous test ?
  CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
  CHECK_EQUAL(0.42, VI.GetForceI(pinb1c12));
  CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
  CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
  CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
  CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
  CHECK_EQUAL(-1.0, VI.GetClampVMin(pinb1c12));

  VI.SetDebugTrace (0);
}
#endif

#ifdef DO_BOARD_2_TESTS
#ifdef TEST_MeasureParallelAndSerial
TEST(MeasureParallelAndSerial)
{   // Measure on the same board, and then on 2 different board.
  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
  UTL_DELAY_ELEMENT measurer;
  double measuredDelayParallel;
  double measuredDelaySerial;
     
  PinML pins("pgAll");

  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("MeasureParallelAndSerial");

  VI.Gate     (pinb1c12, VI_GATE_ON);
  VI.Force    (pinb1c12, VI_FORCE_V, 5.5,  12.0, 0.0004);
  VI.SetMeasureSamples   (pinb1c12, 2000);
  VI.SetMeasureDelay     (pinb1c12, 0.005);
  measurer.GetNow();
  FloatM1D voltageSerial = VI.MeasureVAverage (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), 5.5));
  measuredDelaySerial = measurer.TimeFrom();
  if (TRACE_MODE)
    printf ("Wait time same board = %lf\n", measuredDelaySerial);
  VI.Gate     (pinb1c12, VI_GATE_OFF_LOZ);

  VI.Gate     (pinb12c2, VI_GATE_ON);
  VI.Force    (pinb12c2, VI_FORCE_V, 1.5,  12.0, 0.0004);
  VI.SetMeasureSamples   (pinb12c2, 2000);
  VI.SetMeasureDelay     (pinb12c2, 0.005);
  measurer.GetNow();
  FloatM1D voltageParallel = VI.MeasureVAverage (pinb12c2, FloatM1D (pinb1c12.GetNumPins(), 1.5));
  measuredDelayParallel = measurer.TimeFrom();
  if (TRACE_MODE)
    printf ("Wait time different boards = %lf\n", measuredDelayParallel);
  VI.Gate     (pinb12c2, VI_GATE_OFF_LOZ);
  VI.SetDebugTrace (0);

  myDM.Wait(0.1);
  if (!isSim()) {
    CHECK(measuredDelaySerial   > (20.0 - 0.05) && measuredDelaySerial   < 20.0 + 0.05);
    CHECK(measuredDelayParallel > (10.0 - 0.05) && measuredDelayParallel < 10.0 + 0.05);
  }
}
#endif
#endif // ifdef DO_BOARD_2_TESTS

#ifdef TEST_MeasureDifferential
TEST(MeasureDifferential)
{   // Measure differental voltage.
  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("MeasureDifferential");

  VI.ForceV (pinb1c12, 5.0);
  VI.ForceV (pinb1c34, 8.0);
  VI.Gate (pinb1c12, VI_GATE_ON);
  VI.Gate (pinb1c34, VI_GATE_ON);

  VI.SetMeasureDelay (pinb1c12, 0.00005);
  VI.SetMeasureSamples (pinb1c12, 2000);
  myDM.Wait(0.2);

  VI.ClearMeasurements (pinb1c12);
  FloatM1D diffVA = VI.MeasureVdiffAverage (pinb1c12, pinb1c34, FloatM1D (pinb1c12.GetNumPins(), -3.0));
  FloatM2D diffVS = VI.MeasureVdiffSamples (pinb1c34, pinb1c12, FloatM2D (pinb1c34.GetNumPins(), 2000, 3.0));
  CHECK(diffVA > (-3.0 - VOLTAGE_EPSILON) && diffVA < -3.0 + VOLTAGE_EPSILON);
  CHECK(diffVS > ( 3.0 - VOLTAGE_EPSILON) && diffVS <  3.0 + VOLTAGE_EPSILON);

  VI.StartMeasureDiff (pinb1c12, pinb1c34, VI_MEASURE_VDIFF, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
  diffVA = VI.ReadMeasureAverage  (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), -3.0));
  VI.StartMeasureDiff (pinb1c34, pinb1c12, VI_MEASURE_VDIFF, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
  diffVS = VI.ReadMeasureSamples  (pinb1c12, FloatM2D (pinb1c34.GetNumPins(), 2, 3.0));
  VI.StartMeasureDiff (pinb1c34, pinb1c12, VI_MEASURE_VDIFF, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
  myDM.Wait(0.1);
  CHECK(diffVA > (-3.0 - VOLTAGE_EPSILON) && diffVA < -3.0 + VOLTAGE_EPSILON);
  CHECK(diffVS > ( 3.0 - VOLTAGE_EPSILON) && diffVS <  3.0 + VOLTAGE_EPSILON);
  CHECK_EQUAL(4, VI.ReadMeasureCount(pinb1c34, UnsignedM1D(pinb1c34.GetNumPins(), 4)));
  VI.ClearMeasurements (pinb1c12);
  CHECK_EQUAL(4, VI.ReadMeasureCount(pinb1c12, UnsignedM1D(pinb1c34.GetNumPins(), 4)));

  VI.Gate (pinb1c12, VI_GATE_OFF_LOZ);
  VI.Gate (pinb1c34, VI_GATE_OFF_LOZ);

  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_MeasureTimeout
TEST(MeasureTimeout)
{   // Measure differental voltage.
  UTL_DELAY_ELEMENT measurer;
  double measuredDelayStart, measuredDelayDelay;
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("MeasureTimeout");

  VI.SetTimeout      (2.0);   // Timeout must be less than single site time.
  // Multisite/pin timeout.
  VI.ClearMeasurements    (pinb1c12);
  measurer.GetNow();
  VI.StartMeasure        (pinb1c12, VI_MEASURE_V, 8.0, VI_MEASURE_AVERAGE, 2000, 0.005, VI_TRIGGER_NOW);
  measuredDelayStart = measurer.TimeFrom();
  measurer.GetNow();
  BoolM1D timeout = VI.Wait  (pinb1c12);
  measuredDelayDelay = measurer.TimeFrom();
  if (TRACE_MODE)
    printf ("Wait time all sites = %lf\n", measuredDelayDelay + measuredDelayStart);
  // Timeouts in CX libraries are 10%-20% long.
  if (!isSim()) {
    CHECK_EQUAL(TRUE, timeout);
    CHECK (measuredDelayStart >= 1.95 && measuredDelayStart <= 2.5);
    CHECK (measuredDelayDelay >= 1.95 && measuredDelayDelay <= 2.5);
  }

  // Single site with site loop.
  //    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); siter++)
  //    {
  //        VI.ClearMeasurements    (pinb1c12[*siter]);
  //        VI.StartMeasure        (pinb1c12[*siter], VI_MEASURE_V, 8.0, VI_MEASURE_AVERAGE, 2000, 0.005, VI_TRIGGER_NOW);
  //        measurer.GetNow();
  //        BoolM1D timeout = VI.Wait  (pinb1c12[*siter]);
  //        measuredDelay = measurer.TimeFrom();
  //        if (TRACE_MODE)
  //            printf ("Wait time all sites = %lf\n", measuredDelay);
  //        CHECK_EQUAL(TRUE, timeout);
  //        CHECK (measuredDelay >= 4.95 && measuredDelay <= 5.05);
  //    }
  // No timeout
  VI.ClearMeasurements (pinb1c12);
  VI.StartMeasure      (pinb1c12, VI_MEASURE_V, 8.0, VI_MEASURE_AVERAGE, 2000, 0.0005, VI_TRIGGER_NOW);
  measurer.GetNow();
  timeout = VI.Wait  (pinb1c12);
  measuredDelayDelay = measurer.TimeFrom();
  if (TRACE_MODE)
    printf ("Wait time all sites = %lf\n", measuredDelayDelay);
  if (!isSim()) {
    CHECK_EQUAL(FALSE, timeout);
    CHECK (measuredDelayDelay >= 0.95 && measuredDelayDelay <= 1.05);
  }

  FloatM1D whatever = VI.ReadMeasureAverage  (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), UTL_VOID));
  VI.ClearMeasurements (pinb1c12);

  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_MeasureInvalidData
TEST(MeasureInvalidData)
{   // Measure differental voltage.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("MeasureInvalidData");

  // Read empty average
  CHECK_EQUAL(123456789.0, VI.ReadMeasureAverage(pinb1c12, FloatM1D(pinb1c12.GetNumPins(), 123456789.0)));
  // Read empty sampled
  CHECK_EQUAL(123456789.0, VI.ReadMeasureSamples(pinb1c12, FloatM2D(pinb1c12.GetNumPins(), 2000, 123456789.0)));
  // Read average after timeout
  VI.SetTimeout   (0.25);
  VI.ClearMeasurements (pinb1c12);
  VI.StartMeasure (pinb1c12, VI_MEASURE_V, 8.0, VI_MEASURE_AVERAGE, 500, 0.005, VI_TRIGGER_NOW);
  BoolM1D timeout = VI.Wait  (pinb1c12);
  CHECK_EQUAL(123456789.0, VI.ReadMeasureAverage(pinb1c12, FloatM1D(pinb1c12.GetNumPins(), 123456789.0)));
  // Read samples after timeout
  VI.ClearMeasurements (pinb1c12);
  VI.StartMeasure (pinb1c12, VI_MEASURE_V, 8.0, VI_MEASURE_AVERAGE, 500, 0.005, VI_TRIGGER_NOW);
  timeout = VI.Wait  (pinb1c12);
  VI.SetDebugTrace (0);
  CHECK_EQUAL(123456789.0, VI.ReadMeasureSamples(pinb1c12, FloatM2D(pinb1c12.GetNumPins(), 500, 123456789.0)));
}
#endif

#ifdef TEST_MeasureAndRead
TEST(MeasureAndRead)
{   // Differental but equivalient measure APIs.
  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("MeasureAndRead");

  VI.SetTimeout   (2.0);
  VI.ForceV (pinb1c12, 5.0);
#ifdef DO_BOARD_2_TESTS
  VI.ForceV (pinb2c12,10.0);
#endif // DO_BOARD_2_TESTS
  VI.Gate (pinb1c12, VI_GATE_ON);
#ifdef DO_BOARD_2_TESTS
  VI.Gate (pinb2c12, VI_GATE_ON);
#endif // DO_BOARD_2_TESTS

  VI.SetMeasureDelay (pinb1c12, 0.00005);
  VI.SetMeasureSamples (pinb1c12, 2000);
  myDM.Wait(0.2);

  FloatM1D measVA = VI.MeasureVAverage     (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), 5.0));
  FloatM2D measVS = VI.MeasureVSamples     (pinb1c12, FloatM2D (pinb1c12.GetNumPins(), 2000, 5.0));
  FloatM1D measIA = VI.MeasureIAverage     (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), 0.0));
  FloatM2D measIS = VI.MeasureISamples     (pinb1c12, FloatM2D (pinb1c12.GetNumPins(), 2000, 0.0));
  CHECK(measVA > (5.0 - VOLTAGE_EPSILON) && measVA < 5.0 + VOLTAGE_EPSILON);
  CHECK(measVS > (5.0 - VOLTAGE_EPSILON) && measVS < 5.0 + VOLTAGE_EPSILON);
  CHECK(measIA > (0.0 - VOLTAGE_EPSILON) && measIA < 0.0 + VOLTAGE_EPSILON);
  CHECK(measIS > (0.0 - VOLTAGE_EPSILON) && measIS < 0.0 + VOLTAGE_EPSILON);

  VI.StartMeasure (pinb1c12, VI_MEASURE_V, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
  measVA = VI.ReadMeasureAverage  (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), 5.0));
#ifdef DO_BOARD_2_TESTS
  VI.ClearMeasurements (pinsb12c12);
  VI.StartMeasure (pinsb12c12, VI_MEASURE_V, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
  FloatM measG = VI.ReadMeasureGanged   (pinsb12c12, 15.0);
#endif // DO_BOARD_2_TESTS
  VI.StartMeasure (pinb1c12, VI_MEASURE_V, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
  measVS = VI.ReadMeasureSamples  (pinb1c12, FloatM2D (pinb1c12.GetNumPins(), 2, 5.0));
  VI.StartMeasure (pinb1c12, VI_MEASURE_V, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
  myDM.Wait(0.1);
  CHECK(measVA > ( 5.0 - VOLTAGE_EPSILON) && measVA <  5.0 + VOLTAGE_EPSILON);
  CHECK(measVS > ( 5.0 - VOLTAGE_EPSILON) && measVS <  5.0 + VOLTAGE_EPSILON);
#ifdef DO_BOARD_2_TESTS
  CHECK(measG  > (15.0 - VOLTAGE_EPSILON) && measG  < 15.0 + VOLTAGE_EPSILON);
#endif // DO_BOARD_2_TESTS
  CHECK_EQUAL(4, VI.ReadMeasureCount(pinb1c12, UnsignedM1D(pinb1c12.GetNumPins(), 4)));

  VI.ClearMeasurements (pinb1c12);
  CHECK_EQUAL(4, VI.ReadMeasureCount(pinb1c12M, 4));

  VI.Gate (pinb1c12, VI_GATE_OFF_LOZ);
#ifdef DO_BOARD_2_TESTS
  VI.Gate (pinb2c12, VI_GATE_OFF_LOZ);
#endif // DO_BOARD_2_TESTS

  VI.SetDebugTrace (0);
}
#endif

#ifdef TEST_ClampsAndAlarms
TEST(ClampsAndAlarms)
{   // Measure and verify clamp alarms.
  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
  PinML pin1 = "pin1";
  PinML pin2 = "pin2";
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("ClampsAndAlarms");

  VI.ForceI(pin1,  0.04);
  VI.ForceI(pin2, -0.04);
  VI.Gate(pin1, VI_GATE_ON);
  VI.Gate(pin2, VI_GATE_ON);
  myDM.Wait(0.2);
  if (!isSim()) {
    CHECK_EQUAL(VI_ALARM_CLAMP_MAX, VI.ReadAlarms(pin1));
    CHECK_EQUAL(VI_ALARM_CLAMP_MIN, VI.ReadAlarms(pin2));
  }

  VI.ForceV(pin1,  0.8);
  VI.ForceV(pin2, -0.8);
  myDM.Wait(0.2);
  CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pin1));
  CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pin2));

  VI.Gate(pin1, VI_GATE_OFF_LOZ);
  VI.Gate(pin2, VI_GATE_OFF_LOZ);
  VI.SetDebugTrace(0);
}
#endif

#ifdef RIPPLE
#ifdef TEST_RippleSetGetM
TEST(RippleSetGetM)
{   // Rails are not configuratable in OVI.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("RippleSetGetM");

  // Initial
  CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pinb1c12));
  CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleConnectMode(pinb1c12));
  CHECK_EQUAL(1.6, VI.GetRippleGain(pinb1c12));
  // Ripple Execute
  VI.ConnectRipple    (pinb1c12, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);
  VI.SetRippleGain    (pinb1c12, 1.6);
  CHECK_EQUAL(VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath(pinb1c12));
  CHECK_EQUAL(VI_RIPPLE_INVERTED, VI.GetRippleConnectMode(pinb1c12));
  CHECK_EQUAL(1.6, VI.GetRippleGain(pinb1c12));

  VI.DisconnectRipple (pinb1c12);
  //    VI.SetRippleGain    (pinb1c12, 1.7);
  CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pinb1c12));
  CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleConnectMode(pinb1c12));
  CHECK_EQUAL(1.6, VI.GetRippleGain(pinb1c12));

  VI.SetDebugTrace (0);
}
#endif
#endif // ifdef RIPPLE

#ifdef RIPPLE
#ifdef TEST_RippleSetGetML
TEST(RippleSetGetML)
{   // Rails are not configurable in PA-DPS1.
  PinML pins("pgAll");
  VI.SetDebugTrace (TRACE_MODE);
  if (TRACE_MODE)
    DumpDebug1("RippleSetGetML");

  // Initial
  CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pinb1c12));
  CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleConnectMode(pinb1c12));
  CHECK_EQUAL(1.6, VI.GetRippleGain(pinb1c12));
  // Ripple Execute
  VI.ConnectRipple    (pinb1c12, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);
  VI.SetRippleGain    (pinb1c12, 1.6);
  CHECK_EQUAL(VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath(pinb1c12));
  CHECK_EQUAL(VI_RIPPLE_INVERTED, VI.GetRippleConnectMode(pinb1c12));
  CHECK_EQUAL(1.6, VI.GetRippleGain(pinb1c12));

  VI.DisconnectRipple (pinb1c12);
  //    VI.SetRippleGain    (pinb1c12, 1.7);
  CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pinb1c12));
  CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleConnectMode(pinb1c12));
  CHECK_EQUAL(1.6, VI.GetRippleGain(pinb1c12));

  VI.SetDebugTrace (0);
}
#endif
#endif //ifdef RIPPLE

#ifdef TEST_RailsSetGetM
TEST(RailsSetGetM)
{   // Rails are not configurable in PA-DPS1.
  DumpDebug0("RailsSetGetM");
  PinM pins("pin1");

  // Initial
  CHECK_EQUAL(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins));
  CHECK_EQUAL(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins));
  // Set
  VI.SetRailsV (pins, 20, -20);
  CHECK_EQUAL(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins));
  CHECK_EQUAL(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins));
  // Set wrong
  VI.SetRailsV (pins, 44, -32);
  CHECK_EQUAL(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins));
  CHECK_EQUAL(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins));
  // Set all right

  // TBD: need turn off the gate and disconnect before calling SetConfig
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);

  VI.SetConfig(pins, 16, 0.5);
  CHECK_EQUAL(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins));
  CHECK_EQUAL(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pins));
  // Set all right
  VI.SetConfig(pins, 8, 2.0);
  CHECK_EQUAL(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins));
  CHECK_EQUAL(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins));
}
#endif

#ifdef TEST_RailsSetGetML
TEST(RailsSetGetML)
{   // Rails are not configurable in PA-DPS1.
  DumpDebug0("RailsSetGetML");
  PinML pins("pgGang1");

  // Initial
  CHECK_EQUAL(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins));
  CHECK_EQUAL(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins));
  // Set
  VI.SetRailsV(pins, 20, PADPS1_RAILV_MIN_LO);
  CHECK_EQUAL(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins));
  CHECK_EQUAL(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins));
  // Set wrong
  VI.SetRailsV(pins, 44, PADPS1_RAILV_MIN_LO);
  CHECK_EQUAL(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins));
  CHECK_EQUAL(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins));
  // Set all right

  // TBD: need turn off the gate and disconnect before calling SetConfig
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Disconnect(pins);

  VI.SetConfig(pins, 16, 0.5);
  CHECK_EQUAL(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins));
  CHECK_EQUAL(PADPS1_RAILV_MAX_HI, VI.GetRailVmax(pins));
  // Set all right
  VI.SetConfig(pins, 8, 2.0);
  CHECK_EQUAL(PADPS1_RAILV_MIN_LO, VI.GetRailVmin(pins));
  CHECK_EQUAL(PADPS1_RAILV_MAX_LO, VI.GetRailVmax(pins));
}
#endif

#endif

#ifdef TEST_NegativeTestsGangStatic
TEST(NegativeTestsGangStatic)
{
  DumpDebug0("NegativeTestsGangStatic");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

  if (0) { // load adapter board
    tr_sem_c Shm(SHM_ONLY); // get semaphore to access shared memory
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("bad_lb", EV_LOADBOARD));
  } // release semaphore
// SetActiveAdapterboard("bad_lb");

/*  PinML pins("pin1");
  CHECK(pins.Valid());
  VI.ForceV(pins, 1.0, 8.0); // any api calling PinML::GetConstraints to trigger adapterboard resolve
*/
  DumpDebug1("Config");
  PinML pinsBad("pinBadWrongPinType"); // Site 2 also test against slave pins
  //TODO how to validate pintypeid?
  VI.SetConfig(pinsBad, PADPS1_MAX_VOLTAGE_HI*2.0, PADPS1_CONFIGI_MAX*2.0);
  VI.SetConfigIndependent(pinsBad);
  //TODO how to validate vi pintype object?
  VI.SetConfig(PinM("pinBadUnavailable"), PADPS1_MAX_VOLTAGE_LO, PADPS1_MAX_CURRENT_LO*3.0);
}
#endif

#ifdef TEST_NegativeTestsMeasureSequence
TEST(NegativeTestsMeasureSequence)
{
  DumpDebug0("NegativeTestsMeasureSequence");
  // run on simulator EUT only
  if (!isSim() || SYS.GetProgramFileName().Length() != 0)
    return;

    PinML pins("pgAll");

    VI.ForceV(pins, 0.0);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);
    VI.SetMeasureDelay(pins, 5.04e-6);
    VI.SetMeasureSamples(pins, 1000);

    // The I range is needed here for the correct settling time calculation:
    VI.SetMeasureIRange(pins, 1e-3);
    VI.ForceV(pins, 5.4, 8.0);
    VI.SetMeasureVRange(pins, 8.0);
    VI.SetClampsI(pins, 1e-3, -1e-3);

    UnsignedM1D meascountval;
    VI.ClearMeasurements(pins);             

    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);        
    CHECK_EQUAL(false, VI.Wait(pins));
    VI.ReadMeasureCount(pins, meascountval, 1000);
    CHECK_EQUAL(1000, meascountval);

    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        
    CHECK_EQUAL(false, VI.Wait(pins));
    VI.ReadMeasureCount(pins, meascountval, 2000);
    CHECK_EQUAL(2000, meascountval);

    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
    CHECK_EQUAL(false, VI.Wait(pins));
    VI.ReadMeasureCount(pins, meascountval, 3000);
    CHECK_EQUAL(3000, meascountval);

    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        
    CHECK_EQUAL(false, VI.Wait(pins));
    VI.ReadMeasureCount(pins, meascountval, 4000);
    CHECK_EQUAL(4000, meascountval);

    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);        
    CHECK_EQUAL(false, VI.Wait(pins));
    VI.ReadMeasureCount(pins, meascountval, PADPS1_MEASURE_SAMPLES_MAX);
    CHECK_EQUAL(PADPS1_MEASURE_SAMPLES_MAX, meascountval);

    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);
}
#endif
