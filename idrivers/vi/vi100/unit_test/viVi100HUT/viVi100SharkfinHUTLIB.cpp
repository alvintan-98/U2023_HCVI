/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// viVi100SharkfinHUTLIB.cpp
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Only one channel of one bank can be used at a time to test the sharkfin load board for Kelvin Testing.
// The Kelvin test only uses Ch1, Ch9, Ch17, and Ch25.
//-----------------------------------------------------------------------------

#include "../viVi100UT.h" // code shared by EUT and HUT
#include "testerbus/manager/TesterItf.h"  // for SimTraceLogging
#include "unit_test/UnitTestDebug.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace VI100_VI_UT;
using namespace LTXC::VI100_SUP_LIB;
using namespace VI100SHARKFIN;

#define XADC_AMUX_GND // FIXME: Workaround to ground Analog MUX, or some measurement would be far as expected. (wait for 03)
//#define VI100_DEBUG_ACTIVE_SETTLE
//#define VI100_DEBUG_HOT_SWITCH

namespace {
  /* verbose levels:
     0 - test names
     1 - fail + all of above
     2 - subtest names + all of above   <-  should be the default
     3 - subtest3 names + cout objects + all of above
     4 - all calls + P/F + all of above + trigger debug
     5 - expected vs actual + all of above
  */

    // Configuration
    constexpr unsigned PHX_VI100_16_PN(1855);
    constexpr unsigned PHX_VI100_32_PN(1854);
    const std::string TEST_BOARD_VI100_32("VI100_BOARD_32_CH");

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    int  ActSettleTime_us(0);
    uint32_t  ActSettleTimeVal(0);
#endif
    bool EnableDefaultValuesCheck(false);
    bool EnableCalibrationByPass(false);
    const std::vector<int> allTestChans = {1, 9, 17, 25};
    constexpr int NUM_CHANNELS_PER_RLY = 4;
    constexpr int NUM_RLYS = 8; //portA only
    const StringS sharkfinChRly("ChRly");
    const std::string sharkfinRly[NUM_RLYS][2] = {
        //  HF    HS
        { "K21", "U8"}, // ch1-4
        { "K23", "U8"}, // ch5-8
        { "K25", "U12"}, // ch9-12
        {  "K7", "U12"}, // ch13-16
        { "K11", "U16"}, // ch17-20
        { "K17", "U16"}, // ch21-24
        { "K37", "U20"}, // ch25-28
        { "K39", "U20"}, // ch29-32
    };

    const StringS sharkfinLoadRly[NUM_RLYS] = {
        { "K12"}, // ch1-8
        { "K18"}, // ch9-16
        {  "K8"}, // ch17-24
        { "K15"}, // ch25-32
    };

    const PinML allPinsGroup("pinsA + shared_PinsA");

    VI100Sharkfin sharkfinObj(false);

    int loopNo(0); // shall be modified only in TEST(InitializeAdapterBoard) which cannot be skipped

    FloatM1D GetKelvinPrecision(const FloatM1D& expvalM1D)
    {
        constexpr double percentage(0.05);
        constexpr double toleranceConstTerm(2e-3);

        const unsigned numSamples(expvalM1D.GetSize());
        FloatM1D kelvinTestToleranceM1D(numSamples);

        const Sites savedSites(ActiveSites);
        for (SiteIter sIter(savedSites.Begin()); !sIter.End(); ++sIter) {
            SITE site(sIter.GetValue());
            FloatS1DRef kelvinTestToleranceS1D(kelvinTestToleranceM1D[site]);
            FloatS1D expvalS1D(expvalM1D[site]);

            double* ptrToleranceS1DS(nullptr);
            double* ptrToleranceS1DE(nullptr);
            double* ptrExpValS1DS(nullptr);
            double* ptrExpValS1DE(nullptr);
            kelvinTestToleranceS1D.GetPointers(ptrToleranceS1DS, ptrToleranceS1DE);
            expvalS1D.GetPointers(ptrExpValS1DS, ptrExpValS1DE);

            for (unsigned idx = 0; idx < numSamples; ++idx) {
                if (ptrExpValS1DS[idx] == UTL_VOID_VALUE)
                    ptrToleranceS1DS[idx] = 0;
                else
                    ptrToleranceS1DS[idx] = (ptrExpValS1DS[idx] > 0) ? (ptrExpValS1DS[idx] * percentage + toleranceConstTerm) : (ptrExpValS1DS[idx] * percentage - toleranceConstTerm);
            }
        }
        return kelvinTestToleranceM1D;
    }

    class SharkfinBoard {
    public:
        static void appendHFRelay(std::ostringstream &ss, const int chan) {
            int idx = (chan - 1) / NUM_CHANNELS_PER_RLY;
            if (idx >= 0 && idx < NUM_RLYS) {
                ss << (ss.str().empty() ? sharkfinRly[idx][0] : "," + std::string(sharkfinRly[idx][0]));
            }
        }

        static void appendHSRelay(std::ostringstream &ss, const int chan) {
            int idx = (chan - 1) / NUM_CHANNELS_PER_RLY;
            if (idx >= 0 && idx < NUM_RLYS) {
                ss << (ss.str().empty() ? sharkfinRly[idx][1] : "," + std::string(sharkfinRly[idx][1]));
            }
        }

        static std::string getPinsARelays() {
            std::ostringstream ss;
            for (int chan = 0; chan < allTestChans.size(); chan++) {
                appendHFRelay(ss, allTestChans[chan]);
                appendHSRelay(ss, allTestChans[chan]);
            }
            return ss.str();
        }

        void connectRload(const int chan, const double rLoad) {
            if (rLoad == 0) return;

            const int numbersOfChannelPerGroup = 8;
            const int bankIdx = (chan - 1) / numbersOfChannelPerGroup;
            LOAD_TYPE loadType(R1);
            if (rLoad == 1.0) loadType = R1;
            if (rLoad == 10.0) loadType = R10;
            if (rLoad == 100.0) loadType = R100;
            if (rLoad == 1e3) loadType = R1K;
            if (rLoad == 1e4) loadType = R10K;
            if (rLoad == 1e5) loadType = R100K;
            if (rLoad == 10e6) loadType = R10M;

            connectedRload[bankIdx] = loadType;

            sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinLoadRly[bankIdx], RLY_CLOSE);
            sharkfinObj.SharkfinLoad(loadType, bankIdx, RLY_CLOSE);
        }

