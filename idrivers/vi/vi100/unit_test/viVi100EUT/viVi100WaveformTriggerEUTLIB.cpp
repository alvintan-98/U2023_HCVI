/************************************************************************* \
* (c) Copyright 2023-2024, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// viVi100WaveformTriggerEUTLIB.cpp
//-----------------------------------------------------------------------------

#include "./viVi100EUT.h"
#include "BaseObjSupport.h" // to enable utl_sites in the measure test block - site loop tests

using namespace VI100_VI_EUT;
using namespace LTXC::VI100_SUP_LIB;

// Test blocks that can be disabled
#define TEST_WAVEFORM_CPU_TRIGGER             1
#define TEST_TRIGGER_EVENT_BUS                1
#define TEST_WAVEFORM_GLITCH_PROTECT          1
#define TEST_ARBITRARY_SINE_WAVEFORM          1

//------------------------------------------------------------------------------
// Check Adapterboard
//------------------------------------------------------------------------------
TEST(Adapterboard)
{
    PrintTestName();

    // Check if the current active adapterboard is the one needed and set it active if necessary
    const StringS needAdapterboard("AdapterBoard_vi100");
    StringS activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
    const Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard);
    CHECK(desiredAdapterboard.Valid());
    if ( !desiredAdapterboard.Valid() ) {
        VERBOSE_TEXT(std::cout << "Aborting - Can't find valid required Adapterboard " << needAdapterboard << std::endl);
        return;
    }
    if ( activeAdapterboard != needAdapterboard ) {
        SetActiveAdapterboard(needAdapterboard);
        activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
        if ( activeAdapterboard != desiredAdapterboard.GetName() ) {
            VERBOSE_TEXT(std::cout << "Aborting - Failed to activate required Adapterboard " << needAdapterboard << std::endl);
            return;
        }
    }

    // FIXME: InitInstanceMap(); // Do not by-pass this call (calls UTL_DRIVER_EVENT_PROGRAM_PINMAP)

    // FCM_CSR.CAL_BYPASS default is 0, set it to 1, keep the same behavior as HUT,
    // no need to set FCM_CSR.CAL_BYPASS back to 0 after running EUT, because simulator restarts every time.
    LTXC::VI100_SUP_LIB::enableCalBypass();

    // Check the pins of ganging in each quadrant and each spanning quadrants cases
    PinML const& pins(pinMainAB);
    int   const& expectedNumPins(expectedNumPinMainAB[gangFactor - 1]);
    CHECK_EQUAL(expectedNumPins, pins.GetNumPins());
    for (PinMLIter pin = pins.Begin(); !pin.End(); ++pin) {
        CHECK_EQUAL(true, (*pin).ValidPin());
    }

    CHECK_EQUAL(true, pins.VerifyBasicTypes(PINTYPE_VI_PIN));
}

#if TEST_WAVEFORM_CPU_TRIGGER
//------------------------------------------------------------------------------
// TEST WaveformCpuTrigger API
//------------------------------------------------------------------------------
TEST(WaveformCpuTrigger)
{
    PrintTestName();

    std::stringstream ss;
    struct WaveformCpuTriggerTestStruct
    {
        const bool   isPortA;
        const VIWaveformTypeS waveformType;
        double forceValue;
        double forceRange;
        double wfStartValue;
        double wfStopOrPeakValue;
        const unsigned wfSamples;
        const VIForceTypeS forceType;
        const double wfSampleRate;
        const unsigned wfLoopCount;
        const uint32_t awgStart;
        const uint32_t awgEnd;
        const uint32_t awgStepSz;
        const uint32_t awgNumPoints;
        const uint16_t awgCsrNumLoopsEn;
        const uint16_t awgCsrType;
        const uint32_t awgNumLoops;
        const uint32_t awgTrgTimer;

        const int gangFactor = GetGangFactor();

        WaveformCpuTriggerTestStruct(bool isPortA, VIWaveformTypeS waveformType, double forceValue, double forceRange, double wfStartValue, double wfStopOrPeakValue, unsigned wfSamples, VIForceTypeS forceType, double wfSampleRate, unsigned wfLoopCount,
                                    uint32_t awgStart, uint32_t awgEnd, uint32_t awgStepSz, uint32_t awgNumPoints, uint16_t awgCsrNumLoopsEn, uint16_t awgCsrType, uint32_t awgNumLoops, uint32_t awgTrgTimer) :
            isPortA(isPortA), waveformType(waveformType), forceValue(forceValue), forceRange(forceRange), wfStartValue(wfStartValue), wfStopOrPeakValue(wfStopOrPeakValue), wfSamples(wfSamples), forceType(forceType), wfSampleRate(wfSampleRate), wfLoopCount(wfLoopCount),
            awgStart(awgStart), awgEnd(awgEnd), awgStepSz(awgStepSz), awgNumPoints(awgNumPoints), awgCsrNumLoopsEn(awgCsrNumLoopsEn), awgCsrType(awgCsrType), awgNumLoops(awgNumLoops), awgTrgTimer(awgTrgTimer)
            {
                if (gangFactor > 1 && VI_FORCE_I == forceType) {
                    this->forceValue *= gangFactor;
                    this->forceRange *= gangFactor;
                    this->wfStartValue *= gangFactor;
                    this->wfStopOrPeakValue *= gangFactor;
                }
            }
    };

    std::vector<WaveformCpuTriggerTestStruct> waveformCpuTriggerTestStruct = {
        //  isPortA,         waveformType, forceVal, forceRng,                        startVal, stop/peakVal, wfSamples,  forceType, wfSampleRate, wfLoopCount,                                                                            awgStart,                                                     awgEnd,                                                                                          awgStepSz,                                             awgNumPoint, awgCsrNumLoopsEn, awgCsrType, awgNumLoops,                         awgTrgTimer
        // RampWaveform
        {      true,     VI_WAVEFORM_RAMP,      2.5,      2.5,                             1.0,         -0.5,         2, VI_FORCE_V,       500000,           0, Waveform::GetNonArbWfAwgStart(                            1.0, VI_FORCE_V,     2.5), Waveform::GetNonArbWfAwgEnd(    -0.5, VI_FORCE_V,     2.5), Waveform::GetRampWfAwgStepSz(                            1.0,    -0.5, VI_FORCE_V,     2.5,     2), Waveform::GetAwgNumPoints(     2,     VI_WAVEFORM_RAMP),                0,        0x0,         0x0, Waveform::GetWfAwgTrgTimer( 500000)},
        {     false,     VI_WAVEFORM_RAMP,      5.0,      5.0,                            -5.0,          5.0,     65536, VI_FORCE_V,         4000,        8191, Waveform::GetNonArbWfAwgStart(                           -5.0, VI_FORCE_V,     5.0), Waveform::GetNonArbWfAwgEnd(     5.0, VI_FORCE_V,     5.0), Waveform::GetRampWfAwgStepSz(                           -5.0,     5.0, VI_FORCE_V,     5.0, 65536), Waveform::GetAwgNumPoints( 65536,     VI_WAVEFORM_RAMP),                1,        0x0,      0x1FFF, Waveform::GetWfAwgTrgTimer(   4000)},
        {      true,     VI_WAVEFORM_RAMP,     10.0,     10.0,                             9.0,          3.0,       100, VI_FORCE_V,       250000,        2000, Waveform::GetNonArbWfAwgStart(                            9.0, VI_FORCE_V,    10.0), Waveform::GetNonArbWfAwgEnd(     3.0, VI_FORCE_V,    10.0), Waveform::GetRampWfAwgStepSz(                            9.0,     3.0, VI_FORCE_V,    10.0,   100), Waveform::GetAwgNumPoints(   100,     VI_WAVEFORM_RAMP),                1,        0x0,      0x07D0, Waveform::GetWfAwgTrgTimer( 250000)},
        {     false,     VI_WAVEFORM_RAMP,     25.0,     25.0,     20+AWG_START_VAL_LSB_arr[3],         20.0,     65536, VI_FORCE_V,       5.9604,        5000, Waveform::GetNonArbWfAwgStart(    20+AWG_START_VAL_LSB_arr[3], VI_FORCE_V,    25.0), Waveform::GetNonArbWfAwgEnd(    20.0, VI_FORCE_V,    25.0), Waveform::GetRampWfAwgStepSz(    20+AWG_START_VAL_LSB_arr[3],    20.0, VI_FORCE_V,    25.0, 65536), Waveform::GetAwgNumPoints( 65536,     VI_WAVEFORM_RAMP),                1,        0x0,      0x1388, Waveform::GetWfAwgTrgTimer( 5.9604)},
        {      true,     VI_WAVEFORM_RAMP,     50.0,     50.0,                            48.0,          2.0,      5000, VI_FORCE_V,        10000,      262144, Waveform::GetNonArbWfAwgStart(                           48.0, VI_FORCE_V,    50.0), Waveform::GetNonArbWfAwgEnd(     2.0, VI_FORCE_V,    50.0), Waveform::GetRampWfAwgStepSz(                           48.0,     2.0, VI_FORCE_V,    50.0,  5000), Waveform::GetAwgNumPoints(  5000,     VI_WAVEFORM_RAMP),                1,        0x0,     0x40000, Waveform::GetWfAwgTrgTimer(  10000)},
        {     false,     VI_WAVEFORM_RAMP,    100.0,    100.0,                            88.0,         -5.0,     10000, VI_FORCE_V,        40000,       13500, Waveform::GetNonArbWfAwgStart(                           88.0, VI_FORCE_V,   100.0), Waveform::GetNonArbWfAwgEnd(    -5.0, VI_FORCE_V,   100.0), Waveform::GetRampWfAwgStepSz(                           88.0,    -5.0, VI_FORCE_V,   100.0, 10000), Waveform::GetAwgNumPoints( 10000,     VI_WAVEFORM_RAMP),                1,        0x0,      0x34BC, Waveform::GetWfAwgTrgTimer(  40000)},
        {      true,     VI_WAVEFORM_RAMP,      0.0,   500e-9,                         -400e-9,        50e-9,         2, VI_FORCE_I,            0,           0, Waveform::GetNonArbWfAwgStart(                        -400e-9, VI_FORCE_I,  500e-9), Waveform::GetNonArbWfAwgEnd(   50e-9, VI_FORCE_I,  500e-9), Waveform::GetRampWfAwgStepSz(                        -400e-9,   50e-9, VI_FORCE_I,  500e-9,     2), Waveform::GetAwgNumPoints(     2,     VI_WAVEFORM_RAMP),                0,        0x0,         0x0, Waveform::GetWfAwgTrgTimer(      0)},
        {     false,     VI_WAVEFORM_RAMP,      0.0,     5e-6,                           -5e-6,         5e-6,     65536, VI_FORCE_I,         4000,        8191, Waveform::GetNonArbWfAwgStart(                          -5e-6, VI_FORCE_I,    5e-6), Waveform::GetNonArbWfAwgEnd(    5e-6, VI_FORCE_I,    5e-6), Waveform::GetRampWfAwgStepSz(                          -5e-6,    5e-6, VI_FORCE_I,    5e-6, 65536), Waveform::GetAwgNumPoints( 65536,     VI_WAVEFORM_RAMP),                1,        0x0,      0x1FFF, Waveform::GetWfAwgTrgTimer(   4000)},
        {      true,     VI_WAVEFORM_RAMP,      0.0,    50e-6,                           40e-6,        10e-6,       100, VI_FORCE_I,       250000,        2000, Waveform::GetNonArbWfAwgStart(                          40e-6, VI_FORCE_I,   50e-6), Waveform::GetNonArbWfAwgEnd(   10e-6, VI_FORCE_I,   50e-6), Waveform::GetRampWfAwgStepSz(                          40e-6,   10e-6, VI_FORCE_I,   50e-6,   100), Waveform::GetAwgNumPoints(   100,     VI_WAVEFORM_RAMP),                1,        0x0,      0x07D0, Waveform::GetWfAwgTrgTimer( 250000)},
        {     false,     VI_WAVEFORM_RAMP,      0.0,   500e-6,                          450e-6,      -100e-6,      2500, VI_FORCE_I,       5.9604,        5000, Waveform::GetNonArbWfAwgStart(                         450e-6, VI_FORCE_I,  500e-6), Waveform::GetNonArbWfAwgEnd( -100e-6, VI_FORCE_I,  500e-6), Waveform::GetRampWfAwgStepSz(                         450e-6, -100e-6, VI_FORCE_I,  500e-6,  2500), Waveform::GetAwgNumPoints(  2500,     VI_WAVEFORM_RAMP),                1,        0x0,      0x1388, Waveform::GetWfAwgTrgTimer( 5.9604)},
        {      true,     VI_WAVEFORM_RAMP,      0.0,     5e-3, -1e-3+AWG_START_VAL_LSB_arr[10],        -1e-3,     65536, VI_FORCE_I,        10000,      262144, Waveform::GetNonArbWfAwgStart(-1e-3+AWG_START_VAL_LSB_arr[10], VI_FORCE_I,    5e-3), Waveform::GetNonArbWfAwgEnd(   -1e-3, VI_FORCE_I,    5e-3), Waveform::GetRampWfAwgStepSz(-1e-3+AWG_START_VAL_LSB_arr[10],   -1e-3, VI_FORCE_I,    5e-3, 65536), Waveform::GetAwgNumPoints( 65536,     VI_WAVEFORM_RAMP),                1,        0x0,     0x40000, Waveform::GetWfAwgTrgTimer(  10000)},
        {     false,     VI_WAVEFORM_RAMP,      0.0,    50e-3,                           20e-3,        40e-3,     10000, VI_FORCE_I,        40000,       13500, Waveform::GetNonArbWfAwgStart(                          20e-3, VI_FORCE_I,   50e-3), Waveform::GetNonArbWfAwgEnd(   40e-3, VI_FORCE_I,   50e-3), Waveform::GetRampWfAwgStepSz(                          20e-3,   40e-3, VI_FORCE_I,   50e-3, 10000), Waveform::GetAwgNumPoints( 10000,     VI_WAVEFORM_RAMP),                1,        0x0,      0x34BC, Waveform::GetWfAwgTrgTimer(  40000)},
        {      true,     VI_WAVEFORM_RAMP,      0.0,   500e-3,                          450e-3,      -250e-3,      1000, VI_FORCE_I,         2500,           0, Waveform::GetNonArbWfAwgStart(                         450e-3, VI_FORCE_I,  500e-3), Waveform::GetNonArbWfAwgEnd( -250e-3, VI_FORCE_I,  500e-3), Waveform::GetRampWfAwgStepSz(                         450e-3, -250e-3, VI_FORCE_I,  500e-3,  1000), Waveform::GetAwgNumPoints(  1000,     VI_WAVEFORM_RAMP),                0,        0x0,         0x0, Waveform::GetWfAwgTrgTimer(   2500)},
        // TriangleWaveform
        {      true, VI_WAVEFORM_TRIANGLE,      2.5,      2.5,                             1.0,         -0.5,         2, VI_FORCE_V,       500000,           0, Waveform::GetNonArbWfAwgStart(                            1.0, VI_FORCE_V,     2.5), Waveform::GetNonArbWfAwgEnd(    -0.5, VI_FORCE_V,     2.5), Waveform::GetTriWfAwgStepSz(                             1.0,    -0.5, VI_FORCE_V,     2.5,     2), Waveform::GetAwgNumPoints(     2, VI_WAVEFORM_TRIANGLE),                0,        0x3,         0x0, Waveform::GetWfAwgTrgTimer( 500000)},
        {     false, VI_WAVEFORM_TRIANGLE,      5.0,      5.0,                            -5.0,          5.0,     65536, VI_FORCE_V,         4000,        8191, Waveform::GetNonArbWfAwgStart(                           -5.0, VI_FORCE_V,     5.0), Waveform::GetNonArbWfAwgEnd(     5.0, VI_FORCE_V,     5.0), Waveform::GetTriWfAwgStepSz(                            -5.0,     5.0, VI_FORCE_V,     5.0, 65536), Waveform::GetAwgNumPoints( 65536, VI_WAVEFORM_TRIANGLE),                1,        0x3,      0x1FFF, Waveform::GetWfAwgTrgTimer(   4000)},
        {      true, VI_WAVEFORM_TRIANGLE,     10.0,     10.0,                             9.0,          3.0,       100, VI_FORCE_V,       250000,        2000, Waveform::GetNonArbWfAwgStart(                            9.0, VI_FORCE_V,    10.0), Waveform::GetNonArbWfAwgEnd(     3.0, VI_FORCE_V,    10.0), Waveform::GetTriWfAwgStepSz(                             9.0,     3.0, VI_FORCE_V,    10.0,   100), Waveform::GetAwgNumPoints(   100, VI_WAVEFORM_TRIANGLE),                1,        0x3,      0x07D0, Waveform::GetWfAwgTrgTimer( 250000)},
        {     false, VI_WAVEFORM_TRIANGLE,     25.0,     25.0,     20+AWG_START_VAL_LSB_arr[3],         20.0,     65536, VI_FORCE_V,       5.9604,        5000, Waveform::GetNonArbWfAwgStart(    20+AWG_START_VAL_LSB_arr[3], VI_FORCE_V,    25.0), Waveform::GetNonArbWfAwgEnd(    20.0, VI_FORCE_V,    25.0), Waveform::GetTriWfAwgStepSz(     20+AWG_START_VAL_LSB_arr[3],    20.0, VI_FORCE_V,    25.0, 65536), Waveform::GetAwgNumPoints( 65536, VI_WAVEFORM_TRIANGLE),                1,        0x3,      0x1388, Waveform::GetWfAwgTrgTimer( 5.9604)},
        {      true, VI_WAVEFORM_TRIANGLE,     50.0,     50.0,                            48.0,          2.0,      5000, VI_FORCE_V,        10000,      262144, Waveform::GetNonArbWfAwgStart(                           48.0, VI_FORCE_V,    50.0), Waveform::GetNonArbWfAwgEnd(     2.0, VI_FORCE_V,    50.0), Waveform::GetTriWfAwgStepSz(                            48.0,     2.0, VI_FORCE_V,    50.0,  5000), Waveform::GetAwgNumPoints(  5000, VI_WAVEFORM_TRIANGLE),                1,        0x3,     0x40000, Waveform::GetWfAwgTrgTimer(  10000)},
        {     false, VI_WAVEFORM_TRIANGLE,    100.0,    100.0,                            88.0,         -5.0,     10000, VI_FORCE_V,        40000,       13500, Waveform::GetNonArbWfAwgStart(                           88.0, VI_FORCE_V,   100.0), Waveform::GetNonArbWfAwgEnd(    -5.0, VI_FORCE_V,   100.0), Waveform::GetTriWfAwgStepSz(                            88.0,    -5.0, VI_FORCE_V,   100.0, 10000), Waveform::GetAwgNumPoints( 10000, VI_WAVEFORM_TRIANGLE),                1,        0x3,      0x34BC, Waveform::GetWfAwgTrgTimer(  40000)},
        {      true, VI_WAVEFORM_TRIANGLE,      0.0,   500e-9,                         -400e-9,        50e-9,         2, VI_FORCE_I,            0,           0, Waveform::GetNonArbWfAwgStart(                        -400e-9, VI_FORCE_I,  500e-9), Waveform::GetNonArbWfAwgEnd(   50e-9, VI_FORCE_I,  500e-9), Waveform::GetTriWfAwgStepSz(                         -400e-9,   50e-9, VI_FORCE_I,  500e-9,     2), Waveform::GetAwgNumPoints(     2, VI_WAVEFORM_TRIANGLE),                0,        0x3,         0x0, Waveform::GetWfAwgTrgTimer(      0)},
        {     false, VI_WAVEFORM_TRIANGLE,      0.0,     5e-6,                           -5e-6,         5e-6,     65536, VI_FORCE_I,         4000,        8191, Waveform::GetNonArbWfAwgStart(                          -5e-6, VI_FORCE_I,    5e-6), Waveform::GetNonArbWfAwgEnd(    5e-6, VI_FORCE_I,    5e-6), Waveform::GetTriWfAwgStepSz(                           -5e-6,    5e-6, VI_FORCE_I,    5e-6, 65536), Waveform::GetAwgNumPoints( 65536, VI_WAVEFORM_TRIANGLE),                1,        0x3,      0x1FFF, Waveform::GetWfAwgTrgTimer(   4000)},
        {      true, VI_WAVEFORM_TRIANGLE,      0.0,    50e-6,                           40e-6,        10e-6,       100, VI_FORCE_I,       250000,        2000, Waveform::GetNonArbWfAwgStart(                          40e-6, VI_FORCE_I,   50e-6), Waveform::GetNonArbWfAwgEnd(   10e-6, VI_FORCE_I,   50e-6), Waveform::GetTriWfAwgStepSz(                           40e-6,   10e-6, VI_FORCE_I,   50e-6,   100), Waveform::GetAwgNumPoints(   100, VI_WAVEFORM_TRIANGLE),                1,        0x3,      0x07D0, Waveform::GetWfAwgTrgTimer( 250000)},
        {     false, VI_WAVEFORM_TRIANGLE,      0.0,   500e-6,                          450e-6,      -100e-6,      2500, VI_FORCE_I,       5.9604,        5000, Waveform::GetNonArbWfAwgStart(                         450e-6, VI_FORCE_I,  500e-6), Waveform::GetNonArbWfAwgEnd( -100e-6, VI_FORCE_I,  500e-6), Waveform::GetTriWfAwgStepSz(                          450e-6, -100e-6, VI_FORCE_I,  500e-6,  2500), Waveform::GetAwgNumPoints(  2500, VI_WAVEFORM_TRIANGLE),                1,        0x3,      0x1388, Waveform::GetWfAwgTrgTimer( 5.9604)},
        {      true, VI_WAVEFORM_TRIANGLE,      0.0,     5e-3, -1e-3+AWG_START_VAL_LSB_arr[10],        -1e-3,     65536, VI_FORCE_I,        10000,      262144, Waveform::GetNonArbWfAwgStart(-1e-3+AWG_START_VAL_LSB_arr[10], VI_FORCE_I,    5e-3), Waveform::GetNonArbWfAwgEnd(   -1e-3, VI_FORCE_I,    5e-3), Waveform::GetTriWfAwgStepSz( -1e-3+AWG_START_VAL_LSB_arr[10],   -1e-3, VI_FORCE_I,    5e-3, 65536), Waveform::GetAwgNumPoints( 65536, VI_WAVEFORM_TRIANGLE),                1,        0x3,     0x40000, Waveform::GetWfAwgTrgTimer(  10000)},
        {     false, VI_WAVEFORM_TRIANGLE,      0.0,    50e-3,                           20e-3,        40e-3,     10000, VI_FORCE_I,        40000,       13500, Waveform::GetNonArbWfAwgStart(                          20e-3, VI_FORCE_I,   50e-3), Waveform::GetNonArbWfAwgEnd(   40e-3, VI_FORCE_I,   50e-3), Waveform::GetTriWfAwgStepSz(                           20e-3,   40e-3, VI_FORCE_I,   50e-3, 10000), Waveform::GetAwgNumPoints( 10000, VI_WAVEFORM_TRIANGLE),                1,        0x3,      0x34BC, Waveform::GetWfAwgTrgTimer(  40000)},
        {      true, VI_WAVEFORM_TRIANGLE,      0.0,   500e-3,                          450e-3,      -250e-3,      1000, VI_FORCE_I,         2500,           0, Waveform::GetNonArbWfAwgStart(                         450e-3, VI_FORCE_I,  500e-3), Waveform::GetNonArbWfAwgEnd( -250e-3, VI_FORCE_I,  500e-3), Waveform::GetTriWfAwgStepSz(                          450e-3, -250e-3, VI_FORCE_I,  500e-3,  1000), Waveform::GetAwgNumPoints(  1000, VI_WAVEFORM_TRIANGLE),                0,        0x3,         0x0, Waveform::GetWfAwgTrgTimer(   2500)},
    };

    std::vector<WaveformCpuTriggerTestStruct> multiWaveformTestStruct = {
        //  isPortA,         waveformType, forceVal, forceRng,                        startVal, stop/peakVal, wfSamples,  forceType, wfSampleRate, wfLoopCount,                                                                            awgStart,                                                     awgEnd,                                                                                          awgStepSz,                                             awgNumPoint, awgCsrNumLoopsEn, awgCsrType, awgNumLoops,                         awgTrgTimer
        {      true,     VI_WAVEFORM_RAMP,        0,      2.5,                             1.0,         -0.5,        10, VI_FORCE_V,       500000,           0,                        Waveform::GetNonArbWfAwgStart(     1.0, VI_FORCE_V,     2.5), Waveform::GetNonArbWfAwgEnd(    -0.5, VI_FORCE_V,     2.5),                       Waveform::GetRampWfAwgStepSz(     1.0,    -0.5, VI_FORCE_V,     2.5,     10), Waveform::GetAwgNumPoints(    10,     VI_WAVEFORM_RAMP),                0,        0x0,         0x0, Waveform::GetWfAwgTrgTimer( 500000)},
        {      true,     VI_WAVEFORM_RAMP,        0,   500e-9,                         -400e-9,        50e-9,      3000, VI_FORCE_I,         4000,        8191,                        Waveform::GetNonArbWfAwgStart( -400e-9, VI_FORCE_I,  500e-9), Waveform::GetNonArbWfAwgEnd(   50e-9, VI_FORCE_I,  500e-9),                       Waveform::GetRampWfAwgStepSz( -400e-9,   50e-9, VI_FORCE_I,  500e-9,   3000), Waveform::GetAwgNumPoints(  3000,     VI_WAVEFORM_RAMP),                1,        0x0,      0x1FFF, Waveform::GetWfAwgTrgTimer(   4000)},
        {      true, VI_WAVEFORM_TRIANGLE,        0,      2.5,                            -0.5,          1.0,       500, VI_FORCE_V,       250000,        2000,                        Waveform::GetNonArbWfAwgStart(    -0.5, VI_FORCE_V,     2.5), Waveform::GetNonArbWfAwgEnd(     1.0, VI_FORCE_V,     2.5),                       Waveform::GetTriWfAwgStepSz(     -0.5,     1.0, VI_FORCE_V,     2.5,    500), Waveform::GetAwgNumPoints(   500, VI_WAVEFORM_TRIANGLE),                1,        0x3,      0x07D0, Waveform::GetWfAwgTrgTimer( 250000)},
        {      true, VI_WAVEFORM_TRIANGLE,        0,   500e-9,                           50e-9,      -400e-9,     60000, VI_FORCE_I,       5.9604,        5000,                        Waveform::GetNonArbWfAwgStart(   50e-9, VI_FORCE_I,  500e-9), Waveform::GetNonArbWfAwgEnd( -400e-9, VI_FORCE_I,  500e-9),                       Waveform::GetTriWfAwgStepSz(    50e-9, -400e-9, VI_FORCE_I,  500e-9,  60000), Waveform::GetAwgNumPoints( 60000, VI_WAVEFORM_TRIANGLE),                1,        0x3,      0x1388, Waveform::GetWfAwgTrgTimer( 5.9604)},
    };

    const double maxV(GetGeneralDynamicGangingMaxV());
    const double maxI(GetGeneralDynamicGangingMaxI());

    const int    GANG_FACTOR(GetGangFactor());

    subTestHeader("Tests run on all pin groups");
    {
        const PinML&  pins        (pinMainAB                        );
        const PinML   pinsA       (pinMainA                         );
        const PinML   pinsB       (pinMainB                         );
        const PinML   pinsAB      (pinsA+pinsB                      );
        const int     numPins     (pins.GetNumPins()                );
        const int     numPinsA    (pinsA.GetNumPins()               );
        const int     numPinsB    (pinsB.GetNumPins()               );
        const double& forceVMax   (VI100_MAX_FORCEV                 );
        const double& forceVMin   (VI100_MIN_FORCEV                 );
        const double  forceIMax   (VI100_MAX_FORCEI * gangFactor    );
        const double  forceIMin   (VI100_MIN_FORCEI * gangFactor    );
        const double& defClampVmax(VI100_DEF_CLAMPV_MAX             );
        const double& defClampVmin(VI100_DEF_CLAMPV_MIN             );
        const double  defClampImax(VI100_DEF_CLAMPI_MAX * gangFactor);
        const double  defClampImin(VI100_DEF_CLAMPI_MIN * gangFactor);
        const RailsPower defaultRailsPower(0.0, 0.0);
        HybridAutoRailsPower previousRailsPower = defaultRailsPower;
        HybridAutoRailsPower currentRailsPower = defaultRailsPower;
        const GangedSlaveResource rsrcSlave(pins, GANG_FACTOR);

        subTestHeader("Ramp/Triangle Waveform in Automatic Rails Mode");
        {
            for (WaveformCpuTriggerTestStruct test : waveformCpuTriggerTestStruct){
                const PinML& testPins   (test.isPortA ? pinsA : pinsB);

                ss.str(""); ss.clear();
                ss << "Pins " << testPins <<
                    " WfType " << test.waveformType <<
                    " ForceType " << test.forceType <<
                    " ForceValue " << test.forceValue <<
                    " ForceRange " << test.forceRange <<
                    " WfStartValue " << test.wfStartValue <<
                    " WfStop/PeakValue " << test.wfStopOrPeakValue <<
                    " WfSamples " << test.wfSamples <<
                    " WfSampleRate " << test.wfSampleRate <<
                    " WfLoopCount " << test.wfLoopCount;
                subTestHeader(ss.str());

                if(test.forceType == VI_FORCE_V && forceVMax>test.forceRange && forceVMax>std::max(test.wfStartValue, test.wfStopOrPeakValue) && forceVMin<std::min(test.wfStartValue, test.wfStopOrPeakValue) ) {
                    VERBOSE(VI.ForceV(testPins, test.forceValue, test.forceRange));
                }
                else if(test.forceType == VI_FORCE_I && forceIMax>test.forceRange && forceIMax>std::max(test.wfStartValue, test.wfStopOrPeakValue) && forceIMin<std::min(test.wfStartValue, test.wfStopOrPeakValue) ) {
                    VERBOSE(VI.ForceI(testPins, test.forceValue, test.forceRange));
                }
                else {
                    VERBOSE_TEXT(std::cout << "Skipped because of the pintype constraint violations." << std::endl);
                    continue;
                }

                if (test.waveformType == VI_WAVEFORM_RAMP){
                    VERBOSE(VI.DefineRampWaveform ("TestWaveform", testPins, test.wfStartValue, test.wfStopOrPeakValue, test.wfSamples, test.forceType));
                } else{
                    VERBOSE(VI.DefineTriangleWaveform ("TestWaveform", testPins, test.wfStartValue, test.wfStopOrPeakValue, test.wfSamples, test.forceType));
                }
                VERBOSE(VI.SetWaveformRange("TestWaveform", test.forceRange));
                VERBOSE(VI.SetWaveformSampleRate("TestWaveform", test.wfSampleRate));
                VERBOSE(VI.SetWaveformLoopCount("TestWaveform", test.wfLoopCount));
                VERBOSE(VI.LoadWaveform("TestWaveform"));
                VERBOSE_CHECK(checkEqual(testPins, test.wfSamples,    VI.GetWaveformSamples("TestWaveform")));
                VERBOSE(CHECK_EQUAL(test.waveformType, VI.GetWaveformType("TestWaveform")));
                VERBOSE(CHECK_EQUAL(test.forceType,    VI.GetWaveformForceType("TestWaveform")));
                VERBOSE_CHECK(checkClose(testPins, test.forceRange,   VI.GetWaveformRange("TestWaveform", testPins),      PRECISION));
                VERBOSE_CHECK(checkEqual(testPins, test.wfLoopCount,  VI.GetWaveformLoopCount("TestWaveform")));
                VERBOSE_CHECK(checkClose(testPins, test.wfSampleRate==0?500000:test.wfSampleRate, VI.GetWaveformSampleRate("TestWaveform", testPins), PRECISION));
                if (test.waveformType == VI_WAVEFORM_RAMP){
                    VERBOSE_CHECK(checkClose(testPins, test.wfStartValue,      VI.GetRampWaveformStartLevel("TestWaveform"),     PRECISION));
                    VERBOSE_CHECK(checkClose(testPins, test.wfStopOrPeakValue, VI.GetRampWaveformStopLevel("TestWaveform"),      PRECISION));
                } else{
                    VERBOSE_CHECK(checkClose(testPins, test.wfStartValue,      VI.GetTriangleWaveformStartLevel("TestWaveform"), PRECISION));
                    VERBOSE_CHECK(checkClose(testPins, test.wfStopOrPeakValue, VI.GetTriangleWaveformPeakLevel("TestWaveform"),  PRECISION));
                }

                VERBOSE(VI.SelectWaveform("TestWaveform", testPins));
                VERBOSE(VI.PrepareWaveform());

                // Rails Check
                if(test.forceType == VI_FORCE_V) {
                    currentRailsPower = HybridAutoRailsPower(HybridAutoRailsPower(HybridAutoRailsPower(previousRailsPower, test.wfStartValue), test.wfStopOrPeakValue), test.forceValue);
                }
                else if(test.forceType == VI_FORCE_I) {
                    currentRailsPower = HybridAutoRailsPower(previousRailsPower, defClampVmax, defClampVmin);
                    if (test.wfStartValue>0 || test.wfStopOrPeakValue>0) currentRailsPower.TryToGetHigherPosCurrent(test.forceRange, defClampVmax, defClampVmin, GANG_FACTOR);
                    if (test.wfStartValue<0 || test.wfStopOrPeakValue<0) currentRailsPower.TryToGetLowerNegCurrent (test.forceRange, defClampVmax, defClampVmin, GANG_FACTOR);
                }
                previousRailsPower = currentRailsPower;
                const uint16_t railRefEn100(currentRailsPower.railVMax>45 ? 1 : 0);
                VERBOSE_CHECK(checkClose(testPins, currentRailsPower.railVMax,           VI.GetRailVmax(testPins), PRECISION));
                VERBOSE_CHECK(checkClose(testPins, currentRailsPower.railVMin,           VI.GetRailVmin(testPins), PRECISION));
                VERBOSE_CHECK(checkEqual(testPins, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testPins)));
                VERBOSE_CHECK(checkRegister(testPins, RAIL_REF_REG_NAME, RAIL_REF,{
                    {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac(currentRailsPower.railVMax)},
                    {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(currentRailsPower.railVMin)},
                    {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, railRefEn100},
                }));

                // AWG Register check
                VERBOSE_CHECK(checkRegister(testPins, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         test.awgStart));
                VERBOSE_CHECK(checkRegister(testPins, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           test.awgEnd));
                VERBOSE_CHECK(checkRegister(testPins, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       test.awgStepSz));
                VERBOSE_CHECK(checkRegister(testPins, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, test.awgNumPoints));
                if (GANG_FACTOR > 1 && test.forceType == VI_FORCE_I) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         test.awgStart));
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           test.awgEnd));
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       test.awgStepSz));
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, test.awgNumPoints));
                    });
                }
                if(test.wfLoopCount!=0) {
                    VERBOSE_CHECK(checkRegister(testPins, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   test.awgNumLoops));
                    if(GANG_FACTOR > 1 && test.forceType == VI_FORCE_I) {
                        rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                            VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   test.awgNumLoops));
                        });
                    }
                }
                VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  test.awgCsrNumLoopsEn},
                                                                                                {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                                {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          test.awgCsrType}}));
                VERBOSE_CHECK(checkRegister(testPins, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     test.awgTrgTimer));
                if (GANG_FACTOR > 1 && test.forceType == VI_FORCE_I) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  test.awgCsrNumLoopsEn},
                                                                                                        {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                                        {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          test.awgCsrType}}));
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     test.awgTrgTimer));
                    });
                }
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                VERBOSE(VI.StartWaveform(testPins));
                VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_ARM,          AWG_CSR_ARM_OFFSET,           1},
                                                                                                {AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           1}}));
                if(GANG_FACTOR > 1 && test.forceType == VI_FORCE_I) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_ARM,          AWG_CSR_ARM_OFFSET,           1},
                                                                                                        {AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           1}}));
                    });
                }
                VERBOSE(VI.StopWaveform(testPins));
                VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME,        AWG_CSR,         AWG_CSR_RUN,           AWG_CSR_RUN_OFFSET,           0));
                if (GANG_FACTOR > 1 && test.forceType == VI_FORCE_I) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_CSR_REG_NAME,        AWG_CSR,         AWG_CSR_RUN,           AWG_CSR_RUN_OFFSET,           0));
                    });
                }
                VERBOSE(VI.DeleteWaveform("TestWaveform"));

                if(test.forceType == VI_FORCE_V) {
                    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
                }
                else if(test.forceType == VI_FORCE_I) {
                    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
                }
            }
        }

        subTestHeader("Ramp/Triangle Waveform in Expert Rails Mode");
        {
            const PinML& testPins(pinsA);
            VIWaveformTypeS wfType(VI_WAVEFORM_RAMP);
            VIForceTypeS forceType(VI_FORCE_V);
            double forceValue(2.0);
            double forceRange(10.0);
            double railsVmax(3.0);
            double railsVmin(-3.0);
            double startValue(2.0);
            double stopOrPeakValue(-2.0);
            constexpr double wfSampleRate(500000);
            constexpr unsigned samples(2);
            uint16_t railRefEn100(railsVmax>45 ? 1 : 0);

            ss.str(""); ss.clear();
            ss << "Pins " << testPins <<
                " WfType " << wfType <<
                " ForceType " << forceType <<
                " ForceValue " << forceRange <<
                " RailsVmax " << railsVmax <<
                " RailsVmin " << railsVmin <<
                " WfStartValue " << startValue <<
                " WfStopOrPeakValue " << stopOrPeakValue;
            subTestHeader(ss.str());

            if (forceVMax>forceRange && forceVMax>std::max(startValue, stopOrPeakValue) && forceVMin<std::min(startValue, stopOrPeakValue)) {
                VERBOSE(VI.ForceV(testPins, forceValue, forceRange));
                VERBOSE(VI.SetRailsV(testPins, railsVmax, railsVmin));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, startValue, stopOrPeakValue, samples, forceType));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.PrepareWaveform());
                VERBOSE_CHECK(checkClose(testPins, railsVmax,                            VI.GetRailVmax(testPins), PRECISION));
                VERBOSE_CHECK(checkClose(testPins, railsVmin,                            VI.GetRailVmin(testPins), PRECISION));
                VERBOSE_CHECK(checkEqual(testPins, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testPins)));
                VERBOSE_CHECK(checkRegister(testPins, RAIL_REF_REG_NAME, RAIL_REF,{
                    {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac(railsVmax)},
                    {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(railsVmin)},
                    {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, railRefEn100},
                }));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
                VI.Initialize(testPins);
            } else {
                VERBOSE_TEXT(std::cout << "Skipped because of the pintype constraint violations." << std::endl);
            }

            wfType = VI_WAVEFORM_TRIANGLE;
            forceType = VI_FORCE_I;
            forceValue = 0;
            forceRange = 500.0e-9;
            railsVmax = std::min(defClampVmax, 100.0);
            railsVmin = std::max(defClampVmin, -1.0);
            startValue = 200e-9;
            stopOrPeakValue = -200e-9;
            railRefEn100 = (railsVmax>45 ? 1 : 0);

            ss.str(""); ss.clear();
            ss << "Pins " << testPins <<
                " WfType " << wfType <<
                " ForceType " << forceType <<
                " ForceValue " << forceRange <<
                " RailsVmax " << railsVmax <<
                " RailsVmin " << railsVmin <<
                " WfStartValue " << startValue <<
                " WfStopOrPeakValue " << stopOrPeakValue;
            subTestHeader(ss.str());

            if (forceIMax>forceRange && forceIMax>std::max(startValue, stopOrPeakValue) && forceIMin<std::min(startValue, stopOrPeakValue)) {
                VERBOSE(VI.ForceI(testPins, forceValue, forceRange));
                VERBOSE(VI.SetClampsV(testPins, railsVmax, railsVmin));
                VERBOSE(VI.SetRailsV(testPins, railsVmax, railsVmin));
                VERBOSE(VI.DefineTriangleWaveform ("TriWaveform", testPins, startValue, stopOrPeakValue, samples, forceType));
                VERBOSE(VI.LoadWaveform("TriWaveform"));
                VERBOSE(VI.SelectWaveform("TriWaveform", testPins));
                VERBOSE(VI.PrepareWaveform());
                VERBOSE_CHECK(checkClose(testPins, railsVmax,                            VI.GetRailVmax(testPins), PRECISION));
                VERBOSE_CHECK(checkClose(testPins, railsVmin,                            VI.GetRailVmin(testPins), PRECISION));
                VERBOSE_CHECK(checkEqual(testPins, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testPins)));
                VERBOSE_CHECK(checkRegister(testPins, RAIL_REF_REG_NAME, RAIL_REF,{
                    {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac(railsVmax)},
                    {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(railsVmin)},
                    {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, railRefEn100},
                }));
                VERBOSE(VI.DeleteWaveform("TriWaveform"));
                VI.Initialize(testPins);
            } else {
                VERBOSE_TEXT(std::cout << "Skipped because of the pintype constraint violations." << std::endl);
            }
        }

        subTestHeader("Multi-waveforms");
        {
            const int numCases(multiWaveformTestStruct.size());
            const PinML& testPins(pinsB);
            constexpr int numAllWaveform(200);
            for (int numWaveform(0); numWaveform<numAllWaveform; numWaveform++){
                StringS waveformName("Waveform");
                waveformName.Insert(8, CONV.IntToString(numWaveform));
                WaveformCpuTriggerTestStruct& test(multiWaveformTestStruct[numWaveform%numCases]);

                if (test.waveformType == VI_WAVEFORM_RAMP){
                    VERBOSE(VI.DefineRampWaveform (waveformName, testPins, test.wfStartValue, test.wfStopOrPeakValue, test.wfSamples, test.forceType));
                } else{
                    VERBOSE(VI.DefineTriangleWaveform (waveformName, testPins, test.wfStartValue, test.wfStopOrPeakValue, test.wfSamples, test.forceType));
                }
                VERBOSE(VI.SetWaveformRange(waveformName, test.forceRange));
                VERBOSE(VI.SetWaveformSampleRate(waveformName, test.wfSampleRate));
                VERBOSE(VI.SetWaveformLoopCount(waveformName, test.wfLoopCount));
                VERBOSE(VI.LoadWaveform(waveformName));
            }

            subTestHeader("Multi-waveforms: Select one waveform");
            int selectCaseNo(115);
            WaveformCpuTriggerTestStruct& selectTest(multiWaveformTestStruct[selectCaseNo%numCases]);
            if(selectTest.forceType == VI_FORCE_V) VERBOSE(VI.ForceV(testPins, selectTest.forceValue, selectTest.forceRange));
            else VERBOSE(VI.ForceI(testPins, selectTest.forceValue, selectTest.forceRange));
            VERBOSE(VI.SelectWaveform("Waveform115", testPins));
            VERBOSE(VI.PrepareWaveform());
            VERBOSE_CHECK(checkRegister(testPins, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         selectTest.awgStart));
            VERBOSE_CHECK(checkRegister(testPins, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           selectTest.awgEnd));
            VERBOSE_CHECK(checkRegister(testPins, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       selectTest.awgStepSz));
            VERBOSE_CHECK(checkRegister(testPins, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, selectTest.awgNumPoints));
            if (GANG_FACTOR > 1 && selectTest.forceType == VI_FORCE_I) {
                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         selectTest.awgStart));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           selectTest.awgEnd));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       selectTest.awgStepSz));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, selectTest.awgNumPoints));
                });
            }
            if(selectTest.wfLoopCount!=0) {
                VERBOSE_CHECK(checkRegister(testPins, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   selectTest.awgNumLoops));
                if(GANG_FACTOR > 1 && selectTest.forceType == VI_FORCE_I) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   selectTest.awgNumLoops));
                    });
                }
            }
            VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  selectTest.awgCsrNumLoopsEn},
                                                                                            {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                            {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          selectTest.awgCsrType}}));
            VERBOSE_CHECK(checkRegister(testPins, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     selectTest.awgTrgTimer));
            if (GANG_FACTOR > 1 && selectTest.forceType == VI_FORCE_I) {
                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  selectTest.awgCsrNumLoopsEn},
                                                                                                    {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                                    {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          selectTest.awgCsrType}}));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     selectTest.awgTrgTimer));
                });
            }

            //FIXME: SelectWaveform() using last win style would be implemented on TTR.
            /*
            subTestHeader("Multi-waveforms: Select multi-waveform (last one win style)");
            VERBOSE(VI.SelectWaveform("Waveform116", testPins));
            VERBOSE(VI.SelectWaveform("Waveform130", testPins));
            VERBOSE(VI.SelectWaveform("Waveform121", testPins));
            selectCaseNo = 121;
            WaveformCpuTriggerTestStruct& lastSelectTest(multiWaveformTestStruct[selectCaseNo/numCases]);
            if(lastSelectTest.forceType == VI_FORCE_V) VERBOSE(VI.ForceV(testPins, lastSelectTest.forceValue, lastSelectTest.forceRange));
            else VERBOSE(VI.ForceI(testPins, lastSelectTest.forceValue, lastSelectTest.forceRange));
            VERBOSE(VI.PrepareWaveform());
            VERBOSE_CHECK(checkRegister(testPins, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         lastSelectTest.awgStart));
            VERBOSE_CHECK(checkRegister(testPins, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           lastSelectTest.awgEnd));
            VERBOSE_CHECK(checkRegister(testPins, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       lastSelectTest.awgStepSz));
            VERBOSE_CHECK(checkRegister(testPins, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, lastSelectTest.awgNumPoints));
            if(lastSelectTest.wfLoopCount!=0) VERBOSE_CHECK(checkRegister(testPins, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   lastSelectTest.awgNumLoops));
            VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  lastSelectTest.awgCsrNumLoopsEn},
                                                                                            {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                            {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          lastSelectTest.awgCsrType}}));
            VERBOSE_CHECK(checkRegister(testPins, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     lastSelectTest.awgTrgTimer));
            */
            //FIXME: The behavior is not decided yet.
            // subTestHeader("Select waveforms on different ports of the same pins.");

            VERBOSE(VI.DeleteAllWaveforms());
        }

        subTestHeader("Waveforms with the same name and same pins");
        {
            const PinML& testPins(pinsA);
            VIWaveformTypeS wfType(VI_WAVEFORM_RAMP);
            VIForceTypeS forceType(VI_FORCE_V);
            double forceValue(2.0);
            double forceRange(2.5);
            double startValue(1.0);
            double stopOrPeakValue(-1.0);
            unsigned wfSamples(2);
            double wfSampleRate(500000);
            unsigned wfLoopCount(0);
            VERBOSE(VI.ForceV(testPins, forceValue, forceRange));
            VERBOSE(VI.DefineRampWaveform ("Waveform", testPins, startValue, stopOrPeakValue, wfSamples, forceType));
            VERBOSE(VI.SetWaveformRange("Waveform", forceRange));
            VERBOSE(VI.SetWaveformSampleRate("Waveform", wfSampleRate));
            VERBOSE(VI.SetWaveformLoopCount("Waveform", wfLoopCount));
            VERBOSE(VI.LoadWaveform("Waveform"));

            wfType = VI_WAVEFORM_TRIANGLE;
            forceType = VI_FORCE_I;
            forceValue = 0.0;
            forceRange = 500e-9 * GANG_FACTOR;
            startValue = -400e-9 * GANG_FACTOR;
            stopOrPeakValue = 50e-9 * GANG_FACTOR;
            wfSamples = 65536;
            wfSampleRate = 4000;
            wfLoopCount = 8191;
            VERBOSE(VI.ForceI(testPins, forceValue, forceRange));
            VERBOSE(VI.DefineTriangleWaveform ("Waveform", testPins, startValue, stopOrPeakValue, wfSamples, forceType));
            VERBOSE(VI.SetWaveformRange("Waveform", forceRange));
            VERBOSE(VI.SetWaveformSampleRate("Waveform", wfSampleRate));
            VERBOSE(VI.SetWaveformLoopCount("Waveform", wfLoopCount));
            VERBOSE(VI.LoadWaveform("Waveform"));
            VERBOSE_CHECK(checkEqual(testPins, wfSamples,         VI.GetWaveformSamples("Waveform")));
            VERBOSE(CHECK_EQUAL(wfType,    VI.GetWaveformType("Waveform")));
            VERBOSE(CHECK_EQUAL(forceType, VI.GetWaveformForceType("Waveform")));
            VERBOSE_CHECK(checkClose(testPins, forceRange,        VI.GetWaveformRange("Waveform", testPins),      PRECISION));
            VERBOSE_CHECK(checkEqual(testPins, wfLoopCount,       VI.GetWaveformLoopCount("Waveform")));
            VERBOSE_CHECK(checkClose(testPins, wfSampleRate,      VI.GetWaveformSampleRate("Waveform", testPins), PRECISION));
            VERBOSE_CHECK(checkClose(testPins, startValue,        VI.GetTriangleWaveformStartLevel("Waveform"),   PRECISION));
            VERBOSE_CHECK(checkClose(testPins, stopOrPeakValue,   VI.GetTriangleWaveformPeakLevel("Waveform"),    PRECISION));

            VERBOSE(VI.SelectWaveform("Waveform", testPins));
            VERBOSE(VI.PrepareWaveform()); // the second waveform named "Waveform" would be prepared.
            const uint32_t awgStart(Waveform::GetNonArbWfAwgStart(startValue/GANG_FACTOR, forceType, forceRange/GANG_FACTOR));      //startValue
            const uint32_t awgEnd(Waveform::GetNonArbWfAwgEnd(stopOrPeakValue/GANG_FACTOR, forceType, forceRange/GANG_FACTOR));     //stopOrPeakValue
            const uint32_t awgStepSz(Waveform::GetTriWfAwgStepSz(startValue/GANG_FACTOR, stopOrPeakValue/GANG_FACTOR, forceType, forceRange/GANG_FACTOR, wfSamples)); //(startValue-stopOrPeakValue)/(wfSamples/2)
            const uint32_t awgNumPoints(Waveform::GetAwgNumPoints(wfSamples, VI_WAVEFORM_TRIANGLE)); //wfSamples
            constexpr uint16_t awgCsrNumLoopsEn(1);   //wfLoopCount
            constexpr uint16_t awgCsrType(0x3);       //triangle waveform
            constexpr uint32_t awgNumLoops(0x1FFF);   //wfLoopCount
            const uint32_t awgTrgTimer(Waveform::GetWfAwgTrgTimer(wfSampleRate));
            VERBOSE_CHECK(checkRegister(testPins, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         awgStart));
            VERBOSE_CHECK(checkRegister(testPins, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           awgEnd));
            VERBOSE_CHECK(checkRegister(testPins, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       awgStepSz));
            VERBOSE_CHECK(checkRegister(testPins, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, awgNumPoints));
            VERBOSE_CHECK(checkRegister(testPins, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   awgNumLoops));
            VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  awgCsrNumLoopsEn},
                                                                                            {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                            {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          awgCsrType}}));
            VERBOSE_CHECK(checkRegister(testPins, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     awgTrgTimer));
            if (GANG_FACTOR > 1 && forceType == VI_FORCE_I) {
                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         awgStart));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           awgEnd));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       awgStepSz));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, awgNumPoints));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   awgNumLoops));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  awgCsrNumLoopsEn},
                                                                                                    {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                                    {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          awgCsrType}}));
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     awgTrgTimer));
                });
            }
            VERBOSE(VI.DeleteWaveform("Waveform"));
        }

        // FIXME: need to be reviewed after configV/configI decided. (Not every case report NEGATIVE.)
        subTestHeader("Negative tests - The waveform violates pintype constraints would cause VI.PrepareWaveform() to report an error.");
        {
            const PinML& testPins(pinsB);
            VI.Initialize(testPins);

            if (forceVMax < VI100_MAX_FORCEV) {
                VERBOSE(VI.ForceV(testPins, 0, 100));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, Higher(forceVMax), 2, 2, VI_FORCE_V));
                NEGATIVE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform()); // Prepare a waveform that is not loaded
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
            }
            else {
                VERBOSE_TEXT(std::cout << "Skipped -- if force constraint == hardware capability, it will not trigger pintype constraints violation error." << std::endl);
            }

            if (forceVMin > VI100_MIN_FORCEV) {
                VERBOSE(VI.ForceV(testPins, 0, 100));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, -2, Lower(forceVMin), 2, VI_FORCE_V));
                NEGATIVE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform()); // Prepare a waveform that is not loaded
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
            }
            else {
                VERBOSE_TEXT(std::cout << "Skipped -- if force constraint == hardware capability, it will not trigger pintype constraints violation error." << std::endl);
            }

            if (forceIMax < VI100_MAX_FORCEI) {
                VERBOSE(VI.SetClampsV(testPins, 1.25, -1.25));
                VERBOSE(VI.ForceI(testPins, 0, 500e-3));
                VERBOSE(VI.DefineTriangleWaveform ("TriWaveform", testPins, Higher(forceIMax), 200e-9, 2, VI_FORCE_I));
                NEGATIVE(VI.LoadWaveform("TriWaveform"));
                VERBOSE(VI.SelectWaveform("TriWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform()); // Prepare a waveform that is not loaded
                VERBOSE(VI.DeleteWaveform("TriWaveform"));
            }
            else {
                VERBOSE_TEXT(std::cout << "Skipped -- if force constraint == hardware capability, it will not trigger pintype constraints violation error." << std::endl);
            }

            if (forceIMin > VI100_MIN_FORCEI) {
                VERBOSE(VI.SetClampsV(testPins, 1.25, -1.25));
                VERBOSE(VI.ForceI(testPins, 0, 500e-3));
                VERBOSE(VI.DefineTriangleWaveform ("TriWaveform", testPins, 200e-9, Lower(forceIMin), 2, VI_FORCE_I));
                NEGATIVE(VI.LoadWaveform("TriWaveform"));
                VERBOSE(VI.SelectWaveform("TriWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform()); // Prepare a waveform that is not loaded
                VERBOSE(VI.DeleteWaveform("TriWaveform"));
            }
            else {
                VERBOSE_TEXT(std::cout << "Skipped -- if force constraint == hardware capability, it will not trigger pintype constraints violation error." << std::endl);
            }
        }

        subTestHeader("Restore Defaults");
        {
            VI.SetInvalidMeasureValue(pins, VI100_DEF_INVALID_MEASURE_VALUE);
            VI.SetClampsV            (pins, 0, 0);
            VI.ForceI                (pins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE);
            VI.SetClampsI            (pins, defClampImax, defClampImin);
            VI.ForceV                (pins, VI100_DEF_FORCEV);
            VI.SetClampsV            (pins, defClampVmax, defClampVmin);
            VI.SetMeasureVRange      (pins, VI100_DEF_MEASURE_VRANGE);
            VI.SetRailsV             (pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
            VI.EnableAutomaticRails  (pins);
            VI.SetTimeout(VI100_DEF_TIMEOUT);
            VI.SetBandwidth          (pins, VI100_DEF_BANDWIDTH);
            VI.SetMeasureSamples     (pins, VI100_DEF_MEASURE_SAMPLES);
            VI.SetSamplesAverageCount(pins, VI100_DEF_SAMPLES_AVG_COUNT);
            VI.SetMeasureDelay       (pins, VI100_DEF_MEASURE_DELAY);
            FloatM1D actResultsVM1D;
            VI.MeasureVAverage       (pinsA, actResultsVM1D, static_cast<FloatM1D>(UTL_VOID));
            VI.ClearMeasurements(pins);
            VI.Gate(pins, VI_GATE_OFF_LOZ);
            ClearDbgScratch(pins);
        }
    }

    subTestHeader("Tests only run on the main pin group");
    {
        // only run on main testing quadrant
        PinML const& pins (pinMainAB);
        PinML const& pinsA(pinMainA );
        PinML const& pinsB(pinMainB );
        const int numPins (pins.GetNumPins() );
        const int numPinsA(pinsA.GetNumPins());
        const int numPinsB(pinsB.GetNumPins());

        subTestHeader("UTL_VOID behavior");
        {
            const PinML& testPins(pinsA);

            subTestHeader("DefineXXX with UTL_VOID");
            {
                VERBOSE(VI.ForceI(testPins, 0, 500e-9));
                VERBOSE(VI.DefineRampWaveform("RampWaveform", testPins, 3, 2, 2, EnumS<VI_FORCE_TYPE>(UTL_VOID)));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());

                VERBOSE(VI.DefineTriangleWaveform ("TriWaveform", testPins, 3, 2, 2, EnumS<VI_FORCE_TYPE>(UTL_VOID)));
                VERBOSE(VI.LoadWaveform("TriWaveform"));
                VERBOSE(VI.SelectWaveform("TriWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteAllWaveforms());
            }

            subTestHeader("Waveform attributes");
            {
                VERBOSE(VI.ForceV(testPins, 0, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
                VERBOSE(VI.GetWaveformRange("RampWaveform", testPins));
                VERBOSE(CHECK_EQUAL(UTL_VOID, VI.GetWaveformRange("RampWaveform", testPins)));
                VERBOSE(CHECK_EQUAL(UTL_VOID, VI.GetWaveformSampleRate("RampWaveform", testPins)));
                VERBOSE(VI.SetWaveformRange("RampWaveform", UTL_VOID));
                VERBOSE(VI.SetWaveformSampleRate("RampWaveform", UTL_VOID));
                VERBOSE(VI.GetWaveformRange("RampWaveform", testPins));
                VERBOSE(CHECK_EQUAL(UTL_VOID, VI.GetWaveformRange("RampWaveform", testPins)));
                VERBOSE(CHECK_EQUAL(UTL_VOID, VI.GetWaveformSampleRate("RampWaveform", testPins)));
                VERBOSE(VI.SetWaveformRange("RampWaveform", 10));
                VERBOSE(VI.SetWaveformSampleRate("RampWaveform", 400000));
                VERBOSE(CHECK_EQUAL(UTL_VOID, VI.GetWaveformRange("RampWaveform", testPins)));
                VERBOSE(CHECK_EQUAL(UTL_VOID, VI.GetWaveformSampleRate("RampWaveform", testPins)));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                // FIXME: fix it after MPS
                // VERBOSE(VI.SetWaveformRange("RampWaveform", UTL_VOID));
                // VERBOSE(VI.SetWaveformSampleRate("RampWaveform", UTL_VOID));
                // VERBOSE_CHECK(checkClose(testPins, 10,    VI.GetWaveformRange("RampWaveform", testPins),      PRECISION));
                // VERBOSE_CHECK(checkClose(testPins, 40000, VI.GetWaveformSampleRate("RampWaveform", testPins), PRECISION));
                VERBOSE(VI.SetWaveformRange("RampWaveform", 5));
                VERBOSE(VI.SetWaveformSampleRate("RampWaveform", 30000));
                // FIXME: fix it after MPS
                // VERBOSE_CHECK(checkClose(testPins, 10,    VI.GetWaveformRange("RampWaveform", testPins),      PRECISION));
                // VERBOSE_CHECK(checkClose(testPins, 40000, VI.GetWaveformSampleRate("RampWaveform", testPins), PRECISION));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 5)); // any of samples should within mvrange
                VERBOSE(VI.PrepareWaveform());
                VERBOSE_CHECK(checkClose(testPins, 5,     VI.GetWaveformRange("RampWaveform", testPins),      PRECISION));
                VERBOSE_CHECK(checkClose(testPins, 30000, VI.GetWaveformSampleRate("RampWaveform", testPins), PRECISION));
                VERBOSE(VI.SetWaveformRange("RampWaveform", UTL_VOID));
                VERBOSE(VI.SetWaveformSampleRate("RampWaveform", UTL_VOID));
                VERBOSE_CHECK(checkClose(testPins, 5,     VI.GetWaveformRange("RampWaveform", testPins),      PRECISION));
                VERBOSE_CHECK(checkClose(testPins, 30000, VI.GetWaveformSampleRate("RampWaveform", testPins), PRECISION));
            }

            subTestHeader("UTL_VOID Negative test");
            {
                const StringS syncRefName("MySyncRef1");
                NEGATIVE(VI.ConnectSourceTrigger(testPins, UTL_VOID, syncRefName));
                NEGATIVE(VI.DisconnectSourceTrigger(testPins, UTL_VOID));
                NEGATIVE(CHECK_EQUAL(UTL_VOID, VI.GetSourceTriggerConnectState(testPins, UTL_VOID)));
                NEGATIVE(CHECK_EQUAL(UTL_VOID, VI.GetSourceTriggerSyncRef(testPins, UTL_VOID)));

                VERBOSE(VI.ForceV(testPins, 0, 5));
                NEGATIVE(VI.DefineRampWaveform     ("RampWaveform", testPins, UTL_VOID,        2,        2, VI_FORCE_V));
                NEGATIVE(VI.LoadWaveform           ("RampWaveform"));
                VERBOSE(VI.DeleteWaveform          ("RampWaveform"));
                NEGATIVE(VI.DefineRampWaveform     ("RampWaveform", testPins,        3, UTL_VOID,        2, VI_FORCE_V));
                VERBOSE(VI.DeleteWaveform          ("RampWaveform"));
                VERBOSE(VI.DefineRampWaveform      ("RampWaveform", testPins,        3,        2, UTL_VOID, VI_FORCE_V));
                VERBOSE(VI.DeleteWaveform          ("RampWaveform"));
                NEGATIVE(VI.DefineTriangleWaveform ("TriWaveform",  testPins, UTL_VOID,        2,        2, VI_FORCE_V));
                VERBOSE(VI.DeleteWaveform          ("TriWaveform"));
                NEGATIVE(VI.DefineTriangleWaveform ("TriWaveform",  testPins,        3, UTL_VOID,        2, VI_FORCE_V));
                VERBOSE(VI.DeleteWaveform          ("TriWaveform"));
                NEGATIVE(VI.DefineTriangleWaveform ("TriWaveform",  testPins,        3,        2, UTL_VOID, VI_FORCE_V));
                VERBOSE(VI.DeleteWaveform          ("TriWaveform"));
            }
        }

        subTestHeader("Sites enabled and disabled testing");
        {
            //  divided all sites to two groups - odd sites and even sites
            int numSites;
            const SITE *curSites = utl_Sites::GetActiveSites(numSites);
            Sites allSites(NO_SITES);
            Sites oddSites(NO_SITES);
            Sites evenSites(NO_SITES);
            for (int i = 0; i <numSites; ++i) {
                const SITE& site(curSites[i]);
                allSites += site;
                if (i%2==0) oddSites += site;
                else evenSites += site;
            }

            subTestHeader("Two sites have different waveform names");
            {
                std::vector<WaveformCpuTriggerTestStruct> waveformSiteLoopTestStruct = {
                    //  isPortA,         waveformType, forceVal, forceRng, startVal, stop/peakVal, wfSamples,  forceType, wfSampleRate, wfLoopCount,                                                    awgStart,                                                    awgEnd,                                                                 awgStepSz,                                             awgNumPoint, awgCsrNumLoopsEn, awgCsrType, awgNumLoops,                         awgTrgTimer
                    {      true,     VI_WAVEFORM_RAMP,      0.0,      5.0,     -5.0,          5.0,     65536, VI_FORCE_V,         4000,          10, Waveform::GetNonArbWfAwgStart(    -5.0, VI_FORCE_V,    5.0),  Waveform::GetNonArbWfAwgEnd(     5.0, VI_FORCE_V,   5.0), Waveform::GetRampWfAwgStepSz(    -5.0,     5.0, VI_FORCE_V,   5.0, 65536), Waveform::GetAwgNumPoints( 65536,     VI_WAVEFORM_RAMP),                1,        0x0,         0xa, Waveform::GetWfAwgTrgTimer(   4000)},
                    {      true, VI_WAVEFORM_TRIANGLE,      0.0,    50e-6,  40.0e-6,      10.0e-6,       100, VI_FORCE_I,       250000,          20, Waveform::GetNonArbWfAwgStart( 40.0e-6, VI_FORCE_I,  50e-6),  Waveform::GetNonArbWfAwgEnd( 10.0e-6, VI_FORCE_I, 50e-6), Waveform::GetTriWfAwgStepSz(  40.0e-6, 10.0e-6, VI_FORCE_I, 50e-6,   100), Waveform::GetAwgNumPoints(   100, VI_WAVEFORM_TRIANGLE),                1,        0x3,        0x14, Waveform::GetWfAwgTrgTimer( 250000)},
                };

                const StringS rampWaveformName("RampWaveform");
                const WaveformCpuTriggerTestStruct rampWaveformStuct = waveformSiteLoopTestStruct[0];
                const StringS triWaveformName("TriWaveform");
                const WaveformCpuTriggerTestStruct triWaveformStuct = waveformSiteLoopTestStruct[1];

                // Even sites - Read specific registers and store values in the M1Ds as default values.
                RunTime.SetActiveSites(evenSites);
                UnsignedM1D awgStartM1D        (numPinsA);
                UnsignedM1D awgEndM1D          (numPinsA);
                UnsignedM1D awgStepSzM1D       (numPinsA);
                UnsignedM1D awgNumPointsM1D    (numPinsA);
                UnsignedM1D awgNumLoopsM1D     (numPinsA);
                UnsignedM1D awgCsrNumLoopsEnM1D(numPinsA);
                UnsignedM1D awgCsrTrSrcM1D     (numPinsA);
                UnsignedM1D awgCsrTypeM1D      (numPinsA);
                UnsignedM1D awgTrgTimerM1D     (numPinsA);
                Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                Core::Register &reg(hwc.getRegister());
                utl_IPinMLIter pinIter;
                utl_IRWUnsignedM1DIter awgStartIter        (awgStartM1D, pinIter);
                utl_IRWUnsignedM1DIter awgEndIter          (awgEndM1D, pinIter);
                utl_IRWUnsignedM1DIter awgStepSzIter       (awgStepSzM1D, pinIter);
                utl_IRWUnsignedM1DIter awgNumPointsIter    (awgNumPointsM1D, pinIter);
                utl_IRWUnsignedM1DIter awgNumLoopsIter     (awgNumLoopsM1D, pinIter);
                utl_IRWUnsignedM1DIter awgCsrNumLoopsEnIter(awgCsrNumLoopsEnM1D, pinIter);
                utl_IRWUnsignedM1DIter awgCsrTrSrcIter     (awgCsrTrSrcM1D, pinIter);
                utl_IRWUnsignedM1DIter awgCsrTypeIter      (awgCsrTypeM1D, pinIter);
                utl_IRWUnsignedM1DIter awgTrgTimerIter     (awgTrgTimerM1D, pinIter);
                utl_IPinML const ipins(UTL_GetInternalPinML(pinsA));
                for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                    Core::ResourceItem const &rsrcItem((*pinIter).GetTesterBusResourceItem());
                    reg.setResource(rsrcItem);
                    (*awgStartIter        ) = ((reg.read(AWG_START) & AWG_START_VAL) >> AWG_START_VAL_OFFSET);
                    (*awgEndIter          ) = ((reg.read(AWG_END) & AWG_END_VAL) >> AWG_END_VAL_OFFSET);
                    (*awgStepSzIter       ) = ((reg.read(AWG_STEP_SZ) & AWG_STEP_SZ_VAL) >> AWG_STEP_SZ_VAL_OFFSET);
                    (*awgNumPointsIter    ) = ((reg.read(AWG_NUM_POINTS) & AWG_NUM_POINTS_POINTS) >> AWG_NUM_POINTS_POINTS_OFFSET);
                    (*awgNumLoopsIter     ) = ((reg.read(AWG_NUM_LOOPS) & AWG_NUM_LOOPS_LOOPS) >> AWG_NUM_LOOPS_LOOPS_OFFSET);
                    (*awgCsrNumLoopsEnIter) = ((reg.read(AWG_CSR) & AWG_CSR_NUM_LOOPS_EN) >> AWG_CSR_NUM_LOOPS_EN_OFFSET);
                    (*awgCsrTrSrcIter     ) = ((reg.read(AWG_CSR) & AWG_CSR_TR_SRC) >> AWG_CSR_TR_SRC_OFFSET);
                    (*awgCsrTypeIter      ) = ((reg.read(AWG_CSR) & AWG_CSR_TYPE) >> AWG_CSR_TYPE_OFFSET);
                    (*awgTrgTimerIter     ) = ((reg.read(AWG_TRG_TIMER) & AWG_TRG_TIMER_VAL) >> AWG_TRG_TIMER_VAL_OFFSET);
                }

                // Odd Sites - setup the waveform on odd sites (waveforms on even sites should not be affected).
                RunTime.SetActiveSites(oddSites);
                VERBOSE(VI.ForceV               (pinsA, rampWaveformStuct.forceValue, rampWaveformStuct.forceRange));
                VERBOSE(VI.Gate                 (pinsA, VI_GATE_ON));
                VERBOSE(VI.DefineRampWaveform   (rampWaveformName, pinsA, rampWaveformStuct.wfStartValue, rampWaveformStuct.wfStopOrPeakValue, rampWaveformStuct.wfSamples, rampWaveformStuct.forceType));
                VERBOSE(VI.LoadWaveform         (rampWaveformName));
                VERBOSE(VI.SetWaveformRange     (rampWaveformName, rampWaveformStuct.forceRange));
                VERBOSE(VI.SetWaveformSampleRate(rampWaveformName, rampWaveformStuct.wfSampleRate));
                VERBOSE(VI.SetWaveformLoopCount (rampWaveformName, rampWaveformStuct.wfLoopCount));
                VERBOSE(VI.SelectWaveform       (rampWaveformName, pinsA));
                VERBOSE(VI.PrepareWaveform      ());
                VERBOSE(VI.StartWaveform        (pinsA));

                VERBOSE_CHECK(checkEqual(pinsA, rampWaveformStuct.wfSamples,    VI.GetWaveformSamples(rampWaveformName)));
                VERBOSE(CHECK_EQUAL(rampWaveformStuct.waveformType, VI.GetWaveformType(rampWaveformName)));
                VERBOSE(CHECK_EQUAL(rampWaveformStuct.forceType,    VI.GetWaveformForceType(rampWaveformName)));
                VERBOSE_CHECK(checkClose(pinsA, rampWaveformStuct.forceRange,   VI.GetWaveformRange(rampWaveformName, pinsA),        PRECISION));
                VERBOSE_CHECK(checkEqual(pinsA, rampWaveformStuct.wfLoopCount,  VI.GetWaveformLoopCount(rampWaveformName)));
                VERBOSE_CHECK(checkClose(pinsA, rampWaveformStuct.wfSampleRate, VI.GetWaveformSampleRate(rampWaveformName, pinsA),   PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, rampWaveformStuct.wfStartValue,      VI.GetRampWaveformStartLevel(rampWaveformName), PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, rampWaveformStuct.wfStopOrPeakValue, VI.GetRampWaveformStopLevel(rampWaveformName),  PRECISION));
                // AWG Register check
                VERBOSE_CHECK(checkRegister(pinsA, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         rampWaveformStuct.awgStart));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           rampWaveformStuct.awgEnd));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       rampWaveformStuct.awgStepSz));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, rampWaveformStuct.awgNumPoints));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   rampWaveformStuct.awgNumLoops));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  rampWaveformStuct.awgCsrNumLoopsEn},
                                                                                            {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                            {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          rampWaveformStuct.awgCsrType}}));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     rampWaveformStuct.awgTrgTimer));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_ARM,          AWG_CSR_ARM_OFFSET,           1},
                                                                                            {AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           1}}));

                // Even Sites - check even sites were unchanged (should be default/UTL_VOID/pre-value/0)
                RunTime.SetActiveSites(evenSites);
                const GangedSlaveResource rsrcSlave(pinsA, GANG_FACTOR); // even sites are FI waveforms
                VERBOSE_CHECK(checkEqual(pinsA, 0, VI.GetWaveformSamples(rampWaveformName)));
                VERBOSE(CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType(rampWaveformName)));
                VERBOSE(CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType(rampWaveformName)));
                VERBOSE(CHECK_EQUAL(UTL_VOID, VI.GetWaveformRange(rampWaveformName, pinsA))); // no waveform on pinsA(even sites) => waveform range = UTL_VOID
                VERBOSE_CHECK(checkEqual(pinsA, 0, VI.GetWaveformLoopCount(rampWaveformName)));
                VERBOSE(CHECK_EQUAL(UTL_VOID, VI.GetWaveformSampleRate(rampWaveformName, pinsA)));// no waveform on pinsA(even sites) => waveform sample rate = UTL_VOID
                VERBOSE_CHECK(checkClose(pinsA, 0, VI.GetRampWaveformStartLevel(rampWaveformName), PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, 0, VI.GetRampWaveformStopLevel(rampWaveformName),  PRECISION));
                // AWG Register check
                VERBOSE_CHECK(checkRegister(pinsA, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         awgStartM1D));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           awgEndM1D));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       awgStepSzM1D));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, awgNumPointsM1D));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   awgNumLoopsM1D));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  awgCsrNumLoopsEnM1D},
                                                                                            {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        awgCsrTrSrcM1D},
                                                                                            {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          awgCsrTypeM1D}}));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     awgTrgTimerM1D));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_ARM,          AWG_CSR_ARM_OFFSET,           0},
                                                                                            {AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           0}}));

                // setup waveform on even sites only
                VERBOSE(VI.SetClampsV            (pinsA, 0, 0));
                VERBOSE(VI.ForceI                (pinsA, triWaveformStuct.forceValue, triWaveformStuct.forceRange));
                VERBOSE(VI.DefineTriangleWaveform(triWaveformName, pinsA, triWaveformStuct.wfStartValue, triWaveformStuct.wfStopOrPeakValue, triWaveformStuct.wfSamples, triWaveformStuct.forceType));
                VERBOSE(VI.LoadWaveform          (triWaveformName));
                VERBOSE(VI.SetWaveformRange      (triWaveformName, triWaveformStuct.forceRange));
                VERBOSE(VI.SetWaveformSampleRate (triWaveformName, triWaveformStuct.wfSampleRate));
                VERBOSE(VI.SetWaveformLoopCount  (triWaveformName, triWaveformStuct.wfLoopCount));
                VERBOSE(VI.SelectWaveform        (triWaveformName, pinsA));
                VERBOSE(VI.PrepareWaveform       ());
                VERBOSE(VI.Gate                  (pinsA, VI_GATE_ON));
                VERBOSE(VI.StartWaveform         (pinsA));

                VERBOSE_CHECK(checkEqual(pinsA, triWaveformStuct.wfSamples,    VI.GetWaveformSamples(triWaveformName)));
                VERBOSE(CHECK_EQUAL(triWaveformStuct.waveformType, VI.GetWaveformType(triWaveformName)));
                VERBOSE(CHECK_EQUAL(triWaveformStuct.forceType,    VI.GetWaveformForceType(triWaveformName)));
                VERBOSE_CHECK(checkClose(pinsA, triWaveformStuct.forceRange,   VI.GetWaveformRange(triWaveformName, pinsA),        PRECISION));
                VERBOSE_CHECK(checkEqual(pinsA, triWaveformStuct.wfLoopCount,  VI.GetWaveformLoopCount(triWaveformName)));
                VERBOSE_CHECK(checkClose(pinsA, triWaveformStuct.wfSampleRate, VI.GetWaveformSampleRate(triWaveformName, pinsA),   PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, triWaveformStuct.wfStartValue,      VI.GetTriangleWaveformStartLevel(triWaveformName), PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, triWaveformStuct.wfStopOrPeakValue, VI.GetTriangleWaveformPeakLevel(triWaveformName),  PRECISION));
                // AWG Register check
                VERBOSE_CHECK(checkRegister(pinsA, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         triWaveformStuct.awgStart));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           triWaveformStuct.awgEnd));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       triWaveformStuct.awgStepSz));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, triWaveformStuct.awgNumPoints));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   triWaveformStuct.awgNumLoops));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  triWaveformStuct.awgCsrNumLoopsEn},
                                                                                            {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                            {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          triWaveformStuct.awgCsrType}}));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     triWaveformStuct.awgTrgTimer));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_ARM,          AWG_CSR_ARM_OFFSET,           1},
                                                                                            {AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           1}}));
                if (GANG_FACTOR > 1) {
                    rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         triWaveformStuct.awgStart));
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           triWaveformStuct.awgEnd));
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       triWaveformStuct.awgStepSz));
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, triWaveformStuct.awgNumPoints));
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   triWaveformStuct.awgNumLoops));
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  triWaveformStuct.awgCsrNumLoopsEn},
                                                                                                                {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                                                {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          triWaveformStuct.awgCsrType}}));
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     triWaveformStuct.awgTrgTimer));
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_ARM,          AWG_CSR_ARM_OFFSET,           1},
                                                                                                                {AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           1}}));
                    });
                }

                // Odd Sites - check odd sites are unaffected by above procedure
                RunTime.SetActiveSites(oddSites);
                VERBOSE_CHECK(checkEqual(pinsA, rampWaveformStuct.wfSamples,    VI.GetWaveformSamples(rampWaveformName)));
                VERBOSE(CHECK_EQUAL(rampWaveformStuct.waveformType, VI.GetWaveformType(rampWaveformName)));
                VERBOSE(CHECK_EQUAL(rampWaveformStuct.forceType,    VI.GetWaveformForceType(rampWaveformName)));
                VERBOSE_CHECK(checkClose(pinsA, rampWaveformStuct.forceRange,   VI.GetWaveformRange(rampWaveformName, pinsA),        PRECISION));
                VERBOSE_CHECK(checkEqual(pinsA, rampWaveformStuct.wfLoopCount,  VI.GetWaveformLoopCount(rampWaveformName)));
                VERBOSE_CHECK(checkClose(pinsA, rampWaveformStuct.wfSampleRate, VI.GetWaveformSampleRate(rampWaveformName, pinsA),   PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, rampWaveformStuct.wfStartValue,      VI.GetRampWaveformStartLevel(rampWaveformName), PRECISION));
                VERBOSE_CHECK(checkClose(pinsA, rampWaveformStuct.wfStopOrPeakValue, VI.GetRampWaveformStopLevel(rampWaveformName),  PRECISION));
                // AWG Register check
                VERBOSE_CHECK(checkRegister(pinsA, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         rampWaveformStuct.awgStart));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           rampWaveformStuct.awgEnd));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       rampWaveformStuct.awgStepSz));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, rampWaveformStuct.awgNumPoints));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   rampWaveformStuct.awgNumLoops));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  rampWaveformStuct.awgCsrNumLoopsEn},
                                                                                            {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                            {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          rampWaveformStuct.awgCsrType}}));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     rampWaveformStuct.awgTrgTimer));
                // Stop and delete the waveform on odd sites (waveforms on even sites should not be affected).
                VERBOSE(VI.StopWaveform(pinsA));
                VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_LOZ));
                VERBOSE(VI.DeleteWaveform(rampWaveformName));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_CSR_REG_NAME,        AWG_CSR,        AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           0));

                // Even sites
                RunTime.SetActiveSites(evenSites);
                for(int pinIndex(0); pinIndex < pinsA.GetNumPins(); pinIndex++){
                    VERBOSE_CHECK(checkEqual(pinsA[pinIndex], triWaveformName, VI.GetWaveformNames(pinsA[pinIndex])));
                }
                VERBOSE_CHECK(checkRegister(pinsA, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_ARM,          AWG_CSR_ARM_OFFSET,           1},
                                                                                            {AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           1}}));
                VERBOSE(VI.StopWaveform(pinsA));
                VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_LOZ));
                VERBOSE(VI.DeleteWaveform(triWaveformName));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_CSR_REG_NAME,        AWG_CSR,        AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           0));
            }

            subTestHeader("Two sites have the same waveform name");
            {
                std::vector<WaveformCpuTriggerTestStruct> waveformSiteLoopTestStruct = {
                    //  isPortA,     waveformType, forceVal, forceRng, startVal, stop/peakVal, wfSamples,  forceType, wfSampleRate, wfLoopCount,                                              awgStart,                                               awgEnd,                                                         awgStepSz,                                         awgNumPoint, awgCsrNumLoopsEn, awgCsrType, awgNumLoops,                         awgTrgTimer
                    {     false, VI_WAVEFORM_RAMP,      0.0,     10.0,     9.0,          3.0,       100, VI_FORCE_V,       250000,          10, Waveform::GetNonArbWfAwgStart(  9.0, VI_FORCE_V, 10.0),  Waveform::GetNonArbWfAwgEnd( 3.0, VI_FORCE_V, 10.0), Waveform::GetRampWfAwgStepSz(  9.0, 3.0, VI_FORCE_V, 10.0,   100), Waveform::GetAwgNumPoints(   100, VI_WAVEFORM_RAMP),                1,        0x0,         0xa, Waveform::GetWfAwgTrgTimer( 250000)},
                    {     false, VI_WAVEFORM_RAMP,      0.0,     10.0,    -5.0,          5.0,       100, VI_FORCE_V,         5000,          20, Waveform::GetNonArbWfAwgStart( -5.0, VI_FORCE_V, 10.0),  Waveform::GetNonArbWfAwgEnd( 5.0, VI_FORCE_V, 10.0), Waveform::GetRampWfAwgStepSz( -5.0, 5.0, VI_FORCE_V, 10.0,   100), Waveform::GetAwgNumPoints(   100, VI_WAVEFORM_RAMP),                1,        0x0,        0x14, Waveform::GetWfAwgTrgTimer(   5000)},
                };

                const StringS testWaveformName("TheTestingWaveform");
                const WaveformCpuTriggerTestStruct oddSitesWaveformStuct = waveformSiteLoopTestStruct[0];
                const WaveformCpuTriggerTestStruct evenSitesWaveformStuct = waveformSiteLoopTestStruct[1];

                // Even sites - Read specific registers and store values in the M1Ds as default values.
                RunTime.SetActiveSites(evenSites);
                UnsignedM1D awgStartM1D        (numPinsA);
                UnsignedM1D awgEndM1D          (numPinsA);
                UnsignedM1D awgStepSzM1D       (numPinsA);
                UnsignedM1D awgNumPointsM1D    (numPinsA);
                UnsignedM1D awgNumLoopsM1D     (numPinsA);
                UnsignedM1D awgCsrNumLoopsEnM1D(numPinsA);
                UnsignedM1D awgCsrTrSrcM1D     (numPinsA);
                UnsignedM1D awgCsrTypeM1D      (numPinsA);
                UnsignedM1D awgTrgTimerM1D     (numPinsA);
                Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                Core::Register &reg(hwc.getRegister());
                utl_IPinMLIter pinIter;
                utl_IRWUnsignedM1DIter awgStartIter        (awgStartM1D, pinIter);
                utl_IRWUnsignedM1DIter awgEndIter          (awgEndM1D, pinIter);
                utl_IRWUnsignedM1DIter awgStepSzIter       (awgStepSzM1D, pinIter);
                utl_IRWUnsignedM1DIter awgNumPointsIter    (awgNumPointsM1D, pinIter);
                utl_IRWUnsignedM1DIter awgNumLoopsIter     (awgNumLoopsM1D, pinIter);
                utl_IRWUnsignedM1DIter awgCsrNumLoopsEnIter(awgCsrNumLoopsEnM1D, pinIter);
                utl_IRWUnsignedM1DIter awgCsrTrSrcIter     (awgCsrTrSrcM1D, pinIter);
                utl_IRWUnsignedM1DIter awgCsrTypeIter      (awgCsrTypeM1D, pinIter);
                utl_IRWUnsignedM1DIter awgTrgTimerIter     (awgTrgTimerM1D, pinIter);
                utl_IPinML const ipins(UTL_GetInternalPinML(pinsA));
                for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                    Core::ResourceItem const &rsrcItem((*pinIter).GetTesterBusResourceItem());
                    reg.setResource(rsrcItem);
                    (*awgStartIter        ) = ((reg.read(AWG_START) & AWG_START_VAL) >> AWG_START_VAL_OFFSET);
                    (*awgEndIter          ) = ((reg.read(AWG_END) & AWG_END_VAL) >> AWG_END_VAL_OFFSET);
                    (*awgStepSzIter       ) = ((reg.read(AWG_STEP_SZ) & AWG_STEP_SZ_VAL) >> AWG_STEP_SZ_VAL_OFFSET);
                    (*awgNumPointsIter    ) = ((reg.read(AWG_NUM_POINTS) & AWG_NUM_POINTS_POINTS) >> AWG_NUM_POINTS_POINTS_OFFSET);
                    (*awgNumLoopsIter     ) = ((reg.read(AWG_NUM_LOOPS) & AWG_NUM_LOOPS_LOOPS) >> AWG_NUM_LOOPS_LOOPS_OFFSET);
                    (*awgCsrNumLoopsEnIter) = ((reg.read(AWG_CSR) & AWG_CSR_NUM_LOOPS_EN) >> AWG_CSR_NUM_LOOPS_EN_OFFSET);
                    (*awgCsrTrSrcIter     ) = ((reg.read(AWG_CSR) & AWG_CSR_TR_SRC) >> AWG_CSR_TR_SRC_OFFSET);
                    (*awgCsrTypeIter      ) = ((reg.read(AWG_CSR) & AWG_CSR_TYPE) >> AWG_CSR_TYPE_OFFSET);
                    (*awgTrgTimerIter     ) = ((reg.read(AWG_TRG_TIMER) & AWG_TRG_TIMER_VAL) >> AWG_TRG_TIMER_VAL_OFFSET);
                }

                RunTime.SetActiveSites(allSites);
                FloatM wfStartValueM;
                FloatM wfStopValueM;
                FloatM mvRangeM;
                UnsignedM wfSamplesM;
                bool isOddSites(true);
                const Sites savedSites(ActiveSites);
                for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
                    SITE site(sItr.GetValue());
                    SiteSetRestore siteSetRestore(site);
                    wfStartValueM[site] = isOddSites ? oddSitesWaveformStuct.wfStartValue : evenSitesWaveformStuct.wfStartValue;
                    wfStopValueM[site]  = isOddSites ? oddSitesWaveformStuct.wfStopOrPeakValue : evenSitesWaveformStuct.wfStopOrPeakValue;
                    mvRangeM[site]      = std::max(fabs(wfStartValueM[site]), fabs(wfStopValueM[site]));
                    wfSamplesM[site]    = isOddSites ? oddSitesWaveformStuct.wfSamples : evenSitesWaveformStuct.wfSamples;
                    isOddSites = !isOddSites;
                }
                VERBOSE(VI.ForceV(pinsB, oddSitesWaveformStuct.forceValue, oddSitesWaveformStuct.forceRange));
                VERBOSE(VI.Gate(pinsB, VI_GATE_ON));
                VERBOSE(VI.DefineRampWaveform(testWaveformName, pinsB, wfStartValueM, wfStopValueM, wfSamplesM, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform(testWaveformName));

                // Odd sites - setup the waveform on odd sites (waveforms on even sites should not be affected).
                RunTime.SetActiveSites(oddSites);
                VERBOSE(VI.SetWaveformRange     (testWaveformName, oddSitesWaveformStuct.forceRange));
                VERBOSE(VI.SetWaveformSampleRate(testWaveformName, oddSitesWaveformStuct.wfSampleRate));
                VERBOSE(VI.SetWaveformLoopCount (testWaveformName, oddSitesWaveformStuct.wfLoopCount));
                VERBOSE(VI.SelectWaveform       (testWaveformName, pinsB));
                VERBOSE(VI.SetMeasureVRange     (pinsB, mvRangeM)); // any of samples should within mvrange
                VERBOSE(VI.PrepareWaveform      ());
                VERBOSE(VI.StartWaveform        (pinsB));
                VERBOSE_CHECK(checkEqual(pinsB, oddSitesWaveformStuct.wfSamples,    VI.GetWaveformSamples(testWaveformName)));
                VERBOSE(CHECK_EQUAL(oddSitesWaveformStuct.waveformType, VI.GetWaveformType(testWaveformName)));
                VERBOSE(CHECK_EQUAL(oddSitesWaveformStuct.forceType,    VI.GetWaveformForceType(testWaveformName)));
                VERBOSE_CHECK(checkClose(pinsB, oddSitesWaveformStuct.forceRange,   VI.GetWaveformRange(testWaveformName, pinsB),        PRECISION));
                VERBOSE_CHECK(checkEqual(pinsB, oddSitesWaveformStuct.wfLoopCount,  VI.GetWaveformLoopCount(testWaveformName)));
                VERBOSE_CHECK(checkClose(pinsB, oddSitesWaveformStuct.wfSampleRate, VI.GetWaveformSampleRate(testWaveformName, pinsB),   PRECISION));
                VERBOSE_CHECK(checkClose(pinsB, oddSitesWaveformStuct.wfStartValue,      VI.GetRampWaveformStartLevel(testWaveformName), PRECISION));
                VERBOSE_CHECK(checkClose(pinsB, oddSitesWaveformStuct.wfStopOrPeakValue, VI.GetRampWaveformStopLevel(testWaveformName),  PRECISION));
                // AWG Register check
                VERBOSE_CHECK(checkRegister(pinsB, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         oddSitesWaveformStuct.awgStart));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           oddSitesWaveformStuct.awgEnd));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       oddSitesWaveformStuct.awgStepSz));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, oddSitesWaveformStuct.awgNumPoints));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   oddSitesWaveformStuct.awgNumLoops));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  oddSitesWaveformStuct.awgCsrNumLoopsEn},
                                                                                             {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                             {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          oddSitesWaveformStuct.awgCsrType}}));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     oddSitesWaveformStuct.awgTrgTimer));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_ARM,          AWG_CSR_ARM_OFFSET,           1},
                                                                                             {AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           1}}));

                // Even sites - check waveforms on even sites are not affected.
                RunTime.SetActiveSites(evenSites);
                VERBOSE_CHECK(checkClose(pinsB, 5,      VI.GetWaveformRange(testWaveformName, pinsB),      PRECISION));
                VERBOSE_CHECK(checkEqual(pinsB, 0,      VI.GetWaveformLoopCount(testWaveformName)));
                VERBOSE_CHECK(checkClose(pinsB, 500000, VI.GetWaveformSampleRate(testWaveformName, pinsB), PRECISION));
                // AWG Register check
                VERBOSE_CHECK(checkRegister(pinsB, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         awgStartM1D));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           awgEndM1D));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       awgStepSzM1D));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, awgNumPointsM1D));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   awgNumLoopsM1D));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  awgCsrNumLoopsEnM1D},
                                                                                            {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        awgCsrTrSrcM1D},
                                                                                            {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          awgCsrTypeM1D}}));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     awgTrgTimerM1D));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_CSR_REG_NAME,        AWG_CSR,        AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           0));

                // change waveform on even sites only
                VERBOSE(VI.SetWaveformRange     (testWaveformName, evenSitesWaveformStuct.forceRange));
                VERBOSE(VI.SetWaveformSampleRate(testWaveformName, evenSitesWaveformStuct.wfSampleRate));
                VERBOSE(VI.SetWaveformLoopCount (testWaveformName, evenSitesWaveformStuct.wfLoopCount));
                VERBOSE(VI.SelectWaveform       (testWaveformName, pinsB));
                VERBOSE(VI.SetMeasureVRange     (pinsB, mvRangeM)); // any of samples should within mvrange
                VERBOSE(VI.PrepareWaveform      ());
                VERBOSE(VI.StartWaveform        (pinsB));
                VERBOSE_CHECK(checkEqual(pinsB, evenSitesWaveformStuct.wfSamples, VI.GetWaveformSamples(testWaveformName)));
                VERBOSE(CHECK_EQUAL(evenSitesWaveformStuct.waveformType, VI.GetWaveformType(testWaveformName)));
                VERBOSE(CHECK_EQUAL(evenSitesWaveformStuct.forceType,    VI.GetWaveformForceType(testWaveformName)));
                VERBOSE_CHECK(checkClose(pinsB, evenSitesWaveformStuct.forceRange,   VI.GetWaveformRange(testWaveformName, pinsB),        PRECISION));
                VERBOSE_CHECK(checkEqual(pinsB, evenSitesWaveformStuct.wfLoopCount,  VI.GetWaveformLoopCount(testWaveformName)));
                VERBOSE_CHECK(checkClose(pinsB, evenSitesWaveformStuct.wfSampleRate, VI.GetWaveformSampleRate(testWaveformName, pinsB),   PRECISION));
                VERBOSE_CHECK(checkClose(pinsB, evenSitesWaveformStuct.wfStartValue,      VI.GetRampWaveformStartLevel(testWaveformName), PRECISION));
                VERBOSE_CHECK(checkClose(pinsB, evenSitesWaveformStuct.wfStopOrPeakValue, VI.GetRampWaveformStopLevel(testWaveformName),  PRECISION));
                // AWG Register check
                VERBOSE_CHECK(checkRegister(pinsB, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         evenSitesWaveformStuct.awgStart));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           evenSitesWaveformStuct.awgEnd));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       evenSitesWaveformStuct.awgStepSz));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, evenSitesWaveformStuct.awgNumPoints));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   evenSitesWaveformStuct.awgNumLoops));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  evenSitesWaveformStuct.awgCsrNumLoopsEn},
                                                                                             {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                             {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          evenSitesWaveformStuct.awgCsrType}}));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     evenSitesWaveformStuct.awgTrgTimer));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_ARM,          AWG_CSR_ARM_OFFSET,           1},
                                                                                             {AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           1}}));

                // Odd sites - check waveforms on odd sites are not affected.
                RunTime.SetActiveSites(oddSites);
                VERBOSE_CHECK(checkEqual(pinsB, oddSitesWaveformStuct.wfSamples,    VI.GetWaveformSamples(testWaveformName)));
                VERBOSE(CHECK_EQUAL(oddSitesWaveformStuct.waveformType, VI.GetWaveformType(testWaveformName)));
                VERBOSE(CHECK_EQUAL(oddSitesWaveformStuct.forceType,    VI.GetWaveformForceType(testWaveformName)));
                VERBOSE_CHECK(checkClose(pinsB, oddSitesWaveformStuct.forceRange,   VI.GetWaveformRange(testWaveformName, pinsB),        PRECISION));
                VERBOSE_CHECK(checkEqual(pinsB, oddSitesWaveformStuct.wfLoopCount,  VI.GetWaveformLoopCount(testWaveformName)));
                VERBOSE_CHECK(checkClose(pinsB, oddSitesWaveformStuct.wfSampleRate, VI.GetWaveformSampleRate(testWaveformName, pinsB),   PRECISION));
                VERBOSE_CHECK(checkClose(pinsB, oddSitesWaveformStuct.wfStartValue,      VI.GetRampWaveformStartLevel(testWaveformName), PRECISION));
                VERBOSE_CHECK(checkClose(pinsB, oddSitesWaveformStuct.wfStopOrPeakValue, VI.GetRampWaveformStopLevel(testWaveformName),  PRECISION));
                // AWG Register check
                VERBOSE_CHECK(checkRegister(pinsB, AWG_START_REG_NAME,      AWG_START,      AWG_START_VAL,          AWG_START_VAL_OFFSET,         oddSitesWaveformStuct.awgStart));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_END_REG_NAME,        AWG_END,        AWG_END_VAL,            AWG_END_VAL_OFFSET,           oddSitesWaveformStuct.awgEnd));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    AWG_STEP_SZ_VAL,        AWG_STEP_SZ_VAL_OFFSET,       oddSitesWaveformStuct.awgStepSz));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS,  AWG_NUM_POINTS_POINTS_OFFSET, oddSitesWaveformStuct.awgNumPoints));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  AWG_NUM_LOOPS_LOOPS,    AWG_NUM_LOOPS_LOOPS_OFFSET,   oddSitesWaveformStuct.awgNumLoops));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET,  oddSitesWaveformStuct.awgCsrNumLoopsEn},
                                                                                             {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0},
                                                                                             {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          oddSitesWaveformStuct.awgCsrType}}));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     oddSitesWaveformStuct.awgTrgTimer));
                VERBOSE_CHECK(checkRegister(pinsB, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_ARM,          AWG_CSR_ARM_OFFSET,           1},
                                                                                             {AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           1}}));
                // Stop the waveform on odd sites (waveforms on even sites should not be affected).
                VERBOSE(VI.StopWaveform(pinsB));
                VERBOSE(VI.Gate(pinsB, VI_GATE_OFF_LOZ));
                VERBOSE_CHECK(checkRegister(pinsA, AWG_CSR_REG_NAME,        AWG_CSR,        AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           0));

                // Even sites
                RunTime.SetActiveSites(evenSites);
                VERBOSE_CHECK(checkRegister(pinsB, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_ARM,          AWG_CSR_ARM_OFFSET,           1},
                                                                                             {AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           1}}));
                VERBOSE(VI.StopWaveform(pinsB));
                VERBOSE(VI.Gate(pinsB, VI_GATE_OFF_LOZ));

                RunTime.SetActiveSites(allSites);
                VERBOSE_CHECK(checkRegister(pinsA, AWG_CSR_REG_NAME,        AWG_CSR,        AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           0));
                VERBOSE(VI.DeleteAllWaveforms());
            }
        }

        subTestHeader("Extended Validation happens when PrepareWaveform is called but waveform status is changed");
        {
            RestoreExtendedValidation restoreExtendedValidation;
            setExtendedValidation(true);
            const PinML& testPins(pinsB);
            VI.Initialize(pins);

            subTestHeader("Change force type");
            {
                VERBOSE(VI.ForceV(testPins, 2, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 5)); // any of samples should within mvrange
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.ForceI(testPins, 0, 5e-6));
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));

                VERBOSE(VI.ForceI(testPins, 0, 5e-6));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3e-6, 2e-6, 2, VI_FORCE_I));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.ForceV(testPins, 2, 2.5));
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
            }

            subTestHeader("Change force range");
            {
                VERBOSE(VI.ForceV(testPins, 2, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 5)); // any of samples should within mvrange
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.ForceV(testPins, 2, 10));
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));

                VERBOSE(VI.ForceI(testPins, 0, 5e-6));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3e-6, 2e-6, 2, VI_FORCE_I));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.ForceI(testPins, 0, 50e-6));
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
            }

            subTestHeader("Change measure voltage range");
            {
                VERBOSE(VI.ForceV(testPins, 2, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 5, 2, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 5));
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                VERBOSE(VI.SetMeasureVRange(testPins, 2.5));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
            }

            subTestHeader("Change rails to cause power violation");
            {
                VERBOSE(VI.ForceV(testPins, 1.5, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 5, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 5)); // any of samples should within mvrange
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.SetRailsV(testPins, 0, 0));
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));

                VERBOSE(VI.SetMeasureVRange(testPins, 100));
                VERBOSE(VI.EnableAutomaticRails(testPins));
                VERBOSE(VI.ForceI(testPins, 0, 50e-3));
                VERBOSE(VI.DefineTriangleWaveform ("TriWaveform", testPins, -40e-3, 40e-3, 20, VI_FORCE_I));
                VERBOSE(VI.LoadWaveform("TriWaveform"));
                VERBOSE(VI.SelectWaveform("TriWaveform", testPins));
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.SetClampsV(testPins, 100, -45));
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.DeleteWaveform("TriWaveform"));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
                VERBOSE(VI.Force(testPins, VI_FORCE_I, 0, VI100_DEF_FORCE_IRANGE, VI100_DEF_MEASURE_VRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN, UTL_VOID));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
                VERBOSE(VI.ForceV(testPins, 0));
                VERBOSE(VI.SetMeasureVRange(testPins, VI100_DEF_MEASURE_VRANGE));
            }

            // FIXME: Do not touch this in MPS.
            // subTestHeader("Change waveform attributes");
            // {
            //     VERBOSE(VI.ForceV(testPins, 0, 5));
            //     VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
            //     VERBOSE(VI.LoadWaveform("RampWaveform"));
            //     VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
            //     VERBOSE(VI.PrepareWaveform());
            //     VERBOSE(VI.SetWaveformRange("RampWaveform", 10));
            //     VERBOSE(VI.Gate(testPins, VI_GATE_ON));
            //     NEGATIVE(VI.StartWaveform(testPins));
            //     VERBOSE(VI.DeleteWaveform("RampWaveform"));
            //     VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));

            //     VERBOSE(VI.ForceV(testPins, 0, 5));
            //     VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
            //     VERBOSE(VI.LoadWaveform("RampWaveform"));
            //     VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
            //     VERBOSE(VI.PrepareWaveform());
            //     VERBOSE(VI.SetWaveformSampleRate("RampWaveform", 400000));
            //     VERBOSE(VI.Gate(testPins, VI_GATE_ON));
            //     NEGATIVE(VI.StartWaveform(testPins));
            //     VERBOSE(VI.DeleteWaveform("RampWaveform"));
            //     VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));

            //     VERBOSE(VI.ForceV(testPins, 0, 5));
            //     VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
            //     VERBOSE(VI.LoadWaveform("RampWaveform"));
            //     VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
            //     VERBOSE(VI.PrepareWaveform());
            //     VERBOSE(VI.SetWaveformLoopCount("RampWaveform", 10));
            //     VERBOSE(VI.Gate(testPins, VI_GATE_ON));
            //     NEGATIVE(VI.StartWaveform(testPins));
            //     VERBOSE(VI.DeleteWaveform("RampWaveform"));
            //     VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
            // }
        }

        subTestHeader("Extended validation test of VI.GetWaveformRange() and VI.GetWaveformSampleRate() with A and B pins");
        {
            const PinML& testPins(pinsA+pinsB);
            const VIForceTypeS forceType(VI_FORCE_V);
            const double forceValue(2.0);
            const double forceRange(2.5);
            const double startValue(1.0);
            const double stopOrPeakValue(-1.0);
            const unsigned wfSamples(2);
            const double wfSampleRate(500000);
            const unsigned wfLoopCount(0);
            VERBOSE(VI.ForceV(testPins, forceValue, forceRange));
            VERBOSE(VI.DefineRampWaveform ("Waveform", testPins, startValue, stopOrPeakValue, wfSamples, forceType));
            VERBOSE(VI.SetWaveformRange("Waveform", forceRange));
            VERBOSE(VI.SetWaveformSampleRate("Waveform", wfSampleRate));
            VERBOSE(VI.SetWaveformLoopCount("Waveform", wfLoopCount));
            VERBOSE(VI.LoadWaveform("Waveform"));
            VERBOSE(VI.SelectWaveform("Waveform", testPins));

            RestoreExtendedValidation restoreExtendedValidation;
            setExtendedValidation(true);
            // Wrapped in NEGATIVE to assist in debugging where the warning is issued.
            NEGATIVE(VI.GetWaveformRange("Waveform", testPins));
            NEGATIVE(VI.GetWaveformSampleRate("Waveform", testPins));
            VERBOSE(VI.DeleteWaveform("Waveform"));
        }

        subTestHeader("VI.LoadWaveform() - Negative tests");
        {
            const PinML& testPins(pinsA);
            VI.Initialize(pins);
            subTestHeader("VI100 constraints violation");
            {
                VERBOSE(VI.ForceV(testPins, 0, 100));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, Higher(VI100_MAX_FORCEV), 2.5, 2, VI_FORCE_V));
                NEGATIVE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                VERBOSE(VI.ForceV(testPins, 1.5, 100));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 2.5, Lower(VI100_MIN_FORCEV), 2, VI_FORCE_V));
                NEGATIVE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                constexpr double vi100MaxGangedForceI(VI100_MAX_FORCEI * 4);
                constexpr double vi100MinGangedForceI(VI100_MIN_FORCEI * 4);
                VERBOSE(VI.ForceI(testPins, 0, 500e-3));
                VERBOSE(VI.DefineTriangleWaveform ("TriWaveform", testPins, Higher(vi100MaxGangedForceI), 2e-6, 2, VI_FORCE_I));
                NEGATIVE(VI.LoadWaveform("TriWaveform"));
                VERBOSE(VI.DeleteWaveform("TriWaveform"));

                VERBOSE(VI.ForceV(testPins, 0, 500e-3));
                VERBOSE(VI.DefineTriangleWaveform ("TriWaveform", testPins, 2e-6, Lower(vi100MinGangedForceI), 2, VI_FORCE_I));
                NEGATIVE(VI.LoadWaveform("TriWaveform"));
                VERBOSE(VI.DeleteWaveform("TriWaveform"));
            }

            subTestHeader("Waveform definition violation");
            {
                // StartLevel is equal to Stop/PeakLevel
                VERBOSE(VI.ForceV(testPins, 2, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 2.5, 2.5, 2, VI_FORCE_V));
                NEGATIVE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                // WaveformRange is less than StartLevel or StopLevel
                VERBOSE(VI.ForceV(testPins, 2, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, -2.75, 2, VI_FORCE_V));
                VERBOSE(VI.SetWaveformRange("RampWaveform", 2.5));
                NEGATIVE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                // Triangle waveform uses odd number of samples
                VERBOSE(VI.ForceI(testPins, 0, 5e-6));
                NEGATIVE(VI.DefineTriangleWaveform ("TriWaveform", testPins, 1e-6, -1e-6, 3, VI_FORCE_I));
            }
        }

        subTestHeader("VI.PrepareWaveform() - Negative tests");
        {
            const PinML& testPins(pinsB);
            VI.Initialize(pins);

            subTestHeader("Channel setup status violations");
            {
                // forceType
                VERBOSE(VI.ForceI(testPins, 0, 5e-6));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                VERBOSE(VI.ForceV(testPins, 0, 2.5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3e-6, 2e-6, 2, VI_FORCE_I));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                // forceRange
                VERBOSE(VI.ForceV(testPins, 2, 2.5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 20, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 5)); // any of samples should within mvrange
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                VERBOSE(VI.ForceV(testPins, 2, 2.5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 2, -3, 20, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                VERBOSE(VI.ForceI(testPins, 0, 5e-6));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 8e-6, 2e-6, 20, VI_FORCE_I));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                VERBOSE(VI.ForceI(testPins, 0, 5e-6));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 2e-6, -8e-6, 20, VI_FORCE_I));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                // WaveformRange is not equal to ForceRange
                VERBOSE(VI.ForceV(testPins, 2, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SetWaveformRange("RampWaveform", 10));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 5)); // any of samples should within mvrange
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                // Waveform samples out of mvrange
                VERBOSE(VI.SetMeasureVRange(testPins, 1.25));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 20, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                // Pintype constraint violations
                // It is in the PintestFixture loop.
            }

            subTestHeader("Power compliance violations");
            {
                // Expert rails mode
                VERBOSE(VI.ForceV(testPins, 0, 5));
                VERBOSE(VI.SetRailsV(testPins, 2, -2));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, -5, -4, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 5)); // any of samples should within mvrange
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                VERBOSE(VI.SetClampsV(testPins, 0, 0));
                VERBOSE(VI.ForceI(testPins, 0, 500e-3));
                VERBOSE(VI.SetRailsV(testPins, 5, -5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 500e-3, 400e-3, 2, VI_FORCE_I));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                // Automatic rails mode
                VERBOSE(VI.SetRailsV(testPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
                VERBOSE(VI.EnableAutomaticRails(testPins));
                VERBOSE(VI.ForceV(testPins, 0, 5));
                VERBOSE(VI.SetClampsI(testPins, 500e-3, -500e-3));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, -5, -4, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 5)); // any of samples should within mvrange
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                VERBOSE(VI.SetClampsI(testPins, 0, 0));
                VERBOSE(VI.ForceV(testPins, 3, 5));
                VERBOSE(VI.ForceI(testPins, 0, 500e-3));
                VERBOSE(VI.SetClampsV(testPins, 5, -5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 500e-3, 400e-3, 2, VI_FORCE_I));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
                VERBOSE(VI.ForceV(testPins, 0));
                VERBOSE(VI.SetRailsV(testPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
            }

            subTestHeader("Waveform violations");
            {
                // The gap of start and stop/peak level less than 1 LSB"
                double gap(10000*AWG_STEP_SZ_VAL_LSB_arr[0]); // 1 AWG_START/STOP LSB = 65536*AWG_STEP LSB
                VERBOSE(VI.ForceV(testPins, 0, 2.5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 2, 2+gap, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 2.5)); // any of samples should within mvrange
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                // Waveform step size exceeds the max value of AWG_STEP_SZ
                VERBOSE(VI.ForceV(testPins, 0, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 5, -5, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 5)); // any of samples should within mvrange
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                // Waveform step size is less than the min value of AWG_STEP_SZ
                gap = 60000*AWG_STEP_SZ_VAL_LSB_arr[LTXC::VI100_SUP_LIB::HwFVRangeInfo(5).Number];
                VERBOSE(VI.SetClampsV(testPins, 0, 0));
                VERBOSE(VI.ForceI(testPins, 0, 5e-6));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 4e-6, (4e-6)+gap, 2, VI_FORCE_I));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
            }

            subTestHeader("Waveform Status");
            {
                // Prepare an un-loaded waveform
                VERBOSE(VI.ForceV(testPins, 0, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                // Prepare an un-selected waveform
                PinML voidPins;
                VERBOSE(VI.ForceV(testPins, 0, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", voidPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                // Prepare an un-loaded and un-selected waveform
                VERBOSE(VI.ForceV(testPins, 0, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
                VERBOSE(VI.SelectWaveform("RampWaveform", voidPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
            }
        }

        subTestHeader("VI.StartWaveform() - Negative tests");
        {
            const PinML& testPins(pinsA);
            VI.Initialize(pins);

            subTestHeader("Start a waveform on VM mode pins or on gateoff pins");
            {
                VERBOSE(VI.ForceV(testPins, 2, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 5)); // any of samples should within mvrange
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_VM));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.Disconnect(testPins));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
            }

            subTestHeader("Start a non-prepared waveform");
            {
                VERBOSE(VI.ForceV(testPins, 2, 5));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                NEGATIVE(VI.StartWaveform(testPins));

                VERBOSE(VI.SetMeasureVRange(testPins, 5)); // any of samples should within mvrange
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));

                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V)); //Redefine
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));

                PinML testOddPins;
                PinML testEvenPins;
                for(int pinIndex(0); pinIndex < testPins.GetNumPins(); pinIndex++){
                    if(pinIndex%2 == 0) testOddPins += testPins[pinIndex];
                    else testEvenPins += testPins[pinIndex];
                }
                VERBOSE(VI.DefineRampWaveform ("RampWaveform", testPins, 3, 2, 2, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testOddPins)); // Only parts of pins are selected.
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
                VERBOSE(VI.DeleteWaveform("RampWaveform"));
            }
        }

        subTestHeader("Restore Defaults");
        {
            VI.DeleteAllWaveforms();
            VI.Initialize(pins);
        }
    }
}
#endif

