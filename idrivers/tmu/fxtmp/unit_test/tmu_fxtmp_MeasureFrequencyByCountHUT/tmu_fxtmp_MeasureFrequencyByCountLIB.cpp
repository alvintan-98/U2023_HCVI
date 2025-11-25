#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <Unison.h>
#include <dev/UTLDigitalSupport.h>

#include <unit_test/LtxUtso.h>
#include <stdio.h>
#include <stdarg.h>

using namespace std;

////////////////////////////////////////////////////////////////////////////////
//
#define dcout if (BoolS("Debug")) cout
#define dprintf(x, ...) if (BoolS("Debug")) printf(x,  ##__VA_ARGS__)

#define INCLUDE_ALL 0

#if INCLUDE_ALL
static bool isSim()
{
    static bool isSim = UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator();
    return isSim;
}
#endif


////////////////////////////////////////////////////////////////////////////////
//
double patternFrequency = 10e+6;

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    UT_LoadBoardInfo(); // print installed load board
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(FrequencyCounterByCount)
{
    ////////////////////////////////////////////////////////////////////////////
    // The pins have different numbers of cycles per pulse
    std::map<StringS, int> pinPulseLength;
    pinPulseLength["P00"] = 2;
    pinPulseLength["P01"] = 4;
    pinPulseLength["P02"] = 8;
    pinPulseLength["P03"] = 16;
    pinPulseLength["P04"] = 32;
    pinPulseLength["P27"] = 32;
    pinPulseLength["P28"] = 16;
    pinPulseLength["P29"] = 8;
    pinPulseLength["P30"] = 4;
    pinPulseLength["P31"] = 2;


    ////////////////////////////////////////////////////////////////////////////
    //
    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels1", "Setup1", "fxTmpPatternSyncTable");
    CHECK(setupObjects.Valid());

    ////////////////////////////////////////////////////////////////////////////
    //
    if (setupObjects.Valid())
    {
        RunTime.Breakpoint("BeforeTest", "DCTest: After test");
        {
            StringS BurstLoop("Pat1.PatEndless");
            PinML pinsFC1("pinGroupFC1");
            PinML pinsFC2("pinGroupFC1+pinGroupFC2");
            utl_IPinML ipinsFC1 = UTL_GetInternalPinML(pinsFC1);
            utl_IPinML ipinsFC2 = UTL_GetInternalPinML(pinsFC2);

            ////////////////////////////////////////////////////////////////////
            // measured values
            FloatM1D results;
            UnsignedM1D resCount;
            FloatM1D resGateTime;
            FloatM1D resResolution;

            ////////////////////////////////////////////////////////////////////
            // expected values
            UnsignedM1D expCount(pinsFC1.GetNumPins(), 0);
            FloatM1D expVal(pinsFC1.GetNumPins(), 0.0);
            FloatM1D expResolution(pinsFC1.GetNumPins(), 0.0);
            FloatM1D gateTime(pinsFC1.GetNumPins(), 0.0);

            ////////////////////////////////////////////////////////////////////
            // iterators
            utl_IPinMLIter piter;
            utl_IRWFloatM1DIter gateTimeIter(gateTime, piter);
            utl_IRWFloatM1DIter expResolutionIter(expResolution, piter);
            utl_IRWUnsignedM1DIter expCountIter(expCount, piter);
            utl_IRWFloatM1DIter expValIter(expVal, piter);

            ////////////////////////////////////////////////////////////////////
            // Asynchronous measurement where the MeasureFrequencyByCount is not starting
            // the pattern. So we start the pattern before we call it.
            {
                ////////////////////////////////////////////////////////////////
                //
                if (1)
                {
                    cout << "Asynchronous measurement where pattern is started before calling MeasureFrequencyByCount" << endl;
                    for (piter = ipinsFC1.Begin(); !piter.End(); piter++)
                    {
                        *gateTimeIter = 100e-6;
                        *expResolutionIter = 1 / *gateTimeIter;

                        *expValIter = patternFrequency / pinPulseLength[(*piter).GetPinName()];
                        // the + 1 fixes floating point rounding issues in the range selection
                        *expCountIter = static_cast<unsigned int>(static_cast<int>(*gateTimeIter * *expValIter)) + 1;
                    }

                    dcout << expCount << "   " << expVal << endl;

                    DIGITAL.StartPattern(BurstLoop);
                    TIME.Wait(50e-6);
                    TMU.MeasureFrequencyByCount(pinsFC1, expCount, expVal, results, expVal);
                    CHECK_CLOSE(expVal, results, expVal * 0.1);
                    TMU.ReadPulseCount(pinsFC1, resCount, expCount);
                    CHECK_CLOSE(expCount, resCount, 3);
                    TMU.ReadGateTime(pinsFC1, resGateTime, gateTime);
                    CHECK_CLOSE(gateTime, resGateTime, gateTime * 0.2);
                    TMU.ReadResolution(pinsFC1, resResolution, expResolution);
                    CHECK_CLOSE(expResolution, resResolution, expResolution * 0.1);

                    TMU.MeasureFrequencyByCount(pinsFC1, expCount, expVal, results, expVal);
                    CHECK_CLOSE(expVal, results, expVal * 0.1);
                }

                ////////////////////////////////////////////////////////////////
                // This test has a different gate time per-pin and uses 4
                // pins on the same patgen forcing us to do 4 phases
                if (1)
                {
                    cout << "Measurement using all 4 phases" << endl;
                    FloatM1D results2;
                    UnsignedM1D resCount2;
                    FloatM1D resGateTime2;
                    FloatM1D resResolution2;
                    UnsignedM1D expCount2(pinsFC2.GetNumPins(), 0);
                    FloatM1D expVal2(pinsFC2.GetNumPins(), 0.0);
                    FloatM1D expResolution2(pinsFC2.GetNumPins(), 0.0);
                    FloatM1D gateTime2(pinsFC2.GetNumPins(), 0.0);
                    utl_IRWFloatM1DIter gateTimeIter2(gateTime2, piter);
                    utl_IRWFloatM1DIter expResolutionIter2(expResolution2, piter);
                    utl_IRWUnsignedM1DIter expCountIter2(expCount2, piter);
                    utl_IRWFloatM1DIter expValIter2(expVal2, piter);

                    ////////////////////////////////////////////////////////////
                    // Different gate times per pin
                    for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                    {
                        SITE site = it.GetValue();

                        gateTime2[site][0] = 100e-6;
                        gateTime2[site][1] = 1000e-6;
                        gateTime2[site][2] = 10e-3;
                        gateTime2[site][3] = 1e-3;
                    }

                    for (piter = ipinsFC2.Begin(); !piter.End(); piter++)
                    {
                        *expResolutionIter2 = 1 / *gateTimeIter2;
                        //*expValIter2 = patternFrequency / pinPulseLength[(*piter).GetResource()];
                        *expValIter2 = patternFrequency / pinPulseLength[(*piter).GetPinName()];
                        // the + 1 fixes floating point rounding issues in the range selection
                        *expCountIter2 = static_cast<unsigned int>(static_cast<int>(*gateTimeIter2 * *expValIter2)) + 1;
                    }

                    TMU.MeasureFrequencyByCount(pinsFC2, expCount2, expVal2, results2, expVal2);
                    CHECK_CLOSE(expVal2, results2, expVal2 * 0.1);
                    TMU.ReadPulseCount(pinsFC2, resCount2, expCount2);
                    CHECK_CLOSE(expCount2, resCount2, 2);
                    TMU.ReadGateTime(pinsFC2, resGateTime2, gateTime2);
                    CHECK_CLOSE(gateTime2, resGateTime2, gateTime2 * 0.2);
                    TMU.ReadResolution(pinsFC2, resResolution2, expResolution2);
                    CHECK_CLOSE(expResolution2, resResolution2, expResolution2 * 0.1);
                }

                /////////////////////////////////////////////////////////////
                // Overflow test
                if (0) // QQQ incorrect test
                {
                    cout << "Overflow test." << endl;
                    for (piter = ipinsFC1.Begin(); !piter.End(); piter++)
                    {
                        *gateTimeIter = 1.0;
                        *expResolutionIter = 1 / *gateTimeIter;
                        *expValIter = 1;
                        *expCountIter = 0;
                    }

                    dcout << expCount <<"   "<< expVal <<endl;

                    TMUStatusM1D statusRes(pinsFC1.GetNumPins(), TMU_STATUS_IDLE);
                    TMUStatusM1D overflowStatus(pinsFC1.GetNumPins(), TMU_STATUS_OVERFLOW);
                    TMU.MeasureFrequencyByCount(pinsFC1, expCount, expVal, results, expVal);
                    TMU.ReadStatus(pinsFC1, statusRes, overflowStatus);
                    CHECK_EQUAL(overflowStatus, statusRes);
                }

                ///////////////////////////////////////////////////////////
                // Expected values missing test
                if (1)
                {
                    cout << "Test with expected values missing, using autorange." << endl;
                    for (piter = ipinsFC1.Begin(); !piter.End(); piter++)
                    {
                        //*expValIter = patternFrequency / pinPulseLength[(*piter).GetResource()];
                        *expValIter = patternFrequency / pinPulseLength[(*piter).GetPinName()];
                        *expCountIter = 0;
                    }
                    dcout << expCount << "   " << expVal << endl;

                    TMU.MeasureFrequencyByCount(pinsFC1, expCount, expVal, results, expVal);
                    CHECK_CLOSE(expVal, results, expVal * 0.1);

                    DIGITAL.AbortPattern();
                }
                ////////////////////////////////////////////////////////////////

                // Test the API versions with pattern execution
                if (1)
                {
                    cout << "Test with pattern executed by API with TMU_TRIGGER_NOW trigger mode." << endl;
                    for (piter = ipinsFC1.Begin(); !piter.End(); piter++)
                    {
                        *gateTimeIter = 100e-6;
                        *expResolutionIter = 1 / *gateTimeIter;  // inverse of the gate time
                        //*expValIter = patternFrequency / pinPulseLength[(*piter).GetResource()];
                        *expValIter = patternFrequency / pinPulseLength[(*piter).GetPinName()];
                        // the + 1 fixes floating point rounding issues in the range selection
                        *expCountIter = static_cast<unsigned int>(static_cast<int>(*gateTimeIter * *expValIter)) + 1;
                    }

                    dcout << expCount << "   " << expVal << endl;

                    ////////////////////////////////////////////////////////////
                    // This test has the API invoking the pattern, but it is still an
                    // asynchronous measurement (due to the TriggerMode being TMU_TRIGGER_NOW)

                    results.Clear();
                    int numPins = pinsFC1.GetNumPins();
                    FloatM1D SimValue(numPins, 0.0);
                    TMUTriggerModeS TriggerMode = TMU_TRIGGER_NOW;
                    TMU.MeasureFrequencyByCount(pinsFC1, BurstLoop,
                                                expCount,
                                                expVal, TriggerMode, results, expVal);
                    RunTime.Breakpoint("AfterBurst", "UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK trigger now");
                    CHECK_CLOSE(expVal, results, expVal * 0.1);
                    TMU.ReadPulseCount(pinsFC1, resCount, expCount);
                    CHECK_CLOSE(expCount, resCount, 2);
                    TMU.ReadGateTime(pinsFC1, resGateTime, gateTime);
                    CHECK_CLOSE(gateTime, resGateTime, gateTime * 0.2);
                    TMU.ReadResolution(pinsFC1, resResolution, expResolution);
                    CHECK_CLOSE(expResolution, resResolution, expResolution * 0.1);
                }
            }

            ////////////////////////////////////////////////////////////////////
            // This synchronous mode uses a pattern label based trigger
            if (1)
            {

                cout << "Test with pattern executed by API with label trigger mode." << endl;
                std::cout << "Measure by count sync test -- trigger label" << std::endl;

                StringS BurstPatTrigger("Pat1.PatWithLabelTrigger");
                results.Clear();

                TMU.MeasureFrequencyByCount(pinsFC1, BurstPatTrigger, expCount, expVal, "Pat1.PatWithLabelTriggerLabel", results, expVal);
                RunTime.Breakpoint("AfterBurst", "UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK trigger on label");
                CHECK_CLOSE(expVal, results, expVal * 0.1);
                TMU.ReadPulseCount(pinsFC1, resCount, expCount);
                CHECK_CLOSE(expCount, resCount, 2);
                TMU.ReadGateTime(pinsFC1, resGateTime, gateTime);
                CHECK_CLOSE(gateTime, resGateTime, gateTime * 0.2);
                TMU.ReadResolution(pinsFC1, resResolution, expResolution);
                CHECK_CLOSE(expResolution, resResolution, expResolution * 0.1);
            }
        }
    }
}
