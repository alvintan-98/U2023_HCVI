//-----------------------------------------------------------------------------
// TestHsioEyeLIB.cpp
//-----------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// #include <hwp.h>

#include <unit_test/LtxUtso.h>
#include <HsioCtrl.h>
#include "testerbus/manager/TesterBusIf.h"

using namespace std;

bool isEUT = false;  // TestHsioEyeEUT.cpp set true

#define FAIL_HI 10200
#define FAIL_LO 1
#define PASS_HI 0
#define PASS_LO 0
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

#define RX_KIND 0
#define TX_KIND 1
#define CPU_TRIGGERED 0
#define SYS_TRIGGERED 1
#define EPSILON  0.2   // 20% UI for jitter amplitude test

enum EYE_MEASURE_TEST_POINT_IDX
{
        A_0 = 0, B_1 = 1, C_2 = 2, D_3 = 3, E_4 = 4, F_5 = 5
};

    PinML serdesRx2 = "SerdesRxLane2";
    PinML serdesTx2 = "SerdesTxLane2";
    PinML serdesRxPins = "SerdesRxLane2+SerdesRxLane1";
    PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
    PinML serdesAllPins = serdesRxPins + serdesTxPins;

    bool jitterOn = true;
    bool eyeMeasureBitOn = true; // false will run the segment without eyeMask bit attribute
    bool eyeMeasureOn = true;    // eyeMeasureOn should not be both true
    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager ();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager ("serdes");
    UTL_DRIVER *hsioDriver = driverMgr->GetDriver("hsio");

    // return true is on simulator
    bool isSim ()
    {
        static bool isSim = driverMgr->isSimulator ();
        return isSim;
    } // isSim()

    void checkAlarms (UnitTest::TestResults& testResults_,
                      const UnitTest::TestDetails& m_details,
                      PinML Pins,
                      SERDES_ALARMS expectedAlarm)
    {

        //std::cout << "Get the Alarm Code Wait." << std::endl;
        SerdesAlarmsM1D alarmCode = SERDES.ReadAlarms (Pins);
        //PrintAlarmCodeValues (serdesAllPins, alarmCode);

        // CHECK the Alarm code
        for (int ii = 0; ii < Pins.GetNumPins (); ii++) {
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                CHECK (alarmCode[site_iter.GetValue()][ii] == expectedAlarm);
                if (alarmCode[site_iter.GetValue ()][ii] != expectedAlarm) {
                    std::cout << "  Error Check Alarm Code for pin: " << Pins[ii].GetName () << " site: " << site_iter.GetValue () << " = " << alarmCode[site_iter.GetValue ()][ii] << ", expected " << expectedAlarm << std::endl;
                } //
            } // for (site_iter.Begin(); !site_iter.End(); site_iter++)
        } // for (int ii=0; ii<pins.GetNumPins(); ii++)
    }

    void checkWaitStatus (UnitTest::TestResults& testResults_,
                          const UnitTest::TestDetails& m_details,
                          StringS sequenceName,
                          StringS waveformName,
                          TMResultM expectedStatus)
    {

        if (waveformName == "") {
            TMResultM sendWaitStatus = SERDES.WaitForSequenceResult(sequenceName, TM_PASS);
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                SITE _site = site_iter.GetValue ();
                CHECK (sendWaitStatus[_site] == expectedStatus[_site]);
                if (sendWaitStatus[_site] != expectedStatus[_site]) {
                    std::cout << "  Error Checking Wait status on Sequence " << sequenceName << " for site: " << _site << " = " << sendWaitStatus[_site] << ", expected " << expectedStatus << std::endl;
                }
            }
        }
        else {
            TMResultM sendWaitStatus = SERDES.WaitForSequenceResult(sequenceName, waveformName, TM_PASS);
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                SITE _site = site_iter.GetValue ();
                CHECK (sendWaitStatus[_site] == expectedStatus[_site]);
                if (sendWaitStatus[_site] != expectedStatus[_site]) {
                    std::cout << "  Error Checking Wait status on Sequence " << sequenceName << ", Waveform " << waveformName << " for site: " << _site << " = " << sendWaitStatus[_site] << ", expected " << expectedStatus << std::endl;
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
        for (int ii = 0; ii < Pins.GetNumPins (); ii++) {
            SiteIter site_iter = ActiveSites.Begin ();
            for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
                CHECK (sendErrorCode[site_iter.GetValue()][ii] == expectedCode);
                if (sendErrorCode[site_iter.GetValue ()][ii] != expectedCode) {
                    std::cout << "  Error Check Error Code from Wait for pin: " << Pins[ii].GetName () << " site: " << site_iter.GetValue () << " = " << sendErrorCode[site_iter.GetValue ()][ii] << ", expected " << expectedCode << std::endl;
                } //
            } // for (site_iter.Begin(); !site_iter.End(); site_iter++)
        } // for (int ii=0; ii<pins.GetNumPins(); ii++)
    }

    bool checkCache(PinML pins, FloatM1D & FM1DTime, FloatM1D & FM1DLevel)
    {
        bool passing = true;

        FloatM2D time(pins.GetNumPins(), 6, 0.0);
        UnsignedM1D timeSize(pins.GetNumPins(), 0);
        FloatM2D level(pins.GetNumPins(), 6, 0.0);
        UnsignedM1D levelSize(pins.GetNumPins(), 0);
        UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureResult(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, UTL_VOID, UTL_VOID, time, timeSize, level, levelSize );
        serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, pins, eyeMeasureResult);

        const utl_IPinML iPins = UTL_GetInternalPinML(pins);
        HsioIterator HsioIter (iPins, HsioIterator::hsio_resource_grp_4_rx, ACTIVE_SITES);
        while (HsioIter.Next() != NO_MORE_RESOURCES) {
            int instance = HsioIter.GetInstance();
            SITE site = HsioIter.GetSite();
            int pinIndex = HsioIter.GetPinSRec()->GetPinIndex();
            int size = levelSize[site][pinIndex];
            if (level[site][pinIndex].Slice(0, size - 1) != FM1DLevel[site]) {
            // (prLevel->GetCache(instance) != FM1DLevel[site]) {
                passing = false;
                cout << "Fail CheckCache   Level Cache:" << level[site][pinIndex].Slice(0, size - 1) << "    expected value:" << FM1DLevel[site] \
                     << "   site:" << site << "   **" << endl;
            }
            size = timeSize[site][pinIndex];
            if (time[site][pinIndex].Slice(0,size - 1) != FM1DTime[site]) {
            //if (prTime->GetCache(instance) != FM1DTime[site]) {
                passing = false;
                cout << "Fail CheckCache   Timing Cache:" << time[site][pinIndex].Slice(0,size - 1) << "    expected value:" << FM1DTime[site] \
                     << "   site:" << site << "   **" << endl;
            }
        }
        return passing;
    }

    int countLongestZeroes(UnsignedS1D ary) {
        int count = 0;
        int max   = 0;
        for (int i = 0; i < ary.GetSize(); i++) {
            if (ary[i] == 0) {
                if (++count > max) {
                    max = count;
                }
            }
            else {
                count = 0;
            }
        }
        return max;
    }

    bool checkResult(bool dump, PinML pins,UnsignedM2D &EMFailData, unsigned lowLimit[], unsigned highLimit[], const char * traceMsg)
    {
        bool passing = true;
        const utl_IPinML iPins = UTL_GetInternalPinML(pins);
        HsioIterator HsioIter (iPins, HsioIterator::hsio_resource_grp_4_rx, ACTIVE_SITES);
        int tch = NO_MORE_RESOURCES;
        while ((tch = HsioIter.Next ()) != NO_MORE_RESOURCES) {
            int pinIndex = HsioIter.GetPinSRec() -> GetPinIndex();
            UTL::SITE siteIndex = HsioIter.GetSite ();
            int size = EMFailData.GetSize(1);
            for (int j = 0; j < size; j++) {
                cout << traceMsg << j << "th point fail count:" << setw(5) << EMFailData[siteIndex][pinIndex][j]  \
                 << "    lowLimit:"  << lowLimit[j] << "     highLimit:" << setw(5) << highLimit[j] << "    Site:" << siteIndex \
                 << "    PinIndex:" <<  pinIndex ;
                if ((EMFailData[siteIndex][pinIndex][j] < lowLimit[j]) ||
                    (EMFailData[siteIndex][pinIndex][j] > highLimit[j])){
                   cout << "    **FAIL " << endl;
                   passing = false;
                }
                else {
                   cout << endl;
                }
            }
       }// while ((resource = HsioIter.Next ()) != NO_MORE_RESOURCES)
        return passing;
    }
