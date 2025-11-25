//-----------------------------------------------------------------------------
// digital PD3xLevelsEUTLIB.cpp
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
    #include <RunTimeData.hxx>
#endif

#include <unit_test/LtxUtso.h>
#include <limits>

#include <UnisonDriver.h>
#include <dev/UTLDigitalSupport.h>

//#include <instrument_generic/generic/Instrument.h>

#include <pd3x_digital_levels.h>
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"

#include <config/phx_pd3x/PD3xGlobals.h>
#include <XDB/Phoenix/derived/registers/PHX_PD3x.h>

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace PHX_PD3x;
using namespace LTXC::PD3x; // runtimeManager
using namespace LTXC::PHX_PD3x::SEG1::PD3;

//using namespace SEG1;
//using namespace PD3;
using namespace Cosmos;
using namespace std;

//-----------------------------------------------------------------------------
// List of Tests
//-----------------------------------------------------------------------------
#define  ENABLE_ExtendedValidationTest     1
#define  ENABLE_CheckResourcesTest         1
#define  ENABLE_InstrumentNamesTest        1
#define  ENABLE_DefaultsTest               1
#define  ENABLE_NoOpTest                   1
#define  ENABLE_ConstraintsTest            1
#define  ENABLE_ConnectTest                1
#define  ENABLE_PinModesTest               1
#define  ENABLE_LoadModeTest               1
#define  ENABLE_LevelsTest                 1
#define  ENABLE_LevelObjectDelayTest       1
#define  ENABLE_LevelPerformanceTest       1
#define  ENABLE_PinStatesTest              1
#define  ENABLE_InitializeTest             1
#define  ENABLE_MiscellaneousTest          1
#define  ENABLE_DefaultsAtEotTest          1

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    const double tolerance(0.01); // use with RLV

    // assign different values
    FloatM1D& VarigateIOH_IOL(FloatM1D& value)
    {
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
            SITE site = (*siter);
            for (int i = 0; i < value.GetSize(); ++i)
                value[site][i] += (value[site][i] * float(site) / 100.0 + (value[site][i] * float(i) / 1000.0));
        }
        return value;
    }

    FloatM1D& VarigateFloatM1D(FloatM1D& v)
    {
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
            SITE site = (*siter);
            for (int i = 0; i < v.GetSize(); ++i) {
                v[site][i] += float(site) / 1000.0 + (float(i) / 1000.0);
            }
        }
        return v;
    }

    UTL_PROPERTY_MANAGER* GetDigitalPropertyManager()
    {
        static UTL_PROPERTY_MANAGER* DigitalPropMgr = NULL;
        if (DigitalPropMgr == NULL) {
            DigitalPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("digital");
        }
        return (DigitalPropMgr);
    }

    UTL_PROPERTY_MANAGER* GetViPropertyManager()
    {
        static UTL_PROPERTY_MANAGER* ViPropMgr = NULL;
        if (ViPropMgr == NULL) {
            ViPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");
        }
        return (ViPropMgr);
    }

    // void Breakpoint (const char* BPName)
    // {
    //     if (RunTime.BreakpointActive(BPName)) {
    //         StringS UserStr = "At Breakpoint: ";
    //         UserStr += BPName;
    //         RunTime.Breakpoint(BPName, UserStr);
    //     }
    // }
} // namespace

//-------------------------------------------------------------------------------
// This should be the first test in EUT
// The Loadboard::ResolveAndLoad() calls PINMAP event followed by UpdatePinTypes 
// (which submits the PinTypes to Unison).  The next earliest event to call 
// determineComplianceMode() which process PinTypes is POST_LOAD event.
// In EUT, generic driver does not call ProcessEvent() for the POST_LOAD event. 
// Need to explicitly call dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD) 
// after SetActiveLoadboard() to program the compliance mode.
//-------------------------------------------------------------------------------
TEST(PostLoad)
{
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
}

//-----------------------------------------------------------------------------
#if ENABLE_ExtendedValidationTest
//-----------------------------------------------------------------------------
TEST(ExtendedValidation)
{
    int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("PD3x");

    UTL_AddValidationTypes ("AllPins", &hwType, 1);  

    GetDigitalPropertyManager()->SetExtendedValidation(true);
}
#endif // ENABLE_ExtendedValidationTest

//-----------------------------------------------------------------------------
#if ENABLE_CheckResourcesTest
//-----------------------------------------------------------------------------
TEST(CheckResources)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Testing Resources                       " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());
    int iDescriptorsCount = utlRMgr->GetDescriptorNum();
    std::cout << "  Resource Descriptors number is \t\t" << iDescriptorsCount << std::endl;
    UTL_RESOURCE_DESCRIPTOR *chkRDcr(NULL);
    for(int iDescIndex = 0; iDescIndex < iDescriptorsCount; ++iDescIndex) {
        UTL_RESOURCE_DESCRIPTOR *pTmpRDcr = utlRMgr->GetDescriptorByIndex(iDescIndex);
        if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), PHX_PD3x::UTL_PHX_HWTYPE_PD3x)) {
            chkRDcr = pTmpRDcr;
            break;
        }
    }
    CHECK(chkRDcr != 0);
    if (chkRDcr != 0) {
        std::cout << "  "<< PHX_PD3x::UTL_PHX_HWTYPE_PD3x << " Resource number = " << chkRDcr->GetResourceNum() << std::endl;
        std::cout << "     Channels per board    = " << chkRDcr->GetNumChannelsPerBoard() << std::endl;
        std::cout << "     Resources per channel = " << chkRDcr->GetNumResourcesPerChannel() << std::endl;
        std::cout << "     First resource is     = " << chkRDcr->GetFirstResource() << std::endl;
        std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
                  << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        int NumInvalidChanneslPerBoard = 16;
        int num_fails = 0;
        int resNum = chkRDcr->GetResourceNum();
        int firstRes = chkRDcr->GetFirstResource();
        UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());
        for(int Res = firstRes; Res < (resNum + firstRes); ++Res) {
            bool valid;
            int slot = -1;
            int chnl = -1;
            utlRMgr->GetSlotAndChannel(Res, slot, chnl);
            int instance = utlRMgr->GetInstance(Res);
            const char *rsrcName(utlRMgr->GetResourceName(Res));
            Core::Resource tbusRsrc(rsrcName, &valid);

            const Core::ResourceItem &rItem(tbusRsrc.getFirstResourceItem());
            const utl_PinSRec &pinSRec(utl_PinSRec::Lookup(rItem));
            if (slot     != pinSRec.GetBoardSlot())    valid = false;
            if (chnl     != pinSRec.GetBoardChannel()) valid = false;
            if (instance != pinSRec.GetInstance())     valid = false;

            std::cout <<"  " <<std::setw(20)<< rsrcName
                      <<", Instance=" << std::setw(3) <<instance
                      <<", Pgid=" << std::setw(5) << pinSRec.GetPgid()
                      <<", HwType="<< std::setw(2) << pinSRec.GetHardwareType()
                      <<", PinName="  << pinSRec.GetPinName()
                      <<", TesterBus:RItem="  << rItem.getName()
                      <<", TesterBus:Rsrc= "<< tbusRsrc;

            if (!valid) {
                ++num_fails;
                std::cout << " **NotValid";
            }
            std::cout << std::endl;
        }
        //CHECK(num_fails== ( NumInvalidChanneslPerBoard * (chkRDcr->GetResourceNum()/(chkRDcr->GetNumChannelsPerBoard()*chkRDcr->GetNumResourcesPerChannel()))  )   );
        std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
                  << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    }
}
#endif // ENABLE_CheckResourcesTest

