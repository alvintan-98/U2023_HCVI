//-----------------------------------------------------------------------------
// TestHvviEUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the Hvvi drivers.
// Requires a tester with at least 2 Hvvi boards, in order to pass.
// The TestHvvi.uno file must be adjusted to match the hvvi boards in the particular tester.
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

//
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

//StiDrivers
#include "Hvvi/Hvvi.h"


#include "config/xseries_hvvi/HVVIGlobals.h"
#include "manager/TesterBusIf.h"

using namespace LTXC;

#define MAX_RESOURCES_PER_CHANNEL_HVVI_PHX (6)
#define UTL_HVVI_MAX_CHANNELS ( 256 )

#define HVVI_MAX_RAIL         ( 100.0 )
#define HVVI_MIN_RAIL         (-40.0 )

#define HVVI_ICLAMP_MIN       (-0.5 )
#define HVVI_ICLAMP_MAX       ( 0.5 )
#define HVVI_CONT_ICLAMP_MIN  (-0.05 )
#define HVVI_CONT_ICLAMP_MAX  ( 0.05 )

#define HVVI_VCLAMP_MIN_PHX   (-102.0 )
#define HVVI_VCLAMP_MAX_PHX   ( 102.0 )

#define HVVI_VCLAMP_MIN_XS    (-40.0 )
#define HVVI_VCLAMP_MAX_XS    ( 100.0 )

#define HVVI_MAX_MAX_RAIL     (  100.0 )
#define HVVI_MIN_MAX_RAIL     (   40.0 )
#define HVVI_MAX_MIN_RAIL     (  -40.0 )
#define HVVI_MIN_MIN_RAIL     ( -100.0 )

//#define HVVI_MAX_VOLTAGE    ( 100.0 )
#define HVVI_MIN_VOLTAGE_PHX  (-100.0 )
#define HVVI_MIN_VOLTAGE_XS   (-40.0 )

//#define HVVI_MAX_CURRENT    ( 0.5 )
#define HVVI_MIN_CURRENT      (-0.5 ) 

#define HVVI_MAX_VRANGE       ( 100.0 )   
#define HVVI_MIN_VRANGE       ( 2.5 )   

#define HVVI_MAX_IRANGE       ( 0.5 )   
#define HVVI_MIN_IRANGE       ( 5e-6 )   

#define HVVI_DEFAULT_IRANGE   ( 0.05 ) 
#define HVVI_DEFAULT_VRANGE   ( 10.0 )
#define HVVI_DEFAULT_VOLTAGE  ( 0.0 )
#define HVVI_DEFAULT_CURRENT  ( 0.0 )
#define HVVI_DEFAULT_ICLAMP_MIN ( -0.05 )
#define HVVI_DEFAULT_ICLAMP_MAX ( 0.05 )
#define HVVI_DEFAULT_VCLAMP_MIN ( -10.0 )
#define HVVI_DEFAULT_VCLAMP_MAX ( 10.0 )
#define HVVI_DEFAULT_RAIL_VMAX  ( 100.0 )
#define HVVI_DEFAULT_RAIL_VMIN  ( -40.0 )
#define HVVI_DEFAULT_RIPPLE_GAIN ( 50.0 )

#define HVVI_MEASURE_DELAY_MIN_PHX  ( 4.0e-6 )
#define HVVI_MEASURE_DELAY_MIN_XS   ( 5.04e-6 )
#define HVVI_MEASURE_DELAY_MAX      ( 0.005 )    // max measure delay of 5 mS

#define HVVI_MAX_AVG_SAMPLES    ( 32768 )    // max samples when averaging
#define HVVI_MAX_SAMPLES        ( 4096  )    // max samples
#define HVVI_MIN_SAMPLES        ( 1     )    // min samples

#define HVVI_MAX_RIPPLE_GAIN    ( 50.0 )
#define HVVI_MIN_RIPPLE_GAIN    ( 5.0  )

#define HVVI_MAX_BANDWIDTH      ( 678600.0 )
#define HVVI_MIN_BANDWIDTH      ( 5300.0   )

#define HVVI_DEFAULT_BANDWIDTH  ( 5300.0 )

// Filling an M1D with a checker pattern:
#define CHECKER_FILL_M1D(var,dim,val1,val2)                            \
{                                                                      \
    var.Resize(dim, SV_CONTENT_LOSE);                                  \
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)  \
        for (int i = 0; i < dim; i++)                                  \
            var[*siter][i] = (((*siter & 1) && !(i & 1)) ||            \
            (!(*siter & 1) && (i & 1))) ? val1: val2;                  \
}                                                                      \

// Filling an M1D with a column pattern:
#define COL_FILL_M1D(var,dim,val1,val2)                                \
{                                                                      \
    var.Resize(dim, SV_CONTENT_LOSE);                                  \
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)  \
        for (int i = 0; i < dim; i++)                                  \
            var[*siter][i] = (i & 1) ? val2: val1;                     \
}                                                                      \
            
// Filling an M1D with a row pattern:
#define ROW_FILL_M1D(var,dim,val1,val2)                                \
{                                                                      \
    var.Resize(dim, SV_CONTENT_LOSE);                                  \
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)  \
        for (int i = 0; i < dim; i++)                                  \
            var[*siter][i] = (*siter & 1) ? val1: val2;                \
}                                                                      \


const double PRECISION = .0001;

namespace {
  bool PrepSyncTable(const char *Name) {
    bool ret = false;
    BaseSymbol *symb = TR_FindSymbol(Name);
    if (symb != NULL) 
      ret = ((EVO_SyncReference *) symb) -> Execute();
    return ret;
  }

  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("HVVI_DEBUG");
    return debug;
  }

  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinML " << padding << std::endl;
    }
  }

  enum SystemTypes {UNKNOWN_SYS = 0, PHX_SYS, XSERIES_SYS};

  SystemTypes getSystemType () {

    SystemTypes systemType = UNKNOWN_SYS;
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

    if (testerType.empty())                     // No tester type found (when no user_config)
      return systemType;

    if (!testerType.compare("PHX")) {           // PHX tester
      systemType = PHX_SYS;
    } else if (!testerType.compare("Xseries")) { // Xseries tester
      systemType = XSERIES_SYS;
    }
    return systemType;
  }
}

//-----------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-----------------------------------------------------------------------------
#define VOLTAGE_EPSILON 0.5 // uncalibrated - 
#define TRACE_MODE 0

//-----------------------------------------------------------------------------
// Support
//-----------------------------------------------------------------------------
bool UsingTester ()
{
    UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
    return ! UTLDriverManager->GetDriver("vi")->GetPropertyManager()->GetSimulation();
}

TEST(Check_Resources)
{
  if (getSystemType() == XSERIES_SYS) {
    return;
  }

    // run on simulator

	std::cout << "\n============================================================= Check Resources Test ==============="
			  << "===============================================\n";

	UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());
	int iDescriptorsCount = utlRMgr->GetDescriptorNum();
	std::cout << "  Resource Descriptors number is \t\t" << iDescriptorsCount << std::endl;
	UTL_RESOURCE_DESCRIPTOR *pRDcr = NULL;
	for(int iDescIndex = 0; iDescIndex < iDescriptorsCount; ++iDescIndex)
	{
		UTL_RESOURCE_DESCRIPTOR *pTmpRDcr = utlRMgr->GetDescriptorByIndex(iDescIndex);
		if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), UTL_HWTYPE_HVVI))
		{
			pRDcr = pTmpRDcr;
			break;
		}
	}

	if(pRDcr)
	{
	    std::cout << "  HVVI boards Resources number is \t\t" << pRDcr->GetResourceNum() << std::endl;
	    std::cout << "  Channels number per HVVI board is \t\t" 		<< pRDcr->GetNumChannelsPerBoard() << std::endl;
	    std::cout << "  Resources number per HVVI channel is \t\t" 	<< pRDcr->GetNumResourcesPerChannel() << std::endl;
	    std::cout << "  HVVI boards First resource is \t\t" << pRDcr->GetFirstResource() << std::endl;
	    std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
	    		  << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
	    bool failed = false;
	    int resNum = pRDcr->GetResourceNum();
	    int firstRes = pRDcr->GetFirstResource();
	    for(int Res = firstRes; Res < (resNum + firstRes); ++Res)
	    {
			bool valid;
		    int slot = -1;
		    int channel = -1;
		    utlRMgr->GetSlotAndChannel(Res, slot, channel);
		    int instance = utlRMgr->GetInstance(Res);
		    int instance_convert = ((instance - 1) / MAX_RESOURCES_PER_CHANNEL_HVVI_PHX + 1);
		    const char *rsrcName(utlRMgr->GetResourceName(Res));
			Core::Resource tbusRsrc(rsrcName, &valid);

			const utl_PinSRec &pinSRec(utl_PinSRec::Lookup(tbusRsrc.getFirstResourceItem()));
			if (slot     != pinSRec.GetBoardSlot())    valid = false;
			if (channel  != pinSRec.GetBoardChannel()) valid = false;
			if (instance != pinSRec.GetInstance())     valid = false;

		    std::cout <<"  " <<std::setw(20)<< rsrcName
					  <<"  Slot=" << std::setw(2) << slot
					  <<", Channel=" << std::setw(2) << channel
					  <<", Instance=" << std::setw(2) <<instance
					  <<", InstanceConvert=" << std::setw(2) <<instance_convert
					  <<", InstrRelId="<< std::setw(2) << pinSRec.GetTesterBusResourceItem().getInstrRelativeId()
					  <<", Pgid=" << std::setw(5) << pinSRec.GetPgid()
					  <<", PinName="  << std::setw(4) << pinSRec.GetPinName()
					  <<", TesterBus:Rsrc= "<< tbusRsrc;
			if (!valid)
			{
				failed = true;
				std::cout << " **NotValid";
			}
		    std::cout << std::endl;
	    }

	    if (failed)
	    {
	    	std::cout << "*** Check Resources is failed. ***" << std::endl;
	    }
	    std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
	    		  << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
	}
}

TEST(EnableExtendedValidation)
{
    // Note that this must be the very first thing we do, otherwise
    // once used, the pins will no pick up the validation HW types,
    // because their dirty flags will be cleared.
    
    std::cout << "Enabling the extended validation..." << std::endl;
    
    int ht;
    ht = UTL_RESOURCE_MANAGER::instance()->GetHardwareType ("HVVI");
    UTL_AddValidationTypes ("hvvipins", &ht, 1);  

    UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("vi")->
    	GetPropertyManager()->SetExtendedValidation(true);
}


//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------

TEST(Defaults)
{ 
    std::cout << "Testing default settings..." << std::endl;
    SystemTypes systemType = getSystemType();

    PinML pins = "hvviPins";
    CHECK(pins.Valid());

    FloatM1D hvvi_measure_delay_min(pins.GetNumPins());
    
    if (systemType == PHX_SYS) {
      hvvi_measure_delay_min = HVVI_MEASURE_DELAY_MIN_PHX;
    } else {
      hvvi_measure_delay_min = HVVI_MEASURE_DELAY_MIN_XS;
    }

    // Config:
    FloatM1D configV = VI.GetConfigV (pins); 
    FloatM1D configI = VI.GetConfigI (pins); 
    CHECK(configV < HVVI_MAX_VOLTAGE + PRECISION && configV > HVVI_MAX_VOLTAGE - PRECISION);
    CHECK(configI < HVVI_MAX_CURRENT + PRECISION && configI > HVVI_MAX_CURRENT - PRECISION);
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode (pins));

    // Connect:
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode (pins));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode (pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode (pins));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState (pins));

    // Triggers:
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState (pins, VI_TRIGGER_START));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));

    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef (pins, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef (pins, VI_TRIGGER_STEP));

    // Rails:
    CHECK_EQUAL(HVVI_DEFAULT_RAIL_VMAX, VI.GetRailVmax(pins));
    CHECK_EQUAL(HVVI_DEFAULT_RAIL_VMIN, VI.GetRailVmin(pins));

    // Compensation:
    CHECK_EQUAL(false, VI.GetAmmeterCompensationState(pins));
    CHECK_EQUAL(HVVI_DEFAULT_BANDWIDTH, VI.GetBandwidth(pins));

    // Force:
    CHECK_EQUAL(HVVI_DEFAULT_ICLAMP_MAX, VI.GetClampImax (pins));
    CHECK_EQUAL(HVVI_DEFAULT_ICLAMP_MIN, VI.GetClampImin (pins));
    CHECK_EQUAL(HVVI_DEFAULT_VCLAMP_MAX, VI.GetClampVmax (pins));
    CHECK_EQUAL(HVVI_DEFAULT_VCLAMP_MIN, VI.GetClampVmin (pins));
    
    CHECK_EQUAL(HVVI_DEFAULT_VOLTAGE, VI.GetForceV (pins));
    CHECK_EQUAL(HVVI_DEFAULT_CURRENT, VI.GetForceI (pins));
    
    CHECK_EQUAL(HVVI_DEFAULT_VRANGE, VI.GetForceVRange (pins));
    CHECK_EQUAL(HVVI_DEFAULT_IRANGE, VI.GetForceIRange (pins));
    
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType (pins));

    // Measure setup:
    CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));

    CHECK_EQUAL(HVVI_DEFAULT_VRANGE, VI.GetMeasureVRange(pins));
    CHECK_EQUAL(HVVI_DEFAULT_IRANGE, VI.GetMeasureIRange(pins));
    
    CHECK_EQUAL(1, VI.GetMeasureSamples(pins));

    CHECK_EQUAL(hvvi_measure_delay_min, VI.GetMeasureDelay(pins));

    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));

    CHECK_EQUAL(100e6, VI.GetMeasureFilterFrequency(pins));

    CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType (pins));

    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode (pins));

    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());

    // Misc
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy (pins));
    CHECK_EQUAL(1, VI.GetTimeout());
    CHECK_EQUAL(0, VI.ReadAlarms(pins));
    CHECK_EQUAL(1, VI.ReadDutyCycleCredit(pins));
    
    if (getSystemType() == PHX_SYS) {
      CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pins));
      CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleMode(pins));
      CHECK_CLOSE(HVVI_DEFAULT_RIPPLE_GAIN, VI.GetRippleGain(pins), 1e-9);
      CHECK_EQUAL(false, VI.GetAmmeterCompensationState(pins));

    // Transient Detect
      CHECK_EQUAL(false, VI.GetTransientEnable(pins));
      CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
      CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
      CHECK_EQUAL(HVVI_MAX_VOLTAGE, VI.GetTransientHighLimit(pins));
      CHECK_EQUAL(HVVI_MIN_VOLTAGE_PHX, VI.GetTransientLowLimit(pins));
    }
}

