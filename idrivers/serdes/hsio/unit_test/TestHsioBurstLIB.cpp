//-----------------------------------------------------------------------------
// TestHsioBurstLIB.cpp
//-----------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <unit_test/LtxUtso.h>
#include <HsioCtrl.h>
#include <hsio_timing.h>
#include "testerbus/manager/TesterBusIf.h"

#define NEEDS_HELP                      0
#define EXCEPTION_TESTS_ENABLED         0
#define ENABLE_MULTIPIN_BURST           1
#define ENABLE_SYNC_REF_TEST            1
#define ENABLE_TEST_SPR139971           1
#define TEST_DATASET_BURST              1
#define TEST_DATASET_BURST_MIX          1
#define TEST_DATASET_SYMBOL_INSTR       1
#define TEST_SETCOMPAREMODE             1
#define TEST_BUILTINS_BURST             1
#define ENABLE_TEST_SPR142394           1
#define TEST_SUBRATE_BURST              1
#define TEST_8_LANE_BURST               1
#define TEST_OUTOFBAND_BURST            1
#define ENABLE_TEST_SPR143864           1
#define ENABLE_TEST_SPR144257           1
#define ENABLE_TEST_SPR144056           1
#define ENABLE_TEST_DISPARITY           1
#define ENABLE_TEST_USER_DEFINE_SYNC    1
#define ENABLE_TEST_ADD_SYNC_WORD_API   1

using namespace std;
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

#define RX_KIND 0
#define TX_KIND 1
#define CPU_TRIGGERED 0
#define SYS_TRIGGERED 1

    bool isVerbose = false; // for debug verbose mode
    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager ();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager ("serdes");

    // return true is on simulator
    bool isSim ()
    {
        static bool isSim = driverMgr->isSimulator ();
        return isSim;
    } // isSim()

    void CreateSendWaveforms (PinML pins)
    {
        UnsignedM1D Toggle_10_1k ((1024 * 1) / 2, 0x02AA02AA);
        UnsignedM1D Toggle_10_1k_B ( (1024 * 1) / 2, 0x01550155);
        UnsignedM1D Toggle_01_2k ((1024 * 2) / 2, 0x01550155);
        UnsignedM1D K28_5_4k ((1024 * 4) / 2, 0x0283017C);
        UnsignedM1D PerSiteData_256 ((256) / 2, 0x01550155);
        for (SiteIter si = ActiveSites.Begin (); !si.End (); ++si) {
            UnsignedS1DRef SiteDataArray = PerSiteData_256[*si];
            for (int ii = 0; ii < PerSiteData_256.GetSize (); ii++) {
                SiteDataArray[ii] = ((*si) * 100) + ii;
            } // for (int ii = 0; ii < PerSiteData_256.GetSize (); ii++)
        } // for (SiteIter si = ActiveSites.Begin (); !si.End (); ++si)

        // Define send waveforms
        SERDES.DefineSendWaveform ("Toggle_10_1k", pins, Toggle_10_1k);
        SERDES.DefineSendWaveform ("Toggle_01_2k", pins, Toggle_01_2k);
        SERDES.DefineSendWaveform ("K28_5_4k", pins, K28_5_4k);
        SERDES.DefineSendWaveform ("PerSiteData_256", pins, PerSiteData_256);

        // Define send waveforms
        UnsignedM2D ToggleDataM2D( pins.GetNumPins(), Toggle_10_1k_B.GetSize());
        int tChan = NO_MORE_RESOURCES;
        const utl_IPinML iPins = UTL_GetInternalPinML(pins);
        HsioIterator HsioChanIter(iPins, HsioIterator::hsio_resource_grp_1);
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
            UTL::SITE siteIndex = HsioChanIter.GetSite();
            int pinIndex = HsioChanIter.GetPinSRec()->GetPinIndex();
            if (pinIndex % 2)
                ToggleDataM2D[siteIndex][pinIndex] = Toggle_10_1k[siteIndex];
            else
                ToggleDataM2D[siteIndex][pinIndex] = Toggle_10_1k_B[siteIndex];
        }
        SERDES.DefineSendWaveform ("Toggle_10_1k_M2D", pins, ToggleDataM2D);

    }

    void CreateCaptureWaveforms (PinML pins)
    {
        // Define capture waveforms
        SERDES.DefineCaptureWaveform ("RxTrack_8k", pins, 1024 * 8);
        SERDES.DefineCaptureWaveform ("RxSync_1k", pins, 1024);
        SERDES.DefineCaptureWaveform ("RxMatch_256", pins, 256);
        SERDES.DefineCaptureWaveform ("RxMatchAcq_512", pins, 512);
        SERDES.DefineCaptureWaveform ("Rx1MatchAcq_512", "SerdesRxLane1P", 512);
        SERDES.DefineCaptureWaveform ("Rx2MatchAcq_512", "SerdesRxLane2P", 512);
        SERDES.DefineCaptureWaveform ("RxAcq_1024", pins, 1024);
    }

    void CreateSequence (int whichKind,
                         const StringS& seqName,
                         const PinML& pins,
                         int whichSequence)
    {

        //    std::cout << "DefineSequence " << seqName << std::endl;
        SERDES.DefineSequence (seqName, pins, SERDES_DISPARITY_NONE, 10);
        if (whichKind == RX_KIND) { // Rx pins
            SERDES.AddWavelet (seqName, "RxTrack_8k", "TRACK ON, CMODE MASK");
            SERDES.AddWavelet (seqName, "RxSync_1k", "TRACK ON, SYNC ON, CMODE MASK");

            if (whichSequence == CPU_TRIGGERED) {  // 3
                SERDES.AddMatchWord (seqName, pins, "0101111100 1010000011 0101111100 1010000011", 1);
                SERDES.AddWavelet (seqName, "RxMatch_256", "TRACK ON, MATCH1 ON, CMODE MASK");
                SERDES.AddWavelet (seqName, "Rx1MatchAcq_512", "TRACK ON, CMODE ACQ, MATCH1 ON");
                SERDES.AddWavelet (seqName, "Rx2MatchAcq_512", "TRACK ON, CMODE ACQ, MATCH1 ON");
            }
            else if (whichSequence == SYS_TRIGGERED) {    // Use for Sys Trigger
                SERDES.AddMatchWord (seqName, pins, "0101111100 1010000011 0101111100 1010000011", 1);
                SERDES.AddWavelet (seqName, "RxMatch_256", "TRACK ON, MATCH1 ON, CMODE MASK");
                SERDES.AddMatchWord (seqName, pins, "0101010101 0101010101 0101010101 0101010101", 2);
                SERDES.AddWavelet (seqName, "Rx1MatchAcq_512", "TRACK ON, CMODE ACQ, MATCH2 ON");
                SERDES.AddWavelet (seqName, "Rx2MatchAcq_512", "TRACK ON, CMODE ACQ, MATCH2 ON");
            } else if (whichSequence == 15) { // Use for debug
                SERDES.AddMatchWord (seqName, pins, "0101111100 1010000011 0101111100 1010000011", 1);
                SERDES.AddMatchWord (seqName, pins, "0101010101 0101010101 0101010101 0101010101", 2);
                SERDES.AddMatchWord (seqName, pins, "1010101010 1010101010 1010101010 1010101010", 3);
                SERDES.AddWavelet (seqName, "RxMatch_256", "TRACK ON, MATCH3 ON, CMODE MASK");
//                SERDES.AddWavelet (seqName, "RxMatch_256", "TRACK ON, CMODE MASK");
                SERDES.AddWavelet (seqName, "Rx1MatchAcq_512", "TRACK ON, CMODE ACQ");
                SERDES.AddWavelet (seqName, "Rx2MatchAcq_512", "TRACK ON, CMODE ACQ");
            }
        }
        else { // Tx pins
            SERDES.AddWavelet (seqName, "Toggle_10_1k", "RPT 8");
            if (whichSequence == CPU_TRIGGERED) {  // 2  Use for CPU Triggered
                SERDES.AddWavelet (seqName, "K28_5_4k", "RPT INF");
                SERDES.AddWavelet (seqName, "Toggle_01_2k", "RPT 1");
        }
            else if (whichSequence == SYS_TRIGGERED) {    // Use for trigger
                SERDES.AddWavelet (seqName, "K28_5_4k", "RPT 8");
                SERDES.AddWavelet (seqName, "Toggle_01_2k", "RPT 1");
                SERDES.AddWavelet (seqName, "Toggle_01_2k", "RPT 1");
            }
        }
        //    std::cout << "EndSequence " << seqName << std::endl;
        SERDES.EndSequence (seqName);
    }

    void checkPinStatusSequenceExecuted (UnitTest::TestResults& testResults_,
                                         const UnitTest::TestDetails& m_details,
                                         PinML Pins,
                                         StringS executedSequenceName)
    {

        if (serdesPM == NULL) {
            std::cout << "Error in checkPinStatusSequenceExecuted () - serdesPM == NULL" << std::endl;
            return;
        }

        BoolM1D coupling;
        BoolM1D vcom;
        BoolM1D ppmu;
        StringM1D sequence;
        UTL_SERDES_PIN_STATUS_STRUCT PinStatus (Pins, coupling, vcom, ppmu, sequence);
        // std::cout << "  Get the Pin Status" << std::endl;
        serdesPM -> ReadProperty (UTL_SERDES_PR_RD_PIN_STATUS, Pins, PinStatus);

//        PrintPinStatusValues (Pins, PinStatus);

        // CHECK the Sequence Executed
        for (int ii = 0; ii < Pins.GetNumPins (); ii++) {
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                CHECK (sequence[ii][site_iter.GetValue()] == executedSequenceName);
                if (sequence[ii][site_iter.GetValue ()] != executedSequenceName) {
                    std::cout << "  Error Checking Sequence Executed on All Serdes Pins..." << std::endl;
                    std::cout << "    Pin: " << Pins[ii].GetName () << " site: " << site_iter.GetValue () << " = " << sequence[ii][site_iter.GetValue ()] << ", expected " << executedSequenceName << std::endl;
                } //
            } // for (site_iter.Begin(); !site_iter.End(); site_iter++)
        } // for (int ii=0; ii<pins.GetNumPins(); ii++)
    }

    void checkAlarms (UnitTest::TestResults& testResults_,
                      const UnitTest::TestDetails& m_details,
                      PinML Pins,
                      SERDES_ALARMS expectedAlarm)
    {

        //std::cout << "Get the Alarm Code Wait." << std::endl;
        if (isSim() == true) {
            return;
        }

        SerdesAlarmsM1D alarmCode = SERDES.ReadAlarms (Pins);
        //PrintAlarmCodeValues (serdesAllPins, alarmCode);

        // CHECK the Alarm code
        for (int ii = 0; ii < Pins.GetNumPins (); ii++) {
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                CHECK (alarmCode[ii][site_iter.GetValue()] == expectedAlarm);
                if (alarmCode[ii][site_iter.GetValue ()] != expectedAlarm) {
                    std::cout << "  Error Check Alarm Code for pin: " << Pins[ii].GetName () << " site: " << site_iter.GetValue () << " = " << alarmCode[ii][site_iter.GetValue ()] << ", expected " << expectedAlarm << std::endl;
                } //
            } // for (site_iter.Begin(); !site_iter.End(); site_iter++)
        } // for (int ii=0; ii<pins.GetNumPins(); ii++)
    }

    bool checkWaitStatus (UnitTest::TestResults& testResults_,
                          const UnitTest::TestDetails& m_details,
                          StringS sequenceName,
                          StringS waveformName,
                          TMResultS expectedStatus)
    {
        bool status = false;  // No errors
        if (waveformName == "") {
            TMResultM sendWaitStatus = SERDES.WaitForSequenceResult (sequenceName, expectedStatus);
//            PrintWaitStatus (sendWaitStatus);
            //std::cout << "  Checking wait status ..." << std::endl;
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                SITE _site = site_iter.GetValue ();
                if (sendWaitStatus[_site] != TM_PASS) {
                    status = true;
                }
                CHECK ( sendWaitStatus[_site] == expectedStatus );
                if (sendWaitStatus[_site] != expectedStatus) {
                    std::cout << "  Error Checking Wait status on Sequence " << sequenceName << " for site: " << _site << " = " << sendWaitStatus[_site] << ", expected " << expectedStatus << std::endl;
                }
            }
        }
        else {
            TMResultM sendWaitStatus = SERDES.WaitForSequenceResult (sequenceName, waveformName, expectedStatus);
//            PrintWaitStatus (sendWaitStatus);
            //std::cout << "  Checking wait status ..." << std::endl;
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                SITE _site = site_iter.GetValue ();
                if (sendWaitStatus[_site] != TM_PASS) {
                    status = true;
                }
                CHECK (sendWaitStatus[_site] == expectedStatus);
                if (sendWaitStatus[_site] != expectedStatus) {
                    std::cout << "  Error Checking Wait status on Sequence " << sequenceName << ", Waveform " << waveformName << " for site: " << _site << " = " << sendWaitStatus[_site] << ", expected " << expectedStatus << std::endl;
                }
            }
        }
        return (status);
    }

    void checkErrorCodeFromWait (UnitTest::TestResults& testResults_,
                                 const UnitTest::TestDetails& m_details,
                                 PinML Pins,
                                 SERDES_STATUS_CODE expectedCode)
    {

        //std::cout << "Get the Error Code from Wait." << std::endl;
        SerdesStatusM1D sendErrorCode;
        SerdesStatusM1D simErrorCode (Pins.GetNumPins(), expectedCode);
        sendErrorCode = SERDES.ReadStatus (Pins, simErrorCode);
        //PrintErrorCodeValues (serdesAllPins, sendErrorCode);

        // CHECK the Capture error code
        for (int ii = 0; ii < Pins.GetNumPins (); ii++) {
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                CHECK (sendErrorCode[ii][site_iter.GetValue()] == expectedCode);
                if (sendErrorCode[ii][site_iter.GetValue ()] != expectedCode) {
                    std::cout << "  Error Check Error Code from Wait for pin: " << Pins[ii].GetName () << " site: " << site_iter.GetValue () << " = " << sendErrorCode[ii][site_iter.GetValue ()] << ", expected " << expectedCode << std::endl;
                } //
            } // for (site_iter.Begin(); !site_iter.End(); site_iter++)
        } // for (int ii=0; ii<pins.GetNumPins(); ii++)
    }

    void checkWaveformData (UnitTest::TestResults& testResults_,
                            const UnitTest::TestDetails& m_details,
                            StringS sequenceName,
                            StringS waveformName,
                            UnsignedM1D expData)
    {
        //std::cout << "ReadWaveform from Sequence '" << sequenceName << "', Waveform '" << waveformName << "' ... " << std::endl;
        // We are going to only check to the size of the expect data buffer
        int length = expData.GetSize();
        UnsignedM1D acqData (length, 0xF0F0F0F0); // Presize and initialize to expect size and a known value.
        SERDES.ReadWaveform (sequenceName, waveformName, acqData, expData);
#if 0
        DumpWaveformDataBuffer (acqData);
#endif
        CHECK (acqData == expData);
        if (acqData != expData) {
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                for (int ii = 0; ii < length; ii++) {
                    if ((acqData[ii][site_iter.GetValue ()]) != (expData[ii][site_iter.GetValue ()])) {
                        std::cout << "  Error: Check Waveform data for Sequence: " << sequenceName
                                  << ", Waveform: " << waveformName
                                  << ", site: " << site_iter.GetValue ()
                                  << ", offset: " << ii << " = 0x"
                                  << std::hex << acqData[ii][site_iter.GetValue ()]
                                  << ", expected: 0x" << expData[ii][site_iter.GetValue ()]
                                  << std::dec << std::endl;
                    }
                }
            }
        }
    }

    void checkTriggerConnectState (UnitTest::TestResults& testResults_,
                                   const UnitTest::TestDetails& m_details,
                                   PinM pin, ConnectStateM value, ConnectStateM expectValue)
    {
        CHECK (value == expectValue);
        if (value != expectValue) {
            std::cout << "  Error Check Trigger Connect State for pin: " << pin.GetName () << " = " << value << ", expected " << expectValue << std::endl;
        }
//        PrintConnectValue (pin, value);
    }

    void checkTriggerConnectStates (UnitTest::TestResults& testResults_,
                                   const UnitTest::TestDetails& m_details,
                                   PinML pins, ConnectStateM1D values, ConnectStateM1D expectValues)
    {
        for (int ii = 0; ii < pins.GetNumPins (); ii++) {
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                CHECK (values[ii][site_iter.GetValue ()] == expectValues[ii][site_iter.GetValue ()]);
                if (values[ii][site_iter.GetValue ()] != expectValues[ii][site_iter.GetValue ()]) {
                    std::cout << "  Error Check Trigger Connect State for pin: " << pins[ii].GetName () << " = " << values[ii][site_iter.GetValue ()] << ", expected " << expectValues[ii][site_iter.GetValue ()] << std::endl;
                }
            } // for (site_iter.Begin(); !site_iter.End(); site_iter++)
        } // for (int ii=0; ii<pins.GetNumPins(); ii++)
//        PrintConnectValues (pins, values);
    }

    void checkSyncRefValue (UnitTest::TestResults& testResults_,
                            const UnitTest::TestDetails& m_details,
                            PinM pin, StringS value, StringS expectValue)
    {
        CHECK (value == expectValue);
        if (value != expectValue) {
            std::cout << "  Error Check Trigger Sync Ref for pin: " << pin.GetName () << " = " << value << ", expected " << expectValue << std::endl;
        }
//        PrintSyncRefValue (pin, value);
    }

    void checkSyncRefValues (UnitTest::TestResults& testResults_,
                            const UnitTest::TestDetails& m_details,
                            PinML pins, StringS1D syncRefs, StringS1D expectSyncRefs)
    {
        // CHECK the Trigger Sync Ref
        for (int ii = 0; ii < pins.GetNumPins (); ii++) {
            CHECK (syncRefs[ii] == expectSyncRefs[ii]);
            if (syncRefs[ii] != expectSyncRefs[ii]) {
                std::cout << "  Error Check Trigger Sync Ref for pin: " << pins[ii].GetName () << " = " << syncRefs[ii] << ", expected " << expectSyncRefs[ii] << std::endl;
            } //
        } // for (int ii=0; ii<pins.GetNumPins(); ii++)
//        PrintSyncRefValues (pins, syncRefs);
    }

    void startSequenceFail (UnitTest::TestResults& testResults_,
                            const UnitTest::TestDetails& m_details,
                            StringS sendSequenceName,
                            StringS captureSequenceName,
                            PinML sendPins,
                            PinML passPins,
                            PinML failPins)
    {
        SERDES.Start (sendSequenceName, FALSE);
        checkWaitStatus (testResults_, m_details, sendSequenceName, "", TM_TIMEOUT);  // True because we are in infinite repeat
        checkErrorCodeFromWait (testResults_, m_details, sendPins, SERDES_STATUS_INFINITE_REPEAT);
        SERDES.Start (captureSequenceName, FALSE);
        checkWaitStatus (testResults_, m_details, captureSequenceName, "", TM_FAIL);
        checkErrorCodeFromWait (testResults_, m_details, passPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkErrorCodeFromWait (testResults_, m_details, failPins, SERDES_STATUS_SYNC_KEY_TIMEOUT);
        checkAlarms (testResults_, m_details, (sendPins+passPins+failPins), SERDES_ALARM_NONE);
    }

    void startSequencePass (UnitTest::TestResults& testResults_,
                            const UnitTest::TestDetails& m_details,
                            StringS sendSequenceName,
                            StringS captureSequenceName,
                            PinML sendPins,
                            PinML capturePins)
    {
        SERDES.Start (sendSequenceName, FALSE);
        checkWaitStatus (testResults_, m_details, sendSequenceName, "", TM_TIMEOUT);  // True because we are in infinite repeat
        checkErrorCodeFromWait (testResults_, m_details, sendPins, SERDES_STATUS_INFINITE_REPEAT);
        SERDES.Start (captureSequenceName, FALSE);
        checkWaitStatus (testResults_, m_details, captureSequenceName, "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, capturePins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkAlarms (testResults_, m_details, (sendPins+capturePins), SERDES_ALARM_NONE);
    }

    void startSequenceAndWait (UnitTest::TestResults& testResults_,
                               const UnitTest::TestDetails& m_details,
                               StringS startMsg,
                               StringS sequenceName,
                               BoolS trigger,
                               TMResultS expectStatus,
                               PinML pins,
                               SERDES_STATUS_CODE expectErrorCode)
    {
        if (startMsg != "") {
            std::cout << startMsg << std::endl;
        }
        SERDES.Start (sequenceName, trigger);
        checkWaitStatus (testResults_, m_details, sequenceName, "", expectStatus);
        checkErrorCodeFromWait (testResults_, m_details, pins, expectErrorCode);
    }

    void startSequence (UnitTest::TestResults& testResults_,
                        const UnitTest::TestDetails& m_details,
                        StringS startMsg,
                        PinML txPins,
                        StringS txSequenceName,
                        BoolS txTrigger,
                        PinML rxPins,
                        StringS rxSequenceName,
                        BoolS rxTrigger)
    {
        if (startMsg != "") {
            std::cout << startMsg << std::endl;
        }
        if (txSequenceName != "") {
            SERDES.Start (txSequenceName, txTrigger);
        }
        if (rxSequenceName != "") {
            SERDES.Start (rxSequenceName, rxTrigger);
        }
        checkAlarms (testResults_, m_details, (txPins+rxPins), SERDES_ALARM_NONE);
    }

    bool waitForSequenceAndCheckStatus (UnitTest::TestResults& testResults_,
                                        const UnitTest::TestDetails& m_details,
                                        StringS msg,
                                        PinML Pins,
                                        StringS SequenceName,
                                        TMResultS ExpectWaitStatus,
                                        SERDES_STATUS_CODE ExpectErrorCode)
    {
        if (msg != "") {
            std::cout << msg << std::endl;
        }
        bool status;
        if ( checkWaitStatus (testResults_, m_details, SequenceName, "", ExpectWaitStatus) == TM_PASS ) {
            status = false;  // No Errors
        }
        checkErrorCodeFromWait (testResults_, m_details, Pins, ExpectErrorCode);
        return (status);
    }

//    void checkSequence (UnitTest::TestResults& testResults_,
//                        const UnitTest::TestDetails& m_details,
//                        StringS startMsg,
//                        PinML txPins,
//                        StringS txSequenceName,
//                        bool txExpectWaitStatus,
//                        SERDES_STATUS_CODE txExpectErrorCode,
//                        BoolS txTrigger,
//                        PinML rxPins,
//                        StringS rxSequenceName,
//                        BoolS rxTrigger
//
//            )
//    {
//
//        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeq1", "", true);
//        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
//
//    }


    void defineTxSymbolData (UnsignedS1D &symbolData1, UnsignedS1D &symbolData2, int whichOne)
    {

        if (whichOne == 1) {
            // -----------------------------------
            for (int i = 0; i < 32; i++) {
                symbolData1[i] = 0x02AA02AA; // Toggle 0 64 symbols;    0 ... 63
                symbolData2[i] = 0x01550155;
            }
            // -----------------------------------
            for (int i = 32; i < 48; i++) {
                symbolData1[i] = 0x0283017C; // Sync key - 32 symbols   64 ... 95
                symbolData2[i] = 0x0283017C;
            }

            // -----------------------------------
            for (int i = 48; i < 64; i++) {
                symbolData1[i] = 0x01330133; // 32 symbols              96 ... 127
                symbolData2[i] = 0x01330133;
            }

            // -----------------------------------
            for (int i = 64; i < 96; i++) {
                symbolData1[i] = 0x02350235; // 64 symbols              128 ... 191
                symbolData2[i] = 0x02CC02CC;
            }
            // -----------------------------------
            for (int i = 96; i < 128; i++) {
                symbolData1[i] = 0x01C101C1; // 64 symbols              192 ... 255
                symbolData2[i] = 0x01550155;
            }
            // -----------------------------------
            for (int i = 128; i < 160; i++) {
                symbolData1[i] = 0x02CC02CC; // 64 symbols              256 ... 319
                symbolData2[i] = 0x01C101C1;
            }
            // -----------------------------------
            for (int i = 160; i < 192; i++) {
                symbolData1[i] = 0x01550155; // Toggle 1 64 symbols     320 ... 383
                symbolData2[i] = 0x02350235;
            }
        }
    }

    void defineRxExpectData (UnsignedS1D &expectedData1, UnsignedS1D &expectedData2, int whichOne)
    {
        if (whichOne == 1) {
            for (int i = 0; i < 88; i++) {
                expectedData1[i] = 0x02350235; // 176 symbols              0 ... 175
                expectedData2[i] = 0x02CC02CC;
            }

            for (int i = 88; i < 144; i++) {
                expectedData1[i] = 0x01C101C1; // 112 symbols              112 ... 287
                expectedData2[i] = 0x01550155;
            }

            for (int i = 144; i < 200; i++) {
                expectedData1[i] = 0x02CC02CC; // 112 symbols              288 ... 399
                expectedData2[i] = 0x01C101C1;
            }

            for (int i = 200; i < 512; i++) {
                expectedData1[i] = 0x01550155; // 624 symbols              400 ... 1023
                expectedData2[i] = 0x02350235;
            }
        }
    }

    bool checkForSeedSymbol (UnitTest::TestResults& testResults_,
                             const UnitTest::TestDetails& m_details,
                             UnsignedM1D dataBuffer,
                             int syncSymbol,
                             int expectedSymbol,
                             bool firstSymbol)
    {
        bool status = false;  // No errors.
        int length = dataBuffer.GetSize();
#if 0
        DumpWaveformDataBuffer (dataBuffer);
#endif
        SiteIter site_iter = ActiveSites.Begin ();
        for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
            bool foundSymbol = false;
            int lastSyncSymbolLoc = -1;
            int symbolLoc = -1;
            for (int ii = 0; ii < length; ii++) {
                // Find the sync symbol
                if ((dataBuffer[ii][site_iter.GetValue ()]) == syncSymbol) {
                    lastSyncSymbolLoc++;
                }
                else if ((dataBuffer[ii][site_iter.GetValue ()]) == expectedSymbol) {
                    // This is the symbol we are looking for
                    if (firstSymbol == true) {
                        // We expect this to be the first symbol after the last sync symbol
                        CHECK (lastSyncSymbolLoc == (ii - 1));
                        if ( lastSyncSymbolLoc != (ii - 1) ) {
                            printf ("  Error: Check for symbol: Failed to find expected symbol '0x%08x' immediately after the sync symbol.\n", expectedSymbol);
                            status = true;
                        }
                    }
                    else {
                        // This symbol should not be the first symbol after the last sync symbol.
                        CHECK (lastSyncSymbolLoc != (ii - 1));
                        if ( lastSyncSymbolLoc == (ii - 1) ) {
                            printf ("  Error: Check for symbol: Did not expect to find symbol '0x%08x' immediately after the sync symbol.\n", expectedSymbol);
                            status = true;
                        }
                    }
                    break;
                }
            }
        }
        return (status);
    }

    void build143864ExpData (UnsignedM1D &expData)
    {
        // Build up a buffer for Prbs23 and a starting seed of 1.
        int lengthOfBuffer = expData.GetSize();
        UnsignedS1D dataBuf (lengthOfBuffer);
        dataBuf[0] = 0x00000001;
        dataBuf[1] = 0x00000008;
        dataBuf[2] = 0x02000042;
        dataBuf[3] = 0x00800200;
        dataBuf[4] = 0x00240084;
        dataBuf[5] = 0x01280000;
        dataBuf[6] = 0x010a0000;
        dataBuf[7] = 0x02120202;
        dataBuf[8] = 0x02100292;
        dataBuf[9] = 0x00010030;
        dataBuf[10] = 0x00080088;
        dataBuf[11] = 0x02430062;
        dataBuf[12] = 0x02880008;
        dataBuf[13] = 0x02e20046;
        dataBuf[14] = 0x03a80024;
        dataBuf[15] = 0x01aa012c;
        if (lengthOfBuffer > 16) {
            dataBuf[16] = 0x0138032c;
            dataBuf[17] = 0x018801a8;
        }
        if (lengthOfBuffer > 18) {
            dataBuf[18] = 0x00210128;
            dataBuf[19] = 0x00020009;
        }
        if (lengthOfBuffer > 20) {
            dataBuf[20] = 0x0210024a;
            dataBuf[21] = 0x020002c2;
        }
        if (lengthOfBuffer > 22) {
            dataBuf[22] = 0x008502a4;
            dataBuf[23] = 0x010c008d;
        }
        if (lengthOfBuffer > 24) {
            dataBuf[24] = 0x0222004a;
            dataBuf[25] = 0x01980040;
        }
        if (lengthOfBuffer > 26) {
            dataBuf[26] = 0x00a60214;
            dataBuf[27] = 0x031d0226;
        }
        if (lengthOfBuffer > 28) {
            dataBuf[28] = 0x002b00b8;
            dataBuf[29] = 0x015302e8;
        }
        if (lengthOfBuffer > 30) {
            dataBuf[30] = 0x00c900fa;
            dataBuf[31] = 0x027b02ec;
        }
        SiteIter site_iter = ActiveSites.Begin ();
        for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
            expData[site_iter.GetValue ()] = dataBuf;
        }

    }

    // Helper function to reset the HSIO timing object cache, to force it to reprogram next time PatSetup executes
    void resetHsioTimingSetup (bool endOfTestReset = false)
    {
        HsioTiming *hsioTimingPtr = HsioTiming::getInstance ();
        if (hsioTimingPtr != NULL) {
            hsioTimingPtr->ResetLapisUsageArray(endOfTestReset);
        }
    }
} // namespace


// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("Xseries"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1075, 0, 100))); // FVLB2
}

#if ENABLE_MULTIPIN_BURST
TEST(TestHsioMultiPinBurst)
{

    // API's Tested:
    //  *  DefineSequence
    //  *  EndSequence
    //   DeleteSequence
    //   GetSequenceNames
    //  *  AddWavelet
    //  *  DeleteAllSequences
    //  *  DefineCaptureWaveform
    //  *  DefineSendWaveform
    //  *  ReadWaveform
    //  *  DeleteAllWaveforms (Ensure GetSequenceNames () and GetWaveformNames () is empty)
    //   DeleteWaveform
    //   GetWaveformNames
    //  *  Connect
    //   Disconnect
    //   GetConnectState
    //  *  Start
    //  *  Stop
    //   StopAll
    //  *  Wait (sequence)
    //   Wait (sequence, waveform)
    //  *  SetTimeout
    //  *  GetTimeout
    //  *  ReadStatus - Single pin (TBI)
    //   ReadStatus - Multi pin
    //   ReadAlarms - Single pin (TBI)
    //   ReadAlarms - Multi pin (TBI)
    //  *  RD_PIN_STATUS (internal only)
    std::cout << std::endl << "=== Start of TestHsioMultiPinBurst test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML serdesAllPins = serdesRxPins + serdesTxPins;

        RunTime.Breakpoint ("HsioSetup", "TestHsioMultiPinBurst:  Before SafeLevels");

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (serdesAllPins, SERDES_DCL_TO_DUT);
        }
        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences ();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms ();

        // Define waveforms
        CreateCaptureWaveforms (serdesRxPins);
        CreateSendWaveforms (serdesTxPins);

        // Define Sequences
        CreateSequence (TX_KIND, "SerdesSendSeq2", serdesTxPins, CPU_TRIGGERED); //2
        CreateSequence (RX_KIND, "SerdesCaptureSeq1", serdesRxPins, CPU_TRIGGERED); // 3

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        FloatS tVal = 2.0e-3;
        SERDES.SetTimeout (tVal);

        FloatS _timeoutValue;
        _timeoutValue = SERDES.GetTimeout ();
        CHECK (_timeoutValue == tVal);
        if (_timeoutValue != tVal) {
            std::cout << "  Error reading Timeout value = " << _timeoutValue << ", expected " << tVal << std::endl;
        }
        //std::cout << "  Timeout is set to " << _timeoutValue << std::endl;

        std::cout << "  Send Starts and check results..." << std::endl;

        startSequencePass (testResults_, m_details, "SerdesSendSeq2", "SerdesCaptureSeq1", serdesTxPins, serdesRxPins);
        checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "SerdesCaptureSeq1");
        checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq2");

        SERDES.Stop ("SerdesCaptureSeq1");
        SERDES.Stop ("SerdesSendSeq2");

        checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "SerdesCaptureSeq1");
        checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq2");

#if 0   // There is one pin that seems to be a little slow acquiring in this way.  Defer Acquire check until the
        //   Sync Ref test.

        // Each 32bit word contains 2 symbols, so cut the buffer in half.
        UnsignedM1D expData (256, 0x017C0283);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeq1", "Rx1MatchAcq_512", expData);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeq1", "Rx2MatchAcq_512", expData);
#endif

#if 1
        // Add Levels stuff here
        PinML singleRxPin = "SerdesRxLane1";
        PinML singleTxPin = "SerdesTxLane1";
        PinML serdesRxPins3 = "SerdesRxLane2";

        std::cout << "  Set Vod to 1.5v." << std::endl;
        SERDES.SetVod (singleRxPin, 1.5);
        std::cout << "  Send Starts and check results..." << std::endl;
        startSequenceFail (testResults_, m_details, "SerdesSendSeq2", "SerdesCaptureSeq1", serdesTxPins, serdesRxPins3, singleRxPin);
        SERDES.StopAll ();

        std::cout << "  Set Vod to 0v." << std::endl;
        SERDES.SetVod (singleRxPin, 0);
        std::cout << "  Send Starts and check results..." << std::endl;
        startSequencePass (testResults_, m_details, "SerdesSendSeq2", "SerdesCaptureSeq1", serdesTxPins, serdesRxPins);
        SERDES.StopAll ();
#endif
        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();
        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
            SERDES.Initialize(serdesAllPins);
        }

        std::cout << "Cleaning up ...." << std::endl;
        std::cout << "=== End of TestHsioMultiPinBurst test ===" << std::endl;
        std::cout << std::endl;

} // TEST(TestHsioMultiPinBurst)
#endif

#if ENABLE_SYNC_REF_TEST
TEST(TestHsioSyncRefMultiPin)
{

    // API's Tested:
    //  *  DefineSequence
    //  *  EndSequence
    //  *  AddWavelet
    //  *  DeleteAllSequences
    //  *  DefineCaptureWaveform
    //  *  DefineSendWaveform
    //  *  ReadWaveform
    //  *  DeleteAllWaveforms (Ensure GetSequenceNames () and GetWaveformNames () is empty)
    //  *  Connect
    //  *  Start
    //  *  Stop
    //  *  Wait (sequence)
    //  *  SetTimeout
    //  *  GetTimeout
    //  *  ReadStatus - Multi pin
    //  *  ReadAlarms - Multi pin
    //  *  RD_PIN_STATUS (internal only)

    std::cout << std::endl << "=== Start of TestHsioSyncRefMultiPin test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML serdesAllPins = serdesRxPins + serdesTxPins;

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        FloatS _timeoutValue;
        _timeoutValue = SERDES.GetTimeout ();
        CHECK (_timeoutValue == tVal);
        if (_timeoutValue != tVal) {
            std::cout << "  Error reading Timeout value = " << _timeoutValue << ", expected " << tVal << std::endl;
        }
        //std::cout << "  Timeout is set to " << _timeoutValue << std::endl;

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        // Define waveforms
        CreateCaptureWaveforms (serdesRxPins);
        CreateSendWaveforms (serdesTxPins);

        // Define Sequences
        CreateSequence (TX_KIND, "SerdesSendSeq2", serdesTxPins, SYS_TRIGGERED);
        CreateSequence (RX_KIND, "SerdesCaptureSeq1", serdesRxPins, SYS_TRIGGERED);

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

        // Check the Trigger connect state
        PinM singlePin;
        ConnectStateM singleConnectState;
        ConnectStateM1D connectStates;

        singlePin = "SerdesRxLane1P";
        singleConnectState = SERDES.GetTriggerConnectState (singlePin);
        ConnectStateM expectConnectState (CONNECT_ON);
        checkTriggerConnectState (testResults_, m_details, singlePin, singleConnectState, expectConnectState);

        connectStates = SERDES.GetTriggerConnectState (serdesAllPins);
        ConnectStateM1D expectConnectStates (serdesAllPins.GetNumPins(), CONNECT_ON);
        checkTriggerConnectStates (testResults_, m_details, serdesAllPins, connectStates, expectConnectStates);

        // Check the Trigger sync ref's
        StringS singleTriggerSyncRef;
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (singlePin);
        checkSyncRefValue (testResults_, m_details, singlePin, singleTriggerSyncRef, "SysTrigBothRef");

        StringS1D triggerSyncRefs;
        triggerSyncRefs = SERDES.GetTriggerSyncRef (serdesAllPins);
        StringS1D expectTxTriggerSyncRefs (serdesAllPins.GetNumPins(), "SysTrigBothRef");
        checkSyncRefValues (testResults_, m_details, serdesAllPins, triggerSyncRefs, expectTxTriggerSyncRefs);

        startSequence (testResults_, m_details, "  Start Sequences to wait for trigger...", serdesTxPins, "SerdesSendSeq2", TRUE, serdesRxPins, "SerdesCaptureSeq1", TRUE);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeq2", TM_TIMEOUT, SERDES_STATUS_HOME_KEEP_ALIVE);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeq1", TM_TIMEOUT, SERDES_STATUS_HOME_KEEP_ALIVE);

        std::cout << "  Issue the Triggers to start the HSIO and wait for Sequences to finish..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeq2", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeq1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);

        SERDES.Stop ("SerdesCaptureSeq1");
        SERDES.Stop ("SerdesSendSeq2");

        checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "SerdesCaptureSeq1");
        checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq2");

        // Check to see that we acquired the correct data.  Each 32bit word contains 2 symbols, so cut the buffer in half.
        UnsignedM1D expData (256, 0x01550155);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeq1", "Rx1MatchAcq_512", expData);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeq1", "Rx2MatchAcq_512", expData);

        std::cout << "Cleaning up ...." << std::endl;
        SERDES.DisconnectTrigger (serdesAllPins);
        SYS.DisconnectSyncRef("SysTrigBoth");
        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();
        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);

        ConnectStateM1D connectStates = SERDES.GetTriggerConnectState (serdesAllPins);
        ConnectStateM1D expectConnectStates1 (serdesAllPins.GetNumPins(), CONNECT_OFF);
        checkTriggerConnectStates (testResults_, m_details, serdesAllPins, connectStates, expectConnectStates1);

        StringS1D triggerSyncRefs = SERDES.GetTriggerSyncRef (serdesAllPins);
        StringS1D expectTriggerSyncRefs (serdesAllPins.GetNumPins(), "");
        checkSyncRefValues (testResults_, m_details, serdesAllPins, triggerSyncRefs, expectTriggerSyncRefs);
        }

        std::cout << "=== End of TestHsioSyncRefMultiPin test ===" << std::endl;
        std::cout << std::endl;
} // TEST(TestHsioSyncRefMultiPin)
#endif

