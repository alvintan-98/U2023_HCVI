//-----------------------------------------------------------------------------
// Digital PD3DeviceSetupHUTLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include <dev/UTLDigitalSupport.h>
#include "dev/UTLDeviceSetupSupport.h"
#include <limits>
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "unit_test/UnitTestDebug.h"
#include "UNO_DeviceSetupEnums.h"
#include "UTL_ModelInterface.h"
#include "plugins/tailor_3p_instruments/ltxc_phx_psm/adriver/include/Psm.h"

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
#define invalidMeasure  -NAN

namespace {
    int UniqueId;
    bool DBDone(true);
    bool systemFail(false);

    PinML ALLPins("ALLPins");
    PinML DIG1Pins("DIG1Pins");
    PinML InPins1("InPins1");
    PinML OutPins1("OutPins1");
    PinML InPins2("InPins2");
    PinML OutPins2("OutPins2");
    PinML DrivePins("InPins1+InPins2");
    PinML MeasPins("OutPins1+OutPins2");
    PinML pdPins("OutPins1+OutPins2");
    PinML gxPins("InPins1+InPins2");

    double patternFrequency = 2e+6;

    //----------------------------------------------------------------------------
    bool IsOnTester() {
        static bool onTester = evc_RunTime::ConnectedToTester();
        return onTester;
    }

    //----------------------------------------------------------------------------
    bool IsSim() {
        return !IsOnTester();
    }
    void Breakpoint (const char* BPName)
    {
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }

    // This routine will find the specified PropertyManager and then check if it has SelfSufficient
    // physical drivers connected to it. If not, the routine will return a NULL pointer.
    UTL_PROPERTY_MANAGER *UTL_GetSelfSufficientPropertyManager(const char *generic_driver_name, UTL_DRIVER::UTL_DRIVER_MODEL model)
    {
        if (generic_driver_name != NULL) {
            static UTL_DRIVER_MANAGER *DM = NULL;
            if (DM == NULL)
                DM = UTL_DRIVER_MANAGER::GetDriverManager();
            if (DM != NULL) {
                UTL_PROPERTY_MANAGER *PM = DM -> GetPropertyManager(generic_driver_name);
                if (PM != NULL) {                                   // check that there are valid self sufficient physical drivers
                    int ndrivers = DM -> GetDriversNum();
                    for (int ii = 0; ii < ndrivers; ii++) {
                        UTL_DRIVER *drv = DM -> GetDriver(ii);
                        if ((drv != NULL) && ((drv -> GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL) || 
                                              (drv -> GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL))) {
                            const char *drv_gen = drv -> GetGenericName();
                            if ((drv_gen != NULL) && (strcmp(drv_gen, generic_driver_name) == 0)) {
                                if (drv -> ModelSupported(model))
                                    return PM;
                            }
                        }
                    }
                }
            }
        }
        return NULL;
    }

    struct InputTaskData {
        const UTL_DeviceSetupTaskEnum taskEnum;
        const char *pins;
        UTL::BasicVar value;
        const bool rtvFlag;
        const int tc;
    };

    bool DisableModelDriverCalls(false);
    void UTLGenerateDigitalDeviceSetupEvent(const PinML& pins, UTL_DeviceSetupStruct& deviceSetup, const UTL_DeviceSetupTaskAction& newAction)
    {
        if (!pins.ValidGroup()) {
            // Pattern task do not need pins to pass in
            deviceSetup.Action = newAction;
            UTL_DeviceSetup_Pattern(pins, deviceSetup);
            return;
        }

        static bool DoNotExecute = false;
        static UTL_PROPERTY_MANAGER *PMan = NULL;
        if (DoNotExecute)
            return;                         // previously did not find drivers installed as needed
        if ( PMan == NULL ) {
            PMan = UTL_GetSelfSufficientPropertyManager (DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            if (PMan == NULL) {
                DoNotExecute = true;
                return;
            } // if (PMan == NULL)
        } // if ( PMan == NULL )
        if (DisableModelDriverCalls)
            return;
        deviceSetup.Action = newAction;
        PMan -> WriteProperty (DIGITAL_PR_DEVICE_SETUP, pins, deviceSetup);
    }
    
    UTL_DeviceSetupStruct BuildDeviceSetupStruct(int uId, UTL_DeviceSetupTaskAction act, int gTC, InputTaskData* data, int numData)
    {
        UTL_DeviceSetupStruct setup;
        setup.UniqueID = uId;
        setup.Action = act;
        setup.GlobalTransactionCount = gTC;
        for (int ii = 0; ii < numData; ++ii) {
            UTL_DeviceSetupTask task;
            task.TaskEnum = data[ii].taskEnum;
            task.Pins = PinML(data[ii].pins);
            task.Value = data[ii].value;
            task.RtvFlag = data[ii].rtvFlag;
            task.TransactionCount = data[ii].tc;
            task.CxtInfo = "CxtInfo NotDefined";

            setup.Tasks.push_back(task);
        }
        return (setup);
    }

#ifdef UNUSED_CODE
    void PrepDigital (PinML Pins, PinML ForceFailPins)
    {
        TMResultM local_result = TM_PASS;
    
        DIGITAL.SetVol (Pins, 1.3_V);
        DIGITAL.SetVoh (Pins, 1.8_V);
        DIGITAL.SetVref (Pins, 1.5_V);
        if ((ForceFailPins != UTL_VOID) && (ActiveSites.IsSiteEnabled(SITE_2))) {
            FloatM fail_val = -200_mV;
            fail_val[SITE_2] = -1_V;
            DIGITAL.SetVol (ForceFailPins, fail_val);
        }
    }
#endif

#ifdef UNUSED_CODE
    void presetModeState(const UTL::PinML &pins)
    {
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
        DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
    }
#endif

#ifdef UNUSED_CODE
    unsigned short convertVoltToHex(double voltage, double lsb)
    {
        const double voltageOffsetForZero = -1.4;
        return (((voltage - voltageOffsetForZero)/lsb) + 0.5);
    }
#endif

    // bool CheckVil(const UTL::PinML &pins, double value)
    // {
    //     int expect = convertVoltToHex(value, DRL_REF_VAL_LSB);
    //     cout << "CheckVil(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
    //     return UT_DEBUG::checkRegister(pins, "DRL_REF", DRL_REF, DRL_REF_VAL, DRL_REF_VAL_OFFSET, expect) &&
    //             UT_DEBUG::checkClose(pins, value, DIGITAL.GetVil(pins), 0.01);
    // }

    // bool CheckVih(const UTL::PinML &pins, double value)
    // {
    //     int expect = convertVoltToHex(value, DRH_REF_VAL_LSB);
    //     cout << "CheckVih(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
    //     return UT_DEBUG::checkRegister(pins, "DRH_REF", DRH_REF, DRH_REF_VAL, DRH_REF_VAL_OFFSET, expect) &&
    //             UT_DEBUG::checkClose(pins, value, DIGITAL.GetVih(pins), 0.01);
    // }

    // bool CheckVol(const UTL::PinML &pins, double value)
    // {
    //     int expect = convertVoltToHex(value, CMPL_TH_REF_VAL_LSB);
    //     cout << "CheckVol(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
    //     return UT_DEBUG::checkRegister(pins, "CMPL_TH_REF", CMPL_TH_REF, CMPL_TH_REF_VAL, CMPL_TH_REF_VAL_OFFSET, expect) &&
    //             UT_DEBUG::checkClose(pins, value, DIGITAL.GetVol(pins), 0.01);
    // }

    // bool CheckVoh(const UTL::PinML &pins, double value)
    // {
    //     int expect = convertVoltToHex(value, CMPH_TH_REF_VAL_LSB);
    //     cout << "CheckVoh(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
    //     return UT_DEBUG::checkRegister(pins, "CMPH_TH_REF", CMPH_TH_REF, CMPH_TH_REF_VAL, CMPH_TH_REF_VAL_OFFSET, expect) &&
    //             UT_DEBUG::checkClose(pins, value, DIGITAL.GetVoh(pins), 0.01);
    // }

    // bool CheckRlv(const UTL::PinML &pins, double value)
    // {
    //     static const int RESISTOR_LOAD_COUNT = 4;
    //     struct RlvRes
    //     {
    //         double rlv;
    //         unsigned int res_bits;
    //     };
    //     const RlvRes rlv_res[RESISTOR_LOAD_COUNT] =
    //     {
    //         {680.0,    0x0009},
    //         {820.0,    0x000A},
    //         {1000.0,   0x000B},
    //         {4200.0,   0x000C}
    //     };

    //     int expect(rlv_res[RESISTOR_LOAD_COUNT-1].res_bits);
    //     for (int i = 0 ; i < RESISTOR_LOAD_COUNT; ++i) {
    //         if (value <=  rlv_res[i].rlv + std::numeric_limits<double>::epsilon()) {
    //             expect = rlv_res[i].res_bits;
    //             break;
    //         }
    //     }

    //     cout << "CheckRlv(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
    //     return UT_DEBUG::checkRegister(pins, "RLOAD_VAL", RLOAD_VAL, RLOAD_VAL_RES, RLOAD_VAL_RES_OFFSET, expect) &&
    //             UT_DEBUG::checkClose(pins, value, DIGITAL.GetRlv(pins), 0.01);
    // }

    // bool CheckVref(const UTL::PinML &pins, double value)
    // {
    //     int expect = convertVoltToHex(value, VTERM_REF_VAL_LSB);
    //     cout << "CheckVref(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
    //     return UT_DEBUG::checkRegister(pins, "VTERM_REF", VTERM_REF, VTERM_REF_VAL, VTERM_REF_VAL_OFFSET, expect) &&
    //             UT_DEBUG::checkClose(pins, value, DIGITAL.GetVref(pins), 0.01);
    // }

#ifdef UNUSED_CODE
    bool CheckDriveMode(const UTL::PinML &pins, DIGITAL_DRV_MODE value)
    {
        return UT_DEBUG::checkEqual(pins, value, DIGITAL.GetDriveMode(pins));
    }
#endif

#ifdef UNUSED_CODE
    bool CheckCmpMode(const UTL::PinML &pins, DIGITAL_CMP_MODE value)
    {
        return UT_DEBUG::checkEqual(pins, value, DIGITAL.GetCompareMode(pins));
    }
#endif

#ifdef UNUSED_CODE
    bool CheckLoadMode(const UTL::PinML &pins, DIGITAL_LOAD_MODE value)
    {
        return UT_DEBUG::checkEqual(pins, value, DIGITAL.GetLoadMode(pins));
    }
#endif

#ifdef UNUSED_CODE
    bool CheckDriveState(const UTL::PinML &pins, DIGITAL_DRV_STATE value)
    {
        // DriveState can only validate Cache, the register should be verified on hardware
        return UT_DEBUG::checkEqual(pins, value, DIGITAL.GetDriveState(pins));
    }
#endif

#ifdef UNUSED_CODE
    bool CheckCmpState(const UTL::PinML& pins, DIGITAL_CMP_STATE expectedState)
    {        
        DigitalCmpStateM1D cmpState;
        DIGITAL.ReadCompareState(pins, cmpState, DIGITAL_CMP_STATE_REVERSE);
        return UT_DEBUG::checkEqual(pins, expectedState, cmpState);
    }
#endif

    std::recursive_mutex &mtx() {
        static std::recursive_mutex *instance(new std::recursive_mutex);
        return *instance;
    }

    static utl_HWAttr &GetPDHWAttrFilter()
    {
        static utl_HWAttr DigitalFilter;
        if (DigitalFilter.GetNumHWTypes() == 0) {
            std::lock_guard<std::recursive_mutex> lock(mtx());
            if (DigitalFilter.GetNumHWTypes() == 0) {
                DigitalFilter.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x));
                DigitalFilter.DisableInvalidPins();
            }
        }
        return DigitalFilter;
    }
    
    int32 getTotalCycleCountFunc(const PinML& pins, const int32 simVal)
    {
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        ipins.SetFilter(GetPDHWAttrFilter());
        const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
        LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
        LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
        reg.setResource(*segItr);
        const int regAddr = FCC_TSTCB;
        int32 val = reg.read(regAddr);
        if (IsSim()) val = simVal;
        return val;
    }

    void resetDCLState(const PinML& pins)
    {
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
    }

