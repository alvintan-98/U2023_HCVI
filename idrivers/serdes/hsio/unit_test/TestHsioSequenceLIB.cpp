//-----------------------------------------------------------------------------
// TestHsioSequenceLIB.cpp
//-----------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>  // Needed for TR_FindSymbol
#endif

#include <algorithm>
#include <vector>

// #include <hwp.h>

#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

#define NEEDS_HELP                      0
#define EXCEPTION_TESTS_ENABLED         1
#define ENABLE_WAVEFORM_TEST            1
#define ENABLE_SEQUENCE_TEST            1
#define ENABLE_MULTIPIN_SEQUENCE_TEST   1
#define ENABLE_MISC_SEQUENCE_TEST       1
#define ENABLE_SYNCREF_TEST             1
#define ENABLE_WAVELET2_TEST            1
#define ENABLE_SDRAMCONFLICT_TEST       1
#define ENABLE_UNDEF_RES_TIMING_SETUP_TEST 1
#define ENABLE_SPR154318                   1

using namespace std;
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

#define RX_KIND 0
#define TX_KIND 1

    bool isVerbose = false; // for debug verbose mode
    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager ();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager ("serdes");

    // return true is on simulator
    bool isSim ()
    {
        static bool isSim = driverMgr->isSimulator ();
        return isSim;
    } // isSim()

    bool getThisWaveletsSettings (StringS sequenceName,
                                  int index,
                                  SerdesWaveletControlSettingsStruct& currentSettings)
    {
        bool status = false;  // No error.

        // Get the current settings for this sequence and wavelet.
        UTL_WAVEFORM_MANAGER *serdesWMPtr = UTL_WAVEFORM_MANAGER::GetSERDESInstance ();
        UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, sequenceName, false);
        if (sequence == NULL) {
            std::cout << "  Error getting this wavelet's settings for sequence ..." << sequenceName
                      << ", wavelet index " << index << ", unable to find the sequence." << std::endl;
            status = true;
            return (status);
        }
        UTL_SERDES_WAVELET *serdes_wavelet = dynamic_cast<UTL_SERDES_WAVELET *>(sequence -> GetWavelet((int) index));
        if (serdes_wavelet == NULL) {
            std::cout << "  Error getting this wavelet's settings for sequence ..." << sequenceName
                      << ", wavelet index " << index << ", unable to find the wavelet." << std::endl;
            status = true;
            return (status);
        }
        currentSettings = serdes_wavelet -> GetSettings();
        return (status);
    }

    bool getThisWaveletsWaveform (StringS sequenceName,
                                  int index,
                                  StringS& waveformName)
    {
        bool status = false;  // No error.

        // Get the current settings for this sequence and wavelet.
        UTL_WAVEFORM_MANAGER *serdesWMPtr = UTL_WAVEFORM_MANAGER::GetSERDESInstance ();
        UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, sequenceName, false);
        if (sequence == NULL) {
            std::cout << "  Error getting this wavelet's settings for sequence ..." << sequenceName
                      << ", wavelet index " << index << ", unable to find the sequence." << std::endl;
            status = true;
            return (status);
        }
        UTL_WAVELET *wavelet = sequence -> GetWavelet((int) index);
        if (wavelet == NULL) {
            std::cout << "  Error getting this wavelet's waveform for sequence ..." << sequenceName
                      << ", wavelet index " << index << ", unable to find the wavelet." << std::endl;
            status = true;
            return (status);
        }
        UTL_WAVEFORM *waveform = wavelet -> GetWaveform();
        if (waveform == NULL) {
            std::cout << "  Error getting this wavelet's waveform for sequence ..." << sequenceName
                      << ", wavelet index " << index << ", unable to find the waveform." << std::endl;
            status = true;
            return (status);
        }
        waveformName = waveform -> GetName ();
        return (status);
    }

    void CreateSendWaveforms (PinML pin)
    {
        UnsignedM1D Toggle_10_1k ((1024 * 1) / 2, 0x02AA02AA);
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
        SERDES.DefineSendWaveform ("Toggle_10_1k", pin, Toggle_10_1k);
        SERDES.DefineSendWaveform ("Toggle_01_2k", pin, Toggle_01_2k);
        SERDES.DefineSendWaveform ("K28_5_4k", pin, K28_5_4k);
        SERDES.DefineSendWaveform ("PerSiteData_256", pin, PerSiteData_256);
        SERDES.DefineSendWaveform ("TxDelete", pin, Toggle_01_2k);
    }

    void CreateMixedSendWaveforms ()
    {
        PinML Tx12Pins = "SerdesTxLane1+SerdesTxLane2";
        PinML Tx34Pins = "SerdesTxLane3+SerdesTxLane4";
        PinML Tx1234Pins = "SerdesTxLane1+SerdesTxLane2+SerdesTxLane3+SerdesTxLane4";

        UnsignedM1D Toggle_10_1k ((1024 * 1) / 2, 0x02AA02AA);
        UnsignedM1D Toggle_01_2k ((1024 * 2) / 2, 0x01550155);
        UnsignedM1D K28_5_4k ((1024 * 4) / 2, 0x0283017C);
        UnsignedM1D PerSiteData_256 ((256) / 2, 0x01550155);
        for (SiteIter si = ActiveSites.Begin (); !si.End (); ++si) {
            UnsignedS1DRef SiteDataArray = PerSiteData_256[*si];
            for (int ii = 0; ii < PerSiteData_256.GetSize (); ii++) {
                SiteDataArray[ii] = ((*si) * 100) + ii;
            } // for (int ii = 0; ii < PerSiteData_256.GetSize (); ii++)
        } // for (SiteIter si = ActiveSites.Begin (); !si.End (); ++si)

        SERDES.DefineSendWaveform ("Tx12Toggle_10_1k", Tx12Pins, Toggle_10_1k);
        SERDES.DefineSendWaveform ("Tx12Toggle_01_2k", Tx12Pins, Toggle_01_2k);
        SERDES.DefineSendWaveform ("Tx12K28_5_4k", Tx12Pins, K28_5_4k);
        SERDES.DefineSendWaveform ("Tx12PerSiteData_256", Tx12Pins, PerSiteData_256);
        SERDES.DefineSendWaveform ("Tx34Toggle_10_1k", Tx34Pins, Toggle_10_1k);
        SERDES.DefineSendWaveform ("Tx34Toggle_01_2k", Tx34Pins, Toggle_01_2k);
        SERDES.DefineSendWaveform ("Tx34K28_5_4k", Tx34Pins, K28_5_4k);
        SERDES.DefineSendWaveform ("Tx34PerSiteData_256", Tx34Pins, PerSiteData_256);
        SERDES.DefineSendWaveform ("TxAllToggle_10_1k", Tx1234Pins, Toggle_10_1k);
        SERDES.DefineSendWaveform ("TxAllToggle_01_2k", Tx1234Pins, Toggle_01_2k);
        SERDES.DefineSendWaveform ("TxAllK28_5_4k", Tx1234Pins, K28_5_4k);
        SERDES.DefineSendWaveform ("TxAllPerSiteData_256", Tx1234Pins, PerSiteData_256);
        SERDES.DefineSendWaveform ("TxDelete", Tx1234Pins, Toggle_01_2k);

    }

    void CreateCaptureWaveforms (PinML pin)
    {
        // Define capture waveforms
        SERDES.DefineCaptureWaveform ("RxTrack_8k", pin, 1024 * 8);
        SERDES.DefineCaptureWaveform ("RxSync_1k", pin, 1024);
        SERDES.DefineCaptureWaveform ("RxMatch_256", pin, 256);
        SERDES.DefineCaptureWaveform ("RxMatchAcq_512", pin, 512);
        SERDES.DefineCaptureWaveform ("RxAcq_1024", pin, 1024);
        SERDES.DefineCaptureWaveform ("RxDelete", pin, 1024);
    }

    void CreateMixedCaptureWaveforms ()
    {
        PinML Rx12Pins = "SerdesRxLane1+SerdesRxLane2";
        PinML Rx34Pins = "SerdesRxLane3+SerdesRxLane4";
        PinML Rx1234Pins = "SerdesRxLane1+SerdesRxLane2+SerdesRxLane3+SerdesRxLane4";

        SERDES.DefineCaptureWaveform ("Rx1MatchAcq_512", "SerdesRxLane1", 512);
        SERDES.DefineCaptureWaveform ("Rx2MatchAcq_512", "SerdesRxLane2", 512);
        SERDES.DefineCaptureWaveform ("Rx3MatchAcq_512", "SerdesRxLane3", 512);
        SERDES.DefineCaptureWaveform ("Rx4MatchAcq_512", "SerdesRxLane4", 512);
        SERDES.DefineCaptureWaveform ("Rx12Track_8k", Rx12Pins, 1024 * 8);
        SERDES.DefineCaptureWaveform ("Rx12Sync_1k", Rx12Pins, 1024);
        SERDES.DefineCaptureWaveform ("Rx12Match_256", Rx12Pins, 256);
        SERDES.DefineCaptureWaveform ("Rx34Track_8k", Rx34Pins, 1024 * 8);
        SERDES.DefineCaptureWaveform ("Rx34Sync_1k", Rx34Pins, 1024);
        SERDES.DefineCaptureWaveform ("Rx34Match_256", Rx34Pins, 256);
        SERDES.DefineCaptureWaveform ("RxAllTrack_8k", Rx1234Pins, 1024 * 8);
        SERDES.DefineCaptureWaveform ("RxAllSync_1k", Rx1234Pins, 1024);
        SERDES.DefineCaptureWaveform ("RxAllMatch_256", Rx1234Pins, 256);
        SERDES.DefineCaptureWaveform ("RxAllMatch_512", Rx1234Pins, 512);
        SERDES.DefineCaptureWaveform ("RxDelete", Rx1234Pins, 1024);
    }

    void checkWaveformNames (UnitTest::TestResults& testResults_,
                             const UnitTest::TestDetails& m_details,
                             PinM pin,
                             StringS1D expectedWaveformNames)
    {
        StringS1D waveformNames;
        waveformNames = SERDES.GetWaveformNames (pin);
        if (waveformNames.GetSize () < 1) {
            // There's nothing to see...
            return;
        }
        //      PrintWaveformNames ("    Waveform name: ", waveformNames); // Should be empty
		std::vector<std::string> expected, waveform;
        RStringS1DIter name_iter = waveformNames.Begin ();
        RStringS1DIter expect_iter = expectedWaveformNames.Begin ();
        for (name_iter.Begin (); !name_iter.End (); ++name_iter, ++expect_iter) {
			expected.push_back((const char *)*expect_iter);
			waveform.push_back((const char *)*name_iter);
		}
		std::sort(expected.begin(), expected.end());
		std::sort(waveform.begin(), waveform.end());
		auto eItr = expected.begin();
		for (auto itr = waveform.begin(); itr != waveform.end(); ++itr, ++eItr) {
            CHECK(*itr == *eItr);
            if (*itr != *eItr) {
                std::cout << "  Error Checking defined waveforms ..." << std::endl;
                std::cout << "    Waveform name = " << *itr << ", expected " << *eItr << std::endl;
            }
        } // for (name_iter.Begin(); !name_iter.End(); name_iter++)
    }

	int getExpectedSequenceNameIndex(StringS1D expectedSequenceNames, StringS sequenceName)
	{
	int i = 0;
	RStringS1DIter name_iter = expectedSequenceNames.Begin ();
	for (name_iter.Begin (); !name_iter.End (); ++name_iter, ++i) {
			if(*name_iter == sequenceName) 
				return i;
		}
		return -1;
	}


    void checkSequenceNamesAndWaveletCount (UnitTest::TestResults& testResults_,
                                            const UnitTest::TestDetails& m_details,
                                            PinM pin,
                                            StringS1D expectedSequenceNames,
                                            UnsignedS1D expectedWaveletCount)
    {
        StringS1D sequenceNames;
        sequenceNames = SERDES.GetSequenceNames (pin);
        if (sequenceNames.GetSize () < 1) {
            // There's nothing to see...
            return;
        }
        //      PrintSequenceNamesAndWaveletCount ("    Sequence name: ", sequenceNames);
        StringS1D seqNames = sequenceNames;
        RStringS1DIter name_iter = seqNames.Begin ();
        for (name_iter.Begin (); !name_iter.End (); ++name_iter) {
		  int i = getExpectedSequenceNameIndex(expectedSequenceNames, *name_iter);
		  CHECK (i != -1);
		  if (i == -1) {
			  std::cout << "  Error Checking sequence names ..." << std::endl;
			  std::cout << "    Sequence name = " << *name_iter << "is not found expected Sequence Names" << std::endl;
		  }
		  else
		  {
			  UnsignedS waveletCount = SERDES.GetSeqEntryCount (*name_iter);
			  CHECK(waveletCount == expectedWaveletCount[i]);
			  if (waveletCount != expectedWaveletCount[i]) {
				  std::cout << "  Error Checking wavelet counts ..." << std::endl;
				  std::cout << "    Wavelet count = " << waveletCount << ", expected " << expectedWaveletCount[i] << std::endl;
			  }
		  }
        } // for (name_iter.Begin(); !name_iter.End(); name_iter++)
    }

    void checkWaveletSettings (UnitTest::TestResults& testResults_,
                               const UnitTest::TestDetails& m_details,
                               PinM pin,
                               StringS sequenceName,
                               int index,
                               SerdesWaveletControlSettingsStruct expectSettings)

    {

#if 1
        // Get the current settings for this sequence and wavelet.
        SerdesWaveletControlSettingsStruct currentSettings;
        if (getThisWaveletsSettings (sequenceName, index, currentSettings) == false) {
            return;
        }

        // dumpSettings (currentSettings);

        CHECK(currentSettings.WaveformName == expectSettings.WaveformName);
        if (currentSettings.WaveformName != expectSettings.WaveformName) {
            std::cout << "  Error Checking wavelet WaveformName setting for sequence ..." << sequenceName
                      << ", Index " << index << std::endl;
            std::cout << "    Wavelet WaveformName = " << currentSettings.WaveformName
                      << ", expected " << expectSettings.WaveformName << std::endl;
        }
        CHECK(currentSettings.Repeat == expectSettings.Repeat);
        if (currentSettings.Repeat != expectSettings.Repeat) {
            std::cout << "  Error Checking wavelet Repeat setting for sequence ..." << sequenceName
                      << ", Index " << index << std::endl;
            std::cout << "    Wavelet Repeat = " << currentSettings.Repeat
                      << ", expected " << expectSettings.Repeat << std::endl;
        }
        CHECK(currentSettings.Subrate == expectSettings.Subrate);
        if (currentSettings.Subrate != expectSettings.Subrate) {
            std::cout << "  Error Checking wavelet Subrate setting for sequence ..." << sequenceName
                      << ", Index " << index << std::endl;
            std::cout << "    Wavelet Subrate = " << currentSettings.Subrate
                      << ", expected " << expectSettings.Subrate << std::endl;
        }
        CHECK(currentSettings.MatchWord == expectSettings.MatchWord);
        if (currentSettings.MatchWord != expectSettings.MatchWord) {
            std::cout << "  Error Checking wavelet MatchWord setting for sequence ..." << sequenceName
                      << ", Index " << index << std::endl;
            std::cout << "    Wavelet MatchWord = " << currentSettings.MatchWord
                      << ", expected " << expectSettings.MatchWord << std::endl;
        }
        CHECK(currentSettings.Track == expectSettings.Track);
        if (currentSettings.Track != expectSettings.Track) {
            std::cout << "  Error Checking wavelet Track setting for sequence ..." << sequenceName
                      << ", Index " << index << std::endl;
            std::cout << "    Wavelet Track = " << currentSettings.Track
                      << ", expected " << expectSettings.Track << std::endl;
        }
        CHECK(currentSettings.Acquire == expectSettings.Acquire);
        if (currentSettings.Acquire != expectSettings.Acquire) {
            std::cout << "  Error Checking wavelet Acquire setting for sequence ..." << sequenceName
                      << ", Index " << index << std::endl;
            std::cout << "    Wavelet Acquire = " << currentSettings.Acquire
                      << ", expected " << expectSettings.Acquire << std::endl;
        }
        CHECK(currentSettings.Sync == expectSettings.Sync);
        if (currentSettings.Sync != expectSettings.Sync) {
            std::cout << "  Error Checking wavelet Sync setting for sequence ..." << sequenceName
                      << ", Index " << index << std::endl;
            std::cout << "    Wavelet Sync = " << currentSettings.Sync
                      << ", expected " << expectSettings.Sync << std::endl;
        }
        CHECK(currentSettings.OutOfBand == expectSettings.OutOfBand);
        if (currentSettings.OutOfBand != expectSettings.OutOfBand) {
            std::cout << "  Error Checking wavelet OutOfBand setting for sequence ..." << sequenceName
                      << ", Index " << index << std::endl;
            std::cout << "    Wavelet OutOfBand = " << currentSettings.OutOfBand
                      << ", expected " << expectSettings.OutOfBand << std::endl;
        }
        CHECK(currentSettings.Jitter == expectSettings.Jitter);
        if (currentSettings.Jitter != expectSettings.Jitter) {
            std::cout << "  Error Checking wavelet Jitter setting for sequence ..." << sequenceName
                      << ", Index " << index << std::endl;
            std::cout << "    Wavelet Jitter = " << currentSettings.Jitter
                      << ", expected " << expectSettings.Jitter << std::endl;
        }
#endif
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
        // Get the Pin Status
        serdesPM -> ReadProperty (UTL_SERDES_PR_RD_PIN_STATUS, Pins, PinStatus);

//        PrintPinStatusValues (Pins, PinStatus);

        // CHECK the Sequence Executed
        SiteIter site_iter = ActiveSites.Begin ();
        for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
            for (int ii = 0; ii < Pins.GetNumPins (); ii++) {
                CHECK (sequence[site_iter.GetValue()][ii] == executedSequenceName);
                if (sequence[site_iter.GetValue ()][ii] != executedSequenceName) {
                    std::cout << "  Error Checking Sequence Executed on All Serdes Pins..." << std::endl;
                    std::cout << "    Pin: " << Pins[ii].GetName () << " site: " << site_iter.GetValue ()
                              << " = " << sequence[ii][site_iter.GetValue ()]
                              << ", expected " << executedSequenceName << std::endl;
                } //
            } // for (int ii=0; ii<pins.GetNumPins(); ii++)
        } // for (site_iter.Begin(); !site_iter.End(); site_iter++)
    }

    void checkWaitForSequenceResult (UnitTest::TestResults& testResults_,
                          const UnitTest::TestDetails& m_details,
                          StringS sequenceName,
                          StringS waveformName,
                          TMResultM expectedStatus)
    {

        if (waveformName == "") {
            TMResultM result = SERDES.WaitForSequenceResult (sequenceName, expectedStatus);
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                SITE _site = site_iter.GetValue ();
                CHECK (result[_site] == expectedStatus[_site]);
                if (result[_site] != expectedStatus[_site]) {
                    std::cout << "  Error Checking WaitForSequenceResult status on Sequence " << sequenceName
                              << " for site: " << _site << " = " << result[_site]
                              << ", expected " << expectedStatus[_site] << std::endl;
                }
            }
        }
        else {
            TMResultM result = SERDES.WaitForSequenceResult (sequenceName, waveformName, expectedStatus);
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                SITE _site = site_iter.GetValue ();
                CHECK (result[_site] == expectedStatus[_site]);
                if (result[_site] != expectedStatus[_site]) {
                    std::cout << "  Error Checking WaitForSequenceResult status on Sequence " << sequenceName
                              << ", Waveform " << waveformName << " for site: " << _site
                              << " = " << result[_site] << ", expected " << expectedStatus[_site] << std::endl;
                }
            }
        }
    }

    void checkWaitStatus (UnitTest::TestResults& testResults_,
                          const UnitTest::TestDetails& m_details,
                          StringS sequenceName,
                          StringS waveformName,
                          TM_RESULT expectedStatus)
    {

        if (waveformName == "") {
            TMResultM sendWaitStatus = SERDES.WaitForSequenceResult(sequenceName, TM_PASS);
            //PrintWaitStatus (sendWaitStatus);
            //std::cout << "  Checking wait status ..." << std::endl;
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                SITE _site = site_iter.GetValue ();
                CHECK (sendWaitStatus[_site] == expectedStatus);
                if (sendWaitStatus[_site] != expectedStatus) {
                    std::cout << "  Error Checking Wait status on Sequence " << sequenceName
                              << " for site: " << _site << " = " << sendWaitStatus[_site]
                              << ", expected " << expectedStatus << std::endl;
                }
            }
        }
        else {
            TMResultM sendWaitStatus = SERDES.WaitForSequenceResult(sequenceName, waveformName, TM_PASS);
            //PrintWaitStatus (sendWaitStatus);
            //std::cout << "  Checking wait status ..." << std::endl;
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                SITE _site = site_iter.GetValue ();
                CHECK (sendWaitStatus[_site] == expectedStatus);
                if (sendWaitStatus[_site] != expectedStatus) {
                    std::cout << "  Error Checking Wait status on Sequence " << sequenceName
                              << ", Waveform " << waveformName << " for site: " << _site
                              << " = " << sendWaitStatus[_site] << ", expected " << expectedStatus << std::endl;
                }
            }
        }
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
        SiteIter site_iter = ActiveSites.Begin ();
        for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
            for (int ii = 0; ii < Pins.GetNumPins (); ii++) {
                CHECK (sendErrorCode[site_iter.GetValue()][ii] == expectedCode);
                if (sendErrorCode[site_iter.GetValue ()][ii] != expectedCode) {
                    std::cout << "  Error Check Error Code from Wait for pin: " << Pins[ii].GetName ()
                              << " site: " << site_iter.GetValue ()
                              << " = " << sendErrorCode[site_iter.GetValue ()][ii]
                              << ", expected " << expectedCode << std::endl;
                } //
            } // for (int ii=0; ii<pins.GetNumPins(); ii++)
        } // for (site_iter.Begin(); !site_iter.End(); site_iter++)
    }

    void checkConnectPath (UnitTest::TestResults& testResults_,
                           const UnitTest::TestDetails& m_details,
                           PinML Pins,
                           CONNECT_STATE expectedState)
    {

        ConnectStateM1D pinsConnectPath;
        pinsConnectPath = SERDES.GetConnectState (Pins, SERDES_DCL_TO_DUT);

        //    PrintConnectValues (serdesAllPins, pinsConnectPath);

        // CHECK the connect path
        SiteIter site_iter = ActiveSites.Begin ();
        for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
            for (int ii = 0; ii < Pins.GetNumPins (); ii++) {
                CHECK (pinsConnectPath[site_iter.GetValue()][ii] == expectedState);
                if (pinsConnectPath[site_iter.GetValue ()][ii] != expectedState) {
                    std::cout << "Error Checking connect path ..." << std::endl;
                    std::cout << "  Connect state for pin: " << Pins[ii].GetName ()
                              << " site: " << site_iter.GetValue ()
                              << " = " << pinsConnectPath[site_iter.GetValue ()][ii]
                              << ", expected " << expectedState << std::endl;
                }
            } // for (int ii=0; ii<pins.GetNumPins(); ii++)
        } // for (site_iter.Begin(); !site_iter.End(); site_iter++)
    }

    void checkTriggerConnectState (UnitTest::TestResults& testResults_,
                                   const UnitTest::TestDetails& m_details,
                                   PinM pin, ConnectStateM value, ConnectStateM expectValue)
    {
        CHECK (value == expectValue);
        if (value != expectValue) {
            std::cout << "  Error Check Trigger Connect State for pin: " << pin.GetName ()
                      << " = " << value << ", expected " << expectValue << std::endl;
        }
//        PrintConnectValue (pin, value);
    }

    void checkTriggerConnectStates (UnitTest::TestResults& testResults_,
                                   const UnitTest::TestDetails& m_details,
                                   PinML pins, ConnectStateM1D values, ConnectStateM1D expectValues)
    {
        SiteIter site_iter = ActiveSites.Begin ();
        for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
            for (int ii = 0; ii < pins.GetNumPins (); ii++) {
                CHECK (values[site_iter.GetValue ()][ii] == expectValues[site_iter.GetValue ()][ii]);
                if (values[site_iter.GetValue ()][ii] != expectValues[site_iter.GetValue ()][ii]) {
                    std::cout << "  Error Check Trigger Connect State for pin: " << pins[ii].GetName ()
                              << " = " << values[ii][site_iter.GetValue ()]
                              << ", expected " << expectValues[site_iter.GetValue ()][ii] << std::endl;
                }
            } // for (int ii=0; ii<pins.GetNumPins(); ii++)
        } // for (site_iter.Begin(); !site_iter.End(); site_iter++)