#if ENABLE_TEST_SPR139971
TEST(TestHsioSPR139971)
{

    std::cout << std::endl << "=== Start of TestHsioSPR139971 test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML serdesAllPins;

        UnsignedM1D Toggle_10_1k ((1024 * 1) / 2, 0x02AA02AA);
        UnsignedM1D Toggle_1100_1k ((1024 * 1) / 2, 0x02CC02CC);
        UnsignedM1D Toggle_01_1k_WS ((1024 * 1) / 2, 0x01550155);
        UnsignedM1D AllZero_1k ((1024 * 1) / 2, 0x00000000);

        // Add the sync words at the beginning of the array
        Toggle_01_1k_WS.SetValue (0, 0x0283017C);

        SERDES.Initialize("AllSerdesTxLanes+AllSerdesRxLanes");
        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        // Start with the error condition...Load up TxLane2 only
        std::cout << "  Load up TxLane2 ..." << std::endl;
        // Define send waveforms
        SERDES.DefineSendWaveform ("Toggle_10_1k_L2", "SerdesTxLane2", Toggle_10_1k);
        SERDES.DefineSendWaveform ("Toggle_01_1k_WS_L2", "SerdesTxLane2", Toggle_01_1k_WS);
        SERDES.DefineSendWaveform ("AllZero_1k_L2", "SerdesTxLane2", AllZero_1k);

        //    std::cout << "DefineSequence " << seqName << std::endl;
        SERDES.DefineSequence ("SerdesSendSeq2", "SerdesTxLane2", SERDES_DISPARITY_NONE, 10);
        SERDES.AddWavelet ("SerdesSendSeq2", "Toggle_10_1k_L2", "RPT 8");
        SERDES.AddWavelet ("SerdesSendSeq2", "Toggle_01_1k_WS_L2", "");
        SERDES.AddWavelet ("SerdesSendSeq2", "AllZero_1k_L2", "RPT 2");
        SERDES.AddWavelet ("SerdesSendSeq2", "AllZero_1k_L2", "RPT 2");
        SERDES.EndSequence ("SerdesSendSeq2");

        SERDES.Initialize("AllSerdesTxLanes+AllSerdesRxLanes");
        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        std::cout << "  Load up TxLane1 and TxLane2 ..." << std::endl;

        PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
        serdesAllPins = "SerdesTxLane1+SerdesTxLane2+SerdesRxLane1+SerdesRxLane2";

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (serdesAllPins, SERDES_DCL_TO_DUT);
        }


        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester ();

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        FloatS _timeoutValue;
        _timeoutValue = SERDES.GetTimeout ();
        CHECK (_timeoutValue == tVal);
        if (_timeoutValue != tVal) {
            std::cout << "  Error reading Timeout value = " << _timeoutValue << ", expected " << tVal << std::endl;
        }
        //std::cout << "  Timeout is set to " << _timeoutValue << std::endl;

        // Define send waveforms
        SERDES.DefineSendWaveform ("Toggle_10_1k_L1", "SerdesTxLane1", Toggle_10_1k);
        SERDES.DefineSendWaveform ("Toggle_01_1k_WS_L1", "SerdesTxLane1", Toggle_01_1k_WS);
        SERDES.DefineSendWaveform ("Toggle_1100_1k_L1", "SerdesTxLane1", Toggle_1100_1k);
        SERDES.DefineSendWaveform ("Toggle_10_1k_L2", "SerdesTxLane2", Toggle_10_1k);
        SERDES.DefineSendWaveform ("Toggle_01_1k_WS_L2", "SerdesTxLane2", Toggle_01_1k_WS);
        SERDES.DefineSendWaveform ("Toggle_1100_1k_L2", "SerdesTxLane2", Toggle_1100_1k);

        CreateCaptureWaveforms (serdesRxPins);

        SERDES.DefineSequence ("SerdesSendSeq2", "SerdesTxLane1+SerdesTxLane2", SERDES_DISPARITY_NONE, 10);
        SERDES.AddWavelet ("SerdesSendSeq2", "Toggle_10_1k_L1", "RPT 8");
        SERDES.AddWavelet ("SerdesSendSeq2", "Toggle_10_1k_L2", "RPT 8");
        SERDES.AddWavelet ("SerdesSendSeq2", "Toggle_01_1k_WS_L1","");
        SERDES.AddWavelet ("SerdesSendSeq2", "Toggle_01_1k_WS_L2","");
        SERDES.AddWavelet ("SerdesSendSeq2", "Toggle_1100_1k_L1", "RPT 2");
        SERDES.AddWavelet ("SerdesSendSeq2", "Toggle_1100_1k_L2", "RPT 2");
        SERDES.AddWavelet ("SerdesSendSeq2", "Toggle_1100_1k_L1", "RPT 2");
        SERDES.AddWavelet ("SerdesSendSeq2", "Toggle_1100_1k_L2", "RPT 2");
        SERDES.EndSequence ("SerdesSendSeq2");

        SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddMatchWord ("SerdesCaptureSeq1", serdesRxPins, "1011001100 1011001100 1011001100 1011001100", 1);
        SERDES.AddWavelet ("SerdesCaptureSeq1", "RxTrack_8k", "TRACK ON, CMODE MASK");
        SERDES.AddWavelet ("SerdesCaptureSeq1", "RxSync_1k", "TRACK ON, SYNC ON, CMODE MASK");
        SERDES.AddWavelet ("SerdesCaptureSeq1", "RxMatch_256", "TRACK ON, CMODE MASK, MATCH1 ON");
        SERDES.AddWavelet ("SerdesCaptureSeq1", "Rx1MatchAcq_512", "TRACK ON, CMODE ACQ, MATCH1 ON");
        SERDES.AddWavelet ("SerdesCaptureSeq1", "Rx2MatchAcq_512", "TRACK ON, CMODE ACQ, MATCH1 ON");
        SERDES.EndSequence ("SerdesCaptureSeq1");


        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML (serdesAllPins);
        HsioCtrl->HsioWrite (BPEST, iPins, -1, (unsigned int) 0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef ("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

        // Check the Trigger connect state
        ConnectStateM1D connectStates;

        connectStates = SERDES.GetTriggerConnectState (serdesAllPins);
        ConnectStateM1D expectConnectStates (serdesAllPins.GetNumPins (), CONNECT_ON);
        checkTriggerConnectStates (testResults_, m_details, serdesAllPins, connectStates, expectConnectStates);

        StringS1D triggerSyncRefs;
        triggerSyncRefs = SERDES.GetTriggerSyncRef (serdesAllPins);
        StringS1D expectTxTriggerSyncRefs (serdesAllPins.GetNumPins (), "SysTrigBothRef");
        checkSyncRefValues (testResults_, m_details, serdesAllPins, triggerSyncRefs, expectTxTriggerSyncRefs);

        std::cout << "  Start Sequences to wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeq2", TRUE);
        checkWaitStatus (testResults_, m_details, "SerdesSendSeq2", "", TM_TIMEOUT); // True because we are waiting for Trigger
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);

        SERDES.Start ("SerdesCaptureSeq1", TRUE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeq1", "", TM_TIMEOUT); // True because we are waiting for Trigger
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);

        std::cout << "  Issue the Triggers to start the HSIO..." << std::endl;
        SYS.GenerateTrigger ("SysTrigBoth");

        std::cout << "  Wait for Sequences to finish and check results ..." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeq2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeq1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);

        SERDES.Stop ("SerdesCaptureSeq1");
        SERDES.Stop ("SerdesSendSeq2");

        checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "SerdesCaptureSeq1");
        checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq2");

        // Check to see that we acquired the correct data.  Each 32bit word contains 2 symbols, so cut the buffer in half.
        UnsignedM1D expData (256, 0x02CC02CC);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeq1", "Rx1MatchAcq_512", expData);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeq1", "Rx2MatchAcq_512", expData);

        std::cout << "Cleaning up ...." << std::endl;
        SERDES.DisconnectTrigger (serdesAllPins);
        SYS.DisconnectSyncRef ("SysTrigBoth");
        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();
        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        std::cout << "=== End of TestHsioSPR139971 test ===" << std::endl;
        std::cout << std::endl;
} // TEST(TestHsioSPR139971)
#endif

#if TEST_DATASET_BURST
TEST(TestHsioDatasetBurst)
{
    //
    // Using the Finger card tying Tx0 to Rx0, Tx1 to Rx1 ...
    //     Send Source          Capture Source
    //      DRAM    ------->     Acquire DRAM
    //      BuiltIn ------->     Acquire DRAM
    //      SRAM    ------->     Acquire DRAM
    //      DRAM    ------->     Acquire SRAM
    //      DRAM    ------->     Compare DRAM
    //      BuiltIn ------->     Compare DRAM
    //      SRAM    ------->     Compare DRAM
    //      DRAM    ------->     Compare SRAM
    //      SRAM    ------->     Compare SRAM
    //      BuiltIn ------->     Compare BuiltIn

    std::cout << std::endl << "=== Start of TestHsioDatasetBurst test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML serdesAllPins = serdesRxPins + serdesTxPins;

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        UnsignedM1D Toggle_10_1k   ((1024 * 1) / 2, 0x02AA02AA);
        UnsignedM1D Toggle_01_2k   ((1024 * 2) / 2, 0x01550155);
        UnsignedM1D Toggle_0011_2k ((1024 * 2) / 2, 0x01330133);
        UnsignedM1D K28_5_4k ((1024 * 4) / 2, 0x0283017C);
        UnsignedM1D K28_5_1k ((1024 * 1) / 2, 0x0283017C);
        StringS1D AllTxSymbolInstr (1, "");  // Todo:  Needs to be fixed.  Can't have Empty
        StringS1D AllRxSymbolInstr (1, "");  // Empty

        // Define capture datasets
        std::cout << "Define Capture Datasets ..." << std::endl;
        DatasetStruct RxTrack_8k           ("Mask",    "",     "",       "TRACK ON, COUNT 8192");
        DatasetStruct RxSync_1k            ("Mask",    "",     "",       "TRACK ON, SYNC ON, COUNT 1024");
        DatasetStruct RxMatch_256          ("Mask",    "",     "",       "TRACK ON, MATCH1 ON, COUNT 256");
        DatasetStruct DramRxAcq_512        ("Acquire", "DRAM", "",       "TRACK ON, COUNT 512");
        DatasetStruct SramRxAcq_512        ("Acquire", "SRAM", "",       "TRACK ON, COUNT 512");
        DatasetStruct DramRxMatchComp      ("Compare", "DRAM", "",       "TRACK ON, MATCH1 ON");
        DatasetStruct SramRxMatchComp      ("Compare", "SRAM", "",       "TRACK ON, MATCH1 ON");
        DatasetStruct BiToggleComp_2k      ("Compare", "",     "TOGGLE", "COUNT 2048");

        SERDES.DefineDataset ("SerdesRxTrack_8k",           serdesRxPins,     RxTrack_8k);
        SERDES.DefineDataset ("SerdesRxSync_1k",            serdesRxPins,     RxSync_1k);
        SERDES.DefineDataset ("SerdesRxMatch_256",          serdesRxPins,     RxMatch_256);
        SERDES.DefineDataset ("Rx1DramAcq_512",             "SerdesRxLane1P", DramRxAcq_512);
        SERDES.DefineDataset ("Rx2DramAcq_512",             "SerdesRxLane2P", DramRxAcq_512);
        SERDES.DefineDataset ("Rx1SramAcq_512",             "SerdesRxLane1P", SramRxAcq_512);
        SERDES.DefineDataset ("Rx2SramAcq_512",             "SerdesRxLane2P", SramRxAcq_512);
        SERDES.DefineDataset ("RxBiToggleCompare_2k",       serdesRxPins,     BiToggleComp_2k);
        SERDES.DefineDataset ("RxDramMatchCompare_10_1k",   serdesRxPins,     DramRxMatchComp, Toggle_10_1k,   AllRxSymbolInstr);
        SERDES.DefineDataset ("RxSramMatchCompare_01_2k",   serdesRxPins,     SramRxMatchComp, Toggle_01_2k,   AllRxSymbolInstr);
        SERDES.DefineDataset ("RxSramMatchCompare_0011_2k", serdesRxPins,     SramRxMatchComp, Toggle_0011_2k, AllRxSymbolInstr);
        SERDES.DefineCaptureWaveform ("SerdesRxSyncWavelet_1k", serdesRxPins, 1024);

        // Define Send Datasets -- DRAM
        std::cout << "Define Send Datasets ..." << std::endl;
        DatasetStruct DramToggle_10_8k ("Drive", "DRAM", "", "RPT 8");
        DatasetStruct DramToggle_01_8k ("Drive", "DRAM", "", "RPT 4");
        DatasetStruct DramToggle_10_2k ("Drive", "DRAM", "", "RPT 2");
        DatasetStruct DramToggle_01_2k ("Drive", "DRAM", "", "");
        DatasetStruct DramK28_5_32k    ("Drive", "DRAM", "", "RPT 8");
        DatasetStruct DramK28_5_1k     ("Drive", "DRAM", "", "");
        SERDES.DefineDataset ("SerdesTxDramToggle_10_8k", serdesTxPins, DramToggle_10_8k, Toggle_10_1k, AllTxSymbolInstr);
        SERDES.DefineDataset ("SerdesTxDramToggle_01_8k", serdesTxPins, DramToggle_01_8k, Toggle_01_2k, AllTxSymbolInstr);
        SERDES.DefineDataset ("SerdesTxDramToggle_10_2k", serdesTxPins, DramToggle_10_2k, Toggle_10_1k, AllTxSymbolInstr);
        SERDES.DefineDataset ("SerdesTxDramToggle_01_2k", serdesTxPins, DramToggle_01_2k, Toggle_01_2k, AllTxSymbolInstr);
        SERDES.DefineDataset ("SerdesTxDramK28_5_32k",    serdesTxPins, DramK28_5_32k, K28_5_4k, AllTxSymbolInstr);
        SERDES.DefineDataset ("SerdesTxDramK28_5_1k",     serdesTxPins, DramK28_5_1k, K28_5_1k, AllTxSymbolInstr);

        // Define Send Datasets -- Built-in
        DatasetStruct BiToggle_10_8k   ("Drive", "", "TOGGLE", "COUNT 8192");
        DatasetStruct BiToggle_10_2k   ("Drive", "", "TOGGLE", "COUNT 2048");
        DatasetStruct BiK28_5_32k      ("Drive", "", "K28_5",  "COUNT 32768");
        DatasetStruct BiK28_5_1k       ("Drive", "", "K28_5",  "COUNT 0x400");
        SERDES.DefineDataset ("SerdesTxBiToggle_8k", serdesTxPins, BiToggle_10_8k);
        SERDES.DefineDataset ("SerdesTxBiToggle_2k", serdesTxPins, BiToggle_10_2k);
        SERDES.DefineDataset ("SerdesTxBiK28_5_32k", serdesTxPins, BiK28_5_32k);
        SERDES.DefineDataset ("SerdesTxBiK28_5_1k",  serdesTxPins, BiK28_5_1k);

        // Define Send Datasets -- SRAM
        DatasetStruct SramRpt8   ("Drive", "SRAM", "", "RPT 8");
        DatasetStruct SramRpt4   ("Drive", "SRAM", "", "RPT 4");
        DatasetStruct SramRpt2   ("Drive", "SRAM", "", "RPT 2");
        DatasetStruct SramWave   ("Drive", "SRAM", "", "");
        SERDES.DefineDataset ("SerdesTxSramToggle_10_8k",   serdesTxPins, SramRpt8,   Toggle_10_1k,   AllTxSymbolInstr);
        SERDES.DefineDataset ("SerdesTxSramToggle_01_8k",   serdesTxPins, SramRpt4,   Toggle_01_2k,   AllTxSymbolInstr);
        SERDES.DefineDataset ("SerdesTxSramToggle_10_2k",   serdesTxPins, SramRpt2,   Toggle_10_1k,   AllTxSymbolInstr);
        SERDES.DefineDataset ("SerdesTxSramToggle_0011_2k", serdesTxPins, SramWave,   Toggle_0011_2k, AllTxSymbolInstr);
        SERDES.DefineDataset ("SerdesTxSramK28_5_1k",       serdesTxPins, SramWave,   K28_5_1k,       AllTxSymbolInstr);
        // Define Sequences

        if (RunTime.BreakpointActive("DefineSeq"))
            RunTime.Breakpoint("DefineSeq", StringS("DefineSeq\n"));

        std::cout << "Define Send Sequences..." << std::endl;
        SERDES.DefineSequence ("SerdesSendSeqBi", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_8k");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiK28_5_1k");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_2k");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_2k");
        SERDES.EndSequence ("SerdesSendSeqBi");
        if (RunTime.BreakpointActive("EndSequence"))
            RunTime.Breakpoint("EndSequence", StringS("EndSequence\n"));

        SERDES.DefineSequence ("SerdesSendSeqDram", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqDram", "SerdesTxDramToggle_01_8k");
          SERDES.AddDataset ("SerdesSendSeqDram", "SerdesTxDramK28_5_1k");
          SERDES.AddDataset ("SerdesSendSeqDram", "SerdesTxDramToggle_01_2k");
          SERDES.AddDataset ("SerdesSendSeqDram", "SerdesTxDramToggle_01_2k");
        SERDES.EndSequence ("SerdesSendSeqDram");

        SERDES.DefineSequence ("SerdesSendSeqDram2", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqDram2", "SerdesTxDramToggle_10_8k");
          SERDES.AddDataset ("SerdesSendSeqDram2", "SerdesTxDramK28_5_1k");
          SERDES.AddDataset ("SerdesSendSeqDram2", "SerdesTxDramToggle_10_2k");
          SERDES.AddDataset ("SerdesSendSeqDram2", "SerdesTxDramToggle_10_2k");
        SERDES.EndSequence ("SerdesSendSeqDram2");

        SERDES.DefineSequence ("SerdesSendSeqSram", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqSram", "SerdesTxSramToggle_01_8k");
          SERDES.AddDataset ("SerdesSendSeqSram", "SerdesTxSramK28_5_1k");
          SERDES.AddDataset ("SerdesSendSeqSram", "SerdesTxSramToggle_0011_2k");
          SERDES.AddDataset ("SerdesSendSeqSram", "SerdesTxSramToggle_0011_2k");
        SERDES.EndSequence ("SerdesSendSeqSram");

        SERDES.DefineSequence ("SerdesSendSeqSram2", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqSram2", "SerdesTxSramToggle_10_8k");
          SERDES.AddDataset ("SerdesSendSeqSram2", "SerdesTxSramK28_5_1k");
          SERDES.AddDataset ("SerdesSendSeqSram2", "SerdesTxSramToggle_10_2k");
          SERDES.AddDataset ("SerdesSendSeqSram2", "SerdesTxSramToggle_10_2k");
        SERDES.EndSequence ("SerdesSendSeqSram2");

        std::cout << "Define Capture Sequences..." << std::endl;
        SERDES.DefineSequence ("SerdesCaptureSeqDram1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqDram1", serdesRxPins, "0101010101 0101010101 0101010101 0101010101", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqDram1", "SerdesRxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqDram1", "SerdesRxSync_1k");
          SERDES.AddDataset   ("SerdesCaptureSeqDram1", "SerdesRxMatch_256");
          SERDES.AddDataset   ("SerdesCaptureSeqDram1", "Rx1DramAcq_512");
          SERDES.AddDataset   ("SerdesCaptureSeqDram1", "Rx2DramAcq_512");
        SERDES.EndSequence ("SerdesCaptureSeqDram1");

        SERDES.DefineSequence ("SerdesCaptureSeqDram2", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqDram2", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqDram2", "SerdesRxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqDram2", "SerdesRxSync_1k");
          SERDES.AddDataset   ("SerdesCaptureSeqDram2", "SerdesRxMatch_256");
          SERDES.AddDataset   ("SerdesCaptureSeqDram2", "Rx1DramAcq_512");
          SERDES.AddDataset   ("SerdesCaptureSeqDram2", "Rx2DramAcq_512");
        SERDES.EndSequence ("SerdesCaptureSeqDram2");

        SERDES.DefineSequence ("SerdesCaptureSeqDram3", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqDram3", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqDram3", "SerdesRxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqDram3", "SerdesRxSync_1k");
          SERDES.AddDataset   ("SerdesCaptureSeqDram3", "SerdesRxMatch_256");
          SERDES.AddDataset   ("SerdesCaptureSeqDram3", "Rx1DramAcq_512");
          SERDES.AddDataset   ("SerdesCaptureSeqDram3", "Rx2DramAcq_512");
        SERDES.EndSequence ("SerdesCaptureSeqDram3");

        SERDES.DefineSequence ("SerdesCaptureSeqSram", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqSram", serdesRxPins, "0101010101 0101010101 0101010101 0101010101", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqSram", "SerdesRxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqSram", "SerdesRxSync_1k");
          SERDES.AddDataset   ("SerdesCaptureSeqSram", "SerdesRxMatch_256");
          SERDES.AddDataset   ("SerdesCaptureSeqSram", "Rx1SramAcq_512");
          SERDES.AddDataset   ("SerdesCaptureSeqSram", "Rx2SramAcq_512");
        SERDES.EndSequence ("SerdesCaptureSeqSram");

        SERDES.DefineSequence ("SerdesCaptureSeqCompareDram1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqCompareDram1", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxSync_1k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxMatch_256");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "RxDramMatchCompare_10_1k");
        SERDES.EndSequence ("SerdesCaptureSeqCompareDram1");

        SERDES.DefineSequence ("SerdesCaptureSeqCompareSram1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddMatchWord ("SerdesCaptureSeqCompareSram1", serdesRxPins, "0101010101 0101010101 0101010101 0101010101", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqCompareSram1", "SerdesRxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareSram1", "SerdesRxSync_1k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareSram1", "SerdesRxMatch_256");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareSram1", "RxSramMatchCompare_01_2k");
        SERDES.EndSequence ("SerdesCaptureSeqCompareSram1");

        SERDES.DefineSequence ("SerdesCaptureSeqCompareSram2", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqCompareSram2", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqCompareSram2", "SerdesRxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareSram2", "SerdesRxSync_1k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareSram2", "SerdesRxMatch_256");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareSram2", "RxSramMatchCompare_0011_2k");
        SERDES.EndSequence ("SerdesCaptureSeqCompareSram2");

        SERDES.DefineSequence ("SerdesCaptureSeqCompareBi", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqCompareBi", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqCompareBi", "SerdesRxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareBi", "SerdesRxSync_1k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareBi", "SerdesRxMatch_256");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareBi", "RxBiToggleCompare_2k");
        SERDES.EndSequence ("SerdesCaptureSeqCompareBi");

        SERDES.DefineSequence ("SerdesCaptureSeqCompareDramWavelet", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqCompareDramWavelet", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqCompareDramWavelet", "SerdesRxTrack_8k");
          SERDES.AddWavelet   ("SerdesCaptureSeqCompareDramWavelet", "SerdesRxSyncWavelet_1k", "TRACK ON, SYNC ON, CMODE MASK");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareDramWavelet", "SerdesRxMatch_256");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareDramWavelet", "RxDramMatchCompare_10_1k");
        SERDES.EndSequence ("SerdesCaptureSeqCompareDramWavelet");

        RunTime.Breakpoint ("AfterDefine", "TestHsioDatasetBurst: After Define Sequences");

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

        // ---------------------------
        // TX Source -> Dram, RX Source -> Dram Acquire
        // ---------------------------
        std::cout << "Start TX Source -> Dram, RX Source -> Dram Acquire..." << std::endl;
        SERDES.Start ("SerdesSendSeqDram", TRUE);
        SERDES.Start ("SerdesCaptureSeqDram1", TRUE);

        if (RunTime.BreakpointActive("Start"))
            RunTime.Breakpoint("Start", StringS("Start\n"));

        checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
//        std::cout << "  Issue the Triggers to start the HSIO..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
//        std::cout << "  Wait for Sequences to finish and check results ..." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqDram", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqDram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);


        SERDES.Stop ("SerdesCaptureSeqDram1");
        SERDES.Stop ("SerdesSendSeqDram");

        if (RunTime.BreakpointActive("Stop"))
            RunTime.Breakpoint("Stop", StringS("Stop\n"));

        // Check to see that we acquired the correct data.  Each 32bit word contains 2 symbols, so cut the buffer in half.
        std::cout << "    Checking the acquired data..." << std::endl;
        UnsignedM1D expData1 (256, 0x01550155);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqDram1", "Rx1DramAcq_512", expData1);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqDram1", "Rx2DramAcq_512", expData1);

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurst: After Run - Tx: Dram, Rx: Acq Dram");

        // ---------------------------
        // TX Source -> Bi, RX Source -> Dram Acquire
        // ---------------------------
        std::cout << "Start TX Source -> Bi, RX Source -> Dram Acquire..." << std::endl;
        SERDES.Start ("SerdesSendSeqBi", TRUE);
        SERDES.Start ("SerdesCaptureSeqDram2", TRUE);
        checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
//        std::cout << "  Issue the Triggers to start the HSIO..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
//        std::cout << "  Wait for Sequences to finish and check results ..." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqBi", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqDram2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqDram2");
        SERDES.Stop ("SerdesSendSeqBi");
        // Check to see that we acquired the correct data.  Each 32bit word contains 2 symbols, so cut the buffer in half.
        std::cout << "    Checking the acquired data..." << std::endl;
        UnsignedM1D expData2 (256, 0x02AA02AA);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqDram2", "Rx1DramAcq_512", expData2);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqDram2", "Rx2DramAcq_512", expData2);

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurst: After Run - Tx: Bi, Rx: Acq Dram");

        // ---------------------------
        // TX Source -> Sram, RX Source -> Dram Acquire
        // ---------------------------
        std::cout << "Start TX Source -> Sram, RX Source -> Dram Acquire..." << std::endl;
        SERDES.Start ("SerdesSendSeqSram", TRUE);
        SERDES.Start ("SerdesCaptureSeqDram3", TRUE);
        checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
//        std::cout << "  Issue the Triggers to start the HSIO..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
//        std::cout << "  Wait for Sequences to finish and check results ..." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqSram", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqDram3", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqDram3");
        SERDES.Stop ("SerdesSendSeqSram");
        // Check to see that we acquired the correct data.  Each 32bit word contains 2 symbols, so cut the buffer in half.
        std::cout << "    Checking the acquired data..." << std::endl;
        UnsignedM1D expData3 (256, 0x01330133);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqDram3", "Rx1DramAcq_512", expData3);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqDram3", "Rx2DramAcq_512", expData3);

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurst: After Run - Tx: Sram, Rx: Acq Dram");

        // ---------------------------
        // TX Source -> Dram, RX Source -> Sram Acquire
        // ---------------------------
        std::cout << "Start TX Source -> Dram, RX Source -> Sram Acquire..." << std::endl;
        SERDES.Start ("SerdesSendSeqDram", TRUE);
        SERDES.Start ("SerdesCaptureSeqSram", TRUE);
        checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
//        std::cout << "  Issue the Triggers to start the HSIO..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
//        std::cout << "  Wait for Sequences to finish and check results ..." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqDram", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqSram", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqSram");
        SERDES.Stop ("SerdesSendSeqDram");
        // Check to see that we acquired the correct data.  Each 32bit word contains 2 symbols, so cut the buffer in half.
        std::cout << "    Checking the acquired data..." << std::endl;
        UnsignedM1D expData4 (256, 0x01550155);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqSram", "Rx1SramAcq_512", expData4);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqSram", "Rx2SramAcq_512", expData4);

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurst: After Run - Tx: Dram, Rx: Acq Sram");

        // ---------------------------
        // TX Source -> Bi, RX Source -> Dram Compare
        // ---------------------------
        std::cout << "Start TX Source -> Bi, RX Source -> Dram Compare..." << std::endl;
        SERDES.Start ("SerdesSendSeqBi", TRUE);
        SERDES.Start ("SerdesCaptureSeqCompareDram1", TRUE);
        checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
//        std::cout << "  Issue the Triggers to start the HSIO..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
//        std::cout << "  Wait for Sequences to finish and check results ..." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqBi", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareDram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCompareDram1");
        SERDES.Stop ("SerdesSendSeqBi");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurst: After Run - Tx: Bi, Rx: Cmp Dram");

        // ---------------------------
        // TX Source -> Dram, RX Source -> Dram Compare
        // ---------------------------
        std::cout << "Start TX Source -> Dram, RX Source -> Dram Compare..." << std::endl;
        SERDES.Start ("SerdesSendSeqDram2", TRUE);
        SERDES.Start ("SerdesCaptureSeqCompareDram1", TRUE);
        checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
//        std::cout << "  Issue the Triggers to start the HSIO..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
//        std::cout << "  Wait for Sequences to finish and check results ..." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqDram2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareDram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCompareDram1");
        SERDES.Stop ("SerdesSendSeqDram2");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurst: After Run - Tx: Dram, Rx: Cmp Dram");

        // ---------------------------
        // TX Source -> Sram, RX Source -> Dram Compare
        // ---------------------------
        std::cout << "Start TX Source -> Sram, RX Source -> Dram Compare..." << std::endl;
        SERDES.Start ("SerdesSendSeqSram2", TRUE);
        SERDES.Start ("SerdesCaptureSeqCompareDram1", TRUE);
        checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
//        std::cout << "  Issue the Triggers to start the HSIO..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
//        std::cout << "  Wait for Sequences to finish and check results ..." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqSram2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareDram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCompareDram1");
        SERDES.Stop ("SerdesSendSeqSram2");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurst: After Run - Tx: Sram, Rx: Cmp Dram");

        // ---------------------------
        // TX Source -> Dram, RX Source -> Sram Compare
        // ---------------------------
        std::cout << "Start TX Compare -> Dram, RX Compare -> Sram Compare..." << std::endl;
        SERDES.Start ("SerdesSendSeqDram", TRUE);
        SERDES.Start ("SerdesCaptureSeqCompareSram1", TRUE);
        checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
//        std::cout << "  Issue the Triggers to start the HSIO..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
//        std::cout << "  Wait for Sequences to finish and check results ..." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqDram", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareSram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCompareSram1");
        SERDES.Stop ("SerdesSendSeqDram");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurst: After Run - Tx: Dram, Rx: Cmp Sram");

        // ---------------------------
        // TX Source -> Sram, RX Source -> Sram Compare
        // ---------------------------
        std::cout << "Start TX Source -> Sram, RX Source -> Sram Compare..." << std::endl;
        SERDES.Start ("SerdesSendSeqSram", TRUE);
        SERDES.Start ("SerdesCaptureSeqCompareSram2", TRUE);
        checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
//        std::cout << "  Issue the Triggers to start the HSIO..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
//        std::cout << "  Wait for Sequences to finish and check results ..." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqSram", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareSram2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCompareSram2");
        SERDES.Stop ("SerdesSendSeqSram");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurst: After Run - Tx: Sram, Rx: Cmp Sram");

        // ---------------------------
        // TX Source -> Bi, RX Source -> Bi Compare
        // ---------------------------
        std::cout << "Start TX Source -> Bi, RX Source -> Bi Compare..." << std::endl;
        SERDES.Start ("SerdesSendSeqBi", TRUE);
        SERDES.Start ("SerdesCaptureSeqCompareBi", TRUE);
        checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
//        std::cout << "  Issue the Triggers to start the HSIO..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
//        std::cout << "  Wait for Sequences to finish and check results ..." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqBi", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareBi", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCompareBi");
        SERDES.Stop ("SerdesSendSeqBi");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurst: After Run - Tx: Bi, Rx: Cmp Bi");
#if NEEDS_HELP
        // The CMODE = CMP needs a new API for DefineCaptureWaveforms to define the Compare symbols.
        //
        // ---------------------------
        // TX Source -> Sram, RX Source -> Dram Compare, Wavelet
        // ---------------------------
        std::cout << "Start TX Source -> Sram, RX Source -> Dram Compare, Wavelet..." << std::endl;
        SERDES.Start ("SerdesSendSeqSram2", TRUE);
        SERDES.Start ("SerdesCaptureSeqCompareDramWavelet", TRUE);
        checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
//        std::cout << "  Issue the Triggers to start the HSIO..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
//        std::cout << "  Wait for Sequences to finish and check results ..." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqSram2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareDramWavelet", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCompareDramWavelet");
        SERDES.Stop ("SerdesSendSeqSram2");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurst: After Run - Tx: Sram, Rx: Cmp Dram");
#endif
        std::cout << "Cleaning up ...." << std::endl;
        SERDES.DisconnectTrigger (serdesAllPins);
        SYS.DisconnectSyncRef("SysTrigBoth");
        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences ();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms ();
        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        std::cout << "=== End of TestHsioDatasetBurst test ===" << std::endl;
        std::cout << std::endl;
}
#endif