///   DEBUG !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

    void dumpReg(const char * traceMsg, PinML pins, bool dump) {

          CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

          cout << traceMsg << endl;

          if (!dump) return;

          IntM1D intReadData(pins.GetNumPins());
          FloatM1D floatReadData(pins.GetNumPins());

          HsioCtrl->HsioRead(BFAULT, pins, intReadData);
          cout << hex << "BFAULT : " << intReadData << endl;

          HsioCtrl->HsioRead(SERRORST, pins, intReadData);
          cout << hex << "SERRORST : " << intReadData << endl;
          HsioCtrl->HsioRead(SEMFLST, pins, intReadData);
          cout << hex << "SEMFLST : " << intReadData << endl;
          HsioCtrl->HsioRead(SEMCTL, pins, intReadData);
          cout << hex << "SEMCTL : " << intReadData << endl;

          HsioCtrl->HsioRead(SEMSTB0, pins, intReadData);
          cout << hex << "SEMSTB0 : " << intReadData << endl;
          HsioCtrl->HsioRead(SEMSTB1, pins, intReadData);
          cout << hex << "SEMSTB1 : " << intReadData << endl;

          HsioCtrl->HsioRead(BDCRHREF, pins, floatReadData);
          cout << hex << "BDCRHREF : "  << floatReadData << endl;
          HsioCtrl->HsioRead(BDCRHREFU, pins, floatReadData);
          cout << hex << "BDCRHREFU : " << floatReadData << endl;
          HsioCtrl->HsioRead(BDCRHREFD, pins, floatReadData);
          cout << hex << "BDCRHREFD : " << floatReadData << endl;

          HsioCtrl->HsioRead(SDCRHCR, pins, floatReadData);
          cout << hex << "SDCRHCR : "  << floatReadData << endl;
          HsioCtrl->HsioRead(SDCRHCRUP, pins, floatReadData);
          cout << hex << "SDCRHCRUP : " << floatReadData << endl;
          HsioCtrl->HsioRead(SDCRHCRDN, pins, floatReadData);
          cout << hex << "SDCRHCRDN : " << floatReadData << endl;

          const utl_IPinML iPins = UTL_GetInternalPinML(pins);
          int tch = NO_MORE_RESOURCES;
          HsioIterator HsioIter (iPins, HsioIterator::hsio_resource_grp_4_rx, ACTIVE_SITES);
          while ((tch = HsioIter.Next ()) != NO_MORE_RESOURCES) {
              int pinIndex = HsioIter.GetPinSRec() -> GetPinIndex();
              const SITE site = HsioIter.GetSite ();
              unsigned int iVal;
              HsioCtrl->HsioWrite(SEMFLCIX, tch, (unsigned int)0, "w SEMFLCIX.%d %08x");
              for (int i = 0; i < 12; i++) {
                 HsioCtrl->HsioRead(SEMFLCDA, tch, iVal);
//                 if (iVal == 0) continue;
                 cout << dec <<  "SEMFLCDA["<< i << "] pinIdx:" << pinIndex << ".tch"<< tch << " site:" << site << " :" << iVal  << endl;
              }
         }// while ((resource = HsioIter.Next ()) != NO_MORE_RESOURCES)

  }
   ///   DEBUG !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

} // namespace

//
// Test Macro to Setup Burst Pattern Sequence
//   passingPatternFlag: setup a passing pattern burst if true. Otherwise, pattern burst will fail.
//   compareAttribute Rx lanes pattern segment attribute
//   sendAttribute: Tx lanes pattern segment attribute
//
#define SETUP_TEST( passingPatternFlag, rxPins, txPins, compareAttribute, sendAttribute ) \
unsigned int togglePat = 0; \
if (passingPatternFlag)  \
    togglePat = 0x02AA02AA;\
else \
    togglePat = 0x02BA02AA; \
StringS rxAttribute = compareAttribute; \
StringS txAttribute = sendAttribute; \
\
bool connectedToTester = evc_RunTime::ConnectedToTester(); \
\
FloatS tVal = 100.0e-3;  \
SERDES.SetTimeout (tVal);UnsignedS1D Toggle_10_1k   ((1024 * 1) / 2, togglePat); \
StringS1D AllRxSymbolInstr (1, "");   \
\
DatasetStruct RxTrack_8k           ("Mask",    "",     "",       "TRACK ON, COUNT 8192"); \
DatasetStruct RxSync_1k            ("Mask",    "",     "",       "TRACK ON, SYNC ON, COUNT 1024"); \
DatasetStruct RxMatch_256          ("Mask",    "",     "",       "TRACK ON, MATCH1 ON, COUNT 256"); \
DatasetStruct DramRxMatchComp      ("Compare", "SRAM", "",       rxAttribute); \
SERDES.DefineDataset ("SerdesRxTrack_8k",      rxPins,     RxTrack_8k); \
SERDES.DefineDataset ("SerdesRxSync_1k",       rxPins,     RxSync_1k); \
SERDES.DefineDataset ("SerdesRxMatch_256",     rxPins,     RxMatch_256); \
SERDES.DefineDataset ("RxDramCompare_10_1k",   rxPins,     DramRxMatchComp, Toggle_10_1k,   AllRxSymbolInstr); \
\
SERDES.DefineSequence ("SerdesCaptureSeqCompareDram1", rxPins, SERDES_DISPARITY_NONE, 10); \
  SERDES.AddMatchWord ("SerdesCaptureSeqCompareDram1", rxPins, "1010101010 1010101010 1010101010 1010101010", 1); \
  SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxTrack_8k"); \
  SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxSync_1k"); \
  SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "SerdesRxMatch_256"); \
  SERDES.AddDataset   ("SerdesCaptureSeqCompareDram1", "RxDramCompare_10_1k"); \
  SERDES.EndSequence ("SerdesCaptureSeqCompareDram1"); \
\
  DatasetStruct BiToggle_10_8k   ("Drive", "", "TOGGLE", "COUNT 8192"); \
  DatasetStruct BiToggle_10_2k   ("Drive", "", "TOGGLE", txAttribute); \
  DatasetStruct BiK28_5_1k       ("Drive", "", "K28_5",  "COUNT 0x400"); \
  SERDES.DefineDataset ("SerdesTxBiToggle_8k", txPins, BiToggle_10_8k); \
  SERDES.DefineDataset ("SerdesTxBiToggle_2k", txPins, BiToggle_10_2k); \
  SERDES.DefineDataset ("SerdesTxBiK28_5_1k",  txPins, BiK28_5_1k); \
\
  SERDES.DefineSequence ("SerdesSendSeqBi", txPins, SERDES_DISPARITY_NONE, 10); \
    SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_8k"); \
    SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiK28_5_1k"); \
    SERDES.AddDataset ("SerdesSendSeqBi", "SerdesTxBiToggle_2k"); \
  SERDES.EndSequence ("SerdesSendSeqBi"); \

//
// Test Macro for various Eye Measure Test setups based on aryT and aryV values
//
#define TEST_EYE_MEASURE( dump, msg, serdesRxPins ) \
        PinML rcvPins = serdesRxPins ;\
        FloatM1D testPointsTime = FloatM1D(aryT); \
        FloatM1D testPointsVolt = FloatM1D(aryV); \
        if (eyeMeasureOn) { \
            if (dump) { \
               system ("shmem +C30 bits -h ev_hsio_debug   0xffffffff"); \
            } \
            SERDES.SetupEyeMeasure(rcvPins, testPointsTime, testPointsVolt); \
        } \
         SERDES.Start ("SerdesSendSeqBi", TRUE); \
         SERDES.Start ("SerdesCaptureSeqCompareDram1", TRUE); \
         checkAlarms (testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE); \
         SYS.GenerateTrigger("CPU_trig1"); \
         RunTime.Breakpoint ("AfterBurst", "TestHsioEyeMaskBurst: After Burst"); \
         TIME.Wait(3.0); \
         checkWaitStatus (testResults_, m_details, "SerdesSendSeqBi", "", TM_PASS); \
         checkErrorCodeFromWait (testResults_, m_details, serdesTxPins, SERDES_STATUS_USER_KEEP_ALIVE); \
         /*checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareDram1", "", TM_PASS);*/ \
         /*checkWaitStatus (testResults_, m_details, "SerdesCaptureSeqCompareDram1", "", false); May or May not have COMPARE_FAIL */ \
         /*dumpReg("Reg Dump After checkWaitStatus(SerdesCaptureSeqCompareDram1)",rcvPins, true); */ \
         /*checkErrorCodeFromWait (testResults_, m_details, rcvPins, SERDES_STATUS_HOME_KEEP_ALIVE); May or May not have COMPARE_FAIL */ \
         if (eyeMeasureOn) { \
             UnsignedM2D EyeMeasFailCnt(rcvPins.GetNumPins(), 6, 0); \
             TMResultM result(TM_PASS); \
             result = SERDES.ReadEyeMeasureResult(rcvPins, EyeMeasFailCnt); \
             CHECK (checkResult(false, rcvPins, EyeMeasFailCnt, loLimit, hiLimit,msg)); \
             if (dump) { \
                 dumpReg("REG Dump after EYEMeasure", rcvPins, true); \
                 cout << "***  result:" << result << endl ; \
             } \
         } \
         SERDES.Stop ("SerdesCaptureSeqCompareDram1"); \
         SERDES.Stop ("SerdesSendSeqBi"); \
         if (dump) { \
             system ("shmem +C30 bits -h ev_hsio_debug   0"); \
         }


// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("Xseries"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1075, 0, 100))); // FVLB2
}

TEST(Begin)
{
    if ( isSim() ) {
        printf ("\n--- Simulating tester ---\n");
    }
    else {
        printf ("\n--- Using tester ---\n");
    }
    printf( "--- Using %d sites ---\n\n", ActiveSites.GetNumSites() );

}

#if 1
TEST(CheckGetForfSize)
{
     PinML lane1Pins = "SerdesRxLane1";
     double ary2T[2] = { 0.1, 0.9 };
     double ary2V[2] = { 0.4, 0.4 };
     FloatM1D testPointsTime = FloatM1D(ary2T);
     FloatM1D testPointsVolt = FloatM1D(ary2V);

     SERDES.SetupEyeMeasure(lane1Pins, testPointsTime, testPointsVolt);

     FloatM2D time(lane1Pins.GetNumPins(), 6, 0.0);
     UnsignedM1D timeSize(lane1Pins.GetNumPins(), 0);
     FloatM2D level(lane1Pins.GetNumPins(), 6, 0.0);
     UnsignedM1D levelSize(lane1Pins.GetNumPins(), 0);
     UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureResult(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, UTL_VOID, UTL_VOID, time, timeSize, level, levelSize );
     serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, lane1Pins, eyeMeasureResult);
     CHECK(timeSize  == 2);
     CHECK(levelSize == 2);
}
#endif

#if 1
TEST(PositiveTestHsioEye)
{
    cout << "==== Start PositiveTestHsioEye Test ===" << endl;

    double ary2T[2] = { 0.1, 0.9 };
    double ary2V[2] = { 0.4, 0.4 };
    FloatM1D testPointsTime = FloatM1D(ary2T);
    FloatM1D testPointsVolt = FloatM1D(ary2V);
    SERDES.SetupEyeMeasure(serdesAllPins, testPointsTime, testPointsVolt);
    CHECK(checkCache(serdesRxPins, testPointsTime, testPointsVolt));

    double ary4T[4] = { 0.1, 0.9, 0.5, 0.5 };
    double ary4V[4] = { 0.4, 0.4, 0.8, 0.2 };
    testPointsTime = FloatM1D(ary4T);
    testPointsVolt = FloatM1D(ary4V);
    SERDES.SetupEyeMeasure(serdesRxPins, testPointsTime, testPointsVolt);
    CHECK(checkCache(serdesRxPins, testPointsTime, testPointsVolt));

    double ary6T[6] = { 0.1, 0.9, 0.4, 0.4, 0.7, 0.7};
    double ary6V[6] = { 0.4, 0.4, 0.8, 0.2, 0.8, 0.2};
    testPointsTime = FloatM1D(ary6T);
    testPointsVolt = FloatM1D(ary6V);
    SERDES.SetupEyeMeasure(serdesRxPins, testPointsTime, testPointsVolt);
    CHECK(checkCache(serdesRxPins, testPointsTime, testPointsVolt));

    double ary6T_2nd[6] = { 0.05, 0.95, 0.35, 0.35, 0.75, 0.75};
    double ary6V_2nd[6] = { 0.3, 0.3, 0.9, 0.1, 0.9, 0.1};
    testPointsVolt = FloatM1D(ary6V_2nd); // Should still work with ary6T
    SERDES.SetupEyeMeasure(serdesRxPins, UTL_VOID, testPointsVolt);
    CHECK(checkCache(serdesRxPins, testPointsTime, testPointsVolt));
    testPointsTime = FloatM1D(ary6T_2nd); // Should still work with ary6V_2nd
    SERDES.SetupEyeMeasure(serdesRxPins, testPointsTime, UTL_VOID);
    CHECK(checkCache(serdesRxPins, testPointsTime, testPointsVolt));

    TMResultM result(TM_PASS);
    result = SERDES.ReadEyeMeasureResult(serdesRxPins);
    CHECK( result != TM_PASS); // could be TM_NOTEST or TM_FAIL depends on hardware states in HUT
    SERDES.SetupEyeMeasure(serdesRxPins, UTL_VOID, UTL_VOID); // Eye Test will be disabled
    result = SERDES.ReadEyeMeasureResult(serdesRxPins);
    CHECK (result == TM_NOTEST);

    cout << "==== End Of  PositiveTestHsioEye Test ===" << endl;
} //
#endif