        void disconnectRload() {
            for (auto it = connectedRload.begin(); it != connectedRload.end();) {
                sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinLoadRly[it->first], RLY_OPEN);
                sharkfinObj.SharkfinLoad(it->second, it->first, RLY_OPEN);
                it = connectedRload.erase(it); // Erase element and get the next iterator
            }
        }

        void connectCload(const int chan, const double cLoad) {
            if (cLoad == 0) return;

            const int numbersOfChannelPerGroup = 8;
            const int bankIdx = (chan - 1) / numbersOfChannelPerGroup;
            LOAD_TYPE loadType(C1U);
            if (cLoad == 1.0e-6) loadType = C1U;
            if (cLoad == 100.0e-9) loadType = C100N;
            if (cLoad == 10.0e-9) loadType = C10N;
            if (cLoad == 1.0e-9) loadType = C1N;

            connectedCload[bankIdx] = loadType;

            sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinLoadRly[bankIdx], RLY_CLOSE);
            sharkfinObj.SharkfinLoad(loadType, bankIdx, RLY_CLOSE);
        }

        void disconnectCload() {
            for (auto it = connectedCload.begin(); it != connectedCload.end();) {
                sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinLoadRly[it->first], RLY_OPEN);
                sharkfinObj.SharkfinLoad(it->second, it->first, RLY_OPEN);
                it = connectedCload.erase(it); // Erase element and get the next iterator
            }
        }

    private:
        std::map<int, LOAD_TYPE> connectedRload; // bandIdx, loadType
        std::map<int, LOAD_TYPE> connectedCload; // bandIdx, loadType
    };

    enum class ConnectionType {
        NO_CONNECT = 0,
        HF = 1,
        HS = 2,
        LS = 4
    };

    ConnectionType operator|(ConnectionType lhs, ConnectionType rhs) {
        return static_cast<ConnectionType>(static_cast<int>(lhs) | static_cast<int>(rhs));
    }

    enum TEST_FUNC {
        FUNC_DEFAULT, // (pins, results)
        FUNC_FI,      // (pins, results, FI)
        FUNC_RLOAD,   // (pins, results, FI, Rload)
        FUNC_SDELAY,  // (pins, results, FI, Rload, Delay)
        FUNC_SDELAY_NORLOAD,  // (pins, results, FI, UTL_VOID, Delay)
        FUNC_PATH_HIGHLOW, // (pins, results, FI, Rload, Delay, VI_TEST_KELVIN_HIGHLOW)
        FUNC_PATH_HIGH,    // (pins, results, FI, Rload, Delay, VI_TEST_KELVIN_HIGH)
    };

    enum PRESET_FUNC {
        PRESET_FI,
        PRESET_FIRANGE,
        PRESET_BW,
    };

    class KelvinConnect {
    public:
        KelvinConnect(ConnectionType connection) : connection(connection) {}

        std::string getCorrespondingSharkfinRelay(const int chan) {
            std::ostringstream ss;
            if (hasHF()) {
                SharkfinBoard::appendHFRelay(ss, chan);
            }
            if (hasHS()) {
                SharkfinBoard::appendHSRelay(ss, chan);
            }
            return ss.str();
        }

        bool isLSConnected() {
            return hasLS();
        }

        TM_RESULT getTestResultLow(TEST_FUNC func=FUNC_DEFAULT, double rLoad=0) {
            if (func == FUNC_PATH_HIGH)
                return TM_NOTEST;

            //Indeterminate if 10K < Rload < 35K
            if (rLoad >= 10000 && rLoad <= 35000)
                return TM_NOTEST;

            //EQ_1
            if (hasHF() && hasHS() && hasLS()) {
                return TM_PASS;
            } else {
                //Indeterminate if Rload < 300k
                if (rLoad != 0 && rLoad <= 300e3)
                    return TM_NOTEST;
                //EQ_4
                else if (hasHF() && hasHS()) {
                    if (func == FUNC_PATH_HIGHLOW)
                        return TM_NOTEST;
                    else
                        return TM_FAIL;
                }
                //EQ_7 or EQ_3 or EQ_2
                else if (hasLS() || (hasHF() && hasLS()) || (hasHS() && hasLS())) {
                    // Low connect Only
                    if (func == FUNC_PATH_HIGHLOW)
                        return TM_NOTEST;
                    return TM_PASS;
                }
                //EQ_5 or EQ_6 or EQ_8
                else {
                    return TM_FAIL;
                }
            }
        }

        TM_RESULT getTestResultHigh(TEST_FUNC func=FUNC_DEFAULT, double rLoad=0) {
            //Indeterminate if 10K < Rload < 35K
            if (rLoad >= 10000 && rLoad <= 35000)
                return TM_NOTEST;

            //EQ_1
            if (hasHF() && hasHS() && hasLS()) {
                return TM_PASS;
            } else {
                //Indeterminate if Rload < 300k
                if (rLoad != 0 && rLoad <= 300e3)
                    return TM_NOTEST;
                //EQ_4
                else if (hasHF() && hasHS()) {
                    if (func == FUNC_PATH_HIGHLOW)
                        return TM_NOTEST;
                    else
                        return TM_PASS;
                }
                //EQ_7 or EQ_3 or EQ_2
                else if (hasLS() || (hasHF() && hasLS()) || (hasHS() && hasLS())) {
                    // Low connect Only
                    if (func == FUNC_PATH_HIGHLOW)
                        return TM_NOTEST;
                    return TM_FAIL;
                }
                //EQ_5 or EQ_6 or EQ_8
                else {
                    return TM_FAIL;
                }
            }
        }

        double getMeasureVoltageHigh(TEST_FUNC func=FUNC_DEFAULT, double iforce=0, double rLoad=0) {
            // zero as the default represents that user does not give the value
            if (func == FUNC_PATH_HIGHLOW)
                return static_cast<double>(UTL_VOID_VALUE);
            //Indeterminate if 10K <= Rload <= 35K
            if (rLoad >= 10000 && rLoad <= 35000)
                return static_cast<double>(UTL_VOID_VALUE);
            //Indeterminate if Rload <= 300k
            if (!(hasHF() && hasHS() && hasLS()) && (rLoad != 0 && rLoad <= 300e3))
                return static_cast<double>(UTL_VOID_VALUE);

            //considering VClamp value is 500mV
            const double adjustedClampVMax = ClampsV::GetAdjustedClampVmax(500e-3);
            const double adjustedClampVMin = ClampsV::GetAdjustedClampVmin(-500e-3);
            double measuredV(0.0);

            if (hasHF()) {
                if (hasHS()) {
                    if (hasLS() && (func != FUNC_PATH_HIGH))
                        return static_cast<double>(UTL_VOID_VALUE);
                    else
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::HF_HS_ls() : KelvinTest::HF_HS_ls(iforce, rLoad);
                } else {
                    if (!hasLS() && (func != FUNC_PATH_HIGH))
                        return static_cast<double>(UTL_VOID_VALUE);
                    else
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::HF_hs_ls() : KelvinTest::HF_hs_ls(iforce, rLoad);
                }
            } else {
                if (hasHS()) {
                    if (!hasLS() && (func != FUNC_PATH_HIGH))
                        return static_cast<double>(UTL_VOID_VALUE);
                    else
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::hf_HS_ls() : KelvinTest::hf_HS_ls(iforce, rLoad);
                } else {
                    if (!hasLS() && (func != FUNC_PATH_HIGH))
                        return static_cast<double>(UTL_VOID_VALUE);
                    else
                        measuredV = (iforce == 0) ? KelvinTest::hf_hs_ls() : KelvinTest::hf_hs_ls(iforce);
                }
            }

            return (adjustedClampVMax >= measuredV && measuredV >= adjustedClampVMin) ? measuredV : (adjustedClampVMax < measuredV ? adjustedClampVMax : adjustedClampVMin);
        }

        double getMeasureVoltageHighLow(TEST_FUNC func=FUNC_DEFAULT, double iforce=0, double rLoad=0) {
            // zero as the default represents that user does not give the value
            if (func == FUNC_PATH_HIGH)
                return static_cast<double>(UTL_VOID_VALUE);
            //Indeterminate if 10K= < Rload <= 35K
            if (rLoad >= 10000 && rLoad <= 35000)
                return static_cast<double>(UTL_VOID_VALUE);

            //considering VClamp value is 500mV
            const double adjustedClampVMax = ClampsV::GetAdjustedClampVmax(500e-3);
            const double adjustedClampVMin = ClampsV::GetAdjustedClampVmin(-500e-3);
            double measuredV(0.0);

            if (hasHF()) {
                if (hasHS()) {
                    if (hasLS())
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::HF_HS_LS() : KelvinTest::HF_HS_LS(iforce, rLoad);
                    else
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::HF_HS_ls() : KelvinTest::HF_HS_ls(iforce, rLoad);
                } else {
                    if (hasLS())
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::HF_hs_LS() : KelvinTest::HF_hs_LS(iforce, rLoad);
                    else
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::HF_hs_ls() : KelvinTest::HF_hs_ls(iforce, rLoad);
                }
            } else {
                if (hasHS()) {
                    if (hasLS())
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::hf_HS_LS() : KelvinTest::hf_HS_LS(iforce, rLoad);
                    else
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::hf_HS_ls() : KelvinTest::hf_HS_ls(iforce, rLoad);
                } else {
                    if (hasLS())
                        measuredV = (iforce == 0) ? KelvinTest::hf_hs_LS() : KelvinTest::hf_hs_LS(iforce);
                    else
                        measuredV = (iforce == 0) ? KelvinTest::hf_hs_ls() : KelvinTest::hf_hs_ls(iforce);
                }
            }

            return (adjustedClampVMax >= measuredV && measuredV >= adjustedClampVMin) ? measuredV : (adjustedClampVMax < measuredV ? adjustedClampVMax : adjustedClampVMin);
        }

        double getMeasureSimValueHigh(double iforce=0, double rLoad=0) {
            //considering VClamp value is 500mV
            const double adjustedClampVMax = ClampsV::GetAdjustedClampVmax(500e-3);
            const double adjustedClampVMin = ClampsV::GetAdjustedClampVmin(-500e-3);
            double measuredV(0.0);

            if (hasHF()) {
                if (hasHS()) {
                    measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::HF_HS_ls() : KelvinTest::HF_HS_ls(iforce, rLoad);
                } else {
                    measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::HF_hs_ls() : KelvinTest::HF_hs_ls(iforce, rLoad);
                }
            } else {
                if (hasHS()) {
                    measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::hf_HS_ls() : KelvinTest::hf_HS_ls(iforce, rLoad);
                } else {
                    measuredV = (iforce == 0) ? KelvinTest::hf_hs_ls() : KelvinTest::hf_hs_ls(iforce);
                }
            }

            return (adjustedClampVMax >= measuredV && measuredV >= adjustedClampVMin) ? measuredV : (adjustedClampVMax < measuredV ? adjustedClampVMax : adjustedClampVMin);
        }

        double getMeasureSimValuePath(double iforce=0, double rLoad=0) {
            //considering VClamp value is 500mV
            const double adjustedClampVMax = ClampsV::GetAdjustedClampVmax(500e-3);
            const double adjustedClampVMin = ClampsV::GetAdjustedClampVmin(-500e-3);
            double measuredV(0.0);

            if (hasHF()) {
                if (hasHS()) {
                    if (hasLS())
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::HF_HS_LS() : KelvinTest::HF_HS_LS(iforce, rLoad);
                    else
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::HF_HS_ls() : KelvinTest::HF_HS_ls(iforce, rLoad);
                } else {
                    if (hasLS())
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::HF_hs_LS() : KelvinTest::HF_hs_LS(iforce, rLoad);
                    else
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::HF_hs_ls() : KelvinTest::HF_hs_ls(iforce, rLoad);
                }
            } else {
                if (hasHS()) {
                    if (hasLS())
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::hf_HS_LS() : KelvinTest::hf_HS_LS(iforce, rLoad);
                    else
                        measuredV = (iforce == 0 && rLoad == 0) ? KelvinTest::hf_HS_ls() : KelvinTest::hf_HS_ls(iforce, rLoad);
                } else {
                    if (hasLS())
                        measuredV = (iforce == 0) ? KelvinTest::hf_hs_LS() : KelvinTest::hf_hs_LS(iforce);
                    else
                        measuredV = (iforce == 0) ? KelvinTest::hf_hs_ls() : KelvinTest::hf_hs_ls(iforce);
                }
            }

            return (adjustedClampVMax >= measuredV && measuredV >= adjustedClampVMin) ? measuredV : (adjustedClampVMax < measuredV ? adjustedClampVMax : adjustedClampVMin);
        }

    private:
        ConnectionType connection;

        bool hasConnect(ConnectionType conn) const {
            return static_cast<int>(connection) & static_cast<int>(conn);
        }

        bool hasHF() const {
            return hasConnect(ConnectionType::HF);
        }

        bool hasHS() const {
            return hasConnect(ConnectionType::HS);
        }

        bool hasLS() const {
            return hasConnect(ConnectionType::LS);
        }
    };

    // PinTestFixture
    // Note: create PinTestFixture and use it to check default value, but it will not be used in the TEST(TestKelvin)
    struct PinGroupNames
    {
        // All pins
        std::string pgAll  , pgAllA  , pgAllB  ;
        std::string pgBank1, pgBank1A, pgBank1B;
        std::string pgBank2, pgBank2A, pgBank2B;
        std::string pgBank3, pgBank3A, pgBank3B;
        std::string pgBank4, pgBank4A, pgBank4B;
        std::string pgBank5, pgBank5A, pgBank5B;
        std::string pgBank6, pgBank6A, pgBank6B;
        std::string pgBank7, pgBank7A, pgBank7B;
        std::string pgBank8, pgBank8A, pgBank8B;
        // Initial dyanmic ganging state
        std::string pgNonGanged      , pgNonGangedA      , pgNonGangedB      ;
        std::string pgGangable2Master, pgGangable2MasterA, pgGangable2MasterB;
        std::string pgGangable2Slave , pgGangable2SlaveA , pgGangable2SlaveB ;
        // For general tests by iterating the general PinTestFixture vector
        std::string pgNonGangedForGeneralTest      , pgNonGangedForGeneralTestA      , pgNonGangedForGeneralTestB;
        std::string pgGangable2MasterForGeneralTest, pgGangable2MasterForGeneralTestA, pgGangable2MasterForGeneralTestB;
        std::string pgGangable2SlaveForGeneralTest , pgGangable2SlaveForGeneralTestA , pgGangable2SlaveForGeneralTestB;
        std::string pgAllMasterPinsForGeneralTest  , pgAllMasterPinsForGeneralTestA  , pgAllMasterPinsForGeneralTestB;
        std::string pgGangBy2, pgGangBy2A, pgGangBy2B;
        std::string pgGangBy3, pgGangBy3A, pgGangBy3B;
        std::string pgGangBy4, pgGangBy4A, pgGangBy4B;
    };

    // only use pgAllMasterPinsForGeneralTest, and assign it to the test pins we needed
    const PinGroupNames GetPinGroupNames()
    {
        return {
           "", "", "",
           "", "", "",
           "", "", "",
           "", "", "",
           "", "", "",
           "", "", "",
           "", "", "",
           "", "", "",
           "", "", "",
           "", "", "",
           "", "", "",
           "", "", "",
           "", "", "",
           "", "", "",
           "", "", "",
           "pin1_17_A + pin9_25_A + shared_PinsA", "", "", // pgAllMasterPinsForGeneralTest
           "", "", "",
           "", "", "",
           "", "", "",
        };
    }

    const PinGroupNames pgNames(GetPinGroupNames());
    PinGroupContainer pgAllMasterPinsForGeneralTest  (pgNames.pgAllMasterPinsForGeneralTest  , pgNames.pgAllMasterPinsForGeneralTestA  , pgNames.pgAllMasterPinsForGeneralTestB  );

    //----------------------------------------------------------------------------
    class PinTestFixtureConstructionHelper
    {
    public:
        PinTestFixtureConstructionHelper(bool testGanging, const std::string& testBoards)
        {
            if (TEST_BOARD_VI100_32 == testBoards) {
              ConstructForNoGangingVI100_32();
            }
        }
        const std::vector<PinTestFixture>& GetAllPinTestFixtureVector() const { return allPinTestFixtureVector; }
    private:
        std::vector<PinTestFixture> allPinTestFixtureVector;

        void ConstructForNoGangingVI100_32()
        {
            allPinTestFixtureVector.emplace_back(
                //pinGroup,                 gangFactor expectedNumPins,
                pgAllMasterPinsForGeneralTest,   1,         32, (DefaultVector){
                //ConfigV,ConfigI,ClampVmax,             ClampVmin,                             ClampImax,                            ClampImin,
                100.0,  0.5,    VI100_DEF_CLAMPV_MAX,   VI100_DEF_CLAMPV_MIN,                   Gang<1>(VI100_DEF_CLAMPI_MAX),         Gang<1>(VI100_DEF_CLAMPI_MIN),
                //ForceIRange,                           MeasureIRange,                         CompensationVCload
                Gang<1>(VI100_DEF_FORCE_IRANGE),        Gang<1>(VI100_DEF_MEASURE_IRANGE),      Gang<1>(VI100_DEF_COMPENSATION_VCLOAD) }, (LimitVector){
                //ConfigVMax,                            ConfigVMin,                            ConfigIMax,                           ConfigIMin,
                VI100_MAX_CONFIG_V,                     VI100_MIN_CONFIG_V,                     Gang<1>(VI100_MAX_CONFIG_I),           Gang<1>(VI100_MIN_CONFIG_I),
                //ClampVmaxMax,                          ClampVmaxMin,                          ClampVminMax,                         ClampVminMin,
                VI100_MAX_CLAMPV_MAX,                   VI100_MIN_CLAMPV_MAX,                   VI100_MAX_CLAMPV_MIN,                  VI100_MIN_CLAMPV_MIN,
                //ClampImaxMax,                          ClampImaxMin,                          ClampIminMax,                         ClampIminMin,
                Gang<1>(VI100_MAX_CLAMPI_MAX),          VI100_MIN_CLAMPI_MAX,                   VI100_MAX_CLAMPI_MIN,                  Gang<1>(VI100_MIN_CLAMPI_MIN),
                //ForceVMax,                             ForceVMin,                             ForceIMax,                            ForceIMin,
                VI100_MAX_FORCEV,                       VI100_MIN_FORCEV,                       Gang<1>(VI100_MAX_FORCEI),             Gang<1>(VI100_MIN_FORCEI),
                //ForceVRangeMax,                        ForceVRangeMin,                        ForceIRangeMax,                       ForceIRangeMin,
                VI100_MAX_FORCE_VRANGE,                 VI100_MIN_FORCE_VRANGE,                 Gang<1>(VI100_MAX_FORCE_IRANGE),       Gang<1>(VI100_MIN_FORCE_IRANGE),
                //MeasureVRangeMax,                      MeasureVRangeMin,                      MeasureIRangeMax,                     MeasureIRangeMin,
                VI100_MAX_MEASURE_VRANGE,               VI100_MIN_MEASURE_VRANGE,               Gang<1>(VI100_MAX_MEASURE_IRANGE),     Gang<1>(VI100_MIN_MEASURE_IRANGE),
                //CompensationVCloadMax,                 CompensationVCloadMin,
                Gang<1>(VI100_MAX_COMPENSATION_VCLOAD), Gang<1>(VI100_MIN_COMPENSATION_VCLOAD),
                //TransientVLimitmax,                    TransientVLimitmin,                    TransientVLimitmax,                   TransientVLimitmin
                VI100_MAX_TRANSIENT_VLIMIT,             VI100_MIN_TRANSIENT_VLIMIT,             Gang<1>(VI100_MAX_TRANSIENT_ILIMIT),   Gang<1>(VI100_MIN_TRANSIENT_ILIMIT)
                }
            );
        }
    };

    const PinTestFixtureConstructionHelper pinTestFixtureConstructionHelper(false, TEST_BOARD_VI100_32);
    PinTestFixtureReferenceVector generalPinTestFixtureRefVector(PinTestFixtureReferenceVectorFactory::GetReferenceVector(pinTestFixtureConstructionHelper.GetAllPinTestFixtureVector()));

    //----------------------------------------------------------------------------
    // This function is to do the work of GateOff
    //----------------------------------------------------------------------------
    void GateOff(const UTL::PinML& pinML, VI_GATE_STATE gateState, unsigned delay_us = ACTIVE_SETTLE_MAX_TIMEOUT_US) {
        IMPORT_UT_CONTEXT(); // to use CHECK

#ifndef USE_GATEOFF_WORK_AROUND
        FloatS prior_timeout = VI.GetTimeout();
        FloatS gate_timeout(delay_us * 1e-6);
        VI.SetTimeout(gate_timeout);
        VI.Gate(pinML, gateState);
        BoolM1D actWaitVal(VI.Wait(pinML));
        VERBOSE_CHECK(checkEqual(pinML, false, actWaitVal)); // no timeout should occur
        if ( actWaitVal.AnyEqual(true) && (delay_us < ACTIVE_SETTLE_MAX_TIMEOUT_US) ) {
            std::cout << "GateOff delay_us(" << delay_us << ") < ACTIVE_SETTLE_MAX_TIMEOUT_US("
                                             << ACTIVE_SETTLE_MAX_TIMEOUT_US << ") may be reason for VI.Wait() reporting timeout was detected." << std::endl;
        }
        VI.SetTimeout(prior_timeout);
#else
        if (VI_GATE_OFF_LOZ == gateState) {
            FloatM1D forceValue   = FloatM1D(pinML.GetNumPins(), 0.0);
            FloatM1D forceRange   = VI.GetForceVRange(pinML);
            FloatM1D measureRange = VI.GetMeasureVRange(pinML);
            VI.Gate(pinML, VI_GATE_OFF_LOZ);
            VI.ForceV(pinML, forceValue, forceRange);
            VI.SetMeasureVRange(pinML, measureRange);
        } else if (VI_GATE_OFF_HIZ == gateState) {
            FloatM1D forceValue   = FloatM1D(pinML.GetNumPins(), 0.0);
            FloatM1D forceRange   = VI.GetForceIRange(pinML);
            VI.Gate(pinML, VI_GATE_OFF_HIZ);
            VI.ForceI(pinML, forceValue, forceRange);
        } else {
            VERBOSE_TEXT(std::cout << "GateOff gateState: " << gateState << " should be VI_GATE_OFF_LOZ or VI_GATE_OFF_HIZ" << std::endl);
            CHECK(false);
        }
        usleep(delay_us); // Remove when FW takes care of delays.
#endif
    }

    // perform validation at end of individual test to make sure cached properties and
    // the associated FW registers are restored to defaults
    // to consider validation time, place object after PrintTestName object (see code below):
    // -----------------------
    //    PrintTestName();
    //    VI100StatusValidator Validator;
    // -----------------------
    class VI100StatusValidator {
    protected:
        // extensible vector to add extra PinTestFixture
        class CollectedPinTestFixtureReferenceVector: public PinTestFixtureReferenceVector {
            public:
                CollectedPinTestFixtureReferenceVector(): PinTestFixtureReferenceVector() {}

            public:
                void Add(const std::vector<std::reference_wrapper<const PinTestFixture>>& V) {
                    refVector.insert(refVector.end(), V.begin(), V.end());
                }

                void Add(const PinTestFixture& F) { refVector.push_back(F); }
        } pinTestFixtureRefVector;
        // StringS1D Waveforms;

    public:
        VI100StatusValidator() {
            if(EnableDefaultValuesCheck) {
                fprintf(stdout, "-- Enabled default values validation\n");
                pinTestFixtureRefVector.Add(generalPinTestFixtureRefVector.GetReferenceVector());
            }
        }

        ~VI100StatusValidator() {
            for (PinTestFixture const& pinTestFixture : pinTestFixtureRefVector.GetReferenceVector()) {
                const PinML& pins   (pinTestFixture.pinGroup);
                const int    numPins(pins.GetNumPins());
                // unmask all maskable alarms and try to clear them
                UnsignedM1D alarmMask  (numPins, VI_ALARM_NONE);
                UnsignedM1D alarmUnmask(numPins, VI100_DEF_ALARM_UNMASK);
                VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask));
                VERBOSE(VI.ReadAlarms(pins));
                CheckDefaultsByAPIs(pinTestFixture, ""); // No need to check waveforms since they are not defined for these pins anymore.
            }
        }

    public:
        // void SetWaveforms(const StringS1D& V) { Waveforms = V; }
    };

    //----------------------------------------------------------------------------
    // Display a subset of /proc/meminfo entries
    // To see the description of each entry: > man proc
    void PrintMemInfo(bool printAll=false)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        // The set of /proc/meminfo entries that are normally displayed
        std::set<std::string> meminfoDisplay = { "MemTotal", "MemFree", "MemAvailable", "SwapCached", "SwapTotal", "SwapFree", "Shmem" };

        std::string line;
        const char *filename("/proc/meminfo");
        std::ifstream myfile (filename);
        if (myfile.is_open()) {
            VERBOSE_TEXT(std::cout << std::endl);
            VERBOSE_TEXT(std::cout << "Parsing file \"" << filename << "\"" << std::endl);
            while(getline (myfile,line)) {
                std::size_t endOfName = line.find(":");
                std::string name = line.substr(0, endOfName);
                if(printAll)
                    VERBOSE_TEXT(std::cout << line << std::endl);
                else {
                    if(meminfoDisplay.find(name) != meminfoDisplay.end()) {
                        VERBOSE_TEXT(std::cout << line << std::endl);
                    }
                }
            }
            myfile.close();
        } else {
            CHECK(false);
            VERBOSE_TEXT(std::cout << std::endl);
            VERBOSE_TEXT(std::cout << "PrintMemInfo was unable to open file \"" << filename << "\"" << std::endl);
        }
        VERBOSE_TEXT(std::cout << std::endl);
    }
}