//-----------------------------------------------------------------------------
#if ENABLE_InstrumentNamesTest
//-----------------------------------------------------------------------------
TEST(InstrumentNames)
{
    std::cout << "---Running Instrument Names Test..." << std::endl;

    int hwTypePD3x = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x);
    CHECK (hwTypePD3x != UTL_INVALID_HARDWARE_TYPE);
    const char * hwTypePD3x_name = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(hwTypePD3x);
    CHECK_EQUAL (hwTypePD3x_name, UTL_PHX_HWTYPE_PD3x);
    const char * hwTypePD3x_family_name = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(hwTypePD3x);
    CHECK_EQUAL (hwTypePD3x_family_name, UTL_PHX_DIGITAL_TYPE_PD);
}
#endif // ENABLE_InstrumentNamesTest

//-----------------------------------------------------------------------------
#if ENABLE_DefaultsTest
//-----------------------------------------------------------------------------
TEST(Defaults)
{
    std::cout << "---Running Defauts Test..." << std::endl;
    PinML pins("pinGroupAllPins");
    CHECK(pins.Valid());

    // Connect
    CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

    // Pin Modes
    CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
    // CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins)); //MAKE_PD_DIGITAL PSR_MODE_STB register is not ready yet
    CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

    // Levels
    CHECK_CLOSE(DEF_IOH, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);   // config initializes to -10uA
    CHECK_CLOSE(DEF_IOL, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB); // config initializes to 10uA
    CHECK_CLOSE(DEF_RLV, DIGITAL.GetRlv(pins), tolerance);              // config initializes to 252K ohms
    CHECK_CLOSE(DEF_VOH, DIGITAL.GetVoh(pins), PE_CMP_VOH_REF_VAL_LSB); // config initializes VOH to -12.5V
    CHECK_CLOSE(DEF_VOL, DIGITAL.GetVol(pins), PE_CMP_VOL_REF_VAL_LSB); // config initializes VOL to -12.5V
    CHECK_CLOSE(DEF_VREF, DIGITAL.GetVref(pins), PE_VREF_REF_VAL_LSB);  // config initializes VREF to 0V 
}
#endif // ENABLE_DefaultsTest

// Test APIs which are not supported and don't issue any error (bypass)
//-----------------------------------------------------------------------------
#if ENABLE_NoOpTest
//-----------------------------------------------------------------------------
TEST(NoOp)
{
    std::cout << "---Running NoOp Test..." << std::endl;
    PinML pins("pinGroupAllPins");

    DIGITAL.SetClv(pins, 10.0 nF);
    CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetClv(pins));
    
    DIGITAL.SetVch(pins, 2.5 V);
    DIGITAL.SetVcl(pins, 1.5 V);
    DIGITAL.SetVchVcl(pins, 1.5 V, 1.2 V);
    CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVch(pins));
    CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVcl(pins));

    DIGITAL.SetVih(pins, 2.0 V);
    DIGITAL.SetVil(pins, 1.0 V);
    DIGITAL.SetVihVil(pins, 2.0 V, 1.0 V);
    CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVih(pins));
    CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVil(pins));
}
#endif // ENABLE_NoOpTest

//-----------------------------------------------------------------------------
#if ENABLE_ConstraintsTest
//-----------------------------------------------------------------------------
TEST(Constraints)
{
    std::cout << "---Running Constraints Test..." << std::endl;
    PinML pins("pinGroupAllPins");
    PinML pinsA("pinGroupTypeA");
    PinML pinsB("pinGroupTypeB");

    FloatS1D fmin, fmax;
    FloatS1D exp_fmin(pins.GetNumPins()), exp_fmax(pins.GetNumPins());

    DIGITAL.GetConstraints(pinsA, DIGITAL_CONSTR_VOH, fmax, fmin);
    CHECK_EQUAL(VOH_MIN_MODE_12p5V, fmin);
    CHECK_EQUAL(VOH_MAX_MODE_12p5V, fmax);

    DIGITAL.GetConstraints(pinsB, DIGITAL_CONSTR_VOH, fmax, fmin);
    CHECK_EQUAL(VOH_MIN_MODE_25V, fmin);
    CHECK_EQUAL(VOH_MAX_MODE_25V, fmax);

    DIGITAL.GetConstraints(pinsA, DIGITAL_CONSTR_VOL, fmax, fmin);
    CHECK_EQUAL(VOL_MIN_MODE_12p5V, fmin);
    CHECK_EQUAL(VOL_MAX_MODE_12p5V, fmax);

    DIGITAL.GetConstraints(pinsB, DIGITAL_CONSTR_VOL, fmax, fmin);
    CHECK_EQUAL(VOL_MIN_MODE_25V, fmin);
    CHECK_EQUAL(VOL_MAX_MODE_25V, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOH, fmax, fmin);
    CHECK_EQUAL(IOH_MIN, fmin);
    CHECK_EQUAL(IOH_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOL, fmax, fmin);
    CHECK_EQUAL(IOL_MIN, fmin);
    CHECK_EQUAL(IOL_MAX, fmax);

    exp_fmin = VREF_MIN_MODE_12p5V;
    exp_fmin[10] = VREF_MIN_MODE_25V;
    exp_fmin[11] = VREF_MIN_MODE_25V;    
    exp_fmax = VREF_MAX_MODE_12p5V;
    exp_fmax[10] = VREF_MAX_MODE_25V;
    exp_fmax[11] = VREF_MAX_MODE_25V;    
    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VREF, fmax, fmin);
    CHECK_EQUAL(exp_fmin, fmin);
    CHECK_EQUAL(exp_fmax, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_RLV, fmax, fmin);
    CHECK_EQUAL(RLV_MIN, fmin);
    CHECK_EQUAL(RLV_MAX, fmax);

    // Not supported levels properties
    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_CLV, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VCH, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VCL, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VIH, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VIL, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);
}
#endif // ENABLE_ConstraintsTest

