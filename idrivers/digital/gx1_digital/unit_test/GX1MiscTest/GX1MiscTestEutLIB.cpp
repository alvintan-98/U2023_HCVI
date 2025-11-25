//-----------------------------------------------------------------------------
// digital GX1MiscTestLIB.cpp
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
  #include <RunTimeData.hxx>
#endif


#include "UnisonDriver.h"
#include "gx1_digital_levels.h"
#include <unit_test/LtxUtso.h>
#include "dev/UTLDigitalSupport.h"
#include <limits>
#include "support_lib/gx_digital/cal_support/GXModesCache.h"


using namespace std;
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  FloatM1D& VarigateFloatM1D(FloatM1D& v) {
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      SITE site = (*siter);
      for (int i = 0; i < v.GetSize(); ++i)
	v[site][i] += float(site) / 10.0 + (float(i) / 100.0);
    }
    return v;
  }

    void Breakpoint (const char* BPName)
    {
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }
} // namespace

TEST(InstrumentNames)
{
    cout << "--Running InstrumentNames Test..." << endl;
    int hwtype = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::UTL_PHX_HWTYPE_GX1);
    CHECK (hwtype != UTL_INVALID_HARDWARE_TYPE);

    const char * hwtype_name = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(hwtype);
    CHECK_EQUAL (hwtype_name, LTXC::UTL_PHX_HWTYPE_GX1);

    int hwtype_gx1_256 = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::UTL_PHX_HWTYPE_GX1_256);
    CHECK (hwtype_gx1_256 != UTL_INVALID_HARDWARE_TYPE);

    const char * hwtype_gx1_256_name = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(hwtype_gx1_256);
    CHECK_EQUAL (hwtype_gx1_256_name, LTXC::UTL_PHX_HWTYPE_GX1_256);

    const char * hwtype_family_name = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(hwtype);
    CHECK_EQUAL (hwtype_family_name, LTXC::UTL_PHX_DIGITAL_TYPE_GX1);
}

#if 0
TEST(Defaults)
{
    // run both on simulator and tester
	cout << "--Running Defauts Test..." << endl;
	PinML pins("pinGroup1");

	CHECK(pins.Valid());

	//Connect
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

		// Pin Modes
	CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(pins));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

	//Drive State
	CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

	// Levels
	CHECK_CLOSE(0.0, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVoh(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 0.01);
}
#endif

// Test APIs which are not supported and not issuing an error (bypass)
TEST(NoOp)
{
	// run on simulator only

	cout << "--Running NoOp Test..." << endl;
	PinML pins("pinGroup1");
	
	DIGITAL.SetVch(pins, 2.5 V);
	DIGITAL.SetVcl(pins, 1.5 V);
	DIGITAL.SetVchVcl(pins, 1.5 V, 1.2 V);

	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVch(pins));
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVcl(pins));

	DIGITAL.SetIoh(pins, 2.0 mA);
	DIGITAL.SetIol(pins, 1.0 mA);
	DIGITAL.SetIohIol(pins, 2 mA, 1 mA, 3.0 V);
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIoh(pins));
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIol(pins));

	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIohRange(pins));
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIolRange(pins));
	

	
}

TEST(Constraints)
{
	// run on simulator only
	cout << "--Running Constraints Test..." << endl;
	PinML pins("pinGroup1");

	FloatS1D fmin, fmax;

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VIL, fmax, fmin);
    CHECK_EQUAL(VIL_MIN, fmin);
    CHECK_EQUAL(VIL_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VIH, fmax, fmin);
    CHECK_EQUAL(VIH_MIN, fmin);
    CHECK_EQUAL(VIH_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VOL, fmax, fmin);
    CHECK_EQUAL(VOL_MIN, fmin);
    CHECK_EQUAL(VOL_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VOH, fmax, fmin);
    CHECK_EQUAL(VOH_MIN, fmin);
    CHECK_EQUAL(VOH_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOH, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOHR, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOL, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOLR, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VREF, fmax, fmin);
    CHECK_EQUAL(VREF_MIN, fmin);
    CHECK_EQUAL(VREF_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VCL, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VCH, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

}


TEST(Connect)
{
	cout << "--Running Connect/Disconnect Test..." << endl;
	PinML pins("pinGroup1");

	DigitalDrvModeM1D drvMode(pins.GetNumPins(), DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.SetDriveMode(pins, drvMode);
	CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	DigitalDrvModeM1D driveMode(pins.GetNumPins());
	driveMode.SetValue(0 ,DIGITAL_DRV_MODE_HIGH);
	driveMode.SetValue(1 ,DIGITAL_DRV_MODE_LOW);
	driveMode.SetValue(2 ,DIGITAL_DRV_MODE_PATTERN);
	driveMode.SetValue(3 ,DIGITAL_DRV_MODE_OFF);

	DigitalLoadModeM1D loadMode(pins.GetNumPins());
	loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
	loadMode.SetValue(1, DIGITAL_LD_MODE_VTT);
	loadMode.SetValue(2, DIGITAL_LD_MODE_VTT);
	loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);

	DIGITAL.SetLoadMode(pins, loadMode);
	CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

/*    Connect/Disconnetct set LoadMode for all pins to OFF state
    call to DriverMode set LoadMode to OFF and vice-versa
    It is temporally  restriction in implementation (gx1_digital_pin_mode.cpp)
*/
	//CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	DIGITAL.SetDriveMode(pins, driveMode);
	CHECK_EQUAL(driveMode, DIGITAL.GetDriveMode(pins));

	// make sure previous mode should be restored.
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	CHECK_EQUAL(driveMode, DIGITAL.GetDriveMode(pins));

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

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
}

