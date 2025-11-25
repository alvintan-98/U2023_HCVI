//-----------------------------------------------------------------------------
//
// dmm_3458a.cpp
//
//-----------------------------------------------------------------------------
// 06-06-2013 dshahnaz
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "dmm_3458a.h"
#include "config/rack_hp34401/DMMGlobals.h"
#include "properties.h"
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"
#include <iostream>

using namespace LTXC;

namespace {
	UTL_DRIVER *driverInstance = NULL;
	UTL_PROPERTY_MANAGER *propMgr = NULL;
	char const DRIVER_NAME[] = "dmm_3458a";

#if 0
	class DMM_3458A_GDT_Instrument: public SYSTEM_DMM_GDT_Instrument
	{
		public:
			DMM_3458A_GDT_Instrument(int hwType) : SYSTEM_DMM_GDT_Instrument(hwType) {}

			void InitializeSpecific();
	};
#endif
}

int DMM_3458A_DRIVER::hwType = UTL_INVALID_HARDWARE_TYPE;

//-----------------------------------------------------------------------------
// DMM_3458A_DRIVER CLASS
//-----------------------------------------------------------------------------
DMM_3458A_DRIVER::DMM_3458A_DRIVER() : UTL_DRIVER(DRIVER_NAME, "dmm", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
	hwType = RegisterHardwareType(UTL_DMM_HWTYPE_DMM3458A);
	Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile()) << 3458
		<< " DMM_3458A_DRIVER::DMM_3458A_DRIVER() hwType "
		<< UTL_DMM_HWTYPE_DMM3458A << " = " << hwType << std::endl;
}

DMM_3458A_DRIVER::~DMM_3458A_DRIVER() 
{
}

void DMM_3458A_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
	// determine tester type
	// must be done only after board inventory in UTLDriverManager::bootTP()
	std::string const &testerType(Core::TesterBusIf().getSystemTypeName());
	if (testerType.empty())
		return; // no tester type found (when no user_config)

	// DMM3458A resources
  if (GetResourceManager()->GetResourceType(UTL_DMM_HWTYPE_DMM3458A) != -1)
    // already registered, do special registration
    RegisterResource(UTL_DMM_HWTYPE_DMM3458A);
  else { // not yet registered, do creation and initial registration
    UTL_RESOURCE_ANALOG_DESCRIPTOR *rsrc = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_DMM_HWTYPE_DMM3458A, MAX_RESOURCES_PER_BOARD_DMM, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN);
    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.HardwareType = hwType;
    boardInfo.BoardName    = BOARD_NAME_DMM3458A;
    boardInfo.PartNumber   = "874-5193";
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;
    rsrc->SetPrefix(UTL_DMM_PIN_NAME_PREFIX);
    rsrc->AddHardwareType(hwType, boardInfo);

    boardInfo.PartNumber   = "874-9851";
    rsrc->AddHardwareType(hwType, boardInfo);

    RegisterResource(rsrc);
  }

	InitializeProperties();
}

void DMM_3458A_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  // no tester type found (when no or not listed in unison_config) or not supported here
  if ( !testerType.empty())
  {
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_DMM3458A);
  }
  Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile()) << 3458
    << " DMM_3458A_DRIVER::SetBoardIDs() OkayToUnload="
  	<< ( OkayToUnload ? "true" : "false" ) << std::endl;
}

extern "C" UTL_DRIVER *get_dmm_3458a_driver_instance()
{
	if (!driverInstance) {
		driverInstance = new DMM_3458A_DRIVER();
		propMgr = driverInstance->GetPropertyManager();
	}
	return driverInstance;
}

void DMM_3458A_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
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