//        PrintConnectValues (pins, values);
    }

    void checkSyncRefValue (UnitTest::TestResults& testResults_,
                            const UnitTest::TestDetails& m_details,
                            PinM pin, StringS value, StringS expectValue)
    {
        CHECK (value == expectValue);
        if (value != expectValue) {
            std::cout << "  Error Check Trigger Sync Ref for pin: " << pin.GetName ()
                    << " = " << value << ", expected " << expectValue << std::endl;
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
                std::cout << "  Error Check Trigger Sync Ref for pin: " << pins[ii].GetName ()
                          << " = " << syncRefs[ii] << ", expected " << expectSyncRefs[ii] << std::endl;
            } //
        } // for (int ii=0; ii<pins.GetNumPins(); ii++)
//        PrintSyncRefValues (pins, syncRefs);
    }

    void CreateSequence (int whichKind, const StringS& seqName,
                         const PinML& pins, const SERDES_DISPARITY& disparity,
                         const UnsignedS& symbolLength, int numWavelets)
    {

        //    std::cout << "DefineSequence " << seqName << std::endl;
        SERDES.DefineSequence (seqName, pins, disparity, symbolLength);
        if (whichKind == RX_KIND) { // Rx pins
            SERDES.AddWavelet (seqName, "RxTrack_8k", "TRACK ON");
            if (numWavelets >= 2) {
                SERDES.AddWavelet (seqName, "RxSync_1k", "TRACK ON, SYNC ON");
            }
            if (numWavelets >= 3) {
                SERDES.AddMatchWord (seqName, pins, "1100000101 0011111010 1100000101 0011111010", 1);
                SERDES.AddWavelet (seqName, "RxMatch_256", "TRACK ON, CMODE ACQ, MATCH1 ON");
            }
            if (numWavelets >= 4) {
                SERDES.AddWavelet (seqName, "RxMatchAcq_512", "TRACK ON, CMODE ACQ, MATCH1 ON");
            }
            if (numWavelets >= 5) {
                SERDES.AddWavelet (seqName, "RxDelete", "TRACK ON");
            }
        }
        else { // Tx pins
            SERDES.AddWavelet (seqName, "Toggle_10_1k", "RPT 8");
            if (numWavelets >= 2) {
                SERDES.AddWavelet (seqName, "K28_5_4k", "RPT 1");
            }
            if (numWavelets >= 3) {
                SERDES.AddWavelet (seqName, "PerSiteData_256", "RPT 4");
            }
            if (numWavelets >= 4) {
                SERDES.AddWavelet (seqName, "Toggle_01_2k", "RPT 1");
            }
            if (numWavelets >= 5) {
                SERDES.AddWavelet (seqName, "TxDelete", "RPT 1");
            }
        }
        //    std::cout << "EndSequence " << seqName << std::endl;
        SERDES.EndSequence (seqName);
    }

    void doMoreErrorCodeAPI (UnitTest::TestResults& testResults_,
                             const UnitTest::TestDetails& m_details)
    {

        // Check the rest of the ReadStatus API --
        //   ReadStatus (Pin)
        //   ReadStatus (Pin, simData)
        //   ReadStatus (Pins)
        PinM  singlePin  = "SerdesRxLane1P";
        PinML serdesPins = "SerdesTxLane1+SerdesRxLane1";

        SerdesStatusM sendErrorCode;

        SerdesStatusM simStatusCodeIdle (SERDES_STATUS_IDLE);
        sendErrorCode = SERDES.ReadStatus (singlePin, simStatusCodeIdle);

        // CHECK the Capture error code - Single pin, no simData
        SiteIter site_iter = ActiveSites.Begin ();
        for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
            CHECK (sendErrorCode[site_iter.GetValue()] == simStatusCodeIdle[site_iter.GetValue()]);
            if (sendErrorCode[site_iter.GetValue ()] != simStatusCodeIdle[site_iter.GetValue()]) {
                std::cout << "  Error Check Serdes Status Error Code - Single pin, no simData: "
                          << " site: " << site_iter.GetValue ()
                          << " = " << sendErrorCode[site_iter.GetValue ()]
                          << ", expected " << simStatusCodeIdle[site_iter.GetValue()] << std::endl;
            } // if (sendErrorCode[site_iter.GetValue ()] ...
        } // for (site_iter.Begin(); !site_iter.End(); site_iter++)

        SerdesStatusM simStatusCodeKa (SERDES_STATUS_USER_KEEP_ALIVE);
        sendErrorCode = SERDES.ReadStatus (singlePin, simStatusCodeKa);

        // CHECK the Capture error code - Single pin, simData
        SiteIter site_iter2 = ActiveSites.Begin ();
        for (site_iter2.Begin (); !site_iter2.End (); ++site_iter2) {
            CHECK (sendErrorCode[site_iter2.GetValue()] == simStatusCodeKa[site_iter2.GetValue()]);
            if (sendErrorCode[site_iter2.GetValue ()] != simStatusCodeKa[site_iter2.GetValue()]) {
                std::cout << "  Error Check Serdes Status Error Code - Single pin, simData: "
                          << " site: " << site_iter2.GetValue ()
                          << " = " << sendErrorCode[site_iter2.GetValue ()]
                          << ", expected " << simStatusCodeKa[site_iter2.GetValue()] << std::endl;
            } // if (sendErrorCode[site_iter2.GetValue ()] ...
        } // for (site_iter2.Begin(); !site_iter2.End(); site_iter2++)

        SerdesStatusM1D sendErrorCodePins;
        SerdesStatusM1D simStatusCodeIdleM1D ( SERDES_STATUS_IDLE);
        sendErrorCodePins = SERDES.ReadStatus (serdesPins, simStatusCodeIdleM1D);

        // CHECK the Capture error code - Multi pin, no simData
        SiteIter site_iter3 = ActiveSites.Begin ();
        for (site_iter3.Begin (); !site_iter3.End (); ++site_iter3) {
            for (int ii = 0; ii < serdesPins.GetNumPins (); ii++) {
                CHECK (sendErrorCodePins[site_iter3.GetValue()][ii] == simStatusCodeIdleM1D[site_iter3.GetValue()][ii]);
                if (sendErrorCodePins[site_iter3.GetValue ()][ii] != simStatusCodeIdleM1D[site_iter3.GetValue()][ii]) {
                    std::cout << "  Error Check Serdes Status Error Code - Multi pin, no simData for pin: " << serdesPins[ii].GetName ()
                              << " site: " << site_iter3.GetValue ()
                              << " = " << sendErrorCodePins[site_iter3.GetValue ()][ii]
                              << ", expected " << simStatusCodeIdleM1D[site_iter3.GetValue()][ii] << std::endl;
                } //
            } // for (int ii=0; ii<pins.GetNumPins(); ii++)
        } // for (site_iter3.Begin(); !site_iter3.End(); site_iter3++)


    }

    void checkWaveletInstructions (UnitTest::TestResults& testResults_,
                                   const UnitTest::TestDetails& m_details,
                                   StringS sequenceName,
                                   int index,
                                   bool bAllSettings,
                                   StringS expectInstructions)

    {
        CHECK (0 == 0);
        StringS currentInstructions;
        currentInstructions = SERDES.GetSeqEntrySettings (sequenceName, index, bAllSettings);
//        std::cout << "  checkWaveletInstructions() :" << std::endl;
//        std::cout << "     currentInstructions  = '" << currentInstructions << "'" << std::endl;
//        std::cout << "     expectedInstructions = '" << expectInstructions  << "'" << std::endl;

        CHECK(currentInstructions == expectInstructions);
        if (currentInstructions != expectInstructions) {
            std::cout << "  Error Checking wavelet Instructions for sequence ..." << sequenceName
                      << ", Index " << index << std::endl;
            std::cout << "    Wavelet Instruction = '" << currentInstructions
                      << "', expected '" << expectInstructions << "'" << std::endl;
        }
    } // void checkWaveletInstructions ()

} // namespace