TEST(Initialize)
{ 
    std::cout << "Testing Initialize API..." << std::endl;
    SystemTypes systemType = getSystemType();
    
    PinML pins = "hvviPins";
    CHECK(pins.Valid());

    FloatM1D hvvi_measure_delay_min(pins.GetNumPins());
    
    if (systemType == PHX_SYS) {
      hvvi_measure_delay_min = HVVI_MEASURE_DELAY_MIN_PHX;
    } else {
      hvvi_measure_delay_min = HVVI_MEASURE_DELAY_MIN_XS;
    }
    
    if (systemType == PHX_SYS) {
      CHECK(PrepSyncTable("MySyncTable"));

    // Set values other than default values and check
      VI.SetTimeout(0.5);
      CHECK_EQUAL(0.5, VI.GetTimeout());
      VI.SetMeasureMethod(MEASURE_SERIAL);
      CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());
      VI.SetInvalidMeasureValue(pins, 123456789.0);
      CHECK_CLOSE(123456789.0, VI.GetInvalidMeasureValue(pins), 1e-9);
      VI.SetMeasureDelay(pins, 10.0e-6);
      CHECK_CLOSE(10.0e-6, VI.GetMeasureDelay(pins), 1e-9);
      VI.SetMeasureSamples(pins, 100);
      CHECK_EQUAL(100, VI.GetMeasureSamples(pins));
      VI.SetSwitchMode (pins, VI_SWITCH_HOT);
      CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
      VI.Connect (pins, VI_TO_DUT, VI_MODE_VM);
      CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
      CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(pins));
      VI.Gate (pins, VI_GATE_OFF_HIZ);
      CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(pins));
      VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "MySyncRef1");
      CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
      CHECK_EQUAL("MySyncRef1", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
      VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "MySyncRef1");
      CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
      CHECK_EQUAL("MySyncRef1", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
      VI.ConnectDZ (pins, VI_MODE_REMOTE);
      CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
      VI.SetRailsV(pins, 40 V, -100 V);
      CHECK_EQUAL(HVVI_MIN_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MIN_MIN_RAIL, VI.GetRailVmin(pins));
      VI.SetMeasureVRange(pins, 25.0);
      CHECK_EQUAL(25.0, VI.GetMeasureVRange(pins));
      VI.SetMeasureIRange(pins, 5e-3);
      CHECK_CLOSE(5e-3, VI.GetMeasureIRange(pins), 1e-9);
      VI.SetClampsI(pins, 2e-3);
      CHECK_CLOSE(2e-3, VI.GetClampImax(pins), 1e-9);
      CHECK_CLOSE(-2e-3, VI.GetClampImin(pins), 1e-9);
      VI.SetClampsV(pins, 20, -15.0);
      CHECK_CLOSE(20.0, VI.GetClampVmax(pins), 1e-9);
      CHECK_CLOSE(-15.0, VI.GetClampVmin(pins), 1e-9);
      VI.ForceV(pins, 20.0);
      CHECK_CLOSE(20.0, VI.GetForceV(pins), 1e-9);
      CHECK_CLOSE(25.0, VI.GetForceVRange(pins), 1e-9);
      VI.ForceI(pins, 1e-3);
      CHECK_CLOSE(1e-3, VI.GetForceI(pins), 1e-9);
      CHECK_CLOSE(5e-3, VI.GetForceIRange(pins), 1e-9);
      CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
      VI.SetRippleGain(pins, 5.0);
      CHECK_CLOSE(5.0, VI.GetRippleGain(pins), 1e-9);
      VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);
      CHECK_EQUAL(VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath(pins));
      CHECK_EQUAL(VI_RIPPLE_INVERTED, VI.GetRippleMode(pins));
      VI.SetAmmeterCompensation(pins, true);
      CHECK_EQUAL(true, VI.GetAmmeterCompensationState(pins));
      VI.SetBandwidth(pins, 40e3);
      CHECK_EQUAL(42000, VI.GetBandwidth(pins));
    }

    // initialize
    VI.Initialize (pins);

    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

    CHECK_EQUAL(1.0, VI.GetTimeout());

    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());

    CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 0.00000001);

    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
    
    CHECK_CLOSE(hvvi_measure_delay_min, VI.GetMeasureDelay(pins), 0.00000001);
    
    CHECK_EQUAL(1, VI.GetMeasureSamples(pins));
 
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pins));

    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    
    if (systemType == PHX_SYS) {
      CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode (pins));
    }
    
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));

    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
    
    if (systemType == PHX_SYS) {
      CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
      CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
    }

    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));

    CHECK_CLOSE(HVVI_CONT_ICLAMP_MIN, 		VI.GetClampImin(pins), 1e-9);
    CHECK_CLOSE(HVVI_CONT_ICLAMP_MAX, 		VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(HVVI_DEFAULT_VCLAMP_MIN, 	VI.GetClampVmin(pins), 1e-9);
    CHECK_CLOSE(HVVI_DEFAULT_VCLAMP_MAX, 	VI.GetClampVmax(pins), 1e-9);

    if (systemType == PHX_SYS) {
      CHECK_EQUAL(VI_FORCE_V, 				VI.GetForceType(pins));
      CHECK_EQUAL(HVVI_DEFAULT_VOLTAGE, 		VI.GetForceV(pins));
      CHECK_EQUAL(HVVI_DEFAULT_CURRENT, 		VI.GetForceI(pins));
      CHECK_EQUAL(HVVI_DEFAULT_VRANGE, 		VI.GetForceVRange(pins));
      CHECK_EQUAL(HVVI_DEFAULT_IRANGE, 		VI.GetForceIRange(pins));
      CHECK_EQUAL(HVVI_DEFAULT_RAIL_VMAX,     VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_DEFAULT_RAIL_VMIN,     VI.GetRailVmin(pins));
      CHECK_EQUAL(HVVI_DEFAULT_VRANGE, 		VI.GetMeasureVRange(pins));
      CHECK_EQUAL(HVVI_DEFAULT_IRANGE, 		VI.GetMeasureIRange(pins));
      CHECK_EQUAL(VI_RIPPLE_DISCONNECTED,		VI.GetRippleConnectPath(pins));
      CHECK_EQUAL(VI_RIPPLE_NONINVERTED,		VI.GetRippleMode(pins));
      CHECK_EQUAL(HVVI_DEFAULT_RIPPLE_GAIN,   VI.GetRippleGain(pins));
      CHECK_EQUAL(false, 						VI.GetAmmeterCompensationState(pins));
      CHECK_EQUAL(HVVI_DEFAULT_BANDWIDTH, 	VI.GetBandwidth(pins));
      CHECK_EQUAL(0, VI.ReadAlarms(pins));
    }
}

TEST(Constraints)
{
  if (getSystemType() == XSERIES_SYS) {
    return;
  }
  
	PinML		pins ("hvviPins");
	IntS1D		Max_ivalue, Min_ivalue;
	UnsignedS1D	Max_uvalue, Min_uvalue;
	FloatS1D	Max_fvalue, Min_fvalue;

	std::cout << "Testing GetConstraints API..." << std::endl;

	VI.GetConstraints(pins, VI_CONSTR_VFORCE, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_VCLAMP_MAX_PHX, Max_fvalue);
    CHECK_EQUAL(HVVI_VCLAMP_MIN_PHX, Min_fvalue);
    //std::cout << "Force voltage range: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

	VI.GetConstraints(pins, VI_CONSTR_IFORCE, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_MAX_CURRENT, Max_fvalue);
    CHECK_EQUAL(HVVI_MIN_CURRENT, Min_fvalue);
    //std::cout << "Force current range: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

    VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_VCLAMP_MAX_PHX, Max_fvalue);
    CHECK_EQUAL(HVVI_VCLAMP_MIN_PHX, Min_fvalue);
    //std::cout << "Upper voltage clamp range: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

    VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_VCLAMP_MAX_PHX, Max_fvalue);
    CHECK_EQUAL(HVVI_VCLAMP_MIN_PHX, Min_fvalue);
    //std::cout << "Lower voltage clamp range: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

    VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_MAX_CURRENT, Max_fvalue);
    CHECK_EQUAL(0.0, Min_fvalue);
    //std::cout << "Upper current clamp range: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

    VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(0.0, Max_fvalue);
    CHECK_EQUAL(HVVI_MIN_CURRENT, Min_fvalue);
    //std::cout << "Lower current clamp range: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

	VI.GetConstraints(pins, VI_CONSTR_VMEASURE, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_MAX_VOLTAGE, Max_fvalue);
    CHECK_EQUAL(HVVI_MIN_VOLTAGE_PHX, Min_fvalue);
    //std::cout << "Measure voltage range: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

	VI.GetConstraints(pins, VI_CONSTR_IMEASURE, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_MAX_CURRENT, Max_fvalue);
    CHECK_EQUAL(HVVI_MIN_CURRENT, Min_fvalue);
    //std::cout << "Measure current range: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

	VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, Max_uvalue, Min_uvalue);
    CHECK_EQUAL(HVVI_MAX_SAMPLES, Max_uvalue);
    CHECK_EQUAL(HVVI_MIN_SAMPLES, Min_uvalue);
    //std::cout << "Measure samples: max: " << Max_uvalue << " , min: " << Min_uvalue << std::endl;

	VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_MEASURE_DELAY_MAX, Max_fvalue);
    CHECK_EQUAL(HVVI_MEASURE_DELAY_MIN_PHX, Min_fvalue);
    //std::cout << "Measure delay: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

	VI.GetConstraints(pins, VI_CONSTR_RIPPLE_GAIN, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_MAX_RIPPLE_GAIN, Max_fvalue);
    CHECK_EQUAL(HVVI_MIN_RIPPLE_GAIN, Min_fvalue);
    //std::cout << "Ripple gain: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

	VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_MAX_VOLTAGE, Max_fvalue);
    CHECK_EQUAL(HVVI_MIN_VOLTAGE_PHX, Min_fvalue);
    //std::cout << "Maximum voltage for the channel/ganged channels: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

	VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_MAX_CURRENT, Max_fvalue);
    CHECK_EQUAL(HVVI_MIN_CURRENT, Min_fvalue);
    //std::cout << "Maximum current for the channel/ganged channels: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

	VI.GetConstraints(pins, VI_CONSTR_BANDWIDTH_FREQUENCY, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_MAX_BANDWIDTH, Max_fvalue);
    CHECK_EQUAL(HVVI_MIN_BANDWIDTH, Min_fvalue);
    //std::cout << "Voltage loop bandwidth: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

	VI.GetConstraints(pins, VI_CONSTR_TRANSIENT_VOLTAGE, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_MAX_VOLTAGE + 1.0, Max_fvalue);
    CHECK_EQUAL(HVVI_MIN_VOLTAGE_PHX - 1.0, Min_fvalue);
    //std::cout << "Transient Voltage: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

	VI.GetConstraints(pins, VI_CONSTR_TRANSIENT_CURRENT, Max_fvalue, Min_fvalue);
    CHECK_EQUAL(HVVI_MAX_CURRENT * 1.1, Max_fvalue);
    CHECK_EQUAL(HVVI_MIN_CURRENT * 1.1, Min_fvalue);
    //std::cout << "Transient Current: max: " << Max_fvalue << " , min: " << Min_fvalue << std::endl;

    // Check the wrong properties
	VI.GetConstraints(pins, VI_CONSTR_MEASURE_TRIGGER_DELAY, Max_fvalue, Min_fvalue);
	CHECK(Max_fvalue == UTL_VOID_VALUE);
	CHECK(Min_fvalue == UTL_VOID_VALUE);
	VI.GetConstraints(pins, VI_CONSTR_GATE_TIME, Max_fvalue, Min_fvalue);
	CHECK(Max_fvalue == UTL_VOID_VALUE);
	CHECK(Min_fvalue == UTL_VOID_VALUE);
	VI.GetConstraints(pins, VI_CONSTR_CLOAD, Max_fvalue, Min_fvalue);
	CHECK(Max_fvalue == UTL_VOID_VALUE);
	CHECK(Min_fvalue == UTL_VOID_VALUE);
	VI.GetConstraints(pins, VI_CONSTR_RLOAD, Max_fvalue, Min_fvalue);
	CHECK(Max_fvalue == UTL_VOID_VALUE);
	CHECK(Min_fvalue == UTL_VOID_VALUE);
	VI.GetConstraints(pins, VI_CONSTR_COMP_T1, Max_fvalue, Min_fvalue);
	CHECK(Max_fvalue == UTL_VOID_VALUE);
	CHECK(Min_fvalue == UTL_VOID_VALUE);
	VI.GetConstraints(pins, VI_CONSTR_COMP_T2, Max_fvalue, Min_fvalue);
	CHECK(Max_fvalue == UTL_VOID_VALUE);
	CHECK(Min_fvalue == UTL_VOID_VALUE);
	VI.GetConstraints(pins, VI_CONSTR_COMP_GAIN, Max_fvalue, Min_fvalue);
	CHECK(Max_fvalue == UTL_VOID_VALUE);
	CHECK(Min_fvalue == UTL_VOID_VALUE);
	VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLE_RATE, Max_fvalue, Min_fvalue);
	CHECK(Max_fvalue == UTL_VOID_VALUE);
	CHECK(Min_fvalue == UTL_VOID_VALUE);
	VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_LOOP_COUNT, Max_uvalue, Min_uvalue);
	CHECK(Max_uvalue == UTL_VOID_VALUE);
	CHECK(Min_uvalue == UTL_VOID_VALUE);
	VI.GetConstraints(pins, VI_CONSTR_WAVEFORM_SAMPLES, Max_uvalue, Min_uvalue);
	CHECK(Max_uvalue == UTL_VOID_VALUE);
	CHECK(Min_uvalue == UTL_VOID_VALUE);
	VI.GetConstraints(pins, VI_CONSTR_CHARGE_WAIT_THRESHOLD, Max_fvalue, Min_fvalue);
	CHECK(Max_fvalue == UTL_VOID_VALUE);
	CHECK(Min_fvalue == UTL_VOID_VALUE);
}

TEST(Config)
{ 
    std::cout << "Testing Config APIs..." << std::endl;
    SystemTypes systemType = getSystemType();
    
    PinML pins	("hvviPins");

    float hvvi_min_voltage;
    
    if (systemType == PHX_SYS) {
      hvvi_min_voltage = HVVI_MIN_VOLTAGE_PHX;
    } else {
      hvvi_min_voltage = HVVI_MIN_VOLTAGE_XS;
    }

    VI.SetConfigIndependent (pins);
    
    // HVVI limits:
    VI.SetConfig (pins, HVVI_MAX_VOLTAGE/2, HVVI_MAX_CURRENT/2);
    FloatM1D configV = VI.GetConfigV (pins); 
    FloatM1D configI = VI.GetConfigI (pins); 
    CHECK(configV < HVVI_MAX_VOLTAGE + PRECISION && configV > HVVI_MAX_VOLTAGE - PRECISION);
    CHECK(configI < HVVI_MAX_CURRENT + PRECISION && configI > HVVI_MAX_CURRENT - PRECISION);
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode (pins));
    VI.SetConfig (pins, HVVI_MAX_VOLTAGE - PRECISION, HVVI_MAX_CURRENT - PRECISION, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (pins, hvvi_min_voltage + PRECISION, HVVI_MIN_CURRENT + PRECISION, VI_CONFIG_CONTINUOUS);
}