#if TEST_DATASET_BURST_MIX
TEST(TestHsioDatasetBurstMix)
{
    //
    // Define Datasets for 2 pins, 2 sites, symbol data is unique for each pin and site.
    //
    std::cout << std::endl << "=== Start of TestHsioDatasetBurstMix test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML allRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML allTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML allPins   = allRxPins + allTxPins;

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (allPins, SERDES_DCL_TO_DUT);
        }

        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        PinML serdesTxPins = allTxPins;
        PinML serdesRxPins = allRxPins;
        int numTxPins = serdesTxPins.GetNumPins();
        int numRxPins = serdesRxPins.GetNumPins();

        UnsignedS1D pat1 (256, 0x01330133);
        pat1[0] = 0x01330133; // Match symbols
        pat1[1] = 0x01330133; // Match symbols

        UnsignedS1D pat2 (256, 0x02CC02CC);
        pat2[0] = 0x01330133; // Match symbols
        pat2[1] = 0x01330133; // Match symbols

        UnsignedS1D pat3 (256, 0x02540254);
        pat3[0] = 0x01330133; // Match symbols
        pat3[1] = 0x01330133; // Match symbols

        UnsignedS1D pat4 (256, 0x02C402C4);
        pat4[0] = 0x01330133; // Match symbols
        pat4[1] = 0x01330133; // Match symbols

        StringS1D AllTxSymbolInstr;  // Empty
        StringS1D AllRxSymbolInstr;  // Empty

        UnsignedM2D TxSymbols1 (numTxPins, 256); // 512 symbols ...
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            UTL::SITE siteIndex = *s1;
            for (int pinIndex = 0; pinIndex < numTxPins; pinIndex++) {
                if ( (siteIndex & 0x01) == 1) {     // Site 1
                    if ( (pinIndex & 0x02) == 0 ) { // Pin 1
                        TxSymbols1[siteIndex][pinIndex] = pat1;
                    } else {                        // Pin2
                        TxSymbols1[siteIndex][pinIndex] = pat4;
                    }
                } else {                            // Site 2
                    if ( (pinIndex & 0x02) == 0 ) { // Pin 1
                        TxSymbols1[siteIndex][pinIndex] = pat2;
                    } else {                        // Pin2
                        TxSymbols1[siteIndex][pinIndex] = pat3;
                    }
                }
            }
        }
        UnsignedM2D RxSymbols1 (numRxPins, 256); // 512 symbols ...
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            UTL::SITE siteIndex = *s1;
            for (int pinIndex = 0; pinIndex < numRxPins; pinIndex++) {
                if ( (siteIndex & 0x01) == 1) {     // Site 1
                    if ( (pinIndex & 0x02) == 0 ) { // Pin 1
                        RxSymbols1[siteIndex][pinIndex] = pat1;
                    } else {                        // Pin2
                        RxSymbols1[siteIndex][pinIndex] = pat4;
                    }
                } else {                            // Site 2
                    if ( (pinIndex & 0x02) == 0 ) { // Pin 1
                        RxSymbols1[siteIndex][pinIndex] = pat2;
                    } else {                        // Pin2
                        RxSymbols1[siteIndex][pinIndex] = pat3;
                    }
                }
            }
        }

        UnsignedM1D K28_5_1k ((1024 * 1) / 2, 0x017C0283);

        // =========================================================================
        //  Tx source               Rx source
        //     Bi                      Mask     - Track on
        //     Dram                    Mask     - Track on, Sync on
        //     Sram                    Acq/Cmp  Dram
        //==========================================================================

        // Define capture datasets
        std::cout << "Define Datasets for Mixed Tx sources ..." << std::endl;
        {
            DatasetStruct RxTrack           ("Mask",    "",     "",       "TRACK ON, COUNT 8192");
            DatasetStruct RxSync            ("Mask",    "",     "",       "TRACK ON, SYNC ON, COUNT 960");
            DatasetStruct RxDummy           ("Mask",    "",     "",       "TRACK ON, COUNT 32");
            DatasetStruct DramRxMatchCmp    ("Compare", "DRAM", "",       "TRACK ON, MATCH2 ON, COUNT 512");
            SERDES.DefineDataset ("RxTrack",         serdesRxPins,     RxTrack);
            SERDES.DefineDataset ("RxSync",          serdesRxPins,     RxSync);
            SERDES.DefineDataset ("RxDummy",         serdesRxPins,     RxDummy);
            SERDES.DefineDataset ("RxDramMatchCmp",  serdesRxPins,     DramRxMatchCmp, RxSymbols1, AllRxSymbolInstr);

            // Define Send Datasets
            DatasetStruct BiToggle_10_8k ("Drive", "",     "TOGGLE", "INIT 1, COUNT 8192");
            DatasetStruct SramTxSymbols  ("Drive", "SRAM", "", "");
            DatasetStruct DramTxSymbols  ("Drive", "DRAM", "", "");
            SERDES.DefineDataset ("TxBiToggle_8k",   serdesTxPins, BiToggle_10_8k);
            SERDES.DefineDataset ("TxSymbols_1_512", serdesTxPins, SramTxSymbols, TxSymbols1, AllTxSymbolInstr);
            SERDES.DefineDataset ("TxDramK28_5",     serdesTxPins, DramTxSymbols, K28_5_1k,   AllTxSymbolInstr);
        }

        std::cout << "  Define Sequences..." << std::endl;
        SERDES.DefineSequence ("SerdesSendSeqMix", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqMix", "TxBiToggle_8k");    // 8K symbols
          SERDES.AddDataset ("SerdesSendSeqMix", "TxDramK28_5");      // 1K symbols
          SERDES.AddDataset ("SerdesSendSeqMix", "TxSymbols_1_512");  // 512 symbols
        SERDES.EndSequence ("SerdesSendSeqMix");

        SERDES.DefineSequence ("SerdesCaptureSeqDramCmp", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqDramCmp", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 2);
          SERDES.AddDataset   ("SerdesCaptureSeqDramCmp", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqDramCmp", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqDramCmp", "RxDramMatchCmp");
        SERDES.EndSequence ("SerdesCaptureSeqDramCmp");

        RunTime.Breakpoint ("AfterDefine", "TestHsioDatasetBurstMix:  After Define Sequences");

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (allPins, "SysTrigBothRef");

#if 1
        std::cout << "  Start Sequences 'SerdesSendSeqMix', 'SerdesCaptureSeqDramCmp' and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqMix", TRUE);
        SERDES.Start ("SerdesCaptureSeqDramCmp", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqMix", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqDramCmp", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqDramCmp");
        SERDES.Stop ("SerdesSendSeqMix");
#endif
        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurstMix:  After Run");

        // ================================ Debug ==================================
#if 0  // Start the Acq and read it back ... For debugging
        std::cout << "Debug:  Acquire into DRAM ..." << std::endl;
        {
            DatasetStruct DramRxMatchAcq    ("Acquire", "DRAM", "",       "TRACK ON, MATCH2 ON, COUNT 512");
            SERDES.DefineDataset ("Rx1MatchDramAcq", "SerdesRxLane1P", DramRxMatchAcq);
            SERDES.DefineDataset ("Rx2MatchDramAcq", "SerdesRxLane2P", DramRxMatchAcq);
        }
        SERDES.DefineSequence ("SerdesCaptureSeqMixAcq", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqMixAcq", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 2);
          SERDES.AddDataset   ("SerdesCaptureSeqMixAcq", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqMixAcq", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqMixAcq", "Rx1MatchDramAcq");
          SERDES.AddDataset   ("SerdesCaptureSeqMixAcq", "Rx2MatchDramAcq");
        SERDES.EndSequence ("SerdesCaptureSeqMixAcq");

        RunTime.Breakpoint ("AfterDefine", "TestHsioDatasetBurstMix:  After Define Sequences");

        std::cout << "Debug:  Start Sequences and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqMix", TRUE);
        SERDES.Start ("SerdesCaptureSeqMixAcq", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqMix", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqMixAcq", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqMixAcq");
        SERDES.Stop ("SerdesSendSeqMix");

        UnsignedM1D acqData (256, 0xF0F0F0F0); // Presize and initialize to expect size and a known value.
        UnsignedM1D expData (256, 0xF0F0F0F0); // Presize and initialize to expect size and a known value.
        SERDES.ReadWaveform ("SerdesCaptureSeqMixAcq", "Rx1MatchDramAcq", acqData, expData);
        DumpWaveformDataBuffer (acqData, true);
        SERDES.ReadWaveform ("SerdesCaptureSeqMixAcq", "Rx2MatchDramAcq", acqData, expData);
        DumpWaveformDataBuffer (acqData, true);
        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurstMix:  After Run");
#endif
        // =========================================================================

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        // =========================================================================
        //  Tx source               Rx source
        //      Sram                   Mask     - Track on
        //      Sram                   Mask     - Track on, Sync on
        //      Sram                   Cmp      Bi
        //      Sram                   Cmp      Sram
        //==========================================================================

        UnsignedS1D Toggle_01_1k   ((1024 * 1) / 2, 0x02AA02AA);
        UnsignedS1D Toggle_0011_1k ((1024 * 1) / 2, 0x01330133);

        std::cout << "Define Datasets for Mixed Rx sources ..." << std::endl;
        {
            DatasetStruct RxTrack           ("Mask",    "",     "",       "TRACK ON, COUNT 8192");
            DatasetStruct RxSync            ("Mask",    "",     "",       "TRACK ON, SYNC ON, COUNT 960");
            DatasetStruct RxDummy           ("Mask",    "",     "",       "TRACK ON, COUNT 32");
            DatasetStruct BiRxMatchCmp      ("Compare", "",     "TOGGLE", "TRACK ON, MATCH1 ON, COUNT 512");
            DatasetStruct SramRxMatchCmp    ("Compare", "SRAM", "",       "TRACK ON, MATCH2 ON");
            DatasetStruct DramRxMatchCmp    ("Compare", "DRAM", "",       "TRACK ON, MATCH2 ON");
            SERDES.DefineDataset ("RxTrack",         serdesRxPins,     RxTrack);
            SERDES.DefineDataset ("RxSync",          serdesRxPins,     RxSync);
            SERDES.DefineDataset ("RxDummy",         serdesRxPins,     RxDummy);
            SERDES.DefineDataset ("RxBiMatchCmp",    serdesRxPins,     BiRxMatchCmp);
            SERDES.DefineDataset ("RxSramMatchCmp",  serdesRxPins,     SramRxMatchCmp, Toggle_0011_1k, AllRxSymbolInstr);
            SERDES.DefineDataset ("RxDramMatchCmp",  serdesRxPins,     DramRxMatchCmp, Toggle_0011_1k, AllRxSymbolInstr);

            // Define Send Datasets
            DatasetStruct SramTxSymbols_Rpt8 ("Drive", "SRAM",  "", "RPT 8");
            DatasetStruct SramTxSymbols      ("Drive", "SRAM", "", "");
            SERDES.DefineDataset ("TxSramToggle_8k",        serdesTxPins, SramTxSymbols_Rpt8, Toggle_01_1k,   AllTxSymbolInstr);
            SERDES.DefineDataset ("TxSramK28_5_1k",         serdesTxPins, SramTxSymbols,      K28_5_1k,       AllTxSymbolInstr);
            SERDES.DefineDataset ("TxSramToggle_01_1k",     serdesTxPins, SramTxSymbols,      Toggle_01_1k,   AllTxSymbolInstr);
            SERDES.DefineDataset ("TxSramToggle_0011_1k",   serdesTxPins, SramTxSymbols,      Toggle_0011_1k, AllTxSymbolInstr);
        }
        std::cout << "  Define Sequences..." << std::endl;
        SERDES.DefineSequence ("SerdesSendSeqSram", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqSram", "TxSramToggle_8k");       // 8K symbols
          SERDES.AddDataset ("SerdesSendSeqSram", "TxSramK28_5_1k");        // 1K symbols
          SERDES.AddDataset ("SerdesSendSeqSram", "TxSramToggle_01_1k");    // 1K symbols
          SERDES.AddDataset ("SerdesSendSeqSram", "TxSramToggle_0011_1k");  // 1K symbols
        SERDES.EndSequence ("SerdesSendSeqSram");

        SERDES.DefineSequence ("SerdesCaptureSeqMixCmp", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqMixCmp", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
          SERDES.AddMatchWord ("SerdesCaptureSeqMixCmp", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 2);
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp", "RxBiMatchCmp");
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp", "RxSramMatchCmp");
        SERDES.EndSequence ("SerdesCaptureSeqMixCmp");

        SERDES.DefineSequence ("SerdesCaptureSeqMixCmp2", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqMixCmp2", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
          SERDES.AddMatchWord ("SerdesCaptureSeqMixCmp2", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 2);
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp2", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp2", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp2", "RxBiMatchCmp");
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp2", "RxDramMatchCmp");
        SERDES.EndSequence ("SerdesCaptureSeqMixCmp2");

        RunTime.Breakpoint ("AfterDefine", "TestHsioDatasetBurstMix:  After Define Sequences");

        std::cout << "  Start Sequences 'SerdesSendSeqSram', 'SerdesCaptureSeqMixCmp' and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqSram", TRUE);
        SERDES.Start ("SerdesCaptureSeqMixCmp", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqSram", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqMixCmp", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqMixCmp");
        SERDES.Stop ("SerdesSendSeqSram");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurstMix:  After Run");

        std::cout << "  Start Sequences 'SerdesSendSeqSram', 'SerdesCaptureSeqMixCmp2' and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqSram", TRUE);
        SERDES.Start ("SerdesCaptureSeqMixCmp2", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqSram", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqMixCmp2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqMixCmp2");
        SERDES.Stop ("SerdesSendSeqSram");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurstMix:  After Run");

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        // =========================================================================
        //              Tx                        Rx
        //     Pin 1        Pin 2         Pin 1       Pin 2
        //      Bi            Bi           Mask        Mask       - Track on
        //      Bi            Bi           Mask        Mask       - Track on, Sync on
        //  Sram(patAll) Sram(patAll)      Mask        Mask       - Track on, Match on          Offset   Pin1     Pin2
        //  Sram(pat1_1) Dram(pat2_1)      Cmp/Sram    Cmp/Sram  1024 symbols (512 * 2 Repeats)    0    xxxxx    pat2_1  1024
        //  Dram(pat1_2) Sram(pat2_2)      Cmp/Sram    Cmp/Sram  512 symbols                     1024   pat1_2    xxxx    512
        // =========================================================================
        std::cout << "Define Datasets for Mixed Pins sources ..." << std::endl;

        UnsignedS1D patAll  (64,  0x01550155); // 128 symbols
        UnsignedS1D pat1_1  (256, 0x01330133); // 512 symbols
        UnsignedS1D pat1_2  (256, 0x02CC02CC); // 512 symbols
        UnsignedS1D pat2_1  (256, 0x02540254); // 512 symbols
        UnsignedS1D pat2_2  (256, 0x02C402C4); // 512 symbols

        // Define Send Datasets
        DatasetStruct BiToggle_10_8k    ("Drive", "",     "TOGGLE", "COUNT 8192");
        DatasetStruct BiK28_5_256       ("Drive", "",     "K28_5",  "COUNT 256");
        DatasetStruct SramTxSymbols     ("Drive", "SRAM", "", "");
        DatasetStruct SramTxSymbolsRpt2 ("Drive", "SRAM", "", "RPT 2");
        DatasetStruct DramTxSymbols     ("Drive", "DRAM", "", "");
        DatasetStruct DramTxSymbolsRpt2 ("Drive", "DRAM", "", "RPT 2");
        SERDES.DefineDataset ("TxBiToggle_8k",     serdesTxPins, BiToggle_10_8k);
        SERDES.DefineDataset ("TxBiK28_5_256",     serdesTxPins, BiK28_5_256);
        SERDES.DefineDataset ("TxSymbols_all_128", serdesTxPins,   SramTxSymbols,     patAll, AllTxSymbolInstr);
        SERDES.DefineDataset ("Tx1Symbols1_512",  "SerdesTxLane1", SramTxSymbolsRpt2, pat1_1, AllTxSymbolInstr);
#if 0 // Uses Sram until code is implemented
        SERDES.DefineDataset ("Tx1Symbols2_512",  "SerdesTxLane1", SramTxSymbols,     pat1_2, AllTxSymbolInstr);
        SERDES.DefineDataset ("Tx2Symbols1_512",  "SerdesTxLane2", SramTxSymbolsRpt2, pat2_1, AllTxSymbolInstr);
#endif

#if 1 // Uses Dram when code is implemented
        SERDES.DefineDataset ("Tx1Symbols2_512",  "SerdesTxLane1", DramTxSymbols,     pat1_2, AllTxSymbolInstr);
        SERDES.DefineDataset ("Tx2Symbols1_512",  "SerdesTxLane2", DramTxSymbolsRpt2, pat2_1, AllTxSymbolInstr);
#endif

        SERDES.DefineDataset ("Tx2Symbols2_512",  "SerdesTxLane2", SramTxSymbols,     pat2_2, AllTxSymbolInstr);

        DatasetStruct RxTrack       ("Mask",    "",     "", "TRACK ON, COUNT 8192");
        DatasetStruct RxSync        ("Mask",    "",     "", "TRACK ON, SYNC ON, COUNT 256");
        DatasetStruct SramRxMatch   ("Mask",    "SRAM", "", "TRACK ON, MATCH1 ON, COUNT 128");
        DatasetStruct SramRxCmp     ("Compare", "SRAM", "", "TRACK ON");
        DatasetStruct SramRxCmpRpt2 ("Compare", "SRAM", "", "TRACK ON, RPT 2");
        DatasetStruct DramRxCmp     ("Compare", "DRAM", "", "TRACK ON");
        SERDES.DefineDataset ("RxTrack",         serdesRxPins,     RxTrack);
        SERDES.DefineDataset ("RxSync",          serdesRxPins,     RxSync);
        SERDES.DefineDataset ("RxSramMatch",     serdesRxPins,     SramRxMatch);
        SERDES.DefineDataset ("Rx1SramCompare1", "SerdesRxLane1",  SramRxCmpRpt2, pat1_1, AllTxSymbolInstr);
        SERDES.DefineDataset ("Rx1SramCompare2", "SerdesRxLane1",  SramRxCmp,     pat1_2, AllTxSymbolInstr);
        SERDES.DefineDataset ("Rx2SramCompare1", "SerdesRxLane2",  SramRxCmpRpt2, pat2_1, AllTxSymbolInstr);
        SERDES.DefineDataset ("Rx2SramCompare2", "SerdesRxLane2",  SramRxCmp,     pat2_2, AllTxSymbolInstr);

        std::cout << "  Define Sequences..." << std::endl;
        SERDES.DefineSequence ("SerdesSendSeqMix", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqMix", "TxBiToggle_8k");       // 8K symbols
          SERDES.AddDataset ("SerdesSendSeqMix", "TxBiK28_5_256");        // 1K symbols
          SERDES.AddDataset ("SerdesSendSeqMix", "TxSymbols_all_128");    // 1K symbols
          SERDES.AddDataset ("SerdesSendSeqMix", "Tx1Symbols1_512");  // 1K symbols
          SERDES.AddDataset ("SerdesSendSeqMix", "Tx1Symbols2_512");  // 1K symbols
          SERDES.AddDataset ("SerdesSendSeqMix", "Tx2Symbols1_512");  // 1K symbols
          SERDES.AddDataset ("SerdesSendSeqMix", "Tx2Symbols2_512");  // 1K symbols
        SERDES.EndSequence ("SerdesSendSeqMix");

        SERDES.DefineSequence ("SerdesCaptureSeqMixCmp", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqMixCmp", serdesRxPins, "0101010101 0101010101 0101010101 0101010101", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp", "RxSramMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp", "Rx1SramCompare1");
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp", "Rx1SramCompare2");
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp", "Rx2SramCompare1");
          SERDES.AddDataset   ("SerdesCaptureSeqMixCmp", "Rx2SramCompare2");
        SERDES.EndSequence ("SerdesCaptureSeqMixCmp");

        RunTime.Breakpoint ("AfterDefine", "TestHsioDatasetBurstMix:  After Define Sequences");

        std::cout << "  Start Sequences 'SerdesSendSeqMix', 'SerdesCaptureSeqMixCmp' and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqMix", TRUE);
        SERDES.Start ("SerdesCaptureSeqMixCmp", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqMix", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqMixCmp", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqMixCmp");
        SERDES.Stop ("SerdesSendSeqMix");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetBurstMix:  After Run");

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        std::cout << "Cleaning up ...." << std::endl;
        SERDES.DisconnectTrigger (allPins);
        SYS.DisconnectSyncRef("SysTrigBoth");
        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences ();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms ();

        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (allPins, SERDES_DCL_TO_DUT);
        }

        std::cout << "=== End of TestHsioDatasetBurstMix test ===" << std::endl;
        std::cout << std::endl;
}
#endif

#define DEBUG_BURST 1
#if TEST_DATASET_SYMBOL_INSTR
TEST(TestHsioDatasetSymbolInstr)
{
    //
    // Define Datasets for 2 pins, 2 sites, symbol data is unique for each pin and site.
    //
    std::cout << std::endl << "=== Start of TestHsioDatasetSymbolInstr test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML allRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML allTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML allPins   = allRxPins + allTxPins;

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (allPins, SERDES_DCL_TO_DUT);
        }

        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        PinML serdesTxPins = allTxPins;
        PinML serdesRxPins = allRxPins;
        int numTxPins = serdesTxPins.GetNumPins();
        int numRxPins = serdesRxPins.GetNumPins();

        // =========================================================================
        // 64 Symbols    0:  0x02AA/0x0155   Loop 512   8192 + 48 Total      Segment 1: Len=16, Rpt 512
        //
        //              15:                  EndLoop
        //              16:                                                  Segment 2: Len=48
        //              63:  0x02AA/0x0155
        // 32 Symbols   64:  0x0283          Loop 31    512 Total            Segment 3: Len=16, Rpt 31
        //              65:  0x017C
        //
        //              79:                  EndLoop
        //              95:  0x017C                                          Segment 4: Len=52
        // 32 Symbols   96:  0x0133                     32 Total
        //
        //
        //             127:  0x0133
        // 64 Symbols  128:  0x0235/0x02CC              128 + 48 Total
        //
        //             132:                  Loop 8                          Segment 5: Len 16, Rpt 8
        //
        //             147:                  EndLoop
        //             148:                                                  Segment 6: Len=52
        //             191:
        // 64 Symbols  192:  0x01C1/0x0155              64 + 48 Total
        //
        //             200:                  Loop 4                          Segment 7: Len=16, Rpt 4
        //
        //             215:                  EndLoop
        //             216:                                                  Segment 8: Len=52
        //             255:
        // 64 Symbols  256:  0x02CC/0x01C1              64 + 48 Total
        //
        //             268:                  Loop 4                          Segment 9: Len=16, Rpt 4
        //
        //             283:                  EndLoop
        //             284:                                                  Segment 10: Len=36
        //             319:
        // 64 Symbols  320:  0x0155/0x0235   Loop 54    1728 + 32 Total      Segment 11: Len=32, Rpt 54
        //
        //             351:                  EndLoop
        //             353:                                                  Segment 12: Len= 32, Last Segment
        //             383:
        //
        // =========================================================================

        UnsignedS1D emptySymbolData;
        UnsignedS1D symbolData1      (192);  // 384 Total symbols
        UnsignedS1D symbolData2      (192);  // 384 Total symbols
        StringS1D   emptySymbolInstr (1, "");     // Todo:  Needs fixing.  Can't have an empty list
        StringS1D   symbolInstr      (384,"");
        StringS1D   sparseSymInstr   (12);
        StringS1D   rxSymbolInstr1        (8736,"");
        StringS1D   rxSparseSymbolInstr1  (3,"");
        UnsignedS1D expectedData1    (512);  // 1024 Total Symbols
        UnsignedS1D expectedData2    (512);  // 1024 Total Symbols

        defineTxSymbolData (symbolData1, symbolData2, 1);
        defineRxExpectData (expectedData1, expectedData2, 1);
#if 0
        printf ("\nsymbolData1 -> ");
        for (int j = 0; j < 192; j+=8) {
            printf ("\n%d:", j);
            for (int i = 0; i < 8; i++) {
                printf ("  0x%08x", symbolData1[i+j]);
            }
        }
        printf ("\n");
#endif
        // -----------------------------------
        symbolInstr[0]  = "Loop 512";   // 8192 symbols
        symbolInstr[15] = "EndLoop";
        sparseSymInstr[0] = "0: Loop 512";
        sparseSymInstr[1] = "15: EndLoop";
        // -----------------------------------
        symbolInstr[64]  = "Loop 31";   // 496 symbols              *** Loop 2 should fail Sync search but doesn't
        symbolInstr[79] = "EndLoop";
        sparseSymInstr[2] = "64: Loop 31";
        sparseSymInstr[3] = "79: EndLoop";
        // -----------------------------------
        // -----------------------------------
        symbolInstr[132] = "Loop 8";     // 128 symbols
        symbolInstr[147] = "EndLoop";
        sparseSymInstr[4] = "132: Loop 8";
        sparseSymInstr[5] = "147: EndLoop";
        // -----------------------------------
        symbolInstr[200] = "Loop 4";    // 64 symbols
        symbolInstr[215] = "EndLoop";
        sparseSymInstr[6] = "200: Loop 4";
        sparseSymInstr[7] = "215: EndLoop";
        // -----------------------------------
        symbolInstr[268] = "Loop 4";    // 64 symbols
        symbolInstr[283] = "EndLoop";
        sparseSymInstr[8] = "268: Loop 4";
        sparseSymInstr[9] = "283: EndLoop";
        // -----------------------------------
        symbolInstr[320] = "Loop 54";   // 1728 symbols
        symbolInstr[351] = "EndLoop";
        sparseSymInstr[10] = "320: Loop 54";
        sparseSymInstr[11] = "351: EndLoop";

        UnsignedS1D expectedFailData1 = expectedData1;
        expectedFailData1[98] = 0x01D101C1;   // Make one bit fail

        rxSymbolInstr1[0] = "TRACK ON";
        rxSparseSymbolInstr1[0] = "0: TRACK ON";
        rxSymbolInstr1[8192] = "TRACK ON, SYNC ON";
        rxSparseSymbolInstr1[1] = "8192: TRACK ON, SYNC ON";
        rxSymbolInstr1[8704] = "TRACK ON, SYNC OFF, MATCH1 ON";
        rxSparseSymbolInstr1[2] = "8704: TRACK ON, SYNC OFF, MATCH1 ON";

        std::cout << "Define Datasets ..." << std::endl;

        // Define Send Datasets
        DatasetStruct SramTxSymbols     ("Drive", "SRAM", "", "");
        DatasetStruct DramTxSymbols     ("Drive", "DRAM", "", "");
        SERDES.DefineDataset ("TxSymbols1Dram", serdesTxPins,   DramTxSymbols,     symbolData1, symbolInstr);
        SERDES.DefineDataset ("TxSymbols2Dram", serdesTxPins,   DramTxSymbols,     symbolData2, sparseSymInstr);
        SERDES.DefineDataset ("TxSymbols1Sram", serdesTxPins,   SramTxSymbols,     symbolData1, symbolInstr);
        SERDES.DefineDataset ("TxSymbols2Sram", serdesTxPins,   SramTxSymbols,     symbolData2, sparseSymInstr);

        DatasetStruct RxTrack    ("Mask",    "",     "", "COUNT 8192");
        DatasetStruct RxSync     ("Mask",    "",     "", "SYNC ON, COUNT 512");  // *** Count 48 should fail Sync search but doesn't
        DatasetStruct RxMatch    ("Mask",    "",     "", "MATCH1 ON, COUNT 32");
        DatasetStruct RxTSM      ("Mask",    "",     "", "COUNT 8736");  // Track, Sync, Match
        DatasetStruct RxDummy    ("Mask",    "",     "", "TRACK ON, COUNT 32");
        DatasetStruct RxCompare  ("Compare", "DRAM", "", "");
        SERDES.DefineDataset ("RxTrack",         serdesRxPins,     RxTrack);
        SERDES.DefineDataset ("RxSync",          serdesRxPins,     RxSync);
        SERDES.DefineDataset ("RxMatch",         serdesRxPins,     RxMatch);
        SERDES.DefineDataset ("RxDummy",         serdesRxPins,     RxDummy);
        SERDES.DefineDataset ("RxFullTSM",       serdesRxPins,     RxTSM,     emptySymbolData,   rxSymbolInstr1);
        SERDES.DefineDataset ("RxSparseTSM",     serdesRxPins,     RxTSM,     emptySymbolData,   rxSparseSymbolInstr1);
        SERDES.DefineDataset ("RxCompare1",      serdesRxPins,     RxCompare, expectedData1,     emptySymbolInstr);
        SERDES.DefineDataset ("RxCompare2",      serdesRxPins,     RxCompare, expectedData2,     emptySymbolInstr);
        SERDES.DefineDataset ("RxCompareFail1",  serdesRxPins,     RxCompare, expectedFailData1, emptySymbolInstr);

        // Datasets for Acquiring back to back in the same sequence.
        DatasetStruct DramRxMatchAcq1 ("Acquire", "DRAM", "", "COUNT 288, MATCH2 ON");
        DatasetStruct DramRxMatchAcq2 ("Acquire", "DRAM", "", "COUNT 736, MATCH3 ON");
        SERDES.DefineDataset ("Rx1DramMatchAcquire1", "SerdesRxLane1P",   DramRxMatchAcq1);
        SERDES.DefineDataset ("Rx2DramMatchAcquire1", "SerdesRxLane2P",   DramRxMatchAcq1);
        SERDES.DefineDataset ("Rx1DramMatchAcquire2", "SerdesRxLane1P",   DramRxMatchAcq2);
        SERDES.DefineDataset ("Rx2DramMatchAcquire2", "SerdesRxLane2P",   DramRxMatchAcq2);

        std::cout << "  Define Sequences..." << std::endl;
        SERDES.DefineSequence ("SerdesSendSeqDram1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqDram1", "TxSymbols1Dram");
        SERDES.EndSequence ("SerdesSendSeqDram1");

        SERDES.DefineSequence ("SerdesSendSeqDram2", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqDram2", "TxSymbols2Dram");
        SERDES.EndSequence ("SerdesSendSeqDram2");

        SERDES.DefineSequence ("SerdesSendSeqSram1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqSram1", "TxSymbols1Sram");
        SERDES.EndSequence ("SerdesSendSeqSram1");

        SERDES.DefineSequence ("SerdesSendSeqSram2", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqSram2", "TxSymbols2Sram");
        SERDES.EndSequence ("SerdesSendSeqSram2");

        SERDES.DefineSequence ("SerdesCaptureSeqCmp1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqCmp1", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
          SERDES.AddMatchWord ("SerdesCaptureSeqCmp1", serdesRxPins, "1000110101 1000110101 1000110101 1000110101", 2);
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxCompare1");
        SERDES.EndSequence ("SerdesCaptureSeqCmp1");

        SERDES.DefineSequence ("SerdesCaptureSeqCmp2", serdesRxPins, SERDES_DISPARITY_NONE, 10);
           SERDES.AddMatchWord ("SerdesCaptureSeqCmp2", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
           SERDES.AddMatchWord ("SerdesCaptureSeqCmp2", serdesRxPins, "1011001100 1011001100 1011001100 1011001100", 2);
           SERDES.AddDataset   ("SerdesCaptureSeqCmp2", "RxTrack");
           SERDES.AddDataset   ("SerdesCaptureSeqCmp2", "RxSync");
           SERDES.AddDataset   ("SerdesCaptureSeqCmp2", "RxMatch");
           SERDES.AddDataset   ("SerdesCaptureSeqCmp2", "RxCompare2");
         SERDES.EndSequence ("SerdesCaptureSeqCmp2");

         SERDES.DefineSequence ("SerdesCaptureSeqCmpFail1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
           SERDES.AddMatchWord ("SerdesCaptureSeqCmpFail1", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
           SERDES.AddMatchWord ("SerdesCaptureSeqCmpFail1", serdesRxPins, "1000110101 1000110101 1000110101 1000110101", 2);
           SERDES.AddDataset   ("SerdesCaptureSeqCmpFail1", "RxTrack");
           SERDES.AddDataset   ("SerdesCaptureSeqCmpFail1", "RxSync");
           SERDES.AddDataset   ("SerdesCaptureSeqCmpFail1", "RxMatch");
           SERDES.AddDataset   ("SerdesCaptureSeqCmpFail1", "RxCompareFail1");
         SERDES.EndSequence ("SerdesCaptureSeqCmpFail1");

         SERDES.DefineSequence ("SerdesCaptureSeqAcq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
           SERDES.AddMatchWord ("SerdesCaptureSeqAcq1", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
           SERDES.AddMatchWord ("SerdesCaptureSeqAcq1", serdesRxPins, "1000110101 1000110101 1000110101 1000110101", 2);
           SERDES.AddMatchWord ("SerdesCaptureSeqAcq1", serdesRxPins, "1011001100 1011001100 1011001100 1011001100", 3);
           SERDES.AddDataset   ("SerdesCaptureSeqAcq1", "RxTrack");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq1", "RxSync");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq1", "RxMatch");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq1", "Rx1DramMatchAcquire1");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq1", "Rx2DramMatchAcquire1");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq1", "Rx1DramMatchAcquire2");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq1", "Rx2DramMatchAcquire2");
         SERDES.EndSequence ("SerdesCaptureSeqAcq1");

         SERDES.DefineSequence ("SerdesCaptureSeqAcq2", serdesRxPins, SERDES_DISPARITY_NONE, 10);
           SERDES.AddMatchWord ("SerdesCaptureSeqAcq2", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
           SERDES.AddMatchWord ("SerdesCaptureSeqAcq2", serdesRxPins, "1011001100 1011001100 1011001100 1011001100", 2);
           SERDES.AddMatchWord ("SerdesCaptureSeqAcq2", serdesRxPins, "0111000001 0111000001 0111000001 0111000001", 3);
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxTrack");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxSync");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxMatch");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2");
         SERDES.EndSequence ("SerdesCaptureSeqAcq2");

         DatasetStruct DramRxAcqDebug ("Acquire", "DRAM", "", "COUNT 736");
         SERDES.DefineDataset ("Rx1DramAcquireDebug", "SerdesRxLane1P",   DramRxAcqDebug);
         SERDES.DefineDataset ("Rx2DramAcquireDebug", "SerdesRxLane2P",   DramRxAcqDebug);

         SERDES.DefineSequence ("SerdesCaptureSeqAcqTSM", serdesRxPins, SERDES_DISPARITY_NONE, 10);
           SERDES.AddMatchWord ("SerdesCaptureSeqAcqTSM", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
           SERDES.AddMatchWord ("SerdesCaptureSeqAcqTSM", serdesRxPins, "1000110101 1000110101 1000110101 1000110101", 2);
           SERDES.AddMatchWord ("SerdesCaptureSeqAcqTSM", serdesRxPins, "1011001100 1011001100 1011001100 1011001100", 3);
           SERDES.AddDataset   ("SerdesCaptureSeqAcqTSM", "RxFullTSM"); // Special Dataset with Track, Sync, Match
           SERDES.AddDataset   ("SerdesCaptureSeqAcqTSM", "Rx1DramMatchAcquire1");
           SERDES.AddDataset   ("SerdesCaptureSeqAcqTSM", "Rx2DramMatchAcquire1");
//           SERDES.AddDataset   ("SerdesCaptureSeqAcqTSM", "Rx1DramAcquireDebug");
//           SERDES.AddDataset   ("SerdesCaptureSeqAcqTSM", "Rx2DramAcquireDebug");
           SERDES.AddDataset   ("SerdesCaptureSeqAcqTSM", "Rx1DramMatchAcquire2");
           SERDES.AddDataset   ("SerdesCaptureSeqAcqTSM", "Rx2DramMatchAcquire2");
         SERDES.EndSequence ("SerdesCaptureSeqAcqTSM");

         RunTime.Breakpoint ("AfterDefine", "TestHsioDatasetSymbolInstr:  After Define Sequences");

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (allPins, "SysTrigBothRef");

        bool CaptureRunStatus;

        // Tx Source -> Dram, Rx Source -> Dram/Compare - Pass
        std::cout << "  Start Sequences 'SerdesSendSeqDram1', 'SerdesCaptureSeqCmp1' and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqDram1", TRUE);
        SERDES.Start ("SerdesCaptureSeqCmp1", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqDram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCmp1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCmp1");
        SERDES.Stop ("SerdesSendSeqDram1");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetSymbolInstr:  After Run");

        // Tx Source -> Dram, Rx Source -> Dram/Compare - Fail
        std::cout << "  Start Sequences 'SerdesSendSeqDram1', 'SerdesCaptureSeqCmpFail1' and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqDram1", TRUE);
        SERDES.Start ("SerdesCaptureSeqCmpFail1", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqDram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCmpFail1", "", TM_FAIL);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_COMPARE_FAILURES);
        SERDES.Stop ("SerdesCaptureSeqCmpFail1");
        SERDES.Stop ("SerdesSendSeqDram1");
        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetSymbolInstr:  After Run");

#if TEST_SETCOMPAREMODE
        RunTime.Breakpoint ("CmpMode", "TestHsioDatasetSymbolInstr:  Before setting compare mode");
        // Turn off one of the pins from failing
        std::cout << "    Test shutting off CMP mode for single pin ..." << std::endl;
        SERDES.SetCompareMode("SerdesRxLane2", SERDES_CMP_MODE_OFF);
        RunTime.Breakpoint ("CmpMode", "TestHsioDatasetSymbolInstr:  After setting compare mode");
//        SerdesCmpModeM1D cmpMode = SERDES.GetCompareMode(serdesRxPins);
//        std::cout << "      CMP Mode of pins -> " << cmpMode << std::endl;

        SERDES.Start ("SerdesSendSeqDram1", TRUE);
        SERDES.Start ("SerdesCaptureSeqCmpFail1", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqDram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCmpFail1", "", TM_FAIL);
        checkErrorCodeFromWait (testResults_, m_details, "SerdesRxLane1", SERDES_STATUS_COMPARE_FAILURES);
        checkErrorCodeFromWait (testResults_, m_details, "SerdesRxLane2", SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCmpFail1");
        SERDES.Stop ("SerdesSendSeqDram1");
        SERDES.SetCompareMode("SerdesRxLane2", SERDES_CMP_MODE_PATTERN);
        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetSymbolInstr:  After Run");

        std::cout << "    Turn on the one pin and shut off the other pin ..." << std::endl;
        SERDES.SetCompareMode("SerdesRxLane1", SERDES_CMP_MODE_OFF);
//        cmpMode = SERDES.GetCompareMode(serdesRxPins);
//        std::cout << "      CMP Mode of pins -> " << cmpMode << std::endl;
        SERDES.Start ("SerdesSendSeqDram1", TRUE);
        SERDES.Start ("SerdesCaptureSeqCmpFail1", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqDram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCmpFail1", "", TM_FAIL);
        checkErrorCodeFromWait (testResults_, m_details, "SerdesRxLane2", SERDES_STATUS_COMPARE_FAILURES);
        checkErrorCodeFromWait (testResults_, m_details, "SerdesRxLane1", SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCmpFail1");
        SERDES.Stop ("SerdesSendSeqDram1");
        SERDES.SetCompareMode("SerdesRxLane1", SERDES_CMP_MODE_PATTERN);
        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetSymbolInstr:  After Run");

        std::cout << "    Both pin should be back on ..." << std::endl;
//        cmpMode = SERDES.GetCompareMode(serdesRxPins);
//        std::cout << "      CMP Mode of pins -> " << cmpMode << std::endl;
        SERDES.Start ("SerdesSendSeqDram1", TRUE);
        SERDES.Start ("SerdesCaptureSeqCmpFail1", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqDram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCmpFail1", "", TM_FAIL);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_COMPARE_FAILURES);
        SERDES.Stop ("SerdesCaptureSeqCmpFail1");
        SERDES.Stop ("SerdesSendSeqDram1");
        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetSymbolInstr:  After Run");
#endif

        // Tx Source -> Dram, Rx Source -> Dram/Compare
        std::cout << "  Start Sequences 'SerdesSendSeqDram2', 'SerdesCaptureSeqCmp2' and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqDram2", TRUE);
        SERDES.Start ("SerdesCaptureSeqCmp2", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqDram2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCmp2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCmp2");
        SERDES.Stop ("SerdesSendSeqDram2");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetSymbolInstr:  After Run");

        // Tx Source -> Sram, Rx Source -> Dram/Compare
        std::cout << "  Start Sequences 'SerdesSendSeqSram1', 'SerdesCaptureSeqCmp1' and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqSram1", TRUE);
        SERDES.Start ("SerdesCaptureSeqCmp1", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqSram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCmp1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCmp1");
        SERDES.Stop ("SerdesSendSeqSram1");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetSymbolInstr:  After Run");

        // Tx Source -> Sram, Rx Source -> Dram/Compare
        std::cout << "  Start Sequences 'SerdesSendSeqSram2', 'SerdesCaptureSeqCmp2' and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqSram2", TRUE);
        SERDES.Start ("SerdesCaptureSeqCmp2", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqSram2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCmp2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCmp2");
        SERDES.Stop ("SerdesSendSeqSram2");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetSymbolInstr:  After Run");

        // Back to Back acquire.
        // Tx Source -> Sram, Rx Source -> Dram/Acquire
        std::cout << "  Start Sequences 'SerdesSendSeqSram1', 'SerdesCaptureSeqAcq1' and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqSram1", TRUE);
        SERDES.Start ("SerdesCaptureSeqAcq1", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqSram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqAcq1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqAcq1");
        SERDES.Stop ("SerdesSendSeqSram1");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetSymbolInstr:  After Run");

        if (CaptureRunStatus == false) {
            // std::cout << "  The sequence completed..." << std::endl;
            // The sequence ran to completion with no errors
            UnsignedS1D acqData1(144, 0xF0F0F0F0); // Presize and initialize to expect size and a known value.
            UnsignedS1D acqData2(368, 0xF0F0F0F0); // Presize and initialize to expect size and a known value.

            UnsignedS1D expData1(144, 0x02350235); // Presize and initialize to expect size and a known value.
            for (int i = 88; i < 144; i++) {
                expData1 [i] = 0x01C101C1;
            }
            UnsignedS1D expData2(368, 0x02CC02CC); // Presize and initialize to expect size and a known value.
            for (int j = 56; j < 368; j++) {
                expData2 [j] = 0x01550155;
            }

#if 0  // Dump the captured data
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq1", "Rx1DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq1", "Rx2DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq1", "Rx1DramMatchAcquire2", acqData2, expData2);
            DumpWaveformDataBuffer (acqData2, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq1", "Rx2DramMatchAcquire2", acqData2, expData2);
            DumpWaveformDataBuffer (acqData2, true);
#endif
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq1", "Rx1DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq1", "Rx2DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq1", "Rx1DramMatchAcquire2", expData2);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq1", "Rx2DramMatchAcquire2", expData2);

        }

        // Tx Source -> Sram, Rx Source -> Dram/Acquire
        std::cout << "  Start Sequences 'SerdesSendSeqSram2', 'SerdesCaptureSeqAcq2' and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqSram2", TRUE);
        SERDES.Start ("SerdesCaptureSeqAcq2", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqSram2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqAcq2", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqAcq2");
        SERDES.Stop ("SerdesSendSeqSram2");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetSymbolInstr:  After Run");

        if (CaptureRunStatus == false) {
            // std::cout << "  The sequence completed..." << std::endl;
            // The sequence ran to completion with no errors
            UnsignedS1D acqData1(144, 0xF0F0F0F0); // Presize and initialize to expect size and a known value.
            UnsignedS1D acqData2(368, 0xF0F0F0F0); // Presize and initialize to expect size and a known value.

            UnsignedS1D expData1(144, 0x02CC02CC); // Presize and initialize to expect size and a known value.
            for (int i = 88; i < 144; i++) {
                expData1 [i] = 0x01550155;
            }
            UnsignedS1D expData2(368, 0x01C101C1); // Presize and initialize to expect size and a known value.
            for (int j = 56; j < 368; j++) {
                expData2 [j] = 0x02350235;
            }

#if 0  // Dump the captured data
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2", acqData2, expData2);
            DumpWaveformDataBuffer (acqData2, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2", acqData2, expData2);
            DumpWaveformDataBuffer (acqData2, true);
#endif
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2", expData2);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2", expData2);

        }

        // Tx Source -> Sram, Rx Source -> Dram/Acquire
        std::cout << "  Start Sequences 'SerdesSendSeqSram1', 'SerdesCaptureSeqAcqTSM' and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqSram1", TRUE);
        SERDES.Start ("SerdesCaptureSeqAcqTSM", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqSram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqAcqTSM", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqAcqTSM");
        SERDES.Stop ("SerdesSendSeqSram1");

        RunTime.Breakpoint ("AfterRun", "TestHsioDatasetSymbolInstr:  After Run");

#if 0  // Dump the captured data
        if (CaptureRunStatus == false) {
            // std::cout << "  The sequence completed..." << std::endl;
            // The sequence ran to completion with no errors
            UnsignedM1D acqData1(144, 0xF0F0F0F0); // Presize and initialize to expect size and a known value.
            UnsignedM1D acqData2(368, 0xF0F0F0F0); // Presize and initialize to expect size and a known value.

            UnsignedM1D expData1(144, 0x02350235); // Presize and initialize to expect size and a known value.
            UnsignedM1D expData2(368, 0x02CC02CC); // Presize and initialize to expect size and a known value.

            SERDES.ReadWaveform ("SerdesCaptureSeqAcqTSM", "Rx1DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcqTSM", "Rx2DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
//            SERDES.ReadWaveform ("SerdesCaptureSeqAcqTSM", "Rx1DramAcquireDebug", acqData2, expData2);
//            DumpWaveformDataBuffer (acqData2, true);
//            SERDES.ReadWaveform ("SerdesCaptureSeqAcqTSM", "Rx2DramAcquireDebug", acqData2, expData2);
//            DumpWaveformDataBuffer (acqData2, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcqTSM", "Rx1DramMatchAcquire2", acqData2, expData2);
            DumpWaveformDataBuffer (acqData2, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcqTSM", "Rx2DramMatchAcquire2", acqData2, expData2);
            DumpWaveformDataBuffer (acqData2, true);
        }
#endif

#if 1
        if (CaptureRunStatus == false) {
            // std::cout << "  The sequence completed..." << std::endl;
            // The sequence ran to completion with no errors
            UnsignedS1D acqData1(144, 0xF0F0F0F0); // Presize and initialize to expect size and a known value.
            UnsignedS1D acqData2(368, 0xF0F0F0F0); // Presize and initialize to expect size and a known value.

            UnsignedS1D expData1(144, 0x02350235); // Presize and initialize to expect size and a known value.
            for (int i = 88; i < 144; i++) {
                expData1 [i] = 0x01C101C1;
            }
            UnsignedS1D expData2(368, 0x02CC02CC); // Presize and initialize to expect size and a known value.
            for (int j = 56; j < 368; j++) {
                expData2 [j] = 0x01550155;
            }

            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqTSM", "Rx1DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqTSM", "Rx2DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqTSM", "Rx1DramMatchAcquire2", expData2);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqTSM", "Rx2DramMatchAcquire2", expData2);
        }
#endif

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        std::cout << "Cleaning up ...." << std::endl;
        SERDES.DisconnectTrigger (allPins);
        SYS.DisconnectSyncRef("SysTrigBoth");
        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences ();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms ();
        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (allPins, SERDES_DCL_TO_DUT);
        }

        std::cout << "=== End of TestHsioDatasetSymbolInstr test ===" << std::endl;
        std::cout << std::endl;
}
#endif

#if TEST_BUILTINS_BURST
#define K28_5_TEST               1
#define ALLONE_ALLZERO_TEST      1
#define PRBS_TEST                1
#define PRBS_INV_TEST            1

TEST(TestHsioBuiltInsBurst)
{
    //
    // Describe what this test is doing

    std::cout << std::endl << "=== Start of TestHsioBuiltInsBurst test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML serdesAllPins = serdesRxPins + serdesTxPins;

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        RunTime.Breakpoint ("BeforeDefine", "TestHsioBuiltInsBurst: Before Define Sequences");

        DatasetStruct RxTrack_8k           ("Mask",    "",     "",           "COUNT 8192");
        DatasetStruct RxTrack_Inf          ("Mask",    "",     "",           "COUNT 32, RPT INF");
        DatasetStruct RxSync               ("Mask",    "",     "",           "COUNT 512, SYNC ON");
        DatasetStruct RxMatch              ("Mask",    "",     "",           "COUNT 2048, MATCH1 ON");
        DatasetStruct RxDummy              ("Mask",    "",     "",           "COUNT 32");
        DatasetStruct DramRxAcquire        ("Acquire", "DRAM", "",           "COUNT 1024");
        DatasetStruct DramRxAcquireMatch   ("Acquire", "DRAM", "",           "MATCH1 ON, COUNT 1024");
        DatasetStruct BiPrbs7RxComp        ("Compare", "",     "PRBS7",      "INIT 1, COUNT 2048");
        DatasetStruct BiPrbs15RxComp       ("Compare", "",     "PRBS15",     "INIT 1, COUNT 2048");
        DatasetStruct BiPrbs23RxComp       ("Compare", "",     "PRBS23",     "INIT 1, COUNT 2048");
        DatasetStruct BiPrbs31RxComp       ("Compare", "",     "PRBS31",     "INIT 1, COUNT 2048");
        DatasetStruct BiAllOneRxComp       ("Compare", "",     "ALL_ONE",    "INIT 1, COUNT 2048");
        DatasetStruct BiAllZeroRxComp      ("Compare", "",     "ALL_ZERO",   "INIT 1, COUNT 2048");
        DatasetStruct BiK28_5RxComp        ("Compare", "",     "K28_5",      "MATCH1 ON, COUNT 2048");  // Need to match to get the right polarity
        DatasetStruct BiToggleRxComp       ("Compare", "",     "TOGGLE",     "COUNT 2048");
        DatasetStruct BiPrbs7InvRxComp     ("Compare", "",     "PRBS7_INV",  "INIT 1, COUNT 2048");
        DatasetStruct BiPrbs15InvRxComp    ("Compare", "",     "PRBS15_INV", "INIT 1, COUNT 2048");
        DatasetStruct BiPrbs23InvRxComp    ("Compare", "",     "PRBS23_INV", "INIT 1, COUNT 2048");
        DatasetStruct BiPrbs31InvRxComp    ("Compare", "",     "PRBS31_INV", "INIT 1, COUNT 2048");

        SERDES.DefineDataset ("RxTrack_8k",               serdesRxPins,     RxTrack_8k);
        SERDES.DefineDataset ("RxTrack_Inf",              serdesRxPins,     RxTrack_Inf);
        SERDES.DefineDataset ("RxSync",                   serdesRxPins,     RxSync);
        SERDES.DefineDataset ("RxMatch",                  serdesRxPins,     RxMatch);
        SERDES.DefineDataset ("RxDummy",                  serdesRxPins,     RxDummy);
        SERDES.DefineDataset ("RxBiCompare_PRBS7_2k",     serdesRxPins,     BiPrbs7RxComp);
        SERDES.DefineDataset ("RxBiCompare_PRBS15_2k",    serdesRxPins,     BiPrbs15RxComp);
        SERDES.DefineDataset ("RxBiCompare_PRBS23_2k",    serdesRxPins,     BiPrbs23RxComp);
        SERDES.DefineDataset ("RxBiCompare_PRBS31_2k",    serdesRxPins,     BiPrbs31RxComp);
        SERDES.DefineDataset ("RxBiCompare_AllOne_2k",    serdesRxPins,     BiAllOneRxComp);
        SERDES.DefineDataset ("RxBiCompare_AllZero_2k",   serdesRxPins,     BiAllZeroRxComp);
        SERDES.DefineDataset ("RxBiCompare_K28_5_2k",     serdesRxPins,     BiK28_5RxComp);
        SERDES.DefineDataset ("RxBiCompare_Toggle_2k",    serdesRxPins,     BiToggleRxComp);
        SERDES.DefineDataset ("RxBiCompare_PRBS7Inv_2k",  serdesRxPins,     BiPrbs7InvRxComp);
        SERDES.DefineDataset ("RxBiCompare_PRBS15Inv_2k", serdesRxPins,     BiPrbs15InvRxComp);
        SERDES.DefineDataset ("RxBiCompare_PRBS23Inv_2k", serdesRxPins,     BiPrbs23InvRxComp);
        SERDES.DefineDataset ("RxBiCompare_PRBS31Inv_2k", serdesRxPins,     BiPrbs31InvRxComp);

        SERDES.DefineSequence ("SerdesCaptureSeqCompareToggle", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqCompareToggle", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareToggle", "RxBiCompare_Toggle_2k");
        SERDES.EndSequence ("SerdesCaptureSeqCompareToggle");

        SERDES.DefineSequence ("SerdesCaptureSeqCompareK28_5", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqCompareK28_5", serdesRxPins, "1010000011 0101111100 1010000011 0101111100", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqCompareK28_5", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareK28_5", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareK28_5", "RxBiCompare_K28_5_2k");
        SERDES.EndSequence ("SerdesCaptureSeqCompareK28_5");

        SERDES.DefineSequence ("SerdesCaptureSeqCompareOne", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqCompareOne", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareOne", "RxBiCompare_AllOne_2k");
        SERDES.EndSequence ("SerdesCaptureSeqCompareOne");

        SERDES.DefineSequence ("SerdesCaptureSeqCompareZero", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqCompareZero", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareZero", "RxBiCompare_AllZero_2k");
        SERDES.EndSequence ("SerdesCaptureSeqCompareZero");

        SERDES.DefineSequence ("SerdesCaptureSeqComparePrbs7", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs7", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs7", "RxBiCompare_PRBS7_2k");
        SERDES.EndSequence ("SerdesCaptureSeqComparePrbs7");

        SERDES.DefineSequence ("SerdesCaptureSeqComparePrbs15", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs15", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs15", "RxBiCompare_PRBS15_2k");
        SERDES.EndSequence ("SerdesCaptureSeqComparePrbs15");

        SERDES.DefineSequence ("SerdesCaptureSeqComparePrbs23", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs23", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs23", "RxBiCompare_PRBS23_2k");
        SERDES.EndSequence ("SerdesCaptureSeqComparePrbs23");

        SERDES.DefineSequence ("SerdesCaptureSeqComparePrbs31", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs31", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs31", "RxBiCompare_PRBS31_2k");
        SERDES.EndSequence ("SerdesCaptureSeqComparePrbs31");

        SERDES.DefineSequence ("SerdesCaptureSeqComparePrbs7Inv", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs7Inv", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs7Inv", "RxBiCompare_PRBS7Inv_2k");
        SERDES.EndSequence ("SerdesCaptureSeqComparePrbs7Inv");

        SERDES.DefineSequence ("SerdesCaptureSeqComparePrbs15Inv", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs15Inv", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs15Inv", "RxBiCompare_PRBS15Inv_2k");
        SERDES.EndSequence ("SerdesCaptureSeqComparePrbs15Inv");

        SERDES.DefineSequence ("SerdesCaptureSeqComparePrbs23Inv", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs23Inv", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs23Inv", "RxBiCompare_PRBS23Inv_2k");
        SERDES.EndSequence ("SerdesCaptureSeqComparePrbs23Inv");

        SERDES.DefineSequence ("SerdesCaptureSeqComparePrbs31Inv", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs31Inv", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePrbs31Inv", "RxBiCompare_PRBS31Inv_2k");
        SERDES.EndSequence ("SerdesCaptureSeqComparePrbs31Inv");

        SERDES.DefineDataset ("Rx1Acquire1",             "SerdesRxLane1P", DramRxAcquire);
        SERDES.DefineDataset ("Rx2Acquire1",             "SerdesRxLane2P", DramRxAcquire);
        SERDES.DefineSequence ("SerdesCaptureSeqAcquire", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqAcquire", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquire", "Rx1Acquire1");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquire", "Rx2Acquire1");
        SERDES.EndSequence ("SerdesCaptureSeqAcquire");

        SERDES.DefineSequence ("SerdesCaptureSeqAcquireTrig", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcquireTrig", serdesRxPins, "1010000011 0101111100 1010000011 0101111100", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireTrig", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireTrig", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireTrig", "RxMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireTrig", "RxTrack_Inf");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireTrig", "Rx1Acquire1");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireTrig", "Rx2Acquire1");
        SERDES.EndSequence ("SerdesCaptureSeqAcquireTrig");

        SERDES.DefineDataset ("Rx1AcquireMatch",             "SerdesRxLane1P", DramRxAcquire);
        SERDES.DefineDataset ("Rx2AcquireMatch",             "SerdesRxLane2P", DramRxAcquire);
        SERDES.DefineSequence ("SerdesCaptureSeqAcquireMatch", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcquireMatch", serdesRxPins, "1010000011 0101111100 1010000011 0101111100", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireMatch", "RxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireMatch", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireMatch", "RxMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireMatch", "Rx1AcquireMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireMatch", "Rx2AcquireMatch");
        SERDES.EndSequence ("SerdesCaptureSeqAcquireMatch");

        DatasetStruct BiToggleTx_8k      ("Drive", "", "TOGGLE",     "COUNT 8192");
        DatasetStruct BiAllOneTx_KA      ("Drive", "", "ALL_ONE",    "COUNT 32, RPT INF");
        DatasetStruct BiAllZeroTx_KA     ("Drive", "", "ALL_ZERO",   "COUNT 32, RPT INF");
        DatasetStruct BiPrbs7Tx_Inf      ("Drive", "", "PRBS7",      "COUNT 2048, INIT 1, RPT INF");
        DatasetStruct BiPrbs15Tx_Inf     ("Drive", "", "PRBS15",     "COUNT 2048, INIT 1, RPT INF");
        DatasetStruct BiPrbs23Tx_Inf     ("Drive", "", "PRBS23",     "COUNT 2048, INIT 1, RPT INF");
        DatasetStruct BiPrbs31Tx_Inf     ("Drive", "", "PRBS31",     "COUNT 2048, INIT 1, RPT INF");
        DatasetStruct BiPrbs7InvTx_Inf   ("Drive", "", "PRBS7_INV",  "COUNT 2048, INIT 1, RPT INF");
        DatasetStruct BiPrbs15InvTx_Inf  ("Drive", "", "PRBS15_INV", "COUNT 2048, INIT 1, RPT INF");
        DatasetStruct BiPrbs23InvTx_Inf  ("Drive", "", "PRBS23_INV", "COUNT 2048, INIT 1, RPT INF");
        DatasetStruct BiPrbs31InvTx_Inf  ("Drive", "", "PRBS31_INV", "COUNT 2048, INIT 1, RPT INF");
        DatasetStruct BiK28_5Tx_KA       ("Drive", "", "K28_5",      "COUNT 32, RPT INF");
        DatasetStruct BiPrbs7Tx_1_2k     ("Drive", "", "PRBS7",      "COUNT 2048, INIT 1");
        DatasetStruct BiPrbs7Tx_16_2k    ("Drive", "", "PRBS7",      "COUNT 2048, INIT 16");
        DatasetStruct BiPrbs7Tx_64_2k    ("Drive", "", "PRBS7",      "COUNT 2048, INIT 64");
        SERDES.DefineDataset ("TxBiToggle_8k",      serdesTxPins, BiToggleTx_8k);
        SERDES.DefineDataset ("TxBiAllOne_Ka",      serdesTxPins, BiAllOneTx_KA);
        SERDES.DefineDataset ("TxBiAllZero_Ka",     serdesTxPins, BiAllZeroTx_KA);
        SERDES.DefineDataset ("TxBiPrbs7_Inf",      serdesTxPins, BiPrbs7Tx_Inf);
        SERDES.DefineDataset ("TxBiPrbs15_Inf",     serdesTxPins, BiPrbs15Tx_Inf);
        SERDES.DefineDataset ("TxBiPrbs23_Inf",     serdesTxPins, BiPrbs23Tx_Inf);
        SERDES.DefineDataset ("TxBiPrbs31_Inf",     serdesTxPins, BiPrbs31Tx_Inf);
        SERDES.DefineDataset ("TxBiPrbs7Inv_Inf",   serdesTxPins, BiPrbs7InvTx_Inf);
        SERDES.DefineDataset ("TxBiPrbs15Inv_Inf",  serdesTxPins, BiPrbs15InvTx_Inf);
        SERDES.DefineDataset ("TxBiPrbs23Inv_Inf",  serdesTxPins, BiPrbs23InvTx_Inf);
        SERDES.DefineDataset ("TxBiPrbs31Inv_Inf",  serdesTxPins, BiPrbs31InvTx_Inf);
        SERDES.DefineDataset ("TxBiK28_5_Ka",       serdesTxPins, BiK28_5Tx_KA);
        SERDES.DefineDataset ("TxBiPrbs7_1_2k",     serdesTxPins, BiPrbs7Tx_1_2k);
        SERDES.DefineDataset ("TxBiPrbs7_16_2k",    serdesTxPins, BiPrbs7Tx_16_2k);
        SERDES.DefineDataset ("TxBiPrbs7_64_2k",    serdesTxPins, BiPrbs7Tx_64_2k);

        SERDES.DefineSequence ("SerdesSendSeqK28_5", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqK28_5", "TxBiK28_5_Ka");
          SERDES.AddDataset ("SerdesSendSeqK28_5", "TxBiToggle_8k");
        SERDES.EndSequence ("SerdesSendSeqK28_5");

        SERDES.DefineSequence ("SerdesSendSeqAoAz", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqAoAz", "TxBiAllOne_Ka");
          SERDES.AddDataset ("SerdesSendSeqAoAz", "TxBiAllZero_Ka");
          SERDES.AddDataset ("SerdesSendSeqAoAz", "TxBiToggle_8k");
        SERDES.EndSequence ("SerdesSendSeqAoAz");

        SERDES.DefineSequence ("SerdesSendSeqPrbs7", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqPrbs7", "TxBiPrbs7_Inf");
          SERDES.AddDataset ("SerdesSendSeqPrbs7", "TxBiToggle_8k");
        SERDES.EndSequence ("SerdesSendSeqPrbs7");

        SERDES.DefineSequence ("SerdesSendSeqPrbs15", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqPrbs15", "TxBiPrbs15_Inf");
          SERDES.AddDataset ("SerdesSendSeqPrbs15", "TxBiToggle_8k");
        SERDES.EndSequence ("SerdesSendSeqPrbs15");

        SERDES.DefineSequence ("SerdesSendSeqPrbs23", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqPrbs23", "TxBiPrbs23_Inf");
          SERDES.AddDataset ("SerdesSendSeqPrbs23", "TxBiToggle_8k");
        SERDES.EndSequence ("SerdesSendSeqPrbs23");

        SERDES.DefineSequence ("SerdesSendSeqPrbs31", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqPrbs31", "TxBiPrbs31_Inf");
          SERDES.AddDataset ("SerdesSendSeqPrbs31", "TxBiToggle_8k");
        SERDES.EndSequence ("SerdesSendSeqPrbs31");

        SERDES.DefineSequence ("SerdesSendSeqPrbs7Inv", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqPrbs7Inv", "TxBiPrbs7Inv_Inf");
          SERDES.AddDataset ("SerdesSendSeqPrbs7Inv", "TxBiToggle_8k");
        SERDES.EndSequence ("SerdesSendSeqPrbs7Inv");

        SERDES.DefineSequence ("SerdesSendSeqPrbs15Inv", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqPrbs15Inv", "TxBiPrbs15Inv_Inf");
          SERDES.AddDataset ("SerdesSendSeqPrbs15Inv", "TxBiToggle_8k");
        SERDES.EndSequence ("SerdesSendSeqPrbs15Inv");

        SERDES.DefineSequence ("SerdesSendSeqPrbs23Inv", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqPrbs23Inv", "TxBiPrbs23Inv_Inf");
          SERDES.AddDataset ("SerdesSendSeqPrbs23Inv", "TxBiToggle_8k");
        SERDES.EndSequence ("SerdesSendSeqPrbs23Inv");

        SERDES.DefineSequence ("SerdesSendSeqPrbs31Inv", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqPrbs31Inv", "TxBiPrbs31Inv_Inf");
          SERDES.AddDataset ("SerdesSendSeqPrbs31Inv", "TxBiToggle_8k");
        SERDES.EndSequence ("SerdesSendSeqPrbs31Inv");

        SERDES.DefineSequence ("SerdesSendSeqPrbs7_1_trig", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqPrbs7_1_trig", "TxBiK28_5_Ka");
          SERDES.AddDataset ("SerdesSendSeqPrbs7_1_trig", "TxBiPrbs7_1_2k");
        SERDES.EndSequence ("SerdesSendSeqPrbs7_1_trig");

        SERDES.DefineSequence ("SerdesSendSeqPrbs7_16_trig", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqPrbs7_16_trig", "TxBiK28_5_Ka");
          SERDES.AddDataset ("SerdesSendSeqPrbs7_16_trig", "TxBiPrbs7_16_2k");
        SERDES.EndSequence ("SerdesSendSeqPrbs7_16_trig");

        SERDES.DefineSequence ("SerdesSendSeqPrbs7_64_trig", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqPrbs7_64_trig", "TxBiK28_5_Ka");
          SERDES.AddDataset ("SerdesSendSeqPrbs7_64_trig", "TxBiPrbs7_64_2k");
        SERDES.EndSequence ("SerdesSendSeqPrbs7_64_trig");

        RunTime.Breakpoint ("AfterDefine", "TestHsioBuiltInsBurst: After Define Sequences");

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

        UnsignedM1D acqData1024 ((1024/2), 0);

#if K28_5_TEST
        //
        // Check K28_5
        //
        startSequenceAndWait (testResults_, m_details, "Start TX Source -> K28_5 in infinite repeat...", "SerdesSendSeqK28_5", FALSE, TM_TIMEOUT, serdesTxPins, SERDES_STATUS_INFINITE_REPEAT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Tx: K28_5");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Acquire (K28_5) ...", "SerdesCaptureSeqAcquireMatch", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Acquire");

        UnsignedM1D expDataK285 ((1024/2), 0x0283017C);
#if 0  // Dump the captured data
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquireMatch", "Rx1AcquireMatch", acqData1024, expDataK285);
        DumpWaveformDataBuffer (acqData1024, true);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquireMatch", "Rx2AcquireMatch", acqData1024, expDataK285);
        DumpWaveformDataBuffer (acqData1024, true);
#endif
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcquireMatch", "Rx1AcquireMatch", expDataK285);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcquireMatch", "Rx2AcquireMatch", expDataK285);

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Toggle...", "SerdesCaptureSeqCompareToggle", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Toggle");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare K28_5 ...", "SerdesCaptureSeqCompareK28_5", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare K28_5");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All One...", "SerdesCaptureSeqCompareOne", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All One");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All Zero...", "SerdesCaptureSeqCompareZero", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All Zero");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7...", "SerdesCaptureSeqComparePrbs7", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15...", "SerdesCaptureSeqComparePrbs15", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23...", "SerdesCaptureSeqComparePrbs23", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31...", "SerdesCaptureSeqComparePrbs31", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7 Invert...", "SerdesCaptureSeqComparePrbs7Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15 Invert...", "SerdesCaptureSeqComparePrbs15Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23 Invert...", "SerdesCaptureSeqComparePrbs23Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31 Invert...", "SerdesCaptureSeqComparePrbs31Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31 Invert");

        SERDES.Stop ("SerdesSendSeqK28_5");
#endif

#if ALLONE_ALLZERO_TEST
        std::cout << "Start TX Source -> TX transmitting All One ..." << std::endl;
        SERDES.Start ("SerdesSendSeqAoAz", TRUE);

        SYS.GenerateTrigger("SysTrigBoth");  // Tx should be All One in infinite repeat
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqAoAz", "", TM_TIMEOUT);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_INFINITE_REPEAT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Tx: All One in infinite repeat");

        //
        // Check ALL_ONES.
        //
        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Acquire (All Ones) ...", "SerdesCaptureSeqAcquire", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Acquire");

        UnsignedM1D expDataOnes ((1024/2), 0x03FF03FF);
#if 0  // Dump the captured data
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquire", "Rx1Acquire1", acqData1024, expDataOnes);
        DumpWaveformDataBuffer (acqData1024, true);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquire", "Rx2Acquire1", acqData1024, expDataOnes);
        DumpWaveformDataBuffer (acqData1024, true);
#endif
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcquire", "Rx1Acquire1", expDataOnes);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcquire", "Rx2Acquire1", expDataOnes);

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Toggle...", "SerdesCaptureSeqCompareToggle", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Toggle");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare K28_5 ...", "SerdesCaptureSeqCompareK28_5", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_SYNC_KEY_TIMEOUT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare K28_5");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All One...", "SerdesCaptureSeqCompareOne", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All One");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All Zero...", "SerdesCaptureSeqCompareZero", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All Zero");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7...", "SerdesCaptureSeqComparePrbs7", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15...", "SerdesCaptureSeqComparePrbs15", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23...", "SerdesCaptureSeqComparePrbs23", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31...", "SerdesCaptureSeqComparePrbs31", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7 Invert...", "SerdesCaptureSeqComparePrbs7Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15 Invert...", "SerdesCaptureSeqComparePrbs15Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23 Invert...", "SerdesCaptureSeqComparePrbs23Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31 Invert...", "SerdesCaptureSeqComparePrbs31Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31 Invert");

       //
        // Check ALL_ZERO
        //
        std::cout << "Generate trigger.  TX transmitting All Zero ..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");  // Tx should now be All Zero in infinite repeat
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqAoAz", "", TM_TIMEOUT);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_INFINITE_REPEAT);

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Acquire (All Zero) ...", "SerdesCaptureSeqAcquire", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Acquire");

        UnsignedM1D expDataZeros ((1024/2), 0x0);
#if 0  // Dump the captured data
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquire", "Rx1Acquire1", acqData1024, expDataZeros);
        DumpWaveformDataBuffer (acqData1024, true);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquire", "Rx2Acquire1", acqData1024, expDataZeros);
        DumpWaveformDataBuffer (acqData1024, true);
#endif
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcquire", "Rx1Acquire1", expDataZeros);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcquire", "Rx2Acquire1", expDataZeros);

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Toggle...", "SerdesCaptureSeqCompareToggle", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Toggle");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare K28_5 ...", "SerdesCaptureSeqCompareK28_5", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_SYNC_KEY_TIMEOUT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare K28_5");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All One...", "SerdesCaptureSeqCompareOne", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All One");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All Zero...", "SerdesCaptureSeqCompareZero", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All Zero");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7...", "SerdesCaptureSeqComparePrbs7", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15...", "SerdesCaptureSeqComparePrbs15", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23...", "SerdesCaptureSeqComparePrbs23", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31...", "SerdesCaptureSeqComparePrbs31", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7 Invert...", "SerdesCaptureSeqComparePrbs7Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15 Invert...", "SerdesCaptureSeqComparePrbs15Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23 Invert...", "SerdesCaptureSeqComparePrbs23Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31 Invert...", "SerdesCaptureSeqComparePrbs31Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31 Invert");

        SERDES.Stop ("SerdesSendSeqAoAz");

#endif // ALLONE_ALLZERO_TEST

#if PRBS_TEST
        //
        // Check PRBS7
        //
        startSequenceAndWait (testResults_, m_details, "Start TX Source -> Prbs7 in infinite repeat...", "SerdesSendSeqPrbs7", FALSE, TM_TIMEOUT, serdesTxPins, SERDES_STATUS_INFINITE_REPEAT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Tx: Prbs7");
#if 0  // Dump the captured data
        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Acquire (Prbs7) ...", "SerdesCaptureSeqAcquire", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Acquire");

        UnsignedM1D expDataPrbs7 ((1024/2), 0x03FF03FF);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquire", "Rx1Acquire1", acqData1024, expDataPrbs7);
        DumpWaveformDataBuffer (acqData1024, true);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquire", "Rx2Acquire1", acqData1024, expDataPrbs7);
        DumpWaveformDataBuffer (acqData1024, true);
#endif

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Toggle...", "SerdesCaptureSeqCompareToggle", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Toggle");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare K28_5 ...", "SerdesCaptureSeqCompareK28_5", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_MATCH_KEY_TIMEOUT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare K28_5");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All One...", "SerdesCaptureSeqCompareOne", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All One");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All Zero...", "SerdesCaptureSeqCompareZero", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All Zero");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7...", "SerdesCaptureSeqComparePrbs7", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15...", "SerdesCaptureSeqComparePrbs15", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23...", "SerdesCaptureSeqComparePrbs23", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31...", "SerdesCaptureSeqComparePrbs31", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7 Invert...", "SerdesCaptureSeqComparePrbs7Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15 Invert...", "SerdesCaptureSeqComparePrbs15Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23 Invert...", "SerdesCaptureSeqComparePrbs23Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31 Invert...", "SerdesCaptureSeqComparePrbs31Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31 Invert");

        SERDES.Stop ("SerdesSendSeqPrbs7");

        //
        // Check PRBS15
        //
        startSequenceAndWait (testResults_, m_details, "Start TX Source -> Prbs15 in infinite repeat...", "SerdesSendSeqPrbs15", FALSE, TM_TIMEOUT, serdesTxPins, SERDES_STATUS_INFINITE_REPEAT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Tx: Prbs15");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Toggle...", "SerdesCaptureSeqCompareToggle", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Toggle");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare K28_5 ...", "SerdesCaptureSeqCompareK28_5", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_MATCH_KEY_TIMEOUT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare K28_5");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All One...", "SerdesCaptureSeqCompareOne", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All One");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All Zero...", "SerdesCaptureSeqCompareZero", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All Zero");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7...", "SerdesCaptureSeqComparePrbs7", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15...", "SerdesCaptureSeqComparePrbs15", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23...", "SerdesCaptureSeqComparePrbs23", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31...", "SerdesCaptureSeqComparePrbs31", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7 Invert...", "SerdesCaptureSeqComparePrbs7Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15 Invert...", "SerdesCaptureSeqComparePrbs15Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23 Invert...", "SerdesCaptureSeqComparePrbs23Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31 Invert...", "SerdesCaptureSeqComparePrbs31Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31 Invert");

        SERDES.Stop ("SerdesSendSeqPrbs15");

        //
        // Check PRBS23
        //
        startSequenceAndWait (testResults_, m_details, "Start TX Source -> Prbs23 in infinite repeat...", "SerdesSendSeqPrbs23", FALSE, TM_TIMEOUT, serdesTxPins, SERDES_STATUS_INFINITE_REPEAT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Tx: Prbs23");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Toggle...", "SerdesCaptureSeqCompareToggle", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Toggle");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare K28_5 ...", "SerdesCaptureSeqCompareK28_5", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_MATCH_KEY_TIMEOUT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare K28_5");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All One...", "SerdesCaptureSeqCompareOne", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All One");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All Zero...", "SerdesCaptureSeqCompareZero", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All Zero");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7...", "SerdesCaptureSeqComparePrbs7", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15...", "SerdesCaptureSeqComparePrbs15", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23...", "SerdesCaptureSeqComparePrbs23", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31...", "SerdesCaptureSeqComparePrbs31", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7 Invert...", "SerdesCaptureSeqComparePrbs7Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15 Invert...", "SerdesCaptureSeqComparePrbs15Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23 Invert...", "SerdesCaptureSeqComparePrbs23Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31 Invert...", "SerdesCaptureSeqComparePrbs31Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31 Invert");

        SERDES.Stop ("SerdesSendSeqPrbs23");

        //
        // Check PRBS31
        //
        startSequenceAndWait (testResults_, m_details, "Start TX Source -> Prbs31 in infinite repeat...", "SerdesSendSeqPrbs31", FALSE, TM_TIMEOUT, serdesTxPins, SERDES_STATUS_INFINITE_REPEAT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Tx: Prbs31");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Toggle...", "SerdesCaptureSeqCompareToggle", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Toggle");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare K28_5 ...", "SerdesCaptureSeqCompareK28_5", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_MATCH_KEY_TIMEOUT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare K28_5");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All One...", "SerdesCaptureSeqCompareOne", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All One");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All Zero...", "SerdesCaptureSeqCompareZero", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All Zero");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7...", "SerdesCaptureSeqComparePrbs7", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15...", "SerdesCaptureSeqComparePrbs15", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23...", "SerdesCaptureSeqComparePrbs23", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31...", "SerdesCaptureSeqComparePrbs31", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7 Invert...", "SerdesCaptureSeqComparePrbs7Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15 Invert...", "SerdesCaptureSeqComparePrbs15Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23 Invert...", "SerdesCaptureSeqComparePrbs23Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31 Invert...", "SerdesCaptureSeqComparePrbs31Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31 Invert");

        SERDES.Stop ("SerdesSendSeqPrbs31");

        //
        // Test different Seed values - Seed value of 1
        //
        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendSeqPrbs7_1_trig', 'SerdesCaptureSeqAcquireTrig' - and wait for trigger...", serdesTxPins, "SerdesSendSeqPrbs7_1_trig", TRUE, serdesRxPins, "SerdesCaptureSeqAcquireTrig", TRUE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Acquire wait for trigger");
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqPrbs7_1_trig", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcquireTrig", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);

        // Generate the trigger to start the Acquire ...
        SYS.GenerateTrigger("SysTrigBoth");
        /*bool CaptureRunStatus =*/ waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcquireTrig", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);

        UnsignedM1D expData ((1024/2), 0x03FF03FF);
        UnsignedM1D acqDataSeed1 ((1024/2), 0x0);
        UnsignedM1D acqDataSeed2 ((1024/2), 0x0);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquireTrig", "Rx1Acquire1", acqDataSeed1, expData);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquireTrig", "Rx2Acquire1", acqDataSeed2, expData);

#if 0  // Dump the captured data
        DumpWaveformDataBuffer (acqDataSeed1, true);
        DumpWaveformDataBuffer (acqDataSeed2, true);
#endif

        //
        // Find the expected symbol for seed value of 1 immediately after the sync key
        //
        checkForSeedSymbol (testResults_, m_details, acqDataSeed1, 0x0283017C, 0x02180081, true);
        checkForSeedSymbol (testResults_, m_details, acqDataSeed2, 0x0283017C, 0x02180081, true);
        //
        // Make sure that the symbol for a seed value of 16 is not immediately after the sync key.
        //
        checkForSeedSymbol (testResults_, m_details, acqDataSeed1, 0x0283017C, 0x01430010, false);
        checkForSeedSymbol (testResults_, m_details, acqDataSeed2, 0x0283017C, 0x01430010, false);
        //
        // Make sure that the symbol for a seed value of 64 is not immediately after the sync key.
        //
        checkForSeedSymbol (testResults_, m_details, acqDataSeed1, 0x0283017C, 0x010C0040, false);
        checkForSeedSymbol (testResults_, m_details, acqDataSeed2, 0x0283017C, 0x010C0040, false);

        SERDES.Stop ("SerdesSendSeqPrbs7_1_trig");

        //
        // Test different Seed values - Seed value of 16
        //
        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendSeqPrbs7_16_trig', 'SerdesCaptureSeqAcquireTrig' - and wait for trigger...", serdesTxPins, "SerdesSendSeqPrbs7_16_trig", TRUE, serdesRxPins, "SerdesCaptureSeqAcquireTrig", TRUE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Acquire wait for trigger");
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqPrbs7_16_trig", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcquireTrig", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);

        // Generate the trigger to start the Acquire ...
        SYS.GenerateTrigger("SysTrigBoth");
        /*CaptureRunStatus =*/ waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcquireTrig", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);

        SERDES.ReadWaveform ("SerdesCaptureSeqAcquireTrig", "Rx1Acquire1", acqDataSeed1, expData);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquireTrig", "Rx2Acquire1", acqDataSeed2, expData);