// API's
//   DefineSequence
//  *   1. Valid sequence name (Seq1, Seq2, ...)
//  *  -1. Invalid sequence name (Empty, Null)
//  *   2. Valid pins (..., Pin (TxP, TxN, RxP, RxN, RxP+N, TxP+N), MultiplePin, ...)
//  *  -2. Invalid pins (..., NonSerdesPin, NonSerdesPinsWithSerdesPins, MixOfTxRxSerdesPins, ...)
//  *   3. Valid disparity (..., None, 8b10b, ...)
//  *  -3. Invalid disparity (..., tmds, ...)
//  *   4. Valid SymbolLength (..., 10)
//  *  -4. Invalid SymbolLength (..., 8)
//  *   5. Redefinition of Sequence
//  *  -5. Multiple definiiton of Sequence without EndSequence
//   EndSequence
//  *   1. Valid sequence (Seq1, Seq2, ...)
//  *  -1. Invalid sequence (Invalid name, Blank/Null name, Already closed sequence)
//  *  -1. Invalid sequence (Empty??)
//    -2. Invalid sequence definition (Check the physical driver and add the various test)
//        e.g., Multiple Sub-rate changes, 5 Match words, ...
//   DeleteSequence
//  *   1. Delete valid sequence (multiple sequence, out-of-order deletion)
//  *   2. Deleting currrent open sequence (before ending it)
//  *  -1. Delete non-existing sequence
//   GetSequenceNames
//  *   1. Pins = Tx Pin (2 seq), Rx Pin (1 seq), No sequences
//   AddWavelet
//  *   1. Valid Sequence, Valid Setting (Seq1, Setting1) All TX and RX Setting needs checking
//  *   2. Valid set of Pins (pins for defined waveform is subset of pins for defined sequence)
//    -2. Invalid set of Pins (defined waveform is larger than defined sequence,
//           waveform pins not part of defined sequence, not all pins defined in sequence have wavelets)
//    -2. Invalid Sequence name
//    -3. Invalid Setting (e.g., Use TX setting for RX Seq and Use RX setting for TX Seq)
//    -4. Invalid Setting (there seems to be a problem not having an acquire wavelet in sequence)
//   DeleteAllSequences
//  *   1. Delete when > 2 sequences are defined
//  *   2. Delete when 0 sequences are defined
//   GetSeqEntryCount
//  *   1. Valid Sequence (1 wavelet, > 1 wavelet)
//  *  -2. Invalid Sequence name
//   GetSeqEntrySettings
//  *   1. Valid Sequence, Valid Index (1 wavelet, > 1 wavelet)
//  *  -2. Invalid Sequence name
//  *  -3. Invalid Index
//   DefineCaptureWaveform
//  *   1. Valid Name (W1, W2, ...)  // HELP, Jeff : Is there a maximum number of waveforms
//  *  -1. Invalid Name (Empty, Null, ...)
//  *   2. Valid Pins (..., Pin (P, N, P+N), Pins, ...)
//  *  -2. Invalid Pins (..., Pins (Tx, Tx+Rx), NonSerdes, ...)
//  *   3. Valid Symbols (..., 16, 100, 1000000)  // HELP, Jeff : Is 1000000 the max size
//  *  -3. Invalid Symbols (..., < 16, > 16 but non-modulo 4)
//  *   4. Redefinition of Waveform (when not part of any sequence)
//  *  -4. Redefinition of waveform (when part of an existing sequence)
//   DefineSendWaveform
//  *   1. Valid Name (W1, W2, ...)
//  *  -1. Invalid Name (Empty, Null, ...)
//  *   2. Valid Pins (..., Pin (P, N, P+N), Pins, ...)
//  *  -2. Invalid Pins (..., Pins (Rx, Tx+Rx), NonSerdes, ...)
//  *   3. Valid DataArray (..., 16, 100, 1000000)
//  *  -3. Invalid DataArray (..., < 16, > 16 but non-modulo 4)      Note: Minimum length is 8 for the array
//  *   4. Redefinition of Waveform (when not part of any sequence)
//  *  -4. Redefinition of waveform (when part of an existing sequence)
//   ReadWaveform
//     1. Valid Sequence, Waveform, SimData (DataArray == SimData)
//    -2. Invalid Sequence name (Non-existing)
//    -3. Invalid Waveform name (Non-existing within the Sequence)
//    -4. Does not have Acquire flag on it
//     M. Check for different Waveform.NumSymbols and SimData.NumSymbols (Length * 2)
//   DeleteAllWaveforms (Ensure GetSequenceNames () and GetWaveformNames () is empty)
//  *   1. Delete NumWaveforms > 2, NumWaveforms = 0
//  *   2. Delete when atleast one waveform is used in a Sequence
//   DeleteWaveform
//  *   1. Delete NumWaveforms > 2, NumWaveforms = 0
//  *  -2. Delete when atleast one waveform is used in a Sequence
//   GetWaveformNames
//  *   1. Pins = Tx Pin (2 waveforms), Rx Pin (1 waveform), No waveforms

// HELP, Jeff : How do we test a condition that will cause a UTL_ReportError ?
//   Set the environment variable LTX_UT_ERROR_HANDLER Learn
//   Run the UT - this records any error in the .err file
//   When done unset the environment variable.
//   Check in the .err file


#if ENABLE_WAVEFORM_TEST
TEST(TestHsioWaveform)
{
    std::cout << std::endl << "=== Start of TestHsioWaveform test ===" << std::endl;

    //  API's Tested with TestHsioWaveform
    //   DefineCaptureWaveform
    //     1. Valid Name (W1, W2, ...)  // HELP, Jeff : Is there a maximum number of waveforms
    //    -1. Invalid Name (Empty, Null, ...)
    //     2. Valid Pins (..., Pin (P, N, P+N))
    //    -2. Invalid Pins (..., Pins (Tx, Tx+Rx), NonSerdes, ...)
    //     3. Valid Symbols (..., 16, 100, 1000000)  // HELP, Jeff : Is 1000000 the max size
    //    -3. Invalid Symbols (..., < 16, > 16 but non-modulo 4)
    //     4. Redefinition of Waveform (when not part of any sequence)
    //    -4. Redefinition of waveform (when part of an existing sequence)
    //   DefineSendWaveform
    //     1. Valid Name (W1, W2, ...)  // HELP, Jeff : Is there a maximum number of waveforms
    //    -1. Invalid Name (Empty, Null, ...)
    //     2. Valid Pins (..., Pin (P, N, P+N))
    //    -2. Invalid Pins (..., Pins (Rx, Rx+Tx), NonSerdes, ...)
    //     3. Valid Symbols (..., 16, 100, 1000000)  // HELP, Jeff : Is 1000000 the max size
    //    -3. Invalid Symbols (..., < 16, > 16 but non-modulo 4)
    //     4. Redefinition of Waveform (when not part of any sequence)
    //    -4. Redefinition of waveform (when part of an existing sequence)
    //   GetWaveformNames
    //     1. Pins = Tx Pin (2 waveforms), Rx Pin (1 waveform), No waveforms
    //   DeleteWaveform
    //     1. Delete NumWaveforms > 2, NumWaveforms = 0
    //    -2. Delete when at least one waveform is used in a Sequence
    //   DeleteAllWaveforms (Ensure GetSequenceNames () and GetWaveformNames () is empty)
    //     1. Delete NumWaveforms > 2, NumWaveforms = 0
    //     2. Delete when at least one waveform is used in a Sequence

    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms (); // Should be no error

    PinM singlePin;
    PinML serdesPin;
    StringS1D _waveformNames;

    std::cout << "Defining Serdes Capture Waveforms ..." << std::endl;

    //   DefineCaptureWaveform
    //     1. Valid Name (W1, W2, ...)
    //     2. Valid pins (..., Pin (RxP, RxN, RxP+N))
    //     2. Valid Pins (..., Pin (P, N, P+N), Pins, ...)
    //     3. Valid Symbols (..., 16, 100, 1000000)
    //     4. Redefinition of Waveform (when not part of any sequence)

    StringS1D rxExpectWaveformNames (4);
    rxExpectWaveformNames[0] = "";
    rxExpectWaveformNames[1] = "";
    rxExpectWaveformNames[2] = "";
    rxExpectWaveformNames[3] = "";

    singlePin = "SerdesRxLane1P";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    singlePin = "SerdesRxLane1N";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    singlePin = "SerdesRxLane2N";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    // Define a waveform for a P channel with minimum length
    //     1. Valid Names (W1)
    //       2. Valid Pins (..., Pin P)
    //       3. Valid Symbols (..., 16)
    singlePin = "SerdesRxLane1P";
    SERDES.DefineCaptureWaveform ("RxP1", singlePin, 16);
    rxExpectWaveformNames[0] = "RxP1";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    // HELP, Jeff : By defining the P side of the pin should I expect the N side to be defined also?
    singlePin = "SerdesRxLane1N";
    rxExpectWaveformNames[0] = "";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    // Define a second waveform for the P channel with maximum length
    //     1. Valid Names (W1, W2)
    //       2. Valid Pins (..., Pin P)
    //       3. Valid Symbols (..., 1000000)
    singlePin = "SerdesRxLane1P";
    SERDES.DefineCaptureWaveform ("RxP2", singlePin, 1000000);
    rxExpectWaveformNames[0] = "RxP1";
    rxExpectWaveformNames[1] = "RxP2";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    // Define a third waveform for the P channel with modulo 4 length
    //     1. Valid Names (W1, W2, W3)
    //       2. Valid Pins (..., Pin P)
    //       3. Valid Symbols (..., 1024)
    singlePin = "SerdesRxLane1P";
    SERDES.DefineCaptureWaveform ("RxP3", singlePin, 1024);
    rxExpectWaveformNames[2] = "RxP3";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    // Define a waveform for a N channel with modulo 4 length
    //     1. Valid Name (W1)
    //       2. Valid Pins (..., Pin N)
    //       3. Valid Symbols (..., 2048)
    singlePin = "SerdesRxLane2N";
    SERDES.DefineCaptureWaveform ("RxN", singlePin, 1024 * 2);
    rxExpectWaveformNames[0] = "RxN";
    rxExpectWaveformNames[1] = "";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    // Define a waveform for a P+N channel with modulo 4 length
    //     1. Valid Name (W1)
    //       2. Valid Pins (..., Pin P+N)
    //       3. Valid Symbols (..., 2048)
    serdesPin = "SerdesRxLane3";
    SERDES.DefineCaptureWaveform ("RxP+N", serdesPin, 1024 * 2);
    rxExpectWaveformNames[0] = "RxP+N";
    rxExpectWaveformNames[1] = "";
    singlePin = "SerdesRxLane3P";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);
    singlePin = "SerdesRxLane3N";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    // Re-define the second waveform for the P channel with modulo 4 length
    //     1. Valid Names (W1, W2, W3)
    //       2. Valid Pins (..., Pin P)
    //       3. Valid Symbols (..., 1024)
    singlePin = "SerdesRxLane1P";
    SERDES.DefineCaptureWaveform ("RxP2", singlePin, 1024);
    rxExpectWaveformNames[0] = "RxP1";
    rxExpectWaveformNames[1] = "RxP2";
    rxExpectWaveformNames[2] = "RxP3";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    std::cout << "Defining Serdes Send Waveforms ..." << std::endl;
    //   DefineSendWaveform
    //     1. Valid Name (W1, W2, ...)
    //     2. Valid pins (..., Pin (TxP, TxN, TxP+N))
    //     2. Valid Pins (..., Pin (P, N, P+N), Pins, ...)
    //     3. Valid Symbols (..., 16, 100, 1000000)
    //     4. Redefinition of Waveform (when not part of any sequence)

    UnsignedM1D TxP1Symbol (16 / 2, 0x02AA02AA);
    UnsignedM1D TxP2Symbol ((1000000) / 2, 0x01550155);
    UnsignedM1D TxP3Symbol ((1024 * 2) / 2, 0x0283017C);

    StringS1D txExpectWaveformNames (4);
    txExpectWaveformNames[0] = "";
    txExpectWaveformNames[1] = "";
    txExpectWaveformNames[2] = "";
    txExpectWaveformNames[3] = "";

    singlePin = "SerdesTxLane1P";
    checkWaveformNames (testResults_, m_details, singlePin, txExpectWaveformNames);

    // Define a waveform for a P channel with minimum length
    //     1. Valid Names (W1)
    //       2. Valid Pins (..., Pin P)
    //       3. Valid Symbols (..., 16)
    singlePin = "SerdesTxLane1P";
    SERDES.DefineSendWaveform ("TxP1", singlePin, TxP1Symbol);
    txExpectWaveformNames[0] = "TxP1";
    checkWaveformNames (testResults_, m_details, singlePin, txExpectWaveformNames);

    // HELP, Jeff : By defining the P side of the pin should I expect the N side to be defined also?
    singlePin = "SerdesTxLane1N";
    txExpectWaveformNames[0] = "";
    checkWaveformNames (testResults_, m_details, singlePin, txExpectWaveformNames);

    // Define a second waveform for the P channel with maximum length
    //     1. Valid Names (W1, W2)
    //       2. Valid Pins (..., Pin P)
    //       3. Valid Symbols (..., 1000000)
    singlePin = "SerdesTxLane1P";
    SERDES.DefineSendWaveform ("TxP2", singlePin, TxP2Symbol);
    txExpectWaveformNames[0] = "TxP1";
    txExpectWaveformNames[1] = "TxP2";
    checkWaveformNames (testResults_, m_details, singlePin, txExpectWaveformNames);

    // Define a third waveform for the P channel with modulo 4 length
    //     1. Valid Names (W1, W2, W3)
    //       2. Valid Pins (..., Pin P)
    //       3. Valid Symbols (..., 1024)
    singlePin = "SerdesTxLane1P";
    SERDES.DefineSendWaveform ("TxP3", singlePin, TxP3Symbol);
    txExpectWaveformNames[2] = "TxP3";
    checkWaveformNames (testResults_, m_details, singlePin, txExpectWaveformNames);

    // Define a waveform for a N channel with modulo 4 length
    //     1. Valid Name (W1)
    //       2. Valid Pins (..., Pin N)
    //       3. Valid Symbols (..., 2048)
    singlePin = "SerdesTxLane2N";
    SERDES.DefineSendWaveform ("TxN", singlePin, TxP1Symbol);
    txExpectWaveformNames[0] = "TxN";
    txExpectWaveformNames[1] = "";
    checkWaveformNames (testResults_, m_details, singlePin, txExpectWaveformNames);

    // Re-define the second waveform for the P channel with modulo 4 length
    //     1. Valid Names (W1, W2, W3)
    //       2. Valid Pins (..., Pin P)
    //       3. Valid Symbols (..., 1024)
    singlePin = "SerdesTxLane1P";
    SERDES.DefineSendWaveform ("TxP2", singlePin, TxP3Symbol);
    txExpectWaveformNames[0] = "TxP1";
    txExpectWaveformNames[1] = "TxP2";
    txExpectWaveformNames[2] = "TxP3";
    checkWaveformNames (testResults_, m_details, singlePin, txExpectWaveformNames);

    std::cout << "Deleting Waveforms ..." << std::endl;
    //   DeleteWaveform
    //     1. Delete NumWaveforms > 2
    SERDES.DeleteWaveform ("RxP2");
    singlePin = "SerdesRxLane1P";
    // Should still be "RxP1", and "RxP3"
    rxExpectWaveformNames[0] = "RxP1";
    rxExpectWaveformNames[1] = "RxP3";
    rxExpectWaveformNames[2] = ""; // Should be empty
    rxExpectWaveformNames[3] = ""; // Should be empty
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    singlePin = "SerdesTxLane1P";
    // Should still be "TxP1", "TxP2", and "TxP3"
    checkWaveformNames (testResults_, m_details, singlePin, txExpectWaveformNames);

    singlePin = "SerdesRxLane2N";
    rxExpectWaveformNames[0] = "RxN";
    rxExpectWaveformNames[1] = ""; // Should be empty
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    //   DeleteAllWaveforms
    //     1. Delete NumWaveforms > 2
    SERDES.DeleteAllWaveforms ();
    singlePin = "SerdesRxLane1P";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);

    singlePin = "SerdesTxLane1P";
    txExpectWaveformNames[0] = ""; // Should be empty
    txExpectWaveformNames[1] = ""; // Should be empty
    txExpectWaveformNames[2] = ""; // Should be empty
    txExpectWaveformNames[3] = ""; // Should be empty
    checkWaveformNames (testResults_, m_details, singlePin, txExpectWaveformNames);

    //   DeleteWaveform
#if NEEDS_HELP
    //     1. Delete NumWaveforms = 0
    //  HELP, Jeff : This produces an fatal error message since the waveform "RxP2" does not exist
    //std::cout << "Delete waveform RxP2" << std::endl;
    SERDES.DeleteWaveform ("RxP2"); // Should be no error
