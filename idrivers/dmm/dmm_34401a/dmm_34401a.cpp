//-----------------------------------------------------------------------------
//
// dmm_34401a.cpp
//
//-----------------------------------------------------------------------------
// 06-06-2013 dshahnaz
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "dmm_34401a.h"
#include "support_lib/dmm_support/propertiesScpi.h"
#include "config/rack_hp34401/DMMGlobals.h"
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"
#include <iostream>

using namespace LTXC;

namespace {
	UTL_DRIVER *driverInstance = NULL;
	UTL_PROPERTY_MANAGER *propMgr = NULL;
	char const DRIVER_NAME[] = "dmm_34401a";

	const unsigned int MAX_RESOURCES_PER_IMA = 1;   // one per IMA

	// properties
	// These are the properties to be used in the setup_structures.
	// If its a enumeration type then AddConstraint will be used instead of
	// getconstraints (UTL_PROPERTY_ENUM_PM1D).

	// If the property constraints are not a function of the setup (e.g. range)
	// the UTL_PROPERTY_CONSTANT_CONSTRAINTS bit should be used in the property
	// description and the new type of GetConstraints method should be
	// implemented. In this scenario the base class Validate functions for
	// HW types and pins will pick up the constraints and don't need to be
	// implemented in this class.
	// UTL_PROPERTY_CONSTANT_CONSTRAINTS is default now you specify when there are not constant constraints

#if 0
	class DMM_34401A_GDT_Instrument: public SYSTEM_DMM_GDT_Instrument
	{
		public:
			DMM_34401A_GDT_Instrument(int hwType) : SYSTEM_DMM_GDT_Instrument(hwType) {}

			void InitializeSpecific();
	};
#endif
//-----------------------------------------------------------------------------
//	GDT CLASS
//-----------------------------------------------------------------------------
	class DMM34401A_GDT_Instrument: public DMM_GDT_Instrument
	{
		public:
			DMM34401A_GDT_Instrument(int hwType, DMM_PR_INITIALIZE_DMMSCPI* dmmInitializeTmp) : DMM_GDT_Instrument(hwType),  dmmInitialize(dmmInitializeTmp){}
			~DMM34401A_GDT_Instrument() {}
    
			virtual void InitializeSpecific();
    
		private:
			DMM_PR_INITIALIZE_DMMSCPI* dmmInitialize;
	};
  
} //namespace

int DMM_34401A_DRIVER::hwType = UTL_INVALID_HARDWARE_TYPE;

//-----------------------------------------------------------------------------
// DMM_34401A_DRIVER CLASS
//-----------------------------------------------------------------------------
DMM_34401A_DRIVER::DMM_34401A_DRIVER() : UTL_DRIVER(DRIVER_NAME, "dmm", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
	hwType = RegisterHardwareType(UTL_DMM_HWTYPE_DMM34401A);
	Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile()) << 34401
		<< " DMM_34401A_DRIVER::DMM_34401A_DRIVER() hwType "
		<< UTL_DMM_HWTYPE_DMM34401A << " = " << hwType << std::endl;
}

DMM_34401A_DRIVER::~DMM_34401A_DRIVER() 
{
}

void DMM_34401A_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
	// determine tester type
	// must be done only after board inventory in UTLDriverManager::bootTP()
	std::string const &testerType(Core::TesterBusIf().getSystemTypeName());
	if (testerType.empty())
		return; // no tester type found (when no user_config)

	// DMM34401A resources
  if (GetResourceManager()->GetResourceType(UTL_DMM_HWTYPE_DMM34401A) != -1)
    // already registered, do special registration
    RegisterResource(UTL_DMM_HWTYPE_DMM34401A);
  else { // not yet registered, do creation and initial registration
    UTL_RESOURCE_ANALOG_DESCRIPTOR *rsrc = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_DMM_HWTYPE_DMM34401A, MAX_RESOURCES_PER_BOARD_DMM, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN);
    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.HardwareType = hwType;
    boardInfo.BoardName    = BOARD_NAME_DMM34401A;
    boardInfo.PartNumber   = "610-0042";
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;
    rsrc->SetPrefix(UTL_DMM_PIN_NAME_PREFIX);
    rsrc->AddHardwareType(hwType, boardInfo);
    RegisterResource(rsrc);
  }
	
	InitializeProperties();
}

