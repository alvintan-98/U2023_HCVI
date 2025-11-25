/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
// This unit tests all the functionality of the pd3x vi driver.
// HUT requires a tester with at least 1 PD3x board.

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "support_lib/pd3x/cal_support/SPIutil.h"
#include "vi/pd3x/pd3xDriver.h"
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument
#include "dev/UTLDeviceSetupSupport.h"
#include "UNO_DeviceSetupEnums.h"
#include "unit_test/UnitTestDebug.h"

#define CHECK_NON_RECTANGULAR            1
#define TEST_SETUPINFO                   1
#define TEST_NEGATIVE                    1
#define TEST_REMOVE_SUPPLY               1
#define TEST_FORCE_V_TEST                1
#define TEST_FORCE_I_TEST                1
#define TEST_SETVOLTAGE_SETCURRENT       1
#define TEST_SELECTED_SITE               1
#define TEST_RTV                         1
#define TEST_NonRtvOverwriteRtv          1
#define TEST_SPR190848                   1


#define ARRAY_SIZE(_arr) (sizeof(_arr) / sizeof(_arr[0]))

using namespace LTXC;
using namespace LTXC::PD3x;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using namespace UTL;
using namespace UT_DEBUG;

namespace {
    // ---------------------------------------------------------------------------
    using namespace LTXC::PD3x;

    double defaultVoltage(0.0);
    double defaultCurrent(1.5e-3);
    double defaultMaxVClamp(12.5);
    double defaultMinVClamp(-12.5);
    double pinTypeMaxVClamp(11.5);
    double pinTypeMinVClamp(-10);
    double pinTypeIClamp(1.8e-3);
    double FORCEV_RANGE(12.5);
    double FORCEI_RANGE(4e-3);

    bool DisableModelDriverCalls = false;

    uint64_t uniqueId(0);

    PinML AllPins("AllPins");
    PinML PG_12p5V("PG_12p5V");
    PinML PG_25V("PG_25V");
    PinML PG_12p5V_Even("PG_12p5V_Even");
    PinML PG_12p5V_Odd("PG_12p5V_Odd");
    PinML PG300_12p5V("PG300_12p5V");
    PinML PG3K_12p5V("PG3K_12p5V");
    PinML PG30K_12p5V("PG30K_12p5V");
    PinML PG300K_12p5V("PG300K_12p5V");
    PinML Pin300_12p5V_1("Pin300_12p5V_1");
    PinML Pin_NoPinTypeCons("Pin_NoPinTypeCons");
    PinML Pin_PinTypeCons("Pin_PinTypeCons");

    typedef tuple<UTL_DeviceSetupTaskEnum, char*, BasicVar, bool, int> DSTask;
    typedef vector<DSTask> DSTasks;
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
    struct InputTaskData {
        const UTL_DeviceSetupTaskEnum taskEnum;
        const char* pins;
        const BasicVar& value;
        const bool rtvFlag;
        const int tc;
    };

    #define  DEVICE_SETUP_NEGATIVE(pins,tasks) Setup_Negative(pins,__LINE__,tasks)
    #define  DEVICE_SETUP_NEGATIVE_EXEC(pins,tasks) Setup_With_Execute(pins,__LINE__,tasks)

    typedef vector<UTL_DeviceSetupTask> Tasks;
    
    UTL_DeviceSetupStruct Setup_Negative(PinML pins, int uId, Tasks tasks)
    {
        UTL_DeviceSetupStruct setup;
        setup.UniqueID = uId;
        setup.Action = UTL_DeviceSetupTaskAction::PREP;
        setup.GlobalTransactionCount = 1;
        setup.Tasks = tasks;

        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);

        return (setup);
    }

    UTL_DeviceSetupStruct Setup_With_Execute(PinML pins, int uId, Tasks tasks)
    {
        UTL_DeviceSetupStruct setup;
        setup.UniqueID = uId;
        setup.Action = UTL_DeviceSetupTaskAction::PREP;
        setup.GlobalTransactionCount = 1;
        setup.Tasks = tasks;

        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        return (setup);
    }


    UTL_DeviceSetupStruct BuildDeviceSetupStruct(int uId, UTL_DeviceSetupTaskAction act, int gTC, InputTaskData* data, int numData)
    {
        UTL_DeviceSetupStruct setup;
        setup.UniqueID = uId;
        setup.Action = act;
        setup.GlobalTransactionCount = gTC;

        UTL_DeviceSetupTask task;
        for (int ii = 0; ii < numData; ++ii) {
            task.CxtInfo = "CxtInfo NotDefined";
            task.TaskEnum = data[ii].taskEnum;
            task.Pins = PinML(data[ii].pins);
            task.Value = data[ii].value;
            task.RtvFlag = data[ii].rtvFlag;
            task.TransactionCount = data[ii].tc;
            
            setup.Tasks.push_back(task);
        }
        return (setup);
    }

    void setViState(const PinML &pins, VI_CONNECT_PATH path, VI_CONNECT_MODE mode, VI_FORCE_TYPE forceType, double forceValue, double forceRange, double clampMax, double clampMin)
    {
        VI.Initialize(pins);
        if (path == VI_DISCONNECTED)
            VI.Disconnect(pins);
        else
            VI.Connect(pins, path, mode);
        VI.Force(pins, forceType, forceValue, forceRange, clampMax, clampMin);
        TIME.Wait(0.0);    // flush the system queue delay
    }
}

#if TEST_SETUPINFO
// SetupInfo: AdapterBoard, Loadboard and other common setup information
TEST(SetupInfo)
{

    PrintTestName();
    uniqueId = 0;

    displayPins(AllPins);
}
#endif // TEST_SETUPINFO

# if TEST_NEGATIVE
TEST(NEGATIVE)
{

    PrintTestName();

    uniqueId = 0;
    int numPins(PG_12p5V.GetNumPins());

    VI.Initialize(PG_12p5V);

    //SetVoltage negative tests
    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetVoltage, PG_12p5V, FloatM(-13)},
    })));

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetVoltage, PG_12p5V, FloatM( 13)},
    })));

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetVoltage, PG_12p5V, FloatM(10)},    
       { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, PG_12p5V, FloatM(-13)},
    })));

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetVoltage, PG_12p5V, FloatM(10)},    
       { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, PG_12p5V, FloatM( 13)},
    })));

#if 0  //vi  DeviceSetup treats argument of MaxAllowedCurrent as an positive/absolute value. No error will be given if abs(-1mA) stays within limits.
    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, PG_12p5V, FloatM(-1_mA)},    
    })));
#endif

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, PG_12p5V, FloatM(3_mA)},    
    })));

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, PG_12p5V, FloatM(-3_mA)},    
    })));

#if 0 //vi  DeviceSetup treats argument of MaxAllowedCurrent as a negative value. No error will be given if negative value of +1mA stays within limits.
    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, PG_12p5V, FloatM(1_mA)},
    })));
#endif

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetVoltage, PG_12p5V, FloatM(10)},    
       { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, PG_12p5V, FloatM(4)},
    })));

    //25V compliance mode negative tests 
    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_25V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetVoltage, PG_25V, FloatM(-3)},
    })));

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_25V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetVoltage, PG_25V, FloatM(26)},
    })));

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_25V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetVoltage, PG_25V, FloatM(-2)},    
       { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, PG_25V, FloatM(-3)},
    })));

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_25V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetVoltage, PG_25V, FloatM(10)},    
       { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, PG_25V, FloatM(26)},
    })));

    //SetCurrent negative tests
    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetCurrent, PG_12p5V, FloatM(-3_mA)},
    }))); 

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetCurrent, PG_12p5V, FloatM(3_mA)},
    }))); 