#if 1
TEST(NegativeTestHsioEye)
{
    if (!isSim())
    {  // software only test
        return;
    }
    if (!isEUT)
    {    // only do NegativeTest in EUT
        return;
    }
    cout << "==== Start NegativeTestHsioEye Test ====" << endl;

    // minMax check with per site variations
    double ary2T[2] = { 0.1, 0.9 };
    double ary2V[2] = { 0.4, 0.4 };

    FloatM1D tPointTime = FloatM1D(ary2T);  // a Good setup to start with
    FloatM1D tPointVolt = FloatM1D(ary2V);
    tPointTime[SITE_2][0] = -0.001;        // one bad min timing
    SERDES.SetupEyeMeasure(serdesAllPins, tPointTime, tPointVolt);

    tPointTime = FloatM1D(ary2T);          // a Good setup to start with
    tPointVolt = FloatM1D(ary2V);
    tPointVolt[SITE_1][0] = -1.501;        // one bad min level
    SERDES.SetupEyeMeasure(serdesAllPins, tPointTime, tPointVolt);

    tPointTime = FloatM1D(ary2T);          // a Good setup to start with
    tPointVolt = FloatM1D(ary2V);
    tPointTime[SITE_1][1] = 1.001;         // one bad max timing
    SERDES.SetupEyeMeasure(serdesAllPins, tPointTime, tPointVolt);

    tPointTime = FloatM1D(ary2T);          // a Good setup to start with
    tPointVolt = FloatM1D(ary2V);
    tPointVolt[SITE_2][1] = 1.501;         // one bad max level
    SERDES.SetupEyeMeasure(serdesAllPins, tPointTime, tPointVolt);

    tPointTime = FloatM1D(ary2T);          // a Good setup to start with
    tPointVolt = FloatM1D(ary2V);
    tPointVolt[SITE_1][0] = -1.502;         // one bad max level
    tPointTime[SITE_2][1] = 1.002;         // one bad max timing
    SERDES.SetupEyeMeasure(serdesAllPins, tPointTime, tPointVolt);

    // ary size can only be 2, 4, 6    can not be 1
    tPointTime = FloatM1D(ary2T);  // a Good setup to start with
    tPointVolt = FloatM1D(ary2V);
    SERDES.SetupEyeMeasure(serdesAllPins, tPointTime, tPointVolt);

    // ary size can not be 1
    double ary1T[1] = { 0.1 };
    double ary1V[1] = { 0.4 };
    tPointTime = FloatM1D(ary1T);
    tPointVolt = FloatM1D(ary1V);
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, UTL_VOID);
    SERDES.SetupEyeMeasure(serdesRxPins, UTL_VOID, tPointVolt);

    // ary size can not be 3
    double ary3T[3] = { 0.1, 0.5, 0.9 };
    double ary3V[3] = { 0.4, 0.4, 0.4 };
    tPointTime = FloatM1D(ary3T);
    tPointVolt = FloatM1D(ary3V);
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, UTL_VOID);
    SERDES.SetupEyeMeasure(serdesRxPins, UTL_VOID, tPointVolt);

    // ary size can not be 5
    double ary5T[5] = { 0.1, 0.9, 0.7, 0.7, 0.4 };
    double ary5V[5] = { 0.4, 0.4, 0.8, 0.2, 0.8 };
    tPointTime = FloatM1D(ary5T);
    tPointVolt = FloatM1D(ary5V);
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, UTL_VOID);
    SERDES.SetupEyeMeasure(serdesRxPins, UTL_VOID, tPointVolt);

    // ary size can not be 7
    double ary7T[7] = { 0.1, 0.9, 0.7, 0.7, 0.4, 0.4, 0.4 };
    double ary7V[7] = { 0.4, 0.4, 0.8, 0.2, 0.8, 0.2, 0.4 };
    tPointTime = FloatM1D(ary7T);
    tPointVolt = FloatM1D(ary7V);
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, tPointVolt);

    // ary size must be the same
    double ary4T[4] = { 0.1, 0.9, 0.5, 0.5 };
    double ary4V[4] = { 0.4, 0.4, 0.8, 0.2 };
    double ary6T[6] = { 0.1, 0.9, 0.4, 0.4, 0.7, 0.7 };
    double ary6V[6] = { 0.4, 0.4, 0.8, 0.2, 0.8, 0.2 };
    tPointTime = FloatM1D(ary4T);
    tPointVolt = FloatM1D(ary6V);
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, tPointVolt);
    tPointTime = FloatM1D(ary6T);
    tPointVolt = FloatM1D(ary4V);
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, tPointVolt);
    tPointTime = FloatM1D(ary2T);
    tPointVolt = FloatM1D(ary4V);
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, tPointVolt);
    tPointTime = FloatM1D(ary4T);
    tPointVolt = FloatM1D(ary2V);
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, tPointVolt);

    // accepted ary size will be cached. Then 4T and 6V will fail the same size check.
    tPointTime = FloatM1D(ary4T);  // A good start here
    tPointVolt = FloatM1D(ary4V);
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, tPointVolt);
    tPointVolt = FloatM1D(ary6V);       // Fail 4T and 6V size check
    SERDES.SetupEyeMeasure(serdesRxPins, UTL_VOID, tPointVolt);
    tPointTime = FloatM1D(ary6T);       // Fail 4V and 6T size check
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, UTL_VOID);

    double aryBad2T_B[2] = { 0.4, 0.4 };  // A < B
    double aryBad2V_B[2] = { 0.4, 0.45 };  // A = B
    double aryBad4T_A[4] = { 0.1, 0.9, 0.55, 0.5 };  // A < B, C = D
    double aryBad4V_A[4] = { 0.4, 0.4, 0.8, 0.5 };  // A = B, D < A < C
    double aryBad6T_A[6] = { 0.1, 0.9, 0.4, 0.7, 0.4, 0.4 };  //B > E (==F)  > C (==D)  > A
    double aryBad6V_A[6] = { 0.4, 0.4, 0.8, 0.2, 0.8, 0.8 };  //C (==E)  > A (==B)  > D (==F)

    tPointTime = FloatM1D(ary2T);  // a good setup to start with
    tPointVolt = FloatM1D(ary2V);
    SERDES.SetupEyeMeasure(serdesAllPins, tPointTime, tPointVolt);
    tPointTime[SITE_2][0] = 0.4;  // just site2 is not 0.1..0.9. Make sure it would fail
    tPointTime[SITE_2][1] = 0.4;
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, UTL_VOID);
    tPointTime = FloatM1D(ary2T);  // a good setup to start with
    tPointTime[SITE_1][0] = 0.4;  // just site1 is not 0.1..0.9. Make sure it would fail
    tPointTime[SITE_1][1] = 0.4;
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, UTL_VOID);
    tPointTime = FloatM1D(aryBad2T_B);  // Fail value test
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, UTL_VOID);

    tPointVolt[SITE_2][0] = 0.45;  // just site2 is not 0.4..0.4. Make sure it would fail
    SERDES.SetupEyeMeasure(serdesRxPins, UTL_VOID, tPointVolt);
    tPointVolt = FloatM1D(ary2V);  // a good setup to start with
    tPointVolt[SITE_1][0] = 0.45;  // just site1 is not 0.4..0.4. Make sure it would fail
    SERDES.SetupEyeMeasure(serdesRxPins, UTL_VOID, tPointVolt);
    tPointVolt = FloatM1D(aryBad2V_B);  // Fail value test
    SERDES.SetupEyeMeasure(serdesRxPins, UTL_VOID, tPointVolt);

    tPointTime = FloatM1D(ary4T);  // A good start here
    tPointVolt = FloatM1D(ary4V);
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, tPointVolt);
    tPointTime = FloatM1D(aryBad4T_A);  // Fail value test
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, UTL_VOID);
    tPointVolt = FloatM1D(aryBad4V_A);  // Fail value test
    SERDES.SetupEyeMeasure(serdesRxPins, UTL_VOID, tPointVolt);

    tPointTime = FloatM1D(ary6T);
    tPointVolt = FloatM1D(ary6V);  // A good start here
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, tPointVolt);
    tPointTime = FloatM1D(aryBad6T_A);  // Fail value test
    SERDES.SetupEyeMeasure(serdesRxPins, tPointTime, UTL_VOID);
    tPointVolt = FloatM1D(aryBad6V_A);  // Fail value test
    SERDES.SetupEyeMeasure(serdesRxPins, UTL_VOID, tPointVolt);

    // Call the unsupported EyeScan interface
    FloatM1D tStartValue (serdesRxPins.GetNumPins(), 0.1);
    FloatM1D tStopValue  (serdesRxPins.GetNumPins(), 0.9);
    IntM1D   tNumPoints  (serdesRxPins.GetNumPins(), 100);
    FloatM1D lStartValue (serdesRxPins.GetNumPins(), 0.2);
    FloatM1D lStopValue  (serdesRxPins.GetNumPins(), 0.8);
    IntM1D   lNumPoints  (serdesRxPins.GetNumPins(), 40);
    SERDES.SetupEyeMeasure(serdesRxPins, tStartValue, tStopValue, tNumPoints, lStartValue, lStopValue, lNumPoints);

    SERDES.SetupEyeMeasure(serdesRxPins, UTL_VOID, UTL_VOID);
    // Testing mixing eyeMeasure setup error detection
    //
    StringS compareAttribute = "TRACK ON, EYEMASK ON";   // fpga will turn TRACK OFF when EYEMASK is on ;
    StringS sendAttribute = "COUNT 2048,RPT INF,JITTER ON";
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    {
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesRxPins + serdesTxPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int) 0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
        CHECK(setupObjects.Valid());
        SERDES.Connect(serdesRxPins + serdesTxPins, SERDES_DCL_TO_DUT);
    }
    {
//        // Mimick BasicSerdesTests
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                          "SerdesFuncLevels",
                                          "SetupHSIO", "SerdesSyncTable");
        CHECK(setupObjects.Valid());

        SETUP_TEST(true, serdesRxPins, serdesTxPins, compareAttribute, sendAttribute);
        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("CPU_trig1", "SysTrig1"); // Need SYS.GenerateTrigger() to be in context so no error is thrown
        //    SERDES.ConnectTrigger (serdesAllPins, "SysTrig1");
        double aryT[2] = { 0.01, 0.99 };
        double aryV[2] = { 0.0, 0.0 };
        unsigned hiLimit[2] = { FAIL_HI, FAIL_HI };
        unsigned loLimit[2] = { 0, 0 };
        SERDES.SetupEyeMeasure("SerdesRxLane1", ary4T, ary4V);  // Lane1:4 points and Lane2:2 points RX has different number of test points
        {
            TEST_EYE_MEASURE(false, "EyeMeasure negative testing mixing setup:", "SerdesRxLane2");
        }
        SERDES.SetupEyeMeasure("SerdesRxLane1", UTL_VOID, UTL_VOID);
        {
            TEST_EYE_MEASURE(false, "EyeMeasure negative testing mixing setup:", "SerdesRxLane2");
        }
        SYS.DisconnectSyncRef("CPU_trig1");

        // Test No EyeMeasure with DRAM data source
        DatasetStruct DramRxEyeComp("Compare", "DRAM", "", "EYEMASK ON");
        SERDES.DefineDataset("CompareEyeMaskDRAM", serdesRxPins, DramRxEyeComp, Toggle_10_1k, AllRxSymbolInstr);
        SERDES.DefineSequence("NegativeTestEyeMaskDRAM", serdesRxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset("NegativeTestEyeMaskDRAM", "CompareEyeMaskDRAM");
        SERDES.EndSequence("NegativeTestEyeMaskDRAM");
    }

    cout << "==== End Of NegativeTestHsioEye Test ====" << endl;
}
#endif

