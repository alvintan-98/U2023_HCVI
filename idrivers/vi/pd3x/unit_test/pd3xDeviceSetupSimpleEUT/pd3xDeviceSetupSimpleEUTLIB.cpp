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
#include "dev/UTLDeviceSetupSupport.h"
#include "UNO_DeviceSetupEnums.h"

#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"

using namespace LTXC;
using namespace UTL;
using namespace std;
using namespace UT_DEBUG;

using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

///////////////////////////////////////////////////////////////////////
//
#ifndef DOUT
#define DOUT_1(v1) \
            do \
            { \
                cout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = " << v1 << endl; \
            } while (0)

#define DOUT_2(v1,v2) \
            do \
            { \
               cout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = "<< v1 <<", "<< #v2<<" = "<< v2<< endl; \
            } while (0)

#define DOUT_3(v1,v2,v3) \
            do \
            { \
               cout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<< endl; \
            } while (0)

#define DOUT_4(v1,v2,v3,v4) \
            do \
            { \
               cout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<< endl; \
            } while (0)

#define DOUT_5(v1,v2,v3,v4,v5) \
            do \
            { \
               cout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<<", "<< #v5 <<" = "<< v5<< endl; \
            } while (0)

#define DOUT_6(v1,v2,v3,v4,v5,v6) \
            do \
            { \
               cout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<<", "<< #v5 <<" = "<< v5<<", "<<  #v6 <<" = "<< v6 << endl; \
            } while (0)

#define DOUT_(_1, _2, _3, _4, _5, _6, N, ...) N
#define DOUT(...) DOUT_(__VA_ARGS__,DOUT_6,DOUT_5,DOUT_4,DOUT_3,DOUT_2,DOUT_1)(__VA_ARGS__)
#endif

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

#define _dout  if (verboseLevel()>=2) cout


///////////////////////////////////////////////////////////////////////
//
inline unsigned int convertDouble2Int(double val, double lsb, unsigned int usedBits)
{
    unsigned int hwVal(round(fabs(val) / lsb));
    if (val < 0)
        hwVal = ~hwVal + 1;
    hwVal &= usedBits;
    return hwVal;
}

///////////////////////////////////////////////////////////////////////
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

///////////////////////////////////////////////////////////////////////
//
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

    deviceSetup.Action = newAction;
    PMan->WriteProperty(VI_PR_DEVICE_SETUP, pins, deviceSetup);
}

///////////////////////////////////////////////////////////////////////
//
typedef vector<UTL_DeviceSetupTask> Tasks;

map <int, tuple<int, double, double>> timing;

UTL_DeviceSetupStruct Setup(PinML pins, int uId, Tasks tasks)
{
    UTL_DeviceSetupStruct setup;
    setup.UniqueID = uId;
    setup.Action = UTL_DeviceSetupTaskAction::PREP;
    setup.GlobalTransactionCount = 1;
    setup.Tasks = tasks;
    TIME.StartTimer();
    UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
    double prepTime = TIME.StopTimer();
    TIME.StartTimer();
    UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
    double execTime = TIME.StopTimer();
    UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::CLEAR);

    if (boolVar("EnableProfiling", true))
    {
        get<0>(timing[uId]) += 1;
        get<1>(timing[uId]) += prepTime;
        get<2>(timing[uId]) += execTime;
    }
    return (setup);
}

#define  DEVICE_SETUP(pins,tasks) Setup(pins,__LINE__,tasks)

///////////////////////////////////////////////////////////////////////
//
void SetViState(const PinML &pins, VI_GATE_STATE gate, VI_CONNECT_PATH path, VI_CONNECT_MODE mode, VI_FORCE_TYPE forceType, double forceValue, double forceRange, double clampMax, double clampMin)
{
    VI.Initialize(pins);
    if (path == VI_TO_DUT) VI.Connect(pins, path, mode);
    else VI.Disconnect(pins);
    VI.Gate(pins, gate);
    VI.Force(pins, forceType, forceValue, forceRange, clampMax, clampMin);
    TIME.Wait(0.0);    // flush the system queue delay
}
///////////////////////////////////////////////////////////////////////
//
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

///////////////////////////////////////////////////////////////////////
//
const DSSupplyConnectModeM modeLocal(DS_SupplyConnectMode::Local);
const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);

#if 1
///////////////////////////////////////////////////////////////////////
//
TEST(NegativeSetVoltageTransitionTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8");
    PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    //  Test 1
    if (1)
    {

        PinML pins = p2+p3+p6+p7; // PinType constraints for Voltage are not defined

        // States that require defininition of PinType constraints (VI_DISCONNECTED or VI_FORCE_I)
        VIStates viStates =
        {
//@formatter:off
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//             make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

//@formatter:on
       };

       for (const auto& viState : viStates )
       {
           SetViState(pins, viState);

           pins = p2 + p3 + p6 + p7;
           // no Min/MaxAllowed is given
           NEGATIVE(DEVICE_SETUP(pins, Tasks(
           {
               {   UTL_DeviceSetupTaskEnum::SupplyConnectMode,  pins, modeRemote },
               {   UTL_DeviceSetupTaskEnum::SetVoltage,         pins, FloatM(2_V)},
               {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(3.0_V)},
//               {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  pins, FloatM(2.0_mA)},
//               {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  pins, FloatM(1.5_mA)},
           })));

           pins = p4+p8;
           // no MaxExpected is given
           NEGATIVE(DEVICE_SETUP(pins, Tasks(
           {
               {   UTL_DeviceSetupTaskEnum::SupplyConnectMode,  pins, modeRemote},
               {   UTL_DeviceSetupTaskEnum::SetVoltage,         pins, FloatM(2_V)},
//               {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(3.0_V)},
               {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  pins, FloatM(2.0_mA)},
               {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  pins, FloatM(1.5_mA)},
           })));
       }
    }
}
#endif

