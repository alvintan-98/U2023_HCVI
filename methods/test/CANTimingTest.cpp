// *************************************************************************************
//  Module      : CANTimingTest.cpp
//  Description : CAN Timing test method
//
//  Copyright (C) LTX-Credence Corporation 2007-2018.  All rights reserved.
// *************************************************************************************

#include "CANTimingTest.h"
#include <math.h>
#include <vector>
#include <set>

namespace
{
    bool isNaN(double x)
    {
        return x != x;
    }
}

namespace AUTO
{
    using namespace std;

    CANTimingTest::PinCompareLevel::PinCompareLevel() :
            high(NAN), mid(NAN), low(NAN)
    {
    }

    bool CANTimingTest::PinCompareLevel::canMerge(const CANTimingTest::PinCompareLevel& other) const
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

    void CANTimingTest::PinCompareLevel::merge(const CANTimingTest::PinCompareLevel& other)
    {
        if (isNaN(high)) high = other.high;
        if (isNaN(mid)) mid = other.mid;
        if (isNaN(low)) low = other.low;
    }

    CANTimingTest::PinLevel::PinLevel() :
            type(UNDEFINED), rise(), fall()
    {
    }

    void CANTimingTest::PinLevel::finalize(double min, double max)
    {
        // this routine replaces unused level values (initialized as NAN) with some
        // values that does not exceeds instrument range (min, max) without
        // breaking high >= mid >= low rule.

        if (isNaN(rise.high)) {
            if (!isNaN(rise.mid))
                rise.high = rise.mid;
            else
                if (!isNaN(rise.low))
                    rise.high = rise.low;
                else
                    rise.high = max;
        }

        if (isNaN(rise.mid)) {
            if (!isNaN(rise.high))
                rise.mid = rise.high;
            else
                if (!isNaN(rise.low))
                    rise.mid = rise.low;
                else
                    rise.mid = (min + max) / 2;
        }

        if (isNaN(rise.low)) {
            if (!isNaN(rise.mid))
                rise.low = rise.mid;
            else
                if (!isNaN(rise.high))
                    rise.mid = rise.high;
                else
                    rise.mid = min;
        }

        if (isNaN(fall.high)) {
            if (!isNaN(fall.mid))
                fall.high = fall.mid;
            else
                if (!isNaN(fall.low))
                    fall.high = fall.low;
                else
                    fall.high = max;
        }

        if (isNaN(fall.mid)) {
            if (!isNaN(fall.high))
                fall.mid = fall.high;
            else
                if (!isNaN(fall.low))
                    fall.mid = fall.low;
                else
                    fall.mid = (min + max) / 2;
        }

        if (isNaN(fall.low)) {
            if (!isNaN(fall.mid))
                fall.low = fall.mid;
            else
                if (!isNaN(fall.high))
                    fall.mid = fall.high;
                else
                    fall.mid = min;
        }
    }

    bool CANTimingTest::PinLevel::canMerge(const CANTimingTest::PinLevel& other) const
    {
        if ((type != UNDEFINED) and (other.type != UNDEFINED) and (type != other.type)) return false;
        if (rise.canMerge(other.rise) == false) return false;
        if (fall.canMerge(other.fall) == false) return false;
        return true;
    }

    void CANTimingTest::PinLevel::merge(const CANTimingTest::PinLevel& other)
    {
        if (type == UNDEFINED) type = other.type;
        rise.merge(other.rise);
        fall.merge(other.fall);
    }

    CANTimingTest::LevelSetup::LevelSetup() :
            txd(), rxd(), canh(), canl(), rows()
    {
    }

    void CANTimingTest::LevelSetup::finalize(double min, double max)
    {
        txd.finalize(min, max);
        rxd.finalize(min, max);
        canh.finalize(min, max);
        canl.finalize(min, max);
    }

    bool CANTimingTest::LevelSetup::canMerge(const CANTimingTest::LevelSetup& other) const
    {
        return txd.canMerge(other.txd) and rxd.canMerge(other.rxd) and canh.canMerge(other.canh) and canl.canMerge(other.canl);
    }

    void CANTimingTest::LevelSetup::merge(const CANTimingTest::LevelSetup& other)
    {
        txd.merge(other.txd);
        rxd.merge(other.rxd);
        canh.merge(other.canh);
        canl.merge(other.canl);
        rows.push_back(other.rows[0]);
    }

    void CANTimingTest::LevelSetupMgr::merge(const CANTimingTest::LevelSetup& rowLevelSetup)
    {
        int size = levelSetups.size();

        for (int no = 0; no < size; ++no) {
            CANTimingTest::LevelSetup& noLevel = levelSetups[no];
            if (noLevel.canMerge(rowLevelSetup)) {
                noLevel.merge(rowLevelSetup);
                return;
            }
        }
        levelSetups.push_back(rowLevelSetup);
    }

    void CANTimingTest::LevelSetupMgr::finalize(double min, double max)
    {
        for (vector<CANTimingTest::LevelSetup>::iterator it = levelSetups.begin(); it != levelSetups.end(); ++it) {
            it->finalize(min, max);
        }
    }

    // If you change the namespace on a local copy of this method
    // make sure you change the name inside TMFAMILY_CLASS() below to match.
    TMFAMILY_CLASS(AUTO::CANTimingTest);