#if 1
TEST(TestHsioReadCounterOnSimulatorAndHardware1)
{
    UnsignedM1D value(serdesRxPins.GetNumPins(), 0);
    if (isSim())
    {    // no TestHsioEyeMaskOnHardware in EUT
        std::cout << std::endl << "=== Start of TestHsioReadCounterOnSimulator test 1 ===" << std::endl;
        SERDES.ReadCounter(serdesRxPins, SERDES_FAIL_COUNTER, value, UTL_VOID);
        CHECK(value == 0);
        SERDES.ReadCounter(serdesRxPins, SERDES_FAIL_COUNTER, value, 512);
        CHECK(value == 512);
        std::cout << std::endl << "=== End of TestHsioReadCounterOnSimulator test 1 ===" << std::endl;
        return;
    }
    std::cout << std::endl << "=== Start of TestHsioReadCounterOnHardware test 1===" << std::endl;

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();

    StringS compareAttribute = "TRACK ON";
    StringS sendAttribute = "COUNT 2048, RPT INF";

    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    {
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesRxPins + serdesTxPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int) 0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
        CHECK(setupObjects.Valid());
        SERDES.Connect(serdesRxPins + serdesTxPins, SERDES_DCL_TO_DUT);
    }
    {
        // Mimick BasicSerdesTests
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                          "SerdesFuncLevels",
                                          "SetupHSIO", "SerdesSyncTable");
        CHECK(setupObjects.Valid());

        SETUP_TEST(false, serdesRxPins, serdesTxPins, compareAttribute, sendAttribute);
        RunTime.Breakpoint("AfterDefine", "TestHsioEyeMaskBurst: After Define Sequences");

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("CPU_trig1", "SysTrig1");
        SERDES.ConnectTrigger(serdesAllPins, "SysTrig1");

        SERDES.Start("SerdesSendSeqBi", TRUE);
        SERDES.Start("SerdesCaptureSeqCompareDram1", TRUE);
        checkAlarms(testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("CPU_trig1");
        RunTime.Breakpoint("AfterBurst", "TestHsioEyeMaskBurst: After Burst");
        TIME.Wait(800.0e-3);
        checkWaitStatus(testResults_, m_details, "SerdesSendSeqBi", "", TM_PASS);
        checkErrorCodeFromWait(testResults_, m_details, serdesTxPins, SERDES_STATUS_USER_KEEP_ALIVE);
        checkWaitStatus(testResults_, m_details, "SerdesCaptureSeqCompareDram1", "", TM_FAIL);
        checkErrorCodeFromWait(testResults_, m_details, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);

        SERDES.Stop("SerdesSendSeqBi");
        SERDES.Stop("SerdesCaptureSeqCompareDram1");
        SERDES.ReadCounter(serdesRxPins, SERDES_FAIL_COUNTER, value, 20000);
        CHECK((value < 1000) && (value > 250));
        cout << "SERDES_FAIL_COUNTER:Rx value = " << value << endl;
        SERDES.ReadCounter(serdesTxPins, SERDES_FAIL_COUNTER, value, 20000);
        CHECK(value == 0);
        // TX pins has no fail couter
        cout << "SERDES_FAIL_COUNTER:Tx value = " << value << endl;

        SERDES.DisconnectTrigger(serdesAllPins);
        SYS.DisconnectSyncRef("CPU_trig1");

        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms();
    }
    {
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
        CHECK(setupObjects.Valid());
        SERDES.Disconnect(serdesAllPins, SERDES_DCL_TO_DUT);
    }

    std::cout << std::endl << "=== End of TestHsioReadCounterOnHardware test 1===" << std::endl;
    std::cout << std::endl;
}
#endif

#if 1
TEST(TestHsioEyeMaskOnHardware)
{
    if (isEUT)
    {    // no TestHsioEyeMaskOnHardware in EUT
        return;
    }
    //
    // Describe what this test is doing

    std::cout << std::endl << "=== Start of TestHsioEyeMaskOnHardware test ===" << std::endl;

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();

    StringS compareAttribute;
    if (eyeMeasureBitOn)
    {
        compareAttribute = "TRACK ON, EYEMASK ON";   // fpga will turn TRACK OFF when EYEMASK is on 
    }
    else
    {
        compareAttribute = "TRACK ON";
    }

    StringS sendAttribute;
    if (jitterOn)
    {
        sendAttribute = "COUNT 2048,RPT INF,JITTER ON";
    }
    else
    {
        sendAttribute = "COUNT 2048,RPT INF";
    }

    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    {
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesRxPins + serdesTxPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int) 0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
        CHECK(setupObjects.Valid());
        SERDES.Connect(serdesRxPins + serdesTxPins, SERDES_DCL_TO_DUT);
    }
    {
        // Mimick BasicSerdesTests
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                          "SerdesFuncLevels",
                                          "SetupHSIO", "SerdesSyncTable");
        CHECK(setupObjects.Valid());

        SETUP_TEST(true, serdesRxPins, serdesTxPins, compareAttribute, sendAttribute);
        if (jitterOn)
        {
            const FloatM1D AmplitudeM1D(serdesTxPins.GetNumPins(), 0.3);  // 30%
            SERDES.SetJitterAmplitude(serdesTxPins, AmplitudeM1D);
            CHECK( SERDES.GetJitterAmplitude(serdesTxPins) == AmplitudeM1D);

            const FloatM1D FrequencyM1D(serdesTxPins.GetNumPins(), 500000);  // 0.5MHz - 500000
            SERDES.SetJitterFrequency(serdesTxPins, FrequencyM1D);
            CHECK( SERDES.GetJitterFrequency(serdesTxPins) == FrequencyM1D);

            SERDES.SetJitterWaveform(serdesTxPins, SERDES_JT_SINE_WAVE);
            CHECK( SERDES.GetJitterWaveform(serdesTxPins) == SERDES_JT_SINE_WAVE);

            SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_PATTERN);
        }
        else
        {
            SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_OFF);
        }
        RunTime.Breakpoint("AfterDefine", "TestHsioEyeMaskBurst: After Define Sequences");

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("CPU_trig1", "SysTrig1");
        SERDES.ConnectTrigger(serdesAllPins, "SysTrig1");

        for (int j = 0; j < 6; j++)
        {
            switch (j)
            {
                case 0:
                {
                    double aryT[6] = { 0.01, 0.99, 0.4, 0.4, 0.6, 0.6 };
                    double aryV[6] = { 0.0, 0.0, 1.4, -1.4, 1.4, -1.4 };
                    unsigned hiLimit[6] = { FAIL_HI, FAIL_HI, FAIL_HI, FAIL_HI, FAIL_HI, FAIL_HI };
                    unsigned loLimit[6] = { FAIL_LO, FAIL_LO, FAIL_LO, FAIL_LO, FAIL_LO, FAIL_LO };
                    TEST_EYE_MEASURE(false, "EyeMeasure 6 Point Failing Test:", serdesRxPins);
                    cout << "--------------------------------------------------------------------------------------------" << endl;
                    RunTime.Breakpoint("After EyeMeasure 6 Point Failing Test", "TestHsioEyeMaskOnHardware: After EyeMeasure 6 Point Failing Test");
                    break;
                }
                case 1:
                {
                    double aryT[6] = { 0.48, 0.52, 0.49, 0.49, 0.51, 0.51 };
                    double aryV[6] = { 0.0, 0.0, 0.01, -0.01, 0.01, -0.01 };
                    unsigned hiLimit[6] = { PASS_HI, PASS_HI, PASS_HI, PASS_HI, PASS_HI, PASS_HI };
                    unsigned loLimit[6] = { PASS_LO, PASS_LO, PASS_LO, PASS_LO, PASS_LO, PASS_LO };
                    TEST_EYE_MEASURE(false, "EyeMeasure 6 Point Passing Test:", serdesRxPins);
                    cout << "--------------------------------------------------------------------------------------------" << endl;
                    RunTime.Breakpoint("After EyeMeasure 6 Point Passing Test", "TestHsioEyeMaskOnHardware: After EyeMeasure 6 Point Passing Test");
                    break;
                }
                case 2:
                {
                    double aryT[4] = { 0.01, 0.99, 0.5, 0.5 };
                    double aryV[4] = { 0.0, 0.0, 1.1, -1.1 };
                    unsigned hiLimit[4] = { FAIL_HI, FAIL_HI, FAIL_HI, FAIL_HI };
                    unsigned loLimit[4] = { FAIL_LO, FAIL_LO, FAIL_LO, FAIL_LO };
                    TEST_EYE_MEASURE(false, "EyeMeasure 4 Point Failing Test:", serdesRxPins);
                    cout << "--------------------------------------------------------------------------------------------" << endl;
                    RunTime.Breakpoint("After EyeMeasure 4 Point Failing Test", "TestHsioEyeMaskOnHardware: After EyeMeasure 4 Point Failing Test");
                    break;
                }
                case 3:
                {
                    double aryT[4] = { 0.45, 0.55, 0.5, 0.5 };
                    double aryV[4] = { 0.0, 0.0, 0.01, -0.01 };
                    unsigned hiLimit[4] = { PASS_HI, PASS_HI, PASS_HI, PASS_HI };
                    unsigned loLimit[4] = { PASS_LO, PASS_LO, PASS_LO, PASS_LO };
                    TEST_EYE_MEASURE(false, "EyeMeasure 4 Point Passing Test:", serdesRxPins);
                    cout << "--------------------------------------------------------------------------------------------" << endl;
                    RunTime.Breakpoint("After EyeMeasure 4 Point Passing Test", "TestHsioEyeMaskOnHardware: After EyeMeasure 4 Point Passing Test");
                    break;
                }
                case 4:
                {
                    double aryT[2] = { 0.01, 0.99 };
                    double aryV[2] = { 0.0, 0.0 };
                    unsigned hiLimit[2] = { FAIL_HI, FAIL_HI };
                    unsigned loLimit[2] = { FAIL_LO, FAIL_LO };
                    TEST_EYE_MEASURE(false, "EyeMeasure 2 Point Failing Test:", serdesRxPins);
                    cout << "--------------------------------------------------------------------------------------------" << endl;
                    RunTime.Breakpoint("After EyeMeasure 2 Point Failing Test", "TestHsioEyeMaskOnHardware: After EyeMeasure 2 Point Failing Test");
                    break;
                }
                case 5:
                {
                    double aryT[2] = { 0.49, 0.51 };
                    double aryV[2] = { 0.0, 0.0 };
                    unsigned hiLimit[2] = { PASS_HI, PASS_HI };
                    unsigned loLimit[2] = { PASS_LO, PASS_LO };
                    TEST_EYE_MEASURE(false, "EyeMeasure 2 Point Passing Test:", serdesRxPins);
                    cout << "--------------------------------------------------------------------------------------------" << endl;
                    RunTime.Breakpoint("After EyeMeasure 2 Point Passing Test", "TestHsioEyeMaskOnHardware: After EyeMeasure 2 Point Passing Test");
                    break;
                }
                default:
                    cout << "Internal Error TestHsioEyeLIB.cpp" << endl;
            }
        }
        SERDES.DisconnectTrigger(serdesAllPins);
        SYS.DisconnectSyncRef("CPU_trig1");

        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms();
    }
    {
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
        CHECK(setupObjects.Valid());
        SERDES.Disconnect(serdesAllPins, SERDES_DCL_TO_DUT);
    }

    std::cout << "=== End of TestHsioEyeMaskBurst test ===" << std::endl;
    std::cout << std::endl;

}
#endif