//----------------------------------------------------------------------------
#define ENABLE_FCM_PAGE_ERR_CHK
// Use the following to check the status in the midst of a property execution: chkFcmPageErr.check(__FILE__, __LINE__);

    class ChkFcmPageErr {
        const std::string Cxt;
    public:
        bool check(const char* file, const int line, bool fromConstructor=false, bool fromDestructor=false) {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            CHECK(false == ((fromConstructor == true) && (fromDestructor == true)));

            using namespace LTXC::PHX_VI100::SEG1::VIC;
            Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
            const Core::Resource& rsrc(getAllVI100Resources());
            bool detected(false);

            for ( Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter ) {
                // Check each segment to determine if a FCM_PAGE_ERR occurred
                reg.setResource(segIter.getFirstResourceItem());
                const unsigned int vicStat(reg.read(VIC_STAT)); // Read the raw status
                const unsigned int status(reg.read(VIC_FASTCLP_FCM_ERR)); // Read the raw status
                if ( (vicStat & VIC_STAT_FCM_PAGE_ERR) || (status & VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR) ) {
                    detected = true;
                    // Report the FCM_PAGE_ERR
                    std::cout << "Detected FCM_PAGE_ERR! VIC_STAT,0x" << std::hex << vicStat << ", VIC_FASTCLP_FCM_ERR,0x" << (status & VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR) << std::dec;
                    if ( fromDestructor ) {
                        std::cout << ", End of TEST(" << Cxt << ")" << std::endl;
                    } else {
                        std::cout << ", TEST(" << Cxt << "), File: " << file << ", Line: " << line << std::endl;
                    }

                    // Clear FCM_PAGE_ERR
                    reg.write(VIC_FASTCLP_FCM_ERR, status);

                    // Confirm it cleared the FCM_PAGE_ERR
                    const unsigned int chkVicStat(reg.read(VIC_STAT));
                    const unsigned int chkVicFastClpFcmErr(reg.read(VIC_FASTCLP_FCM_ERR));
                    CHECK(0 == (chkVicStat & VIC_STAT_FCM_PAGE_ERR));
                    CHECK(0 == (chkVicFastClpFcmErr & VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR));
                }
                if ( fromConstructor ) {
                    // Enable FCM_PAGE_ERR checking in the FW
                    reg.write(VIC_GCSR, (VIC_GCSR_FCM_PAGE_ERR_EN_WE | VIC_GCSR_FCM_PAGE_ERR_EN));
                } else if ( fromDestructor ) {
                    // Disable FCM_PAGE_ERR checking in the FW
                    reg.write(VIC_GCSR, VIC_GCSR_FCM_PAGE_ERR_EN_WE);
                }
            }
            return(detected);
        }

        ChkFcmPageErr(std::string const& cxt, const char* file, const int line) : Cxt(cxt) {
            check(file, line, true, false);
        }

        ~ChkFcmPageErr() {
            check(NULL, -1, false, true);
        }
    };

//------------------------------------------------------------------------------
// Must be first test and cannot be by-passed.
//------------------------------------------------------------------------------
TEST(InitializeAdapterBoard)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif

    UT_LoadBoardInfo(); // display load board info; no pass/fail needed

    static int verboseLvl(-1);
    if (verboseLvl != verboseLevel()) {
        verboseLvl = verboseLevel();
        std::cout << "Verbose Level = " << verboseLvl << std::endl;
    }
    bool enableSharkfinTrace(false);
    if (verboseLvl >= 5)
        enableSharkfinTrace = true;

    loopNo += 1;
    std::cout << "\n###################### Loop " << std::setw(3) << loopNo << " ################################" << std::endl;
    if (1 == loopNo) {
        time_t tm(time(NULL));
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);
        std::cout <<   "Date          = " << asctime(localtime(&tm))
                  <<   "Build         = " << getenv("TARGET_NAME")
                  << "\nSystem        = " << uts.sysname << " " << uts.release
                  << "\nHost          = " << hostName
                  << "\nUser          = " << userName
                  << "\nSimulator     = " << ((isSimMode) ? "true" : "false") << std::endl;

        const int minSlot(0);
        int maxSlot(0);
        BoolS slot62Valid(false);
        SYS.TesterBoardInfo(TESTHEAD_CRATE, 62, slot62Valid);
        maxSlot = slot62Valid ? 61 : 29; // 1 bucket or 2 bucket max slots

        int vi100_16Count(0);
        int vi100_32Count(0);
        for ( int slot(minSlot); slot <= maxSlot; ++slot ) {
            BoolS slotValid(false);
            const BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);
            if (slotValid) {
                if (isDMDx() || isDxV()) {
                    if (brdInfo.PartNumber == PHX_VI100_16_PN) {
                        ++vi100_16Count;
                    } else if (brdInfo.PartNumber == PHX_VI100_32_PN) {
                        ++vi100_32Count;
                    }
                }
            }
        }
        std::cout << "Number of VI100_16 boards: " << vi100_16Count << std::endl;
        std::cout << "Number of VI100_32 boards: " << vi100_32Count << std::endl;

        StringS adapterBoardS;
        if (isDxV()) {
            adapterBoardS = "AdapterBoard_vi100_onDxV";
        } else {
            adapterBoardS = "AdapterBoard_vi100_onDmdx";
        }

        Adapterboard adapterBoard(adapterBoardS);
        if (adapterBoard.Valid()) {
            BaseSymbol *symb = TR_FindSymbol((const char *)adapterBoardS);
            if (symb != NULL) {
                EV_CURTP -> SetActiveLoadboard(symb);
                std::cout << "Adapterboard set to " << adapterBoardS << std::endl;
            } else {
                std::cout << "ERROR: Did not set Adapterboard to " << adapterBoardS << std::endl;
                CHECK(symb != NULL);
            }
        } else {
            std::cout << "ERROR: Did not set Adapterboard to " << adapterBoardS << std::endl;
            CHECK(adapterBoard.Valid());
        }
    } // NOTE: the block above only performs in first testing loop

    int sharkfinDutPwrDly = (isSimMode) ? 1 : 1e+6;
    const PinM& i2cPin("SDUI2C1");
    const PinML& i2cPwrPins("powerPins");
    sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace, i2cPin);
    sharkfinObj.SharkfinDutPowerEnable(i2cPwrPins);

    Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);

    if (verboseLvl >= 5) {
        std::cout << "ReadDUTPower i2cPwrPins" << SYS.ReadDUTPowerStatus(i2cPwrPins) << std::endl;
    }

    if (1 == loopNo) {
        if (!isSimMode) {
            sharkfinObj.SharkfinReset();
            std::string sharkfinID = sharkfinObj.SharkfinIDNumberRead();
            if ( sharkfinID.find("1856") != std::string::npos ) {
                std::cout << "Allowed Sharkfin matches" << std::endl << std::endl;
            } else {
                std::cout << "Allowed Sharkfin does not match" << std::endl << std::endl;
                CHECK_ABORT_FAIL_UT(false);
            }
        }
    }

    // Initialize Global variables from opvars.
    EnableDefaultValuesCheck = boolVar("EnableDefaultValuesCheck");
    EnableCalibrationByPass  = boolVar("EnableCalibrationByPass");
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    ActSettleTime_us         = intVar ("ActSettleTime_us");
    std::cout << "ACTIVE_SETTLE STATE: " << ActiveSettleControl::GetInstance().IsActiveSettleEnabled() << std::endl;

    // FIXME: disable Act_Settle until fw gen2 is ready
    // Set Act_Settle
    ActiveSettleControl::GetInstance().SetIsUnitTestProgram(true);  // Tell the class this is coming from an HUT (not to be used for FUT or PUT).
    constexpr uint32_t actSettleTimeLsb(4);
    ActSettleTimeVal = static_cast<uint32_t>((ActSettleTime_us + (actSettleTimeLsb - 1))/actSettleTimeLsb);
    bool result = ActiveSettleControl::GetInstance().SetActiveSettle(ActSettleTime_us);
    if ( false == result ) {
        std::ostringstream stm;
        stm << "The value of OpVar ActSettleTime_us results in an invalid ACT_SETTLE.VAL=0x"
            << std::setw(8) << std::setfill('0') << std::hex << ActSettleTimeVal << std::dec << ".\nSkipping modification of ACT_SETTLE!";
        VERBOSE_TEXT(std::cout << stm.str().c_str() << std::endl);
        CHECK(false);
    } else {
        using namespace LTXC::PHX_VI100::SEG1::VIC;
        VERBOSE_CHECK(checkRegister(allPinsGroup, ACT_SETTLE_REG_NAME, ACT_SETTLE, ACT_SETTLE_VAL, ACT_SETTLE_VAL_OFFSET, ActSettleTimeVal));
    }
#else
    std::cout << "ACTIVE_SETTLE STATE: ENABLED (using Active Settle Gen2)" << std::endl;
#endif

    PrintMemInfo(verboseLvl >= 5);

    if (EnableCalibrationByPass)
        //Default of Sharkfin HUT should be don't bypass calibration since this is the way end user test programs would be using the kelvin testing.
        LTXC::VI100_SUP_LIB::enableCalBypass();

#ifdef XADC_AMUX_GND
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());
    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
    for (Core::SegmentRsrcIter segItr(vi100Rsrcs); !segItr.atEnd(); ++segItr) {
        const Core::ResourceItem& rsrcItem = segItr->getFirstResourceItem();
        if (IsO2Variant(rsrcItem)) {
            reg.setResource(rsrcItem);
            reg.write(XADC_CSR, XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET));
        }
    }
#endif

    subTestHeader("Clear alarms and check no alarm persists");
    if (!isSimMode) {
        const PinML& pins (allPinsGroup);
        const int numPins(pins.GetNumPins());
        // unmask all maskable alarms and try to clear them
        UnsignedM1D alarmMask  (numPins, VI_ALARM_NONE);
        UnsignedM1D alarmUnmask(numPins, VI100_DEF_ALARM_UNMASK);
        VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask));
        VERBOSE(VI.ReadAlarms(pins));

        // no alarm persists
        if (!isSimMode) VERBOSE_CHECK(checkEqual(pins, VI_ALARM_NONE, VI.ReadAlarms(pins, VI_ALARM_NONE)));
    }
}