#if 0
    //The Device Setup deriver does't generate error on standalone MaxExpectedCurrent/Voltage becase it is generated on by system before calling vi DeviceSetup driver.
    // We shouldn't use DeviceSetups with such configuration(s) in EUT environment.
    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, PG_12p5V, FloatM(-5_mA)},
    })));

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, PG_12p5V, FloatM(5_mA)},
    })));
#endif

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, PG_12p5V, FloatM(-13_V)},
    })));  

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, PG_12p5V, FloatM(13_V)},
    })));  

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MinAllowedVoltage, PG_12p5V, FloatM(-13_V)},
    })));  

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MinAllowedVoltage, PG_12p5V, FloatM(13_V)},
    })));   

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetCurrent, PG_12p5V, FloatM(1.8_mA)},
       { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, PG_12p5V, FloatM(1.5_mA)},
    })));   

#if 0
    //vi  DeviceSetup treats argument of MaxAllowedVoltage as an positive/absolute value of argument. No error will be given if abs(value) is within limits.
    //vi  DeviceSetup treats argument of MinAllowedVoltage as an negation of absolute value of argument. No error will be given if -abs(value) is within limits.
    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetCurrent, PG_12p5V, FloatM(1.8_mA)},
       { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, PG_12p5V, FloatM(5_V)},
    })));   

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_12p5V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetCurrent, PG_12p5V, FloatM(1.8_mA)},
       { UTL_DeviceSetupTaskEnum::MinAllowedVoltage, PG_12p5V, FloatM(-1_V)},
    })));    */ 

    //25V compliance mode 
    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_25V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, PG_25V, FloatM(-5_V)},
    })));
#endif
    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_25V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, PG_25V, FloatM(26_V)},
    })));   

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_25V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MinAllowedVoltage, PG_25V, FloatM(-3_V)},
    })));   

    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_25V, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::MinAllowedVoltage, PG_25V, FloatM(26_V)},
    })));   

    //Only MaxAllowedVoltage given. MinAllowedVoltage should error. 
    NEGATIVE(DEVICE_SETUP_NEGATIVE(PG_25V, Tasks(
    {
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_25V", FloatM( 15e-4), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_25V", FloatM( 15e-4), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_25V", FloatM(   6.5), false,   1 }
    }))); 

    //Force value outside of defined pintype constraints
    NEGATIVE(DEVICE_SETUP_NEGATIVE(Pin_PinTypeCons, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetVoltage, Pin_PinTypeCons, FloatM(2_V)},
    })));     

    NEGATIVE(DEVICE_SETUP_NEGATIVE(Pin_PinTypeCons, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetVoltage, Pin_PinTypeCons, FloatM(-2_V)},
    })));    

    NEGATIVE(DEVICE_SETUP_NEGATIVE(Pin_PinTypeCons, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetCurrent, Pin_PinTypeCons, FloatM(2_mA)},
    })));     

    NEGATIVE(DEVICE_SETUP_NEGATIVE(Pin_PinTypeCons, Tasks(
    {
       { UTL_DeviceSetupTaskEnum::SetCurrent, Pin_PinTypeCons, FloatM(-2_mA)},
    })));  

    //SetVoltage tasks without defined pintype constraints.
    {
        setViState(Pin_NoPinTypeCons, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, 2e-3);
        NEGATIVE(DEVICE_SETUP_NEGATIVE_EXEC(Pin_NoPinTypeCons, Tasks(
        {
           { UTL_DeviceSetupTaskEnum::SetVoltage, Pin_NoPinTypeCons, FloatM(1.6_V)},
        }))); 

        setViState(Pin_NoPinTypeCons, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0.0, 4e-3, 12.5, -12.5);
        NEGATIVE(DEVICE_SETUP_NEGATIVE_EXEC(Pin_NoPinTypeCons, Tasks(
        {
           { UTL_DeviceSetupTaskEnum::SetVoltage, Pin_NoPinTypeCons, FloatM(1.6_V)},
        }))); 

    }
 
    //SetCurrent tasks without defined pintype constraints
    {
        setViState(Pin_NoPinTypeCons, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0.0, 4e-3, 12.5, -12.5);
        NEGATIVE(DEVICE_SETUP_NEGATIVE_EXEC(Pin_NoPinTypeCons, Tasks(
        {
           { UTL_DeviceSetupTaskEnum::SetCurrent, Pin_NoPinTypeCons, FloatM(1.8_mA)},
        }))); 

        setViState(Pin_NoPinTypeCons, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3);
        NEGATIVE(DEVICE_SETUP_NEGATIVE_EXEC(Pin_NoPinTypeCons, Tasks(
        {
           { UTL_DeviceSetupTaskEnum::SetCurrent, Pin_NoPinTypeCons, FloatM(1.8_mA)},
        }))); 

    }

}
#endif


#if TEST_REMOVE_SUPPLY
TEST(REMOVESUPPLY_TEST)
{

    PrintTestName();

    uniqueId = 100;
    int numPins(PG_12p5V.GetNumPins());

    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::RemoveSupply        , "PG_12p5V", UTL_VOID    , false,   1 },
        };

        VI.Initialize(PG_12p5V);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_DISCONNECTED,       VI.GetConnectPath(PG_12p5V));       
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 0);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::RemoveSupply        , "PG_12p5V", UTL_VOID    , false,   1 },
        };

        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0, 4e-3, 12.5, -12.5); 
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_DISCONNECTED,       VI.GetConnectPath(PG_12p5V));       
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 0);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::RemoveSupply        , "PG_12p5V", UTL_VOID    , false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3); 
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_DISCONNECTED,       VI.GetConnectPath(PG_12p5V));
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 0);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::RemoveSupply        , "PG_12p5V", UTL_VOID    , false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0.0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_DISCONNECTED,       VI.GetConnectPath(PG_12p5V));
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 0);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

}
#endif

