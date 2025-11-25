/*****************************************************************
**                                                              **
**        LTX-Credence 2016                                     **
**        HUT for the HVVI driver                               **
**        This HUT used for both PHX and Xseries testers        **
**        It tests the functionality of the qtmp driver         **
**        in the mux mode                                       **
**                                                              **
*****************************************************************/
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "testerbus/manager/TesterBusIf.h"
#include "config/phx_qtmp/QTMP_MatrixDefines.h"

#include <Unison.h>
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>
#include <dev/UTL_ModelSupport.h>
#include <UTL_ModelInterface.h>

#include <TestProg.hxx>
#include <PatSetup.hxx>
#include <EVO_SyncReference.hxx>

#include <unit_test/LtxUtso.h>

using namespace std;

bool DEBUG_FLAG = false;
bool BREAK_FLAG = false;

#define dcout if (DEBUG_FLAG) cout
#define dbreak(a) if (BREAK_FLAG) EV_BreakPoint(a);

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

  enum SystemTypes {UNKNOWN_SYS = 0, PHX_SYS, XSERIES_SYS};

  SystemTypes getSystemType () {

    SystemTypes systemType = UNKNOWN_SYS;
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

    if (testerType.empty())                     // No tester type found (when no user_config)
      return systemType;

    if (!testerType.compare("PHX")) {           // PHX tester
      systemType = PHX_SYS;
    } else if (!testerType.compare("Xseries")) { // Xseries tester
      systemType = XSERIES_SYS;
    }
    return systemType;
  }

  bool isVerbose = false; // for debug verbose mode
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }
}

static bool oneinit = false;
//#define VOH_VAL 1.8
#define VOL_VAL 0.5

TEST(SetFrequencyMeasure_Mux)
{
    if (isSim())
        return;
    cout << endl;
    cout << " ----- SetFrequencyMeasure_Mux\n";
    SystemTypes systemType = getSystemType();

    PinML pins("tmuCh");
    PinM  pin;
    PinML digPins("groupDigSigs");
    FloatM ExpectedFreq = 25e6; // 25MHz
    PinML trigpin ("trigpin");

    double VOH_VAL = 0;
    double tolerance_array[3] = {0, 0, 0};

    if (systemType == PHX_SYS) {
      pin = "tmuCh";
      VOH_VAL = 1.8;
      tolerance_array = {0.05, 0.1, 0.05};
    } else { // systemType = XSERIES_SYS
      VOH_VAL = 1.9;
      tolerance_array = {0.03, 0.04, 0.03};
    }
    
    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels1", "Setup1" , "SyncTable1");
    CHECK(setupObjects.Valid());
    
    if(setupObjects.Valid())
    {
        if (!oneinit){
          // first TMU.ReadMeasureAverage sometimes failed
          // if TMU.Initialize(pins) called every test start
          TMU.Initialize(pins);
          oneinit = true;
        }
        SYS.ConnectSyncRef (trigpin, "SyncRef1");
        DIGITAL.StartPattern ("MyPattern.PatST1");
        DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

        TMU.SetRange(pins, 2.5, -2.5);
        TMU.SetFilter(pins, TMU_FILTER_BYPASS, 0.0);
        TMU.Connect(pins, TMU_DIRECT_TO_DUT);
        TMU.SetVoh(pins, VOH_VAL, 0.1);
        TMU.SetVol(pins, VOL_VAL, 0.1);
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
        TMU.SetTriggerTimeDelay(pins, 1e-6);
        TMU.SetTimeout(0.05); // 50 mSec
        double tolerance = 25e6 * tolerance_array[0]; // 5% / 3%

        if (systemType == PHX_SYS) {
          CHECK_EQUAL(pin, TMU.GetMeasureTriggerPin(pin));
        }

        FloatM1D results;
        FloatM1D simValM1D(pins.GetNumPins(),ExpectedFreq);

        // SetTrigger TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE
        // Simple SetFrequencyMeasure
        TMU.SetFrequencyMeasure(pins, ExpectedFreq);
        TMU.Start(pins);
        BoolM1D bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( ExpectedFreq, results, tolerance );
        dcout << "results = " << results << endl;


        // SetFrequencyMeasure with SamplesToAverage
        tolerance = 25e6 * tolerance_array[1]; // 10% / 4%
        UnsignedM SamplesToAverage(1);
        for (int i = 0; i < 4; i++)
        {
            TMU.SetFrequencyMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
            TMU.Start(pins);
            bTimeOut = TMU.Wait(pins);
            CHECK(bTimeOut == false);
            TMU.ReadMeasureAverage(pins, results, simValM1D);
            CHECK_CLOSE( ExpectedFreq, results, tolerance );
            dcout << SamplesToAverage  << ": results = " << results << endl;

            SamplesToAverage *= 10; // more samples
//            tolerance /= 10;        // less tolerance
        }

       // SetTrigger TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE
        // Simple SetFrequencyMeasure
        tolerance = 25e6 * tolerance_array[2]; // 5% / 3%
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
        TMU.SetFrequencyMeasure(pins, ExpectedFreq);
        TIME.Wait(0.01);
        TMU.Start(pins);
        bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( ExpectedFreq, results, tolerance );
        dcout << "results = " << results << endl;

        // SetTrigger TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, without event delay
        SamplesToAverage = 100;
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
        TMU.SetFrequencyMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
        TMU.Start(pins);
        bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( ExpectedFreq, results, tolerance );
        dcout << "TMU_TRIGGER_IMMEDIATE results = " << results << endl;

        // SetTrigger TMU_TRIGGER_ON_SYNCREF
        SamplesToAverage = 100;
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1");
        TMU.SetFrequencyMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
        TMU.Start(pins);
        TIME.Wait(0.01);
        SYS.GenerateTrigger (trigpin);
        bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( ExpectedFreq, results, tolerance );
        dcout << SamplesToAverage << endl;
        dcout << "SyncRef results 2 = " << results << endl;

        DIGITAL.AbortPattern ();
        TMU.Disconnect(pins);
        SYS.DisconnectSyncRef (trigpin);
        DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
    }
} // TEST(SetFrequencyMeasure_Mux)