#endif
    //   DeleteAllWaveforms
    //     1. Delete NumWaveforms = 0
    SERDES.DeleteAllWaveforms (); // Should be no error

    if (isSim() == false) {
        // Don't run these on the hardware.
        std::cout << "Cleaning up ..." << std::endl;
        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();
        std::cout << "=== End of TestHsioWaveform test ===" << std::endl;
        return;
    }

    // Exception Tests
#if EXCEPTION_TESTS_ENABLED
    std::cout << "Exception testing of Waveforms ..." << std::endl;
    //   DefineCaptureWaveform
    //    -1. Invalid Name (Empty, Null, ...)
    //    system ("shmem +C31 bits -h ev_serdes_debug 0x3");
#if NEEDS_HELP
    // Causes Unhandled exception: Crash! and terminates the tests
    SERDES.DefineCaptureWaveform ("", "SerdesRxLane1P", 1024);
    SERDES.DefineCaptureWaveform (NULL, "SerdesRxLane1P", 1024);
#endif
    //    -2. Invalid Pins (..., Pins (Tx, Tx+Rx), NonSerdes, ...)
    std::cout << "  Defining Capture Waveforms with invalid pins ..." << std::endl;
    SERDES.DefineCaptureWaveform ("RxP", "SerdesTxLane1P", 1024);
    SERDES.DefineCaptureWaveform ("RxP", "SerdesTxLane1P+SerdesRxLane1P", 1024);
    SERDES.DefineCaptureWaveform ("RxP", "CPU_trig1", 1024);
    //    -3. Invalid Symbols (..., < 16, > 16 but non-modulo 4)
    std::cout << "  Defining Capture Waveforms with invalid symbol length ..." << std::endl;
    SERDES.DefineCaptureWaveform ("RxP", "SerdesRxLane1P", 15);
    SERDES.DefineCaptureWaveform ("RxP", "SerdesRxLane1P", 257);

    //   DefineSendWaveform
    //    -1. Invalid Name (Empty, Null, ...)
#if NEEDS_HELP
    // Causes Unhandled exception: Crash! and terminates the tests
    SERDES.DefineSendWaveform ("", "SerdesTxLane1P", TxP1Symbol);
    SERDES.DefineSendWaveform (NULL, "SerdesTxLane1P", TxP1Symbol);
