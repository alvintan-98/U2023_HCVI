#include <sys/utsname.h>

#include <vector>
#include <map>
#include <limits>
#include <tuple>
#include <string.h>
#include <string>

#include "Unison.h"
#include "unit_test/LtxUtso.h"
#include "unit_test/UnitTestDebug.h"
#include "dev/UTLViSupport.h"

using namespace LTXC;
using namespace UTL;
using namespace std;
using namespace UT_DEBUG;

///////////////////////////////////////////////////////////////////////
//
template<class T>
bool checkEqual(PinML pins, T expected, EnumM1D<T> (*fn)(const PinML&))
{
    return checkEqual(pins, expected, fn(pins));
}

///////////////////////////////////////////////////////////////////////
//
bool checkClose(PinML pins, double expected, FloatM1D (*fn)(const PinML&), double t)
{
    return checkClose(pins, expected, fn(pins), t);
}

////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it selects appropriate adapter board, checks if appropriate load board installed, and prints some useful information
// Depending on auto selection of adapter board and loadboad presence some of test may be skipped
TEST(Init)
{
    static int loopNo = 1;

    PrintTestName();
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

    
        BoardInfoStruct boardInfoStruct = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
  
        printf("Load Board : %04d-%02d %02d %2s %-30s\n", (int) boardInfoStruct.Prefix, (int) boardInfoStruct.PartNumber, (int) boardInfoStruct.Variation, (const char*) boardInfoStruct.Revision, "");  //(const char*) boardInfoStruct.PartName);
        
        if (isTester())
        {
            if (boolVar("LoadBoardCheck", false))  CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6433, 0, 100))); // HDVI ODD_EVEN_Fixture
        }
    }

    loopNo++;
}


///////////////////////////////////////////////////////////////////////////////
//
FloatM1D force(const PinML &pinML)
{
    static vector<double> forceVal =
    {
            0.10_V,  0.11_V, 0.12_V, 0.13_V, 0.14_V, 0.15_V, 0.16_V, 0.17_V,  // 0
            0.20_V,  0.21_V, 0.22_V, 0.23_V, 0.24_V, 0.25_V, 0.26_V, 0.27_V,  // 8
    };

    
    utl_IPinML   pins = UTL_GetInternalPinML(pinML);
    utl_IPinMLIter pinIter;

    FloatM1D voltage(pins.GetNumPins(), NAN);
    utl_IRWFloatM1DIter voltageIter(voltage, pinIter);

    for (pinIter = pins.Begin() ;!pinIter.End(); ++pinIter)
    {
        *voltageIter = forceVal[pinIter->GetBoardChannel()];
    }
    return voltage;
}


#if 1
///////////////////////////////////////////////////////////////////////////////
// The test checks  implementation of UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK and  UTL_VI_RESTORE_SAVED_STATE_TASK tasks of  VI_PR_CONNECT_SETUP property
// The UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task is supposed to connect disconnected pins in VI_MODE_VM
// The UTL_VI_RESTORE_SAVED_STATE_TASK is supposed to disconnected pins that have been connected in VI_MODE_VM mode by UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task.
TEST(VmModeTest)
{
    PrintTestName();

    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"),p5("p5"), p6("p6"), p7("p7"), p8("p8");
    
    PinML measPins  = p2 + p4 + p6 + p8;
    PinML forcePins = p1 + p3 + p5 + p7;
    PinML pins      = measPins + forcePins;
    
    FloatM1D refMeasure(forcePins.GetNumPins(), NAN);
    FloatM1D measure1(forcePins.GetNumPins(), NAN);
    FloatM1D measure2(measPins.GetNumPins(), NAN);
    
    VI.Initialize(pins);
    VI.SetInvalidMeasureValue (pins, NAN);
    
    VI.Connect(forcePins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.ForceV(forcePins, force(forcePins));
    VI.Gate(forcePins, VI_GATE_ON);
    
    VI.SetMeasureVRange(pins, 1.8_V);
    VI.SetSamplesAverageCount(pins, 100);
    VI.SetMeasureSamples(pins, 100);
    VI.MeasureVAverage(forcePins, refMeasure, force(forcePins));
    VERBOSE_CHECK_CLOSE(forcePins, force(forcePins), refMeasure, 2e-1);

    
    VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM );
    
    VERBOSE_CHECK_EQUAL(forcePins, VI_TO_DUT, VI.GetConnectPath);
    VI.SetMeasureVRange(measPins, 1.8_V);
    VI.SetSamplesAverageCount(measPins, 100);
    VI.SetMeasureSamples(measPins, 100);
    VI.MeasureVAverage(measPins, measure1, force(forcePins));
    VERBOSE_CHECK_CLOSE(measPins, force(forcePins), measure1, 2e-1);
    
    VI.Disconnect(measPins);
    VERBOSE_CHECK_EQUAL(measPins, VI_DISCONNECTED, VI.GetConnectPath);
    
    UTL_PROPERTY_MANAGER *pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");

    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT(UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, UTL_VOID, UTL_VOID));

    VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
    VERBOSE_CHECK_EQUAL(forcePins, VI_MODE_LOCAL, VI.GetConnectMode);
    VERBOSE_CHECK_EQUAL(measPins, VI_MODE_VM, VI.GetConnectMode);
    
    VI.SetMeasureVRange(measPins, 1.8_V);
    VI.SetSamplesAverageCount(measPins, 100);
    VI.SetMeasureSamples(measPins, 100);
    VI.MeasureVAverage(measPins, measure2, force(forcePins));
    VERBOSE_CHECK_CLOSE(measPins, measure1, measure2, 1e-3);
    
    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));
    
    VERBOSE_CHECK_EQUAL(forcePins, VI_TO_DUT, VI.GetConnectPath);
    VERBOSE_CHECK_EQUAL(measPins, VI_DISCONNECTED, VI.GetConnectPath);
    VI.Disconnect(forcePins);
    VERBOSE_CHECK_EQUAL(forcePins, VI_DISCONNECTED, VI.GetConnectPath);
}
#endif