#ifdef UNUSED_CODE
    void EnableLookbackFails()
    {
        LTXC::Core::Register &reg = LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister();
        PinML AllPins("DIG1Pins");                               
    
        utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
        // Disable NULL_PINS and pins not of this hwType
        iPins.SetFilter(GetPDHWAttrFilter());
        const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
        int numPins = iPins.GetNumPins();
        for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
            for (int pindex = 0; pindex < numPins; pindex++) {
                const utl_PinSRec pinRec = iPins.GetFilteredPinRec(*si, pindex);
                int tchannel = pinRec.GetBoardChannel();
                const LTXC::Core::ResourceItem &rsrc(pinRec.GetTesterBusResourceItem());
                reg.setResource(rsrc);
            
                reg.write(PSR_MODE_STB, 0x2);  // normal mode
            
                if ((tchannel % 2) == 0) {
                    // make even channels drive - disable the loopback mode, mask stobe
                    reg.write(TG_MODE_STB, 0x47);  // even channel drive - disable lookback mode, mask strobe
                }
                else {
                    // odd channels compare - enable loopback
                    reg.write(TG_MODE_STB, 0x64);  // odd channel compare - enable lookback mode
                }
            }
        }
    }
#endif

    TMResultM CheckConnectionResistance (PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, FloatS FI2, FloatM FromIRange, FloatM ToIRange)
    {
        TMResultM test_result = TM_PASS;
        TMResultM local_result = TM_PASS;
        
        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }
        if (FI1 == UTL_VOID)
            FI1 = 1 mA;
        if (FI2 == UTL_VOID)
            // TODO: put back this line and remove the next line when FW supports power consumption
            //FI2 = 3 mA;
            FI2 = 2 mA;
        std::stringstream forceCurrentInfo;
        forceCurrentInfo << "CheckConnectionResistance(FromPins = " << FromPins << ", ToPins = " << ToPins << ", LoLimit = " << LoLimit << ", HiLimit = " << HiLimit << ", FI1 = " << FI1 << ", FI2 = " << FI2 << ")";
        //DLOG.DebugText(forceCurrentInfo.str().c_str());
        
        // Set all pins to V mode (0V)
        DIGITAL.SetInstrumentMode(DrivePins, "GX1:PWRMODE:HISPEED");
        DIGITAL.Connect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveMode(FromPins + ToPins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode (DrivePins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetLoadMode (MeasPins, DIGITAL_LD_MODE_RLOAD);
        DIGITAL.SetVref(FromPins + ToPins, 0.0_V);

        // Initialize all the pins, before the measurement
        VI.InitializeMeasure(FromPins + ToPins);
        // Connect the VI
        VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set the measurement parameters
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureSamples(FromPins + ToPins, 128);

        // Set up for ToPins
        // Force 0V on 4 mA range. Do not measure
        VI.ForceV(ToPins, 0.0);
        VI.SetMeasureIRange(ToPins, ToIRange);
        VI.SetMeasureVRange(FromPins, -1.0); // using -2V range since some measured values can be negative

        // Setup for FromPins (1st measurement)
        // Force FI1 (1 mA) on 4 mA range,  Measure Voltage, save M1 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI1, FromIRange, 5.7_V, -1.0_V);
        TIME.Wait(200e-3);
        FloatM1D ResultsAtFI1;
        FloatM simValue1(8*FI1); // 8 Ohm * 1mA = 8mV
        VI.MeasureVAverage(FromPins, ResultsAtFI1, simValue1);
        FloatM1D expVminValAtFI1(FromPins.GetNumPins(), -0.25);
        FloatM1D expVmaxValAtFI1(FromPins.GetNumPins(), +0.25);
        local_result = DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, 1000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, -11001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI1");
        }

        // Setup for FromPins (2nd measurement)
        // Force FI2 (3 mA) on 4 mA range,  Measure Voltage,  save M2 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI2, FromIRange, 5.7_V, -1.0_V);
        TIME.Wait(200e-3);
        FloatM1D ResultsAtFI2;
        FloatM simValue2(8*FI2); // 8 Ohm * 3mA = 24mV
        VI.MeasureVAverage(FromPins, ResultsAtFI2, simValue2);
        FloatM1D expVminValAtFI2(FromPins.GetNumPins(), -0.25);
        FloatM1D expVmaxValAtFI2(FromPins.GetNumPins(), +0.25);
        local_result = DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, 2000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, -12001, ER_PASS, true);   
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);

        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI2");
        }

        // Compute the resitance
        FloatM1D Resistance(FromPins.GetNumPins(), 0);
        Resistance = (ResultsAtFI2 - ResultsAtFI1) / (FI2 - FI1);
        FloatM1D expRminVal(FromPins.GetNumPins(), LoLimit);
        FloatM1D expRmaxVal(FromPins.GetNumPins(), HiLimit);
        local_result = DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, 3000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, -13001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - Resistance");
        }

        // Disconnect the VI
        VI.Disconnect(FromPins + ToPins);

        // Disconnect the DIGITAL
        DIGITAL.Disconnect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        TestProg.SetDatalogFilter(saved_dlog_filter);

        return (test_result);
    }
}