TEST(SetPeriodMeasure_Mux)
{
    if (isSim())
        return;
    cout << " ----- SetPeriodMeasure_Mux\n";
    SystemTypes systemType = getSystemType();

    PinML pins("tmuCh");
    PinML digPins("groupDigSigs");
    FloatM ExpectedFreq = 25e6; // 25MHz
    PinML trigpin ("trigpin");
    double VOH_VAL = 0;

    if (systemType == PHX_SYS) {
      VOH_VAL = 1.8;
    } else { // systemType = XSERIES_SYS
      VOH_VAL = 1.9;
    }

    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels1", "Setup1", "SyncTable1");
    CHECK(setupObjects.Valid());
    
    if(setupObjects.Valid())
    {
        SYS.ConnectSyncRef (trigpin, "SyncRef1");
        DIGITAL.StartPattern ("MyPattern.PatST1");
        DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);
        TMU.SetRange(pins, 2.5, -2.5);
        TMU.SetFilter(pins, TMU_FILTER_BYPASS, 0.0);
        TMU.Connect(pins, TMU_DIRECT_TO_DUT);
        TMU.SetVoh(pins,VOH_VAL, 0.1);
        TMU.SetVol(pins,VOL_VAL, 0.1);
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
        TMU.SetTriggerTimeDelay(pins, 1e-6);
        TMU.SetTimeout(0.05); // 50 mSec
        FloatM ExpectedPeriod = 0.04e-6;  // 40 nSec
        double tolerance = 2e-9;

        FloatM1D results;
        FloatM1D simValM1D(pins.GetNumPins(), ExpectedPeriod);

        // SetTrigger TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE
        // Simple SetPeriodMeasure
        TMU.SetPeriodMeasure(pins, ExpectedFreq);
        TMU.Start(pins);
        BoolM1D bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( ExpectedPeriod, results, tolerance );
        dcout << "results = " << results << endl;

        // SetPeriodMeasure with SamplesToAverage
        UnsignedM SamplesToAverage(1);
        for (int i = 0; i < 4; i++)
        {
            TMU.SetPeriodMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
            TMU.Start(pins);
            bTimeOut = TMU.Wait(pins);
            CHECK(bTimeOut == false);

            TMU.ReadMeasureAverage(pins, results, simValM1D);
            CHECK_CLOSE( ExpectedPeriod, results, tolerance );
            dcout << SamplesToAverage << ": results = " << results << endl;

            SamplesToAverage *= 10; // more samples
            tolerance /= 2;        // less tolerance
        }

        // SetTrigger TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE
        // Simple SetPeriodMeasure
        tolerance = 2e-9;
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
        TMU.SetPeriodMeasure(pins, ExpectedFreq);
        TMU.Start(pins);
        bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( ExpectedPeriod, results, tolerance );
        dcout << "results = " << results << endl;

        // SetTrigger TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, without event delay
        SamplesToAverage = 100; // with 1 or 10 samples measuring failed, but with 100 is ok
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
        TMU.SetPeriodMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
        TMU.Start(pins);
        bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( ExpectedPeriod, results, tolerance );
        dcout << "TMU_TRIGGER_IMMEDIATE results = " << results << endl;

        // SetTrigger TMU_TRIGGER_ON_SYNCREF
        SamplesToAverage = 100;
        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1");
        TMU.SetPeriodMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
        CHECK_EQUAL( TMU_DUAL_MUXED, TMU.GetMuxMode( pins ) );
        TMU.Start(pins);
        TIME.Wait(0.01);
        SYS.GenerateTrigger (trigpin);
        bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( ExpectedPeriod, results, tolerance );
        dcout << SamplesToAverage << endl;
        dcout << "SyncRef results 2 = " << results << endl;

        DIGITAL.AbortPattern ();
        TMU.Disconnect(pins);
        SYS.DisconnectSyncRef (trigpin);
        DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
    }
} // TEST(SetPeriodMeasure_Mux)


