#define COMPILE_DEBUG_CODE false

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif



#include <unit_test/LtxUtso.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

#include "digital/global_xs_digital/xs_digital.h"
#include "tmu_fxtmpDigitalPathLIB.h"

////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

#define TEST_Functional 1
#define TEST_MeasureRiseTime 1
#define TEST_MeasureFallTime 1
#define TEST_MeasurePulseWidth 1
#define TEST_MeasureDutyCycle 1
#define TEST_MeasurePeriod 1
#define TEST_MeasureFrequency 1
#define TEST_MeasureDigitize 1
#define TEST_MeasureDelay 1
#define TEST_Wait 1
#define TEST_MeasureFrequencyByCount 1
#define TEST_Demo 1

#if 1
#define invalidMeasure  -NAN
#else
#define invalidMeasure  9999
#endif

void dprintf(const char* format, ...)
{
    if (VerboseLevel() >= 1)
    {
        char msg[1024];
        va_list arglist;
        va_start(arglist, format);
        vsprintf(msg, format, arglist);
        va_end(arglist);

        printf(msg);
    }
}

////////////////////////////////////////////////////////////////////////////////
static void verbose(const char* file, int line, const char* func, const char* msg)
{
    if (VerboseLevel() >= 1)
    {
        printf("%8d:%s\n", line, msg);
    }
}

////////////////////////////////////////////////////////////////////////////////
#if 1
#define VERBOSE(text) \
    do \
    {\
        verbose(__FILE__,__LINE__,__FUNCTION__, #text);\
        CHECK(text);\
    } while (0)

#else
#define VERBOSE
#undef CHECK
#define CHECK
#endif

static double patternFrequency = 10e+6;
static double patternPeriod = 1 / patternFrequency;

////////////////////////////////////////////////////////////////////////////////
struct Pulse
{
    Pulse()
    {

        mCLR = 0;
        mCHR = 0;
        mCHF = 0;
        mCLF = 0;
        mPatternPeriod = 0;
    }

    Pulse(double CLR, double CHR, double CHF, double CLF, double patternPeriod)
    {
        mCLR = CLR;
        mCHR = CHR;
        mCHF = CHF;
        mCLF = CLF;
        mPatternPeriod = patternPeriod;
    }

    double riseTime() const  //
    {
        return (mCHR - mCLR) * mPatternPeriod;
    }

    double fallTime() const  //
    {
        return (mCLF - mCHF) * mPatternPeriod;
    }

    double dutyCycle(TMU_EDGE_TYPE startEdge) const  //
    {
        if (startEdge == TMU_RISING_EDGE) return 100 - (mCHF - mCHR) / mCLF * 100;
        //if (startEdge == TMU_FALLING_EDGE) return 100 - (mCHF - mCHR) / mCLF * 100;
        else return (mCHF - mCHR) / mCLF * 100;
    }

    double pulseWidth(TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_COMPARATOR stopComparator) const  //
    {
        double delay;
        double event1;
        double event2;

        if (startEdge == TMU_RISING_EDGE)
        {
            if (startComparator == TMU_CMP_HIGH) event1 = mCHR;
            else event1 = mCLR;

            if (stopComparator == TMU_CMP_HIGH) event2 = mCHF;
            else event2 = mCLF;
        }
        if (startEdge == TMU_FALLING_EDGE)
        {
            if (startComparator == TMU_CMP_HIGH) event1 = mCHF;
            else event1 = mCLF;
            if (stopComparator == TMU_CMP_HIGH) event2 = mCHR;
            else event2 = mCLR;
        }

        delay = (event2 - event1);
        if (delay < 0) delay = delay + mCLF;
        return delay * mPatternPeriod;
    }

    double delay(TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator) const  //
    {
        double delay;
        double event1;
        double event2;

        if (startEdge == TMU_RISING_EDGE)
        {
            if (startComparator == TMU_CMP_HIGH) event1 = mCHR;
            else event1 = mCLR;
        }

        if (startEdge == TMU_FALLING_EDGE)
        {
            if (startComparator == TMU_CMP_HIGH) event1 = mCHF;
            else event1 = mCLF;
        }

        if (stopEdge == TMU_RISING_EDGE)
        {
            if (stopComparator == TMU_CMP_HIGH) event2 = mCHR;
            else event2 = mCLR;
        }

        if (stopEdge == TMU_FALLING_EDGE)
        {
            if (stopComparator == TMU_CMP_HIGH) event2 = mCHF;
            else event2 = mCLF;
        }

        delay = (event2 - event1);
        if (delay < 0) delay = mCLF + delay;
        return delay * mPatternPeriod;
    }

    double period() const  //
    {
        return mCLF * mPatternPeriod;
    }

    double frequency() const  //
    {
        return 1. / period();
    }

    double mCLR;
    double mCHR;
    double mCHF;
    double mCLF;
    double mPatternPeriod;
};

map<StringS, Pulse> pulses;

////////////////////////////////////////////////////////////////////////////////
// Trigger Setup
static bool TriggerSetup(PinML measPins, PinML trigPins, TMUTriggerTypeS trigType, TMUEdgeTypeS trigEdge)
{
    TMU.Initialize(measPins + trigPins);
    TMU.SetTimeout(1.0);
    TMU.SetInvalidMeasureValue(measPins, FloatM(invalidMeasure));
    TMU.SetTrigger(measPins, trigPins, trigType, trigEdge);
    TMU.SetTriggerTimeDelay(measPins, 30.0e-9);
    TMU.SetTriggerEventDelay(measPins, 1);

    return true;
}

////////////////////////////////////////////////////////////////////////////////
string instrumentName(PinML pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(PinML(pins));
    utl_HWAttr hwTypes = ipins.GetHWTypes();
    string str;

    if (pins.GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
    {
        if (hwTypes.Contains(XS_DIGITAL_DRIVER::GetFX1HWType())) str = "FX1";
        else if (hwTypes.Contains(XS_DIGITAL_DRIVER::GetFX2HWType())) str = "FX2";
        else if (hwTypes.Contains(XS_DIGITAL_DRIVER::GetFXHVHWType())) str = "FXHV";
        else if (hwTypes.Contains(XS_DIGITAL_DRIVER::GetFXHSHWType())) str = "FXHS";
    }
    return str;
}

////////////////////////////////////////////////////////////////////////////////
static bool checkTimeout(PinML pins, BoolM1D results, BoolM1D expect)
{
    IMPORT_UT_CONTEXT();

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {

            bool e = expect[site][pinNo];
            bool r = results[site][pinNo];
            pass = pass && (e == r);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || VerboseLevel() >= 2)
    {

        const char* trueFalse[] =
        {   "false", "true"};
        const char* yesNo[] =
        {   "*F*", " P "};

        printf("%14s%6s%15s%6s%14s%14s%10s\n", "timeout", "pin", "", "site", "result", "expect", "pass/fail");
        printf("%14s%6s%15s%6s%14s%14s%10s\n","", "---", "--------------", "----", "-------", "------", "--");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE site = it.GetValue();
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                bool e = expect[site][pinNo];
                bool r = results[site][pinNo];
                printf("%14s%6s%7s(%3d,%2d)%6d%14s%14s%10s\n","",(const char*) pins[pinNo].GetName(), instrumentName(pins[pinNo]).c_str() , (int)pins[pinNo].GetSlotNumber()[site],(int)pins[pinNo].GetSlotChannel()[site], site,trueFalse[e],trueFalse[r],yesNo[e==r]);
            }
            printf("\n");
        }
    }

    return pass;
}