TEST(Pin_Modes)
{
	cout << "--Running Pin Modes Test..." << endl;

	PinML pins("pinGroup1");
	CHECK(pins.Valid());

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	DigitalDrvModeM1D drvMode(pins.GetNumPins(), DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.SetDriveMode(pins, drvMode);
	CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));

	drvMode[SITE_1] = DIGITAL_DRV_MODE_LOW;
	drvMode[SITE_2] = DIGITAL_DRV_MODE_HIGH;
	drvMode[SITE_3] = DIGITAL_DRV_MODE_OFF;

	DIGITAL.SetDriveMode(pins, drvMode);
	CHECK_EQUAL(drvMode, DIGITAL.GetDriveMode(pins));

	DigitalCmpModeM1D cmpMode(pins.GetNumPins(), DIGITAL_CMP_MODE_PATTERN);
	DIGITAL.SetCompareMode(pins, cmpMode);
	CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(pins));

	cmpMode[SITE_1] = DIGITAL_CMP_MODE_MASK;
	DIGITAL.SetCompareMode(pins, cmpMode);
	CHECK_EQUAL(cmpMode, DIGITAL.GetCompareMode(pins));

	DigitalLoadModeM1D loadMode(pins.GetNumPins(), DIGITAL_LD_MODE_OFF);
	DIGITAL.SetLoadMode(pins, loadMode);
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

	loadMode[SITE_1] = DIGITAL_LD_MODE_VTT;
    loadMode[SITE_3] = DIGITAL_LD_MODE_VTT;
    DIGITAL.SetLoadMode(pins, loadMode);
    CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	drvMode.SetValue(0 ,DIGITAL_DRV_MODE_HIGH);
	drvMode.SetValue(1 ,DIGITAL_DRV_MODE_LOW);
	drvMode.SetValue(2 ,DIGITAL_DRV_MODE_PATTERN);
	drvMode.SetValue(3 ,DIGITAL_DRV_MODE_OFF);

	loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
	loadMode.SetValue(1, DIGITAL_LD_MODE_VTT);
	loadMode.SetValue(2, DIGITAL_LD_MODE_VTT);
	loadMode.SetValue(3, DIGITAL_LD_MODE_VTT);

	DIGITAL.SetDriveMode(pins, drvMode);
	DIGITAL.SetLoadMode(pins, loadMode);

	CHECK_EQUAL(drvMode, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	DIGITAL.SetLoadMode(pins, loadMode);
	DIGITAL.SetDriveMode(pins, drvMode);

	CHECK_EQUAL(drvMode, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);
}

