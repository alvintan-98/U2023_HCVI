// *************************************************************************************
//  Module      : LINTimingTest.cpp
//  Description : LIN Timing test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2018.  All rights reserved.
// *************************************************************************************

#include "LINTimingTest.h"
#include <math.h>
#include <vector>
#include <set>

namespace {
    bool isNaN(double x)
    {
        return x != x;
    }
}

namespace AUTO {
    using namespace std;

    LINTimingTest::PinCompareLevel::PinCompareLevel() :
            high(NAN), mid(NAN), low(NAN)
    {
    }

    bool LINTimingTest::PinCompareLevel::canMerge(const LINTimingTest::PinCompareLevel& other) const
    {
        // 3 next lines: cannot merge is a level already used
        if (!isNaN(high) and !isNaN(other.high) and (high != other.high)) return false;
        if (!isNaN(mid) and !isNaN(other.mid) and (mid != other.mid)) return false;
        if (!isNaN(low) and !isNaN(other.low) and (low != other.low)) return false;

        // 6 next lines: cannot merge if it breaks high >= mid >= low rule
        if (!isNaN(mid) and !isNaN(other.high) and (mid > other.high)) return false;
        if (!isNaN(low) and !isNaN(other.high) and (low > other.high)) return false;

        if (!isNaN(high) and !isNaN(other.mid) and (high < other.mid)) return false;
        if (!isNaN(low) and !isNaN(other.mid) and (low > other.mid)) return false;

        if (!isNaN(high) and !isNaN(other.low) and (high < other.low)) return false;
        if (!isNaN(mid) and !isNaN(other.low) and (mid < other.low)) return false;

        return true;
    }

    void LINTimingTest::PinCompareLevel::merge(const LINTimingTest::PinCompareLevel& other)
    {
        if (isNaN(high)) high = other.high;
        if (isNaN(mid)) mid = other.mid;
        if (isNaN(low)) low = other.low;
    }

    LINTimingTest::PinLevel::PinLevel() :
            type(UNDEFINED), rise(), fall()
    {
    }

    void LINTimingTest::PinLevel::finalize()
    {
        // this routine replaces unused level values (initialized as NAN) with some
        // values that does not exceeds instrument range (min, max) without
        // breaking high >= mid >= low rule.

        if (isNaN(rise.high)) {
            if (!isNaN(rise.mid))
                rise.high = rise.mid;
            else if (!isNaN(rise.low))
                rise.high = rise.low;
            else
                rise.high = 0;
        }

        if (isNaN(rise.mid)) {
            if (!isNaN(rise.high))
                rise.mid = rise.high;
            else if (!isNaN(rise.low))
                rise.mid = rise.low;
            else
                rise.mid = 0;
        }

        if (isNaN(rise.low)) {
            if (!isNaN(rise.mid))
                rise.low = rise.mid;
            else if (!isNaN(rise.high))
                rise.mid = rise.high;
            else
                rise.mid = 0;
        }

        if (isNaN(fall.high)) {
            if (!isNaN(fall.mid))
                fall.high = fall.mid;
            else if (!isNaN(fall.low))
                fall.high = fall.low;
            else
                fall.high = 0;
        }

        if (isNaN(fall.mid)) {
            if (!isNaN(fall.high))
                fall.mid = fall.high;
            else if (!isNaN(fall.low))
                fall.mid = fall.low;
            else
                fall.mid = 0;
        }

        if (isNaN(fall.low)) {
            if (!isNaN(fall.mid))
                fall.low = fall.mid;
            else if (!isNaN(fall.high))
                fall.mid = fall.high;
            else
                fall.mid = 0;
        }
    }

    bool LINTimingTest::PinLevel::canMerge(const LINTimingTest::PinLevel& other) const
    {
        if ((type != UNDEFINED) and (other.type != UNDEFINED) and (type != other.type)) return false;
        if (rise.canMerge(other.rise) == false) return false;
        if (fall.canMerge(other.fall) == false) return false;
        return true;
    }

    void LINTimingTest::PinLevel::merge(const LINTimingTest::PinLevel& other)
    {
        if (type == UNDEFINED) type = other.type;
        rise.merge(other.rise);
        fall.merge(other.fall);
    }

    LINTimingTest::LevelSetup::LevelSetup() :
            txd(), rxd(), lin(), rows()
    {
    }

    void LINTimingTest::LevelSetup::finalize()
    {
        txd.finalize();
        rxd.finalize();
        lin.finalize();
    }

    bool LINTimingTest::LevelSetup::canMerge(const LINTimingTest::LevelSetup& other) const
    {
        return txd.canMerge(other.txd) and rxd.canMerge(other.rxd) and lin.canMerge(other.lin);
    }

    void LINTimingTest::LevelSetup::merge(const LINTimingTest::LevelSetup& other)
    {
        txd.merge(other.txd);
        rxd.merge(other.rxd);
        lin.merge(other.lin);
        rows.push_back(other.rows[0]);
    }

    void LINTimingTest::LevelSetupMgr::merge(const LINTimingTest::LevelSetup& rowLevelSetup)
    {
        int size = levelSetups.size();

        for (int no = 0; no < size; ++no) {
            LINTimingTest::LevelSetup& noLevel = levelSetups[no];
            if (noLevel.canMerge(rowLevelSetup)) {
                noLevel.merge(rowLevelSetup);
                return;
            }
        }
        levelSetups.push_back(rowLevelSetup);
    }

    void LINTimingTest::LevelSetupMgr::finalize()
    {
        for (vector<LINTimingTest::LevelSetup>::iterator it = levelSetups.begin(); it != levelSetups.end(); ++it) {
            it->finalize();
        }
    }

    // If you change the namespace on a local copy of this method
    // make sure you change the name inside TMFAMILY_CLASS() below to match.
    TMFAMILY_CLASS(AUTO::LINTimingTest);

    BoolM LINTimingTest::Initialize()
    {
        numRows = MeasureType.GetSize();

        usingTxd = false;
        usingRxd = false;
        usingLin = false;
        usingTref = false;

        for (int rowNo = 0; rowNo < numRows; ++rowNo) {
            if (RowEnable[rowNo]) {

                switch (MeasureType[rowNo])
                {
                    case T_TX_PDR:
                    case T_TX_PDF:
                    case T_TRANS_PDR:
                    case T_TRANS_PDF:
                        usingTxd = true;
                        usingLin = true;
                        break;

                    case T_RX_PDR:
                    case T_RX_PDF:
                        usingLin = true;
                        usingRxd = true;
                        break;

                    case DUTY_CYCLE:
                    case T_BUS_DOM:
                    case T_BUS_REC:
                    case T_BUS_RISE:
                    case T_BUS_FALL:
                    case SLEW_RATE_RISE:
                    case SLEW_RATE_FALL:
                    case T_SLOPE_RISE:
                    case T_SLOPE_FALL:
                        usingLin = true;
                        break;

                    case V_BUS_DOM:
                    case V_BUS_REC:
                    case V_BUS_SWING:
                        usingLin = true;
                        break;

                    default:
                        break;
                }
            }
        }

        userPins = PinML();
        if (TXD.Valid()) userPins += TXD;
        if (LIN.Valid()) userPins += LIN;
        if (RXD.Valid()) userPins += RXD;

        numPins = 0;
        usedPins = PinML();

        usingTref = TimeReference == INSTRUMENT_TIME_REF;
        usingTxd = usingTxd && TXD.Valid();

        if (usingTxd) {
            usedPins += TXD;
            numPins = max(numPins, TXD.GetNumPins());
        }

        if (usingRxd) {
            usedPins += RXD;
            numPins = max(numPins, RXD.GetNumPins());
        }

        if (usingLin) {
            usedPins += LIN;
            numPins = max(numPins, LIN.GetNumPins());
        }

        linPins = PinML();
        if (LIN.Valid()) linPins += LIN;

        levelSetupMgr.levelSetups.clear();

        usingVswing = false;

        for (int rowNo = 0; rowNo < numRows; ++rowNo) {
            if (RowEnable[rowNo]) {
                LINTimingTest::LevelSetup rowLevelSetup;

                switch (MeasureType[rowNo])
                {
                    case T_TX_PDR:
                        if (usingTxd) {
                            rowLevelSetup.txd.type = VOLTAGE;
                            rowLevelSetup.txd.rise.mid = FromLevel[rowNo];
                        }
                        if (ToLevel[rowNo].GetUnits() == "V") {
                            rowLevelSetup.lin.type = VOLTAGE;
                            rowLevelSetup.lin.rise.mid = ToLevel[rowNo];
                        }
                        else {
                            rowLevelSetup.lin.type = PERCENTAGE;
                            rowLevelSetup.lin.rise.mid = ToLevel[rowNo];
                            usingVswing = true;
                        }
                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case T_TX_PDF:
                        if (usingTxd) {
                            rowLevelSetup.txd.type = VOLTAGE;
                            rowLevelSetup.txd.fall.mid = FromLevel[rowNo];
                        }

                        if (ToLevel[rowNo].GetUnits() == "V") {
                            rowLevelSetup.lin.type = VOLTAGE;
                            rowLevelSetup.lin.fall.mid = ToLevel[rowNo];
                        }
                        else {
                            rowLevelSetup.lin.type = PERCENTAGE;
                            rowLevelSetup.lin.fall.mid = ToLevel[rowNo];
                            usingVswing = true;
                        }
                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case T_RX_PDR:
                        rowLevelSetup.lin.type = VOLTAGE;
                        rowLevelSetup.lin.rise.mid = FromLevel[rowNo];
                        rowLevelSetup.rxd.type = VOLTAGE;
                        rowLevelSetup.rxd.rise.mid = ToLevel[rowNo];

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case T_RX_PDF:
                        rowLevelSetup.lin.type = VOLTAGE;
                        rowLevelSetup.lin.fall.mid = FromLevel[rowNo];
                        rowLevelSetup.rxd.type = VOLTAGE;
                        rowLevelSetup.rxd.fall.mid = ToLevel[rowNo];

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case DUTY_CYCLE:
                        rowLevelSetup.lin.type = VOLTAGE;
                        rowLevelSetup.lin.rise.mid = FromLevel[rowNo];
                        rowLevelSetup.lin.fall.mid = ToLevel[rowNo];

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case T_BUS_DOM:
                        rowLevelSetup.lin.type = VOLTAGE;
                        rowLevelSetup.lin.fall.mid = FromLevel[rowNo];
                        rowLevelSetup.lin.rise.mid = ToLevel[rowNo];

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case T_BUS_REC:
                        rowLevelSetup.lin.type = VOLTAGE;
                        rowLevelSetup.lin.rise.mid = FromLevel[rowNo];
                        rowLevelSetup.lin.fall.mid = ToLevel[rowNo];

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case T_BUS_RISE:
                        if (ToLevel[rowNo].GetUnits() == "V") {
                            rowLevelSetup.lin.type = VOLTAGE;
                            rowLevelSetup.lin.rise.low = FromLevel[rowNo];
                            rowLevelSetup.lin.rise.high = ToLevel[rowNo];
                        }
                        else {
                            rowLevelSetup.lin.type = PERCENTAGE;
                            rowLevelSetup.lin.rise.low = FromLevel[rowNo];
                            rowLevelSetup.lin.rise.high = ToLevel[rowNo];
                            usingVswing = true;
                        }

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case SLEW_RATE_RISE:
                        if (ToLevel[rowNo].GetUnits() == "V") {
                            rowLevelSetup.lin.type = VOLTAGE;
                            rowLevelSetup.lin.rise.low = FromLevel[rowNo];
                            rowLevelSetup.lin.rise.high = ToLevel[rowNo];
                        }
                        else {
                            rowLevelSetup.lin.type = PERCENTAGE;
                            rowLevelSetup.lin.rise.low = FromLevel[rowNo];
                            rowLevelSetup.lin.rise.high = ToLevel[rowNo];
                            usingVswing = true;
                        }

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case T_BUS_FALL:
                        if (ToLevel[rowNo].GetUnits() == "V") {
                            rowLevelSetup.lin.type = VOLTAGE;
                            rowLevelSetup.lin.fall.high = FromLevel[rowNo];
                            rowLevelSetup.lin.fall.low = ToLevel[rowNo];
                        }
                        else {
                            rowLevelSetup.lin.type = PERCENTAGE;
                            rowLevelSetup.lin.fall.high = FromLevel[rowNo];
                            rowLevelSetup.lin.fall.low = ToLevel[rowNo];
                            usingVswing = true;
                        }

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case SLEW_RATE_FALL:
                        if (ToLevel[rowNo].GetUnits() == "V") {
                            rowLevelSetup.lin.type = VOLTAGE;
                            rowLevelSetup.lin.fall.high = FromLevel[rowNo];
                            rowLevelSetup.lin.fall.low = ToLevel[rowNo];
                        }
                        else {
                            rowLevelSetup.lin.type = PERCENTAGE;
                            rowLevelSetup.lin.fall.high = FromLevel[rowNo];
                            rowLevelSetup.lin.fall.low = ToLevel[rowNo];
                        }

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case T_TRANS_PDR:
                        if (usingTxd) {
                            rowLevelSetup.txd.type = VOLTAGE;
                            rowLevelSetup.txd.rise.mid = FromLevel[rowNo];
                        }
                        rowLevelSetup.lin.type = PERCENTAGE;
                        rowLevelSetup.lin.rise.low = 0.4;
                        rowLevelSetup.lin.rise.high = 0.6;
                        usingVswing = true;

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case T_TRANS_PDF:
                        if (usingTxd) {
                            rowLevelSetup.txd.type = VOLTAGE;
                            rowLevelSetup.txd.fall.mid = FromLevel[rowNo];
                        }
                        rowLevelSetup.lin.type = PERCENTAGE;
                        rowLevelSetup.lin.fall.high = 0.6;
                        rowLevelSetup.lin.fall.low = 0.4;
                        usingVswing = true;

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case T_SLOPE_RISE:
                        rowLevelSetup.lin.type = PERCENTAGE;
                        if (FromLevel[rowNo] == UTL_VOID)
                            rowLevelSetup.lin.rise.low = 0.4;
                        else
                            rowLevelSetup.lin.rise.low = FromLevel[rowNo];
                        if (ToLevel[rowNo] == UTL_VOID)
                            rowLevelSetup.lin.rise.high = 0.6;
                        else
                            rowLevelSetup.lin.rise.high = ToLevel[rowNo];
                        usingVswing = true;

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);

                        break;

                    case T_SLOPE_FALL:
                        rowLevelSetup.lin.type = PERCENTAGE;
                        if (FromLevel[rowNo] == UTL_VOID)
                            rowLevelSetup.lin.fall.high = 0.6;
                        else
                            rowLevelSetup.lin.fall.high = FromLevel[rowNo];
                        if (ToLevel[rowNo] == UTL_VOID)
                            rowLevelSetup.lin.fall.low = 0.4;
                        else
                            rowLevelSetup.lin.fall.low = ToLevel[rowNo];
                        usingVswing = true;

                        rowLevelSetup.rows.push_back(rowNo);
                        levelSetupMgr.merge(rowLevelSetup);
                        break;

                    case V_BUS_DOM:
                    case V_BUS_REC:
                    case V_BUS_SWING:
                        usingVswing = true;
                        break;

                    default:
                        break;
                }
            }
        }