#if TEST_TRIGGER_EVENT_BUS
//------------------------------------------------------------------------------
// Test ConnectSourceTrigger/DisconnectSourceTrigger APIs
// Test GetSourceTriggerConnectState/GetSourceTriggerSyncRef APIs
//------------------------------------------------------------------------------
TEST(TriggerEventBus)
{
    PrintTestName();
    std::stringstream ss;

    const VI_TRIGGER_TYPE triggerTypeTests[] = {VI_TRIGGER_START, VI_TRIGGER_STEP};

    UnitTestSetupObjects setupObjects("MySyncTable");
    if(!setupObjects.Valid()) {
        VERBOSE_TEXT(std::cout << "Aborting - Can't find valid SyncTable " << std::endl);
        return;
    }

    const StringS DEFAULT_SYNC_REF("");
    const StringS syncRefName("MySyncRef1");
    const StringS syncRefName2("MySyncRefMeasTrigger");
    const PinML trigpin("trigpin");
    SYS.ConnectSyncRef(trigpin, syncRefName);

    const int    GANG_FACTOR(GetGangFactor());

    const double maxV(GetGeneralDynamicGangingMaxV());
    const double maxI(GetGeneralDynamicGangingMaxI());

    {
        const PinML& pins (pinMainAB);
        const PinML& pinsA(pinMainA );
        const PinML& pinsB(pinMainB );
        const GangedSlaveResource rsrcSlave(pins, GANG_FACTOR);
        bool usingPortA(true); // alternate between port A and port B channels

        for (const auto& triggertype : triggerTypeTests) {
            const PinML& testPins(usingPortA ? pinsA : pinsB);
            usingPortA = !usingPortA; // Alternate between port A and port B

            ss.str(""); ss.clear();
            ss << "Connect Source Trigger Type:" << triggertype;
            subTestHeader(ss.str());

            VERBOSE(VI.ForceI(testPins, 0, 0.05));

            // ConnectSourceTrigger by choosing one selected site
            int numSites;
            const SITE *curSites = utl_Sites::GetActiveSites(numSites);
            Sites allSites(NO_SITES);
            for (int i = 0; i < numSites; ++i) {
                const SITE& site(curSites[i]);
                allSites += site;
            }

            Sites selSites(NO_SITES);
            Sites deselSites(allSites);
            const Sites savedSites(ActiveSites);
            for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
                SITE site(sItr.GetValue());
                selSites   = site;
                deselSites -= site;

                RunTime.SetActiveSites(selSites);
                const GangedSlaveResource rsrcSlave(pins, GANG_FACTOR);
                VERBOSE_TEXT(std::cout << "Site(s) " << selSites << " were selected for VI.ConnectSourceTrigger(). Verify the results." << std::endl);

                const double startLevel(0.01);
                const double stopLevel(-0.01);
                const unsigned int samples(2);
                const double samplerate(200000);

                const unsigned int expTRSrc(VI_TRIGGER_START == triggertype ? 1 : 2);
                const unsigned int expTRRun(0);
                const unsigned int expTRArm(0);

                VERBOSE(VI.ConnectSourceTrigger(testPins, triggertype, syncRefName));

                VERBOSE(VI.DefineRampWaveform("RampWaveform", testPins, startLevel, stopLevel, samples, VI_FORCE_I));
                VERBOSE(VI.SetWaveformSampleRate("RampWaveform", samplerate));
                VERBOSE(VI.LoadWaveform("RampWaveform"));
                VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
                VERBOSE(VI.PrepareWaveform());

                IntM1D syncRefLineM1D(testPins.GetNumPins(), 0);
                VERBOSE(UTL_GetSyncRefDestinationLine(syncRefName, testPins, syncRefLineM1D));
                const unsigned syncRefLine(syncRefLineM1D[SITE_1][0]);

                VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, VI.GetSourceTriggerConnectState(pins, triggertype)));
                VERBOSE_CHECK(checkEqual(pins, syncRefName, VI.GetSourceTriggerSyncRef(pins, triggertype)));
                VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, {
                    { AWG_CSR_TR,       AWG_CSR_TR_OFFSET,      syncRefLine },
                    { AWG_CSR_TR_SRC,   AWG_CSR_TR_SRC_OFFSET,  expTRSrc },
                    { AWG_CSR_ARM,      AWG_CSR_ARM_OFFSET,     expTRArm },
                    { AWG_CSR_RUN,      AWG_CSR_RUN_OFFSET,     expTRRun }}));

                rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                    VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_CSR_REG_NAME, AWG_CSR, {
                        { AWG_CSR_TR,       AWG_CSR_TR_OFFSET,      syncRefLine },
                        { AWG_CSR_TR_SRC,   AWG_CSR_TR_SRC_OFFSET,  expTRSrc },
                        { AWG_CSR_ARM,      AWG_CSR_ARM_OFFSET,     expTRArm },
                        { AWG_CSR_RUN,      AWG_CSR_RUN_OFFSET,     expTRRun }}));
                });

                if (deselSites != NO_SITES) {
                    RunTime.SetActiveSites(deselSites);
                    const GangedSlaveResource deselRsrcSlave(pins, GANG_FACTOR);
                    VERBOSE_TEXT(std::cout << "Site(s) " << deselSites << " were not selected for VI.ConnectSourceTrigger()." << std::endl);

                    VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, triggertype)));
                    VERBOSE_CHECK(checkEqual(pins, DEFAULT_SYNC_REF, VI.GetSourceTriggerSyncRef(pins, triggertype)));
                    VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, {
                        { AWG_CSR_TR,       AWG_CSR_TR_OFFSET,      0 },
                        { AWG_CSR_TR_SRC,   AWG_CSR_TR_SRC_OFFSET,  0 },
                        { AWG_CSR_ARM,      AWG_CSR_ARM_OFFSET,     0 },
                        { AWG_CSR_RUN,      AWG_CSR_RUN_OFFSET,     0 }}));

                    deselRsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                        VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_CSR_REG_NAME, AWG_CSR, {
                            { AWG_CSR_TR,       AWG_CSR_TR_OFFSET,      0 },
                            { AWG_CSR_TR_SRC,   AWG_CSR_TR_SRC_OFFSET,  0 },
                            { AWG_CSR_ARM,      AWG_CSR_ARM_OFFSET,     0 },
                            { AWG_CSR_RUN,      AWG_CSR_RUN_OFFSET,     0 }}));
                    });
                    RunTime.SetActiveSites(selSites);
                }

                VERBOSE(VI.DeleteWaveform("RampWaveform"));
                VERBOSE(VI.DisconnectSourceTrigger(testPins, triggertype));
                VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, triggertype)));
                VERBOSE_CHECK(checkEqual(pins, DEFAULT_SYNC_REF, VI.GetSourceTriggerSyncRef(pins, triggertype)));
            }
            RunTime.SetActiveSites(allSites);
            VERBOSE(VI.Initialize(testPins));
        }

        subTestHeader("Changing SourceTrigger Type");
        {
            const PinML& testPins(pinsA);
            VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_START));
            VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_STEP));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP)));

            VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, syncRefName));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP)));

            VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_STEP, syncRefName));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP)));

            VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, syncRefName));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP)));

            VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_START));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START)));
        }

        subTestHeader("ConnectSourceTrigger after calling PrepareWaveform");
        {
            const PinML& testPins(pinsA);
            const double startLevel(0.01);
            const double stopLevel(-0.01);
            const unsigned int samples(2);
            const double samplerate(200000);

            const unsigned int expTRSrc(0);
            const unsigned int expTRRun(1);
            const unsigned int expTRArm(1);

            const GangedSlaveResource rsrcSlave(testPins, GANG_FACTOR);

            VERBOSE(VI.ForceI(testPins, 0, 0.05));
            VERBOSE(VI.Gate(testPins, VI_GATE_ON));
            VERBOSE(VI.DefineRampWaveform("RampWaveform2", testPins, startLevel, stopLevel, samples, VI_FORCE_I));
            VERBOSE(VI.SetWaveformSampleRate("RampWaveform2", samplerate));
            VERBOSE(VI.LoadWaveform("RampWaveform2"));
            VERBOSE(VI.SelectWaveform("RampWaveform2", testPins));
            // Prepare for CPU Trigger
            VERBOSE(VI.PrepareWaveform());

            // Wrapped in NEGATIVE to assist in debugging where the warning is issued.
            subTestHeader("Extended Validation happens if calling VI.ConnectSourceTrigger() after calling VI.PrepareWaveform() with ExtendedValidation enabled");

            RestoreExtendedValidation restoreExtendedValidation;
            setExtendedValidation(true);

            VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, syncRefName));
            NEGATIVE(VI.StartWaveform(testPins));

            VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_STEP, syncRefName));
            NEGATIVE(VI.StartWaveform(testPins));

            // Prepare for Step Trigger
            VERBOSE(VI.SelectWaveform("RampWaveform2", testPins));
            VERBOSE(VI.PrepareWaveform());

            VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, syncRefName));
            NEGATIVE(VI.StartWaveform(testPins));

            VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_STEP, syncRefName2));
            NEGATIVE(VI.StartWaveform(testPins));

            // Prepare for Start Trigger
            VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, syncRefName));
            VERBOSE(VI.SelectWaveform("RampWaveform2", testPins));
            VERBOSE(VI.PrepareWaveform());

            VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_STEP, syncRefName));
            NEGATIVE(VI.StartWaveform(testPins));

            VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, syncRefName2));
            NEGATIVE(VI.StartWaveform(testPins));

            VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_START));
            VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_STEP));

            subTestHeader("Ignore VI.ConnectSourceTrigger if calling VI.ConnectSourceTrigger after calling VI.PrepareWaveform without enabling ExtendedValidation");
            setExtendedValidation(false);
            VERBOSE(VI.SelectWaveform("RampWaveform2", testPins));
            VERBOSE(VI.PrepareWaveform());
            VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, syncRefName));
            VERBOSE(VI.StartWaveform(testPins));

            VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, {
                { AWG_CSR_TR_SRC,   AWG_CSR_TR_SRC_OFFSET,  expTRSrc },
                { AWG_CSR_ARM,      AWG_CSR_ARM_OFFSET,     expTRArm },
                { AWG_CSR_RUN,      AWG_CSR_RUN_OFFSET,     expTRRun }}));
            // Check slave resource, FIXME: need to handle siteless slave resource.
            rsrcSlave.ForEach([&] (SITE site, SitelessHwResource const& rsrcSlaveAll) {
                VERBOSE_CHECK(checkRsrcRegister(rsrcSlaveAll, AWG_CSR_REG_NAME, AWG_CSR, {
                    { AWG_CSR_TR_SRC,   AWG_CSR_TR_SRC_OFFSET,  expTRSrc },
                    { AWG_CSR_ARM,      AWG_CSR_ARM_OFFSET,     expTRArm },
                    { AWG_CSR_RUN,      AWG_CSR_RUN_OFFSET,     expTRRun }}));
            });

            VERBOSE(VI.StopWaveform(testPins));
            VERBOSE(VI.DeleteWaveform("RampWaveform2"));
            VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_START));
            VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
        }

        subTestHeader("Restore Defaults");
        {
            VERBOSE(VI.Initialize(pins));
        }
    }
}
#endif

