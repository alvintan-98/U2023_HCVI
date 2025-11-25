#include <vector>
#include <limits>
#include <tuple>
#include <string.h>
#include <string>

#include "Unison.h"
#include "unit_test/LtxUtso.h"
#include "unit_test/UnitTestDebug.h"
#include "dev/UTLViSupport.h"
#include "dev/UTLDeviceSetupSupport.h"
#include "UNO_DeviceSetupEnums.h"

using namespace LTXC;
using namespace UT_DEBUG;
using namespace UTL;
using namespace std;

template<class T>
bool checkEqual(PinML pins, T expected, EnumM1D<T> (*fn)(const PinML&))
{
    return checkEqual(pins, expected, fn(pins));
}

bool checkClose(PinML pins, double expected, FloatM1D (*fn)(const PinML&), double t)
{
    return checkClose(pins, expected, fn(pins), t);
}

#define _dout  if (verboseLevel()>=2) cout

// ---------------------------------------------------------------------------
// This routine will find the specified PropertyManager and then check if it has SelfSufficient
// physical drivers connected to it. If not, the routine will return a NULL pointer.
UTL_PROPERTY_MANAGER* UTL_GetSelfSufficientPropertyManager(const char *generic_driver_name, UTL_DRIVER::UTL_DRIVER_MODEL model)
{
    if (generic_driver_name != NULL)
    {
        static UTL_DRIVER_MANAGER *DM = NULL;
        if (DM == NULL)
            DM = UTL_DRIVER_MANAGER::GetDriverManager();
        if (DM != NULL)
        {
            UTL_PROPERTY_MANAGER *PM = DM->GetPropertyManager(generic_driver_name);
            if (PM != NULL)
            {                                   // check that there are valid self sufficient physical drivers
                int ndrivers = DM->GetDriversNum();
                for (int ii = 0; ii < ndrivers; ii++)
                {
                    UTL_DRIVER *drv = DM->GetDriver(ii);
                    if ((drv != NULL) && ((drv->GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL) ||
                            (drv->GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)))
                    {
                        const char *drv_gen = drv->GetGenericName();
                        if ((drv_gen != NULL) && (strcmp(drv_gen, generic_driver_name) == 0))
                        {
                            if (drv->ModelSupported(model))
                                return PM;
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

// ---------------------------------------------------------------------------
bool DisableModelDriverCalls = false;

void UTLGenerateViDeviceSetupEvent(const PinML &pins, UTL_DeviceSetupStruct &deviceSetup, const UTL_DeviceSetupTaskAction &newAction)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;                         // previously did not find drivers installed as needed
    if (PMan == NULL)
    {
        PMan = UTL_GetSelfSufficientPropertyManager(VI_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
        if (PMan == NULL)
        {
            DoNotExecute = true;
            return;
        }    // if (PMan == NULL)
    }    // if ( PMan == NULL )
    if (DisableModelDriverCalls)
        return;
    deviceSetup.Action = newAction;
    PMan->WriteProperty(VI_PR_DEVICE_SETUP, pins, deviceSetup);
}

typedef vector<UTL_DeviceSetupTask> Tasks;

UTL_DeviceSetupStruct Setup(PinML pins, int uId, Tasks tasks)
{
    UTL_DeviceSetupStruct setup;
    setup.UniqueID = uId;
    setup.Action = UTL_DeviceSetupTaskAction::PREP;
    setup.GlobalTransactionCount = 1;
    setup.Tasks = tasks;

    UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
    UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    return (setup);
}

#define  DEVICE_SETUP(pins,tasks) Setup(pins,__LINE__,tasks)

void SetViState(const PinML &pins, VI_GATE_STATE gate, VI_CONNECT_PATH path, VI_CONNECT_MODE mode, VI_FORCE_TYPE forceType, double forceValue, double forceRange, double clampMax, double clampMin)
{
    VI.Initialize(pins);
    VI.Connect(pins, path, mode);
    VI.Gate(pins, gate);
    VI.Force(pins, forceType, forceValue, forceRange, clampMax, clampMin);
    TIME.Wait(0.0);    // flush the system queue delay
}

typedef tuple<int, VI_GATE_STATE, VI_CONNECT_PATH, VI_CONNECT_MODE, VI_FORCE_TYPE, double, double, double, double> VIState;
typedef vector<VIState> VIStates;

void SetViState(PinML &pins, VIState viState)
{
//@formatter:off
    static std::map<std::tuple<VI_GATE_STATE, VI_CONNECT_PATH, VI_CONNECT_MODE, VI_FORCE_TYPE>, string> viStates =
    {
        { make_tuple(VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V), "1 L" },
        { make_tuple(VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I), "2 L" },
        { make_tuple(VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V), "3 L" },
        { make_tuple(VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I), "4 L" },
        { make_tuple(VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V), "5 L" },
        { make_tuple(VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I), "6 L" },
        { make_tuple(VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V), "7 L" },
        { make_tuple(VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I), "8 L" },

        { make_tuple(VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V), "1 R" },
        { make_tuple(VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I), "2 R" },
        { make_tuple(VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V), "3 R" },
        { make_tuple(VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I), "4 R" },
        { make_tuple(VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V), "5 R" },
        { make_tuple(VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I), "6 R" },
        { make_tuple(VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V), "7 R" },
        { make_tuple(VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I), "8 R" },
    };
//@formatter:on
    ostringstream s;
    s << __FILE__ << ":" << get<0>(viState) << ": " << "info: " << "VI STATE (";
    s << viStates[make_tuple(get<1>(viState), get<2>(viState), get<3>(viState), get<4>(viState))] << "";
    s << ") ";
    s << std::left;
    s << "| " << setw(16) << strstr(VIGateStateS(get<1>(viState)).GetText(), "::") + 2 << setw(0);
    s << "| " << setw(16) << strstr(VIConnectPathS(get<2>(viState)).GetText(), "::") + 2 << setw(0);
    s << "| " << setw(15) << strstr(VIConnectModeS(get<3>(viState)).GetText(), "::") + 2 << setw(0);
    s << "| " << setw(10) << strstr(VIForceTypeS(get<4>(viState)).GetText(), "::") + 2 << setw(0);
    s << " |";
    s << std::right;
    s << std::fixed << std::setprecision(5);
    s << "  " << "Force = " << setw(8) << get<5>(viState);
    s << ", " << "Range = " << setw(8) << get<6>(viState);
    s << ", " << "Clamps = (" << setw(8) << get<7>(viState) << setw(0) << ", " << setw(8) << get<8>(viState) << ")";
    _dout << s.str() << endl;

    SetViState(pins, get<1>(viState), get<2>(viState), get<3>(viState), get<4>(viState), get<5>(viState), get<6>(viState), get<7>(viState), get<8>(viState));
}

const DSSupplyConnectModeM modeLocal(DS_SupplyConnectMode::Local);
const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);

constexpr double vTolerance = 1e-6;
constexpr double iTolerance = 1e-6;


#if 1
TEST(NegativeSetVoltageTransitionTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4");
    PinML pins = p1 + p2 + p3 + p4;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    //  Test 1
    if (1)
    {
       PinML pins = p2; // PinType constraints are not defined

       // States that require defininition of PinType constraints (VI_DISCONNECTED or VI_FORCE_I)
       VIStates viStates =
       {
//@formatter:off
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//@formatter:on
       };

       for (const auto & viState:viStates )
       {
           SetViState(pins, viState);

           // no Min/MaxAllowed is given
           NEGATIVE(DEVICE_SETUP(pins, Tasks(
           {
               { UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
               { UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(0.1)},
               { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(1.5)},
           })));

           // no MaxExpected is given
           NEGATIVE(DEVICE_SETUP(pins, Tasks(
           {
               { UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
               { UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(0.1)},
               { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(0.2)},
               { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(-0.1)},
           })));
       }
    }
}
#endif

///////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetVoltageTransitionTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4");
    PinML pins = p1 + p2 + p3 + p4;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    // Test 1
    if (1)
    {
        PinML pins = p1; //PinType constraints are defined

        // States that require defininition of PinType constraints (VI_DISCONNECTED or VI_FORCE_I)
        VIStates viStates =
        {
//@formatter:off
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//@formatter:on
        };

        for (const auto & viState:viStates )
        {
            SetViState(pins, viState);

            // neither Min/MaxAllowed or MaxExpected is given
            DEVICE_SETUP(pins, Tasks(
            {
                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(0.1)},
            }));

            // values of range and clamps must be taken from  PinType constraints
            // p1 - constraints are defined as
            //   Min {
            //       PinCurrent = __Expression { __String = "-0.128A"; }
            //       PinVoltage = __Expression { __String = "-6V"; }
            //   }
            //   Max {
            //       PinCurrent = __Expression { __String = "0.128A"; }
            //       PinVoltage = __Expression { __String = "6V"; }
            //   }

            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +0.1, VI.GetForceV , vTolerance);
            VERBOSE_CHECK_CLOSE(pins, +7.0 , VI.GetForceVRange, vTolerance);
            VERBOSE_CHECK_CLOSE(pins, +0.128 , VI.GetClampImax , iTolerance);
            VERBOSE_CHECK_CLOSE(pins, -0.128, VI.GetClampImin , iTolerance);
        }
    }

    ///////////////////////////////////////////////////////////////////////
    //  Test 2
    if (1)
    {
        PinML pins = p1+p2;

        // States that do not require defininition of PinType constraints (VI_CONNECTED, VI_FORCE_V)
        VIStates viStates =
        {
//@formatter:off
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V,  0.0, 2.0, +0.2, -0.1),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V,  0.0, 2.0, +0.2, -0.1),
//@formatter:on
        };

        for (const auto & viState:viStates )
        {
            SetViState(pins, viState);

            // neither Min/MaxAllowed or MaxExpected is given
            DEVICE_SETUP(pins, Tasks(
            {
                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(0.1)},
            }));

            // Values of range and clamps must not be changed
            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +0.1, VI.GetForceV , vTolerance);
            VERBOSE_CHECK_CLOSE(pins, +3.6, VI.GetForceVRange, vTolerance);
            VERBOSE_CHECK_CLOSE(pins, +0.2, VI.GetClampImax , iTolerance);
            VERBOSE_CHECK_CLOSE(pins, -0.1, VI.GetClampImin , iTolerance);
        }
    }

    ///////////////////////////////////////////////////////////////////////
    //  Test 3
    if (1)
    {
        PinML pins = p1+p2;

        // All states
        VIStates viStates =
        {
//@formatter:off
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//@formatter:on
        };

        for (const auto & viState:viStates )
        {
            SetViState(pins, viState);

            // Min/MaxAllowed and MaxExpected are given
            DEVICE_SETUP(pins, Tasks(
            {
                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(0.1)},
                {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(1.5)},
                {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(0.2)},
                {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(-0.2)}
            }));

            // Values of range and clamps must be changed according to the device setup
            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +0.1, VI.GetForceV , vTolerance);
            VERBOSE_CHECK_CLOSE(pins, +1.8, VI.GetForceVRange, vTolerance);
            VERBOSE_CHECK_CLOSE(pins, +0.2, VI.GetClampImax , iTolerance);
            VERBOSE_CHECK_CLOSE(pins, -0.2, VI.GetClampImin , iTolerance);
        }

       for (const auto & viState:viStates )
       {
           SetViState(pins, viState);

           // MaxAllowed and MaxExpected are given but MinAllowed is not. MinAllowed defaults to -MaxAllowed.
           DEVICE_SETUP(pins, Tasks(
           {
               {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
               {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(0.1)},
               {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(1.5)},
               {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(0.1)},
             //  {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(-0.2)}
           }));

           // Values of range and clamps must be changed according to the device setup
           VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
           VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectMode);
           VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
           VERBOSE_CHECK_CLOSE(pins, +0.1, VI.GetForceV , vTolerance);
           VERBOSE_CHECK_CLOSE(pins, +1.8, VI.GetForceVRange, vTolerance);
           VERBOSE_CHECK_CLOSE(pins, +0.1, VI.GetClampImax , iTolerance);
           VERBOSE_CHECK_CLOSE(pins, -0.1, VI.GetClampImin , iTolerance);
       }

       for (const auto & viState:viStates )
       {
           SetViState(pins, viState);

           // MinAllowed and MaxExpected are given but MaxAllowed is not. MaxAllowed defaults to -MinAllowed.
           DEVICE_SETUP(pins, Tasks(
           {
               {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
               {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(0.1)},
               {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(1.5)},
             //  {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(0.1)},
               {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(-0.15)}
           }));

           // Values of range and clamps must be changed according to the device setup
           VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
           VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectMode);
           VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
           VERBOSE_CHECK_CLOSE(pins, +0.1, VI.GetForceV , vTolerance);
           VERBOSE_CHECK_CLOSE(pins, +1.8, VI.GetForceVRange, vTolerance);
           VERBOSE_CHECK_CLOSE(pins, +0.15, VI.GetClampImax , iTolerance);
           VERBOSE_CHECK_CLOSE(pins, -0.15, VI.GetClampImin , iTolerance);
       }
    }
}
#endif