static bool checkAverage(PinML pins, FloatM1D measure, FloatM1D min, FloatM1D max, FloatM1D period)
{
    IMPORT_UT_CONTEXT();

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            double val = measure[site][pinNo];
            double lo = min[site][pinNo];
            double hi = max[site][pinNo];

            if (val<0 && lo>0)
            {
                lo= min[site][pinNo] -period[site][pinNo];
                hi= max[site][pinNo] -period[site][pinNo];
            }

            pass = pass && (lo <= val) && (val <= hi);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass or VerboseLevel() >= 2 or (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) or ((TestProg.GetDatalogFilter() == DATALOG_FILTER_FAIL) and !pass))
    {
        printf("%14s%6s%15s%6s%14s%14s%14s%10s\n","average", "pin", "", "site", "measure", "min", "max", "pass/fail");
        printf("%14s%6s%15s%6s%14s%14s%14s%10s\n","", "---", "--------------", "----", "-------", "---", "---", "--------");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE site = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                double val = measure[site][pinNo];
                double lo = min[site][pinNo];
                double hi = max[site][pinNo];
                if (val<0 && lo>0)
                {
                    lo= min[site][pinNo] -period[site][pinNo];
                    hi= max[site][pinNo] -period[site][pinNo];
                }
                int result = (lo <= val) && (val <= hi);
                const char* textResult = result ? " P " : "*F*";

                if ( VerboseLevel() >= 2 or TestProg.GetDatalogFilter() == DATALOG_FILTER_ON or !result)
                {
                    printf("%14s%6s%7s(%3d,%2d)%6d%14.6g%14.6g%14.6g%10s\n", "", (const char*) pins[pinNo].GetName(), instrumentName(pins[pinNo]).c_str() , (int)pins[pinNo].GetSlotNumber()[site],(int)pins[pinNo].GetSlotChannel()[site], site, val, lo, hi, textResult);
                }
            }
            if (numPins>1) printf("\n");
        }
        if (numPins == 1 && ActiveSites.GetNumSites() > 1) printf("\n");
    }

    return pass;
}

#if COMPILE_DEBUG_CODE

static bool checkSamples(PinML pins, FloatM2D measure, FloatM1D min, FloatM1D max, FloatM1D period)
{
    IMPORT_UT_CONTEXT();

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = measure.GetSize(1);

//    printf("%d, %d, %d, %d \n", measure.GetSize(0),measure.GetSize(1),measure.GetSize(2),measure.GetSize(3));
//    printf("%d, %d, %d, %d \n", min.GetSize(0),min.GetSize(1),min.GetSize(2),min.GetSize(3));
//    printf("%d, %d, %d, %d \n", max.GetSize(0),max.GetSize(1),max.GetSize(2),max.GetSize(3));

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                double val = measure[site][pinNo][sampleNo];
                double lo = min[site][pinNo];
                double hi = max[site][pinNo];
                if (val<0 && lo > 0)
                {
                    lo= min[site][pinNo]-period[site][pinNo];
                    hi= max[site][pinNo]-period[site][pinNo];
                }

                pass = pass && (lo <= val) && (val <= hi);

            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || VerboseLevel() >= 2)
    {
        printf("%14s%6s%15s%6s%8s%14s%14s%14s%10s\n","samples", "pin", "","site","sample", "measure", "min", "max", "pass/fail");
        printf("%14s%6s%15s%6s%8s%14s%14s%14s%10s\n","", "---", "--------------", "----","------", "-------", "---", "---", "--------");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE site = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                {
                    double val = measure[site][pinNo][sampleNo];
                    double lo = min[site][pinNo];
                    double hi = max[site][pinNo];

                    if (val<0 && lo > 0)
                    {
                        lo= min[site][pinNo] - period[site][pinNo];
                        hi= max[site][pinNo] - period[site][pinNo];
                    }
                    const char* result = (const char*[] )
                    {   "*F*", " P "}[(lo <= val) && (val <= hi) ];

                    printf("%14s%6s%7s(%3d,%2d)%6d%8d%14.6g%14.6g%14.6g%10s\n","", (const char*) pins[pinNo].GetName(), instrumentName(pins[pinNo]).c_str(), (int)pins[pinNo].GetSlotNumber()[site],(int)pins[pinNo].GetSlotChannel()[site], site,sampleNo+1, val, lo, hi, result);
                }
                printf("\n");
            }
            printf("\n");
        }
    }

    return pass;
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
static bool checkSamples(PinML pins, FloatM2D measure, FloatM2D min, FloatM2D max, FloatM1D period)
{
    IMPORT_UT_CONTEXT();

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = measure.GetSize(1);

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                double val = measure[site][pinNo][sampleNo];
                double lo = min[site][pinNo][sampleNo];
                double hi = max[site][pinNo][sampleNo];

                if (val<0 && lo > 0)
                {
                    lo= min[site][pinNo][sampleNo]-period[site][pinNo];
                    hi= max[site][pinNo][sampleNo]-period[site][pinNo];
                }
                pass = pass && (lo <= val) && (val <= hi);

            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass or VerboseLevel() >= 3 or (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON and VerboseLevel() >= 2))
    {
        printf("%14s%6s%15s%6s%8s%14s%14s%14s%10s\n","samples", "pin", "","site","sample", "measure", "min", "max", "pass/fail");
        printf("%14s%6s%15s%6s%8s%14s%14s%14s%10s\n","", "---", "--------------", "----","------", "-------", "---", "---", "--------");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE site = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                {
                    double val = measure[site][pinNo][sampleNo];
                    double lo = min[site][pinNo][sampleNo];
                    double hi = max[site][pinNo][sampleNo];
                    if (val<0 && lo > 0)
                    {
                        lo= min[site][pinNo][sampleNo]-period[site][pinNo];
                        hi= max[site][pinNo][sampleNo]-period[site][pinNo];
                    }
                    int result = (lo <= val) && (val <= hi);
                    const char* textResult = result ? " P " : "*F*";

                    if (!result or VerboseLevel() >= 3 or (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON and VerboseLevel() >= 2))
                    {
                        printf("%14s%6s%7s(%3d,%2d)%6d%8d%14.6g%14.6g%14.6g%10s\n","", (const char*) pins[pinNo].GetName(), instrumentName(pins[pinNo]).c_str(), (int)pins[pinNo].GetSlotNumber()[site],(int)pins[pinNo].GetSlotChannel()[site], site,sampleNo+1, val, lo, hi, textResult);
                    }
                }
                if (numPins > 1) printf("\n");
            }
            if (numPins == 1 && ActiveSites.GetNumSites() > 1) printf("\n");
        }
    }
    return pass;
}