#if 1
///////////////////////////////////////////////////////////////////////
//
TEST(NegativeSetCurrentTransitionTest)
{
    PrintTestName();
   PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8");
   PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
   VI.Initialize(pins);

   ///////////////////////////////////////////////////////////////////////
   //  Test 1
   if (1)
   {

       PinML pins = p2+p3+p6+p7; // PinType constraints for Current are not defined

       // States that require defininition of PinType constraints (VI_DISCONNECTED or VI_FORCE_V)
       VIStates viStates =
       {
//@formatter:off
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//           make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//           make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

//@formatter:on
      };

      for (const auto& viState : viStates )
      {
          SetViState(pins, viState);

          pins = p2 + p3 + p6 + p7;
          // no Min/MaxAllowed is given
          NEGATIVE(DEVICE_SETUP(pins, Tasks(
          {
              {   UTL_DeviceSetupTaskEnum::SupplyConnectMode,  pins, modeLocal },
              {   UTL_DeviceSetupTaskEnum::SetCurrent,         pins, FloatM(1_mA)},
              {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(1.5_mA)},
//              {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  pins, FloatM(12_V)},
//              {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage,  pins, FloatM(0)},
          })));

          pins = p4+p7;
          // no MaxExpected is given
          NEGATIVE(DEVICE_SETUP(pins, Tasks(
          {
              {   UTL_DeviceSetupTaskEnum::SupplyConnectMode,  pins, modeLocal },
              {   UTL_DeviceSetupTaskEnum::SetCurrent,         pins, FloatM(1_mA)},
//              {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(1.5_mA)},
              {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  pins, FloatM(12_V)},
              {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage,  pins, FloatM(0)},
          })));
      }
   }
}
#endif


#if 1
///////////////////////////////////////////////////////////////////////
//
TEST(NegativeParamCheckTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8");
    PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    //  Test 1 (SetVolatge related)
    if (1)
    {
        PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;

       SetViState(pins, make_tuple(__LINE__, VI_GATE_ON, VI_TO_DUT, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0));

       ///////////////////////////////////////////////////////////////////////
       // SetVoltage is out of constraints
       NEGATIVE(DEVICE_SETUP(pins, Tasks(
       {
           {   UTL_DeviceSetupTaskEnum::SetVoltage,        p1, FloatM(15.0_V)},
       })));

       ///////////////////////////////////////////////////////////////////////
       // MaxExpectedVoltage is out of constraints
       NEGATIVE(DEVICE_SETUP(pins, Tasks(
       {
            { UTL_DeviceSetupTaskEnum::SetVoltage,         p1, FloatM(10.0_V)},
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, p1, FloatM(15.0_V)},
       })));

       ///////////////////////////////////////////////////////////////////////
       // SetVoltage is greater then MaxExpectedVoltage
       NEGATIVE(DEVICE_SETUP(pins, Tasks(
       {
            { UTL_DeviceSetupTaskEnum::SetVoltage,         p1, FloatM(11.0_V)},
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, p1, FloatM(10.0_V)},
       })));

       ///////////////////////////////////////////////////////////////////////
       // MaxAllowedCurrent is out of constraints
       NEGATIVE(DEVICE_SETUP(pins, Tasks(
       {
            { UTL_DeviceSetupTaskEnum::SetVoltage,         p1, FloatM(10.0_V)},
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  p1, FloatM(10.0_mA)},
       })));
    }

    ///////////////////////////////////////////////////////////////////////
    //  Test 2 SetCurrent related)
    if (1)
    {
        PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;

       SetViState(pins, make_tuple(__LINE__, VI_GATE_ON, VI_TO_DUT, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0));

       ///////////////////////////////////////////////////////////////////////
       //  SetCurrent is out of constraints
       NEGATIVE(DEVICE_SETUP(pins, Tasks(
       {
           {   UTL_DeviceSetupTaskEnum::SetCurrent,        p1, FloatM(4.0_mA)},
       })));

       ///////////////////////////////////////////////////////////////////////
       // MaxExpectedCurrent is out of constraints
       NEGATIVE(DEVICE_SETUP(pins, Tasks(
       {
           {   UTL_DeviceSetupTaskEnum::SetCurrent,        p1, FloatM(1.0_mA)},
           {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent,p1, FloatM(4.2_mA)},
       })));

       ///////////////////////////////////////////////////////////////////////
       //  SetCurrent is out of constraints
       NEGATIVE(DEVICE_SETUP(pins, Tasks(
       {
           {   UTL_DeviceSetupTaskEnum::SetCurrent,        p4, FloatM(1.5_mA)},
       })));

       ///////////////////////////////////////////////////////////////////////
       // MaxExpectedCurrent is out of constraints
       NEGATIVE(DEVICE_SETUP(pins, Tasks(
       {
           {   UTL_DeviceSetupTaskEnum::SetCurrent,        p4, FloatM(0.5_mA)},
           {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent,p4, FloatM(1.8_mA)},
       })));

    }
}
#endif