    BoolM CANTimingTest::Initialize()
    {

        numRows = MeasureType.GetSize();

        usingTxd = false;
        usingRxd = false;
        usingCanh = false;
        usingCanl = false;
        usingTref = false;

        for (int rowNo = 0; rowNo < numRows; ++rowNo) {
            if (RowEnable[rowNo]) {

                switch (MeasureType[rowNo])
                {
                    case TD_TXD_BUSDOM:
                    case TD_TXD_BUSREC:
                    case TD_TXD_CANHDOM:
                    case TD_TXD_CANHREC:
                        usingTxd = true;
                        usingCanh = true;
                        usingCanl = true;
                        break;

                    case TD_BUSDOM_RXD:
                    case TD_BUSREC_RXD:
                    case TD_CANHDOM_RXD:
                    case TD_CANHREC_RXD:
                        usingCanh = true;
                        usingCanl = true;
                        usingRxd = true;
                        break;

                    case TD_TXDL_RXDL:
                    case TD_TXDH_RXDH:
                        usingTxd = true;
                        usingRxd = true;
                        break;

                    case BUS_RISE_TIME:
                    case BUS_FALL_TIME:
                    case CANH_RISE_TIME:
                    case CANH_FALL_TIME:
                        usingCanh = true;
                        break;

                    case TD_TXD_CANLDOM:
                    case TD_TXD_CANLREC:
                        usingTxd = true;
                        usingCanl = true;
                        break;

                    case TD_CANLDOM_RXD:
                    case TD_CANLREC_RXD:
                        usingCanl = true;
                        usingRxd = true;
                        break;

                    case CANL_RISE_TIME:
                    case CANL_FALL_TIME:
                        usingCanl = true;
                        break;

                    default:
                        break;
                }
            }
        }

        userPins = PinML();
        if (TXD.Valid()) userPins += TXD;
        if (CANH.Valid()) userPins += CANH;
        if (CANL.Valid()) userPins += CANL;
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

        if (usingCanh) {
            usedPins += CANH;
            numPins = max(numPins, CANH.GetNumPins());
        }

        if (usingCanl) {
            usedPins += CANL;
            numPins = max(numPins, CANL.GetNumPins());
        }

        busPins = PinML();
        if (CANH.Valid()) busPins += CANH;
        if (CANL.Valid()) busPins += CANL;

        levelSetupMgr.levelSetups.clear();

        for (int rowNo = 0; rowNo < numRows; ++rowNo) {
            if (RowEnable[rowNo]) {
                CANTimingTest::LevelSetup rowLevelSetup;

                switch (MeasureType[rowNo])
                {
                    case TD_TXD_BUSDOM:
                        if (usingTxd) {
                            rowLevelSetup.txd.type = SINGLE_ENDED;
                            rowLevelSetup.txd.fall.mid = FromLevel[rowNo];
                        }
                        rowLevelSetup.canh.type = DIFFERENTIAL;
                        rowLevelSetup.canh.rise.mid = ToLevel[rowNo];
                        break;

                    case TD_TXD_BUSREC:
                        if (usingTxd) {
                            rowLevelSetup.txd.type = SINGLE_ENDED;
                            rowLevelSetup.txd.rise.mid = FromLevel[rowNo];
                        }
                        rowLevelSetup.canh.type = DIFFERENTIAL;
                        rowLevelSetup.canh.fall.mid = ToLevel[rowNo];
                        break;

                    case TD_BUSDOM_RXD:
                        rowLevelSetup.canh.type = DIFFERENTIAL;
                        rowLevelSetup.canh.rise.mid = FromLevel[rowNo];
                        rowLevelSetup.rxd.type = SINGLE_ENDED;
                        rowLevelSetup.rxd.fall.mid = ToLevel[rowNo];
                        break;

                    case TD_BUSREC_RXD:
                        rowLevelSetup.canh.type = DIFFERENTIAL;
                        rowLevelSetup.canh.fall.mid = FromLevel[rowNo];
                        rowLevelSetup.rxd.type = SINGLE_ENDED;
                        rowLevelSetup.rxd.rise.mid = ToLevel[rowNo];
                        break;

                    case TD_TXDL_RXDL:
                        if (usingTxd) {
                            rowLevelSetup.txd.type = SINGLE_ENDED;
                            rowLevelSetup.txd.fall.mid = FromLevel[rowNo];
                        }
                        rowLevelSetup.rxd.type = SINGLE_ENDED;
                        rowLevelSetup.rxd.fall.mid = ToLevel[rowNo];
                        break;

                    case TD_TXDH_RXDH:
                        if (usingTxd) {
                            rowLevelSetup.txd.type = SINGLE_ENDED;
                            rowLevelSetup.txd.rise.mid = FromLevel[rowNo];
                        }
                        rowLevelSetup.rxd.type = SINGLE_ENDED;
                        rowLevelSetup.rxd.rise.mid = ToLevel[rowNo];
                        break;

                    case BUS_RISE_TIME:
                        rowLevelSetup.canh.type = DIFFERENTIAL;
                        rowLevelSetup.canh.rise.low = FromLevel[rowNo];
                        rowLevelSetup.canh.rise.high = ToLevel[rowNo];
                        break;

                    case BUS_FALL_TIME:
                        rowLevelSetup.canh.type = DIFFERENTIAL;
                        rowLevelSetup.canh.fall.high = FromLevel[rowNo];
                        rowLevelSetup.canh.fall.low = ToLevel[rowNo];
                        break;

                    case TD_TXD_CANHDOM:
                        if (usingTxd) {
                            rowLevelSetup.txd.type = SINGLE_ENDED;
                            rowLevelSetup.txd.fall.mid = FromLevel[rowNo];
                        }
                        rowLevelSetup.canh.type = SINGLE_ENDED;
                        rowLevelSetup.canh.rise.mid = ToLevel[rowNo];
                        break;

                    case TD_TXD_CANHREC:
                        if (usingTxd) {
                            rowLevelSetup.txd.type = SINGLE_ENDED;
                            rowLevelSetup.txd.rise.mid = FromLevel[rowNo];
                        }
                        rowLevelSetup.canh.type = SINGLE_ENDED;
                        rowLevelSetup.canh.fall.mid = ToLevel[rowNo];
                        break;
                        break;

                    case TD_CANHDOM_RXD:
                        rowLevelSetup.canh.type = SINGLE_ENDED;
                        rowLevelSetup.canh.rise.mid = FromLevel[rowNo];
                        rowLevelSetup.rxd.type = SINGLE_ENDED;
                        rowLevelSetup.rxd.fall.mid = ToLevel[rowNo];
                        break;

                    case TD_CANHREC_RXD:
                        rowLevelSetup.canh.type = SINGLE_ENDED;
                        rowLevelSetup.canh.fall.mid = FromLevel[rowNo];
                        rowLevelSetup.rxd.type = SINGLE_ENDED;
                        rowLevelSetup.rxd.rise.mid = ToLevel[rowNo];
                        break;

                    case CANH_RISE_TIME:
                        rowLevelSetup.canh.type = SINGLE_ENDED;
                        rowLevelSetup.canh.rise.low = FromLevel[rowNo];
                        rowLevelSetup.canh.rise.high = ToLevel[rowNo];
                        break;

                    case CANH_FALL_TIME:
                        rowLevelSetup.canh.type = SINGLE_ENDED;
                        rowLevelSetup.canh.fall.high = FromLevel[rowNo];
                        rowLevelSetup.canh.fall.low = ToLevel[rowNo];
                        break;

                    case TD_TXD_CANLDOM:
                        if (usingTxd) {
                            rowLevelSetup.txd.type = SINGLE_ENDED;
                            rowLevelSetup.txd.fall.mid = FromLevel[rowNo];
                        }
                        rowLevelSetup.canl.type = SINGLE_ENDED;
                        rowLevelSetup.canl.fall.mid = ToLevel[rowNo];
                        break;

                    case TD_TXD_CANLREC:
                        if (usingTxd) {
                            rowLevelSetup.txd.type = SINGLE_ENDED;
                            rowLevelSetup.txd.rise.mid = FromLevel[rowNo];
                        }
                        rowLevelSetup.canl.type = SINGLE_ENDED;
                        rowLevelSetup.canl.rise.mid = ToLevel[rowNo];
                        break;

                    case TD_CANLDOM_RXD:
                        rowLevelSetup.canl.type = SINGLE_ENDED;
                        rowLevelSetup.canl.fall.mid = FromLevel[rowNo];
                        rowLevelSetup.rxd.type = SINGLE_ENDED;
                        rowLevelSetup.rxd.fall.mid = ToLevel[rowNo];
                        break;

                    case TD_CANLREC_RXD:
                        rowLevelSetup.canl.type = SINGLE_ENDED;
                        rowLevelSetup.canl.rise.mid = FromLevel[rowNo];
                        rowLevelSetup.rxd.type = SINGLE_ENDED;
                        rowLevelSetup.rxd.rise.mid = ToLevel[rowNo];
                        break;

                    case CANL_RISE_TIME:
                        rowLevelSetup.canl.type = SINGLE_ENDED;
                        rowLevelSetup.canl.rise.low = FromLevel[rowNo];
                        rowLevelSetup.canl.rise.high = ToLevel[rowNo];
                        break;

                    case CANL_FALL_TIME:
                        rowLevelSetup.canl.type = SINGLE_ENDED;
                        rowLevelSetup.canl.fall.high = FromLevel[rowNo];
                        rowLevelSetup.canl.fall.low = ToLevel[rowNo];
                        break;

                    default:
                        break;
                }
                rowLevelSetup.rows.push_back(rowNo);
                levelSetupMgr.merge(rowLevelSetup);
            }
        }

        FloatS min = -28, max = 28;

        if (usedPins.GetNumPins() > 0) TMU.GetConstraints(usedPins[0], TMU_CONSTR_VOH, max, min);

        levelSetupMgr.finalize(min, max);

        measurePins.resize(numRows);

        for (int rowNo = 0; rowNo < numRows; ++rowNo) {

            switch (MeasureType[rowNo])
            {
                case TD_TXD_BUSDOM:     ///< td(TXD-busdom), delay time from TXD to bus dominant
                case TD_TXD_BUSREC:     ///< td(TXD-busrec), delay time from TXD to bus recessive
                case BUS_RISE_TIME:     ///< tR(bus), Rise time of the differential bus signal
                case BUS_FALL_TIME:     ///< tF(bus), Fall time of the differential bus signal
                case TD_TXD_CANHDOM:    ///< td(TXD-CANHdom), delay time from TXD to single-ended CANH dominant
                case TD_TXD_CANHREC:    ///< td(TXD-CANHrec), delay time from TXD to single-ended CANH recessive
                case CANH_RISE_TIME:    ///< tR(CANH), Rise time of the single-ended CANH signal
                case CANH_FALL_TIME:    ///< tF(CANH), Fall time of the single-ended CANH signal
                    measurePins[rowNo] = CANH;
                    break;

                case TD_BUSDOM_RXD:      ///< td(busdom-RXD), delay time from bus dominant to RXD
                case TD_BUSREC_RXD:      ///< td(busrec-RXD), delay time from bus recessive to RXD
                case TD_TXDL_RXDL:       ///< td(TXDL-RXDL) for recessive to dominant propagation delay
                case TD_TXDH_RXDH:       ///< td(TXDH-RXDH) for dominant to recessive propagation delay
                case TD_CANHDOM_RXD:     ///< td(CANHdom-RXD), delay time from single-ended CANH dominant to RXD
                case TD_CANHREC_RXD:     ///< td(CANHrec-RXD), delay time from single-ended CANH recessive to RXD
                case TD_CANLDOM_RXD:     ///< td(CANLdom-RXD), delay time from single-ended CANL dominant to RXD
                case TD_CANLREC_RXD:     ///< td(CANLrec-RXD), delay time from single-ended CANL recessive to RXD
                    measurePins[rowNo] = RXD;
                    break;

                case TD_TXD_CANLDOM:     ///< td(TXD-CANLdom), delay time from TXD to single-ended CANL dominant
                case TD_TXD_CANLREC:     ///< td(TXD-CANLrec), delay time from TXD to single-ended CANL recessive
                case CANL_RISE_TIME:     ///< tR(CANL), Rise time of the single-ended CANL signal
                case CANL_FALL_TIME:     ///< tF(CANL), Fall time of the single-ended CANL signal
                    measurePins[rowNo] = CANL;
                    break;

                default:
                    break;
            }
        }

        return true;
    }