TEST(ConfigMT)
{ 
  if (getSystemType() == XSERIES_SYS) {
    return;
  }
    std::cout << "Testing Config MT APIs..." << std::endl;

    PinML pins	("hvviMtPins");

    VI.SetConfigIndependent (pins);
    
    // HVVI limits:
    VI.SetConfig (pins, HVVI_MAX_VOLTAGE/2, HVVI_MAX_CURRENT/2);
    FloatM1D configV = VI.GetConfigV (pins); 
    FloatM1D configI = VI.GetConfigI (pins); 
    CHECK(configV < HVVI_MAX_VOLTAGE + PRECISION && configV > HVVI_MAX_VOLTAGE - PRECISION);
    CHECK(configI < HVVI_MAX_CURRENT + PRECISION && configI > HVVI_MAX_CURRENT - PRECISION);
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode (pins));
    VI.SetConfig (pins, HVVI_MAX_VOLTAGE - PRECISION, HVVI_MAX_CURRENT - PRECISION, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (pins, HVVI_MIN_VOLTAGE_PHX + PRECISION, HVVI_MIN_CURRENT + PRECISION, VI_CONFIG_CONTINUOUS);
}

// Analog pins are one-based
TEST(AnalogPinBase)
{
  if (getSystemType() == PHX_SYS) {
    return;
  }
  int pinIdx(0);
  int adapterChanExpect[2][2] = { {1, 1}, {2, 2} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  //std::cout << "HVVI GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pin1+pin2");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    //std::cout << "HVVI GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {1, 1, 2, 2};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    //std::cout << "HVVI GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}

TEST(Connect)
{
    std::cout << "Testing connect APIs..." << std::endl;
    PinML pins	("hvviPins");

    // Switch mode:
    VISwitchModeM1D switchModeSet;
    CHECKER_FILL_M1D (switchModeSet, pins.GetNumPins(), VI_SWITCH_HOT, VI_SWITCH_AUTO);
    VI.SetSwitchMode (pins, switchModeSet);
    CHECK_EQUAL(switchModeSet, VI.GetSwitchMode (pins));
    
    // Connect DZ:
    VI.ConnectDZ (pins, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode (pins));
	
    // Check that the DZ is a per board feature (last row/site prevails):
    VI.ConnectDZ (pins, VI_MODE_REMOTE);
    VI.ConnectDZ (PinML("pin2+pin3"), VI_MODE_LOCAL);
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode (PinML("pin2+pin3")));
	CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode (PinML("pin1+pin4")));

    // Check scalar Connect and Gate:
    VI.SetSwitchMode (pins,  VI_SWITCH_AUTO);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode (pins));

    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode (pins));
    
    VI.Connect (pins, VI_TO_DUT, VI_MODE_VM);
    CHECK_EQUAL(VI_TO_DUT,  VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode (pins));

    VI.Gate (pins, VI_GATE_ON);
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState (pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState (pins));

    VI.Gate (pins, VI_GATE_ON);
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState (pins));

    VI.Gate (pins, VI_GATE_OFF_HIZ);
    CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState (pins));
    
    // Check non-scalar Connect:
    VI.SetSwitchMode (PinML("pin1+pin3"), VI_SWITCH_AUTO);
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(PinML("pin1+pin3")));
    VI.SetSwitchMode (PinML("pin2+pin4"), VI_SWITCH_HOT);
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(PinML("pin2+pin4")));

    VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode (pins));

    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode (pins));
    
    VI.Connect (pins, VI_TO_DUT, VI_MODE_VM);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode (pins));
    
    // Check multisite:
    VIConnectModeM1D connectModeSet;
    VI.SetSwitchMode (pins, VI_SWITCH_AUTO);
    CHECKER_FILL_M1D (connectModeSet, pins.GetNumPins(), VI_MODE_LOCAL, VI_MODE_REMOTE);
    VI.Connect (pins, VIConnectPathM1D(pins.GetNumPins(), VI_TO_DUT), connectModeSet);
    CHECK_EQUAL(connectModeSet, VI.GetConnectMode (pins));

    // Gate:
    VIGateStateM1D gateStateSet;
    CHECKER_FILL_M1D (gateStateSet, pins.GetNumPins(), VI_GATE_ON, VI_GATE_OFF_LOZ);
    VI.Gate (pins, gateStateSet);
    CHECK_EQUAL(gateStateSet, VI.GetGateState (pins));
    
    // Disconnect
    VI.Disconnect (pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode (pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode (pins));
    
    // Walk through the redundancy check code:    
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);
    VI.Gate (pins, VI_GATE_ON);
    VI.Disconnect (pins);
    VI.Disconnect (pins);
}

TEST(ConnectMT)
{
  if (getSystemType() == XSERIES_SYS) {
    return;
  }
    std::cout << "Testing connect MT APIs..." << std::endl;
    PinML pins	("hvviMtPins");

    // Switch mode:
    VISwitchModeM1D switchModeSet;
    CHECKER_FILL_M1D (switchModeSet, pins.GetNumPins(), VI_SWITCH_HOT, VI_SWITCH_AUTO);
    VI.SetSwitchMode (pins, switchModeSet);
    CHECK_EQUAL(switchModeSet, VI.GetSwitchMode (pins));

    // Connect DZ:
    VI.ConnectDZ (pins, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode (pins));
	
    // Check scalar Connect and Gate:
    VI.SetSwitchMode (pins,  VI_SWITCH_AUTO);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode (pins));

    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode (pins));
    
    VI.Connect (pins, VI_TO_DUT, VI_MODE_VM);
    CHECK_EQUAL(VI_TO_DUT,  VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode (pins));

    VI.Gate (pins, VI_GATE_ON);
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState (pins));

    VI.Gate (pins, VI_GATE_OFF_LOZ);
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState (pins));

    VI.Gate (pins, VI_GATE_ON);
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState (pins));

    VI.Gate (pins, VI_GATE_OFF_HIZ);
    CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState (pins));

    VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode (pins));

    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode (pins));
    
    VI.Connect (pins, VI_TO_DUT, VI_MODE_VM);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode (pins));
    
    // Check multisite:
    VIConnectModeM1D connectModeSet;
    VI.SetSwitchMode (pins, VI_SWITCH_AUTO);
    CHECKER_FILL_M1D (connectModeSet, pins.GetNumPins(), VI_MODE_LOCAL, VI_MODE_REMOTE);
    VI.Connect (pins, VIConnectPathM1D(pins.GetNumPins(), VI_TO_DUT), connectModeSet);
    CHECK_EQUAL(connectModeSet, VI.GetConnectMode (pins));

    // Gate:
    VIGateStateM1D gateStateSet;
    CHECKER_FILL_M1D (gateStateSet, pins.GetNumPins(), VI_GATE_ON, VI_GATE_OFF_LOZ);
    VI.Gate (pins, gateStateSet);
    CHECK_EQUAL(gateStateSet, VI.GetGateState (pins));
    
    // Disconnect
    VI.Disconnect (pins);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode (pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode (pins));
    
    // Walk through the redundancy check code:    
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate (pins, VI_GATE_ON);
    VI.Gate (pins, VI_GATE_ON);
    VI.Disconnect (pins);
    VI.Disconnect (pins);
}

TEST(Triggers)
{
    std::cout << "Testing trigger APIs..." << std::endl;

    CHECK(PrepSyncTable("MySyncTable"));

    PinML pins = "hvviPins"; 
    CHECK(pins.Valid());

    int numPins = pins.GetNumPins();

    // connect VI_TRIGGER_START to syncRef
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "MySyncRef1");

    // verify that VI_TRIGGER_START is connected
    CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
    CHECK_EQUAL("MySyncRef1", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));

    // verify that VI_TRIGGER_STEP is NOT connected
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));

    // disconnect VI_TRIGGER_START
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);

    // verify that VI_TRIGGER_START is disconnected
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START)); 
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));

    // verify that VI_TRIGGER_STEP is still NOT connected
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP)); 
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));

    // connect  VI_TRIGGER_STEP to syncref
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "MySyncRef1");

    // verify that VI_TRIGGER_STEP is connected
    CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
    CHECK_EQUAL("MySyncRef1", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));

    // verify that VI_TRIGGER_START is NOT connected
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START)); 
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));

    // disconnect VI_TRIGGER_STEP
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);

    // verify that VI_TRIGGER_STEP is disconnected
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP)); 
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));

    // verify that VI_TRIGGER_START is still NOT connected
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
}

TEST(Rails)
{
    std::cout << "Testing Rail APIs..." << std::endl;
    PinML pins 	("hvviPins");

    VI.Gate (pins, VI_GATE_OFF_LOZ);

    if (getSystemType() == PHX_SYS) {
      VI.SetRailsV(pins,  40 V, -100 V);
      CHECK_EQUAL(HVVI_MIN_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MIN_MIN_RAIL, VI.GetRailVmin(pins));
  
      VI.SetRailsV(pins, 100 V, -40 V);
      CHECK_EQUAL(HVVI_MAX_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MAX_MIN_RAIL, VI.GetRailVmin(pins));
  
      VI.SetRailsV(pins, 40 V, -2 V);
      CHECK_EQUAL(HVVI_MIN_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MAX_MIN_RAIL, VI.GetRailVmin(pins));
  
      VI.SetRailsV(pins, 100 V, -40 V);
      CHECK_EQUAL(HVVI_MAX_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MAX_MIN_RAIL, VI.GetRailVmin(pins));
  
      VI.SetRailsV(pins,  40 V, -100 V);
      CHECK_EQUAL(HVVI_MIN_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MIN_MIN_RAIL, VI.GetRailVmin(pins));
  
      VI.SetRailsV(pins,  45 V, -45 V);
      CHECK_EQUAL(HVVI_MIN_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MIN_MIN_RAIL, VI.GetRailVmin(pins));
  
      VI.SetRailsV(pins,  39 V, -39 V, VI_RAILS_BALANCED);
      CHECK_EQUAL(HVVI_MIN_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MAX_MIN_RAIL, VI.GetRailVmin(pins));
  
      VI.SetRailsV(pins,  10 V, -10 V, VI_RAILS_NEGATIVE);		//	set the given mode
      CHECK_EQUAL(HVVI_MIN_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MIN_MIN_RAIL, VI.GetRailVmin(pins));
  
      VI.SetRailsV(pins,  20 V, -20 V, VI_RAILS_POSITIVE);		//	set the given mode
      CHECK_EQUAL(HVVI_MAX_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MAX_MIN_RAIL, VI.GetRailVmin(pins));
  
      VI.SetRailsV(pins,  75 V, -40 V, VI_RAILS_BALANCED);		//	inconsistent
      CHECK_EQUAL(HVVI_MAX_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MAX_MIN_RAIL, VI.GetRailVmin(pins));
  
      VI.SetRailsV(pins, 40 V, -50 V,  VI_RAILS_POSITIVE);		//	inconsistent
      CHECK_EQUAL(HVVI_MAX_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MAX_MIN_RAIL, VI.GetRailVmin(pins));
  
      VI.SetRailsV(pins, 50 V, -40 V,  VI_RAILS_NEGATIVE);		//	inconsistent
      CHECK_EQUAL(HVVI_MAX_MAX_RAIL, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MAX_MIN_RAIL, VI.GetRailVmin(pins));
    
    } else {
    
      VI.SetRailsV(pins, HVVI_MAX_VOLTAGE, HVVI_MIN_VOLTAGE_XS);
      CHECK_EQUAL(HVVI_MAX_VOLTAGE, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MIN_VOLTAGE_XS, VI.GetRailVmin(pins));
  
      VI.SetRailsV(pins, 40 V, -2 V);
      CHECK_EQUAL(HVVI_MAX_VOLTAGE, VI.GetRailVmax(pins));
      CHECK_EQUAL(HVVI_MIN_VOLTAGE_XS, VI.GetRailVmin(pins));

    }
}

TEST (Clamps)
{
    std::cout << "Testing Clamp APIs..." << std::endl;
    SystemTypes systemType = getSystemType();

    PinML pins = "hvviPins"; 
 
  if (systemType == XSERIES_SYS) {
    // set clamps I   
    VI.SetClampsI(pins, 0.05);
    CHECK_CLOSE(0.05, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.05, VI.GetClampImin(pins), 1e-9);
    CHECK_CLOSE(50e-3, VI.GetMeasureIRange(pins), 1e-9);
  }
    // set clamps I
    VI.SetClampsI(pins, 0.5);
    CHECK_CLOSE(0.5, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.5, VI.GetClampImin(pins), 1e-9);
    
  if (systemType == XSERIES_SYS) {
    CHECK_CLOSE(500e-3, VI.GetMeasureIRange(pins), 1e-9);
  }

  if (systemType == PHX_SYS) {
    
    // set clamps I
    VI.SetClampsI(pins, 0.4, -0.3);
    CHECK_CLOSE(0.4, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.3, VI.GetClampImin(pins), 1e-9);

    // set clamps V 
    VI.SetClampsV(pins, 102.0, -40.0);
    CHECK_CLOSE(102.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-40.0, VI.GetClampVmin(pins), 1e-9);

    // set clamps V 
    VI.SetClampsV(pins, 40.0, -102.0);
    CHECK_CLOSE(  40.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-102.0, VI.GetClampVmin(pins), 1e-9);

    // set clamps V 
    VI.SetClampsV(pins, 102.0, -102.0);
    CHECK_CLOSE( 102.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-102.0, VI.GetClampVmin(pins), 1e-9);

  } else {
    
    // set clamps I
    VI.SetClampsI(pins, 0.05);
    CHECK_CLOSE(0.05, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.05, VI.GetClampImin(pins), 1e-9);
    CHECK_CLOSE(50e-3, VI.GetMeasureIRange(pins), 1e-9);

    // set clamps I
    VI.SetClampsI(pins, 0.5, -0.05);
    CHECK_CLOSE(0.5, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.05, VI.GetClampImin(pins), 1e-9);
    CHECK_CLOSE(500e-3, VI.GetMeasureIRange(pins), 1e-9);

    // set clamps I
    VI.SetClampsI(pins, 0.05);
    CHECK_CLOSE(0.05, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.05, VI.GetClampImin(pins), 1e-9);
    CHECK_CLOSE(50e-3, VI.GetMeasureIRange(pins), 1e-9);

    // set clamps I
    VI.SetClampsI(pins, 0.05, -0.5);
    CHECK_CLOSE(0.05, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.5, VI.GetClampImin(pins), 1e-9);
    CHECK_CLOSE(500e-3, VI.GetMeasureIRange(pins), 1e-9);

    // set clamps I
    VI.SetClampsI(pins, 0.4, -0.3);
    CHECK_CLOSE(0.4, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.3, VI.GetClampImin(pins), 1e-9);

    // set clamps V 
    VI.SetClampsV(pins, 100.0, -40.0);
    CHECK_CLOSE(100.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-40.0, VI.GetClampVmin(pins), 1e-9);

  }
  
    VI.SetClampsV(pins, 90.0, -30.0);
    CHECK_CLOSE(90.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-30.0, VI.GetClampVmin(pins), 1e-9);
    
}

