//-----------------------------------------------------------------------------
// This unit tests all the functionality of the AT1x PIN tmu driver.
//-----------------------------------------------------------------------------

#include <math.h>

#include <sys/utsname.h>

#include <UTLDigitalSupport.h>

#include "XDB/Phoenix/derived/registers/PHX_AT1x.h"

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

using namespace PHX_AT1x;
using namespace SEG1;
using namespace CHEZ;

#undef V
#undef R
#undef I

#include <support_lib/at1x/include/at1xUnitTestDebug.h>

//#undef VERBOSE_CHECK_CLOSE
//#define VERBOSE_CHECK_CLOSE
//#undef VERBOSE_CHECK
//#define VERBOSE_CHECK

namespace
{

typedef int JIG;
const int JIG_NONE /* */= 0x00000000;
const int JIG_SQA /*  */= 0x00000001;

JIG jig = JIG_NONE;
bool hasDigitalInstrument = false;

UnsignedM1D offset;            // saved WF_VCAL_OFFSET
UnsignedM1D gain;              // saved WF_VCAL_GAIN

}
////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it selects appropriate adapter board, checks if appropriate load board installed, and prints some useful information
// Depending on auto selection of adapter board and loadboad presence some of test may be skipped
TEST(Init)
{
    static int loopNo = 1;

    dprintf("###################### Loop %3d ################################\n", loopNo);

    if (loopNo == 1)
    {
        time_t tm = time(NULL);
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);

        printf("\n");
        printf("Date          = %s", asctime(localtime(&tm)));
        printf("Build         = %s\n", getenv("TARGET_NAME"));
        printf("System        = %s %s\n", uts.sysname, uts.release);
        printf("Host          = %s\n", hostName);
        printf("User          = %s\n", userName);

        StringS adapterBoardName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << endl;

        cout << "Adapter Board = \"" << adapterBoardName << "\"" << endl;
        displayPins(adapterBoardPins);
        cout << endl;

        const char* falseTrue[] = { "false", "true" };

        printf("Verbose Level  = %d\n", (int) verboseLevel());
        printf("Simulator      = %s\n", falseTrue[isSim()]);
        printf("\n");

        BoardInfoStruct boardInfoStruct = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
        printf("Mounted load board : %04d-%02d %02d %2s %-30s\n", (int) boardInfoStruct.Prefix, (int) boardInfoStruct.PartNumber, (int) boardInfoStruct.Variation, (const char*) boardInfoStruct.Revision, "");  //(const char*) boardInfoStruct.PartName);
    }

    if (isTester())
    {
#if 0
        if (boardInfoStruct.Prefix != 979 || boardInfoStruct.PartNumber != 1706)
        {
            isLoadBoardMounted = false;
            dprintf("Required load board 974-296 is not mounted\n");
        }

        if (!isLoadBoardMounted)
        {
            CHECK(isLoadBoardMounted);
            cout << flush;
        }
#endif
    }

    loopNo++;
}

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(CanLoadTest)
{
    // test execution does not depend on presence of load board (result of hasDigitalInstrument)
    PrintTestName();

    PinML pins;
    PinML matrixPins;
    PinML measPins;
    PinML forcePins;

    pins = "P08+P09";
    matrixPins = "P08_DIG+P09_DIG";
    measPins = "B09";
    forcePins = "B08";

    VERBOSE(DIGITAL.Disconnect(forcePins + measPins, DIGITAL_DCL_TO_DUT));
    VERBOSE(VI.Initialize(forcePins + measPins));
    VERBOSE(VI.Connect(forcePins + measPins, VI_TO_DUT, VI_MODE_LOCAL));

    FloatM1D Vexpected = makeM1D<FloatM1D, double>(forcePins.GetNumPins(), (vector<double> ) { 0.2, 0.5, 0.7 });
    VI.ForceV(forcePins, Vexpected);
    VERBOSE(VI.SetMeasureIRange(forcePins, 0.032));
    TIME.Wait(0.01);

    vector<pair<double, double>> loads = { { 45, 100e-12 }, { 60, 100e-12 } };
    for (vector<pair<double, double>>::iterator it = loads.begin(); it != loads.end(); ++it)
    {

        double R = it->first;
        double C = it->second;

        DIGITAL.SetRlv(pins, R);
        DIGITAL.SetClv(pins, C);
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);

        vector<DIGITAL_LOAD_MODE> loadModes = { DIGITAL_LD_MODE_RLOAD, /*DIGITAL_LD_MODE_CLOAD,*/DIGITAL_LD_MODE_RCLOAD };
        for (vector<DIGITAL_LOAD_MODE>::iterator it = loadModes.begin(); it != loadModes.end(); ++it)
        {
            DIGITAL_LOAD_MODE loadMode = *it;
            DIGITAL.SetLoadMode(pins, loadMode);
            DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT);
            TIME.Wait(1e-2);

            FloatM1D Vmeasured;

            VERBOSE(VI.ForceI(measPins, 0));
            VERBOSE(TIME.Wait(1e-3));
            VERBOSE(VI.MeasureVAverage(measPins, Vmeasured, Vexpected));
            // VERBOSE_CHECK(checkClose(measPins, Vexpected, Vmeasured, Vexpected*0.2));
            BREAKPOINT("MeasureV", 1);

            FloatM1D Iexpected = -Vmeasured / (R + 10);  // extra 10 ohm are contributed by pogo pins and wires.
            FloatM1D Imeasured;

            VERBOSE(VI.ForceV(measPins, 0));
            VERBOSE(TIME.Wait(1e-3));

            VERBOSE(VI.SetMeasureIRange(measPins, Iexpected));
            VERBOSE(VI.MeasureIAverage(measPins, Imeasured, Iexpected));

            VERBOSE_CHECK(checkClose(measPins, R, -Vmeasured / Imeasured - 10, R * 0.15));

            BREAKPOINT("MeasureI", 1);

            VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT));
            TIME.Wait(1e-2);
        }
    }

    VERBOSE(VI.Disconnect(forcePins + measPins));
    VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT));
}