        levelSetupMgr.finalize();
        measurePins.resize(numRows);

        for (int rowNo = 0; rowNo < numRows; ++rowNo) {

            switch (MeasureType[rowNo])
            {
                case T_TX_PDR:
                case T_TX_PDF:
                case DUTY_CYCLE:
                case T_BUS_DOM:
                case T_BUS_REC:
                case T_BUS_RISE:
                case T_BUS_FALL:
                case SLEW_RATE_RISE:
                case SLEW_RATE_FALL:
                case T_TRANS_PDR:
                case T_TRANS_PDF:
                case T_SLOPE_RISE:
                case T_SLOPE_FALL:
                case V_BUS_DOM:
                case V_BUS_REC:
                case V_BUS_SWING:
                    measurePins[rowNo] = LIN;
                    break;

                case T_RX_PDR:
                case T_RX_PDF:
                    measurePins[rowNo] = RXD;
                    break;

                default:
                    break;
            }
        }
        return true;
    }

    FloatM1D LINTimingTest::extrapolate(const FloatM1D y, const FloatM1D x1, const FloatM1D y1, const FloatM1D x2, const FloatM1D y2)
    {
        return x1 + (y - y1) / (y2 - y1) * (x2 - x1);
    }

    void LINTimingTest::ReadWaveformMinAndMax(const PinML& pins, FloatM1D& minVal, FloatM1D& maxVal)
    {
        FloatM2D samples;
        FloatS rate;
        uint32_t numPins = pins.GetNumPins();
        TMU.ReadMeasureWaveform(pins, rate, samples, FloatM2D(numPins, 1, 0));
        uint32_t numSamples = samples.GetSize(1);
        minVal = FloatM1D(numPins, 0);
        maxVal = FloatM1D(numPins, 0);

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
            SITE siteNo = it.GetValue();
            for (int pinNo = 0; pinNo < numPins; ++pinNo) {
                double maxValue = -1e32;
                double minValue = +1e32;
                double* pSamples;
                double *pEnd;

                samples[siteNo][pinNo].GetPointers(pSamples, pEnd);

                for (int sampleNo = 0; sampleNo < numSamples; sampleNo++) {
                    maxValue = max(maxValue, pSamples[sampleNo]);
                    minValue = min(minValue, pSamples[sampleNo]);
                }
                maxVal[siteNo][pinNo] = maxValue;
                minVal[siteNo][pinNo] = minValue;
            }
        }
    }

    TMResultM LINTimingTest::DoExecute(ArrayOfFloatM1D& measurement, bool run_time_characterization)
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result = TM_NOTEST;

        FloatS captureDuration;
        TMUWaveformTypeS waveformType;

        if (WaveformType == REPETITIVE) {
            captureDuration = 1.0 / SignalFrequency * numSamples;
            waveformType = TMU_WAVEFORM_REPETITIVE;
        }
        if (WaveformType == TMU_WAVEFORM_SINGLE_SHOT) {
            captureDuration = CaptureDuration;
            waveformType = TMU_WAVEFORM_SINGLE_SHOT;
        }

        FloatM1D invalidValue = TMU.GetInvalidMeasureValue(usedPins);
        TMU.SetInvalidMeasureValue(usedPins, NAN);

        int numSetups = levelSetupMgr.levelSetups.size();
        bool timeout = false;

        TMULevelStruct zeroLevel(userPins.GetNumPins(), 0, 0, 0);
        TMU.SetupWaveformMeasure(userPins, TMU_MEASURE_SE, zeroLevel, zeroLevel, captureDuration, Resolution, waveformType, numSamples);

        FloatM1D Vrec(numPins, 0);
        FloatM1D Vdom(numPins, 0);
        FloatM1D Vswing(numPins, 0);
        TMULevelStruct riseLevels;
        TMULevelStruct fallLevels;

        bool vSwingIsCalculated = false;

        for (int setupNo = 0; setupNo < numSetups; ++setupNo) {

            const LINTimingTest::LevelSetup& levelSetup = levelSetupMgr.levelSetups[setupNo];

            {
                const LINTimingTest::PinLevel& level = levelSetup.txd;
                if (level.type != UNDEFINED) {
                    TMULevelStruct riseLevel(numPins, level.rise.high, level.rise.mid, level.rise.low);
                    TMULevelStruct fallLevel(numPins, level.fall.high, level.fall.mid, level.fall.low);
                    TMU.SetupWaveformMeasure(TXD, TMU_MEASURE_SE, riseLevel, fallLevel, captureDuration, Resolution, waveformType, numSamples);
                }
            }

            {
                const LINTimingTest::PinLevel& level = levelSetup.rxd;
                if (level.type != UNDEFINED) {
                    TMULevelStruct riseLevel(numPins, level.rise.high, level.rise.mid, level.rise.low);
                    TMULevelStruct fallLevel(numPins, level.fall.high, level.fall.mid, level.fall.low);
                    TMU.SetupWaveformMeasure(RXD, TMU_MEASURE_SE, riseLevel, fallLevel, captureDuration, Resolution, waveformType, numSamples);
                }
            }

            {
                const LINTimingTest::PinLevel& level = levelSetup.lin;
                if (level.type == VOLTAGE) {
                    TMULevelStruct riseLevel(numPins, level.rise.high, level.rise.mid, level.rise.low);
                    TMULevelStruct fallLevel(numPins, level.fall.high, level.fall.mid, level.fall.low);
                    TMU.SetupWaveformMeasure(LIN, TMU_MEASURE_SE, riseLevel, fallLevel, captureDuration, Resolution, waveformType, numSamples);

                    riseLevels.Vol  = FloatM1D(numPins, level.rise.low);
                    riseLevels.Vmid = FloatM1D(numPins, level.rise.mid);
                    riseLevels.Voh  = FloatM1D(numPins, level.rise.high);

                    fallLevels.Vol  = FloatM1D(numPins, level.fall.low);
                    fallLevels.Vmid = FloatM1D(numPins, level.fall.mid);
                    fallLevels.Voh  = FloatM1D(numPins, level.fall.high);
                }
                else if (level.type == PERCENTAGE) {

                    riseLevels.Vol = Vswing * level.rise.low + Vdom;
                    riseLevels.Vmid = Vswing * level.rise.mid + Vdom;
                    riseLevels.Voh = Vswing * level.rise.high + Vdom;

                    fallLevels.Vol = Vswing * level.fall.low + Vdom;
                    fallLevels.Vmid = Vswing * level.fall.mid + Vdom;
                    fallLevels.Voh = Vswing * level.fall.high + Vdom;

                    TMU.SetupWaveformMeasure(LIN, TMU_MEASURE_SE, riseLevels, fallLevels, captureDuration, Resolution, waveformType, numSamples);
                }
            }

            if (setupNo == 0) {
                TMU.Start(userPins);
                if (MethodOfTest == SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER) {

                    if (CallToStartPattern.Valid()) {
                        if (CheckReturnType(CallToStartPattern, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                            local_result = CallToStartPattern.Execute().GetEnumM();
                            test_result = DLOG.AccumulateResults(test_result, local_result);
                        }
                        else
                            CallToStartPattern.Execute();
                    }
                    else
                        DIGITAL.StartPattern(TestPattern);
                }

                BoolM1D timeout_m1d = TMU.Wait(userPins);
                timeout = timeout_m1d.AnyEqual(true);
                if (timeout) {
                    local_result = TM_NOTEST;
                    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
                        SITE siteNo = it.GetValue();
                        for (int pinNo = 0; pinNo < userPins.GetNumPins(); ++pinNo) {
                            if (timeout_m1d[siteNo][pinNo]) {
                                local_result[siteNo] = TM_TIMEOUT;
                                break;
                            }
                        }
                    }
                    test_result = DLOG.AccumulateResults(test_result, local_result);  // Update test result with per site TIMEOUT result
                }

                if (MethodOfTest == SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER) {
                    if (CallToStopPattern.Valid()) {
                        if (CheckReturnType(CallToStopPattern, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                            local_result = CallToStopPattern.Execute().GetEnumM();
                            test_result = DLOG.AccumulateResults(test_result, local_result);
                        }
                        else
                            CallToStopPattern.Execute();
                    }
                    else
                        DIGITAL.AbortPattern();
                }
            }

            const LINTimingTest::PinLevel& level = levelSetupMgr.levelSetups[setupNo].lin;

            if (usingVswing and !vSwingIsCalculated) {

                ReadWaveformMinAndMax(LIN, Vdom, Vrec);
                Vswing = Vrec - Vdom;
                vSwingIsCalculated = true;

                if (level.type == PERCENTAGE) {

                    riseLevels.Vol = Vswing * level.rise.low + Vdom;
                    riseLevels.Vmid = Vswing * level.rise.mid + Vdom;
                    riseLevels.Voh = Vswing * level.rise.high + Vdom;

                    fallLevels.Vol = Vswing * level.fall.low + Vdom;
                    fallLevels.Vmid = Vswing * level.fall.mid + Vdom;
                    fallLevels.Voh = Vswing * level.fall.high + Vdom;

                    TMU.SetupWaveformMeasure(LIN, TMU_MEASURE_SE, riseLevels, fallLevels, captureDuration, Resolution, waveformType, numSamples);
                }
            }

            if (!timeout) {

                FloatM1D simValue(numPins, 0);
                FloatM1D result1(numPins, 0);
                FloatM1D result2(numPins, 0);
                FloatM1D t1(numPins, 0);
                FloatM1D t2(numPins, 0);
                FloatM1D Vtarget;

                for (vector<int>::const_iterator it = levelSetup.rows.begin(); it != levelSetup.rows.end(); ++it) {

                    int rowNo = *it;

                    if (usingTxd and !usingTref) {
                        switch (MeasureType[rowNo])
                        {
                            case T_TRANS_PDR:
                                if (ToLevel[rowNo] == UTL_VOID)
                                    Vtarget = Vdom;
                                else
                                    Vtarget = Vswing * ToLevel[rowNo] + Vdom;

                                TMU.ReadMeasureDelayAverage(TXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, t1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_HIGH, UTL_VOID, t2, simValue);
                                result2 = extrapolate(Vtarget, t1, riseLevels.Vol, t2, riseLevels.Voh);
                                measurement[rowNo] = result2 - result1 + txd2linDelay;
                                measurement[rowNo].SetUnits("s");
                                break;

                            case T_TX_PDR:
                                TMU.ReadMeasureDelayAverage(TXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + txd2linDelay;
                                measurement[rowNo].SetUnits("s");
                                break;

                            case T_TRANS_PDF:
                                if (ToLevel[rowNo] == UTL_VOID)
                                    Vtarget = Vrec;
                                else
                                    Vtarget = Vswing * ToLevel[rowNo] + Vdom;
                                TMU.ReadMeasureDelayAverage(TXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_HIGH, UTL_VOID, t1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, t2, simValue);
                                result2 = extrapolate(Vtarget, t1, fallLevels.Voh, t2, fallLevels.Vol);
                                measurement[rowNo] = result2 - result1 + txd2linDelay;
                                measurement[rowNo].SetUnits("s");
                                break;

                            case T_TX_PDF:
                                TMU.ReadMeasureDelayAverage(TXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + txd2linDelay;
                                measurement[rowNo].SetUnits("s");
                                break;

                            default:
                                break;
                        }
                    }

                    if (usingTxd and usingTref) {
                        switch (MeasureType[rowNo])
                        {
                            case T_TRANS_PDR:
                                if (ToLevel[rowNo] == UTL_VOID)
                                    Vtarget = Vdom;
                                else
                                    Vtarget = Vswing * ToLevel[rowNo] + Vdom;
                                TMU.ReadMeasureDelayAverage(TXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, result1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_OUTPUT, t1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_OUTPUT, t2, simValue);
                                result2 = extrapolate(Vtarget, t1, riseLevels.Vol, t2, riseLevels.Voh);
                                measurement[rowNo] = result2 - result1;
                                measurement[rowNo].SetUnits("s");
                                break;

                            case T_TX_PDR:
                                TMU.ReadMeasureDelayAverage(TXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, result1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2 - result1;
                                measurement[rowNo].SetUnits("s");
                                break;

                            case T_TRANS_PDF:
                                if (ToLevel[rowNo] == UTL_VOID)
                                    Vtarget = Vrec;
                                else
                                    Vtarget = Vswing * ToLevel[rowNo] + Vdom;
                                TMU.ReadMeasureDelayAverage(TXD, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, result1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_OUTPUT, t1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_OUTPUT, t2, simValue);
                                result2 = extrapolate(Vtarget, t1, fallLevels.Voh, t2, fallLevels.Vol);
                                measurement[rowNo] = result2 - result1;
                                measurement[rowNo].SetUnits("s");
                                break;

                            case T_TX_PDF:
                                TMU.ReadMeasureDelayAverage(TXD, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, result1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2 - result1;
                                measurement[rowNo].SetUnits("s");
                                break;

                            default:
                                break;
                        }
                    }

                    if (!usingTxd and usingTref) {
                        switch (MeasureType[rowNo])
                        {
                            case T_TRANS_PDR:
                                if (ToLevel[rowNo] == UTL_VOID)
                                    Vtarget = Vdom;
                                else
                                    Vtarget = Vswing * ToLevel[rowNo] + Vdom;
                                TMU.ReadMeasureDelayAverage(LIN, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_OUTPUT, t1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_OUTPUT, t2, simValue);
                                result2 = extrapolate(Vtarget, t1, riseLevels.Vol, t2, riseLevels.Voh);
                                measurement[rowNo] = result2;
                                measurement[rowNo].SetUnits("s");
                                break;

                            case T_TX_PDR:
                                TMU.ReadMeasureDelayAverage(LIN, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2;
                                measurement[rowNo].SetUnits("s");
                                break;

                            case T_TRANS_PDF:
                                if (ToLevel[rowNo] == UTL_VOID)
                                    Vtarget = Vrec;
                                else
                                    Vtarget = Vswing * ToLevel[rowNo] + Vdom;
                                TMU.ReadMeasureDelayAverage(LIN, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_OUTPUT, t1, simValue);
                                TMU.ReadMeasureDelayAverage(LIN, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_OUTPUT, t2, simValue);
                                result2 = extrapolate(Vtarget, t1, fallLevels.Voh, t2, fallLevels.Vol);
                                measurement[rowNo] = result2;
                                measurement[rowNo].SetUnits("s");
                                break;

                            case T_TX_PDF:
                                TMU.ReadMeasureDelayAverage(LIN, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2;
                                measurement[rowNo].SetUnits("s");
                                break;

                            default:
                                break;
                        }
                    }

                    if (!usingTref) {
                        switch (MeasureType[rowNo])
                        {
                            case T_RX_PDR:
                                TMU.ReadMeasureDelayAverage(LIN, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + lin2rxdDelay;
                                measurement[rowNo].SetUnits("s");
                                break;

                            case T_RX_PDF:
                                TMU.ReadMeasureDelayAverage(LIN, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + lin2rxdDelay;
                                measurement[rowNo].SetUnits("s");
                                break;

                            default:
                                break;
                        }
                    }

                    if (usingTref) {
                        switch (MeasureType[rowNo])
                        {
                            case T_RX_PDR:
                                TMU.ReadMeasureDelayAverage(LIN, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + lin2rxdDelay;
                                measurement[rowNo].SetUnits("s");
                                break;

                            case T_RX_PDF:
                                TMU.ReadMeasureDelayAverage(LIN, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + lin2rxdDelay;
                                measurement[rowNo].SetUnits("s");
                                break;

                            default:
                                break;
                        }
                    }

                    switch (MeasureType[rowNo])
                    {
                        case DUTY_CYCLE:
                            TMU.ReadMeasureDutyCycleAverage(LIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, result1, simValue);
                            measurement[rowNo] = result1 / 100;
                            measurement[rowNo].SetUnits("");
                            break;

                        case T_BUS_DOM:
                            TMU.ReadMeasurePulseWidthAverage(LIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_CMP_MID, result1, simValue);
                            measurement[rowNo] = result1;
                            measurement[rowNo].SetUnits("s");
                            break;

                        case T_BUS_REC:
                            TMU.ReadMeasurePulseWidthAverage(LIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_MID, result1, simValue);
                            measurement[rowNo] = result1;
                            measurement[rowNo].SetUnits("s");
                            break;

                        case T_BUS_RISE:
                            TMU.ReadMeasureRiseTimeAverage(LIN, TMU_CMP_LOW, TMU_CMP_HIGH, result1, simValue);
                            measurement[rowNo] = result1;
                            measurement[rowNo].SetUnits("s");
                            break;

                        case T_BUS_FALL:
                            TMU.ReadMeasureFallTimeAverage(LIN, TMU_CMP_HIGH, TMU_CMP_LOW, result1, simValue);
                            measurement[rowNo] = result1;
                            measurement[rowNo].SetUnits("s");
                            break;

                        case T_SLOPE_RISE:
                            TMU.ReadMeasureRiseTimeAverage(LIN, TMU_CMP_LOW, TMU_CMP_HIGH, result1, simValue);
                            measurement[rowNo] = Vswing / (riseLevels.Voh - riseLevels.Vol) * result1;
                            measurement[rowNo].SetUnits("s");
                            break;

                        case SLEW_RATE_RISE:
                            TMU.ReadMeasureRiseTimeAverage(LIN, TMU_CMP_LOW, TMU_CMP_HIGH, result1, simValue);
                            measurement[rowNo] = (riseLevels.Voh - riseLevels.Vol) / result1;
                            {
                                measurement[rowNo].SetUnits("");
                                if (PinMeasurementLimit[rowNo] != UTL_VOID) {
                                    StringS units = LimitStruct(PinMeasurementLimit[rowNo]).GetUnits();
                                    if (units == "V/ms")
                                        measurement[rowNo] *= 1e-3;
                                    else if (units == "V/us")
                                        measurement[rowNo] *= 1e-6;
                                    else if (units == "V/ns")
                                        measurement[rowNo] *= 1e-9;
                                    else if (units == "mV/us")
                                        measurement[rowNo] *= 1e-3;
                                    else if (units == "mV/ns")
                                        measurement[rowNo] *= 1e-6;
                                    else
                                        measurement[rowNo].SetUnits("V/s");
                                }
                                else
                                    measurement[rowNo].SetUnits("V/s");
                            }
                            break;

                        case T_SLOPE_FALL:
                            TMU.ReadMeasureFallTimeAverage(LIN, TMU_CMP_HIGH, TMU_CMP_LOW, result1, simValue);
                            measurement[rowNo] = Vswing / (fallLevels.Voh - fallLevels.Vol) * result1;
                            measurement[rowNo].SetUnits("s");
                            break;

                        case SLEW_RATE_FALL:
                            TMU.ReadMeasureFallTimeAverage(LIN, TMU_CMP_HIGH, TMU_CMP_LOW, result1, simValue);
                            measurement[rowNo] = (fallLevels.Voh - fallLevels.Vol) / result1;
                            {
                                measurement[rowNo].SetUnits("");
                                if (PinMeasurementLimit[rowNo] != UTL_VOID) {
                                    StringS units = LimitStruct(PinMeasurementLimit[rowNo]).GetUnits();
                                    if (units == "V/ms")
                                        measurement[rowNo] *= 1e-3;
                                    else if (units == "V/us")
                                        measurement[rowNo] *= 1e-6;
                                    else if (units == "V/ns")
                                        measurement[rowNo] *= 1e-9;
                                    else if (units == "mV/us")
                                        measurement[rowNo] *= 1e-3;
                                    else if (units == "mV/ns")
                                        measurement[rowNo] *= 1e-6;
                                    else
                                        measurement[rowNo].SetUnits("V/s");
                                }
                                else
                                    measurement[rowNo].SetUnits("V/s");
                            }
                            break;

                        default:
                            break;
                    }
                }
            }
        }

        for (int rowNo = 0; rowNo < numRows; ++rowNo) {

            if (RowEnable[rowNo]) {
                switch (MeasureType[rowNo])
                {
                    case V_BUS_DOM:
                        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
                            SITE siteNo = it.GetValue();
                            for (int pinNo = 0; pinNo < numPins; ++pinNo) {
                                measurement[rowNo][siteNo][pinNo] = Vdom[siteNo][pinNo];
                            }
                        }
                        measurement[rowNo].SetUnits("V");
                        break;

                    case V_BUS_REC:
                        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
                            SITE siteNo = it.GetValue();
                            for (int pinNo = 0; pinNo < numPins; ++pinNo) {
                                measurement[rowNo][siteNo][pinNo] = Vrec[siteNo][pinNo];
                            }
                        }
                        measurement[rowNo].SetUnits("V");
                        break;

                    case V_BUS_SWING:
                        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
                            SITE siteNo = it.GetValue();
                            for (int pinNo = 0; pinNo < numPins; ++pinNo) {
                                measurement[rowNo][siteNo][pinNo] = Vswing[siteNo][pinNo];
                            }
                        }
                        measurement[rowNo].SetUnits("V");
                        break;
                }
            }
        }

        if (WaveformType == REPETITIVE) {
            for (int rowNo = 0; rowNo < numRows; ++rowNo) {

                if (RowEnable[rowNo]) {
                    switch (MeasureType[rowNo])
                    {
                        case T_TX_PDR:
                        case T_TX_PDF:
                        case T_RX_PDR:
                        case T_RX_PDF:
                            if (measurement[rowNo] < 0) measurement[rowNo] += captureDuration;
                            break;
                        case DUTY_CYCLE:
                        case T_BUS_DOM:
                        case T_BUS_REC:
                        case T_BUS_RISE:
                        case T_BUS_FALL:
                        case SLEW_RATE_RISE:
                        case SLEW_RATE_FALL:
                        case T_TRANS_PDR:
                        case T_TRANS_PDF:
                        case T_SLOPE_RISE:
                        case T_SLOPE_FALL:
                        case V_BUS_DOM:
                        case V_BUS_REC:
                        case V_BUS_SWING:
                        default:
                            break;
                    }
                }
            }
        }

        TMU.SetInvalidMeasureValue(usedPins, invalidValue);

        for (int rowNo = 0; rowNo < numRows; ++rowNo) {

            FloatM1D invalidValue = TMU.GetInvalidMeasureValue(measurePins[rowNo]);

            if (RowEnable[rowNo]) {
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it) {
                    SITE siteNo = it.GetValue();
                    for (int pinNo = 0; pinNo < numPins; ++pinNo) {
                        if (isNaN(measurement[rowNo][siteNo][pinNo])) measurement[rowNo][siteNo][pinNo] = invalidValue[siteNo][pinNo];
                    }
                }
            }
            else {
                measurement[rowNo] = invalidValue;
            }
        }

        for (int rowNo = 0; rowNo < numRows; ++rowNo) {

            if (RowEnable[rowNo]) {
                if (PinMeasurementLimit[rowNo] != UTL_VOID) {
                    LimitStruct limitStruct = LimitStruct(PinMeasurementLimit[rowNo]);

                    if (!RunTime.ConnectedToTester()) measurement[rowNo] = limitStruct.GetSimulateValue().GetFloatM();

                    if (limitStruct.GetIncrement() == INC_BY_LIMITSTRUCT)
                        local_result = DLOG.ArrayLS(measurePins[rowNo], measurement[rowNo], limitStruct, !DisableDatalog and !run_time_characterization);
                    else
                        local_result = DLOG.ValueLS(measurePins[rowNo], measurement[rowNo], limitStruct, !DisableDatalog and !run_time_characterization);

                    test_result = DLOG.AccumulateResults(test_result, local_result);

                    if (!run_time_characterization) {
                        RowResult[rowNo] = DLOG.AccumulateResults(RowResult[rowNo], local_result);
                    }
                }
            }
        }

        if (!RunTime.ConnectedToTester()) {
            if (!SimulateRowResults) test_result = SimulatedTestResult;
        }

        return test_result;
    }

    TMResultM LINTimingTest::Callback()
    {
        ArrayOfFloatM1D measurement = ArrayOfFloatM1D(ParamPtr->numRows, FloatM1D(ParamPtr->numPins, 0));
        return ParamPtr->DoExecute(measurement, true);
    }

    TM_RETURN LINTimingTest::Execute()
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result = TM_NOTEST;

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        FloatM1D txdDelay;
        FloatM1D linDelay;
        FloatM1D rxdDelay;

        if (usingTxd) txdDelay = +TMU.GetPathDelay(TXD, "AT1:SIGNAL");
        if (usingLin) linDelay = (LINBusDirection == OUTPUT ? -TMU.GetPathDelay(LIN, "AT1:SIGNAL") : +TMU.GetPathDelay(LIN, "AT1:SIGNAL"));
        if (usingRxd) rxdDelay = -TMU.GetPathDelay(RXD, "AT1:SIGNAL");

        if (usingTxd and usingLin) txd2linDelay = linDelay - txdDelay;
        if (usingRxd and usingLin) lin2rxdDelay = rxdDelay - linDelay;

        RowResult = ArrayOfEnumM<TM_RESULT>(numRows, TM_NOTEST);
        PinMeasurement = ArrayOfFloatM1D(numRows, FloatM1D(numPins, NAN));

        Sites SavedSites = ActiveSites;

        if (LINLoads == ENABLE) {
            if (Rload == RLOAD_500) DIGITAL.SetRlv(linPins, 500);
            if (Rload == RLOAD_1k) DIGITAL.SetRlv(linPins, 1000);
            if (Cload == CLOAD_10nF) DIGITAL.SetClv(linPins, 10e-9);
            if (Cload == CLOAD_1nF) DIGITAL.SetClv(linPins, 1e-9);
        }

        if (LINBusDirection == INPUT) {
            if (LINLoads == DISABLE) {
                DIGITAL.SetRlv(linPins, 500);
                DIGITAL.SetClv(linPins, 1e-9);
            }
            DIGITAL.SetVih(linPins, LIN_Vih);
            DIGITAL.SetVil(linPins, LIN_Vil);
            DIGITAL.SetDriveMode(linPins, DIGITAL_DRV_MODE_ON);
        }
        else if (LINBusDirection == OUTPUT) {
            if (LINLoads == ENABLE) {
                DIGITAL.SetVih(linPins, LIN_Vsup);
                DIGITAL.SetDriveMode(linPins, DIGITAL_DRV_MODE_HIGH);
            }
            else {
                DIGITAL.SetDriveMode(linPins, DIGITAL_DRV_MODE_OFF);
            }
        }

        DIGITAL.SetLoadMode(linPins, DIGITAL_LD_MODE_RCLOAD);

        if (Connection == AUTOMATIC) {
            DIGITAL.Connect(linPins, DIGITAL_LIN_DCL_TO_DUT);
            TMU.Connect(userPins, TMU_DIRECT_TO_DUT);
        }

        switch (MethodOfTest)
        {
            case SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER:
                DIGITAL.ConnectSyncRefs(TestPattern);
                TMU.SetTrigger(userPins, TMU_TRIGGER_ON_SYNCREF, SyncReferenceName);
                break;
            case ASYNCHRONOUS_DYNAMIC:
                TMU.SetTrigger(userPins, userPins, TMU_TRIGGER_IMMEDIATE);
                break;
            default:
                TMU.SetTrigger(userPins, userPins, TMU_TRIGGER_IMMEDIATE);
                break;
        }

        for (SiteIter site_iter = SavedSites.Begin(); !site_iter.End(); ++site_iter) {

            if (ExecuteSitesSerially) RunTime.SetActiveSites(site_iter.GetValue());

            if (LevelsSetup.Valid()) LevelsSetup.Execute();

            // execute optional CallAfterSetup function call
            if (CallAfterSetup.Valid()) {
                if (CheckReturnType(CallAfterSetup, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAfterSetup.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else
                    CallAfterSetup.Execute();
            }
            RunTime.Breakpoint("AfterSetup", (StringS) FormatBreakpointMessage(RunTime.GetActiveTest().GetName(), "AfterSetup", "LINTimingTest", "", UTL_VOID));

            local_result = DoExecute(PinMeasurement);
            test_result = DLOG.AccumulateResults(test_result, local_result);

            SetParamPtr();
            CallbackFunction callback(Callback);
            if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
                StringS eventStr = RunTime.BreakpointActive("AfterTest") ? "AfterTest" : "OnFail";
                RunTime.Breakpoint(eventStr, (StringS) FormatBreakpointMessage(RunTime.GetActiveTest().GetName(), eventStr, "LINTimingTest", "", local_result));
            }
            if (CharacterizationObject.Valid() && CharacterizationEnable) {
                CharacterizationObject.Execute();
            }

            // execute optional CallAtEnd function
            if (CallAtEnd.Valid()) {
                if (CheckReturnType(CallAtEnd, SV_ENUM, SV_SCALAR_M, "TM_RESULT")) {
                    local_result = CallAtEnd.Execute().GetEnumM();
                    test_result = DLOG.AccumulateResults(test_result, local_result);
                }
                else
                    CallAtEnd.Execute();
            }

            if (!ExecuteSitesSerially) break;
        }

        // restore the sites you had when you were called to make sure all data gets back to Test Tool
        if (ExecuteSitesSerially) RunTime.SetActiveSites(SavedSites);

        switch (MethodOfTest)
        {
            case SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER:
                DIGITAL.DisconnectSyncRefs();
                TMU.SetTrigger(userPins, userPins, TMU_TRIGGER_IMMEDIATE);
                break;
            default:
                break;
        }

        if (Connection == AUTOMATIC) {
            TMU.Disconnect(userPins, true);
            DIGITAL.Disconnect(linPins, DIGITAL_LIN_DCL_TO_DUT, true);
        }

        SetResult(test_result);

        return TM_HAS_RESULT;
    }

    BoolM LINTimingTest::ParamCheck()
    {
        StringS error_message;

        PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
        SyncTable sync_table = RunTime.GetActiveSyncTable();

        if (not (MethodOfTest == SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER or MethodOfTest == TXD_AS_TIME_REF)) {
            error_message = "MethodOfTest is not valid. A valid MethodOfTest is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MethodOfTest, NO_SITES, UTL_VOID);
            return false;
        }

        if (MethodOfTest == SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER) {
            if (!pattern_setup.Valid()) {
                error_message = "PatternSetup is not valid. For selected MethtodOfTest a valid PatternSetup object is required.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, MethodOfTest, NO_SITES, UTL_VOID);
                return false;
            }
            else {
                if (TestPattern.Length() > 0)
                    DIGITAL.TestPattern(TestPattern, !DisableDatalog, SimulatedTestResult);
                else {
                    error_message = "TestPattern is not valid or is empty. For selected MethtodOfTest a valid TestPattern is required.";
                    ERR.ReportError(ERR_INVALID_OBJECT, error_message, TestPattern, NO_SITES, UTL_VOID);
                    return false;
                }
            }

            if (!sync_table.Valid()) {
                error_message = "SyncTable is not valid. For selected MethtodOfTest a valid SyncTable object is required.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, MethodOfTest, NO_SITES, UTL_VOID);
                return false;
            }
            else {
                if (SyncReferenceName == UTL_VOID) {
                    error_message = "For selected MethtodOfTest a valid SyncReferenceName is required.";
                    ERR.ReportError(ERR_INVALID_OBJECT, error_message, SyncReferenceName, NO_SITES, UTL_VOID);
                    return false;
                }
                else {
                    int rowNo = 0;
                    for (rowNo = 0; rowNo < sync_table.GetNumberOfRows(); ++rowNo) {
                        if (sync_table.GetRowInfo(rowNo).SyncRefName == SyncReferenceName) break;
                    }

                    if (rowNo == sync_table.GetNumberOfRows()) {
                        error_message = "For selected MethtodOfTest a valid SyncReferenceName is required.";
                        ERR.ReportError(ERR_INVALID_OBJECT, error_message, SyncReferenceName, NO_SITES, UTL_VOID);
                        return false;
                    }
                }
            }
        }

        if (LevelsSetup != UTL_VOID && !LevelsSetup.Valid()) {
            error_message = "LevelsSetup is not valid. When specified, a valid Levels object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, LevelsSetup, NO_SITES, UTL_VOID);
            return false;
        }

        if (CallAfterSetup != UTL_VOID && !CallAfterSetup.Valid()) {
            error_message = "CallAfterSetup is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, CallAfterSetup, NO_SITES, UTL_VOID);
            return false;
        }

        if (CallAtEnd != UTL_VOID && !CallAtEnd.Valid()) {
            error_message = "CallAtEnd is not valid. When specified, a valid FunctionCall object is required.";
            ERR.ReportError(ERR_INVALID_OBJECT, error_message, CallAtEnd, NO_SITES, UTL_VOID);
            return false;
        }

        if (!SimulatedTestResult.Valid()) {
            error_message = "SimulatedTestResult is not valid. A valid TM_RESULT is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, SimulatedTestResult, NO_SITES, UTL_VOID);
            return false;
        }

        if (!SimulateRowResults.Valid()) {
            error_message = "SimulateRowResults is not valid. A valid boolean value is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, SimulateRowResults, NO_SITES, UTL_VOID);
            return false;
        }

        if (CharacterizationEnable) {
            if (CharacterizationObject != UTL_VOID && !CharacterizationObject.Valid()) {
                error_message = "CharacterizationObject is not valid. When CharacterizationEnable is true, a valid CharacterizationObject is required.";
                ERR.ReportError(ERR_INVALID_OBJECT, error_message, CharacterizationObject, NO_SITES, UTL_VOID);
                return false;
            }
        }

        if (not (Connection == AUTOMATIC or Connection == NO_CHANGE)) {
            error_message = "Connection is not valid. A valid Connection is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Connection, NO_SITES, UTL_VOID);
            return false;
        }

        if (not (TimeReference == TXD_AS_TIME_REF or TimeReference == INSTRUMENT_TIME_REF)) {
            error_message = "TimeReference is not valid. A valid TimeReference is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, TimeReference, NO_SITES, UTL_VOID);
            return false;
        }

        int numPinsTXD = TXD.GetNumPins();
        int numPinsRXD = RXD.GetNumPins();
        int numPinsLIN = LIN.GetNumPins();
        int numPins = 0;

        numPins = max(numPins, numPinsTXD);
        numPins = max(numPins, numPinsRXD);
        numPins = max(numPins, numPinsLIN);

        PinML definedPins;

        if (numPinsTXD) {
            definedPins += TXD;
        }

        if (numPinsRXD) {
            definedPins += RXD;
        }

        if (numPinsLIN) {
            definedPins += LIN;
        }

        if (TXD.Valid()) {

            if (numPinsTXD <= 0) {
                error_message = "TestPins is not valid or is empty. A valid PinGroup is required.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, TXD, NO_SITES, TXD);
                return false;
            }
            else {
                if (!LTXC::VerifyBasicTypes(TXD, DIGITAL_PINS) && !LTXC::VerifyBasicTypes(TXD, TMU_PINS)) {
                    error_message = "TXD pins type must be ";
                    error_message += "DIGITAL_PINS or TMU_PINS. ";
                    error_message += "All pins must be of the same type.";
                    ERR.ReportError(ERR_INVALID_PIN, error_message, TXD, NO_SITES, TXD);
                    return false;
                }

                if (numPinsTXD != numPins) {
                    error_message = "Number of all defined pins should be the same. ";
                    ERR.ReportError(ERR_INVALID_PIN, error_message, TXD, NO_SITES, TXD);
                    return false;
                }

                BoolS pinValid = true;
                for (int pinNo = 0; pinNo < TXD.GetNumPins() && pinValid; ++pinNo) {
                    IntM slotNo = TXD[pinNo].GetSlotNumber();
                    BoolS slotValid;
                    for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End() && pinValid; ++site_iter) {
                        SITE SiteNo = site_iter.GetValue();
                        StringS1D hwType = SYS.GetHardwareType(slotNo[SiteNo], slotValid);

                        if (slotValid) {
                            pinValid = (hwType[0] == "AT1x");
                            if (!pinValid) {
                                error_message = "Only AT1x DUT pins are allowed as TXD pins. ";
                                ERR.ReportError(ERR_INVALID_PIN, error_message, TXD, NO_SITES, TXD);
                                return false;
                            }
                        }
                    }
                }
            }
        }

        if (numPinsLIN > 0) {

            if (!LTXC::VerifyBasicTypes(LIN, DIGITAL_PINS) && !LTXC::VerifyBasicTypes(LIN, TMU_PINS)) {
                error_message = "LIN pins type must be ";
                error_message += "DIGITAL_PINS or TMU_PINS. ";
                error_message += "All pins must be of the same type.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, LIN, NO_SITES, LIN);
                return false;
            }

            if (numPinsLIN != numPins) {
                error_message = "Number of all defined pins should be the same. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, LIN, NO_SITES, LIN);
                return false;
            }

            BoolS pinValid = true;
            for (int pinNo = 0; pinNo < LIN.GetNumPins() && pinValid; ++pinNo) {
                IntM slotNo = LIN[pinNo].GetSlotNumber();
                BoolS slotValid;
                for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End() && pinValid; ++site_iter) {
                    SITE SiteNo = site_iter.GetValue();
                    StringS1D hwType = SYS.GetHardwareType(slotNo[SiteNo], slotValid);

                    if (slotValid) {
                        pinValid = (hwType[0] == "AT1x");
                        if (!pinValid) {
                            error_message = "Only AT1x DUT pins are allowed as LIN pins. ";
                            ERR.ReportError(ERR_INVALID_PIN, error_message, LIN, NO_SITES, LIN);
                            return false;
                        }
                    }
                }
            }
        }

        if (numPinsRXD > 0) {

            if (!LTXC::VerifyBasicTypes(RXD, DIGITAL_PINS) && !LTXC::VerifyBasicTypes(RXD, TMU_PINS)) {
                error_message = "RXD pins type must be ";
                error_message += "DIGITAL_PINS or TMU_PINS. ";
                error_message += "All pins must be of the same type.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, RXD, NO_SITES, RXD);
                return false;
            }

            if (numPinsRXD != numPins) {
                error_message = "Number of all defined pins should be the same. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, RXD, NO_SITES, RXD);
                return false;
            }

            BoolS pinValid = true;
            for (int pinNo = 0; pinNo < RXD.GetNumPins() && pinValid; ++pinNo) {
                IntM slotNo = RXD[pinNo].GetSlotNumber();
                BoolS slotValid;
                for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End() && pinValid; ++site_iter) {
                    SITE SiteNo = site_iter.GetValue();
                    StringS1D hwType = SYS.GetHardwareType(slotNo[SiteNo], slotValid);

                    if (slotValid) {
                        pinValid = (hwType[0] == "AT1x");
                        if (!pinValid) {
                            error_message = "Only AT1x DUT pins are allowed as RXD pins. ";
                            ERR.ReportError(ERR_INVALID_PIN, error_message, RXD, NO_SITES, RXD);
                            return false;
                        }
                    }
                }
            }
        }

        std::set<LIN_MEAS_ENUM> canDoMeasure;

        if (numPinsLIN) {

            if ((numPinsTXD or TimeReference == INSTRUMENT_TIME_REF) and (LINBusDirection == OUTPUT)) {
                canDoMeasure.insert(T_TX_PDR);
                canDoMeasure.insert(T_TX_PDF);
                canDoMeasure.insert(T_TRANS_PDR);
                canDoMeasure.insert(T_TRANS_PDF);
            }

            if (LINBusDirection == OUTPUT) {
                if (WaveformType == REPETITIVE) canDoMeasure.insert(DUTY_CYCLE);
                canDoMeasure.insert(T_BUS_DOM);
                canDoMeasure.insert(T_BUS_REC);
                canDoMeasure.insert(T_BUS_RISE);
                canDoMeasure.insert(T_BUS_FALL);
                canDoMeasure.insert(SLEW_RATE_RISE);
                canDoMeasure.insert(SLEW_RATE_FALL);
                canDoMeasure.insert(T_SLOPE_RISE);
                canDoMeasure.insert(T_SLOPE_FALL);
                canDoMeasure.insert(V_BUS_DOM);
                canDoMeasure.insert(V_BUS_REC);
                canDoMeasure.insert(V_BUS_SWING);
            }

            if (numPinsRXD) {
                canDoMeasure.insert(T_RX_PDR);
                canDoMeasure.insert(T_RX_PDF);
            }
        }

        FloatS min = 0, max = 0;
        if (numPins > 0) TMU.GetConstraints(definedPins[0], TMU_CONSTR_VOH, max, min);

        for (IntS rowNo = 0; rowNo < MeasureType.GetSize(); ++rowNo) {
            if (RowEnable[rowNo]) {
                if (canDoMeasure.find(MeasureType[rowNo]) == canDoMeasure.end()) {
                    error_message = "The " + MeasureType[rowNo].GetText() + " cannot be performed with set of defined pins, WaveformType, and LINBusDirection. ";
                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureType, rowNo, NO_SITES, UTL_VOID);
                    return false;
                }

                switch (MeasureType[rowNo])
                {
                    case T_TX_PDR:
                    case T_TX_PDF:
                        if (FromLevel[rowNo].GetUnits() != "V") {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel must be of type volts (V).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (ToLevel[rowNo].GetUnits() != "V" and ToLevel[rowNo].GetUnits() != "%") {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel must be of type volts (V) or percents (%).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (max < FromLevel[rowNo] or FromLevel[rowNo] < min) {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel should be in range [" + min + ".." + max + "] V.";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (ToLevel[rowNo].GetUnits() == "V") {
                            if (max < ToLevel[rowNo] or ToLevel[rowNo] < min) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel should be in range [" + min + ".." + max + "] V.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }

                        if (ToLevel[rowNo].GetUnits() == "%") {
                            if (1.0 < ToLevel[rowNo] or ToLevel[rowNo] < 0.0) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel should be in range [0..100] %.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                        break;

                    case T_RX_PDR:
                    case T_RX_PDF:
                    case DUTY_CYCLE:
                    case T_BUS_DOM:
                    case T_BUS_REC:
                        if (FromLevel[rowNo].GetUnits() != "V") {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel must be of type volts (V).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (ToLevel[rowNo].GetUnits() != "V") {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel must be of type volts (V).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (max < FromLevel[rowNo] or FromLevel[rowNo] < min) {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel should be in range [" + min + ".." + max + "] V.";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (max < ToLevel[rowNo] or ToLevel[rowNo] < min) {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel should be in range [" + min + ".." + max + "] V.";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        break;

                    case T_BUS_RISE:
                    case T_BUS_FALL:
                    case SLEW_RATE_RISE:
                    case SLEW_RATE_FALL:

                        if (FromLevel[rowNo].GetUnits() != ToLevel[rowNo].GetUnits()) {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel and ToLevel must be of the same type volts (V) or percents (%).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (FromLevel[rowNo].GetUnits() != "V" and FromLevel[rowNo].GetUnits() != "%") {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel must be of type volts (V) or percents (%).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (ToLevel[rowNo].GetUnits() != "V" and ToLevel[rowNo].GetUnits() != "%") {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel must be of type volts (V) or percents (%).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (FromLevel[rowNo].GetUnits() == "V") {
                            if (max < FromLevel[rowNo] or FromLevel[rowNo] < min) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel should be in range [" + min + ".." + max + "] V.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                        if (ToLevel[rowNo].GetUnits() == "V") {
                            if (max < ToLevel[rowNo] or ToLevel[rowNo] < min) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel should be in range [" + min + ".." + max + "] V.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }

                        if (FromLevel[rowNo].GetUnits() == "%") {
                            if (1.0 < FromLevel[rowNo] or FromLevel[rowNo] < 0.0) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel should be in range [0..100] %.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                        if (ToLevel[rowNo].GetUnits() == "%") {
                            if (1.0 < ToLevel[rowNo] or ToLevel[rowNo] < 0.0) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel should be in range [0..100] %.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                        break;

                    case T_TRANS_PDR:
                    case T_TRANS_PDF:
                        if (FromLevel[rowNo].GetUnits() != "V") {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel must be of type volts (V).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (ToLevel[rowNo] != UTL_VOID and ToLevel[rowNo].GetUnits() != "%") {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel must be either empty or of type percents (%).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (max < FromLevel[rowNo] or FromLevel[rowNo] < min) {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel should be in range [" + min + ".." + max + "] V.";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (ToLevel[rowNo] != UTL_VOID) {
                            if (1.0 < ToLevel[rowNo] or ToLevel[rowNo] < 0.0) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel should be in range [0..100] %.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                        break;

                    case T_SLOPE_RISE:
                        if (FromLevel[rowNo] != UTL_VOID and FromLevel[rowNo].GetUnits() != "%") {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel must be either empty or of type percents (%).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        if (ToLevel[rowNo] != UTL_VOID and ToLevel[rowNo].GetUnits() != "%") {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel must be either empty or of type percents (%).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        if (FromLevel[rowNo] != UTL_VOID) {
                            if (1.0 < FromLevel[rowNo] or FromLevel[rowNo] < 0.0) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel should be in range [0..100] %.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                        if (ToLevel[rowNo] != UTL_VOID) {
                            if (1.0 < ToLevel[rowNo] or ToLevel[rowNo] < 0.0) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel should be in range [0..100] %.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                        if (FromLevel[rowNo] != UTL_VOID and ToLevel[rowNo] != UTL_VOID) {
                            if (ToLevel[rowNo] < FromLevel[rowNo]) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel must be greater than FromLevel.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }

                        break;

                    case T_SLOPE_FALL:
                        if (FromLevel[rowNo] != UTL_VOID and FromLevel[rowNo].GetUnits() != "%") {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel must be either empty or of type percents (%).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        if (ToLevel[rowNo] != UTL_VOID and ToLevel[rowNo].GetUnits() != "%") {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel must be either empty or of type percents (%).";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        if (FromLevel[rowNo] != UTL_VOID) {
                            if (1.0 < FromLevel[rowNo] or FromLevel[rowNo] < 0.0) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel should be in range [0..100] %.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                        if (ToLevel[rowNo] != UTL_VOID) {
                            if (1.0 < ToLevel[rowNo] or ToLevel[rowNo] < 0.0) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel should be in range [0..100] %.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }
                        if (FromLevel[rowNo] != UTL_VOID and ToLevel[rowNo] != UTL_VOID) {
                            if (ToLevel[rowNo] > FromLevel[rowNo]) {
                                error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel must be less than FromLevel.";
                                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                                return false;
                            }
                        }

                        break;

                    case V_BUS_DOM:
                    case V_BUS_REC:
                    case V_BUS_SWING:
                        if (FromLevel[rowNo].Valid() and FromLevel[rowNo] != UTL_VOID) {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel must be empty.";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }

                        if (ToLevel[rowNo].Valid() and ToLevel[rowNo] != UTL_VOID) {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement ToLevel must be empty.";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        break;

                    default:
                        break;
                }

                switch (MeasureType[rowNo])
                {
                    case T_BUS_RISE:
                    case SLEW_RATE_RISE:
                        if (FromLevel[rowNo] > ToLevel[rowNo]) {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel must be less than ToLevel. ";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureType, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        break;

                    case T_BUS_FALL:
                    case SLEW_RATE_FALL:
                        if (FromLevel[rowNo] < ToLevel[rowNo]) {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel must be greater than ToLevel. ";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureType, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        break;
                }
            }
        }
        if (LINLoads == ENABLE) {
            if (not (Rload == RLOAD_500 or Rload == RLOAD_1k)) {
                error_message = "RLoad is not valid. A valid RLoad is required.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Rload, NO_SITES, UTL_VOID);
                return false;
            }

            if (not (Cload == CLOAD_10nF or Cload == CLOAD_1nF)) {
                error_message = "CLoad is not valid. A valid CLoad is required.";
                ERR.ReportError(ERR_INVALID_PARAMETER, error_message, Cload, NO_SITES, UTL_VOID);
                return false;
            }
        }

        if (not SignalFrequency.Valid() or SignalFrequency == UTL_VOID or SignalFrequency <= 0) {
            error_message = "SignalFrequency is not valid. A valid positive value for SignalFrequency is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, SignalFrequency, NO_SITES, UTL_VOID);
            return false;
        }

        if (WaveformType == REPETITIVE) {
            TMULevelStruct levels(numPins, 0, 0, 0);
            TMU.SetupWaveformMeasure(LIN, TMU_MEASURE_SE, levels, levels, 1. / SignalFrequency, Resolution, TMU_WAVEFORM_REPETITIVE, 1);
        }
        else if (WaveformType == SINGLE_SHOT) {
            TMULevelStruct levels(numPins, 0, 0, 0);
            TMU.SetupWaveformMeasure(LIN, TMU_MEASURE_SE, levels, levels, CaptureDuration, Resolution, TMU_WAVEFORM_SINGLE_SHOT, 1);
        }
        else {
            error_message = "WaveformType is not valid. A valid WaveformType is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, WaveformType, NO_SITES, UTL_VOID);
            return false;
        }

        if (not (LINBusDirection == OUTPUT or LINBusDirection == INPUT)) {
            error_message = "LINBusDirection is not valid. A valid LINBusDirection is required.";
            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LINBusDirection, NO_SITES, UTL_VOID);
            return false;
        }

        if (numPinsLIN) {
            if (LINBusDirection == INPUT) {
                if (not LIN_Vih.Valid() or LIN_Vih == UTL_VOID) {
                    error_message = "LIN_Vih is not valid. A valid LIN_Vih is required.";
                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LIN_Vih, NO_SITES, UTL_VOID);
                    return false;
                }
                else {
                    FloatS min = 0, max = 0;

                    DIGITAL.GetConstraints(definedPins[0], DIGITAL_CONSTR_VIH, max, min);
                    if (LIN_Vih < min or LIN_Vih > max) {
                        error_message = "LIN_Vih should be in range [" + min + ".." + max + "] V.";
                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LIN_Vih, NO_SITES, UTL_VOID);
                        return false;
                    }
                }

                if (not LIN_Vil.Valid() or LIN_Vil == UTL_VOID) {
                    error_message = "LIN_Vil is not valid. A valid LIN_Vil is required.";
                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LIN_Vil, NO_SITES, UTL_VOID);
                    return false;
                }
                else {
                    FloatS min = 0, max = 0;
                    DIGITAL.GetConstraints(definedPins[0], DIGITAL_CONSTR_VIL, max, min);
                    if (LIN_Vil < min or LIN_Vil > max) {
                        error_message = "LIN_Vil should be in range [" + min + ".." + max + "] V.";
                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LIN_Vil, NO_SITES, UTL_VOID);
                        return false;
                    }
                }
            }
            else if ((LINBusDirection == OUTPUT) and (LINLoads == ENABLE)) {
                if (not LIN_Vsup.Valid() or LIN_Vsup == UTL_VOID) {
                    error_message = "LIN_Vsup is not valid. A valid LIN_Vsup is required.";
                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LIN_Vsup, NO_SITES, UTL_VOID);
                    return false;
                }
                else {
                    FloatS min = 0, max = 0;

                    DIGITAL.GetConstraints(definedPins[0], DIGITAL_CONSTR_VIH, max, min);
                    if (LIN_Vsup < min or LIN_Vsup > max) {
                        error_message = "LIN_Vsup should be in range [" + min + ".." + max + "] V.";
                        ERR.ReportError(ERR_INVALID_PARAMETER, error_message, LIN_Vsup, NO_SITES, UTL_VOID);
                        return false;
                    }
                }
            }
        }

        return true;
    }

    LINTimingTest *LINTimingTest::ParamPtr;

    LINTimingTest::LINTimingTest() :
            usingTxd(false), usingRxd(false), usingLin(false), usingVswing(false), usingTref(false), numSamples(1), numPins(0), numRows(0)
    {
        StringS text_field;

// Parameter Group: Display
        AddInputParameter(ShowAdditionalArgs, "ShowAdditionalArgs", "FALSE");
        text_field = "ShowAdditionalArgs - Displays additional method arguments when set to TRUE";
        SetParameterAttribute("ShowAdditionalArgs", "tooltip", text_field);
        text_field = "ShowAdditionalArgs - Boolean expression that enables display of additional arguments if set to TRUE.<br>";
        text_field += "The default value for this parameter is FALSE.";
        SetParameterAttribute("ShowAdditionalArgs", "description", text_field);
        SetParameterAttribute("ShowAdditionalArgs", "parameter-group", "Display");

        AddInputParameter(ShowMeasurementResult, "ShowMeasurementResult", "FALSE");
        text_field = "ShowMeasurementResult - Displays row measurement results when set to TRUE";
        SetParameterAttribute("ShowMeasurementResult", "tooltip", text_field);
        text_field = "ShowMeasurementResult - Boolean expression that enables display of measurement results if set to TRUE.<br>";
        text_field += "The default value for this parameter is FALSE.";
        SetParameterAttribute("ShowMeasurementResult", "description", text_field);
        SetParameterAttribute("ShowMeasurementResult", "parameter-group", "Display");

// Parameter Group: Execution
        AddInputParameter(DisableDatalog, "DisableDatalog", "FALSE");
        SetParameterAttribute("DisableDatalog", "display-if", "..ShowAdditionalArgs");
        text_field = "DisableDatalog - Disables datalog output when set to TRUE";
        SetParameterAttribute("DisableDatalog", "tooltip", text_field);
        text_field = "DisableDatalog - Boolean expression that suppresses datalog generation if set to TRUE.<br>";
        text_field += "The default value for this parameter is FALSE.";
        SetParameterAttribute("DisableDatalog", "description", text_field);
        SetParameterAttribute("DisableDatalog", "parameter-group", "Execution");

        AddInputParameter(ExecuteSitesSerially, "ExecuteSitesSerially", "FALSE");
        SetParameterAttribute("ExecuteSitesSerially", "display-if", "..ShowAdditionalArgs");
        text_field = "ExecuteSitesSerially - Executes sites serially when set to TRUE";
        SetParameterAttribute("ExecuteSitesSerially", "tooltip", text_field);
        text_field = "ExecuteSitesSerially - Boolean expression that causes the test to execute the sites individually in a serial site loop if set to TRUE.<br>";
        text_field += "The default value for this parameter is FALSE.";
        SetParameterAttribute("ExecuteSitesSerially", "description", text_field);
        SetParameterAttribute("ExecuteSitesSerially", "parameter-group", "Execution");

        AddInputParameter(Connection, "Connection", "LIN_CONNECTION_CTRL:AUTOMATIC");
        SetParameterAttribute("Connection", "display-if", "..ShowAdditionalArgs");
        text_field = "Connection - Control of connection and disconnection of test pins (TXD, LIN, RXD)";
        SetParameterAttribute("Connection", "tooltip", text_field);
        text_field = "Connection - LIN_CONNECTION_CTRL expression that defines the connection and disconnection of TestPins by the test method.<br>";
        text_field += "Available connection control selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>NO_CHANGE</td><td>Test method makes no changes to connection state of the pins for measurements</td></tr>";
        text_field += "<tr><td>AUTOMATIC</td><td>Test method makes connection of pins (LIN path and TMU) before the measurements and disconnection of pins after the measurements</td></tr></table><br>";
        text_field += "The default value for this parameter is AUTOMATIC.";
        SetParameterAttribute("Connection", "description", text_field);
        SetParameterAttribute("Connection", "parameter-group", "Execution");

// Parameter Group: SetupPins
        AddInputParameter(TXD, "TXD");
        text_field = "TXD - Pin expression listing TXD pins of the LIN transceiver DUT";
        SetParameterAttribute("TXD", "tooltip", text_field);
        text_field = "TXD - A required pin expression identifying TXD (LIN data input digital) pin resource (Low for dominant and high for recessive bus states).<br>";
        text_field += "The only allowed pin types are DIGITAL_PINS and TMU_PINS. All pins must be of the same type.";
        SetParameterAttribute("TXD", "description", text_field);
        SetParameterAttribute("TXD", "parameter-group", "SetupPins");

        AddInputParameter(LIN, "LIN");
        text_field = "LIN - Pin expression listing LIN bus pins of the LIN transceiver DUT";
        SetParameterAttribute("LIN", "tooltip", text_field);
        text_field = "LIN - A required pin expression identifying LIN bus input/output line pin resource.<br>";
        text_field += "The only allowed pin types are DIGITAL_PINS and TMU_PINS. All pins must be of the same type.";
        SetParameterAttribute("LIN", "description", text_field);
        SetParameterAttribute("LIN", "parameter-group", "SetupPins");

        AddInputParameter(RXD, "RXD");
        text_field = "RXD - Pin expression listing RXD pins of the LIN transceiver DUT";
        SetParameterAttribute("RXD", "tooltip", text_field);
        text_field = "RXD - A required pin expression identifying RXD (LIN receiver data output digital) pin resource (Low for dominant and high for recessive bus states, tri-state).<br>";
        text_field += "The only allowed pin types are DIGITAL_PINS and TMU_PINS. All pins must be of the same type.";
        SetParameterAttribute("RXD", "description", text_field);
        SetParameterAttribute("RXD", "parameter-group", "SetupPins");

        AddInputParameter(TimeReference, "TimeReference", "LIN_TIME_REF_ENUM:TXD_AS_TIME_REF");
        text_field = "TimeReference - Selects a time reference for the measurements";
        SetParameterAttribute("TimeReference", "tooltip", text_field);
        text_field = "TimeReference - LIN_TIME_REF_ENUM expression selects measurement time reference type.<br>";
        text_field += "Available time reference selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>TXD_AS_TIME_REF</td><td>Use the TXD pins as time reference signal for applicable measurements</td></tr>";
        text_field += "<tr><td>INSTRUMENT_TIME_REF</td><td>Use external digital edge as time reference signal (TIME_REF) for applicable measurements</td></tr></table><br>";
        text_field += "The default value for this parameter is TXD_AS_TIME_REF.";
        SetParameterAttribute("TimeReference", "description", text_field);
        SetParameterAttribute("TimeReference", "parameter-group", "SetupPins");

        AddInputParameter(LINBusDirection, "LINBusDirection", "LIN_BUS_DIRECTION_ENUM:OUTPUT");
        text_field = "LINBusDirection - Defines the LIN bus direction for the measurements";
        SetParameterAttribute("LINBusDirection", "tooltip", text_field);
        text_field = "LINBusDirection - LIN_BUS_DIRECTION_ENUM expression selects the direction of the LIN bus for the measurements.<br>";
        text_field += "Available LIN bus direction selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>INPUT</td><td>LIN bus in the input mode</td></tr>";
        text_field += "<tr><td>OUTPUT</td><td>LIN bus in the output mode</td></tr></table><br>";
        text_field += "The default value for this parameter is OUTPUT.";
        SetParameterAttribute("LINBusDirection", "description", text_field);
        SetParameterAttribute("LINBusDirection", "parameter-group", "SetupPins");

        AddInputParameter(LINLoads, "LINLoads", "LIN_BUS_LOADS_ENUM:DISABLE");
        text_field = "LINLoads - Enable/Disable the LIN bus loads (Rload, Cload) for the measurements";
        SetParameterAttribute("LINLoads", "tooltip", text_field);
        text_field = "LINLoads - LIN_BUS_LOADS_ENUM expression selects the enable/disable of the LIN bus loads for the measurements.<br>";
        text_field += "Available LIN bus loads selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>DISABLE</td><td>Disable LIN bus loads (Rload, Cload)</td></tr>";
        text_field += "<tr><td>ENABLE</td><td>Enable LIN bus loads (Rload, Cload)</td></tr></table><br>";
        text_field += "The default value for this parameter is DISABLE.";
        SetParameterAttribute("LINLoads", "description", text_field);
        SetParameterAttribute("LINLoads", "parameter-group", "SetupPins");

// Parameter Group: Measurement\nSetup
        AddInputParameter(MethodOfTest, "MethodOfTest", "LIN_METHOD_OF_TEST_ENUM:ASYNCHRONOUS_DYNAMIC");
        text_field = "MethodOfTest - Selects a test methodology";
        SetParameterAttribute("MethodOfTest", "tooltip", text_field);
        text_field = "MethodOfTest - LIN_METHOD_OF_TEST_ENUM expression selects test methodology.<br>";
        text_field += "Available methods of test selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>ASYNCHRONOUS_DYNAMIC</td><td>Performs a dynamic asynchronous measurement. User is responsible for having a pattern running in a CPU loop, with the measurement performed regardless of the present point in the pattern execution.</td></tr>";
        text_field += "<tr><td>SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER</td><td>Performs a dynamic synchronous measurement by executing the supplied TestPattern and connecting SyncReferenceName trigger for initiating a synchronous measurement.</td></tr></table><br>";
        text_field += "The default value for this parameter is ASYNCHRONOUS_DYNAMIC.";
        SetParameterAttribute("MethodOfTest", "description", text_field);
        SetParameterAttribute("MethodOfTest", "parameter-group", "Measurement\nSetup");

        AddInputParameter(TestPattern, "TestPattern");
        SetParameterAttribute("TestPattern", "display-if", "..MethodOfTest=LIN_METHOD_OF_TEST_ENUM:SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER");
        text_field = "TestPattern - Pattern or PatternBurst to be executed";
        SetParameterAttribute("TestPattern", "tooltip", text_field);
        text_field = "TestPattern - String expression identifying the Test Pattern or PatternBurst to ";
        text_field += "be executed during synchronous pattern trigger testing for measurement. The Pattern ";
        text_field += "must exist in the PatternSetup object specified in the test object Entry Objects field.<br>";
        text_field += "Valid only with MethodOfTest set to SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER.";
        SetParameterAttribute("TestPattern", "description", text_field);
        SetParameterAttribute("TestPattern", "parameter-group", "Measurement\nSetup");
        SetParameterAttribute("TestPattern", "use-finders", "Pattern, PatternBurst");

        AddInputParameter(SyncReferenceName, "SyncReferenceName");
        SetParameterAttribute("SyncReferenceName", "display-if", "..MethodOfTest=LIN_METHOD_OF_TEST_ENUM:SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER");
        text_field = "SyncReferenceName - Name of the reference trigger";
        SetParameterAttribute("SyncReferenceName", "tooltip", text_field);
        text_field = "SyncReferenceName - String expression identifying the reference trigger ";
        text_field += "name, in the active SyncTable, to be connected to the measurement instrument pins (TXD, LIN, RXD).<br>";
        text_field += "If SyncReferenceName is provided, TMU.SetTrigger(TestPins, TMU_TRIGGER_ON_SYNCREF, SyncReferenceName) will be made before measurement.<br>";
        text_field += "If SyncReferenceName is left empty, TMU.SetTrigger(TestPins, TestPins, TMU_TRIGGER_IMMEDIATE) will be made before measurement.<br>";
        text_field += "Valid only with MethodOfTest set to SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER.";
        SetParameterAttribute("SyncReferenceName", "description", text_field);
        SetParameterAttribute("SyncReferenceName", "parameter-group", "Measurement\nSetup");
        SetParameterAttribute("SyncReferenceName", "use-finders", "SyncReference");

        AddInputParameter(WaveformType, "WaveformType", "LIN_WAVEFORM_TYPE_ENUM:REPETITIVE");
        text_field = "WaveformType - Selects the measurement signal waveform type";
        SetParameterAttribute("WaveformType", "tooltip", text_field);
        text_field = "WaveformType - LIN_WAVEFORM_TYPE_ENUM expression selects measurement waveform type.<br>";
        text_field += "Available waveform type selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>REPETITIVE</td><td>Measurement signal is of repetitive waveform type (repetition rate defined by SignalFrequency)</td></tr>";
        text_field += "<tr><td>SINGLE_SHOT</td><td>Measurement signal is of non-repetitive (single-shot) waveform type</td></tr></table><br>";
        text_field += "The default value for this parameter is REPETITIVE.";
        SetParameterAttribute("WaveformType", "description", text_field);
        SetParameterAttribute("WaveformType", "parameter-group", "Measurement\nSetup");

        AddInputParameter(SignalFrequency, "SignalFrequency", "10KHz");
        SetParameterAttribute("SignalFrequency", "display-if", "..WaveformType=LIN_WAVEFORM_TYPE_ENUM:REPETITIVE");
        text_field = "SignalFrequency - Expected measurement signal repetition rate in frequency";
        SetParameterAttribute("SignalFrequency", "tooltip", text_field);
        text_field = "SignalFrequency - A floating point expression of type Hz that represents the repeating waveform frequency for an undersampling measurement.<br>";
        text_field += "Valid only with WaveformType set to REPETITIVE.<br>";
        text_field += "The default value for this parameter is 10KHz.";
        SetParameterAttribute("SignalFrequency", "description", text_field);
        SetParameterAttribute("SignalFrequency", "parameter-group", "Measurement\nSetup");

        AddInputParameter(CaptureDuration, "CaptureDuration", "1/10KHz");
        SetParameterAttribute("CaptureDuration", "display-if", "..WaveformType=LIN_WAVEFORM_TYPE_ENUM:SINGLE_SHOT");
        text_field = "CaptureDuration - Capture window duration for the measurement";
        SetParameterAttribute("CaptureDuration", "tooltip", text_field);
        text_field = "CaptureDuration - A floating point expression of type seconds that represents the time duration for the waveform to capture for single-shot measurement.<br>";
        text_field += "Valid only with WaveformType set to SINGLE_SHOT.<br>";
        text_field += "The default value for this parameter is 100us.";
        SetParameterAttribute("CaptureDuration", "description", text_field);
        SetParameterAttribute("CaptureDuration", "parameter-group", "Measurement\nSetup");

        AddInputParameter(Resolution, "Resolution", "100ns");
        text_field = "Resolution - Minimum resolution (sample rate) for the signal measurement";
        SetParameterAttribute("Resolution", "tooltip", text_field);
        text_field = "Resolution - Required floating point expression of type seconds that defines the minimum waveform capture sample rate resolution to use for performing the timing measurements.<br>";
        text_field += "The default value for this parameter is 100ns.";
        SetParameterAttribute("Resolution", "description", text_field);
        SetParameterAttribute("Resolution", "parameter-group", "Measurement\nSetup");

        AddInputParameter(Rload, "Rload", "LIN_RLOAD_ENUM:RLOAD_1k");
        SetParameterAttribute("Rload", "display-if", "..LINLoads=LIN_BUS_LOADS_ENUM:ENABLE");
        text_field = "Rload - Selects resistive load value for measurement";
        SetParameterAttribute("Rload", "tooltip", text_field);
        text_field = "Rload - LIN_RLOAD_ENUM expression selects the resistive load selection for the measurement.<br>";
        text_field += "Available resistor load selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>RLOAD_500</td><td>LIN resistive load of 500 ohm</td></tr>";
        text_field += "<tr><td>RLOAD_1k</td><td>LIN resistive load of 1k ohm</td></tr></table><br>";
        text_field += "The default value for this parameter is RLOAD_1k.";
        SetParameterAttribute("Rload", "description", text_field);
        SetParameterAttribute("Rload", "parameter-group", "Measurement\nSetup");

        AddInputParameter(Cload, "Cload", "LIN_CLOAD_ENUM:CLOAD_1nF");
        SetParameterAttribute("Cload", "display-if", "..LINLoads=LIN_BUS_LOADS_ENUM:ENABLE");
        text_field = "Cload - Selects capacitive load value for measurement";
        SetParameterAttribute("Cload", "tooltip", text_field);
        text_field = "Cload - LIN_CLOAD_ENUM expression selects the capacitive load selection for the measurement.<br>";
        text_field += "Available capacitive load selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>CLOAD_10nF</td><td>LIN capacitive load of 10nF</td></tr>";
        text_field += "<tr><td>CLOAD_1nF</td><td>LIN capacitive load of 1nF</td></tr></table><br>";
        text_field += "The default value for this parameter is CLOAD_1nF.";
        SetParameterAttribute("Cload", "description", text_field);
        SetParameterAttribute("Cload", "parameter-group", "Measurement\nSetup");

        AddInputParameter(LIN_Vsup, "LIN_Vsup");
        SetParameterAttribute("LIN_Vsup", "display-if", "..LINBusDirection=LIN_BUS_DIRECTION_ENUM:OUTPUT AND ..LINLoads=LIN_BUS_LOADS_ENUM:ENABLE");
        text_field = "LIN_Vsup - Defines the LIN supply voltage";
        SetParameterAttribute("LIN_Vsup", "tooltip", text_field);
        text_field = "LIN_Vsup - A floating point expression of type volts (V) that defines the LIN supply voltage.<br>";
        text_field += "Valid only when LINBusDirection set to #OUTPUT and LINLoads set to #ENABLE.<br>";
        SetParameterAttribute("LIN_Vsup", "description", text_field);
        SetParameterAttribute("LIN_Vsup", "parameter-group", "Measurement\nSetup");

        AddInputParameter(LIN_Vih, "LIN_Vih", "13V");
        SetParameterAttribute("LIN_Vih", "display-if", "..LINBusDirection=LIN_BUS_DIRECTION_ENUM:INPUT");
        text_field = "LIN_Vih - Defines the LIN bus drive high voltage";
        SetParameterAttribute("LIN_Vih", "tooltip", text_field);
        text_field = "LIN_Vih - A floating point expression of type volts (V) that defines the LIN bus drive high voltage.<br>";
        text_field += "Valid only when LINBusDirection set to #INPUT.<br>";
        text_field += "The default value for this parameter is 13V.";
        SetParameterAttribute("LIN_Vih", "description", text_field);
        SetParameterAttribute("LIN_Vih", "parameter-group", "Measurement\nSetup");

        AddInputParameter(LIN_Vil, "LIN_Vil", "0V");
        SetParameterAttribute("LIN_Vil", "display-if", "..LINBusDirection=LIN_BUS_DIRECTION_ENUM:INPUT");
        text_field = "LIN_Vil - Defines the LIN bus drive low voltage";
        SetParameterAttribute("LIN_Vil", "tooltip", text_field);
        text_field = "LIN_Vil - A floating point expression of type volts (V) that defines the LIN bus drive low voltage.<br>";
        text_field += "Valid only when LINBusDirection set to #INPUT.<br>";
        text_field += "The default value for this parameter is 0V.";
        SetParameterAttribute("LIN_Vil", "description", text_field);
        SetParameterAttribute("LIN_Vil", "parameter-group", "Measurement\nSetup");

        AddInputParameter(CallToStartPattern, "CallToStartPattern");
        SetParameterAttribute("CallToStartPattern", "display-if", "..MethodOfTest=LIN_METHOD_OF_TEST_ENUM:SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER AND ..ShowAdditionalArgs");
        text_field = "CallToStartPattern - Optional FunctionCall to start pattern sub-system. The call is executed prior to taking measurements.";
        SetParameterAttribute("CallToStartPattern", "tooltip", text_field);
        text_field = "CallToStartPattern - An optional user defined FunctionCall object to start the pattern sub-system for initiating the measurement.<br>";
        text_field += "In absence of this function definition (by default), DIGITAL.StartPattern() API will be called to initiate the pattern sub-system.<br>";
        text_field += "User can use this optional callback function to pre-condition the DUT to any specific mode / state it requires, before starting the pattern sub-system.<br>";
        text_field += "If the CallToStartPattern routine has a return type of TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it's return value will be included in the block test result:";
        text_field += "<table border=1><tr><td><b>Return Value</b></td><td><b>Previous Block Test Result</b></td>";
        text_field += "<td><b>Resultant Block Test Result</b></td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>TM_NOTEST</td><td>TM_PASS</td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>Not TM_NOTEST</td><td>no change</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>TM_NOTEST or TM_PASS</td><td>FunctionCall result</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>Not (TM_NOTEST or TM_PASS)</td><td>no change</td></tr></table>";
        text_field += "If the block test return type is other than TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it will be ignored.<br>";
        text_field += "If ExecuteSitesSerially is enabled, the FunctionCall will be executed ";
        text_field += "for each site prior to the test.";
        SetParameterAttribute("CallToStartPattern", "description", text_field);
        SetParameterAttribute("CallToStartPattern", "parameter-group", "Measurement\nSetup");

        AddInputParameter(CallToStopPattern, "CallToStopPattern");
        SetParameterAttribute("CallToStopPattern", "display-if", "..MethodOfTest=LIN_METHOD_OF_TEST_ENUM:SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER AND ..ShowAdditionalArgs");
        text_field = "CallToStopPattern - Optional FunctionCall to stop (or park) pattern sub-system. The call is executed after taking measurements.<br>";
        SetParameterAttribute("CallToStopPattern", "tooltip", text_field);
        text_field = "CallToStopPattern - An optional user defined FunctionCall object to stop (or park) the pattern sub-system after the measurements are made.<br> ";
        text_field += "In absence of this function definition (by default), DIGITAL.AbortPattern() API will be called to stop the pattern sub-system.<br>";
        text_field += "User can use this optional callback function to safely stop the pattern sub-system, so it does not leave the DUT in some unknown state.<br>";
        text_field += "If the CallToStopPattern routine has a return type of TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it's return value will be included in the block test result:";
        text_field += "<table border=1><tr><td><b>Return Value</b></td><td><b>Previous Block Test Result</b></td>";
        text_field += "<td><b>Resultant Block Test Result</b></td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>TM_NOTEST</td><td>TM_PASS</td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>Not TM_NOTEST</td><td>no change</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>TM_NOTEST or TM_PASS</td><td>FunctionCall result</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>Not (TM_NOTEST or TM_PASS)</td><td>no change</td></tr></table>";
        text_field += "If the block test return type is other than TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it will be ignored.<br>";
        text_field += "If ExecuteSitesSerially is enabled, the FunctionCall will be executed ";
        text_field += "for each site prior to the test.";
        SetParameterAttribute("CallToStopPattern", "description", text_field);
        SetParameterAttribute("CallToStopPattern", "parameter-group", "Measurement\nSetup");

// Parameter Group: PostSetup
        AddInputParameter(LevelsSetup, "LevelsSetup");
        text_field = "LevelsSetup - Optional Levels object executed prior to performing the test";
        SetParameterAttribute("LevelsSetup", "tooltip", text_field);
        text_field = "LevelsObject - An optional Levels object to be executed prior to performing the test.<br>";
        text_field += "If ExecuteSitesSerially is enabled, the Levels object will be executed for each site prior to the test.";
        SetParameterAttribute("LevelsSetup", "description", text_field);
        SetParameterAttribute("LevelsSetup", "parameter-group", "PostSetup");

        AddInputParameter(CallAfterSetup, "CallAfterSetup");
        text_field = "CallAfterSetup - Optional FunctionCall executed prior to performing the test";
        SetParameterAttribute("CallAfterSetup", "tooltip", text_field);
        text_field = "CallAfterSetup - An optional FunctionCall object allowing execution of any ";
        text_field += "valid Unison function. This routine will be executed after execution of ";
        text_field += "the optional LevelsObject, but prior to performing any preset activities or ";
        text_field += "performing the test.<br>";
        text_field += "If the CallAfterSetup routine has a return type of TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it's return value will be included in the block test result:";
        text_field += "<table border=1><tr><td><b>Return Value</b></td><td><b>Previous Block Test Result</b></td>";
        text_field += "<td><b>Resultant Block Test Result</b></td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>TM_NOTEST</td><td>TM_PASS</td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>Not TM_NOTEST</td><td>no change</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>TM_NOTEST or TM_PASS</td><td>FunctionCall result</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>Not (TM_NOTEST or TM_PASS)</td><td>no change</td></tr></table>";
        text_field += "If the block test return type is other than TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it will be ignored.<br>";
        text_field += "If ExecuteSitesSerially is enabled, the FunctionCall will be executed ";
        text_field += "for each site prior to the test.";
        SetParameterAttribute("CallAfterSetup", "description", text_field);
        SetParameterAttribute("CallAfterSetup", "parameter-group", "PostSetup");

// Parameter Group: Measurement
        AddInputParameter(RowEnable, "RowEnable", "TRUE");
        text_field = "RowEnable - Enable measurement of this row";
        SetParameterAttribute("RowEnable", "tooltip", text_field);
        text_field = "RowEnable - Set to TRUE to perform the measurement in this row.<br>";
        text_field += "A disabled row does not contribute to the result of the method.<br>";
        text_field += "The default value for this parameter is TRUE.";
        SetParameterAttribute("RowEnable", "description", text_field);
        SetParameterAttribute("RowEnable", "parameter-group", "Measurement");

        AddInputParameter(MeasureType, "MeasureType");
        text_field = "MeasureType - Selects the measurement to perform";
        SetParameterAttribute("MeasureType", "tooltip", text_field);
        text_field = "MeasureType - A required LIN_MEAS_ENUM expression identifying the LIN timing measurement to perform in this row.<br>";
        text_field += "Refer to LINTimingTest method in the \"Supplied Test Methods\" section of \"Unison APIs\" document for additional timing diagram information describing these measurements:<br>";
        text_field += "Available measurement selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>T_TX_PDR</td><td>Transmit propagation delay rising edge (dominant to recessive)<br>From the rising edge TXD signal (defined by FromLevel) to the rising edge LIN bus signal crossing the recessive state level (V_th_rec, defined by ToLevel in absolute voltage or percentage of V_BUS_SWING level)</td></tr><br>";
        text_field += "<tr><td>T_TX_PDF</td><td>Transmit propagation delay falling edge (recessive to dominant)<br>From the falling edge TXD signal (defined by FromLevel) to the falling edge LIN bus signal crossing the dominant state level (V_th_dom, defined by ToLevel in absolute voltage or percentage of V_BUS_SWING level)</td></tr><br>";
        text_field += "<tr><td>T_RX_PDR</td><td>Receiver propagation delay rising edge (dominant to recessive)<br>From the rising edge LIN bus signal crossing the recessive state level (V_th_rec, defined by FromLevel) to the rising edge RXD signal (defined by ToLevel in absolute voltage level)</td></tr><br>";
        text_field += "<tr><td>T_RX_PDF</td><td>Receiver propagation delay falling edge (recessive to dominant)<br>From the falling edge LIN bus signal crossing the dominant state level (V_th_dom, defined by FromLevel) to the falling edge RXD signal (defined by ToLevel in absolute voltage level)</td></tr><br>";
        text_field += "<tr><td>DUTY_CYCLE</td><td>Duty cycle D1, D2, D3 and D4 as defined in the LIN specification 2.x.<br>Measured using T_BUS_REC.</td></tr><br>";
        text_field += "<tr><td>T_BUS_DOM</td><td>Time duration for the dominant state of the LIN bus signal<br>From the falling edge dominant state level (V_th_dom, defined by FromLevel) to the rising edge recessive state level (V_th_rec, defined by ToLevel in absolute voltage level)</td></tr><br>";
        text_field += "<tr><td>T_BUS_REC</td><td>Time duration for the recessive state of the LIN bus signal<br>From the rising edge recessive state level (V_th_rec, defined by FromLevel) to the falling edge dominant state level (V_th_dom, defined by ToLevel in absolute voltage level)</td></tr><br>";
        text_field += "<tr><td>T_BUS_RISE</td><td>Rise time of the LIN bus signal<br>Measured for the given FromLevel and ToLevel on the rising edge of the LIN bus signal (in absolute voltage or percentage of V_BUS_SWING level)</td></tr><br>";
        text_field += "<tr><td>T_BUS_FALL</td><td>Fall time of the LIN bus signal<br>Measured for the given FromLevel and ToLevel on the falling edge of the LIN bus signal (in absolute voltage or percentage of V_BUS_SWING level)</td></tr><br>";
        text_field += "<tr><td>SLEW_RATE_RISE</td><td>Slew rate of the LIN bus rising signal<br>Measured by taking the (ToLevel-FromLevel)/T_BUS_RISE in V/us unit (in absolute voltage or percentage of V_BUS_SWING level)</td></tr><br>";
        text_field += "<tr><td>SLEW_RATE_FALL</td><td>Slew rate of the LIN bus falling signal<br>Measured by taking the (FromLevel-ToLevel)/T_BUS_FALL in V/us unit (in absolute voltage or percentage of V_BUS_SWING level)</td></tr><br>";
        text_field += "<tr><td>T_TRANS_PDR</td><td>Transmit propagation delay rising edge (dominant to recessive as defined by LIN specification 1.x)<br>From the rising edge TXD signal (defined by FromLevel) to the rising edge LIN bus signal from V_BUS_DOM level by extrapolation of 40% to 60% of the LIN bus signal. Optional ToLevel percentage allows user to define the point on the extrapolation line to use for measurement (defaults to 0%, if empty).</td></tr><br>";
        text_field += "<tr><td>T_TRANS_PDF</td><td>Transmit propagation delay falling edge (recessive to dominant as defined by LIN specification 1.x)<br>From the falling edge TXD signal (defined by FromLevel) to the falling edge LIN bus signal from V_BUS_REC level by extrapolation of 40% to 60% of the LIN bus signal. Optional ToLevel percentage allows user to define the point on the extrapolation line to use for measurement (defaults to 100%, if empty).</td></tr><br>";
        text_field += "<tr><td>T_SLOPE_RISE</td><td>Rise time of the LIN bus signal (as defined by LIN specification 1.x)<br>By default (with empty FromLevel and ToLevel) measured by extrapolation of 40% to 60% of the rising edge of the LIN bus signal across V_BUS_SWING. Optional FromLevel and ToLevel percentage allows user to define the points to use for the extrapolation.</td></tr><br>";
        text_field += "<tr><td>T_SLOPE_FALL</td><td>Fall time of the LIN bus signal (as defined by LIN specification 1.x)<br>By default (with empty FromLevel and ToLevel) measured by extrapolation of 40% to 60% of the falling edge of the LIN bus signal across V_BUS_SWING. Optional FromLevel and ToLevel percentage allows user to define the points to use for the extrapolation.</td></tr><br>";
        text_field += "<tr><td>V_BUS_DOM</td><td>Dominant voltage level of the measured LIN bus signal<br>Empty FromLevel and ToLevel required.</td></tr><br>";
        text_field += "<tr><td>V_BUS_REC</td><td>Recessive voltage level of the measured LIN bus signal<br>Empty FromLevel and ToLevel required.</td></tr><br>";
        text_field += "<tr><td>V_BUS_SWING</td><td>Voltage swing of the measured LIN bus signal (V_BUS_REC - V_BUS_DOM)<br>Empty FromLevel and ToLevel required.</td></tr><br></table><br>";
        text_field += "Uses the FromLevel and ToLevel values for making the identified measurement.";
        SetParameterAttribute("MeasureType", "description", text_field);
        SetParameterAttribute("MeasureType", "parameter-group", "Measurement");

        AddInputParameter(FromLevel, "FromLevel");
        text_field = "FromLevel - Comparator voltage level on FROM pin";
        SetParameterAttribute("FromLevel", "tooltip", text_field);
        text_field = "FromLevel - A required floating point expression of type volts (V) that ";
        text_field += "specifies the comparator level value to use for the FROM pin measurement based on the MeasureType selected.";
        SetParameterAttribute("FromLevel", "description", text_field);
        SetParameterAttribute("FromLevel", "parameter-group", "Measurement");

        AddInputParameter(ToLevel, "ToLevel");
        text_field = "ToLevel - Comparator voltage level on TO pin";
        SetParameterAttribute("ToLevel", "tooltip", text_field);
        text_field = "ToLevel - A required floating point expression of type volts (V) that ";
        text_field += "specifies the comparator level value to use for the TO pin measurement based on the MeasureType selected.";
        SetParameterAttribute("ToLevel", "description", text_field);
        SetParameterAttribute("ToLevel", "parameter-group", "Measurement");

        AddOutputParameter(PinMeasurement, "PinMeasurement");
        SetParameterAttribute("PinMeasurement", "display-if", "..ShowMeasurementResult");
        text_field = "PinMeasurement - Output parameter containing per pin timing measurement values";
        SetParameterAttribute("PinMeasurement", "tooltip", text_field);
        text_field = "PinMeasurement - Output multisite floating point array containing ";
        text_field += "per pin timing measurement values.<br>";
        text_field += "Use View -> \"Tag Names\" in TestTool to display the \"Tag Name\" column to have access to PinMeasurement as a named expression.";
        SetParameterAttribute("PinMeasurement", "description", text_field);
        SetParameterAttribute("PinMeasurement", "parameter-group", "Measurement");

        AddInputParameter(PinMeasurementLimit, "PinMeasurementLimit");
        SetParameterAttribute("PinMeasurementLimit", "restrict-type", "LimitStruct");
        text_field = "PinMeasurementLimit - Optional limit structure that defines the measurement test limits";
        SetParameterAttribute("PinMeasurementLimit", "tooltip", text_field);
        text_field = "PinMeasurementLimit - An optional limit structure which defines the test number, limits, datalog text and fail bin ";
        text_field += "for the pass/fail result of the MeasureType timing measurement.";
        SetParameterAttribute("PinMeasurementLimit", "description", text_field);
        SetParameterAttribute("PinMeasurementLimit", "parameter-group", "Measurement");

        AddOutputParameter(RowResult, "RowResult");
        text_field = "RowResult - Output parameter of TM_RESULT type containing PinMeasurementLimit result per row";
        SetParameterAttribute("RowResult", "tooltip", text_field);
        text_field = "RowResult - Output result of TM_RESULT type returned by PinMeasurementLimit test.<br>";
        text_field += "If PinMeasurementLimit are not defined, it will be set to TM_NOTEST.";
        SetParameterAttribute("RowResult", "description", text_field);
        SetParameterAttribute("RowResult", "parameter-group", "Measurement");

// Parameter Group: Simulation
        AddInputParameter(SimulatedTestResult, "SimulatedTestResult", "TM_RESULT:TM_PASS");
        SetParameterAttribute("SimulatedTestResult", "display-if", "..ShowAdditionalArgs");
        text_field = "SimulatedTestResult - Test result expression returned in simulation mode";
        SetParameterAttribute("SimulatedTestResult", "tooltip", text_field);
        text_field = "SimulatedTestResult - Test result expression returned by the block in simulation mode.<br>";
        text_field += "The default value for this parameter is TM_PASS.";
        SetParameterAttribute("SimulatedTestResult", "description", text_field);
        SetParameterAttribute("SimulatedTestResult", "parameter-group", "Simulation");

        AddInputParameter(SimulateRowResults, "SimulateRowResults", "FALSE");
        SetParameterAttribute("SimulateRowResults", "display-if", "..ShowAdditionalArgs");
        text_field = "SimulateRowResults - Use row results as method result in simulation mode";
        SetParameterAttribute("SimulateRowResults", "tooltip", text_field);
        text_field = "SimulateRowResults - Boolean value used to enable the use of measurement row results in simulation mode.<br>";
        text_field += "The default value for this parameter is FALSE.";
        SetParameterAttribute("SimulateRowResults", "description", text_field);
        SetParameterAttribute("SimulateRowResults", "parameter-group", "Simulation");

// Parameter Group: Characterization
        AddInputParameter(CharacterizationEnable, "CharacterizationEnable", "FALSE");
        SetParameterAttribute("CharacterizationEnable", "display-if", "..ShowAdditionalArgs");
        text_field = "CharacterizationEnable - Enables execution of the CharacterizationObject when set to TRUE";
        SetParameterAttribute("CharacterizationEnable", "tooltip", text_field);
        text_field = "CharacterizationEnable - Boolean expression that enables execution of the ";
        text_field += "optional CharacterizationObject when set to TRUE.<br>";
        text_field += "The default value for this parameter is FALSE.";
        SetParameterAttribute("CharacterizationEnable", "description", text_field);
        SetParameterAttribute("CharacterizationEnable", "parameter-group", "Characterization");

        AddInputParameter(CharacterizationObject, "CharacterizationObject");
        SetParameterAttribute("CharacterizationObject", "display-if", "..ShowAdditionalArgs");
        text_field = "CharacterizationObject - Optional Margin object executed when CharacterizationEnable is TRUE";
        SetParameterAttribute("CharacterizationObject", "tooltip", text_field);
        text_field = "CharacterizationObject - Optional Margin object executed when CharacterizationEnable ";
        text_field += "is set to TRUE.";
        SetParameterAttribute("CharacterizationObject", "description", text_field);
        SetParameterAttribute("CharacterizationObject", "parameter-group", "Characterization");

// Parameter Group: Cleanup
        AddInputParameter(CallAtEnd, "CallAtEnd");
        text_field = "CallAtEnd - Optional FunctionCall object executed after performing the test";
        SetParameterAttribute("CallAtEnd", "tooltip", text_field);
        text_field = "CallAtEnd - An optional FunctionCall object allowing execution of any ";
        text_field += "valid Unison function. This routine will be executed after completion of ";
        text_field += "the test execution and datalog activities.<br>";
        text_field += "If the CallAtEnd routine has a return type of TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it's return value will be included in the block test result:";
        text_field += "<table border=1><tr><td><b>Return Value</b></td><td><b>Previous Block Test Result</b></td>";
        text_field += "<td><b>Resultant Block Test Result</b></td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>TM_NOTEST</td><td>TM_PASS</td></tr>";
        text_field += "<tr><td>TM_PASS</td><td>Not TM_NOTEST</td><td>no change</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>TM_NOTEST or TM_PASS</td><td>FunctionCall result</td></tr>";
        text_field += "<tr><td>Not TM_PASS</td><td>Not (TM_NOTEST or TM_PASS)</td><td>no change</td></tr></table>";
        text_field += "If the block test return type is other than TMResultM or EnumM&lt TM_RESULT &gt, ";
        text_field += "it will be ignored.<br>";
        text_field += "If ExecuteSitesSerially is enabled, the FunctionCall will be executed ";
        text_field += "for each site after completion of the test.";
        SetParameterAttribute("CallAtEnd", "description", text_field);
        SetParameterAttribute("CallAtEnd", "parameter-group", "Cleanup");

// register breakpoints
        AddLocalBreakpoint("AfterSetup");
        AddLocalBreakpoint("AfterTest");
        AddLocalBreakpoint("OnFail");
    }
}  // namespace AUTO