#if 1
///////////////////////////////////////////////////////////////////////////////
//
TEST(NegativeClampsOnlyTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8");
    PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
    VI.Initialize(pins);

    if (boolVar("EnableExtendedValidation",0)) UTL_DRIVER_MANAGER::GetDriverManager()->SetExtendedValidation(true);

    ///////////////////////////////////////////////////////////////////////
    // Test 1 (Current Clamps)
    if (1)
    {
        PinML pins = p1+p3;

        // States with VI_FORCE_I
        VIStates viStates =
        {
//@formatter:off
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//@formatter:on
        };

        for (const auto& viState : viStates )
        {
            ///////////////////////////////////////////////////////////////////
            //  Precondition
            SetViState(pins, viState);

            ///////////////////////////////////////////////////////////////////
            // MinAllowedCurrent and MaxAllowedCurrent  Only
            NEGATIVE(DEVICE_SETUP(pins, Tasks(
            {
//                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote },
//                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(3.5_V)},
//                {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(3.0_V)},
//                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(2_V), true},
                {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(2.0_mA)},
                {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(1.5_mA)},
            })));

            ///////////////////////////////////////////////////////////////////
            // MinAllowedCurrent  Only
            NEGATIVE(DEVICE_SETUP(pins, Tasks(
            {
//                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote },
//                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(3.5_V)},
//                {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(3.0_V)},
//                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(2_V), true},
//                {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(2.0_mA)},
                {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(1.5_mA)},
            })));

            ///////////////////////////////////////////////////////////////////
            // MaxAllowedCurrent  Only
            NEGATIVE(DEVICE_SETUP(pins, Tasks(
            {
//                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote },
//                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(3.5_V)},
//                {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(3.0_V)},
//                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(2_V), true},
                {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(2.0_mA)},
//                {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(1.5_mA)},
            })));
        }
    }

    ///////////////////////////////////////////////////////////////////////
    // Test 2 (Voltage Clamps)
    if (1)
    {
        PinML pins = p1+p3;

        // States with VI_FORCE_V
        VIStates viStates =
        {
//@formatter:off
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//@formatter:on
        };

        for (const auto& viState : viStates )
        {
            ///////////////////////////////////////////////////////////////////
            //  Precondition
            SetViState(pins, viState);

            ///////////////////////////////////////////////////////////////////
            //  MinAllowedVoltage amd MaxAllowedVoltage Only
            NEGATIVE(DEVICE_SETUP(pins, Tasks(
            {
//                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeLocal },
//                {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(1_mA)},
//                {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(4_mA)},
                {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM(6.5_V)},
                {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-1.5_V)},
            })));

            ///////////////////////////////////////////////////////////////////
            //  MinAllowedVoltage Only
            NEGATIVE(DEVICE_SETUP(pins, Tasks(
            {
//                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeLocal },
//                {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(1_mA)},
//                {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(4_mA)},
//                {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM(6.5_V)},
                {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-1.5_V)},
            })));

            ///////////////////////////////////////////////////////////////////
            //  MaxAllowedVoltage Only
            NEGATIVE(DEVICE_SETUP(pins, Tasks(
            {
//                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeLocal },
//                {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(1_mA)},
//                {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(4_mA)},
                {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM(6.5_V)},
//                {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-1.5_V)},
            })));
        }
    }

    if (boolVar("EnableExtendedValidation",0))  UTL_DRIVER_MANAGER::GetDriverManager()->SetExtendedValidation(false);
}
#endif



#if 1
///////////////////////////////////////////////////////////////////////////////
// SetVoltage without Min and Max Allowed Tasks
// If PMU is in connected state (Force Type is VI_FORCE_V and Connect Path is VI_TO_DUT) current clamps must retain values that were set before executing setup.
// Otherwise current clamp values will be taken from PinType
TEST(SetVoltageWithNoClampsTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8");
    PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    // Test 1 (Connected Tests)
    if (1)
    {
        VIStates viStates =
        {
//@formatter:off
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

//@formatter:on
        };

        for (const auto& viState : viStates )
        {
            ///////////////////////////////////////////////////////////////////
            //  Precondition
            SetViState(pins, viState);

            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);               //pd3x driver ignores VI_GATE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<2>(viState), VI.GetConnectPath);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);          //pd3x driver ignores VI_MODE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<4>(viState), VI.GetForceType);

            if (VI.GetConnectPath(pins) == VI_TO_DUT) CHECK_REGISTER(pins,PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,1);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,0);

            if (VI.GetForceType(pins) == VI_FORCE_I) CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);

            {
                PinML pins = p4+p8;
                ///////////////////////////////////////////////////////////////////
                //  DEVICE_SETUP macro executes Prep, Execute,and Clear actions
                DEVICE_SETUP(pins, Tasks(
                {
                    {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote },
                    {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(3.0_V)},
                    {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(2_V)},
    //                {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(2.0_mA)},
    //                {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(1.5_mA)},
                }));


                VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType);
                VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
                VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
                VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
                VERBOSE_CHECK_CLOSE(pins, +2.0_V, VI.GetForceV , 1e-6);
                VERBOSE_CHECK_CLOSE(p4,   +12.5_V , VI.GetForceVRange, 1e-6);
                VERBOSE_CHECK_CLOSE(p8,   +25.0_V , VI.GetForceVRange, 1e-6);
                VERBOSE_CHECK_CLOSE(p4,   +1_mA , VI.GetClampImax , 1e-6);
                VERBOSE_CHECK_CLOSE(p4,   -1_mA, VI.GetClampImin , 1e-6);
                VERBOSE_CHECK_CLOSE(p8,   +1.5_mA , VI.GetClampImax , 1e-6);
                VERBOSE_CHECK_CLOSE(p8,   -1.5_mA, VI.GetClampImin , 1e-6);

                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,1);
                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
                CHECK_REGISTER(pins, PE_FV_REF, 0xFFFF, 0, convertDouble2Int(2_V, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
                CHECK_REGISTER(p4,   PE_ICLAMP_REF, 0xFFFF, 0 , convertDouble2Int(1_mA, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));
                CHECK_REGISTER(p8,   PE_ICLAMP_REF, 0xFFFF, 0 , convertDouble2Int(1.5_mA, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));
            }
        }
    }

    ///////////////////////////////////////////////////////////////////////
    // Test 2  (Connected States)
    if (1)
    {
        VIStates viStates =
        {
//@formatter:off
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 1.0, 6.0, 1.2_mA, -1.2_mA),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 1.0, 6.0, 1.2_mA, -1.2_mA),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 1.0, 6.0, 1.2_mA, -1.2_mA),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 1.0, 6.0, 1.2_mA, -1.2_mA),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