TEST (ClampsMT)
{
  if (getSystemType() == XSERIES_SYS) {
    return;
  }
    std::cout << "Testing Clamp MT APIs..." << std::endl;

    PinML pins = "hvviMtPins";

    // set clamps I
    VI.SetClampsI(pins, 0.5);
    CHECK_CLOSE(0.5, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.5, VI.GetClampImin(pins), 1e-9);

    // set clamps I
    VI.SetClampsI(pins, 0.4, -0.3);
    CHECK_CLOSE(0.4, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.3, VI.GetClampImin(pins), 1e-9);

    // set clamps V 
    VI.SetClampsV(pins, 102.0, -40.0);
    CHECK_CLOSE(102.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-40.0, VI.GetClampVmin(pins), 1e-9);

    // set clamps V 
    VI.SetClampsV(pins, 40.0, -102.0);
    CHECK_CLOSE(  40.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-102.0, VI.GetClampVmin(pins), 1e-9);

    // set clamps V 
    VI.SetClampsV(pins, 102.0, -102.0);
    CHECK_CLOSE( 102.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-102.0, VI.GetClampVmin(pins), 1e-9);

    VI.SetClampsV(pins, 90.0, -30.0);
    CHECK_CLOSE(90.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-30.0, VI.GetClampVmin(pins), 1e-9);
}

TEST (Compensation)
{
    std::cout << "Testing Compensation APIs..." << std::endl;

    PinML pins   = "hvviPins"; 

    VI.SetAmmeterCompensation(pins, false);
    CHECK_EQUAL(false, VI.GetAmmeterCompensationState(pins));

    VI.SetAmmeterCompensation(pins, true);
    CHECK_EQUAL(true, VI.GetAmmeterCompensationState(pins));

    // set compensation
    VI.SetBandwidth(pins,   5e3);
    CHECK_EQUAL(  5300, VI.GetBandwidth(pins));

    VI.SetBandwidth(pins,  10e3);
    CHECK_EQUAL( 10400, VI.GetBandwidth(pins));

    VI.SetBandwidth(pins,  20e3);
    CHECK_EQUAL( 20900, VI.GetBandwidth(pins));

    VI.SetBandwidth(pins,  40e3);
    CHECK_EQUAL( 42000, VI.GetBandwidth(pins));

    VI.SetBandwidth(pins,  80e3);
    CHECK_EQUAL( 84200, VI.GetBandwidth(pins));

    VI.SetBandwidth(pins, 160e3);
    CHECK_EQUAL(169300, VI.GetBandwidth(pins));

#if 0  // 169300 is max for HVVI_MODE_VOLTAGE
    VI.SetBandwidth(pins, 320e3);
    VI.SetBandwidth(pins, 640e3);
#endif

    VI.SetBandwidth(pins, 678600.99);

    // set default
    VI.SetDefaultBandwidth(pins);
    CHECK_EQUAL(HVVI_DEFAULT_BANDWIDTH, VI.GetBandwidth(pins));
}

TEST (Ripple)
{
    std::cout << "Testing Ripple APIs..." << std::endl;

    PinML pins   = "hvviPins"; 

    VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_NONINVERTED);
    CHECK_EQUAL(VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath(pins));
    CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleMode(pins));
    CHECK_CLOSE(50.0, VI.GetRippleGain(pins), 1e-9);

    VI.SetRippleGain(pins, 5.0);
    VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);
    CHECK_EQUAL(VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath(pins));
    CHECK_EQUAL(VI_RIPPLE_INVERTED, VI.GetRippleMode(pins));
    CHECK_CLOSE(5.0, VI.GetRippleGain(pins), 1e-9);

    VI.DisconnectRipple(pins);
    CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pins));
    CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleMode(pins));
    CHECK_CLOSE(50.0, VI.GetRippleGain(pins), 1e-9);

    VI.ConnectRipple(pins, VI_RIPPLE_TO_ABUS, VI_RIPPLE_NONINVERTED);
    CHECK_EQUAL(VI_RIPPLE_TO_ABUS, VI.GetRippleConnectPath(pins));
    CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleMode(pins));
    CHECK_CLOSE(50.0, VI.GetRippleGain(pins), 1e-9);

    VI.SetRippleGain(pins, 50.0);
    VI.ConnectRipple(pins, VI_RIPPLE_TO_ABUS, VI_RIPPLE_INVERTED);
    CHECK_EQUAL(VI_RIPPLE_TO_ABUS, VI.GetRippleConnectPath(pins));
    CHECK_EQUAL(VI_RIPPLE_INVERTED, VI.GetRippleMode(pins));
    CHECK_CLOSE(50.0, VI.GetRippleGain(pins), 1e-9);

    VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_NONINVERTED);
    CHECK_EQUAL(VI_RIPPLE_TO_DUT_DIFF, VI.GetRippleConnectPath(pins));
    CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleMode(pins));
    CHECK_CLOSE(50.0, VI.GetRippleGain(pins), 1e-9);

    VI.SetRippleGain(pins, 5.0);
    VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_INVERTED);
    CHECK_EQUAL(VI_RIPPLE_TO_DUT_DIFF, VI.GetRippleConnectPath(pins));
    CHECK_EQUAL(VI_RIPPLE_INVERTED, VI.GetRippleMode(pins));
    CHECK_CLOSE(5.0, VI.GetRippleGain(pins), 1e-9);

    VI.ConnectRipple(pins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_NONINVERTED);
    CHECK_EQUAL(VI_RIPPLE_TO_ABUS_DIFF, VI.GetRippleConnectPath(pins));
    CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleMode(pins));
    CHECK_CLOSE(5.0, VI.GetRippleGain(pins), 1e-9);

    VI.SetRippleGain(pins, 50.0);
    VI.ConnectRipple(pins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_INVERTED);
    CHECK_EQUAL(VI_RIPPLE_TO_ABUS_DIFF, VI.GetRippleConnectPath(pins));
    CHECK_EQUAL(VI_RIPPLE_INVERTED, VI.GetRippleMode(pins));
    CHECK_CLOSE(50.0, VI.GetRippleGain(pins), 1e-9);
}

TEST(ABUSConnection)
{
    printf ("Testing ABUS connection...\n");
    PinML hvviAPins ("hvviAPins");
    PinML hvviBPins ("hvviBPins");
    PinML dvmPin    ("dvmPin");
    
    Sites saved_sites = ActiveSites; 
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
    {
    	RunTime.SetActiveSites (*siter);

        // Cal bus local:
        SYS.Connect (hvviAPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
            dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
        
    	CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath (hvviAPins));

        SYS.Disconnect (hvviAPins, dvmPin); 
    	CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath (hvviAPins));

        // ABUS local:
        SYS.Connect (hvviAPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
            hvviBPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL); 
        
    	CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath (hvviAPins));
    	CHECK_EQUAL(VI_TO_ABUS, VI.GetConnectPath (hvviBPins));

        SYS.Disconnect (hvviAPins, hvviBPins); 
    	CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath (hvviAPins));
    	CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath (hvviBPins));
    }
    RunTime.SetActiveSites (saved_sites);    
}