#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(LinDriverTest)
{
    PrintTestName();

    double Vtreshold = 1.6;

    ////////////////////////////////////////////////////////////////////////////
    // fixed LIN RC load, TXD = HIGH, LOW,  Output LIN voltage as a function DriveMode
    if (1)
    {
        PinML pins = "P04";
        PinML measPins = "B04";
        PinML forcePins = "B04_DIG";
        PinML viPins = measPins + forcePins;

        DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT);
        DIGITAL.Disconnect(viPins, DIGITAL_DCL_TO_DUT);
        VI.Initialize(viPins);
        VI.SetClampsI(viPins, 0.012);
        VI.ForceV(viPins, 0);
        VI.Connect(viPins, VI_TO_DUT, VI_MODE_LOCAL);

        VI.ForceV(measPins, 0);
        vector<DIGITAL_DRV_MODE> driveModes = { DIGITAL_DRV_MODE_LOW, DIGITAL_DRV_MODE_HIGH, /* DIGITAL_DRV_MODE_OFF, */DIGITAL_DRV_MODE_ON };

        ////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            dprintf("    DIGITAL_DRV_MODE_LOW\n");
            DIGITAL_DRV_MODE driveMode = DIGITAL_DRV_MODE_LOW;

            double R = 1000;
            double C = 10e-9;

            double Vih = 4.0;
            double Vil = 1.0;

            VERBOSE(DIGITAL.SetRlv(pins, R));
            VERBOSE(DIGITAL.SetClv(pins, C));
            VERBOSE(DIGITAL.SetVih(pins, Vih));
            VERBOSE(DIGITAL.SetVil(pins, Vil));
            VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
            VERBOSE(DIGITAL.SetDriveMode(pins, driveMode));
            VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));

            double Vexpected = 1.0;
            FloatM1D Vmeasured;
            VERBOSE(VI.ForceI(measPins, 0));
            VERBOSE(TIME.Wait(1e-3));
            VERBOSE(VI.MeasureVAverage(measPins, Vmeasured, Vexpected));
            VERBOSE_CHECK_CLOSE(measPins, Vexpected, Vmeasured, 2e-1, "");
            BREAKPOINT("AfterTest", 1);

            VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT));

            double Iexpected = -Vexpected / (R + 210);
            FloatM1D Imeasured;
            VERBOSE(VI.SetClampsI(viPins, 0.012));
            VERBOSE(VI.ForceV(measPins, 0));
            VERBOSE(TIME.Wait(1e-3));
            VERBOSE(VI.SetMeasureIRange(viPins, 0.032));
            VERBOSE(VI.MeasureIAverage(measPins, Imeasured, Iexpected));
            VERBOSE_CHECK_CLOSE(measPins, Iexpected, Imeasured, 1e-3, "");
            BREAKPOINT("AfterTest", 1);
        }

        ////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            dprintf("    DIGITAL_DRV_MODE_HIGH\n");
            DIGITAL_DRV_MODE driveMode = DIGITAL_DRV_MODE_HIGH;

            double R = 1000;
            double C = 10e-9;

            double Vih = 4.0;
            double Vil = 0.0;

            VERBOSE(DIGITAL.SetRlv(pins, R));
            VERBOSE(DIGITAL.SetClv(pins, C));
            VERBOSE(DIGITAL.SetVih(pins, Vih));
            VERBOSE(DIGITAL.SetVil(pins, Vil));
            VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
            VERBOSE(DIGITAL.SetDriveMode(pins, driveMode));
            VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));

            vector<pair<double, double>> loads = { { 500, 1e-9 }, { 1000, 1e-9 }, { 500, 10e-9 }, { 1000, 10e-9 } };

            for (vector<pair<double, double>>::iterator it = loads.begin(); it != loads.end(); ++it)
            {
                double R = it->first;
                double C = it->second;

                VERBOSE(DIGITAL.SetRlv(pins, R));
                VERBOSE(DIGITAL.SetClv(pins, C));

                double Vexpected = 4.0;
                FloatM1D Vmeasured;
                VERBOSE(VI.ForceI(measPins, 0));
                VERBOSE(TIME.Wait(1e-3));
                VERBOSE(VI.MeasureVAverage(measPins, Vmeasured, Vexpected));
                VERBOSE_CHECK_CLOSE(measPins, Vexpected, Vmeasured, 2e-1, "");
                BREAKPOINT("MeasureV", 1);

                FloatM1D Iexpected = -Vmeasured / (R + 210);
                FloatM1D Imeasured;
                VERBOSE(VI.SetClampsI(viPins, 0.012));
                VERBOSE(VI.ForceV(measPins, 0));
                VERBOSE(TIME.Wait(1e-3));
                VERBOSE(VI.SetMeasureIRange(viPins, 0.032));
                VERBOSE(VI.MeasureIAverage(measPins, Imeasured, Iexpected));
                VERBOSE_CHECK_CLOSE(measPins, Iexpected, Imeasured, 1e-2, "");
                BREAKPOINT("MeasureI", 1);
            }

            BREAKPOINT("AfterTest", 1);
            VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT));
        }

        ////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            dprintf("    DIGITAL_DRV_MODE_ON\n");

            double R = 1000;
            double C = 10e-9;

            double Vih = 4.0;
            double Vil = 0.5;

            VERBOSE(DIGITAL.SetRlv(pins, R));
            VERBOSE(DIGITAL.SetClv(pins, C));
            VERBOSE(DIGITAL.SetVih(pins, Vih));
            VERBOSE(DIGITAL.SetVil(pins, Vil));
            VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
            VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
            VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));

            vector<double> force = { 0.5, 1.0, 1.5, 2.0, 3.0, 4.0, 3.0, 2.0, 1.0, 0.5 };
            for (vector<double>::iterator it = force.begin(); it != force.end(); ++it)
            {
                double Vforce = *it;
                dprintf("           Vforce = %g\n", Vforce);

                double Vexpected = 4.0;

                if (fabs(Vforce - Vtreshold) > 0.5)
                {
                    if (Vforce > Vtreshold) Vexpected = 4.0;
                    else Vexpected = 0.5;

                    VI.ForceV(forcePins, Vforce);

                    ///////////////////////////////////////////////////////////
                    //  Measure Voltage
                    FloatM1D Vmeasured;
                    VERBOSE(VI.ForceI(measPins, 0));
                    VERBOSE(TIME.Wait(1e-3));
                    VERBOSE(VI.MeasureVAverage(measPins, Vmeasured, Vexpected));
                    VERBOSE_CHECK_CLOSE(measPins, Vexpected, Vmeasured, 2e-1, "");
                    BREAKPOINT("MeasureV", 1);

                    FloatM1D Iexpected = -Vmeasured / (R + 210);
                    FloatM1D Imeasured;

                    ///////////////////////////////////////////////////////////
                    //  Measure Current
                    VERBOSE(VI.SetClampsI(viPins, 0.012));
                    VERBOSE(VI.ForceV(measPins, 0));
                    VERBOSE(TIME.Wait(1e-3));
                    VERBOSE(VI.SetMeasureIRange(viPins, 0.032));
                    VERBOSE(VI.MeasureIAverage(measPins, Imeasured, Iexpected));
                    VERBOSE_CHECK_CLOSE(measPins, Iexpected, Imeasured, 1e-2, "");
                    BREAKPOINT("MeasureI", 1);;
                }
            }
            VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT));
        }
        VERBOSE(VI.ForceV(forcePins + measPins, 0));
        VERBOSE(VI.Disconnect(forcePins + measPins, VI_TO_DUT));
    }
}