#endif
    std::cout << "  Defining Send Waveforms with invalid pins ..." << std::endl;
    //    -2. Invalid Pins (..., Pins (Rx, Tx+Rx), NonSerdes, ...)
    SERDES.DefineSendWaveform ("TxP", "SerdesRxLane1P", TxP1Symbol);
    SERDES.DefineSendWaveform ("TxP", "SerdesTxLane1P+SerdesRxLane1P", TxP1Symbol);
    SERDES.DefineSendWaveform ("TxP", "CPU_trig1", TxP1Symbol);
    //    -3. Invalid Symbols (..., < 16, > 16 but non-modulo 4)
    std::cout << "  Defining Send Waveforms with invalid symbol length ..." << std::endl;
    UnsignedM1D TxInvalidSymbol (7, 0x0283017C);
    SERDES.DefineSendWaveform ("TxP", "SerdesTxLane1P", TxInvalidSymbol);
    UnsignedM1D TxInvalidSymbol2 (257, 0x0283017C);
    SERDES.DefineSendWaveform ("TxP", "SerdesTxLane1P", TxInvalidSymbol2);

    SERDES.DeleteAllWaveforms (); // Should be no error

    //    -4. Redefinition of waveform (when part of an existing sequence)
    PinML serdesTxPins = "SerdesTxLane1";
    CreateSendWaveforms (serdesTxPins);
    CreateSequence (TX_KIND, "SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10, 3);
    // Redefine the Send Waveform
#if NEEDS_HELP
    //   Crash!!  Set a breakpoint in serdes.cpp DefineSendWaveform where the serdesWMPtr->Add (waveform) is
    //      and follow it creating the waveform.  Possibly when the new UTL_SERDES_WAVEFORM is created.
    std::cout << "  Re-defining Send Waveforms ..." << std::endl;
    SERDES.DefineSendWaveform ("Toggle_10_1k", "SerdesTxLane1P", TxP1Symbol);
    PinML serdesRxPins = "SerdesRxLane1";
    CreateCaptureWaveforms (serdesRxPins);
    CreateSequence (RX_KIND, "SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10, 3);
    // Redefine the Capture Waveform
    std::cout << "  Re-defining Capture Waveforms ..." << std::endl;
    SERDES.DefineCaptureWaveform ("RxTrack_8k", "SerdesRxLane1P", 1024);
#endif

    //    system ("shmem +C31 bits -h ev_hsio_debug 0x0");
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms (); // Should be no error

#if NEEDS_HELP
    // Did not get the expected error message.
    //   DeleteWaveform
    //    -2. Delete when at least one waveform is used in a Sequence
    PinML serdesTxPins = "SerdesTxLane1";
    CreateSendWaveforms (serdesTxPins);
    CreateSequence (TX_KIND, "SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10, 3);
    // Delete a waveform that is currently being used in a sequence.
    SERDES.DeleteWaveform ("Toggle_10_1k");
#endif // NEEDS_HELP
#endif // EXCEPTION_TESTS_ENABLED
    std::cout << "Cleaning up ..." << std::endl;
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

    std::cout << "=== End of TestHsioWaveform test ===" << std::endl;
}
#endif

#if ENABLE_SEQUENCE_TEST
TEST(TestHsioSequence)
{
    std::cout << std::endl << "=== Start of TestHsioSequence test ===" << std::endl;

    PinML serdesRxPins = "SerdesRxLane1";
    PinML serdesTxPins = "SerdesTxLane1";
    PinML serdesTxMultiPins = "SerdesTxLane1+SerdesTxLane2+SerdesTxLane3+SerdesTxLane4";
    PinML serdesRxMultiPins = "SerdesRxLane1+SerdesRxLane2+SerdesRxLane3+SerdesRxLane4";
    PinML serdesAllPins = serdesRxPins + serdesTxPins;
    PinML allTesterPins = "CPU_trig1+CPU_trig2+CPU_trig3+SerdesTxLane1+SerdesTxLane2+SerdesTxLane3+SerdesTxLane4+SerdesRxLane1+SerdesRxLane2+SerdesRxLane3+SerdesRxLane4";
    PinM singlePin;
    StringS1D _sequenceNames;
    StringS1D _waveformNames;

    // Define capture waveforms
    CreateCaptureWaveforms (serdesRxPins);
    // Define send waveforms
    CreateSendWaveforms (serdesTxPins);

    UnsignedS1D txExpectWaveletCount (5);
    UnsignedS1D rxExpectWaveletCount (5);
    StringS1D txExpectSequenceNames (5);
    StringS1D rxExpectSequenceNames (5);

    // Used for testing Define Sequence with different pin combinations.
    UnsignedM1D TxSymbol ((1024 * 4) / 2, 0x0283017C);
    SERDES.DefineSendWaveform ("TxN", "SerdesTxLane1N", TxSymbol);
    SERDES.DefineSendWaveform ("TxP", "SerdesTxLane1P", TxSymbol);
    SERDES.DefineCaptureWaveform ("RxP", "SerdesRxLane1P", 1024);
    SERDES.DefineCaptureWaveform ("RxN", "SerdesRxLane1N", 1024);

    std::cout << "Defining Send Sequences ..." << std::endl;
#if NEEDS_HELP
    // Create a sequence with no wavelets added.  Causes fatal error
    std::cout << std::endl << "Creating a sequence with no wavelets added causes problems" << std::endl;
    SERDES.DefineSequence ("SerdesSendSeq", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.EndSequence ("SerdesSendSeq");
#endif

    //     2. Valid pins (..., Pin (TxP, TxN, RxP, RxN))
    //     2. Wavelet valid set of Pins (pins for defined waveform is subset of pins for defined sequence)
    CreateSequence (TX_KIND, "SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10, 2);
    SERDES.DefineSequence ("SerdesSendSeq2", "SerdesTxLane1P", SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq2", "TxP", "");
    SERDES.EndSequence ("SerdesSendSeq2");
    SERDES.DefineSequence ("SerdesSendSeq3", "SerdesTxLane1N", SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq3", "TxN", "");
    SERDES.AddWavelet ("SerdesSendSeq3", "TxN", "");
    SERDES.AddWavelet ("SerdesSendSeq3", "TxN", "");
    SERDES.EndSequence ("SerdesSendSeq3");

#if NEEDS_HELP
    // Define sequence with wavelet pin being a subset of sequence pins.
    SERDES.DefineSequence ("SerdesSendSeq4", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq4", "TxN", ""); // If this wasn't 'N' this would work
    SERDES.EndSequence ("SerdesSendSeq4");
#else
    // Define sequence with wavelet pin being a subset of sequence pins.
    SERDES.DefineSequence ("SerdesSendSeq4", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq4", "TxP", "");
    SERDES.EndSequence ("SerdesSendSeq4");
#endif

    // Define sequence with Multipin.
//    UnsignedM2D TxSymbolM2D (serdesTxMultiPins.GetNumPins(), (1024 * 4) / 2, 0x0283017C);
//    SERDES.DefineSendWaveform ("TxAll", serdesTxMultiPins, TxSymbolM2D);
    SERDES.DefineSendWaveform ("TxAll", serdesTxMultiPins, TxSymbol);
    SERDES.DefineSequence ("SerdesSendSeq5", serdesTxMultiPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq5", "TxAll", "");
    SERDES.EndSequence ("SerdesSendSeq5");

    singlePin = "SerdesTxLane1P";
    txExpectWaveletCount[0] = 2; // There should only be 2 wavelets in first sequence
    txExpectWaveletCount[1] = 1; // There should only be 1 wavelets in second sequence
    txExpectWaveletCount[2] = 1; // There should only be 1 wavelets in third sequence
    txExpectWaveletCount[3] = 1; // There should only be 1 wavelets in fourth sequence
    txExpectWaveletCount[4] = 0; // There is only 4 sequences
    txExpectSequenceNames[0] = "SerdesSendSeq1";
    txExpectSequenceNames[1] = "SerdesSendSeq2";
    txExpectSequenceNames[2] = "SerdesSendSeq4";
    txExpectSequenceNames[3] = "SerdesSendSeq5";
    txExpectSequenceNames[4] = "#";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    singlePin = "SerdesTxLane1N";
    txExpectWaveletCount[0] = 2; // There should only be 2 wavelets in first sequence
    txExpectWaveletCount[1] = 3; // There should only be 3 wavelets in second sequence
    txExpectWaveletCount[2] = 1; // There should only be 1 wavelets in third sequence
    txExpectWaveletCount[3] = 1; // There should only be 1 wavelets in fourth sequence
    txExpectWaveletCount[4] = 0; // There is only 4 sequences
    txExpectSequenceNames[0] = "SerdesSendSeq1";
    txExpectSequenceNames[1] = "SerdesSendSeq3";
    txExpectSequenceNames[2] = "SerdesSendSeq4";
    txExpectSequenceNames[3] = "SerdesSendSeq5";
    txExpectSequenceNames[4] = "#";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    singlePin = "SerdesTxLane2P";
    txExpectWaveletCount[0] = 1; // There should only be 1 wavelets in first sequence
    txExpectWaveletCount[1] = 0; // There is only 1 sequences
    txExpectSequenceNames[0] = "SerdesSendSeq5";
    txExpectSequenceNames[1] = "#";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    singlePin = "SerdesTxLane2N";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    singlePin = "SerdesTxLane3P";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    singlePin = "SerdesTxLane3N";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    singlePin = "SerdesTxLane4P";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    singlePin = "SerdesTxLane4N";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    std::cout << "Defining Capture Sequences ..." << std::endl;
#if NEEDS_HELP
    // Create a sequence with no wavelets added.  Causes fatal error
    std::cout << std::endl << "Creating a sequence with no wavelets added causes problems" << std::endl;
    SERDES.DefineSequence ("SerdesCaptureSeq", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.EndSequence ("SerdesCaptureSeq");
#endif

    CreateSequence (RX_KIND, "SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10, 3);
    SERDES.DefineSequence ("SerdesCaptureSeq2", "SerdesRxLane1P", SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq2", "RxP", "TRACK ON, CMODE ACQ");
    SERDES.EndSequence ("SerdesCaptureSeq2");

    SERDES.DefineSequence ("SerdesCaptureSeq3", "SerdesRxLane1N", SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq3", "RxN", "TRACK ON, CMODE ACQ");
    SERDES.EndSequence ("SerdesCaptureSeq3");

    SERDES.DefineSequence ("SerdesCaptureSeq4", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq4", "RxP", "TRACK ON, CMODE ACQ");
    SERDES.EndSequence ("SerdesCaptureSeq4");

    SERDES.DefineCaptureWaveform ("Rx5", "SerdesRxLane1", 1024);
    SERDES.DefineCaptureWaveform ("Rx6", "SerdesRxLane2", 1024);
    SERDES.DefineCaptureWaveform ("Rx7", "SerdesRxLane3", 1024);
    SERDES.DefineCaptureWaveform ("Rx8", "SerdesRxLane4", 1024);

    SERDES.DefineSequence ("SerdesCaptureSeq5", serdesRxMultiPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq5", "Rx5", "TRACK ON, CMODE ACQ");
    SERDES.AddWavelet ("SerdesCaptureSeq5", "Rx6", "TRACK ON, CMODE ACQ");
    SERDES.AddWavelet ("SerdesCaptureSeq5", "Rx7", "TRACK ON, CMODE ACQ");
    SERDES.AddWavelet ("SerdesCaptureSeq5", "Rx8", "TRACK ON, CMODE ACQ");
    SERDES.EndSequence ("SerdesCaptureSeq5");

    singlePin = "SerdesRxLane1P";
    rxExpectWaveletCount[0] = 3; // There should only be 3 wavelets in first sequence
    rxExpectWaveletCount[1] = 1; // There should only be 1 wavelets in second sequence
    rxExpectWaveletCount[2] = 1; // There should only be 1 wavelets in third sequence
    rxExpectWaveletCount[3] = 4; // There should only be 4 wavelets in fourth sequence
    rxExpectWaveletCount[4] = 0; // There is only 4 sequences
    rxExpectSequenceNames[0] = "SerdesCaptureSeq1";
    rxExpectSequenceNames[1] = "SerdesCaptureSeq2";
    rxExpectSequenceNames[2] = "SerdesCaptureSeq4";
    rxExpectSequenceNames[3] = "SerdesCaptureSeq5";
    rxExpectSequenceNames[4] = "#";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, rxExpectSequenceNames, rxExpectWaveletCount);

    singlePin = "SerdesRxLane1N";
    rxExpectWaveletCount[0] = 3; // There should only be 3 wavelets in first sequence
    rxExpectWaveletCount[1] = 1; // There should only be 1 wavelets in second sequence
    rxExpectWaveletCount[2] = 1; // There should only be 1 wavelets in third sequence
    rxExpectWaveletCount[3] = 4; // There should only be 4 wavelets in fourth sequence
    rxExpectWaveletCount[4] = 0; // There is only 4 sequences
    rxExpectSequenceNames[0] = "SerdesCaptureSeq1";
    rxExpectSequenceNames[1] = "SerdesCaptureSeq3";
    rxExpectSequenceNames[2] = "SerdesCaptureSeq4";
    rxExpectSequenceNames[3] = "SerdesCaptureSeq5";
    rxExpectSequenceNames[4] = "#";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, rxExpectSequenceNames, rxExpectWaveletCount);

    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

    CreateCaptureWaveforms (serdesRxPins);
    CreateSendWaveforms (serdesTxPins);

    std::cout << "Defining Send Sequences ..." << std::endl;

    //     1. Valid sequence name (Seq1)
    CreateSequence (TX_KIND, "SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10, 1);

    singlePin = "SerdesTxLane1P";
    txExpectWaveletCount[0] = 1; // There should only be 1 wavelets in first sequence
    txExpectWaveletCount[1] = 0; // There is only 1 sequences
    txExpectSequenceNames[0] = "SerdesSendSeq1";
    txExpectSequenceNames[1] = "";
    //   GetSeqEntryCount
    //     1. Valid Sequence (1 wavelet)
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    StringS waveletWaveform;
    //   GetSeqEntrySettings
    //     1. Valid Sequence, Valid Index (1 wavelet, > 1 wavelet)
    if (getThisWaveletsWaveform ("SerdesSendSeq1", 0, waveletWaveform) == true) {
        return;
    }

    CHECK (waveletWaveform == "Toggle_10_1k");
    if (waveletWaveform != "Toggle_10_1k") {
        std::cout << "Error Checking wavelet settings in Sequence 'SerdesSendSeq1':" << std::endl;
        std::cout << "  Wavelet waveform name = '" << waveletWaveform << "', expected 'Toggle_10_1k'." << std::endl;
    }

    //     1. Valid sequence name (Seq1)
    //     3. Valid disparity (8b10b)
    //     5. Redefinition of Sequence
    CreateSequence (TX_KIND, "SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_8B10B, 10, 1);
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    //     1. Valid sequence name (Seq1, Seq2)
    CreateSequence (TX_KIND, "SerdesSendSeq2", serdesTxPins, SERDES_DISPARITY_NONE, 10, 2);
    txExpectWaveletCount[0] = 1; // There should only be 1 wavelets in first sequence
    txExpectWaveletCount[1] = 2; // There should only be 2 wavelets in second sequence
    txExpectWaveletCount[2] = 0; // There is only 1 sequences
    txExpectSequenceNames[0] = "SerdesSendSeq1";
    txExpectSequenceNames[1] = "SerdesSendSeq2";
    txExpectSequenceNames[2] = "";
    //   GetSeqEntryCount
    //     1. Valid Sequence (> 1 wavelet)
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    //   GetSeqEntrySettings
    //     1. Valid Sequence, Valid Index (> 1 wavelet)
    if (getThisWaveletsWaveform ("SerdesSendSeq2", 0, waveletWaveform) == true) {
        return;
    }
    CHECK (waveletWaveform == "Toggle_10_1k");
    if (waveletWaveform != "Toggle_10_1k") {
        std::cout << "Error Checking wavelet settings in Sequence 'SerdesSendSeq1':" << std::endl;
        std::cout << "  Wavelet waveform name = '" << waveletWaveform << "', expected 'Toggle_10_1k'." << std::endl;
    }
    if (getThisWaveletsWaveform ("SerdesSendSeq2", 1, waveletWaveform) == true) {
        return;
    }
    CHECK (waveletWaveform == "K28_5_4k");
    if (waveletWaveform != "K28_5_4k") {
        std::cout << "Error Checking wavelet settings in Sequence 'SerdesSendSeq1':" << std::endl;
        std::cout << "  Wavelet waveform name = '" << waveletWaveform << "', expected 'K28_5_4k'." << std::endl;
    }

    // Define capture sequence
    std::cout << "Defining Capture Sequences ..." << std::endl;
    CreateSequence (RX_KIND, "SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10, 5);
    CreateSequence (RX_KIND, "SerdesCaptureSeq2", serdesRxPins, SERDES_DISPARITY_NONE, 10, 4);
    singlePin = "SerdesRxLane1P";

    rxExpectWaveletCount[0] = 5; // There should only be 5 wavelets in first sequence
    rxExpectWaveletCount[1] = 4; // There should only be 4 wavelets in first sequence
    rxExpectWaveletCount[2] = 0; // There is only 2 sequences
    rxExpectSequenceNames[0] = "SerdesCaptureSeq1";
    rxExpectSequenceNames[1] = "SerdesCaptureSeq2";
    rxExpectSequenceNames[2] = "#";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, rxExpectSequenceNames, rxExpectWaveletCount);

    // DeleteSequence
    // Deleting currrent open sequence (before ending it)

    std::cout << "Deleting Sequences ..." << std::endl;
    SERDES.DefineSequence ("SerdesCaptureSeq3", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.DeleteSequence ("SerdesCaptureSeq3");

    // Delete valid sequence (multiple sequence)
    SERDES.DeleteSequence ("SerdesCaptureSeq1");
    SERDES.DeleteSequence ("SerdesCaptureSeq2");

    //     1. Delete valid sequence (out-of-order deletion)
    CreateSequence (RX_KIND, "SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10, 5);
    CreateSequence (RX_KIND, "SerdesCaptureSeq2", serdesRxPins, SERDES_DISPARITY_NONE, 10, 4);
    SERDES.DeleteSequence ("SerdesSendSeq2");
    SERDES.DeleteSequence ("SerdesCaptureSeq1");
    SERDES.DeleteSequence ("SerdesCaptureSeq2");
    SERDES.DeleteSequence ("SerdesSendSeq1");

    //   DeleteAllSequences
    //     1. Delete when > 2 sequences are defined
    CreateSequence (TX_KIND, "SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10, 3);
    CreateSequence (TX_KIND, "SerdesSendSeq2", serdesTxPins, SERDES_DISPARITY_NONE, 10, 4);
    CreateSequence (RX_KIND, "SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10, 5);
    CreateSequence (RX_KIND, "SerdesCaptureSeq2", serdesRxPins, SERDES_DISPARITY_NONE, 10, 4);
    SERDES.DeleteAllSequences ();
    rxExpectWaveletCount[0] = 0; // There are no sequences
    rxExpectSequenceNames[0] = "#";
    singlePin = "SerdesRxLane1P";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, rxExpectSequenceNames, rxExpectWaveletCount);

    //     2. Delete when 0 sequences are defined
    SERDES.DeleteAllSequences ();

    if (isSim() == false) {
        // Don't run these on the hardware.
        std::cout << "Cleaning up ..." << std::endl;
        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();
        std::cout << "=== End of TestHsioWaveform test ===" << std::endl;
        return;
    }

    // Exception Tests
    //   DefineSequence
    //    -1. Invalid sequence name (Empty, Null)
    //    -2. Invalid pins (..., NonSerdesPin, NonSerdesPinsWithSerdesPins, MixOfTxRxSerdesPins, ...)
    //    -3. Invalid disparity (..., tmds, ...)
    //    -4. Invalid SymbolLength (..., 8)
    //    -5. Multiple definiiton of Sequence without EndSequence
    //   EndSequence
    //    -1. Invalid sequence (Invalid name, Blank/Null name, Already closed sequence)
    //    -1. Invalid sequence (Empty??)
    //   DeleteSequence
    //    -1. Delete non-existing sequence
    //   GetSeqEntryCount
    //    -2. Invalid Sequence name
    //   GetSeqEntrySettings
    //    -2. Invalid Sequence name
    //    -3. Invalid Index
    //   DeleteWaveform
    //    -2. Delete when atleast one waveform is used in a Sequence

#if EXCEPTION_TESTS_ENABLED
    std::cout << "Exception Testing of Sequences ..." << std::endl;
    // Causes Unhandled exception: Crash! and terminates the tests
    SERDES.DefineSequence ("", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.DefineSequence (NULL, serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.DefineSequence ("NonSerdesPins", "CPU_trig1", SERDES_DISPARITY_NONE, 10);
    SERDES.DefineSequence ("MoreNonSerdesPins", "CPU_trig1+CPU_trig2", SERDES_DISPARITY_NONE, 10);
    SERDES.DeleteSequence ("NonSerdesPins");
    SERDES.DefineSequence ("NonSerdesPinsWithSerdesPins", "SerdesTxLane1P+CPU_trig1+CPU_trig2", SERDES_DISPARITY_NONE, 10);
    SERDES.DeleteSequence ("NonSerdesPinsWithSerdesPins");
    SERDES.DefineSequence ("MixOfTxRxSerdesPins", serdesAllPins, SERDES_DISPARITY_NONE, 10);
    SERDES.DeleteSequence ("MixOfTxRxSerdesPins");
    SERDES.DefineSequence ("InvalidSymbolLength", serdesAllPins, SERDES_DISPARITY_NONE, 8);
    SERDES.DeleteSequence ("InvalidSymbolLength");
    SERDES.DeleteAllSequences ();

    std::cout << "Define an empty Tx Sequence ..." << std::endl;
    SERDES.DefineSequence ("EmptyTxSequence", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.EndSequence ("EmptyTxSequence");
    SERDES.DeleteAllSequences ();

    std::cout << "Define an empty Rx Sequence ..." << std::endl;
    SERDES.DefineSequence ("EmptyRxSequence", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.EndSequence ("EmptyRxSequence");
    SERDES.DeleteAllSequences ();

    SERDES.DefineSequence ("ValidSequence", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("ValidSequence", "Toggle_10_1k", "");
    std::cout << "End Sequence with invalid name" << std::endl;
    SERDES.EndSequence ("InvalidName");
    std::cout << "End Sequence with empty name" << std::endl;
    SERDES.EndSequence ("");
    std::cout << "End Sequence with valid name" << std::endl;
    SERDES.EndSequence ("ValidSequence");
    std::cout << "End Sequence with valid name already closed" << std::endl;
    SERDES.EndSequence ("ValidSequence");

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();

#if NEEDS_HELP
    // Crash, won't continue with test
    std::cout << "GetSeqEntryCount - Invalid Sequence name" << std::endl;
    UnsignedS waveletCount = SERDES.GetSeqEntryCount("InvalidSequenceName");
    std::cout << "GetSeqEntrySettings - Invalid Sequence name" << std::endl;
    // Crash, won't continue with test
    StringS waveletInstructions = SERDES.GetWaveletInstructions ("InvalidSequenceName", 0);
    CreateSendWaveforms (serdesTxPins);
    CreateSequence (TX_KIND, "SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10, 3);
    std::cout << "GetSeqEntrySettings - Invalid wavelet index" << std::endl;
    // Crash, won't continue with test
    waveletInstructions = SERDES.GetWaveletInstructions ("SerdesSendSeq1", 4);

    // This causes a Fatal error an won't finish the test
    SERDES.DeleteSequence ("NonExistingSequence");
#endif // NEEDS_HELP
#endif // EXCEPTION_TESTS_ENABLED
    std::cout << "Cleaning up ..." << std::endl;
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();
    std::cout << "=== End of TestHsioSequence test ===" << std::endl;
} // (TestHsioSequence)
#endif


#if ENABLE_MULTIPIN_SEQUENCE_TEST
TEST(TestHsioSequenceMultiPin)
{
    std::cout << std::endl << "=== Start of TestHsioSequenceMultiPin test ===" << std::endl;

    //   The goal here is defining a Sequence with multiple pins for both Send and Capture and to
    //     exercise the Match Word code for the Capture Sequence.
    //   Each pin can have up to 4 Match Words, but the Sequence can only have up to 4 combined
    //     Match Words.
    //
    //     This creates 8 sequence entries.  Pins 1,2 uses 4 Match words, pins 3,4 uses 3 Match words.
    //       Total Match words for the sequence is 4.
    //
    //
    //                                                                    Sequence | Pin Match Words
    //                Pin1         Pin2         Pin3         Pin4          Match   | Pin Pin Pin Pin
    // Seq Entry  W  PMK SMK   W  PMK SMK   W  PMK SMK   W  PMK SMK        Word #  |  1   2   3   4
    //     0      1  -1  -1    1  -1  -1    1  -1  -1    1  -1  -1                 |
    //     1      2   0   0    2   0   0    3   0   0    3   0   0            0    |  0   0   0   0
    //     2      4  -1  -1    4  -1  -1    4  -1  -1    4  -1  -1                 |
    //     3      5   1   1    5   1   1    5   1   1    5   1   1            1    |  1,  1   1   1
    //     4      6  -1  -1    6  -1  -1    6  -1  -1    6  -1  -1                 |
    //     5      7   2   2    7   2   2    8   1   2    8   1   2            2    |  2   2   1   1
    //     6      9   3   3   10   3   3   11   3   3   12   3   3            3    |  3   3   3   3
    //     7     10  -1  -1   10  -1  -1   10  -1  -1   10  -1  -1
    //
    //  Legend:
    //    W - Wavelet #
    //    PMK - Pin Match Word #
    //          -1 => No word
    //    SMK - Sequence Match Word #
    //          -1 => No word

    PinML Tx12Pins = "SerdesTxLane1+SerdesTxLane2";
    PinML Tx34Pins = "SerdesTxLane3+SerdesTxLane4";
    PinML Tx1234Pins = "SerdesTxLane1+SerdesTxLane2+SerdesTxLane3+SerdesTxLane4";

    PinML Rx12Pins = "SerdesRxLane1+SerdesRxLane2";
    PinML Rx34Pins = "SerdesRxLane3+SerdesRxLane4";
    PinML Rx1234Pins = "SerdesRxLane1+SerdesRxLane2+SerdesRxLane3+SerdesRxLane4";

    CreateMixedSendWaveforms ();
    CreateMixedCaptureWaveforms ();

    // Define send sequence
    std::cout << "Defining Multipin Serdes Send Sequence." << std::endl;
    SERDES.DefineSequence ("SerdesSendSeq1", Tx1234Pins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "TxAllToggle_10_1k", "RPT 8"); // Wavelet 1 - Sequence entry 0
    SERDES.AddWavelet ("SerdesSendSeq1", "Tx34K28_5_4k", ""); // Wavelet 2 - Sequence entry 1
    SERDES.AddWavelet ("SerdesSendSeq1", "Tx12K28_5_4k", ""); // Wavelet 3 - Sequence entry 1
    SERDES.AddWavelet ("SerdesSendSeq1", "TxAllToggle_01_2k", "RPT 2"); // Wavelet 4 - Sequence entry 2
    SERDES.AddWavelet ("SerdesSendSeq1", "TxAllToggle_01_2k", "RPT 8"); // Wavelet 5 - Sequence entry 3
    SERDES.AddWavelet ("SerdesSendSeq1", "TxAllToggle_01_2k", "RPT 2"); // Wavelet 6 - Sequence entry 4
    SERDES.AddWavelet ("SerdesSendSeq1", "Tx34PerSiteData_256", "RPT 4"); // Wavelet 7 - Sequence entry 5
    SERDES.AddWavelet ("SerdesSendSeq1", "Tx12PerSiteData_256", "RPT 4"); // Wavelet 8 - Sequence entry 5
    SERDES.AddWavelet ("SerdesSendSeq1", "TxAllK28_5_4k", "RPT 2"); // Wavelet 9 - Sequence entry 6
    SERDES.AddWavelet ("SerdesSendSeq1", "TxAllToggle_10_1k", "RPT 8"); // Wavelet 10 - Sequence entry 7
    SERDES.EndSequence ("SerdesSendSeq1");

    // Define capture sequence
    std::cout << "Defining Multipin Serdes Capture Sequence." << std::endl;
    SERDES.DefineSequence ("SerdesCaptureSeq1", Rx1234Pins, SERDES_DISPARITY_NONE, 10);

//    SeqSettings.MatchWord = "0010101010 0010101010 0010101010 0010101010"; // Wavelet 1 - New Match word 1 - pins 1,2
//    SeqSettings.MatchWord = "0010111011 0010111011 0010111011 0010111011"; // Wavelet 2 - New Match word 1 - pins 3,4
//    SeqSettings.MatchWord = "0011001100 0011001100 0011001100 0011001100"; // Wavelet 4 - New Match word 2 - pins 1,2,3,4
//    SeqSettings.MatchWord = "0011011101 0011011101 0011011101 0011011101"; // Wavelet 6 - New Match word 3 - pins 1,2
//    SeqSettings.MatchWord = "0011001100 0011001100 0011001100 0011001100"; // Wavelet 7 - Re-use Match word 2 - pins 3,4
//    SeqSettings.MatchWord = "0011101110 0011101110 0011101110 0011101110"; // Wavelet 8 - New Match word 4 - pin 1
//    SeqSettings.MatchWord = "0011101110 0011101110 0011101110 0011101110"; // Wavelet 9 - New Match word 4 - pin 2
//    SeqSettings.MatchWord = "0011101110 0011101110 0011101110 0011101110"; // Wavelet 10 - New Match word 4 - pin 3
//    SeqSettings.MatchWord = "0011101110 0011101110 0011101110 0011101110"; // Wavelet 11 - New Match word 4 - pin 4

    std::cout << "  Defining Match Words ..." << std::endl;
    SERDES.AddMatchWord ("SerdesCaptureSeq1", Rx12Pins, "0010101010 0010101010 0010101010 0010101010", 1);
    SERDES.AddMatchWord ("SerdesCaptureSeq1", Rx34Pins, "0010111011 0010111011 0010111011 0010111011", 1);
    SERDES.AddMatchWord ("SerdesCaptureSeq1", Rx1234Pins, "0011001100 0011001100 0011001100 0011001100", 2);
    SERDES.AddMatchWord ("SerdesCaptureSeq1", Rx12Pins, "0011011101 0011011101 0011011101 0011011101", 3);
    SERDES.AddMatchWord ("SerdesCaptureSeq1", Rx1234Pins, "0011101110 0011101110 0011101110 0011101110", 4);

    // Wavelet 1 - Sequence entry 0
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxAllTrack_8k", "TRACK ON");
    // Wavelet 2 - Sequence entry 1
    // New Match word 1 - pins 1,2
    SERDES.AddWavelet ("SerdesCaptureSeq1", "Rx12Sync_1k", "TRACK ON, MATCH1 ON");
    // Wavelet 3 - Sequence entry 1
    // New Match word 1 - pins 3,4
    SERDES.AddWavelet ("SerdesCaptureSeq1", "Rx34Sync_1k", "TRACK ON, MATCH1 ON");
    // Wavelet 4 - Sequence entry 2
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxAllTrack_8k", "TRACK ON, SYNC ON");
    // Wavelet 5 - Sequence entry 3
    // New Match word 2 - pins 1,2,3,4
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxAllMatch_256", "TRACK ON, MATCH2 ON");
    // Wavelet 6 - Sequence entry 4
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxAllTrack_8k", "TRACK ON");
    // Wavelet 7 - Sequence entry 5
    // New Match word 2 - pins 1,2
    SERDES.AddWavelet ("SerdesCaptureSeq1", "Rx12Track_8k", "TRACK ON, MATCH3 ON");
    // Wavelet 8 - Sequence entry 5
    // Re-use Match word 2 - pins 3,4
    SERDES.AddWavelet ("SerdesCaptureSeq1", "Rx34Track_8k", "TRACK ON, MATCH2 ON");
    // Wavelet 9 - Sequence entry 6
    // New Match word 4 - pin 1
    SERDES.AddWavelet ("SerdesCaptureSeq1", "Rx1MatchAcq_512", "TRACK ON, CMODE ACQ, MATCH4 ON");
    // Wavelet 10 - Sequence entry 6
    // New Match word 4 - pin 2
    SERDES.AddWavelet ("SerdesCaptureSeq1", "Rx2MatchAcq_512", "TRACK ON, CMODE ACQ, MATCH4 ON");
    // Wavelet 11 - Sequence entry 6
    // New Match word 4 - pin 3
    SERDES.AddWavelet ("SerdesCaptureSeq1", "Rx3MatchAcq_512", "TRACK ON, CMODE ACQ, MATCH4 ON");
    // Wavelet 12 - Sequence entry 6
    // New Match word 4 - pin 4
    SERDES.AddWavelet ("SerdesCaptureSeq1", "Rx4MatchAcq_512", "TRACK ON, CMODE ACQ, MATCH4 ON");
    // Wavelet 13 - Sequence entry 7
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxAllMatch_512", "TRACK ON");
    SERDES.EndSequence ("SerdesCaptureSeq1");

    std::cout << "Cleaning up ..." << std::endl;
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

    //
    // TODO: Add Exception tests.
    //

    std::cout << "=== End of TestHsioSequenceMultiPin test ===" << std::endl;
} // TEST(TestHsioSequenceMultiPin)
#endif

#if ENABLE_MISC_SEQUENCE_TEST
TEST(TestHsioSequenceMisc)
{

    // API's Tested:
    //   Connect
    //   Disconnect
    //   GetConnectState
    //   Start
    //   Stop
    //   StopAll
    //   Wait (sequence)
    //   Wait (sequence, waveform)
    //   SetTimeout
    //   GetTimeout
    //   ReadStatus - Single pin (TBI)
    //   ReadStatus - Single pin, simData (TBI)
    //   ReadStatus - Multi pin
    //   ReadStatus - Multi pin, simData (TBI)
    //   ReadAlarms - Single pin (TBI)
    //   ReadAlarms - Multi pin (TBI)
    //   RD_PIN_STATUS (internal only)

    std::cout << std::endl << "=== Start of TestHsioSequenceMisc test ===" << std::endl;

    PinML serdesRxPins = "SerdesRxLane1";
    PinML serdesTxPins = "SerdesTxLane1";
    PinML serdesAllPins = serdesRxPins + serdesTxPins;

    // Mimick BasicSerdesTests
    UnitTestSetupObjects setupObjects("ACMask", "SerdesFuncLevels", "SetupHSIO");
    CHECK(setupObjects.Valid());

    std::cout << "Testing Connect/Disconnect serdes pins to DUT ..." << std::endl;
    // -ve tests
    SERDES.Connect(serdesTxPins, SERDES_DCL_AC_TO_DUT);
    SERDES.Connect(serdesTxPins, SERDES_DCL_DC_TO_DUT); 
    ConnectStateM1D connState2(SERDES.GetConnectState(serdesTxPins, SERDES_DCL_AC_TO_DUT));
    ConnectStateM1D connState3(SERDES.GetConnectState(serdesTxPins, SERDES_DCL_DC_TO_DUT));
    SERDES.Disconnect(serdesTxPins, SERDES_DCL_AC_TO_DUT);
    SERDES.Disconnect(serdesTxPins, SERDES_DCL_DC_TO_DUT);

    std::cout << "  Connect serdes Tx pins to DUT" << std::endl;
    SERDES.Connect (serdesTxPins, SERDES_DCL_TO_DUT);
    checkConnectPath (testResults_, m_details, serdesTxPins, CONNECT_ON);
    checkConnectPath (testResults_, m_details, serdesRxPins, CONNECT_OFF);

    std::cout << "  Disconnect serdes Tx pins from DUT." << std::endl;
    SERDES.Disconnect (serdesTxPins, SERDES_DCL_TO_DUT);
    checkConnectPath (testResults_, m_details, serdesTxPins, CONNECT_OFF);
    checkConnectPath (testResults_, m_details, serdesRxPins, CONNECT_OFF);

    std::cout << "  Connect serdes Rx pins to DUT" << std::endl;
    SERDES.Connect (serdesRxPins, SERDES_DCL_TO_DUT);
    checkConnectPath (testResults_, m_details, serdesTxPins, CONNECT_OFF);
    checkConnectPath (testResults_, m_details, serdesRxPins, CONNECT_ON);

    std::cout << "  Disconnect all serdes pins from DUT." << std::endl;
    SERDES.Disconnect (serdesAllPins, SERDES_DCL_TO_DUT);
    checkConnectPath (testResults_, m_details, serdesTxPins, CONNECT_OFF);
    checkConnectPath (testResults_, m_details, serdesRxPins, CONNECT_OFF);

    if (isSim() == false) {
        // Don't run these on the hardware yet.
        std::cout << "Cleaning up ...." << std::endl;
        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();
        std::cout << "=== End of TestHsioSequenceMisc test ===" << std::endl;
        std::cout << std::endl;
        return;
    }

    CreateCaptureWaveforms (serdesRxPins);
    CreateSendWaveforms (serdesTxPins);

    CreateSequence (TX_KIND, "SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10, 4);
    CreateSequence (TX_KIND, "SerdesSendSeq2", serdesTxPins, SERDES_DISPARITY_NONE, 10, 3);
    CreateSequence (RX_KIND, "SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10, 3);
    CreateSequence (RX_KIND, "SerdesCaptureSeq2", serdesRxPins, SERDES_DISPARITY_NONE, 10, 4);

    std::cout << "Testing Start and Stop/StopAll ..." << std::endl;
    std::cout << "  Send a Start SerdesSendSeq1" << std::endl;
    SERDES.Start ("SerdesSendSeq1", FALSE);
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "");
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq1");

    std::cout << "  Send a Stop SerdesSendSeq1" << std::endl;
    SERDES.Stop ("SerdesSendSeq1");
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "");
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq1");

    std::cout << "  Send a Start SerdesSendSeq2" << std::endl;
    SERDES.Start ("SerdesSendSeq2", FALSE);
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "");
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq2");

    std::cout << "  Send a Start SerdesCaptureSeq2" << std::endl;
    SERDES.Start ("SerdesCaptureSeq2", FALSE);
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "SerdesCaptureSeq2");
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq2");

    std::cout << "  Send a Stop SerdesSendSeq2" << std::endl;
    SERDES.Stop ("SerdesSendSeq2");
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "SerdesCaptureSeq2");
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq2");

    std::cout << "  Send a Start SerdesSendSeq1" << std::endl;
    SERDES.Start ("SerdesSendSeq1", FALSE);
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "SerdesCaptureSeq2");
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq1");

    std::cout << "  Send a Stop SerdesSendSeq2" << std::endl;
    SERDES.Stop ("SerdesSendSeq1");
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "SerdesCaptureSeq2");
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq1");

    std::cout << "  Send a Start SerdesSendSeq2" << std::endl;
    SERDES.Start ("SerdesSendSeq2", FALSE);
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "SerdesCaptureSeq2");
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq2");

    std::cout << "  Send a StopAll" << std::endl;
    SERDES.StopAll ();
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesRxPins, "SerdesCaptureSeq2");
    checkPinStatusSequenceExecuted (testResults_, m_details, serdesTxPins, "SerdesSendSeq2");

    std::cout << "Set/Get the Timeout value." << std::endl;
    FloatS tVal = 1.0;
    SERDES.SetTimeout (tVal);

    FloatS _timeoutValue;
    _timeoutValue = SERDES.GetTimeout ();
    CHECK (_timeoutValue == tVal);
    if (_timeoutValue != tVal) {
        std::cout << "  Error reading Timeout value = " << _timeoutValue << ", expected " << tVal << std::endl;
    }
    //std::cout << "  Timeout is set to " << _timeoutValue << std::endl;


    std::cout << "Testing Wait ..." << std::endl;
    if (isSim ()) {
        std::cout << "  Wait for SerdesSendSeq1 Sequence to end." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeq1", "", TM_PASS);
        checkWaitForSequenceResult (testResults_, m_details, "SerdesSendSeq1", "", TM_PASS);
        checkWaitForSequenceResult (testResults_, m_details, "SerdesSendSeq1", "", TM_FAIL);
        checkWaitForSequenceResult (testResults_, m_details, "SerdesSendSeq1", "", TM_TIMEOUT);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_IDLE);
    }

    if (isSim ()) {
        std::cout << "  Wait for SerdesCaptureSeq1 Sequence to end." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeq1", "", TM_PASS);
        checkWaitForSequenceResult (testResults_, m_details, "SerdesCaptureSeq1", "", TM_PASS);
        checkWaitForSequenceResult (testResults_, m_details, "SerdesCaptureSeq1", "", TM_FAIL);
        checkWaitForSequenceResult (testResults_, m_details, "SerdesCaptureSeq1", "", TM_TIMEOUT);
        checkErrorCodeFromWait (testResults_, m_details, serdesRxPins, SERDES_STATUS_HOME_KEEP_ALIVE);
    }

    if (isSim ()) {
        std::cout << "  Wait for SerdesSendSeq1 Sequence, K28_5_4k Waveform to end." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesSendSeq1", "K28_5_4k", TM_PASS);
        checkWaitForSequenceResult (testResults_, m_details, "SerdesSendSeq1", "K28_5_4k", TM_PASS);
        checkWaitForSequenceResult (testResults_, m_details, "SerdesSendSeq1", "K28_5_4k", TM_FAIL);
        checkWaitForSequenceResult (testResults_, m_details, "SerdesSendSeq1", "K28_5_4k", TM_TIMEOUT);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_INFINITE_REPEAT);
    }

    if (isSim ()) {
        std::cout << "  Wait for SerdesCaptureSeq1 Sequence, RxMatchAcq_512 Waveform to end." << std::endl;
        checkWaitStatus (testResults_, m_details, "SerdesCaptureSeq1", "K28_5_4k", TM_PASS);
        checkWaitForSequenceResult (testResults_, m_details, "SerdesCaptureSeq1", "K28_5_4k", TM_PASS);
        checkWaitForSequenceResult (testResults_, m_details, "SerdesCaptureSeq1", "K28_5_4k", TM_FAIL);
        checkWaitForSequenceResult (testResults_, m_details, "SerdesCaptureSeq1", "K28_5_4k", TM_TIMEOUT);
        checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_USER_KEEP_ALIVE);
    }

    if (isSim ()) {
        std::cout << "  Test the other ReadStatus API ..." << std::endl;
        doMoreErrorCodeAPI (testResults_, m_details);
    }

    // See if the readWaveform works with simulated data.
    std::cout << "Doing a ReadWaveform on SerdesCaptureSeq1" << std::endl;
    UnsignedM1D simData (1024, 0x5A5A);
    UnsignedM1D data (1024, 0xF0F0);
//    SERDES.ReadWaveform ("SerdesCaptureSeq1", "RxSync_1k", data, simData);
//    CHECK(data == simData);

    std::cout << "Cleaning up ...." << std::endl;
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();
    std::cout << "=== End of TestHsioSequenceMisc test ===" << std::endl;

} // TEST(TestHsioSequenceMisc)
#endif

#if ENABLE_SYNCREF_TEST
TEST(TestHsioSyncRef)
{
    // ConnectTrigger ()
    //  *   1. Valid pins (..., Pin (TxP, TxN, RxP, RxN, RxP+N, TxP+N), MultiplePin, ...)
    //  *  -1. Invalid pins (..., NonSerdesPin, NonSerdesPinsWithSerdesPins, ...)
    //  *   2. Valid SyncRef ()
    //  *  -2. Invalid SyncRef (single serdesPin to invalid, multiple serdesPins to invalid)
    // DisconnectTrigger ()
    //  *   1. Valid pins (..., Pin (TxP, TxN, RxP, RxN, RxP+N, TxP+N), MultiplePin, ...)
    //  *  -1. Invalid pins (..., NonSerdesPin, NonSerdesPinsWithSerdesPins, ...)
    // GetTriggerConnectState ()
    //  *   1. Valid pins (..., Pin (TxP, TxN, RxP, RxN, RxP+N, TxP+N), MultiplePin, MixOfTxRxSerdesPins, ...)
    //  *  -1. Invalid pins (..., NonSerdesPin, NonSerdesPinsWithSerdesPins, ...)
    // GetTriggerSyncRef ()
    //  *   1. Valid pins (..., Pin (TxP, TxN, RxP, RxN, RxP+N, TxP+N), MultiplePin,  MixOfTxRxSerdesPins,...)
    //  *  -1. Invalid pins (..., NonSerdesPin, NonSerdesPinsWithSerdesPins, ...)


    std::cout << std::endl << "=== Start of TestHsioSyncRef test ===" << std::endl;

    PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2+SerdesRxLane3+SerdesRxLane4";
    PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2+SerdesTxLane3+SerdesTxLane4";
    PinML serdesAllPins = serdesRxPins + serdesTxPins;
    PinM singlePin;
    PinML multiPin;

    BaseSymbol *syncTab = TR_FindSymbol("SerdesSyncTable" );
    syncTab -> Execute();

    // Setup the Triggers
    // connect CPU trigger to syncref "SysTrig"
    SYS.ConnectSyncRef ("CPU_trig1", "SysTrig1");
    SYS.ConnectSyncRef ("CPU_trig2", "SysTrig2");

    {
        std::cout << "Connect single pin" << std::endl;
        SERDES.ConnectTrigger ("SerdesTxLane1P", "SysTrig1");
        SERDES.ConnectTrigger ("SerdesRxLane1N", "SysTrig2");

        // Check the Trigger connect state
        ConnectStateM singleConnectState;
        ConnectStateM1D connectStates;

        // Get Trigger Connect state single pin
        singlePin = "SerdesTxLane1P";
        ConnectStateM expectConnectState (CONNECT_ON);
        singleConnectState = SERDES.GetTriggerConnectState (singlePin);
        checkTriggerConnectState (testResults_, m_details, singlePin, singleConnectState, expectConnectState);
        singlePin = "SerdesRxLane1P";  // SerdesRxLane1N's mate
        singleConnectState = SERDES.GetTriggerConnectState (singlePin);
        checkTriggerConnectState (testResults_, m_details, singlePin, singleConnectState, expectConnectState);

        // Get Trigger Connect state multi pin
        multiPin = "SerdesTxLane1P+SerdesRxLane1N";
        connectStates = SERDES.GetTriggerConnectState (multiPin);
        ConnectStateM1D expectConnectStates ((multiPin).GetNumPins (), CONNECT_ON);
        checkTriggerConnectStates (testResults_, m_details, (multiPin), connectStates, expectConnectStates);

        // Check the Trigger sync ref's single pin
        singlePin = "SerdesTxLane1N";  // The pins mate
        StringS singleTriggerSyncRef;
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (singlePin);
        checkSyncRefValue (testResults_, m_details, singlePin, singleTriggerSyncRef, "SysTrig1");
        singlePin = "SerdesRxLane1N";
        singleTriggerSyncRef = SERDES.GetTriggerSyncRef (singlePin);
        checkSyncRefValue (testResults_, m_details, singlePin, singleTriggerSyncRef, "SysTrig2");

        SERDES.DisconnectTrigger ("SerdesTxLane1P");
        SERDES.DisconnectTrigger ("SerdesRxLane1N");

        connectStates = SERDES.GetTriggerConnectState (serdesTxPins+serdesRxPins);
        ConnectStateM1D expectConnectStates1 ((serdesTxPins+serdesRxPins).GetNumPins(), CONNECT_OFF);
        checkTriggerConnectStates (testResults_, m_details, (serdesTxPins+serdesRxPins), connectStates, expectConnectStates1);

        StringS1D triggerSyncRefs;
        triggerSyncRefs = SERDES.GetTriggerSyncRef (serdesTxPins+serdesRxPins);
        StringS1D expectTriggerSyncRefs ((serdesTxPins+serdesRxPins).GetNumPins(), "");
        checkSyncRefValues (testResults_, m_details, (serdesTxPins+serdesRxPins), triggerSyncRefs, expectTriggerSyncRefs);

    }

    {
        std::cout << "Connect multiple pin" << std::endl;
        SERDES.ConnectTrigger (serdesTxPins, "SysTrig1");
        SERDES.ConnectTrigger (serdesRxPins, "SysTrig2");

        // Check the Trigger connect state
        ConnectStateM1D connectStates;

        connectStates = SERDES.GetTriggerConnectState (serdesAllPins);
        ConnectStateM1D expectConnectStates ((serdesAllPins).GetNumPins (), CONNECT_ON);
        checkTriggerConnectStates (testResults_, m_details, (serdesAllPins), connectStates, expectConnectStates);

        // Check the Trigger sync ref's
        StringS1D triggerSyncRefs;
        triggerSyncRefs = SERDES.GetTriggerSyncRef (serdesTxPins);
        StringS1D expectTxTriggerSyncRefs (serdesTxPins.GetNumPins (), "SysTrig1");
        checkSyncRefValues (testResults_, m_details, serdesTxPins, triggerSyncRefs, expectTxTriggerSyncRefs);

        triggerSyncRefs = SERDES.GetTriggerSyncRef (serdesRxPins);
        StringS1D expectRxTriggerSyncRefs (serdesRxPins.GetNumPins (), "SysTrig2");
        checkSyncRefValues (testResults_, m_details, serdesRxPins, triggerSyncRefs, expectRxTriggerSyncRefs);

        SERDES.DisconnectTrigger (serdesAllPins);

        connectStates = SERDES.GetTriggerConnectState (serdesTxPins+serdesRxPins);
        ConnectStateM1D expectConnectStates1 ((serdesTxPins+serdesRxPins).GetNumPins(), CONNECT_OFF);
        checkTriggerConnectStates (testResults_, m_details, (serdesTxPins+serdesRxPins), connectStates, expectConnectStates1);

        triggerSyncRefs = SERDES.GetTriggerSyncRef (serdesTxPins+serdesRxPins);
        StringS1D expectTriggerSyncRefs ((serdesTxPins+serdesRxPins).GetNumPins(), "");
        checkSyncRefValues (testResults_, m_details, (serdesTxPins+serdesRxPins), triggerSyncRefs, expectTriggerSyncRefs);
    }

#if EXCEPTION_TESTS_ENABLED
    {
        std::cout << "Exception tests" << std::endl;
        std::cout << "  Connect serdes single pin to invalid SyncRef" << std::endl;
        SERDES.ConnectTrigger ("SerdesRxLane1P", "SysTrig1");
        std::cout << "  Connect serdes multiple pins to invalid SyncRef" << std::endl;
        SERDES.ConnectTrigger (serdesTxPins, "SysTrig2");
        std::cout << "  Connect non-serdes pin to SyncRef" << std::endl;
        SERDES.ConnectTrigger ("CPU_trig3", "SysTrig1");

#if NEEDS_HELP
        std::cout << "  Connect mix of non-serdes and serdes pins to SyncRef" << std::endl;
        SERDES.ConnectTrigger ("SerdesTxLane1P+CPU_trig3", "SysTrig1");
        // The error that comes out of this is different between Phoenix and XSeries.
        // Phoenix simulator produces this error ...
        //   Exception mismatch in test "TestHsioSyncRef", suite "DefaultSuite", source file "TestHsioSequenceLIB.cpp", line 2295.
        //   Warning: No serdes driver support for hardware type SYSTRIGOUT for pingroup PinML[2] = SerdesTxLane1P,CPU_trig3: pin CPU_trig3.
        //   Value: UTL_VOID
        // XSeries simulator produces this error ...
        //   Exception mismatch in test "TestHsioSyncRef", suite "DefaultSuite", source file "TestHsioSequenceLIB.cpp", line 2295.
        //   Warning: Invalid SyncRef
        //   Value: SysTrig1
#endif

        std::cout << "Disconnect Triggers" << std::endl;
        SERDES.DisconnectTrigger (serdesAllPins);

        // Test out Disconnect triggers
        SERDES.ConnectTrigger ("SerdesTxLane1P", "SysTrig1");
        SERDES.ConnectTrigger ("SerdesRxLane1P", "SysTrig2");

        std::cout << "  Disconnect single pin serdes pin not connected" << std::endl;
        SERDES.DisconnectTrigger ("SerdesTxLane2P");
        std::cout << "  Disconnect single pin non-serdes pin" << std::endl;
        SERDES.DisconnectTrigger ("CPU_trig3");
        std::cout << "  Disconnect mix of serdes single pin non-serdes pin" << std::endl;
        SERDES.DisconnectTrigger ("SerdesTxLane1P+CPU_trig3");

        std::cout << "  Get Trigger Connect state of non-serdes pin" << std::endl;
        singlePin = "CPU_trig3";
        SERDES.GetTriggerConnectState (singlePin);
        std::cout << "  Get Trigger Connect state of mix of serdes and non-serdes pin" << std::endl;
        multiPin = "SerdesTxLane1P+CPU_trig3";
        SERDES.GetTriggerConnectState (multiPin);

        std::cout << "  Get syncRef of non-serdes pin" << std::endl;
        SERDES.GetTriggerSyncRef  (singlePin);
        std::cout << "  Get syncRef of mix of serdes and non-serdes pin" << std::endl;
        SERDES.GetTriggerSyncRef (multiPin);


        SERDES.DisconnectTrigger (serdesAllPins);
   }
#endif

    std::cout << "Cleaning up ...." << std::endl;
    SYS.DisconnectSyncRef("CPU_trig1");
    SYS.DisconnectSyncRef("CPU_trig2");
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

    std::cout << "=== End of TestHsioSyncRef test ===" << std::endl;

} // TEST(TestHsioSyncRef)

#endif

#if ENABLE_WAVELET2_TEST
TEST(TestHsioWavelet2)
{

    //   New AddWavelet () API
    //     1. Valid Sequence, Valid Waveform
    //     1. Valid Instruction (All TX and RX Setting needs checking)
    //          TX
    //            Waveform pins is subset of defined sequence pins.
    //            Repeat count 0 (if Symbol length > 4096) to 65535
    //            Subrate 1 or (2 - 62 in increments of 2)
    //            OutOfBand ON/OFF
    //            Jitter ON/OFF
    //          RX
    //            Waveform pins is subset of defined sequence pins.
    //            Repeat count 0 (if Symbol length > 4096) to 65535
    //            Subrate  1 or (2 - 62 in increments of 2)
    //            MatchWord ("" or 4 10 bit words ("0000000000 0000000000 0000000000 0000000000")
    //            Track T/F
    //            Acquire T/F
    //            Sync T/F
    //     2. Valid set of Pins (pins for defined waveform is subset of pins for defined sequence)
    //    -2. Invalid set of Pins (defined waveform is larger than defined sequence,
    //           waveform pins not part of defined sequence, not all pins defined in sequence have wavelets)
    //    -2. Invalid Sequence name
    //    -2. Invalid Waveform name
    //    -3. Invalid Usage (e.g., Use TX setting for RX Seq and Use RX setting for TX Seq)
    //    -4. Invalid Instructions and Operands (e.g., Use TX setting for RX Seq and Use RX setting for TX Seq)
    std::cout << std::endl << "=== Start of TestHsioWavelet2 test ===" << std::endl;

    PinML serdesTxPins = "SerdesTxLane1";
    PinML serdesRxPins = "SerdesRxLane1";
    PinML serdesRxTxPins = serdesRxPins + serdesTxPins;
    PinM singlePin;


    CreateSendWaveforms (serdesTxPins);
    CreateCaptureWaveforms (serdesRxPins);

    // Program the valid settings for the TX settings
    std::cout << "Programming valid settings for TX pins" << std::endl;

    SerdesWaveletControlSettingsStruct Settings;
    Settings.WaveformName = "Toggle_10_1k";
    Settings.MatchWord = "";
    Settings.Repeat = 1;
    Settings.Subrate = 1;
    Settings.MatchIndex[0] = false;
    Settings.MatchIndex[1] = false;
    Settings.MatchIndex[2] = false;
    Settings.MatchIndex[3] = false;
    Settings.MatchDetected = false;
    Settings.Track = false;
    Settings.TrackDetected = false;
    Settings.OutOfBand = false;
    Settings.OutOfBandDetected = false;
    Settings.Sync = false;
    Settings.SyncDetected = false;
    Settings.Jitter = false;
    Settings.JitterDetected = false;
    Settings.Acquire = false;
    Settings.Compare = false;
    Settings.Mask = false;
    Settings.EyeMask = false;
    Settings.EyeMaskDetected = false;
    Settings.KeepAlive = false;
    Settings.KeepAliveDetected = false;

    //   Valid waveform.
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "");
    SERDES.EndSequence ("SerdesSendSeq1");

    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 0, false, "");
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesSendSeq1", 0, Settings);

    //   Repeat count .
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "RPT 0");
    SERDES.EndSequence ("SerdesSendSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 0,  false,"RPT 0");
    Settings.Repeat = 0;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesSendSeq1", 0, Settings);

    //   Repeat INF on last sequence entry .
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "RPT 0");
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "RPT INF");
    SERDES.EndSequence ("SerdesSendSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 0, false, "RPT 0");
    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 1, false, "RPT INF");
    Settings.Repeat = 0;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesSendSeq1", 0, Settings);

    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "RPT 65535");
    SERDES.EndSequence ("SerdesSendSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 0, false, "RPT 65535");
    Settings.Repeat = 65535;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesSendSeq1", 0, Settings);
    Settings.Repeat = 1;

    //   Subrate  .
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "SUB 2");
    SERDES.EndSequence ("SerdesSendSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 0, false, "SUB 2");
    Settings.Subrate = 2;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesSendSeq1", 0, Settings);

    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "SUB 20");
    SERDES.EndSequence ("SerdesSendSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 0, false, "SUB 20");
    Settings.Subrate = 20;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesSendSeq1", 0, Settings);

    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "SUB 62");
    SERDES.EndSequence ("SerdesSendSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 0, false, "SUB 62");
    Settings.Subrate = 62;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesSendSeq1", 0, Settings);
    Settings.Subrate = 1;

    //   OutOfBand  .
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "OOB ON");
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "OOB off");  // Try case insensitivity
    SERDES.EndSequence ("SerdesSendSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 0, false, "OOB ON");
    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 1, false, "OOB off");
    Settings.OutOfBand = true;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesSendSeq1", 0, Settings);
    Settings.OutOfBand = false;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesSendSeq1", 1, Settings);

    //   Jitter  .
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "JITTER on");  // Try case insensitivity
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "JITTER OFF");
    SERDES.EndSequence ("SerdesSendSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 0, false, "JITTER on");
    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 1, false, "JITTER OFF");
    Settings.Jitter = true;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesSendSeq1", 0, Settings);
    Settings.Jitter = false;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesSendSeq1", 1, Settings);

    //    Multiple instructions
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "RPT 5, SUB 4, OOB ON, JITTER on");  // Try case insensitivity
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "JITTER OFF");
    SERDES.EndSequence ("SerdesSendSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesSendSeq1", 0, false, "RPT 5, SUB 4, OOB ON, JITTER on");
    Settings.Repeat = 5;
    Settings.Subrate = 4;
    Settings.OutOfBand = true;
    Settings.Jitter = true;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesSendSeq1", 0, Settings);
    Settings.Repeat = 1;
    Settings.Subrate = 1;
    Settings.OutOfBand = false;
    Settings.Jitter = false;

    // Program the valid settings for the RX settings
    std::cout << "Programming valid settings for RX pins" << std::endl;

    //   Valid waveform.
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 0, false, "");
    Settings.WaveformName = "RxDelete";
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);

    //   Repeat count . 0 Not allowed with acquire flag true
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "RPT 0");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 0, false, "RPT 0");
    Settings.Repeat = 0;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);

    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "RPT 65535");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 0, false, "RPT 65535");
    Settings.Repeat = 65535;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);
    Settings.Repeat = 1;

    //   Subrate  .
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "SUB 2");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details,  "SerdesCaptureSeq1", 0, false, "SUB 2");
    Settings.Subrate = 2;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);

    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "SUB 20");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details,  "SerdesCaptureSeq1", 0, false, "SUB 20");
    Settings.Subrate = 20;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);

    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "SUB 62");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 0, false, "SUB 62");
    Settings.Subrate = 62;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);
    Settings.Subrate = 1;

    //   Track
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "track ON");  // Try case insensitivity
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "TRACK OFF");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 0, false,"track ON");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 1, false, "TRACK OFF");
    Settings.Track = true;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);
    Settings.Track = false;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 1, Settings);

    //  Sync
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "SYNC ON");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "SYNC OFF");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 0, false, "SYNC ON");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 1, false, "SYNC OFF");
    Settings.Sync = true;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);
    Settings.Sync = false;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 1, Settings);

    //  Acquire
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 0, false, "CMODE ACQ");
    Settings.Acquire = true;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);
    Settings.Acquire = false;

    //  Compare