//-----------------------------------------------------------------------------
#if ENABLE_ConnectTest
//-----------------------------------------------------------------------------
TEST(Connect)
{
	std::cout << "---Running Connect/Disconnect Test..." << std::endl;
	PinML pins("pinGroup1");

	DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT); // -ve
	DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT); // -ve
	DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT); // -ve
	DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT); // -ve
    DIGITAL.GetConnectState(pins, DIGITAL_ABUS_TO_DUT); // -ve
    DIGITAL.GetConnectState(pins, DIGITAL_LIN_DCL_TO_DUT); // -ve
    DIGITAL.GetConnectState(pins, DIGITAL_CAN_DCL_TO_DUT); // -ve

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	DigitalLoadModeM1D loadMode(pins.GetNumPins());
	loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
	loadMode.SetValue(1, DIGITAL_LD_MODE_ACTIVE_LOAD);
	loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
	loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);

	DIGITAL.SetLoadMode(pins, loadMode);
	CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

	// make sure previous mode restored.
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	// Disconnect all
	DIGITAL.Disconnect(pins, DIGITAL_ALL_PATHS);
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

	// Check connected state on a per pin basis
	PinM p1 = pins[0];
	DIGITAL.Connect(p1, DIGITAL_DCL_TO_DUT);
	PinM p2 = pins[1];
	DIGITAL.Disconnect(p2, DIGITAL_DCL_TO_DUT);
	PinM p3 = pins[2];
	DIGITAL.Connect(p3, DIGITAL_DCL_TO_DUT);
	PinM p4 = pins[3];
	DIGITAL.Disconnect(p4, DIGITAL_ALL_PATHS);

	CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(p1, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(p2, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(p3, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(p4, DIGITAL_DCL_TO_DUT));

    DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}
#endif // ENABLE_ConnectTest

//-----------------------------------------------------------------------------
#if ENABLE_PinModesTest
//-----------------------------------------------------------------------------
TEST(PinModes)
{
    std::cout << "---Running Pin Modes Test..." << std::endl;

    PinML pins("pinGroup1");
    CHECK(pins.Valid());

    // DriveMode
    // -ve tests
    DigitalDrvModeM1D drvMode(pins.GetNumPins());

    drvMode = DIGITAL_DRV_MODE_LOW;
    DIGITAL.SetDriveMode(pins, drvMode); // -ve

    drvMode = DIGITAL_DRV_MODE_HIGH;
    DIGITAL.SetDriveMode(pins, drvMode); // -ve

    drvMode = DIGITAL_DRV_MODE_ON;
    DIGITAL.SetDriveMode(pins, drvMode); // -ve

    drvMode = DIGITAL_DRV_MODE_OFF;
    DIGITAL.SetDriveMode(pins, drvMode);
    CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));

    // CompareMode
    DigitalCmpModeM1D cmpMode(pins.GetNumPins());

    cmpMode = DIGITAL_CMP_MODE_ACTIVE;
    DIGITAL.SetCompareMode(pins, cmpMode); // -ve 

    cmpMode = DIGITAL_CMP_MODE_FLOAT;
    DIGITAL.SetCompareMode(pins, cmpMode); // -ve 

    cmpMode = DIGITAL_CMP_MODE_PATTERN;
    DIGITAL.SetCompareMode(pins, cmpMode);
    CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(pins));

    cmpMode[SITE_1] = DIGITAL_CMP_MODE_MASK;
    DIGITAL.SetCompareMode(pins, cmpMode);
    // CHECK_EQUAL(cmpMode, DIGITAL.GetCompareMode(pins));  //MAKE_PD_DIGITAL PSR_MODE_STB register is not ready yet

    DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);

    // LoadMode
    DigitalLoadModeM1D loadMode(pins.GetNumPins());

    loadMode = DIGITAL_LD_MODE_VTT;
    DIGITAL.SetLoadMode(pins, loadMode); // -ve

    loadMode = DIGITAL_LD_MODE_HVTT;
    DIGITAL.SetLoadMode(pins, loadMode); // -ve

    loadMode = DIGITAL_LD_MODE_CLOAD;
    DIGITAL.SetLoadMode(pins, loadMode); // -ve

    loadMode = DIGITAL_LD_MODE_RCLOAD;
    DIGITAL.SetLoadMode(pins, loadMode); // -ve

    loadMode = DIGITAL_LD_MODE_OFF;
    DIGITAL.SetLoadMode(pins, loadMode);
    CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

    loadMode[SITE_1] = DIGITAL_LD_MODE_ACTIVE_LOAD;
    loadMode[SITE_3] = DIGITAL_LD_MODE_RLOAD;
    DIGITAL.SetLoadMode(pins, loadMode);
    CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

    loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
    loadMode.SetValue(1, DIGITAL_LD_MODE_ACTIVE_LOAD);

    DIGITAL.SetLoadMode(pins, loadMode);
    CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

    DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}
#endif // ENABLE_PinModesTest