#if TEST_Functional && COMPILE_DEBUG_CODE
////////////////////////////////////////////////////////////////////////////////
//
static int Functional(StringS burstName, uint32_t numCycles, PinML funcPins)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;

    ////////////////////////////////////////////////////////////////////////////
    if (VerboseLevel() >= 2) cout << "  Burst = " << burstName << ", " << funcPins << endl;
    RunTime.GetActivePatternSetup().SetActivePins(funcPins);

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    TMResultM expectResult = TM_PASS;
    TMResultM result = DIGITAL.TestPattern(burstName, true, expectResult);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    ////////////////////////////////////////////////////////////////////////////
    pass = pass && checkPatternStatus(expectResult, result);
    pass = pass && checkCycleCounter(numCycles);

    BREAKPOINT("AfterTest", pass);

    ////////////////////////////////////////////////////////////////////////////

    return pass;
}
#endif

#if TEST_MeasureRiseTime
////////////////////////////////////////////////////////////////////////////////
//

static bool MeasureRiseTime(StringS burstName, PinML measPins, int numSamples)
{
    IMPORT_UT_CONTEXT();

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;

    ////////////////////////////////////////////////////////////////////////////
    //
    int numPins = measPins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    //
    TMU.SetRiseTimeMeasure(measPins, numSamples);

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.StartPattern(burstName);
    if (isOnTester() && (IntS("PatternRevision") == 1)) CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckSamples"))
    {
        FloatM2D results(numPins,numSamples,0);
        bool result;

        FloatM2D expect(numPins, numSamples);
        FloatM2D error(numPins, numSamples, 1e-8);
        FloatM1D period(numPins);

        ////////////////////////////////////////////////////////////////////////
        for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
        {
            const Pulse& pulse = pulses[measPins[pinNo].GetName()];
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE site = it.GetValue();
                expect[site][pinNo] = pulse.riseTime();
                period[site][pinNo] = pulse.period();
            }
        }

        ////////////////////////////////////////////////////////////////////////
        {

            TMU.MeasureRiseTime(measPins, UnsignedM1D(numPins, numSamples), results, (FloatM2D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkSamples(measPins,results, expect - error, expect + error,period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.SetRiseTimeMeasure(measPins, UnsignedM1D(numPins, numSamples));
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;

            ////////////////////////////////////////////////////////////////////
            TMU.ReadMeasureSamples(measPins, results, (FloatM2D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkSamples(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckAverage"))
    {
        FloatM1D results(numPins, 0);
        bool result;

        FloatM1D expect(numPins, numSamples);
        FloatM1D error(numPins, 1e-8);
        FloatM1D period(numPins);

        ////////////////////////////////////////////////////////////////////////
        for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
        {
            const Pulse& pulse = pulses[measPins[pinNo].GetName()];
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE site = it.GetValue();
                expect[site][pinNo] = pulse.riseTime();
                period[site][pinNo] = pulse.period();
            }
        }

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.MeasureRiseTime(measPins, results, (FloatM1D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkAverage(measPins,results, expect - error, expect + error,period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.SetRiseTimeMeasure(measPins, numSamples);
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;

            ////////////////////////////////////////////////////////////////////
            TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkAverage(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }

    }

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.AbortPattern();
    return pass;
}
#endif

#if TEST_MeasureFallTime
////////////////////////////////////////////////////////////////////////////////
//
static bool MeasureFallTime(StringS burstName, PinML measPins, int numSamples)
{
    IMPORT_UT_CONTEXT();

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;

    ////////////////////////////////////////////////////////////////////////////
    //
    int numPins = measPins.GetNumPins();

    FloatM1D expect(numPins, numSamples);
    FloatM1D error(numPins, 1e-8);
    FloatM1D period(numPins);

    for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
    {
        const Pulse& pulse = pulses[measPins[pinNo].GetName()];
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE site = it.GetValue();
            expect[site][pinNo] = pulse.fallTime();
            period[site][pinNo] = pulse.period();
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    TMU.SetFallTimeMeasure(measPins, numSamples);

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.StartPattern(burstName);
    if (isOnTester() && (IntS("PatternRevision") == 1)) CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckSamples"))
    {
        FloatM2D results(numPins,numSamples,0);
        bool result;

        FloatM2D expect(numPins, numSamples);
        FloatM2D error(numPins,numSamples, 1e-8);
        FloatM1D period(numPins);

        for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
        {
            const Pulse& pulse = pulses[measPins[pinNo].GetName()];
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE site = it.GetValue();
                expect[site][pinNo] = pulse.fallTime();
                period[site][pinNo] = pulse.period();
            }
        }
        ////////////////////////////////////////////////////////////////////////
        {
            TMU.MeasureFallTime(measPins, UnsignedM1D(numPins, numSamples), results, (FloatM2D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkSamples(measPins,results, expect - error, expect + error,period);
            pass = pass && result;
            BREAKPOINT("AfterTest", result);
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            TMU.ReadMeasureSamples(measPins, results, (FloatM2D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkSamples(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckAverage"))
    {
        FloatM1D results(numPins, 0);
        bool result;

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.MeasureFallTime(measPins, results, (FloatM1D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkAverage(measPins,results, expect - error, expect + error,period);
            pass = pass && result;
            BREAKPOINT("AfterTest", result);
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            ////////////////////////////////////////////////////////////////////
            TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkAverage(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }
    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.AbortPattern();

    return pass;
}
#endif

#if TEST_MeasurePulseWidth
////////////////////////////////////////////////////////////////////////////////
//
bool MeasurePulseWidth(StringS burstName, PinML measPins, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_COMPARATOR stopComparator, int numSamples)
{
    IMPORT_UT_CONTEXT();

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;

    ////////////////////////////////////////////////////////////////////////////
    //
    int numPins = measPins.GetNumPins();

    FloatM1D expect(numPins, numSamples);
    FloatM1D error(numPins, 1e-8);
    FloatM1D period(numPins);

    for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
    {
        const Pulse& pulse = pulses[measPins[pinNo].GetName()];
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE site = it.GetValue();
            expect[site][pinNo] = pulse.pulseWidth(startEdge,startComparator, stopComparator);
            period[site][pinNo] = pulse.period();
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    TMU.SetPulseWidthMeasure(measPins, startEdge, startComparator, stopComparator, numSamples);

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.StartPattern(burstName);
    if (isOnTester() && (IntS("PatternRevision") == 1)) CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckAverage"))
    {
        FloatM1D results(numPins, 0);
        bool result;

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.MeasurePulseWidth(measPins, startEdge, startComparator, stopComparator, results, (FloatM1D) UTL_VOID);

            if (isSim()) results = expect;
            result = checkAverage(measPins,results, expect - error, expect + error,period);
            pass = pass && result;
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            ////////////////////////////////////////////////////////////////////
            TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkAverage(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckSamples"))
    {
        FloatM2D results(numPins,numSamples,0);
        bool result;

        FloatM2D expect(numPins, numSamples);
        FloatM2D error(numPins, numSamples, 1e-8);
        FloatM1D period(numPins);

        for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
        {
            const Pulse& pulse = pulses[measPins[pinNo].GetName()];
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE site = it.GetValue();
                expect[site][pinNo] = pulse.pulseWidth(startEdge,startComparator, stopComparator);
                period[site][pinNo] = pulse.period();
            }
        }

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.MeasurePulseWidth(measPins, startEdge, startComparator, stopComparator, UnsignedM1D(numPins, numSamples), results, (FloatM2D) UTL_VOID);

            if (isSim()) results = expect;
            result = checkSamples(measPins,results, expect - error, expect + error,period);
            pass = pass && result;
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            TMU.ReadMeasureSamples(measPins, results, (FloatM2D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkSamples(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.AbortPattern();

    return pass;
}
#endif

#if TEST_MeasureDelay
////////////////////////////////////////////////////////////////////////////////
//
bool MeasureDelay(StringS burstName, PinML measPins, PinML refPins, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator, int numSamples)
{
    IMPORT_UT_CONTEXT();

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;

    ////////////////////////////////////////////////////////////////////////////
    //
    int numPins = measPins.GetNumPins();

    FloatM1D expect(numPins, numSamples);
    FloatM1D error(numPins, 1e-8);
    FloatM1D period(numPins);

    for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
    {
        const Pulse& pulse = pulses[measPins[pinNo].GetName()];
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE site = it.GetValue();
            expect[site][pinNo] = pulse.delay(startEdge,startComparator, stopEdge, stopComparator);
            period[site][pinNo] = pulse.period();
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    TMU.SetDelayMeasure(measPins, refPins, startEdge, startComparator, stopEdge, stopComparator, numSamples);

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.StartPattern(burstName);
    if (isOnTester() && (IntS("PatternRevision") == 1)) CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckAverage"))
    {
        FloatM1D results(numPins, 0);
        bool result;

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.MeasureDelay(measPins, refPins, startEdge, startComparator, stopEdge, stopComparator, results, (FloatM1D) UTL_VOID);

            if (isSim()) results = expect;
            result = checkAverage(measPins,results, expect - error, expect + error,period);
            pass = pass && result;
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            ////////////////////////////////////////////////////////////////////
            TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkAverage(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckSamples"))
    {
        FloatM2D results(numPins,numSamples,0);
        bool result;

        FloatM2D expect(numPins, numSamples);
        FloatM2D error(numPins, numSamples, 1e-8);
        FloatM1D period(numPins);

        for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
        {
            const Pulse& pulse = pulses[measPins[pinNo].GetName()];
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE site = it.GetValue();
                expect[site][pinNo] = pulse.delay(startEdge,startComparator, stopEdge, stopComparator);
                period[site][pinNo] = pulse.period();
            }
        }
        ////////////////////////////////////////////////////////////////////////
        {
            TMU.MeasureDelay(measPins, refPins, startEdge, startComparator,stopEdge, stopComparator, UnsignedM1D(numPins, numSamples), results, (FloatM2D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkSamples(measPins,results, expect - error, expect + error,period);
            pass = pass && result;
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            TMU.ReadMeasureSamples(measPins, results, (FloatM2D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkSamples(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.AbortPattern();

    return pass;
}

#endif

#if TEST_MeasureFrequency
////////////////////////////////////////////////////////////////////////////////
//
bool MeasureFrequency(StringS burstName, PinML measPins, TMU_EDGE_TYPE startEdge, int numSamples, int prescaler)
{
    IMPORT_UT_CONTEXT();

    ///////////////////////////////////////////////////////////////////////////
    bool pass = true;

    ////////////////////////////////////////////////////////////////////////////
    //
    int numPins = measPins.GetNumPins();

    FloatM1D expect(numPins, numSamples);
    FloatM1D error(numPins,0);
    FloatM1D period(numPins);

    for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
    {
        const Pulse& pulse = pulses[measPins[pinNo].GetName()];
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE site = it.GetValue();
            expect[site][pinNo] = 1./pulse.period()/prescaler;
            error[site][pinNo] = expect[site][pinNo]*0.01;
            period[site][pinNo] = pulse.period();
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    TMU.SetPrescaler(measPins,prescaler);
    TMU.SetFrequencyMeasure(measPins, expect, startEdge, UnsignedM1D(numPins, numSamples));

    ////////////////////////////////////////////////////////////////////
    DIGITAL.StartPattern(burstName);
    if (isOnTester() && (IntS("PatternRevision") == 1)) CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckAverage"))
    {
        FloatM1D results(numPins, 0);
        bool result;

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.MeasureFrequency(measPins, expect, startEdge, UnsignedM1D(numPins, numSamples), results, (FloatM1D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkAverage(measPins,results, expect - error, expect + error,period);
            pass = pass && result;
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            ////////////////////////////////////////////////////////////////////
            TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkAverage(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckSamples"))
    {
        FloatM2D results(numPins,numSamples,0);
        bool result;

        FloatM2D expect(numPins, numSamples);
        FloatM2D error(numPins, numSamples, 0);
        FloatM1D period(numPins);

        for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
        {
            const Pulse& pulse = pulses[measPins[pinNo].GetName()];
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE site = it.GetValue();
                expect[site][pinNo] = 1./pulse.period()/prescaler;
                error[site][pinNo] = expect[site][pinNo]*0.01;
                period[site][pinNo] = pulse.period();
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            TMU.ReadMeasureSamples(measPins, results, (FloatM2D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkSamples(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.AbortPattern();

    return pass;
}
#endif

#if TEST_MeasurePeriod
////////////////////////////////////////////////////////////////////////////////
//
bool MeasurePeriod(StringS burstName, PinML measPins, TMU_EDGE_TYPE startEdge, int numSamples, int prescaler)
{
    IMPORT_UT_CONTEXT();

    ///////////////////////////////////////////////////////////////////////////
    bool pass = true;

    ////////////////////////////////////////////////////////////////////////////
    //
    int numPins = measPins.GetNumPins();

    FloatM1D expect(numPins, numSamples);
    FloatM1D error(numPins, 0);
    FloatM1D period(numPins);

    for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
    {
        const Pulse& pulse = pulses[measPins[pinNo].GetName()];
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE site = it.GetValue();
            expect[site][pinNo] = pulse.period()*prescaler;
            error[site][pinNo] = expect[site][pinNo]*0.01;
            period[site][pinNo] = pulse.period();
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    TMU.SetPrescaler(measPins, prescaler);
    TMU.SetPeriodMeasure(measPins, expect, startEdge, UnsignedM1D(numPins, numSamples));

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.StartPattern(burstName);
    if (isOnTester() && (IntS("PatternRevision") == 1)) CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckAverage"))
    {
        FloatM1D results(numPins, 0);
        bool result;

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.MeasurePeriod(measPins, expect, startEdge, UnsignedM1D(numPins, numSamples), results, (FloatM1D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkAverage(measPins,results, expect - error, expect + error,period);
            pass = pass && result;
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            ////////////////////////////////////////////////////////////////////
            TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkAverage(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckSamples"))
    {
        FloatM2D results(numPins,numSamples,0);
        bool result;

        FloatM2D expect(numPins, numSamples);
        FloatM2D error(numPins, numSamples, 0);
        FloatM1D period(numPins);

        for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
        {
            const Pulse& pulse = pulses[measPins[pinNo].GetName()];
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE site = it.GetValue();
                expect[site][pinNo] = pulse.period()*prescaler;
                error[site][pinNo] = expect[site][pinNo]*0.01;
                period[site][pinNo] = pulse.period();
            }
        }
        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            TMU.ReadMeasureSamples(measPins, results, (FloatM2D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkSamples(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.AbortPattern();

    return pass;
}
#endif

#if TEST_MeasureDutyCycle
////////////////////////////////////////////////////////////////////////////////
//
bool MeasureDutyCycle(StringS burstName, PinML measPins, TMU_EDGE_TYPE startEdge, int numSamples)
{
    IMPORT_UT_CONTEXT();

    ///////////////////////////////////////////////////////////////////////////
    bool pass = true;

    ////////////////////////////////////////////////////////////////////////////
    //
    int numPins = measPins.GetNumPins();

    FloatM1D expect(numPins, numSamples);
    FloatM1D error(numPins, 1);
    FloatM1D period(numPins);

    for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
    {
        const Pulse& pulse = pulses[measPins[pinNo].GetName()];
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE site = it.GetValue();
            expect[site][pinNo] = pulse.dutyCycle(startEdge);
            period[site][pinNo] = pulse.period();
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    TMU.SetDutyCycleMeasure(measPins, expect, startEdge, UnsignedM1D(numPins, numSamples));

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.StartPattern(burstName);
    if (isOnTester() && (IntS("PatternRevision") == 1)) CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckAverage"))
    {
        FloatM1D results(numPins, 0);
        bool result;

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.MeasureDutyCycle(measPins, expect, startEdge, UnsignedM1D(numPins, numSamples), results, (FloatM1D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkAverage(measPins,results, expect - error, expect + error,period);
            pass = pass && result;
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            ////////////////////////////////////////////////////////////////////
            TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkAverage(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckSamples") & BoolS("Unsupported"))
    {
        FloatM2D results(numPins,numSamples,0);
        bool result;

        FloatM2D expect(numPins, numSamples);
        FloatM2D error(numPins, numSamples, 1);
        FloatM1D period(numPins);

        for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
        {
            const Pulse& pulse = pulses[measPins[pinNo].GetName()];
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE site = it.GetValue();
                expect[site][pinNo] = pulse.dutyCycle(startEdge);
                period[site][pinNo] = pulse.period();
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            TMU.ReadMeasureSamples(measPins, results, (FloatM2D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkSamples(measPins,results, expect - error, expect + error, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.AbortPattern();

    return pass;
}
#endif

#if TEST_MeasureDigitize
////////////////////////////////////////////////////////////////////////////////
//
bool MeasureDigitize(StringS burstName, PinML measPins, TMU_EDGE_TYPE startEdge, TMU_DIGITIZE_MODE digitizeMode, int numSamples)
{
    IMPORT_UT_CONTEXT();

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;

    ////////////////////////////////////////////////////////////////////////////
    //
    int numPins = measPins.GetNumPins();

    FloatM2D expect(numPins, numSamples);
    FloatM2D min(numPins, numSamples);
    FloatM2D max(numPins, numSamples);
    FloatM1D period(numPins);
    FloatM1D frequency(numPins);

    UnsignedM1D eventDelay = TMU.GetTriggerEventDelay(measPins);
    for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
    {
        const Pulse& pulse = pulses[measPins[pinNo].GetName()];
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE site = it.GetValue();
            double error = 1e-8;

            if (digitizeMode == TMU_DIGITIZE_RELATIVE )
            {
                double delta1;
                double delta2;

                if (startEdge == TMU_RISING_EDGE)
                {
                    delta1 = (pulse.mCHF - pulse.mCHR)*pulse.mPatternPeriod;
                    delta2 = (pulse.mCLF - pulse.mCHF + pulse.mCHR)*pulse.mPatternPeriod;
                }
                else
                {
                    delta2 = (pulse.mCHF - pulse.mCHR)*pulse.mPatternPeriod;
                    delta1 = (pulse.mCLF - pulse.mCHF + pulse.mCHR)*pulse.mPatternPeriod;
                }

                expect[site][pinNo][0] = 0;
                min[site][pinNo][0] = 0;
                max[site][pinNo][0] = 0;

                for (uint32_t sampleNo = 1; sampleNo< numSamples; sampleNo+=1)
                {
                    if ((sampleNo ^ eventDelay[site][pinNo]) & 1) expect[site][pinNo][sampleNo] = delta1;
                    else expect[site][pinNo][sampleNo] = delta2;

                    min[site][pinNo][sampleNo] = expect[site][pinNo][sampleNo] - error;
                    max[site][pinNo][sampleNo] = expect[site][pinNo][sampleNo] + error;

                }
            }

            if (digitizeMode == TMU_DIGITIZE_ABSOLUTE )
            {
                double lastEvent = pulse.mCLF*pulse.mPatternPeriod * (eventDelay[site][pinNo]/2);
                if ((startEdge == TMU_RISING_EDGE))
                lastEvent += (pulse.mCHF-pulse.mCHR) * pulse.mPatternPeriod * (eventDelay[site][pinNo] & 1);
                else
                lastEvent += (pulse.mCLF - pulse.mCHF + pulse.mCHR) * pulse.mPatternPeriod * (eventDelay[site][pinNo] & 1);

                double delta1;
                double delta2;

                if ((startEdge == TMU_RISING_EDGE))
                {
                    delta1 = (pulse.mCHF - pulse.mCHR)*pulse.mPatternPeriod;
                    delta2 = (pulse.mCLF - pulse.mCHF + pulse.mCHR)*pulse.mPatternPeriod;
                }
                else
                {
                    delta2 = (pulse.mCHF - pulse.mCHR)*pulse.mPatternPeriod;
                    delta1 = (pulse.mCLF - pulse.mCHF + pulse.mCHR)*pulse.mPatternPeriod;
                }

                expect[site][pinNo][0] = lastEvent;

                min[site][pinNo][0] = expect[site][pinNo][0] - error;
                max[site][pinNo][0] = expect[site][pinNo][0] + error;

                for (uint32_t sampleNo = 1; sampleNo< numSamples; sampleNo+=1)
                {
                    if ((sampleNo ^ eventDelay[site][pinNo]) & 1) lastEvent += delta1;
                    else lastEvent += delta2;

                    expect[site][pinNo][sampleNo] = lastEvent;
                    min[site][pinNo][sampleNo] = expect[site][pinNo][sampleNo] - error;
                    max[site][pinNo][sampleNo] = expect[site][pinNo][sampleNo] + error;

                }
            }

            period[site][pinNo] = pulse.period();
            frequency[site][pinNo] = 1./pulse.period();
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    TMU.SetDigitizeMeasure(measPins, frequency, UnsignedM1D(numPins, numSamples), startEdge, digitizeMode);

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.StartPattern(burstName);
    if (isOnTester() && (IntS("PatternRevision") == 1)) CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

    ////////////////////////////////////////////////////////////////////////////
    //
    if (BoolS("CheckSamples"))
    {
        FloatM2D results(numPins,numSamples,0);
        bool result;

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.MeasureDigitize(measPins, frequency, UnsignedM1D(numPins, numSamples), startEdge, digitizeMode, results, (FloatM2D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkSamples(measPins,results, min, max, period);
            pass = pass && result;
        }

        ////////////////////////////////////////////////////////////////////////
        if (numPins == 1)
        {
            TMU.Start(measPins);

            BoolM1D timeout= TMU.Wait(measPins);
            result = checkTimeout(measPins, timeout, BoolM1D(numPins,false));
            pass = pass && result;
            BREAKPOINT("AfterTest", result);

            TMU.ReadMeasureSamples(measPins, results, (FloatM2D) UTL_VOID);
            if (isSim()) results = expect;

            result = checkSamples(measPins,results, min, max, period);
            pass = pass && result;

            BREAKPOINT("AfterTest", result);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.AbortPattern();

    return pass;
}
#endif

#if TEST_MeasureFrequencyByCount

////////////////////////////////////////////////////////////////////////////////
//
static bool MeasureFrequencyByCount(StringS burstName, PinML measPins)
{
    IMPORT_UT_CONTEXT();

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;

    ////////////////////////////////////////////////////////////////////////////
    //
    int numPins = measPins.GetNumPins();
    int numPulses = 2000;

    FloatM1D period(numPins);

    FloatM1D frequency(numPins);
    FloatM1D resolution(numPins);
    FloatM1D pulseCount(numPins);
    FloatM1D gateTime(numPins);

    FloatM1D frequencyError(numPins, 1e-1);
    FloatM1D resolutionError(numPins, 1e-1);
    FloatM1D pulseCountError(numPins, 1e-1);
    FloatM1D gateTimeError(numPins, 1e-1);

    for (uint32_t pinNo =0; pinNo<numPins; pinNo++)
    {
        const Pulse& pulse = pulses[measPins[pinNo].GetName()];
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE site = it.GetValue();
            period[site][pinNo] = pulse.period();
            frequency[site][pinNo] = pulse.frequency();
            pulseCount[site][pinNo] = pulse.frequency()/1000;
            resolution[site][pinNo] = 1000;
            gateTime[site][pinNo] = 0.001;

            frequencyError[site][pinNo] = frequency[site][pinNo]*0.01;
            pulseCountError[site][pinNo] = pulseCount[site][pinNo]*0.01;
            resolutionError[site][pinNo] = resolution[site][pinNo]*0.01;
            gateTimeError[site][pinNo] = gateTime[site][pinNo]*0.01;
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    DIGITAL.StartPattern(burstName);
    if (isOnTester() && (IntS("PatternRevision") == 1)) CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

    ////////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {
        FloatM1D results(numPins, 0);
        bool result;

        {
            dprintf("        Measure Frequency ...\n");
            TMU.MeasureFrequencyByCount(measPins, UnsignedM1D(numPins, numPulses), frequency/2, results, (FloatM1D) UTL_VOID);
            if (isSim()) results = frequency;

            result = checkAverage(measPins,results, frequency - frequencyError, frequency + frequencyError,period);
            pass = pass && result;

            CHECK(result);
            BREAKPOINT("AfterTest", result);

            dprintf("        Read Gate Time ...\n");
            TMU.ReadGateTime(measPins, results, (FloatM1D) UTL_VOID);
            if (isSim()) results = gateTime;

            result = checkAverage(measPins,results, gateTime - gateTimeError, gateTime + gateTimeError,period);
            pass = pass && result;

            CHECK(result);
            BREAKPOINT("AfterTest", result);

            dprintf("        Read Resolution ...\n");
            TMU.ReadResolution(measPins, results, (FloatM1D) UTL_VOID);
            if (isSim()) results = resolution;

            result = checkAverage(measPins,results, resolution - resolutionError, resolution + resolutionError,period);
            pass = pass && result;

            CHECK(result);
            BREAKPOINT("AfterTest", result);
        }
    }

    {
        UnsignedM1D results(numPins, 0);
        bool result;

        {
            dprintf("        Read Pulse Count ...\n");
            TMU.ReadPulseCount(measPins, results, (UnsignedM1D) UTL_VOID);
            if (isSim()) results = pulseCount;

            result = checkAverage(measPins,results, pulseCount - pulseCountError, pulseCount + pulseCountError,period);
            pass = pass && result;

            CHECK(result);
            BREAKPOINT("AfterTest", result);

        }
    }

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.AbortPattern();

    return pass;
}
#endif

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    UT_LoadBoardInfo(); // print installed load board
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
//
TEST(Info)
{
    static int loopNo = 1;

    if (loopNo == 1)
    {
        cout << "========================= Info =================================" << endl;

        StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
        cout << endl;
        cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
        cout << "Num Sites     = " << LoadedSites.GetNumSites() << endl;
        cout << "Num Pins      = " << PinML("AllPins").GetNumPins() << endl;
        print("AllPins");
        cout << endl;

        printf("\n");
        printf("Verbose Level = %d\n", (int) VerboseLevel());
        printf("EUT           = %s\n", isEUT() ? "true" : "false");
        printf("HUT           = %s\n", isHUT() ? "true" : "false");
        printf("Simulator     = %s\n", isSim() ? "true" : "false");
    }
    printf("\nLoop No = %d\n", loopNo++);
}

#if 1
////////////////////////////////////////////////////////////////////////////////
//
TEST(Test1)
{
    PinML pins("AllPins");

    ////////////////////////////////////////////////////////////////////////////
    if (1)
    {
        printf("================================================================\n");

        ////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
#if COMPILE_DEBUG_CODE
        if (BoolS("Functional"))
        {
            BoardInfoStruct Info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

            if (Info.Prefix == 974 && Info.PartNumber == 1075)  //LTXC_FX_FVLB2
            {
                DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
                DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);

                VERBOSE(Functional("Burst1", 24, pins));

                DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
            }
        }
#endif

        if (1)
        {
            DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
            TMU.Connect(pins, TMU_DIGITAL_TO_DUT);

            Pulse pulse5432(5.0, 9.0, 12.0, 14.0, 1. / 10e6);
            Pulse pulse2345(3.0, 5.0, 10.0, 14.0, 1. / 10e6);
            Pulse pulse4321(4.0, 7.0, 9.0, 10.0, 1. / 10e6);
            Pulse pulse1234(2.0, 3.0, 7.0, 10.0, 1. / 10e6);

            pulses["P00"] = pulse5432;
            pulses["P01"] = pulse2345;
            pulses["P02"] = pulse4321;
            pulses["P03"] = pulse1234;

            pulses["P04"] = pulse5432;
            pulses["P05"] = pulse2345;
            pulses["P06"] = pulse4321;
            pulses["P07"] = pulse1234;

            ////////////////////////////////////////////////////////////////////
            if (BoolS("TriggerOnPin"))
            {
                dprintf("\nTrigger On Pin\n");
                TMU_TRIGGER_TYPE triggerType = TMU_TRIGGER_ON_PIN;

                ////////////////////////////////////////////////////////
                if (BoolS("MeasureRiseTime"))
                {
                    dprintf("\n");
                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);
                    VERBOSE(MeasureRiseTime("Burst2", "P00", 4));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);
                    VERBOSE(MeasureRiseTime("Burst2", "P01", 4));
                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasureFallTime"))
                {
                    dprintf("\n");
                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);
                    VERBOSE(MeasureFallTime("Burst2", "P00", 4));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);
                    VERBOSE(MeasureFallTime("Burst2", "P01", 4));
                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasurePulseWidth"))
                {
                    dprintf("\n");

                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 4));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);

                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 4));

                    TriggerSetup("P00+P02", "P04+P05", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 4));

                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasureDelay"))
                {
                    dprintf("\n");
                    TriggerSetup("P00", "P06", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasureDelay("Burst2", "P00", "P04", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasureDelay("Burst2", "P00", "P04", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 4));
                    VERBOSE(MeasureDelay("Burst2", "P00", "P04", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasureDelay("Burst2", "P00", "P04", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 4));
                    VERBOSE(MeasureDelay("Burst2", "P00", "P04", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasureDelay("Burst2", "P00", "P04", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 4));
                    VERBOSE(MeasureDelay("Burst2", "P00", "P04", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasureDelay("Burst2", "P00", "P04", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 4));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);

                    VERBOSE(MeasureDelay("Burst2", "P01", "P05", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasureDelay("Burst2", "P01", "P05", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 4));
                    VERBOSE(MeasureDelay("Burst2", "P01", "P05", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasureDelay("Burst2", "P01", "P05", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 4));

                    VERBOSE(MeasureDelay("Burst2", "P01", "P05", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasureDelay("Burst2", "P01", "P05", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 4));
                    VERBOSE(MeasureDelay("Burst2", "P01", "P05", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasureDelay("Burst2", "P01", "P05", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 4));

                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasureFrequency"))
                {
                    dprintf("\n");
                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasureFrequency("Burst2", "P00", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasureFrequency("Burst2", "P00", TMU_RISING_EDGE, 1, 2));
                    VERBOSE(MeasureFrequency("Burst2", "P00", TMU_RISING_EDGE, 1, 4));
                    VERBOSE(MeasureFrequency("Burst2", "P00", TMU_RISING_EDGE, 1, 8));
                    VERBOSE(MeasureFrequency("Burst2", "P00", TMU_RISING_EDGE, 1, 16));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);

                    VERBOSE(MeasureFrequency("Burst2", "P01", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasureFrequency("Burst2", "P01", TMU_RISING_EDGE, 1, 2));
                    VERBOSE(MeasureFrequency("Burst2", "P01", TMU_RISING_EDGE, 1, 4));
                    VERBOSE(MeasureFrequency("Burst2", "P01", TMU_RISING_EDGE, 1, 8));
                    VERBOSE(MeasureFrequency("Burst2", "P01", TMU_RISING_EDGE, 1, 16));

                    TriggerSetup("P00+P01+P02", "P04+P05+P06", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasureFrequency("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasureFrequency("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 2));
                    VERBOSE(MeasureFrequency("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 4));
                    VERBOSE(MeasureFrequency("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 8));
                    VERBOSE(MeasureFrequency("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 16));
                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasurePeriod"))
                {
                    dprintf("\n");

                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasurePeriod("Burst2", "P00", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasurePeriod("Burst2", "P00", TMU_RISING_EDGE, 1, 2));
                    VERBOSE(MeasurePeriod("Burst2", "P00", TMU_RISING_EDGE, 1, 4));
                    VERBOSE(MeasurePeriod("Burst2", "P00", TMU_RISING_EDGE, 1, 8));
                    VERBOSE(MeasurePeriod("Burst2", "P00", TMU_RISING_EDGE, 1, 16));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);

                    VERBOSE(MeasurePeriod("Burst2", "P01", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasurePeriod("Burst2", "P01", TMU_RISING_EDGE, 1, 2));
                    VERBOSE(MeasurePeriod("Burst2", "P01", TMU_RISING_EDGE, 1, 4));
                    VERBOSE(MeasurePeriod("Burst2", "P01", TMU_RISING_EDGE, 1, 8));
                    VERBOSE(MeasurePeriod("Burst2", "P01", TMU_RISING_EDGE, 1, 16));

                    TriggerSetup("P00+P01+P02", "P04+P05+P06", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasurePeriod("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasurePeriod("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 2));
                    VERBOSE(MeasurePeriod("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 4));
                    VERBOSE(MeasurePeriod("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 8));
                    VERBOSE(MeasurePeriod("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 16));
                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasureDutyCycle"))
                {
                    dprintf("\n");
                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasureDutyCycle("Burst2", "P00", TMU_RISING_EDGE, 1));
                    VERBOSE(MeasureDutyCycle("Burst2", "P00", TMU_FALLING_EDGE, 1));

                    VERBOSE(MeasureDutyCycle("Burst2", "P00", TMU_RISING_EDGE, 4));
                    VERBOSE(MeasureDutyCycle("Burst2", "P00", TMU_FALLING_EDGE, 4));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);

                    VERBOSE(MeasureDutyCycle("Burst2", "P01", TMU_RISING_EDGE, 4));
                    VERBOSE(MeasureDutyCycle("Burst2", "P01", TMU_FALLING_EDGE, 4));

                    TriggerSetup("P00+P01", "P04+P05", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasureDutyCycle("Burst2", "P00+P01", TMU_RISING_EDGE, 4));
                    VERBOSE(MeasureDutyCycle("Burst2", "P00+P01", TMU_FALLING_EDGE, 4));
                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasureDigitize"))
                {
                    for (uint32_t eventDelay = 0; eventDelay < 15; eventDelay += 7)
                    {
                        dprintf("\n");
                        dprintf("EventDelay = %d\n", eventDelay);

                        TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);
                        TMU.SetTriggerEventDelay("P00", eventDelay);

                        VERBOSE(MeasureDigitize("Burst2", "P00", TMU_RISING_EDGE, TMU_DIGITIZE_RELATIVE, 8));
                        VERBOSE(MeasureDigitize("Burst2", "P00", TMU_FALLING_EDGE, TMU_DIGITIZE_RELATIVE, 8));
                        VERBOSE(MeasureDigitize("Burst2", "P00", TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE, 8));
                        VERBOSE(MeasureDigitize("Burst2", "P00", TMU_FALLING_EDGE, TMU_DIGITIZE_ABSOLUTE, 8));

                        TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);
                        TMU.SetTriggerEventDelay("P01", eventDelay);

                        VERBOSE(MeasureDigitize("Burst2", "P01", TMU_FALLING_EDGE, TMU_DIGITIZE_ABSOLUTE, 8));
                        VERBOSE(MeasureDigitize("Burst2", "P01", TMU_RISING_EDGE, TMU_DIGITIZE_RELATIVE, 8));
                        VERBOSE(MeasureDigitize("Burst2", "P01", TMU_FALLING_EDGE, TMU_DIGITIZE_RELATIVE, 8));
                        VERBOSE(MeasureDigitize("Burst2", "P01", TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE, 8));

                        TMU.SetTriggerEventDelay("P00+P01", eventDelay);
                        TriggerSetup("P00+P01", "P04+P05", triggerType, TMU_RISING_EDGE);

                        VERBOSE(MeasureDigitize("Burst2", "P00+P01", TMU_RISING_EDGE, TMU_DIGITIZE_RELATIVE, 8));
                        VERBOSE(MeasureDigitize("Burst2", "P00+P01", TMU_FALLING_EDGE, TMU_DIGITIZE_RELATIVE, 8));
                        VERBOSE(MeasureDigitize("Burst2", "P00+P01", TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE, 8));
                        VERBOSE(MeasureDigitize("Burst2", "P00+P01", TMU_FALLING_EDGE, TMU_DIGITIZE_ABSOLUTE, 8));
                    }
                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasureFrequencyByCount"))
                {

                    dprintf("\n");
                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);
                    VERBOSE(MeasureFrequencyByCount("Burst2", "P00"));

                    TriggerSetup("P02", "P06", triggerType, TMU_FALLING_EDGE);
                    VERBOSE(MeasureFrequencyByCount("Burst2", "P02"));

                    TriggerSetup("P00+P02", "P04+P06", triggerType, TMU_RISING_EDGE);
                    VERBOSE(MeasureFrequencyByCount("Burst2", "P00+P02"));
                }
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("TriggerImmediate"))
            {
                dprintf("\nTrigger Immediate\n");
                TMU_TRIGGER_TYPE triggerType = TMU_TRIGGER_IMMEDIATE;

                if (BoolS("MeasureRiseTime"))
                {
                    dprintf("\n");
                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);
                    VERBOSE(MeasureRiseTime("Burst2", "P00", 1));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);
                    VERBOSE(MeasureRiseTime("Burst2", "P01", 1));

//                    TriggerSetup("P00+P01+P08", "P04+P05+P06", triggerType, TMU_RISING_EDGE);
//                    VERBOSE(MeasureRiseTime("Burst2", "P00+P01+P08", 1));
                }

                if (BoolS("MeasureFallTime"))
                {
                    dprintf("\n");
                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);
                    VERBOSE(MeasureFallTime("Burst2", "P00", 1));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);
                    VERBOSE(MeasureFallTime("Burst2", "P01", 1));

//                    TriggerSetup("P00+P01+P08", "P04+P05+P06", triggerType, TMU_RISING_EDGE);
//                    VERBOSE(MeasureFallTime("Burst2", "P00+P01+P08", 1));
                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasurePulseWidth"))
                {
                    dprintf("\n");

                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 1));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);

                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P01", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 1));

                    TriggerSetup("P00+P02", "P04+P05", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 1));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00+P02", TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 1));

                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasureFrequency"))
                {
                    dprintf("\n");
                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasureFrequency("Burst2", "P00", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasureFrequency("Burst2", "P00", TMU_RISING_EDGE, 1, 2));
                    VERBOSE(MeasureFrequency("Burst2", "P00", TMU_RISING_EDGE, 1, 4));
                    VERBOSE(MeasureFrequency("Burst2", "P00", TMU_RISING_EDGE, 1, 8));
                    VERBOSE(MeasureFrequency("Burst2", "P00", TMU_RISING_EDGE, 1, 16));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);

                    VERBOSE(MeasureFrequency("Burst2", "P01", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasureFrequency("Burst2", "P01", TMU_RISING_EDGE, 1, 2));
                    VERBOSE(MeasureFrequency("Burst2", "P01", TMU_RISING_EDGE, 1, 4));
                    VERBOSE(MeasureFrequency("Burst2", "P01", TMU_RISING_EDGE, 1, 8));
                    VERBOSE(MeasureFrequency("Burst2", "P01", TMU_RISING_EDGE, 1, 16));

                    TriggerSetup("P00+P01+P02", "P04+P05+P06", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasureFrequency("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasureFrequency("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 2));
                    VERBOSE(MeasureFrequency("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 4));
                    VERBOSE(MeasureFrequency("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 8));
                    VERBOSE(MeasureFrequency("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 16));
                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasurePeriod"))
                {
                    dprintf("\n");

                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasurePeriod("Burst2", "P00", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasurePeriod("Burst2", "P00", TMU_RISING_EDGE, 1, 2));
                    VERBOSE(MeasurePeriod("Burst2", "P00", TMU_RISING_EDGE, 1, 4));
                    VERBOSE(MeasurePeriod("Burst2", "P00", TMU_RISING_EDGE, 1, 8));
                    VERBOSE(MeasurePeriod("Burst2", "P00", TMU_RISING_EDGE, 1, 16));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);

                    VERBOSE(MeasurePeriod("Burst2", "P01", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasurePeriod("Burst2", "P01", TMU_RISING_EDGE, 1, 2));
                    VERBOSE(MeasurePeriod("Burst2", "P01", TMU_RISING_EDGE, 1, 4));
                    VERBOSE(MeasurePeriod("Burst2", "P01", TMU_RISING_EDGE, 1, 8));
                    VERBOSE(MeasurePeriod("Burst2", "P01", TMU_RISING_EDGE, 1, 16));

                    TriggerSetup("P00+P01+P02", "P04+P05+P06", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasurePeriod("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasurePeriod("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 2));
                    VERBOSE(MeasurePeriod("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 4));
                    VERBOSE(MeasurePeriod("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 8));
                    VERBOSE(MeasurePeriod("Burst2", "P00+P01+P02", TMU_RISING_EDGE, 1, 16));
                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasureDutyCycle"))
                {
                    dprintf("\n");
                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasureDutyCycle("Burst2", "P00", TMU_RISING_EDGE, 1));
                    VERBOSE(MeasureDutyCycle("Burst2", "P00", TMU_FALLING_EDGE, 1));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);

                    VERBOSE(MeasureDutyCycle("Burst2", "P01", TMU_RISING_EDGE, 1));
                    VERBOSE(MeasureDutyCycle("Burst2", "P01", TMU_FALLING_EDGE, 1));

                    TriggerSetup("P00+P01", "P04+P05", triggerType, TMU_RISING_EDGE);

                    VERBOSE(MeasureDutyCycle("Burst2", "P00+P01", TMU_RISING_EDGE, 1));
                    VERBOSE(MeasureDutyCycle("Burst2", "P00+P01", TMU_FALLING_EDGE, 1));
                }

                ////////////////////////////////////////////////////////
                if (BoolS("MeasureFrequencyByCount"))
                {

                    dprintf("\n");
                    TriggerSetup("P00", "P04", triggerType, TMU_RISING_EDGE);
                    VERBOSE(MeasureFrequencyByCount("Burst2", "P00"));

                    TriggerSetup("P01", "P05", triggerType, TMU_FALLING_EDGE);
                    VERBOSE(MeasureFrequencyByCount("Burst2", "P01"));

                    TriggerSetup("P00+P02", "P04+P06", triggerType, TMU_RISING_EDGE);
                    VERBOSE(MeasureFrequencyByCount("Burst2", "P00+P02"));
                }
            }

            if (BoolS("TriggerOnSyncRef"))
            {
                dprintf("\nTrigger On Sync Reference\n");
                {
                    DIGITAL.ConnectSyncRefs("Burst2");
                    TMU.SetTrigger("P00", TMU_TRIGGER_ON_SYNCREF, "Trig1");
                    VERBOSE(MeasureRiseTime("Burst2", "P00", 4));
                    VERBOSE(MeasureFallTime("Burst2", "P00", 4));
                    VERBOSE(MeasurePulseWidth("Burst2", "P00", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasureDelay("Burst2", "P00", "P04", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 4));
                    VERBOSE(MeasureFrequency("Burst2", "P00", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasurePeriod("Burst2", "P00", TMU_RISING_EDGE, 1, 1));
                    VERBOSE(MeasureDutyCycle("Burst2", "P00", TMU_RISING_EDGE, 1));
                    VERBOSE(MeasureDutyCycle("Burst2", "P00", TMU_RISING_EDGE, 4));
                    VERBOSE(MeasureDigitize("Burst2", "P00", TMU_RISING_EDGE, TMU_DIGITIZE_RELATIVE, 8));

                    VERBOSE(MeasureFrequencyByCount("Burst2", "P00+P02"));
                }

            }

            TMU.Disconnect(pins);
        }
    }

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
//
TEST(CleanUp)
{
    printf("================================================================\n");
}
#endif

/////////////////////////////// Done ///////////////////////////////////////////