//    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
//    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE CMP");
//    SERDES.EndSequence ("SerdesCaptureSeq1");
//    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 0, false, "CMODE CMP");
//    Settings.Compare = true;
//    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);
//    Settings.Compare = false;

    //  Mask
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE MASK");
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 0, false, "CMODE MASK");
    Settings.Mask = true;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);
    Settings.Mask = false;

    //   Valid MatchWord.
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddMatchWord ("SerdesCaptureSeq1", serdesRxPins, "0010101010 0010101010 0010101010 0010101010", 1);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "MATCH1 ON");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "MATCH1 OFF");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 0, false, "MATCH1 ON");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 1, false, "MATCH1 OFF");
    Settings.MatchWord = "0010101010 0010101010 0010101010 0010101010";
    Settings.MatchIndex[0] = true;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);
    Settings.MatchWord = "";
    Settings.MatchIndex[0] = false;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 1, Settings);

    //    Multiple instructions
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddMatchWord ("SerdesCaptureSeq1", serdesRxPins, "0010101010 0010101010 0010101010 0010101010", 1);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "TRACK ON, SYNC OFF, CMODE ACQ, MATCH1 ON");
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 0, false, "TRACK ON, SYNC OFF, CMODE ACQ, MATCH1 ON");
    Settings.Track = true;
    Settings.Acquire = true;
    Settings.MatchWord = "0010101010 0010101010 0010101010 0010101010";
    Settings.MatchIndex[0] = true;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);
    Settings.Track = false;
    Settings.Acquire = false;
    Settings.MatchWord = "";
    Settings.MatchIndex[0] = false;

    //  EyeMask
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "EYEMASK ON");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "EYEMASK OFF");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 0, false, "EYEMASK ON");
    checkWaveletInstructions (testResults_, m_details, "SerdesCaptureSeq1", 1, false, "EYEMASK OFF");
    Settings.EyeMask = true;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 0, Settings);
    Settings.EyeMask = false;
    checkWaveletSettings (testResults_, m_details, singlePin, "SerdesCaptureSeq1", 1, Settings);

    if (isSim() == false) {
        // Don't run these on the hardware.
        std::cout << "Cleaning up ..." << std::endl;
        SERDES.DeleteAllSequences ();
        SERDES.DeleteAllWaveforms ();
        std::cout << "=== End of TestHsioWaveform test ===" << std::endl;
        return;
    }

