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

#include <support_lib/at1x/include/at1xUnitTestDebug.h>

#undef V
#undef R
#undef I

bool loadBoardTest = false;

#define DO_CHECK  (isTester())

////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it selects appropriate adapter board, checks if appropriate load board installed, and prints some useful information
// Depending on auto selection of adapter board and loadboad presence some of test may be skipped
TEST(Init)
{
    static int loopNo = 1;

    dprintf("###################### Loop %3d ################################\n", loopNo);

    if (strcmp("AT1x_DIGITAL_VI", (const char*) TestProg.GetActiveAdapterboard().GetName()) == 0) loadBoardTest = true;
    else loadBoardTest = false;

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

        if (!loadBoardTest)
        {
            dprintf("Required board(s) (DPIN or GX1 and VIS16) is not installed in slot %d. Some tests will be skipped.\n", intVar("Slot"));
            cout << flush;
            CHECK(loadBoardTest);
        }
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
TEST(SwitchControlTest)
{
    PrintTestName();

    PinML pins1 = "P12";
    PinML digitalPins1 = "P12_DIG";
    PinML dcPins1 = "P12_DC";

    PinML pins2 = "P13";
    PinML digitalPins2 = "P13_DIG";
    PinML dcPins2 = "P13_DC";

    PinML pins = pins1 + pins2;
    PinML digitalPins = digitalPins1 + digitalPins2;
    PinML dcPins = dcPins1 + dcPins2;

    int numPins = pins.GetNumPins();

    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites);

    uint32_t allSubSystems = 0x00005555;
    if (isSim()) regWrite(pins, SW_DUT_CONNECT, 0xFFFFFFFF, 0, 0xAAAAAAAA);

    ///////////////////////////////////////////////////////////////////////////
    // TMU &  TMU
    {
        /* Intentionally left blank */
    }

    // TMU &  LIN_DCL
    {
        VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));

        double R = 1000;
        double C = 1e-9;
        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS | SW_DUT_CONNECT_DIGITAL_LIN);

        VERBOSE(TMU.Disconnect(pins));
        VERBOSE_CHECK(checkEqual(pins, TMU_DISCONNECTED, TMU.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_LIN);

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // TMU & CAN_DCL
    {
        VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));

        double R = 45;
        double C = 100e-12;
        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS | SW_DUT_CONNECT_DIGITAL_CAN);

        VERBOSE(TMU.Disconnect(pins, false));
        VERBOSE_CHECK(checkEqual(pins, TMU_DISCONNECTED, TMU.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_CAN);

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // TMU & MATRIX_DIGITAL
    {
        VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS);
        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS | SW_DUT_CONNECT_MATRIX_DIGITAL);
        VERBOSE(TMU.Disconnect(pins, true));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);
        VERBOSE(TMU.Disconnect(pins, false));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // TMU & MATRIX_DC
    {
        VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));
        VERBOSE(MATRIX.Connect(pins, dcPins, false));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, MATRIX.GetConnectState(pins, dcPins)));
        VERBOSE_CHECK(checkEqual(pins, TMU_DISCONNECTED, TMU.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);
        MATRIX.Disconnect(dcPins, MATRIX_MODE_TRACKING);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, dcPins)));
    }

    // TMU & VI_BDMS
    {
        VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));

        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        if (DO_CHECK) VERBOSE_CHECK(checkEqual(pins, TMU_DISCONNECTED, TMU.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
        VERBOSE(VI.Disconnect(pins));

        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // TMU & VI_TRANSIENT
    {
        VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS);

        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 1, 2));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS | SW_DUT_CONNECT_VI_TRANSIENT);

        VERBOSE(VI.DisableTransientDetect(pins));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS);
        VERBOSE(TMU.Disconnect(pins));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // TMU &  VI_DISCHARGE
    {
        VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));

        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_DISCHARGE));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_DISCHARGE, VI.GetConnectMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, TMU_DISCONNECTED, TMU.GetConnectPath(pins)));

        VERBOSE(VI.Disconnect(pins));

        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    ///////////////////////////////////////////////////////////////////////////
    // LIN_DCL & TMU
    {
        double R = 1000;
        double C = 1e-9;
        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_LIN);

        VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS | SW_DUT_CONNECT_DIGITAL_LIN);

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS);

        VERBOSE(TMU.Disconnect(pins));
        VERBOSE_CHECK(checkEqual(pins, TMU_DISCONNECTED, TMU.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // LIN_DCL &  LIN_DCL
    {
        /* Intentionally left blank */
    }

    // LIN_DCL &  CAN_DCL
    {
        /* Incompatible, no connection without prior disconnect is possible. Managed by DIGITAL driver */
        /* Intentionally left blank */
    }

    // LIN_DCL &  MATRIX_DIGITAL
    {
        double R = 1000;
        double C = 1e-9;

        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_LIN);

        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));

        VERBOSE(MATRIX.Disconnect(digitalPins));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_OFF, MATRIX.GetConnectState(digitalPins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // LIN_DCL &  MATRIX_DC
    {
        double R = 1000;
        double C = 1e-9;

        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_LIN);

        VERBOSE(MATRIX.Connect(pins, dcPins, false));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_ON, MATRIX.GetConnectState(dcPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));

        VERBOSE(MATRIX.Disconnect(dcPins));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // LIN_DCL &  VI_BDMS
    {
        double R = 1000;
        double C = 1e-9;
        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_LIN);

        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);

        VERBOSE(VI.Disconnect(pins));

        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // LIN_DCL &  VI_DISCHARGE
    {
        double R = 1000;
        double C = 1e-9;
        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_LIN);

        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_DISCHARGE));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_DISCHARGE, VI.GetConnectMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_DISCHARGE);

        VERBOSE(VI.Disconnect(pins));

        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    ///////////////////////////////////////////////////////////////////////////
    // CAN_DCL & TMU
    {
        double R = 60;
        double C = 1e-10;

        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_CAN);

        VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS | SW_DUT_CONNECT_DIGITAL_CAN);

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS);

        VERBOSE(TMU.Disconnect(pins));
        VERBOSE_CHECK(checkEqual(pins, TMU_DISCONNECTED, TMU.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // CAN_DCL &  LIN_DCL
    {
        /* Incompatible, no connection without prior disconnect is possible. Managed by DIGITAL driver */
        /* Intentionally left blank */
    }

    // CAN_DCL &  CAN_DCL
    {
        /* Intentionally left blank */
    }

    // CAN_DCL &  MATRIX_DIGITAL
    {
        double R = 60;
        double C = 1e-10;
        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_CAN);

        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL | SW_DUT_CONNECT_DIGITAL_CAN);
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

        VERBOSE(MATRIX.Disconnect(digitalPins));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_OFF, MATRIX.GetConnectState(digitalPins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_CAN);

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // CAN_DCL &  MATRIX_DC
    {
        double R = 60;
        double C = 1e-10;
        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_CAN);

        VERBOSE(MATRIX.Connect(pins1, dcPins1, false));
        if (DO_CHECK) CHECK_REGISTER(pins1, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);
        if (DO_CHECK) CHECK_REGISTER(pins2, SW_DUT_CONNECT, allSubSystems, 0, 0);
        VERBOSE_CHECK(checkEqual(dcPins1, CONNECT_ON, MATRIX.GetConnectState(dcPins1)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

        VERBOSE(MATRIX.Disconnect(dcPins));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // CAN_DCL &  VI_BDMS
    {
        double R = 60;
        double C = 1e-10;
        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_CAN);

        VERBOSE(VI.Connect(pins1, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins1, VI_TO_DUT, VI.GetConnectPath(pins1)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins1, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
        if (DO_CHECK) CHECK_REGISTER(pins2, SW_DUT_CONNECT, allSubSystems, 0, 0);

        VERBOSE(VI.Disconnect(pins));

        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // CAN_DCL &  VI_DISCHARGE
    {
        double R = 60;
        double C = 1e-10;
        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_CAN);

        VERBOSE(VI.Connect(pins1, VI_TO_DUT, VI_MODE_DISCHARGE));
        VERBOSE_CHECK(checkEqual(pins1, VI_TO_DUT, VI.GetConnectPath(pins1)));
        VERBOSE_CHECK(checkEqual(pins1, VI_MODE_DISCHARGE, VI.GetConnectMode(pins1)));

        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins1, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_DISCHARGE);
        if (DO_CHECK) CHECK_REGISTER(pins2, SW_DUT_CONNECT, allSubSystems, 0, 0);

        VERBOSE(VI.Disconnect(pins));

        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    ///////////////////////////////////////////////////////////////////////////
    // MATRIX_DIGITAL & TMU
    {
        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);

        VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS | SW_DUT_CONNECT_MATRIX_DIGITAL);

        VERBOSE(MATRIX.Disconnect(digitalPins, true));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_OFF, MATRIX.GetConnectState(digitalPins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS);

        VERBOSE(TMU.Disconnect(pins, false));
        VERBOSE_CHECK(checkEqual(pins, TMU_DISCONNECTED, TMU.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // MATRIX_DIGITAL &  LIN_DCL
    {
        double R = 1000;
        double C = 1e-9;

        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));

        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_LIN);
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_OFF, MATRIX.GetConnectState(digitalPins)));

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_OFF, MATRIX.GetConnectState(digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // MATRIX_DIGITAL &  CAN_DCL
    {
        double R = 45;
        double C = 100e-12;

        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));

        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_CAN | SW_DUT_CONNECT_MATRIX_DIGITAL);
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT, true));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT, false));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_OFF, MATRIX.GetConnectState(digitalPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // MATRIX_DIGITAL &  MATRIX_DIGITAL
    {
        /* Intentionally left blank */
    }

    // MATRIX_DIGITAL &  MATRIX_DC
    {
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));

        VERBOSE(MATRIX.Connect(pins, dcPins, false));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_ON, MATRIX.GetConnectState(dcPins)));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_OFF, MATRIX.GetConnectState(digitalPins)));

        VERBOSE(MATRIX.Disconnect(dcPins));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_OFF, MATRIX.GetConnectState(digitalPins)));
    }

    //  MATRIX_DIGITAL & VI_BDMS
    {
        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);

        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_OFF, MATRIX.GetConnectState(digitalPins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);

        VERBOSE(VI.Disconnect(pins));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // MATRIX_DIGITAL &  VI_DISCHARGE
    {
        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);

        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_DISCHARGE));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_OFF, MATRIX.GetConnectState(digitalPins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_DISCHARGE);

        VERBOSE(VI.Disconnect(pins));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    //  MATRIX_DIGITAL & VI_TRANSIENT
    {
        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);

        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 1, 2));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL | SW_DUT_CONNECT_VI_TRANSIENT);

        VERBOSE(VI.DisableTransientDetect(pins));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);

        VERBOSE(MATRIX.Disconnect(digitalPins));
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_OFF, MATRIX.GetConnectState(digitalPins)));
    }

    ///////////////////////////////////////////////////////////////////////////
    // MATRIX_DC & TMU
    {
        VERBOSE(MATRIX.Connect(pins, dcPins, false));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_ON, MATRIX.GetConnectState(dcPins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);

        VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS);

        VERBOSE(TMU.Disconnect(pins, false));
        VERBOSE_CHECK(checkEqual(pins, TMU_DISCONNECTED, TMU.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // MATRIX_DC &  LIN_DCL
    {
        double R = 1000;
        double C = 1e-9;

        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

        VERBOSE(MATRIX.Connect(pins, dcPins, false));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_ON, MATRIX.GetConnectState(dcPins)));

        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_LIN);
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // MATRIX_DC &  CAN_DCL
    {
        double R = 45;
        double C = 100e-12;

        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

        VERBOSE(MATRIX.Connect(pins, dcPins, false));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_ON, MATRIX.GetConnectState(dcPins)));

        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);

        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));

        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_CAN);

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT, false));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));

        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // MATRIX_DC &  MATRIX_DIGITAL
    {
        VERBOSE(MATRIX.Connect(pins, dcPins, false));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_ON, MATRIX.GetConnectState(dcPins)));

        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);
        VERBOSE_CHECK(checkEqual(digitalPins, CONNECT_ON, MATRIX.GetConnectState(digitalPins)));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));

        VERBOSE(MATRIX.Disconnect(digitalPins));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));
    }

    // MATRIX_DC &  MATRIX_DC
    {
        /* Intentionally left blank */
    }

    //  MATRIX_DC & VI_BDMS
    {
        VERBOSE(MATRIX.Connect(pins, dcPins, false));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_ON, MATRIX.GetConnectState(dcPins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);

        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);

        VERBOSE(VI.Disconnect(pins));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    //  MATRIX_DC & VI_TRANSIENT
    {
        VERBOSE(MATRIX.Connect(pins, dcPins, false));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_ON, MATRIX.GetConnectState(dcPins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);

        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 1, 2));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC | SW_DUT_CONNECT_VI_TRANSIENT);

        VERBOSE(VI.DisableTransientDetect(pins));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);

        VERBOSE(MATRIX.Disconnect(dcPins));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));
    }

    //  MATRIX_DC & VI_DISCHARGE
    {
        VERBOSE(MATRIX.Connect(pins, dcPins, false));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_ON, MATRIX.GetConnectState(dcPins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);

        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_DISCHARGE));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        VERBOSE_CHECK(checkEqual(dcPins, CONNECT_OFF, MATRIX.GetConnectState(dcPins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_DISCHARGE);

        VERBOSE(VI.Disconnect(pins));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    ///////////////////////////////////////////////////////////////////////////
    // VI_BDMS &  TMU
    {

        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);

        VERBOSE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));
        if (DO_CHECK) VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_TMU_WFMS);

        VERBOSE(TMU.Disconnect(pins));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // VI_BDMS, LIN_DCL
    {
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));

        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);

        double R = 1000;
        double C = 1e-9;
        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        if (DO_CHECK) VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_LIN);

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // VI_BDMS, CAN_DCL
    {
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);

        double R = 60;
        double C = 100e-12;
        VERBOSE(DIGITAL.SetRlv(pins, R));
        VERBOSE(DIGITAL.SetClv(pins, C));
        VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD));
        VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
        VERBOSE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        if (DO_CHECK) VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_DIGITAL_CAN);

        VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // VI_BDMS, MATRIX_DIGITAL
    {
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
        VERBOSE(MATRIX.Connect(pins, digitalPins, false));
        if (DO_CHECK) VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);
        VERBOSE(VI.Disconnect(pins, true));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DIGITAL);
        VERBOSE(VI.Disconnect(pins, false));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // VI_BDMS, MATRIX_DC
    {
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);
        VERBOSE(MATRIX.Connect(pins, dcPins, false));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, MATRIX.GetConnectState(pins, dcPins)));
        if (DO_CHECK) VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);

        VERBOSE(VI.Disconnect(pins, true));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_MATRIX_DC);
        VERBOSE(VI.Disconnect(pins, false));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, MATRIX.GetConnectState(pins, dcPins)));
    }

    // VI_BDMS &  VI_BDMS
    {
        /* Intentionally left blank */
    }

    // VI_BDMS, VI_TRANSIENT
    {
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);

        VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 1, 2));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS | SW_DUT_CONNECT_VI_TRANSIENT);

        VERBOSE(VI.DisableTransientDetect(pins));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);

        VERBOSE(VI.Disconnect(pins));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    // VI_BDMS &  VI_DISCHARGE
    {
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_BDMS);

        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_DISCHARGE));
        VERBOSE_CHECK(checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, SW_DUT_CONNECT_VI_DISCHARGE);

        VERBOSE(VI.Disconnect(pins));
        if (DO_CHECK) CHECK_REGISTER(pins, SW_DUT_CONNECT, allSubSystems, 0, 0);
    }

    RunTime.SetActiveSites(savedSites);
}

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(DigitalPassThroughtTest)
{
    PrintTestName();

    PinML pins = "P04+P05+P06+P07";
    PinML matrixPins = "P04_DIG+P05_DIG+P06_DIG+P07_DIG";

    PinML measPins = "B04+B05+B06+B07";
    PinML forcePins = "B04_DIG+B05_DIG+B06_DIG+B07_DIG";

    int numPins = pins.GetNumPins();

    VERBOSE(DIGITAL.Disconnect(forcePins + measPins, DIGITAL_DCL_TO_DUT));
    VERBOSE(VI.Initialize(forcePins + measPins));
    VERBOSE(VI.Connect(forcePins + measPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(MATRIX.Connect(pins, matrixPins, false));

    FloatM1D measureV;
    VI.ForceI(measPins, 0);
    TIME.Wait(0.01);

    VERBOSE(DIGITAL.SetRlv(pins, 60));
    VERBOSE(DIGITAL.SetClv(pins, 100e-12));
    VERBOSE(DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON));
    VERBOSE(DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF));
    VERBOSE(DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT));

    FloatM1D forceV = makeM1D<FloatM1D, double>(numPins, (vector<double> ) { 0.3, 0.7, 1.0, 1.4, 1.7, 2.0, 2.4, 2.7 });

    VERBOSE(VI.ForceV(forcePins, forceV));
    TIME.Wait(0.01);
    VERBOSE(VI.MeasureVAverage(measPins, measureV, forceV));
    VERBOSE_CHECK(checkClose(measPins, forceV, measureV, 2e-2));
    BREAKPOINT("AfterTest", 1);

    VERBOSE(VI.Disconnect(forcePins + measPins, VI_TO_DUT));
    VERBOSE(MATRIX.Disconnect(matrixPins, false));
    VERBOSE(DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT));
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
FloatM1D activeLoad(PinML pins)
{
    int numPins = pins.GetNumPins();
    FloatM1D result(numPins, 0);

    static map<int, double> activeLoads =  //
            {
                    { 0, /*  */3.9e3 },
                    { 1, /*  */8.2e3 },
                    { 2, /*  */3.9e3 },
                    { 3, /*  */8.2e3 },
                    { 4, /* */12.0e3 },
                    { 5, /* */15.0e3 },
                    { 6, /* */12.0e3 },
                    { 7, /* */15.0e3 },
                    { 32, /* */8.2e3 },
                    { 36, /**/15.0e3 }
            };

    for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            int channel = UTL_GetInternalPinML(pins).GetPinRec(siteNo, pinNo).GetBoardChannel();
            result[siteNo][pinNo] = activeLoads[channel];
        }
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(DcPassThroughtTest)
{
    PrintTestName();

    PinML pins = "P00+P01";
    PinML matrixPins = "P00_DC+P01_DC";
    PinML viPins = "B00_DC+B01_DC";

    int numPins = viPins.GetNumPins();

    if (viPins.GetBasicTypes() == PINTYPE_DIGITAL_PIN)
    {
        VERBOSE(DIGITAL.Disconnect(viPins, DIGITAL_DCL_TO_DUT));
    }

    VERBOSE(VI.Initialize(viPins));
    VERBOSE(VI.Connect(viPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(MATRIX.Connect(pins, matrixPins, false));

    FloatM1D V = makeM1D<FloatM1D, double>(numPins, (vector<double> ) { 4.0, 4.5, 5.0 });
    FloatM1D R = activeLoad(pins);
    FloatM1D Iexp = V / R;
    FloatM1D Imeas;

    VERBOSE(VI.SetMeasureIRange(viPins, Iexp));
    VERBOSE(VI.SetClampsI(viPins, 0.003));
    VERBOSE(VI.ForceV(viPins, V));
    VERBOSE(VI.Gate(viPins, VI_GATE_ON));

    TIME.Wait(0.1);
    VERBOSE(VI.SetMeasureSamples(viPins, 1000));
    VERBOSE(VI.MeasureIAverage(viPins, Imeas, Iexp));
    VERBOSE_CHECK(checkClose(viPins, R, V / Imeas, R * 0.20));
    BREAKPOINT("AfterTest", 1);

    VERBOSE(VI.Disconnect(viPins, VI_TO_DUT));
    VERBOSE(MATRIX.Disconnect(matrixPins, false));
}
#endif