//------------------------------------------------------------------------------
// Display Cage/Slot/FPGA info
//------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif

    // perform at first loop only
    if (1 < loopNo)
        return;

    const FpgaRev CPIn_FpgaRevMin   ("CPIn FPGA Revision", 1,6,3);
    const FpgaRev VIC_FpgaRevMin_16 ("SEG1-VIC-1855-FPGA Revision", 3,1,19);
    const FpgaRev VIC_FpgaRevMin_32_SEG1 ("SEG1-VIC-1854-FPGA Revision", 3,1,19);
    const FpgaRev VIC_FpgaRevMin_32_SEG2 ("SEG2-VIC-1854-FPGA Revision", 3,1,19);

    std::cout << "Minimum FPGA Revisions" << std::endl;
    CPIn_FpgaRevMin.Display();
    VIC_FpgaRevMin_16.Display();
    VIC_FpgaRevMin_32_SEG1.Display();
    VIC_FpgaRevMin_32_SEG2.Display();
    std::cout << std::endl;

    Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

    // for each installed VI100_PN
    std::cout << "Actual FPGA Revisions" << std::endl;
    const PinML& allPins(allPinsGroup);
    const utl_IPinML iPinML = UTL_GetInternalPinML(allPins);
    Core::SitelessHwResource sitelessPinRsrc(iPinML.GetFilteredTesterBusResource()); // NOTE: use site less resource in case site(s) is(are) disable in the first HUT run
    for (Core::SlotRsrcIter i_slot(sitelessPinRsrc); !i_slot.atEnd(); ++i_slot) {
        IntS slot = i_slot.getSlotId();
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        bool isVI100_16(instr->getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16); // true: VI100_16, false: VI100_32
        BoolS slotValid(false);
        BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);
        int instr_at_slot = brdInfo.PartNumber;
        CHECK_EQUAL(true, slotValid);

        // Display the board information similar to the way it appears in the cmiService log
        Core::InstrumentInfo const &iInfo(i_slot.getInstrInfo());
        std::cout << "  " << iInfo << ", PN# " << brdInfo.Prefix << "-" << brdInfo.PartNumber << ", SN# " << brdInfo.SerialNumber << ", VRev " << brdInfo.Variation << "." << brdInfo.Revision << std::endl;

        {
            using namespace SEG0::CPIN;
            Core::RegisterBus &cpinRegBus(instr->getRegisterBusByName(SegmentInfo::CPIN_SEG_NAME));
            SegmentInfo::CacheCpinSegRegisterBus(slot, cpinRegBus);
            reg.setRegisterBus(cpinRegBus);
            const uint32_t cpinFpgaRev(reg.read(FPGA_REV));

            // Display and check the CPIn FPGA Rev info
            FpgaRev CPIn_FpgaRev("CPIn FPGA Revision",
                                 ((cpinFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                 ((cpinFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                 ((cpinFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

            CPIn_FpgaRev.Display(slot);
            CHECK(CPIn_FpgaRev >= CPIn_FpgaRevMin);
        }

        {
            using namespace SEG1::VIC;
            Core::RegisterBus &vicRegBus(instr->getRegisterBusByName(SegmentInfo::VIC_SEG1_NAME));
            SegmentInfo::CacheVicSeg1RegisterBus(slot, vicRegBus);
            reg.setRegisterBus(vicRegBus);
            const uint32_t vicFpgaRev(reg.read(FPGA_REV));
            std::string vicFpgaRevName(isVI100_16 ? "SEG1-VIC-1855-FPGA Revision" : "SEG1-VIC-1854-FPGA Revision");

            // Display and check the VIC FPGA Rev info
            FpgaRev VIC_FpgaRev(vicFpgaRevName,
                                ((vicFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                ((vicFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                ((vicFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

            VIC_FpgaRev.Display(slot);
            CHECK(VIC_FpgaRev >= (isVI100_16 ? VIC_FpgaRevMin_16 : VIC_FpgaRevMin_32_SEG1));
        }

        {
            // for VI100_32 Segment2
            if (!isVI100_16) {
                using namespace SEG1::VIC; // register FPGA_REV has the same name and address in segment1 and segment2
                Core::RegisterBus &vicRegBus(instr->getRegisterBusByName(SegmentInfo::VIC_SEG2_NAME));
                reg.setRegisterBus(vicRegBus);
                const uint32_t vicFpgaRev(reg.read(FPGA_REV));
                std::string vicFpgaRevName("SEG2-VIC-1854-FPGA Revision");

                // Display and check the VIC FPGA Rev info
                FpgaRev VIC_FpgaRev(vicFpgaRevName,
                                    ((vicFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                    ((vicFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                    ((vicFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

                VIC_FpgaRev.Display(slot);
                CHECK(VIC_FpgaRev >= VIC_FpgaRevMin_32_SEG2);
            }
        }
    }
}

// TEST(Indeterminate)
// {
//     PrintTestName();
//#ifdef ENABLE_FCM_PAGE_ERR_CHK
//    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
//#endif
//#ifdef ENABLE_HOT_SWITCH_CHK
//    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
//#endif

//     auto IsOverlapped = [](double min1, double min2, double max1, double max2) -> bool {
//         const double adjustedClampVMax = ClampsV::GetAdjustedClampVmax(500e-3);
//         // if (min1 > adjustedClampVMax)
//         //     std::cout << "min1 Clamped!!" << min1 << std::endl;
//         // if (min2 > adjustedClampVMax)
//         //     std::cout << "min2 Clamped!!" << min2 << std::endl;
//         // if (max1 > adjustedClampVMax)
//         //     std::cout << "max1 Clamped!!" << max1 << std::endl;
//         // if (max2 > adjustedClampVMax)
//         //     std::cout << "max2 Clamped!!" << max2 << std::endl;
//         min1 = (min1 > adjustedClampVMax) ? adjustedClampVMax : min1;
//         min2 = (min2 > adjustedClampVMax) ? adjustedClampVMax : min2;
//         max1 = (max1 > adjustedClampVMax) ? adjustedClampVMax : max1;
//         max2 = (max2 > adjustedClampVMax) ? adjustedClampVMax : max2;
//         return (std::max(min1, min2) - std::min(max1, max2)) <= 0;
//     };

//     double expectedVm[9];
//     double equation_max[9];
//     double equation_min[9];

//     std::cout << "    HF    HS    LS" << std::endl;
//     std::cout << "Eq1 Close-Close-Close" << std::endl;
//     std::cout << "Eq2 Open -Close-Close" << std::endl;
//     std::cout << "Eq3 Close-Open -Close" << std::endl;
//     std::cout << "Eq4 Close-Close-Open" << std::endl;
//     std::cout << "Eq5 Close-Open -Open" << std::endl;
//     std::cout << "Eq6 Open -Close-Open" << std::endl;
//     std::cout << "Eq7 Open -Open -Close" << std::endl;
//     std::cout << "Eq8 Open -Open -Open" << std::endl << std::endl;

//     for (double r = 1000; r <= 1000000; r += 1000) {
//         const double Iforce = std::min(0.0001, 0.2*(r+20000)/(r*20000));
//         std::cout.unsetf(ios::fixed);
//         std::cout << std::setw(8) << "rload = " << r << std::setprecision(6) << " \t Iforce = " << Iforce << std::endl;

//         expectedVm[1] = KelvinTest::HF_HS_LS(Iforce, r);
//         expectedVm[2] = KelvinTest::hf_HS_LS(Iforce, r);
//         expectedVm[3] = KelvinTest::HF_hs_LS(Iforce, r);
//         expectedVm[4] = KelvinTest::HF_HS_ls(Iforce, r);
//         expectedVm[5] = KelvinTest::HF_hs_ls(Iforce, r);
//         expectedVm[6] = KelvinTest::hf_HS_ls(Iforce, r);
//         expectedVm[7] = KelvinTest::hf_hs_LS(Iforce);
//         expectedVm[8] = KelvinTest::hf_hs_ls(Iforce);

//         for (int idx = 1; idx <= 8; ++idx) {
//             equation_max[idx] = GetTestKelvinMaxLimit(expectedVm[idx]);
//             equation_min[idx] = GetTestKelvinMinLimit(expectedVm[idx]);
//         }

//         std::cout << fixed << std::setprecision(6);

//         //Eq1 vs Eq2,3,4,5,6,7,8
//         for (int idx = 2; idx <= 8; ++idx) {
//             if (IsOverlapped(equation_min[1], equation_min[idx], equation_max[1], equation_max[idx])) {
//                 std::cout << "Eq 1 Vm: " << expectedVm[1] << "\t MinLimit: " << equation_min[1] << "\t MaxLimit: " << equation_max[1] << std::endl;
//                 std::cout << "Eq " << idx << " Vm: " << expectedVm[idx] << "\t MinLimit: " << equation_min[idx] << "\t MaxLimit: " << equation_max[idx] << std::endl << std::endl;
//             }
//         }
//         //Eq5 vs Eq2,3,4,7
//         for (int idx : {3, 4}) {
//             if (IsOverlapped(equation_min[5], equation_min[idx], equation_max[5], equation_max[idx])) {
//                 std::cout << "Eq 5 Vm: " << expectedVm[5] << "\t MinLimit: " << equation_min[5] << "\t MaxLimit: " << equation_max[5] << std::endl;
//                 std::cout << "Eq " << idx << " Vm: " << expectedVm[idx] << "\t MinLimit: " << equation_min[idx] << "\t MaxLimit: " << equation_max[idx] << std::endl << std::endl;
//             }
//         }
//         //Eq6 vs Eq2,3,4,7
//         for (int idx : {2, 4}) {
//             if (IsOverlapped(equation_min[6], equation_min[idx], equation_max[6], equation_max[idx])) {
//                 std::cout << "Eq 6 Vm: " << expectedVm[6] << "\t MinLimit: " << equation_min[6] << "\t MaxLimit: " << equation_max[6] << std::endl;
//                 std::cout << "Eq " << idx << " Vm: " << expectedVm[idx] << "\t MinLimit: " << equation_min[idx] << "\t MaxLimit: " << equation_max[idx] << std::endl << std::endl;
//             }
//         }
//         //Eq8 vs Eq2,3,4,7
//         for (int idx : {4, 7}) {
//             if (IsOverlapped(equation_min[8], equation_min[idx], equation_max[8], equation_max[idx])) {
//                 std::cout << "Eq 8 Vm: " << expectedVm[8] << "\t MinLimit: " << equation_min[8] << "\t MaxLimit: " << equation_max[8] << std::endl;
//                 std::cout << "Eq " << idx << " Vm: " << expectedVm[idx] << "\t MinLimit: " << equation_min[idx] << "\t MaxLimit: " << equation_max[idx] << std::endl << std::endl;
//             }
//         }
//         std::cout << "*******************************************************************************************************" << std::endl;
//     }
// }

TEST(TestKelvin)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif
    VI100StatusValidator Validator;

    // Sharkfin Setup
    const int sharkfinRlyDly = (isSimMode) ? 1 : 3e+3;
    sharkfinObj.SharkfinReset();
    sharkfinObj.SharkfinRelayClearAll();
    sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
    sharkfinObj.SharkfinGroupSet(sharkfinChRly);
    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

    const PinML pinsA("pinsA");
    const PinML shared_PinsA("shared_PinsA");
    const PinML pinsA_1uF("pinsA_1uF");
    const PinML pinsA_1nF("pinsA_1nF");
    const PinML pinsA_10nF("pinsA_10nF");
    const PinML shared_PinsA_100nF("shared_PinsA_100nF");
    const PinML non_shared_PinsA("non_shared_PinsA");

    int delay_us(0);
    delay_us = intVar("TestKelvin_Delay_us", delay_us);
    const int fi_delay_us(delay_us);

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
    setExtendedValidation(true);
#endif

    std::stringstream ss;

    subTestHeader("Validate TestKelvin with no optional parameters");
    {
        struct TestCase {
            const PinML &pins;
            const bool scalar;
            const std::vector<ConnectionType> connection; // {pin1Site1Connection, pin1Site2Connection, ...}
            TestCase(const PinML& pins, bool scalar, const std::vector<ConnectionType> &connection) :
                pins(pins), scalar(scalar), connection(connection) {}
        };

        const std::vector <TestCase> testCases = {
            //pins    scalar  connection
            { pinsA,  true,  { ConnectionType::HF | ConnectionType::HS | ConnectionType::LS } },
            { pinsA,  false, { ConnectionType::HF | ConnectionType::LS, ConnectionType::HF | ConnectionType::HS, ConnectionType::HF, ConnectionType::HS | ConnectionType::LS } },
            { pinsA,  false, { ConnectionType::LS, ConnectionType::HS, ConnectionType::NO_CONNECT, ConnectionType::NO_CONNECT } },
            { shared_PinsA,  false, { ConnectionType::HF | ConnectionType::HS | ConnectionType::LS, ConnectionType::HF | ConnectionType::HS | ConnectionType::LS,
                                      ConnectionType::HF | ConnectionType::HS, ConnectionType::HF | ConnectionType::HS,
                                      ConnectionType::HF, ConnectionType::HF,
                                      ConnectionType::HS | ConnectionType::LS, ConnectionType::HS | ConnectionType::LS } },
        };

        int numLoadedSites;
        utl_Sites::GetLoadedSites(numLoadedSites);

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
        UnsignedS testID(0);
#endif

        for (TestCase const &test: testCases) {
            const PinML& testPins(test.pins);
            const utl_IPinML testIPins(UTL_GetInternalPinML(testPins));
            const int numPins(testPins.GetNumPins());
            VIConnectModeM1D connectModeM1D(numPins);

            TMResultM1D expTestResultHigh(numPins);
            TMResultM1D expTestResultLow(numPins);
            FloatM1D expKelvinHighMVM1D(numPins);
            FloatM1D expKelvinPathMVM1D(numPins);
            FloatM1D simKelvinHighMVM1D(numPins);
            FloatM1D simKelvinPathMVM1D(numPins);

            std::string connectedRlys;

            // handle HF, HS, and expected results
            for (utl_IPinMLIter pinIter = testIPins.Begin(); !pinIter.End(); ++pinIter) {
                const utl_PinSRec &pinSRec = *pinIter;
                const int channel = pinSRec.GetBoardChannel() + 1;
                const int pinIndex = pinSRec.GetPinIndex();
                const SITE site = pinSRec.GetSite();
                const int index = pinIndex * numLoadedSites + (site - 1);

                const ConnectionType connection = (test.scalar ? test.connection[0] : test.connection[index]);
                KelvinConnect connInst(connection);
                StringS relays(connInst.getCorrespondingSharkfinRelay(channel).c_str());

                ss.str(""); ss.clear();
                ss << "pins = " << testPins
                   << ", pinIndex = " << pinIndex << ", site = "<< site
                   << ", channel = " << channel << ", connection = " << static_cast<int>(connection)
                   << ", corresponding Sharkfin relays = " << relays;
                subTestHeader(ss.str());

                if (relays != "") {
                    sharkfinObj.SharkfinRelay(sharkfinChRly, relays, RLY_CLOSE);
                    connectedRlys += (connectedRlys.empty() ? relays : "," + relays);
                }

                if (connInst.isLSConnected()) {
                    connectModeM1D[site][pinIndex] = VI_MODE_REMOTE;
                } else {
                    connectModeM1D[site][pinIndex] = VI_MODE_LOCAL;
                }

                // work with expected Results with multisite value
                expTestResultHigh[site][pinIndex] = connInst.getTestResultHigh();
                expTestResultLow[site][pinIndex] = connInst.getTestResultLow();
                expKelvinHighMVM1D[site][pinIndex] = connInst.getMeasureVoltageHigh();
                expKelvinPathMVM1D[site][pinIndex] = connInst.getMeasureVoltageHighLow();
                simKelvinHighMVM1D[site][pinIndex] = connInst.getMeasureSimValueHigh();
                simKelvinPathMVM1D[site][pinIndex] = connInst.getMeasureSimValuePath();
            } //utl_IPinMLIter

            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

            if (verboseLevel() >= 5) {
                std::cout << "##########SharkfinRelayRead##########" << std::endl;
                sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            }

            // Go to 400nA clamps and 500nA Irange to avoid hot switch
            VERBOSE(VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, 500e-9, 400e-9, -400e-9, UTL_VOID));
            TIME.Wait( 50 msec );
            VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE)); //pinsA and shared_PinsA are in the same bank; thus connect/disconnect each time
            VERBOSE(VI.ConnectDZ(testPins, connectModeM1D));

            VERBOSE(VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID));

            FloatM2D simMVM2D(2, numPins);
            if (isSimMode) {
                simMVM2D.SetValue(VI_TEST_KELVIN_HIGH, simKelvinHighMVM1D);
                simMVM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, simKelvinPathMVM1D);
            } else {
                VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
                // report any alarms that occurred
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
#endif
                VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
                VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
            }

            BREAKPOINT("TestKelvin with no optional parameters", "Before VI.TestKelvin", 1);

            VITestKelvinResultStruct results;
            VERBOSE(VI.TestKelvin(testPins, results, simMVM2D));
            VERBOSE_CHECK(checkEqual(testPins, expTestResultHigh, results.TestResultHigh));
            VERBOSE_CHECK(checkEqual(testPins, expTestResultLow, results.TestResultLow));
            VERBOSE_CHECK(checkClose(testPins, expKelvinHighMVM1D, results.MeasureVoltage[VI_TEST_KELVIN_HIGH], GetKelvinPrecision(expKelvinHighMVM1D)));
            VERBOSE_CHECK(checkClose(testPins, expKelvinPathMVM1D, results.MeasureVoltage[VI_TEST_KELVIN_HIGHLOW], GetKelvinPrecision(expKelvinPathMVM1D)));
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            {
                // report any unexpected alarms that occurred
                // - expect to see some Kelvin Alarms and Clamp Alarms
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                GetAlarmsM1D &= ~(VI_ALARM_CLAMP | VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN | VI_ALARM_KELVIN_LOW | VI_ALARM_KELVIN_HIGH);
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
            }
#endif

            VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
            VERBOSE(VI.Disconnect(testPins)); //pinsA and shared_PinsA are in the same bank; thus connect/disconnect each time
            VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            {
                // report any alarms that occurred
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
            }
            BREAKPOINT("TestKelvin with no optional parameters", "After Disconnect, Before VI.ReadAlarms", 1);
            VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif

            // reset all HF/HS
            sharkfinObj.SharkfinRelay(sharkfinChRly, connectedRlys.c_str(), RLY_OPEN);
            sharkfinObj.SharkfinRelaySet(RLY_OPEN);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            BREAKPOINT("TestKelvin with no optional parameters", "After sharkfin reset, Before VI.ReadAlarms", 1);
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
        } //testCases
        sharkfinObj.SharkfinReset();
    } // subTestHeader

    subTestHeader("Validate TestKelvin with various parameter settings");
    {
        struct TestCase {
            const TEST_FUNC testFunc;
            const PinML &pins;
            const bool scalar;
            const std::vector<ConnectionType> connection; // {pin1Site1Connection, pin1Site2Connection, ...}
            const double iForce;
            const double rLoad;
            const double cLoad;
            const double settlingDelay;

            TestCase(const TEST_FUNC testFunc, const PinML& pins, bool scalar, const std::vector<ConnectionType> &connection, const double iForce, const double rLoad, const double cLoad, const double settlingDelay) :
                testFunc(testFunc), pins(pins), scalar(scalar), connection(connection), iForce(iForce), rLoad(rLoad), cLoad(cLoad), settlingDelay(settlingDelay) {}
        };

        const std::vector<TestCase>testCases = {
            //testFunc             pins         scalar  connection                                                                                                                                                                        iforce  rload  cload, settling (0 here represents the non-given parameters)
            { FUNC_PATH_HIGHLOW,   pinsA,       false, { ConnectionType::HF | ConnectionType::HS | ConnectionType::LS, ConnectionType::HF, ConnectionType::HF | ConnectionType::LS, ConnectionType::HF | ConnectionType::HS },                0,     0,     0,      0 },
            { FUNC_PATH_HIGH,      pinsA,       false, { ConnectionType::HF | ConnectionType::HS | ConnectionType::LS, ConnectionType::HF | ConnectionType::HS, ConnectionType::HF | ConnectionType::LS, ConnectionType::HF },                0,     0,     0,      0 },
            { FUNC_FI,             pinsA,        true, { ConnectionType::HF | ConnectionType::HS | ConnectionType::LS },                                                                                                                  10e-6,     0,     0,      0 },
            { FUNC_RLOAD,          pinsA,       false, { ConnectionType::HF | ConnectionType::HS | ConnectionType::LS, ConnectionType::HS | ConnectionType::LS, ConnectionType::HF | ConnectionType::HS, ConnectionType::HF },           100e-6,   1e3,     0,      0 },
            { FUNC_RLOAD,          pinsA,       false, { ConnectionType::HF | ConnectionType::HS | ConnectionType::LS, ConnectionType::HS | ConnectionType::LS, ConnectionType::HF | ConnectionType::HS, ConnectionType::HF },            30e-6,  10e3,     0,      0 },
            { FUNC_RLOAD,          pinsA,       false, { ConnectionType::HF | ConnectionType::HS | ConnectionType::LS, ConnectionType::HF | ConnectionType::LS, ConnectionType::HF | ConnectionType::HS, ConnectionType::HS },            12e-6, 100e3,     0,      0 },
            { FUNC_RLOAD,          pinsA,       false, { ConnectionType::HF | ConnectionType::HS, ConnectionType::HS, ConnectionType::HF, ConnectionType::NO_CONNECT },                                                                10.02e-6,  10e6,     0,      0 },
            { FUNC_SDELAY,         pinsA,       false, { ConnectionType::HF | ConnectionType::HS | ConnectionType::LS, ConnectionType::HS | ConnectionType::LS, ConnectionType::HF | ConnectionType::LS, ConnectionType::LS  },        10.02e-6,  10e6,     0,    1.0 },
            { FUNC_SDELAY_NORLOAD, pinsA_1uF,    true, { ConnectionType::HF | ConnectionType::HS | ConnectionType::LS },                                                                                                                  10e-6,     0,  1e-6,    1.0 },
            { FUNC_FI,             pinsA_1nF,    true, { ConnectionType::HF | ConnectionType::HS },                                                                                                                                       10e-6,     0,  1e-9,      0 },
        };

        int numLoadedSites;
        utl_Sites::GetLoadedSites(numLoadedSites);

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
        UnsignedS testID(100);
#endif

        for (TestCase const &test: testCases) {
            const PinML& testPins(test.pins);
            const utl_IPinML testIPins(UTL_GetInternalPinML(testPins));
            const int numPins(testPins.GetNumPins());
            VIConnectModeM1D connectModeM1D(numPins);

            TMResultM1D expTestResultHigh(numPins);
            TMResultM1D expTestResultLow(numPins);
            FloatM1D expKelvinHighMVM1D(numPins);
            FloatM1D expKelvinPathMVM1D(numPins);
            FloatM1D simKelvinHighMVM1D(numPins);
            FloatM1D simKelvinPathMVM1D(numPins);

            SharkfinBoard sharkfinBoard;
            std::string connectedRlys;

            // handle HF, HS, LS, rLoad and expected results
            for (utl_IPinMLIter pinIter = testIPins.Begin(); !pinIter.End(); ++pinIter) {
                const utl_PinSRec &pinSRec = *pinIter;
                const int channel = pinSRec.GetBoardChannel() + 1;
                const int pinIndex = pinSRec.GetPinIndex();
                const SITE site = pinSRec.GetSite();
                const int index = pinIndex * numLoadedSites + (site - 1);

                const ConnectionType connection = (test.scalar ? test.connection[0] : test.connection[index]);
                KelvinConnect connInst(connection);
                StringS relays(connInst.getCorrespondingSharkfinRelay(channel).c_str());

                ss.str(""); ss.clear();
                ss << "pins = " << testPins
                   << ", pinIndex = " << pinIndex << ", site = "<< site
                   << ", channel = " << channel << ", connection = " << static_cast<int>(connection)
                   << ", corresponding Sharkfin relays = " << relays
                   << ", iforce = " << test.iForce
                   << ", rload = " << test.rLoad
                   << ", cload = " << test.cLoad
                   << ", settling = " << test.settlingDelay;
                subTestHeader(ss.str());

                if (relays != "") {
                    sharkfinObj.SharkfinRelay(sharkfinChRly, relays, RLY_CLOSE);
                    connectedRlys += (connectedRlys.empty() ? relays : "," + relays);
                }

                sharkfinBoard.connectRload(channel, test.rLoad);
                sharkfinBoard.connectCload(channel, test.cLoad);

                if (connInst.isLSConnected()) {
                    connectModeM1D[site][pinIndex] = VI_MODE_REMOTE;
                } else {
                    connectModeM1D[site][pinIndex] = VI_MODE_LOCAL;
                }

                // work with expected Results with multisite value
                expTestResultHigh[site][pinIndex] = connInst.getTestResultHigh(test.testFunc, test.rLoad);
                expTestResultLow[site][pinIndex] = connInst.getTestResultLow(test.testFunc, test.rLoad);
                expKelvinHighMVM1D[site][pinIndex] = connInst.getMeasureVoltageHigh(test.testFunc, test.iForce, test.rLoad);
                expKelvinPathMVM1D[site][pinIndex] = connInst.getMeasureVoltageHighLow(test.testFunc, test.iForce, test.rLoad);
                simKelvinHighMVM1D[site][pinIndex] = connInst.getMeasureSimValueHigh(test.iForce, test.rLoad);
                simKelvinPathMVM1D[site][pinIndex] = connInst.getMeasureSimValuePath(test.iForce, test.rLoad);
            } //utl_IPinMLIter

            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

            if (verboseLevel() >= 5) {
                std::cout << "##########SharkfinRelayRead##########" << std::endl;
                sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            }

            VERBOSE(VI.SetBandwidthV(testPins, VI100_DEF_COMPENSATION_TYPE, test.cLoad));
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            FloatM1D actBandwidthM1D = VI.GetBandwidth(testPins);
            std::cout << "    Bandwidth of " << testPins << " is " << actBandwidthM1D << std::endl;
#endif

            // Go to 400nA clamps and 500nA Irange to avoid hot switch
            VERBOSE(VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, 500e-9, 400e-9, -400e-9, UTL_VOID));
            TIME.Wait( 50 msec );
            VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
            VERBOSE(VI.ConnectDZ(testPins, connectModeM1D));

            VERBOSE(VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID));
            VERBOSE(VI.Wait(testPins));

            FloatM2D simMVM2D(2, numPins);
            if (isSimMode) {
                simMVM2D.SetValue(VI_TEST_KELVIN_HIGH, simKelvinHighMVM1D);
                simMVM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, simKelvinPathMVM1D);
            } else {
                VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
                {
                    // report any alarms that occurred
                    testID += 1;
                    IntM1D GetAlarmsM1D;
                    VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                    if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                        VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                    }
                }
#endif
                VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
                VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
            }

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            std::cout << " ==> testID = " << testID << std::endl;
            // FIXME: 110 & 113 are seeing Active Settle Failure after VI.Gate() which is issued from within VI.TestKelvin()
            // FIXME: 122 is seeing Hot Switch on next VI.Connect() from line 1459 above
            if ( (110 == testID) || (113 == testID) || (122 == testID) ) {
                std::cout << " ==> Check DBG_CON and setup before calling VI.TestKelvin" << std::endl;
            }
#endif
            BREAKPOINT("TestKelvin with various parameter settings", "Before VI.TestKelvin", 1);

            VITestKelvinResultStruct results;
            FloatM1D setForceIValM1D(numPins, test.iForce);
            FloatM1D setRloadM1D(numPins, test.rLoad);
            if (test.testFunc == FUNC_DEFAULT)
                    VERBOSE(VI.TestKelvin(testPins, results, simMVM2D));
            else if (test.testFunc == FUNC_FI)
                    VERBOSE(VI.TestKelvin(testPins, results, simMVM2D, setForceIValM1D));
            else if (test.testFunc == FUNC_RLOAD)
                    VERBOSE(VI.TestKelvin(testPins, results, simMVM2D, setForceIValM1D, setRloadM1D));
            else if (test.testFunc == FUNC_SDELAY)
                    VERBOSE(VI.TestKelvin(testPins, results, simMVM2D, setForceIValM1D, setRloadM1D, test.settlingDelay));
            else if (test.testFunc == FUNC_SDELAY_NORLOAD)
                    VERBOSE(VI.TestKelvin(testPins, results, simMVM2D, setForceIValM1D, UTL_VOID, test.settlingDelay));
            else if (test.testFunc == FUNC_PATH_HIGHLOW)
                    VERBOSE(VI.TestKelvin(testPins, results, simMVM2D, UTL_VOID, UTL_VOID, UTL_VOID, VI_TEST_KELVIN_HIGHLOW));
            else if (test.testFunc == FUNC_PATH_HIGH)
                    VERBOSE(VI.TestKelvin(testPins, results, simMVM2D, UTL_VOID, UTL_VOID, UTL_VOID, VI_TEST_KELVIN_HIGH));
            else
                    VERBOSE_TEXT(std::cout << "An unexpected test.testFunc value was encountered." << std::endl);

            VERBOSE_CHECK(checkEqual(testPins, expTestResultHigh, results.TestResultHigh));
            VERBOSE_CHECK(checkEqual(testPins, expTestResultLow, results.TestResultLow));
            VERBOSE_CHECK(checkClose(testPins, expKelvinHighMVM1D, results.MeasureVoltage[VI_TEST_KELVIN_HIGH], GetKelvinPrecision(expKelvinHighMVM1D)));
            VERBOSE_CHECK(checkClose(testPins, expKelvinPathMVM1D, results.MeasureVoltage[VI_TEST_KELVIN_HIGHLOW], GetKelvinPrecision(expKelvinPathMVM1D)));

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            {
                // report any unexpected alarms that occurred
                // - expect to see some Kelvin Alarms and Clamp Alarms
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                GetAlarmsM1D &= ~(VI_ALARM_CLAMP | VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN | VI_ALARM_KELVIN_LOW | VI_ALARM_KELVIN_HIGH);
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
            }
#endif
            VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
            VERBOSE(VI.Disconnect(testPins));
            VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            {
                // report any unexpected alarms that occurred
                // TBD - expect to see some Clamp Alarms
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                //GetAlarmsM1D &= ~(VI_ALARM_CLAMP | VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN);
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
            }
            BREAKPOINT("TestKelvin with various parameter settings", "After Disconnect, Before VI.ReadAlarms", 1);
            VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
            // reset all HF/HS
            sharkfinObj.SharkfinRelay(sharkfinChRly, connectedRlys.c_str(), RLY_OPEN);
            sharkfinBoard.disconnectRload();
            sharkfinBoard.disconnectCload();
            sharkfinObj.SharkfinRelaySet(RLY_OPEN);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            BREAKPOINT("TestKelvin with various parameter settings", "After sharkfin reset, Before VI.ReadAlarms", 1);
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
            // restore to default bandwidthV
            VERBOSE(VI.SetBandwidthV(testPins, VI100_DEF_COMPENSATION_TYPE, VI100_DEF_COMPENSATION_VCLOAD));
        } //testCases
        sharkfinObj.SharkfinReset();
    } // subTestHeader

    subTestHeader("Validate non-scalar TestKelvin with various parameter settings");
    {
        // only test the case that HF, HS, and LS are connected
        const std::vector<double> nonScalarForceI = { 100e-6, 12e-6 }; //site1 val, site2 val
        const std::vector<double> nonScalarRload = { 1e3, 100e3 }; //site1 val, site2 val
        const double settlingDelay(1.0);
        const PinML& testPins(pinsA);
        const utl_IPinML testIPins(UTL_GetInternalPinML(testPins));
        const int numPins(testPins.GetNumPins());

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
        UnsignedS testID(200);
#endif

        SharkfinBoard sharkfinBoard;
        // HF, HS connection
        KelvinConnect connInst(ConnectionType::HF | ConnectionType::HS | ConnectionType::LS);
        StringS relays(SharkfinBoard::getPinsARelays().c_str());
        sharkfinObj.SharkfinRelay(sharkfinChRly, relays, RLY_CLOSE);

        for (utl_IPinMLIter pinIter = testIPins.Begin(); !pinIter.End(); ++pinIter) {
            const int channel = pinIter->GetBoardChannel() + 1;
            const SITE site = pinIter->GetSite();
            const double rLoad(nonScalarRload[site-1]);
            sharkfinBoard.connectRload(channel, rLoad);
        }

        sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
        if (verboseLevel() >= 5) {
            std::cout << "##########SharkfinRelayRead##########" << std::endl;
            sharkfinObj.SharkfinRelayRead(sharkfinChRly);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
        }

        VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.ConnectDZ(testPins, VI_MODE_REMOTE));

        TMResultM1D expTestResultHigh(numPins);
        TMResultM1D expTestResultLow(numPins);
        FloatM1D expKelvinHighMVM1D(numPins);
        FloatM1D expKelvinPathMVM1D(numPins);
        FloatM1D simKelvinHighMVM1D(numPins);
        FloatM1D simKelvinPathMVM1D(numPins);
        FloatM2D simMVM2D(2, numPins);

        VITestKelvinResultStruct results;
        FloatM1D setForceIValM1D(numPins);
        FloatM1D setRloadM1D(numPins);

        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
            const SITE site(sItr.GetValue());
            const double forceI(nonScalarForceI[site-1]);
            const double rLoad(nonScalarRload[site-1]);

            expTestResultHigh[site] = connInst.getTestResultHigh(FUNC_SDELAY, rLoad);
            expTestResultLow[site] = connInst.getTestResultLow(FUNC_SDELAY, rLoad);
            expKelvinHighMVM1D[site] = connInst.getMeasureVoltageHigh(FUNC_SDELAY, forceI, rLoad);
            expKelvinPathMVM1D[site] = connInst.getMeasureVoltageHighLow(FUNC_SDELAY, forceI, rLoad);
            simKelvinHighMVM1D[site] = connInst.getMeasureSimValueHigh(forceI, rLoad);
            simKelvinPathMVM1D[site] = connInst.getMeasureSimValuePath(forceI, rLoad);
            setForceIValM1D[site] = forceI;
            setRloadM1D[site] = rLoad;
        }
        if (isSimMode) {
            simMVM2D.SetValue(VI_TEST_KELVIN_HIGH, simKelvinHighMVM1D);
            simMVM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, simKelvinPathMVM1D);
        } else {
            VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            {
                // report any alarms that occurred
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
            }
#endif
            VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
        }

        BREAKPOINT("non-scalar TestKelvin with various parameter settings", "Before VI.TestKelvin", 1);

        VERBOSE(VI.TestKelvin(testPins, results, simMVM2D, setForceIValM1D, setRloadM1D, settlingDelay));

        VERBOSE_CHECK(checkEqual(testPins, expTestResultHigh, results.TestResultHigh));
        VERBOSE_CHECK(checkEqual(testPins, expTestResultLow, results.TestResultLow));
        VERBOSE_CHECK(checkClose(testPins, expKelvinHighMVM1D, results.MeasureVoltage[VI_TEST_KELVIN_HIGH], GetKelvinPrecision(expKelvinHighMVM1D)));
        VERBOSE_CHECK(checkClose(testPins, expKelvinPathMVM1D, results.MeasureVoltage[VI_TEST_KELVIN_HIGHLOW], GetKelvinPrecision(expKelvinPathMVM1D)));

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
        {
            // report any unexpected alarms that occurred
            // - expect to see some Clamp Alarms
            testID += 1;
            IntM1D GetAlarmsM1D;
            VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
            GetAlarmsM1D &= ~(VI_ALARM_CLAMP | VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN);
            if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
            }
        }
#endif
        VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
        VERBOSE(VI.Disconnect(testPins));
        VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
        {
            // report any alarms that occurred
            testID += 1;
            IntM1D GetAlarmsM1D;
            VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
            if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
            }
        }
        BREAKPOINT("non-scalar TestKelvin with various parameter settings", "After Disconnect, Before VI.ReadAlarms", 1);
        VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
        VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif

        // reset all HF/HS
        sharkfinObj.SharkfinRelay(sharkfinChRly, relays, RLY_OPEN);
        sharkfinBoard.disconnectRload();
        sharkfinObj.SharkfinRelaySet(RLY_OPEN);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
        sharkfinObj.SharkfinReset();
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
        BREAKPOINT("non-scalar TestKelvin with various parameter settings", "After sharkfin reset, Before VI.ReadAlarms", 1);
        VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
    } // subTestHeader

    subTestHeader("Validate TestKelvin with various pre-conditions");
    {
        // only test the case that HF, HS, and LS are connected
        const std::vector<PRESET_FUNC> presetFuncs = { PRESET_BW, PRESET_FI, PRESET_FIRANGE };
        const std::vector<double> preSetForceIValues= { 0.0, 500e-9, 40e-6, 40e-6 };
        const PinML& testPins(pinsA);
        const int numPins(testPins.GetNumPins());

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
        UnsignedS testID(300);
#endif

        SharkfinBoard sharkfinBoard;

        for (PRESET_FUNC const &presetFunc: presetFuncs) {
            // HF, HS connection
            KelvinConnect connInst(ConnectionType::HF | ConnectionType::HS | ConnectionType::LS);
            StringS relays(SharkfinBoard::getPinsARelays().c_str());
            sharkfinObj.SharkfinRelay(sharkfinChRly, relays, RLY_CLOSE);

            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

            if (verboseLevel() >= 5) {
                std::cout << "##########SharkfinRelayRead##########" << std::endl;
                sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            }

            VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
            VERBOSE(VI.ConnectDZ(testPins, VI_MODE_REMOTE));

            VERBOSE(VI.SetMeasureVRange(testPins, 2.5));

            ss.str(""); ss.clear();
            ss << "pins = " << testPins;

            // presetup
            if (presetFunc == PRESET_BW) {
                ss << ", Bandwidth = 80kHz";
                VERBOSE(VI.SetBandwidth(testPins, 80e3));
            } else if (presetFunc == PRESET_FIRANGE) {
                ss << ", FI=10uA IRng=500mA";
                VERBOSE(VI.ForceI(testPins, 10e-6, 500e-3));
            } else if (presetFunc == PRESET_FI) {
                FloatM1D presetForceI(numPins);
                for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
                    SITE site(sItr.GetValue());
                    for (int i = 0; i < numPins; i++) {
                        const int idx = i + (site - 1)*2;
                        if (idx < preSetForceIValues.size())
                            presetForceI[site][i] = preSetForceIValues[idx];
                    }
                }
                ss << ", FI= " << presetForceI;
                VERBOSE(VI.ForceI(testPins, presetForceI));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                usleep(fi_delay_us);
#endif
            } else {
                ss << ", Unexpected test.presetFunc value = " << presetFunc;
                VERBOSE_TEXT(std::cout << "An unexpected test.presetFunc value was encountered." << std::endl);
            }
            subTestHeader(ss.str());

            // No need to gate on for precondition test
            // VERBOSE(VI.Gate(testPins, VI_GATE_ON));
            // VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur

            TMResultM1D expTestResultHigh(numPins, connInst.getTestResultHigh());
            TMResultM1D expTestResultLow(numPins, connInst.getTestResultLow());
            FloatM1D expKelvinHighMVM1D(numPins, connInst.getMeasureVoltageHigh());
            FloatM1D expKelvinPathMVM1D(numPins, connInst.getMeasureVoltageHighLow());
            FloatM1D simKelvinHighMVM1D(numPins, connInst.getMeasureSimValueHigh());
            FloatM1D simKelvinPathMVM1D(numPins, connInst.getMeasureSimValuePath());

            FloatM2D simMVM2D(2, numPins);
            if (isSimMode) {
                simMVM2D.SetValue(VI_TEST_KELVIN_HIGH, simKelvinHighMVM1D);
                simMVM2D.SetValue(VI_TEST_KELVIN_HIGHLOW, simKelvinPathMVM1D);
            } else {
                VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
                {
                    // report any alarms that occurred
                    testID += 1;
                    IntM1D GetAlarmsM1D;
                    VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                    if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                        VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                    }
                }
#endif
                VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
                VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
            }

            BREAKPOINT("TestKelvin with various pre-conditions", "Before VI.TestKelvin", 1);

            VITestKelvinResultStruct results;
            VERBOSE(VI.TestKelvin(testPins, results, simMVM2D));
            VERBOSE_CHECK(checkEqual(testPins, expTestResultHigh, results.TestResultHigh));
            VERBOSE_CHECK(checkEqual(testPins, expTestResultLow, results.TestResultLow));
            VERBOSE_CHECK(checkClose(testPins, expKelvinHighMVM1D, results.MeasureVoltage[VI_TEST_KELVIN_HIGH], GetKelvinPrecision(expKelvinHighMVM1D)));
            VERBOSE_CHECK(checkClose(testPins, expKelvinPathMVM1D, results.MeasureVoltage[VI_TEST_KELVIN_HIGHLOW], GetKelvinPrecision(expKelvinPathMVM1D)));

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            {
                // report any unexpected alarms that occurred
                // - expect to see some Clamp Alarms
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                GetAlarmsM1D &= ~(VI_ALARM_CLAMP | VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN);
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
            }
#endif
            VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
            VERBOSE(VI.Disconnect(testPins));
            VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins))); // no timeout should occur
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            {
                // report any alarms that occurred
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
            }
            BREAKPOINT("TestKelvin with various pre-conditions", "After Disconnect, Before VI.ReadAlarms", 1);
            VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif

            // reset all HF/HS
            sharkfinObj.SharkfinRelay(sharkfinChRly, relays, RLY_OPEN);
            sharkfinObj.SharkfinRelaySet(RLY_OPEN);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            BREAKPOINT("TestKelvin with various pre-conditions", "After sharkfin reset, Before VI.ReadAlarms", 1);
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
        } //presetFuncs
    } // subTestHeader

    if (!isSimMode) {
        subTestHeader("Validate VI.TestKelvin with (MV > 1% of range) || (MI > 1% of range)");
        {
            const PinML& testPins(pinsA);
            const int numPins(testPins.GetNumPins());
            VITestKelvinResultStruct results;
            FloatM2D simMVM2D(2, numPins);

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            UnsignedS testID(400);
#endif

            SharkfinBoard sharkfinBoard;

            // HF, HS connection
            KelvinConnect connInst(ConnectionType::HF | ConnectionType::HS | ConnectionType::LS);
            StringS relays(SharkfinBoard::getPinsARelays().c_str());
            sharkfinObj.SharkfinRelay(sharkfinChRly, relays, RLY_CLOSE);
            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

            if (verboseLevel() >= 5) {
                std::cout << "##########SharkfinRelayRead##########" << std::endl;
                sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            }

            VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
            VERBOSE(VI.ConnectDZ(testPins, VI_MODE_REMOTE));
            VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            {
                // report any alarms that occurred
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
            }
#endif
            // ForceV > 1% MVRange
            VERBOSE(VI.ForceV(testPins, 1.25));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
            usleep(fi_delay_us);
#else
            VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
#endif
            VERBOSE(VI.SetMeasureVRange(testPins, 1.25));
            VERBOSE(VI.Gate(testPins, VI_GATE_ON));
            VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
            VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            BREAKPOINT("TestKelvin with FV > 1% MVRange", "Before check VI_ALARM_NONE", 1);
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
            NEGATIVE(VI.TestKelvin(testPins, results, simMVM2D));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
            VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ, fi_delay_us));