// must be the first test
TEST(LoadBoardCheck)
{
    //setenv("FAIL_ON_LOADBOARD_MISMATCH", "1", 1);
    if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP") {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1677, 00, 01))); // LTXC_PHX_MAINSTREET_VTAP5
    } else {
        // The PD3x SQA Finger Board (part # 974-1841) is assembled in the DMDx 50 OHM Fixture Board for SQA testing
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6436, 0, 100))); // LTXC_50 OHM Fixture Board
    }
}

// SetupInfo: AdapterBoard, Loadboard and other common setup information
TEST(SetupInfo)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 0;

    displayPins("ALLPins");
}

TEST(OpenShorts)
{
    using namespace UT_DEBUG;
    PrintTestName();

    systemFail = false;
    if (!DBDone) {
        cout << "Skipping" << endl;
        return;
    }

    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatM LoLimit(2), HiLimit(25);
    FloatM LoLimit(0), HiLimit(25);

    FloatS DriveI1(1 mA);
    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatS DriveI2(3 mA);
    FloatS DriveI2(2 mA);
    FloatM DriveIRange(4 mA), CompIRange(4 mA);
    
    TMResultM CheckDIG = CheckConnectionResistance (InPins1+InPins2, OutPins1+OutPins2, LoLimit, HiLimit, DriveI1, DriveI2, DriveIRange, CompIRange);
    CHECK(CheckDIG == TM_PASS);

    FloatS CompI1(1 mA);
    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatS CompI2(4 mA);    
    FloatS CompI2(2 mA);
    TMResultM CheckPD = CheckConnectionResistance (OutPins1+OutPins2, InPins1+InPins2, LoLimit, HiLimit, CompI1, CompI2, CompIRange, DriveIRange);
    CHECK(CheckPD == TM_PASS);
    
    if ((CheckDIG != TM_PASS) || (CheckPD != TM_PASS)) {
        systemFail = true;
    }
    ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed    
}

TEST(DeviceSetupLevelsRlvTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 50;

    DIGITAL.SetLoadMode(pdPins,DIGITAL_LD_MODE_RLOAD);
    DIGITAL.Connect(pdPins, DIGITAL_DCL_TO_DUT);

    VI.ForceV(gxPins, 0.0_V);
    VI.Connect(gxPins, VI_TO_DUT, VI_MODE_LOCAL);

    InputTaskData levelsSetup1[] = {
        // taskEnum                                  , pins            , value             , rtv  , tc
        // ------------------------------------------, ----------------, ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Rlv               , "pdPins"      , FloatM("3000Ohms"), false, 1 }     
    };
    
    DIGITAL.SetVref(pdPins, 0_V);
    UTL_DeviceSetupStruct levelsDeviceSetup1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup1, sizeof(levelsSetup1) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup1, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup1, UTL_DeviceSetupTaskAction::EXECUTE));

    VI.ForceV(gxPins, 5.4_V);
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , 1.8e-3);
        VERBOSE_CHECK_CLOSE(gxPins, 1.8e-3, measIResult, .35*(1.8e-3));
    }

    InputTaskData levelsSetup2[] = {
        // taskEnum                                  , pins            , value             , rtv  , tc
        // ------------------------------------------, ----------------, ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Rlv               , "pdPins"      , FloatM(   "350Ohms"), false, 1 }      
    };
    
    UTL_DeviceSetupStruct levelsDeviceSetup2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup2, sizeof(levelsSetup2) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup2, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup2, UTL_DeviceSetupTaskAction::EXECUTE));

    VI.ForceV(gxPins, 0.56_V);
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , 1.6e-3);
        VERBOSE_CHECK_CLOSE(gxPins, 1.6e-3, measIResult, .35*(1.6e-3));
    }

    InputTaskData levelsSetup3[] = {
        // taskEnum                                  , pins            , value             , rtv  , tc
        // ------------------------------------------, ----------------, ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Rlv               , "pdPins"      , FloatM(  "3000Ohms"), false, 1 }     
    };

    DIGITAL.SetVref(pdPins, 7.0_V);
    UTL_DeviceSetupStruct levelsDeviceSetup3 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup3, sizeof(levelsSetup3) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup3, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup3, UTL_DeviceSetupTaskAction::EXECUTE));

    VI.ForceV(gxPins, 3.4_V);
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , -1.2e-3);
        VERBOSE_CHECK_CLOSE(gxPins, -1.2e-3, measIResult, .35*(-1.2e-3));
    }

    InputTaskData levelsSetup4[] = {
        // taskEnum                                  , pins            , value             , rtv  , tc
        // ------------------------------------------, ----------------, ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Rlv               , "pdPins"      , FloatM(   "350Ohms"), false, 1 }      
    };

    DIGITAL.SetVref(pdPins, 5.0_V);
    UTL_DeviceSetupStruct levelsDeviceSetup4 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup4, sizeof(levelsSetup4) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup4, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup4, UTL_DeviceSetupTaskAction::EXECUTE));

    VI.ForceV(gxPins, 4.51_V);
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , -1.4e-3);
        VERBOSE_CHECK_CLOSE(gxPins, -1.4e-3, measIResult, .35*(-1.4e-3));
    }

    VI.Disconnect(gxPins);
    DIGITAL.Disconnect(pdPins, DIGITAL_DCL_TO_DUT);

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup1, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup2, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup3, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup4, UTL_DeviceSetupTaskAction::CLEAR));
}

TEST(DeviceSetupLevelsIolIohTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 60;

    DIGITAL.SetLoadMode(pdPins,DIGITAL_LD_MODE_ACTIVE_LOAD);
    DIGITAL.Connect(pdPins, DIGITAL_DCL_TO_DUT);

    VI.ForceV(gxPins, 0.0_V);
    VI.Connect(gxPins, VI_TO_DUT, VI_MODE_LOCAL);
 
    VI.ForceV(gxPins, 5.0_V);
    DIGITAL.SetVref(pdPins, 2.5_V);
    InputTaskData levelsSetup1[] = {
        // taskEnum                                  , pins            , value             , rtv  , tc
        // ------------------------------------------, ----------------, ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Iol               , "pdPins"        , FloatM(   "1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "pdPins"        , FloatM(  "-1.3mA"), false, 1 }       
    };
    
    UTL_DeviceSetupStruct levelsDeviceSetup1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup1, sizeof(levelsSetup1) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup1, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup1, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , 1.3e-3);
        VERBOSE_CHECK_CLOSE(gxPins, 1.3e-3, measIResult, .35*(1.3e-3));
    }

    InputTaskData levelsSetup2[] = {
        // taskEnum                                  , pins            , value             , rtv  , tc
        // ------------------------------------------, ----------------, ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Ioh               , "pdPins"        , FloatM(   "-1.5mA"), false, 1 }
    
    };
    
    UTL_DeviceSetupStruct levelsDeviceSetup2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup2, sizeof(levelsSetup2) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup2, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup2, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , 1.5e-3);
        VERBOSE_CHECK_CLOSE(gxPins, 1.5e-3, measIResult, .35*(1.5e-3));
    }

    VI.ForceV(gxPins, 0_V);
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , -1.3e-3);
        VERBOSE_CHECK_CLOSE(gxPins, -1.3e-3, measIResult, .35*(-1.3e-3));
    }

    InputTaskData levelsSetup3[] = {
        // taskEnum                                  , pins            , value             , rtv  , tc
        // ------------------------------------------, ----------------, ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Iol               , "pdPins"        , FloatM(   "1.6mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "pdPins"        , FloatM(  "-1.3mA"), false, 1 }    

    };
    
    UTL_DeviceSetupStruct levelsDeviceSetup3 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup3, sizeof(levelsSetup3) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup3, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup3, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , -1.6e-3);
        VERBOSE_CHECK_CLOSE(gxPins, -1.6e-3, measIResult, .35*(-1.6e-3));
    }

    InputTaskData levelsSetup4[] = {
        // taskEnum                                  , pins             , value             , rtv  , tc
        // ------------------------------------------, ---------------- , ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Iol               , "pdPins"         , FloatM(   "1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "pdPins-OutPins1", FloatM(  "-1.6mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "OutPins1"       , FloatM(  "-1.2mA"), false, 1 }        
    };
    
    UTL_DeviceSetupStruct levelsDeviceSetup4 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup4, sizeof(levelsSetup4) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup4, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup4, UTL_DeviceSetupTaskAction::EXECUTE));

    VI.ForceV(gxPins, 5.0_V);
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins-InPins1,  measIResult , 1.6e-3);
        VERBOSE_CHECK_CLOSE(gxPins-InPins1, 1.6e-3, measIResult, .35*(1.6e-3));

        VI.MeasureIAverage(InPins1,  measIResult , 1.2e-3);
        VERBOSE_CHECK_CLOSE(InPins1, 1.2e-3, measIResult, .35*(1.2e-3));
    }

    VI.Disconnect(gxPins);
    DIGITAL.Disconnect(pdPins, DIGITAL_DCL_TO_DUT);

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup1, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup2, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup3, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup4, UTL_DeviceSetupTaskAction::CLEAR));
}

TEST(DeviceSetupLevelsVrefVolVohTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 70;

    DigitalCmpStateM1D cmpState(pdPins.GetNumPins());
    DigitalCmpStateM1D expState(pdPins.GetNumPins());

    DIGITAL.SetLoadMode(pdPins, DIGITAL_LD_MODE_RLOAD);
    DIGITAL.SetCompareMode(pdPins, DIGITAL_CMP_MODE_PATTERN);
    DIGITAL.Connect(pdPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetRlv(pdPins, 3000_Ohm);

    InputTaskData levelsSetup1[] = {
        // taskEnum                                  , pins             , value             , rtv  , tc
        // ------------------------------------------, ---------------- , ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vref               , "pdPins"        , FloatM(    "1.7V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol                , "pdPins"        , FloatM(    "0.4V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh                , "pdPins"        , FloatM(    "1.5V"), false, 1 }        
    };
    
    UTL_DeviceSetupStruct levelsDeviceSetup1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup1, sizeof(levelsSetup1) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup1, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup1, UTL_DeviceSetupTaskAction::EXECUTE));
    
    expState = DIGITAL_CMP_STATE_HIGH;
    DIGITAL.ReadCompareState(pdPins, cmpState, expState);
    VERBOSE_CHECK_EQUAL(pdPins, expState, cmpState);

    InputTaskData levelsSetup2[] = {
        // taskEnum                                  , pins             , value             , rtv  , tc
        // ------------------------------------------, ---------------- , ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vref               , "pdPins"        , FloatM(    "0.2V"), false, 1 }      
    };
    
    UTL_DeviceSetupStruct levelsDeviceSetup2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup2, sizeof(levelsSetup2) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup2, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup2, UTL_DeviceSetupTaskAction::EXECUTE));
    
    expState = DIGITAL_CMP_STATE_LOW;
    DIGITAL.ReadCompareState(pdPins, cmpState, expState);
    VERBOSE_CHECK_EQUAL(pdPins, expState, cmpState);

    InputTaskData levelsSetup3[] = {
        // taskEnum                                  , pins             , value             , rtv  , tc
        // ------------------------------------------, ---------------- , ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vref               , "pdPins"        , FloatM(    "1.0V"), false, 1 }      
    };
    
    UTL_DeviceSetupStruct levelsDeviceSetup3 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup3, sizeof(levelsSetup3) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup3, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup3, UTL_DeviceSetupTaskAction::EXECUTE));
    
    expState = DIGITAL_CMP_STATE_FLOAT;
    DIGITAL.ReadCompareState(pdPins, cmpState, expState);
    VERBOSE_CHECK_EQUAL(pdPins, expState, cmpState);

    InputTaskData levelsSetup4[] = {
        // taskEnum                                  , pins             , value             , rtv  , tc
        // ------------------------------------------, ---------------- , ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Voh               , "pdPins"         , FloatM(    "0.8V"), false, 1 }      
    };
    
    UTL_DeviceSetupStruct levelsDeviceSetup4 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup4, sizeof(levelsSetup4) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup4, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup4, UTL_DeviceSetupTaskAction::EXECUTE));
    
    expState = DIGITAL_CMP_STATE_HIGH;
    DIGITAL.ReadCompareState(pdPins, cmpState, expState);
    VERBOSE_CHECK_EQUAL(pdPins, expState, cmpState);

    InputTaskData levelsSetup5[] = {
        // taskEnum                                  , pins             , value             , rtv  , tc
        // ------------------------------------------, ---------------- , ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vol               , "pdPins"         , FloatM(    "1.2V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "pdPins"         , FloatM(    "1.7V"), false, 1 }      
    };
    
    UTL_DeviceSetupStruct levelsDeviceSetup5 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup5, sizeof(levelsSetup5) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup5, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup5, UTL_DeviceSetupTaskAction::EXECUTE));
    
    expState = DIGITAL_CMP_STATE_LOW;
    DIGITAL.ReadCompareState(pdPins, cmpState, expState);
    VERBOSE_CHECK_EQUAL(pdPins, expState, cmpState);

    InputTaskData levelsSetup6[] = {
        // taskEnum                                  , pins             , value             , rtv  , tc
        // ------------------------------------------, ---------------- , ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vref              , "OutPins1"       , FloatM(    "1.7V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "pdPins-OutPins1", FloatM(    "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "pdPins"         , FloatM(    "0.4V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "pdPins"         , FloatM(    "1.5V"), false, 1 }        
    };
    
    UTL_DeviceSetupStruct levelsDeviceSetup6 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup6, sizeof(levelsSetup6) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup6, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("pdPins", levelsDeviceSetup6, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        DigitalCmpStateM1D cmpState1(pdPins.GetNumPins()-OutPins1.GetNumPins());
        DigitalCmpStateM1D expState1(pdPins.GetNumPins()-OutPins1.GetNumPins());

        DigitalCmpStateM1D cmpState2(OutPins1.GetNumPins());
        DigitalCmpStateM1D expState2(OutPins1.GetNumPins());

        expState1 = DIGITAL_CMP_STATE_FLOAT;
        DIGITAL.ReadCompareState(pdPins-OutPins1, cmpState1, expState1);
        VERBOSE_CHECK_EQUAL(pdPins-OutPins1, expState1, cmpState1);

        expState2 = DIGITAL_CMP_STATE_HIGH;
        DIGITAL.ReadCompareState(OutPins1, cmpState2, expState2);
        VERBOSE_CHECK_EQUAL(OutPins1, expState2, cmpState2);
    }

    DIGITAL.Disconnect(pdPins, DIGITAL_DCL_TO_DUT);

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup1, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup2, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup3, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup4, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup5, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, levelsDeviceSetup6, UTL_DeviceSetupTaskAction::CLEAR));
}

