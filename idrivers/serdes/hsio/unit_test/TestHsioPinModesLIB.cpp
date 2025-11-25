//-----------------------------------------------------------------------------
// TestHsioPinModesLIB.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxUtso.h>
#include <HsioCtrl.h>
#include "testerbus/manager/TesterBusIf.h"

using namespace std;

bool  isEUT = false;  // set in TestHsioPinModesEUT.cpp
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

  bool isVerbose = false; // for debug verbose mode
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
}

void PrintConnectValues (PinML pins, StringS message, ConnectStateM1D value) {
    for (int ii=0; ii<pins.GetNumPins(); ii++) {
        SiteIter site_iter = ActiveSites.Begin();
        for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
            switch (value[ii][site_iter.GetValue()]) {
                case CONNECT_ON:
                    std::cout << message << " Connect " << pins[ii].GetName() << " site: " << site_iter.GetValue() << " = " << "ON" << std::endl; break;
                case CONNECT_OFF:
                    std::cout << message << " Connect " << pins[ii].GetName() << " site: " << site_iter.GetValue() << " = " << "OFF" << std::endl; break;
               default:
                    std::cout << message << " Connect " << pins[ii].GetName() << " site: " << site_iter.GetValue() << " = " << "ERROR CONNECT UNKNOWN" << std::endl; break;
            }
        }
    }
}

// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("Xseries"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1075, 0, 100))); // FVLB2
}