#if 1
TEST(TestHsioEyeMaskOnePinOnHardware)
{
    if (isEUT)
    {    // no TestHsioEyeMaskOnHardware in EUT
        return;
    }
    //
    // Describe what this test is doing

    std::cout << std::endl << "=== Start of TestHsioEyeMaskOnePinOnHardware test ===" << std::endl;

    // loop three times: first loop for POST_LOAD and PROGRAM_START
    for (int cnt = 1; cnt <= 3; ++cnt)
    {
        printf("--loop %1d/3 times\n", cnt);

        SERDES.DeleteAllSequences();
        SERDES.DeleteAllWaveforms();
        SERDES.SetupEyeMeasure(serdesAllPins, UTL_VOID, UTL_VOID);  // remove previous test's setups

        StringS compareAttribute;
        if (eyeMeasureBitOn)
        {
            compareAttribute = "TRACK ON, EYEMASK ON";   // fpga will turn TRACK OFF when EYEMASK is on 
        }
        else
        {
            compareAttribute = "TRACK ON";
        }

        StringS sendAttribute;
        if (jitterOn)
        {
            sendAttribute = "COUNT 2048,RPT INF,JITTER ON";
        }
        else
        {
            sendAttribute = "COUNT 2048,RPT INF";
        }

        CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
        {
            const utl_IPinML iPins = UTL_GetInternalPinML(serdesRx2 + serdesTx2);
            HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int) 0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Connect(serdesRx2 + serdesTx2, SERDES_DCL_TO_DUT);
        }
        {
            // Mimick BasicSerdesTests
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                              "SerdesFuncLevels",
                                              "SetupHSIO", "SerdesSyncTable");
            CHECK(setupObjects.Valid());

            SETUP_TEST(true, serdesRx2, serdesTx2, compareAttribute, sendAttribute);
            if (jitterOn)
            {
                const FloatM1D AmplitudeM1D(serdesTxPins.GetNumPins(), 0.3);  // 30%
                SERDES.SetJitterAmplitude(serdesTxPins, AmplitudeM1D);
                CHECK( SERDES.GetJitterAmplitude(serdesTxPins) == AmplitudeM1D);

                const FloatM1D FrequencyM1D(serdesTxPins.GetNumPins(), 500000);  // 0.5MHz - 500000
                SERDES.SetJitterFrequency(serdesTxPins, FrequencyM1D);
                CHECK( SERDES.GetJitterFrequency(serdesTxPins) == FrequencyM1D);

                SERDES.SetJitterWaveform(serdesTxPins, SERDES_JT_SINE_WAVE);
                CHECK( SERDES.GetJitterWaveform(serdesTxPins) == SERDES_JT_SINE_WAVE);

                SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_PATTERN);
            }
            else
            {
                SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_OFF);
            }
            RunTime.Breakpoint("AfterDefine", "TestHsioEyeMaskOnePinBurst: After Define Sequences");

            // Setup the Triggers
            // connect CPU trigger to syncref "SysTrig"
            SYS.ConnectSyncRef("CPU_trig1", "SysTrig1");
            SERDES.ConnectTrigger(serdesAllPins, "SysTrig1");

            double aryT[2] = { 0.01, 0.99 };
            double aryV[2] = { 0.0, 0.0 };
            unsigned hiLimit[2] = { FAIL_HI, FAIL_HI };
            unsigned loLimit[2] = { FAIL_LO, FAIL_LO };
            TEST_EYE_MEASURE(false, "EyeMeasure OnePin 2 Point Failing Test:", "SerdesRxLane2");
            TMResultM emResult(TM_PASS);
            UnsignedM2D EyeMeasFailCnt(1, 6, 0);
            emResult = SERDES.ReadEyeMeasureResult("SerdesRxLane2", EyeMeasFailCnt);
            CHECK(emResult == TM_FAIL);
            emResult = SERDES.ReadEyeMeasureResult("SerdesRxLane1", EyeMeasFailCnt);
            CHECK(emResult == TM_NOTEST);
            emResult = SERDES.ReadEyeMeasureResult("SerdesTxLane1", EyeMeasFailCnt);
            CHECK(emResult == TM_NOTEST);
            RunTime.Breakpoint("After EyeMeasure OnePin 2 Point Failing Test", "TestHsioEyeMaskOnHardware: After EyeMeasure OnePin 2 Point Failing Test");

            SERDES.DisconnectTrigger(serdesAllPins);
            SYS.DisconnectSyncRef("CPU_trig1");

            std::cout << "  Delete all sequences ...." << std::endl;
            SERDES.DeleteAllSequences();
            std::cout << "  Delete all waveforms ...." << std::endl;
            SERDES.DeleteAllWaveforms();
        }
        {
            // Mimick OnInit flow
            UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
            CHECK(setupObjects.Valid());
            SERDES.Disconnect(serdesAllPins, SERDES_DCL_TO_DUT);
        }
        hsioDriver->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    }
    std::cout << "=== End of TestHsioEyeMaskOnePinBurst test ===" << std::endl;
    std::cout << std::endl;
}
#endif