#if 1
TEST(NegativeSetCurrentTransitionTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4");
    PinML pins = p1 + p2 + p3 + p4;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    // Test 1
    if (1)
    {
       PinML pins = p2; //PinType constraints are not defined;

       // States that require defininition of PinType constraints (VI_DISCONNECTED or VI_FORCE_I)
       VIStates viStates =
       {
//@formatter:off
          make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
          make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
          make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
          make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
          make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
          make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
          make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//          make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

          make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
          make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
          make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
          make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
          make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
          make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
          make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//          make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//@formatter:on
       };

       for (const auto & viState:viStates )
       {
           SetViState(pins, viState);

           // no Min/MaxAllowed is given
           NEGATIVE(DEVICE_SETUP(pins, Tasks(
           {
               { UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
               { UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(0.1)},
               { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(0.1)},
           })));

           // no MaxExpected is given
           NEGATIVE(DEVICE_SETUP(pins, Tasks(
           {
               {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
               {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(0.1)},
               {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM(+1.0)},
               {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-1.0)},
           })));
       }
    }
}
#endif

///////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetCurrentTransitionTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4");
    PinML pins = p1 + p2 + p3 + p4;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    // Test 1
    if (1)
    {
        PinML pins = p1;//PinType constraints are defined

        // States that require defininition of PinType constraints (VI_DISCONNECTED or VI_FORCE_V)
        VIStates viStates =
        {
//@formatter:off
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//@formatter:on
        };

        for (const auto & viState:viStates )
        {
            SetViState(pins, viState);

            // neither Min/MaxAllowed or MaxExpected is given
            DEVICE_SETUP(pins, Tasks(
            {
                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
                {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(0.1)},
            }));

            // values of range and clamps must be taken from  PinType constraints
            // p1 - constraints are defined as
            //   Min {
            //       PinCurrent = __Expression { __String = "-0.128A"; }
            //       PinVoltage = __Expression { __String = "-6V"; }
            //   }
            //   Max {
            //       PinCurrent = __Expression { __String = "0.128A"; }
            //       PinVoltage = __Expression { __String = "6V"; }
            //   }

            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +0.1, VI.GetForceI , iTolerance);
            VERBOSE_CHECK_CLOSE(pins, +0.128, VI.GetForceIRange, iTolerance);
            VERBOSE_CHECK_CLOSE(pins, +6.0, VI.GetClampVmax , vTolerance);
            VERBOSE_CHECK_CLOSE(pins, -6.0, VI.GetClampVmin , vTolerance);
        }
    }

    ///////////////////////////////////////////////////////////////////////
    // Test 2
    if (1)
    {
        PinML pins = p1+p2;

        // States that do not require defininition of PinType constraints (VI_CONNECTED, VI_FORCE_I)
        VIStates viStates =
        {
//@formatter:off
           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.2, +0.3, -0.3),
           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.2, +0.3, -0.3),