// Test Load Mode, including serialization iterators and "current clamp" settings using IRange
//-----------------------------------------------------------------------------
#if ENABLE_LoadModeTest
//-----------------------------------------------------------------------------
TEST(LoadMode)
{
     std::cout << "---Running Load Modes Test..." << std::endl;
     
     PinML pins("pinGroup1");
     std::cout << "The pin group is " << pins << std::endl;
     DigitalLoadModeM1D loadMode(pins.GetNumPins());

     DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

     std::cout << "Test 1, all 4 pins parallel" << std::endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD);   
     CHECK_EQUAL(DIGITAL_LD_MODE_RLOAD, DIGITAL.GetLoadMode(pins));

     std::cout << "Test 2, turn off 2 pins" << std::endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     std::cout << "Test 3, turn off other 2 pins" << std::endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     std::cout << "Test 4, serialize 2 pins by site, 2 pins parallel" << std::endl;
     loadMode[SITE_1][0] = DIGITAL_LD_MODE_RLOAD;
     loadMode[SITE_1][1] = DIGITAL_LD_MODE_RLOAD;
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     std::cout << "Test 5, turn them all off, should serialize 2 pins due to cached values, other 2 pins should not change" << std::endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     std::cout << "Test 6, all 4 pins on. Should be parallel again" << std::endl;
     FloatM1D rlv(pins.GetNumPins(), 950.00);
     FloatM1D expected_rlv(pins.GetNumPins(),3000.00);

     DIGITAL.SetRlv (pins, rlv);
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
     CHECK_CLOSE(expected_rlv, DIGITAL.GetRlv(pins), 1e-9);

     std::cout << "Test 7, turn them all off, should be parallel" << std::endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     std::cout << "Test 8, all 4 pins on. Should be parallel writes - min Value" << std::endl;
     rlv =  50.0;
     expected_rlv = 50.00;
     DIGITAL.SetRlv (pins, rlv); 
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
     CHECK_CLOSE(expected_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

     std::cout << "Test 9, all 4 pins on. Should be multiple writes due to rlv being different" << std::endl;
     rlv.SetValue(0, 780.0);
     expected_rlv.SetValue(0, 3000.0);
     DIGITAL.SetRlv (pins, rlv); 
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
     CHECK_CLOSE(expected_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

     std::cout << "Test 10, turn them all off, should still serialize" << std::endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     std::cout << "Test 11, all 4 pins on. Should be parallel again" << std::endl;
     rlv = 910.0;
     expected_rlv = 3000.0;

     DIGITAL.SetRlv (pins, rlv); 
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
     CHECK_CLOSE(expected_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());    

     rlv =  50.0;
     DIGITAL.SetRlv (pins, rlv); 
     CHECK_CLOSE(rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

     rlv =  350.0;
     DIGITAL.SetRlv (pins, rlv); 
     CHECK_CLOSE(rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());
     
     rlv =  3000.0;
     DIGITAL.SetRlv (pins, rlv); 
     CHECK_CLOSE(rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

     rlv =  27000.0;
     DIGITAL.SetRlv (pins, rlv); 
     CHECK_CLOSE(rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

     rlv =  252000.0;
     DIGITAL.SetRlv (pins, rlv); 
     CHECK_CLOSE(rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

    DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

     DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}
#endif // ENABLE_LoadModeTest

//-----------------------------------------------------------------------------
#if ENABLE_LevelsTest
//-----------------------------------------------------------------------------
TEST(Levels)
{
    PinML pins("pinGroup3seg");
    std::cout << "---Running Levels Test..." << std::endl;

    // set Ioh/Iol at 0A: Ioh will be promoted down to -10uA and Iol will be promoted up to 10uA
    DIGITAL.SetIoh(pins, 0.0);
    DIGITAL.SetIol(pins, 0.0);
    CHECK_CLOSE(DEF_IOH, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
    CHECK_CLOSE(DEF_IOL, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);


    // Ioh/Iol
    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatM1D ioh(pins.GetNumPins(), -2.0 mA);
    FloatM1D ioh(pins.GetNumPins(), -1.8 mA);
    FloatM1D iol(pins.GetNumPins(),  1.0 mA);
    FloatM1D vref(pins.GetNumPins(), 3.0 V);

    // apply Scalar value
    DIGITAL.SetIoh(pins, ioh);
    DIGITAL.SetIol(pins, iol);
    CHECK_CLOSE(ioh, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
    CHECK_CLOSE(iol, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);
    
    DIGITAL.SetIohIol(pins, ioh, iol, vref);
    CHECK_CLOSE(ioh, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
    CHECK_CLOSE(iol, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);
    CHECK_EQUAL(IOH_IOL_RANGE, DIGITAL.GetIohRange(pins));
    CHECK_EQUAL(IOH_IOL_RANGE, DIGITAL.GetIolRange(pins));
    
    // apply NonScalar value
    VarigateIOH_IOL(ioh);
    VarigateIOH_IOL(iol);
    DIGITAL.SetIohIol(pins, ioh, iol, vref);
    CHECK_CLOSE(ioh, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
    CHECK_CLOSE(iol, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);

    // Voh/Vol
    FloatM1D voh(pins.GetNumPins(), 1.5 V);
    FloatM1D vol(pins.GetNumPins(), 1.0 V);
    DIGITAL.SetVoh(pins, voh);
    DIGITAL.SetVol(pins, vol);
    CHECK_CLOSE(voh, DIGITAL.GetVoh(pins), PE_CMP_VOH_REF_VAL_LSB);
    CHECK_CLOSE(vol, DIGITAL.GetVol(pins), PE_CMP_VOL_REF_VAL_LSB);

    DIGITAL.SetVohVol(pins, voh, vol);
    CHECK_CLOSE(voh, DIGITAL.GetVoh(pins), PE_CMP_VOH_REF_VAL_LSB);
    CHECK_CLOSE(vol, DIGITAL.GetVol(pins), PE_CMP_VOL_REF_VAL_LSB);

    ////////////Level Object Testing//////////////
    UnitTestSetupObjects setupObjects("lvl_03seg");
    CHECK(setupObjects.Valid());
    CHECK_CLOSE(1.7, DIGITAL.GetVoh(pins), PE_CMP_VOH_REF_VAL_LSB);
    CHECK_CLOSE(0.2, DIGITAL.GetVol(pins), PE_CMP_VOL_REF_VAL_LSB);
    // TODO: put back this line and remove the next line when FW supports power consumption
    //CHECK_CLOSE(-2.2e-3, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
    CHECK_CLOSE(-2e-3, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
    CHECK_CLOSE(0.8e-3, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);
    CHECK_CLOSE(1.0, DIGITAL.GetVref(pins), PE_VREF_REF_VAL_LSB);
    //////////end of Level Object Testing/////////


    VarigateFloatM1D(voh);
    VarigateFloatM1D(vol);
    DIGITAL.SetVohVol(pins, voh, vol);
    CHECK_CLOSE(voh, DIGITAL.GetVoh(pins), PE_CMP_VOH_REF_VAL_LSB);
    CHECK_CLOSE(vol, DIGITAL.GetVol(pins), PE_CMP_VOL_REF_VAL_LSB);

    // Vref
    DIGITAL.SetVref(pins, vref);
    CHECK_CLOSE(vref, DIGITAL.GetVref(pins), PE_VREF_REF_VAL_LSB);

    VarigateFloatM1D(vref);
    DIGITAL.SetVref(pins, vref);
    CHECK_CLOSE(vref, DIGITAL.GetVref(pins), PE_VREF_REF_VAL_LSB);

    DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);    
}
#endif // ENABLE_LevelsTest

//-----------------------------------------------------------------------------
#if ENABLE_LevelObjectDelayTest
//-----------------------------------------------------------------------------
TEST(LevelObjectDelay)
{
    FloatS DelayTime;
    std::cout << "---Running LevelObjectDelay Test..." << std::endl;
    {
        TIME.StartTimer();
        UnitTestSetupObjects setupObjects("lvl_digit_delay_100ms");
        CHECK(setupObjects.Valid());
        DelayTime = TIME.StopTimer();
        std::cout << "Level DelayTime 100ms: " <<  DelayTime << std::endl;
        CHECK( DelayTime > 0.1 );
    }

    {
        TIME.StartTimer();
        UnitTestSetupObjects setupObjects("lvl_digit_delay_zero");
        CHECK(setupObjects.Valid());
        DelayTime = TIME.StopTimer();
        std::cout << "Level DelayTime Zero: " <<  DelayTime << std::endl;
        CHECK( DelayTime > 0.0 );
    }
}
#endif // ENABLE_LevelObjectDelayTest

//-----------------------------------------------------------------------------
#if ENABLE_LevelPerformanceTest
//-----------------------------------------------------------------------------
TEST(LevelPerformance)
{
    FloatS DelayTime;

    // Levels object performance testing
    std::cout << "---Running Levels obejct performance Test:" << std::endl;
    {
        UnitTestSetupObjects setupObjects("lvl_01seg");   // Prime the levels obejct one time, before taking peformance measurements
        CHECK(setupObjects.Valid());
    }

    {
        UnitTestSetupObjects setupObjects("lvl_03seg");   // Prime the levels obejct one time, before taking peformance measurements
        CHECK(setupObjects.Valid());
    }

    {
        UnitTestSetupObjects setupObjects("lvl_15seg");   // Prime the levels obejct one time, before taking peformance measurements
        CHECK(setupObjects.Valid());
    }

    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
        UnitTestSetupObjects setupObjects("lvl_01seg");
        CHECK(setupObjects.Valid());
    }
    DelayTime = TIME.StopTimer();
    std::cout << "  Level: lvl_01seg (NumSegments: 1), Total execution time (1000 runs): " <<  feng(DelayTime) 
         << "S, Per execution time: " << feng(DelayTime / 1000.0)  << "S" << std::endl;

    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
        UnitTestSetupObjects setupObjects("lvl_03seg");
        CHECK(setupObjects.Valid());
    }
    DelayTime = TIME.StopTimer();
    std::cout << "  Level: lvl_03seg (NumSegments: 3), Total execution time (1000 runs): " <<  feng(DelayTime) 
         << "S, Per execution time: " << feng(DelayTime / 1000.0)  << "S" << std::endl;

    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
        UnitTestSetupObjects setupObjects("lvl_15seg");
        CHECK(setupObjects.Valid());
    }
    DelayTime = TIME.StopTimer();
    std::cout << "  Level: lvl_15seg (NumSegments:15), Total execution time (1000 runs): " <<  feng(DelayTime) 
         << "S, Per execution time: " << feng(DelayTime / 1000.0)  << "S" << std::endl;

    // DIGITAL API performance testing Scalar Values
    std::cout << "---Running Levels run-time API performance Test: Scalar Values" << std::endl;

    PinML pins1seg("pinGroup1seg");
    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
        DIGITAL.SetVoh(pins1seg,  1.7 V);
        DIGITAL.SetVol(pins1seg,  0.2 V);
        // TODO: put back this line and remove the next line when FW supports power consumption
        //DIGITAL.SetIoh(pins1seg,  -2.2 mA);
        DIGITAL.SetIoh(pins1seg,  -2.0 mA);
        DIGITAL.SetIol(pins1seg,  0.8 mA);
        DIGITAL.SetVref(pins1seg, 1.0 V);
    }
    DelayTime = TIME.StopTimer();
    std::cout << "  DIGITAL Levels API, Scalar(Num Segments: 1), Total execution time (1000 runs): " <<  feng(DelayTime) 
         << "S, Per execution time: " << feng(DelayTime / 1000.0) << "S" << std::endl;

    PinML pins3seg("pinGroup3seg");
    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
        DIGITAL.SetVoh(pins3seg,  1.7 V);
        DIGITAL.SetVol(pins3seg,  0.2 V);
        // TODO: put back this line and remove the next line when FW supports power consumption
        //DIGITAL.SetIoh(pins3seg,  -2.2 mA);
        DIGITAL.SetIoh(pins3seg,  -2.0 mA);
        DIGITAL.SetIol(pins3seg,  0.8 mA);
        DIGITAL.SetVref(pins3seg, 1.0 V);
    }
    DelayTime = TIME.StopTimer();
    std::cout << "  DIGITAL Levels API, Scalar(Num Segments: 3), Total execution time (1000 runs): " <<  feng(DelayTime) 
         << "S, Per execution time: " << feng(DelayTime / 1000.0) << "S" << std::endl;

    PinML pins15seg("pinGroup15seg");
    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
        DIGITAL.SetVoh(pins15seg,  1.7 V);
        DIGITAL.SetVol(pins15seg,  0.2 V);
        // TODO: put back this line and remove the next line when FW supports power consumption
        //DIGITAL.SetIoh(pins15seg,  -2.2 mA);
        DIGITAL.SetIoh(pins15seg,  -2.0 mA);
        DIGITAL.SetIol(pins15seg,  0.8 mA);
        DIGITAL.SetVref(pins15seg, 1.0 V);
    }
    DelayTime = TIME.StopTimer();
    std::cout << "  DIGITAL Levels API, Scalar(Num Segments:15), Total execution time (1000 runs): " <<  feng(DelayTime) 
         << "S, Per execution time: " << feng(DelayTime / 1000.0) << "S" << std::endl;

    // DIGITAL API performance testing Non Scalar Values
    std::cout << "---Running Levels run-time API performance Test: Non Scalar Values" << std::endl;

    int npins = pins1seg.GetNumPins();
    FloatM1D voh1seg(npins,1.7);  voh1seg[SITE_1] = 1.6;
    FloatM1D vol1seg(npins,0.2);  vol1seg[SITE_1] = 0.1;
    // TODO: put back these two lines and remove the next two lines when FW supports power consumption
    //FloatM1D ioh1seg(npins,-0.0022);  ioh1seg[SITE_1] = -0.0021;
    //FloatM1D iol1seg(npins,0.003);  iol1seg[SITE_1] = 0.002;
    FloatM1D ioh1seg(npins,-0.0012);  ioh1seg[SITE_1] = -0.0011;
    FloatM1D iol1seg(npins,0.002);  iol1seg[SITE_1] = 0.001;
    FloatM1D vref1seg(npins,1.0); vref1seg[SITE_1] = 0.9;
    
    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
        DIGITAL.SetVoh(pins1seg,  voh1seg);
        DIGITAL.SetVol(pins1seg,  vol1seg);
        DIGITAL.SetIoh(pins1seg,  ioh1seg);
        DIGITAL.SetIol(pins1seg,  iol1seg);
        DIGITAL.SetVref(pins1seg, vref1seg);
    }
    DelayTime = TIME.StopTimer();
    std::cout << "  DIGITAL Levels API, Non Scalar(Num Segments: 1), Total execution time (1000 runs): " <<  feng(DelayTime) 
         << "S, Per execution time: " << feng(DelayTime / 1000.0) << "S" << std::endl;

    npins = pins3seg.GetNumPins();
    FloatM1D voh3seg(npins,1.7);  voh3seg[SITE_1] = 1.6;
    FloatM1D vol3seg(npins,0.2);  vol3seg[SITE_1] = 0.1;
    // TODO: put back these two lines and remove the next two lines when FW supports power consumption
    //FloatM1D ioh3seg(npins,-0.0022);  ioh3seg[SITE_1] = -0.0021;
    //FloatM1D iol3seg(npins,0.003);  iol3seg[SITE_1] = 0.002;
    FloatM1D ioh3seg(npins,-0.0012);  ioh3seg[SITE_1] = -0.0011;
    FloatM1D iol3seg(npins,0.002);  iol3seg[SITE_1] = 0.001;
    FloatM1D vref3seg(npins,1.0); vref3seg[SITE_1] = 0.9;

    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
        DIGITAL.SetVoh(pins3seg,  voh3seg);
        DIGITAL.SetVol(pins3seg,  vol3seg);
        DIGITAL.SetIoh(pins3seg,  ioh3seg);
        DIGITAL.SetIol(pins3seg,  iol3seg);
        DIGITAL.SetVref(pins3seg, vref3seg);
    }
    DelayTime = TIME.StopTimer();
    std::cout << "  DIGITAL Levels API, Non Scalar(Num Segments: 3), Total execution time (1000 runs): " <<  feng(DelayTime) 
         << "S, Per execution time: " << feng(DelayTime / 1000.0) << "S" << std::endl;

    npins = pins15seg.GetNumPins();
    FloatM1D voh15seg(npins,1.7);  voh15seg[SITE_1] = 1.6;
    FloatM1D vol15seg(npins,0.2);  vol15seg[SITE_1] = 0.1;
    // TODO: put back these two lines and remove the next two lines when FW supports power consumption
    //FloatM1D ioh15seg(npins,-0.0022);  ioh15seg[SITE_1] = -0.0021;
    //FloatM1D iol15seg(npins,0.003);  iol15seg[SITE_1] = 0.002;
    FloatM1D ioh15seg(npins,-0.0012);  ioh15seg[SITE_1] = -0.0011;
    FloatM1D iol15seg(npins,0.002);  iol15seg[SITE_1] = 0.001;
    FloatM1D vref15seg(npins,1.0); vref15seg[SITE_1] = 0.9;

    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
        DIGITAL.SetVoh(pins15seg,  voh15seg);
        DIGITAL.SetVol(pins15seg,  vol15seg);
        DIGITAL.SetIoh(pins15seg,  ioh15seg);
        DIGITAL.SetIol(pins15seg,  iol15seg);
        DIGITAL.SetVref(pins15seg, vref15seg);
    }
    DelayTime = TIME.StopTimer();
    std::cout << "  DIGITAL Levels API, Non Scalar(Num Segments:15), Total execution time (1000 runs): " <<  feng(DelayTime) 
         << "S, Per execution time: " << feng(DelayTime / 1000.0) << "S" << std::endl;
}
#endif // ENABLE_LevelPerformanceTest