#if 0  // Dump the captured data
        DumpWaveformDataBuffer (acqDataSeed1, true);
        DumpWaveformDataBuffer (acqDataSeed2, true);
#endif

        //
        // Find the expected symbol for seed value of 16 is immediately after the sync key
        //
        checkForSeedSymbol (testResults_, m_details, acqDataSeed1, 0x0283017C, 0x01430010, true);
        checkForSeedSymbol (testResults_, m_details, acqDataSeed2, 0x0283017C, 0x01430010, true);
        //
        // Make sure that the symbol for a seed value of 1 is not immediately after the sync key.
        //
        checkForSeedSymbol (testResults_, m_details, acqDataSeed1, 0x0283017C, 0x02180081, false);
        checkForSeedSymbol (testResults_, m_details, acqDataSeed2, 0x0283017C, 0x02180081, false);
        //
        // Make sure that the symbol for a seed value of 64 is not immediately after the sync key.
        //
        checkForSeedSymbol (testResults_, m_details, acqDataSeed1, 0x0283017C, 0x010C0040, false);
        checkForSeedSymbol (testResults_, m_details, acqDataSeed2, 0x0283017C, 0x010C0040, false);

        SERDES.Stop ("SerdesSendSeqPrbs7_16_trig");


        //
        // Test different Seed values - Seed value of 64
        //
        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendSeqPrbs7_64_trig', 'SerdesCaptureSeqAcquireTrig' - and wait for trigger...", serdesTxPins, "SerdesSendSeqPrbs7_64_trig", TRUE, serdesRxPins, "SerdesCaptureSeqAcquireTrig", TRUE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Acquire wait for trigger");
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqPrbs7_64_trig", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcquireTrig", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);

        // Generate the trigger to start the Acquire ...
        SYS.GenerateTrigger("SysTrigBoth");
        /*CaptureRunStatus =*/ waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcquireTrig", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);

        SERDES.ReadWaveform ("SerdesCaptureSeqAcquireTrig", "Rx1Acquire1", acqDataSeed1, expData);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquireTrig", "Rx2Acquire1", acqDataSeed2, expData);