void DMM_34401A_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  // no tester type found (when no or not listed in unison_config) or not supported here
  if ( !testerType.empty())
  {
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_DMM34401A);
}
  Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile()) << 34401
    << " DMM_34401A_DRIVER::SetBoardIDs() OkayToUnload="
    << ( OkayToUnload ? "true" : "false" ) << std::endl;
}

extern "C" UTL_DRIVER *get_dmm_34401a_driver_instance()
{
	if (!driverInstance) {
		driverInstance = new DMM_34401A_DRIVER();
		propMgr = driverInstance->GetPropertyManager();
	}
	return driverInstance;
}

void DMM_34401A_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
	switch (driver_event) {
	case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
		// Initialize all property caches to match the hardware, after program
		// load has finished.
		for (int idx = GetPropertiesNum(); --idx >= 0; ) {
			if (GetProperty(idx)) {
				GetProperty(idx)->InitializeCache();
			}
		}
		break;
	case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
		// needed to make the HUT pass.
		//GetProperty(DMM_PR_MEASURE_MODE)->InitializeCache();
		break;
	case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
	case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
	case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
	case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
	case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
	case UTL_DRIVER_EVENT_POWER_CYCLED:
	default:
		break;
	}
}

//-----------------------------------------------------------------------------
// GDT
//-----------------------------------------------------------------------------
void DMM34401A_GDT_Instrument::InitializeSpecific()
{
	// register the GDT panel for the hardware type
	RegisterPanel("dmm_34401a", DMM_GDT_PANEL, new UTL_GDT_PANEL("GDT_34401A_Link", "dmm_34401A.xml", "dmm_34401a", GetHardwareType()));

	// register the all possible enum values for this physical GDT instrument
	LoadEnum(DMM_GDT_PR_DMM_MEASURE_MODE, 0, "DMM_MODE_MEASURE_V", DMM_MODE_MEASURE_V);
	LoadEnum(DMM_GDT_PR_DMM_MEASURE_MODE, 1, "DMM_MODE_MEASURE_I", DMM_MODE_MEASURE_I);
	LoadEnum(DMM_GDT_PR_DMM_MEASURE_MODE, 2, "DMM_MODE_MEASURE_R2W", DMM_MODE_MEASURE_R2W);
	LoadEnum(DMM_GDT_PR_DMM_MEASURE_MODE, 3, "DMM_MODE_MEASURE_R4W", DMM_MODE_MEASURE_R4W);
	LoadEnum(DMM_GDT_PR_DMM_MEASURE_MODE, 4, "DMM_DISCONNECTED", DMM_DISCONNECTED);

	// Call the DMM Initialize property once per pin (per DMM).  This is
	// necessary to open the I/O port before DMM_GDT_Instrument::GetProperties
	// starts reading / writing to it.
	// Since no pin list is passed in to InitializeSpecific(), synthesize one
	// from string names.
  std::string dmmNames[] = { "Slot208_DMM_1", "Slot210_DMM_1", "Slot212_DMM_1" };
	const unsigned numDmmNames = sizeof(dmmNames) / sizeof(dmmNames[0]);

	for (unsigned i=0; i < numDmmNames; ++i) {
		LTXC::Core::Resource resourceGroup(dmmNames[i]);
		if (! resourceGroup.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
			// If the resource group is null (empty), the pin name corresponds to a
			// non-existent (uninstalled) pin.  Initialize all installed DMM pins,
			// and silently ignore non-installed pins.
			PinML dmmPin(dmmNames[i].c_str());
			dmmInitialize->Write(UTL_GetInternalPinML(dmmPin), 0);
		}
	}  // for i
}