TEST(Instrument_Modes)
{
	cout << "--Running Instrument Modes Test..." << endl;

	PinML pins("pinGroup1");
	CHECK(pins.Valid());

	StringM1D instrMode(pins.GetNumPins(),"GX1:PWRMODE:HIVOLTAGE");
	StringM1D answerMode(instrMode);
	DIGITAL.SetInstrumentMode(pins,instrMode);
	CHECK_EQUAL(answerMode, DIGITAL.GetInstrumentMode(pins,"GX1:PWRMODE"));

	instrMode = "GX1:PWRMODE:HISPEED"; 
	DIGITAL.SetInstrumentMode(pins,instrMode);
	CHECK_EQUAL("GX1:PWRMODE:HISPEED", DIGITAL.GetInstrumentMode(pins,"GX1:PWRMODE"));
	instrMode = "GX1:PWRMODE:HIVOLTAGE"; 
	instrMode[SITE_1][0] = "GX1:PWRMODE:HISPEED";
	instrMode[SITE_1][3] = "GX1:FRED:WILMA"; 	// unsupported GX1 field
	instrMode[SITE_2][1] = "GX1:PWRMODE:HISPEED";
	instrMode[SITE_2][2] = "GX1:PWRMODE:HISPEED";
	
	answerMode = instrMode;
	answerMode[SITE_1][3] = "GX1:PWRMODE:HISPEED"; // value will keep last setting

	DIGITAL.SetInstrumentMode(pins,instrMode);
	CHECK_EQUAL(answerMode, DIGITAL.GetInstrumentMode(pins,"GX1:PWRMODE"));
	// generating error - unsupported mode
	instrMode[SITE_1][0] = "GX1:PWRMODE:HISPEEEED"; 	// unsupported PWRMODE value
	DIGITAL.SetInstrumentMode(pins,instrMode);
	// Nothing changed after attemt to set wrong Mode  
	CHECK_EQUAL(answerMode, DIGITAL.GetInstrumentMode(pins,"GX1:PWRMODE"));
	// Generating error-Parameter Mode is invalid. Must be GX1:PWRMODE
	DIGITAL.GetInstrumentMode(pins,"GX1:NOMODE"); 
	
	//--------------------------
	// Testing matching of Level voltage VIh/Vil settings Instrument mode settings
	// 
	DIGITAL.SetInstrumentMode(pins,"GX1:PWRMODE:HIVOLTAGE");

	FloatM1D levelM1D(pins.GetNumPins(),2.5 V);
	levelM1D[SITE_1][2] = 3.5;  // pin 3
	levelM1D[SITE_2][2] = 3.5;   
	levelM1D[SITE_3][2] = 3.5;  

	DIGITAL.SetVih(pins,levelM1D);  //pin1,2,4 - HS voltage range,  pin3 HV 
	
	  
	//pin1,pin2,pin4 HS, pin3 HV 
	instrMode ="GX1:PWRMODE:HISPEED";
	instrMode[SITE_1][2] = "GX1:PWRMODE:HIVOLTAGE";
	instrMode[SITE_2][2] = "GX1:PWRMODE:HIVOLTAGE";
	instrMode[SITE_3][2] = "GX1:PWRMODE:HIVOLTAGE";
		
	
	answerMode = instrMode;
	DIGITAL.SetInstrumentMode(pins,instrMode);
	CHECK_EQUAL(answerMode, DIGITAL.GetInstrumentMode(pins,"GX1:PWRMODE"));
	// generating error 
	// Attempt to override voltage levels,when pins are set to HS mode.",
	// set level voltage HV but mode is set to HS
	levelM1D[SITE_1][0] = 3.5;  // site1.pin 1  to HV
        DIGITAL.SetVih(pins,levelM1D);  // Generated error
	// Will NOT generate error (fault is deferred till next PatternBurst)
	// Condition: // set mode HS but level is set for HV
	instrMode[SITE_1][2] = "GX1:PWRMODE:HISPEED"; // set mode HS but level is set for HV
	DIGITAL.SetInstrumentMode(pins,instrMode);
	answerMode = instrMode;
	CHECK_EQUAL(answerMode, DIGITAL.GetInstrumentMode(pins,"GX1:PWRMODE"));
	LTXC::GXModesCache *modes_cache = LTXC::GXModesCache::instance();
	if (modes_cache != NULL) {
		utl_IPinML iPins = UTL_GetInternalPinML(pins);
		const LTXC::Core::Resource& iPinsRsrc = iPins.GetFilteredTesterBusResource();
		LTXC::GXModesCache::ConstResourceItemList faultList;
		CHECK_EQUAL(false, modes_cache->checkLevelsModeOK(iPinsRsrc, faultList));
		CHECK_EQUAL(1, faultList.size());
	}

	//---------------------	
	//cout << "Testing Validation Disable ..." << endl;
	
	FloatM1D high(pins.GetNumPins(), 3.1 V);
	FloatM1D low(pins.GetNumPins(),  0.0 V);

	DIGITAL.SetVihVil(pins, 3.0, 0.0); 
	DIGITAL.SetInstrumentMode(pins,"GX1:PWRMODE:HISPEED");

	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(false);   
	
	// must be error: attempt to set voltage level more than in HS mode,
	//but we don't have it.
	DIGITAL.SetVihVil(pins, 3.1, 0.0);

	// FastEdge tests
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true);
        instrMode = "GX1:PWRMODE:FASTEDGE";
	answerMode = instrMode;
	DIGITAL.SetInstrumentMode(pins, instrMode);
	DIGITAL.SetVihVil(pins, 2.5, 0.0); // should be OK, FE is between 0 and 2.6V
	CHECK_EQUAL(answerMode, DIGITAL.GetInstrumentMode(pins,"GX1:PWRMODE")); // everyone in FastEdge mode

	levelM1D = 2.65;
        drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(false);
        DIGITAL.SetVih(pins, levelM1D); // not valid, but ExtendedValidation is currently disabled
        drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true);
	DIGITAL.SetVih(pins, levelM1D); // error, beyond max for FE and ExtendedValidation is enabled (see err file)

	instrMode = "GX1:PWRMODE:HIVOLTAGE";
	answerMode = instrMode;
	DIGITAL.SetInstrumentMode(pins, instrMode);
	DIGITAL.SetVih(pins, levelM1D); // OK

	levelM1D = 3.1;
	instrMode = "GX1:PWRMODE:HISPEED";
	answerMode = instrMode;
	DIGITAL.SetInstrumentMode(pins, instrMode);
	DIGITAL.SetVih(pins, levelM1D); // error, out of HS range (see err file)
	levelM1D = 2.9;
	instrMode = "GX1:PWRMODE:HIVOLTAGE";
	answerMode = instrMode;
	DIGITAL.SetInstrumentMode(pins, instrMode);
	CHECK_EQUAL(answerMode, DIGITAL.GetInstrumentMode(pins, "GX1:PWRMODE"));
	DIGITAL.SetVih(pins, levelM1D); // OK

	instrMode = "GX1:PWRMODE:HISPEED";
	answerMode = instrMode;
	DIGITAL.SetInstrumentMode(pins, instrMode);
	DIGITAL.SetVih(pins, 2.95); // OK, under 3V
	CHECK_EQUAL(answerMode, DIGITAL.GetInstrumentMode(pins, "GX1:PWRMODE"));

	if (modes_cache != NULL) {
		utl_IPinML iPins = UTL_GetInternalPinML(pins);
		const LTXC::Core::Resource& iPinsRsrc = iPins.GetFilteredTesterBusResource();
		LTXC::GXModesCache::ConstResourceItemList faultList;
		CHECK_EQUAL(true, modes_cache->checkLevelsModeOK(iPinsRsrc, faultList));
		CHECK_EQUAL(0, faultList.size());
	}

	instrMode = "GX1:PWRMODE:FASTEDGE";
	answerMode = instrMode;
	DIGITAL.SetInstrumentMode(pins, instrMode);
	DIGITAL.SetVihVil(pins, 2.55, 1.2);
	CHECK_EQUAL(answerMode, DIGITAL.GetInstrumentMode(pins, "GX1:PWRMODE"));
	DIGITAL.SetVil(pins, -0.5); // out of range for FastEdge, see err file
        instrMode = "GX1:PWRMODE:HIVOLTAGE";
	answerMode = instrMode;
	DIGITAL.SetInstrumentMode(pins, instrMode);
	CHECK_EQUAL(answerMode, DIGITAL.GetInstrumentMode(pins, "GX1:PWRMODE"));
	DIGITAL.SetVil(pins, -1.0); // acceptable for High Voltage
	CHECK_EQUAL(answerMode, DIGITAL.GetInstrumentMode(pins, "GX1:PWRMODE"));
	DIGITAL.SetVil(pins, -2.5); // error even in high voltage mode, see err file
	DIGITAL.SetInstrumentMode(pins, "GX1:PWRMODE:FASTEDGE");
	DIGITAL.SetVil(pins, 0.0); // OK for FastEdge
	instrMode = "GX1:PWRMODE:FASTEDGE";
	answerMode = instrMode;
	DIGITAL.SetInstrumentMode(pins, instrMode);
	CHECK_EQUAL(answerMode, DIGITAL.GetInstrumentMode(pins, "GX1:PWRMODE"));
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(false); 