TEST (ForceV)
{
    std::cout << "Testing ForceV APIs..." << std::endl;
    
    PinML pins = "hvviPins"; 

    // just set force voltage and driver should auto range
    VI.ForceV(pins, 1.0);
    CHECK_CLOSE(1.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(2.5, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 4.0);
    CHECK_CLOSE(4.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(5.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 8.0);
    CHECK_CLOSE(8.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(10.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 20.0);
    CHECK_CLOSE(20.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(25.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 40.0);
    CHECK_CLOSE(40.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(50.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 90.0);
    CHECK_CLOSE(90.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(100.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    // specify force voltage and voltage range
    VI.ForceV(pins, 1.0, 2.5);
    CHECK_CLOSE(1.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(2.5, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 4.0, 5.0);
    CHECK_CLOSE(4.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(5.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 8.0, 10.0);
    CHECK_CLOSE(8.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(10.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 20.0, 25.0);
    CHECK_CLOSE(20.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(25.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 40.0, 50.0);
    CHECK_CLOSE(40.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(50.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 90.0, 100.0);
    CHECK_CLOSE(90.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(100.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    // force(pins, type,       forceV,  forceRange, clamps)
    VI.Force(pins, VI_FORCE_V, 1.0,     5.0,        0.4);
    CHECK_CLOSE(1.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(5.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_CLOSE(0.4, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.4, VI.GetClampImin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    // force(pins,       type,       forceValue, forceRange, clampMax, clampMin)
    VI.Force(pins, VI_FORCE_V, 0.9,        2.5,        0.3,      -0.35);
    CHECK_CLOSE(0.9, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(2.5, VI.GetForceVRange(pins), 1e-9);
    CHECK_CLOSE(0.3, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.35, VI.GetClampImin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    
    // force(pins, type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(pins, VI_FORCE_V, 1.0,        10.0,       0.4,       0.35,     -0.35,    VI_FORCE_APPLY);
    CHECK_CLOSE(1.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(10.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_CLOSE(0.5, VI.GetMeasureIRange(pins), 1e-9);
    CHECK_CLOSE(0.35, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.35, VI.GetClampImin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    
  if (getSystemType() == PHX_SYS) {
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode (pins));
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState (pins));

    // force(pins, type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(pins, VI_FORCE_V, 1.0,        10.0,       0.4,       0.35,     -0.35,    VI_FORCE_APPLY);
    CHECK_CLOSE(1.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(10.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_CLOSE(0.5, VI.GetMeasureIRange(pins), 1e-9);
    CHECK_CLOSE(0.35, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.35, VI.GetClampImin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode (pins));
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState (pins));

    // force(pins, type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(pins, VI_FORCE_V, 15.0,       25.0,       0.03,      0.015,    -0.025,   VI_FORCE_REMOVE);
    CHECK_CLOSE(15.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(25.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_CLOSE(0.05, VI.GetMeasureIRange(pins), 1e-9);
    CHECK_CLOSE(0.015, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.025, VI.GetClampImin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode (pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode (pins));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState (pins));

    // force(pins, type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(pins, VI_FORCE_V, 1.0,        10.0,       0.4,       0.35,     -0.35,    VI_FORCE_CONNECT);
    CHECK_CLOSE(1.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(10.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_CLOSE(0.5, VI.GetMeasureIRange(pins), 1e-9);
    CHECK_CLOSE(0.35, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.35, VI.GetClampImin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode (pins));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState (pins));

    // force(pins, type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(pins, VI_FORCE_V, 15.0,       25.0,       0.03,      0.015,    -0.025,   VI_FORCE_ENABLE);
    CHECK_CLOSE(15.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(25.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_CLOSE(0.05, VI.GetMeasureIRange(pins), 1e-9);
    CHECK_CLOSE(0.015, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.025, VI.GetClampImin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode (pins));
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState (pins));

    // force(pins, type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(pins, VI_FORCE_V, 1.0,        10.0,       0.4,       0.35,     -0.35,    VI_FORCE_DISABLE);
    CHECK_CLOSE(1.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(10.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_CLOSE(0.5, VI.GetMeasureIRange(pins), 1e-9);
    CHECK_CLOSE(0.35, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.35, VI.GetClampImin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode (pins));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState (pins));

    // force(pins, type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(pins, VI_FORCE_V, -2.0,       5.0,        0.005,     0.0025,   -0.0015,  UTL_VOID);
    CHECK_CLOSE(-2.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(5.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_CLOSE(0.005, VI.GetMeasureIRange(pins), 1e-9);
    CHECK_CLOSE(0.0025, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.0015, VI.GetClampImin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath (pins));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode (pins));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState (pins));

    // force voltage for different voltage rails
    VI.SetRailsV(pins, 40.0, -100.0, VI_RAILS_NEGATIVE); // set negative rails
    CHECK_EQUAL(HVVI_MIN_MAX_RAIL, VI.GetRailVmax(pins));
    CHECK_EQUAL(HVVI_MIN_MIN_RAIL, VI.GetRailVmin(pins));

    VI.ForceV(pins, -90.0);
    CHECK_CLOSE(-90.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(100.0, VI.GetForceVRange(pins), 1e-9);
    VI.ForceV(pins, 0.0);

    VI.SetRailsV(pins, 100.0, -40.0, VI_RAILS_POSITIVE); // set positive rails
    CHECK_EQUAL(HVVI_MAX_MAX_RAIL, VI.GetRailVmax(pins));
    CHECK_EQUAL(HVVI_MAX_MIN_RAIL, VI.GetRailVmin(pins));

    VI.ForceV(pins, 90.0);
    CHECK_CLOSE(90.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(100.0, VI.GetForceVRange(pins), 1e-9);
    VI.ForceV(pins, 0.0);
  }
}

TEST (ForceVMT)
{
  if (getSystemType() == XSERIES_SYS) {
    return;
  }
    std::cout << "Testing ForceV MT APIs..." << std::endl;
    
    PinML pins = "hvviMtPins"; 

    // just set force voltage and driver should auto range
    VI.ForceV(pins, 1.0);
    CHECK_CLOSE(1.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(2.5, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 4.0);
    CHECK_CLOSE(4.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(5.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 8.0);
    CHECK_CLOSE(8.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(10.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 20.0);
    CHECK_CLOSE(20.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(25.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 40.0);
    CHECK_CLOSE(40.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(50.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 90.0);
    CHECK_CLOSE(90.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(100.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    // specify force voltage and voltage range
    VI.ForceV(pins, 1.0, 2.5);
    CHECK_CLOSE(1.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(2.5, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 4.0, 5.0);
    CHECK_CLOSE(4.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(5.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 8.0, 10.0);
    CHECK_CLOSE(8.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(10.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 20.0, 25.0);
    CHECK_CLOSE(20.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(25.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 40.0, 50.0);
    CHECK_CLOSE(40.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(50.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    VI.ForceV(pins, 90.0, 100.0);
    CHECK_CLOSE(90.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(100.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    // force(pins, type,       forceV,  forceRange, clamps)
    VI.Force(pins, VI_FORCE_V, 1.0,     5.0,        0.4);
    CHECK_CLOSE(1.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(5.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_CLOSE(0.4, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.4, VI.GetClampImin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));

    // force(pins,       type,       forceValue, forceRange, clampMax, clampMin)
    VI.Force(pins, VI_FORCE_V, 0.9,        2.5,        0.3,      -0.35);
    CHECK_CLOSE(0.9, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(2.5, VI.GetForceVRange(pins), 1e-9);
    CHECK_CLOSE(0.3, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.35, VI.GetClampImin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    
    // force(pins, type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(pins, VI_FORCE_V, 1.0,        10.0,       0.4,       0.35,     -0.35,    VI_FORCE_APPLY);
    CHECK_CLOSE(1.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(10.0, VI.GetForceVRange(pins), 1e-9);
    CHECK_CLOSE(0.5, VI.GetMeasureIRange(pins), 1e-9);
    CHECK_CLOSE(0.35, VI.GetClampImax(pins), 1e-9);
    CHECK_CLOSE(-0.35, VI.GetClampImin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
}

TEST (ForceI)
{
    std::cout << "Testing ForceI APIs..." << std::endl;
    
    PinML pins = "hvviPins"; 

    // just set force current and driver should auto range
    VI.ForceI(pins, 4e-6);
    CHECK_CLOSE(4e-6, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(5e-6, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 40e-6);
    CHECK_CLOSE(40e-6, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(50e-6, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 400e-6);
    CHECK_CLOSE(400e-6, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(500e-6, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 3e-3);
    CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(5e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 30e-3);
    CHECK_CLOSE(30e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(50e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 300e-3);
    CHECK_CLOSE(300e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(500e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    // specify force current and current range
    VI.ForceI(pins, 4e-6, 5e-6);
    CHECK_CLOSE(4e-6, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(5e-6, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 40e-6, 50e-6);
    CHECK_CLOSE(40e-6, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(50e-6, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 400e-6, 500e-6);
    CHECK_CLOSE(400e-6, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(500e-6, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 3e-3, 5e-3);
    CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(5e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 30e-3, 50e-3);
    CHECK_CLOSE(30e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(50e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 300e-3, 500e-3);
    CHECK_CLOSE(300e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(500e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    // force(pins, type,       forceI,  forceRange, clamps)
    VI.Force(pins, VI_FORCE_I, 4e-3,    5e-3,       10.0);
    CHECK_CLOSE(4e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(5e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_CLOSE(10.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-10.0, VI.GetClampVmin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    // force(pins, type,        forceValue, forceRange, clampMax, clampMin)
    VI.Force(pins, VI_FORCE_I,  40e-3,      50e-3,      20.0,     -20.0);
    CHECK_CLOSE(40e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(50e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_CLOSE(20.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-20.0, VI.GetClampVmin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
    // force(pins, type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(pins, VI_FORCE_I, 400e-3,     500e-3,     500e-3,    15.0,     -14.0,    VI_FORCE_APPLY);
    CHECK_CLOSE(400e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(500e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_CLOSE(15.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-14.0, VI.GetClampVmin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
}

TEST (ForceIMT)
{
  if (getSystemType() == XSERIES_SYS) {
    return;
  }
    std::cout << "Testing ForceI MT APIs..." << std::endl;
    
    PinML pins = "hvviMtPins"; 

    // just set force current and driver should auto range
    VI.ForceI(pins, 4e-6);
    CHECK_CLOSE(4e-6, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(5e-6, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 40e-6);
    CHECK_CLOSE(40e-6, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(50e-6, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 400e-6);
    CHECK_CLOSE(400e-6, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(500e-6, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 3e-3);
    CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(5e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 30e-3);
    CHECK_CLOSE(30e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(50e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 300e-3);
    CHECK_CLOSE(300e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(500e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    // specify force current and current range
    VI.ForceI(pins, 4e-6, 5e-6);
    CHECK_CLOSE(4e-6, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(5e-6, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 40e-6, 50e-6);
    CHECK_CLOSE(40e-6, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(50e-6, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 400e-6, 500e-6);
    CHECK_CLOSE(400e-6, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(500e-6, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 3e-3, 5e-3);
    CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(5e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 30e-3, 50e-3);
    CHECK_CLOSE(30e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(50e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    VI.ForceI(pins, 300e-3, 500e-3);
    CHECK_CLOSE(300e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(500e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    // force(pins, type,       forceI,  forceRange, clamps)
    VI.Force(pins, VI_FORCE_I, 4e-3,    5e-3,       10.0);
    CHECK_CLOSE(4e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(5e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_CLOSE(10.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-10.0, VI.GetClampVmin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));

    // force(pins, type,        forceValue, forceRange, clampMax, clampMin)
    VI.Force(pins, VI_FORCE_I,  40e-3,      50e-3,      20.0,     -20.0);
    CHECK_CLOSE(40e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(50e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_CLOSE(20.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-20.0, VI.GetClampVmin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
    // force(pins, type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(pins, VI_FORCE_I, 400e-3,     500e-3,     500e-3,    15.0,     -14.0,    VI_FORCE_APPLY);
    CHECK_CLOSE(400e-3, VI.GetForceI(pins), 1e-9);
    CHECK_CLOSE(500e-3, VI.GetForceIRange(pins), 1e-9);
    CHECK_CLOSE(15.0, VI.GetClampVmax(pins), 1e-9);
    CHECK_CLOSE(-14.0, VI.GetClampVmin(pins), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
}

TEST (Measure)
{
    std::cout << "Testing Measure APIs..." << std::endl;
    SystemTypes systemType = getSystemType();
    
    PinML pin = "pin1"; 
    PinML refPin  = "pin2";
    PinML pins = "hvviPins";
    
    FloatM1D hvvi_measure_delay_min(pins.GetNumPins());
    
    if (systemType == PHX_SYS) {
      hvvi_measure_delay_min = HVVI_MEASURE_DELAY_MIN_PHX;
    } else {
      hvvi_measure_delay_min = HVVI_MEASURE_DELAY_MIN_XS;
    }
    
    VI.SetInvalidMeasureValue(pins, UTL_FAIL_VALUE);
    CHECK_CLOSE(UTL_FAIL_VALUE,  VI.GetInvalidMeasureValue(pins), 1e-9 );
    VI.SetInvalidMeasureValue(pins, 123456789.0);
    CHECK_CLOSE(123456789.0,  VI.GetInvalidMeasureValue(pins), 1e-9);

    float vRange[]        = { 1.5, 2.5, 3.0, 8.0,  10.0, 24.0, 45.0, 80.0,  100.0};
    float rangeSelected[] = { 2.5, 2.5, 5.0, 10.0, 10.0, 25.0, 50.0, 100.0, 100.0};
    int   numRanges       = sizeof(vRange)/sizeof(float);

    for (int idx = 0; idx < numRanges; idx++)
    {
      VI.SetMeasureVRange(pins, vRange[idx]);
      CHECK_CLOSE(rangeSelected[idx], VI.GetMeasureVRange(pins), 1e-9);

      if (vRange[idx] > 40) continue;  
      VI.SetMeasureVRange(pins, -vRange[idx]);
      CHECK_CLOSE(rangeSelected[idx], VI.GetMeasureVRange(pins), 1e-9);
    }
    
    float iRange[]         = { 4e-6, 45e-6, 490e-6, 3e-3, 49.9e-3, 459e-3};
    float iRangeSelected[] = { 5e-6, 50e-6, 500e-6, 5e-3, 50e-3,   500e-3};

    numRanges  = sizeof(iRange)/sizeof(float);

    VI.ForceV(pins, 0);

    for (int idx = 0; idx < numRanges; idx++)
    {
      VI.SetMeasureIRange(pins, iRange[idx]);
      CHECK_CLOSE(iRangeSelected[idx], VI.GetMeasureIRange(pins), 1e-9);
    }

    VI.SetMeasureSamples(pins, 1);
    CHECK_EQUAL(1, VI.GetMeasureSamples(pins));
    VI.SetMeasureSamples(pins, 100);
    CHECK_EQUAL(100, VI.GetMeasureSamples(pins));

    VI.SetMeasureDelay(pins, hvvi_measure_delay_min);
    CHECK_CLOSE(hvvi_measure_delay_min, VI.GetMeasureDelay(pins), 1e-9);
    VI.SetMeasureDelay(pins, 5e-3);
    CHECK_CLOSE(5e-3, 	VI.GetMeasureDelay(pins), 1e-9);

    VI.SetMeasureFilter(pins, VI_FILTER_BYPASS, 50e6);
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
    CHECK_CLOSE(100e6, VI.GetMeasureFilterFrequency(pins), 1e-9);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_SERIAL);
    CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());

    VI.InitializeMeasure(pins);
    CHECK_EQUAL(1, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
    CHECK_CLOSE(hvvi_measure_delay_min, VI.GetMeasureDelay(pins), 1e-9);
    CHECK_CLOSE(HVVI_DEFAULT_IRANGE, VI.GetMeasureIRange(pins), 1e-9);
    CHECK_CLOSE(HVVI_DEFAULT_VRANGE, VI.GetMeasureVRange(pins), 1e-9);
    CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1e-9);

    ////////////////////////////////////////////////
    // following APIs need additional tests in HUT 
    ////////////////////////////////////////////////
    int numPins = pin.GetNumPins();
    FloatM1D dataM1D(numPins, 1);
    FloatM1D simDataM1D(numPins, 3.1415926);
    VI.MeasureVAverage(pin, dataM1D, simDataM1D);

    FloatM2D dataM2D;
    FloatM2D simDataM2D;
    VI.MeasureVSamples(pin, dataM2D, simDataM2D);
    
    VI.MeasureVdiffAverage(pin, refPin, dataM1D, simDataM1D);
    VI.MeasureVdiffSamples(pin, refPin, dataM2D, simDataM2D);

    VI.MeasureIAverage(pin, dataM1D, simDataM1D);
    VI.MeasureISamples(pin, dataM2D, simDataM2D);

    VI.ClearMeasurements(pin);

    VI.StartMeasure(pin, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    
    if (systemType == PHX_SYS) {
      CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pin));
      CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pin));
    }

    VI.StartMeasure(pin, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    
    if (systemType == PHX_SYS) {
      CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pin));
      CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin));

      VI.ClearMeasurements(pin);
      VI.StartMeasure(pin, VI_MEASURE_RAIL_MAX, VI_MEASURE_AVERAGE);
      CHECK_EQUAL(VI_MEASURE_RAIL_MAX, VI.GetMeasureType(pin));
      CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin));

      VI.StartMeasure(pin, VI_MEASURE_RAIL_MIN, VI_MEASURE_AVERAGE);
      CHECK_EQUAL(VI_MEASURE_RAIL_MIN, VI.GetMeasureType(pin));
      CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin));
    }
}

// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
TEST(FVMVCpuTrigger)
{
  std::cout << "Testing FVMV CPU trigger" << std::endl;
  SystemTypes systemType = getSystemType();

  enum { vforceSize = 4, measMethodSize = 2 };
  double vForces[vforceSize]  =       { 1.0, 1.2, 3.1, 4.0 };
  double vfRanges[vforceSize] =       { 2.5, 2.5, 5.0,10.0 };
  double vmRanges[vforceSize] =       { 2.5, 2.5, 5.0,10.0 };
  double vmRangesChange[vforceSize] = { 5.0, 5.0,10.0,10.0 };
  VI_MEASURE_MODE measModes[vforceSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES, VI_MEASURE_SAMPLES };
  int measSamples[vforceSize] = { 1, 1, 2, 2 };
  int measSamplesChange[vforceSize] = { 4, 4, 8, 8 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  PinML pins = "hvviPins";

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  // Measure Trigger setup
  VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  FloatM1D utlVoidM1D(pins.GetNumPins());
  FloatM2D utlVoidM2D(pins.GetNumPins());

  if (systemType == PHX_SYS) {
    utlVoidM2D = UTL_VOID;
  } else {
    utlVoidM1D = UTL_FAIL_VALUE;
  }
  
  FloatM1D Results;
  FloatM MResults;
  UnsignedM1D UnsignedResults;

  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Gate(pins, VI_GATE_ON);

  for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
    MEASURE_METHOD const measMethod(measMethods[methodIdx]);
    VI.SetMeasureMethod(measMethod);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      // Clamp/Force setup
      VI.Force(pins, VI_FORCE_V, vForces[forceIdx], vfRanges[forceIdx], HVVI_ICLAMP_MAX);
      double const expectedVal(UTL_FAIL_VALUE /*vForces[forceIdx]*/);
      double const resolutionVal(expectedVal * 0.1); // 10% of expected value
      double const expectedGangVal(expectedVal * 4); // 4 pins per site
      double const resolutionGangVal(resolutionVal * 4); // 4 pins per site
      if (forceIdx == 0)
        VI.InitializeMeasure(pins);

      // start measure
      VI.StartMeasure(
        pins,
        VI_MEASURE_V,
        measModes[forceIdx],
        vmRanges[forceIdx],
        measSamples[forceIdx],
        10e-6);
      CHECK_EQUAL(vfRanges[forceIdx], VI.GetForceVRange(pins));
      CHECK_EQUAL(false, VI.Wait(pins));

      // read measure
      if (measModes[forceIdx] == VI_MEASURE_AVERAGE) {
        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
        VI.ReadMeasureCount(pins, UnsignedResults, 1);
        CHECK_EQUAL(1, UnsignedResults);
        if (systemType == PHX_SYS) {
          VI.ReadMeasureAverage(pins, Results, expectedVal);
        } else {
          VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
        }
        CHECK_CLOSE(expectedVal, Results, resolutionVal);
      } else {
        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
        VI.ReadMeasureCount(pins, UnsignedResults, measSamples[forceIdx] );
        CHECK_EQUAL(measSamples[forceIdx], UnsignedResults);
        FloatM2D M2DResults;
        if (systemType == PHX_SYS) {
          VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
        } else {
          VI.ReadMeasureSamples(pins, M2DResults, expectedVal);
        }
        CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
      }

      // start auto measure
      VI.StartMeasure(pins, VI_MEASURE_V, measModes[forceIdx]);
      CHECK_EQUAL(false, VI.Wait(pins));

      // read measure
      if (measModes[forceIdx] == VI_MEASURE_AVERAGE) {
        if (systemType == PHX_SYS) {
          VI.ReadMeasureAverage(pins, Results, expectedVal);
        } else {
          VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
        }
        CHECK_CLOSE(expectedVal, Results , resolutionVal);
      }
      else {
        FloatM2D M2DResults;
        if (systemType == PHX_SYS) {
          VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
        } else {
          VI.ReadMeasureSamples(pins, M2DResults, expectedVal);
        }
        CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
      }

      // start auto measure
      if (measModes[forceIdx] == VI_MEASURE_AVERAGE) {
        VI.StartMeasure(pins, VI_MEASURE_V, measModes[forceIdx]);
        VI.ReadMeasureGanged(pins, MResults, expectedGangVal);
        CHECK_CLOSE(expectedGangVal, MResults , resolutionGangVal);
      }

      // change measure range 
      VI.SetMeasureVRange(pins, vmRangesChange[forceIdx]);
      CHECK_EQUAL(vmRangesChange[forceIdx], VI.GetMeasureVRange(pins));

      VI.SetMeasureSamples(pins, measSamplesChange[forceIdx]);
      CHECK_EQUAL(measSamplesChange[forceIdx], VI.GetMeasureSamples(pins));

      // change measure range (negative voltage range) 
      VI.SetMeasureVRange(pins, -vmRangesChange[forceIdx]);
      CHECK_EQUAL(vmRangesChange[forceIdx], VI.GetMeasureVRange(pins));

      VI.SetMeasureSamples(pins, measSamplesChange[forceIdx]);
      CHECK_EQUAL(measSamplesChange[forceIdx], VI.GetMeasureSamples(pins));
         
      // start and read measure
      if (measModes[forceIdx] == VI_MEASURE_AVERAGE){
        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
        if (systemType == PHX_SYS) {
          VI.MeasureVAverage(pins, Results, expectedVal);
        } else {
          VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
        }
        CHECK_CLOSE(expectedVal, Results, resolutionVal);
      }
      else {
        CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
        FloatM2D M2DResults;
        if (systemType == PHX_SYS) {
          VI.MeasureVSamples(pins, M2DResults, utlVoidM2D);
        } else {
          VI.ReadMeasureSamples(pins, M2DResults, expectedVal);
        }
        CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
      }
    }
  }
  
  if (systemType == PHX_SYS) {
    // start measure with all arguments
    VI.StartMeasure(
      pins,
      VI_MEASURE_V,
      VI_MEASURE_AVERAGE,
      10.0,
      3,
      10e-6,
      10); // samples average count (always 1 for HVVI)
    CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    CHECK_EQUAL(10.0, VI.GetMeasureVRange(pins));
    CHECK_EQUAL(3, VI.GetMeasureSamples(pins));
    CHECK_CLOSE(10.0e-6, VI.GetMeasureDelay(pins), 1e-9);
    CHECK_EQUAL(1, VI.GetSamplesAverageCount(pins));
    CHECK_EQUAL(false, VI.Wait(pins));
    VI.ClearMeasurements(pins);
  }
  
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
}

// Test the Measure Rountines: force voltage and measure diff voltage with CPU trigger
// Note: since odd and even channels are connected together on the loadboard, 
//       the measured diff voltage is zero.
TEST(FVMVDiffCpuTrigger)
{
  std::cout << "Testing FVMVDiff CPU trigger" << std::endl;
  SystemTypes systemType = getSystemType();

  enum { vforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  double vForces[vforceSize]  =       { 1.2, 3.1, 6.5 };
  double vRefForces[vforceSize] =     { 0.5, 0.5, 0.5 }; 
  double vfRanges[vforceSize] =       { 2.5, 5.0,10.0 };
  double vmRanges[vforceSize] =       { 2.5, 5.0,10.0 };
  double vmRangesChange[vforceSize] = { 5.0,10.0,10.0 };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  PinML oddPins("hvviOddPins");
  PinML evenPins("hvviEvenPins");
  PinML allPins("hvviPins");

  FloatM1D utlVoidM1D(allPins.GetNumPins());
  FloatM2D utlVoidM2D(allPins.GetNumPins());
  utlVoidM1D = UTL_VOID;
  utlVoidM2D = UTL_VOID;
  
  FloatM1D Results;
  FloatM MResults;
  UnsignedM1D UnsignedResults;

  // Inialize to enforce the current measure type to test the fix in StartMeasureDiff
  VI.Initialize(allPins);
  
  VI.Gate(allPins, VI_GATE_OFF_LOZ);
  VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Gate(allPins, VI_GATE_ON);

  VI.InitializeMeasure(allPins);

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
    VI.SetMeasureMethod(measMethods[methodIdx]);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      double const expectedVal(UTL_FAIL_VALUE);
      double const resolutionVal(expectedVal * 0.1); // 10% of the expected value
      // Clamp/Force setup
      VI.Force(oddPins, VI_FORCE_V, vForces[forceIdx], vfRanges[forceIdx], 0.256);
      VI.Force(evenPins, VI_FORCE_V, vRefForces[forceIdx], vfRanges[forceIdx], 0.256);

      for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
          // start measure diff
          VI.StartMeasureDiff(
            oddPins,
            evenPins,
            VI_MEASURE_VDIFF,
            measModes[modeIdx],
            vmRanges[forceIdx],
            measSamples[sampleIdx],
            10e-6);

          CHECK_EQUAL(evenPins, VI.GetMeasureRefPins());
          CHECK_EQUAL(false, VI.Wait(oddPins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(oddPins));
            VI.ReadMeasureAverage(oddPins, Results, expectedVal);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          }
          else {		  
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(oddPins));
            FloatM2D M2DResults;
            VI.ReadMeasureSamples(oddPins, M2DResults, expectedVal);
            CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
          }

          // start auto measure diff
          VI.StartMeasureDiff(oddPins, evenPins, VI_MEASURE_VDIFF, measModes[modeIdx]);
          CHECK_EQUAL(false, VI.Wait(oddPins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(oddPins));
            VI.ReadMeasureAverage(oddPins, Results, expectedVal);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(oddPins));
            FloatM2D M2DResults;
            VI.ReadMeasureSamples(oddPins, M2DResults, expectedVal);
            CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
          }

          // start and read measure diff
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            VI.MeasureVdiffAverage(oddPins, evenPins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          }
          else {
            FloatM2D M2DResults;
            VI.MeasureVdiffSamples(oddPins, evenPins, M2DResults, expectedVal);
            CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
          }
        }
      }
    }
  }

  if (systemType == PHX_SYS) {
    // start measure diff with all arguments
    VI.StartMeasureDiff(
      oddPins,
      evenPins,
      VI_MEASURE_VDIFF,
      VI_MEASURE_AVERAGE,
      10.0,
      3,
      10e-6,
      10); // samples average count (always 1 for HVVI)
    CHECK_EQUAL(evenPins, VI.GetMeasureRefPins());
    CHECK_EQUAL(VI_MEASURE_VDIFF, VI.GetMeasureType(oddPins));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(oddPins));
    CHECK_EQUAL(10.0, VI.GetMeasureVRange(oddPins));
    CHECK_EQUAL(3, VI.GetMeasureSamples(oddPins));
    CHECK_CLOSE(10.0e-6, VI.GetMeasureDelay(oddPins), 1e-9);
    CHECK_EQUAL(1, VI.GetSamplesAverageCount(oddPins));
    CHECK_EQUAL(false, VI.Wait(oddPins));
    VI.ClearMeasurements(oddPins);
  }

  VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(allPins);
}

// Test the Measure Rountines: force voltage and measure current with CPU trigger
TEST(FVMICpuTrigger)
{
  std::cout << "Testing FVMI CPU trigger" << std::endl;
  SystemTypes systemType = getSystemType();

  enum { vforceSize = 2, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  double vForces[vforceSize]  =           { 3.4,   6.8   };
  double vfRanges[vforceSize] =           { 5.0,  10.0   };
  double imRanges[vforceSize] =           { 0.001, 0.05 };
  double imRangesChange[vforceSize] =     { 0.05,  0.05 };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  PinML pins = "hvviPins";
  double const resistorVal = 3920.0;

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
  FloatM1D Results;
  FloatM FloatMResults;
  UnsignedM1D UnsignedResults;
  
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
    VI.SetMeasureMethod(measMethods[methodIdx]);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      double const vForce(vForces[forceIdx]);
      double const iClamp(imRanges[forceIdx]);
      // Clamp/Force setup
      VI.Force(pins, VI_FORCE_V, vForce, vfRanges[forceIdx], iClamp);
      double const expectedVal(UTL_FAIL_VALUE);
      double const resolution(expectedVal * 0.1); // 10% of expected value
      
      for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
          double const imRange(imRanges[forceIdx]);
          double const imRangeChange(imRangesChange[forceIdx]);
          // start measure
          VI.StartMeasure(
            pins,
            VI_MEASURE_I,
            measModes[modeIdx],
            imRange,
            measSamples[sampleIdx],
            10e-6);
            CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            VI.ReadMeasureAverage(pins, Results, expectedVal);
            CHECK_CLOSE(expectedVal, Results, resolution);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResults;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResults, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResults, resolution);
          }

          // start auto measure
          VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
          CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            VI.ReadMeasureAverage(pins, Results,  expectedVal);
            CHECK_CLOSE(expectedVal, Results , resolution);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResults;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResults, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResults, resolution);
          }

          // change measure range
          VI.SetMeasureIRange(pins, imRangeChange);
          CHECK_EQUAL(imRangeChange, VI.GetMeasureIRange(pins));

          // change measure samples
          VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
          CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

          // start and read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            VI.MeasureIAverage(pins, Results, expectedVal);
            CHECK_CLOSE(expectedVal, Results, resolution);
          }
          else {
            FloatM2D M2DResults;
            if (systemType == PHX_SYS) {
              VI.MeasureISamples(pins, M2DResults, utlVoidM2D);
            } else {
              VI.MeasureISamples(pins, M2DResults, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResults , resolution);
          }
        }
      }
    }
  }
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
}

// Test the Measure Rountines: force voltage and measure current with CPU trigger
TEST(FVMIVCpuTrigger)
{
  std::cout << "Testing FVMIV CPU trigger" << std::endl;
  SystemTypes systemType = getSystemType();

  enum { vforceSize = 2, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  double vForces[vforceSize]  =           { 3.4,   6.8   };
  double vfRanges[vforceSize] =           { 5.0,  10.0   };
  double imRanges[vforceSize] =           { 0.001, 0.05  };
  double vmRanges[vforceSize] =           { 5.0,  10.0   };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  PinML pins = "hvviPins";
  double const resistorVal = 3920.0;

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  FloatM1D utlVoidM1D(pins.GetNumPins());
  FloatM2D utlVoidM2D(pins.GetNumPins());
  
  if (systemType == PHX_SYS) {
    utlVoidM2D = UTL_VOID;
  } else {
    utlVoidM1D = UTL_FAIL_VALUE;
  }
  
  FloatM1D Results;
  FloatM FloatMResults;
  UnsignedM1D UnsignedResults;
  
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
    VI.SetMeasureMethod(measMethods[methodIdx]);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      double const vForce(vForces[forceIdx]);
      double const iClamp(imRanges[forceIdx]);
      // Clamp/Force setup
      VI.Force(pins, VI_FORCE_V, vForce, vfRanges[forceIdx], iClamp);
      double const expectedVal(UTL_FAIL_VALUE);
      double const resolution(expectedVal * 0.1); // 10% of expected value
      
      for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
          double const imRange(imRanges[forceIdx]);
          double const vmRange(vmRanges[forceIdx]);
          // start measure
          VI.StartMeasure(
            pins,
            VI_MEASURE_I,
            measModes[modeIdx],
            imRange,
            measSamples[sampleIdx],
            10e-6);
          CHECK_EQUAL(false, VI.Wait(pins));

          VI.StartMeasure(
            pins,
            VI_MEASURE_V,
            measModes[modeIdx],
            vmRange,
            measSamples[sampleIdx],
            10e-6);
          CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            if (systemType == PHX_SYS) {
              VI.ReadMeasureAverage(pins, Results, expectedVal);
            } else {
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results, resolution);
            if (systemType == PHX_SYS) {
              VI.ReadMeasureAverage(pins, Results, expectedVal);
            } else {
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results, resolution);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResultsI;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResultsI, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResultsI, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResultsI, resolution);
            FloatM2D M2DResultsV;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResultsV, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResultsV, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResultsV, resolution);
          }

          // start auto measure
          VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
          CHECK_EQUAL(false, VI.Wait(pins));
          VI.StartMeasure(pins, VI_MEASURE_V, measModes[modeIdx]);
          CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            if (systemType == PHX_SYS) {
              VI.ReadMeasureAverage(pins, Results,  expectedVal);
            } else {
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results , resolution);
            if (systemType == PHX_SYS) {
              VI.ReadMeasureAverage(pins, Results,  expectedVal);
            } else {
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results , resolution);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResultsI;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResultsI, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResultsI, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResultsI, resolution);
            FloatM2D M2DResultsV;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResultsV, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResultsV, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResultsV, resolution);
          }
        }
      }
    }
  }
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
}

// Test the Measure Rountines: force current and measure current with CPU trigger
TEST(FIMICpuTrigger)
{
  std::cout << "Testing FIMI CPU trigger" << std::endl;
  SystemTypes systemType = getSystemType();

  enum { iforceSize = 6, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  double iForces[iforceSize]  =       { 4e-6, 45e-6, 495e-6, 4e-3, 45e-3, 495e-3};
  double ifRanges[iforceSize] =       { 5e-6, 50e-6, 500e-6, 5e-3, 50e-3, 500e-3 };
  double imRanges[iforceSize] =       { 5e-6, 50e-6, 500e-6, 5e-3, 50e-3, 500e-3 };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  double const resistorVal(40.0);

  PinML pins = "hvviPins";

  FloatM1D hvvi_vclamp_max(pins.GetNumPins());
  FloatM1D hvvi_vclamp_min(pins.GetNumPins());
  
  float hvvi_vclamp_max_val;
  float hvvi_vclamp_min_val;
  
  if (systemType == PHX_SYS) {
    hvvi_vclamp_max = HVVI_VCLAMP_MAX_PHX;
    hvvi_vclamp_min = HVVI_VCLAMP_MIN_PHX;
    
    hvvi_vclamp_max_val = HVVI_VCLAMP_MAX_PHX;
    hvvi_vclamp_min_val = HVVI_VCLAMP_MIN_PHX;
  } else {
    hvvi_vclamp_max = HVVI_VCLAMP_MAX_XS;
    hvvi_vclamp_min = HVVI_VCLAMP_MIN_XS;
    
    hvvi_vclamp_max_val = HVVI_VCLAMP_MAX_XS;
    hvvi_vclamp_min_val = HVVI_VCLAMP_MIN_XS;
  }

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  FloatM1D utlVoidM1D(pins.GetNumPins());
  FloatM2D utlVoidM2D(pins.GetNumPins());
  
  if (systemType == PHX_SYS) {
    utlVoidM2D = UTL_VOID;
  } else {
    utlVoidM1D = UTL_FAIL_VALUE;
  }
  
  FloatM1D Results;
  FloatM FloatMResults;
  UnsignedM1D UnsignedResults;
  
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  VI.SetClampsI(pins, HVVI_MAX_CURRENT);

  for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
    VI.SetMeasureMethod(measMethods[methodIdx]);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

    for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) {
      double const iForce(iForces[forceIdx]);
      double const ifRange(ifRanges[forceIdx]);
      double const imRange(imRanges[forceIdx]);
      // Clamp/Force setup
      VI.Force(pins, VI_FORCE_I, iForce, ifRange, hvvi_vclamp_max_val, hvvi_vclamp_min_val);
      double const expectedVal(UTL_FAIL_VALUE);
      double const resolution(expectedVal * 0.1); // 10% of expected value
      
      if (systemType == PHX_SYS) {
        CHECK_CLOSE(hvvi_vclamp_min, 	VI.GetClampVmin(pins), 1e-9);
        CHECK_CLOSE(hvvi_vclamp_max, 	VI.GetClampVmax(pins), 1e-9);
      }
      
      for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
          // start measure
          VI.StartMeasure(
            pins,
            VI_MEASURE_I,
            measModes[modeIdx],
            imRange,
            measSamples[sampleIdx],
            10e-6);
          CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            if (systemType == PHX_SYS) {
              VI.ReadMeasureAverage(pins, Results, expectedVal);
            } else {
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results, resolution);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResults;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResults, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResults, resolution);
          }

          // start auto measure
          VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
          CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            if (systemType == PHX_SYS) {
              VI.ReadMeasureAverage(pins, Results,  expectedVal);
            } else {
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results , resolution);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResults;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResults, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResults, resolution);
          }

          // change measure samples
          VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
          CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

          // change measure samples
          VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
          CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

          // start and read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            if (systemType == PHX_SYS) {
              VI.MeasureIAverage(pins, Results, expectedVal);
            } else {
              VI.MeasureIAverage(pins, Results, utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results, resolution);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResults;
            if (systemType == PHX_SYS) {
              VI.MeasureISamples(pins, M2DResults, utlVoidM2D);
            } else {
              VI.MeasureISamples(pins, M2DResults, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResults , resolution);
          }
        }
      }
    }
  }
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0 V 
  VI.Disconnect(pins);
}

// Test the Measure Rountines: force current and measure voltage with CPU trigger
TEST(FIMVCpuTrigger)
{
  std::cout << "Testing FIMV CPU trigger" << std::endl;
  SystemTypes systemType = getSystemType();

  enum { iforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  double iForces[iforceSize]  =       { 4e-3, 45e-3, 495e-3 };
  double ifRanges[iforceSize] =       { 5e-3, 50e-3, 500e-3 };
  double vmRanges[iforceSize] =       {  2.5,   5.0,  10.0  };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  double const resistorVal = 40.0;

  PinML pins = "hvviPins";

  FloatM1D hvvi_vclamp_max(pins.GetNumPins());
  FloatM1D hvvi_vclamp_min(pins.GetNumPins());
  
  float hvvi_vclamp_max_val;
  float hvvi_vclamp_min_val;
  
  if (systemType == PHX_SYS) {
    hvvi_vclamp_max = HVVI_VCLAMP_MAX_PHX;
    hvvi_vclamp_min = HVVI_VCLAMP_MIN_PHX;
    
    hvvi_vclamp_max_val = HVVI_VCLAMP_MAX_PHX;
    hvvi_vclamp_min_val = HVVI_VCLAMP_MIN_PHX;
  } else {
    hvvi_vclamp_max = HVVI_VCLAMP_MAX_XS;
    hvvi_vclamp_min = HVVI_VCLAMP_MIN_XS;
    
    hvvi_vclamp_max_val = HVVI_VCLAMP_MAX_XS;
    hvvi_vclamp_min_val = HVVI_VCLAMP_MIN_XS;
  }

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  FloatM1D utlVoidM1D(pins.GetNumPins());
  FloatM2D utlVoidM2D(pins.GetNumPins());
  
  if (systemType == PHX_SYS) {
    utlVoidM2D = UTL_VOID;
  } else {
    utlVoidM1D = UTL_FAIL_VALUE;
  }
  
  FloatM1D Results;
  FloatM FloatMResults;
  UnsignedM1D UnsignedResults;

  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  VI.SetClampsI(pins, HVVI_ICLAMP_MAX);

  for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
    VI.SetMeasureMethod(measMethods[methodIdx]);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

    for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) {
      double const iForce(iForces[forceIdx]);
      double const ifRange(ifRanges[forceIdx]);
      // Clamp/Force setup
      VI.Force(pins, VI_FORCE_I, iForce, ifRange, hvvi_vclamp_max_val, hvvi_vclamp_min_val);
      double const expectedVal(UTL_FAIL_VALUE);
      double const resolution(expectedVal * 0.1); // 10% of expected value
      
      for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
          // start measure
          VI.StartMeasure(
            pins,
            VI_MEASURE_V,
            measModes[modeIdx],
            vmRanges[forceIdx],
            measSamples[sampleIdx],
            10e-6);
          CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            if (systemType == PHX_SYS) {
              VI.ReadMeasureAverage(pins, Results, expectedVal);
            } else {
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results, resolution);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResults;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResults, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResults, resolution);
          }

          // start auto measure
          VI.StartMeasure(pins, VI_MEASURE_V, measModes[modeIdx]);
          CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            if (systemType == PHX_SYS) {
              VI.ReadMeasureAverage(pins, Results,  expectedVal);
            } else {
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results , resolution);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResults;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResults, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResults, resolution);
          }

          // change measure samples
          VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
          CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(pins));

          // start and read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            if (systemType == PHX_SYS) {
              VI.MeasureVAverage(pins, Results, expectedVal);
            } else {
              VI.MeasureVAverage(pins, Results, utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results, resolution);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResults;
            if (systemType == PHX_SYS) {
              VI.MeasureVSamples(pins, M2DResults, utlVoidM2D);
            } else {
              VI.MeasureVSamples(pins, M2DResults, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResults , resolution);
          }
        }
      }
    }
  }
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0 V 
  VI.Disconnect(pins);
}

// Test the Measure Rountines: force current and measure voltage with CPU trigger
TEST(FIMVICpuTrigger)
{
  std::cout << "Testing FIMVI CPU trigger" << std::endl;
  SystemTypes systemType = getSystemType();

  enum { iforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  double iForces[iforceSize]  =       { 4e-3, 45e-3, 495e-3 };
  double ifRanges[iforceSize] =       { 5e-3, 50e-3, 500e-3 };
  double vmRanges[iforceSize] =       {  2.5,   5.0,  10.0  };
  double imRanges[iforceSize] =       { 5e-3, 50e-3, 500e-3 };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  int measSamplesChange[measSampleSize] = { 2, 6 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  double const resistorVal = 40.0;

  PinML pins = "hvviPins";

  FloatM1D hvvi_vclamp_max(pins.GetNumPins());
  FloatM1D hvvi_vclamp_min(pins.GetNumPins());
  
  float hvvi_vclamp_max_val;
  float hvvi_vclamp_min_val;
  
  if (systemType == PHX_SYS) {
    hvvi_vclamp_max = HVVI_VCLAMP_MAX_PHX;
    hvvi_vclamp_min = HVVI_VCLAMP_MIN_PHX;
    
    hvvi_vclamp_max_val = HVVI_VCLAMP_MAX_PHX;
    hvvi_vclamp_min_val = HVVI_VCLAMP_MIN_PHX;
  } else {
    hvvi_vclamp_max = HVVI_VCLAMP_MAX_XS;
    hvvi_vclamp_min = HVVI_VCLAMP_MIN_XS;
    
    hvvi_vclamp_max_val = HVVI_VCLAMP_MAX_XS;
    hvvi_vclamp_min_val = HVVI_VCLAMP_MIN_XS;
  }

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  FloatM1D utlVoidM1D(pins.GetNumPins());
  FloatM2D utlVoidM2D(pins.GetNumPins());
  
  if (systemType == PHX_SYS) {
    utlVoidM2D = UTL_VOID;
  } else {
    utlVoidM1D = UTL_FAIL_VALUE;
  }
  
  FloatM1D Results;
  FloatM FloatMResults;
  UnsignedM1D UnsignedResults;

  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  VI.SetClampsI(pins, HVVI_ICLAMP_MAX);

  for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
    VI.SetMeasureMethod(measMethods[methodIdx]);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

    for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) {
      double const iForce(iForces[forceIdx]);
      double const ifRange(ifRanges[forceIdx]);
      double const imRange(imRanges[forceIdx]);
      // Clamp/Force setup
      VI.Force(pins, VI_FORCE_I, iForce, ifRange, hvvi_vclamp_max_val, hvvi_vclamp_min_val);
      double const expectedVal(UTL_FAIL_VALUE);
      double const resolution(expectedVal * 0.1); // 10% of expected value
      
      for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
          // start measure
          VI.StartMeasure(
            pins,
            VI_MEASURE_V,
            measModes[modeIdx],
            vmRanges[forceIdx],
            measSamples[sampleIdx],
            10e-6);
          CHECK_EQUAL(false, VI.Wait(pins));

          // start measure
          VI.StartMeasure(
            pins,
            VI_MEASURE_I,
            measModes[modeIdx],
            imRanges[forceIdx],
            measSamples[sampleIdx],
            10e-6);

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            if (systemType == PHX_SYS) {
              VI.ReadMeasureAverage(pins, Results, expectedVal);
            } else {
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results, resolution);
            if (systemType == PHX_SYS) {
              VI.ReadMeasureAverage(pins, Results, expectedVal);
            } else {
              VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results, resolution);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResultsV;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResultsV, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResultsV, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResultsV, resolution);
            FloatM2D M2DResultsI;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResultsI, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResultsI, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResultsI, resolution);
          }

          // start auto measure
          VI.StartMeasure(pins, VI_MEASURE_V, measModes[modeIdx]);
          CHECK_EQUAL(false, VI.Wait(pins));
          VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
          CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
            if (systemType == PHX_SYS) {
              VI.ReadMeasureAverage(pins, Results,  expectedVal);
            } else {
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results , resolution);
            if (systemType == PHX_SYS) {
              VI.ReadMeasureAverage(pins, Results,  expectedVal);
            } else {
              VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
            }
            CHECK_CLOSE(expectedVal, Results , resolution);
          }
          else {
            CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
            FloatM2D M2DResultsV;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResultsV, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResultsV, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResultsV, resolution);
            FloatM2D M2DResultsI;
            if (systemType == PHX_SYS) {
              VI.ReadMeasureSamples(pins, M2DResultsI, utlVoidM2D);
            } else {
              VI.ReadMeasureSamples(pins, M2DResultsI, expectedVal);
            }
            CHECK_CLOSE(expectedVal, M2DResultsI, resolution);
          }
        }
      }
    }
  }
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0 V 
  VI.Disconnect(pins);
}

TEST (Timeout)
{
    std::cout << "Testing Timeout APIs..." << std::endl;

    PinML pins = "hvviPins"; 

    VI.SetTimeout(0.0);
    CHECK_CLOSE(0.0, VI.GetTimeout(), 1e-9);

    VI.SetTimeout(10.0);
    CHECK_CLOSE(10.0, VI.GetTimeout(), 1e-9);

    VI.SetTimeout(0.0);
    CHECK_CLOSE(0.0, VI.GetTimeout(), 1e-9);

    // WaitForCharge always returns 'false' in simulator
    CHECK_EQUAL(false, VI.WaitForCharge(pins) );

    BoolM1D result = VI.Wait(pins);   // needs testing in HUT
}

TEST (Alarms)
{
    std::cout << "Testing Alarms APIs..." << std::endl;

    PinML pins = "hvviPins";

    IntM1D alarms = VI.ReadAlarms(pins);   // needs testing in HUT
}

TEST (Misc)
{
    std::cout << "Testing Misc APIs..." << std::endl;
    SystemTypes systemType = getSystemType();

    PinML pins = "hvviPins"; 

    // ReadDutyCycleCredit() always returns 1.0 for hvvi
    CHECK_CLOSE(1.0, VI.ReadDutyCycleCredit(pins), 1e-9);

	//	NO LONGER TRUE - SetRailsV is supported
    // SetRailsV() is Not Supported, but shoudl not fault
    // GetRailVmax() and GetRailVmin always return fixed value; rails are not configurable

    VI.SetRailsV(pins, 0.77, 0.11);
    
    if (systemType == PHX_SYS) {
      CHECK_CLOSE( 40.0, VI.GetRailVmax(pins), 1e-9);
      CHECK_CLOSE(-40.0, VI.GetRailVmin(pins), 1e-9);
      
      VI.SetRailsV(pins, 100 V, -100 V);					//	illegal
      CHECK_CLOSE( 40.0, VI.GetRailVmax(pins), 1e-9);
    } else {
      CHECK_CLOSE(100.0, VI.GetRailVmax(pins), 1e-9);
    }
    
    CHECK_CLOSE(-40.0, VI.GetRailVmin(pins), 1e-9);

    // SamplesAverageCount is always 1 for hvvi
    CHECK_EQUAL(1, VI.GetSamplesAverageCount(pins));
    VI.SetSamplesAverageCount(pins, 10);
    CHECK_EQUAL(1, VI.GetSamplesAverageCount(pins));
}

TEST (NoFaultStatements)
{
    std::cout << "Testing NoFault Statements APIs..." << std::endl;

    PinML pins = "hvviPins";

    // VI_ACCURACY_LOW doesn't fault 
    VI.SetAccuracy(pins, VI_ACCURACY_LOW);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

    VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

    // VI_CONFIG_PULSED doesn't fault
    VI.SetConfig(pins, 90.0, 0.4, VI_CONFIG_PULSED);
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
    CHECK_CLOSE(HVVI_MAX_VOLTAGE, VI.GetConfigV(pins), 1e-9);
    CHECK_CLOSE(HVVI_MAX_CURRENT, VI.GetConfigI(pins), 1e-9);
    

    VI.SetConfig(pins, HVVI_MAX_VOLTAGE, HVVI_MAX_CURRENT, VI_CONFIG_CONTINUOUS);
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
    CHECK_CLOSE(HVVI_MAX_VOLTAGE, VI.GetConfigV(pins), 1e-9);
    CHECK_CLOSE(HVVI_MAX_CURRENT, VI.GetConfigI(pins), 1e-9);

    // SetMeasureFilterType() with VI_FILTER_LOW_PASS
    VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 50e6);
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
    CHECK_CLOSE(100e6, VI.GetMeasureFilterFrequency(pins), 1e-9);

    // no fault
    VI.ReadOutputResistance(pins);
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate DMDxTestHvviEUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   DMDxTestHvviEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(Validation)
{
    std::cout << "Testing Validation of APIs..." << std::endl;
    SystemTypes systemType = getSystemType();

    PinML pins   = "hvviPins"; 
    int numPins = pins.GetNumPins();
    float hvvi_vmin_valid;
    
    if (systemType == PHX_SYS) {
      hvvi_vmin_valid = -100.1;
      VI.Initialize(pins);
    } else {
      hvvi_vmin_valid = -40.1;
      VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);
      CHECK_EQUAL(VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath(pins));
      CHECK_EQUAL(VI_RIPPLE_INVERTED, VI.GetRippleMode(pins));
      VI.Initialize(pins);
      CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleMode(pins));
    }

    FloatM1D        maxV(numPins, 0.0);
    FloatM1D        maxI(numPins, 0.0);
    VIConfigModeM1D mode(numPins, VI_CONFIG_PULSED);

    maxV = VI.GetConfigV(pins);
    maxI = VI.GetConfigI(pins);
    mode = VI.GetConfigMode(pins);

	DumpDebug1ML("SetConfig maxV out of range - should cause fault");
	VI.SetConfig(pins, 100.1, 0.50);

	DumpDebug1ML("SetConfig maxI out of range - should cause fault");
	VI.SetConfig(pins, 100.0, 0.51);
    
    // check Cache didn't change
    CHECK_CLOSE(maxV, VI.GetConfigV(pins), 1e-6);
    CHECK_CLOSE(maxI, VI.GetConfigI(pins), 1e-6);
    CHECK_EQUAL(mode, VI.GetConfigMode(pins));

    VIConnectPathM1D connectPath = VI.GetConnectPath(pins);
    VIConnectModeM1D connectMode = VI.GetConnectMode(pins);

	DumpDebug1ML("Connect invalid mode VI_MODE_THROUGH - should cause fault");
	VI.Connect(pins, VI_TO_DUT, VI_MODE_THROUGH);

    // verify 'invalid' Connect() did not change the cache
    CHECK_EQUAL(connectPath, VI.GetConnectPath(pins));
    CHECK_EQUAL(connectMode, VI.GetConnectMode(pins));

	DumpDebug1ML("Connect invalid path VI_LOOPBACK - should cause fault");
	VI.Connect(pins, VI_LOOPBACK, VI_MODE_THROUGH);

    // verify 'invalid' Connect() did not change the cache
    CHECK_EQUAL(connectPath, VI.GetConnectPath(pins));
    CHECK_EQUAL(connectMode, VI.GetConnectMode(pins));

    VIConnectModeM1D dzConnectMode = VI.GetConnectDZMode(pins);

	DumpDebug1ML("ConnectDZ invalid mode VI_MODE_REMOTE_HIZ - should cause fault");
	VI.ConnectDZ(pins, VI_MODE_REMOTE_HIZ);

	DumpDebug1ML("ConnectDZ invalid mode VI_MODE_VM - should cause fault");
	VI.ConnectDZ(pins, VI_MODE_VM);
	CHECK_EQUAL(dzConnectMode, VI.GetConnectDZMode(pins));

	DumpDebug1ML("ConnectMeasureTrigger non existing syncref specified - should cause fault");
	VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "NonExisting");

	DumpDebug1ML("SetClampsI clamps out of range - should cause fault");
	VI.SetClampsI(pins, 0.6);

	DumpDebug1ML("SetClampsI Imax out of range - should cause fault");
	VI.SetClampsI(pins, 0.6, -0.5);

	DumpDebug1ML("SetClampsI Imin out of range - should cause fault");
	VI.SetClampsI(pins, 0.5, -0.6);
    
	DumpDebug1ML("ForceV force value greater than HVVI_MAX_VOLTAGE - should cause fault");
	VI.ForceV(pins, 100.1);

	DumpDebug1ML("ForceV force value less than HVVI_MIN_VOLTAGE - should cause fault");
	VI.ForceV(pins, hvvi_vmin_valid);

	DumpDebug1ML("ForceV force value greater than the range - should cause fault");
	VI.ForceV(pins, 2.6, 2.5);

	DumpDebug1ML("ForceI force value greater than HVVI_MAX_CURRENT - should cause fault");
	VI.ForceI(pins, 0.6);

	DumpDebug1ML("ForceI force value less than HVVI_MIN_CURRENT - should cause fault");
	VI.ForceI(pins, -0.6);

	DumpDebug1ML("ForceI force value greater than the range - should cause fault");
	VI.ForceI(pins, 0.6, 0.5);

	DumpDebug1ML("SetMeasureDelay delay value greater than 5mS - should cause fault");
	VI.SetMeasureDelay(pins, 5.1e-3);

	DumpDebug1ML("StartMeasure invalid measure mode VI_MEASURE_MS_HS should cause fault");
	VI.StartMeasure(pins, VI_MEASURE_MS_HS, VI_MEASURE_SAMPLES);

	DumpDebug1ML("StartMeasure invalid measure mode VI_MEASURE_MS_LS should cause fault");
	VI.StartMeasure(pins, VI_MEASURE_MS_LS, VI_MEASURE_SAMPLES);

	DumpDebug1ML("StartMeasure invalid measure mode VI_MEASURE_VCHARGE should cause fault");
	VI.StartMeasure(pins, VI_MEASURE_VCHARGE, VI_MEASURE_SAMPLES);
  
  if (systemType == PHX_SYS) {
    // Transient Detect
    VI.SetMeasureIRange(pins, 0.5);
    VI.SetTransientLimits(pins, VI_MEASURE_VDIFF, VI_TRANSIENT_TRIP_BOTH, 2.0, 1.0);
    VI.SetTransientLimits(pins, VI_MEASURE_V, (VI_TRANSIENT_STATUS)-1, 2.0, 1.0);
    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, HVVI_MAX_VOLTAGE + 1.0, 1.0);  // valid
    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, -HVVI_MAX_VOLTAGE - 1.0, 1.0); // valid
    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 2.0, HVVI_MAX_VOLTAGE + 1.0);   // valid
    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 2.0, -HVVI_MAX_VOLTAGE - 1.0);  // valid
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, HVVI_MAX_CURRENT * 1.1, 0.1);  // valid
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, HVVI_MIN_CURRENT * 1.1, 0.1);  // valid
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 0.2, HVVI_MAX_CURRENT * 1.1);   // valid
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 0.2, HVVI_MIN_CURRENT * 1.1);   // valid
    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, HVVI_MAX_VOLTAGE + 1.1, 1.0);
    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, -HVVI_MAX_VOLTAGE - 1.1, 1.0);
    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 2.0, HVVI_MAX_VOLTAGE + 1.1);
    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 2.0, -HVVI_MAX_VOLTAGE - 1.1);
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, HVVI_MAX_CURRENT * 1.1 + 0.001, 0.1);
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, HVVI_MIN_CURRENT * 1.1 - 0.001, 0.1);
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 0.2, HVVI_MAX_CURRENT * 1.1 + 0.001);
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 0.2, HVVI_MIN_CURRENT * 1.1 - 0.001);
    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 1.0, 2.0);
    VI.SetMeasureIRange(pins, 0.005);
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, 0.005 * 1.1, 0.1);  // valid
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, -0.005 * 1.1, 0.1); // valid
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 0.2, 0.005 * 1.1);   // valid
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 0.2, -0.005 * 1.1);  // valid
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, 0.005 * 1.1 + 0.0001, 0.1);
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, -0.005 * 1.1 - 0.0001, 0.1);
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 0.2, 0.005 * 1.1 + 0.0001);
    VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 0.2, -0.005 * 1.1 - 0.0001);
  } else {
    // check incorrectness of Transient Detect for Xseries
    VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 2.0, 1.0);
  }
}

TEST (NotSupportedSyntax)
{
    std::cout << "Testing Not Supported Syntax ..." << std::endl;

    PinML pins = "hvviPins";

    DumpDebug1ML("ConnectMS    fault should occur");
    VI.ConnectMS(pins);

    DumpDebug1ML("DisconnectMS    fault should occur");
    VI.DisconnectMS(pins);

    DumpDebug1ML("GetMSState    fault should occur");
    ConnectStateM1D csv = VI.GetMSState(pins);
    CHECK(csv == (int)UTL_VOID_VALUE);

    DumpDebug1ML("SetGateMode    fault should occur");
    VI.SetGateMode(pins, VI_GATE_NO_AUTO_OFF);

    DumpDebug1ML("GetGateMode    fault should occur");
    VIGateModeM1D gmv = VI.GetGateMode(pins);
    CHECK(gmv == (int)UTL_VOID_VALUE);

    DumpDebug1ML("SetGateTime    fault should occur");
    VI.SetGateTime(pins, 1e-3);

    DumpDebug1ML("GetGateTime    fault should occur");
    FloatM1D fv = VI.GetGateTime(pins);
    CHECK(fv == UTL_VOID_VALUE);

    DumpDebug1ML("ConnectSourceTrigger    fault should occur");
    VI.ConnectSourceTrigger(pins, VI_TRIGGER_START, "SyncRef");

    DumpDebug1ML("DisconnectSourceTrigger    fault should occur");
    VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START);

    DumpDebug1ML("GetSourceTriggerConnectState    fault should occur");
    csv = VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START);
    CHECK(csv == (int)UTL_VOID_VALUE);

    DumpDebug1ML("GetSourceTriggerSyncRef    fault should occur");
    StringS1D sv = VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_START);
    CHECK(sv == "");

    DumpDebug1ML("SetBandwidthV fault should occur");
    VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, 1e-6);

    DumpDebug1ML("GetCompensationVType fault should occur");
    VICompensationTypeM1D ctv = VI.GetCompensationVType(pins);
    CHECK(ctv == (int)UTL_VOID_VALUE);

    DumpDebug1ML("GetCompensationVCload fault should occur");
    fv = VI.GetCompensationVCload(pins);
    CHECK(fv == UTL_VOID_VALUE);

    DumpDebug1ML("SetBandwidthFactors fault should occur");
    VI.SetBandwidthFactors(pins, 1.0, 1.0, 5.0);

    FloatM1D t1;
    FloatM1D t2;
    FloatM1D gain;
    DumpDebug1ML("GetBandwidthFactors fault should occur");
    VI.GetBandwidthFactors(pins, t1, t2, gain);
    CHECK(t1 == UTL_VOID_VALUE);
    CHECK(t2 == UTL_VOID_VALUE);
    CHECK(gain == UTL_VOID_VALUE);
    
    DumpDebug1ML("EnableAutomaticRails fault should occur");
    VI.EnableAutomaticRails(pins);

    DumpDebug1ML("SetSource fault should occur");
    VI.SetSource(pins, VI_SOURCE_PAS);

    DumpDebug1ML("GetSource fault should occur");
    VISourceM1D srcv = VI.GetSource(pins);
    CHECK(srcv == (int)UTL_VOID_VALUE);

    DumpDebug1ML("ConnectRipple fault should occur");
    VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);

    VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_NONINVERTED);
    DumpDebug1ML("SetRippleGain fault should occur");
    VI.SetRippleGain(pins, 0.833);

    DumpDebug1ML("SetRippleGain fault should occur");
    VI.SetRippleGain(pins, 8.33);

    DumpDebug1ML("SetRippleGain fault should occur");
    VI.SetRippleGain(pins, 6.0);
    VI.DisconnectRipple(pins);
}