#if 1
TEST(TestHsioReadCounterOnSimulatorAndHardware2)
{
    UnsignedM1D value(serdesRxPins.GetNumPins(), 0);
    if (isSim())
    {    // no TestHsioEyeMaskOnHardware in EUT
        std::cout << std::endl << "=== Start of TestHsioReadCounterOnSimulator test 2===" << std::endl;
        SERDES.ReadCounter(serdesRxPins, SERDES_FAIL_COUNTER, value, UTL_VOID);
        CHECK(value == 0);
        SERDES.ReadCounter(serdesRxPins, SERDES_FAIL_COUNTER, value, 512);
        CHECK(value == 512);
        std::cout << std::endl << "=== End of TestHsioReadCounterOnSimulator test 2===" << std::endl;
        return;
    }
    std::cout << std::endl << "=== Start of TestHsioReadCounterOnHardware test2 ===" << std::endl;

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();

    StringS compareAttribute = "TRACK ON";
    StringS sendAttribute = "COUNT 2048, RPT INF";

    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    {
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesRxPins + serdesTxPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int) 0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
        CHECK(setupObjects.Valid());
        SERDES.Connect(serdesRxPins + serdesTxPins, SERDES_DCL_TO_DUT);
    }
    {
        // Mimick BasicSerdesTests
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                          "SerdesFuncLevels",
                                          "SetupHSIO", "SerdesSyncTable");
        CHECK(setupObjects.Valid());

        SETUP_TEST(false, serdesRxPins, serdesTxPins, compareAttribute, sendAttribute);

        RunTime.Breakpoint("AfterDefine", "TestHsioEyeMaskBurst: After Define Sequences");

        // Setup the Triggers
        // connect CPU trigger to syncref "SysTrig"
        SYS.ConnectSyncRef("CPU_trig1", "SysTrig1");
        SERDES.ConnectTrigger(serdesAllPins, "SysTrig1");

        SERDES.Start("SerdesSendSeqBi", TRUE);
        SERDES.Start("SerdesCaptureSeqCompareDram1", TRUE);
        checkAlarms(testResults_, m_details, serdesAllPins, SERDES_ALARM_NONE);
        SYS.GenerateTrigger("CPU_trig1");
        RunTime.Breakpoint("AfterBurst", "TestHsioEyeMaskBurst: After Burst");
        TIME.Wait(800.0e-3);
        checkWaitStatus(testResults_, m_details, "SerdesSendSeqBi", "", TM_PASS);
        checkErrorCodeFromWait(testResults_, m_details, serdesTxPins, SERDES_STATUS_USER_KEEP_ALIVE);
        checkWaitStatus(testResults_, m_details, "SerdesCaptureSeqCompareDram1", "", TM_FAIL);
        checkErrorCodeFromWait(testResults_, m_details, serdesRxPins, SERDES_STATUS_COMPARE_FAILURES);

        SERDES.Stop("SerdesSendSeqBi");
        SERDES.Stop("SerdesCaptureSeqCompareDram1");
        SERDES.ReadCounter(serdesRxPins, SERDES_FAIL_COUNTER, value, 20000);
        CHECK((value < 1000) && (value > 250));
        cout << "SERDES_FAIL_COUNTER:Rx value = " << value << endl;
        SERDES.ReadCounter(serdesTxPins, SERDES_FAIL_COUNTER, value, 20000);
        CHECK(value == 0);
        // TX pins has no fail couter
        cout << "SERDES_FAIL_COUNTER:Tx value = " << value << endl;

        SERDES.DisconnectTrigger(serdesAllPins);
        SYS.DisconnectSyncRef("CPU_trig1");

        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms();
    }
    {
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
        CHECK(setupObjects.Valid());
        SERDES.Disconnect(serdesAllPins, SERDES_DCL_TO_DUT);
    }

    std::cout << "=== End of TestHsioEyeMaskBurst test 2===" << std::endl;
    std::cout << std::endl;
}
#endif

#if 1
TEST(TestHsioJitterAmplitudeWithEyeMeasure)
{
    if (isEUT || isSim())
    {    // no TestHsioJitterAmplitudeWithEyeMeasure in EUT or with simulator
        return;
    }
    //
    // Describe what this test is doing

    std::cout << std::endl << "=== TestHsioJitterAmplitudeWithEyeMeasure test ===" << std::endl;

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(serdesAllPins, UTL_VOID, UTL_VOID);  // remove previous test's setups

    StringS compareAttribute = "TRACK ON, EYEMASK ON";
    StringS sendAttribute = "COUNT 2048,RPT INF,JITTER ON";

    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    {
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesRxPins + serdesTxPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int) 0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
        CHECK(setupObjects.Valid());
        SERDES.Connect(serdesRxPins + serdesTxPins, SERDES_DCL_TO_DUT);
    }
    {
        // Mimick BasicSerdesTests
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                          "SerdesFuncLevels",
                                          "SetupHSIO", "SerdesSyncTable");
        CHECK(setupObjects.Valid());

        SETUP_TEST(true, serdesRxPins, serdesTxPins, compareAttribute, sendAttribute);
        RunTime.Breakpoint("AfterDefine", "TestHsioJitterAmplitudeWithEyeMeasure: After Define Sequences");

        for (double jitterAmplitude = 0.1; jitterAmplitude < 0.9; jitterAmplitude += 0.1)
        {
            cout << endl << "Jitter Amplitude:" << jitterAmplitude << endl;
            const FloatM1D AmplitudeM1D(serdesTxPins.GetNumPins(), jitterAmplitude);
            SERDES.SetJitterAmplitude(serdesTxPins, AmplitudeM1D);
            CHECK( SERDES.GetJitterAmplitude(serdesTxPins) == AmplitudeM1D);

            const FloatM1D FrequencyM1D(serdesTxPins.GetNumPins(), 1000000);  // 1MHz
            SERDES.SetJitterFrequency(serdesTxPins, FrequencyM1D);
            CHECK( SERDES.GetJitterFrequency(serdesTxPins) == FrequencyM1D);

            SERDES.SetJitterWaveform(serdesTxPins, SERDES_JT_SINE_WAVE);
            CHECK( SERDES.GetJitterWaveform(serdesTxPins) == SERDES_JT_SINE_WAVE);

            SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_PATTERN);

            const IntS totalSampleNum = 32;
            const IntS numLanes = serdesRxPins.GetNumPins();

            double aryT[2] = { 0.01, 0.99 };
            double aryV[2] = { 0.0, 0.0 };
            UnsignedM2D FailPlot(numLanes, totalSampleNum);

            for (int cnt = 1; cnt < totalSampleNum; ++cnt)
            {

                aryT[0] = cnt * (1.0 / totalSampleNum);
                aryT[1] = cnt * (1.0 / totalSampleNum) + 0.001;
                FloatM1D testPointsTime = FloatM1D(aryT);
                FloatM1D testPointsVolt = FloatM1D(aryV);

                SERDES.SetupEyeMeasure(serdesRxPins, testPointsTime, testPointsVolt);
                SYS.ConnectSyncRef("CPU_trig1", "SysTrig1");
                SERDES.ConnectTrigger(serdesAllPins, "SysTrig1");

                SERDES.Start("SerdesSendSeqBi", TRUE);
                SERDES.Start("SerdesCaptureSeqCompareDram1", TRUE);
                SYS.GenerateTrigger("CPU_trig1");

                SERDES.WaitForSequenceResult("SerdesSendSeqBi", TM_PASS);
                SERDES.WaitForSequenceResult("SerdesCaptureSeqCompareDram1", TM_PASS);

                TMResultM emResult(TM_PASS);
                UnsignedM2D eyeMeasFailCnt(numLanes, 2, 0);
                emResult = SERDES.ReadEyeMeasureResult(serdesRxPins, eyeMeasFailCnt);
                RunTime.Breakpoint("After JitterAmplitude Test", "TestHsioJitterAmplitudeWithEyeMeasure: After EyeMeasure OnePin 2 Point Failing Test");

                for (int p = 0; p < numLanes; p++)
                {
                    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                    {
                        SITE site = (*si);
                        FailPlot[site][p][cnt] = eyeMeasFailCnt[site][p][0];
                    }
                }

                SERDES.Stop("SerdesCaptureSeqCompareDram1");
                SERDES.Stop("SerdesSendSeqBi");

                SERDES.DisconnectTrigger(serdesAllPins);
                SYS.DisconnectSyncRef("CPU_trig1");
            }
            for (int p = 0; p < numLanes; p++)
            {
                for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                {
                    double jitterMeasured = (1.0 - double(countLongestZeroes(FailPlot[*si][p])) / double(totalSampleNum));
                    cout << "    Jitter Amplitude Measured site " << *si << "  lane " << p << "    :" << jitterMeasured << " ( delta: " << abs(jitterMeasured - jitterAmplitude) * 100.0 << "% UI )" << endl;
                    CHECK_CLOSE(jitterMeasured, jitterAmplitude, EPSILON);
                }
            }
        }  // end of jitterAmplitude loop

        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms();
    }
    {
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
        CHECK(setupObjects.Valid());
        CHECK(SERDES.GetJitterMode(serdesTxPins) == SERDES_JT_MODE_PATTERN);
        SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_OFF);
        CHECK(SERDES.GetJitterMode(serdesTxPins) == SERDES_JT_MODE_OFF);
        SERDES.Disconnect(serdesAllPins, SERDES_DCL_TO_DUT);

        //  Read Jitter mode which should be reset to jitter pattern mode after end of test
        //  check both cache and hardware
        hsioDriver->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

        CHECK(SERDES.GetJitterMode(serdesTxPins) == SERDES_JT_MODE_PATTERN);

        IntM1D CompareDataM1D(serdesTxPins.GetNumPins());
        IntM1D ReadbackDataM1D(serdesTxPins.GetNumPins());
        CompareDataM1D = 0x10000;
        HsioCtrl->HsioRead(SJITTERCSR, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & 0x10000));
    }

    std::cout << "=== End of TestHsioJitterAmplitudeWithEyeMeasure test ===" << std::endl;
    std::cout << std::endl;
}
#endif