//-----------------------------------------------------------------------------
#if ENABLE_PinStatesTest
//-----------------------------------------------------------------------------
TEST(PinStates)
{
    std::cout << "---Running Pin States Test..." << std::endl;

    PinML pins("pinGroup1");
    CHECK(pins.Valid());

    // Drive State
    DIGITAL.SetDriveState(pins, DigitalDrvStateM1D(pins.GetNumPins(), DIGITAL_DRV_STATE_LOW)); // -ve
    DIGITAL.SetDriveState(pins, DigitalDrvStateM1D(pins.GetNumPins(), DIGITAL_DRV_STATE_HIGH)); // -ve

    DigitalDrvStateM1D drvState(pins.GetNumPins(), DIGITAL_DRV_STATE_OFF);
    DIGITAL.SetDriveState(pins, drvState);
    CHECK_EQUAL(drvState, DIGITAL.GetDriveState(pins));   

    // Read Compare States
    DigitalCmpStateM1D cmpState(pins.GetNumPins());
    DigitalCmpStateM1D simState(pins.GetNumPins(), DIGITAL_CMP_STATE_LOW);

    DIGITAL.ReadCompareState(pins, cmpState, simState);
    CHECK_EQUAL(simState, cmpState);

    simState[SITE_1][0] = DIGITAL_CMP_STATE_HIGH;
    simState[SITE_2][1] = DIGITAL_CMP_STATE_HIGH;
    DIGITAL.ReadCompareState(pins, cmpState, simState);
    CHECK_EQUAL(simState, cmpState);
    
    DigitalCmpStateM1D cmpState2(pins.GetNumPins(), UTL_VOID);
    DigitalCmpStateM1D cmpStateExpected(pins.GetNumPins(), DIGITAL_CMP_STATE_UNKNOWN);
    DIGITAL.ReadCompareState(pins, cmpState, cmpState2);
    CHECK_EQUAL(cmpState, cmpStateExpected);

    // TestCompareState
    TMResultM result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
    CHECK_EQUAL(TMResultM(TM_PASS), result);
    result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
    CHECK_EQUAL(TMResultM(TM_FAIL), result);

    DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

    // TestCompareStateSequential
    DigitalDrvStateM1D dvrState(pins.GetNumPins(), DIGITAL_DRV_STATE_OFF);// this should result in a pass (only driver state off is allowed)
    DigitalCmpStateM1D cmpStateSequential(pins.GetNumPins(), DIGITAL_CMP_STATE_LOW);
    FloatM1D delay = FloatM1D(pins.GetNumPins(), 0.001);
    
    CHECK_EQUAL(DIGITAL.TestCompareStateSequential(pins, dvrState, cmpStateSequential, delay, UTL_VOID), UTL_VOID);
    
    DigitalDrvStateM1D dvrState2(pins.GetNumPins(), DIGITAL_DRV_STATE_LOW);// this should result in an error (only driver state off is allowed)
    CHECK_EQUAL(DIGITAL.TestCompareStateSequential(pins, dvrState2, cmpStateSequential, delay, UTL_VOID), UTL_VOID);
    
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);    
}
#endif // ENABLE_PinStatesTest