// SlewRate tests
	DIGITAL.SetInstrumentMode(pins,"GX1:PWRMODE:HIVOLTAGE");
        instrMode = "GX1:SLEWRATE:MAX";
	DIGITAL.SetInstrumentMode(pins,instrMode);
	CHECK_EQUAL("GX1:SLEWRATE:MAX", DIGITAL.GetInstrumentMode(pins,"GX1:SLEWRATE"));
        instrMode = "GX1:SLEWRATE:MIN";
	DIGITAL.SetInstrumentMode(pins,instrMode);
	CHECK_EQUAL("GX1:SLEWRATE:MIN", DIGITAL.GetInstrumentMode(pins,"GX1:SLEWRATE"));
	DIGITAL.SetInstrumentMode(pins,"GX1:PWRMODE:HISPEED");
	CHECK_EQUAL("GX1:SLEWRATE:MAX", DIGITAL.GetInstrumentMode(pins,"GX1:SLEWRATE"));
	DIGITAL.SetInstrumentMode(pins,instrMode);		// should flag error

	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true);   

}



// Test Load Mode, including serialization iterators and "current clamp" settings using IRange
TEST(LoadMode)
{
     PinML pins("pinGroup1");
     cout << "The pin group is " << pins << endl;
     DigitalLoadModeM1D loadMode(pins.GetNumPins());

     DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

     cout << "Test 1, all 4 pins parallel" << endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD);
     CHECK_EQUAL(DIGITAL_LD_MODE_RLOAD, DIGITAL.GetLoadMode(pins));

     cout << "Test 2, turn off 2 pins" << endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     cout << "Test 3, turn off other 2 pins" << endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     cout << "Test 4, serialize 2 pins by site, 2 pins parallel" << endl;
     loadMode[SITE_1][0] = DIGITAL_LD_MODE_RLOAD;
     loadMode[SITE_1][1] = DIGITAL_LD_MODE_RLOAD;
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     cout << "Test 5, turn them all off, should serialize 2 pins due to cached values, other 2 pins should not change" << endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     cout << "Test 6, all 4 pins on. Should be parallel again" << endl;
     FloatM1D rlv(pins.GetNumPins(), 950.00);
     FloatM1D expected_rlv(pins.GetNumPins(),1000.00);

     DIGITAL.SetRlv (pins, rlv);
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
     CHECK_CLOSE(expected_rlv, DIGITAL.GetRlv(pins), 1e-9);

     cout << "Test 7, turn them all off, should be parallel" << endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     cout << "Test 8, all 4 pins on. Should be parallel writes - min Value" << endl;
     rlv =  80.0;
     expected_rlv = 680.00;
     DIGITAL.SetRlv (pins, rlv); 
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
     CHECK_CLOSE(expected_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

     cout << "Test 9, all 4 pins on. Should be multiple writes due to rlv being different" << endl;
     rlv.SetValue(0, 780.0);
     expected_rlv.SetValue(0, 820.0);
     DIGITAL.SetRlv (pins, rlv); 
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
     CHECK_CLOSE(expected_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

     cout << "Test 10, turn them all off, should still serialize" << endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     cout << "Test 11, all 4 pins on. Should be parallel again" << endl;
     rlv = 910.0;
     expected_rlv = 1000.0;

     DIGITAL.SetRlv (pins, rlv); 
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
     CHECK_CLOSE(expected_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

     rlv = 4500;
     expected_rlv = 4200.0;

     DIGITAL.SetRlv (pins, rlv); 
     CHECK_CLOSE(expected_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

     rlv =  680.0;
     DIGITAL.SetRlv (pins, rlv); 
     CHECK_CLOSE(rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

     rlv =  820.0;
     DIGITAL.SetRlv (pins, rlv); 
     CHECK_CLOSE(rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());
     
     rlv =  1000.0;
     DIGITAL.SetRlv (pins, rlv); 
     CHECK_CLOSE(rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

     rlv =  4200.0;
     DIGITAL.SetRlv (pins, rlv); 
     CHECK_CLOSE(rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());

     DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
     DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}


TEST(Levels)
{

	PinML pins("pinGroup1");
	cout << "--Running Levels Test..." << endl;

	
	FloatM1D high(pins.GetNumPins(), 2 V);
	FloatM1D low(pins.GetNumPins(), 1 V);

	DIGITAL.SetVihVil(pins, high, low);
	
	////////////Level Object Testing//////////////
	UnitTestSetupObjects setupObjects("lvl");
	CHECK(setupObjects.Valid());
	CHECK_CLOSE(2.2, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(0.8, DIGITAL.GetVil(pins), 0.01);
	CHECK_CLOSE(1.7, DIGITAL.GetVoh(pins), 0.01);
	CHECK_CLOSE(0.2, DIGITAL.GetVol(pins), 0.01);
	CHECK_CLOSE(1.5, DIGITAL.GetVref(pins), 0.01);

//	CHECK(DIGITAL.GetVol(pins) == UTL_VOID_VALUE);
	//////////end of Level Object Testing/////////


	DIGITAL.SetVihVil(pins, high, low);
	CHECK_CLOSE(high, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(low, DIGITAL.GetVil(pins), 0.01);

	VarigateFloatM1D(high);
	VarigateFloatM1D(low);

	high[SITE_1] = 1.5;
	DIGITAL.SetVihVil(pins, high, low);
	CHECK_CLOSE(high, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(low, DIGITAL.GetVil(pins), 0.01);

	high = 1.5;
	low = 1;

	DIGITAL.SetVohVol(pins, high, low);
	CHECK_CLOSE(high, DIGITAL.GetVoh(pins), 0.01);
	CHECK_CLOSE(low, DIGITAL.GetVol(pins), 0.01);

	VarigateFloatM1D(high);
	VarigateFloatM1D(low);

	DIGITAL.SetVohVol(pins, high, low);
	CHECK_CLOSE(high, DIGITAL.GetVoh(pins), 0.01);
	CHECK_CLOSE(low, DIGITAL.GetVol(pins), 0.01);

	FloatM1D vref(pins.GetNumPins(), 2.5 V);

	DIGITAL.SetVref(pins, vref);
	CHECK_CLOSE(vref, DIGITAL.GetVref(pins), 0.01);

	VarigateFloatM1D(vref);
	DIGITAL.SetVref(pins, vref);
	CHECK_CLOSE(vref, DIGITAL.GetVref(pins), 0.01);
}


TEST(LevelObjectDelay)
{
  FloatS DelayTime;
  cout << "--Running LevelObjectDelay Test..." << endl;
  {
      TIME.StartTimer();
      UnitTestSetupObjects setupObjects("lvl_digit_delay_100ms");
      CHECK(setupObjects.Valid());
      DelayTime = TIME.StopTimer();
      cout << "Level DelayTime 100ms: " <<  DelayTime << endl;
      CHECK( DelayTime > 0.1 );
  }
  
  {
      TIME.StartTimer();
      UnitTestSetupObjects setupObjects("lvl_digit_delay_zero");
      CHECK(setupObjects.Valid());
      DelayTime = TIME.StopTimer();
      cout << "Level DelayTime Zero: " <<  DelayTime << endl;
      CHECK( DelayTime > 0.0 );
  }
}

TEST(LevelPerformance)
{
    FloatS DelayTime;

    // Levels object performance testing
    cout << "--Running Levels obejct performance Test:" << endl;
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
    cout << "  Level: lvl_01seg (NumSegments: 1), Total execution time (1000 runs): " <<  feng(DelayTime) << "S, Per execution time: " << feng(DelayTime / 1000.0)  << "S" << endl;

    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
        UnitTestSetupObjects setupObjects("lvl_03seg");
        CHECK(setupObjects.Valid());
    }
    DelayTime = TIME.StopTimer();
    cout << "  Level: lvl_03seg (NumSegments: 3), Total execution time (1000 runs): " <<  feng(DelayTime) << "S, Per execution time: " << feng(DelayTime / 1000.0)  << "S" << endl;

    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
        UnitTestSetupObjects setupObjects("lvl_15seg");
        CHECK(setupObjects.Valid());
    }
    DelayTime = TIME.StopTimer();
    cout << "  Level: lvl_15seg (NumSegments:15), Total execution time (1000 runs): " <<  feng(DelayTime) << "S, Per execution time: " << feng(DelayTime / 1000.0)  << "S" << endl;

    // DIGITAL API performance testing Scalar Values
    cout << "--Running Levels run-time API performance Test: Scalar Values" << endl;

    PinML pins1seg("pinGroup1seg");
    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
	DIGITAL.SetVih(pins1seg,  2.2 V);
	DIGITAL.SetVil(pins1seg,  0.8 V);
	DIGITAL.SetVoh(pins1seg,  1.7 V);
	DIGITAL.SetVol(pins1seg,  0.2 V);
	DIGITAL.SetVref(pins1seg, 1.0 V);
    }
    DelayTime = TIME.StopTimer();
    cout << "  DIGITAL Levels API, Scalar(Num Segments: 1), Total execution time (1000 runs): " <<  feng(DelayTime) << "S, Per execution time: " << feng(DelayTime / 1000.0) << "S" << endl;

    PinML pins3seg("pinGroup3seg");
    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
	DIGITAL.SetVih(pins3seg,  2.2 V);
	DIGITAL.SetVil(pins3seg,  0.8 V);
	DIGITAL.SetVoh(pins3seg,  1.7 V);
	DIGITAL.SetVol(pins3seg,  0.2 V);
	DIGITAL.SetVref(pins3seg, 1.0 V);
    }
    DelayTime = TIME.StopTimer();
    cout << "  DIGITAL Levels API, Scalar(Num Segments: 3), Total execution time (1000 runs): " <<  feng(DelayTime) << "S, Per execution time: " << feng(DelayTime / 1000.0) << "S" << endl;

    PinML pins15seg("pinGroup15seg");
    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
	DIGITAL.SetVih(pins15seg,  2.2 V);
	DIGITAL.SetVil(pins15seg,  0.8 V);
	DIGITAL.SetVoh(pins15seg,  1.7 V);
	DIGITAL.SetVol(pins15seg,  0.2 V);
	DIGITAL.SetVref(pins15seg, 1.0 V);
    }
    DelayTime = TIME.StopTimer();
    cout << "  DIGITAL Levels API, Scalar(Num Segments:15), Total execution time (1000 runs): " <<  feng(DelayTime) << "S, Per execution time: " << feng(DelayTime / 1000.0) << "S" << endl;

    // DIGITAL API performance testing Non Scalar Values
    cout << "--Running Levels run-time API performance Test: Non Scalar Values" << endl;
    
    int npins = pins1seg.GetNumPins();
    FloatM1D vih1seg(npins,2.2);  vih1seg[SITE_1] = 2.1;
    FloatM1D vil1seg(npins,0.8);  vil1seg[SITE_1] = 0.7;
    FloatM1D voh1seg(npins,1.7);  voh1seg[SITE_1] = 1.6;
    FloatM1D vol1seg(npins,0.2);  vol1seg[SITE_1] = 0.1;
    FloatM1D vref1seg(npins,1.0); vref1seg[SITE_1] = 0.9;
    
    
    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
    DIGITAL.SetVih(pins1seg,  vih1seg);
    DIGITAL.SetVil(pins1seg,  vil1seg);
    DIGITAL.SetVoh(pins1seg,  voh1seg);
    DIGITAL.SetVol(pins1seg,  vol1seg);
    DIGITAL.SetVref(pins1seg, vref1seg);
    }
    DelayTime = TIME.StopTimer();
    cout << "  DIGITAL Levels API, Non Scalar(Num Segments: 1), Total execution time (1000 runs): " <<  feng(DelayTime) << "S, Per execution time: " << feng(DelayTime / 1000.0) << "S" << endl;

    npins = pins3seg.GetNumPins();
    FloatM1D vih3seg(npins,2.2);  vih3seg[SITE_1] = 2.1;
    FloatM1D vil3seg(npins,0.8);  vil3seg[SITE_1] = 0.7;
    FloatM1D voh3seg(npins,1.7);  voh3seg[SITE_1] = 1.6;
    FloatM1D vol3seg(npins,0.2);  vol3seg[SITE_1] = 0.1;
    FloatM1D vref3seg(npins,1.0); vref3seg[SITE_1] = 0.9;

    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
    DIGITAL.SetVih(pins3seg,  vih3seg);
    DIGITAL.SetVil(pins3seg,  vil3seg);
    DIGITAL.SetVoh(pins3seg,  voh3seg);
    DIGITAL.SetVol(pins3seg,  vol3seg);
    DIGITAL.SetVref(pins3seg, vref3seg);
    }
    DelayTime = TIME.StopTimer();
    cout << "  DIGITAL Levels API, Non Scalar(Num Segments: 3), Total execution time (1000 runs): " <<  feng(DelayTime) << "S, Per execution time: " << feng(DelayTime / 1000.0) << "S" << endl;

    npins = pins15seg.GetNumPins();
    FloatM1D vih15seg(npins,2.2);  vih15seg[SITE_1] = 2.1;
    FloatM1D vil15seg(npins,0.8);  vil15seg[SITE_1] = 0.7;
    FloatM1D voh15seg(npins,1.7);  voh15seg[SITE_1] = 1.6;
    FloatM1D vol15seg(npins,0.2);  vol15seg[SITE_1] = 0.1;
    FloatM1D vref15seg(npins,1.0); vref15seg[SITE_1] = 0.9;
    
    TIME.StartTimer();
    for (int ii = 0; ii < 1000; ++ii) {
    DIGITAL.SetVih(pins15seg,  vih15seg);
    DIGITAL.SetVil(pins15seg,  vil15seg);
    DIGITAL.SetVoh(pins15seg,  voh15seg);
    DIGITAL.SetVol(pins15seg,  vol15seg);
    DIGITAL.SetVref(pins15seg, vref15seg);
    }
    DelayTime = TIME.StopTimer();
    cout << "  DIGITAL Levels API, Non Scalar(Num Segments:15), Total execution time (1000 runs): " <<  feng(DelayTime) << "S, Per execution time: " << feng(DelayTime / 1000.0) << "S" << endl;
}

TEST(Pin_States)
{
	cout << "--Running Pin States Test..." << endl;

	PinML pins("pinGroup1");
	CHECK(pins.Valid());

	// Test Drive States
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
    CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));

    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));

    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);

    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));

    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

    // Test Compare States
    DIGITAL.SetVihVil(pins, 2.5 V, 0.6 V);
	DIGITAL.SetVoh(pins, 2.0 V);
	DIGITAL.SetVref(pins, 1.5 V);
	CHECK_CLOSE( 1.5 V , DIGITAL.GetVref(pins), 0.01);

	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);

	DigitalCmpStateM1D cmpState(pins.GetNumPins());
	DigitalCmpStateM1D expState(pins.GetNumPins());
	DigitalCmpStateM1D simState(pins.GetNumPins());
	DigitalDrvStateM1D drvState(pins.GetNumPins());

	// Testing by real executing ReadCompareState: simState = UTL_VOID
	// When simState has some sim value, the ReadCompareState function is not executed
	// and cmpState = simState in property manager
	simState = UTL_VOID;

	// DriveMode Pattern - DriveState Low - ReadCompareState Low
	drvState = DIGITAL_DRV_STATE_LOW;
	DIGITAL.SetDriveState(pins, drvState);
	DIGITAL.ReadCompareState(pins, cmpState, simState);
	
	expState =  DIGITAL_CMP_STATE_LOW;
	CHECK_EQUAL(expState, cmpState);

	// DriveMode Pattern - DriveState Low/High mixed - ReadCompareState Low/High
	drvState[SITE_1][0] = DIGITAL_DRV_STATE_HIGH;
	drvState[SITE_2][1] = DIGITAL_DRV_STATE_HIGH;
	DIGITAL.SetDriveState(pins,drvState);
	DIGITAL.ReadCompareState(pins, cmpState, simState);

	expState[SITE_1][0] = DIGITAL_CMP_STATE_HIGH;
	expState[SITE_2][1] = DIGITAL_CMP_STATE_HIGH;
	CHECK_EQUAL(expState, cmpState);
	
	// DriveMode Pattern - DriveState High- ReadCompareState High
	drvState = DIGITAL_DRV_STATE_HIGH;
	DIGITAL.SetDriveState(pins, drvState);
	DIGITAL.ReadCompareState(pins, cmpState, simState);

	expState =  DIGITAL_CMP_STATE_HIGH;
	CHECK_EQUAL(expState, cmpState);
	
	// Testing executing ReadCompareState in sim mode
	// simState has some sim value
	// In this case the driver internal functions 
  	// ReadCompareState,TestCompareState is not executed 
	// ksahakya: Below checking is dummy,and should be deleted  
	
	// DriveMode Pattern - DriveState Low - CompareState Low
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
	CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
	expState = DIGITAL_CMP_STATE_LOW;
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);

	TMResultM result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);

	// CompareStateSequential test
	FloatM1D delay(pins.GetNumPins(), 0.01);
    DigitalDrvStateM1D seqDrvState(pins.GetNumPins(), DIGITAL_DRV_STATE_LOW);
	result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	// DriveMode Pattern - DriveState High - CompareState High
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
	CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
	expState = DIGITAL_CMP_STATE_HIGH;
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);

	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	// CompareStateSequential test
    seqDrvState = DIGITAL_DRV_STATE_HIGH;
	result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);

}

