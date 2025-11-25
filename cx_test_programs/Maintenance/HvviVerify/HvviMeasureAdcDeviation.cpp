/*
 * Copyright (c) 2021
 * All Rights Reserved
 */

///////////////////////////////////////////////////////////////////////////////
/// \file    HvviMeasureAdcDeviation.cpp
/// \brief   The new diagnostic task is to capture the abnormal voltage deviation
///          of the parallel ADC(U431) (SPR177967)
///////////////////////////////////////////////////////////////////////////////

#include "TestExecApi.h"
#include "HvviVerify.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

///////////////////////////////////////////////////////////////////////////////
/// \Algorithm  Set OddCh vMeasRng=2.5V, EvenCh vMeasRng=100V. 
///             Force a vForceVal close to 2.4V. Measure V. Examine the right shift deviation.
///////////////////////////////////////////////////////////////////////////////

bool VerifyAdcDeviation (UINT slot)
{
    BOOL passFlag = TRUE;
    int  testID   = 0;
    char comment[512];
    int  startChannel = 1;
    int  lastChannel  = hvvi->ChannelCount(slot);
    int  numAverages  = 2048;
    
    const double bandWidth = 20.9 KHz;
    // force V close to the threshold(2.4V) to examine the right shift deviation
    const double vForceThreshold = 2.4;
    // iterate the adjacent vForce Value of the threshold(2.4V)
    const int    vForceValChkSize = 5;
    const double vForceValChkIntermal = 0.002; // Interval=2mV

    double vForceVal       = 0.0;
    double vMeasVal        = 0.0;
    double tolerance       = 0.0;
    double vMeasTolerance  = 0.0;
    double vForceTolerance = 0.0;
    HVVI_RANGES rangeIdx = HVVI_RANGE_100V;
    HVVI_RANGES rangeIdxLow  = HVVI_RANGE_2P5V;
    HVVI_RANGES rangeIdxHigh = HVVI_RANGE_100V;

    const char * testName = "hvvi_vrf: Measure Adc Deviation";
    tester->DLogTestTitle (testName);

    HvviConnectLocalGroundSense(slot, HVVI_RELAY_CLOSE);

    // iterate adjacent vForceVal of the threshold
    for (int j = -vForceValChkSize; j <=vForceValChkSize; ++j) // Iterate adjacent vForceVal of vForceThreshold.
    {
        // set BoardInit inside loop for stable measurement
        hvvi->BoardInit(slot);

        vForceVal = vForceThreshold + j*vForceValChkIntermal;
        // set I/V clamp, VMeaRng
        for (int i = startChannel; i <= lastChannel ; ++i)
        {
            // set percentage limit of the range
            hvvi->SetIClamps(slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
            hvvi->SetVClamps(slot, i, 30.0, -30.0, HVVI_RANGE_10V);

            // set each channel vMeaRng (measureSetup) before measure
            // therefore, when execute the first MeasureAverageVoltage of ch1,
            // the others channel with the right vMeasRange setup
            if (i % 2 == 0)
                rangeIdx   = rangeIdxHigh;
            else
                rangeIdx   = rangeIdxLow;

            hvvi->SetMeasure(slot, i, HVVI_MODE_VOLTAGE, rangeIdx);
            hvvi->MeasureSetup(slot, i, HVVI_INTERNAL, numAverages, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1, TRUE);
        }

        vForceTolerance = vForceVal * VVAL_SPEC + hvvi->RangeMaximum(HVVI_RANGE_2P5V) * VRANGE_SPEC;
        // force V (setVoltage), GateOn
        for (int i = startChannel; i <= lastChannel ; ++i)
        {
            hvvi->SetVoltage(slot, i, vForceVal, HVVI_RANGE_2P5V, bandWidth);
            hvvi->GateOn(slot, i);
        }
        // measure V
        for (int i = startChannel; i <= lastChannel ; ++i)
        {
            hvvi->WaitWithSlotWrite(1000 * 10, slot); // 10ms
            if (i % 2 == 0)
                rangeIdx   = rangeIdxHigh;
            else
                rangeIdx   = rangeIdxLow;

            vMeasTolerance = vForceVal * VVAL_SPEC + hvvi->RangeMaximum(rangeIdx) * VRANGE_SPEC;
            tolerance      = vForceTolerance + vMeasTolerance;

            vMeasVal = hvvi->MeasureAverageVoltage(slot, i, (HVVI_RANGES)rangeIdx, numAverages);

            testID = (j + vForceValChkSize) * 100 + ((i % 2 == 0)? 50: 0); // Even and  odd have own testID

            sprintf(comment,"Force %gV %s%s. Measure V. Show vMeas-vForce", vForceVal, GetRangeString((HVVI_RANGES)rangeIdx), "V");
            passFlag &= tester->DLog (testID, comment, vMeasVal-vForceVal, -tolerance, tolerance, U_V, 0, slot, i);
        }
        // force 0V, gate off
        for (int i = startChannel; i <= lastChannel ; ++i)
        {
            hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_2P5V, bandWidth);
            hvvi->GateOff(slot, i);
        }
    } // Iterate vForceVal
    hvvi->BoardInit(slot);

    return passFlag;
}