//@formatter:on
        };

        for (const auto & viState:viStates )
        {
            SetViState(pins, viState);

            // neither Min/MaxAllowed or MaxExpected is given
            DEVICE_SETUP(pins, Tasks(
            {
                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
                {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(0.1)},
            }));

            // Values of range and clamps must not be changed
            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +0.1, VI.GetForceI, iTolerance);
            VERBOSE_CHECK_CLOSE(pins, +0.256, VI.GetForceIRange, iTolerance);
            VERBOSE_CHECK_CLOSE(pins, +0.3, VI.GetClampVmax, vTolerance);
            VERBOSE_CHECK_CLOSE(pins, -0.3, VI.GetClampVmin, vTolerance);
        }
    }

    ///////////////////////////////////////////////////////////////////////
    // Test 3
    if (1)
    {
        PinML pins = p1+p2;

        // All states
        VIStates viStates =
        {
//@formatter:off
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//@formatter:on
        };

        for (const auto & viState:viStates)
        {
            SetViState(pins, viState);

            // Min/MaxAllowed and MaxExpected are given
            DEVICE_SETUP(pins, Tasks(
            {
                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
                {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(0.01)},
                {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(0.03)},
                {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM( 5.0)},
                {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-6.0)}
            }));

            // Values of range and clamps must be changed according to the device setup
            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +0.01, VI.GetForceI , iTolerance);
            VERBOSE_CHECK_CLOSE(pins, +0.128, VI.GetForceIRange, iTolerance);
            VERBOSE_CHECK_CLOSE(pins, +5.00, VI.GetClampVmax , vTolerance);
            VERBOSE_CHECK_CLOSE(pins, -6.00, VI.GetClampVmin , vTolerance);
        }

        for (const auto & viState:viStates)
        {
            SetViState(pins, viState);

            // MaxAllowed and MaxExpected are given but MinAllowed is not. MinAllowed defaults to -MaxAllowed.
            DEVICE_SETUP(pins, Tasks(
            {
                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
                {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(0.01)},
                {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(0.03)},
                {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM( 5.0)},
              //  {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-6.0)}
            }));

            // Values of range and clamps must be changed according to the device setup
            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +0.01, VI.GetForceI , iTolerance);
            VERBOSE_CHECK_CLOSE(pins, +0.128, VI.GetForceIRange, iTolerance);
            VERBOSE_CHECK_CLOSE(pins, +5.00, VI.GetClampVmax , vTolerance);
            VERBOSE_CHECK_CLOSE(pins, -5.00, VI.GetClampVmin , vTolerance);
        }

        for (const auto & viState:viStates)
        {
            SetViState(pins, viState);

            // MinAllowed and MaxExpected are given but MaxAllowed is not. MaxAllowed defaults to -MinAllowed.
            DEVICE_SETUP(pins, Tasks(
            {
                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote},
                {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(0.01)},
                {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(0.03)},
                //{   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM( 5.0)},
                {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-6.0)}
            }));

            // Values of range and clamps must be changed according to the device setup
            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +0.01, VI.GetForceI , iTolerance);
            VERBOSE_CHECK_CLOSE(pins, +0.128, VI.GetForceIRange, iTolerance);
            VERBOSE_CHECK_CLOSE(pins, +6.00, VI.GetClampVmax , vTolerance);
            VERBOSE_CHECK_CLOSE(pins, -6.00, VI.GetClampVmin , vTolerance);
        }

    }
}
#endif