TEST(GDT_MSPFrame_LJC_Properties)
{
    PinML pins("pin1+pin5+pin7");
    PinML pins1Seg("pin1");
    PinML pins2Seg("pin5");
    PinML pins3Seg("pin7");
    cout << "--Running GDT_MSPFrame_LJC_Properties Test..." << endl;
    
    int npins = pins.GetNumPins();
    UTL_PROPERTY_MANAGER *DigPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("digital");

    // Testing DIGITAL_PR_MSP_FRAME_LGTH property
    UnsignedM1D FrameLength(pins1Seg.GetNumPins());

    // WriteProperty for DIGITAL_PR_MSP_FRAME_LGTH only used for testing GetPorpery below.
    // It has restriction - it should be used only with scalar value in the array
    FrameLength = 10;
    DigPropMan->WriteProperty(DIGITAL_PR_MSP_FRAME_LGTH, pins1Seg, FrameLength);
    Breakpoint("MSP_FRAME_LGTH = 10"); // check in the GDT "USEQ FRAME" value

    FrameLength = 15;
    DigPropMan->WriteProperty(DIGITAL_PR_MSP_FRAME_LGTH, pins2Seg, FrameLength);
    Breakpoint("MSP_FRAME_LGTH = 15");
    
    FrameLength = 65535;
    DigPropMan->WriteProperty(DIGITAL_PR_MSP_FRAME_LGTH, pins3Seg, FrameLength);
    Breakpoint("MSP_FRAME_LGTH = 65535");

    FrameLength.Resize(npins,0,SV_CONTENT_LOSE); // clear variable
    DigPropMan->GetProperty(DIGITAL_PR_MSP_FRAME_LGTH, pins, FrameLength);
    UnsignedM1D ExpectedValue(npins);
    ExpectedValue.SetValue(0,10);
    ExpectedValue.SetValue(1,15);
    ExpectedValue.SetValue(2,65535);
    CHECK_EQUAL(ExpectedValue,FrameLength);
    //cout << " GDT_MSPFrame_LJC_Properties " << FrameLength << endl;

    // Testing DIGITAL_PR_LJC_MODE property
    // It was tested by Mark's HUT. 
    // in EUT the testing is not completed- is absent checking with expected value
    FloatM1D LJCDDS(npins);
    UnsignedM1D LJCclockDiv(npins);
    BoolM1D LJCConnect(npins);
    UTL_DigitalLJCModeStruct LJCStruct(LJCDDS, LJCclockDiv, LJCConnect);
    DigPropMan->GetProperty(DIGITAL_PR_LJC_MODE, pins, LJCStruct);
}