TEST(TestHsioPinModes)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

    cout << endl << "=== Start of TestHsioPinModes test ===" << endl << endl;
    PinML serdesRxPins = "RHsioPins";
    PinML RxPin1 = "RxPin1";
    PinML RxPin5 = "RxPin5";
    PinML serdesTxPins = "THsioPins";
    PinML  AllPins = "AllPins";

    if (RunTime.ConnectedToTester () == true) {
        // Turn on the DUT supplies so that we will get data out of the TX pins
        const utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
        HsioCtrl->HsioWrite(BPEST, iPins, -1, (unsigned int)0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.iPins 0x3000");
    }

    // *******************************************************************
    // Test Drive Modes
    // *******************************************************************
    cout << "  Test Drive Modes" << endl;
    cout << "   Test cache read back.." << endl;

    SERDES.SetDriveMode(serdesTxPins,SERDES_DRV_MODE_PAT);
    SerdesDrvModeM1D driveMode = SERDES.GetDriveMode(serdesTxPins);
    CHECK( driveMode == SERDES_DRV_MODE_PAT );

    if (RunTime.ConnectedToTester () == true) {
        // Out of band set to 0x01
        cout << "    Verify SERDES_DRV_MODE_PAT via read back registers" << endl;
        IntM1D CompareDataM1D(serdesTxPins.GetNumPins(), 0x0001 );
        IntM1D ReadbackDataM1D(serdesTxPins.GetNumPins());
        HsioCtrl->HsioRead( LOTXOOBCTL, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));

        //  Diag OOB active
        CompareDataM1D = 0x10000;
        HsioCtrl->HsioRead( STXDPCTL, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));

        // LAPIS runtime drive signal set
        CompareDataM1D = 0x0001;
        HsioCtrl->HsioRead( LOTXCSR, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & 0x0003));
    }

    SERDES.SetDriveMode(serdesTxPins,SERDES_DRV_MODE_LOW);
    driveMode = SERDES.GetDriveMode(serdesTxPins);
    CHECK( driveMode == SERDES_DRV_MODE_LOW );

    if (RunTime.ConnectedToTester () == true) {

        cout << "    Verify SERDES_DRV_MODE_LOW via read back registers" << endl;

        IntM1D CompareDataM1D(serdesTxPins.GetNumPins(), 0x14000 );
        IntM1D ReadbackDataM1D(serdesTxPins.GetNumPins());
        HsioCtrl->HsioRead( STXDPCTL, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));

        CompareDataM1D = 0x0008;
        HsioCtrl->HsioRead( LOTXOOBCTL, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));

        CompareDataM1D = 0x0000;
        HsioCtrl->HsioRead( LOTXCSR, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & 0x0003));
    }


    SERDES.SetDriveMode(serdesTxPins,SERDES_DRV_MODE_HIGH);
    driveMode = SERDES.GetDriveMode(serdesTxPins);
    CHECK( driveMode == SERDES_DRV_MODE_HIGH );

    if (RunTime.ConnectedToTester () == true) {

        cout << "    Verify SERDES_DRV_MODE_HIGH via read back registers" << endl;
        IntM1D CompareDataM1D(serdesTxPins.GetNumPins(), 0x14000 );
        IntM1D ReadbackDataM1D(serdesTxPins.GetNumPins());
        HsioCtrl->HsioRead( STXDPCTL, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));

        CompareDataM1D = 0x0008;
        HsioCtrl->HsioRead( LOTXOOBCTL, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));

        CompareDataM1D = 0x0000;
        HsioCtrl->HsioRead( LOTXCSR, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & 0x0003));
    }

    // Multi-modes setting
    cout << "    Test multi-mode verify via cache" << endl;
    utl_IPinML iPins  = UTL_GetInternalPinML (serdesTxPins);
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((pinIndex % 3) == 0)
            driveMode[(*piter).GetSite()][pinIndex] = SERDES_DRV_MODE_PAT;
        else if ((pinIndex % 3) == 1)
            driveMode[(*piter).GetSite()][pinIndex] = SERDES_DRV_MODE_LOW;
        else
            driveMode[(*piter).GetSite()][pinIndex] = SERDES_DRV_MODE_HIGH;
    }

    SERDES.SetDriveMode(serdesTxPins,driveMode);
    CHECK( driveMode == SERDES.GetDriveMode(serdesTxPins) );

    // Negative Drive Mode test, should fault
    if (isEUT == true) {
	cout << "    Negative Test SERDES_DRV_MODE_LOOPBACK" << endl;
	SERDES.SetDriveMode(serdesTxPins, SERDES_DRV_MODE_LOOPBACK);
    }


    // *******************************************************************
    // Test Compare Modes
    // *******************************************************************
    cout << "  Test Compare Modes.." << endl;
    cout << "   Test cache read back.." << endl;

    SERDES.SetCompareMode(serdesRxPins, SERDES_CMP_MODE_PATTERN);
    SerdesCmpModeM1D cmpMode = SERDES.GetCompareMode(serdesRxPins);
    CHECK( cmpMode == SERDES_CMP_MODE_PATTERN);

    if (RunTime.ConnectedToTester () == true) {
        cout << "    Verify SERDES_CMP_MODE_PATTERN via read back registers" << endl;
        IntM1D CompareDataM1D(serdesRxPins.GetNumPins(), 0x0000);
        IntM1D ReadbackDataM1D(serdesRxPins.GetNumPins());
        HsioCtrl->HsioRead( SCMPCHMSK, serdesRxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));
    }

    SERDES.SetCompareMode(serdesRxPins, SERDES_CMP_MODE_OFF);
    cmpMode = SERDES.GetCompareMode(serdesRxPins);
    CHECK( cmpMode == SERDES_CMP_MODE_OFF);

    if (RunTime.ConnectedToTester () == true) {
        cout << "    Verify SERDES_CMP_MODE_OFF via read back registers" << endl;
        IntM1D CompareDataM1D(serdesRxPins.GetNumPins(), 0x0001);
        IntM1D ReadbackDataM1D(serdesRxPins.GetNumPins());
        HsioCtrl->HsioRead( SCMPCHMSK, serdesRxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));
    }

    cout << "    Test multi-mode verify via cache" << endl;
    IntM1D CompareDataM1D(serdesRxPins.GetNumPins(), 0x0000);
    iPins = UTL_GetInternalPinML (serdesRxPins);
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((pinIndex % 2) == 0) {
            cmpMode[(*piter).GetSite()][pinIndex] = SERDES_CMP_MODE_PATTERN;
            CompareDataM1D[(*piter).GetSite()][pinIndex] = 0x0;
        }
        else {
            cmpMode[(*piter).GetSite()][pinIndex] = SERDES_CMP_MODE_OFF;
            CompareDataM1D[(*piter).GetSite()][pinIndex] = 0x1;
        }
    }

    SERDES.SetCompareMode(serdesRxPins, cmpMode);
    CHECK( cmpMode == SERDES.GetCompareMode(serdesRxPins));

    if (RunTime.ConnectedToTester () == true) {
        IntM1D ReadbackDataM1D(serdesRxPins.GetNumPins());
        HsioCtrl->HsioRead( SCMPCHMSK, serdesRxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));
    }

    // *******************************************************************
    // Test Load Modes
    // *******************************************************************
    cout << "  Test Load Modes.." << endl;
    cout << "   Test cache read back.." << endl;

    SERDES.Connect( serdesTxPins, SERDES_DCL_TO_DUT);

    SERDES.SetLoadMode(serdesRxPins, SERDES_LD_MODE_OFF);
    SerdesLoadModeM1D loadMode = SERDES.GetLoadMode(serdesRxPins);
    CHECK( loadMode == SERDES_LD_MODE_OFF );

    if (RunTime.ConnectedToTester () == true) {
        cout << "    Verify SERDES_LD_MODE_OFF via read back registers" << endl;
        IntM1D CompareDataM1D(serdesRxPins.GetNumPins(), 0x0000 );
        IntM1D ReadbackDataM1D(serdesRxPins.GetNumPins());
        HsioCtrl->HsioRead( LORXCSR, serdesRxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));
    }

    SERDES.SetLoadMode(serdesRxPins, SERDES_LD_MODE_VTT);
    loadMode = SERDES.GetLoadMode(serdesRxPins);
    CHECK( loadMode == SERDES_LD_MODE_VTT );

    if (RunTime.ConnectedToTester () == true) {
        cout << "    Verify SERDES_LD_MODE_VTT via read back registers" << endl;
        IntM1D CompareDataM1D(serdesRxPins.GetNumPins(), 0x000 );
        IntM1D ReadbackDataM1D(serdesRxPins.GetNumPins());
        HsioCtrl->HsioRead( LORXCSR, serdesRxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));
    }

    cout << "    Test multi-mode verify via cache" << endl;
    iPins = UTL_GetInternalPinML (serdesRxPins);
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((pinIndex % 2) == 0)
            loadMode[(*piter).GetSite()][pinIndex] = SERDES_LD_MODE_OFF;
        else
            loadMode[(*piter).GetSite()][pinIndex] = SERDES_LD_MODE_VTT;
    }

    SERDES.SetLoadMode(serdesRxPins, loadMode);
    CHECK( loadMode == SERDES.GetLoadMode(serdesRxPins) );

    SERDES.Disconnect( serdesTxPins, SERDES_DCL_TO_DUT);

    // *******************************************************************
    // Test Common Modes
    // *******************************************************************
    cout << "  Test Common Modes.." << endl;
    cout << "   Test cache read back.." << endl;

    SERDES.SetCommonMode(serdesRxPins, SERDES_COM_MODE_OFF);
    SerdesCommonModeM1D comMode = SERDES.GetCommonMode(serdesRxPins);
    CHECK( comMode == SERDES_COM_MODE_OFF );

    SERDES.SetCommonMode(serdesRxPins, SERDES_COM_MODE_ON);
    comMode = SERDES.GetCommonMode(serdesRxPins);
    CHECK( comMode == SERDES_COM_MODE_ON );

    cout << "    Test multi-mode verify via cache" << endl;
    iPins = UTL_GetInternalPinML (serdesTxPins);
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((pinIndex % 2) == 0)
            comMode[(*piter).GetSite()][pinIndex] = SERDES_COM_MODE_OFF;
        else
            comMode[(*piter).GetSite()][pinIndex] = SERDES_COM_MODE_ON;
    }

    SERDES.SetCommonMode(serdesRxPins, comMode);
    CHECK( comMode == SERDES.GetCommonMode(serdesRxPins) );

    // *******************************************************************
    // Test Jitter Modes
    // *******************************************************************
    cout << "  Test Jitter Modes.." << endl;
    cout << "   Test cache read back.." << endl;

    SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_PATTERN);
    SerdesJitterModeM1D jitterMode = SERDES.GetJitterMode(serdesTxPins);
    CHECK( jitterMode == SERDES_JT_MODE_PATTERN);

    if (RunTime.ConnectedToTester () == true) {
        cout << "    Verify SERDES_JT_MODE_PATTERN via read back registers" << endl;
        IntM1D CompareDataM1D(serdesTxPins.GetNumPins());
        IntM1D ReadbackDataM1D(serdesTxPins.GetNumPins());

        CompareDataM1D = 0x10000;
        HsioCtrl->HsioRead( SJITTERCSR, serdesTxPins, ReadbackDataM1D);
	cout << "ReadbackDataM1D -> " << ReadbackDataM1D << endl;
        CHECK( CompareDataM1D == (ReadbackDataM1D & 0x10000));
    }

    SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_OFF);
    jitterMode = SERDES.GetJitterMode(serdesTxPins);
    CHECK( jitterMode == SERDES_JT_MODE_OFF);

    if (RunTime.ConnectedToTester () == true) {
        cout << "    Verify SERDES_JT_MODE_OFF via read back registers" << endl;
        IntM1D CompareDataM1D(serdesTxPins.GetNumPins());
        IntM1D ReadbackDataM1D(serdesTxPins.GetNumPins());

        CompareDataM1D = 0x0000;
        HsioCtrl->HsioRead( SJITTERCSR, serdesTxPins, ReadbackDataM1D);
	cout << "ReadbackDataM1D -> " << ReadbackDataM1D << endl;
        CHECK( CompareDataM1D == (ReadbackDataM1D & 0x10000));
    }

    cout << "    Test multi-mode verify via cache" << endl;
    iPins = UTL_GetInternalPinML (serdesTxPins);
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((pinIndex % 2) == 0)
            jitterMode[(*piter).GetSite()][pinIndex] = SERDES_JT_MODE_PATTERN;
        else
            jitterMode[(*piter).GetSite()][pinIndex] = SERDES_JT_MODE_OFF;
    }

    SERDES.SetJitterMode(serdesTxPins, jitterMode);
    CHECK( jitterMode == SERDES.GetJitterMode(serdesTxPins) );

    // Negative Jitter Mode test, should fault
    if (isEUT == true) {
	cout << "    Negative Test SERDES_JT_MODE_ON" << endl;
	SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_ON);
    }

    // *******************************************************************
    // Functional Testing
    // *******************************************************************
    if (RunTime.ConnectedToTester () == true) {
        FloatM1D simVoltsRx(serdesRxPins.GetNumPins(), -999.99);
        FloatM1D simVoltsTx(serdesTxPins.GetNumPins(), -999.99);
        FloatM1D valuesRx(serdesRxPins.GetNumPins(), -9900.99);
        FloatM1D valuesTx(serdesTxPins.GetNumPins(), -9900.99);
        PinML serdesPins_P = "AllPins_P";
        PinML serdesPins_N = "AllPins_N";
        FloatM1D valuesP(serdesPins_P.GetNumPins(), -9900.99);
        FloatM1D valuesN(serdesPins_N.GetNumPins(), -9900.99);

        // on hardware
        //
        cout << "*******************************************" << endl;
        cout << "  Verifying hardware" << endl;

        //******************************************************************
        // Test SERDES.Initialize
        // - Initialize should put pins in DutSafe mode, and update the ConnectState
        //******************************************************************
        IntM1D CompareDataM1D(serdesTxPins.GetNumPins(), 0x0000 );
        IntM1D ReadbackDataM1D(serdesTxPins.GetNumPins(), 0x000 );

        // **************************************************************
        cout << "   Test SERDES.Initialize" << endl;

        ConnectStateM1D connectStateM1D( serdesTxPins.GetNumPins(), CONNECT_ON );
        SERDES.Connect( serdesTxPins, SERDES_DCL_TO_DUT );
        CHECK( SERDES.GetConnectState(serdesTxPins, SERDES_DCL_TO_DUT) == connectStateM1D);

        SERDES.Initialize(serdesTxPins);
        connectStateM1D = CONNECT_OFF;
        CHECK( SERDES.GetConnectState(serdesTxPins, SERDES_DCL_TO_DUT) == connectStateM1D);

        // check for coupling relay set to AC
        CompareDataM1D = 0x0000;
        HsioCtrl->HsioRead( BDUTRLYCTL, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & 0x0001));

        // check that Soft Hiz Rly is closed and  Drive VTT channels 0 volt
        // BI_PMU_SEL_RT_HIZ_F and BI_PMU_FV_RS0 set
        CompareDataM1D = 0x0408;
        HsioCtrl->HsioRead( BPMUVRANGE, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));

        // check to see if set to 8 mA range
        // BI_PMU_IR
        CompareDataM1D = 0x0040;
        HsioCtrl->HsioRead( BPMUIRANGE, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));

        // check for PPMU disconnected
        CompareDataM1D = 0x0000;
        HsioCtrl->HsioRead( BPMUDRVCFG, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & 0x3700));

        // check for inhibit all levels
        // Levels for the DAC controller are prevented from updating the DACs.
        // SD_LEVELS_INH
        CompareDataM1D = 0x0001;
        HsioCtrl->HsioRead( SLVLCTRL, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));

        //******************************************************************
        // Test SERDES.Connect / SERDES.Disconnect / SERDES.GetConnectState
        //******************************************************************
        cout << "   Test SERDES.Connect & SERDES.Disconnect" << endl;
        SERDES.Initialize(AllPins);

        cout << "     Set voltage to 1.1, 0.1" << endl;
        SERDES.SetVihVil (serdesTxPins, 1.1, 0.1);

        cout << "     Connect..." << endl;
        SERDES.Connect (serdesTxPins, SERDES_DCL_TO_DUT);

        ConnectStateM1D pinsConnectPath;
        pinsConnectPath = SERDES.GetConnectState (serdesTxPins, SERDES_DCL_TO_DUT);
        CHECK( pinsConnectPath == CONNECT_ON );

        SERDES.SetDriveMode(serdesTxPins, SERDES_DRV_MODE_LOW);

        VI.MeasureVAverage( serdesPins_N, valuesN, simVoltsTx );
        VI.MeasureVAverage( serdesPins_P, valuesP, simVoltsRx );
        cout << "      Measured pinsP:" << valuesP << endl << "      Measured pinsN:" << valuesN << endl;

        CHECK_CLOSE(0.1 V, valuesP,  100 mV);
        CHECK_CLOSE(1.1 V, valuesN,  100 mV);

        cout << "     Set voltage to .95, 0.2" << endl;
        SERDES.SetVihVil (serdesTxPins, 0.95, 0.2);

        VI.MeasureVAverage( serdesPins_N, valuesN, simVoltsTx );
        VI.MeasureVAverage( serdesPins_P, valuesP, simVoltsRx );
        cout << "      Measured pinsP:" << valuesP << endl << "      Measured pinsN:" << valuesN << endl;

        CHECK_CLOSE(0.2 V, valuesP,  100 mV);
        CHECK_CLOSE(0.95 V, valuesN,  100 mV);

        cout << "     Disconnect..." << endl;
        SERDES.Disconnect( serdesTxPins, SERDES_DCL_TO_DUT );
        pinsConnectPath = SERDES.GetConnectState (serdesTxPins, SERDES_DCL_TO_DUT);
        CHECK( pinsConnectPath == CONNECT_OFF );

        // check for coupling relay set to AC
        // BI_RELAY_INLINE
        CompareDataM1D = 0x0000;
        HsioCtrl->HsioRead( BDUTRLYCTL, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & 0x0001));

        // check that Soft Hiz Rly is closed and  Drive VTT channels 0 volt
        // BI_PMU_SEL_RT_HIZ_F and BI_PMU_FV_RS0 set
        CompareDataM1D = 0x0408;
        HsioCtrl->HsioRead( BPMUVRANGE, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));

        // check to see if set to 8 mA range
        // BI_PMU_IR
        CompareDataM1D = 0x0040;
        HsioCtrl->HsioRead( BPMUIRANGE, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));

        // check for PPMU disconnected
        CompareDataM1D = 0x0000;
        HsioCtrl->HsioRead( BPMUDRVCFG, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & 0x3700));

        // check for inhibit all levels
        // Levels for the DAC controller are prevented from updating the DACs.
        // SD_LEVELS_INH
        CompareDataM1D = 0x0001;
        HsioCtrl->HsioRead( SLVLCTRL, serdesTxPins, ReadbackDataM1D);
        CHECK( CompareDataM1D == (ReadbackDataM1D & CompareDataM1D));


        //******************************************************************
        // Test SERDES.SetDriveMode
        //******************************************************************
        cout << endl << "   Test SERDES.SetDriveMode" << endl;

        SERDES.SetVihVil (serdesTxPins, 1.1, 0.1);
        cout << "      Set to 1.1, 0.1" << endl;
        cout << "      vih = " << SERDES.GetVih (serdesTxPins) << std::endl;
        cout << "      vil = " << SERDES.GetVil (serdesTxPins) << std::endl;
        cout << "      Pins TX: " << serdesTxPins << endl << "      Pins RX: " << serdesRxPins << endl;

        cout << "     Connect..." << endl;
        SERDES.Connect (serdesTxPins, SERDES_DCL_TO_DUT);

        SERDES.SetDriveMode(serdesTxPins, SERDES_DRV_MODE_LOW);
        cout << endl << "    SERDES_DRV_MODE_LOW, " << endl;
        cout << "      Set to 1.1, 0.1" << endl;
        VI.MeasureVAverage( serdesPins_N, valuesN, simVoltsTx );
        VI.MeasureVAverage( serdesPins_P, valuesP, simVoltsRx );
        cout << "      Measured pinsP:" << valuesP << endl << "      Measured pinsN:" << valuesN << endl;

        CHECK_CLOSE(1.1 V, valuesN,  100 mV);
        CHECK_CLOSE(0.1 V, valuesP,  100 mV);

        cout << "     Set voltage to .95, 0.2" << endl;
        SERDES.SetVihVil (serdesTxPins, 0.95, 0.2);

        VI.MeasureVAverage( serdesPins_N, valuesN, simVoltsTx );
        VI.MeasureVAverage( serdesPins_P, valuesP, simVoltsRx );
        cout << "      Measured pinsP:" << valuesP << endl << "      Measured pinsN:" << valuesN << endl;

        CHECK_CLOSE(0.95 V, valuesN,  100 mV);
        CHECK_CLOSE(0.20 V, valuesP,  100 mV);

        SERDES.SetDriveMode(serdesTxPins, SERDES_DRV_MODE_HIGH);
        cout << endl << "    SERDES_DRV_MODE_HIGH, " << endl;
        SERDES.SetVihVil (serdesTxPins, 1.1, 0.1);
        cout << "      Set to 1.1, 0.1" << endl;

        VI.MeasureVAverage( serdesPins_N, valuesN, simVoltsTx );
        VI.MeasureVAverage( serdesPins_P, valuesP, simVoltsRx );
        cout << "      Measured pinsP:" << valuesP << endl << "      Measured pinsN:" << valuesN << endl;

        CHECK_CLOSE(1.1 V, valuesP,  100 mV);
        CHECK_CLOSE(0.1 V, valuesN,  100 mV);

        cout << "     Set voltage to .95, 0.2" << endl;
        SERDES.SetVihVil (serdesTxPins, 0.95, 0.2);

        VI.MeasureVAverage( serdesPins_N, valuesN, simVoltsTx );
        VI.MeasureVAverage( serdesPins_P, valuesP, simVoltsRx );
        cout << "      Measured pinsP:" << valuesP << endl << "      Measured pinsN:" << valuesN << endl;

        CHECK_CLOSE(0.95 V, valuesP,  100 mV);
        CHECK_CLOSE(0.20 V, valuesN,  100 mV);

        cout << "     Disconnect..." << endl;
        SERDES.Disconnect (serdesTxPins, SERDES_DCL_TO_DUT);


        cout << endl << ".....End   of Hardware Test " << endl;


    }


    cout << endl << "=== End of TestHsioPinModes test ===" << endl;

} // TEST(TestHsioPinModes)