#if EXCEPTION_TESTS_ENABLED
    std::cout << "Exception testing of AddWavelet settings ..." << std::endl;

#if NEEDS_HELP
    // Invalid Sequence Name - Causes Unit test to quit
    std::cout << "  Invalid Sequence Name ..." << std::endl;
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("InvalidCaptureSeq1", "RxDelete", "");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "OOB ON");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");

    // Invalid Waveform Name - Causes Unit test to quit
    std::cout << "  Invalid Waveform Name ..." << std::endl;
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "InvalidWaveform", "");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "OOB ON");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");
#endif

    // Invalid Settings
    //   Unknown Instruction
    std::cout << "  Unknown Instruction ..." << std::endl;

    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "RPT 1");
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "BAD_TX_INSTR ON");
    SERDES.EndSequence ("SerdesSendSeq1");

    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "BAD_RX_INSTR OFF");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");

    //  Unknown and missing Operands
    std::cout << "  Unknown and missing Operands ..." << std::endl;
    // Repeat
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "RPT 1");
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "RPT BAD_OPERAND"); // Unknown
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "RPT");             // Missing
    SERDES.EndSequence ("SerdesSendSeq1");

    //   OutOfBand  .
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "OOB BAD_OPERAND"); // Unknown
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "OOB");             // Missing
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "OOB OFF");
    SERDES.EndSequence ("SerdesSendSeq1");

    //   Jitter  .
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "JITTER BAD_OPERAND"); // Unknown
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "JITTER ON");
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "JITTER");             // Missing
    SERDES.EndSequence ("SerdesSendSeq1");

    //   Track
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "TRACK");              // Missing
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "TRACK BAD_OPERAND");  // Unknown
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "TRACK OFF");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ");          // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");

    //  Sync
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "SYNC OFF");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "SYNC");              // Missing
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "SYNC BAD_OPERAND");  // Unknown
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ");         // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");

    //  CMode
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE");              // Missing
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ");          // Need 1 wavelet with acquire true.
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE BAD_OPERAND");  // Unknown
    SERDES.EndSequence ("SerdesCaptureSeq1");

    //  EyeMask
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "EYEMASK OFF");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "EYEMASK");              // Missing
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "EYEMASK BAD_OPERAND");  // Unknown
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ");            // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");

    //   MatchWord.
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddMatchWord ("SerdesCaptureSeq1", serdesRxPins, "0010101010 0010101010 0010101010 0010101010", 1);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "MATCH1");              // Missing
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "MATCH1 OFF");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "MATCH1 BAD_OPERAND");  // Unknown
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");

    std::cout << "  Invalid Instruction usage ..." << std::endl;
    //   OutOfBand  .  Not allowed for RX pins
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "OOB ON");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");

    //   Jitter  . Not allowed for RX pins
    SERDES.DefineSequence ("SerdesCaptureSeq1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "JITTER ON");
    SERDES.AddWavelet ("SerdesCaptureSeq1", "RxDelete", "CMODE ACQ"); // Need 1 wavelet with acquire true.
    SERDES.EndSequence ("SerdesCaptureSeq1");

    // Track  .  Not allowed for TX pins
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "");
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "TRACK ON");
    SERDES.EndSequence ("SerdesSendSeq1");

    // Sync  .  Not allowed for TX pins
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "");
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "SYNC ON");
    SERDES.EndSequence ("SerdesSendSeq1");

    // Match  .  Not allowed for TX pins
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "");
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "MATCH1 ON");
    SERDES.EndSequence ("SerdesSendSeq1");

    // Cmode ACQ .  Not allowed for TX pins
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "");
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "CMODE ACQ");
    SERDES.EndSequence ("SerdesSendSeq1");

    // Cmode CMP .  Not allowed for TX pins