TEST(Initialize)
{
	PinML pins("pinGroup1");
	cout << "--Running Initialize Test..." << endl;

	DIGITAL.SetVih(pins, 2.5 V);
	DIGITAL.SetVil(pins, 0.9 V);
	DIGITAL.SetVoh(pins, 2.3 V);
	DIGITAL.SetVref(pins, 1.7 V);

	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
	DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);

	DIGITAL.Initialize(pins);

	//Connect
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

	// Pin Modes
	CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));
	CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));

	// Drive State
	CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

	// Levels
	CHECK_CLOSE(0.0, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVoh(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 0.01);
}


// Test the miscellaneous routines
TEST(Miscellaneous)
{
  cout << "--Running Miscellaneous Test...\n";
  PinML pins("pinGroup1");
  DIGITAL.SetTimeout(0.01);
  CHECK_EQUAL(0.01, DIGITAL.GetTimeout());
  DIGITAL.SetInvalidFloatValue ( -999.10);
  CHECK_EQUAL(-999.10, DIGITAL.GetInvalidFloatValue());
  DIGITAL.SetInvalidIntegerValue ( -9999);
  CHECK_EQUAL(-9999, DIGITAL.GetInvalidIntegerValue());

  DIGITAL.Initialize (pins);
  CHECK_EQUAL(pow(2.0,33), DIGITAL.GetInvalidFloatValue());
  CHECK_EQUAL(2147483630, DIGITAL.GetInvalidIntegerValue());
  
}

#if 0
TEST(DefaultsAtEndOfTest)
{
	// run both on simulator and tester
	cout << "Running Defauts At End of Test..." << endl;
	PinML pins("pinGroup1");
	CHECK(pins.Valid());

	//Connect
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

	// Pin Modes
	CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(pins));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

	//Drive State
	CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

	// Levels
	CHECK_CLOSE(0.0, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVoh(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 0.01);
}
#endif