    TMResultM CANTimingTest::DoExecute(ArrayOfFloatM1D& measurement)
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

        for (int setupNo = 0; setupNo < numSetups; ++setupNo) {
            const CANTimingTest::LevelSetup& levelSetup = levelSetupMgr.levelSetups[setupNo];

            {
                const CANTimingTest::PinLevel& level = levelSetup.txd;
                if (level.type != UNDEFINED) {
                    TMULevelStruct riseLevel(numPins, level.rise.high, level.rise.mid, level.rise.low);
                    TMULevelStruct fallLevel(numPins, level.fall.high, level.fall.mid, level.fall.low);
                    TMU.SetupWaveformMeasure(TXD, TMU_MEASURE_SE, riseLevel, fallLevel, captureDuration, Resolution, waveformType, numSamples);
                }
            }

            {
                const CANTimingTest::PinLevel& level = levelSetup.rxd;
                if (level.type != UNDEFINED) {
                    TMULevelStruct riseLevel(numPins, level.rise.high, level.rise.mid, level.rise.low);
                    TMULevelStruct fallLevel(numPins, level.fall.high, level.fall.mid, level.fall.low);
                    TMU.SetupWaveformMeasure(RXD, TMU_MEASURE_SE, riseLevel, fallLevel, captureDuration, Resolution, waveformType, numSamples);
                }
            }

            {
                const CANTimingTest::PinLevel& level = levelSetup.canh;

                if (level.type != UNDEFINED) {
                    TMULevelStruct riseLevel(numPins, level.rise.high, level.rise.mid, level.rise.low);
                    TMULevelStruct fallLevel(numPins, level.fall.high, level.fall.mid, level.fall.low);
                    if (level.type == DIFFERENTIAL)
                        TMU.SetupWaveformMeasure(CANH, TMU_MEASURE_DIFF, riseLevel, fallLevel, captureDuration, Resolution, waveformType, numSamples);
                    else
                        if (level.type == SINGLE_ENDED) TMU.SetupWaveformMeasure(CANH, TMU_MEASURE_SE, riseLevel, fallLevel, captureDuration, Resolution, waveformType, numSamples);
                }
            }

            {
                const CANTimingTest::PinLevel& level = levelSetup.canl;
                if (level.type != UNDEFINED) {
                    TMULevelStruct riseLevel(numPins, level.rise.high, level.rise.mid, level.rise.low);
                    TMULevelStruct fallLevel(numPins, level.fall.high, level.fall.mid, level.fall.low);
                    TMU.SetupWaveformMeasure(CANL, TMU_MEASURE_SE, riseLevel, fallLevel, captureDuration, Resolution, waveformType, numSamples);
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
                    test_result = DLOG.AccumulateResults(test_result, local_result); // Update test result with per site TIMEOUT result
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

            if (!timeout) {

                FloatM1D simValue(numPins, 0);
                FloatM1D result1(numPins, 0);
                FloatM1D result2(numPins, 0);

                for (vector<int>::const_iterator it = levelSetup.rows.begin(); it != levelSetup.rows.end(); ++it) {

                    int rowNo = *it;

                    if (usingTxd and !usingTref) {
                        switch (MeasureType[rowNo])
                        {
                            case TD_TXD_BUSDOM:     ///< td(TXD-busdom), delay time from TXD to bus dominant
                                TMU.ReadMeasureDelayAverage(TXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(CANH, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + txd2busDelay;
                                break;

                            case TD_TXD_BUSREC:     ///< td(TXD-busrec), delay time from TXD to bus recessive
                                TMU.ReadMeasureDelayAverage(TXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(CANH, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + txd2busDelay;
                                break;

                            case TD_TXDL_RXDL:      ///< td(TXDL-RXDL) for recessive to dominant propagation delay
                                TMU.ReadMeasureDelayAverage(TXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + txd2rxdDelay;
                                break;

                            case TD_TXDH_RXDH:      ///< td(TXDH-RXDH) for dominant to recessive propagation delay
                                TMU.ReadMeasureDelayAverage(TXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + txd2rxdDelay;
                                break;

                            case TD_TXD_CANHDOM:    ///< td(TXD-CANHdom), delay time from TXD to single-ended CANH dominant
                                TMU.ReadMeasureDelayAverage(TXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(CANH, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + txd2canhDelay;
                                break;

                            case TD_TXD_CANHREC:    ///< td(TXD-CANHrec), delay time from TXD to single-ended CANH recessive
                                TMU.ReadMeasureDelayAverage(TXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(CANH, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + txd2canhDelay;
                                break;

                            case TD_TXD_CANLDOM:    ///< td(TXD-CANLdom), delay time from TXD to single-ended CANL dominant
                                TMU.ReadMeasureDelayAverage(TXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(CANL, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + txd2canlDelay;
                                break;

                            case TD_TXD_CANLREC:    ///< td(TXD-CANLrec), delay time from TXD to single-ended CANL recessive
                                TMU.ReadMeasureDelayAverage(TXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(CANL, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + txd2canlDelay;
                                break;

                            default:
                                break;
                        }
                    }

                    if (usingTxd and usingTref) {
                        switch (MeasureType[rowNo])
                        {
                            case TD_TXD_BUSDOM:     ///< td(TXD-busdom), delay time from TXD to bus dominant
                                TMU.ReadMeasureDelayAverage(TXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, result1, simValue);
                                TMU.ReadMeasureDelayAverage(CANH, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2 - result1;
                                break;

                            case TD_TXD_BUSREC:     ///< td(TXD-busrec), delay time from TXD to bus recessive
                                TMU.ReadMeasureDelayAverage(TXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, result1, simValue);
                                TMU.ReadMeasureDelayAverage(CANH, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2 - result1;
                                break;

                            case TD_TXDL_RXDL:      ///< td(TXDL-RXDL) for recessive to dominant propagation delay
                                TMU.ReadMeasureDelayAverage(TXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2 - result1;
                                break;

                            case TD_TXDH_RXDH:      ///< td(TXDH-RXDH) for dominant to recessive propagation delay
                                TMU.ReadMeasureDelayAverage(TXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2 - result1;
                                break;

                            case TD_TXD_CANHDOM:    ///< td(TXD-CANHdom), delay time from TXD to single-ended CANH dominant
                                TMU.ReadMeasureDelayAverage(TXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, result1, simValue);
                                TMU.ReadMeasureDelayAverage(CANH, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2 - result1;
                                break;

                            case TD_TXD_CANHREC:    ///< td(TXD-CANHrec), delay time from TXD to single-ended CANH recessive
                                TMU.ReadMeasureDelayAverage(TXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, result1, simValue);
                                TMU.ReadMeasureDelayAverage(CANH, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2 - result1;
                                break;

                            case TD_TXD_CANLDOM:    ///< td(TXD-CANLdom), delay time from TXD to single-ended CANL dominant
                                TMU.ReadMeasureDelayAverage(TXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, result1, simValue);
                                TMU.ReadMeasureDelayAverage(CANL, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2 - result1;
                                break;

                            case TD_TXD_CANLREC:    ///< td(TXD-CANLrec), delay time from TXD to single-ended CANL recessive
                                TMU.ReadMeasureDelayAverage(TXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, result1, simValue);
                                TMU.ReadMeasureDelayAverage(CANL, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2 - result1;
                                break;

                            default:
                                break;
                        }
                    }

                    if (!usingTxd and usingTref) {
                        switch (MeasureType[rowNo])
                        {
                            case TD_TXD_BUSDOM:     ///< td(TXD-busdom), delay time from TXD to bus dominant
                                TMU.ReadMeasureDelayAverage(CANH, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2;
                                break;

                            case TD_TXD_BUSREC:     ///< td(TXD-busrec), delay time from TXD to bus recessive
                                TMU.ReadMeasureDelayAverage(CANH, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2;
                                break;

                            case TD_TXDL_RXDL:      ///< td(TXDL-RXDL) for recessive to dominant propagation delay
                                TMU.ReadMeasureDelayAverage(RXD, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2;
                                break;

                            case TD_TXDH_RXDH:      ///< td(TXDH-RXDH) for dominant to recessive propagation delay
                                TMU.ReadMeasureDelayAverage(RXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2;
                                break;

                            case TD_TXD_CANHDOM:    ///< td(TXD-CANHdom), delay time from TXD to single-ended CANH dominant
                                TMU.ReadMeasureDelayAverage(CANH, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2;
                                break;

                            case TD_TXD_CANHREC:    ///< td(TXD-CANHrec), delay time from TXD to single-ended CANH recessive
                                TMU.ReadMeasureDelayAverage(CANH, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2;
                                break;

                            case TD_TXD_CANLDOM:    ///< td(TXD-CANLdom), delay time from TXD to single-ended CANL dominant
                                TMU.ReadMeasureDelayAverage(CANL, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2;
                                break;

                            case TD_TXD_CANLREC:    ///< td(TXD-CANLrec), delay time from TXD to single-ended CANL recessive
                                TMU.ReadMeasureDelayAverage(CANL, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, result2, simValue);
                                measurement[rowNo] = result2;
                                break;

                            default:
                                break;
                        }
                    }

                    if (!usingTref) {
                        switch (MeasureType[rowNo])
                        {
                            case TD_BUSDOM_RXD:     ///< td(busdom-RXD), delay time from bus dominant to RXD
                                TMU.ReadMeasureDelayAverage(CANH, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + bus2rxdDelay;
                                break;

                            case TD_BUSREC_RXD:     ///< td(busrec-RXD), delay time from bus recessive to RXD
                                TMU.ReadMeasureDelayAverage(CANH, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + bus2rxdDelay;
                                break;

                            case TD_CANHDOM_RXD:    ///< td(CANHdom-RXD), delay time from single-ended CANH dominant to RXD
                                TMU.ReadMeasureDelayAverage(CANH, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + canh2rxdDelay;
                                break;

                            case TD_CANHREC_RXD:    ///< td(CANHrec-RXD), delay time from single-ended CANH recessive to RXD
                                TMU.ReadMeasureDelayAverage(CANH, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + canh2rxdDelay;
                                break;

                            case TD_CANLDOM_RXD:    ///< td(CANLdom-RXD), delay time from single-ended CANL dominant to RXD
                                TMU.ReadMeasureDelayAverage(CANL, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + canl2rxdDelay;
                                break;

                            case TD_CANLREC_RXD:    ///< td(CANLrec-RXD), delay time from single-ended CANL recessive to RXD
                                TMU.ReadMeasureDelayAverage(CANL, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + canl2rxdDelay;
                                break;

                            default:
                                break;
                        }
                    }

                    if (usingTref) {
                        switch (MeasureType[rowNo])
                        {
                            case TD_BUSDOM_RXD:     ///< td(busdom-RXD), delay time from bus dominant to RXD
                                TMU.ReadMeasureDelayAverage(CANH, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + bus2rxdDelay;
                                break;

                            case TD_BUSREC_RXD:     ///< td(busrec-RXD), delay time from bus recessive to RXD
                                TMU.ReadMeasureDelayAverage(CANH, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + bus2rxdDelay;
                                break;

                            case TD_CANHDOM_RXD:    ///< td(CANHdom-RXD), delay time from single-ended CANH dominant to RXD
                                TMU.ReadMeasureDelayAverage(CANH, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + canh2rxdDelay;
                                break;

                            case TD_CANHREC_RXD:    ///< td(CANHrec-RXD), delay time from single-ended CANH recessive to RXD
                                TMU.ReadMeasureDelayAverage(CANH, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + canh2rxdDelay;
                                break;

                            case TD_CANLDOM_RXD:    ///< td(CANLdom-RXD), delay time from single-ended CANL dominant to RXD
                                TMU.ReadMeasureDelayAverage(CANL, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + canl2rxdDelay;
                                break;

                            case TD_CANLREC_RXD:    ///< td(CANLrec-RXD), delay time from single-ended CANL recessive to RXD
                                TMU.ReadMeasureDelayAverage(CANL, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result1, simValue);
                                TMU.ReadMeasureDelayAverage(RXD, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, UTL_VOID, result2, simValue);
                                measurement[rowNo] = result2 - result1 + canl2rxdDelay;
                                break;

                            default:
                                break;
                        }
                    }

                    switch (MeasureType[rowNo])
                    {
                        case BUS_RISE_TIME:     ///< tR(bus), Rise time of the differential bus signal
                            TMU.ReadMeasureRiseTimeAverage(CANH, TMU_CMP_LOW, TMU_CMP_HIGH, result1, simValue);
                            measurement[rowNo] = result1;
                            break;

                        case BUS_FALL_TIME:     ///< tF(bus), Fall time of the differential bus signal
                            TMU.ReadMeasureFallTimeAverage(CANH, TMU_CMP_HIGH, TMU_CMP_LOW, result1, simValue);
                            measurement[rowNo] = result1;
                            break;

                        case CANH_RISE_TIME:    ///< tR(CANH), Rise time of the single-ended CANH signal
                            TMU.ReadMeasureRiseTimeAverage(CANH, TMU_CMP_LOW, TMU_CMP_HIGH, result1, simValue);
                            measurement[rowNo] = result1;
                            break;

                        case CANH_FALL_TIME:    ///< tF(CANH), Fall time of the single-ended CANH signal
                            TMU.ReadMeasureFallTimeAverage(CANH, TMU_CMP_HIGH, TMU_CMP_LOW, result1, simValue);
                            measurement[rowNo] = result1;
                            break;

                        case CANL_RISE_TIME:    ///< tR(CANL), Rise time of the single-ended CANL signal
                            TMU.ReadMeasureRiseTimeAverage(CANL, TMU_CMP_LOW, TMU_CMP_HIGH, result1, simValue);
                            measurement[rowNo] = result1;
                            break;

                        case CANL_FALL_TIME:        ///< tF(CANL), Fall time of the single-ended CANL signal
                            TMU.ReadMeasureFallTimeAverage(CANL, TMU_CMP_HIGH, TMU_CMP_LOW, result1, simValue);
                            measurement[rowNo] = result1;
                            break;

                        default:
                            break;
                    }

                    if (measurement[rowNo] < 0 and WaveformType == REPETITIVE) measurement[rowNo] += captureDuration;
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

    TMResultM CANTimingTest::Callback()
    {
        ArrayOfFloatM1D measurement = ArrayOfFloatM1D(ParamPtr->numRows, FloatM1D(ParamPtr->numPins, 0));
        return ParamPtr->DoExecute(measurement);
    }

    TM_RETURN CANTimingTest::Execute()
    {
        TMResultM local_result = TM_NOTEST;
        TMResultM test_result = TM_NOTEST;

        if (RunTime.ResetPressed()) {
            SetResult(test_result);
            return TM_HAS_RESULT;
        }

        FloatM1D txdDelay;
        FloatM1D canhDelay;
        FloatM1D canlDelay;
        FloatM1D rxdDelay;
        FloatM1D busDelay;

        if (usingTxd)  txdDelay  = +TMU.GetPathDelay(TXD, "AT1:SIGNAL");
        if (usingCanh) canhDelay = (CANBusDirection == OUTPUT ? -TMU.GetPathDelay(CANH, "AT1:SIGNAL") : +TMU.GetPathDelay(CANH, "AT1:SIGNAL"));
        if (usingCanl) canlDelay = (CANBusDirection == OUTPUT ? -TMU.GetPathDelay(CANL, "AT1:SIGNAL") : +TMU.GetPathDelay(CANL, "AT1:SIGNAL"));
        if (usingRxd)  rxdDelay  = -TMU.GetPathDelay(RXD, "AT1:SIGNAL");
        if (usingCanh and usingCanl) busDelay = (canhDelay + canlDelay) / 2;

        if (usingTxd and usingRxd) txd2rxdDelay = rxdDelay - txdDelay;
        if (usingTxd and usingCanh) txd2canhDelay = canhDelay - txdDelay;
        if (usingTxd and usingCanl) txd2canlDelay = canlDelay - txdDelay;
        if (usingTxd and usingCanh and usingCanl) txd2busDelay = busDelay - txdDelay;

        if (usingRxd and usingCanh) canh2rxdDelay = rxdDelay - canhDelay;
        if (usingRxd and usingCanl) canl2rxdDelay = rxdDelay - canlDelay;
        if (usingRxd and usingCanh and usingCanl) bus2rxdDelay = rxdDelay - busDelay;

        RowResult = ArrayOfEnumM<TM_RESULT>(numRows, TM_NOTEST);
        PinMeasurement = ArrayOfFloatM1D(numRows, FloatM1D(numPins, NAN));

        for (int rowNo = 0; rowNo < numRows; ++rowNo) {
            PinMeasurement[rowNo].SetUnits("s");
        }

        Sites SavedSites = ActiveSites;

        if (Rload == RLOAD_45) DIGITAL.SetRlv(busPins, 45);
        if (Rload == RLOAD_60) DIGITAL.SetRlv(busPins, 60);
        if (Cload == CLOAD_100pF) DIGITAL.SetClv(busPins, 100e-12);

        if ((Rload == UTL_VOID or Rload == RLOAD_NONE) and (Cload == UTL_VOID or Cload == CLOAD_NONE))
            DIGITAL.SetLoadMode(busPins, DIGITAL_LD_MODE_OFF);
        else
            if (Rload == UTL_VOID or Rload == RLOAD_NONE)
                DIGITAL.SetLoadMode(busPins, DIGITAL_LD_MODE_CLOAD);
            else
                if (Cload == UTL_VOID or Cload == CLOAD_NONE)
                    DIGITAL.SetLoadMode(busPins, DIGITAL_LD_MODE_RLOAD);
                else
                    DIGITAL.SetLoadMode(busPins, DIGITAL_LD_MODE_RCLOAD);

        if (Connection == AUTOMATIC) {
            DIGITAL.Connect(busPins, DIGITAL_CAN_DCL_TO_DUT);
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
            RunTime.Breakpoint("AfterSetup", (StringS) FormatBreakpointMessage(RunTime.GetActiveTest().GetName(), "AfterSetup", "CANTimingTest", "", UTL_VOID));

            run_time_characterization = false;
            local_result = DoExecute(PinMeasurement);
            test_result = DLOG.AccumulateResults(test_result, local_result);

            SetParamPtr();
            CallbackFunction callback(Callback);
            if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
                StringS eventStr = RunTime.BreakpointActive("AfterTest") ? "AfterTest" : "OnFail";
                RunTime.Breakpoint(eventStr, (StringS) FormatBreakpointMessage(RunTime.GetActiveTest().GetName(), eventStr, "CANTimingTest", "", local_result));
            }
            if (CharacterizationObject.Valid() && CharacterizationEnable) {
                run_time_characterization = true;
                CharacterizationObject.Execute();
                run_time_characterization = false;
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
            DIGITAL.Disconnect(busPins, DIGITAL_CAN_DCL_TO_DUT, true);
        }

        SetResult(test_result);

        return TM_HAS_RESULT;
    }

    BoolM CANTimingTest::ParamCheck()
    {
        StringS error_message;

        PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
        SyncTable sync_table = RunTime.GetActiveSyncTable();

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

        int numPinsTXD = TXD.GetNumPins();
        int numPinsRXD = RXD.GetNumPins();
        int numPinsCANH = CANH.GetNumPins();
        int numPinsCANL = CANL.GetNumPins();
        int numPins = 0;

        numPins = max(numPins, numPinsTXD);
        numPins = max(numPins, numPinsRXD);
        numPins = max(numPins, numPinsCANH);
        numPins = max(numPins, numPinsCANL);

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

        if (numPinsCANH > 0) {

            if (!LTXC::VerifyBasicTypes(CANH, DIGITAL_PINS) && !LTXC::VerifyBasicTypes(CANH, TMU_PINS)) {
                error_message = "CANH pins type must be ";
                error_message += "DIGITAL_PINS or TMU_PINS. ";
                error_message += "All pins must be of the same type.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, CANH, NO_SITES, CANH);
                return false;
            }

            if (numPinsCANH != numPins) {
                error_message = "Number of all defined pins should be the same. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, CANH, NO_SITES, CANH);
                return false;
            }

            BoolS pinValid = true;
            for (int pinNo = 0; pinNo < CANH.GetNumPins() && pinValid; ++pinNo) {
                IntM slotNo = CANH[pinNo].GetSlotNumber();
                BoolS slotValid;
                for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End() && pinValid; ++site_iter) {
                    SITE SiteNo = site_iter.GetValue();
                    StringS1D hwType = SYS.GetHardwareType(slotNo[SiteNo], slotValid);

                    if (slotValid) {
                        pinValid = (hwType[0] == "AT1x");
                        if (!pinValid) {
                            error_message = "Only AT1x DUT pins are allowed as CANH pins. ";
                            ERR.ReportError(ERR_INVALID_PIN, error_message, CANH, NO_SITES, CANH);
                            return false;
                        }
                    }
                }
            }
        }

        if (numPinsCANL > 0) {

            if (!LTXC::VerifyBasicTypes(CANL, DIGITAL_PINS) && !LTXC::VerifyBasicTypes(CANL, TMU_PINS)) {
                error_message = "CANL pins type must be ";
                error_message += "DIGITAL_PINS or TMU_PINS. ";
                error_message += "All pins must be of the same type.";
                ERR.ReportError(ERR_INVALID_PIN, error_message, CANL, NO_SITES, CANL);
                return false;
            }

            if (numPinsCANL != numPins) {
                error_message = "Number of all defined pins should be the same. ";
                ERR.ReportError(ERR_INVALID_PIN, error_message, CANL, NO_SITES, CANL);
                return false;
            }

            BoolS pinValid = true;
            for (int pinNo = 0; pinNo < CANL.GetNumPins() && pinValid; ++pinNo) {
                IntM slotNo = CANL[pinNo].GetSlotNumber();
                BoolS slotValid;
                for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End() && pinValid; ++site_iter) {
                    SITE SiteNo = site_iter.GetValue();
                    StringS1D hwType = SYS.GetHardwareType(slotNo[SiteNo], slotValid);

                    if (slotValid) {
                        pinValid = (hwType[0] == "AT1x");
                        if (!pinValid) {
                            error_message = "Only AT1x DUT pins are allowed as CANL pins. ";
                            ERR.ReportError(ERR_INVALID_PIN, error_message, CANL, NO_SITES, CANL);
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

        std::set<MEAS_ENUM> canDoMeasure;

        if ((numPinsTXD or TimeReference == INSTRUMENT_TIME_REF) and (CANBusDirection == OUTPUT)) {
            if (numPinsCANH) {
                canDoMeasure.insert(TD_TXD_CANHDOM);
                canDoMeasure.insert(TD_TXD_CANHREC);
            }

            if (numPinsCANL) {
                canDoMeasure.insert(TD_TXD_CANLDOM);
                canDoMeasure.insert(TD_TXD_CANLREC);
            }
            if (numPinsCANH and numPinsCANL) {
                canDoMeasure.insert(TD_TXD_BUSDOM);
                canDoMeasure.insert(TD_TXD_BUSREC);
            }

            if (numPinsRXD) {
                canDoMeasure.insert(TD_TXDL_RXDL);
                canDoMeasure.insert(TD_TXDH_RXDH);
            }
        }

        if (numPinsCANH) {
            canDoMeasure.insert(CANH_RISE_TIME);
            canDoMeasure.insert(CANH_FALL_TIME);
        }

        if (numPinsCANL) {
            canDoMeasure.insert(CANL_RISE_TIME);
            canDoMeasure.insert(CANL_FALL_TIME);
        }

        if (numPinsCANH and numPinsCANL) {
            canDoMeasure.insert(BUS_RISE_TIME);
            canDoMeasure.insert(BUS_FALL_TIME);
        }

        if (numPinsRXD) {
            if (numPinsCANH) {
                canDoMeasure.insert(TD_CANHDOM_RXD);
                canDoMeasure.insert(TD_CANHREC_RXD);
            }

            if (numPinsCANL) {
                canDoMeasure.insert(TD_CANLDOM_RXD);
                canDoMeasure.insert(TD_CANLREC_RXD);
            }
            if (numPinsCANH and numPinsCANL) {
                canDoMeasure.insert(TD_BUSDOM_RXD);
                canDoMeasure.insert(TD_BUSREC_RXD);
            }
        }

        for (IntS rowNo = 0; rowNo < MeasureType.GetSize(); ++rowNo) {
            if (RowEnable[rowNo]) {
                if (canDoMeasure.find(MeasureType[rowNo]) == canDoMeasure.end()) {
                    error_message = "The " + MeasureType[rowNo].GetText() + " cannot be performed with set of defined pins and CANBusDirection. ";
                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureType, rowNo, NO_SITES, UTL_VOID);
                    return false;
                }

                if (FromLevel[rowNo].GetUnits() != "V") {
                    error_message = "FromLevel must be of type Volts.";
                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, FromLevel, rowNo, NO_SITES, UTL_VOID);
                    return false;
                }

                if (ToLevel[rowNo].GetUnits() != "V") {
                    error_message = "ToLevel must be of type Volts.";
                    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, ToLevel, rowNo, NO_SITES, UTL_VOID);
                    return false;
                }

                switch (MeasureType[rowNo])
                {
                    case BUS_RISE_TIME:
                    case CANH_RISE_TIME:
                    case CANL_RISE_TIME:
                        if (FromLevel[rowNo] > ToLevel[rowNo]) {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel must be less than ToLevel. ";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureType, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        break;

                    case BUS_FALL_TIME:
                    case CANH_FALL_TIME:
                    case CANL_FALL_TIME:
                        if (FromLevel[rowNo] < ToLevel[rowNo]) {
                            error_message = "For " + MeasureType[rowNo].GetText() + " measurement FromLevel must be greater than ToLevel. ";
                            ERR.ReportError(ERR_INVALID_PARAMETER, error_message, MeasureType, rowNo, NO_SITES, UTL_VOID);
                            return false;
                        }
                        break;
                }
            }
        }

        return true;
    }

    CANTimingTest *CANTimingTest::ParamPtr;

    CANTimingTest::CANTimingTest() :
            usingTref(false), usingTxd(false), usingRxd(false), usingCanh(false), usingCanl(false), numSamples(1), run_time_characterization(false), numPins(0), numRows(0)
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

        AddInputParameter(Connection, "Connection", "CONNECTION_CTRL:AUTOMATIC");
        SetParameterAttribute("Connection", "display-if", "..ShowAdditionalArgs");
        text_field = "Connection - Control of connection and disconnection of test pins (TXD, CANH, CANL, RXD)";
        SetParameterAttribute("Connection", "tooltip", text_field);
        text_field = "Connection - CONNECTION_CTRL expression that defines the connection and disconnection of TestPins by the test method.<br>";
        text_field += "Available connection control selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>NO_CHANGE</td><td>Test method makes no changes to connection state of the pins for measurements</td></tr>";
        text_field += "<tr><td>AUTOMATIC</td><td>Test method makes connection of pins before the measurements and disconnection of pins after the measurements</td></tr></table><br>";
        text_field += "The default value for this parameter is AUTOMATIC.";
        SetParameterAttribute("Connection", "description", text_field);
        SetParameterAttribute("Connection", "parameter-group", "Execution");

// Parameter Group: SetupPins
        AddInputParameter(TXD, "TXD");
        text_field = "TXD - Pin expression listing TXD pins of the CAN transreceiver DUT";
        SetParameterAttribute("TXD", "tooltip", text_field);
        text_field = "TXD - A required pin expression identifying TXD (CAN transmit data input digital) pin resource (Low for dominant and high for recessive bus states).<br>";
        text_field += "The only allowed pin types are DIGITAL_PINS and TMU_PINS. All pins must be of the same type.";
        SetParameterAttribute("TXD", "description", text_field);
        SetParameterAttribute("TXD", "parameter-group", "SetupPins");

        AddInputParameter(CANH, "CANH");
        text_field = "CANH - Pin expression listing CANH pins of the CAN transreceiver DUT";
        SetParameterAttribute("CANH", "tooltip", text_field);
        text_field = "CANH - A required pin expression identifying CANH (High-level CAN bus input/output line) pin resource.<br>";
        text_field += "The only allowed pin types are DIGITAL_PINS and TMU_PINS. All pins must be of the same type.";
        SetParameterAttribute("CANH", "description", text_field);
        SetParameterAttribute("CANH", "parameter-group", "SetupPins");

        AddInputParameter(CANL, "CANL");
        text_field = "CANL - Pin expression listing CANL pins of the CAN transreceiver DUT";
        SetParameterAttribute("CANL", "tooltip", text_field);
        text_field = "CANL - A required pin expression identifying CANL (Low-level CAN bus input/output line) pin resource.<br>";
        text_field += "The only allowed pin types are DIGITAL_PINS and TMU_PINS. All pins must be of the same type.";
        SetParameterAttribute("CANL", "description", text_field);
        SetParameterAttribute("CANL", "parameter-group", "SetupPins");

        AddInputParameter(RXD, "RXD");
        text_field = "RXD - Pin expression listing RXD pins of the CAN transreceiver DUT";
        SetParameterAttribute("RXD", "tooltip", text_field);
        text_field = "RXD - A required pin expression identifying RXD (CAN receiver data output digital) pin resource (Low for dominant and high for recessive bus states, tri-state).<br>";
        text_field += "The only allowed pin types are DIGITAL_PINS and TMU_PINS. All pins must be of the same type.";
        SetParameterAttribute("RXD", "description", text_field);
        SetParameterAttribute("RXD", "parameter-group", "SetupPins");

        AddInputParameter(TimeReference, "TimeReference", "TIME_REF_ENUM:TXD_AS_TIME_REF");
        text_field = "TimeReference - Selects a time reference for the measurements";
        SetParameterAttribute("TimeReference", "tooltip", text_field);
        text_field = "TimeReference - TIME_REF_ENUM expression selects measurement time reference type.<br>";
        text_field += "Available time reference selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>TXD_AS_TIME_REF</td><td>Use the TXD pins as time reference signal for applicable measurements</td></tr>";
        text_field += "<tr><td>INSTRUMENT_TIME_REF</td><td>Use external digital edge as time reference signal (TIME_REF) for applicable measurements</td></tr></table><br>";
        text_field += "The default value for this parameter is TXD_AS_TIME_REF.";
        SetParameterAttribute("TimeReference", "description", text_field);
        SetParameterAttribute("TimeReference", "parameter-group", "SetupPins");

        AddInputParameter(CANBusDirection, "CANBusDirection", "CAN_BUS_DIRECTION_ENUM:OUTPUT");
        text_field = "CANBusDirection - Defines the CAN bus direction for the measurements";
        SetParameterAttribute("CANBusDirection", "tooltip", text_field);
        text_field = "CANBusDirection - CAN_BUS_DIRECTION_ENUM expression selects the direction of the CAN bus for the measurements.<br>";
        text_field += "Available CAN bus direction selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>INPUT</td><td>CAN bus in the input mode</td></tr>";
        text_field += "<tr><td>OUTPUT</td><td>CAN bus in the output mode</td></tr></table><br>";
        text_field += "The default value for this parameter is OUTPUT.";
        SetParameterAttribute("CANBusDirection", "description", text_field);
        SetParameterAttribute("CANBusDirection", "parameter-group", "SetupPins");

// Parameter Group: Measurement\nSetup
        AddInputParameter(MethodOfTest, "MethodOfTest", "METHOD_OF_TEST_ENUM:ASYNCHRONOUS_DYNAMIC");
        text_field = "MethodOfTest - Selects a test methodology";
        SetParameterAttribute("MethodOfTest", "tooltip", text_field);
        text_field = "MethodOfTest - METHOD_OF_TEST_ENUM expression selects test methodology.<br>";
        text_field += "Available methods of test selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>ASYNCHRONOUS_DYNAMIC</td><td>Performs a dynamic measurement asynchronous to the looping pattern execution</td></tr>";
        text_field += "<tr><td>SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER</td><td>Performs a dynamic measurement synchronous to the pattern execution</td></tr></table><br>";
        text_field += "The default value for this parameter is ASYNCHRONOUS_DYNAMIC.";
        SetParameterAttribute("MethodOfTest", "description", text_field);
        SetParameterAttribute("MethodOfTest", "parameter-group", "Measurement\nSetup");

        AddInputParameter(TestPattern, "TestPattern");
        SetParameterAttribute("TestPattern", "display-if", "..MethodOfTest=METHOD_OF_TEST_ENUM:SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER");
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
        SetParameterAttribute("SyncReferenceName", "display-if", "..MethodOfTest=METHOD_OF_TEST_ENUM:SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER");
        text_field = "SyncReferenceName - Name of the reference trigger";
        SetParameterAttribute("SyncReferenceName", "tooltip", text_field);
        text_field = "SyncReferenceName - String expression identifying the reference trigger ";
        text_field += "name, in the active SyncTable, to be connected to the measurement instrument pins (TXD, CANH, CANL, RXD).<br>";
        text_field += "If SyncReferenceName is provided, TMU.SetTrigger(TestPins, TMU_TRIGGER_ON_SYNCREF, SyncReferenceName) will be made before measurement.<br>";
        text_field += "If SyncReferenceName is left empty, TMU.SetTrigger(TestPins, TestPins, TMU_TRIGGER_IMMEDIATE) will be made before measurement.<br>";
        text_field += "Valid only with MethodOfTest set to SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER.";
        SetParameterAttribute("SyncReferenceName", "description", text_field);
        SetParameterAttribute("SyncReferenceName", "parameter-group", "Measurement\nSetup");
        SetParameterAttribute("SyncReferenceName", "use-finders", "SyncReference");

        AddInputParameter(WaveformType, "WaveformType", "WAVEFORM_TYPE_ENUM:REPETITIVE");
        text_field = "WaveformType - Selects the measurement signal waveform type";
        SetParameterAttribute("WaveformType", "tooltip", text_field);
        text_field = "WaveformType - WAVEFORM_TYPE_ENUM expression selects measurement waveform type.<br>";
        text_field += "Available waveform type selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>REPETITIVE</td><td>Measurement signal is of repetitive waveform type (repetition rate defined by SignalFrequency)</td></tr>";
        text_field += "<tr><td>SINGLE_SHOT</td><td>Measurement signal is of non-repetitive (single-shot) waveform type</td></tr></table><br>";
        text_field += "The default value for this parameter is REPETITIVE.";
        SetParameterAttribute("WaveformType", "description", text_field);
        SetParameterAttribute("WaveformType", "parameter-group", "Measurement\nSetup");

        AddInputParameter(SignalFrequency, "SignalFrequency", "2MHz");
        SetParameterAttribute("SignalFrequency", "display-if", "..WaveformType=WAVEFORM_TYPE_ENUM:REPETITIVE");
        text_field = "SignalFrequency - Expected measurement signal repetition rate in frequency";
        SetParameterAttribute("SignalFrequency", "tooltip", text_field);
        text_field = "SignalFrequency - A floating point expression of type Hz that represents the repeating waveform frequency for an undersampling measurement.<br>";
        text_field += "Valid only with WaveformType set to REPETITIVE.<br>";
        text_field += "The default value for this parameter is 2MHz.";
        SetParameterAttribute("SignalFrequency", "description", text_field);
        SetParameterAttribute("SignalFrequency", "parameter-group", "Measurement\nSetup");

        AddInputParameter(CaptureDuration, "CaptureDuration", "500ns");
        SetParameterAttribute("CaptureDuration", "display-if", "..WaveformType=WAVEFORM_TYPE_ENUM:SINGLE_SHOT");
        text_field = "CaptureDuration - Capture window duration for the measurement";
        SetParameterAttribute("CaptureDuration", "tooltip", text_field);
        text_field = "CaptureDuration - A floating point expression of type seconds that represents the time duration for the waveform to capture for single-shot measurement.<br>";
        text_field += "Valid only with WaveformType set to SINGLE_SHOT.<br>";
        text_field += "The default value for this parameter is 500ns.";
        SetParameterAttribute("CaptureDuration", "description", text_field);
        SetParameterAttribute("CaptureDuration", "parameter-group", "Measurement\nSetup");

        AddInputParameter(Resolution, "Resolution", "1ns");
        text_field = "Resolution - Minimum resolution (sample rate) for the signal measurement";
        SetParameterAttribute("Resolution", "tooltip", text_field);
        text_field = "Resolution - Required floating point expression of type seconds that defines the minimum waveform capture sample rate resolution to use for performing the timing measurements.<br>";
        text_field += "The default value for this parameter is 1ns.";
        SetParameterAttribute("Resolution", "description", text_field);
        SetParameterAttribute("Resolution", "parameter-group", "Measurement\nSetup");

        AddInputParameter(Rload, "Rload", "RLOAD_ENUM:RLOAD_60");
        text_field = "Rload - Selects resistive load value for measurement";
        SetParameterAttribute("Rload", "tooltip", text_field);
        text_field = "Rload - RLOAD_ENUM expression selects the resistive load selection for the measurement.<br>";
        text_field += "Available resistor load selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>RLOAD_NONE</td><td>No resistive load selected between CANH and CANL bus pins</td></tr>";
        text_field += "<tr><td>RLOAD_45</td><td>Resistive load of 45ohm between CANH and CANL bus pins</td></tr>";
        text_field += "<tr><td>RLOAD_60</td><td>Resistive load of 60ohm between CANH and CANL bus pins</td></tr></table><br>";
        text_field += "The default value for this parameter is RLOAD_60.";
        SetParameterAttribute("Rload", "description", text_field);
        SetParameterAttribute("Rload", "parameter-group", "Measurement\nSetup");

        AddInputParameter(Cload, "Cload", "CLOAD_ENUM:CLOAD_100pF");
        text_field = "Cload - Selects capacitive load value for measurement";
        SetParameterAttribute("Cload", "tooltip", text_field);
        text_field = "Cload - CLOAD_ENUM expression selects the capacitive load selection for the measurement.<br>";
        text_field += "Available capacitive load selections are:";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>CLOAD_NONE</td><td>No capacitive load selected between CANH and CANL bus pins</td></tr>";
        text_field += "<tr><td>CLOAD_100pF</td><td>Capacitive load of 100pF between CANH and CANL bus pins</td></tr></table><br>";
        text_field += "The default value for this parameter is CLOAD_100pF.";
        SetParameterAttribute("Cload", "description", text_field);
        SetParameterAttribute("Cload", "parameter-group", "Measurement\nSetup");

        AddInputParameter(CallToStartPattern, "CallToStartPattern");
        SetParameterAttribute("CallToStartPattern", "display-if", "..MethodOfTest=METHOD_OF_TEST_ENUM:SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER AND ..ShowAdditionalArgs");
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
        SetParameterAttribute("CallToStopPattern", "display-if", "..MethodOfTest=METHOD_OF_TEST_ENUM:SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER AND ..ShowAdditionalArgs");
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
        text_field = "MeasureType - A required MEAS_ENUM expression identifying the CAN timing measurement to perform in this row.<br>";
        text_field = "Refer to CANTimingTest method in the \"Supplied Test Methods\" section of \"Unison APIs\" document for additional timing diagram information describing these measurements:<br>";
        text_field += "<table border=1><tr><td><b>Value</b></td><td><b>Description</b></td></tr>";
        text_field += "<tr><td>TD_TXD_BUSDOM</td><td>Delay time from TXD to bus dominant<br>td(TXD-busdom)<br>From the falling edge TXD signal (defined by FromLevel) to the rising edge CAN bus signal crossing the dominant state level (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>TD_TXD_BUSREC</td><td>Delay time from TXD to bus recessive<br>td(TXD-busrec)<br>From the rising edge TXD signal (defined by FromLevel) to the falling edge CAN bus signal crossing the recessive state level (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>TD_BUSDOM_RXD</td><td>Delay time from bus dominant to RXD<br>td(busdom-RXD)<br>From the rising edge CAN bus signal crossing the dominant state level (defined by FromLevel) to the falling edge RXD signal (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>TD_BUSREC_RXD</td><td>Delay time from bus recessive to RXD<br>td(busrec-RXD)<br>From the falling edge CAN bus signal crossing the recessive state level (defined by FromLevel) to the rising edge RXD signal (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>TD_TXDL_RXDL</td><td>Delay time from TXD low to RXD low (for recessive to dominant propagation delay)<br>td(TXDL-RXDL)<br>From the falling edge TXD signal (defined by FromLevel) to the falling edge RXD signal (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>TD_TXDH_RXDH</td><td>Delay time from TXD high to RXD high (for dominant to recessive propagation delay)<br>td(TXDH-RXDH)<br>From the rising edge TXD signal (defined by FromLevel) to the rising edge RXD signal (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>BUS_RISE_TIME</td><td>Rise time of the CAN differential bus signal<br>tR(bus)<br>For the given FromLevel and ToLevel on the rising edge of the CAN differential bus signal</td></tr>";
        text_field += "<tr><td>BUS_FALL_TIME</td><td>Fall time of the CAN differential bus signal<br>tF(bus)<br>For the given FromLevel and ToLevel on the falling edge of the CAN differential bus signal</td></tr>";
        text_field += "<tr><td>TD_TXD_CANHDOM</td><td>Delay time from TXD to single-ended CANH dominant<br>td(TXD-CANHdom)<br>From the falling edge TXD signal (defined by FromLevel) to the rising edge CANH single-ended signal crossing the dominant state level (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>TD_TXD_CANHREC</td><td>Delay time from TXD to single-ended CANH recessive<br>td(TXD-CANHrec)<br>From the rising edge TXD signal (defined by FromLevel) to the falling edge CANH bus signal crossing the recessive state level (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>TD_CANHDOM_RXD</td><td>Delay time from single-ended CANH dominant to RXD<br>td(CANHdom-RXD)<br>From the rising edge CANH single-ended signal crossing the dominant state level (defined by FromLevel) to the falling edge RXD signal (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>TD_CANHREC_RXD</td><td>Delay time from single-ended CANH recessive to RXD<br>td(CANHrec-RXD)<br>From the falling edge CANH single-ended signal crossing the recessive state level (defined by FromLevel) to the rising edge RXD signal (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>CANH_RISE_TIME</td><td>Rise time of the single-ended CANH signal<br>tR(CANH)<br>For the given FromLevel and ToLevel on the rising edge of the CANH single-ended signal</td></tr>";
        text_field += "<tr><td>CANH_FALL_TIME</td><td>Fall time of the single-ended CANH signal<br>tF(CANH)<br>For the given FromLevel and ToLevel on the falling edge of the CANH single-ended signal</td></tr>";
        text_field += "<tr><td>TD_TXD_CANLDOM</td><td>Delay time from TXD to single-ended CANL dominant<br>td(TXD-CANLdom)<br>From the falling edge TXD signal (defined by FromLevel) to the falling edge CANL single-ended signal crossing the dominant state level (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>TD_TXD_CANLREC</td><td>Delay time from TXD to single-ended CANL recessive<br>td(TXD-CANLrec)<br>From the rising edge TXD signal (defined by FromLevel) to the rising edge CANL bus signal crossing the recessive state level (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>TD_CANLDOM_RXD</td><td>Delay time from single-ended CANL dominant to RXD<br>td(CANLdom-RXD)<br>From the falling edge CANL single-ended signal crossing the dominant state level (defined by FromLevel) to the falling edge RXD signal (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>TD_CANLREC_RXD</td><td>Delay time from single-ended CANL recessive to RXD<br>td(CANLrec-RXD)<br>From the rising edge CANL single-ended signal crossing the recessive state level (defined by FromLevel) to the rising edge RXD signal (defined by ToLevel)</td></tr>";
        text_field += "<tr><td>CANL_RISE_TIME</td><td>Rise time of the single-ended CANL signal<br>tR(CANL)<br>For the given FromLevel and ToLevel on the rising edge of the CANL single-ended signal</td></tr>";
        text_field += "<tr><td>CANL_FALL_TIME</td><td>Fall time of the single-ended CANL signal<br>tF(CANL)<br>For the given FromLevel and ToLevel on the falling edge of the CANL single-ended signal</td></tr></table><br>";
        text_field += "Uses the FromLevel and ToLevel values for making the identified measurement.";
        SetParameterAttribute("MeasureType", "description", text_field);
        SetParameterAttribute("MeasureType", "parameter-group", "Measurement");

        AddInputParameter(FromLevel, "FromLevel");
        text_field = "FromLevel - Comparator voltage level on FROM pin";
        SetParameterAttribute("FromLevel", "tooltip", text_field);
        text_field = "FromLevel - A required floating point expression of type Volts that ";
        text_field += "specifies the comparator level value to use for the FROM pin measurement based on the MeasureType selected.";
        SetParameterAttribute("FromLevel", "description", text_field);
        SetParameterAttribute("FromLevel", "parameter-group", "Measurement");

        AddInputParameter(ToLevel, "ToLevel");
        text_field = "ToLevel - Comparator voltage level on TO pin";
        SetParameterAttribute("ToLevel", "tooltip", text_field);
        text_field = "ToLevel - A required floating point expression of type Volts that ";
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

// initialize class variables
        run_time_characterization = false;
    }
}  // namespace AUTO
