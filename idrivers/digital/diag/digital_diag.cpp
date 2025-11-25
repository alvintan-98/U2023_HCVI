

///////////////////////////////////////////////////////
//
//		DIGITAL APPS DRIVER
//
//
///////////////////////////////////////////////////////

//
#include "dev/UTLDigitalSupport.h"
#include "digital_diag.h"    // class def for DIGITAL_DRIVER 
#include "DIGITAL.h"    // class def for UTL_DIGITALDIAG
#include "support_lib/phx_digital/phx_event_folder_manager.h"
#include "testerbus/eventbus/EventFolder.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

//
/////////////////////////////////////////////////////////////////
//

using namespace LTXC;

// Declared in digital apps driver, and referenced by diag driver.
extern UTL_PROPERTY_MANAGER *PMan;

// Return an instance of the diag generic driver object.  This will be created
// on first use.  We want to avoid creating global object instances (i.e.
// global static objects).
UTL_DIGITALDIAG *UTL_DIGITALDIAG::singleton = 0;
UTL_DIGITALDIAG *UTL_DIGITALDIAG::instance()
{
	if (singleton == 0) {
		singleton = new UTL_DIGITALDIAG();
	}
	return singleton;
}

DIGITAL_DIAG_DRIVER::DIGITAL_DIAG_DRIVER(UTL_DRIVER_TYPE driver_type)
	: DIGITAL_DRIVER( driver_type )
{
}