//@formatter:on
        };

        for (const auto& viState : viStates )
        {
            ///////////////////////////////////////////////////////////////////
            //  Precondition
            SetViState(pins, viState);

            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);               //pd3x driver ignores VI_GATE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<2>(viState), VI.GetConnectPath);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);          //pd3x driver ignores VI_MODE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<4>(viState), VI.GetForceType);

            if (VI.GetConnectPath(pins) == VI_TO_DUT) CHECK_REGISTER(pins,PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,1);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,0);

            if (VI.GetForceType(pins) == VI_FORCE_I) CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);

            {
                PinML pins = p4+p8;
                ///////////////////////////////////////////////////////////////////
                //  DEVICE_SETUP macro executes Prep, Execute,and Clear actions
                DEVICE_SETUP(pins, Tasks(
                {
                    {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote },
                    {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(3.0_V)},
                    {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(2_V)},
    //                {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(2.0_mA)},
    //                {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(1.5_mA)},
                }));


                VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType);
                VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
                VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
                VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
                VERBOSE_CHECK_CLOSE(pins, +2.0_V, VI.GetForceV , 1e-6);
                VERBOSE_CHECK_CLOSE(p4,   +12.5_V , VI.GetForceVRange, 1e-6);
                VERBOSE_CHECK_CLOSE(p8,   +25.0_V , VI.GetForceVRange, 1e-6);
                VERBOSE_CHECK_CLOSE(p4,   +1.2_mA , VI.GetClampImax , 1e-6);
                VERBOSE_CHECK_CLOSE(p4,   -1.2_mA, VI.GetClampImin , 1e-6);
                VERBOSE_CHECK_CLOSE(p8,   +1.2_mA , VI.GetClampImax , 1e-6);
                VERBOSE_CHECK_CLOSE(p8,   -1.2_mA, VI.GetClampImin , 1e-6);

                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,1);
                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
                CHECK_REGISTER(pins, PE_FV_REF, 0xFFFF, 0, convertDouble2Int(2_V, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
                CHECK_REGISTER(p4,   PE_ICLAMP_REF, 0xFFFF, 0 , convertDouble2Int(1.2_mA, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));
                CHECK_REGISTER(p8,   PE_ICLAMP_REF, 0xFFFF, 0 , convertDouble2Int(1.2_mA, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));
            }
        }
    }
}
#endif

#if 1
///////////////////////////////////////////////////////////////////////////////
//
TEST(SetVoltageWithOneClampTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8");
    PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    // Test 2
    if (1)
    {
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

        for (const auto& viState : viStates )
        {
            ///////////////////////////////////////////////////////////////////
            //  Precondition
            SetViState(pins, viState);

            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);               //pd3x driver ignores VI_GATE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<2>(viState), VI.GetConnectPath);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);          //pd3x driver ignores VI_MODE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<4>(viState), VI.GetForceType);

            if (VI.GetConnectPath(pins) == VI_TO_DUT) CHECK_REGISTER(pins,PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,1);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,0);

            if (VI.GetForceType(pins) == VI_FORCE_I) CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);

            {
                PinML pins = p4+p8;
                ///////////////////////////////////////////////////////////////////
                //  DEVICE_SETUP macro executes Prep, Execute,and Clear actions
                DEVICE_SETUP(pins, Tasks(
                {
                    {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote },
                    {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(3.0_V)},
                    {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(2_V)},
                    {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(1.8_mA)},
        //            {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(1.5_mA)},
                }));


                VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType);
                VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
                VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
                VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
                VERBOSE_CHECK_CLOSE(pins, +2.0_V, VI.GetForceV , 1e-6);
                VERBOSE_CHECK_CLOSE(p4,   +12.5_V , VI.GetForceVRange, 1e-6);
                VERBOSE_CHECK_CLOSE(p8,   +25.0_V , VI.GetForceVRange, 1e-6);
                VERBOSE_CHECK_CLOSE(p4,   +1.8_mA , VI.GetClampImax , 1e-6);
                VERBOSE_CHECK_CLOSE(p4,   -1.8_mA, VI.GetClampImin , 1e-6);
                VERBOSE_CHECK_CLOSE(p8,   +1.8_mA , VI.GetClampImax , 1e-6);
                VERBOSE_CHECK_CLOSE(p8,   -1.8_mA, VI.GetClampImin , 1e-6);

                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,1);
                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
                CHECK_REGISTER(pins, PE_FV_REF, 0xFFFF, 0, convertDouble2Int(2_V, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
                CHECK_REGISTER(p4,   PE_ICLAMP_REF, 0xFFFF, 0 , convertDouble2Int(1.8_mA, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));
                CHECK_REGISTER(p8,   PE_ICLAMP_REF, 0xFFFF, 0 , convertDouble2Int(1.8_mA, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

               SetViState(pins, viState);
               DEVICE_SETUP(pins, Tasks(
               {
                   {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote },
                   {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(3.0_V)},
                   {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(2_V)},
               //    {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(1.0_mA)},
                   {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(-1.5_mA)},
               }));


               VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType);
               VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
               VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
               VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
               VERBOSE_CHECK_CLOSE(pins, +2.0_V, VI.GetForceV, 1e-6);
               VERBOSE_CHECK_CLOSE(p4,   +12.5_V , VI.GetForceVRange, 1e-6);
               VERBOSE_CHECK_CLOSE(p8,   +25.0_V , VI.GetForceVRange, 1e-6);
               VERBOSE_CHECK_CLOSE(p4,   +1.5_mA , VI.GetClampImax, 1e-6);
               VERBOSE_CHECK_CLOSE(p4,   -1.5_mA, VI.GetClampImin, 1e-6);
               VERBOSE_CHECK_CLOSE(p8,   +1.5_mA , VI.GetClampImax, 1e-6);
               VERBOSE_CHECK_CLOSE(p8,   -1.5_mA, VI.GetClampImin, 1e-6);

               CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,1);
               CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
               CHECK_REGISTER(pins, PE_FV_REF, 0xFFFF, 0, convertDouble2Int(2_V, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
               CHECK_REGISTER(p4,   PE_ICLAMP_REF, 0xFFFF, 0, convertDouble2Int(1.5_mA, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));
               CHECK_REGISTER(p8,   PE_ICLAMP_REF, 0xFFFF, 0, convertDouble2Int(1.5_mA, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));
            }
        }
    }
}
#endif