#if 1
// The test checks  implemantation of UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK and  UTL_VI_RESTORE_SAVED_STATE_TASK tasks of  VI_PR_CONNECT_SETUP property
// The UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task is supposed to connect dsiconnected pins in VI_MODE_VM
// The UTL_VI_RESTORE_SAVED_STATE_TASK is supposed to dsiconnected pins that have been connected in VI_MODE_VM mode by UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK task.
TEST(VmModeTest)
{
    PrintTestName();
    
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4");
    PinML pg1 = p1 + p2;
    PinML pg2 = p3 + p4;
    PinML pins = pg1 + pg2;

    VI.Initialize(pins);
    VI.Disconnect(pins);
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL );
    VERBOSE_CHECK_EQUAL(pg1, VI_TO_DUT, VI.GetConnectPath);
    VERBOSE_CHECK_EQUAL(pg2, VI_DISCONNECTED, VI.GetConnectPath);

    UTL_PROPERTY_MANAGER *pm = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");

    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT(UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK, UTL_VOID, UTL_VOID));

    VERBOSE_CHECK_EQUAL(pg1, VI_TO_DUT, VI.GetConnectPath);
    VERBOSE_CHECK_EQUAL(pg2, VI_TO_DUT, VI.GetConnectPath);
    VERBOSE_CHECK_EQUAL(pg1, VI_MODE_LOCAL, VI.GetConnectMode);
    VERBOSE_CHECK_EQUAL(pg2, VI_MODE_VM, VI.GetConnectMode);

    pm->WriteProperty(VI_PR_SURETEST_SUPPORT, pins, UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK));

    VERBOSE_CHECK_EQUAL(pg1, VI_TO_DUT, VI.GetConnectPath);
    VERBOSE_CHECK_EQUAL(pg2, VI_DISCONNECTED, VI.GetConnectPath);

    VI.Disconnect(pins);
}
#endif