TEST(SetDutyCycle_Mux)
{
    if (isSim())
        return;

    cout << " ----- SetDutyCycleMeasure_Mux\n";
    SystemTypes systemType = getSystemType();

    PinML pins("tmuCh");
    PinML digPins("groupDigSigs");
    PinML trigpin ("trigpin");
    FloatM ExpectedFreq = 25e6; // 25 MHz - period 40ns
    FloatM ExpectedDutyCycle;
    int loop_cnt = 0;
    double VOH_VAL = 0;
    UnsignedM SamplesToAverage(1);

    if (systemType == PHX_SYS) {
      loop_cnt = 1;
      VOH_VAL = 1.15;
      ExpectedDutyCycle = 50;
      SamplesToAverage = 500;
    } else { // systemType = XSERIES_SYS
      loop_cnt = 4;
      VOH_VAL = 1.85;
      ExpectedDutyCycle = 45;
      SamplesToAverage = 1;
    }

    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels1", "Setup1", "SyncTable1");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        TMU.SetRange(pins, 2.5, -2.5);
        TMU.SetFilter(pins, TMU_FILTER_BYPASS, 0.0);
        TMU.SetVoh(pins, VOH_VAL, 0.1);
        TMU.SetVol(pins,VOL_VAL, 0.1);
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);

        if (systemType == PHX_SYS) {
          TMU.SetTriggerTimeDelay(pins, 60e-9);
          TMU.SetTimeout(0.2);
        } else { // systemType = XSERIES_SYS
          TMU.SetTriggerTimeDelay(pins, 1e-6);
          TMU.SetTimeout(0.05);
        }

        double tolerance = 10;
        FloatM1D results;
        FloatM1D simValM1D(pins.GetNumPins(), ExpectedDutyCycle);

        SYS.ConnectSyncRef (trigpin, "SyncRef1");
        TMU.Connect(pins, TMU_DIRECT_TO_DUT);

        DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

        DIGITAL.StartPattern ("MyPattern.PatST1");

        // ---------- Simple SetDutyCycleMeasure, TMU_RISING_EDGE -------------------------------

        TMU.SetDutyCycleMeasure(pins, ExpectedFreq,TMU_RISING_EDGE);
        TMU.Start(pins);

        BoolM1D bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE(ExpectedDutyCycle, results, tolerance);
        dcout << "results = " << results << endl;

        // ---------- Averaged SetDutyCycleMeasure, TMU_RISING_EDGE -------------------------------
        for (int i = 0; i < loop_cnt; i++) {
          TMU.SetDutyCycleMeasure(pins,ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
          TMU.Start(pins);

          bTimeOut = TMU.Wait(pins);
          CHECK(bTimeOut == false);

          TMU.ReadMeasureAverage(pins, results, simValM1D);
          CHECK_CLOSE(ExpectedDutyCycle, results, tolerance);
          dcout << SamplesToAverage  << ": results = " << results << endl;

          if (systemType == XSERIES_SYS) {
            SamplesToAverage *= 10; // more samples
          }
        }
        // ---------- Simple SetDutyCycleMeasure, TMU_FALLING_EDGE -------------------------------
        if (systemType == XSERIES_SYS) {
          ExpectedDutyCycle = 90;
        }
        TMU.SetDutyCycleMeasure(pins, ExpectedFreq,TMU_FALLING_EDGE);
        if (systemType == PHX_SYS) {
          TMU.SetTriggerTimeDelay(pins, 72e-9); // 72ns
        } else { // systemType = XSERIES_SYS
          TIME.Wait(0.01);
        }
        TMU.Start(pins);
        bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);

        if (systemType == PHX_SYS) {
          ExpectedDutyCycle += 5;
          CHECK_CLOSE(ExpectedDutyCycle, results, tolerance);
          ExpectedDutyCycle -= 5;
        } else { // systemType = XSERIES_SYS
          CHECK_CLOSE(ExpectedDutyCycle, results, tolerance);
        }

        dcout << "results = " << results << endl;

        if (systemType == XSERIES_SYS) {
          ExpectedDutyCycle = 50.0;
          VOH_VAL = 1.5;
          TMU.SetVoh(pins, VOH_VAL, 0.1);
          tolerance = 8;
          SamplesToAverage = 100;
        }

        // ----------- Averaged SetTrigger TMU_TRIGGER_ON_SYNCREF ----------------------------------

        TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1");
        if (systemType == PHX_SYS) {
          TMU.SetTriggerTimeDelay(pins, 60e-9); //60ns
        }
        TMU.SetDutyCycleMeasure(pins, ExpectedFreq,TMU_RISING_EDGE,SamplesToAverage);
        TMU.Start(pins);
        TIME.Wait(0.01);
        SYS.GenerateTrigger (trigpin);
        bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( ExpectedDutyCycle, results, tolerance );
        dcout << SamplesToAverage << ": SyncRef results 2 = " << results << endl;

        // ---------------------------------------------------------------------------------------

        SYS.DisconnectSyncRef (trigpin);
        DIGITAL.AbortPattern ();
        DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
        TMU.Disconnect(pins);
    }
} // TEST(SetDutyCycle_Mux)