#else
            VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ));
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            {
                // report any unexpected alarms that occurred
                // - expect to see some Clamp Alarms
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                GetAlarmsM1D &= ~(VI_ALARM_CLAMP | VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN);
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
            }
#endif
            VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
#endif

            // Connect Rload for FI
            const utl_IPinML testIPins(UTL_GetInternalPinML(testPins));
            const double rLoad(1e3);
            for (utl_IPinMLIter pinIter = testIPins.Begin(); !pinIter.End(); ++pinIter) {
                const int channel = pinIter->GetBoardChannel() + 1;
                const SITE site = pinIter->GetSite();
                sharkfinBoard.connectRload(channel, rLoad);
            }

            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            if (verboseLevel() >= 5) {
                std::cout << "##########SharkfinRelayRead##########" << std::endl;
                sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            }

            // ForceI > 1% MIRange
            VERBOSE(VI.Force(testPins, VI_FORCE_I, 5e-6, 5e-6, VI100_DEF_MEASURE_VRANGE, 0.5, -0.5, UTL_VOID));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
            usleep(fi_delay_us);
#else
            VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
#endif
            VERBOSE(VI.Gate(testPins, VI_GATE_ON));
            VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            {
                // report any unexpected alarms that occurred
                // - expect to see some Clamp Alarms
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                GetAlarmsM1D &= ~(VI_ALARM_CLAMP | VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN);
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
            }