#if TEST_FORCE_V_TEST
TEST(FV_TEST)
{
    PrintTestName();

    uniqueId = 200;
    double vForceTest1(1.6);
    double vForceTest2(1.4);
    double iForceTest1(2.0);
    double maxExpected(3.9);
    double maxIClampTest1(15e-4);
    double maxIClampTest2(13e-4);
    int numPins(PG_12p5V.GetNumPins());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
    Core::Register &reg(hwc.getRegister());

    //DeviceSetup task SupplyConnectMode tests
    DSSupplyConnectModeM REMOTE_MODE(DS_SupplyConnectMode::Remote);
    DSSupplyConnectModeM LOCAL_MODE(DS_SupplyConnectMode::Local);

    {
        InputTaskData testData[] = {
        // task                                              pins,                   value,   rtv,  tc
        // ------------------------------------------, ----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PG_12p5V", LOCAL_MODE             , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(maxExpected)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V", FloatM(-maxIClampTest1), false,   1 }
        };

        VI.Initialize(PG_12p5V);
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));

        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9); 


        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }


    {
        InputTaskData testData[] = {
        // task                                              pins,                   value,   rtv,  tc
        // ------------------------------------------, ----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PG_12p5V", REMOTE_MODE            , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(maxExpected)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V", FloatM(-maxIClampTest1), false,   1 }
        };

        VI.Initialize(PG_12p5V);
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));

        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));                     //no-op
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9); 


        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //4 states testing 

    //test1
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(maxExpected)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V", FloatM(-maxIClampTest1), false,   1 },
        };

        setViState(PG_12p5V_Even, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0, 12.5, 2e-3, -2e-3);
        setViState(PG_12p5V_Odd, VI_DISCONNECTED, VI_MODE_REMOTE, VI_FORCE_V, 0, 12.5, 2e-3, -2e-3);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9); 


        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
    // State 2

    {
        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0, 4e-3, 12.5, -12.5);
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_DISCONNECTED,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));

        //Transition to SetVoltage
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(maxExpected)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V", FloatM(-maxIClampTest1), false,   1 },
        };

        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //state 3


    {
        //Set precondition state to state 3
        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3); 

        //Transition to SetVoltage
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(maxExpected)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V", FloatM(-maxIClampTest1), false,   1 },
        };

        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    // State 4

    {

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0.0, 4e-3, 12.5, -12.5);
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));


        //Transition to SetVoltage
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(maxExpected)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V", FloatM(-maxIClampTest1), false,   1 },
        };

        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }


    //just SetVoltage

    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)    , false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 1.3, 12.5, 1.5e-3, -1.5e-3);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, 1.5e-3,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -1.5e-3, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(1.5e-3, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }


    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V_Even", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V_Odd",  FloatM(vForceTest1)    , false,   1 },
        };

        setViState(PG_12p5V_Even, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3);
        setViState(PG_12p5V_Odd, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0.0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, pinTypeIClamp,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -pinTypeIClamp, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(pinTypeIClamp, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

           
    //just Min/MaxAllowedCurrent. State 1.
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent        , "PG_12p5V", FloatM(maxIClampTest1)    , false,   1 },
        };

        VI.Initialize(PG_12p5V);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_DISCONNECTED,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, defaultVoltage,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 0);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(defaultVoltage, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent        , "PG_12p5V", FloatM(maxIClampTest1)    , false,   1 },
        };

        VI.Initialize(PG_12p5V);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_DISCONNECTED,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, defaultVoltage,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 0);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(defaultVoltage, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Asymetrical Min/MaxAllowedCurrent

    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(maxExpected)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(maxIClampTest2) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V", FloatM(-maxIClampTest1), false,   1 },
        };

        VI.Initialize(PG_12p5V);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //PG_12p5V + PG_12p5V_Odd, seperate tasks
    {
        InputTaskData testData1[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V_Even", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V_Even", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V_Even", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V_Even", FloatM(-maxIClampTest1), false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V_Odd", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V_Odd", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V_Odd", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V_Odd", FloatM(-maxIClampTest1), false,   1 },
        };

        VI.Initialize(PG_12p5V_Even + PG_12p5V_Odd);
        setViState(PG_12p5V_Odd, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 0.0, 2e-3, 2e-3);
        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V_Odd));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_FORCE_V,      VI.GetForceType(PG_12p5V_Odd));

        UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V_Even, setup1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V_Even, setup1, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V_Even, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V_Even));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Even, VI_FORCE_V,      VI.GetForceType(PG_12p5V_Even));
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, vForceTest1,     VI.GetForceV(PG_12p5V_Even), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V_Even), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, maxIClampTest1,  VI.GetClampImax(PG_12p5V_Even), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, -maxIClampTest1, VI.GetClampImin(PG_12p5V_Even), 1e-9);

        CHECK_REGISTER(PG_12p5V_Even, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V_Even, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V_Even, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V_Even, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V_Odd));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_FORCE_V,      VI.GetForceType(PG_12p5V_Odd));
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, vForceTest1,     VI.GetForceV(PG_12p5V_Odd), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V_Odd), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, maxIClampTest1,  VI.GetClampImax(PG_12p5V_Odd), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, -maxIClampTest1, VI.GetClampImin(PG_12p5V_Odd), 1e-9);

        CHECK_REGISTER(PG_12p5V_Odd, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V_Odd, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V_Odd, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V_Odd, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V_Even + PG_12p5V_Odd, setup1, UTL_DeviceSetupTaskAction::CLEAR);

    }

    //PG_12p5V + PG_12p5V_Odd, seperate tasks and different parameters
    {
        InputTaskData testData1[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V_Even", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V_Even", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V_Even", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V_Even", FloatM(-maxIClampTest1), false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V_Odd", FloatM(vForceTest2)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V_Odd", FloatM(vForceTest2)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V_Odd", FloatM(maxIClampTest2) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V_Odd", FloatM(-maxIClampTest2), false,   1 },
        };

        VI.Initialize(PG_12p5V_Even + PG_12p5V_Odd);
        setViState(PG_12p5V_Odd, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, 2e-3);
        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V_Odd));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_FORCE_V,      VI.GetForceType(PG_12p5V_Odd));

        UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V_Even, setup1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V_Even, setup1, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V_Even, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V_Even));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Even, VI_FORCE_V,      VI.GetForceType(PG_12p5V_Even));
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, vForceTest1,     VI.GetForceV(PG_12p5V_Even), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V_Even), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, maxIClampTest1,  VI.GetClampImax(PG_12p5V_Even), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, -maxIClampTest1, VI.GetClampImin(PG_12p5V_Even), 1e-9);

        CHECK_REGISTER(PG_12p5V_Even, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V_Even, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V_Even, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V_Even, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V_Odd));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_FORCE_V,      VI.GetForceType(PG_12p5V_Odd));
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, vForceTest2,     VI.GetForceV(PG_12p5V_Odd), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V_Odd), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, maxIClampTest2,  VI.GetClampImax(PG_12p5V_Odd), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, -maxIClampTest2, VI.GetClampImin(PG_12p5V_Odd), 1e-9);

        CHECK_REGISTER(PG_12p5V_Odd, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V_Odd, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V_Odd, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest2, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V_Odd, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest2, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V_Even + PG_12p5V_Odd, setup1, UTL_DeviceSetupTaskAction::CLEAR);

    }

    //Pin1 with subpin
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(maxExpected)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V", FloatM(-maxIClampTest1), false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "Pin300_12p5V_1", FloatM(vForceTest2)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "Pin300_12p5V_1", FloatM(vForceTest2)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "Pin300_12p5V_1", FloatM(maxIClampTest2) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "Pin300_12p5V_1", FloatM(-maxIClampTest2), false,   1 },
        };

        VI.Initialize(PG_12p5V);
        setViState(Pin300_12p5V_1, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, 2e-3);
        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_FORCE_V,      VI.GetForceType(Pin300_12p5V_1));

        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V - Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V - Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(PG_12p5V - Pin300_12p5V_1, VI_FORCE_V,      VI.GetForceType(PG_12p5V - Pin300_12p5V_1));
        VERBOSE_CHECK_CLOSE(PG_12p5V - Pin300_12p5V_1, vForceTest1,     VI.GetForceV(PG_12p5V - Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V - Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V - Pin300_12p5V_1, maxIClampTest1,  VI.GetClampImax(PG_12p5V - Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V - Pin300_12p5V_1, -maxIClampTest1, VI.GetClampImin(PG_12p5V - Pin300_12p5V_1), 1e-9);

        CHECK_REGISTER(PG_12p5V - Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V - Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V - Pin300_12p5V_1, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V - Pin300_12p5V_1, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_FORCE_V,      VI.GetForceType(Pin300_12p5V_1));
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, vForceTest2,     VI.GetForceV(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, FORCEV_RANGE,    VI.GetForceVRange(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, maxIClampTest2,  VI.GetClampImax(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, -maxIClampTest2, VI.GetClampImin(Pin300_12p5V_1), 1e-9);

        CHECK_REGISTER(Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(Pin300_12p5V_1, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest2, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(Pin300_12p5V_1, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest2, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }


        //25V compilance mode testing
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_25V", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_25V", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_25V", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_25V", FloatM(-maxIClampTest1), false,   1 },
        };

        VI.Initialize(PG_25V);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_25V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_25V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_25V, VI_MODE_LOCAL, VI.GetConnectMode(PG_25V));
        VERBOSE_CHECK_EQUAL(PG_25V, VI_TO_DUT,       VI.GetConnectPath(PG_25V));
        VERBOSE_CHECK_EQUAL(PG_25V, VI_FORCE_V,      VI.GetForceType(PG_25V));
        VERBOSE_CHECK_CLOSE(PG_25V, vForceTest1,     VI.GetForceV(PG_25V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_25V, 25.0,    VI.GetForceVRange(PG_25V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_25V, maxIClampTest1,  VI.GetClampImax(PG_25V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_25V, -maxIClampTest1, VI.GetClampImin(PG_25V), 1e-9); 

        CHECK_REGISTER(PG_25V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_25V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_25V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_25V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_25V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //different pin group sizes 
    #if TEST_NON_RECTANGULAR
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "Pin300_12p5V_1", FloatM(maxExpected)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "Pin300_12p5V_1", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "Pin300_12p5V_1", FloatM(-maxIClampTest1), false,   1 },
        };

        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0, 12.5, 2e-3, -2e-3);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V-Pin300_12p5V_1, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V-Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(PG_12p5V-Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V-Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(PG_12p5V-Pin300_12p5V_1, VI_FORCE_V,      VI.GetForceType(PG_12p5V-Pin300_12p5V_1));
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, vForceTest1,     VI.GetForceV(PG_12p5V-Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V-Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, pinTypeIClamp,  VI.GetClampImax(PG_12p5V-Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, -pinTypeIClamp, VI.GetClampImin(PG_12p5V-Pin300_12p5V_1), 1e-9); 

        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_MODE_LOCAL, VI.GetConnectMode(Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_FORCE_V,      VI.GetForceType(Pin300_12p5V_1));
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, vForceTest1,     VI.GetForceV(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, FORCEV_RANGE,    VI.GetForceVRange(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, maxIClampTest1,  VI.GetClampImax(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, -maxIClampTest1, VI.GetClampImin(Pin300_12p5V_1), 1e-9); 

        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(pinTypeIClamp, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        CHECK_REGISTER(Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(Pin300_12p5V_1, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(Pin300_12p5V_1, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }   
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "Pin300_12p5V_1", FloatM(vForceTest2)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(maxExpected)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V", FloatM(-maxIClampTest1), false,   1 },
        };

        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0, 12.5, 2e-3, -2e-3);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V-Pin300_12p5V_1, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V-Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(PG_12p5V-Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V-Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(PG_12p5V-Pin300_12p5V_1, VI_FORCE_V,      VI.GetForceType(PG_12p5V-Pin300_12p5V_1));
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, vForceTest1,     VI.GetForceV(PG_12p5V-Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V-Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, maxIClampTest1,  VI.GetClampImax(PG_12p5V-Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, -maxIClampTest1, VI.GetClampImin(PG_12p5V-Pin300_12p5V_1), 1e-9); 

        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_MODE_LOCAL, VI.GetConnectMode(Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_FORCE_V,      VI.GetForceType(Pin300_12p5V_1));
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, vForceTest2,     VI.GetForceV(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, FORCEV_RANGE,    VI.GetForceVRange(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, maxIClampTest1,  VI.GetClampImax(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, -maxIClampTest1, VI.GetClampImin(Pin300_12p5V_1), 1e-9); 

        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest2, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        CHECK_REGISTER(Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(Pin300_12p5V_1, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(Pin300_12p5V_1, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    #endif


}
#endif

#if TEST_FORCE_I_TEST
TEST(FI_TEST)
{
    PrintTestName();

    uniqueId = 300;
    double iForceTest1(15e-4);
    double iForceTest2(13e-4);
    double vForceTest1(5.0);
    double maxVClampTest1(5.0);
    double minVClampTest1(-1.0);
    double minVClampTest2(-2.0);
    double maxVClampTest2(6.0);

    int numPins(PG_12p5V.GetNumPins());
    
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
    Core::Register &reg(hwc.getRegister());

    //4 states testing 

    //State 1
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V", FloatM(maxVClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V", FloatM(minVClampTest1), false,   1 },
        };

        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, minVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //State 2
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V", FloatM(maxVClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V", FloatM(minVClampTest1), false,   1 },
        };

        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, minVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //State 3
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V", FloatM(maxVClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V", FloatM(minVClampTest1), false,   1 },
        };
        
        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3); 
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, minVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

        //State 4
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V", FloatM(maxVClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V", FloatM(minVClampTest1), false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0.0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, minVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Corner cases 
    
    //Only SetCurrent given
  {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, iForceTest2, 4e-3, maxVClampTest1, minVClampTest1); 
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, minVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V_Even", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V_Odd", FloatM(iForceTest1)    , false,   1 },
        };

        setViState(PG_12p5V_Even, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 1.3e-3, 4e-3, 5, -1);
        setViState(PG_12p5V_Odd, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 1.5, 12.5, 2e-3, -2e-3);  
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, pinTypeMaxVClamp,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, pinTypeMinVClamp, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(pinTypeMaxVClamp, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(pinTypeMinVClamp, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MaxAllowedVoltage and MinAllowedVoltage given.
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V", FloatM(maxVClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V", FloatM(minVClampTest1), false,   1 },
        };

        VI.Initialize(PG_12p5V);
        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0.0, 0.0, 0.0, 0.0);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_DISCONNECTED,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, defaultVoltage,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, minVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 0);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(defaultVoltage, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Pins1 + Pins2 with seperate tasks and same parameters
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V_Even", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V_Even", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V_Even", FloatM(maxVClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V_Even", FloatM(minVClampTest1), false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V_Odd", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V_Odd", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V_Odd", FloatM(maxVClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V_Odd", FloatM(minVClampTest1), false,   1 },
        };

        VI.Initialize(PG_12p5V_Even + PG_12p5V_Odd);
        setViState(PG_12p5V_Odd, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 4e-3, 2e-3, -2e-3);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V_Even + PG_12p5V_Odd, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V_Even + PG_12p5V_Odd, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V_Even, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V_Even));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Even, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V_Even));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Even, VI_FORCE_I,      VI.GetForceType(PG_12p5V_Even));
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, iForceTest1,     VI.GetForceI(PG_12p5V_Even), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V_Even), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, maxVClampTest1,  VI.GetClampVmax(PG_12p5V_Even), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, minVClampTest1, VI.GetClampVmin(PG_12p5V_Even), 1e-9);

        CHECK_REGISTER(PG_12p5V_Even, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V_Even, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V_Even, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V_Even, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V_Even, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V_Odd));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V_Odd));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_FORCE_I,      VI.GetForceType(PG_12p5V_Odd));
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, iForceTest1,     VI.GetForceI(PG_12p5V_Odd), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V_Odd), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, maxVClampTest1,  VI.GetClampVmax(PG_12p5V_Odd), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, minVClampTest1, VI.GetClampVmin(PG_12p5V_Odd), 1e-9);  

        CHECK_REGISTER(PG_12p5V_Odd, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V_Odd, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V_Odd, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V_Odd, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V_Odd, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V_Even + PG_12p5V_Odd, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Pins1 + Pins2 with seperate tasks and different parameters
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V_Even", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V_Even", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V_Even", FloatM(maxVClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V_Even", FloatM(minVClampTest1), false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V_Odd", FloatM(iForceTest2)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V_Odd", FloatM(iForceTest2)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V_Odd", FloatM(maxVClampTest2) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V_Odd", FloatM(minVClampTest2), false,   1 },
        };

        VI.Initialize(PG_12p5V_Even + PG_12p5V_Odd);
        setViState(PG_12p5V_Even, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 4e-3, 2e-3, -2e-3);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V_Even + PG_12p5V_Odd, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V_Even + PG_12p5V_Odd, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V_Even, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V_Even));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Even, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V_Even));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Even, VI_FORCE_I,      VI.GetForceType(PG_12p5V_Even));
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, iForceTest1,     VI.GetForceI(PG_12p5V_Even), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V_Even), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, maxVClampTest1,  VI.GetClampVmax(PG_12p5V_Even), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Even, minVClampTest1, VI.GetClampVmin(PG_12p5V_Even), 1e-9);

        CHECK_REGISTER(PG_12p5V_Even, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V_Even, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V_Even, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V_Even, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V_Even, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V_Odd));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V_Odd));
        VERBOSE_CHECK_EQUAL(PG_12p5V_Odd, VI_FORCE_I,      VI.GetForceType(PG_12p5V_Odd));
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, iForceTest2,     VI.GetForceI(PG_12p5V_Odd), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V_Odd), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, maxVClampTest2,  VI.GetClampVmax(PG_12p5V_Odd), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V_Odd, minVClampTest2, VI.GetClampVmin(PG_12p5V_Odd), 1e-9);  

        CHECK_REGISTER(PG_12p5V_Odd, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V_Odd, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V_Odd, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest2, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V_Odd, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest2, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V_Odd, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest2, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V_Even + PG_12p5V_Odd, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }


    //Pin1 with subpin
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V", FloatM(maxVClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V", FloatM(minVClampTest1), false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "Pin300_12p5V_1", FloatM(iForceTest2)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "Pin300_12p5V_1", FloatM(iForceTest2)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "Pin300_12p5V_1", FloatM(maxVClampTest2) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "Pin300_12p5V_1", FloatM(minVClampTest2), false,   1 },
        };

        VI.Initialize(PG_12p5V);

        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V - Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V - Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(PG_12p5V - Pin300_12p5V_1, VI_FORCE_I,      VI.GetForceType(PG_12p5V - Pin300_12p5V_1));
        VERBOSE_CHECK_CLOSE(PG_12p5V - Pin300_12p5V_1, iForceTest1,     VI.GetForceI(PG_12p5V - Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V - Pin300_12p5V_1, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V - Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V - Pin300_12p5V_1, maxVClampTest1,  VI.GetClampVmax(PG_12p5V - Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V - Pin300_12p5V_1, minVClampTest1, VI.GetClampVmin(PG_12p5V - Pin300_12p5V_1), 1e-9);

        CHECK_REGISTER(PG_12p5V - Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V - Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V - Pin300_12p5V_1, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V - Pin300_12p5V_1, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V - Pin300_12p5V_1, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_FORCE_I,      VI.GetForceType(Pin300_12p5V_1));
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, iForceTest2,     VI.GetForceI(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, FORCEI_RANGE,    VI.GetForceIRange(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, maxVClampTest2,  VI.GetClampVmax(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, minVClampTest2, VI.GetClampVmin(Pin300_12p5V_1), 1e-9);

        CHECK_REGISTER(Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(Pin300_12p5V_1, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest2, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(Pin300_12p5V_1, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest2, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(Pin300_12p5V_1, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest2, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }


    //compliance 25V test
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_25V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_25V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_25V", FloatM(maxVClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_25V", FloatM(minVClampTest1), false,   1 },
        };

        VI.Initialize(PG_25V);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_25V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_25V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_25V, VI_MODE_LOCAL, VI.GetConnectMode(PG_25V));
        VERBOSE_CHECK_EQUAL(PG_25V, VI_TO_DUT,       VI.GetConnectPath(PG_25V));
        VERBOSE_CHECK_EQUAL(PG_25V, VI_FORCE_I,      VI.GetForceType(PG_25V));
        VERBOSE_CHECK_CLOSE(PG_25V, iForceTest1,     VI.GetForceI(PG_25V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_25V, FORCEI_RANGE,    VI.GetForceIRange(PG_25V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_25V, maxVClampTest1,  VI.GetClampVmax(PG_25V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_25V, minVClampTest1, VI.GetClampVmin(PG_25V), 1e-9); 

        CHECK_REGISTER(PG_25V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_25V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_25V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_25V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_25V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_25V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //different pin group sizes 
    #if TEST_NON_RECTANGULAR
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "Pin300_12p5V_1", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "Pin300_12p5V_1", FloatM(maxVClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "Pin300_12p5V_1", FloatM(minVClampTest1), false,   1 },
        };

        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V-Pin300_12p5V_1, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V-Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(PG_12p5V-Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V-Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(PG_12p5V-Pin300_12p5V_1, VI_FORCE_I,      VI.GetForceType(PG_12p5V-Pin300_12p5V_1));
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, iForceTest1,     VI.GetForceI(PG_12p5V-Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V-Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, pinTypeMaxVClamp,  VI.GetClampVmax(PG_12p5V-Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, pinTypeMinVClamp, VI.GetClampVmin(PG_12p5V-Pin300_12p5V_1), 1e-9); 

        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_MODE_LOCAL, VI.GetConnectMode(Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_FORCE_I,      VI.GetForceType(Pin300_12p5V_1));
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, iForceTest1,     VI.GetForceI(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, FORCEI_RANGE,    VI.GetForceIRange(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, maxVClampTest1,  VI.GetClampVmax(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, minVClampTest1, VI.GetClampVmin(Pin300_12p5V_1), 1e-9); 

        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(pinTypeMaxVClamp, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(pinTypeMinVClamp, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        CHECK_REGISTER(Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(Pin300_12p5V_1, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(Pin300_12p5V_1, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(Pin300_12p5V_1, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "Pin300_12p5V_1", FloatM(iForceTest2)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "Pin300_12p5V_1", FloatM(iForceTest2)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "Pin300_12p5V_1", FloatM(maxVClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "Pin300_12p5V_1", FloatM(minVClampTest1), false,   1 },
        };

        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V-Pin300_12p5V_1, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V-Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(PG_12p5V-Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V-Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(PG_12p5V-Pin300_12p5V_1, VI_FORCE_I,      VI.GetForceType(PG_12p5V-Pin300_12p5V_1));
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, iForceTest1,     VI.GetForceI(PG_12p5V-Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V-Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, maxVClampTest1,  VI.GetClampVmax(PG_12p5V-Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V-Pin300_12p5V_1, minVClampTest1, VI.GetClampVmin(PG_12p5V-Pin300_12p5V_1), 1e-9); 

        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_MODE_LOCAL, VI.GetConnectMode(Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_TO_DUT,       VI.GetConnectPath(Pin300_12p5V_1));
        VERBOSE_CHECK_EQUAL(Pin300_12p5V_1, VI_FORCE_I,      VI.GetForceType(Pin300_12p5V_1));
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, iForceTest2,     VI.GetForceI(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, FORCEI_RANGE,    VI.GetForceIRange(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, maxVClampTest1,  VI.GetClampVmax(Pin300_12p5V_1), 1e-9);
        VERBOSE_CHECK_CLOSE(Pin300_12p5V_1, minVClampTest1, VI.GetClampVmin(Pin300_12p5V_1), 1e-9); 

        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest2, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V-Pin300_12p5V_1, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        CHECK_REGISTER(Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(Pin300_12p5V_1, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(Pin300_12p5V_1, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(Pin300_12p5V_1, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(Pin300_12p5V_1, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
    #endif

}
#endif

#if TEST_SETVOLTAGE_SETCURRENT
TEST(SetVoltageSetCurrentTest)
{
    PrintTestName();
    
    uniqueId = 800;

    double vForceTest1(1.6);
    double maxExpectedVoltage(3.9);
    double maxIClampTest1(15e-4);

    double iForceTest1(15e-4);
    double maxExpectedCurrent(1.7e-3);
    double maxVClampTest1(5.0);
    double minVClampTest1(-1.0);

    int numPins(PG_12p5V.GetNumPins());


    InputTaskData testData1[] = {
    // task                                          pins,                     value,   rtv,  tc
    // ---------------------------------------, -----------, -----------------------, -----, ---
    { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG30K_12p5V+PG300K_12p5V", FloatM(iForceTest1)    , false,   1 },
    { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG30K_12p5V+PG300K_12p5V", FloatM(maxExpectedCurrent)    , false,   1 },
    { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG30K_12p5V+PG300K_12p5V", FloatM(maxVClampTest1) , false,   1 },
    { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG30K_12p5V+PG300K_12p5V", FloatM(minVClampTest1), false,   1 },
    { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG300_12p5V+PG3K_12p5V", FloatM(vForceTest1)    , false,   1 },
    { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG300_12p5V+PG3K_12p5V", FloatM(maxExpectedVoltage)    , false,   1 },
    { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG300_12p5V+PG3K_12p5V", FloatM(maxIClampTest1) , false,   1 },
    { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG300_12p5V+PG3K_12p5V", FloatM(-maxIClampTest1), false,   1 },

    };

    setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3);
    UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));   
    UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::EXECUTE);

    //check property caches
    VERBOSE_CHECK_EQUAL(PG300_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG300_12p5V));
    VERBOSE_CHECK_EQUAL(PG300_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG300_12p5V));
    VERBOSE_CHECK_EQUAL(PG300_12p5V, VI_FORCE_V,    VI.GetForceType(PG300_12p5V));
    VERBOSE_CHECK_CLOSE(PG300_12p5V, vForceTest1, VI.GetForceV(PG300_12p5V), 1e-9); 
    VERBOSE_CHECK_CLOSE(PG300_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG300_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG300_12p5V, maxIClampTest1,  VI.GetClampImax(PG300_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG300_12p5V, -maxIClampTest1, VI.GetClampImin(PG300_12p5V), 1e-9);

    VERBOSE_CHECK_EQUAL(PG3K_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG3K_12p5V));
    VERBOSE_CHECK_EQUAL(PG3K_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG3K_12p5V));
    VERBOSE_CHECK_EQUAL(PG3K_12p5V,   VI_FORCE_V, VI.GetForceType(PG3K_12p5V));
    VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest1,     VI.GetForceV(PG3K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG3K_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG3K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG3K_12p5V, maxIClampTest1,  VI.GetClampImax(PG3K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG3K_12p5V, -maxIClampTest1, VI.GetClampImin(PG3K_12p5V), 1e-9); 

    VERBOSE_CHECK_EQUAL(PG30K_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG30K_12p5V));
    VERBOSE_CHECK_EQUAL(PG30K_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG30K_12p5V));
    VERBOSE_CHECK_EQUAL(PG30K_12p5V,   VI_FORCE_I, VI.GetForceType(PG30K_12p5V));
    VERBOSE_CHECK_CLOSE(PG30K_12p5V, iForceTest1,     VI.GetForceI(PG30K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG30K_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG30K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG30K_12p5V, maxVClampTest1,  VI.GetClampVmax(PG30K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG30K_12p5V, minVClampTest1, VI.GetClampVmin(PG30K_12p5V), 1e-9);

    VERBOSE_CHECK_EQUAL(PG300K_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG300K_12p5V));
    VERBOSE_CHECK_EQUAL(PG300K_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG300K_12p5V));
    VERBOSE_CHECK_EQUAL(PG300K_12p5V, VI_FORCE_I,    VI.GetForceType(PG300K_12p5V));
    VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest1, VI.GetForceI(PG300K_12p5V), 1e-9); 
    VERBOSE_CHECK_CLOSE(PG300K_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG300K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG300K_12p5V, maxVClampTest1,  VI.GetClampVmax(PG300K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG300K_12p5V, minVClampTest1, VI.GetClampVmin(PG300K_12p5V), 1e-9);

    CHECK_REGISTER(PG300_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
    CHECK_REGISTER(PG300_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
    CHECK_REGISTER(PG300_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
    CHECK_REGISTER(PG300_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

    CHECK_REGISTER(PG3K_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
    CHECK_REGISTER(PG3K_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
    CHECK_REGISTER(PG3K_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
    CHECK_REGISTER(PG3K_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

    CHECK_REGISTER(PG30K_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
    CHECK_REGISTER(PG30K_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
    CHECK_REGISTER(PG30K_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
    CHECK_REGISTER(PG30K_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
    CHECK_REGISTER(PG30K_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

    CHECK_REGISTER(PG300K_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
    CHECK_REGISTER(PG300K_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
    CHECK_REGISTER(PG300K_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
    CHECK_REGISTER(PG300K_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
    CHECK_REGISTER(PG300K_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

    InputTaskData testData2[] = {
    // task                                          pins,                     value,   rtv,  tc
    // ---------------------------------------, -----------, -----------------------, -----, ---
    { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG300_12p5V", FloatM(iForceTest1)    , false,   1 },
    { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG300_12p5V", FloatM(maxExpectedCurrent)    , false,   1 },
    { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG300_12p5V", FloatM(maxVClampTest1) , false,   1 },
    { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG300_12p5V", FloatM(minVClampTest1), false,   1 },
    { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG30K_12p5V", FloatM(vForceTest1)    , false,   1 },
    { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG30K_12p5V", FloatM(maxExpectedVoltage)    , false,   1 },
    { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG30K_12p5V", FloatM(maxIClampTest1) , false,   1 },
    { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG30K_12p5V", FloatM(-maxIClampTest1), false,   1 },

    };

    UTL_DeviceSetupStruct setup2(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData2, ARRAY_SIZE(testData2)));   
    UTLGenerateViDeviceSetupEvent(PG300_12p5V+PG30K_12p5V, setup2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PG300_12p5V+PG30K_12p5V, setup2, UTL_DeviceSetupTaskAction::EXECUTE);

    //check property caches
    VERBOSE_CHECK_EQUAL(PG300_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG300K_12p5V));
    VERBOSE_CHECK_EQUAL(PG300_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG300K_12p5V));
    VERBOSE_CHECK_EQUAL(PG300_12p5V, VI_FORCE_I,    VI.GetForceType(PG300K_12p5V));
    VERBOSE_CHECK_CLOSE(PG300_12p5V, iForceTest1, VI.GetForceI(PG300K_12p5V), 1e-9); 
    VERBOSE_CHECK_CLOSE(PG300_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG300K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG300_12p5V, maxVClampTest1,  VI.GetClampVmax(PG300K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG300_12p5V, minVClampTest1, VI.GetClampVmin(PG300K_12p5V), 1e-9);

    VERBOSE_CHECK_EQUAL(PG3K_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG3K_12p5V));
    VERBOSE_CHECK_EQUAL(PG3K_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG3K_12p5V));
    VERBOSE_CHECK_EQUAL(PG3K_12p5V,   VI_FORCE_V, VI.GetForceType(PG3K_12p5V));
    VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest1,     VI.GetForceV(PG3K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG3K_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG3K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG3K_12p5V, maxIClampTest1,  VI.GetClampImax(PG3K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG3K_12p5V, -maxIClampTest1, VI.GetClampImin(PG3K_12p5V), 1e-9); 

    VERBOSE_CHECK_EQUAL(PG30K_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG3K_12p5V));
    VERBOSE_CHECK_EQUAL(PG30K_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG3K_12p5V));
    VERBOSE_CHECK_EQUAL(PG30K_12p5V,   VI_FORCE_V, VI.GetForceType(PG3K_12p5V));
    VERBOSE_CHECK_CLOSE(PG30K_12p5V, vForceTest1,     VI.GetForceV(PG3K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG30K_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG3K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG30K_12p5V, maxIClampTest1,  VI.GetClampImax(PG3K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG30K_12p5V, -maxIClampTest1, VI.GetClampImin(PG3K_12p5V), 1e-9); 

    VERBOSE_CHECK_EQUAL(PG300K_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG300K_12p5V));
    VERBOSE_CHECK_EQUAL(PG300K_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG300K_12p5V));
    VERBOSE_CHECK_EQUAL(PG300K_12p5V, VI_FORCE_I,    VI.GetForceType(PG300K_12p5V));
    VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest1, VI.GetForceI(PG300K_12p5V), 1e-9); 
    VERBOSE_CHECK_CLOSE(PG300K_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG300K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG300K_12p5V, maxVClampTest1,  VI.GetClampVmax(PG300K_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG300K_12p5V, minVClampTest1, VI.GetClampVmin(PG300K_12p5V), 1e-9);

    CHECK_REGISTER(PG300_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
    CHECK_REGISTER(PG300_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
    CHECK_REGISTER(PG300_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
    CHECK_REGISTER(PG300_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
    CHECK_REGISTER(PG300_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

    CHECK_REGISTER(PG3K_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
    CHECK_REGISTER(PG3K_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
    CHECK_REGISTER(PG3K_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
    CHECK_REGISTER(PG3K_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

    CHECK_REGISTER(PG30K_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
    CHECK_REGISTER(PG30K_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
    CHECK_REGISTER(PG30K_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
    CHECK_REGISTER(PG30K_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

    CHECK_REGISTER(PG300K_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
    CHECK_REGISTER(PG300K_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
    CHECK_REGISTER(PG300K_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
    CHECK_REGISTER(PG300K_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
    CHECK_REGISTER(PG300K_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(minVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

    UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(PG_12p5V, setup2, UTL_DeviceSetupTaskAction::CLEAR);

}
#endif

#if TEST_SELECTED_SITE
TEST(SelectedSiteTest)
{
    PrintTestName();
    
    uniqueId = 900;

    //RemoveSupply site test
    {
        InputTaskData testData1[] = {
            // task (enum)                            ,        pins,        value,   rtv, tc
            // ---------------------------------------, -----------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(1.2_V), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(2_mA), false, 1 },
        };

        InputTaskData testData2[] = {
            // task (enum)                            ,        pins,        value,   rtv, tc
            // ---------------------------------------, -----------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::RemoveSupply      , "PG_12p5V", UTL_VOID    , false, 1 },
        };

        UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
        UTL_DeviceSetupStruct setup2(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData2, ARRAY_SIZE(testData2)));

        // pre-condition
        VI.Initialize(PG_12p5V);

        // test
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::EXECUTE);

        // verify
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL,  VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,      VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,     VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, 1.2,            VI.GetForceV(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(1.2, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
 
        // test
        Sites storedSites = ActiveSites;
        RunTime.SetActiveSites(SITE_2);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup2, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup2, UTL_DeviceSetupTaskAction::EXECUTE);

        // verify
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL  ,  VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_DISCONNECTED,  VI.GetConnectPath(PG_12p5V));
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 0);

        RunTime.SetActiveSites(SITE_1);
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, 1.2,           VI.GetForceV(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(1.2, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
 
        RunTime.SetActiveSites(storedSites);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::CLEAR);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup2, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //SetCurrent site test
    {
        InputTaskData testData1[] = {
            // task (enum)                            ,        pins,        value,   rtv, tc
            // ---------------------------------------, -----------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(1.2_V), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(2_mA), false, 1 },
        };

        InputTaskData testData2[] = {
            // task (enum)                            ,        pins,        value,   rtv, tc
            // ---------------------------------------, -----------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetCurrent      , "PG_12p5V", FloatM(1.5_mA), false, 1 },
        };

        UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
        UTL_DeviceSetupStruct setup2(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData2, ARRAY_SIZE(testData2)));

        // pre-condition
        VI.Initialize(PG_12p5V);

        // test
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::EXECUTE);

        // verify
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL,  VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,      VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,     VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, 1.2,            VI.GetForceV(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(1.2, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        
        // test
        Sites storedSites = ActiveSites;
        RunTime.SetActiveSites(SITE_2);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup2, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup2, UTL_DeviceSetupTaskAction::EXECUTE);

        // verify
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL  ,  VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,  VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, 1.5e-3,     VI.GetForceI(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(1.5e-3, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));

        RunTime.SetActiveSites(SITE_1);
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,     VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, 1.2,           VI.GetForceV(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(1.2, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));

        RunTime.SetActiveSites(storedSites);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::CLEAR);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup2, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //SetVoltage site test
    {
        InputTaskData testData1[] = {
            // task (enum)                            ,        pins,        value,   rtv, tc
            // ---------------------------------------, -----------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(1.2_mA), false, 1 },
        };

        InputTaskData testData2[] = {
            // task (enum)                            ,        pins,        value,   rtv, tc
            // ---------------------------------------, -----------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(1.5_V), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(2_mA), false, 1 },
        };

        UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
        UTL_DeviceSetupStruct setup2(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData2, ARRAY_SIZE(testData2)));

        // pre-condition
        VI.Initialize(PG_12p5V);

        // test
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::EXECUTE);

        // verify
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL,  VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,      VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,     VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, 1.2e-3,         VI.GetForceI(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(1.2e-3, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));

        // test
        Sites storedSites = ActiveSites;
        RunTime.SetActiveSites(SITE_2);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup2, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup2, UTL_DeviceSetupTaskAction::EXECUTE);

        // verify
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL  ,  VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,  VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, 1.5,     VI.GetForceV(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(1.5, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));

        RunTime.SetActiveSites(SITE_1);
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,     VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, 1.2e-3,           VI.GetForceI(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(1.2e-3, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));

        RunTime.SetActiveSites(storedSites);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::CLEAR);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup2, UTL_DeviceSetupTaskAction::CLEAR);
    }

}
#endif


#if TEST_RTV
TEST(DeviceSetupRtvTest)
{
    PrintTestName();

    uniqueId = 1000;
    int numPins(PG_12p5V.GetNumPins());
    double iForceTest1(1.5e-3);
    double iForceTest2(1.3e-3);
    InputTaskData testData1[] = {
        // task                                          pins,                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1), true ,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V", FloatM(5_V)       , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V", FloatM(0_V)         , false,   1 },
    };

    // Pre-condition
    setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, 2e-3);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(PG_12p5V, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PG_12p5V, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
    VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG_12p5V));
    VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,    VI.GetForceType(PG_12p5V));
    VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,   VI.GetForceI(PG_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG_12p5V, 4e-3,         VI.GetForceIRange(PG_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG_12p5V, 5,           VI.GetClampVmax(PG_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG_12p5V, 0,             VI.GetClampVmin(PG_12p5V), 1e-9);

    CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
    CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
    CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
    CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFF, 0, convertDouble2Int(5, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
    CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFF, 0, convertDouble2Int(0, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

    // Test
    testData1Setup.Tasks[0].Value = FloatM(iForceTest2);
    UTLGenerateViDeviceSetupEvent(PG_12p5V, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
    VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG_12p5V));
    VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,    VI.GetForceType(PG_12p5V));
    VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest2,   VI.GetForceI(PG_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG_12p5V, 4e-3,         VI.GetForceIRange(PG_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG_12p5V, 5,           VI.GetClampVmax(PG_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG_12p5V, 0,             VI.GetClampVmin(PG_12p5V), 1e-9);

    CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
    CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
    CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest2, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
    CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFF, 0, convertDouble2Int(5, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
    CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFF, 0, convertDouble2Int(0, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));    

    // Clean up
    UTLGenerateViDeviceSetupEvent(PG_12p5V, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif

#if TEST_NonRtvOverwriteRtv
TEST(DeviceSetupNonRtvOverwriteRtv
)
{
    PrintTestName();

    uniqueId = 1100;
    double iForceTest1(1.5e-3);
    double iForceTest2(1.8e-3);
    double iForceTest1Rtv(1.3e-3);
    InputTaskData testData1[] = {
        // task                                          pins,                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1), true ,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V", FloatM(5_V)       , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V", FloatM(0_V)         , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "Pin300_12p5V_1", FloatM(iForceTest2), false,   1 },
    };

    // Pre-condition
    setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, 2e-3);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(PG_12p5V, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PG_12p5V, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
    VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG_12p5V));
    VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,    VI.GetForceType(PG_12p5V));
    VERBOSE_CHECK_CLOSE(PG_12p5V, 5,           VI.GetClampVmax(PG_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG_12p5V, 0,             VI.GetClampVmin(PG_12p5V), 1e-9);

    VERBOSE_CHECK_CLOSE(PG_12p5V-PinML("Pin300_12p5V_1"), iForceTest1, VI.GetForceI(PG_12p5V-PinML("Pin300_12p5V_1")), 1e-9);
    VERBOSE_CHECK_CLOSE(PG_12p5V-PinML("Pin300_12p5V_1"), 4e-3      , VI.GetForceIRange(PG_12p5V-PinML("Pin300_12p5V_1")), 1e-9);
    VERBOSE_CHECK_CLOSE(PinML("Pin300_12p5V_1")          , iForceTest2, VI.GetForceI(PinML("Pin300_12p5V_1")), 1e-9);
    VERBOSE_CHECK_CLOSE(PinML("Pin300_12p5V_1")          , 4e-3       , VI.GetForceIRange(PinML("Pin300_12p5V_1")), 1e-9);

    CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
    CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
    CHECK_REGISTER(PG_12p5V-PinML("Pin300_12p5V_1"), PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
    CHECK_REGISTER(PinML("Pin300_12p5V_1"), PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest2, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
    CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFF, 0, convertDouble2Int(5, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
    CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFF, 0, convertDouble2Int(0, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

    // Test
    testData1Setup.Tasks[0].Value = FloatM(iForceTest1Rtv);
    UTLGenerateViDeviceSetupEvent(PG_12p5V, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
    VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG_12p5V));
    VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,    VI.GetForceType(PG_12p5V));
    VERBOSE_CHECK_CLOSE(PG_12p5V, 5,           VI.GetClampVmax(PG_12p5V), 1e-9);
    VERBOSE_CHECK_CLOSE(PG_12p5V, 0,             VI.GetClampVmin(PG_12p5V), 1e-9);

    VERBOSE_CHECK_CLOSE(PG_12p5V-PinML("Pin300_12p5V_1"), iForceTest1Rtv, VI.GetForceI(PG_12p5V-PinML("Pin300_12p5V_1")), 1e-9);
    VERBOSE_CHECK_CLOSE(PG_12p5V-PinML("Pin300_12p5V_1"), 4e-3         , VI.GetForceIRange(PG_12p5V-PinML("Pin300_12p5V_1")), 1e-9);
    VERBOSE_CHECK_CLOSE(PinML("Pin300_12p5V_1")          , iForceTest2   , VI.GetForceI(PinML("Pin300_12p5V_1")), 1e-9);
    VERBOSE_CHECK_CLOSE(PinML("Pin300_12p5V_1")          , 4e-3          , VI.GetForceIRange(PinML("Pin300_12p5V_1")), 1e-9);

    CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
    CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
    CHECK_REGISTER(PG_12p5V-PinML("Pin300_12p5V_1"), PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1Rtv, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
    CHECK_REGISTER(PinML("Pin300_12p5V_1"), PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest2, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
    CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFF, 0, convertDouble2Int(5, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
    CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFF, 0, convertDouble2Int(0, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

    // Clean up
    UTLGenerateViDeviceSetupEvent(PG_12p5V, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif

#if TEST_SPR190848
TEST(SPR190848_TEST)
{

    PrintTestName();

    uniqueId = 1200;
    double iForceTest1(15e-4);
    double iForceTest2(13e-4);
    double vForceTest1(5.0);
    double maxVClampTest1(5.0);
    double minVClampTest1(-1.0);
    double minVClampTest2(-2.0);
    double maxVClampTest2(6.0);
    double maxIClampTest1(15e-4);

    int numPins(PG_12p5V.GetNumPins());

    //Only MaxAllowedCurrent given. State 2.
    {
        InputTaskData testData[] = {
        // task                                            pins,                    value,   rtv,  tc
        // ---------------------------------------, -----------, ------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(vForceTest1)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(maxIClampTest1), false,   1 },
        };

        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MaxAllowedCurrent given. State 3.
    {
        InputTaskData testData[] = {
        // task                                            pins,                    value,   rtv,  tc
        // ---------------------------------------, -----------, ------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(vForceTest1)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(maxIClampTest1), false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3);         
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MaxAllowedCurrent given. State 4.
    {
        InputTaskData testData[] = {
        // task                                            pins,                    value,   rtv,  tc
        // ---------------------------------------, -----------, ------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(vForceTest1)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V", FloatM(maxIClampTest1), false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0.0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MinAllowedCurrent given. State 2.
    {
        InputTaskData testData[] = {
        // task                                          pins,                      value,   rtv,  tc
        // ---------------------------------------, -----------, ------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(vForceTest1)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V", FloatM(-maxIClampTest1), false,   1 },
        };

        VI.Initialize(PG_12p5V);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MinAllowedCurrent given. State 3.
    {
        InputTaskData testData[] = {
        // task                                          pins,                      value,   rtv,  tc
        // ---------------------------------------, -----------, ------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(vForceTest1)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V", FloatM(-maxIClampTest1), false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3); 
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MinAllowedCurrent given. State 4.
    {
        InputTaskData testData[] = {
        // task                                          pins,                      value,   rtv,  tc
        // ---------------------------------------, -----------, ------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG_12p5V", FloatM(vForceTest1)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V", FloatM(vForceTest1)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V", FloatM(-maxIClampTest1), false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0.0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, vForceTest1,     VI.GetForceV(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEV_RANGE,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClampTest1,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClampTest1, VI.GetClampImin(PG_12p5V), 1e-9);

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_FV_REF,0xFFFF, 0, convertDouble2Int(vForceTest1, PE_FV_REF_VAL_LSB, PE_FV_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_ICLAMP_REF,0xFFFF, 0, convertDouble2Int(maxIClampTest1, PE_ICLAMP_REF_VAL_LSB, PE_ICLAMP_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MaxAllowedVoltage given. State 1. 
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V", FloatM(maxVClampTest1) , false,   1 }
        };

        VI.Initialize(PG_12p5V);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(-maxVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }


    //Only MaxAllowedVoltage given. State 2. 
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V", FloatM(maxVClampTest1) , false,   1 }
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(-maxVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MaxAllowedVoltage given. State 3. 
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V", FloatM(maxVClampTest1) , false,   1 }
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3); 
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(-maxVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MaxAllowedVoltage given. State 4. 
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V", FloatM(maxVClampTest1) , false,   1 }
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0.0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(-maxVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MinAllowedVoltage given. State 1. 
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V", FloatM(-maxVClampTest1) , false,   1 }
        };

        VI.Initialize(PG_12p5V);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(-maxVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MinAllowedVoltage given. State 2. 
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V", FloatM(-maxVClampTest1) , false,   1 }
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(-maxVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MinAllowedVoltage given. State 3. 
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V", FloatM(-maxVClampTest1) , false,   1 }
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0.0, 12.5, 2e-3, -2e-3); 
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(-maxVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    //Only MinAllowedVoltage given. State 4. 
    {
        InputTaskData testData[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V", FloatM(iForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V", FloatM(-maxVClampTest1) , false,   1 }
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0.0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));   
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

       //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG_12p5V, iForceTest1,     VI.GetForceI(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, FORCEI_RANGE,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClampTest1,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxVClampTest1, VI.GetClampVmin(PG_12p5V), 1e-9); 

        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_OFFSET, 1);
        CHECK_REGISTER(PG_12p5V, PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN, PE_DUT_CONNECT_PMU_EN_OFFSET, 2);
        CHECK_REGISTER(PG_12p5V, PE_FI_REF,0xFFFF, 0, convertDouble2Int(iForceTest1, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCH_REF,0xFFFFF, 0, convertDouble2Int(maxVClampTest1, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        CHECK_REGISTER(PG_12p5V, PE_VCL_REF,0xFFFFF, 0, convertDouble2Int(-maxVClampTest1, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
}
#endif