#if 0  // Dump the captured data
        DumpWaveformDataBuffer (acqDataSeed1, true);
        DumpWaveformDataBuffer (acqDataSeed2, true);
#endif

        //
        // Find the expected symbol for seed value of 64 is immediately after the sync key
        //
        checkForSeedSymbol (testResults_, m_details, acqDataSeed1, 0x0283017C, 0x010C0040, true);
        checkForSeedSymbol (testResults_, m_details, acqDataSeed2, 0x0283017C, 0x010C0040, true);
        //
        // Make sure that the symbol for a seed value of 1 is not immediately after the sync key.
        //
        checkForSeedSymbol (testResults_, m_details, acqDataSeed1, 0x0283017C, 0x02180081, false);
        checkForSeedSymbol (testResults_, m_details, acqDataSeed2, 0x0283017C, 0x02180081, false);
        //
        // Make sure that the symbol for a seed value of 16 is not immediately after the sync key.
        //
        checkForSeedSymbol (testResults_, m_details, acqDataSeed1, 0x0283017C, 0x01430010, false);
        checkForSeedSymbol (testResults_, m_details, acqDataSeed2, 0x0283017C, 0x01430010, false);

        SERDES.Stop ("SerdesSendSeqPrbs7_64_trig");

#endif // PRBS_TEST

#if PRBS_INV_TEST
        //
        // Check PRBS7_INV
        //
        startSequenceAndWait (testResults_, m_details, "Start TX Source -> Prbs7 Invert in infinite repeat...", "SerdesSendSeqPrbs7Inv", FALSE, TM_TIMEOUT, serdesTxPins, SERDES_STATUS_INFINITE_REPEAT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Tx: Prbs7 Invert");
#if 0  // Dump the captured data
        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Acquire (Prbs7 Invert) ...", "SerdesCaptureSeqAcquire", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Acquire");

        UnsignedM1D expDataPrbs7 ((1024/2), 0x03FF03FF);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquire", "Rx1Acquire1", acqData1024, expDataPrbs7);
        DumpWaveformDataBuffer (acqData1024, true);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquire", "Rx2Acquire1", acqData1024, expDataPrbs7);
        DumpWaveformDataBuffer (acqData1024, true);
#endif

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Toggle...", "SerdesCaptureSeqCompareToggle", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Toggle");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare K28_5 ...", "SerdesCaptureSeqCompareK28_5", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_MATCH_KEY_TIMEOUT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare K28_5");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All One...", "SerdesCaptureSeqCompareOne", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All One");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All Zero...", "SerdesCaptureSeqCompareZero", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All Zero");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7...", "SerdesCaptureSeqComparePrbs7", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15...", "SerdesCaptureSeqComparePrbs15", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23...", "SerdesCaptureSeqComparePrbs23", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31...", "SerdesCaptureSeqComparePrbs31", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7 Invert...", "SerdesCaptureSeqComparePrbs7Inv", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15 Invert...", "SerdesCaptureSeqComparePrbs15Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23 Invert...", "SerdesCaptureSeqComparePrbs23Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31 Invert...", "SerdesCaptureSeqComparePrbs31Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31 Invert");

        SERDES.Stop ("SerdesSendSeqPrbs7Inv");

        //
        // Check PRBS15_INV
        //
        startSequenceAndWait (testResults_, m_details, "Start TX Source -> Prbs15 Invert in infinite repeat...", "SerdesSendSeqPrbs15Inv", FALSE, TM_TIMEOUT, serdesTxPins, SERDES_STATUS_INFINITE_REPEAT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Tx: Prbs15 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Toggle...", "SerdesCaptureSeqCompareToggle", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Toggle");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare K28_5 ...", "SerdesCaptureSeqCompareK28_5", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_MATCH_KEY_TIMEOUT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare K28_5");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All One...", "SerdesCaptureSeqCompareOne", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All One");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All Zero...", "SerdesCaptureSeqCompareZero", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All Zero");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7...", "SerdesCaptureSeqComparePrbs7", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15...", "SerdesCaptureSeqComparePrbs15", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23...", "SerdesCaptureSeqComparePrbs23", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31...", "SerdesCaptureSeqComparePrbs31", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7 Invert...", "SerdesCaptureSeqComparePrbs7Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15 Invert...", "SerdesCaptureSeqComparePrbs15Inv", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23 Invert...", "SerdesCaptureSeqComparePrbs23Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31 Invert...", "SerdesCaptureSeqComparePrbs31Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31 Invert");

        SERDES.Stop ("SerdesSendSeqPrbs15Inv");

        //
        // Check PRBS23_INV
        //
        startSequenceAndWait (testResults_, m_details, "Start TX Source -> Prbs23 Invert in infinite repeat...", "SerdesSendSeqPrbs23Inv", FALSE, TM_TIMEOUT, serdesTxPins, SERDES_STATUS_INFINITE_REPEAT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Tx: Prbs23 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Toggle...", "SerdesCaptureSeqCompareToggle", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Toggle");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare K28_5 ...", "SerdesCaptureSeqCompareK28_5", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_MATCH_KEY_TIMEOUT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare K28_5");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All One...", "SerdesCaptureSeqCompareOne", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All One");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All Zero...", "SerdesCaptureSeqCompareZero", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All Zero");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7...", "SerdesCaptureSeqComparePrbs7", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15...", "SerdesCaptureSeqComparePrbs15", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23...", "SerdesCaptureSeqComparePrbs23", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31...", "SerdesCaptureSeqComparePrbs31", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7 Invert...", "SerdesCaptureSeqComparePrbs7Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15 Invert...", "SerdesCaptureSeqComparePrbs15Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23 Invert...", "SerdesCaptureSeqComparePrbs23Inv", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31 Invert...", "SerdesCaptureSeqComparePrbs31Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31 Invert");

        SERDES.Stop ("SerdesSendSeqPrbs23Inv");

        //
        // Check PRBS31_INV
        //
        startSequenceAndWait (testResults_, m_details, "Start TX Source -> Prbs31 Invert in infinite repeat...", "SerdesSendSeqPrbs31Inv", FALSE, TM_TIMEOUT, serdesTxPins, SERDES_STATUS_INFINITE_REPEAT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Tx: Prbs31 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Toggle...", "SerdesCaptureSeqCompareToggle", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Toggle");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare K28_5 ...", "SerdesCaptureSeqCompareK28_5", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_MATCH_KEY_TIMEOUT);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare K28_5");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All One...", "SerdesCaptureSeqCompareOne", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All One");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare All Zero...", "SerdesCaptureSeqCompareZero", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare All Zero");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7...", "SerdesCaptureSeqComparePrbs7", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15...", "SerdesCaptureSeqComparePrbs15", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23...", "SerdesCaptureSeqComparePrbs23", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31...", "SerdesCaptureSeqComparePrbs31", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs7 Invert...", "SerdesCaptureSeqComparePrbs7Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs7 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs15 Invert...", "SerdesCaptureSeqComparePrbs15Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs15 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs23 Invert...", "SerdesCaptureSeqComparePrbs23Inv", FALSE, TM_FAIL, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs23 Invert");

        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Compare Prbs31 Invert...", "SerdesCaptureSeqComparePrbs31Inv", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Compare Prbs31 Invert");

        SERDES.Stop ("SerdesSendSeqPrbs31Inv");

#endif // PRBS_INV_TEST

        std::cout << "Cleaning up ...." << std::endl;
        SERDES.DisconnectTrigger (serdesAllPins);
        SYS.DisconnectSyncRef("SysTrigBoth");

        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences ();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms ();
        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        std::cout << "=== End of TestHsioBuiltInsBurst test ===" << std::endl;
        std::cout << std::endl;
}
#endif // TEST_BUILTINS_BURST

#if ENABLE_TEST_SPR142394
TEST(TestHsioSPR142394)
{
    //
    // Define Datasets for 2 pins, 2 sites, symbol data is unique for each pin and site.
    //
    std::cout << std::endl << "=== Start of TestHsioSPR142394 test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML allRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML allTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML allPins   = allRxPins + allTxPins;

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (allPins, SERDES_DCL_TO_DUT);
        }

        {
            // Force the reprogramming of HSIO Timing (even if same setup as previous test), as the previous test
            // does number of negative tests, which could result in tracking being change for RX lanes and will result in RX underflow or overflow errors.
            resetHsioTimingSetup(true);
            // dumpLapisRegisters ("----------- TestHsioSPR142394: After Timing Setup ---------------");

            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        PinML serdesTxPins = allTxPins;
        PinML serdesRxPins = allRxPins;
        int numTxPins = serdesTxPins.GetNumPins();
        int numRxPins = serdesRxPins.GetNumPins();

        // ========================== Tx Pattern ===================================
        // 9240 Symbols       0:  0x02AA
        //                           "
        //                 8239:  0x02AA
        // 32 Symbols      8240:  0x0283
        //                 8241:  0x017C
        //                           "
        //                 8271:  0x017C
        // 32 Symbols      8272:  0x0133
        //                           "
        //                 8303:  0x0133
        // 16 Symbols      8304:  0x0515             Loop 2 Times
        //                           "
        //                 8319:  0x0515
        // 176 Symbols     8320:  0x0235
        //                           "
        //                 8495:  0x0235
        // 112 Symbols     8496:  0x01C1
        //                           "
        //                 8607:  0x01C1
        // 112 Symbols     8608:  0x02CC
        //                           "
        //                 8719:  0x02CC
        // 1754 Symbols    8720:  0x0155
        //                           "
        //                10463:  0x0155             End Loop
        //
        // =========================================================================

        UnsignedS1D emptySymbolData;
        StringS1D   emptySymbolInstr  (1, "");     // Todo:  Needs fixing.  Can't have an empty list
        UnsignedS1D symbolData1       (5232, 0x02AA02AA);  // 10464 Total symbols
        StringS1D   sparseSymInstr    (4, "");
        StringS1D   sparseRxSymInstr  (2, "");

        //                                    0 to 8239: 0x02AA02AA
        //                                      Training - 8240 symbols
        // -----------------------------------
        for (int i = 4120; i < 4136; i++) {  // 8240 - 8271              8240: Loop 31 times
                symbolData1[i] = 0x0283017C; // Sync key - 512 symbols   8255: EndLoop
        }
        // -----------------------------------
        for (int i = 4136; i < 4152; i++) {  // 8272 - 8303
                symbolData1[i] = 0x01330133; // Match1 - 32 symbols
        }
        // -----------------------------------
        for (int i = 4152; i < 4160; i++) {  // 8304 - 8319               8304: Loop 5 times
                symbolData1[i] = 0x05150515; // 16 symbols = 8 Memory location
        }                                    //
        // -----------------------------------
        for (int i = 4160; i < 4248; i++) {  // 8320 - 8495               8320:               ---8320----
                symbolData1[i] = 0x02350235; // Match2 - 128 + 48 symbols = 88 Memory location    |
        }                                    //                                                   |
        // -----------------------------------                                                    |
        for (int i = 4248; i < 4304; i++) {  // 8496 - 8607                                      400 Symbols
            symbolData1[i] = 0x01C101C1;     // 64 + 48 symbols = 56 Memory location              |
        }                                    //                                                   |
        // -----------------------------------                                                    |
        for (int i = 4304; i < 4360; i++) {  // 8608 - 8719                                       |
            symbolData1[i] = 0x02CC02CC;     // 64 + 48 symbols = 56 Memory location              |
        }                                    //                                                   |
        // -----------------------------------                                                    |
        for (int i = 4360; i < 5232; i++) {  // 8720 - 10463              8975: EndLoop       ---8704----
            symbolData1[i] = 0x01550155;     // 1712 + 32 symbols
        }
//        defineRxExpectData (expectData1, expectData2, 1);

        // -----------------------------------
        sparseSymInstr[0] = "8240: Loop 31";
        sparseSymInstr[1] = "8255: EndLoop";
        sparseSymInstr[2] = "8304: Loop 5";
        sparseSymInstr[3] = "8975: EndLoop";

        sparseRxSymInstr[0] = "0: MATCH2 ON, Loop 3";
        sparseRxSymInstr[1] = "399: EndLoop";

        // Define Datasets used for all sequence tests
        DatasetStruct RxTrack    ("Mask",    "",     "", "TRACK ON, COUNT 8192");
        DatasetStruct RxSync     ("Mask",    "",     "", "TRACK ON, SYNC ON, COUNT 512");
        DatasetStruct RxMatch    ("Mask",    "",     "", "TRACK ON, MATCH1 ON, COUNT 32");
        DatasetStruct RxDummy    ("Mask",    "",     "", "TRACK ON, COUNT 32");
        SERDES.DefineDataset ("RxTrack",         serdesRxPins,     RxTrack);
        SERDES.DefineDataset ("RxSync",          serdesRxPins,     RxSync);
        SERDES.DefineDataset ("RxMatch",         serdesRxPins,     RxMatch);
        SERDES.DefineDataset ("RxDummy",         serdesRxPins,     RxDummy);

        std::cout << "  Define Sequences..." << std::endl;
        DatasetStruct DramTxSymbols     ("Drive", "DRAM", "", "");
        SERDES.DefineDataset ("TxSymbols1Dram",       serdesTxPins,   DramTxSymbols,     symbolData1,       sparseSymInstr);

        SERDES.DefineSequence ("SerdesSendSeqDram1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqDram1", "TxSymbols1Dram");
        SERDES.EndSequence ("SerdesSendSeqDram1");

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (allPins, "SysTrigBothRef");

        bool CaptureRunStatus;


#define DUMP_CAPTURED_DATA                    0
#define CHECK_CAPTURED_DATA                   1
#define TEST_ACQ_MATCH_RPT                    1
#define TEST_MULTI_ACQ_MATCH_SEGMENTS         1
#define TEST_CMP_MATCH_RPT                    1
#define TEST_CMP_MATCH_MULTI_SEGMENTS         1
#define TEST_SMALL_MULTI_ACQ_MATCH_SEGMENTS   1

#if TEST_ACQ_MATCH_RPT
        //
        // Single acquire match segment repeated multiple times
        //
        DatasetStruct DramRxMatchAcqRpt3    ("Acquire", "DRAM", "", "TRACK ON, COUNT 400, MATCH2 ON, RPT 3");
        SERDES.DefineDataset ("Rx1DramMatchAcquireRpt3",    "SerdesRxLane1P",   DramRxMatchAcqRpt3);
        SERDES.DefineDataset ("Rx2DramMatchAcquireRpt3",    "SerdesRxLane2P",   DramRxMatchAcqRpt3);

        SERDES.DefineSequence ("SerdesCaptureSeqAcq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcq1", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcq1", serdesRxPins, "1000110101 1000110101 1000110101 1000110101", 2);
          SERDES.AddDataset   ("SerdesCaptureSeqAcq1", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq1", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq1", "RxMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq1", "Rx1DramMatchAcquireRpt3");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq1", "Rx2DramMatchAcquireRpt3");
        SERDES.EndSequence ("SerdesCaptureSeqAcq1");

        // Back to Back acquire.
        // Tx Source -> Dram, Rx Source -> Dram/Acquire
        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendSeqDram1', 'SerdesCaptureSeqAcq1' - Acquire/Match/Rpt 3 - and wait for trigger...", serdesTxPins, "SerdesSendSeqDram1", TRUE, serdesRxPins, "SerdesCaptureSeqAcq1", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqDram1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcq1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqAcq1");
        SERDES.Stop ("SerdesSendSeqDram1");

        RunTime.Breakpoint ("AfterRun", "TestHsioSPR142394:  After Run");

        if (CaptureRunStatus == false) {
            // std::cout << "  The sequence completed..." << std::endl;
            // The sequence ran to completion with no errors
            int rptValue = 3;
            int segCount = 400 / 2;
            UnsignedM1D acqData1(segCount * rptValue, 0xF0F0F0F0); // Presize to COUNT 400 times Repeat.
            UnsignedM1D expData1(segCount * rptValue, 0x02350235); // Presize to COUNT 400 times Repeat.
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                for (int rpt = 0; rpt < rptValue; rpt++) {
                    for (int i = (88 + (segCount * rpt)); i < (144 + (segCount * rpt)); i++) {
                        expData1[site_iter.GetValue ()][i] = 0x01C101C1;
                    }
                    for (int i = (144 + (segCount * rpt)); i < (200 + (segCount * rpt)); i++) {
                        expData1[site_iter.GetValue ()][i] = 0x02CC02CC;
                    }
                }
            }

#if DUMP_CAPTURED_DATA  // Dump the captured data
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq1", "Rx1DramMatchAcquireRpt3", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq1", "Rx2DramMatchAcquireRpt3", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
#endif
#if CHECK_CAPTURED_DATA
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq1", "Rx1DramMatchAcquireRpt3", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq1", "Rx2DramMatchAcquireRpt3", expData1);
#endif
        }
        SERDES.DeleteSequence ("SerdesCaptureSeqAcq1");
        SERDES.DeleteWaveform ("Rx1DramMatchAcquireRpt3");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquireRpt3");

#endif // TEST_ACQ_MATCH_RPT

#if TEST_MULTI_ACQ_MATCH_SEGMENTS
        //
        // Multiple acquire match segments.
        //
        DatasetStruct DramRxMatchAcq1       ("Acquire", "DRAM", "", "TRACK ON, COUNT 400, MATCH2 ON");
        SERDES.DefineDataset ("Rx1DramMatchAcquire1",       "SerdesRxLane1P",   DramRxMatchAcq1);
        SERDES.DefineDataset ("Rx2DramMatchAcquire1",       "SerdesRxLane2P",   DramRxMatchAcq1);
        SERDES.DefineDataset ("Rx1DramMatchAcquire2",       "SerdesRxLane1P",   DramRxMatchAcq1);
        SERDES.DefineDataset ("Rx2DramMatchAcquire2",       "SerdesRxLane2P",   DramRxMatchAcq1);

        SERDES.DefineSequence ("SerdesCaptureSeqAcq2", serdesRxPins, SERDES_DISPARITY_NONE, 10);
           SERDES.AddMatchWord ("SerdesCaptureSeqAcq2", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
           SERDES.AddMatchWord ("SerdesCaptureSeqAcq2", serdesRxPins, "1000110101 1000110101 1000110101 1000110101", 2);
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxTrack");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxSync");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxMatch");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2");
           SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2");
         SERDES.EndSequence ("SerdesCaptureSeqAcq2");

        // Tx Source -> Dram, Rx Source -> Dram/Acquire
        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendSeqDram1', 'SerdesCaptureSeqAcq2' - 2 separate Acquire/Match segments  - and wait for trigger...", serdesTxPins, "SerdesSendSeqDram1", TRUE, serdesRxPins, "SerdesCaptureSeqAcq2", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqDram1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcq2", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqAcq2");
        SERDES.Stop ("SerdesSendSeqDram1");

        RunTime.Breakpoint ("AfterRun", "TestHsioSPR142394:  After Run");

        if (CaptureRunStatus == false) {
            // std::cout << "  The sequence completed..." << std::endl;
            // The sequence ran to completion with no errors
            UnsignedM1D acqData1((400 / 2), 0xF0F0F0F0); // Presize to COUNT 400 symbols
            UnsignedM1D acqData2((400 / 2), 0xF0F0F0F0); // Presize to COUNT 400 symbols
            UnsignedM1D expData1((400 / 2), 0x02350235); // Presize to COUNT 400 symbols
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                for (int i = 88; i < 144; i++) {
                    expData1[site_iter.GetValue ()][i] = 0x01C101C1;
                }
                for (int i = 144; i < 200; i++) {
                    expData1[site_iter.GetValue ()][i] = 0x02CC02CC;
                }
            }

#if DUMP_CAPTURED_DATA  // Dump the captured data
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2", acqData2, expData1);
            DumpWaveformDataBuffer (acqData2, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2", acqData2, expData1);
            DumpWaveformDataBuffer (acqData2, true);
#endif
#if CHECK_CAPTURED_DATA
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2", expData1);
#endif
        }
        SERDES.DeleteSequence ("SerdesCaptureSeqAcq2");
        SERDES.DeleteWaveform ("Rx1DramMatchAcquire1");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquire1");
        SERDES.DeleteWaveform ("Rx1DramMatchAcquire2");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquire2");

#endif // TEST_ACQ_MATCH_MULTI_SEGMENTS


#if TEST_CMP_MATCH_RPT
        //
        // Single compare match segment repeated multiple times
        //
        UnsignedS1D cmpData((400 / 2), 0x02350235); // Presize to COUNT 400.
        for (int i = 88; i < 144; i++) {
            cmpData[i] = 0x01C101C1;
        }
        for (int i = 144; i < 200; i++) {
            cmpData[i] = 0x02CC02CC;
        }

        DatasetStruct DramRxMatchCmpRpt3    ("Compare", "DRAM", "", "TRACK ON, MATCH2 ON, RPT 3");
        SERDES.DefineDataset ("RxDramMatchCompareRpt3",    serdesRxPins,   DramRxMatchCmpRpt3, cmpData, emptySymbolInstr);

        SERDES.DefineSequence ("SerdesCaptureSeqCmp1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqCmp1", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
          SERDES.AddMatchWord ("SerdesCaptureSeqCmp1", serdesRxPins, "1000110101 1000110101 1000110101 1000110101", 2);
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxDramMatchCompareRpt3");
        SERDES.EndSequence ("SerdesCaptureSeqCmp1");

        // Tx Source -> Dram, Rx Source -> Dram/Compare
        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendSeqDram1', 'SerdesCaptureSeqCmp1' - Compare/Match/Rpt 3 Pass- and wait for trigger...", serdesTxPins, "SerdesSendSeqDram1", TRUE, serdesRxPins, "SerdesCaptureSeqCmp1", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqDram1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqCmp1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCmp1");
        SERDES.Stop ("SerdesSendSeqDram1");

        RunTime.Breakpoint ("AfterRun", "TestHsioSPR142394:  After Run");

        SERDES.DeleteSequence ("SerdesCaptureSeqCmp1");
        SERDES.DeleteWaveform ("RxDramMatchCompareRpt3");
#if 1
        // Now make the compare fail
        cmpData[131] = 0x01C001C1;

        SERDES.DefineDataset ("RxDramMatchCompareRpt3",    serdesRxPins,   DramRxMatchCmpRpt3, cmpData, emptySymbolInstr);

        SERDES.DefineSequence ("SerdesCaptureSeqCmp1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqCmp1", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
          SERDES.AddMatchWord ("SerdesCaptureSeqCmp1", serdesRxPins, "1000110101 1000110101 1000110101 1000110101", 2);
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxDramMatchCompareRpt3");
        SERDES.EndSequence ("SerdesCaptureSeqCmp1");

        // Tx Source -> Dram, Rx Source -> Dram/Compare
        std::cout << "  Start Sequences 'SerdesSendSeqDram1', 'SerdesCaptureSeqCmp1' - Compare/Match/Rpt 3 Fail- and wait for trigger..." << std::endl;
        SERDES.Start ("SerdesSendSeqDram1", TRUE);
        SERDES.Start ("SerdesCaptureSeqCmp1", TRUE);
        checkAlarms (testResults_, m_details, allPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("SysTrigBoth");
        checkWaitStatus (testResults_, m_details, "SerdesSendSeqDram1", "", TM_PASS);
        checkErrorCodeFromWait (testResults_, m_details, allTxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCmp1", "", TM_FAIL);
        checkErrorCodeFromWait (testResults_, m_details, allRxPins, SERDES_STATUS_COMPARE_FAILURES);
        SERDES.Stop ("SerdesCaptureSeqCmp1");
        SERDES.Stop ("SerdesSendSeqDram1");

        RunTime.Breakpoint ("AfterRun", "TestHsioSPR142394:  After Run");

        // Put the data back
        cmpData[131] = 0x01C101C1;

        SERDES.DeleteSequence ("SerdesCaptureSeqCmp1");
        SERDES.DeleteWaveform ("RxDramMatchCompareRpt3");

#endif // Make it fail

#endif // TEST_CMP_MATCH_RPT


#if TEST_CMP_MATCH_MULTI_SEGMENTS
        //
        // Multiple Compare/Match segments
        //
        DatasetStruct DramRxMatchCmp    ("Compare", "DRAM", "", "TRACK ON, MATCH2 ON");
        SERDES.DefineDataset ("RxDramMatchCompare",    serdesRxPins,   DramRxMatchCmp, cmpData, emptySymbolInstr);

        SERDES.DefineSequence ("SerdesCaptureSeqCmp1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqCmp1", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
          SERDES.AddMatchWord ("SerdesCaptureSeqCmp1", serdesRxPins, "1000110101 1000110101 1000110101 1000110101", 2);
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxDramMatchCompare");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxDramMatchCompare");
        SERDES.EndSequence ("SerdesCaptureSeqCmp1");

        // Back to Back compare.
        // Tx Source -> Dram, Rx Source -> Dram/Compare

        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendSeqDram1', 'SerdesCaptureSeqCmp1' - 2 separate Compare/Match segments Pass- and wait for trigger...", serdesTxPins, "SerdesSendSeqDram1", TRUE, serdesRxPins, "SerdesCaptureSeqCmp1", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqDram1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqCmp1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCmp1");
        SERDES.Stop ("SerdesSendSeqDram1");

        RunTime.Breakpoint ("AfterRun", "TestHsioSPR142394:  After Run");

        SERDES.DeleteSequence ("SerdesCaptureSeqCmp1");
        SERDES.DeleteWaveform ("RxDramMatchCompare");
#if 1
        // Now make the compare fail
        cmpData[131] = 0x01C001C1;

        SERDES.DefineDataset ("RxDramMatchCompare",    serdesRxPins,   DramRxMatchCmp, cmpData, emptySymbolInstr);

        SERDES.DefineSequence ("SerdesCaptureSeqCmp1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqCmp1", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
          SERDES.AddMatchWord ("SerdesCaptureSeqCmp1", serdesRxPins, "1000110101 1000110101 1000110101 1000110101", 2);
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxDramMatchCompare");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp1", "RxDramMatchCompare");
        SERDES.EndSequence ("SerdesCaptureSeqCmp1");

        // Tx Source -> Dram, Rx Source -> Dram/Compare
        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendSeqDram1', 'SerdesCaptureSeqCmp1' - 2 separate Compare/Match segments Fail- and wait for trigger...", serdesTxPins, "SerdesSendSeqDram1", TRUE, serdesRxPins, "SerdesCaptureSeqCmp1", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqDram1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqCmp1", TM_FAIL, SERDES_STATUS_COMPARE_FAILURES);
        SERDES.Stop ("SerdesCaptureSeqCmp1");
        SERDES.Stop ("SerdesSendSeqDram1");

        RunTime.Breakpoint ("AfterRun", "TestHsioSPR142394:  After Run");

        // Put the data back
        cmpData[131] = 0x01C101C1;

        SERDES.DeleteSequence ("SerdesCaptureSeqCmp1");
        SERDES.DeleteWaveform ("RxDramMatchCompare");

#endif // Make it fail.

#endif // TEST_CMP_MATCH_MULTI_SEGMENTS

#if TEST_SMALL_MULTI_ACQ_MATCH_SEGMENTS
        //
        // Multiple acquire match segments whose segment length is not on a 16 symbol boundry.
        //   Catches a read burst bug setting the beginning address on a 4 symbol boundry.
        //
        UnsignedS1D symbolData2 (5232, 0x02AA02AA); // 10464 Total symbols
        //                                    0 to 8239: 0x02AA02AA
        //                                      Training - 8240 symbols
        // -----------------------------------
        for (int i = 4120; i < 4136; i++) { // 8240 - 8271              8240: Loop 31 times
            symbolData2[i] = 0x0283017C; // Sync key - 512 symbols   8255: EndLoop
        }
        // -----------------------------------
        for (int i = 4136; i < 4152; i++) { // 8272 - 8303
            symbolData2[i] = 0x01330133; // Match1 - 32 symbols
        }
        // -----------------------------------
        for (int i = 4152; i < 4160; i++) { // 8304 - 8319               8304: Loop 5 times
            symbolData2[i] = 0x01150115; // 16 symbols = 8 Memory location
        } //
        // -----------------------------------
        for (int i = 4160; i < 4248; i++) { // 8320 - 8495               8320:               ---8320----
            symbolData2[i] = 0x02350235; //                                                   |
        } //                                                   |
        symbolData2[4160] = 0x01150115; //          128 + 48 symbols = 88 Memory location    |
        symbolData2[4161] = 0x02340156; // Match2                                            |
        symbolData2[4162] = 0x000F0000; //                                                   |
        symbolData2[4163] = 0x00080007; //                                                   |
        symbolData2[4164] = 0x000E0001; //                                                   |
        symbolData2[4165] = 0x00090006; //                                                   |
        symbolData2[4166] = 0x000D0002; //                                                   |
        symbolData2[4167] = 0x000A0005; //                                                   |
        symbolData2[4168] = 0x000C0003; //                                                   |
        symbolData2[4169] = 0x000B0004; //                                                   |
        symbolData2[4170] = 0x0004000B; //                                                   |
        symbolData2[4171] = 0x0003000C; //                                                   |
        symbolData2[4172] = 0x0005000A; //                                                   |
        symbolData2[4173] = 0x0002000D; //                                                   |
        symbolData2[4174] = 0x00060009; //                                                   |
        symbolData2[4175] = 0x0001000E; //                                                   |
        symbolData2[4176] = 0x00070008; //                                                   |
        symbolData2[4177] = 0x0000000F; //                                                   |
        symbolData2[4178] = 0x01560234; //                                                   |
        // -----------------------------------                                                    |
        for (int i = 4248; i < 4304; i++) { // 8496 - 8607                                      400 Symbols
            symbolData2[i] = 0x01C101C1; // 64 + 48 symbols = 56 Memory location              |
        } //                                                   |
        // -----------------------------------                                                    |
        for (int i = 4304; i < 4360; i++) { // 8608 - 8719                                       |
            symbolData2[i] = 0x02CC02CC; // 64 + 48 symbols = 56 Memory location              |
        } //                                                   |
        // -----------------------------------                                                    |
        for (int i = 4360; i < 5232; i++) { // 8720 - 10463              8975: EndLoop       ---8704----
            symbolData2[i] = 0x01550155; // 1712 + 32 symbols
        }
        // -----------------------------------
        //sparseSymInstr[0] = "8240: Loop 31";
        //sparseSymInstr[1] = "8255: EndLoop";
        //sparseSymInstr[2] = "8304: Loop 5";
        //sparseSymInstr[3] = "8975: EndLoop";

        SERDES.DefineDataset ("TxSymbols2Dram", serdesTxPins, DramTxSymbols, symbolData2, sparseSymInstr);
        SERDES.DefineSequence ("SerdesSendSeqDram2", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqDram2", "TxSymbols2Dram");
        SERDES.EndSequence ("SerdesSendSeqDram2");

        DatasetStruct DramRxMatchAcqSmall ("Acquire", "DRAM", "", "TRACK ON, COUNT 36, MATCH2 ON");
        SERDES.DefineDataset ("Rx1DramMatchAcquire1",       "SerdesRxLane1P",   DramRxMatchAcqSmall);
        SERDES.DefineDataset ("Rx2DramMatchAcquire1",       "SerdesRxLane2P",   DramRxMatchAcqSmall);
        SERDES.DefineDataset ("Rx1DramMatchAcquire2",       "SerdesRxLane1P",   DramRxMatchAcqSmall);
        SERDES.DefineDataset ("Rx2DramMatchAcquire2",       "SerdesRxLane2P",   DramRxMatchAcqSmall);
        SERDES.DefineDataset ("Rx1DramMatchAcquire3",       "SerdesRxLane1P",   DramRxMatchAcqSmall);
        SERDES.DefineDataset ("Rx2DramMatchAcquire3",       "SerdesRxLane2P",   DramRxMatchAcqSmall);
        SERDES.DefineDataset ("Rx1DramMatchAcquire4",       "SerdesRxLane1P",   DramRxMatchAcqSmall);
        SERDES.DefineDataset ("Rx2DramMatchAcquire4",       "SerdesRxLane2P",   DramRxMatchAcqSmall);

        SERDES.DefineSequence ("SerdesCaptureSeqAcq2", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcq2", serdesRxPins, "0100110011 0100110011 0100110011 0100110011", 1);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcq2", serdesRxPins, "1000110100 0101010110", 2);
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire3");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire3");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire4");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire4");
        SERDES.EndSequence ("SerdesCaptureSeqAcq2");

        // Tx Source -> Dram, Rx Source -> Dram/Acquire
        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendSeqDram2', 'SerdesCaptureSeqAcq2' - 4 separate 36 symbol Acquire/Match segments  - and wait for trigger...", serdesTxPins, "SerdesSendSeqDram2", TRUE, serdesRxPins, "SerdesCaptureSeqAcq2", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqDram2", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcq2", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqAcq2");
        SERDES.Stop ("SerdesSendSeqDram2");

        RunTime.Breakpoint ("AfterRun", "TestHsioSPR142394:  After Run");

        if (CaptureRunStatus == false) {
            // std::cout << "  The sequence completed..." << std::endl;
            // The sequence ran to completion with no errors
            UnsignedM1D acqData1((36 / 2), 0xF0F0F0F0); // Presize to COUNT 36 symbols
            UnsignedM1D acqData2((36 / 2), 0xF0F0F0F0); // Presize to COUNT 36 symbols
            UnsignedM1D acqData3((36 / 2), 0xF0F0F0F0); // Presize to COUNT 36 symbols
            UnsignedM1D acqData4((36 / 2), 0xF0F0F0F0); // Presize to COUNT 36 symbols
            UnsignedM1D expData1((36 / 2), 0); // Presize to COUNT 36 symbols
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                expData1[site_iter.GetValue ()][0] = 0x02340156;
                expData1[site_iter.GetValue ()][1] = 0x000F0000;
                expData1[site_iter.GetValue ()][2] = 0x00080007;
                expData1[site_iter.GetValue ()][3] = 0x000E0001;
                expData1[site_iter.GetValue ()][4] = 0x00090006;
                expData1[site_iter.GetValue ()][5] = 0x000D0002;
                expData1[site_iter.GetValue ()][6] = 0x000A0005;
                expData1[site_iter.GetValue ()][7] = 0x000C0003;
                expData1[site_iter.GetValue ()][8] = 0x000B0004;
                expData1[site_iter.GetValue ()][9] = 0x0004000B;
                expData1[site_iter.GetValue ()][10] = 0x0003000C;
                expData1[site_iter.GetValue ()][11] = 0x0005000A;
                expData1[site_iter.GetValue ()][12] = 0x0002000D;
                expData1[site_iter.GetValue ()][13] = 0x00060009;
                expData1[site_iter.GetValue ()][14] = 0x0001000E;
                expData1[site_iter.GetValue ()][15] = 0x00070008;
                expData1[site_iter.GetValue ()][16] = 0x0000000F;
                expData1[site_iter.GetValue ()][17] = 0x01560234;
            }
#if 0  // Dump the captured data
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2", acqData2, expData1);
            DumpWaveformDataBuffer (acqData2, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2", acqData2, expData1);
            DumpWaveformDataBuffer (acqData2, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire3", acqData3, expData1);
            DumpWaveformDataBuffer (acqData2, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire3", acqData3, expData1);
            DumpWaveformDataBuffer (acqData2, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire4", acqData4, expData1);
            DumpWaveformDataBuffer (acqData2, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire4", acqData4, expData1);
            DumpWaveformDataBuffer (acqData2, true);
#endif
#if 1
            // std::cout << "--------- TestHsioSPR142394: 1st time reading and comparing -----------" << std::endl;
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire3", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire3", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire4", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire4", expData1);

            // std::cout << "--------- TestHsioSPR142394: 2nd time reading and comparing -----------" << std::endl;
            // checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1", expData1);
            // checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1", expData1);
            // checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2", expData1);
            // checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2", expData1);
            // checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire3", expData1);
            // checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire3", expData1);
            // checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire4", expData1);
            // checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire4", expData1);
#endif
        }
        SERDES.DeleteSequence ("SerdesCaptureSeqAcq2");
        SERDES.DeleteWaveform ("Rx1DramMatchAcquire1");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquire1");
        SERDES.DeleteWaveform ("Rx1DramMatchAcquire2");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquire2");
        SERDES.DeleteWaveform ("Rx1DramMatchAcquire3");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquire3");
        SERDES.DeleteWaveform ("Rx1DramMatchAcquire4");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquire4");

#endif // TEST_SMALL_MULTI_ACQ_MATCH_SEGMENTS

        std::cout << "Cleaning up ...." << std::endl;
        SERDES.DisconnectTrigger (allPins);
        SYS.DisconnectSyncRef ("SysTrigBoth");
        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences ();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms ();
        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (allPins, SERDES_DCL_TO_DUT);
        }

        std::cout << "=== End of TestHsioSPR142394 test ===" << std::endl;
        std::cout << std::endl;
}
#endif

#if TEST_SUBRATE_BURST
#define TEST_TX_SUBRATE         1
#define TEST_RX_SUBRATE         1
#define TEST_DATASET_RPT_INF_KA 1

TEST(TestHsioSubRateBurst)
{
    //
    // SUBRATE Test
    // 1.  Test the Sub rate control for the Tx.  Run the Rx and capture the data
    //     as the Tx switches sub rates.
    //
    // 2.  Once the Tx sub rate is known to work, use the Tx switching sub rate and
    //     match it to the Rx switching sub rates.
    //
    // Infinite repeat/Keep alive Test
    //   Set up the Tx to have multiple segments that are in infinite repeat, and
    //   follow with the Rx using infinite repeats.  Trigger both Rx and Tx indivdually
    //   to move to the next segments.
    //
    std::cout << std::endl << "=== Start of TestHsioSubRateBurst test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML serdesAllPins = serdesRxPins + serdesTxPins;

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        FloatS tVal = 5.0e-3;
        SERDES.SetTimeout (tVal);

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        // ---------------------------
        // TX Source -> Bi, RX Source -> Dram Compare
        // ---------------------------

        bool CaptureRunStatus;
        UnsignedS1D Toggle_10_1k   ((1024 * 1) / 2, 0x02AA02AA);

        StringS1D AllRxSymbolInstr (1, "");  // Empty

        DatasetStruct RxTrack    ("Mask",    "",     "", "TRACK ON, COUNT 8192");
        DatasetStruct RxSync     ("Mask",    "",     "", "TRACK ON, SYNC ON, COUNT 512");
        DatasetStruct RxMatch    ("Mask",    "",     "", "TRACK ON, MATCH1 ON, COUNT 32");
        DatasetStruct RxDummy    ("Mask",    "",     "", "TRACK ON, COUNT 32");
        SERDES.DefineDataset ("RxTrack",         serdesRxPins,     RxTrack);
        SERDES.DefineDataset ("RxSync",          serdesRxPins,     RxSync);
        SERDES.DefineDataset ("RxMatch",         serdesRxPins,     RxMatch);
        SERDES.DefineDataset ("RxDummy",         serdesRxPins,     RxDummy);

#if TEST_TX_SUBRATE

        DatasetStruct DramRxMatchAcq1      ("Acquire", "DRAM", "",       "TRACK ON, MATCH1 ON, COUNT 1536");

        SERDES.DefineDataset ("Rx1DramMatchAcquire1",       "SerdesRxLane1P",   DramRxMatchAcq1);
        SERDES.DefineDataset ("Rx2DramMatchAcquire1",       "SerdesRxLane2P",   DramRxMatchAcq1);

        SERDES.DefineSequence ("SerdesCaptureSeqAcqDramSubChange", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcqDramSubChange", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "Rx1DramMatchAcquire1");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "Rx2DramMatchAcquire1");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "RxDummy");
        SERDES.EndSequence ("SerdesCaptureSeqAcqDramSubChange");

        DatasetStruct BiToggle_10_8k   ("Drive", "", "TOGGLE", "COUNT 8192");
        DatasetStruct BiToggle_10      ("Drive", "", "TOGGLE", "COUNT 512");
        DatasetStruct BiK28_5          ("Drive", "", "K28_5",  "COUNT 512");
        DatasetStruct BiK28_5_sub2     ("Drive", "", "K28_5",  "COUNT 512, SUB 2");
        DatasetStruct BiToggle_sub2    ("Drive", "", "TOGGLE", "COUNT 256, SUB 2");
        SERDES.DefineDataset ("SerdesTxBiToggle_8k",      serdesTxPins, BiToggle_10_8k);
        SERDES.DefineDataset ("SerdesTxBiToggle",         serdesTxPins, BiToggle_10);
        SERDES.DefineDataset ("SerdesTxBiK28_5",          serdesTxPins, BiK28_5);
        SERDES.DefineDataset ("SerdesTxBiK28_5_Sub2",     serdesTxPins, BiK28_5_sub2);
        SERDES.DefineDataset ("SerdesTxBiToggle_Sub2",    serdesTxPins, BiToggle_sub2);

        SERDES.DefineSequence ("SerdesSendSeqBi", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_8k");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiK28_5");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_Sub2");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle");
        SERDES.EndSequence ("SerdesSendSeqBi");

        RunTime.Breakpoint ("AfterDefine", "TestHsioSubRateBurst: After Define Sequences");

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

        startSequence (testResults_, m_details, "Start TX Source -> Bi Change Subrate, RX Source -> Dram Acquire ...", serdesTxPins, "SerdesSendSeqBi", TRUE, serdesRxPins, "SerdesCaptureSeqAcqDramSubChange", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqBi", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcqDramSubChange", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqAcqDramSubChange");
        SERDES.Stop ("SerdesSendSeqBi");
        RunTime.Breakpoint ("AfterRun", "TestHsioSubRateBurst: After Run ");

        if (CaptureRunStatus == false) {
            // std::cout << "  The sequence completed..." << std::endl;
            // The sequence ran to completion with no errors
            UnsignedM1D acqData1((1536 / 2), 0xF0F0F0F0); // Presize to COUNT
            UnsignedM1D expData1((1536 / 2), 0x02AA02AA); // Presize to COUNT
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                for (int i = 256; i < 512; i++) {
                    expData1[site_iter.GetValue ()][i] = 0x033300CC;
                }
            }

#if 0  // Dump the captured data
            SERDES.ReadWaveform ("SerdesCaptureSeqAcqDramSubChange", "Rx1DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcqDramSubChange", "Rx2DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
#endif
#if 1
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqDramSubChange", "Rx1DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqDramSubChange", "Rx2DramMatchAcquire1", expData1);
#endif
        }
        SERDES.DeleteAllSequences();
        SERDES.DeleteWaveform ("Rx1DramMatchAcquire1");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquire1");


#endif // TEST_RX_SUBRATE

#if TEST_RX_SUBRATE

        // Redefining my Tx Sequence
        SERDES.DefineSequence ("SerdesSendSeqBi", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_8k");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiK28_5");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiK28_5_Sub2");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_Sub2");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiK28_5");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle");
        SERDES.EndSequence ("SerdesSendSeqBi");

        DatasetStruct RxSyncSub2         ("Mask",    "",     "",  "TRACK ON, SYNC ON, COUNT 512, SUB 2");
        DatasetStruct DramRxMatchAcq     ("Acquire", "DRAM", "",  "TRACK ON, MATCH1 ON, COUNT 256");
        DatasetStruct DramRxMatchAcqSub2 ("Acquire", "DRAM", "",  "TRACK ON, MATCH1 ON, COUNT 128, SUB 2");
        SERDES.DefineDataset ("RxSyncSub2",             serdesRxPins,      RxSyncSub2);
        SERDES.DefineDataset ("Rx1DramMatchAcquire1",       "SerdesRxLane1P",   DramRxMatchAcq);
        SERDES.DefineDataset ("Rx2DramMatchAcquire1",       "SerdesRxLane2P",   DramRxMatchAcq);
        SERDES.DefineDataset ("Rx1DramMatchAcquireSub2",    "SerdesRxLane1P",   DramRxMatchAcqSub2);
        SERDES.DefineDataset ("Rx2DramMatchAcquireSub2",    "SerdesRxLane2P",   DramRxMatchAcqSub2);
        SERDES.DefineDataset ("Rx1DramMatchAcquire3",       "SerdesRxLane1P",   DramRxMatchAcq);
        SERDES.DefineDataset ("Rx2DramMatchAcquire3",       "SerdesRxLane2P",   DramRxMatchAcq);

        SERDES.DefineSequence ("SerdesCaptureSeqAcqDramSubChange", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcqDramSubChange", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcqDramSubChange", serdesRxPins, "0000000000 0000000000 0000000000 0000000000", 2);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcqDramSubChange", serdesRxPins, "1111111111 1111111111 1111111111 1111111111", 3);
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "Rx1DramMatchAcquire1");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "Rx2DramMatchAcquire1");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "RxSyncSub2");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "Rx1DramMatchAcquireSub2");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "Rx2DramMatchAcquireSub2");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "Rx1DramMatchAcquire3");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "Rx2DramMatchAcquire3");
          SERDES.AddDataset   ("SerdesCaptureSeqAcqDramSubChange", "RxDummy");
        SERDES.EndSequence ("SerdesCaptureSeqAcqDramSubChange");

        RunTime.Breakpoint ("AfterDefine", "TestHsioSubRateBurst: After Define Sequences");

        startSequence (testResults_, m_details, "Start TX Source -> Bi Change Subrate, RX Source -> Dram Acquire Change Subrate ...", serdesTxPins, "SerdesSendSeqBi", TRUE, serdesRxPins, "SerdesCaptureSeqAcqDramSubChange", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqBi", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcqDramSubChange", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqAcqDramSubChange");
        SERDES.Stop ("SerdesSendSeqBi");
        RunTime.Breakpoint ("AfterRun", "TestHsioSubRateBurst: After Run ");

        if (CaptureRunStatus == false) {
            // std::cout << "  The sequence completed..." << std::endl;
            // The sequence ran to completion with no errors
            UnsignedM1D acqData1((256 / 2), 0xF0F0F0F0); // Presize to COUNT
            UnsignedM1D acqData2((128 / 2), 0xF0F0F0F0); // Presize to COUNT
            UnsignedM1D acqData3((256 / 2), 0xF0F0F0F0); // Presize to COUNT
            UnsignedM1D expData1((256 / 2), 0x02AA02AA); // Presize to COUNT
            UnsignedM1D expData2((128 / 2), 0x02AA02AA); // Presize to COUNT

#if 0  // Dump the captured data
            SERDES.ReadWaveform ("SerdesCaptureSeqAcqDramSubChange", "Rx1DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcqDramSubChange", "Rx2DramMatchAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcqDramSubChange", "Rx1DramMatchAcquireSub2", acqData2, expData1);
            DumpWaveformDataBuffer (acqData2, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcqDramSubChange", "Rx2DramMatchAcquireSub2", acqData2, expData1);
            DumpWaveformDataBuffer (acqData2, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcqDramSubChange", "Rx1DramMatchAcquire3", acqData3, expData1);
            DumpWaveformDataBuffer (acqData3, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcqDramSubChange", "Rx2DramMatchAcquire3", acqData3, expData1);
            DumpWaveformDataBuffer (acqData3, true);
#endif
#if 1
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqDramSubChange", "Rx1DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqDramSubChange", "Rx2DramMatchAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqDramSubChange", "Rx1DramMatchAcquireSub2", expData2);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqDramSubChange", "Rx2DramMatchAcquireSub2", expData2);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqDramSubChange", "Rx1DramMatchAcquire3", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqDramSubChange", "Rx2DramMatchAcquire3", expData1);
#endif
        }
#endif // TEST_RX_SUBRATE

        SERDES.DisconnectTrigger (serdesAllPins);
        SYS.DisconnectSyncRef("SysTrigBoth");

        SERDES.DeleteAllSequences();
        SERDES.DeleteWaveform ("RxSyncSub2");
        SERDES.DeleteWaveform ("Rx1DramMatchAcquire1");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquire1");
        SERDES.DeleteWaveform ("Rx1DramMatchAcquireSub2");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquireSub2");
        SERDES.DeleteWaveform ("Rx1DramMatchAcquire3");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquire3");

        std::cout << "=== End of TestHsioSubRateBurst test ===" << std::endl;
        std::cout << std::endl;



#if TEST_DATASET_RPT_INF_KA
        std::cout << std::endl << "=== Start of TestHsioInfiniteRptAndKeepAliveBurst test ===" << std::endl;

        DatasetStruct BiToggle_8k      ("Drive", "", "TOGGLE", "COUNT 8192");
        DatasetStruct BiToggle_inf     ("Drive", "", "TOGGLE", "COUNT 64, RPT INF");
        DatasetStruct BiK28_5_inf      ("Drive", "", "K28_5",  "COUNT 64, RPT INF");
        DatasetStruct BiToggle_sub2_ka ("Drive", "", "TOGGLE", "COUNT 256, SUB 2, KA");
        SERDES.DefineDataset ("SerdesTxTrain",            serdesTxPins, BiToggle_8k);
        SERDES.DefineDataset ("SerdesTxK28_5Inf",         serdesTxPins, BiK28_5_inf);
        SERDES.DefineDataset ("SerdesTxToggleInf",        serdesTxPins, BiToggle_inf);
        SERDES.DefineDataset ("SerdesTxToggleSub2_Ka",    serdesTxPins, BiToggle_sub2_ka);

        SERDES.DefineSequence ("SerdesSendSeqBi", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxTrain");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxK28_5Inf");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxToggleInf");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxToggleSub2_Ka");
        SERDES.EndSequence ("SerdesSendSeqBi");


        DatasetStruct RxDummy_inf     ("Mask",    "",     "", "TRACK ON, COUNT 32, RPT INF");
        DatasetStruct RxMatchAcq1     ("Acquire", "DRAM", "", "TRACK ON, COUNT 400, MATCH1 ON");
        DatasetStruct RxMatchAcq2     ("Acquire", "DRAM", "", "TRACK ON, COUNT 400, MATCH2 ON");
        SERDES.DefineDataset ("RxTrack",         serdesRxPins,     RxTrack);
        SERDES.DefineDataset ("RxSync",          serdesRxPins,     RxSync);
        SERDES.DefineDataset ("RxDummyInf",      serdesRxPins,     RxDummy_inf);
        SERDES.DefineDataset ("Rx1DramMatchAcquire1",       "SerdesRxLane1P",   RxMatchAcq1);
        SERDES.DefineDataset ("Rx2DramMatchAcquire1",       "SerdesRxLane2P",   RxMatchAcq1);
        SERDES.DefineDataset ("Rx1DramMatchAcquire2",       "SerdesRxLane1P",   RxMatchAcq2);
        SERDES.DefineDataset ("Rx2DramMatchAcquire2",       "SerdesRxLane2P",   RxMatchAcq2);

        SERDES.DefineSequence ("SerdesCaptureSeqAcq2", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcq2", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcq2", serdesRxPins, "1100110011 0011001100 1100110011 0011001100", 2);
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxDummyInf");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "RxDummyInf");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2");
          SERDES.AddDataset   ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2");
        SERDES.EndSequence ("SerdesCaptureSeqAcq2");


        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigTx", "SysTrigTxRef");
        SERDES.ConnectTrigger (serdesTxPins, "SysTrigTxRef");
        SYS.ConnectSyncRef("SysTrigRx", "SysTrigRxRef");
        SERDES.ConnectTrigger (serdesRxPins, "SysTrigRxRef");


        startSequence (testResults_, m_details, "Start Sequences 'SerdesSendSeqBi', 'SerdesCaptureSeqAcq2' - Infinite Rpt/Keep Alive...", serdesTxPins, "SerdesSendSeqBi", TRUE, serdesRxPins, "SerdesCaptureSeqAcq2", TRUE);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqBi", TM_TIMEOUT, SERDES_STATUS_HOME_KEEP_ALIVE);
        CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcq2", TM_TIMEOUT, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioInfiniteRptAndKeepAliveBurst:  After Start, before triggers");

        SYS.GenerateTrigger("SysTrigTx");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqBi", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
        SYS.GenerateTrigger("SysTrigRx");
        CaptureRunStatus |= waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcq2", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
        RunTime.Breakpoint ("AfterRun", "TestHsioInfiniteRptAndKeepAliveBurst:  After first trigger");

        SYS.GenerateTrigger("SysTrigTx");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqBi", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
        SYS.GenerateTrigger("SysTrigRx");
        CaptureRunStatus |= waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcq2", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
        RunTime.Breakpoint ("AfterRun", "TestHsioInfiniteRptAndKeepAliveBurst:  After second trigger");

        SYS.GenerateTrigger("SysTrigTx");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqBi", TM_PASS, SERDES_STATUS_USER_KEEP_ALIVE);
        SYS.GenerateTrigger("SysTrigRx");
        CaptureRunStatus |= waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcq2", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioInfiniteRptAndKeepAliveBurst:  After last trigger");

        SERDES.Stop ("SerdesCaptureSeqAcq2");
        SERDES.Stop ("SerdesSendSeqBi");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqBi", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcq2", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);

        UnsignedM1D acqData1((400 / 2), 0xF0F0F0F0); // Presize to COUNT 400 symbols
        UnsignedM1D acqData2((400 / 2), 0xF0F0F0F0); // Presize to COUNT 400 symbols
        UnsignedM1D expData1((400 / 2), 0x02AA02AA); // Presize to COUNT 400 symbols
        UnsignedM1D expData2((400 / 2), 0x033300CC); // Presize to COUNT 400 symbols