#endif
            VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            BREAKPOINT("TestKelvin with FI > 1% MIRange", "Before check VI_ALARM_NONE", 1);
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
            NEGATIVE(VI.TestKelvin(testPins, results, simMVM2D, FloatM1D(numPins, 100e-6), FloatM1D(numPins, rLoad)));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
            VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ, fi_delay_us));
#else
            VERBOSE(GateOff(testPins, VI_GATE_OFF_LOZ));
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            {
                // report any unexpected alarms that occurred
                // - expect to see some Clamp Alarms
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                GetAlarmsM1D &= ~(VI_ALARM_CLAMP | VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN);
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
            }
#endif
            VERBOSE(VI.ReadAlarms(testPins));  // clear any transient alarms that occurred
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no active alarms have persisted
#endif
#endif
            VERBOSE(VI.Disconnect(testPins));
            VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            {
                // report any alarms that occurred
                testID += 1;
                IntM1D GetAlarmsM1D;
                VERBOSE(GetAlarmsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE));
                if ( false == checkEqual(testPins, VI_ALARM_NONE, GetAlarmsM1D) ) {
                    VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT, testID);
                }
            }
            BREAKPOINT("TestKelvin with FI > 1% MIRange", "After Disconnect, Before VI.ReadAlarms", 1);
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no alarms have occurred
#endif
            // reset all HF/HS
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            VERBOSE_TEXT(std::cout << "    ---- Disconnect Sharkfin loads and open Sharkfin relays ----" << std::endl);
            BREAKPOINT("TestKelvin with FI > 1% MIRange", "Before Reset Sharkfin", 1);
#endif
            sharkfinBoard.disconnectRload();
            sharkfinObj.SharkfinRelay(sharkfinChRly, relays, RLY_OPEN);
            sharkfinObj.SharkfinRelaySet(RLY_OPEN);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_NONE, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // confirm no alarms have occurred
#endif
        } // subTestHeader
    }

    // reset to default
    VI.Initialize(pinsA);

    sharkfinObj.SharkfinReset();

#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
    setExtendedValidation(false);
#endif
}