TEST(SetDigitizeMeasure_Mux)
{
    if (isSim())
        return;

    cout << " ----- SetDigitizeMeasure_Mux\n";
    SystemTypes systemType = getSystemType();

    PinML pins("tmuCh");
    PinML digPins("groupDigSigs");
    PinML trigpin ("trigpin");
    FloatM ExpectedFreq = 25e6; // 25 MHz, 40ns period, meander

    double VOH_VAL = 0;

    if (systemType == PHX_SYS) {
      VOH_VAL = 1.65; // 1.6 --- 1.7
    } else { // systemType = XSERIES_SYS
      VOH_VAL = 1.85;
    }

    UnitTestSetupObjects setupObjects("Mask1", "pwt_levels1", "Setup1", "SyncTable1");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        SYS.ConnectSyncRef (trigpin, "SyncRef1");

        TMU.SetRange(pins, 2.5, -2.5);
        TMU.SetFilter(pins, TMU_FILTER_BYPASS, 0.0);
        TMU.Connect(pins, TMU_DIRECT_TO_DUT);
        TMU.SetVoh(pins,VOH_VAL, 0.1);
        TMU.SetVol(pins,VOL_VAL, 0.1);
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
        TMU.SetTriggerTimeDelay(pins, 1e-6);
        TMU.SetTimeout(0.05);

        DIGITAL.StartPattern ("MyPattern.PatST1");
        DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

        // SetDigitizeMeasure with SamplesToCapture,TMU_RISING_EDGE,TMU_DIGITIZE_ABSOLUTE
        double tolerance = 0.8e-8;
        UnsignedM SamplesToCapture = 6;
        FloatM2D results2D(pins.GetNumPins(),6);
        FloatM2D simValM2D(pins.GetNumPins(),6);
        //double answersAbs[6] = {0, 1e-08,4.0e-08,5e-08,8.0e-08,9e-08};
        double answersAbs[6] = {0, 2e-08,4.0e-08,6e-08,8.0e-08,10e-08};

        TMU.SetDigitizeMeasure(pins, ExpectedFreq, SamplesToCapture, TMU_RISING_EDGE,TMU_DIGITIZE_ABSOLUTE);
        TMU.Start(pins);
        BoolM1D bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureSamples(pins, results2D, simValM2D);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIndex = 0; pIndex < pins.GetNumPins(); ++pIndex)
            {
                for (int sInd = 0; sInd < 6; sInd++)
                {
                    double res = results2D[*siter][pIndex][sInd];
                    CHECK_CLOSE( answersAbs[sInd], res , tolerance );
                    dcout << "SetDigitizeMeasure " <<  sInd << " " << res << endl;
                }
            }
        }

        FloatM1D results(pins.GetNumPins());
        FloatM1D simValM1D(pins.GetNumPins(),answersAbs[5]);
        TMU.SetDigitizeMeasure(pins, ExpectedFreq, SamplesToCapture, TMU_RISING_EDGE,TMU_DIGITIZE_ABSOLUTE);
        TMU.Start(pins);
        bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        TMU.ReadMeasureAverage(pins, results, simValM1D);
        CHECK_CLOSE( answersAbs[5], results, tolerance );
        dcout << SamplesToCapture <<  ":  results = " << results << endl;

        TMU.SetDigitizeMeasure(pins, ExpectedFreq, SamplesToCapture, TMU_RISING_EDGE,TMU_DIGITIZE_RELATIVE);
        double answersRel[6] = {0, 2e-08,2e-08,2e-08,2e-08,2e-08};
        TIME.Wait(0.1);
        TMU.Start(pins);
        bTimeOut = TMU.Wait(pins);
        CHECK(bTimeOut == false);

        if (systemType == PHX_SYS) {
          tolerance = 0.5e-8;
        }
        TMU.ReadMeasureSamples(pins, results2D, simValM2D);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIndex = 0; pIndex < pins.GetNumPins(); ++pIndex)
            {
                for (int sInd = 0; sInd < 6; sInd++)
                {
                    double res = results2D[*siter][pIndex][sInd];
                    CHECK_CLOSE( answersRel[sInd], res , tolerance );
                    dcout << "SetDigitizeMeasure " <<  sInd << " " << res << endl;
                }
            }
        }

        SYS.DisconnectSyncRef (trigpin);
        DIGITAL.AbortPattern ();
        DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
        TMU.Disconnect(pins);
    }
} // TEST(SetDigitizeMeasure_Mux)