#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(LinReceiverTest)
{
    PrintTestName();

    ////////////////////////////////////////////////////////////////////////////
    // Locked LIN RC load, TXD = HIGH, LOW,  Output LIN voltage as a function DriveMode
    if (1)
    {
        PinML pins = "P04";
        PinML measPins = "B04_DIG";
        PinML forcePins = "B04";

        DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT);
        DIGITAL.Disconnect(forcePins + measPins, DIGITAL_DCL_TO_DUT);
        VI.Initialize(forcePins + measPins);
        VI.ForceV(forcePins + measPins, 0);
        VI.Connect(forcePins + measPins, VI_TO_DUT, VI_MODE_LOCAL);

        double R = 1000;
        double C = 10e-9;

        double Vol = 2.5;
        double Vhys = 1.0;

        DIGITAL.SetRlv(pins, R);
        DIGITAL.SetClv(pins, C);
        DIGITAL.SetVol(pins, Vol, Vhys);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT);

        VI.ForceI(forcePins, 0, 0.012);

        ////////////////////////////////////////////////////////////////////////
        //
        for (double Vforce = 0.1; Vforce <= 5.0; Vforce += 0.5)
        {

            FloatM1D Vmeasured;
            double Vexpected = 0.0;

            if (Vforce > (Vol + Vhys / 2))
            {
                Vexpected = 3.1;
            }

            if (fabs(Vforce - (Vol + Vhys / 2)) > 0.2)
            {
                dprintf("    Check: Vol = %8.1f, Vhys = %8.1f, Vforce = %8.1f, Expected = %8.1f\n", Vol, Vhys, Vforce, Vexpected);

                VERBOSE(VI.ForceV(forcePins, Vforce));
                TIME.Wait(1e-3);
                VERBOSE(VI.MeasureVAverage(measPins, Vmeasured, Vexpected));
                VERBOSE_CHECK_CLOSE(measPins, Vexpected, Vmeasured, 1e-1, "");
                BREAKPOINT("AfterTest", 1);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        //
        for (double Vforce = 5.0; Vforce >= 0.1; Vforce -= 0.5)
        {
            FloatM1D Vmeasured;
            double Vexpected = 3.1;

            if (Vforce < (Vol - Vhys / 2))
            {
                Vexpected = 0.0;
            }

            if (fabs(Vforce - (Vol - Vhys / 2)) > 0.1)
            {
                dprintf("    Check: Vol = %8.1f, Vhys = %8.1f, Vforce = %8.1f, Expected = %8.1f\n", Vol, Vhys, Vforce, Vexpected);
                VERBOSE(VI.ForceV(forcePins, Vforce));
                TIME.Wait(1e-3);
                VERBOSE(VI.MeasureVAverage(measPins, Vmeasured, Vexpected));
                VERBOSE_CHECK_CLOSE(measPins, Vexpected, Vmeasured, 1e-1, "");
                BREAKPOINT("AfterTest", 1);
            }
        }

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE(VI.ForceV(forcePins + measPins, 0));
        VERBOSE(VI.Disconnect(forcePins + measPins, VI_TO_DUT));
    }

}
#endif