#if 0  // Dump the captured data
        SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1", acqData1, expData1);
        DumpWaveformDataBuffer (acqData1, true);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1", acqData1, expData1);
        DumpWaveformDataBuffer (acqData1, true);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2", acqData2, expData2);
        DumpWaveformDataBuffer (acqData2, true);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2", acqData2, expData2);
        DumpWaveformDataBuffer (acqData2, true);
#endif
#if 1
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire1", expData1);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire1", expData1);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx1DramMatchAcquire2", expData2);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcq2", "Rx2DramMatchAcquire2", expData2);
#endif


        SERDES.DeleteSequence ("SerdesSendSeqBi");
        SERDES.DeleteWaveform ("SerdesTxTrain");
        SERDES.DeleteWaveform ("SerdesTxK28_5Inf");
        SERDES.DeleteWaveform ("SerdesTxToggleInf");
        SERDES.DeleteWaveform ("SerdesTxToggleSub2_Ka");
        SERDES.DeleteSequence ("SerdesCaptureSeqAcq2");
        SERDES.DeleteWaveform ("Rx1DramMatchAcquire1");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquire1");
        SERDES.DeleteWaveform ("Rx1DramMatchAcquire2");
        SERDES.DeleteWaveform ("Rx2DramMatchAcquire2");

        std::cout << "Cleaning up ...." << std::endl;
        SERDES.DisconnectTrigger (serdesTxPins);
        SYS.DisconnectSyncRef("SysTrigTx");
        SERDES.DisconnectTrigger (serdesRxPins);
        SYS.DisconnectSyncRef("SysTrigRx");
        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences ();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms ();

        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        std::cout << "=== End of TestHsioInfiniteRptAndKeepAliveBurst test ===" << std::endl;
        std::cout << std::endl;

#endif // TEST_DATASET_RPT_INF_KA

}
#endif

#if TEST_8_LANE_BURST
TEST(TestHsio8LaneBurst)
{
    //
    // Set up all 8 Tx resources to use Built In pattern and set up the
    //   8 Rx resource to Compare into SDRAM and Acquire into SDRAM.
    //

    std::cout << std::endl << "=== Start of TestHsio8LaneBurst test ===" << std::endl;

    int laneSwitch = 2;
    PinML serdesRxPins;
    PinML serdesTxPins;
    PinML serdesAllPins;

    std::string safeLevels = "";
    std::string funcLevels = "";
    std::string setupHsio = "";
    std::string syncTable = "";

    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

    if (laneSwitch == 0) {

        safeLevels = "SerdesSafeLevels";

        funcLevels = "SerdesFuncLevels";
        setupHsio = "SetupHSIO";
        syncTable = "SerdesSyncTable";

        // TX - SD0, RX - SD1
        serdesRxPins = "AllSerdesRxLanes";
        serdesTxPins = "AllSerdesTxLanes";
    }
    else if (laneSwitch == 1) {

        safeLevels = "SerdesSafeLevels34";

        funcLevels = "SerdesFuncLevels34";
        setupHsio = "SetupHSIO4Pins";
        syncTable = "SerdesSyncTable34";

        // TX - SD0, RX - SD1
        serdesRxPins = "AllSerdesRxLanes34";
        serdesTxPins = "AllSerdesTxLanes34";
    }
    else if (laneSwitch == 2) {
        safeLevels = "SerdesSafeLevels4Pins";

        funcLevels = "SerdesFuncLevels4Pins";
        setupHsio = "SetupHSIO4Pins";
        syncTable = "SerdesSyncTable4Pins";

        // TX - SD0 and SD1, RX - SD1 and SD0
        serdesRxPins = "AllSerdesRxLanes4Pins";
        serdesTxPins = "AllSerdesTxLanes4Pins";
    }
    else {
        // Bad choice
    }
    serdesAllPins = serdesRxPins + serdesTxPins;

    if(!safeLevels.empty())
    {
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", safeLevels.c_str());
        CHECK(setupObjects.Valid());
        SERDES.Connect (serdesAllPins, SERDES_DCL_TO_DUT);
    }

    if(!safeLevels.empty())
    {
        // Mimick BasicSerdesTests
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                funcLevels.c_str(), setupHsio.c_str(), syncTable.c_str());
        CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

        // ---------------------------
        // TX Source -> Bi, RX Source -> Dram Compare
        // ---------------------------

        UnsignedS1D Toggle_10_1k   ((1024 * 1) / 2, 0x02AA02AA);
//        Toggle_10_1k[10] = 0x02AB02AA;
        UnsignedS1D User_Symbol_0_1k   ((1024 * 1) / 2, 0x027D027D); //027D to match with user specified 10 bit sync symbol in the pintype of una file

        StringS1D AllRxSymbolInstr (1, "");  // Empty

        DatasetStruct RxTrack_8k           ("Mask",    "",     "",       "TRACK ON, COUNT 8192");
        DatasetStruct RxSync_1k            ("Mask",    "",     "",       "TRACK ON, SYNC ON, COUNT 1024");
        DatasetStruct RxMatch_256          ("Mask",    "",     "",       "TRACK ON, MATCH1 ON, COUNT 256");
        DatasetStruct DramRxComp           ("Compare", "SRAM", "",       "TRACK ON");
        DatasetStruct DramRxAcq            ("Acquire", "SRAM", "",       "TRACK ON, COUNT 512");

        SERDES.DefineDataset ("SerdesRxTrack_8k",      serdesRxPins,     RxTrack_8k);
        SERDES.DefineDataset ("SerdesRxSync_1k",       serdesRxPins,     RxSync_1k);
        SERDES.DefineDataset ("SerdesRxMatch_256",     serdesRxPins,     RxMatch_256);
        SERDES.DefineDataset ("RxDramCompare_10_1k",   serdesRxPins,     DramRxComp, Toggle_10_1k,   AllRxSymbolInstr);

        SERDES.DefineSequence ("SerdesCaptureSeqCompareDram1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqCompareDram1", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxSync_1k");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxMatch_256");
          SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "RxDramCompare_10_1k");
        SERDES.EndSequence ("SerdesCaptureSeqCompareDram1");

        DatasetStruct BiToggle_10_8k   ("Drive", "", "TOGGLE", "COUNT 8192");
        DatasetStruct BiToggle_10_2k   ("Drive", "", "TOGGLE", "COUNT 2048");
        DatasetStruct BiK28_5_1k       ("Drive", "", "K28_5",  "COUNT 0x400");
        DatasetStruct UserDefinedSync_1k       ("Drive", "SRAM", "",  "COUNT 1024");

        SERDES.DefineDataset ("SerdesTxBiToggle_8k", serdesTxPins, BiToggle_10_8k);
        SERDES.DefineDataset ("SerdesTxBiToggle_2k", serdesTxPins, BiToggle_10_2k);

        // Only transmit special user symbol at Lane4
        PinML serdesTxLane4 = "SerdesTxLane4";
        StringS1D AllTxSymbolInstr (1, "");  // Empty

        SERDES.DefineDataset("SerdesTxUserDefinedSync_1k", serdesTxLane4, UserDefinedSync_1k, User_Symbol_0_1k, AllTxSymbolInstr);
        SERDES.DefineDataset ("SerdesTxBiK28_5_1k",  serdesTxPins - serdesTxLane4, BiK28_5_1k);

        SERDES.DefineSequence ("SerdesSendSeqBi", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_8k");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiK28_5_1k");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxUserDefinedSync_1k");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_2k");
          SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_2k");
        SERDES.EndSequence ("SerdesSendSeqBi");

        RunTime.Breakpoint ("AfterDefine", "TestHsio8LaneBurst: After Define Sequences");

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

        startSequence (testResults_, m_details, "Start TX Source -> Bi, RX Source -> Dram Compare...", serdesTxPins, "SerdesSendSeqBi", TRUE, serdesRxPins, "SerdesCaptureSeqCompareDram1", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqBi", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqCompareDram1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqCompareDram1");
        SERDES.Stop ("SerdesSendSeqBi");
        RunTime.Breakpoint ("AfterRun", "TestHsio8LaneBurst: After Run - Tx: Sram, Rx: Cmp Dram");

        // Now do Acquire
        if (laneSwitch == 0) {
            // TX - SD0, RX - SD1
            SERDES.DefineDataset ("Rx1DramAcquire1",       "SerdesRxLane1P", DramRxAcq);
            SERDES.DefineDataset ("Rx2DramAcquire1",       "SerdesRxLane2P", DramRxAcq);
        }
        else if (laneSwitch == 1) {
            // TX - SD0, RX - SD1
            SERDES.DefineDataset ("Rx1DramAcquire1",       "SerdesRxLane3P", DramRxAcq);
            SERDES.DefineDataset ("Rx2DramAcquire1",       "SerdesRxLane4P", DramRxAcq);
        }
        else if (laneSwitch == 2) {
            // TX - SD0 and SD1, RX - SD1 and SD0
            SERDES.DefineDataset ("Rx1DramAcquire1",       "SerdesRxLane1P", DramRxAcq);
            SERDES.DefineDataset ("Rx2DramAcquire1",       "SerdesRxLane2P", DramRxAcq);
            SERDES.DefineDataset ("Rx3DramAcquire1",       "SerdesRxLane3P", DramRxAcq);
            SERDES.DefineDataset ("Rx4DramAcquire1",       "SerdesRxLane4P", DramRxAcq);
        }
        else {
            // Bad choice
        }
        SERDES.DefineSequence ("SerdesCaptureSeqAcquireDram1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqAcquireDram1", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireDram1", "SerdesRxTrack_8k");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireDram1", "SerdesRxSync_1k");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireDram1", "SerdesRxMatch_256");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireDram1", "Rx1DramAcquire1");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquireDram1", "Rx2DramAcquire1");
          if (laneSwitch == 2) {
              SERDES.AddDataset   ("SerdesCaptureSeqAcquireDram1", "Rx3DramAcquire1");
              SERDES.AddDataset   ("SerdesCaptureSeqAcquireDram1", "Rx4DramAcquire1");
          }
        SERDES.EndSequence ("SerdesCaptureSeqAcquireDram1");

        startSequence (testResults_, m_details, "Start TX Source -> Bi, RX Source -> Dram Acquire...", serdesTxPins, "SerdesSendSeqBi", TRUE, serdesRxPins, "SerdesCaptureSeqAcquireDram1", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqBi", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqAcquireDram1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqAcquireDram1");
        SERDES.Stop ("SerdesSendSeqBi");
        RunTime.Breakpoint ("AfterRun", "TestHsio8LaneBurst: After Run - Tx: Sram, Rx: Acq Dram");


        UnsignedM1D acqData1((512 / 2), 0xF0F0F0F0); // Presize to COUNT 400 symbols
        UnsignedM1D expData1((512 / 2), 0x02AA02AA); // Presize to COUNT 400 symbols

#if 0  // Dump the captured data
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquireDram1", "Rx1DramAcquire1", acqData1, expData1);
        DumpWaveformDataBuffer (acqData1, true);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquireDram1", "Rx2DramAcquire1", acqData1, expData1);
        DumpWaveformDataBuffer (acqData1, true);
        if (laneSwitch == 2) {
            SERDES.ReadWaveform ("SerdesCaptureSeqAcquireDram1", "Rx3DramAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
            SERDES.ReadWaveform ("SerdesCaptureSeqAcquireDram1", "Rx4DramAcquire1", acqData1, expData1);
            DumpWaveformDataBuffer (acqData1, true);
        }
#endif
#if 1
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcquireDram1", "Rx1DramAcquire1", expData1);
        checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcquireDram1", "Rx2DramAcquire1", expData1);
        if (laneSwitch == 2) {
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcquireDram1", "Rx3DramAcquire1", expData1);
            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcquireDram1", "Rx4DramAcquire1", expData1);
        }
#endif

        std::cout << "Cleaning up ...." << std::endl;
        SERDES.DisconnectTrigger (serdesAllPins);
        SYS.DisconnectSyncRef("SysTrigBoth");
        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences ();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms ();
    }

    if (laneSwitch == 0) {
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
        CHECK(setupObjects.Valid());
        SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        SERDES.Initialize(serdesRxPins+serdesTxPins);
    }
    else if (laneSwitch == 1) {
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels34");
        CHECK(setupObjects.Valid());
        SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        SERDES.Initialize(serdesRxPins+serdesTxPins);
    }
    else if (laneSwitch == 2) {
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels4Pins");
        CHECK(setupObjects.Valid());
        SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        SERDES.Initialize(serdesRxPins+serdesTxPins);
    }
    else {
        // Bad choice
        SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        SERDES.Initialize(serdesRxPins+serdesTxPins);
    }

    std::cout << "=== End of TestHsio8LaneBurst test ===" << std::endl;
    std::cout << std::endl;
}
#endif

#define EPSILON 0.1
#if TEST_OUTOFBAND_BURST
TEST(TestHsioOutOfBandBurst)
{

    std::cout << std::endl << "=== Start of TestHsioOutOfBandBurst test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML serdesAllPins = serdesRxPins + serdesTxPins;

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        {
            // Force the reprogramming of HSIO Timing (even if same setup as previous test), as the previous test
            // does out of band tests, which could result in tracking being change for RX lanes and will result in RX underflow or overflow errors.
            // resetHsioTimingSetup(true);
            // dumpLapisRegisters ("----------- TestHsioOutOfBandBurst: After Timing Setup ---------------");

            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();

//        VI.Initialize(serdesRxPins);
//        VI.ClearMeasurements( serdesRxPins );

        //  Measure the Transmiter directly
//        VI.SetMeasureSamples( TPinS, 3);
//        VI.SetMeasureDelay( TPinS, 1.0e-3);
//        VI.SetMeasureVRange( TPinS, 3.5);

        //for debugging
        //VI.Connect ( TPinS, VI_TO_DUT, VI_MODE_VM );
        //VI.MeasureVAverage( TPinS_P, values, simVolts );
        //cout << "TPinS_P measured:" << values << endl;
        //VI.MeasureVAverage( TPinS_N, values, simVolts );
        //cout << "TPinS_N measured:" << values << endl;
        //End of Trnasmitter ppmu

        VI.Connect ( serdesRxPins, VI_TO_DUT, VI_MODE_VM );


        DatasetStruct RxTrack_8k           ("Mask",    "",         "",         "TRACK ON, COUNT 8192");
        DatasetStruct RxSync_1k            ("Mask",    "",         "",         "TRACK ON, SYNC ON, COUNT 1024");
        DatasetStruct RxMatch_256          ("Mask",    "",         "",         "TRACK ON, MATCH1 ON, COUNT 256");
        DatasetStruct RxDummyInf           ("Mask",    "",         "",         "TRACK ON, COUNT 32, RPT INF");
        DatasetStruct RxBiCompK28_5        ("Compare", "",         "K28_5",    "TRACK ON, COUNT 512");
        DatasetStruct DramRxAcquire        ("Acquire", "DRAM", "",             "TRACK ON, COUNT 1024");

        SERDES.DefineDataset ("SerdesRxTrack",        serdesRxPins,     RxTrack_8k);
        SERDES.DefineDataset ("SerdesRxSync",         serdesRxPins,     RxSync_1k);
        SERDES.DefineDataset ("SerdesRxMatch",        serdesRxPins,     RxMatch_256);
        SERDES.DefineDataset ("SerdesRxBiCmpK28_5",   serdesRxPins,     RxBiCompK28_5);
        SERDES.DefineDataset ("SerdesRxDummyInf",     serdesRxPins,     RxDummyInf);

        SERDES.DefineSequence ("SerdesCaptureSeqCmp", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqCmp", serdesRxPins, "1010000011 0101111100 1010000011 0101111100", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqCmp", "SerdesRxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp", "SerdesRxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp", "SerdesRxMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp", "SerdesRxBiCmpK28_5");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp", "SerdesRxDummyInf");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp", "SerdesRxDummyInf");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp", "SerdesRxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp", "SerdesRxSync");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp", "SerdesRxMatch");
          SERDES.AddDataset   ("SerdesCaptureSeqCmp", "SerdesRxBiCmpK28_5");
        SERDES.EndSequence ("SerdesCaptureSeqCmp");

        SERDES.DefineDataset ("Rx1Acquire1",             "SerdesRxLane1P", DramRxAcquire);
        SERDES.DefineDataset ("Rx2Acquire1",             "SerdesRxLane2P", DramRxAcquire);
        SERDES.DefineSequence ("SerdesCaptureSeqAcquire", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesCaptureSeqAcquire", "SerdesRxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquire", "Rx1Acquire1");
          SERDES.AddDataset   ("SerdesCaptureSeqAcquire", "Rx2Acquire1");
        SERDES.EndSequence ("SerdesCaptureSeqAcquire");

        DatasetStruct TxBiK28_5Inf       ("Drive", "", "K28_5",  "COUNT 32, OOB OFF, RPT INF");
        DatasetStruct TxBiK28_5_OOB_Inf  ("Drive", "", "K28_5",  "COUNT 32, OOB ON, RPT INF");
        DatasetStruct TxBiK28_5Ka        ("Drive", "", "K28_5",  "COUNT 32, OOB OFF, KA");

        SERDES.DefineDataset ("SerdesTxBiK28_5Inf",    serdesTxPins, TxBiK28_5Inf);
        SERDES.DefineDataset ("SerdesTxBiK28_5OOBInf", serdesTxPins, TxBiK28_5_OOB_Inf);
        SERDES.DefineDataset ("SerdesTxBiK28_5Ka",     serdesTxPins, TxBiK28_5Ka);

        SERDES.DefineSequence ("SerdesSendSeqK28_5OOB", serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset ("SerdesSendSeqK28_5OOB", "SerdesTxBiK28_5Inf");
          SERDES.AddDataset ("SerdesSendSeqK28_5OOB", "SerdesTxBiK28_5OOBInf");
          SERDES.AddDataset ("SerdesSendSeqK28_5OOB", "SerdesTxBiK28_5Ka");
        SERDES.EndSequence ("SerdesSendSeqK28_5OOB");

        RunTime.Breakpoint ("AfterDefine", "TestHsioOutOfBandBurst: After Define Sequences");

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

        //
        // Test for OOB to be at 1.0v
        //
        std::cout << "  Set Vob to 1.0v." << std::endl;
        SERDES.SetVob (serdesTxPins, 1.0);

        startSequence (testResults_, m_details, "Start TX Source -> SerdesSendSeqK28_5OOB, RX Source -> SerdesCaptureSeqCmp...", serdesTxPins, "SerdesSendSeqK28_5OOB", TRUE, serdesRxPins, "SerdesCaptureSeqCmp", TRUE);
        std::cout << "  Generate a trigger to start Tx and Rx (Compare for K28_5) ..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqK28_5OOB", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqCmp", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);

        std::cout << "  Generate a trigger to move Tx into Electrical Idle and Rx (Electrical Idle) ..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqK28_5OOB", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqCmp", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);

        //
        // Use the PPMU here to measure OOB levels.
        //

        bool print = false;

        std::cout << "    Check the levels of the Tx resources ..." << std::endl;
        FloatM1D values_p;
        FloatM1D values_n;
        double expect_p = 0.750;
        double expect_n = 0.750;
        VI.MeasureVAverage( "SerdesRxLane1P", values_p, expect_p );
        CHECK_CLOSE(expect_p, values_p, EPSILON);
        if (print) cout << "SerdesRxLane1P:Vob_P measured(expect:" << expect_p << "):" << values_p << endl;
        VI.MeasureVAverage( "SerdesRxLane1N", values_n, expect_n );
        CHECK_CLOSE(expect_n, values_p, EPSILON);
        if (print) cout << "SerdesRxLane1N:Vob_N measured(expect:" << expect_n << "):" << values_n << endl;
        VI.MeasureVAverage( "SerdesRxLane2P", values_p, expect_p );
        CHECK_CLOSE(expect_p, values_p, EPSILON);
        if (print) cout << "SerdesRxLane2P:Vob_P measured(expect:" << expect_p << "):" << values_p << endl;
        VI.MeasureVAverage( "SerdesRxLane2N", values_n, expect_n );
        CHECK_CLOSE(expect_n, values_p, EPSILON);
        if (print) cout << "SerdesRxLane2N:Vob_N measured(expect:" << expect_n << "):" << values_n << endl;


        std::cout << "  Generate a trigger to move Tx out of Electrical Idle ..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqK28_5OOB", TM_PASS, SERDES_STATUS_USER_KEEP_ALIVE);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqCmp", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);

        SERDES.Stop ("SerdesCaptureSeqCmp");
        SERDES.Stop ("SerdesSendSeqK28_5OOB");

        //
        // Test for OOB to be at 0v
        //
        std::cout << "  Set Vob to 0v." << std::endl;
        SERDES.SetVob (serdesTxPins, 0);

        startSequence (testResults_, m_details, "Start TX Source -> SerdesSendSeqK28_5OOB, RX Source -> SerdesCaptureSeqCmp...", serdesTxPins, "SerdesSendSeqK28_5OOB", TRUE, serdesRxPins, "SerdesCaptureSeqCmp", TRUE);
        std::cout << "  Generate a trigger to start Tx and Rx (Compare for K28_5) ..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqK28_5OOB", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqCmp", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);

        std::cout << "  Generate a trigger to move Tx into Electrical Idle and Rx (Electrical Idle) ..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqK28_5OOB", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqCmp", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);

        //
        // Use the PPMU here to measure OOB levels.
        //
        std::cout << "    Check the levels of the Tx resources ..." << std::endl;
        expect_p = 0.250;
        expect_n = 0.250;
        VI.MeasureVAverage( "SerdesRxLane1P", values_p, expect_p );
        CHECK_CLOSE(expect_p, values_p, EPSILON);
        if (print) cout << "SerdesRxLane1P:Vob_P measured(expect:" << expect_p << "):" << values_p << endl;
        VI.MeasureVAverage( "SerdesRxLane1N", values_n, expect_n );
        CHECK_CLOSE(expect_n, values_p, EPSILON);
        if (print) cout << "SerdesRxLane1N:Vob_N measured(expect:" << expect_n << "):" << values_n << endl;
        VI.MeasureVAverage( "SerdesRxLane2P", values_p, expect_p );
        CHECK_CLOSE(expect_p, values_p, EPSILON);
        if (print) cout << "SerdesRxLane2P:Vob_P measured(expect:" << expect_p << "):" << values_p << endl;
        VI.MeasureVAverage( "SerdesRxLane2N", values_n, expect_n );
        CHECK_CLOSE(expect_n, values_p, EPSILON);
        if (print) cout << "SerdesRxLane2N:Vob_N measured(expect:" << expect_n << "):" << values_n << endl;

        std::cout << "  Generate a trigger to move Tx out of Electrical Idle ..." << std::endl;
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqK28_5OOB", TM_PASS, SERDES_STATUS_USER_KEEP_ALIVE);
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCaptureSeqCmp", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);

        SERDES.Stop ("SerdesCaptureSeqCmp");
        SERDES.Stop ("SerdesSendSeqK28_5OOB");

#if 0  // Capture the data - for debugging ...
        startSequenceAndWait (testResults_, m_details, "  Start RX Source -> Acquire (Electrical Idle) ...", "SerdesCaptureSeqAcquire", FALSE, TM_PASS, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
        RunTime.Breakpoint ("AfterRun", "TestHsioBuiltInsBurst: After Run - Rx: Acquire");

        UnsignedM1D expData ((1024/2), 0);
        UnsignedM1D acqData1024 ((1024/2), 0);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquire", "Rx1Acquire1", acqData1024, expData);
        DumpWaveformDataBuffer (acqData1024, true);
        SERDES.ReadWaveform ("SerdesCaptureSeqAcquire", "Rx2Acquire1", acqData1024, expData);
        DumpWaveformDataBuffer (acqData1024, true);
#endif

        std::cout << "Cleaning up ...." << std::endl;
        VI.Disconnect ( serdesRxPins );

        SERDES.DisconnectTrigger (serdesAllPins);
        SYS.DisconnectSyncRef("SysTrigBoth");
        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences ();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms ();
        }

        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        std::cout << "=== End of TestHsioOutOfBandBurst test ===" << std::endl;
        std::cout << std::endl;
} // TEST(TestHsioOutOfBandBurst)
#endif