//-----------------------------------------------------------------------------
#if ENABLE_InitializeTest
//-----------------------------------------------------------------------------
TEST(Initialize)
{
    PinML pins("pinGroup1");
    std::cout << "---Running Initialize Test..." << std::endl;

    // Levels
    DIGITAL.SetIoh(pins, -2.0 mA);
    DIGITAL.SetIol(pins, 1.0 mA);
    DIGITAL.SetRlv (pins, 910.0);

    // Levels - compliance mode dependent    
    DIGITAL.SetVoh(pins, 2.3 V);
    DIGITAL.SetVol(pins, 0.9 V);
    DIGITAL.SetVref(pins, 1.7 V);

    // Pin Modes
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);
    DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD);

    // Connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    DIGITAL.Initialize(pins);
    // After Initialize(), verify properties are reset to default values  

    // Levels
    CHECK_CLOSE(DEF_IOH, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
    CHECK_CLOSE(DEF_IOL, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);
    CHECK_CLOSE(DEF_RLV, DIGITAL.GetRlv(pins), tolerance);

    // Compliance mode
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    ComplianceModeM1D complianceModeM1D;
    RuntimeManager::Reference().getComplianceMode(iPins, complianceModeM1D);

    // Levels - compliance mode dependent
    FloatM1D voh(pins.GetNumPins()), vol(pins.GetNumPins()), vref(pins.GetNumPins());

    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
    utl_IRWFloatM1DIter vohItr(voh, pinItr);
    utl_IRWFloatM1DIter volItr(vol, pinItr);
    utl_IRWFloatM1DIter vrefItr(vref, pinItr);        
    for (pinItr = iPins.Begin() ; !pinItr.End() ; pinItr++) {
        if (*cpmItr == COMPLIANCE_MODE_25V) {
            *vohItr = VOH_MIN_MODE_25V;
            *volItr = VOL_MIN_MODE_25V;
            *vrefItr = VREF_MIN_MODE_25V;                
        } else if (*cpmItr == COMPLIANCE_MODE_12p5V) {
            *vohItr = VOH_MIN_MODE_12p5V;
            *volItr = VOL_MIN_MODE_12p5V;
            *vrefItr = VREF_MIN_MODE_12p5V;            
        } else { // COMPLIANCE_MODE_INVALID
            *vohItr = VOH_MIN_MODE_12p5V;
            *volItr = VOL_MIN_MODE_12p5V;
            *vrefItr = VREF_MIN_MODE_12p5V;
        }
    }

    CHECK_CLOSE(voh, DIGITAL.GetVoh(pins), PE_CMP_VOH_REF_VAL_LSB);
    CHECK_CLOSE(vol, DIGITAL.GetVol(pins), PE_CMP_VOL_REF_VAL_LSB);
    CHECK_CLOSE(vref, DIGITAL.GetVref(pins), PE_VREF_REF_VAL_LSB);

    // Pin Modes
    CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
    // CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));  //MAKE_PD_DIGITAL PSR_MODE_STB register is not ready yet
    CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

    // Pin States
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

    // Connect
    CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
}
#endif // ENABLE_InitializeTest