TEST (SPR185275_Simple)
{
    if (getSystemType() != PHX_SYS) {
      std::cout << "Skipping TEST(SPR185275_Simple)..." << std::endl;
      return;
    }

    std::cout << "Testing connection on smart mux path ..." << std::endl;

    // Check the connection with the pins on the same channel.
    PinML pinCh1("hvviCh1Pins");
    PinML pin1a("pin1a");
    PinML pin1c("pin1c");
    
    VI.Connect(pin1a, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1a));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pinCh1-pin1a));
    VI.Disconnect(pin1a);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pinCh1));

    VI.Connect(pin1a, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect(pin1c, VI_TO_DUT, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1c));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pinCh1-pin1c));
    VI.Disconnect(pin1c);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pinCh1));
}

TEST (SPR185275_Complex)
{
    if (getSystemType() != PHX_SYS) {
      std::cout << "Skipping TEST(SPR185275_Complex)..." << std::endl;
      return;
    }

    std::cout << "Testing connection on smart mux path in complex case ..." << std::endl;

    struct ConnectPathTestStruct
    {
      const char* description;
      const PinML& viConnectPins;
      const PinML& matrixConnectPins;
      const PinML& matrixDisconnectPins;
      const PinML& viDisconnectPins;
      const PinML& connectedExpected;
      const PinML& disconnectedExpected;
    };

    const PinML PinCh1Ch3("hvviCh1Pins+hvviCh3Pins");
    const PinML pin1c("pin1c");
    const PinML pin1d("pin1d");
    const PinML pin3c("pin3c");
    const PinML pin3d("pin3d");
    const PinML pin1c3d("pin1c3d");

    ConnectPathTestStruct testloop[] = {
        //Description                 VI.Con          MATRIX.Con        MATRIX.Discon       VI.Discon       ConExp             DiscExp
        {"1a. Connect 1C,3D",         pin1c+pin3d,    "",               "",                 "",             pin1c+pin3d,       PinCh1Ch3-pin1c-pin3d},
        {"1b. Disconnect 1C,3D",      "",             "",               "",                 pin1c+pin3d,    "",                PinCh1Ch3},
        {"2a. Connect 1C,3D",         pin1c+pin3d,    "",               "",                 "",             pin1c+pin3d,       PinCh1Ch3-pin1c-pin3d},
        {"2b. Connect 1D",            pin1d,          "",               "",                 "",             pin1d+pin3d,       PinCh1Ch3-pin1d-pin3d},
        {"2c. Disconnect 1D,3D",      "",             "",               "",                 pin1d+pin3d,    "",                PinCh1Ch3},
        {"3a. Mix-Connect 1C,1D,3D",  pin1c+pin3d,    pin1d,            "",                 "",             pin1c+pin1d+pin3d, PinCh1Ch3-pin1c-pin1d-pin3d},
        {"3b. Matrix Disconnect 1C",  "",             "",               pin1c,              "",             pin1d+pin3d,       PinCh1Ch3-pin1d-pin3d},
        {"3c. Matrix Connect 3C",     "",             pin3c,            "",                 "",             pin1d+pin3c+pin3d, PinCh1Ch3-pin1d-pin3c-pin3d},
        {"3d. Disconnect 3D",         "",             "",               "",                 pin3d,          pin1d,             PinCh1Ch3-pin1d},
        {"3e. Disconnect 1C",         "",             "",               "",                 pin1c,          "",                PinCh1Ch3},
        {"4a. Connect 1C3D",          pin1c3d,        "",               "",                 "",             pin1c3d,           PinCh1Ch3-pin1c-pin3d},
        {"4b. Disconnect 1C3D",       "",             "",               "",                 pin1c3d,        "",                PinCh1Ch3},
    };

    for(int idx = 0; idx < (sizeof(testloop)/sizeof(ConnectPathTestStruct)); idx++) {
        std::cout << testloop[idx].description << std::endl;

        VI.Connect(testloop[idx].viConnectPins, VI_TO_DUT, VI_MODE_REMOTE);
        MATRIX.Connect(testloop[idx].matrixConnectPins);
        MATRIX.Disconnect(testloop[idx].matrixDisconnectPins);
        VI.Disconnect(testloop[idx].viDisconnectPins);

        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(testloop[idx].connectedExpected));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(testloop[idx].disconnectedExpected));
    }

    //Test5. Test Disconnect API with instrToMatrix as true and checking Matrix.GetConnectState are still CONNECT_ON
    std::cout << "5. Disconnect API with instrToMatrix as true" << std::endl;
    VI.Connect(pin1c, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect(pin1d, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Disconnect(pin1d, true);
    CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pin1c));
    CHECK_EQUAL(CONNECT_ON, MATRIX.GetConnectState(pin1d));
    MATRIX.Disconnect(pin1d);
    CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(pin1d));
}