void DMM_34401A_DRIVER::InitializeProperties()
{
	propMgr = GetPropertyManager();

	// std::cout <<"**&*&*&****  DMM_34401A_DRIVER::InitializeProperties    **&*&*&****  *****"<<std::endl;
	// Apps properties are listed in the same order they appear in the generic
	// driver.  The property manager doesn't require this; it's to make code
	// inspection easier.
	DMM_PR_STRING_DMMSCPI* dmmString   = new DMM_PR_STRING_DMMSCPI(DMM_PR_STRING, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_LOCAL_SS), MAX_RESOURCES_PER_IMA);
	DMM_PR_READ_MEASURE_DMMSCPI*  dmmReadMeasure =  new DMM_PR_READ_MEASURE_DMMSCPI(DMM_PR_READ_MEASURE, UTL_PROPERTY_READ_ONLY,MAX_RESOURCES_PER_IMA, propMgr, dmmString);
	RegisterProperty(dmmReadMeasure);
	DMM_PR_MEASURE_RESOLUTION_DMMSCPI* dmmMeasureResolution = new DMM_PR_MEASURE_RESOLUTION_DMMSCPI(DMM_PR_MEASURE_RESOLUTION,UTL_PROPERTY_CACHE_ONLY,MAX_RESOURCES_PER_IMA);
	RegisterProperty(dmmMeasureResolution);
	DMM_PR_MEASURE_MODE_DMMSCPI* dmmMeasureMode = new DMM_PR_MEASURE_MODE_DMMSCPI(DMM_PR_MEASURE_MODE, UTL_PROPERTY_CACHE_ONLY, MAX_RESOURCES_PER_IMA);
	RegisterProperty(dmmMeasureMode);
	DMM_PR_MEASURE_RANGE_DMMSCPI*      dmmMeasureRange = new DMM_PR_MEASURE_RANGE_DMMSCPI(DMM_PR_MEASURE_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),propMgr, dmmMeasureMode, dmmString, MAX_RESOURCES_PER_IMA);
	RegisterProperty(dmmMeasureRange);
	DMM_PR_MEASURE_FREQUENCY_DMMSCPI* dmmMeasureFrequency = new DMM_PR_MEASURE_FREQUENCY_DMMSCPI(DMM_PR_MEASURE_FREQUENCY, UTL_PROPERTY_CACHE_ONLY, MAX_RESOURCES_PER_IMA);
	RegisterProperty(dmmMeasureFrequency);
	DMM_PR_MEASURE_SETUP_DMMSCPI* dmmMeasureSetup =  new DMM_PR_MEASURE_SETUP_DMMSCPI(DMM_PR_MEASURE_SETUP, UTL_PROPERTY_WRITE_ONLY, propMgr, dmmString, dmmMeasureRange, dmmMeasureResolution);
	RegisterProperty(dmmMeasureSetup); 
	DMM_PR_MEASURE_LEVEL_DMMSCPI* dmmMeasureLevel = new DMM_PR_MEASURE_LEVEL_DMMSCPI(DMM_PR_MEASURE_LEVEL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), MAX_RESOURCES_PER_IMA);
	RegisterProperty(dmmMeasureLevel); 
	DMM_PR_MEASURE_SAMPLES_DMMSCPI* dmmMeasureSamples = new DMM_PR_MEASURE_SAMPLES_DMMSCPI(DMM_PR_MEASURE_SAMPLES, UTL_PROPERTY_CACHE_ONLY, MAX_RESOURCES_PER_IMA);
	RegisterProperty(dmmMeasureSamples);
	DMM_PR_CONNECT_STATE_DMMSCPI* dmmConnectState = new DMM_PR_CONNECT_STATE_DMMSCPI(DMM_PR_CONNECT_STATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_CACHE_ONLY), MAX_RESOURCES_PER_IMA);
	RegisterProperty(dmmConnectState);
  
	DMM_PR_NPLC_DMMSCPI*	dmmNplc = new DMM_PR_NPLC_DMMSCPI(DMM_PR_NPLC, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), dmmString);
 
	DMM_PR_INITIALIZE_DMMSCPI* dmmInitialize = new DMM_PR_INITIALIZE_DMMSCPI(DMM_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), dmmNplc, dmmMeasureSamples, dmmString);
	RegisterProperty(dmmInitialize);
		
  DMM_PR_INPUT_IMPEDANCE_DMMSCPI* dmmInputImpedance = new DMM_PR_INPUT_IMPEDANCE_DMMSCPI(DMM_PR_INPUT_IMPEDANCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), dmmString, MAX_RESOURCES_PER_IMA);
  RegisterProperty(dmmInputImpedance);

	// Diag-specific properties are listed in the same order they appear in the
	// generic driver.  The property manager doesn't require this; it's to make
	// code inspection easier.
	if (UTL_DRIVER_MANAGER::IsUDSProgram()) {
    
		DMM_PR_MEASURE_RATE_DMMSCPI* dmmMeasureRate = new DMM_PR_MEASURE_RATE_DMMSCPI(DMM_PR_MEASURE_RATE, UTL_PROPERTY_CACHE_ONLY, MAX_RESOURCES_PER_IMA);
		RegisterProperty(dmmMeasureRate);
		DMM_PR_STATISTICS_DMMSCPI* dmmStatistics = new DMM_PR_STATISTICS_DMMSCPI(DMM_PR_STATISTICS, UTL_PROPERTY_READ_ONLY);
		RegisterProperty(dmmStatistics);
		DMM_PR_AUTO_ZERO_DMMSCPI* dmmAutoZero = new DMM_PR_AUTO_ZERO_DMMSCPI(DMM_PR_AUTO_ZERO, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ), dmmString, MAX_RESOURCES_PER_IMA);
		RegisterProperty(dmmAutoZero);  // DMM_PR_AUTO_ZERO_DMMSCPI();
		DMM_PR_REAR_DMMSCPI* dmmRear = new DMM_PR_REAR_DMMSCPI(DMM_PR_REAR, UTL_PROPERTY_READ_ONLY, dmmString, MAX_RESOURCES_PER_IMA);
		RegisterProperty(dmmRear);
		DMM_PR_DISPLAY_DMMSCPI* dmmDisplay = new DMM_PR_DISPLAY_DMMSCPI(DMM_PR_DISPLAY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), dmmString);
		RegisterProperty(dmmDisplay);
		DMM_PR_FRONT_PANEL_DMMSCPI* dmmFrontPanel = new DMM_PR_FRONT_PANEL_DMMSCPI(DMM_PR_FRONT_PANEL, UTL_PROPERTY_WRITE_ONLY, MAX_RESOURCES_PER_IMA);
		RegisterProperty(dmmFrontPanel);
		RegisterProperty(dmmString);   // DMM_PR_STRING_DMMSCPI
		RegisterProperty(dmmNplc);     // DMM_PR_NPLC_DMMSCPI
		DMM_PR_SERIAL_DMMSCPI* dmmSerial = new DMM_PR_SERIAL_DMMSCPI(DMM_PR_SERIAL_NUM, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), MAX_RESOURCES_PER_IMA);
		RegisterProperty(dmmSerial);
		DMM_PR_CONFIG_DMMSCPI* dmmConfig = new DMM_PR_CONFIG_DMMSCPI(DMM_PR_CONFIG, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), dmmString);
		RegisterProperty(dmmConfig);
		DMM_PR_TIMEOUT_DMMSCPI* dmmTimeout = new DMM_PR_TIMEOUT_DMMSCPI(DMM_PR_TIMEOUT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), dmmString, MAX_RESOURCES_PER_IMA);
		RegisterProperty(dmmTimeout);

	}

	RegisterGDTInstrument(new DMM34401A_GDT_Instrument(hwType, dmmInitialize));
}