// Test the miscellaneous routines
//-----------------------------------------------------------------------------
#if ENABLE_MiscellaneousTest
//-----------------------------------------------------------------------------
TEST(Miscellaneous)
{
    std::cout << "---Running Miscellaneous Test...\n";
    PinML pins("pinGroup1");

    DIGITAL.Initialize (pins);
    CHECK_EQUAL(pow(2.0,33), DIGITAL.GetInvalidFloatValue());
    CHECK_EQUAL(2147483630, DIGITAL.GetInvalidIntegerValue());

    // verify internal property (DIGITAL_PR_MEAS_CMP_STATE) used in GDT by setting up simulated values
    DigitalCmpStateM1D cmpState(pins.GetNumPins());
    DigitalCmpStateM1D simState(pins.GetNumPins(), DIGITAL_CMP_STATE_UNKNOWN);
    
    DIGITAL.ReadCompareState(pins, cmpState, (DigitalCmpStateM1D) UTL_VOID);
    CHECK_EQUAL(simState, cmpState);

    UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE> simHighCmpState(pins.GetNumPins(), UTL_LOW_HIGH_CMP_STATE_UNKNOWN);
    UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE> simLowCmpState(pins.GetNumPins(), UTL_LOW_HIGH_CMP_STATE_UNKNOWN);

    DigitalCmpStateM1D retMeasCmpState(pins.GetNumPins());
    UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE> retHighCmpState(pins.GetNumPins());
    UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE> retLowCmpState(pins.GetNumPins());
    UTL_MEAS_CMP_STATE_STRUCT measCmpState(retMeasCmpState, retHighCmpState, retLowCmpState); 
    GetDigitalPropertyManager()->ReadProperty(DIGITAL_PR_MEAS_CMP_STATE, pins, measCmpState);
    CHECK_EQUAL(simState, retMeasCmpState);
    CHECK_EQUAL(simHighCmpState, retHighCmpState);
    CHECK_EQUAL(simLowCmpState, retLowCmpState);

    // verify internal property (VI_PR_DCL_STATE) used in GDT by setting up simulated values
    EnumM1D<UTL_VI_DCL_PPMU_STATE> simDclState = EnumM1D<UTL_VI_DCL_PPMU_STATE>(pins.GetNumPins());
    EnumM1D<UTL_VI_DCL_PPMU_STATE> dclState = EnumM1D<UTL_VI_DCL_PPMU_STATE>(pins.GetNumPins());
    GetViPropertyManager()->GetProperty(VI_PR_DCL_STATE, pins, dclState);
    CHECK_EQUAL(simDclState, dclState);

    // verify internal property (VI_PR_PPMU_STATE) used in GDT by setting up simulated values
    EnumM1D<UTL_VI_DCL_PPMU_STATE> simPmuState = EnumM1D<UTL_VI_DCL_PPMU_STATE>(pins.GetNumPins());
    EnumM1D<UTL_VI_DCL_PPMU_STATE> pmuState = EnumM1D<UTL_VI_DCL_PPMU_STATE>(pins.GetNumPins());
    GetViPropertyManager()->GetProperty(VI_PR_PPMU_STATE, pins, pmuState);
    CHECK_EQUAL(simPmuState, pmuState);
}
#endif // ENABLE_MiscellaneousTest

