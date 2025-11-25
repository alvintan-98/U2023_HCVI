/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "tailor/support/TailorDriver.h"
#include "tailor/support/TailorProperties.h" 
#include "testerbus/manager/TesterBusIf.h"

#include "../adriver/include/Viper.h"
#include "../adriver/include/ViperDiag.h"


using namespace LTXC;
using namespace Tailor;

//class VIPER_GDT_Instrument;
//extern	class VIPER_GDT_Instrument *viperGDTInstrument;
//extern	VIPER_GDT_Instrument *GetViperGDTInstrument( int hwType );

namespace {
	unsigned const 		MAX_RESOURCES_PER_BOARD_VIPER 	= 2;
	char const *const 	UTL_TAILOR_HWTYPE_VIPER 		= "VIPER";
	char const 			DRIVER_NAME[] 					= "viper_tailor"; // VIPER = System Module (Tophat)

	Tailor::TAILOR_DRIVER *driverInstance = NULL;

	// boardInfo.HardwareType is filled in TAILOR_DRIVER::Initialize
	Tailor::UTL_RESOURCE_BOARD_INFO_LIST boardInfos{UTL_RESOURCE_BOARD_INFO("PHX_RF32_ADAPTER", "979-1382"),
	                                                UTL_RESOURCE_BOARD_INFO("PHX_VIPER", 		"969-1665")};
}

class	VIPER_DRIVER : public TAILOR_DRIVER
{
	public:
		// constructor creates single object
		// and register the resource descriptor rsrcDesc if it's not null
		// boardInfo.HardwareType is filled in Initialize
		VIPER_DRIVER(char const *driverName, char const *typeName, 
		UTL_RESOURCE_BOARD_INFO_LIST &bdInfos, UTL_RESOURCE_DESCRIPTOR *const resDesc)
				: TAILOR_DRIVER( driverName, typeName, bdInfos, resDesc ),
					hwType(UTL_INVALID_HARDWARE_TYPE), hwTypeName(typeName), rsrcDesc(resDesc), boardInfos(bdInfos), propMgr(0)
		{
			// Register all supported hardware types:
			hwType 	= RegisterHardwareType(typeName);
			propMgr = GetPropertyManager();

		}
#if 0
		virtual ~VIPER_DRIVER()
		{
			if (rsrcDesc)
			{
				delete rsrcDesc;
			}
		}
#endif

		// create and register resource and properties
		void Initialize(UTL_DRIVER_MODE driver_mode);

		void ProcessEvent(UTL_DRIVER_EVENT event);

		// Informs driver manager if there are any TUXEDO boards (if so, keeps driver loaded)
		void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);

		int GetHardwareType() { return hwType; }

	private:
		int 							 hwType;
		char const *const 			 hwTypeName;
		UTL_RESOURCE_DESCRIPTOR *const rsrcDesc;
		UTL_RESOURCE_BOARD_INFO_LIST 	 &boardInfos;
		UTL_PROPERTY_MANAGER 			 *propMgr;

};


void VIPER_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
	OkayToUnload = true;
	// determine tester type
	// must be done only after board inventory in UTLDriverManager::bootTP()
	std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
	// no tester type found (when no or not listed in unison_config) or not supported here
	if (!testerType.empty())
	{
		for (UTL_RESOURCE_BOARD_INFO_LIST::iterator itr(boardInfos.begin()), iEnd(boardInfos.end()); itr != iEnd; ++itr)
		{
			UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, itr->BoardName.c_str());
			if ( ! OkayToUnload )
			{
				break;				//	found a keeper
			}
		}
	}
}

void VIPER_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
	// Determine tester type.
	// This must be done only after board inventory in UTLDriverManager::bootTP()
	std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
	if (testerType.empty() || testerType.compare("PHX"))
	{
		return; // no tester type found (when no user_config)
	}

	if (UTL_DRIVER_MODE_RUNTIME == mode && rsrcDesc) 
	{
		// Register the resource descriptor:
		for (UTL_RESOURCE_BOARD_INFO_LIST::iterator itr(boardInfos.begin()), iEnd(boardInfos.end()); itr != iEnd; ++itr) 
		{
			UTL_RESOURCE_BOARD_INFO &boardInfo(*itr);
			boardInfo.HardwareType = hwType;
			rsrcDesc->AddHardwareType(hwType, boardInfo);
		}
		rsrcDesc->SetPrefix(hwTypeName);
		RegisterResource(rsrcDesc);
	}

	// Register properties here.
	// calbus
	RegisterProperty(new UTL_TAILOR_PR_ABUS_CONNECT_QUERY(propMgr));
	RegisterProperty(new UTL_TAILOR_PR_ABUS_CONNECT_SETUP(propMgr));

	//	register the GDT instrument for the hardware type
	//	viperGDTInstrument = GetViperGDTInstrument( hwType );
	//	RegisterGDTInstrument( (UTL_GDT_INSTRUMENT *)viperGDTInstrument );

	// initialize cal object
	//VIPERDIAG.GetCalObject();
}

void VIPER_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
	switch (event) 
	{
		case UTL_DRIVER_EVENT_POWER_CYCLED:
		case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
		case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
			//VIPER.Initialize();
			break;
		case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
		case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
		case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
		case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
		case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
		default:
			break;
	}
}
// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_viper_tailor_driver_instance()
{
	if ( ! driverInstance) 
	{
		UTL_RESOURCE_DESCRIPTOR *rsrc(new UTL_RESOURCE_DESCRIPTOR(UTL_TAILOR_HWTYPE_VIPER, MAX_RESOURCES_PER_BOARD_VIPER, 1, 1, EVc_RFPin, PINTYPE_RF_PIN));

		// driver name is the unique driver directory name
		driverInstance = new VIPER_DRIVER(DRIVER_NAME, UTL_TAILOR_HWTYPE_VIPER, boardInfos, rsrc);
	}
	return driverInstance;
}