TEST(DeviceSetupLevelsRtvTaskTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 80;

    PinML PG1("PG1");
    PinML PG2("PG2");
    PinML PG3("PG3");

    DigitalCmpStateM1D cmpState(PG1.GetNumPins());
    DigitalCmpStateM1D expState(PG1.GetNumPins());

    DIGITAL.SetLoadMode(pdPins, DIGITAL_LD_MODE_RLOAD);
    DIGITAL.SetCompareMode(pdPins, DIGITAL_CMP_MODE_PATTERN);
    DIGITAL.Connect(pdPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetRlv(pdPins, 3000_Ohm);

    InputTaskData levelsSetup1[] = {
        //                     taskEnum,    pins,            value,   rtv, tc
        // ---------------------------- ,  ------, ----------------, -----, --
        {  UTL_DeviceSetupTaskEnum::Vol ,   "PG1", FloatM(    "0V"), true , 1 },
        {  UTL_DeviceSetupTaskEnum::Voh ,   "PG1", FloatM(    "3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vref,   "PG1", FloatM(  "2.7V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol ,   "PG2", FloatM(    "1V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh ,   "PG2", FloatM(    "5V"), true , 1 },
        {  UTL_DeviceSetupTaskEnum::Vref,   "PG2", FloatM(  "3.0V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol ,   "PG3", FloatM(    "0.7V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh ,   "PG3", FloatM(    "1.5V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vref,   "PG3", FloatM(  "2.6V"), true, 1 }
    };

    UTL_DeviceSetupStruct levelsDeviceSetup1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup1, sizeof(levelsSetup1) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1+PG2+PG3", levelsDeviceSetup1, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1+PG2+PG3", levelsDeviceSetup1, UTL_DeviceSetupTaskAction::EXECUTE));

    expState = DIGITAL_CMP_STATE_FLOAT;
    DIGITAL.ReadCompareState(PG1, cmpState, expState);
    VERBOSE_CHECK_EQUAL(PG1, expState, cmpState);

    expState = DIGITAL_CMP_STATE_FLOAT;
    DIGITAL.ReadCompareState(PG2, cmpState, expState);
    VERBOSE_CHECK_EQUAL(PG2, expState, cmpState);

    expState = DIGITAL_CMP_STATE_HIGH;
    DIGITAL.ReadCompareState(PG3, cmpState, expState);
    VERBOSE_CHECK_EQUAL(PG3, expState, cmpState);

    InputTaskData levelsSetup2[] = {
        //                     taskEnum,    pins,            value,   rtv, tc
        // ---------------------------- ,  ------, ----------------, -----, --
        {  UTL_DeviceSetupTaskEnum::Vol ,   "PG1", FloatM(    "2.8V"), true , 1 },
        {  UTL_DeviceSetupTaskEnum::Voh ,   "PG1", FloatM(    "3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vref,   "PG1", FloatM(  "2.7V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol ,   "PG2", FloatM(    "1V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh ,   "PG2", FloatM(    "2.5V"), true , 1 },
        {  UTL_DeviceSetupTaskEnum::Vref,   "PG2", FloatM(  "3.0V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol ,   "PG3", FloatM(    "0.7V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh ,   "PG3", FloatM(    "1.5V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vref,   "PG3", FloatM(  "1.0V"), true, 1 }
    };

    UTL_DeviceSetupStruct levelsDeviceSetup2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup2, sizeof(levelsSetup2) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1+PG2+PG3", levelsDeviceSetup2, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1+PG2+PG3", levelsDeviceSetup2, UTL_DeviceSetupTaskAction::EXECUTE));

    expState = DIGITAL_CMP_STATE_LOW;
    DIGITAL.ReadCompareState(PG1, cmpState, expState);
    VERBOSE_CHECK_EQUAL(PG1, expState, cmpState);

    expState = DIGITAL_CMP_STATE_HIGH;
    DIGITAL.ReadCompareState(PG2, cmpState, expState);
    VERBOSE_CHECK_EQUAL(PG2, expState, cmpState);

    expState = DIGITAL_CMP_STATE_FLOAT;
    DIGITAL.ReadCompareState(PG3, cmpState, expState);
    VERBOSE_CHECK_EQUAL(PG3, expState, cmpState);

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(PG1+PG2+PG3, levelsDeviceSetup1, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(PG1+PG2+PG3, levelsDeviceSetup2, UTL_DeviceSetupTaskAction::CLEAR));
}

TEST(DeviceSetupLoadModeTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 500;

    PinML gxPins("InPins1+InPins2");
    PinML pdPins("OutPins1+OutPins2");

    //Modes devicesetup tasks
    InputTaskData LoadOffSetup[] = {
        // taskEnum                                  , pins               , value                                  , rtv  , tc
        // ------------------------------------------, -------------------, ---------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::LoadMode          , "OutPins1+OutPins2", DSLoadModeM(DS_LoadMode::Off)          , false, 1 },
    };

    UTL_DeviceSetupStruct LoadOffDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, LoadOffSetup, sizeof(LoadOffSetup) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadOffDeviceSetup, UTL_DeviceSetupTaskAction::PREP));

    InputTaskData LoadActiveSetup[] = {
        // taskEnum                                  , pins               , value                                  , rtv  , tc
        // ------------------------------------------, -------------------, ---------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::LoadMode          , "OutPins1+OutPins2", DSLoadModeM(DS_LoadMode::Active)       , false, 1 },
    };

    UTL_DeviceSetupStruct LoadActiveDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, LoadActiveSetup, sizeof(LoadActiveSetup) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadActiveDeviceSetup, UTL_DeviceSetupTaskAction::PREP));

    InputTaskData LoadRLoadSetup[] = {
        // taskEnum                                  , pins               , value                                  , rtv  , tc
        // ------------------------------------------, -------------------, ---------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::LoadMode          , "OutPins1+OutPins2", DSLoadModeM(DS_LoadMode::Rload)        , false, 1 },
    };

    UTL_DeviceSetupStruct LoadRLoadDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, LoadRLoadSetup, sizeof(LoadRLoadSetup) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadRLoadDeviceSetup, UTL_DeviceSetupTaskAction::PREP));


    //DIGITAL.SetVol(PG_12p5V, 0.0_V);
    //DIGITAL.SetVoh(PG_12p5V, 0.4_V);
    DIGITAL.SetIohIol(pdPins, -1.3_mA, 1.3_mA, 2.5_V);
    DIGITAL.SetLoadMode(pdPins,DIGITAL_LD_MODE_OFF);
    DIGITAL.Connect(pdPins, DIGITAL_DCL_TO_DUT);

    VI.ForceV(gxPins, 0.0_V);
    VI.Connect(gxPins, VI_TO_DUT, VI_MODE_LOCAL);

    VI.ForceV(gxPins, 5_V);

    //Active Load test
    subTestHeader("LoadMode Active, Off Test");
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadActiveDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , 1.3e-3);
        VERBOSE_CHECK_CLOSE(gxPins, 1.3e-3, measIResult, .35*(1.3e-3));
    }
    Breakpoint("After active load test sinking");

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadOffDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , 0);
        VERBOSE_CHECK_CLOSE(gxPins, 0, measIResult, 1.0e-3);
    }
    Breakpoint("After load off test");

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadActiveDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , 1.3e-3);
        VERBOSE_CHECK_CLOSE(gxPins, 1.3e-3, measIResult, .35*(1.3e-3));
    }
    Breakpoint("After active load test sinking restore");

    VI.ForceV(gxPins, 0_V);

    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , -1.3e-3);
        VERBOSE_CHECK_CLOSE(gxPins, -1.3e-3, measIResult, .35*(-1.3e-3));
    }
    Breakpoint("After active load test sourcing");

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadOffDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , 0);
        VERBOSE_CHECK_CLOSE(gxPins, 0, measIResult, 1.0e-3);
    }
    Breakpoint("After load off test");


    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadActiveDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , -1.3e-3);
        VERBOSE_CHECK_CLOSE(gxPins, -1.3e-3, measIResult, .35*(-1.3e-3));
    }
    Breakpoint("After active load test sourcing restore");

    //Test RLoad and Load Off DeviceSetup task
    subTestHeader("LoadMode RLoad, Off Test");
    DIGITAL.SetRlv(pdPins, 3000_Ohm);
    VI.ForceV(gxPins, 5.4_V);

    DIGITAL.SetVref(pdPins, 0.0_V);

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadRLoadDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , 1.8e-3);
        VERBOSE_CHECK_CLOSE(gxPins, 1.8e-3, measIResult, .35*(1.8e-3));
    }
    Breakpoint("After Rload test sinking");

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadOffDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , 0);
        VERBOSE_CHECK_CLOSE(gxPins, 0, measIResult, 1.0e-3);
    }
    Breakpoint("After load off");

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadRLoadDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , 1.8e-3);
        VERBOSE_CHECK_CLOSE(gxPins, 1.8e-3, measIResult, .35*(1.8e-3));
    }
    Breakpoint("After Rload test sinking restore");

    DIGITAL.SetVref(pdPins, 9.6_V);
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , -1.4e-3);
        VERBOSE_CHECK_CLOSE(gxPins, -1.4e-3, measIResult, .35*(1.4e-3));
    }
    Breakpoint("After Rload test source");

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadOffDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , 0);
        VERBOSE_CHECK_CLOSE(gxPins, 0, measIResult, 1.0e-3);
    }
    Breakpoint("After load off");

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadRLoadDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    {
        FloatM1D measIResult; 
        VI.InitializeMeasure(gxPins);
        VI.SetMeasureSamples(gxPins, 10);

        VI.MeasureIAverage(gxPins,  measIResult , -1.4e-3);
        VERBOSE_CHECK_CLOSE(gxPins, -1.4e-3, measIResult, .35*(1.4e-3));
    }
    Breakpoint("After Rload test source restore");

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadActiveDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadOffDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(pdPins, LoadRLoadDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));

    VI.Disconnect(gxPins);
    DIGITAL.Disconnect(pdPins, DIGITAL_DCL_TO_DUT);
}

TEST(DeviceSetupPinCompareModeTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 600;

    PinML Pins("DIG1Pins");
    PinML TestPins("C022+C023+C024");
    StringS PatternName("PatFail");
    int CycleCounterNum = 234;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "DIGSetup1", "diag_levels");
    RunTime.GetActivePatternSetup().SetActivePins(TestPins);
    CHECK(setupObjects.Valid());
    DIGITAL.Connect(Pins, DIGITAL_DCL_TO_DUT);

    Breakpoint("BeforeTest");

    // Set the TestPins as active pins for functional failure
    PatternSetup ActivePatSetup = RunTime.GetActivePatternSetup();
    if (ActivePatSetup.Valid()) {
        ActivePatSetup.SetActivePins(TestPins);
    }

    {
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, CycleCounterNum);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 24);
        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 24);
        checkEqual(TestPins, ExpectFailCount, FailCount);

        Breakpoint("AfterTest");
    }

    // Set the compare mode to MASK failure on TestPins
    InputTaskData pinModeSetup2[] = {
        // taskEnum                                  , pins               , value                                  , rtv  , tc
        // ------------------------------------------, -------------------, ---------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::CompareMode       , "C022+C023+C024"   , DSCompareModeM(DS_CompareMode::Mask)   , false, 1 },
    };
    UTL_DeviceSetupStruct pinModeDeviceSetup2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup2, sizeof(pinModeSetup2) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup2, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup2, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        // Perform pattern execution (expect no fail on TestPins)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, CycleCounterNum);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        if (ActiveSites.IsSiteEnabled(SITE_1)) ExpectFailCount[SITE_1] = 0;
        if (ActiveSites.IsSiteEnabled(SITE_2)) ExpectFailCount[SITE_2] = 0;
        if (ActiveSites.IsSiteEnabled(SITE_3)) ExpectFailCount[SITE_3] = 0;

        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        checkEqual(TestPins, ExpectFailCount, FailCount);
        Breakpoint("AfterTest");
    }

    DIGITAL.SetCompareMode(DIG1Pins, DIGITAL_CMP_MODE_PATTERN); 

    // Set the compare mode to MASK failure on C022
    InputTaskData pinModeSetup3[] = {
        // taskEnum                                  , pins               , value                                  , rtv  , tc
        // ------------------------------------------, -------------------, ---------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::CompareMode       , "C022"             , DSCompareModeM(DS_CompareMode::Mask)   , false, 1 },
    };
    UTL_DeviceSetupStruct pinModeDeviceSetup3 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup3, sizeof(pinModeSetup3) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup3, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup3, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        // Perform pattern execution (expect fails only on C023 and C024)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, CycleCounterNum);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        if (ActiveSites.IsSiteEnabled(SITE_1)) {
            ExpectFailCount[SITE_1][0] = 0;
            ExpectFailCount[SITE_1][1] = 24;
            ExpectFailCount[SITE_1][2] = 24;
        }

        if (ActiveSites.IsSiteEnabled(SITE_2)) {
            ExpectFailCount[SITE_2][0] = 0;
            ExpectFailCount[SITE_2][1] = 24;
            ExpectFailCount[SITE_2][2] = 24;
        }

        if (ActiveSites.IsSiteEnabled(SITE_3)) {
            ExpectFailCount[SITE_3][0] = 0;
            ExpectFailCount[SITE_3][1] = 24;
            ExpectFailCount[SITE_3][2] = 24;
        }

        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        checkEqual(TestPins, ExpectFailCount, FailCount);
        Breakpoint("AfterTest");
    }

    DIGITAL.SetCompareMode(DIG1Pins, DIGITAL_CMP_MODE_PATTERN); 

    // Set the compare mode to MASK failure on C022 and C024
    InputTaskData pinModeSetup4[] = {
        // taskEnum                                  , pins               , value                                  , rtv  , tc
        // ------------------------------------------, -------------------, ---------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::CompareMode       , "C022+C024"        , DSCompareModeM(DS_CompareMode::Mask)   , false, 1 },
    };
    UTL_DeviceSetupStruct pinModeDeviceSetup4 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup4, sizeof(pinModeSetup4) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup4, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup4, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        // Perform pattern execution (expect fails only on C023 and C024)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, CycleCounterNum);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        if (ActiveSites.IsSiteEnabled(SITE_1)) {
            ExpectFailCount[SITE_1][0] = 0;
            ExpectFailCount[SITE_1][1] = 24;
            ExpectFailCount[SITE_1][2] = 0;
        }

        if (ActiveSites.IsSiteEnabled(SITE_2)) {
            ExpectFailCount[SITE_2][0] = 0;
            ExpectFailCount[SITE_2][1] = 24;
            ExpectFailCount[SITE_2][2] = 0;
        }

        if (ActiveSites.IsSiteEnabled(SITE_3)) {
            ExpectFailCount[SITE_3][0] = 0;
            ExpectFailCount[SITE_3][1] = 24;
            ExpectFailCount[SITE_3][2] = 0;
        }

        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        checkEqual(TestPins, ExpectFailCount, FailCount);
        Breakpoint("AfterTest");
    }

    DIGITAL.SetCompareMode(DIG1Pins, DIGITAL_CMP_MODE_PATTERN); 

    // Set the compare mode to MASK failure on C022 SITE 2
    InputTaskData pinModeSetup5[] = {
        // taskEnum                                  , pins               , value                                  , rtv  , tc
        // ------------------------------------------, -------------------, ---------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::CompareMode       , "C022"             , DSCompareModeM(DS_CompareMode::Mask)   , false, 1 },
    };
    UTL_DeviceSetupStruct pinModeDeviceSetup5 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup5, sizeof(pinModeSetup5) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup5, UTL_DeviceSetupTaskAction::PREP));

    Sites storedSites = ActiveSites;
    RunTime.SetActiveSites(SITE_2);
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup5, UTL_DeviceSetupTaskAction::EXECUTE));
    RunTime.SetActiveSites(storedSites);

    {
        // Perform pattern execution (expect fails only on C023 and C024)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, CycleCounterNum);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        if (ActiveSites.IsSiteEnabled(SITE_1)) {
            ExpectFailCount[SITE_1][0] = 24;
            ExpectFailCount[SITE_1][1] = 24;
            ExpectFailCount[SITE_1][2] = 24;
        }

        if (ActiveSites.IsSiteEnabled(SITE_2)) {
            ExpectFailCount[SITE_2][0] = 0;
            ExpectFailCount[SITE_2][1] = 24;
            ExpectFailCount[SITE_2][2] = 24;
        }

        if (ActiveSites.IsSiteEnabled(SITE_3)) {
            ExpectFailCount[SITE_3][0] = 24;
            ExpectFailCount[SITE_3][1] = 24;
            ExpectFailCount[SITE_3][2] = 24;
        }

        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        checkEqual(TestPins, ExpectFailCount, FailCount);
        Breakpoint("AfterTest");
    }

    DIGITAL.SetCompareMode(DIG1Pins, DIGITAL_CMP_MODE_MASK); 

    // Set the compare mode to pattern on TestPins
    InputTaskData pinModeSetup6[] = {
        // taskEnum                                  , pins               , value                                  , rtv  , tc
        // ------------------------------------------, -------------------, ---------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::CompareMode       , "C022+C023+C024"   , DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeDeviceSetup6 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup6, sizeof(pinModeSetup3) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup6, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup6, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        // Perform pattern execution (expect fails only on C023 and C024)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, CycleCounterNum);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 24);
//         if (ActiveSites.IsSiteEnabled(SITE_1)) ExpectFailCount[SITE_1] = 24;
//         if (ActiveSites.IsSiteEnabled(SITE_2)) ExpectFailCount[SITE_2] = 24;
//         if (ActiveSites.IsSiteEnabled(SITE_3)) ExpectFailCount[SITE_3] = 24;
        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        checkEqual(TestPins, ExpectFailCount, FailCount);
        Breakpoint("AfterTest");
    } 

    DIGITAL.SetCompareMode(DIG1Pins, DIGITAL_CMP_MODE_MASK); 

    // Set the compare mode to pattern on C022 + C024
    InputTaskData pinModeSetup7[] = {
        // taskEnum                                  , pins               , value                                  , rtv  , tc
        // ------------------------------------------, -------------------, ---------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::CompareMode       , "C022+C024"        , DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeDeviceSetup7 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup7, sizeof(pinModeSetup3) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup7, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup7, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        // Perform pattern execution (expect fails only on C023 and C024)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, CycleCounterNum);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        if (ActiveSites.IsSiteEnabled(SITE_1)) {
            ExpectFailCount[SITE_1][0] = 24;
            ExpectFailCount[SITE_1][1] = 0;
            ExpectFailCount[SITE_1][2] = 24;
        }

        if (ActiveSites.IsSiteEnabled(SITE_2)) {
            ExpectFailCount[SITE_2][0] = 24;
            ExpectFailCount[SITE_2][1] = 0;
            ExpectFailCount[SITE_2][2] = 24;
        }

        if (ActiveSites.IsSiteEnabled(SITE_3)) {
            ExpectFailCount[SITE_3][0] = 24;
            ExpectFailCount[SITE_3][1] = 0;
            ExpectFailCount[SITE_3][2] = 24;
        }

        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        checkEqual(TestPins, ExpectFailCount, FailCount);
        Breakpoint("AfterTest");
    } 

    DIGITAL.SetCompareMode(DIG1Pins, DIGITAL_CMP_MODE_MASK); 

    // Set the compare mode to pattern on TestPins
    InputTaskData pinModeSetup8[] = {
        // taskEnum                                  , pins               , value                                  , rtv  , tc
        // ------------------------------------------, -------------------, ---------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::CompareMode       , "C022"             , DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeDeviceSetup8 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup8, sizeof(pinModeSetup3) / sizeof(InputTaskData));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup8, UTL_DeviceSetupTaskAction::PREP));

    storedSites = ActiveSites;
    RunTime.SetActiveSites(SITE_2);
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup8, UTL_DeviceSetupTaskAction::EXECUTE));
    RunTime.SetActiveSites(storedSites);

    {
        // Perform pattern execution (expect fails only on C022 site 2)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, CycleCounterNum);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        if (ActiveSites.IsSiteEnabled(SITE_1)) {
            ExpectFailCount[SITE_1][0] = 0;
            ExpectFailCount[SITE_1][1] = 0;
            ExpectFailCount[SITE_1][2] = 0;
        }

        if (ActiveSites.IsSiteEnabled(SITE_1)) {
            ExpectFailCount[SITE_2][0] = 24;
            ExpectFailCount[SITE_2][1] = 0;
            ExpectFailCount[SITE_2][2] = 0;
        }

        if (ActiveSites.IsSiteEnabled(SITE_3)) {
            ExpectFailCount[SITE_3][0] = 0;
            ExpectFailCount[SITE_3][1] = 0;
            ExpectFailCount[SITE_3][2] = 0;
        }

        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        checkEqual(TestPins, ExpectFailCount, FailCount);
        Breakpoint("AfterTest");
    } 

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup2, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup3, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup4, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup5, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup6, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup7, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup8, UTL_DeviceSetupTaskAction::CLEAR));

}