#if 1
///////////////////////////////////////////////////////////////////////////////
// SetCurrent without Min and Max Allowed Tasks
// If PMU is in connected state (Force Type is VI_FORCE_I and Connect Path is VI_TO_DUT) voltage clamps must retain values that were set before executing setup.
// Otherwise voltage clamp values will be taken from PinType
TEST(SetCurrentWithNoClampsTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8");
    PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    // Test 1
    if (1)
    {
        VIStates viStates =
        {
//@formatter:off
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

//@formatter:on
        };

        for (const auto& viState : viStates )
        {
            ///////////////////////////////////////////////////////////////////
            //  Precondition
            SetViState(pins, viState);

            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);               //pd3x driver ignores VI_GATE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<2>(viState), VI.GetConnectPath);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);          //pd3x driver ignores VI_MODE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<4>(viState), VI.GetForceType);

            if (VI.GetConnectPath(pins) == VI_TO_DUT) CHECK_REGISTER(pins,PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,1);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,0);

            if (VI.GetForceType(pins) == VI_FORCE_I) CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);

            {
                PinML pins = p3+p7;
                ///////////////////////////////////////////////////////////////////
                //  DEVICE_SETUP macro executes Prep, Execute,and Clear actions
                DEVICE_SETUP(pins, Tasks(
                {
                    {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeLocal },
                    {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(1.0_mA)},
                    {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(0.1_mA)},
//                    {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM(5.0_V)},
//                    {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-1_V)},
                }));


                VERBOSE_CHECK_EQUAL(pins, VI_FORCE_I, VI.GetForceType);
                VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
                VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
                VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
                VERBOSE_CHECK_CLOSE(pins, +0.1_mA, VI.GetForceI , 1e-6);
                VERBOSE_CHECK_CLOSE(pins, 4_mA, VI.GetForceIRange, 1e-6);
                VERBOSE_CHECK_CLOSE(p3, +4.0_V , VI.GetClampVmax , 1e-6);
                VERBOSE_CHECK_CLOSE(p3, -4.0_V, VI.GetClampVmin , 1e-6);
                VERBOSE_CHECK_CLOSE(p7, +5.0_V , VI.GetClampVmax , 1e-6);
                VERBOSE_CHECK_CLOSE(p7, -0.0_V, VI.GetClampVmin , 1e-6);

                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,1);
                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
                CHECK_REGISTER(pins, PE_FI_REF, PE_FI_REF_VAL, 0, convertDouble2Int(0.1_mA, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
                CHECK_REGISTER(p3,   PE_VCH_REF, PE_VCH_REF_VAL, 0 , convertDouble2Int(+4.0_V, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
                CHECK_REGISTER(p3,   PE_VCL_REF, PE_VCL_REF_VAL, 0 , convertDouble2Int(-4.0_V, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));
                CHECK_REGISTER(p7,   PE_VCH_REF, PE_VCH_REF_VAL, 0 , convertDouble2Int(+5.0_V, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
                CHECK_REGISTER(p7,   PE_VCL_REF, PE_VCL_REF_VAL, 0 , convertDouble2Int(0_V, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));
            }
        }
    }

    ///////////////////////////////////////////////////////////////////////
    // Test 2
    if (1)
    {
        VIStates viStates =
        {
//@formatter:off
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 1.0_mA, 2.0_mA, 8.0_V, -1.2_V),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 1.0_mA, 2.0_mA, 8.0_V, -1.2_V),
//
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 1.0_mA, 2.0_mA, 8.0_V, -1.2_V),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 1.0_mA, 2.0_mA, 8.0_V, -1.2_V),

//@formatter:on
        };

        for (const auto& viState : viStates )
        {
            ///////////////////////////////////////////////////////////////////
            //  Precondition
            SetViState(pins, viState);

            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);               //pd3x driver ignores VI_GATE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<2>(viState), VI.GetConnectPath);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);          //pd3x driver ignores VI_MODE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<4>(viState), VI.GetForceType);

            if (VI.GetConnectPath(pins) == VI_TO_DUT) CHECK_REGISTER(pins,PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,1);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,0);

            if (VI.GetForceType(pins) == VI_FORCE_I) CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);

            {
                PinML pins = p3+p7;
                ///////////////////////////////////////////////////////////////////
                //  DEVICE_SETUP macro executes Prep, Execute,and Clear actions
                DEVICE_SETUP(pins, Tasks(
                {
                    {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeLocal },
                    {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(1.0_mA)},
                    {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(0.1_mA)},
//                    {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM(5.0_V)},
//                    {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-1_V)},
                }));


                VERBOSE_CHECK_EQUAL(pins, VI_FORCE_I, VI.GetForceType);
                VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
                VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
                VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
                VERBOSE_CHECK_CLOSE(pins, +0.1_mA, VI.GetForceI , 1e-6);
                VERBOSE_CHECK_CLOSE(pins, 4_mA, VI.GetForceIRange, 1e-6);
                VERBOSE_CHECK_CLOSE(p3, +8.0_V , VI.GetClampVmax , 1e-6);
                VERBOSE_CHECK_CLOSE(p3, -1.2_V, VI.GetClampVmin , 1e-6);
                VERBOSE_CHECK_CLOSE(p7, +8.0_V , VI.GetClampVmax , 1e-6);
                VERBOSE_CHECK_CLOSE(p7, -1.2_V, VI.GetClampVmin , 1e-6);

                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,1);
                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
                CHECK_REGISTER(pins, PE_FI_REF, PE_FI_REF_VAL, 0, convertDouble2Int(0.1_mA, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
                CHECK_REGISTER(p3,   PE_VCH_REF, PE_VCH_REF_VAL, 0 , convertDouble2Int(+8.0_V, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
                CHECK_REGISTER(p3,   PE_VCL_REF, PE_VCL_REF_VAL, 0 , convertDouble2Int(-1.2_V, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));
                CHECK_REGISTER(p7,   PE_VCH_REF, PE_VCH_REF_VAL, 0 , convertDouble2Int(+8.0_V, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
                CHECK_REGISTER(p7,   PE_VCL_REF, PE_VCL_REF_VAL, 0 , convertDouble2Int(-1.2_V, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));
            }
        }
    }
}
#endif


#if 1
///////////////////////////////////////////////////////////////////////////////
//
TEST(SetCurrentWithOneClampTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8");
    PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    // Test 1
    if (1)
    {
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

        for (const auto& viState : viStates)
        {
            ///////////////////////////////////////////////////////////////////
            //  Precondition
            SetViState(pins, viState);

            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);               //pd3x driver ignores VI_GATE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<2>(viState), VI.GetConnectPath);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);          //pd3x driver ignores VI_MODE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<4>(viState), VI.GetForceType);

            if (VI.GetConnectPath(pins) == VI_TO_DUT) CHECK_REGISTER(pins,PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,1);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,0);

            if (VI.GetForceType(pins) == VI_FORCE_I) CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);

            {
                PinML pins = p4+p8;
                ///////////////////////////////////////////////////////////////////
                //  DEVICE_SETUP macro executes Prep, Execute,and Clear actions
                DEVICE_SETUP(pins, Tasks(
                {
                    {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeLocal },
                    {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(1.0_mA)},
                    {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(0.1_mA)},
                    {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM(1.8_V)},
//                    {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-1.8_V)},
                }));


                VERBOSE_CHECK_EQUAL(pins, VI_FORCE_I, VI.GetForceType);
                VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
                VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
                VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
                VERBOSE_CHECK_CLOSE(pins, +0.1_mA, VI.GetForceI , 1e-6);
                VERBOSE_CHECK_CLOSE(pins, 4_mA, VI.GetForceIRange, 1e-6);
                VERBOSE_CHECK_CLOSE(p4, +1.8_V , VI.GetClampVmax , 1e-6);
                VERBOSE_CHECK_CLOSE(p4, -1.8_V, VI.GetClampVmin , 1e-6);
                VERBOSE_CHECK_CLOSE(p8, +1.8_V , VI.GetClampVmax , 1e-6);
                VERBOSE_CHECK_CLOSE(p8, -1.8_V, VI.GetClampVmin , 1e-6);

                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,1);
                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
                CHECK_REGISTER(pins, PE_FI_REF, PE_FI_REF_VAL, 0, convertDouble2Int(0.1_mA, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
                CHECK_REGISTER(p4,   PE_VCH_REF, PE_VCH_REF_VAL, 0 , convertDouble2Int(+1.8_V, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
                CHECK_REGISTER(p4,   PE_VCL_REF, PE_VCL_REF_VAL, 0 , convertDouble2Int(-1.8_V, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));
                CHECK_REGISTER(p8,   PE_VCH_REF, PE_VCH_REF_VAL, 0 , convertDouble2Int(+1.8_V, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
                CHECK_REGISTER(p8,   PE_VCL_REF, PE_VCL_REF_VAL, 0 , convertDouble2Int(-1.8_V, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));
            }

            SetViState(pins, viState);
            {
                PinML pins = p4+p8;
                ///////////////////////////////////////////////////////////////////
                //  DEVICE_SETUP macro executes Prep, Execute,and Clear actions
                DEVICE_SETUP(pins, Tasks(
                {
                    {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeLocal },
                    {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(1.0_mA)},
                    {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(0.1_mA)},
//                    {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM(1.8_V)},
                    {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-1.4_V)},
                }));


                VERBOSE_CHECK_EQUAL(pins, VI_FORCE_I, VI.GetForceType);
                VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
                VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
                VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
                VERBOSE_CHECK_CLOSE(pins, +0.1_mA, VI.GetForceI , 1e-6);
                VERBOSE_CHECK_CLOSE(pins, 4_mA, VI.GetForceIRange, 1e-6);
                VERBOSE_CHECK_CLOSE(p4, +1.4_V , VI.GetClampVmax , 1e-6);
                VERBOSE_CHECK_CLOSE(p4, -1.4_V, VI.GetClampVmin , 1e-6);
                VERBOSE_CHECK_CLOSE(p8, +1.4_V , VI.GetClampVmax , 1e-6);
                VERBOSE_CHECK_CLOSE(p8, -1.4_V, VI.GetClampVmin , 1e-6);

                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,1);
                CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
                CHECK_REGISTER(pins, PE_FI_REF, PE_FI_REF_VAL, 0, convertDouble2Int(0.1_mA, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
                CHECK_REGISTER(p4,   PE_VCH_REF, PE_VCH_REF_VAL, 0 , convertDouble2Int(+1.4_V, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
                CHECK_REGISTER(p4,   PE_VCL_REF, PE_VCL_REF_VAL, 0 , convertDouble2Int(-1.4_V, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));
                CHECK_REGISTER(p8,   PE_VCH_REF, PE_VCH_REF_VAL, 0 , convertDouble2Int(+1.4_V, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
                CHECK_REGISTER(p8,   PE_VCL_REF, PE_VCL_REF_VAL, 0 , convertDouble2Int(-1.4_V, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));
            }
        }
    }
}
#endif

#if 1
///////////////////////////////////////////////////////////////////////////////
//
TEST(SetVoltageWithFullSetupTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8");
    PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    // Test 1
    if (1)
    {
        PinML pins = p1+p3;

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

        for (const auto& viState : viStates )
        {
            ///////////////////////////////////////////////////////////////////
            //  Precondition
            SetViState(pins, viState);

            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);               //pd3x driver ignores VI_GATE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<2>(viState), VI.GetConnectPath);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);          //pd3x driver ignores VI_MODE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<4>(viState), VI.GetForceType);

            if (VI.GetConnectPath(pins) == VI_TO_DUT) CHECK_REGISTER(pins,PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,1);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,0);

            if (VI.GetForceType(pins) == VI_FORCE_I) CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);

            ///////////////////////////////////////////////////////////////////
            //  DEVICE_SETUP macro executes Prep, Execute,and Clear actions
            DEVICE_SETUP(pins, Tasks(
            {
                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote },
                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(3.5_V)},
                {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(3.0_V)},
                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(2_V), true},
                {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(2.0_mA)},
                {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(1.5_mA)},
            }));


            VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType);
            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +2.0_V, VI.GetForceV , 1e-6);
            VERBOSE_CHECK_CLOSE(pins, +12.5_V , VI.GetForceVRange, 1e-6);
            VERBOSE_CHECK_CLOSE(pins, +2_mA , VI.GetClampImax , 1e-6);
            VERBOSE_CHECK_CLOSE(pins, -2_mA, VI.GetClampImin , 1e-6);

            CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,1);
            CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
            CHECK_REGISTER(pins, PE_FV_REF, 0xFFFF, 0, convertDouble2Int(2_V, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
            CHECK_REGISTER(pins, PE_ICLAMP_REF, 0xFFFF, 0 , convertDouble2Int(2_mA, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

            ///////////////////////////////////////////////////////////////////
            // Remove supply
            DEVICE_SETUP(pins, Tasks(
            {
                { UTL_DeviceSetupTaskEnum::RemoveSupply, pins, UTL_VOID },
            }));

            VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType);
            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_DISCONNECTED, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +0.0_V, VI.GetForceV , 1e-6);
            VERBOSE_CHECK_CLOSE(pins, +12.5_V , VI.GetForceVRange, 1e-6);
            VERBOSE_CHECK_CLOSE(pins, +2_mA , VI.GetClampImax , 1e-6);
            VERBOSE_CHECK_CLOSE(pins, -2_mA, VI.GetClampImin , 1e-6);

            CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,0);
            CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
            CHECK_REGISTER(pins, PE_FV_REF,0xFFFF, 0, convertDouble2Int(0_V, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        }
    }
}
#endif

#if 1
///////////////////////////////////////////////////////////////////////////////
//
TEST(CurrentClampsOnlyTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8");
    PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    // Test 1
    if (1)
    {
        PinML pins = p1+p3;

        VIStates viStates =
        {
//@formatter:off
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 2.0_V, 4.5_V, 0.8_mA, -0.8_mA),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 2.0_V, 4.5_V, 0.8_mA, -0.8_mA),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 2.0_V, 4.5_V, 0.8_mA, -0.8_mA),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 2.0_V, 4.5_V, 0.8_mA, -0.8_mA),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),