////////////////////////////////////////////////////////////////////////////////
//
TEST(TestBusSequence)
{
    PrintTestName();

    if (1)
    {
        PinML pins = "P04+P05+P06+P07";
        PinML pins0_1 = "P04+P05";
        PinML pins2_3 = "P06+P07";

        DIGITAL.Initialize(pins);
        ////////////////////////////////////////////////////////////////////////
        //
        dprintf("Data Sequence test prior and after executing record\n");
        {
            SEQ.DeleteAll();
            FloatS invalidFloat = DIGITAL.GetInvalidFloatValue();
            VERBOSE_CHECK(checkClose(pins, 0, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 0, DIGITAL.GetClv(pins), 1e-12));
            VERBOSE_CHECK(checkClose(pins, 0, DIGITAL.GetVih(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 0, DIGITAL.GetVil(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 0, DIGITAL.GetVol(pins), 1e-9));
            VERBOSE_CHECK(checkEqual(pins, DIGITAL_DRV_MODE_ON, DIGITAL.GetDriveMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, DIGITAL_LD_MODE_RCLOAD, DIGITAL.GetLoadMode(pins)));

            double preR = 60;
            double preC = 100e-12;
            double preVih = 3.0;
            double preVil = 1.0;
            double preVol = 0.0;
            DIGITAL_DRV_MODE preDrvMode = DIGITAL_DRV_MODE_ON;
            DIGITAL_LOAD_MODE preLdMode = DIGITAL_LD_MODE_OFF;

            VERBOSE(DIGITAL.SetRlv(pins, preR));
            VERBOSE(DIGITAL.SetClv(pins, preC));
            VERBOSE(DIGITAL.SetVih(pins, preVih));
            VERBOSE(DIGITAL.SetVil(pins, preVil));
            VERBOSE(DIGITAL.SetVol(pins, preVol));
            VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
            VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF));
            
            VERBOSE_CHECK(checkClose(pins, preR, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preC, DIGITAL.GetClv(pins), 1e-12));
            VERBOSE_CHECK(checkClose(pins, preVih, DIGITAL.GetVih(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preVil, DIGITAL.GetVil(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preVol, DIGITAL.GetVol(pins), 1e-9));
            VERBOSE_CHECK(checkEqual(pins, preDrvMode, DIGITAL.GetDriveMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, preLdMode, DIGITAL.GetLoadMode(pins)));

            DIGITAL_DRV_MODE postDrvMode = DIGITAL_DRV_MODE_LOW;
            DIGITAL_LOAD_MODE postLdMode = DIGITAL_LD_MODE_RCLOAD;
            double postR = 1000;
            double postC = 10e-9;
            double postVih = 4.0;
            double postVil = 0.0;
            double postVol = 1.0;

            SEQ.BeginRecording("MySeq_DRVLow");
            {
                VERBOSE(DIGITAL.SetRlv(pins0_1, postR));
                VERBOSE(DIGITAL.SetClv(pins0_1, postC));
                VERBOSE(DIGITAL.SetVih(pins0_1, postVih));
                VERBOSE(DIGITAL.SetVil(pins0_1, postVil));
                VERBOSE(DIGITAL.SetVol(pins0_1, postVol));
                VERBOSE(DIGITAL.SetLoadMode(pins0_1, postLdMode));
                VERBOSE(DIGITAL.SetDriveMode(pins0_1, postDrvMode));
                VERBOSE(DIGITAL.Connect(pins0_1, DIGITAL_LIN_DCL_TO_DUT));
            }
            SEQ.EndRecording();
            
            // Verify values are not set
            VERBOSE_CHECK(checkClose(pins, preR, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preC, DIGITAL.GetClv(pins), 1e-12));
            VERBOSE_CHECK(checkClose(pins, preVih, DIGITAL.GetVih(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preVil, DIGITAL.GetVil(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preVol, DIGITAL.GetVol(pins), 1e-9));
            VERBOSE_CHECK(checkEqual(pins, preDrvMode, DIGITAL.GetDriveMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, preLdMode, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

            SEQ.Start("MySeq_DRVLow");
            CHECK_EQUAL(false, SEQ.Wait());

            // Sequence is executed, verify values are updated
            VERBOSE_CHECK(checkClose(pins0_1, postR, DIGITAL.GetRlv(pins0_1), 1e-9));
            VERBOSE_CHECK(checkClose(pins0_1, postC, DIGITAL.GetClv(pins0_1), 1e-9));
            VERBOSE_CHECK(checkClose(pins0_1, postVih, DIGITAL.GetVih(pins0_1), 1e-9));
            VERBOSE_CHECK(checkClose(pins0_1, postVil, DIGITAL.GetVil(pins0_1), 1e-9));
            VERBOSE_CHECK(checkClose(pins0_1, postVol, DIGITAL.GetVol(pins0_1), 1e-9));
            VERBOSE_CHECK(checkEqual(pins0_1, postDrvMode, DIGITAL.GetDriveMode(pins0_1)));
            VERBOSE_CHECK(checkEqual(pins0_1, postLdMode, DIGITAL.GetLoadMode(pins0_1)));
            VERBOSE_CHECK(checkEqual(pins0_1, CONNECT_ON, DIGITAL.GetConnectState(pins0_1, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins0_1, CONNECT_OFF, DIGITAL.GetConnectState(pins0_1, DIGITAL_CAN_DCL_TO_DUT)));

            VERBOSE_CHECK(checkClose(pins2_3, preR, DIGITAL.GetRlv(pins2_3), 1e-9));
            VERBOSE_CHECK(checkClose(pins2_3, preC, DIGITAL.GetClv(pins2_3), 1e-9));
            VERBOSE_CHECK(checkClose(pins2_3, preVih, DIGITAL.GetVih(pins2_3), 1e-9));
            VERBOSE_CHECK(checkClose(pins2_3, preVil, DIGITAL.GetVil(pins2_3), 1e-9));
            VERBOSE_CHECK(checkClose(pins2_3, preVol, DIGITAL.GetVol(pins2_3), 1e-9));
            VERBOSE_CHECK(checkEqual(pins2_3, preDrvMode, DIGITAL.GetDriveMode(pins2_3)));
            VERBOSE_CHECK(checkEqual(pins2_3, preLdMode, DIGITAL.GetLoadMode(pins2_3)));
            VERBOSE_CHECK(checkEqual(pins2_3, CONNECT_OFF, DIGITAL.GetConnectState(pins2_3, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins2_3, CONNECT_OFF, DIGITAL.GetConnectState(pins2_3, DIGITAL_CAN_DCL_TO_DUT)));
        }
        ////////////////////////////////////////////////////////////////////////
        //
        dprintf("Data Sequence test to check the if the recording is playing back in order\n");
        {
            DIGITAL_DRV_MODE preDrvMode = DIGITAL_DRV_MODE_LOW;
            DIGITAL_LOAD_MODE preLdMode = DIGITAL_LD_MODE_RCLOAD;
            double preR = 500;
            double preC = 1e-9;

            double preVih = 6.0;
            double preVil = 2.0;
            double preVol = 1.0;
            double preVolHyst = 0.0;

            SEQ.DeleteAll();
            VERBOSE(DIGITAL.SetRlv(pins, preR));
            VERBOSE(DIGITAL.SetClv(pins, preC));
            VERBOSE(DIGITAL.SetVihVil(pins, preVih, preVil));
            VERBOSE(DIGITAL.SetVol(pins, preVol, preVolHyst));
            VERBOSE(DIGITAL.SetLoadMode(pins, preLdMode));
            VERBOSE(DIGITAL.SetDriveMode(pins, preDrvMode));
            VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));

            VERBOSE_CHECK(checkClose(pins, preR, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preC, DIGITAL.GetClv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preVih, DIGITAL.GetVih(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preVil, DIGITAL.GetVil(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preVol, DIGITAL.GetVol(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preVolHyst, DIGITAL.GetVolHysteresis(pins), 1e-9));
            VERBOSE_CHECK(checkEqual(pins, preDrvMode, DIGITAL.GetDriveMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, preLdMode, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

            vector<pair<double, double>> loads = { { 500, 1e-9 }, { 1000, 10e-9 } };
            int i = 0;
            SEQ.BeginRecording("SeqUpdateRCLoad");
            {
                for (vector<pair<double, double>>::iterator it = loads.begin(); it != loads.end(); ++it, ++i)
                {
                    double R1 = it->first;
                    double C1 = it->second;

                    VERBOSE(DIGITAL.SetRlv(pins0_1, R1));
                    VERBOSE(DIGITAL.SetClv(pins0_1, C1));
                    VERBOSE(DIGITAL.SetVihVil(pins0_1, preVih + i, preVil + i));
                    VERBOSE(DIGITAL.SetVol(pins0_1, preVol + i, preVolHyst + i));
                    VERBOSE(DIGITAL.SetDriveMode(pins0_1, DIGITAL_DRV_MODE_HIGH));
                }
                VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT));
            }
            SEQ.EndRecording();
            BREAKPOINT("AfterTest", 1);

            // Verify values are not set
            VERBOSE_CHECK(checkClose(pins, preR, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preC, DIGITAL.GetClv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preVih, DIGITAL.GetVih(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preVil, DIGITAL.GetVil(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preVol, DIGITAL.GetVol(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, preVolHyst, DIGITAL.GetVolHysteresis(pins), 1e-9));
            VERBOSE_CHECK(checkEqual(pins, preDrvMode, DIGITAL.GetDriveMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, preLdMode, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

            SEQ.Start("SeqUpdateRCLoad");
            CHECK_EQUAL(false, SEQ.Wait());

            DIGITAL_DRV_MODE postDrvMode = DIGITAL_DRV_MODE_HIGH;
            double postR = 1000;
            double postC = 10e-9;
            double postVih = 7.0;
            double postVil = 3.0;
            double postVol = 2.0;
            double postVolHyst = 1.0;

            // Sequence is executed, verify values are updated to last values
            VERBOSE_CHECK(checkClose(pins2_3, preR, DIGITAL.GetRlv(pins2_3), 1e-9));
            VERBOSE_CHECK(checkClose(pins2_3, preC, DIGITAL.GetClv(pins2_3), 1e-9));
            VERBOSE_CHECK(checkClose(pins2_3, preVih, DIGITAL.GetVih(pins2_3), 1e-9));
            VERBOSE_CHECK(checkClose(pins2_3, preVil, DIGITAL.GetVil(pins2_3), 1e-9));
            VERBOSE_CHECK(checkClose(pins2_3, preVol, DIGITAL.GetVol(pins2_3), 1e-9));
            VERBOSE_CHECK(checkClose(pins2_3, preVolHyst, DIGITAL.GetVolHysteresis(pins2_3), 1e-9));
            VERBOSE_CHECK(checkEqual(pins2_3, preDrvMode, DIGITAL.GetDriveMode(pins2_3)));

            VERBOSE_CHECK(checkClose(pins0_1, postR, DIGITAL.GetRlv(pins0_1), 1e-9));
            VERBOSE_CHECK(checkClose(pins0_1, postC, DIGITAL.GetClv(pins0_1), 1e-12));
            VERBOSE_CHECK(checkClose(pins0_1, postVih, DIGITAL.GetVih(pins0_1), 1e-9));
            VERBOSE_CHECK(checkClose(pins0_1, postVil, DIGITAL.GetVil(pins0_1), 1e-9));
            VERBOSE_CHECK(checkClose(pins0_1, postVol, DIGITAL.GetVol(pins0_1), 1e-9));
            VERBOSE_CHECK(checkClose(pins0_1, postVolHyst, DIGITAL.GetVolHysteresis(pins0_1), 1e-9));
            VERBOSE_CHECK(checkEqual(pins0_1, postDrvMode, DIGITAL.GetDriveMode(pins0_1)));

            VERBOSE_CHECK(checkEqual(pins, preLdMode, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        }

        dprintf("Connect to CAN mode\n");
        int allSubSystems = 0x5555;
        {
            VERBOSE(DIGITAL.SetRlv(pins, 60.0));
            VERBOSE(DIGITAL.SetClv(pins, 100.0e-12));
            VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
            VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
            VERBOSE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));

            VERBOSE_CHECK(checkClose(pins, 60.0, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100e-12, DIGITAL.GetClv(pins), 1e-12));
            VERBOSE_CHECK(checkEqual(pins, DIGITAL_LD_MODE_RCLOAD, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

            if (isTester()) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);
            CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 2);
            CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 1);
        }

        ////////////////////////////////////////////////////////////////////////
        //
        dprintf("Data Sequence special tests\n");
        {
            VERBOSE(DIGITAL.Initialize(pins));
            VERBOSE(DIGITAL.SetRlv(pins, 45.0));
            VERBOSE(DIGITAL.SetClv(pins, 100.0e-12));
            VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));

            VERBOSE_CHECK(checkClose(pins, 45.0, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100e-12, DIGITAL.GetClv(pins), 1e-12));
            VERBOSE_CHECK(checkEqual(pins, DIGITAL_LD_MODE_RCLOAD, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, 0);
            CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 2);
            CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 1);

            SEQ.BeginRecording("SeqConnect60");
            {
                VERBOSE_CHECK(checkClose(pins, 45.0, DIGITAL.GetRlv(pins), 1e-9));
                DIGITAL.SetRlv(pins, 60.0);
                VERBOSE_CHECK(checkClose(pins, 60.0, DIGITAL.GetRlv(pins), 1e-9));
                VERBOSE(DIGITAL.SetClv(pins, 100.0e-12));
                DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
                DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT);
                VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
            }
            SEQ.EndRecording();

            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkClose(pins, 45.0, DIGITAL.GetRlv(pins), 1e-9));

            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, 0);
            CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 2);
            CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 1);

            SEQ.BeginRecording("SeqConnect45");
            {
                VERBOSE_CHECK(checkClose(pins, 45.0, DIGITAL.GetRlv(pins), 1e-9));
                DIGITAL.SetRlv(pins, 45.0);
                VERBOSE_CHECK(checkClose(pins, 45.0, DIGITAL.GetRlv(pins), 1e-9));
                DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD);
                DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT);
                VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
            }
            SEQ.EndRecording();

            VERBOSE_CHECK(checkClose(pins, 45.0, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
            CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, 0);
            CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 2);
            CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 1);

            SEQ.Start("SeqConnect45");
            CHECK_EQUAL(false, SEQ.Wait());
            VERBOSE_CHECK(checkClose(pins, 45.0, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100e-12, DIGITAL.GetClv(pins), 1e-12));
            VERBOSE_CHECK(checkEqual(pins, DIGITAL_LD_MODE_RLOAD, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
            if (!isSim())
            {
                CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 1);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 0);
            }

            SEQ.Start("SeqConnect60");
            CHECK_EQUAL(false, SEQ.Wait());
            VERBOSE_CHECK(checkClose(pins, 60.0, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100e-12, DIGITAL.GetClv(pins), 1e-12));
            VERBOSE_CHECK(checkEqual(pins, DIGITAL_LD_MODE_RCLOAD, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
            if (!isSim())
            {
                CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 2);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 1);
            }
            
            SEQ.Start("SeqConnect45");
            CHECK_EQUAL(false, SEQ.Wait());
            VERBOSE_CHECK(checkClose(pins, 45.0, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100e-12, DIGITAL.GetClv(pins), 1e-12));
            VERBOSE_CHECK(checkEqual(pins, DIGITAL_LD_MODE_RLOAD, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
            if (!isSim())
            {
                CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 1);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 0);
            }
            
            VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT));
            VERBOSE_CHECK(checkClose(pins, 45.0, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100e-12, DIGITAL.GetClv(pins), 1e-12));
            VERBOSE_CHECK(checkEqual(pins, DIGITAL_LD_MODE_RLOAD, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
            if (!isSim())
            {
                CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, 0);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 1);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 0);
            }

            SEQ.Start("SeqConnect45");
            CHECK_EQUAL(false, SEQ.Wait());
            VERBOSE_CHECK(checkClose(pins, 45.0, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100e-12, DIGITAL.GetClv(pins), 1e-12));
            VERBOSE_CHECK(checkEqual(pins, DIGITAL_LD_MODE_RLOAD, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

            if (!isSim())
            {
                CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 1);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 0);
            }

            DIGITAL.SetRlv(pins, 60.0);
            VERBOSE_CHECK(checkClose(pins, 60.0, DIGITAL.GetRlv(pins), 1e-9));
            if (!isSim())
            {
                CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 2);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 0);
            }
            VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT));
            VERBOSE_CHECK(checkClose(pins, 60.0, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100e-12, DIGITAL.GetClv(pins), 1e-12));
            VERBOSE_CHECK(checkEqual(pins, DIGITAL_LD_MODE_RLOAD, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
            if (!isSim())
            {
                CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, 0);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 2);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 0);
            }

            SEQ.Start("SeqConnect45");
            CHECK_EQUAL(false, SEQ.Wait());
            VERBOSE_CHECK(checkClose(pins, 45.0, DIGITAL.GetRlv(pins), 1e-9));
            VERBOSE_CHECK(checkClose(pins, 100e-12, DIGITAL.GetClv(pins), 1e-12));
            VERBOSE_CHECK(checkEqual(pins, DIGITAL_LD_MODE_RLOAD, DIGITAL.GetLoadMode(pins)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
            VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
            if (!isSim())
            {
                CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0x0, SW_DUT_CONNECT_DIGITAL_CAN);    /// why 0 sim
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_RLOAD, SW_CAN_RCLOAD_CAN_RLOAD_OFFSET, 1);
                CHECK_REGISTER(pins, SW_CAN_RCLOAD, SW_CAN_RCLOAD_CAN_CLOAD, SW_CAN_RCLOAD_CAN_CLOAD_OFFSET, 0);
            }
            VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT));
        }
    }
    SEQ.DeleteAll();
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(Cleanup)
{
}