#if ENABLE_TEST_SPR143864
TEST(TestHsioSPR143864)
{

    std::cout << std::endl << "=== Start of TestHsioSPR143864 test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML serdesAllPins = serdesRxPins + serdesTxPins;

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        {
            // Force the reprogramming of HSIO Timing (even if same setup as previous test), as the previous test
            // does out of band tests, which could result in tracking being change for RX lanes and will result in RX underflow or overflow errors.
            resetHsioTimingSetup(true);
            // dumpLapisRegisters ("----------- TestHsioSPR143864: After Timing Setup ---------------");

            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        FloatS tVal = 10.0e-3;
        SERDES.SetTimeout (tVal);

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

        RunTime.Breakpoint ("BeforeDefine", "TestHsioSPR143864: Before Define Sequences");

        PinML singleTxLane = "SerdesTxLane1";
        PinML singleRxLane = "SerdesRxLane1";
        PinM  singleAcqPin = "SerdesRxLane1P";
        DatasetStruct Clock_Struct  ("Drive", "", "TOGGLE", "COUNT 8000");
        DatasetStruct K28_5_Struct  ("Drive", "", "K28_5",  "COUNT 16, RPT INF");
        DatasetStruct Delay_Struct  ("Drive", "", "K28_5",  "COUNT 2000");
        DatasetStruct PRBS23_Struct ("Drive", "", "PRBS23", "COUNT 640000");

        DatasetStruct RxTrack              ("Mask",    "",     "", "TRACK ON, COUNT 8192");
        DatasetStruct SyncK28_5_Struct     ("Mask",    "",     "", "COUNT 16,   TRACK ON, SYNC ON");
        DatasetStruct WaitK28_5_Struct     ("Mask",    "",     "", "COUNT 16,   TRACK ON, RPT INF");
        DatasetStruct DelayK28_5_Struct    ("Mask",    "",     "", "COUNT 2000, TRACK ON");
        DatasetStruct DramRxMatchAcqLarge1 ("Acquire", "DRAM", "", "TRACK ON, COUNT 32, MATCH1 ON");

        UnsignedM1D acqDataLarge;
        UnsignedM1D expDataPrbs23;

        // We want to run the Acquire segment count from 32 through 48 symbols.
        for (UnsignedS newCount = 32; newCount <= 48; newCount += 4) {

            SERDES.DeleteAllSequences ();
            SERDES.DeleteAllWaveforms ();

            DatasetStruct DramMatchAcq_Struct ("Acquire", "DRAM", "", "COUNT "+CONV.UnsignedToString(newCount)+", TRACK ON, MATCH1 ON");
            acqDataLarge.Resize (newCount / 2);
            expDataPrbs23.Resize (newCount / 2);
            build143864ExpData (expDataPrbs23);

            SERDES.DefineDataset ("Clock_DS",  singleTxLane, Clock_Struct);
            SERDES.DefineDataset ("K28_5_DS",  singleTxLane, K28_5_Struct);
            SERDES.DefineDataset ("Delay_DS",  singleTxLane, Delay_Struct);
            SERDES.DefineDataset ("PRBS23_DS", singleTxLane, PRBS23_Struct);
            SERDES.DefineSequence ("SerdesSendSeqPrbs23", singleTxLane, SERDES_DISPARITY_NONE, 10);
              SERDES.AddDataset ("SerdesSendSeqPrbs23", "Clock_DS");
              SERDES.AddDataset ("SerdesSendSeqPrbs23", "K28_5_DS");
              SERDES.AddDataset ("SerdesSendSeqPrbs23", "Delay_DS");
              SERDES.AddDataset ("SerdesSendSeqPrbs23", "PRBS23_DS");
            SERDES.EndSequence ("SerdesSendSeqPrbs23");

            SERDES.DefineDataset ("RxTrack",       singleRxLane, RxTrack);
            SERDES.DefineDataset ("SyncK28_5_DS",  singleRxLane, SyncK28_5_Struct);
            SERDES.DefineDataset ("WaitK28_5_DS",  singleRxLane, WaitK28_5_Struct);
            SERDES.DefineDataset ("DelayK28_5_DS", singleRxLane, DelayK28_5_Struct);
            SERDES.DefineDataset ("Rx1DramMatchAcquireLarge", singleAcqPin, DramMatchAcq_Struct);

            SERDES.DefineSequence ("SerdesCaptureSeqAcqSingle", singleRxLane, SERDES_DISPARITY_NONE, 10);
              SERDES.AddMatchWord ("SerdesCaptureSeqAcqSingle", singleRxLane, "0000000000 0000000001", 1);
              SERDES.AddDataset ("SerdesCaptureSeqAcqSingle", "RxTrack");
              SERDES.AddDataset ("SerdesCaptureSeqAcqSingle", "SyncK28_5_DS");
              SERDES.AddDataset ("SerdesCaptureSeqAcqSingle", "WaitK28_5_DS");
              SERDES.AddDataset ("SerdesCaptureSeqAcqSingle", "DelayK28_5_DS");
              SERDES.AddDataset ("SerdesCaptureSeqAcqSingle", "Rx1DramMatchAcquireLarge");
            SERDES.EndSequence ("SerdesCaptureSeqAcqSingle");

            RunTime.Breakpoint ("AfterDefine", "TestHsioSPR143864: After Define Sequences");

            startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendSeqPrbs23', 'SerdesCaptureSeqAcqSingle' ... Count = "+CONV.UnsignedToString(newCount)+" symbols.",
                           singleTxLane, "SerdesSendSeqPrbs23", TRUE, singleRxLane, "SerdesCaptureSeqAcqSingle", TRUE);
            RunTime.Breakpoint ("SPR143864", "TestHsioSPR143864:  After startSequence(), Waiting for trigger");
            SYS.GenerateTrigger("SysTrigBoth");
            waitForSequenceAndCheckStatus (testResults_, m_details, "    1st trigger, TX should be INF segment", singleTxLane, "SerdesSendSeqPrbs23", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
            bool CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "      1st trigger, RX should be INF segment", singleRxLane, "SerdesCaptureSeqAcqSingle", TM_TIMEOUT, SERDES_STATUS_INFINITE_REPEAT);
            RunTime.Breakpoint ("SPR143864", "TestHsioSPR143864:  After 1st trigger is generated");
            // dumpLapisRegisters ("----------- TestHsioSPR143864:  After 1st trigger is generated ---------------");
            SYS.GenerateTrigger("SysTrigBoth");
            waitForSequenceAndCheckStatus (testResults_, m_details, "    2nd trigger, TX should terminate in HKA", singleTxLane, "SerdesSendSeqPrbs23", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
            CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "      2nd trigger, RX should terminate in HKA", singleRxLane, "SerdesCaptureSeqAcqSingle", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
            RunTime.Breakpoint ("SPR143864", "TestHsioSPR143864:  After 2nd trigger is generated");
            // dumpLapisRegisters ("----------- TestHsioSPR143864:  After 2nd trigger is generated ---------------");
            SERDES.Stop ("SerdesCaptureSeqAcqSingle");
            SERDES.Stop ("SerdesSendSeqPrbs23");

            RunTime.Breakpoint ("AfterRun", "TestHsioSPR143864:  After Run");

            if (CaptureRunStatus == false) {
                // std::cout << "  The sequence completed..." << std::endl;
                // The sequence ran to completion with no errors
#if 0  // Dump the captured data
                SERDES.ReadWaveform ("SerdesCaptureSeqAcqSingle", "Rx1DramMatchAcquireLarge", acqDataLarge, expDataPrbs23);
                {
                    int lengthOfData = acqDataLarge.GetSize ();
                    printf ("  Dump of acqDataLarge: Size = %d\n", lengthOfData);
                    SiteIter site_iter = ActiveSites.Begin ();
                    for (site_iter.Begin (); !site_iter.End (); site_iter++) {
                        printf ("Acq Data for site: %d\n", site_iter.GetValue());
                            for (int ii = 0; ii < lengthOfData; ii++) {
                            int data = acqDataLarge[ii][site_iter.GetValue ()];
                            if ((ii % 8) == 0) {
                                printf ("\n  Acq Data[%d] = ", ii);
                            }
                            printf ("  0x%08x", data);
                        }
                        printf ("\n");
                    }
                    printf ("\n");
                }
#endif

                checkWaveformData (testResults_, m_details, "SerdesCaptureSeqAcqSingle", "Rx1DramMatchAcquireLarge", expDataPrbs23);
            } // if

        } // for

        std::cout << "Cleaning up ...." << std::endl;

        SERDES.DisconnectTrigger (serdesAllPins);
        SYS.DisconnectSyncRef("SysTrigBoth");
        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences ();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms ();

        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        std::cout << "=== End of TestHsioSPR143864 test ===" << std::endl;
        std::cout << std::endl;
} // TEST(TestHsioSPR143864)
#endif

#if ENABLE_TEST_SPR144257
TEST(TestHsioSPR144257)
{

    std::cout << std::endl << "=== Start of TestHsioSPR144257 test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML serdesAllPins = serdesRxPins + serdesTxPins;

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

        RunTime.Breakpoint ("BeforeDefine", "TestHsioSPR144257: Before Define Sequences");

        PinML singleTxLane = "SerdesTxLane1";
        PinML singleRxLane = "SerdesRxLane1";
        PinM  singleAcqPin = "SerdesRxLane1P";
        DatasetStruct K28_5_Struct  ("Drive", "", "K28_5",  "COUNT 5796");
        DatasetStruct PRBS7a_Struct ("Drive", "", "PRBS7",  "COUNT 508, INIT 1");
        DatasetStruct PRBS7_Struct  ("Drive", "", "PRBS7",  "RPT INF, COUNT 508, INIT 1");

        DatasetStruct RxTrack              ("Mask",    "",     "",      "COUNT 3280, TRACK ON");
        DatasetStruct SyncK28_5_Struct     ("Mask",    "",     "",      "COUNT 16,   TRACK ON, SYNC ON");
        DatasetStruct Delay_Struct         ("Mask",    "",     "",      "COUNT 2000, TRACK ON");
        DatasetStruct ComparePRBS7_Struct  ("Compare", "",     "PRBS7", "COUNT 2032, TRACK ON");
        DatasetStruct ComparePRBS7M_Struct ("Compare", "",     "PRBS7", "COUNT 2032, TRACK ON, MATCH1 ON");
        DatasetStruct CapturePRBS7_Struct  ("Acquire", "SRAM", "",      "COUNT 2032, TRACK ON, MATCH1 ON");

        UnsignedM1D acqDataLarge (2032/2, 0);
        UnsignedM1D expDataPrbs23 (2032/2, 0);

        SERDES.DefineDataset ("K28_5_DS",  singleTxLane, K28_5_Struct);
        SERDES.DefineDataset ("PRBS7a_DS", singleTxLane, PRBS7a_Struct);
        SERDES.DefineDataset ("PRBS7_DS",  singleTxLane, PRBS7_Struct);
        SERDES.DefineSequence ("SerdesSendSeqPrbs7", singleTxLane, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesSendSeqPrbs7", "K28_5_DS");
          SERDES.AddDataset   ("SerdesSendSeqPrbs7", "PRBS7a_DS");
          SERDES.AddDataset   ("SerdesSendSeqPrbs7", "PRBS7_DS");
        SERDES.EndSequence    ("SerdesSendSeqPrbs7");

        SERDES.DefineDataset ("RxTrack",          singleRxLane, RxTrack);
        SERDES.DefineDataset ("SyncK28_5_DS",     singleRxLane, SyncK28_5_Struct);
        SERDES.DefineDataset ("Delay_DS",         singleRxLane, Delay_Struct);
        SERDES.DefineDataset ("ComparePRBS7_DS",  singleRxLane, ComparePRBS7_Struct);
        SERDES.DefineDataset ("ComparePRBS7M_DS", singleRxLane, ComparePRBS7M_Struct);
        SERDES.DefineDataset ("CapturePRBS7_DS",  singleRxLane, CapturePRBS7_Struct);

        SERDES.DefineSequence ("SerdesCaptureSeqComparePRBS7", singleRxLane, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqComparePRBS7", singleRxLane, "1000011000 0010000001", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "SyncK28_5_DS");
//          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "Delay_DS");
//          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "ComparePRBS7_DS");
//          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "CapturePRBS7_DS");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "ComparePRBS7M_DS");
        SERDES.EndSequence    ("SerdesCaptureSeqComparePRBS7");

        RunTime.Breakpoint ("AfterDefine", "TestHsioSPR144257: After Define Sequences");

        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendSeqPrbs7', 'SerdesCaptureSeqComparePRBS7' - Tx Back to Back Prbs7",
                       singleTxLane, "SerdesSendSeqPrbs7", TRUE, singleRxLane, "SerdesCaptureSeqComparePRBS7", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", singleTxLane, "SerdesSendSeqPrbs7", TM_PASS, SERDES_STATUS_USER_KEEP_ALIVE);
        /*bool CaptureRunStatus =*/ waitForSequenceAndCheckStatus (testResults_, m_details, "", singleRxLane, "SerdesCaptureSeqComparePRBS7", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqComparePRBS7");
        SERDES.Stop ("SerdesSendSeqPrbs7");

        RunTime.Breakpoint ("AfterRun", "TestHsioSPR144257:  After Run");

#if 0
        if (CaptureRunStatus == false) {
            // std::cout << "  The sequence completed..." << std::endl;
            // The sequence ran to completion with no errors
#if 1  // Dump the captured data
            SERDES.ReadWaveform ("SerdesCaptureSeqComparePRBS7", "CapturePRBS7_DS", acqDataLarge, expDataPrbs23);
            {
                int lengthOfData = acqDataLarge.GetSize ();
                printf ("  Dump of acqDataLarge: Size = %d\n", lengthOfData);
                SiteIter site_iter = ActiveSites.Begin ();
                for (site_iter.Begin (); !site_iter.End (); site_iter++) {
                    printf ("Acq Data for site: %d\n", site_iter.GetValue());
                    for (int ii = 0; ii < lengthOfData; ii++) {
                        int data = acqDataLarge[ii][site_iter.GetValue ()];
                        if ((ii % 8) == 0) {
                            printf ("\n  Acq Data[%d] = ", ii);
                        }
                        printf ("  0x%08x", data);
                    }
                    printf ("\n");
                }
                printf ("\n");
            }
#endif

//            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqComparePRBS7", "CapturePRBS7_DS", expDataPrbs23);
        } // if
#endif

        // Re-define the Rx sequence to use PRBS back to back.
        SERDES.DefineSequence ("SerdesCaptureSeqComparePRBS7", singleRxLane, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCaptureSeqComparePRBS7", singleRxLane, "1000011000 0010000001", 1);
          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "RxTrack");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "SyncK28_5_DS");
//          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "Delay_DS");
//          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "ComparePRBS7_DS");
//          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "CapturePRBS7_DS");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "ComparePRBS7M_DS");
          SERDES.AddDataset   ("SerdesCaptureSeqComparePRBS7", "ComparePRBS7M_DS");
        SERDES.EndSequence    ("SerdesCaptureSeqComparePRBS7");

        RunTime.Breakpoint ("AfterDefine", "TestHsioSPR144257: After Define Sequences");

        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendSeqPrbs7', 'SerdesCaptureSeqComparePRBS7' - Tx and Rx Back to Back Prbs7",
                       singleTxLane, "SerdesSendSeqPrbs7", TRUE, singleRxLane, "SerdesCaptureSeqComparePRBS7", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", singleTxLane, "SerdesSendSeqPrbs7", TM_PASS, SERDES_STATUS_USER_KEEP_ALIVE);
        /*CaptureRunStatus =*/ waitForSequenceAndCheckStatus (testResults_, m_details, "", singleRxLane, "SerdesCaptureSeqComparePRBS7", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCaptureSeqComparePRBS7");
        SERDES.Stop ("SerdesSendSeqPrbs7");

        RunTime.Breakpoint ("AfterRun", "TestHsioSPR144257:  After Run");


        std::cout << "Cleaning up ...." << std::endl;

        SERDES.DisconnectTrigger (serdesAllPins);
        SYS.DisconnectSyncRef("SysTrigBoth");
        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences ();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms ();

        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        std::cout << "=== End of TestHsioSPR144257 test ===" << std::endl;
        std::cout << std::endl;
} // TEST(TestHsioSPR144257)
#endif

#if ENABLE_TEST_SPR144056
TEST(TestHsioSPR144056)
{

    std::cout << std::endl << "=== Start of TestHsioSPR144056 test ===" << std::endl;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML serdesAllPins = serdesRxPins + serdesTxPins;

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

        RunTime.Breakpoint ("BeforeDefine", "TestHsioSPR144056: Before Define Sequences");

        StringS1D AllRxSymbolInstr (1, "");  // Empty
        StringS1D AllRxxSymbolInstr (1, "");  // Empty
        UnsignedM1D SCMPK28_5_1k         ((100 * 1) / 2, 0x017C0283);   // K28_5
        SCMPK28_5_1k.SetValue(0, 0x02340367);
        SCMPK28_5_1k.SetValue(1, 0x013B00AC);
        UnsignedM1D CompData;
        CompData = SCMPK28_5_1k;

        const char* MatchWordList[] = {                                          // even: passing   odd: failing
                                  "0100111011 0010101100 1000110100 1101100111", //0:  good match

                                  "0100111011 0010101100 1000110100 1101100110", //1:  bad match with 1 bad bit
                                  "0100111011 0010101100 1000110100 110110011X", //2:  good match with 1bit masked
                                  "0100111011 0010101100 1000110100 0101100110", //3:  bad match with 2 bad bit
                                  "0100111011 0010101100 1000110100 X10110011X", //4:  good match with 2bit masked

                                  "0100111011 0010101100 1000110110 1101100111", //5:  bad match with 1 bad bit
                                  "0100111011 0010101100 10001101X0 1101100111", //6:  good match with 1bit masked
                                  "0100111011 0010101100 1100110100 1101100111", //7:  bad match with 1 bad bit
                                  "0100111011 0010101100 1X00110100 1101100111", //8:  good match with 1bit masked

                                  "0100111011 0010111100 1000110100 1101100111", //9:  bad match with 1 bad bit
                                  "0100111011 00101X1100 1000110100 1101100111", //10: good match with 1bit masked
                                  "0100111011 0010001100 1000110100 1101100111", //11: bad match with 2 bad bit
                                  "0100111011 0010XX1100 1000110100 1101100111", //12: good match with 2bit masked

                                  "1100111011 0010101100 1000110100 1101100110", //13: bad match with 1 bad bit
                                  "X100111011 0010101100 1000110100 1101100111", //14: good match with 1bit masked
                                  "0101111011 0010101100 1000110100 1101100111", //15: bad match with 2 bad bit
                                  "X10X111011 0010101100 1000110100 1101100111", //16: good match with 2bit masked

                                  "1111111111 0000000000 1111111111 0000000000", //17: bad match
                                  "XXXXXXXXXX 0010101100 1000110100 1101100111", //18: good match with mask
                                  "0000000000 1111111111 0000000000 1111111111", //19: bad match
                                  "0100111011 XXXXXXXXXX 1000110100 1101100111", //20: good match with mask
                                  "1111111111 1111111111 1111111111 1111111111", //21: bad match
                                  "0100111011 0010101100 XXXXXXXXXX 1101100111", //22: good match with mask
                                  "0000000000 0000000000 0000000000 0000000000", //23: bad match
                                  "0100111011 0010101100 1000110100 XXXXXXXXXX", //24: good match with mask
                                  "0100111011 0010101100 1000110101 XXXXXXXXXX", //25: bad match with mask
                                  "0100111011 XXXXXXXXXX XXXXXXXXXX 1101100111", //26: good match with mask
                                  "0100111011 XXXXXXXXXX XXXXXXXXXX 0101100111", //27: bad match with mask
                                  "XXXXXXXXXX XXXXXXXXXX 1000110100 1101100111", //28: good match with mask
                                  "XXXXXXXXXX XXXXXXXXXX 0000110100 1101100111", //29: bad match with mask
                                  "0100111011 0010101100 XXXXXXXXXX XXXXXXXXXX", //30: good match with mask
                                  "0100111011 0010101101 XXXXXXXXXX XXXXXXXXXX", //31: bad match with mask
                                  "XXXXXXXXXX XXXXXXXXXX XXXXXXXXXX 1101100111", //32: good match with mask
                                  "XXXXXXXXXX XXXXXXXXXX XXXXXXXXXX 0101100111", //33: bad match with mask
                                  "0100111011 XXXXXXXXXX XXXXXXXXXX XXXXXXXXXX", //34: good match with mask
                                  "0100111010 XXXXXXXXXX XXXXXXXXXX XXXXXXXXXX", //35: bad match with mask
                                  "0100111011 0010101100 1000110100 1101100111", //36: good match
                                  "                                 1101100110", //37: bad match  10bits
                                  "                                 1101100111", //38: good match 10bits
                                  "                      0000110100 1101100111", //39: bad match  20bits
                                  "                      1000110100 1101100111"  //40: good match 20bits
        };
       StringS MatchWordAll  = " ";
       StringS MatchWordGood = MatchWordList[0];



        DatasetStruct Toggle_01_1k        ("Drive", "", "TOGGLE", "COUNT 8192");  // TRACK
        DatasetStruct K28_5_1k            ("Drive", "", "K28_5", "COUNT 1024");  // SYNC
        DatasetStruct CompDataSet         ("Drive", "DRAM", "", "COUNT 4096, RPT INF");  // 2540
        //DatasetStruct Toggle_01_x_1k      ("Drive", "DRAM", "", "COUNT 1024");

        //   The following test will test match mode according the predefined MatchWordList.
        //   All even number tests must pass(home keep alive). All odd number tests must fail with match key timeout
        //   Testing coverage includes match key of different sizes, mask bits, lanes with different match key sizes, match key number
        //
        //
        for ( int i = 0 ; i < sizeof(MatchWordList)/sizeof(char *); ++i) {
            SERDES.DefineDataset ("SerdesToggle_01_1k", serdesTxPins, Toggle_01_1k/*, SToggle_01_1k, AllRxSymbolInstr*/);
            SERDES.DefineDataset ("SerdesK28_5_1k", serdesTxPins, K28_5_1k/*, SK28_5_1k, AllRxSymbolInstr*/);
            SERDES.DefineDataset ("SerdesCompDSet", serdesTxPins, CompDataSet, CompData , AllRxSymbolInstr);
            SERDES.DefineSequence ("SendSeqEyeMeasureK285", serdesTxPins, SERDES_DISPARITY_NONE, 10);
                SERDES.AddDataset ("SendSeqEyeMeasureK285", "SerdesToggle_01_1k");   // TRACK
                SERDES.AddDataset ("SendSeqEyeMeasureK285", "SerdesK28_5_1k");  // SYNC
                SERDES.AddDataset ("SendSeqEyeMeasureK285", "SerdesCompDSet"); // MATCH + COMPARE
            SERDES.EndSequence ("SendSeqEyeMeasureK285");

            DatasetStruct RxTrack_8k  ("Mask", "", "", "TRACK ON, COUNT 8192");
            DatasetStruct RxSync_1k   ("Mask", "", "", "TRACK ON, SYNC ON, COUNT 1024");
//          DatasetStruct RxMatch_256 ("Mask", "", "", "TRACK ON, MATCH1 ON, COUNT 256"); // not used
            int matchKeyNumber = (i % 4) + 1;
            char cmpAttribute[40];
            sprintf (cmpAttribute, "TRACK ON, MATCH%1d ON", matchKeyNumber);
            DatasetStruct RxCompData  ("Compare", "SRAM", "", cmpAttribute);
//          DatasetStruct RxAcqData   ("Acquire", "SRAM", "", "TRACK ON, MATCH1 ON, COUNT 4096");
            SERDES.DefineDataset ("SerdesRxTrack_8k",      serdesRxPins,     RxTrack_8k);    // TRACK ON
            SERDES.DefineDataset ("SerdesRxSync_1k",      serdesRxPins,     RxSync_1k); // SYNC ON
            SERDES.DefineDataset ("SerdesRx1CompData", "SerdesRxLane1P", RxCompData, /*(PatternType.Find("PRBS7") >= 0)?SCMP1PRBS7_1270:*/CompData, AllRxxSymbolInstr);  // COMPAR//          SERDES.DefineDataset ("SerdesRx1AcqData", "SerdesRxLane1P", RxAcqData);  // ACQ
            SERDES.DefineDataset ("SerdesRx2CompData", "SerdesRxLane2P", RxCompData, /*(PatternType.Find("PRBS7") >= 0)?SCMP1PRBS7_1270:*/CompData, AllRxxSymbolInstr);  // COMPAR//          SERDES.DefineDataset ("SerdesRx1AcqData", "SerdesRxLane1P", RxAcqData);  // ACQ
//          SERDES.DefineDataset ("SerdesRx2AcqData", "SerdesRxLane2P", RxAcqData);  // ACQ
            SERDES.DefineSequence ("EyeMeasureSeqK285", serdesRxPins, SERDES_DISPARITY_NONE, 10);
                cout << "TESTING " << i << ": match key number:" << matchKeyNumber << endl;
                MatchWordAll = MatchWordList[i]; // even number of tests should pass. odd should fail.
                cout << "          RxLane1 match key:" << MatchWordAll << endl;
                SERDES.AddMatchWord ("EyeMeasureSeqK285", "SerdesRxLane1P", MatchWordAll, matchKeyNumber);
                MatchWordAll = MatchWordGood;    // always good match on 2nd pin
                cout << "          RxLane2 match key:" << MatchWordAll << endl;
                SERDES.AddMatchWord ("EyeMeasureSeqK285", "SerdesRxLane2P", MatchWordAll, matchKeyNumber);

                // Program the other 3(not selected)MatchKeys with matching pattern to verify no fail matching will pass
                SERDES.AddMatchWord("EyeMeasureSeqK285", serdesRxPins, MatchWordGood, (matchKeyNumber%4 + 1));
                SERDES.AddMatchWord("EyeMeasureSeqK285", serdesRxPins, MatchWordGood, (matchKeyNumber%4 + 2));
                SERDES.AddMatchWord("EyeMeasureSeqK285", serdesRxPins, MatchWordGood, (matchKeyNumber%4 + 3));

                SERDES.AddDataset ("EyeMeasureSeqK285", "SerdesRxTrack_8k");  // Track
                SERDES.AddDataset ("EyeMeasureSeqK285", "SerdesRxSync_1k");   // Sync
//              SERDES.AddDataset ("EyeMeasureSeqK285", "SerdesRxMatch_256");  // Match
                SERDES.AddDataset ("EyeMeasureSeqK285", "SerdesRx1CompData");  // Tested MATCH COMPARE
                SERDES.AddDataset ("EyeMeasureSeqK285", "SerdesRx2CompData");  // Always good MATCH COMPARE
//              SERDES.AddDataset ("EyeMeasureSeqK285", "SerdesRx1AcqData");  // MATCH COMPARE
//              SERDES.AddDataset ("EyeMeasureSeqK285", "SerdesRx2AcqData");  // MATCH COMPARE
            SERDES.EndSequence ("EyeMeasureSeqK285");

            RunTime.Breakpoint ("AfterDefine", "TestHsioSPR144056: After Define Sequences");

            startSequence (testResults_, m_details, " ",
                    serdesTxPins, "SendSeqEyeMeasureK285", TRUE, serdesRxPins, "EyeMeasureSeqK285", TRUE);
            SYS.GenerateTrigger("SysTrigBoth");
            waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SendSeqEyeMeasureK285", TM_PASS, SERDES_STATUS_USER_KEEP_ALIVE);

            if ( (i % 2) == 1) { // odd number get match word timeout status
                waitForSequenceAndCheckStatus (testResults_, m_details, "", "SerdesRxLane1P", "EyeMeasureSeqK285", TM_FAIL, SERDES_STATUS_MATCH_KEY_TIMEOUT);
                waitForSequenceAndCheckStatus (testResults_, m_details, "", "SerdesRxLane2P", "EyeMeasureSeqK285", TM_FAIL, SERDES_STATUS_HOME_KEEP_ALIVE);
            } else {
                waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "EyeMeasureSeqK285", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
            }
            SERDES.Stop ("EyeMeasureSeqK285");
            SERDES.Stop ("SendSeqEyeMeasureK285");

            RunTime.Breakpoint ("AfterRun", "TestHsioSPR144056:  After Run");
    #if 0
            UnsignedM1D acqDataLarge (4096/2, 0);
            UnsignedM1D expDataPrbs23 (4096/2, 0);
            if (CaptureRunStatus == false) {
                // std::cout << "  The sequence completed..." << std::endl;
                // The sequence ran to completion with no errors
    #if 0  // Dump the captured data
                SERDES.ReadWaveform ("EyeMeasureSeqK285", "SerdesRx1AcqData", acqDataLarge, expDataPrbs23);
                {
                    int lengthOfData = acqDataLarge.GetSize ();
                    printf ("  Dump of acqDataLarge: Size = %d\n", lengthOfData);
                    SiteIter site_iter = ActiveSites.Begin ();
                    for (site_iter.Begin (); !site_iter.End (); site_iter++) {
                        printf ("Acq Data for site: %d\n", site_iter.GetValue());
                        for (int ii = 0; ii < lengthOfData; ii++) {
                            int data = acqDataLarge[ii][site_iter.GetValue ()];
    //                        if ((ii % 8) == 0) {
    //                            printf ("\n  Acq Data[%d] = ", ii);
    //                        }
                            if ( data != 0x17c0283 )
                               printf (" Acq Data[%d] =  0x%08x", ii, data);
                        }
                        printf ("\n");
                    }
                    printf ("\n");
                }
    #endif

    //            checkWaveformData (testResults_, m_details, "SerdesCaptureSeqComparePRBS7", "CapturePRBS7_DS", expDataPrbs23);
            } // if
    #endif

            SERDES.DeleteAllSequences ();
            SERDES.DeleteAllWaveforms ();
        } // end of for loop
        SERDES.DisconnectTrigger (serdesAllPins);
        SYS.DisconnectSyncRef("SysTrigBoth");

        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        std::cout << "=== End of TestHsioSPR144056 test ===" << std::endl;
        std::cout << std::endl;
} // TEST(TestHsioSPR144056)
#endif

#if ENABLE_TEST_DISPARITY
TEST(TestHsioDisparity)
{

    std::cout << std::endl << "=== Start of TestHsioDisparity test ===" << std::endl;

    bool dumpData = false;
        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

        PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
        PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
        PinML serdesAllPins = serdesRxPins + serdesTxPins;

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels", "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
        SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

        RunTime.Breakpoint ("BeforeDefine", "TestHsioDisparity: Before Define Sequences");


        // Create the Positive 8b10b Encoded raw data for Tx with Disparity on to send to Rx.
        const int rawDataPos [] =  { 0x00ae00b9, 0x036300ad, 0x036500ab, 0x03470366, 0x036900a7, 0x034b036a, 0x034d036c, 0x00ba034e,
                                     0x037100b6, 0x03530372, 0x03550374, 0x00970356, 0x035900b3, 0x009b035a, 0x009d035c, 0x00b5009e,
                                     0x026e0279, 0x0263026d, 0x0265026b, 0x02470266, 0x02690267, 0x024b026a, 0x024d026c, 0x027a024e,
                                     0x02710276, 0x02530272, 0x02550274, 0x02570256, 0x02590273, 0x025b025a, 0x025d025c, 0x0275025e,
                                     0x02ae02b9, 0x02a302ad, 0x02a502ab, 0x028702a6, 0x02a902a7, 0x028b02aa, 0x028d02ac, 0x02ba028e,
                                     0x02b102b6, 0x029302b2, 0x029502b4, 0x02970296, 0x029902b3, 0x029b029a, 0x029d029c, 0x02b5029e,
                                     0x032e0339, 0x00e3032d, 0x00e5032b, 0x00c700e6, 0x00e90327, 0x00cb00ea, 0x00cd00ec, 0x033a00ce,
                                     0x00f10336, 0x00d300f2, 0x00d500f4, 0x031700d6, 0x00d90333, 0x031b00da, 0x031d00dc, 0x0335031e,
                                     0x012e0139, 0x02e3012d, 0x02e5012b, 0x02c702e6, 0x02e90127, 0x02cb02ea, 0x02cd02ec, 0x013a02ce,
                                     0x02f10136, 0x02d302f2, 0x02d502f4, 0x011702d6, 0x02d90133, 0x011b02da, 0x011d02dc, 0x0135011e,
                                     0x016e0179, 0x0163016d, 0x0165016b, 0x01470166, 0x01690167, 0x014b016a, 0x014d016c, 0x017a014e,
                                     0x01710176, 0x01530172, 0x01550174, 0x01570156, 0x01590173, 0x015b015a, 0x015d015c, 0x0175015e,
                                     0x01ae01b9, 0x01a301ad, 0x01a501ab, 0x018701a6, 0x01a901a7, 0x018b01aa, 0x018d01ac, 0x01ba018e,
                                     0x01b101b6, 0x019301b2, 0x019501b4, 0x01970196, 0x019901b3, 0x019b019a, 0x019d019c, 0x01b5019e,
                                     0x022e0239, 0x01e3022d, 0x01e5022b, 0x01c701e6, 0x01e90227, 0x01cb01ea, 0x01cd01ec, 0x023a01ce,
                                     0x03b10236, 0x01d303b2, 0x01d503b4, 0x021701d6, 0x01d90233, 0x021b01da, 0x021d01dc, 0x0235021e };

        // Create the expected data out of the Tx after the disparity engine translation
        const int TxDispOnExp [] = { 0x00ae00b9, 0x036300ad, 0x00a50354, 0x00b80366, 0x036900a7, 0x034b00aa, 0x034d00ac, 0x00ba008e,
                                     0x037100b6, 0x035300b2, 0x035500b4, 0x00970096, 0x035900b3, 0x009b009a, 0x0362035c, 0x034a0361,
                                     0x026e0246, 0x02630252, 0x0265026b, 0x02780266, 0x02690258, 0x024b026a, 0x024d026c, 0x027a024e,
                                     0x02710249, 0x02530272, 0x02550274, 0x02570256, 0x0259024c, 0x025b025a, 0x0262025c, 0x024a025e,
                                     0x029102b9, 0x02a302ad, 0x02a50294, 0x028702a6, 0x02a902a7, 0x028b02aa, 0x028d02ac, 0x0285028e,
                                     0x02b102b6, 0x029302b2, 0x029502b4, 0x02a80296, 0x029902b3, 0x02a4029a, 0x029d029c, 0x02b502a1,
                                     0x032e00c6, 0x00e300d2, 0x0325032b, 0x03380326, 0x00e900d8, 0x00cb00ea, 0x00cd00ec, 0x033a00ce,
                                     0x00f100c9, 0x00d300f2, 0x00d500f4, 0x031700d6, 0x00d900cc, 0x031b00da, 0x00e2031c, 0x00ca031e,
                                     0x012e0139, 0x02e3012d, 0x012502d4, 0x013802e6, 0x02e90127, 0x02cb012a, 0x02cd012c, 0x013a010e,
                                     0x02f10136, 0x02d30132, 0x02d50134, 0x01170116, 0x02d90133, 0x011b011a, 0x02e202dc, 0x02ca02e1,
                                     0x016e0146, 0x01630152, 0x0165016b, 0x01780166, 0x01690158, 0x014b016a, 0x014d016c, 0x017a014e,
                                     0x01710149, 0x01530172, 0x01550174, 0x01570156, 0x0159014c, 0x015b015a, 0x0162015c, 0x014a015e,
                                     0x019101b9, 0x01a301ad, 0x01a50194, 0x018701a6, 0x01a901a7, 0x018b01aa, 0x018d01ac, 0x0185018e,
                                     0x01b101b6, 0x019301b2, 0x019501b4, 0x01a80196, 0x019901b3, 0x01a4019a, 0x019d019c, 0x01b501a1,
                                     0x01d101c6, 0x022301d2, 0x01e5022b, 0x01c70226, 0x022901d8, 0x004b01ea, 0x004d01ec, 0x01c501ce,
                                     0x023101c9, 0x021303b2, 0x021503b4, 0x01e801d6, 0x021901cc, 0x01e401da, 0x021d021c, 0x0235021e };


        // Create the Negative 8b10b Encoded raw data for Tx with Disparity off to send to Rx.
        const int rawDataNeg [] =  { 0x03510346, 0x00A30352, 0x00A50354, 0x00B800A6, 0x00A90358, 0x008B00AA, 0x008D00AC, 0x0345008E,
                                     0x00B10349, 0x009300B2, 0x009500B4, 0x03680096, 0x0099034C, 0x0364009A, 0x0362009C, 0x034A0361,
                                     0x02510246, 0x02630252, 0x02650254, 0x02780266, 0x02690258, 0x024B026A, 0x024D026C, 0x0245024E,
                                     0x02710249, 0x02530272, 0x02550274, 0x02680256, 0x0259024C, 0x0264025A, 0x0262025C, 0x024A0261,
                                     0x02910286, 0x02A30292, 0x02A50294, 0x02B802A6, 0x02A90298, 0x028B02AA, 0x028D02AC, 0x0285028E,
                                     0x02B10289, 0x029302B2, 0x029502B4, 0x02A80296, 0x0299028C, 0x02A4029A, 0x02A2029C, 0x028A02A1,
                                     0x00D100C6, 0x032300D2, 0x032500D4, 0x03380326, 0x032900D8, 0x030B032A, 0x030D032C, 0x00C5030E,
                                     0x033100C9, 0x03130332, 0x03150334, 0x00E80316, 0x031900CC, 0x00E4031A, 0x00E2031C, 0x00CA00E1,
                                     0x02D102C6, 0x012302D2, 0x012502D4, 0x01380126, 0x012902D8, 0x010B012A, 0x010D012C, 0x02C5010E,
                                     0x013102C9, 0x01130132, 0x01150134, 0x02E80116, 0x011902CC, 0x02E4011A, 0x02E2011C, 0x02CA02E1,
                                     0x01510146, 0x01630152, 0x01650154, 0x01780166, 0x01690158, 0x014B016A, 0x014D016C, 0x0145014E,
                                     0x01710149, 0x01530172, 0x01550174, 0x01680156, 0x0159014C, 0x0164015A, 0x0162015C, 0x014A0161,
                                     0x01910186, 0x01A30192, 0x01A50194, 0x01B801A6, 0x01A90198, 0x018B01AA, 0x018D01AC, 0x0185018E,
                                     0x01B10189, 0x019301B2, 0x019501B4, 0x01A80196, 0x0199018C, 0x01A4019A, 0x01A2019C, 0x018A01A1,
                                     0x01D101C6, 0x022301D2, 0x022501D4, 0x02380226, 0x022901D8, 0x004B022A, 0x004D022C, 0x01C5004E,
                                     0x023101C9, 0x02130232, 0x02150234, 0x01E80216, 0x021901CC, 0x01E4021A, 0x01E2021C, 0x01CA01E1 };

        int lengthOfRawDataPos = sizeof(rawDataPos) / (sizeof(rawDataPos[0]));
        UnsignedM1D Data8b10bPos (lengthOfRawDataPos, 0);
        SiteIter site_iter = ActiveSites.Begin ();
        for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
            for (int ii = 0; ii < lengthOfRawDataPos; ii++) {
                Data8b10bPos[site_iter.GetValue ()][ii] = (int)(rawDataPos[ii]);
            }
        }

        int lengthOfTxDispOnExp = sizeof(TxDispOnExp) / (sizeof(TxDispOnExp[0]));
        UnsignedM1D ExpectDataTx (lengthOfTxDispOnExp, 0);
        site_iter = ActiveSites.Begin ();
        for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
            for (int ii = 0; ii < lengthOfTxDispOnExp; ii++) {
                ExpectDataTx[site_iter.GetValue ()][ii] = (int)(TxDispOnExp[ii]);
            }
        }

        int lengthOfRawDataNeg = sizeof(rawDataNeg) / (sizeof(rawDataNeg[0]));
        UnsignedM1D Data8b10bNeg (lengthOfRawDataNeg, 0);
        site_iter = ActiveSites.Begin ();
        for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
            for (int ii = 0; ii < lengthOfRawDataNeg; ii++) {
                Data8b10bNeg[site_iter.GetValue ()][ii] = (int)(rawDataNeg[ii]);
            }
        }

        if (dumpData) {
            {
                SiteIter site_iter = ActiveSites.Begin ();
                for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                    printf ("  Dump of packed Data8b10bPos for site: %d\n", site_iter.GetValue());
                    for (int ii = 0; ii < lengthOfRawDataPos; ii++) {
                        int data = Data8b10bPos[site_iter.GetValue ()][ii];
                        if ((ii % 8) == 0) {
                            printf ("\n  Data[%03d] = ", ii);
                        }
                        printf ("  0x%08x", data);
                    }
                    std::cout << std::endl;
                }
            }
            {
                SiteIter site_iter = ActiveSites.Begin ();
                for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                    printf ("  Dump of packed Data8b10bNeg for site: %d\n", site_iter.GetValue());
                    for (int ii = 0; ii < lengthOfRawDataNeg; ii++) {
                        int data = Data8b10bNeg[site_iter.GetValue ()][ii];
                        if ((ii % 8) == 0) {
                            printf ("\n  Data[%03d] = ", ii);
                        }
                        printf ("  0x%08x", data);
                    }
                    std::cout << std::endl;
                }
            }
        }


        UnsignedS1D MatchKeySymbols (16/2, 0x02AA02AA);
        MatchKeySymbols[0] = 0x00AE00B9;
        MatchKeySymbols[1] = 0x00A7009B;
        UnsignedS1D ExpectZero (256/2, 0);
        StringS1D   emptySymbolInstr  (1, "");

        DatasetStruct K28_5_Struct        ("Drive", ""    , "K28_5", "COUNT 8032");
        DatasetStruct MatchSymbols_Struct ("Drive", "SRAM", ""     , "COUNT 16");
        DatasetStruct Encoded8b10b_Struct ("Drive", "SRAM", ""     , "COUNT 256, RPT INF");

        DatasetStruct RxTrack              ("Mask"   , ""    , "", "COUNT 8000, TRACK ON");
        DatasetStruct SyncK28_5_Struct     ("Mask"   , ""    , "", "COUNT 16  , TRACK ON, SYNC ON");
        DatasetStruct MatchKey_Struct      ("Mask"   , "SRAM", "", "COUNT 16  , TRACK ON, MATCH1 ON");
        DatasetStruct Compare_Struct       ("Compare", "SRAM", "", "COUNT 256 , TRACK ON");
        DatasetStruct Acquire_Struct       ("Acquire", "SRAM", "", "COUNT 512 , TRACK ON");

        SERDES.DefineDataset ("K28_5_DS"          , serdesTxPins, K28_5_Struct);
        SERDES.DefineDataset ("MatchSymbols_DS"   , serdesTxPins, MatchSymbols_Struct, MatchKeySymbols, emptySymbolInstr);
        SERDES.DefineDataset ("Encoded8b10bPos_DS", serdesTxPins, Encoded8b10b_Struct, Data8b10bPos   , emptySymbolInstr);
        SERDES.DefineDataset ("Encoded8b10bNeg_DS", serdesTxPins, Encoded8b10b_Struct, Data8b10bNeg   , emptySymbolInstr);

        SERDES.DefineDataset ("RxTrack"          , serdesRxPins    , RxTrack);
        SERDES.DefineDataset ("SyncK28_5_DS"     , serdesRxPins    , SyncK28_5_Struct);
        SERDES.DefineDataset ("MatchKey_DS"      , serdesRxPins    , MatchKey_Struct);
        SERDES.DefineDataset ("CompareTxDis_DS"  , serdesRxPins    , Compare_Struct, ExpectDataTx, emptySymbolInstr);
        SERDES.DefineDataset ("CompareRxDis_DS"  , serdesRxPins    , Compare_Struct, Data8b10bPos, emptySymbolInstr);
        SERDES.DefineDataset ("Acquire_DS_1"     , "SerdesRxLane1P", Acquire_Struct);
        SERDES.DefineDataset ("Acquire_DS_2"     , "SerdesRxLane2P", Acquire_Struct);

        // Use this sequence to test Tx is using Disparity
        SERDES.DefineSequence ("SerdesSendPosDispOn" , serdesTxPins, SERDES_DISPARITY_8B10B, 10);
          SERDES.AddDataset   ("SerdesSendPosDispOn" , "K28_5_DS");
          SERDES.AddDataset   ("SerdesSendPosDispOn" , "MatchSymbols_DS");
          SERDES.AddDataset   ("SerdesSendPosDispOn" , "Encoded8b10bPos_DS");
        SERDES.EndSequence    ("SerdesSendPosDispOn");

        // Use this sequence to Compare Tx using Disparity
        SERDES.DefineSequence ("SerdesCompareTxOnSeq", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesCompareTxOnSeq", serdesRxPins, "0010100111 0010011011 0010101110 0010111001", 1);
          SERDES.AddDataset   ("SerdesCompareTxOnSeq", "RxTrack");
          SERDES.AddDataset   ("SerdesCompareTxOnSeq", "SyncK28_5_DS");
          SERDES.AddDataset   ("SerdesCompareTxOnSeq", "MatchKey_DS");
          SERDES.AddDataset   ("SerdesCompareTxOnSeq", "CompareTxDis_DS");
        SERDES.EndSequence    ("SerdesCompareTxOnSeq");

        RunTime.Breakpoint ("AfterDefine", "TestHsioDisparity: After Define Sequences");

        // -------------------------
        // Test the Tx for disparity.  The disparity engine will take positive symbols and translate them into a
        //   neutral running disparity.  The Tx sequence here will send positive symbols mixed in with neutral
        //   and expect to end up with a neutral running sequence.  The Rx sequence will compare for the expected
        //   neutral running sequence.
        // -------------------------
        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendPosDispOn', 'SerdesCompareTxOnSeq' - Disparity: Tx On, Rx Off ...",
                       serdesTxPins, "SerdesSendPosDispOn", TRUE, serdesRxPins, "SerdesCompareTxOnSeq", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendPosDispOn", TM_PASS, SERDES_STATUS_USER_KEEP_ALIVE);
        /*bool CaptureRunStatus =*/ waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCompareTxOnSeq", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCompareTxOnSeq");
        SERDES.Stop ("SerdesSendPosDispOn");