TEST(SafeHotSwitchDetectionTest)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif
    VI100StatusValidator Validator;

    // This test should provide coverage for the following elements (not all need to be tested in a single execution, e.g opVars could be used to enable/disable various pieces)
    // Some of the coverage might be manual integration oriented or EDVT'ish (not part of the SQA regression coverage)
    //
    // Segments: Channels 1:16, 17:32
    // Ports: A, B
    // Sites: None Enabled, Each enabled separately, Both Enabled
    // Stale (Hot switch, active settle conditions exists before API of interest is called) & not-Stale
    // Hot Switch: Close Error (Connect oriented), Open Error (Disconnect oriented)
    // API's of interest (API's that check and report hot switch and active settle conditions): Connect, Disconnect, Wait, ReadAlarms, ManageAlarms, Initialize
    // Extended Validation: Enabled, Disabled
    //
    // The following are not yet covered:
    // 1. Stale (HS, AS), Connect, Extended Validation Enabled & Disabled
    // 2. Stale (HS, AS), Disconnect, Extended Validation Enabled & Disabled
    // 3. Hot Switch caused by VI.Initialize()

    const char * testPinName[]      = { "pinsA",           "pinsB" };
    const char * aggressorPinName[] = { "pinsA_aggressor", "pinsB_aggressor" };

    bool   extendedValidation = boolVar("SafeHotSwitchDetectionTest_extendedValidation", false);
    bool   testInitAfterCloseHS = boolVar("SafeHotSwitchDetectionTest_initAfterCloseHS", false);
    bool   testInitAfterOpenHS = boolVar("SafeHotSwitchDetectionTest_initAfterOpenHS", false);
    bool   showAlarms    = boolVar("SafeHotSwitchDetectionTest_showAlarms", false);
    double iclampFactor  = floatVar("SafeHotSwitchDetectionTest_iclampFactor", 1.02);

    FloatS  vRange  = 10;
    FloatS  vPos    = vRange;
    FloatS  vNeg    = 0;

    FloatS  iRange  = 5_uA;
    FloatS  iPos    = +iRange * iclampFactor;
    FloatS  iNeg    = -iRange * iclampFactor;

    using namespace LTXC::PHX_VI100::SEG1::VIC;

    VERBOSE_TEXT(std::cout << "* Testing with Extended Validation " << (extendedValidation ? "ENABLED" : "DISABLED") << std::endl);

    subTestHeader("Check Connect, Disconnect and ReadAlarms interactions with Hot Switching");
    for ( int i(0); i < (sizeof(testPinName) / sizeof(char *)); ++i ) {
        VI.SetTimeout(500_ms);
        VERBOSE_TEXT(std::cout << "    ---- Testing " << testPinName[i] << " using " << aggressorPinName[i] << " ----" << std::endl);
        PinML testPins(testPinName[i]);
        PinML aggressorPins(aggressorPinName[i]);
        PinML usedPins(testPins + aggressorPins);

        const int numTestPins(testPins.GetNumPins());

        VERBOSE(VI.SetClampsV       (usedPins, vPos, vNeg));
        VERBOSE(VI.SetMeasureVRange (usedPins, vRange));
        // Avoid extended validation warnings about coercion of the IClamp values
        VERBOSE(VI.SetClampsI       (usedPins, iPos, iNeg));  // This line will cause coercion of the IClamps to 4% of the default 5mA Irange
        VERBOSE(VI.SetMeasureIRange (usedPins, iRange));      // This line will cause the IClamps to be rewritten to the desired value within the specified IRange
        //VERBOSE(VI.SetBandwidth     (usedPins, 5_kHz));
        BREAKPOINT("SafeHotSwitchDetectionTest", "After initial setup", 1);

        if ( extendedValidation )
            setExtendedValidation(true);

        VERBOSE(VI.Force      (aggressorPins, VI_FORCE_I, 0_uA, 500_uA, vRange, vPos, vNeg, UTL_VOID));
        VERBOSE(VI.Connect    (aggressorPins, VI_TO_DUT, VI_MODE_LOCAL));  // switches to Gate OFF HIZ before the connect
        VERBOSE(VI.Gate       (aggressorPins, VI_GATE_ON));
        // safely drive small amount of current into testPins; this will cause a clamp at 1V which will cause an active settling timeout
        VERBOSE(VI.Force      (aggressorPins, VI_FORCE_I, 500_uA, 500_uA, vRange, 1_V, vNeg, UTL_VOID));

        // Confirm wait reporting of active settle timeout (wait return status and what gets reported in the dataviewer)
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
        // This has a dependency on extended validation state and sites enabled/disabled state.
        // TODO FIXME - For a given set of these states, inconsistent results have been observed.
        // For example - With all sites enabled, clamp and thus active settle and wait timeout status is not consistent between happening on all pins all sites, only SITE_1 or only SITE_2.
        const int numAggressorPins(aggressorPins.GetNumPins());
        BoolM1D expResultM1D(numAggressorPins, (isSimMode ? false : true));
#if 0
        if ( extendedValidation && (0 == strcmp(aggressorPinName[i], "pinsB_aggressor")) ) {
            // e.g. SITE_1 of the pins should expect false
            for ( int pinIndex(0); pinIndex < numAggressorPins; ++pinIndex )
                expResultM1D[SITE_1][pinIndex ] = false;
        }
#endif
        VERBOSE_CHECK(checkEqual(aggressorPins, expResultM1D, VI.Wait(aggressorPins)));
#else
        VERBOSE(VI.Wait(aggressorPins));
#endif

        VERBOSE(VI.ReadAlarms(aggressorPins));  // clear any transient alarms that occurred
        if (!isSimMode && showAlarms)
            VERBOSE(VI.ManageAlarms(aggressorPins, VI_ALARM_ACTION_DISPLAY_REPORT));

        VERBOSE(VI.Gate       (testPins, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Force      (testPins, VI_FORCE_V, 0_V, vRange, iRange, iPos, iNeg, UTL_VOID));
        VERBOSE(VI.Connect    (testPins, VI_TO_DUT, VI_MODE_LOCAL));  // Hot switch (HOTSWITCH_CHK.CLOSE_ERR) should happen upon execution of this line
        if ( !isSimMode ) {
#ifdef VI100_DEBUG_HOT_SWITCH
            // Read HOTSWITCH_CHK register for each needed segment and display its value (check it has the correct setting)
            // If extended validation is enabled, the register should indicate no HS on testPins as VI.Connect() would have reported the HS and cleared it.
            // If extended validation is disabled, the register should indicate HS on testPins.
            readSegmentRegister(testPins, HOTSWITCH_CHK, HOTSWITCH_CHK_REG_NAME);
#endif

            // The expected alarms will depend on the status of extended validation
            // When extended validation is disabled, the VI.Connect above will not clear the Hot Switch that gets reported via VI_ALARM_GATE; It will clear it when extended validation is enabled.
            IntM1D expAlarmsM1D(numTestPins, (VI_ALARM_GATE | VI_ALARM_CLAMP | VI_ALARM_CLAMP_MIN));
            if ( extendedValidation )
                expAlarmsM1D -= VI_ALARM_GATE;
            VERBOSE_CHECK(checkEqual(testPins, expAlarmsM1D, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // don't clear alarms yet as will next check for correct hot switch detected

            //TODO: Fix next part to call using PinM not PinML
            //UnsignedM1D alarmConditions;
            //VERBOSE(VI.ManageAlarms(testPins, VI_ALARM_ACTION_GET_CONDITION, VI_ALARM_GATE, alarmConditions));
            //VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_CONDITION_GATE_HOT_SWITCH_EVENT, alarmConditions));
            if (showAlarms)
                VERBOSE(VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT));
            VERBOSE(VI.ReadAlarms(testPins));  // clear any alarms that occurred
        }

        VERBOSE(VI.Gate            (testPins, VI_GATE_ON));
        VERBOSE(VI.SetMeasureVRange(testPins, 10_V));
        VERBOSE(VI.Gate            (testPins, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Disconnect      (testPins)); // Hot switch (HOTSWITCH_CHK.OPEN_ERR) should happen upon execution of this line
        if ( !isSimMode ) {
#ifdef VI100_DEBUG_HOT_SWITCH
            // Read HOTSWITCH_CHK register for each needed segment and display its value (check it has the correct setting)
            // If extended validation is enabled, the register should indicate no HS on testPins as VI.Disconnect() would have reported the HS and cleared it.
            // If extended validation is disabled, the register should indicate HS on testPins.
            readSegmentRegister(testPins, HOTSWITCH_CHK, HOTSWITCH_CHK_REG_NAME);
#endif

            // The expected alarms will depend on the status of extended validation
            // When extended validation is disabled, the VI.Disconnect above will not clear the Hot Switch that gets reported via VI_ALARM_GATE; It will clear it when extended validation is enabled.
            IntM1D expAlarmsM1D(numTestPins, (VI_ALARM_GATE | VI_ALARM_CLAMP | VI_ALARM_CLAMP_MIN));
            if ( extendedValidation )
                expAlarmsM1D -= VI_ALARM_GATE;
            VERBOSE_CHECK(checkEqual(testPins, expAlarmsM1D, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // don't clear alarms yet as will next check for correct hot switch detected

            //TODO: Fix next part to call using PinM not PinML
            //UnsignedM1D alarmConditions;
            //VERBOSE(VI.ManageAlarms(testPins, VI_ALARM_ACTION_GET_CONDITION, VI_ALARM_GATE, alarmConditions));
            //VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_CONDITION_GATE_HOT_SWITCH_EVENT, alarmConditions));
            if (showAlarms)
                VERBOSE(VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT));
            VERBOSE(VI.ReadAlarms(testPins));  // clear any alarms that occurred
        }

        VERBOSE(VI.Gate       (aggressorPins, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Disconnect (aggressorPins));

        // reset to default
        VERBOSE(VI.Initialize(usedPins));

        if ( extendedValidation )
            setExtendedValidation(false);
    }

    if ( testInitAfterCloseHS ) {
        subTestHeader("Check Initialize interaction with Hot Switching caused by Connect");
        for ( int i(0); i < (sizeof(testPinName) / sizeof(char *)); ++i ) {
            VI.SetTimeout(500_ms);
            VERBOSE_TEXT(std::cout << "    ---- Testing " << testPinName[i] << " using " << aggressorPinName[i] << " ----" << std::endl);
            PinML testPins(testPinName[i]);
            PinML aggressorPins(aggressorPinName[i]);
            PinML usedPins(testPins + aggressorPins);

            VERBOSE(VI.SetClampsV       (usedPins, vPos, vNeg));
            VERBOSE(VI.SetMeasureVRange (usedPins, vRange));
            // Avoid extended validation warnings about coercion of the IClamp values
            VERBOSE(VI.SetClampsI       (usedPins, iPos, iNeg));  // This line will cause coercion of the IClamps to 4% of the default 5mA Irange
            VERBOSE(VI.SetMeasureIRange (usedPins, iRange));      // This line will cause the IClamps to be rewritten to the desired value within the specified IRange
            //VERBOSE(VI.SetBandwidth     (usedPins, 5_kHz));
            BREAKPOINT("SafeHotSwitchDetectionTest", "After initial setup", 1);

            VERBOSE(VI.Force      (aggressorPins, VI_FORCE_I, 0_uA, 500_uA, vRange, vPos, vNeg, UTL_VOID));
            VERBOSE(VI.Connect    (aggressorPins, VI_TO_DUT, VI_MODE_LOCAL));  // switches to Gate OFF HIZ before the connect
            VERBOSE(VI.Gate       (aggressorPins, VI_GATE_ON));
            // safely drive small amount of current into testPins; this will cause a clamp at 1V which will cause an active settling timeout
            VERBOSE(VI.Force      (aggressorPins, VI_FORCE_I, 500_uA, 500_uA, vRange, 1_V, vNeg, UTL_VOID));

            // Confirm wait reporting of active settle timeout (wait return status and what gets reported in the dataviewer)
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
            // This has a dependency on extended validation state and sites enabled/disabled state.
            // TODO FIXME - For a given set of these states, inconsistent results have been observed.
            // For example - With all sites enabled, clamp and thus active settle and wait timeout status is not consistent between happening on all pins all sites, only SITE_1 or only SITE_2.
            const int numAggressorPins(aggressorPins.GetNumPins());
            BoolM1D expResultM1D(numAggressorPins, (isSimMode ? false : true));
#if 0
            if ( extendedValidation && (0 == strcmp(aggressorPinName[i], "pinsB_aggressor")) ) {
                // e.g. SITE_1 of the pins should expect false
                for ( int pinIndex(0); pinIndex < numAggressorPins; ++pinIndex )
                    expResultM1D[SITE_1][pinIndex ] = false;
            }
#endif
            VERBOSE_CHECK(checkEqual(aggressorPins, expResultM1D, VI.Wait(aggressorPins)));
#else
            VERBOSE(VI.Wait(aggressorPins));
#endif

            VERBOSE(VI.Gate       (testPins, VI_GATE_OFF_LOZ));
            VERBOSE(VI.Force      (testPins, VI_FORCE_V, 0_V, vRange, iRange, iPos, iNeg, UTL_VOID));
            VERBOSE(VI.Connect    (testPins, VI_TO_DUT, VI_MODE_LOCAL));  // Hot switch (HOTSWITCH_CHK.CLOSE_ERR) should happen upon execution of this line

            if ( extendedValidation )
                setExtendedValidation(true);

            VERBOSE(VI.Initialize (testPins));  // Handle hot switching and reset to default

            if ( extendedValidation )
                setExtendedValidation(false);
        }
    }

    if ( testInitAfterOpenHS ) {
        subTestHeader("Check Initialize interaction with Hot Switching caused by Disconnect");
        for ( int i(0); i < (sizeof(testPinName) / sizeof(char *)); ++i ) {
            VI.SetTimeout(500_ms);
            VERBOSE_TEXT(std::cout << "    ---- Testing " << testPinName[i] << " using " << aggressorPinName[i] << " ----" << std::endl);
            PinML testPins(testPinName[i]);
            PinML aggressorPins(aggressorPinName[i]);
            PinML usedPins(testPins + aggressorPins);

            VERBOSE(VI.SetClampsV       (usedPins, vPos, vNeg));
            VERBOSE(VI.SetMeasureVRange (usedPins, vRange));
            // Avoid extended validation warnings about coercion of the IClamp values
            VERBOSE(VI.SetClampsI       (usedPins, iPos, iNeg));  // This line will cause coercion of the IClamps to 4% of the default 5mA Irange
            VERBOSE(VI.SetMeasureIRange (usedPins, iRange));      // This line will cause the IClamps to be rewritten to the desired value within the specified IRange
            //VERBOSE(VI.SetBandwidth     (usedPins, 5_kHz));
            BREAKPOINT("SafeHotSwitchDetectionTest", "After initial setup", 1);

            VERBOSE(VI.Force      (aggressorPins, VI_FORCE_I, 0_uA, 500_uA, vRange, vPos, vNeg, UTL_VOID));
            VERBOSE(VI.Connect    (aggressorPins, VI_TO_DUT, VI_MODE_LOCAL));  // switches to Gate OFF HIZ before the connect
            VERBOSE(VI.Gate       (aggressorPins, VI_GATE_ON));
            // safely drive small amount of current into testPins; this will cause a clamp at 1V which will cause an active settling timeout
            VERBOSE(VI.Force      (aggressorPins, VI_FORCE_I, 500_uA, 500_uA, vRange, 1_V, vNeg, UTL_VOID));
            VERBOSE(VI.Wait       (aggressorPins));

            VERBOSE(VI.Gate       (testPins, VI_GATE_OFF_LOZ));
            VERBOSE(VI.Force      (testPins, VI_FORCE_V, 0_V, vRange, iRange, iPos, iNeg, UTL_VOID));
            VERBOSE(VI.Connect    (testPins, VI_TO_DUT, VI_MODE_LOCAL));  // Hot switch (HOTSWITCH_CHK.CLOSE_ERR) should happen upon execution of this line
            if ( !testInitAfterCloseHS )
                VERBOSE(VI.ReadAlarms (testPins));  // clear any alarms that occurred

            VERBOSE(VI.Gate            (testPins, VI_GATE_ON));
            VERBOSE(VI.SetMeasureVRange(testPins, 10_V));
            VERBOSE(VI.Gate            (testPins, VI_GATE_OFF_LOZ));
            VERBOSE(VI.Disconnect      (testPins)); // Hot switch (HOTSWITCH_CHK.OPEN_ERR) should happen upon execution of this line

            if ( extendedValidation )
                setExtendedValidation(true);

            VERBOSE(VI.Initialize (testPins));  // Handle hot switching and reset to default

            if ( extendedValidation )
                setExtendedValidation(false);
        }
    }
}

TEST(SPR194457)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif
    VI100StatusValidator Validator;

    // This test is intended to aid investigation of behavior reported in SPR194457
    // Relative to Stefens proposed experiment,
    // - pinsA and pinsB are essentially vi1, the test pin
    // - pinsA_aggressor and pinsB_aggressor are essentially vi2, the fault pin

    const char * testPinName[]      = { "pinsA",           "pinsB" };
    const char * aggressorPinName[] = { "pinsA_aggressor", "pinsB_aggressor" };

    bool   extendedValidation = boolVar("SPR194457_extendedValidation", false);
    bool   showAlarms    = boolVar("SPR194457_showAlarms", false);
    double iclampFactor  = floatVar("SPR194457_iclampFactor", 1.02);
    double delayBetween_Gate_On_OffLoZ  = floatVar("SPR194457_delayBetween_Gate_On_OffLoZ", 0.600);
    double delayBetween_Gate_Disconnect  = floatVar("SPR194457_delayBetween_Gate_Disconnect", 0.010);

    FloatS  vRange  = 10;
    FloatS  vPos    = vRange;
    FloatS  vNeg    = 0;

    FloatS  iRange  = 5_uA;
    FloatS  iPos    = +iRange * iclampFactor;
    FloatS  iNeg    = -iRange * iclampFactor;

    using namespace LTXC::PHX_VI100::SEG1::VIC;

    VERBOSE_TEXT(std::cout << "* Testing with Extended Validation " << (extendedValidation ? "ENABLED" : "DISABLED") << std::endl);

    std::ostringstream stm;
    stm << "Check Disconnect interaction with Hot Switching using delay " << delayBetween_Gate_Disconnect << " between Gate Off & Disconnect";
    subTestHeader(stm.str().c_str());

    for ( int i(0); i < (sizeof(testPinName) / sizeof(char *)); ++i ) {
        VI.SetTimeout(500_ms);
        VERBOSE_TEXT(std::cout << "    ---- Testing " << testPinName[i] << " using " << aggressorPinName[i] << " ----" << std::endl);
        PinML testPins(testPinName[i]);
        PinML aggressorPins(aggressorPinName[i]);
        PinML usedPins(testPins + aggressorPins);

        const int numTestPins(testPins.GetNumPins());

        VERBOSE(VI.SetClampsV       (usedPins, vPos, vNeg));
        VERBOSE(VI.SetMeasureVRange (usedPins, vRange));
        // Avoid extended validation warnings about coercion of the IClamp values
        VERBOSE(VI.SetClampsI       (usedPins, iPos, iNeg));  // This line will cause coercion of the IClamps to 4% of the default 5mA Irange
        VERBOSE(VI.SetMeasureIRange (usedPins, iRange));      // This line will cause the IClamps to be rewritten to the desired value within the specified IRange
        //VERBOSE(VI.SetBandwidth     (usedPins, 5_kHz));
        BREAKPOINT("SPR194457", "After initial setup", 1);

        if ( extendedValidation )
            setExtendedValidation(true);

        VERBOSE(VI.Force      (aggressorPins, VI_FORCE_I, 0_uA, 500_uA, vRange, vPos, vNeg, UTL_VOID));
        VERBOSE(VI.Connect    (aggressorPins, VI_TO_DUT, VI_MODE_LOCAL));  // FW switches to Gate OFF HIZ before the connect
        VERBOSE(VI.Gate       (aggressorPins, VI_GATE_ON));
        // safely drive small amount of current into testPins; this will cause a clamp at 1V which will cause an active settling timeout
        VERBOSE(VI.Force      (aggressorPins, VI_FORCE_I, 500_uA, 500_uA, vRange, 1_V, vNeg, UTL_VOID));

        // SPR194544 : Confirm wait reporting of active settle timeout (wait return status and what gets reported in the dataviewer)
        std::cout << "=> SPR194544 : expect Timeout due to Active Settle Failure (ASF) to be seen" << std::endl;
#if defined(VI100_DEBUG_ACTIVE_SETTLE) || defined(VI100_DEBUG_HOT_SWITCH)
        // This has a dependency on extended validation state and sites enabled/disabled state.
        // TODO FIXME - For a given set of these states, inconsistent results have been observed.
        // For example - With all sites enabled, clamp and thus active settle and wait timeout status is not consistent between happening on all pins all sites, only SITE_1 or only SITE_2.
        const int numAggressorPins(aggressorPins.GetNumPins());
        BoolM1D expResultM1D(numAggressorPins, (isSimMode ? false : true));
#if 0
        if ( extendedValidation && (0 == strcmp(aggressorPinName[i], "pinsB_aggressor")) ) {
            // e.g. SITE_1 of the pins should expect false
            for ( int pinIndex(0); pinIndex < numAggressorPins; ++pinIndex )
                expResultM1D[SITE_1][pinIndex ] = false;
        }
#endif
        VERBOSE_CHECK(checkEqual(aggressorPins, expResultM1D, VI.Wait(aggressorPins)));
#else
        VERBOSE(VI.Wait(aggressorPins));
#endif

        VERBOSE(VI.ReadAlarms(aggressorPins));  // clear any transient alarms that occurred
        if (!isSimMode && showAlarms)
            VERBOSE(VI.ManageAlarms(aggressorPins, VI_ALARM_ACTION_DISPLAY_REPORT));

        VERBOSE(VI.Gate       (testPins, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Force      (testPins, VI_FORCE_V, 0_V, vRange, iRange, iPos, iNeg, UTL_VOID));
        VERBOSE(VI.Connect    (testPins, VI_TO_DUT, VI_MODE_LOCAL));  // Hot switch (HOTSWITCH_CHK.CLOSE_ERR) should happen upon execution of this line
        if ( !isSimMode ) {
#ifdef VI100_DEBUG_HOT_SWITCH
            std::cout << "=> After Connect Hot Switch" << std::endl;
            // Read VIC_STAT, DBG_CON, HOTSWITCH_CHK and VIC_SETTLE register for each needed segment and display its value (check it has the correct setting).
            // If extended validation is enabled, the HOTSWITCH_CHK register should indicate no HS on testPins as VI.Connect() would have reported the HS and cleared it.
            // If extended validation is disabled, the HOTSWITCH_CHK register should indicate HS on testPins.
            readSegmentRegister(testPins, VIC_STAT,      VIC_STAT_REG_NAME);
            readSegmentRegister(testPins, DBG_CON,       DBG_CON_REG_NAME);
            readSegmentRegister(testPins, HOTSWITCH_CHK, HOTSWITCH_CHK_REG_NAME);
            readSegmentRegister(testPins, VIC_SETTLE,    VIC_SETTLE_REG_NAME);
            BREAKPOINT("SPR194457", "After Connect Hot Switch", 1);
#endif

            // The expected alarms will depend on the status of extended validation
            // When extended validation is disabled, the VI.Connect above will not clear the Hot Switch that gets reported via VI_ALARM_GATE; It will clear it when extended validation is enabled.
            IntM1D expAlarmsM1D(numTestPins, (VI_ALARM_GATE | VI_ALARM_CLAMP | VI_ALARM_CLAMP_MIN));
            if ( extendedValidation )
                expAlarmsM1D -= VI_ALARM_GATE;
            VERBOSE_CHECK(checkEqual(testPins, expAlarmsM1D, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // don't clear alarms yet as will next check for correct hot switch detected

            //TODO: Fix next part to call using PinM not PinML
            //UnsignedM1D alarmConditions;
            //VERBOSE(VI.ManageAlarms(testPins, VI_ALARM_ACTION_GET_CONDITION, VI_ALARM_GATE, alarmConditions));
            //VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_CONDITION_GATE_HOT_SWITCH_EVENT, alarmConditions));
            if (showAlarms)
                VERBOSE(VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT));
            VERBOSE(VI.ReadAlarms(testPins));  // clear any alarms that occurred
        }

        VERBOSE(VI.Gate            (testPins, VI_GATE_ON));
        if ( 0 < delayBetween_Gate_On_OffLoZ ) {
            // A value greater than the (500mS) active settle timeout limit should result in VI.Disconnect() reporting a Stale active settle timeout
            VERBOSE(TIME.Wait          (delayBetween_Gate_On_OffLoZ));
        }
        VERBOSE(VI.SetMeasureVRange(testPins, 10_V));
        VERBOSE(VI.Gate            (testPins, VI_GATE_OFF_LOZ));
        VERBOSE(TIME.Wait          (delayBetween_Gate_Disconnect));
        VERBOSE(VI.Disconnect      (testPins)); // Hot switch (HOTSWITCH_CHK.OPEN_ERR) should happen upon execution of this line
        if ( !isSimMode ) {
#ifdef VI100_DEBUG_HOT_SWITCH
            std::cout << "=> After Disconnect Hot Switch" << std::endl;
            // Read VIC_STAT, DBG_CON, HOTSWITCH_CHK and VIC_SETTLE register for each needed segment and display its value (check it has the correct setting).
            // If extended validation is enabled, the register should indicate no HS on testPins as VI.Disconnect() would have reported the HS and cleared it.
            // If extended validation is disabled, the register should indicate HS on testPins.
            readSegmentRegister(testPins, VIC_STAT,      VIC_STAT_REG_NAME);
            readSegmentRegister(testPins, DBG_CON,       DBG_CON_REG_NAME);
            readSegmentRegister(testPins, HOTSWITCH_CHK, HOTSWITCH_CHK_REG_NAME);
            readSegmentRegister(testPins, VIC_SETTLE,    VIC_SETTLE_REG_NAME);
            BREAKPOINT("SPR194457", "After Disconnect Hot Switch", 1);
#endif

            // The expected alarms will depend on the status of extended validation
            // When extended validation is disabled, the VI.Disconnect above will not clear the Hot Switch that gets reported via VI_ALARM_GATE; It will clear it when extended validation is enabled.
            IntM1D expAlarmsM1D(numTestPins, (VI_ALARM_GATE | VI_ALARM_CLAMP | VI_ALARM_CLAMP_MIN));
            if ( extendedValidation )
                expAlarmsM1D -= VI_ALARM_GATE;
            VERBOSE_CHECK(checkEqual(testPins, expAlarmsM1D, VI.ReadAlarms(testPins, VI_ALARM_NONE)));  // don't clear alarms yet as will next check for correct hot switch detected

            //TODO: Fix next part to call using PinM not PinML
            //UnsignedM1D alarmConditions;
            //VERBOSE(VI.ManageAlarms(testPins, VI_ALARM_ACTION_GET_CONDITION, VI_ALARM_GATE, alarmConditions));
            //VERBOSE_CHECK(checkEqual(testPins, VI_ALARM_CONDITION_GATE_HOT_SWITCH_EVENT, alarmConditions));
            if (showAlarms)
                VERBOSE(VI.ManageAlarms(testPins, VI_ALARM_ACTION_DISPLAY_REPORT));
            VERBOSE(VI.ReadAlarms(testPins));  // clear any alarms that occurred
        }

        VERBOSE(VI.Gate       (aggressorPins, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Disconnect (aggressorPins));

        // reset to default
        VERBOSE(VI.Initialize(usedPins));

        if ( extendedValidation )
            setExtendedValidation(false);
    }
}

//------------------------------------------------------------------------------
// Note: This must be the last test executed and must not be bypassed.
//------------------------------------------------------------------------------
TEST(LastTest)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
#ifdef ENABLE_HOT_SWITCH_CHK
    ChkHotSwitch chkHotSwitch(__CLASS_NAME__, __FILE__, __LINE__);
#endif

    subTestHeader("Call VI.Initialize to restore all the values and registers and check no alarm persists");
    {
        const PinML& pins(allPinsGroup);
        VI.Initialize(pins); // NOTE: VIC_STAT_RAIL_OVF_UNF can only be cleared through VI.Initialize

        // no alarm persists
        if (!isSimMode) VERBOSE_CHECK(checkEqual(pins, VI_ALARM_NONE, VI.ReadAlarms(pins, VI_ALARM_NONE)));
    }

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    // Reset Act_Settle
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    unsigned ActSettleReset_us(40);
    ActiveSettleControl::GetInstance().SetActiveSettle(ActSettleReset_us);
    VERBOSE_CHECK(checkRegister(allPinsGroup, ACT_SETTLE_REG_NAME, ACT_SETTLE, ACT_SETTLE_VAL, ACT_SETTLE_VAL_OFFSET, ACT_SETTLE_VAL_RESET));
#endif

    // set FCM_CSR.CAL_BYPASS back to 0(default value).
    LTXC::VI100_SUP_LIB::disableCalBypass();

#ifdef XADC_AMUX_GND
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());
    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());

    using namespace LTXC::PHX_VI100::SEG1::VIC;
    for (Core::SegmentRsrcIter segItr(vi100Rsrcs); !segItr.atEnd(); ++segItr) {
        const Core::ResourceItem& rsrcItem = segItr->getFirstResourceItem();
        if (IsO2Variant(rsrcItem)) {
            reg.setResource(rsrcItem);
            reg.write(XADC_CSR, XADC_CSR_DBG_AMUX_WE);
        }
    }
#endif

    //Power off sharkfin at the end of the whole tests
    int sharkfinDutPwrDly = (isSimMode) ? 1 : 1e+6;
    const PinML& i2cPwrPins("powerPins");
    sharkfinObj.SharkfinDutPowerDisable(i2cPwrPins);
    Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);

    if (isSimMode) {
        std::cout << std::endl
                  << "Warning: In simulation, the output will report a mismatch error at the end because there are two negative test cases in TEST(TestKelvin) that can only be executed on hardware and are skipped in simulation."
                  << std::endl;
    }
}