//-----------------------------------------------------------------------------
#if ENABLE_DefaultsAtEotTest
//-----------------------------------------------------------------------------
TEST(DefaultsAtEot)
{
    std::cout << "---Running Defauts At End of Test..." << std::endl;
    PinML pins("pinGroup1");
    CHECK(pins.Valid());

    // Levels
    CHECK_CLOSE(DEF_IOH, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
    CHECK_CLOSE(DEF_IOL, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);
    CHECK_CLOSE(DEF_RLV, DIGITAL.GetRlv(pins), tolerance);

    // Compliance mode
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    ComplianceModeM1D complianceModeM1D;
    RuntimeManager::Reference().getComplianceMode(iPins, complianceModeM1D);

    // Levels - compliance mode dependent
    FloatM1D voh(pins.GetNumPins()), vol(pins.GetNumPins()), vref(pins.GetNumPins());

    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
    utl_IRWFloatM1DIter vohItr(voh, pinItr);
    utl_IRWFloatM1DIter volItr(vol, pinItr);
    utl_IRWFloatM1DIter vrefItr(vref, pinItr);        
    for (pinItr = iPins.Begin() ; !pinItr.End() ; pinItr++) {
        if (*cpmItr == COMPLIANCE_MODE_25V) {
            *vohItr = VOH_MIN_MODE_25V;
            *volItr = VOL_MIN_MODE_25V;
            *vrefItr = VREF_MIN_MODE_25V;                
        } else if (*cpmItr == COMPLIANCE_MODE_12p5V) {
            *vohItr = VOH_MIN_MODE_12p5V;
            *volItr = VOL_MIN_MODE_12p5V;
            *vrefItr = VREF_MIN_MODE_12p5V;            
        } else { // COMPLIANCE_MODE_INVALID
            *vohItr = VOH_MIN_MODE_12p5V;
            *volItr = VOL_MIN_MODE_12p5V;
            *vrefItr = VREF_MIN_MODE_12p5V;
        }
    }

    CHECK_CLOSE(voh, DIGITAL.GetVoh(pins), PE_CMP_VOH_REF_VAL_LSB);
    CHECK_CLOSE(vol, DIGITAL.GetVol(pins), PE_CMP_VOL_REF_VAL_LSB);
    CHECK_CLOSE(vref, DIGITAL.GetVref(pins), PE_VREF_REF_VAL_LSB);

    // Pin Modes
    CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
    // CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));  //MAKE_PD_DIGITAL PSR_MODE_STB register is not ready yet
    CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

    // Pin States
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

    // Connect
    CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
}
#endif // ENABLE_DefaultsAtEotTest

TEST (CalibrationAPI)
{
    std::cout << "Testomg Calibration APIs..." << std::endl;
    PinML pins("pinGroup1");
    CHECK(pins.Valid());
    StringS ffilename("FixtureCalFile");
    StringS tfilename("TimingCalFile");
    StringS calobjec ("TcalObj");
    setenv("CAL_DEBUG", "1", 1);
    setenv("ev_TcalNoPrompt", "1", 1);

    DIGITAL.CalibrateFixture(pins, ffilename, false);
    BoolS loadFromFile = false;
    DIGITAL.CalibrateTiming(pins, calobjec, loadFromFile, tfilename);
}