//    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
//    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "");
//    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "CMODE CMP");
//    SERDES.EndSequence ("SerdesSendSeq1");

    // Cmode MASK .  Not allowed for TX pins
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "");
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "CMODE MASK");
    SERDES.EndSequence ("SerdesSendSeq1");

    // EYEMASK .  Not allowed for TX pins
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "");
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "EYEMASK ON");
    SERDES.EndSequence ("SerdesSendSeq1");

    CreateMixedSendWaveforms ();

    std::cout << "  Invalid set of pins usage ..." << std::endl;
    // Defined waveform is larger than defined sequence.
    SERDES.DefineSequence ("SerdesSendSeq1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Tx12Toggle_10_1k", "");
    SERDES.AddWavelet ("SerdesSendSeq1", "Toggle_10_1k", "");
    SERDES.EndSequence ("SerdesSendSeq1");

    // Defined waveform is not part of define sequence.
    PinML Tx34Pins = "SerdesTxLane3+SerdesTxLane4";
    SERDES.DefineSequence ("SerdesSendSeq1", Tx34Pins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Tx12Toggle_10_1k", "");
    SERDES.AddWavelet ("SerdesSendSeq1", "Tx34Toggle_10_1k", "");
    SERDES.EndSequence ("SerdesSendSeq1");

    // Not all pins defined in sequence have wavelet.
    PinML Tx1234Pins = "SerdesTxLane1+SerdesTxLane2+SerdesTxLane3+SerdesTxLane4";
    SERDES.DefineSequence ("SerdesSendSeq1", Tx1234Pins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet ("SerdesSendSeq1", "Tx12Toggle_10_1k", "");
    SERDES.EndSequence ("SerdesSendSeq1");

#endif

    std::cout << "Cleaning up ..." << std::endl;
    SERDES.DeleteAllWaveforms ();
    SERDES.DeleteAllSequences ();
    std::cout << "=== End of TestHsioWavelet2 test ===" << std::endl;
    std::cout << std::endl;
} // TEST(TestHsioWavelet2)
#endif

#if ENABLE_UNDEF_RES_TIMING_SETUP_TEST
TEST(UndefineResourcesInTimingSetup)
{
    std::cout << std::endl << "=== Start of UndefineResourcesInTimingSetup test ===" << std::endl;

    PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
    PinML SerdesRxLane1 = "SerdesRxLane1";
    PinML SerdesRxLane2 = "SerdesRxLane2";
    PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
    PinML SerdesTxLane1 = "SerdesTxLane1";
    PinML SerdesTxLane2 = "SerdesTxLane2";
    PinML serdesAllPins = serdesRxPins + serdesTxPins;

    // Mimick BasicSerdesTests
    UnitTestSetupObjects setupObjects("ACMask", "SerdesFuncLevels", "SetupHSIO1GHZ");
    CHECK(setupObjects.Valid());

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();

    DatasetStruct RxTrackDs("Mask", "", "", "TRACK ON, COUNT 8192");
    DatasetStruct RxAcquireDs("Acquire", "DRAM", "", "TRACK ON, COUNT 256");

    SERDES.DefineDataset("SerdesRxDataset1", SerdesRxLane1, RxTrackDs);
    SERDES.DefineDataset("SerdesRxAcquire1", SerdesRxLane1, RxAcquireDs);
    SERDES.DefineDataset("SerdesRxDataset2", SerdesRxLane2, RxTrackDs);
    SERDES.DefineDataset("SerdesRxAcquire2", SerdesRxLane2, RxAcquireDs);

    SERDES.DefineSequence("SerdesCaptureSeq1", SerdesRxLane1, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("SerdesCaptureSeq1", "SerdesRxDataset1");
    SERDES.AddDataset("SerdesCaptureSeq1", "SerdesRxAcquire1");
    SERDES.EndSequence("SerdesCaptureSeq1");

    SERDES.DefineSequence("SerdesCaptureSeq2", SerdesRxLane2, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("SerdesCaptureSeq2", "SerdesRxDataset2");
    SERDES.AddDataset("SerdesCaptureSeq2", "SerdesRxAcquire2");
    SERDES.EndSequence("SerdesCaptureSeq2");

    DatasetStruct SerdesDs1("Drive", "", "TOGGLE", "COUNT 8192");
    DatasetStruct SerdesDs2("Drive", "", "TOGGLE", "COUNT 8192");

    SERDES.DefineDataset("SerdesTxDataset1", SerdesTxLane1, SerdesDs1);
    SERDES.DefineSequence("SerdesSendSeq1", SerdesTxLane1, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("SerdesSendSeq1", "SerdesTxDataset1");
    SERDES.EndSequence("SerdesSendSeq1");

    SERDES.DefineDataset("SerdesTxDataset2", SerdesTxLane2, SerdesDs2);
    SERDES.DefineSequence("SerdesSendSeq2", SerdesTxLane2, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset("SerdesSendSeq2", "SerdesTxDataset2");
    SERDES.EndSequence("SerdesSendSeq2");

    SERDES.Start("SerdesSendSeq1", FALSE);
    SERDES.Start("SerdesCaptureSeq1", FALSE);
    SERDES.Stop("SerdesCaptureSeq1");
    SERDES.Stop("SerdesSendSeq1");

    // This should fail because SerdesTxLane2 resource is not defined in timing setup
    SERDES.Start("SerdesSendSeq2", FALSE);

    // This should fail because SerdesRxLane2 resource is not defined in timing setup
    SERDES.Start("SerdesCaptureSeq2", FALSE);

    SERDES.Stop("SerdesCaptureSeq2");
    SERDES.Stop("SerdesSendSeq2");

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();

    std::cout << std::endl << "=== End of UndefineResourcesInTimingSetup Test ===" << std::endl;
}  // TEST(UndefineResourcesInTimingSetup)
#endif

#if ENABLE_SDRAMCONFLICT_TEST
TEST(SdramConflictOnSd)
{
    std::cout << std::endl << "=== Start of SdramConflictOnSd test ===" << std::endl;

    // For clarification...
    //   TxLane1-4 are on SD0, TxLane5-8 are on SD1.
    //   RxLane1-4 are on SD1, RxLane5-8 are on SD0

    PinML AllSerdesRxLanes;
    PinML AllSerdesTxLanes;

    UnsignedS1D Toggle_10_1k((1024 * 1) / 2, 0x02AA02AA);
    StringS1D AllSymbolInstr(1, "");  // Empty

    DatasetStruct RxTrackDs("Mask", "", "", "TRACK ON, COUNT 8192");
    DatasetStruct RxSyncDs("Mask", "", "", "TRACK ON, SYNC ON, COUNT 1024");
    DatasetStruct RxAcquireDs("Acquire", "DRAM", "", "TRACK ON, COUNT 256");
    DatasetStruct TxDs1("Drive", "", "TOGGLE", "COUNT 256, RPT 8192");
    DatasetStruct TxDs2("Drive", "DRAM", "", "COUNT 1024, RPT 10");

    // Mimick BasicSerdesTests
    // Start with Timing setup where SD0 is all Tx and SD1 is all Rx...No possible conflicts
    {
        UnitTestSetupObjects setupObjects("ACMask", "SerdesFuncLevels", "SetupHSIO");
        CHECK(setupObjects.Valid());

        AllSerdesRxLanes = "AllSerdesRxLanes";
        AllSerdesTxLanes = "AllSerdesTxLanes";

        SERDES.DefineDataset("SerdesRxTrack", AllSerdesRxLanes, RxTrackDs);
        SERDES.DefineDataset("SerdesRxSync", AllSerdesRxLanes, RxSyncDs);
        SERDES.DefineDataset("SerdesRxAcquire", AllSerdesRxLanes, RxAcquireDs);
        SERDES.DefineDataset("SerdesTxDataset1", AllSerdesTxLanes, TxDs1);
        SERDES.DefineDataset("SerdesTxDataset2", AllSerdesTxLanes, TxDs2, Toggle_10_1k, AllSymbolInstr);

        SERDES.DefineSequence("SerdesSendSeq1", AllSerdesTxLanes, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset("SerdesSendSeq1", "SerdesTxDataset1");
        SERDES.AddDataset("SerdesSendSeq1", "SerdesTxDataset2");
        SERDES.EndSequence("SerdesSendSeq1");

        SERDES.DefineSequence("SerdesCaptureSeq1", AllSerdesRxLanes, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset("SerdesCaptureSeq1", "SerdesRxTrack");
        SERDES.AddDataset("SerdesCaptureSeq1", "SerdesRxSync");
        SERDES.AddDataset("SerdesCaptureSeq1", "SerdesRxAcquire");
        SERDES.EndSequence("SerdesCaptureSeq1");

        SERDES.Start("SerdesSendSeq1", false);
        SERDES.Start("SerdesCaptureSeq1", false);

        SERDES.DeleteAllSequences();
        SERDES.DeleteAllWaveforms();
    }

    // Now use the Timing setup where all 8 Rx and Tx lanes are defined...SDRAM conflicts
    {
        UnitTestSetupObjects timingSetupObjects("ACMask", "SerdesFuncLevels8Lanes", "SetupHSIO8Lanes");
        CHECK(timingSetupObjects.Valid());

        AllSerdesRxLanes = "AllEightSerdesRxLanes";
        AllSerdesTxLanes = "AllEightSerdesTxLanes";

        SERDES.DefineDataset("SerdesRxTrack", AllSerdesRxLanes, RxTrackDs);
        SERDES.DefineDataset("SerdesRxSync", AllSerdesRxLanes, RxSyncDs);
        SERDES.DefineDataset("SerdesRxAcquire", AllSerdesRxLanes, RxAcquireDs);
        SERDES.DefineDataset("SerdesTxDataset1", AllSerdesTxLanes, TxDs1);
        SERDES.DefineDataset("SerdesTxDataset2", AllSerdesTxLanes, TxDs2, Toggle_10_1k, AllSymbolInstr);

        SERDES.DefineSequence("SerdesSendSeq1", AllSerdesTxLanes, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset("SerdesSendSeq1", "SerdesTxDataset1");
        SERDES.AddDataset("SerdesSendSeq1", "SerdesTxDataset2");
        SERDES.EndSequence("SerdesSendSeq1");

        SERDES.DefineSequence("SerdesCaptureSeq1", AllSerdesRxLanes, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset("SerdesCaptureSeq1", "SerdesRxTrack");
        SERDES.AddDataset("SerdesCaptureSeq1", "SerdesRxSync");
        SERDES.AddDataset("SerdesCaptureSeq1", "SerdesRxAcquire");
        SERDES.EndSequence("SerdesCaptureSeq1");

        // Should get error message for each start...
        SERDES.Start("SerdesSendSeq1", false);
        SERDES.Start("SerdesCaptureSeq1", false);

        SERDES.DeleteAllSequences();
        SERDES.DeleteAllWaveforms();
    }

    std::cout << std::endl << "=== End of SdramConflictOnSd Test ===" << std::endl;
}  // TEST(SdramConflictOnSd)
#endif

#ifdef ENABLE_SPR154318
TEST(SPR154318)
{
    std::cout << std::endl << "=== SPR154318 test ===" << std::endl;

    UnsignedS1D digrfv4_hsio_snd_ary(42, 0);
    PinML cap_pin("SerdesRxLane2P");
    PinM send_pin("SerdesTxLane2P");
    UnsignedS CAP_SYMBOLS(84);

    UnitTestSetupObjects timingSetupObjects("ACMask", "SerdesFuncLevels8Lanes", "SPR154318_PatSetup");

    SERDES.DeleteAllWaveforms();
    SERDES.Initialize(cap_pin + send_pin);

    SERDES.DefineSendWaveform("Send_data", send_pin, digrfv4_hsio_snd_ary);

    SERDES.DefineSequence("SendSequence", send_pin, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet("SendSequence", "Send_data", "RPT INF");
    SERDES.EndSequence("SendSequence");

    //------------------------------
    // Defines for HSIO_RX SEQUENCES
    //------------------------------

    SERDES.DefineCaptureWaveform("StrobeAlignement", cap_pin, 8000);
    SERDES.DefineCaptureWaveform("SyncK28.5", cap_pin, 2 * CAP_SYMBOLS);
    SERDES.DefineCaptureWaveform("Cap_data", cap_pin, CAP_SYMBOLS);  // should be multiple of ten  > 16

    SERDES.DefineSequence("CapSequence", cap_pin, SERDES_DISPARITY_NONE, 10);
    SERDES.AddWavelet("CapSequence", "StrobeAlignement", "TRACK ON");
    SERDES.AddWavelet("CapSequence", "SyncK28.5", "SYNC ON");
    SERDES.AddWavelet("CapSequence", "Cap_data", "TRACK ON");  //        SERDES.AddWavelet ("CapSequence","Cap_data", "MATCH xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx0101111100 ON" );
    SERDES.EndSequence("CapSequence");

    // STARTING SEQUENCES
    //--------------------
    SERDES.Start("SendSequence", false);
    SERDES.Start("CapSequence", false);

    SERDES.DeleteAllWaveforms();

}
#endif