//@formatter:on
        };

        for (const auto& viState : viStates )
        {
            ///////////////////////////////////////////////////////////////////
            //  Precondition
            SetViState(pins, viState);

            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);               //pd3x driver ignores VI_GATE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<2>(viState), VI.GetConnectPath);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);          //pd3x driver ignores VI_MODE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<4>(viState), VI.GetForceType);

            if (VI.GetConnectPath(pins) == VI_TO_DUT) CHECK_REGISTER(pins,PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,1);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,0);

            if (VI.GetForceType(pins) == VI_FORCE_I) CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);

            ///////////////////////////////////////////////////////////////////
            //  DEVICE_SETUP macro executes Prep, Execute,and Clear actions
            DEVICE_SETUP(pins, Tasks(
            {
//                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeRemote },
//                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(3.5_V)},
//                {   UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, pins, FloatM(3.0_V)},
//                {   UTL_DeviceSetupTaskEnum::SetVoltage, pins, FloatM(2_V), true},
                {   UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, pins, FloatM(2.0_mA)},
                {   UTL_DeviceSetupTaskEnum::MinAllowedCurrent, pins, FloatM(1.5_mA)},
            }));


            VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType);
            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +2.0_V, VI.GetForceV , 1e-6);
            VERBOSE_CHECK_CLOSE(pins, +12.5_V , VI.GetForceVRange, 1e-6);
            VERBOSE_CHECK_CLOSE(pins, +2_mA , VI.GetClampImax , 1e-6);
            VERBOSE_CHECK_CLOSE(pins, -2_mA, VI.GetClampImin , 1e-6);

            CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,1);
            CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
            CHECK_REGISTER(pins, PE_FV_REF, 0xFFFF, 0, convertDouble2Int(2_V, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
            CHECK_REGISTER(pins, PE_ICLAMP_REF, 0xFFFF, 0 , convertDouble2Int(2_mA, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));
        }
    }
}
#endif