#if TEST_WAVEFORM_GLITCH_PROTECT
//------------------------------------------------------------------------------
// TEST all functions will cause WaveformGlitchProtection errors.
//------------------------------------------------------------------------------
TEST(WaveformGlitchProtection)
{
    PrintTestName();

    UnitTestSetupObjects setupObjects("MySyncTable");
    if(!setupObjects.Valid()) {
        VERBOSE_TEXT(std::cout << "Aborting - Can't find valid SyncTable " << std::endl);
        return;
    }

    std::stringstream ss;
    const StringS syncRefName("MySyncRef1");
    const PinML trigpin("trigpin");
    SYS.ConnectSyncRef(trigpin, syncRefName);

    const double maxV(GetGeneralDynamicGangingMaxV());
    const double maxI(GetGeneralDynamicGangingMaxI());

    // for each non-ganged, static ganged, dynamic ganged pin group
    {
        const PinML&  pins        (pinMainAB);
        const PinML&  pinsA       (pinMainA );
        const PinML&  pinsB       (pinMainB );      
        const int     numPinsA    (pinsA.GetNumPins());
        const double& defClampVmax(VI100_DEF_CLAMPV_MAX                 );
        const double& defClampVmin(VI100_DEF_CLAMPV_MIN                 );
        const double  defClampImax(VI100_DEF_CLAMPI_MAX * gangFactor    );
        const double  defClampImin(VI100_DEF_CLAMPI_MIN * gangFactor    );
        const double& defMeasIRng (VI100_DEF_MEASURE_IRANGE * gangFactor);

        subTestHeader("Glitch Protection Test");
        {
            PinML targetedPins;
            PinML freePins;

            for (int i = 0; i < numPinsA; i += 2)
                targetedPins += pinsA[i];

            freePins = (pinsA - targetedPins);

            const utl_IPinML& iPins (UTL_GetInternalPinML(targetedPins)      );
            const Core::Resource& rsrcPins(iPins.GetFilteredTesterBusResource());

            //Prepare a started RampWaveform
            const double forceV(2.0);
            const double forceVRng(2.0);
            const double nonDefaultBandwidth(60e3);
            const double startLevel(2.0);
            const double stopLevel(0.5);
            const unsigned int samples(20);
            const double samplerate(20000);

            VERBOSE(VI.ForceV(targetedPins, forceV, forceVRng));
            VERBOSE(VI.SetBandwidth(targetedPins, nonDefaultBandwidth));

            VERBOSE(VI.DefineRampWaveform("RampWaveform", targetedPins, startLevel, stopLevel, samples, VI_FORCE_V));
            VERBOSE(VI.SetWaveformLoopCount("RampWaveform", 0));
            VERBOSE(VI.SetWaveformSampleRate("RampWaveform", samplerate));
            VERBOSE(VI.LoadWaveform("RampWaveform"));
            VERBOSE(VI.SelectWaveform("RampWaveform", targetedPins));
            VERBOSE(VI.PrepareWaveform());

            VERBOSE(VI.Gate(targetedPins, VI_GATE_ON));
            VERBOSE(VI.StartWaveform(targetedPins));

            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().SetBusyTimeUs(1000000000);
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().ResetBusyRsrcs(rsrcPins);
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().EnableBusy();

            const PinML testPins[] = {targetedPins, freePins};
            for (const PinML& test : testPins) {
                ss.str(""); ss.clear();
                ss << "waveform target pins:" << targetedPins << ", test pins:" << test;
                subTestHeader(ss.str());

                if (targetedPins == test) {
                    NEGATIVE(VI.LoadWaveform("RampWaveform"));
                    VERBOSE(VI.SelectWaveform("RampWaveform", test));
                    NEGATIVE(VI.PrepareWaveform());
                    NEGATIVE(VI.StartWaveform(test));
                    NEGATIVE(VI.DeleteAllWaveforms());

                    NEGATIVE(VI.ConnectSourceTrigger(test, VI_TRIGGER_START, syncRefName));
                    NEGATIVE(VI.Connect(test, VI_TO_DUT, VI_MODE_REMOTE));
                    NEGATIVE(VI.ConnectDZ(test, VI_MODE_REMOTE));
                    NEGATIVE(VI.Gate(test, VI_GATE_OFF_HIZ));
                    NEGATIVE(VI.SetMeasureIRange(test, 500e-3));
                    NEGATIVE(VI.StartMeasure(test, VI_MEASURE_I, VI_MEASURE_AVERAGE, 500e-3, 1, 300e-6));
                    NEGATIVE(VI.SetBandwidth(test, 160e3));
                    NEGATIVE(VI.SetBandwidthV(test, VI_COMP_MIN_RISE_TIME, VI100_DEF_COMPENSATION_VCLOAD));
                    NEGATIVE(VI.SetDefaultBandwidth(test));
                    NEGATIVE(VI.SetRailsV(test, 2.5, -2.5));
                    VERBOSE(VI.SetClampsV(test, 0.0, 0.0));
                    NEGATIVE(VI.SetClampsI(test, 0.0, 0.0));
                    NEGATIVE(VI.ForceV(test, 0.0));
                }
                else {
                    VERBOSE(VI.ConnectSourceTrigger(test, VI_TRIGGER_START, syncRefName));
                    VERBOSE(VI.Connect(test, VI_TO_DUT, VI_MODE_REMOTE));
                    VERBOSE(VI.ConnectDZ(test, VI_MODE_REMOTE));
                    VERBOSE(VI.Gate(test, VI_GATE_OFF_HIZ));
                    VERBOSE(VI.SetMeasureIRange(test, 500e-3));
                    VERBOSE(VI.StartMeasure(test, VI_MEASURE_I, VI_MEASURE_AVERAGE, 500e-3, 1, 300e-6));
                    VERBOSE(VI.SetBandwidth(test, 160e3));
                    VERBOSE(VI.SetBandwidthV(test, VI_COMP_MIN_RISE_TIME, VI100_DEF_COMPENSATION_VCLOAD));
                    VERBOSE(VI.SetDefaultBandwidth(test));
                    VERBOSE(VI.SetRailsV(test, 2.5, -2.5));
                    VERBOSE(VI.SetClampsV(test, 0.0, 0.0));
                    VERBOSE(VI.SetClampsI(test, 0.0, 0.0));
                    VERBOSE(VI.ForceV(test, 0.0));
                }
            }

            VERBOSE(VI.StopWaveform(targetedPins));
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().DisableBusy();
            // "RampWaveform" has been deleted by WaveformMgr when calling NEGATIVE(VI.DeleteAllWaveforms())
            // But at VI100 driver, this waveform reference becomes a dangling pointer
            // If calling VI.DeleteWaveform("RampWaveform") here, then error msg will pop out.
            // VERBOSE(VI.DeleteWaveform("RampWaveform"));
            VERBOSE(VI.Gate(targetedPins, VI_GATE_OFF_LOZ));
            VERBOSE(VI.SetBandwidth(targetedPins, VI100_DEF_BANDWIDTH));

            VERBOSE(VI.Initialize(freePins));

            //Prepare a started Triangle Waveform
            const double forceI(0.05);
            const double forceIRng(0.05);
            const double startILevel(0.045);
            const double stopILevel(-0.025);

            VERBOSE(VI.ForceI(targetedPins, forceI, forceIRng));
            VERBOSE(VI.ConnectSourceTrigger(targetedPins, VI_TRIGGER_START, syncRefName));
            VERBOSE(VI.Connect(targetedPins, VI_TO_DUT, VI_MODE_REMOTE));

            VERBOSE(VI.ConnectSourceTrigger(freePins, VI_TRIGGER_START, syncRefName));
            VERBOSE(VI.Connect(freePins, VI_TO_DUT, VI_MODE_REMOTE));

            VERBOSE(VI.DefineTriangleWaveform("TriangleWaveform", targetedPins, startILevel, stopILevel, samples, VI_FORCE_I));
            VERBOSE(VI.SetWaveformLoopCount("TriangleWaveform", 0));
            VERBOSE(VI.SetWaveformSampleRate("TriangleWaveform", samplerate));
            VERBOSE(VI.LoadWaveform("TriangleWaveform"));
            VERBOSE(VI.SelectWaveform("TriangleWaveform", targetedPins));
            VERBOSE(VI.PrepareWaveform());

            VERBOSE(VI.Gate(targetedPins, VI_GATE_ON));
            VERBOSE(VI.StartWaveform(targetedPins));

            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().EnableBusy();

            for (const PinML& test : testPins) {
                if (targetedPins == test) {
                    NEGATIVE(VI.DeleteWaveform("TriangleWaveform"));
                    NEGATIVE(VI.DisconnectSourceTrigger(test, VI_TRIGGER_START));
                    NEGATIVE(VI.Disconnect(test));
                    NEGATIVE(VI.SetClampsV(test, 5.0, -5.0));
                    VERBOSE(VI.SetClampsI(test, 0.005, -0.005));
                    NEGATIVE(VI.ForceI(test, 0.0));
                }
                else {
                    VERBOSE(VI.DisconnectSourceTrigger(test, VI_TRIGGER_START));
                    VERBOSE(VI.Disconnect(test));
                    VERBOSE(VI.SetClampsV(test, 5.0, -5.0));
                    VERBOSE(VI.SetClampsI(test, 0.005, -0.005));
                    VERBOSE(VI.ForceI(test, 0.0));
                }
            }
            VERBOSE(VI.StopWaveform(targetedPins));
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().DisableBusy();
            // "RampWaveform" has been deleted by WaveformMgr when calling NEGATIVE(VI.DeleteWaveform("TriangleWaveform"))
            // But at VI100 driver, this waveform reference becomes a dangling pointer
            // If calling VI.DeleteWaveform("TriangleWaveform") here, then error msg will pop out.
            // VERBOSE(VI.DeleteWaveform("TriangleWaveform"));
            VERBOSE(VI.Gate(targetedPins, VI_GATE_OFF_HIZ));
            VERBOSE(VI.DisconnectSourceTrigger(targetedPins, VI_TRIGGER_START));
            VERBOSE(VI.Disconnect(targetedPins));

            VERBOSE(VI.Initialize(freePins));

            // Call DefineRampWaveform with the same waveform name after Waveform is started
            VERBOSE(VI.ForceV(targetedPins, forceV, forceVRng));
            VERBOSE(VI.DefineRampWaveform("RampWaveform2", targetedPins, startLevel, stopLevel, samples, VI_FORCE_V));
            VERBOSE(VI.SetWaveformSampleRate("RampWaveform2", samplerate));
            VERBOSE(VI.LoadWaveform("RampWaveform2"));
            VERBOSE(VI.SelectWaveform("RampWaveform2", targetedPins));
            VERBOSE(VI.PrepareWaveform());

            VERBOSE(VI.Gate(targetedPins, VI_GATE_ON));
            VERBOSE(VI.StartWaveform(targetedPins));

            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().SetBusyTimeUs(1000000000);
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().ResetBusyRsrcs(rsrcPins);
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().EnableBusy();

            NEGATIVE(VI.DefineRampWaveform("RampWaveform2", targetedPins, -0.5, 0.5, 65536, VI_FORCE_I));

            VERBOSE(VI.StopWaveform(targetedPins));
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().DisableBusy();
            VERBOSE(VI.Gate(targetedPins, VI_GATE_OFF_LOZ));

            // Call DefineTriangleWaveform with the same waveform name after Waveform is started
            VERBOSE(VI.ForceI(targetedPins, forceI, forceIRng));
            VERBOSE(VI.DefineTriangleWaveform("TriangleWaveform2", targetedPins, startILevel, stopILevel, samples, VI_FORCE_I));
            VERBOSE(VI.SetWaveformSampleRate("TriangleWaveform2", samplerate));
            VERBOSE(VI.LoadWaveform("TriangleWaveform2"));
            VERBOSE(VI.SelectWaveform("TriangleWaveform2", targetedPins));
            VERBOSE(VI.PrepareWaveform());

            VERBOSE(VI.Gate(targetedPins, VI_GATE_ON));
            VERBOSE(VI.StartWaveform(targetedPins));

            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().SetBusyTimeUs(1000000000);
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().ResetBusyRsrcs(rsrcPins);
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().EnableBusy();

            NEGATIVE(VI.DefineTriangleWaveform("TriangleWaveform2", targetedPins, -5.0, 5.0, 65536, VI_FORCE_I));

            VERBOSE(VI.StopWaveform(targetedPins));
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().DisableBusy();
            VERBOSE(VI.Gate(targetedPins, VI_GATE_OFF_HIZ));
            VERBOSE(VI.Initialize(targetedPins));
        }

        subTestHeader("If AWG_BSY and no change to the property then no error occurs.");
        {
            const utl_IPinML& iPins (UTL_GetInternalPinML(pinsA)      );
            const Core::Resource& rsrcPins(iPins.GetFilteredTesterBusResource());

            //Prepare a started RampWaveform
            const double railsVMax(5.0);
            const double railsVMin(-5.0);
            const double forceV(5.0);
            const double forceVRng(5.0);
            const double startLevel(5.0);
            const double stopLevel(2.5);
            const unsigned int samples(4);
            const double samplerate(200000);

            VERBOSE(VI.SetRailsV(pinsA, railsVMax, railsVMin));
            VERBOSE(VI.ForceV(pinsA, forceV, forceVRng));

            VERBOSE(VI.DefineRampWaveform("RampWaveform", pinsA, startLevel, stopLevel, samples, VI_FORCE_V));
            VERBOSE(VI.SetWaveformLoopCount("RampWaveform", 0));
            VERBOSE(VI.SetWaveformSampleRate("RampWaveform", samplerate));
            VERBOSE(VI.LoadWaveform("RampWaveform"));
            VERBOSE(VI.SelectWaveform("RampWaveform", pinsA));
            VERBOSE(VI.PrepareWaveform());

            VERBOSE(VI.Gate(pinsA, VI_GATE_ON));
            VERBOSE(VI.StartWaveform(pinsA));

            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().SetBusyTimeUs(1000000000);
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().ResetBusyRsrcs(rsrcPins);
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().EnableBusy();

            //test the following APIs without property changes - no error report
            VERBOSE(VI.Disconnect(pinsA));
            VERBOSE(VI.DisconnectSourceTrigger(pinsA, VI_TRIGGER_START));
            VERBOSE(VI.SetMeasureIRange(pinsA, defMeasIRng));
            VERBOSE(VI.StartMeasure(pinsA, VI_MEASURE_I, VI_MEASURE_AVERAGE, defMeasIRng, 1, 300e-6));
            VERBOSE(VI.SetBandwidth(pinsA, VI100_DEF_BANDWIDTH));
            VERBOSE(VI.SetBandwidthV(pinsA, VI100_DEF_COMPENSATION_TYPE, VI100_DEF_COMPENSATION_VCLOAD));
            VERBOSE(VI.SetDefaultBandwidth(pinsA));
            VERBOSE(VI.SetRailsV(pinsA, railsVMax, railsVMin));
            VERBOSE(VI.SetClampsI(pinsA, defClampImax, defClampImin));

            VERBOSE(VI.StopWaveform(pinsA));
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().DisableBusy();
            VERBOSE(VI.DeleteWaveform("RampWaveform"));
            VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_LOZ));

            //Prepare a started Triangle Waveform
            const double forceI(0.005);
            const double forceIRng(0.005);
            const double startILevel(0.0045);
            const double stopILevel(-0.0025);

            VERBOSE(VI.ForceI(pinsA, forceI, forceIRng));
            VERBOSE(VI.ConnectSourceTrigger(pinsA, VI_TRIGGER_START, syncRefName));
            VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_REMOTE));
            VERBOSE(VI.ConnectDZ(pinsA, VI_MODE_REMOTE));

            VERBOSE(VI.DefineTriangleWaveform("TriangleWaveform", pinsA, startILevel, stopILevel, samples, VI_FORCE_I));
            VERBOSE(VI.SetWaveformLoopCount("TriangleWaveform", 0));
            VERBOSE(VI.SetWaveformSampleRate("TriangleWaveform", samplerate));
            VERBOSE(VI.LoadWaveform("TriangleWaveform"));
            VERBOSE(VI.SelectWaveform("TriangleWaveform", pinsA));
            VERBOSE(VI.PrepareWaveform());

            VERBOSE(VI.Gate(pinsA, VI_GATE_ON));
            VERBOSE(VI.StartWaveform(pinsA));

            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().EnableBusy();

            //test the following APIs without property changes - no error report
            VERBOSE(VI.ConnectSourceTrigger(pinsA, VI_TRIGGER_START, syncRefName));
            VERBOSE(VI.Connect(pinsA, VI_TO_DUT, VI_MODE_REMOTE));
            VERBOSE(VI.ConnectDZ(pinsA, VI_MODE_REMOTE));

            VERBOSE(VI.StopWaveform(pinsA));
            LTXC::VI100_SUP_LIB::FakeBusy<LTXC::VI100_SUP_LIB::FakeBusyType::AWG_BSY>::GetInstance().DisableBusy();
            VERBOSE(VI.DeleteWaveform("TriangleWaveform"));
            VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_HIZ));
            VERBOSE(VI.DisconnectSourceTrigger(pinsA, VI_TRIGGER_START));
            VERBOSE(VI.Disconnect(pinsA));
        }

        subTestHeader("Restore Defaults");
        {
            VERBOSE(VI.Initialize(pins));
        }
    }
}
#endif