void DIGITAL_DIAG_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
	 // Call the base class (apps driver) Initialize.
	DIGITAL_DRIVER::Initialize( driver_mode );

  // register diag driver specific properties
  RegisterPropertyName (DIGITAL_PR_SET_PERIOD_GLOBAL, "Set Period",      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_SET_MOON_PERIOD_GLOBAL, "Set Moon Period",      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_PRE_MOON_SETUP, "Pre-moon setup",      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_MOON_ALIGN, "moon align",      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_POST_MOON_CLEANUP, "post-moon cleanup",      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_S2S_INIT,   "S2S Init"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_S2S_SETUPFORTEST,   "S2S Setup For Test"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_S2S_LOAD_PATTERN,   "S2S Load Diag Pattern"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_S2S_CHECKCAL,   "S2S Check CAL"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
  RegisterPropertyName (DIGITAL_PR_S2S_GETSTARTSTOP_REF,   "S2S Get Start Stop Ref"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL,  UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_S2S_GETSTARTSTOP,   "S2S Get Start Stop"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL,  UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_S2S_SETUP_FINAL_REF,   "S2S Setup final ref"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_S2S_SET_EDGE_START,   "S2S set Edge start"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL,  UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

  RegisterPropertyName (DIGITAL_PR_S2S_SETUPSTART_PAT,   "S2S setup Start Pat"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_S2S_POSTSETUPSTART_PAT,   "S2S post setup Start Pat"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_S2S_SETUPSTOP_PAT,   "S2S setup Stop Pat"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_S2S_POSTSETUPSTOP_PAT,   "S2S post setup Stop Pat"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);

  RegisterPropertyName (DIGITAL_PR_S2S_SAVE_CAL,   "S2S save Cal"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL,  UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName (DIGITAL_PR_S2S_CLEANUP, "S2S CleanUp"  ,      "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);

}


// 
// Diag user API's begin here.
// 

void UTL_DIGITALDIAG::SetPeriod(const UTL::PinML &pins, UnsignedM numUI, FloatM baseUI)
{
	IDRIVER_TRACE();

	struct DiagPeriodInfo periodInfo(numUI, baseUI);
	periodInfo.task = DIAG_PERIOD_OTHER;
  periodInfo.ref50MoonCount = 0;
  periodInfo.SeqDdsMoonCount = 0;
	PMan->WriteProperty(DIGITAL_PR_SET_PERIOD_GLOBAL, pins, periodInfo);
}

void UTL_DIGITALDIAG::SetMoonPeriod(const UTL::PinML &pins, FloatM moonPeriod)
{
	IDRIVER_TRACE();
  LTXC::Cosmos::PooledString psMoonA("MoonAlign");
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

	struct DiagPeriodInfo periodInfo(0, 0.0);
	periodInfo.task = DIAG_PERIOD_OTHER;
	// Convert moonPeriod from seconds into ref50MoonCount, which is in units of
	// 10 nsec clock ticks.
  // Ref50 moon count (system-wide)
  periodInfo.ref50MoonCount = static_cast<int>(rint(moonPeriod.GetScalarValue() * 1e9));
  periodInfo.SeqDdsMoonCount = 0;    // MP1 DDS moon count (MP1 only)
	PMan->WriteProperty(DIGITAL_PR_SET_MOON_PERIOD_GLOBAL, pins, periodInfo);
	
	// Register event folder and issue global Msync.
	Core::EventFolder const *eventFolder = PhxEventFolderMgr::Instance()->registerDiagEventFolder();

	// Issue a MoonAlign event (Msync).  MoonAlign is only sent if the current
	// EventFolder has a MoonAlign event defined, which is only true if there
	// are pins in the associated PatternSetup which require MoonAlign.
	if (eventFolder->findMessage(psMoonA) != NULL) {
			eventFolder->getMessage(psMoonA).generateEvent(hwc);      // Send global MSync
			hwc.usDelay().wait();                                   // Wait for bus write.
	}

	// Unregister EventFolder if any
	PhxEventFolderMgr::Instance()->unregisterDiagEventFolder();
	eventFolder = 0;

	// Do moon alignment for all participating digital boards.  Instruments
	// which do not need moon alignment must implement the property, but can
	// return immediately.
	PMan->WriteProperty(DIGITAL_PR_MOON_ALIGN, pins, periodInfo);
}

void UTL_DIGITALDIAG::SetDifferentialMode(const PinML& Pins, const DigitalDiffModeM& Mode)
{
	IDRIVER_TRACE();

	DigitalDiffModeM1D a_Mode (Pins.GetNumPins(), Mode);
	PMan->WriteProperty(DIGITAL_PR_DIFFMODE, Pins, a_Mode);
}

void UTL_DIGITALDIAG::S2SInit(const UTL::PinML &pins)
{
	IDRIVER_TRACE();

	PMan->WriteProperty( DIGITAL_PR_S2S_INIT, pins, 0);
	return;
}

// Load Cal and set the levels, etc.
// if Calibration mode =>  level ==0(do not load the S2S values).
// if Verify mode => level ==1 (load the S2S values) 
void UTL_DIGITALDIAG::S2SSetupForTest(const UTL::PinML &pins,  bool isCalMode)
{
	IDRIVER_TRACE();
  int level(1);
  if (isCalMode)
    level = 0;

	PMan->WriteProperty( DIGITAL_PR_S2S_SETUPFORTEST, pins, level);
	return;
}

// Load pattern(s) for all applicable instrument types.
void UTL_DIGITALDIAG::S2SLoadPattern(const UTL::PinML &pins)
{
	IDRIVER_TRACE();

	PMan->WriteProperty( DIGITAL_PR_S2S_LOAD_PATTERN, pins, 0 /*unused*/);
	return;
}


BoolM1D UTL_DIGITALDIAG::S2SCheckCal(const UTL::PinML &pins, const BoolM1D& SimulatedValue)
{
	IDRIVER_TRACE();
  BoolM1D CalOK(pins.GetNumPins(), false);

  PMan->ReadProperty(DIGITAL_PR_S2S_CHECKCAL, pins, CalOK, SimulatedValue);
  return CalOK;

}

DiagS2SInfoStruct UTL_DIGITALDIAG::S2SSetupAndGetStartStopPt_Ref(const UTL::PinML &pins, const DiagS2SInfoStruct simVal)
{
	IDRIVER_TRACE();
  DiagS2SInfoStruct infoVal;

  UTL_DiagS2SInfoStruct val(infoVal.startPt,infoVal.stopPt,infoVal.width,infoVal.bestFind,infoVal.vernierLsb);
  PMan->ReadProperty( DIGITAL_PR_S2S_GETSTARTSTOP_REF, pins, val);   // Use UTL_GENERIC_STRUCT get info
  if((UTL_DRIVER_MANAGER::isSimulator() == true)) { //  in simulate mode
      return simVal;
   }

  return infoVal;

}

DiagS2SInfoStruct UTL_DIGITALDIAG::S2SSetupAndGetStartStopPt(const UTL::PinML &pins, const DiagS2SInfoStruct simVal)
{
	IDRIVER_TRACE();
  DiagS2SInfoStruct infoVal;

  UTL_DiagS2SInfoStruct val(infoVal.startPt,infoVal.stopPt,infoVal.width,infoVal.bestFind,infoVal.vernierLsb );
  PMan->ReadProperty( DIGITAL_PR_S2S_GETSTARTSTOP, pins,  val);   // Use UTL_GENERIC_STRUCT get info

  if((UTL_DRIVER_MANAGER::isSimulator() == true)) { //  in simulate mode
      return simVal;
   }
  
  return infoVal;

}

void UTL_DIGITALDIAG::S2SSetupFinal_Ref(const UTL::PinML &pins)
{
	IDRIVER_TRACE();

	PMan->WriteProperty( DIGITAL_PR_S2S_SETUP_FINAL_REF, pins, 0);
	return;
}

void UTL_DIGITALDIAG::S2SSetEdgeStart(const UTL::PinML &pins, unsigned int offset, unsigned int width)
{
	IDRIVER_TRACE();
  IntS Offset_IntS (offset);
  IntS width_IntS (width);

  UTL_DiagS2SSetEdgeStruct val(Offset_IntS, width_IntS );

	PMan->WriteProperty( DIGITAL_PR_S2S_SET_EDGE_START, pins, val);
	return;
}

void UTL_DIGITALDIAG::S2SSetupPatternStart(const UTL::PinML &pins, unsigned int startAddr)
{
	IDRIVER_TRACE();

	PMan->WriteProperty( DIGITAL_PR_S2S_SETUPSTART_PAT, pins, startAddr);
	return;
}

void UTL_DIGITALDIAG::S2SPostSetupPatternStart(const UTL::PinML &pins, unsigned int startAddr)
{
	IDRIVER_TRACE();

	PMan->WriteProperty( DIGITAL_PR_S2S_POSTSETUPSTART_PAT, pins, startAddr);
	return;
}

void UTL_DIGITALDIAG::S2SSetupPatternStop(const UTL::PinML &pins)
{                     
	IDRIVER_TRACE();

	PMan->WriteProperty( DIGITAL_PR_S2S_SETUPSTOP_PAT, pins, 0);
	return;
}

void UTL_DIGITALDIAG::S2SPostSetupPatternStop(const UTL::PinML &pins)
{                     
	IDRIVER_TRACE();

	PMan->WriteProperty( DIGITAL_PR_S2S_POSTSETUPSTOP_PAT, pins, 0);
	return;
}

void UTL_DIGITALDIAG::S2SSaveCal(const UTL::PinML &pins, DiagS2SSaveCalInfoStruct calVal)
{
	IDRIVER_TRACE();

  UTL_DiagS2SSaveCalInfoStruct val(calVal.slot, calVal.refSlot, calVal.offset, calVal.SlotsUsedToCal);
  PMan->WriteProperty( DIGITAL_PR_S2S_SAVE_CAL, pins,val);   // Use UTL_GENERIC_STRUCT get info
  return;

}

void UTL_DIGITALDIAG::S2SCleanUp(const UTL::PinML &pins)
{
	IDRIVER_TRACE();

	PMan->WriteProperty( DIGITAL_PR_S2S_CLEANUP, pins, 0);
	return;
}

// Behaves just like the apps version of CalibrateFixture, except this
// allows an absolute pathname for the cal file.  Relative pathnames will not
// work reliably, because of the behavior of UTLCalibration::GetCalFilePath().
// The ".xml" after the filename is still implied, as is the case with
// CalibrateFixture().
// Possibly not re-entrant, due to use of putenv().
TMResultM UTL_DIGITALDIAG::DcvCalibrateFixture(const PinML& Pins,
		const std::string &PathName, const std::string &FileName, const bool LoadFromFile)
{
	unsigned const MAXPATHLEN=1024;  // No longer a GNU / Linux official constant
	static char const *oldCalfilesDir = getenv("CALFILES");
	static char newCalfilesDir[MAXPATHLEN];
	snprintf(newCalfilesDir, MAXPATHLEN, "CALFILES=%s", PathName.c_str());

	putenv(newCalfilesDir);
	TMResultM res = CalibrateFixture(Pins, StringS(FileName.c_str()), LoadFromFile) ;
	if (oldCalfilesDir != NULL) {
		snprintf(newCalfilesDir, MAXPATHLEN, "CALFILES=%s", oldCalfilesDir);
		putenv(newCalfilesDir);
	}
	return res;
}