#if 0   // For Debugging the pattern...
        // Use this sequence to Acquire Tx ... Debug
        SERDES.DefineSequence ("SerdesAcquireSeq", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesAcquireSeq", serdesRxPins, "0010100111 0010011011 0010101110 0010111001", 1);
          SERDES.AddDataset   ("SerdesAcquireSeq", "RxTrack");
          SERDES.AddDataset   ("SerdesAcquireSeq", "SyncK28_5_DS");
          SERDES.AddDataset   ("SerdesAcquireSeq", "MatchKey_DS");
          SERDES.AddDataset   ("SerdesAcquireSeq", "Acquire_DS_1");
          SERDES.AddDataset   ("SerdesAcquireSeq", "Acquire_DS_2");
        SERDES.EndSequence    ("SerdesAcquireSeq");

        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendPosDispOn', 'SerdesAcquireSeq' - Disparity: Tx On, Rx Off ...",
                       serdesTxPins, "SerdesSendPosDispOn", TRUE, serdesRxPins, "SerdesAcquireSeq", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendPosDispOn", TM_PASS, SERDES_STATUS_USER_KEEP_ALIVE);
        bool CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesAcquireSeq", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesAcquireSeq");
        SERDES.Stop ("SerdesSendPosDispOn");

        RunTime.Breakpoint ("AfterRun", "TestHsioDisparity:  After Run");

        if (CaptureRunStatus == false) {
            // std::cout << "  The sequence completed..." << std::endl;
            // The sequence ran to completion with no errors
            checkWaveformData (testResults_, m_details, "SerdesAcquireSeq", "Acquire_DS_1", ExpectDataTx);
            checkWaveformData (testResults_, m_details, "SerdesAcquireSeq", "Acquire_DS_2", ExpectDataTx);

#if 0  // Dump the captured data
            UnsignedM1D acqDataLarge (512/2, 0);
            SERDES.ReadWaveform ("SerdesAcquireSeq", "Acquire_DS_1", acqDataLarge, ExpectDataTx);
            {
                int lengthOfData = acqDataLarge.GetSize ();
                printf ("  Dump of acqDataLarge: Size = %d\n", lengthOfData);
                SiteIter site_iter = ActiveSites.Begin ();
                for (site_iter.Begin (); !site_iter.End (); site_iter++) {
                    printf ("Acq Data for site: %d\n", site_iter.GetValue());
                    for (int ii = 0; ii < lengthOfData; ii++) {
                        int data = acqDataLarge[ii][site_iter.GetValue ()];
                        if ((ii % 8) == 0) {
                            printf ("\n  Acq Data[%d] = ", ii);
                        }
                        printf ("  0x%08x", data);
                    }
                    printf ("\n");
                }
                printf ("\n");
            }
#endif

        } // if
#endif  // Debugging ...

        SERDES.DeleteAllSequences ();

        // -------------------------
        //  Test the Rx Disparity.  Send to the Rx a pattern with negative running disparity symbols.
        //    The Rx will translate the negative disparity symbols so that the pattern will run neutral
        //    before comparing.
        //  If the Capture sequence is just acquiring, it will acquire the raw symbols without being
        //     translated.
        //--------------------------
        // Use this sequence to send negative disparity symbols to Rx...Test Rx is using Disparity
        SERDES.DefineSequence ("SerdesSendNegDispOff" , serdesTxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddDataset   ("SerdesSendNegDispOff" , "K28_5_DS");
          SERDES.AddDataset   ("SerdesSendNegDispOff" , "MatchSymbols_DS");
          SERDES.AddDataset   ("SerdesSendNegDispOff" , "Encoded8b10bNeg_DS");
        SERDES.EndSequence    ("SerdesSendNegDispOff");

        SERDES.DefineSequence ("SerdesCompareRxOnSeq", serdesRxPins, SERDES_DISPARITY_8B10B, 10);
          SERDES.AddMatchWord ("SerdesCompareRxOnSeq", serdesRxPins, "0010100111 0010011011 0010101110 0010111001", 1);
          SERDES.AddDataset   ("SerdesCompareRxOnSeq", "RxTrack");
          SERDES.AddDataset   ("SerdesCompareRxOnSeq", "SyncK28_5_DS");
          SERDES.AddDataset   ("SerdesCompareRxOnSeq", "MatchKey_DS");
          SERDES.AddDataset   ("SerdesCompareRxOnSeq", "CompareRxDis_DS");
        SERDES.EndSequence    ("SerdesCompareRxOnSeq");

        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendNegDispOff', 'SerdesCompareRxOnSeq' - Disparity: Tx Off, Rx On ...",
                       serdesTxPins, "SerdesSendNegDispOff", TRUE, serdesRxPins, "SerdesCompareRxOnSeq", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendNegDispOff", TM_PASS, SERDES_STATUS_USER_KEEP_ALIVE);
        /*CaptureRunStatus =*/ waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesCompareRxOnSeq", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesCompareRxOnSeq");
        SERDES.Stop ("SerdesSendNegDispOff");

        RunTime.Breakpoint ("AfterRun", "TestHsioDisparity:  After Run");


#if 0   // For debugging the pattern ... The Rx when acquiring does not translate the data, it stores it raw.
        // Use this sequence to Acquire Tx ... Debug
        SERDES.DefineSequence ("SerdesAcquireSeq", serdesRxPins, SERDES_DISPARITY_NONE, 10);
          SERDES.AddMatchWord ("SerdesAcquireSeq", serdesRxPins, "0010100111 0010011011 0010101110 0010111001", 1);
          SERDES.AddDataset   ("SerdesAcquireSeq", "RxTrack");
          SERDES.AddDataset   ("SerdesAcquireSeq", "SyncK28_5_DS");
          SERDES.AddDataset   ("SerdesAcquireSeq", "MatchKey_DS");
          SERDES.AddDataset   ("SerdesAcquireSeq", "Acquire_DS_1");
          SERDES.AddDataset   ("SerdesAcquireSeq", "Acquire_DS_2");
        SERDES.EndSequence    ("SerdesAcquireSeq");

        startSequence (testResults_, m_details, "  Start Sequences 'SerdesSendNegDispOff', 'SerdesAcquireSeq' - Disparity: Tx Off, Rx Off ...",
                       serdesTxPins, "SerdesSendNegDispOff", TRUE, serdesRxPins, "SerdesAcquireSeq", TRUE);
        SYS.GenerateTrigger("SysTrigBoth");
        waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendNegDispOff", TM_PASS, SERDES_STATUS_USER_KEEP_ALIVE);
        CaptureRunStatus = waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins, "SerdesAcquireSeq", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
        SERDES.Stop ("SerdesAcquireSeq");
        SERDES.Stop ("SerdesSendNegDispOff");

        RunTime.Breakpoint ("AfterRun", "TestHsioDisparity:  After Run");

        if (CaptureRunStatus == false) {
            // std::cout << "  The sequence completed..." << std::endl;
            // The sequence ran to completion with no errors
            checkWaveformData (testResults_, m_details, "SerdesAcquireSeq", "Acquire_DS_1", Data8b10bPos);
            checkWaveformData (testResults_, m_details, "SerdesAcquireSeq", "Acquire_DS_1", Data8b10bPos);

#if 0  // Dump the captured data
            UnsignedM1D acqDataLarge (512/2, 0);
            SERDES.ReadWaveform ("SerdesAcquireSeq", "Acquire_DS_1", acqDataLarge, Data8b10bPos);
            {
                int lengthOfData = acqDataLarge.GetSize ();
                printf ("  Dump of acqDataLarge: Size = %d\n", lengthOfData);
                SiteIter site_iter = ActiveSites.Begin ();
                for (site_iter.Begin (); !site_iter.End (); site_iter++) {
                    printf ("Acq Data for site: %d\n", site_iter.GetValue());
                    for (int ii = 0; ii < lengthOfData; ii++) {
                        int data = acqDataLarge[ii][site_iter.GetValue ()];
                        if ((ii % 8) == 0) {
                            printf ("\n  Acq Data[%d] = ", ii);
                        }
                        printf ("  0x%08x", data);
                    }
                    printf ("\n");
                }
                printf ("\n");
            }
#endif
        } // if
#endif  // Debugging ...

        std::cout << "Cleaning up ...." << std::endl;

        SERDES.DisconnectTrigger (serdesAllPins);
        SYS.DisconnectSyncRef("SysTrigBoth");
        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences ();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms ();

        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
        }

        std::cout << "=== End of TestHsioDisparity test ===" << std::endl;
        std::cout << std::endl;
} // TEST(TestHsioDisparity)
#endif

#if ENABLE_TEST_USER_DEFINE_SYNC
TEST(TestUserDefinedSync)
{
    //
    // Sync Fail when TxLane4 transmitting negative user defined key or +-K28.5 sync key(SPR150535)
    // Sync only pass at positive user defined key.

    std::cout << std::endl << "=== Start of TestUserDefinedSync test ===" << std::endl;

    PinML serdesRxPins;
    PinML serdesTxPins;
    PinML serdesAllPins;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();


        // TX - SD0 and SD1, RX - SD1 and SD0
        serdesRxPins = "AllSerdesRxLanes4Pins";
        serdesTxPins = "AllSerdesTxLanes4Pins";

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels4Pins");
            CHECK(setupObjects.Valid());
            SERDES.Connect ("AllSerdesRxLanes4Pins+AllSerdesTxLanes4Pins", SERDES_DCL_TO_DUT);
        }

        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels4Pins", "SetupHSIO4Pins", "SerdesSyncTable4Pins");
            CHECK(setupObjects.Valid());

        serdesAllPins = serdesRxPins + serdesTxPins;

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

        // i = 0 transmits +- K28.5 sync with build-in dataset which should fail,
        // i = 1 transmits negative user defined key which should fail
        // i = 2 transmits positive user defined key which should pass
        for (int i = 0; i < 3; i++ ) {
            SERDES.DeleteAllSequences ();
            SERDES.DeleteAllWaveforms ();

            // ---------------------------
            // TX Source -> Bi, RX Source -> Dram Compare
            // ---------------------------

            UnsignedS1D Toggle_10_1k   ((1024 * 1) / 2, 0x02AA02AA);
    //        Toggle_10_1k[10] = 0x02AB02AA;
            UnsignedS1D User_Symbol_0_1k_pass   ((1024 * 1) / 2, 0x027D027D); //027D to test user specified 10 bit sync symbol. Not using build-in K28.5
                                                                         //is to only transmitting positive symbol here. So, we can test negative symbol
                                                                         //works as expected at receiver.0x0182
            UnsignedS1D User_Symbol_0_1k_fail ((1024 * 1) / 2, 0x01820182); //Testing Receiver fail sync when expecting sync word is 0182: negative(027D).

            StringS1D AllRxSymbolInstr (1, "");  // Empty

            DatasetStruct RxTrack_8k           ("Mask",    "",     "",       "TRACK ON, COUNT 8192");
            DatasetStruct RxSync_1k            ("Mask",    "",     "",       "TRACK ON, SYNC ON, COUNT 1024");
            DatasetStruct RxMatch_256          ("Mask",    "",     "",       "TRACK ON, MATCH1 ON, COUNT 256");
            DatasetStruct DramRxComp           ("Compare", "SRAM", "",       "TRACK ON");
            DatasetStruct DramRxAcq            ("Acquire", "SRAM", "",       "TRACK ON, COUNT 512");

            SERDES.DefineDataset ("SerdesRxTrack_8k",      serdesRxPins,     RxTrack_8k);
            SERDES.DefineDataset ("SerdesRxSync_1k",       serdesRxPins,     RxSync_1k);
            SERDES.DefineDataset ("SerdesRxMatch_256",     serdesRxPins,     RxMatch_256);
            SERDES.DefineDataset ("RxDramCompare_10_1k",   serdesRxPins,     DramRxComp, Toggle_10_1k,   AllRxSymbolInstr);

            SERDES.DefineSequence ("SerdesCaptureSeqCompareDram1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
              SERDES.AddMatchWord ("SerdesCaptureSeqCompareDram1", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
              SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxTrack_8k");
              SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxSync_1k");
              SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxMatch_256");
    //          SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "RxDramCompare_10_1k");
            SERDES.EndSequence ("SerdesCaptureSeqCompareDram1");

            DatasetStruct BiToggle_10_8k   ("Drive", "", "TOGGLE", "COUNT 8192");
            DatasetStruct BiToggle_10_2k   ("Drive", "", "TOGGLE", "COUNT 2048");
            DatasetStruct BiK28_5_1k       ("Drive", "", "K28_5",  "COUNT 0x400");
            DatasetStruct UserDefinedSync_1k       ("Drive", "SRAM", "",  "COUNT 1024");

            SERDES.DefineDataset ("SerdesTxBiToggle_8k", serdesTxPins, BiToggle_10_8k);
            SERDES.DefineDataset ("SerdesTxBiToggle_2k", serdesTxPins, BiToggle_10_2k);

            // Only transmit special user symbol at Lane4
            PinML serdesTxLane4 = "SerdesTxLane4";
            PinML serdesRxLane4 = "SerdesRxLane4";
            StringS1D AllTxSymbolInstr (1, "");  // Empty

            if (i == 2) {      // passing with matching sync word
                SERDES.DefineDataset("SerdesTxUserDefinedSync_1k", serdesTxLane4, UserDefinedSync_1k, User_Symbol_0_1k_pass, AllTxSymbolInstr);
                SERDES.DefineDataset ("SerdesTxBiK28_5_1k",  serdesTxPins - serdesTxLane4, BiK28_5_1k);
            }
            else if (i == 1) { // fail with negative sync word
                SERDES.DefineDataset("SerdesTxUserDefinedSync_1k", serdesTxLane4, UserDefinedSync_1k, User_Symbol_0_1k_fail, AllTxSymbolInstr);
                SERDES.DefineDataset ("SerdesTxBiK28_5_1k",  serdesTxPins - serdesTxLane4, BiK28_5_1k);
            } else {           // +- K28.5 will not match SPR150535
                SERDES.DefineDataset ("SerdesTxBiK28_5_1k",  serdesTxPins                , BiK28_5_1k); //
            }
            SERDES.DefineSequence ("SerdesSendSeqBi", serdesTxPins, SERDES_DISPARITY_NONE, 10);
              SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_8k");
              SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiK28_5_1k");
              if ( i != 0 ) SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxUserDefinedSync_1k");
              SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_2k");
              SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_2k");
            SERDES.EndSequence ("SerdesSendSeqBi");

            RunTime.Breakpoint ("AfterDefine", "TestUserDefinedSync: After Define Sequences");

            // Turn on the DUT supplies so that we will get data out of the TX pins
            const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
            HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

            // Setup the Triggers
            // connect CPU trigger to syncref "SysTrig"
            SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
            SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

            startSequence (testResults_, m_details, "Start User defined Sync...", serdesTxPins, "SerdesSendSeqBi", TRUE, serdesRxPins, "SerdesCaptureSeqCompareDram1", TRUE);
            SYS.GenerateTrigger("SysTrigBoth");
            waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqBi", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
            if ( i < 2 ) { // first two syncs should fail to sync
                checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareDram1", "", TM_TIMEOUT);
                checkErrorCodeFromWait(testResults_,m_details,serdesRxLane4,SERDES_STATUS_SYNC_KEY_TIMEOUT);
            }
            else {         // last one should pass sync and reach HKA
                checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareDram1", "", TM_PASS);
                checkErrorCodeFromWait(testResults_,m_details,serdesRxLane4,SERDES_STATUS_HOME_KEEP_ALIVE);
            }
           //  waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins - serdesRxLane4, "SerdesCaptureSeqCompareDram1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
            SERDES.Stop ("SerdesCaptureSeqCompareDram1");
            SERDES.Stop ("SerdesSendSeqBi");
            RunTime.Breakpoint ("AfterRun", "TestUserDefinedSync: After Run ");

            std::cout << "Cleaning up ...." << std::endl;
            SERDES.DisconnectTrigger (serdesAllPins);
            SYS.DisconnectSyncRef("SysTrigBoth");
            std::cout << "  Delete all sequences ...." << std::endl;
            SERDES.DeleteAllSequences ();
            std::cout << "  Delete all waveforms ...." << std::endl;
            SERDES.DeleteAllWaveforms ();
        }

        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels4Pins");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
            SERDES.Initialize(serdesRxPins+serdesTxPins);
        }


        std::cout << "=== End of TestUserDefinedSync test ===" << std::endl;
        std::cout << std::endl;
}
#endif

#if ENABLE_TEST_ADD_SYNC_WORD_API
TEST(TestAddSyncWordAPI)
{
    //
    // Sync Fail when TxLane4 transmitting negative user defined key or +-K28.5 sync key(SPR150535)
    // Sync only pass at positive user defined key.

    std::cout << std::endl << "=== Start of TestAddSyncWordAPI test ===" << std::endl;

    PinML serdesRxPins;
    PinML serdesTxPins;
    PinML serdesAllPins;

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();


        // TX - SD0 and SD1, RX - SD1 and SD0
        serdesRxPins = "AllSerdesRxLanes4Pins";
        serdesTxPins = "AllSerdesTxLanes4Pins";

        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels4Pins");
            CHECK(setupObjects.Valid());
            SERDES.Connect ("AllSerdesRxLanes4Pins+AllSerdesTxLanes4Pins", SERDES_DCL_TO_DUT);
        }

        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels4Pins", "SetupHSIO4Pins", "SerdesSyncTable4Pins");
            CHECK(setupObjects.Valid());

        serdesAllPins = serdesRxPins + serdesTxPins;

        bool connectedToTester = evc_RunTime::ConnectedToTester();

        FloatS tVal = 1.0e-3;
        SERDES.SetTimeout (tVal);

	// ii = 0 pass: serdesTxLane1 transmit K28.1; serdesRxLane1 expect K28.1;
	//              serdesTxLane2 transmit K28.5; serdesRxLane2 expect K28.5;
        //              serdesTxLane3 transmit K28.7; serdesRxLane3 expect K28.7;
        //              serdesTxLane4 transmit SyncWordFromPinType; serdesRxLane4 expect SyncWordFromPinType;

	// ii = 1 fail: serdesTxLane1 transmit K28.1; serdesRxLane1 expect K28.7;
	//              serdesTxLane2 transmit K28.5; serdesRxLane2 expect K28.5;
        //              serdesTxLane3 transmit K28.7; serdesRxLane3 expect K28.1;
        //              serdesTxLane4 transmit SyncWordFromPinType; serdesRxLane4 expect SyncWordFromPinType;
        for (int ii = 0; ii < 2; ii++ ) {
            SERDES.DeleteAllSequences ();
            SERDES.DeleteAllWaveforms ();

            // ---------------------------
            // TX Source -> Bi, RX Source -> Dram Compare
            // ---------------------------

            UnsignedS1D Toggle_10_1k   ((1024 * 1) / 2, 0x02AA02AA);
            UnsignedS1D User_Symbol_0_1k_pass   ((1024 * 1) / 2, 0x027D027D); //027D to test user specified 10 bit sync symbol. Not using build-in K28.5
                                                                         //is to only transmitting positive symbol here. So, we can test negative symbol
                                                                         //works as expected at receiver.0x0182
            UnsignedS1D User_Symbol_0_1k_fail ((1024 * 1) / 2, 0x01820182); //Testing Receiver fail sync when expecting sync word is 0182: negative(027D).

	    UnsignedS1D K28_1_in_Toggle_1k   ((1024 * 1) / 2, 0x02AA02AA); // toggle
	    K28_1_in_Toggle_1k[485] = 0x02AA0183; // 0x183 = 0b0110000011 = K28_1
	    UnsignedS1D K28_7_in_Toggle_1k   ((1024 * 1) / 2, 0x02AA02AA);
	    K28_7_in_Toggle_1k[398] = 0x007c02AA;  // 0x7c = 0b0001111100 = K28_7

            StringS1D AllRxSymbolInstr (1, "");  // Empty

            PinML serdesRxLane1 = "SerdesRxLane1";
            PinML serdesRxLane3 = "SerdesRxLane3";

            DatasetStruct RxTrack_8k           ("Mask",    "",     "",       "TRACK ON, COUNT 8192");
            DatasetStruct RxSync_1k            ("Mask",    "",     "",       "TRACK ON, SYNC ON, COUNT 1024");
            DatasetStruct RxMatch_256          ("Mask",    "",     "",       "TRACK ON, MATCH1 ON, COUNT 256");
            DatasetStruct DramRxComp           ("Compare", "SRAM", "",       "TRACK ON");
            DatasetStruct DramRxAcq            ("Acquire", "SRAM", "",       "TRACK ON, COUNT 512");

            SERDES.DefineDataset ("SerdesRxTrack_8k",      serdesRxPins,     RxTrack_8k);
            SERDES.DefineDataset ("SerdesRxSync_1k",       serdesRxPins,     RxSync_1k);
            SERDES.DefineDataset ("SerdesRxMatch_256",     serdesRxPins,     RxMatch_256);
            SERDES.DefineDataset ("RxDramCompare_10_1k",   serdesRxPins,     DramRxComp, Toggle_10_1k,   AllRxSymbolInstr);

            SERDES.DefineSequence ("SerdesCaptureSeqCompareDram1", serdesRxPins, SERDES_DISPARITY_NONE, 10);

	    StringS K28_1("0110000011");
	    StringS K28_7("0001111100");
	    if(ii == 0) {
		SERDES.AddSyncWord("SerdesCaptureSeqCompareDram1", serdesRxLane1, K28_1); 
		SERDES.AddSyncWord("SerdesCaptureSeqCompareDram1", serdesRxLane3, K28_7);
	    }
	    else {
		SERDES.AddSyncWord("SerdesCaptureSeqCompareDram1", serdesRxLane1, K28_7); 
		SERDES.AddSyncWord("SerdesCaptureSeqCompareDram1", serdesRxLane3, K28_1);
	    }

	    SERDES.AddMatchWord ("SerdesCaptureSeqCompareDram1", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
	    SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxTrack_8k");
	    SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxSync_1k");
	    SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxMatch_256");
    //          SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "RxDramCompare_10_1k");
            SERDES.EndSequence ("SerdesCaptureSeqCompareDram1");

            DatasetStruct BiToggle_10_8k                      ("Drive", "", "TOGGLE", "COUNT 8192");
            DatasetStruct BiToggle_10_2k                      ("Drive", "", "TOGGLE", "COUNT 2048");
            DatasetStruct UserDefinedK28_1_in_Toggle_1k       ("Drive", "SRAM", "",   "COUNT 1024");
	    DatasetStruct BiK28_5_1k                          ("Drive", "", "K28_5",  "COUNT 1024");
	    DatasetStruct UserDefinedK28_7_in_Toggle_1k       ("Drive", "SRAM", "",   "COUNT 1024");
            DatasetStruct UserDefinedSync_1k                  ("Drive", "SRAM", "",   "COUNT 1024");

            SERDES.DefineDataset ("SerdesTxBiToggle_8k", serdesTxPins, BiToggle_10_8k);
            SERDES.DefineDataset ("SerdesTxBiToggle_2k", serdesTxPins, BiToggle_10_2k);

            // Only transmit special user symbol at Lane4
            PinML serdesTxLane1 = "SerdesTxLane1";
	    PinML serdesTxLane2 = "SerdesTxLane2";
	    PinML serdesTxLane3 = "SerdesTxLane3";
	    PinML serdesTxLane4 = "SerdesTxLane4";

            StringS1D AllTxSymbolInstr (1, "");  // Empty

	    SERDES.DefineDataset ("SerdesTxUserDefinedK28_1_in_Toggle_1k", serdesTxLane1, UserDefinedK28_1_in_Toggle_1k, K28_1_in_Toggle_1k, AllTxSymbolInstr);
	    SERDES.DefineDataset ("SerdesTxBiK28_5_1k",          serdesTxLane2, BiK28_5_1k);
	    SERDES.DefineDataset ("SerdesTxUserDefinedK28_7_in_Toggle_1k", serdesTxLane3, UserDefinedK28_7_in_Toggle_1k, K28_7_in_Toggle_1k, AllTxSymbolInstr);
	    SERDES.DefineDataset ("SerdesTxUserDefinedSync_1k",  serdesTxLane4, UserDefinedSync_1k, User_Symbol_0_1k_pass, AllTxSymbolInstr);
      
	    SERDES.DefineSequence ("SerdesSendSeqBi", serdesTxPins, SERDES_DISPARITY_NONE, 10);

	    SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_8k");

	    SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxUserDefinedK28_1_in_Toggle_1k");
	    SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiK28_5_1k");
	    SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxUserDefinedK28_7_in_Toggle_1k");
	    SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxUserDefinedSync_1k");

            SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_2k");
            SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_2k");
            SERDES.EndSequence ("SerdesSendSeqBi");

            RunTime.Breakpoint ("AfterDefine", "TestUserDefinedSync: After Define Sequences");

            // Turn on the DUT supplies so that we will get data out of the TX pins
            const utl_IPinML iPins = UTL_GetInternalPinML(serdesAllPins);
            HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");

            // Setup the Triggers
            // connect CPU trigger to syncref "SysTrig"
            SYS.ConnectSyncRef("SysTrigBoth", "SysTrigBothRef");
            SERDES.ConnectTrigger (serdesAllPins, "SysTrigBothRef");

            startSequence (testResults_, m_details, "Start User defined Sync...", serdesTxPins, "SerdesSendSeqBi", TRUE, serdesRxPins, "SerdesCaptureSeqCompareDram1", TRUE);
            SYS.GenerateTrigger("SysTrigBoth");
            waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesTxPins, "SerdesSendSeqBi", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
            if ( ii == 0 ) { // pass
                checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareDram1", "", TM_PASS);
                checkErrorCodeFromWait(testResults_,m_details,serdesRxLane1,SERDES_STATUS_HOME_KEEP_ALIVE);
		checkErrorCodeFromWait(testResults_,m_details,serdesRxLane3,SERDES_STATUS_HOME_KEEP_ALIVE);
            }
            else { // fail
                checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareDram1", "", TM_FAIL);
		checkErrorCodeFromWait(testResults_,m_details,serdesRxLane1,SERDES_STATUS_SYNC_KEY_TIMEOUT);
		checkErrorCodeFromWait(testResults_,m_details,serdesRxLane3,SERDES_STATUS_SYNC_KEY_TIMEOUT);
            }
           //  waitForSequenceAndCheckStatus (testResults_, m_details, "", serdesRxPins - serdesRxLane4, "SerdesCaptureSeqCompareDram1", TM_PASS, SERDES_STATUS_HOME_KEEP_ALIVE);
            SERDES.Stop ("SerdesCaptureSeqCompareDram1");
            SERDES.Stop ("SerdesSendSeqBi");
            RunTime.Breakpoint ("AfterRun", "TestUserDefinedSync: After Run ");

            std::cout << "Cleaning up ...." << std::endl;
            SERDES.DisconnectTrigger (serdesAllPins);
            SYS.DisconnectSyncRef("SysTrigBoth");
            std::cout << "  Delete all sequences ...." << std::endl;
            SERDES.DeleteAllSequences ();
            std::cout << "  Delete all waveforms ...." << std::endl;
            SERDES.DeleteAllWaveforms ();
        }
        }
        {
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels4Pins");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
            SERDES.Initialize(serdesRxPins+serdesTxPins);
        }

        std::cout << "=== End of TestAddSyncWordAPI test ===" << std::endl;
        std::cout << std::endl;
}
#endif