#if TEST_ARBITRARY_SINE_WAVEFORM
//------------------------------------------------------------------------------
// TEST Arbitrary and Sine Waveform API
//------------------------------------------------------------------------------
TEST(ArbitrarySineWaveform)
{
    PrintTestName();

    std::stringstream ss;

    typedef ArbitraryWaveform::WFData WFData;
    constexpr double PI(M_PI);

    auto genDataS1D = [] (double start, double end, unsigned size, int gangFactor = 1) -> WFData {
        FloatS1D wfData(size);
        start *= gangFactor;
        end *= gangFactor;
        const double minVal(std::min(start, end));
        const double maxVal(std::max(start, end));

        const double step = (end - start) / (size - 1);
        double val = start;
        for (unsigned i(0); i < size; ++i) {
            wfData[i] = val;
            val += step;
        }
        return WFData{wfData, minVal, maxVal, size};
    };

    subTestHeader("Tests only run on the main pin group");
    {
        // only run on main testing quadrant
        PinML const& pins (pinMainAB);
        PinML const& pinsA(pinMainA );
        PinML const& pinsB(pinMainB );
        const std::vector<PinML> pinsBankA(GetPinsBanks(pinsA, gangFactor));
        const std::vector<PinML> pinsBankB(GetPinsBanks(pinsB, gangFactor));
        PinML const& pinsBank1A(pinsBankA[0]);
        PinML const& pinsBank8B(pinsBankB[7]);

        VI.Initialize(pins);
        const FloatM1D defClampVmax = VI.GetClampVmax(pins);
        const FloatM1D defClampVmin = VI.GetClampVmin(pins);
        const FloatM1D defClampImax = VI.GetClampImax(pins);
        const FloatM1D defClampImin = VI.GetClampImin(pins);

        subTestHeader("Negative tests - Validate waveform range fail");
        {
            const PinML& testPins(pinsB);
            WFData wfDataFVOverRange = genDataS1D(3, -2.75, 2);
            // WaveformRange is less than StartLevel or StopLevel
            VERBOSE(VI.ForceV(testPins, 2, 5));
            VERBOSE(VI.DefineWaveform ("ArbitraryWaveform", testPins, VI_FORCE_V));
            VERBOSE(VI.SetWaveformRange("ArbitraryWaveform", 2.5));
            NEGATIVE(VI.LoadWaveform("ArbitraryWaveform", wfDataFVOverRange.valS1D));
            VERBOSE(VI.DeleteWaveform("ArbitraryWaveform"));

            VERBOSE(VI.ForceI(testPins, 0, 50e-3));
            VERBOSE(VI.DefineSineWaveform ("SineWaveform", testPins, 40e-3, 0, 10, 0, 20, VI_FORCE_I));
            VERBOSE(VI.SetWaveformRange("SineWaveform", 5e-3));
            NEGATIVE(VI.LoadWaveform("SineWaveform"));
            VERBOSE(VI.DeleteWaveform("SineWaveform"));
        }

        subTestHeader("Negative tests - Samples out of limitation");
        {
            const PinML& testPins(pinsB);
            WFData wfDataFV = genDataS1D(80, -40, VI100_MAX_WAVEFORM_MEM_SIZE+1);
            VERBOSE(VI.DefineWaveform ("ArbitraryWaveform", testPins, VI_FORCE_V));
            NEGATIVE(VI.LoadWaveform("ArbitraryWaveform", wfDataFV.valS1D));
            VERBOSE(VI.DeleteWaveform("ArbitraryWaveform"));
        }

        subTestHeader("Negative tests - Selection out of limitation");
        {
            const PinML& testPins(pinsB);
            WFData wfDataFV = genDataS1D(80, -40, 100);
            VERBOSE(VI.ForceV(testPins, 2, 100));
            VERBOSE(VI.DefineWaveform ("ArbitraryWaveform", testPins, VI_FORCE_V));
            VERBOSE(VI.LoadWaveform("ArbitraryWaveform", wfDataFV.valS1D));
            VERBOSE (VI.SelectWaveform("ArbitraryWaveform", testPins, 2, 99));
            VERBOSE(VI.SetMeasureVRange(testPins, 100)); // any of samples should within mvrange
            NEGATIVE(VI.PrepareWaveform());
            VERBOSE(VI.DeleteWaveform("ArbitraryWaveform"));
        }

        subTestHeader("Negative tests - Samples out of limitation for complex cases");
        {
            const PinML& testSeg1Pins(pinsBank1A);
            const PinML& testSeg2Pins(pinsBank8B);
            const PinML& testSegAllPins(testSeg1Pins+testSeg2Pins);

            WFData wfDataArbWf6M_segAll = genDataS1D(-10, 45, 6*1024*1024);
            WFData wfDataArbWf1M_seg1_OutOfMem = genDataS1D(-10, 45, 1*1024*1024);
            WFData wfDataArbWf0p5M_seg2_lastWf = genDataS1D(-10, 45, 0.5*1024*1024);
            WFData wfDataArbWf1M_seg1_NewLastWf = genDataS1D(-10, 45, 1*1024*1024);
            WFData wfDataArbWf1M_seg2_OutOfMem = genDataS1D(-10, 45, 1*1024*1024);
            WFData wfDataArbWf1M_segAll_AfterDeleteAll = genDataS1D(-10, 45, 1*1024*1024);

            VERBOSE(VI.ForceV(testSegAllPins, 0, 100));
            VERBOSE(VI.DefineWaveform("arbWf6M_segAll", testSegAllPins));
            VERBOSE(VI.LoadWaveform("arbWf6M_segAll", wfDataArbWf6M_segAll.valS1D));
            VERBOSE(VI.DefineSineWaveform("sineWf1p5M_segAll_seg1LastWf", testSegAllPins, 30, 0, 0.3, 0, 1.5*1024*1024));
            VERBOSE(VI.SetWaveformSampleRate("sineWf1p5M_segAll_seg1LastWf", 0.3*1.5*1024*1024));
            VERBOSE(VI.LoadWaveform("sineWf1p5M_segAll_seg1LastWf"));
            VERBOSE(VI.DefineWaveform("arbWf1M_seg1_OutOfMem", testSeg1Pins));
            NEGATIVE(VI.LoadWaveform("arbWf1M_seg1_OutOfMem", wfDataArbWf1M_seg1_OutOfMem.valS1D));
            VERBOSE(VI.DefineWaveform("arbWf0p5M_seg2_lastWf", testSeg2Pins));
            VERBOSE(VI.LoadWaveform("arbWf0p5M_seg2_lastWf", wfDataArbWf0p5M_seg2_lastWf.valS1D));

            VERBOSE(VI.DeleteWaveform("arbWf6M_segAll"));
            VERBOSE(VI.DefineSineWaveform("sineWf1M_segAll_OutOfMem", testSegAllPins, 5, 0, 0.2, 0, 1*1024*1024));
            VERBOSE(VI.SetWaveformSampleRate("sineWf1M_segAll_OutOfMem", 0.2*1*1024*1024));
            NEGATIVE(VI.LoadWaveform("sineWf1M_segAll_OutOfMem"));

            VERBOSE(VI.DeleteWaveform("sineWf1p5M_segAll_seg1LastWf"));
            VERBOSE(VI.DefineWaveform("arbWf1M_seg1_NewLastWf", testSeg1Pins));
            VERBOSE(VI.LoadWaveform("arbWf1M_seg1_NewLastWf", wfDataArbWf1M_seg1_NewLastWf.valS1D));
            VERBOSE(VI.DefineWaveform("arbWf1M_seg2_OutOfMem", testSeg2Pins));
            NEGATIVE(VI.LoadWaveform("arbWf1M_seg2_OutOfMem", wfDataArbWf1M_seg2_OutOfMem.valS1D));

            VERBOSE(VI.DeleteAllWaveforms());
            VERBOSE(VI.DefineWaveform("arbWf1M_segAll_AfterDeleteAll", testSegAllPins));
            VERBOSE(VI.LoadWaveform("arbWf1M_segAll_AfterDeleteAll", wfDataArbWf1M_segAll_AfterDeleteAll.valS1D));
            VERBOSE(VI.DeleteAllWaveforms());
        }

        {
            RestoreExtendedValidation restoreExtendedValidation;
            setExtendedValidation(true);
            subTestHeader("Extended Validation - Sine Waveform Sample Rate is not equal");
            {
                const PinML& testPins(pinsA);
                // The SampleRate is not the same with Sine Waveform Frequency * Samples result
                VERBOSE (VI.DefineSineWaveform("SineWaveform", testPins, 1, 0, 10, 0, 1024));
                VERBOSE (VI.LoadWaveform("SineWaveform"));
                VERBOSE (VI.SetWaveformSampleRate("SineWaveform", 10 * 1024 + 1));
                VERBOSE (VI.SelectWaveform("SineWaveform", testPins));
                NEGATIVE(VI.PrepareWaveform());
                VERBOSE (VI.DeleteWaveform("SineWaveform"));
            }

            subTestHeader("Extended Validation - Change rails to cause power violation after PrepareWaveform");
            {
                const PinML& testPins(pinsB);
                WFData wfDataFVOverRails = genDataS1D(3, 5, 2);

                VERBOSE(VI.ForceV(testPins, 1.5, 5));
                VERBOSE(VI.DefineWaveform ("ArbitraryWaveform", testPins, VI_FORCE_V));
                VERBOSE(VI.LoadWaveform("ArbitraryWaveform", wfDataFVOverRails.valS1D));
                VERBOSE(VI.SelectWaveform("ArbitraryWaveform", testPins));
                VERBOSE(VI.SetMeasureVRange(testPins, 5)); // any of samples should within mvrange
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.SetRailsV(testPins, 0, 0));
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.DeleteWaveform("ArbitraryWaveform"));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));

                VERBOSE(VI.SetMeasureVRange(testPins, 100));
                VERBOSE(VI.EnableAutomaticRails(testPins));
                VERBOSE(VI.ForceI(testPins, 0, 50e-3));
                VERBOSE(VI.DefineSineWaveform ("SineWaveform", testPins, 40e-3, 0, 10, 0, 20, VI_FORCE_I));
                VERBOSE(VI.LoadWaveform("SineWaveform"));
                VERBOSE(VI.SelectWaveform("SineWaveform", testPins));
                VERBOSE(VI.PrepareWaveform());
                VERBOSE(VI.SetClampsV(testPins, 100, -45));
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                NEGATIVE(VI.StartWaveform(testPins));
                VERBOSE(VI.DeleteWaveform("SineWaveform"));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
                VERBOSE(VI.Force(testPins, VI_FORCE_I, 0, VI100_DEF_FORCE_IRANGE, VI100_DEF_MEASURE_VRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN, UTL_VOID));
                VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
            }

            //restore to default
            subTestHeader("Restore Defaults");
            {
                VI.SetClampsV            (pins, 0, 0);
                VI.ForceI                (pins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE);
                VI.SetClampsI            (pins, defClampImax, defClampImin);
                VI.ForceV                (pins, VI100_DEF_FORCEV);
                VI.SetClampsV            (pins, defClampVmax, defClampVmin);
                VI.SetMeasureVRange      (pins, VI100_DEF_MEASURE_VRANGE);
                VI.SetRailsV             (pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
                VI.EnableAutomaticRails  (pins);
            }
        }
    }

    const int    GANG_FACTOR(GetGangFactor());

    WFData wfDataFV1 = genDataS1D(0, 2.5, 2);
    WFData wfDataFV2 = genDataS1D(5, -4.5, 50);
    WFData wfDataFV3 = genDataS1D(-9, 9, 100);
    WFData wfDataFV4 = genDataS1D(2, 24, 200);
    WFData wfDataFV5 = genDataS1D(-45, 49.5, 1000);
    WFData wfDataFV6 = genDataS1D(-20, 80, VI100_MAX_WAVEFORM_MEM_SIZE);
    WFData wfDataFI1 = genDataS1D(-400e-9, 400e-9, 2, GANG_FACTOR);
    WFData wfDataFI2 = genDataS1D(0, 4e-6, 50, GANG_FACTOR);
    WFData wfDataFI3 = genDataS1D(25e-6, -25e-6, 100, GANG_FACTOR);
    WFData wfDataFI4 = genDataS1D(100e-6, 300e-6, 200, GANG_FACTOR);
    WFData wfDataFI5 = genDataS1D(-2e-3, 5e-3, 1000, GANG_FACTOR);
    WFData wfDataFI6 = genDataS1D(-20e-3, 20e-3, 2000, GANG_FACTOR);
    WFData wfDataFI7 = genDataS1D(-250e-3, 250e-3, 65536, GANG_FACTOR);

    std::vector<std::shared_ptr<WaveformStruct>> const testWaveforms = {
    /* ArbitraryWaveform                                            name, forceType , init_val,      data,  range, loopCount, sampleRate*/
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFV1", VI_FORCE_V,      2.5, wfDataFV1, VI100_DEF_WAVEFORM_RANGE, VI100_DEF_WAVEFORM_LOOP_COUNT, VI100_DEF_WAVEFORM_SAMPLE_RATE)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFV2", VI_FORCE_V,      5.0, wfDataFV2,    5.0,      1000,        400)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFV3", VI_FORCE_V,     10.0, wfDataFV3,   10.0,       100,     250000)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFV4", VI_FORCE_V,     25.0, wfDataFV4,   25.0,        10,     5.9604)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFV5", VI_FORCE_V,     50.0, wfDataFV5,   50.0,         5,      10000)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFV6", VI_FORCE_V,     90.0, wfDataFV6,  100.0,         1,      40000)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFI1", VI_FORCE_I,      0.0, wfDataFI1, 500e-9 * GANG_FACTOR,         0,          0)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFI2", VI_FORCE_I,      0.0, wfDataFI2,   5e-6 * GANG_FACTOR,      1000,       4000)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFI3", VI_FORCE_I,      0.0, wfDataFI3,  50e-6 * GANG_FACTOR,       100,     250000)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFI4", VI_FORCE_I,      0.0, wfDataFI4, 500e-6 * GANG_FACTOR,        10,     5.9604)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFI5", VI_FORCE_I,      0.0, wfDataFI5,   5e-3 * GANG_FACTOR,         5,      10000)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFI6", VI_FORCE_I,      0.0, wfDataFI6,  50e-3 * GANG_FACTOR,         2,      40000)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFI7", VI_FORCE_I,   200e-3, wfDataFI7, 500e-3 * GANG_FACTOR,         1,       2500)),
    /* SineWaveform                                        name,  forceType, init_val, amplitude,  offset, frequency, phase, samples, loopCount,  range*/
    std::make_shared<SineWaveform>(SineWaveform("TestSineWFFV1", VI_FORCE_V,      2.5,       1.5,       1,         2,     0,     256,         0,    2.5)),
    std::make_shared<SineWaveform>(SineWaveform("TestSineWFFV2", VI_FORCE_V,      4.5,       3.5,       0,        50,    PI,     512,         3,    5.0)),
    std::make_shared<SineWaveform>(SineWaveform("TestSineWFFI1", VI_FORCE_I,        0 * GANG_FACTOR,     20e-6 * GANG_FACTOR,   10e-6 * GANG_FACTOR,         2,     0,     256,         0, 500e-6 * GANG_FACTOR)),
    std::make_shared<SineWaveform>(SineWaveform("TestSineWFFI2", VI_FORCE_I,    20e-3 * GANG_FACTOR,     20e-3 * GANG_FACTOR,       0 * GANG_FACTOR,      2000,  PI/2,     128,         2,  50e-3 * GANG_FACTOR)),
    };

    WFData wfDataFV = genDataS1D(2.0, -2.0, 2);
    std::vector<std::shared_ptr<WaveformStruct>> const testWaveformsExpertRail = {
        std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("TestArbWFFV1", VI_FORCE_V, 2.0, wfDataFV, 10.0, 0, 500000)),
        std::make_shared<SineWaveform>(SineWaveform("TestSineWFFI1", VI_FORCE_I, 0, 200e-9 * GANG_FACTOR, 0, 20, 0, 256, 0, 500.0e-9* GANG_FACTOR)),
    };

    const double maxV(GetGeneralDynamicGangingMaxV());
    const double maxI(GetGeneralDynamicGangingMaxI());

    {
        const PinML&  pins        (pinMainAB                        );
        const PinML   pinsA       (pinMainA                         );
        const PinML   pinsB       (pinMainB                         );
        const int     numPins     (pins.GetNumPins()                );
        const int     numPinsA    (pinsA.GetNumPins()               );
        const int     numPinsB    (pinsB.GetNumPins()               );
        const double& forceVMax   (VI100_MAX_FORCEV                 );
        const double& forceVMin   (VI100_MIN_FORCEV                 );
        const double  forceIMax   (VI100_MAX_FORCEI * gangFactor    );
        const double  forceIMin   (VI100_MIN_FORCEI * gangFactor    );
        const double& defClampVmax(VI100_DEF_CLAMPV_MAX             );
        const double& defClampVmin(VI100_DEF_CLAMPV_MIN             );
        const double  defClampImax(VI100_DEF_CLAMPI_MAX * gangFactor);
        const double  defClampImin(VI100_DEF_CLAMPI_MIN * gangFactor);
        const RailsPower defaultRailsPower(0.0, 0.0);
        HybridAutoRailsPower previousRailsPower = defaultRailsPower;
        HybridAutoRailsPower currentRailsPower = defaultRailsPower;

        subTestHeader("Negative tests - The waveform violates pintype constraints would cause VI.PrepareWaveform() to report an error.");
        {
            const PinML& testPins(pinsB);

            WFData wfDataFVHigherConstraints = genDataS1D(-2.0, Higher(VI100_MAX_FORCEV), 2);
            WFData wfDataFILowerConstraints = genDataS1D(Lower(forceIMin), 2, 2);

            // higher than constraints for FV mode
            VERBOSE(VI.ForceV(testPins, 0, 100));
            VERBOSE(VI.DefineWaveform ("ArbitraryWaveform", testPins, VI_FORCE_V));
            NEGATIVE(VI.LoadWaveform("ArbitraryWaveform", wfDataFVHigherConstraints.valS1D));
            VERBOSE(VI.DeleteWaveform("ArbitraryWaveform"));

            // lower than constraints for FV mode
            VERBOSE(VI.ForceV(testPins, 0, 100));
            VERBOSE(VI.DefineSineWaveform("SineWaveform", testPins, Lower(VI100_MIN_FORCEV), 0, 2, 0, 10, VI_FORCE_V));
            NEGATIVE(VI.LoadWaveform("SineWaveform"));
            VERBOSE(VI.DeleteWaveform("SineWaveform"));

            // higher than constraints for FI mode
            VERBOSE(VI.SetClampsV(testPins, 1.25, -1.25));
            VERBOSE(VI.ForceI(testPins, 0, 500e-3));
            VERBOSE(VI.DefineSineWaveform ("SineWaveform", testPins, Higher(forceIMax), 0, 2, 0, 10, VI_FORCE_I));
            NEGATIVE(VI.LoadWaveform("SineWaveform"));
            VERBOSE(VI.DeleteWaveform("SineWaveform"));

            // lower than constrainsts for FI mode
            VERBOSE(VI.SetClampsV(testPins, 1.25, -1.25));
            VERBOSE(VI.ForceI(testPins, 0, 500e-3));
            VERBOSE(VI.DefineWaveform ("ArbitraryWaveform", testPins, VI_FORCE_I));
            NEGATIVE(VI.LoadWaveform("ArbitraryWaveform", wfDataFILowerConstraints.valS1D));
            VERBOSE(VI.DeleteWaveform("ArbitraryWaveform"));

            //restore to default
            VI.SetClampsV            (pins, 0, 0);
            VI.ForceI                (pins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE);
            VI.SetClampsI            (pins, defClampImax, defClampImin);
            VI.ForceV                (pins, VI100_DEF_FORCEV);
            VI.SetClampsV            (pins, defClampVmax, defClampVmin);
            VI.SetMeasureVRange      (pins, VI100_DEF_MEASURE_VRANGE);
            VI.SetRailsV             (pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
            VI.EnableAutomaticRails  (pins);
        }

        subTestHeader("Arbitrary/Sine Waveform in Automatic Rails Mode");
        {
            bool isPortA(true);
            bool isSkipSetup(true);
            for (auto const &test : testWaveforms) {
                const PinML& testPins(isPortA ? pinsA : pinsB);

                test->debug(testPins);

                if (test->getWFforceType() == VI_FORCE_V && forceVMax >= test->getWFRange() && forceVMax >= test->getWFMaxLevel() && forceVMin <= test->getWFMinLevel()) {
                    VERBOSE(VI.ForceV(testPins, test->getInitValue(), test->getWFRange()));
                }
                else if (test->getWFforceType() == VI_FORCE_I && forceIMax >= test->getWFRange() && forceIMax >= test->getWFMaxLevel() && forceIMin <= test->getWFMinLevel()) {
                    VERBOSE(VI.ForceI(testPins, test->getInitValue(), test->getWFRange()));
                }
                else {
                    VERBOSE_TEXT(std::cout << "Skipped because of the pintype constraint violations." << std::endl);
                    continue;
                }

                test->define(testPins);
                // set waveform range, sample rate, loop count
                if (!isSkipSetup) {
                    test->setup();
                }
                test->load();
                // check cache values for waveform samples, waveform type, waveform force type, waveform range, waveform loop count, waveform sample rate
                test->checkCache();
                test->select();
                test->prepare();

                // Rails Check
                if(test->getWFforceType() == VI_FORCE_V) {
                    currentRailsPower = HybridAutoRailsPower(HybridAutoRailsPower(HybridAutoRailsPower(previousRailsPower, test->getWFMaxLevel()), test->getWFMinLevel()), test->getInitValue());
                }
                else if(test->getWFforceType() == VI_FORCE_I) {
                    currentRailsPower = HybridAutoRailsPower(previousRailsPower, defClampVmax, defClampVmin);
                    if (test->getWFMaxLevel() > 0 || test->getWFMinLevel() > 0) currentRailsPower.TryToGetHigherPosCurrent(test->getWFRange(), defClampVmax, defClampVmin, GANG_FACTOR);
                    if (test->getWFMaxLevel() < 0 || test->getWFMinLevel() < 0) currentRailsPower.TryToGetLowerNegCurrent (test->getWFRange(), defClampVmax, defClampVmin, GANG_FACTOR);
                }
                previousRailsPower = currentRailsPower;
                const uint16_t railRefEn100(currentRailsPower.railVMax>45 ? 1 : 0);
                VERBOSE_CHECK(checkClose(testPins, currentRailsPower.railVMax,           VI.GetRailVmax(testPins), EPSILON));
                VERBOSE_CHECK(checkClose(testPins, currentRailsPower.railVMin,           VI.GetRailVmin(testPins), EPSILON));
                VERBOSE_CHECK(checkEqual(testPins, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testPins)));
                VERBOSE_CHECK(checkRegister(testPins, RAIL_REF_REG_NAME, RAIL_REF,{
                    {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac(currentRailsPower.railVMax)},
                    {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(currentRailsPower.railVMin)},
                    {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, railRefEn100},
                }));

                test->checkRegistersAfterPrepare();
                VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                test->start();
                VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_ARM,          AWG_CSR_ARM_OFFSET,           1},
                                                                                                {AWG_CSR_RUN,          AWG_CSR_RUN_OFFSET,           1}}));
                test->stop();
                VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME,        AWG_CSR,         AWG_CSR_RUN,           AWG_CSR_RUN_OFFSET,           0));
                test->deletewf();

                if (test->getWFforceType() == VI_FORCE_V) {
                    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
                }
                else if (test->getWFforceType() == VI_FORCE_I) {
                    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
                }
                isPortA = !isPortA;
                if (isSkipSetup) isSkipSetup = false;
            }
        }

        subTestHeader("Arbitrary/Sine Waveform in Expert Rails Mode");
        {
            double railsVmax;
            double railsVmin;
            uint16_t railRefEn100;
            bool isPortA(true);

            for (auto const &test : testWaveformsExpertRail) {
                const PinML& testPins(isPortA ? pinsA : pinsB);
                test->debug(testPins);

                if (test->getWFforceType() == VI_FORCE_V && forceVMax >= test->getWFRange() && forceVMax >= test->getWFMaxLevel() && forceVMin <= test->getWFMinLevel()) {
                    railsVmax = 3.0;
                    railsVmin = -3.0;
                    railRefEn100 = (railsVmax > 45) ? 1 : 0;
                    VERBOSE(VI.ForceV(testPins, test->getInitValue(), test->getWFRange()));
                    VERBOSE(VI.SetRailsV(testPins, railsVmax, railsVmin));
                }
                else if (test->getWFforceType() == VI_FORCE_I && forceIMax >= test->getWFRange() && forceIMax >= test->getWFMaxLevel() && forceIMin <= test->getWFMinLevel()) {
                    railsVmax = std::min(defClampVmax, 100.0);
                    railsVmin = std::max(defClampVmin, -1.0);
                    railRefEn100 = (railsVmax > 45) ? 1 : 0;
                    VERBOSE(VI.ForceI(testPins, test->getInitValue(), test->getWFRange()));
                    VERBOSE(VI.SetClampsV(testPins, railsVmax, railsVmin));
                    VERBOSE(VI.SetRailsV(testPins, railsVmax, railsVmin));
                }
                else {
                    VERBOSE_TEXT(std::cout << "Skipped because of the pintype constraint violations." << std::endl);
                    continue;
                }

                test->define(testPins);
                // set waveform range, sample rate, loop count
                test->setup();
                test->load();
                test->select();
                test->prepare();
                VERBOSE_CHECK(checkClose(testPins, railsVmax,                            VI.GetRailVmax(testPins), PRECISION));
                VERBOSE_CHECK(checkClose(testPins, railsVmin,                            VI.GetRailVmin(testPins), PRECISION));
                VERBOSE_CHECK(checkEqual(testPins, EnumS<VI_RAILS_MODE>(UTL_VOID_VALUE), VI.GetRailsMode(testPins)));
                VERBOSE_CHECK(checkRegister(testPins, RAIL_REF_REG_NAME, RAIL_REF,{
                    {RAIL_REF_POS,   RAIL_REF_POS_OFFSET,   GetRailPOSDac(railsVmax)},
                    {RAIL_REF_NEG,   RAIL_REF_NEG_OFFSET,   GetRailNEGDac(railsVmin)},
                    {RAIL_REF_EN100, RAIL_REF_EN100_OFFSET, railRefEn100},
                }));
                test->deletewf();
                VI.Initialize(testPins);
                isPortA = !isPortA;
            }
        }
    }
}
#endif