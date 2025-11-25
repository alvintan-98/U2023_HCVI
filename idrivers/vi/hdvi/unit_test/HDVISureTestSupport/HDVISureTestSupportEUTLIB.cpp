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
    VERBOSE_CHECK_CLOSE(forcePins, force(forcePins), refMeasure, 2e-3);

    
    VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM );
    
    VERBOSE_CHECK_EQUAL(forcePins, VI_TO_DUT, VI.GetConnectPath);
    VI.SetMeasureVRange(measPins, 1.8_V);
    VI.SetSamplesAverageCount(measPins, 100);
    VI.SetMeasureSamples(measPins, 100);
    VI.MeasureVAverage(measPins, measure1, force(forcePins));
    VERBOSE_CHECK_CLOSE(measPins, force(forcePins), measure1, 2e-3);
    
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