#if 1
///////////////////////////////////////////////////////////////////////////////
//
TEST(SetCurrentWithFullSetupTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8");
    PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    // Test 1
    if (1)
    {
        PinML pins = p1+p3;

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

        for (const auto& viState : viStates )
        {
            ///////////////////////////////////////////////////////////////////
            //  Precondition
            SetViState(pins, viState);

            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);               //pd3x driver ignores VI_GATE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<2>(viState), VI.GetConnectPath);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);          //pd3x driver ignores VI_MODE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<4>(viState), VI.GetForceType);

            if (VI.GetConnectPath(pins) == VI_TO_DUT) CHECK_REGISTER(pins,PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,1);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET,0);

            if (VI.GetForceType(pins) == VI_FORCE_I) CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);

            ///////////////////////////////////////////////////////////////////
            //  DEVICE_SETUP macro executes Prep, Execute,and Clear actions
            DEVICE_SETUP(pins, Tasks(
            {
                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeLocal },
                {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(1_mA)},
                {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(4_mA)},
                {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM(5_V)},
                {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-2_V)},
            }));


            VERBOSE_CHECK_EQUAL(pins, VI_FORCE_I, VI.GetForceType);
            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +1.0_mA, VI.GetForceI , 1e-6);
            VERBOSE_CHECK_CLOSE(pins, +4_mA, VI.GetForceIRange, 1e-6);
            VERBOSE_CHECK_CLOSE(pins, +5_V, VI.GetClampVmax, 1e-6);
            VERBOSE_CHECK_CLOSE(pins, -2_V, VI.GetClampVmin, 1e-6);

            CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,1);
            CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
            CHECK_REGISTER(pins, PE_FI_REF,0xFFFF, 0, convertDouble2Int(1_mA, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
            CHECK_REGISTER(pins, PE_VCH_REF, PE_VCH_REF_VAL, 0 , convertDouble2Int(+5.0_V, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
            CHECK_REGISTER(pins, PE_VCL_REF, PE_VCL_REF_VAL, 0 , convertDouble2Int(-2.0_V, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

            ///////////////////////////////////////////////////////////////////
            // Remove supply
            DEVICE_SETUP(pins, Tasks(
            {
                { UTL_DeviceSetupTaskEnum::RemoveSupply, pins, UTL_VOID },
            }));

            VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType);
            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_DISCONNECTED, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +0.0_V, VI.GetForceV , 1e-6);
            VERBOSE_CHECK_CLOSE(pins, +12.5_V, VI.GetForceVRange, 1e-6);
            VERBOSE_CHECK_CLOSE(pins, +5_V,  VI.GetClampVmax , 1e-6);
            VERBOSE_CHECK_CLOSE(pins, -2_V,  VI.GetClampVmin , 1e-6);

            CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,0);
            CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
            CHECK_REGISTER(pins, PE_FV_REF,0xFFFF, 0, convertDouble2Int(0_V, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        }
    }
}
#endif

#if 1
///////////////////////////////////////////////////////////////////////////////
//
TEST(VoltageClampsOnlyTest)
{
    PrintTestName();
    PinML p1("p1"), p2("p2"), p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8");
    PinML pins = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
    VI.Initialize(pins);

    ///////////////////////////////////////////////////////////////////////
    // Test 1
    if (1)
    {
        PinML pins = p1+p3;

        VIStates viStates =
        {
//@formatter:off
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 1.0_mA, 4.0_mA, 10.0_V, -2.0_V),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_LOCAL,  VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_LOCAL,  VI_FORCE_I, 1.0_mA, 4.0_mA, 10.0_V, -2.0_V),

//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_OFF_LOZ, VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 1.0_mA, 4.0_mA,  10.0_V, -2.0_V),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0),
//            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_V, 0.0, 0.0, 0.0, 0.0),
            make_tuple(__LINE__, VI_GATE_ON,      VI_TO_DUT,       VI_MODE_REMOTE, VI_FORCE_I, 1.0_mA, 4.0_mA,  10.0_V, -2.0_V),

//@formatter:on
        };

        for (const auto& viState : viStates )
        {
            ///////////////////////////////////////////////////////////////////
            //  Precondition
            SetViState(pins, viState);

            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);               //pd3x driver ignores VI_GATE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<2>(viState), VI.GetConnectPath);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);          //pd3x driver ignores VI_MODE_... settings
            VERBOSE_CHECK_EQUAL(pins, get<4>(viState), VI.GetForceType);

            if (VI.GetConnectPath(pins) == VI_TO_DUT) CHECK_REGISTER(pins,PE_DUT_CONNECT,PE_DUT_CONNECT_PMU_CONNECT,PE_DUT_CONNECT_PMU_CONNECT_OFFSET,1);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET,0);

            if (VI.GetForceType(pins) == VI_FORCE_I) CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
            else CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);

            ///////////////////////////////////////////////////////////////////
            //  DEVICE_SETUP macro executes Prep, Execute,and Clear actions
            DEVICE_SETUP(pins, Tasks(
            {
//                {   UTL_DeviceSetupTaskEnum::SupplyConnectMode, pins, modeLocal },
//                {   UTL_DeviceSetupTaskEnum::SetCurrent, pins, FloatM(1_mA)},
//                {   UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, pins, FloatM(4_mA)},
                {   UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, pins, FloatM(6.5_V)},
                {   UTL_DeviceSetupTaskEnum::MinAllowedVoltage, pins, FloatM(-1.5_V)},
            }));


            VERBOSE_CHECK_EQUAL(pins, VI_FORCE_I, VI.GetForceType);
            VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState);
            VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode);
            VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath);
            VERBOSE_CHECK_CLOSE(pins, +1.0_mA, VI.GetForceI , 1e-6);
            VERBOSE_CHECK_CLOSE(pins, +4_mA, VI.GetForceIRange, 1e-6);
            VERBOSE_CHECK_CLOSE(pins, +6.5_V, VI.GetClampVmax, 1e-6);
            VERBOSE_CHECK_CLOSE(pins, -1.5_V, VI.GetClampVmin, 1e-6);

            CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET ,1);
            CHECK_REGISTER(pins, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
            CHECK_REGISTER(pins, PE_FI_REF,0xFFFF, 0, convertDouble2Int(1_mA, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
            CHECK_REGISTER(pins, PE_VCH_REF, PE_VCH_REF_VAL, 0 , convertDouble2Int(+6.5_V, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
            CHECK_REGISTER(pins, PE_VCL_REF, PE_VCL_REF_VAL, 0 , convertDouble2Int(-1.5_V, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));
        }
    }
}
#endif


TEST(ProfilingTest)
{
    if (timing.size())
    {
        printf("\n");
        printf("%16s%16s%16s%16s%16s\n", "Test ID/LINE", "Executions", "Prepare Time", "Execute Time", "Test Type");
        printf("%16s%16s%16s%16s%16s\n", "------------", "----------", "------------", "------------", "---------");
        for (const auto& item : timing)
        {
            printf("%16d%16d%16.3e%16.3e%16s\n", item.first, get<0>(item.second), get<1>(item.second)/get<0>(item.second), get<2>(item.second)/get<0>(item.second), item.first> 654? "Positive":"Negative");
        }
        printf("\n");
    }
}