#if 1
TEST(TestHsioJitterModeOptimizationWithEyeMeasure)
{
    if (isEUT || isSim())
    {    // no TestHsioJitterModeOptimizationWithEyeMeasure in EUT or with simulator
        return;
    }
    //
    // This test run 1st time with JitterAmplitude = 0.3
    // Then, run 2nd time with JitterAmplitude = 0.8 with Jitter Mode Off through API but using direct
    // register access to turn Jitter on. Measure the Jitter still with JitterAmplitude = 0.3 that proves we don't
    // load the Jitter Setup when program Jitter Mode off through API.

    std::cout << std::endl << "=== TestHsioJitterModeOptimizationWithEyeMeasure test ===" << std::endl;

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
    SERDES.SetupEyeMeasure(serdesAllPins, UTL_VOID, UTL_VOID);  // remove previous test's setups

    StringS compareAttribute = "TRACK ON, EYEMASK ON";
    StringS sendAttribute = "COUNT 2048,RPT INF,JITTER ON";

    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    {
        const utl_IPinML iPins = UTL_GetInternalPinML(serdesRxPins + serdesTxPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int) 0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
        CHECK(setupObjects.Valid());
        SERDES.Connect(serdesRxPins + serdesTxPins, SERDES_DCL_TO_DUT);
    }
    {
        // Mimick BasicSerdesTests
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "ACMask",
                                          "SerdesFuncLevels",
                                          "SetupHSIO", "SerdesSyncTable");
        CHECK(setupObjects.Valid());

        SETUP_TEST(true, serdesRxPins, serdesTxPins, compareAttribute, sendAttribute);
        RunTime.Breakpoint("AfterDefine", "TestHsioJitterModeOptimizationWithEyeMeasure: After Define Sequences");

        for (int i = 0; i < 2; i++)
        {
            double jitterAmplitude = 0.3;
            const FloatM1D AmplitudeM1D(serdesTxPins.GetNumPins(), jitterAmplitude + i * 0.5);
            SERDES.SetJitterAmplitude(serdesTxPins, AmplitudeM1D);
            CHECK( SERDES.GetJitterAmplitude(serdesTxPins) == AmplitudeM1D);

            const FloatM1D FrequencyM1D(serdesTxPins.GetNumPins(), 1000000);  // 1MHz
            SERDES.SetJitterFrequency(serdesTxPins, FrequencyM1D);
            CHECK( SERDES.GetJitterFrequency(serdesTxPins) == FrequencyM1D);

            SERDES.SetJitterWaveform(serdesTxPins, SERDES_JT_SINE_WAVE);
            CHECK( SERDES.GetJitterWaveform(serdesTxPins) == SERDES_JT_SINE_WAVE);

            if (i == 0)
            {
                SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_PATTERN);
            }
            else
            {
                SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_OFF);
                // turning on the jitter through hardware access directly. So, run time will skip the new amplitude setup and run jitter with previous setup
                unsigned int jtr_mode = EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL_WE | EVr_SJITTERCSR_SD_JITTER_EN_WE | EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL;
                HsioCtrl->HsioWrite(SJITTERCSR, UTL_GetInternalPinML(serdesTxPins), -1, jtr_mode, HsioIterator::hsio_resource_grp_16_tx, "Direct access From HUT: w SJITTERCSR.%d 0x%08x");
            }

            const IntS totalSampleNum = 32;
            const IntS numLanes = serdesRxPins.GetNumPins();

            double aryT[2] = { 0.01, 0.99 };
            double aryV[2] = { 0.0, 0.0 };
            UnsignedM2D FailPlot(numLanes, totalSampleNum);

            for (int cnt = 1; cnt < totalSampleNum; ++cnt)
            {

                aryT[0] = cnt * (1.0 / totalSampleNum);
                aryT[1] = cnt * (1.0 / totalSampleNum) + 0.001;
                FloatM1D testPointsTime = FloatM1D(aryT);
                FloatM1D testPointsVolt = FloatM1D(aryV);

                SERDES.SetupEyeMeasure(serdesRxPins, testPointsTime, testPointsVolt);
                SYS.ConnectSyncRef("CPU_trig1", "SysTrig1");
                SERDES.ConnectTrigger(serdesAllPins, "SysTrig1");

                SERDES.Start("SerdesSendSeqBi", TRUE);
                SERDES.Start("SerdesCaptureSeqCompareDram1", TRUE);
                SYS.GenerateTrigger("CPU_trig1");

                SERDES.WaitForSequenceResult("SerdesSendSeqBi", TM_PASS);
                SERDES.WaitForSequenceResult("SerdesCaptureSeqCompareDram1", TM_PASS);

                TMResultM emResult(TM_PASS);
                UnsignedM2D eyeMeasFailCnt(numLanes, 2, 0);
                emResult = SERDES.ReadEyeMeasureResult(serdesRxPins, eyeMeasFailCnt);
                RunTime.Breakpoint("After JitterAmplitude Test", "TestHsioJitterModeOptimizationWithEyeMeasure: After EyeMeasure OnePin 2 Point Failing Test");

                for (int p = 0; p < numLanes; p++)
                {
                    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                    {
                        SITE site = (*si);
                        FailPlot[site][p][cnt] = eyeMeasFailCnt[site][p][0];
                    }
                }

                SERDES.Stop("SerdesCaptureSeqCompareDram1");
                SERDES.Stop("SerdesSendSeqBi");

                SERDES.DisconnectTrigger(serdesAllPins);
                SYS.DisconnectSyncRef("CPU_trig1");
            }
            for (int p = 0; p < numLanes; p++)
            {
                for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                {
                    double jitterMeasured = (1.0 - double(countLongestZeroes(FailPlot[*si][p])) / double(totalSampleNum));
                    cout << "    Jitter Amplitude Measured site " << *si << "  lane " << p << "    :" << jitterMeasured << " ( delta: " << abs(jitterMeasured - jitterAmplitude) * 100.0 << "% UI )" << endl;
                    CHECK_CLOSE(jitterMeasured, jitterAmplitude, EPSILON);
                    // Jitter Amplitude is always the original one

                }
            }
            IntM1D CompareDataM1D(serdesTxPins.GetNumPins());
            IntM1D ReadbackDataM1D(serdesTxPins.GetNumPins());
            CompareDataM1D = 0x10000;
            HsioCtrl->HsioRead(SJITTERCSR, serdesTxPins, ReadbackDataM1D);
            CHECK( CompareDataM1D == (ReadbackDataM1D & 0x10000));
        }  // end of jitterAmplitude loop

        std::cout << "  Delete all sequences ...." << std::endl;
        SERDES.DeleteAllSequences();
        std::cout << "  Delete all waveforms ...." << std::endl;
        SERDES.DeleteAllWaveforms();
    }
    {
        // Mimick OnInit flow
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "SerdesSafeLevels");
        CHECK(setupObjects.Valid());
    }

    std::cout << "=== End of TestHsioJitterModeOptimizationWithEyeMeasure test ===" << std::endl;
    std::cout << std::endl;
}
#endif