TEST(DeviceSetupPatternTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UniqueId = 700;
    PinML AllPins("DIG1Pins");
    PinML ComparePins("OutPins1 + OutPins2");
    const int Pat1CycleCount = 234;
    const int Pat2CycleCount = 1361;
    const int Th0CycleCount  = 234;
    const int Th1CycleCount  = 1074;
    const int Pat2LabelPat21CycleCount = 1104;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    RunTime.GetActivePatternSetup().SetActivePins(AllPins);
    CHECK(setupObjects.Valid());

    DIGITAL.SetTimeout(2);
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT);

    subTestHeader("ExecutePattern task ...");
    {
        InputTaskData ExecutePattern[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ExecutePattern    , ""         , StringS("Pat1") , false, 1 },
        };
        UTL_DeviceSetupStruct ExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, ExecutePattern, sizeof(ExecutePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), ExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
               cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                    << ".  Expected = TM_NOTEST" << endl;
            }
        }

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat1CycleCount);
        CHECK(cycleCount == Pat1CycleCount);
        if (cycleCount != Pat1CycleCount) {
            cout << "Normal burst ExecutePattern(Pat1) cycle count without KA = " << cycleCount;
            cout << ".  Expected = " << Pat1CycleCount << endl;
        }

       /* DigitalCmpStateM1D MyCmpState;
        DigitalCmpStateM1D ExpectedCmpState(DIGITAL_CMP_STATE_LOW);
        DIGITAL.ReadCompareState (ComparePins, MyCmpState, ExpectedCmpState);
        CHECK( MyCmpState == DIGITAL_CMP_STATE_LOW);
        if (MyCmpState != DIGITAL_CMP_STATE_LOW) {
            cout << "Pin compare states: " << MyCmpState << ". Expected compare states = DIGITAL_CMP_STATE_LOW" << std::endl;
        }*/ 
        
        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After ExecutePattern Pat1");

    {
        InputTaskData ExecutePattern[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ExecutePattern    , ""         , StringS("Pat2") , false, 1 },
        };
        UTL_DeviceSetupStruct ExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, ExecutePattern, sizeof(ExecutePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), ExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
               cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                    << ".  Expected = TM_NOTEST" << endl;
            }
        }

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat2CycleCount);
        CHECK(cycleCount == Pat2CycleCount);
        if (cycleCount != Pat2CycleCount) {
            cout << "Normal burst ExecutePattern(Pat2) cycle count without KA = " << cycleCount;
            cout << ".  Expected = " << Pat2CycleCount << endl;
        }

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After ExecutePattern Pat2");

    {
        InputTaskData ExecutePattern[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ExecutePattern    , ""         , StringS("Th0")  , false, 1 },
        };
        UTL_DeviceSetupStruct ExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, ExecutePattern, sizeof(ExecutePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), ExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
               cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                    << ".  Expected = TM_NOTEST" << endl;
            }
        }

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Th0CycleCount);
        CHECK(cycleCount == Th0CycleCount);
        if (cycleCount != Th0CycleCount) {
            cout << "Normal burst ExecutePattern(Th0) cycle count without KA = " << cycleCount;
            cout << ".  Expected = " << Th0CycleCount << endl;
        }

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After ExecutePattern Th0");

    {
        InputTaskData ExecutePattern[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ExecutePattern    , ""         , StringS("Th1")  , false, 1 },
        };
        UTL_DeviceSetupStruct ExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, ExecutePattern, sizeof(ExecutePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), ExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
               cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                    << ".  Expected = TM_NOTEST" << endl;
            }
        }

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Th1CycleCount);
        CHECK(cycleCount == Th1CycleCount);
        if (cycleCount != Th1CycleCount) {
            cout << "Normal burst ExecutePattern(Th1) cycle count without KA = " << cycleCount;
            cout << ".  Expected = " << Th1CycleCount << endl;
        }

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After ExecutePattern Th1");

    {
        InputTaskData ExecutePattern[] = {
            // taskEnum                                  , pins       , value                , rtv  , tc
            // ------------------------------------------, -----------, ---------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ExecutePattern    , ""         , StringS("Pat2.Pat21"), false, 1 },
        };
        UTL_DeviceSetupStruct ExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, ExecutePattern, sizeof(ExecutePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), ExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
               cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                    << ".  Expected = TM_NOTEST" << endl;
            }
        }

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat2LabelPat21CycleCount);
        CHECK(cycleCount == Pat2LabelPat21CycleCount);
        if (cycleCount != Pat2LabelPat21CycleCount) {
            cout << "Normal burst ExecutePattern(Pat2.Pat21) cycle count without KA = " << cycleCount;
            cout << ".  Expected = " << Pat2LabelPat21CycleCount << endl;
        }

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After ExecutePattern Pat2.Pat21");

    subTestHeader("KeepAlivePattern task ...");
    {
        InputTaskData KeepAlivePattern[] = {
            // taskEnum                                  , pins       , value             , rtv  , tc
            // ------------------------------------------, -----------, ------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern  , ""         , StringS("PatKap1"), false, 1 },
        };
        UTL_DeviceSetupStruct KeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, KeepAlivePattern, sizeof(KeepAlivePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), KeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DIGITAL.TestPattern(StringS("Pat1"));
        //TIME.Wait(1.0);

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat1CycleCount);
        CHECK(cycleCount == Pat1CycleCount);
        if (cycleCount != Pat1CycleCount) {
            cout << "Normal burst TestPattern(Pat1) cycle count with KA= " << cycleCount
                 << ".  Expected = " << Pat1CycleCount << endl;
        }

        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap1");
        DigitalPatternStatusM status(DIGITAL_PATTERN_IDLE);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);
    }
    Breakpoint("After KeepAlivePattern PatKap1");

    {
        InputTaskData KeepAlivePattern[] = {
            // taskEnum                                  , pins       , value             , rtv  , tc
            // ------------------------------------------, -----------, ------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern  , ""         , StringS("PatKap2"), false, 1 },
        };
        UTL_DeviceSetupStruct KeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, KeepAlivePattern, sizeof(KeepAlivePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), KeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DIGITAL.TestPattern(StringS("Pat1"));
        // TIME.Wait(1.0);

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat1CycleCount);
        CHECK(cycleCount == Pat1CycleCount);
        if (cycleCount != Pat1CycleCount) {
            cout << "Normal burst TestPattern(Pat1) cycle count with KA= " << cycleCount
                 << ".  Expected = " << Pat1CycleCount << endl;
        }

        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap2");
        DigitalPatternStatusM status(DIGITAL_PATTERN_IDLE);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);
    }
    Breakpoint("After KeepAlivePattern PatKap2");

    {
        InputTaskData KeepAlivePattern[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern  , ""         , StringS("")     , false, 1 },
        };
        UTL_DeviceSetupStruct KeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, KeepAlivePattern, sizeof(KeepAlivePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), KeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DIGITAL.TestPattern(StringS("Pat1"));
        // TIME.Wait(1.0);

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat1CycleCount);
        CHECK(cycleCount == Pat1CycleCount);
        if (cycleCount != Pat1CycleCount) {
            cout << "Normal burst TestPattern(Pat1) cycle count with KA= " << cycleCount
                 << ".  Expected = " << Pat1CycleCount << endl;
        }

        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap == Pattern());
        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After ClearKeepAlivePattern");

    subTestHeader("HaltPattern task ...");
    {   // execute a pattern end end in KeepAlive
        InputTaskData KeepAlivePattern[] = {
            // taskEnum                                  , pins       , value             , rtv  , tc
            // ------------------------------------------, -----------, ------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern  , ""         , StringS("PatKap2"), false, 1 },
        };
        UTL_DeviceSetupStruct KeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, KeepAlivePattern, sizeof(KeepAlivePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), KeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DIGITAL.TestPattern(StringS("Pat1"));
        // TIME.Wait(1.0);

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat1CycleCount);
        CHECK(cycleCount == Pat1CycleCount);
        if (cycleCount != Pat1CycleCount) {
            cout << "Normal burst TestPattern(Pat1) cycle count with KA= " << cycleCount
                 << ".  Expected = " << Pat1CycleCount << endl;
        }

        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap2");
        DigitalPatternStatusM status(DIGITAL_PATTERN_IDLE);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        // KeepAlive is running use HaltPattern to stop the KeepAlive pattern
        InputTaskData HaltPattern[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::HaltPattern       , ""         , StringS("")     , false, 1 },
        };

        // call HaltPattern while pattern is in KeepAlive
        UTL_DeviceSetupStruct HaltPatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, HaltPattern, sizeof(HaltPattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), HaltPatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        // verify the pattern is stopped.
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After HaltPattern test (with KeepAlive)");

    {
        // clear active KeepAlive pattern
        InputTaskData RunPattern[] = {
            // taskEnum                                  , pins       , value                  , rtv  , tc
            // ------------------------------------------, -----------, -----------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern  , ""         , StringS("")            , false, 1 },
            { UTL_DeviceSetupTaskEnum::ExecutePattern    , ""         , StringS("Pat2.CPULoop"), false, 1 },
        };

        // execute the pattern (disable KAP and ExecutePattern
        UTL_DeviceSetupStruct KeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, RunPattern, sizeof(RunPattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), KeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        // verify the pattern is still running
        DigitalPatternStatusM status(DIGITAL_PATTERN_IDLE);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);

        InputTaskData HaltPattern[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::HaltPattern       , ""         , StringS("")     , false, 1 },
        };

        // call HaltPattern while pattern is in a CPU Loop
        UTL_DeviceSetupStruct HaltPatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, HaltPattern, sizeof(HaltPattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), HaltPatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        //verify the pattern is stopped
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        // call HaltPattern when the pattern is idle, verify this runs with no errors.
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), HaltPatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After HaltPattern test (without KeepAlive)");

    ev_RunTime.Zap();
    resetDCLState(AllPins);
}





