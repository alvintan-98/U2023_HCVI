///////////////////////////////////////////////////////
//
//      SYS APPS DRIVER
//
///////////////////////////////////////////////////////

#include "RunTimeData.hxx"
#include "UnisonDriver.h"

// lc-comp/core/testerbus
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"      // Core::Resource::Instrument
#include "cosmlib/file/FileUtil.h"

#include "include/strlib_subs.h"
#include "Gpib/Gpib.h"
#include "target_name.h"
#include "dev/UTLConnectionManager.h"
#include "dev/UTL_ModelSupport.h"
#include "UTL_Tracer.h"
#include "UTLWaitTimeCollector.h"

#include "mtplib/mtp_client.hxx"

#include "inventory/inv_chan_set.h"

#include "externalbus/BusInfo.h"
#include "externalbus/ExternalBusInterface.h"
#include "externalbus/ExternalInstrument.h"
#include "externalbus/InstrumentIdQuery.h"
#include "externalbus/drivers/usbGpib/PrologixBusAccess.h"
#include "externalbus/drivers/usbGpib/PrologixDataAccess.h"
#include "externalbus/drivers/ni_gpib/GPIBBusAccess.h"
#include "externalbus/drivers/ni_gpib/GPIBDataAccess.h"
#include "UTL_ModelInterface.h"

using namespace std;

extern    CHAN_SET *get_IU_chan_set (const char *iu_name);

const   char *SYSTEM_VERSION    =   BUILD_ID;

namespace UTL {
  UTL_SYSTEM SYS; // useless since all methods are static be still define for completeness
}

//-------------------------------------------------------------------------------------------------
// Start of System API
//-------------------------------------------------------------------------------------------------


void UTL_SYSTEM::EnableDUTPower(const PinML& Pins)
{
    IDRIVER_TRACE();
       if (UTL_ValidateInstanceContext(OwnershipResource::SDUPower) == false)
        UTL_GenInstanceContextError ("SYS.EnableDUTPower",  OwnershipResource::SDUPower);
       
	SYSPowerStateM1D status(Pins.GetNumPins(), SYS_POWER_ON);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_POWER, Pins, status);
}

void UTL_SYSTEM::DisableDUTPower(const PinML& Pins)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext (OwnershipResource::SDUPower) == false)
        UTL_GenInstanceContextError("SYS.DisableDUTPower",  OwnershipResource::SDUPower);
    
	SYSPowerStateM1D status(Pins.GetNumPins(), SYS_POWER_OFF);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_POWER, Pins, status);
}

SYSPowerStateM1D UTL_SYSTEM::ReadDUTPowerStatus(const PinML& Pins)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext (OwnershipResource::SDUPower) == false)
        UTL_GenInstanceContextError("SYS.ReadDUTPowerStatus",  OwnershipResource::SDUPower);
    
	SYSPowerStateM1D result(Pins.GetNumPins());
	SYSPowerStateM1D sim_value(UTL_VOID);
	SystemPropertyManager->ReadProperty(SYSTEM_PR_POWER, Pins, result, sim_value);
	return result;
}

BoolS UTL_SYSTEM::TesterSimulated()
{
	IDRIVER_TRACE();
	BoolS result = SystemPropertyManager->GetSimulation();
	return (result);
}

BoolS UTL_SYSTEM::TestHeadPowered()
{
	IDRIVER_TRACE();
	BoolS result(false);
	SystemPropertyManager->GetProperty(SYSTEM_PR_HEAD_POWER, result);
	return (result);
}

BoolS UTL_SYSTEM::DUTBoardPresent()
{
	IDRIVER_TRACE();
	BoolS result(false);
	SystemPropertyManager->GetProperty(SYSTEM_PR_DB_PRESENT, result);
	return (result);
}

BoolS UTL_SYSTEM::DUTBoardPowered()
{
	IDRIVER_TRACE();
	BoolS result(false);
	SystemPropertyManager->GetProperty(SYSTEM_PR_DB_POWER, result);
	return (result);
}

BoardInfoStruct UTL_SYSTEM::ReadDUTBoardInfo(const DUTBoardIDPromS& IDProm)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::EEPROM) == false)
        UTL_GenInstanceContextError("SYS.ReadDUTBoardInfo", OwnershipResource::EEPROM);

	BoardInfoStruct boardInfo;
	SystemPropertyManager->WriteProperty(SYSTEM_PR_DB_IDPROM, IDProm);
	SystemPropertyManager->GetProperty(SYSTEM_PR_DB_PREFIX, boardInfo.Prefix);
	SystemPropertyManager->GetProperty(SYSTEM_PR_DB_PART_NUMBER, boardInfo.PartNumber);
	SystemPropertyManager->GetProperty(SYSTEM_PR_DB_VARIATION, boardInfo.Variation);
	SystemPropertyManager->GetProperty(SYSTEM_PR_DB_REVISION, boardInfo.Revision);
	SystemPropertyManager->GetProperty(SYSTEM_PR_DB_SERIAL_NUMBER, boardInfo.SerialNumber);
	SystemPropertyManager->GetProperty(SYSTEM_PR_DB_DATE, boardInfo.Date);
	return boardInfo;

}

void UTL_SYSTEM::ReadDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, UnsignedS& Data, const UnsignedS& SimulatedData)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::EEPROM) == false)
        UTL_GenInstanceContextError("SYS.ReadDUTBoardInfo", OwnershipResource::EEPROM);

	const UnsignedS count(1);
	const SYSTEM_DUT_BOARD_DATA_STRUCT boardData(SYSTEM_DUT_READ_TASK, IDProm, Address, count);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_DB_EEPROM_SETUP, boardData);
	UnsignedS1D result(1);
	UnsignedS1D simulatedS1D(1,SimulatedData);
	SystemPropertyManager->ReadProperty(SYSTEM_PR_DB_READ_EEPROM, result, simulatedS1D);
	Data = result[0];
}

void UTL_SYSTEM::ReadDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, const UnsignedS& Count, UnsignedS1D& Data, const UnsignedS1D& SimulatedData)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::EEPROM) == false)
        UTL_GenInstanceContextError("SYS.ReadDUTBoardInfo", OwnershipResource::EEPROM);

	const SYSTEM_DUT_BOARD_DATA_STRUCT boardData(SYSTEM_DUT_READ_TASK, IDProm, Address, Count);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_DB_EEPROM_SETUP, boardData);
	UnsignedS1D result((int)unsigned(Count));
	SystemPropertyManager->ReadProperty(SYSTEM_PR_DB_READ_EEPROM, result, SimulatedData);
	Data = result;
}

void UTL_SYSTEM::WriteDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, const UnsignedS& Data)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext (OwnershipResource::EEPROM) == false)
        UTL_GenInstanceContextError("SYS.WriteDUTBoardInfo", OwnershipResource::EEPROM);

	const UnsignedS1D dataS1D(1, Data);
	const SYSTEM_DUT_BOARD_DATA_STRUCT boardData(SYSTEM_DUT_WRITE_TASK, IDProm, Address, dataS1D);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_DB_EEPROM_SETUP, boardData);
}

void UTL_SYSTEM::WriteDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, const UnsignedS1D& Data)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext (OwnershipResource::EEPROM) == false)
        UTL_GenInstanceContextError("SYS.WriteDUTBoardInfo", OwnershipResource::EEPROM);

	const SYSTEM_DUT_BOARD_DATA_STRUCT boardData(SYSTEM_DUT_WRITE_TASK, IDProm, Address, Data);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_DB_EEPROM_SETUP, boardData);
}

BoardInfoStruct UTL_SYSTEM::TesterBoardInfo(const TesterCrateS& Crate, const IntS& Slot, BoolS& SlotValid)
{
	IDRIVER_TRACE();

	SlotValid = false;

	std::string PartName	("");
	std::string PartNum		("");
	std::string PartPrefix	("");
	std::string PartNumber	("");
	std::string Variation	("");
	std::string Revision	("");
	std::string SerialNumber("");
	std::string Date        ("");

	BoardInfoStruct boardInfo;

	using namespace LTXC; 
	using namespace Core; 

	TesterBusIf testerBusIf;
	testerBusIf.busDetect();
	std::string const 											&systemType		( testerBusIf.getSystemConfiguratorName() );
	TesterBus::InstrumentTable 						&instTable  	( TesterBus::InstrumentTable::getInstrumentTable() );
	TesterBus::UserSystemTranslator const 			&rackTranslator	( testerBusIf.getUserSystemTranslator( "RACK" ) );
	TesterBus::UserSystemTranslator const			&thTranslator 	( testerBusIf.getUserSystemTranslator( systemType ) );
	TesterBus::InstrumentTable::InstrBaseList const &instruments	( instTable.getInstruments() );

	Cosmos::BitMask const &rackSlots( instTable.getLabeledSlots( "RACK" ) ); // available only after testerBusIf.initBus()
	int const rackArraySize( rackSlots.numBits() );

	Cosmos::BitMask const &thSlots(instTable.getLabeledSlots( systemType ));
	int const thArraySize( thSlots.numBits() );
#if 0
	printf( "    Num slots : %d  : system type %s\n", thArraySize, systemType.c_str() );
#endif
	Cosmos::BitMask 				const 	&dispSlots  = ( RACK_CRATE == Crate ) ? rackSlots : thSlots;
	TesterBus::UserSystemTranslator const	&translator = ( RACK_CRATE == Crate ) ? rackTranslator : thTranslator;
	for (TesterBus::InstrumentTable::InstrBaseList::const_iterator slItr(instruments.begin()), iEnd(instruments.end()); slItr != iEnd; ++slItr) 
	{
		InstrumentBase const *const instBase(*slItr);
		int 						slotTB(instBase->getSlotId());
		short 						slotUTL(translator.system2userSlot(slotTB));
#if 0
		printf( "    Checking slot : %d  vs Slot %d\n", slotTB, (int)Slot );
#endif
		if ( slotUTL == Slot )
		{
			char	*endPtr;

			InstrumentId const &instID( (instTable.getInstrument( slotTB ))->getId() );
			PartNum 	  		= instID.partNum();
			if ( (PartNum.length() > 4) && ('-' == PartNum.at(3)) )
			{
				PartPrefix = PartNum.substr( 0, 3 );
				PartNumber = PartNum.substr( 4, 4 );
				int	prefix 	 		 = strtoul( PartPrefix.c_str(), &endPtr, 10 );
				int	partNum 		 = strtoul( PartNumber.c_str(), &endPtr, 10 );
				boardInfo.Prefix 	 = prefix;
				boardInfo.PartNumber = partNum;
			}
			int	variation 			= strtoul( instID.variationId().c_str(), &endPtr, 10 );
			Revision 	  			= instID.revisionId ();
			SerialNumber  			= instID.serialNum  ();
			PartName				= instID.partName();

			boardInfo.Variation 	= variation;
			boardInfo.Revision 		= StringS( Revision.c_str() );
			boardInfo.SerialNumber 	= StringS( SerialNumber.c_str() );
			boardInfo.PartName 		= StringS( PartName.c_str() );

			SlotValid = true;
#if 0
			cout << "\t       Slot Number      : " << Slot     	   << endl;
			cout << "\t            Prefix      : " << PartPrefix   << endl;
			cout << "\t            Part number : " << PartNumber   << endl;
			cout << "\t            Variation   : " << Variation    << endl;
			cout << "\t            Revision    : " << Revision     << endl;
			cout << "\t            PartName    : " << PartName     << endl;
			cout << "\t            SlotValid   : " << SlotValid    << endl;
#endif
			break;				//	found the slot so we are out of here 
		}
	}

	return boardInfo;

}

StringS1D UTL_SYSTEM::GetHardwareType(const IntS& Slot, BoolS& SlotValid)
{
	IDRIVER_TRACE();

	SlotValid = false;
	StringS1D 				hardwareInfo;
    UTL_RESOURCE_MANAGER 	*pRM 			 = UTL_RESOURCE_MANAGER::instance();
	int						numResourceTypes = pRM->GetDescriptorNum(); 
	int						numHwTypesFound  = 0;


	//	only installed resource will ever show up in this list - SlotChannel strategy
	//
	for ( int idx = 0; idx < numResourceTypes; idx++ )
	{
		UTL_RESOURCE_DESCRIPTOR	*pRD = pRM->GetDescriptorByIndex( idx );
		int	numInstances = pRD->GetResourceNum() ;
		char const *resourceTypeName(pRD->GetResourceTypeName());
#if 0
		printf( "\n\t   ############ Checking resource type %4d : type name = %-20s  : %4d instances  :: first resource %4d : offset %d\n", 
				idx, resourceTypeName, pRD->GetResourceNum(), pRD->GetFirstResource(), pRD->GetChannelOffset() );
#endif
		if (!strcmp(resourceTypeName, "GND") ||
		    !strcmp(resourceTypeName, "CBIT") ||
		    !strcmp(resourceTypeName, "GPIB"))
		{
			continue;
		}
		for ( int instance = 0, resource = pRD->GetFirstResource(); instance < numInstances; instance++, resource++ )
		{
			int		slot;
			int		channel;
			pRD->GetSlotAndChannel(resource, slot, channel);
			int		loc_slot = slot;
			if ( Slot == loc_slot )
			{
				int			hwTypeNum   = pRD->GetAssociatedHardwareTypeNum();
				int			hwTypeId	= pRM->GetHardwareType( resource );
				const char 	*hwTypeName = pRM->GetHardwareTypeName( hwTypeId );
				if (!hwTypeName)
				  continue;
#if 0
				printf( "\t        Resource %-20s instance %3d  :: resource %4d ::  found in slot %d  :: hwType %3d  Name %-20s\n", 
								resourceTypeName, instance, resource, slot, hwTypeId, hwTypeName );
				printf( "\t\t first resource %4d : instance offset %d  num instances %4d\n", 
								pRD->GetFirstResource(), pRD->GetChannelOffset(), pRD->GetResourceNum() );
#endif
				bool	dup = false;
				for ( int search = 0; search < hardwareInfo.GetSize(); search++ )
				{
					if ( hardwareInfo[ search ] == hwTypeName ) 
					{
						dup = true;
					}
				}
				if ( ! dup )
				{
					hardwareInfo.Resize( ++numHwTypesFound );
					hardwareInfo[ numHwTypesFound - 1 ] = hwTypeName;
					SlotValid = true;	//	found a board
				}

				//	we found the slot for this descriptor so on to the next descriptor with this break
				break;
			}
		}
	}

	// If not found using installed resource, look at tester bus information (Generators etc.)
	//
	if (numHwTypesFound == 0) {
		using namespace LTXC;
		using namespace Core;
		InstrumentBase const *const instBase(TesterBus::InstrumentTable::getInstrumentTable().getInstrBase(Slot));
		if (instBase != NULL) {
			hardwareInfo.Resize( ++numHwTypesFound );
			InstrumentId const &instID( instBase->getId() );
			hardwareInfo[ numHwTypesFound - 1 ] = StringS(instID.partName().c_str());
			SlotValid = true;  // found a board
		}
	}

#if 0
	cout << "\t  ############## Slot : " << Slot << "  hardware info = " << hardwareInfo << endl;
#endif

	return hardwareInfo;

}

StringS UTL_SYSTEM::GetTesterName()
{
	IDRIVER_TRACE();

	StringS result;

        result = getenv("LTX_TESTER");

        return (result);
}

StringS UTL_SYSTEM::GetTesterOS()
{
    IDRIVER_TRACE();

    StringS result(UTL_UNISON_RELEASE);

    return (result);
    }

StringS UTL_SYSTEM::GetTesterBuildNumber()
{
    IDRIVER_TRACE();

    StringS result(LTXC::Cosmos::FileUtil::getBuildNumber().c_str());

    return (result);
    }



StringS UTL_SYSTEM::GetTestHeadType()
{
	IDRIVER_TRACE();
	StringS result("");
	SystemPropertyManager->GetProperty(SYSTEM_PR_HEAD_TYPE, result);
	return (result);

}

StringS UTL_SYSTEM::GetProgramFileName()
{
	IDRIVER_TRACE();
	StringS result("");
    const char *tmp_result = EV_CURTP->GetDir();
    
    result += leafname(tmp_result);
    return (result);
}

StringS UTL_SYSTEM::GetProgramPath()
{
	IDRIVER_TRACE();
	StringS result("");
    const char *tmp_result = EV_CURTP->GetDir();
    TEXT dir_result[1024];
	memset( dir_result, 0, sizeof( dir_result ) );
    
    ltxDirname(dir_result, (TEXT *)tmp_result);
    result += (char *)dir_result;
    return (result);
}

StringS UTL_SYSTEM::GetStatementName()
{
//  IDRIVER_TRACE();  Otherwise the answer is always UTL_SYSTEM::GetStatementName

    const     UTL_Tracer::DataStruct::ContextStruct Context = UTL_Tracer::UnisonData::context();

    bool inTracedFunc = UTL_Tracer::UnisonData::InTracedFunc();
    StringS result("");
    TEXT name_result[1024];

    if (inTracedFunc)
        {
        const char * FILENAME = Context.FILE ? Context.FILE : "";
        const char * FUNCNAME = Context.FUNC ? Context.FUNC : "";
        size_t LINENO = Context.LINE;
        result = FUNCNAME;
        }
    return (result);
    }

ObjectSL UTL_SYSTEM::GetProgramContext ()
   {
   IDRIVER_TRACE();

   ObjectSL context = UTLTestProgSupport::GetProgramContext();
   return (context);
   }


IntM UTL_SYSTEM::GetSoftwareBin ()
    {
    IDRIVER_TRACE();
    IntM result(-1);

    EVO_Flow *flow = (EVO_Flow *) EV_CURTP -> GetActiveNewFlow ();
    if (flow != NULL) 
    {
        ev_SiteInfo &SelectedSites = EV_CURTP -> GetSelectedSites ();
        ev_SiteIterator Iter (&SelectedSites);
        ev_SiteNumber LastSite = SelectedSites.GetMaxSite ();

        // Update the already initialized bin array as needed...
        for (ev_SiteNumber site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ()) 
        {
            const EVO_Bin *Bin = flow -> GetBin (site);

            if (Bin != NULL) 
                result[SITE(site)] = Bin->GetSoftBinNumber(); 
        }
    }
    
    return (result);
    }

IntS UTL_SYSTEM::GetNumberOfInstances() {
    IDRIVER_TRACE();
    return UTL_DRIVER_MANAGER::GetNumberOfInstances();
}

IntS UTL_SYSTEM::GetInstanceNumber() {
    IDRIVER_TRACE();
    return UTL_DRIVER_MANAGER::GetInstanceNumber();
}

BoolS UTL_SYSTEM::ModuleIMAMode() {
    return false;
}

BoolS UTL_SYSTEM::IMAHost() {
    return false;
}

IntS UTL_SYSTEM::GetNumberOfIMAModules() {
    return 0;
}

IntS UTL_SYSTEM::GetIMAModuleNumber() {
    return 0; // should have been -1 (according to the MIMA help; however, UTL_DRIVER_MANAGER::GetIMAModuleNumber() returns 0 in non MIMA mode (thus, kept same behavior rather than change))
}

void UTL_SYSTEM::ConnectSyncRef(const PinML &Pins, const StringS &SyncRef, const SyncRefSourceTypeS& SyncRefSource)
{
	IDRIVER_TRACE();

	IntM1D line(Pins.GetNumPins(), -1);

	if (!UTL_GetSyncRefDestinationLine(SyncRef, Pins, line))
	{
		if (!UTL_GetSyncRefSourceLine(SyncRef, Pins, line))
		{
			UTL_ErrorValueList errors;
			errors.push_back(UTL_ErrorValueInfo("SyncRef", SyncRef));
			errors.push_back(UTL_ErrorValueInfo("Pins", Pins));
			errors.push_back(UTL_ErrorValueInfo("Property", SystemPropertyManager->GetPropertyName(SYSTEM_PR_SYNC_SETUP)));
			std::stringstream msg;
			msg << "Failed to find valid sync reference line for the supplied SyncRef and Pins to the SYSTEM.ConnectSyncRef() API." << std::endl
			    << "Possible common cause include, missing or invalid SyncReferenceTable context, invalid SyncRef name definition, missing one or more Pins in the SyncRef definition, invalid PinType association for the pins, running out of sync line allocation.";
			UTL_ReportError(UTL_ERR_INVALID_SETUP, msg.str().c_str(), NO_SITES, errors, __FILE__, __LINE__);
			return;
		}
	}

	SYSTEM_SYNC_SETUP_STRUCT setupStruct(SYSTEM_SYNC_CONNECT_TASK, SyncRef, line, SyncRefSource);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_SYNC_SETUP, Pins,  setupStruct);
}

void UTL_SYSTEM::DisconnectSyncRef(const PinML &Pins)
{
	IDRIVER_TRACE();
	SYSTEM_SYNC_SETUP_STRUCT setupStruct(SYSTEM_SYNC_DISCONNECT_TASK);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_SYNC_SETUP, Pins, setupStruct);
}

void UTL_SYSTEM::GenerateTrigger(const PinML &Pins)
{
	IDRIVER_TRACE();
	SystemPropertyManager->WriteProperty(SYSTEM_PR_SYNC_TRIGGER, Pins, 0);
}

BoolM1D UTL_SYSTEM::ReadTriggerState(const PinML &Pins, const BoolM1D &SimulatedData)
{
	IDRIVER_TRACE();
	BoolM1D result (Pins.GetNumPins());
	SystemPropertyManager->ReadProperty(SYSTEM_PR_SYNC_READ_TRIGGER, Pins, result, SimulatedData);
	return result;
}

void UTL_SYSTEM::ClearTrigger(const PinML &Pins)
{
	IDRIVER_TRACE();
	SystemPropertyManager->WriteProperty(SYSTEM_PR_SYNC_CLEAR_TRIGGER, Pins, 0);
}

ConnectStateM UTL_SYSTEM::GetTriggerConnectState (const PinM& Pin, const SyncRefSourceTypeS& SysTrigType)
{
    IDRIVER_TRACE();
    ConnectStateM1D stateM1D (1, CONNECT_OFF);
    ConnectStateM1D simVal(UTL_VOID);
    if (SysTrigType == SYNC_REF_SOURCE_CPU) {
    	SystemPropertyManager->ReadProperty(SYSTEM_PR_TRIGGER_STATUS_CPU, Pin, stateM1D, simVal);
    } else {
    	SystemPropertyManager->GetProperty(SYSTEM_PR_TRIGGER_STATUS_SEQUENCE, Pin, stateM1D);
    }
    return stateM1D[0];
}

ConnectStateM1D UTL_SYSTEM::GetTriggerConnectState (const PinML& Pins, const SyncRefSourceTypeS& SysTrigType)
{
    IDRIVER_TRACE();
    int numPins = Pins.GetNumPins();
    ConnectStateM1D stateM1D (numPins, CONNECT_OFF);
    ConnectStateM1D simVal(UTL_VOID);
    if (SysTrigType == SYNC_REF_SOURCE_CPU) {
    	SystemPropertyManager->ReadProperty(SYSTEM_PR_TRIGGER_STATUS_CPU, Pins, stateM1D, simVal);
    } else {
    	SystemPropertyManager->GetProperty(SYSTEM_PR_TRIGGER_STATUS_SEQUENCE, Pins, stateM1D);
    }
    return stateM1D;
}

StringS UTL_SYSTEM::GetTriggerSyncRef (const PinM& Pin, const SyncRefSourceTypeS& SysTrigType)
{
    IDRIVER_TRACE();
    StringM1D syncRefM1D (1, "");
    StringM1D simVal (UTL_VOID);
    if (SysTrigType == SYNC_REF_SOURCE_CPU) {
    	SystemPropertyManager->ReadProperty(SYSTEM_PR_TRIGGER_SYNCREF_CPU, Pin, syncRefM1D, simVal);
    } else {
    	SystemPropertyManager->GetProperty(SYSTEM_PR_TRIGGER_SYNCREF_SEQUENCE, Pin, syncRefM1D);
    }
    StringS1D syncRefS1D;
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        const SITE site(*siteItr);
        syncRefS1D = syncRefM1D[site];
        break;
    }
    return syncRefS1D[0];
}

StringS1D UTL_SYSTEM::GetTriggerSyncRef (const PinML& Pins, const SyncRefSourceTypeS& SysTrigType)
{
    IDRIVER_TRACE();
    int numPins = Pins.GetNumPins();
    StringM1D syncRefM1D (numPins, "");
    StringM1D simVal (UTL_VOID);
    if (SysTrigType == SYNC_REF_SOURCE_CPU) {
    	SystemPropertyManager->ReadProperty(SYSTEM_PR_TRIGGER_SYNCREF_CPU, Pins, syncRefM1D, simVal);
    } else {
    	SystemPropertyManager->GetProperty(SYSTEM_PR_TRIGGER_SYNCREF_SEQUENCE, Pins, syncRefM1D);
    }
    StringS1D syncRefS1D;
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        const SITE site(*siteItr);
        syncRefS1D = syncRefM1D[site];
        break;
    }
    return syncRefS1D;
}


void UTL_SYSTEM::InstallDriverCallbackHandler(void(*Handler)())
    {
    //    IDRIVER_TRACE();

    if (!(IDriverTracer::SetUserCallback(Handler)))
        {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
                        "Attempt to install a callback inside a callback function",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
        }
}

void UTL_SYSTEM::UninstallDriverCallbackHandler()
{
    //    IDRIVER_TRACE();

    if (!(IDriverTracer::SetUserCallback(NULL)))
        {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
                        "Attempt to uninstall a callback inside a callback function",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }


void UTL_SYSTEM::ConfigDUTBus (const PinM& Pin, const SYSBusConfigInfoStruct& configInfo)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DUTBus) == false)
        UTL_GenInstanceContextError("SYS.ConfigDUTBus", OwnershipResource::DUTBus);

	const PinML pins(Pin);
	SYSTEM_CONFIG_BUS_SETUP_STRUCT configBus(configInfo.ClockFrequency,
						 configInfo.SlaveID, configInfo.AddressLength,
						 SYS_SPI_CPOL0_CPHA0/*SPIMode not used*/, false/*SPIEnable not used*/);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_CONFIG_BUS_SETUP, pins, configBus);
}

//Pinless
void UTL_SYSTEM::ConfigDUTBus (const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const SYSBusConfigInfoStruct& configInfo)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DUTBus) == false)
        UTL_GenInstanceContextError("SYS.ConfigDUTBus", OwnershipResource::DUTBus);

	SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT configBus(BusType, BusInstance, configInfo.ClockFrequency,
							configInfo.SlaveID, configInfo.AddressLength,
							SYS_SPI_CPOL0_CPHA0/*SPIMode not used*/, false/*SPIEnable not used*/);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP, configBus);
}

void UTL_SYSTEM::ConfigDUTBus (const PinM& Pin, const SYSBusExtendedConfigInfoStruct& configInfo)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DUTBus) == false)
        UTL_GenInstanceContextError("SYS.ConfigDUTBus", OwnershipResource::DUTBus);

	const PinML pins(Pin);
	SYSTEM_CONFIG_BUS_SETUP_STRUCT configBus(configInfo.ClockFrequency,
						 configInfo.SlaveID, configInfo.AddressLength, 
						 configInfo.SPIMode, configInfo.SPIEnable);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_CONFIG_BUS_SETUP, pins, configBus);
}

//Pinless
void UTL_SYSTEM::ConfigDUTBus (const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const SYSBusExtendedConfigInfoStruct& configInfo)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DUTBus) == false)
        UTL_GenInstanceContextError("SYS.ConfigDUTBus", OwnershipResource::DUTBus);

	SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT configBus(BusType, BusInstance,configInfo.ClockFrequency,
							configInfo.SlaveID, configInfo.AddressLength, 
							configInfo.SPIMode, configInfo.SPIEnable);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP, configBus);
}

void UTL_SYSTEM::WriteDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const UnsignedS& Address, const UnsignedS& Data)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DUTBus) == false)
        UTL_GenInstanceContextError("SYS.WriteDUTBus", OwnershipResource::DUTBus);

	const UnsignedS1D dataS1D(1, Data); // array size of 1.
	const SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT busSetup(SYSTEM_BUS_WRITE_WORD_TASK, BusType, BusInstance, Address, dataS1D);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_BUS_NO_PIN_IO_SETUP, busSetup);
}

void UTL_SYSTEM::WriteDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const UnsignedS& Address, const UnsignedS1D& Data)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DUTBus) == false)
        UTL_GenInstanceContextError("SYS.WriteDUTBus", OwnershipResource::DUTBus);

	const SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT busSetup(SYSTEM_BUS_WRITE_ARRAY_TASK, BusType, BusInstance, Address, Data);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_BUS_NO_PIN_IO_SETUP, busSetup);
}

void UTL_SYSTEM::WriteDUTBus(const PinM& Pin, const UnsignedS& Address, const UnsignedM& Data)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DUTBus) == false)
        UTL_GenInstanceContextError("SYS.WriteDUTBus", OwnershipResource::DUTBus);
    
	const UnsignedM1D dataArray(1, Data);
	const SYSTEM_BUS_IO_SETUP_STRUCT busSetup(SYSTEM_BUS_WRITE_WORD_TASK, Address, dataArray);
	const PinML pins(Pin);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_BUS_IO_SETUP, pins, busSetup);
}

void UTL_SYSTEM::WriteDUTBus(const PinM& Pin, const UnsignedS& Address, const UnsignedM1D& DataArray)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DUTBus) == false)
        UTL_GenInstanceContextError("SYS.WriteDUTBus", OwnershipResource::DUTBus);

	const SYSTEM_BUS_IO_SETUP_STRUCT busSetup(SYSTEM_BUS_WRITE_ARRAY_TASK, Address, DataArray);
	const PinML pins(Pin);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_BUS_IO_SETUP, pins, busSetup);
}

void UTL_SYSTEM::ReadDUTBus (const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const UnsignedS& Address, UnsignedS &Data, const UnsignedS &SimulatedData)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DUTBus) == false)
        UTL_GenInstanceContextError("SYS.ReadDUTBus", OwnershipResource::DUTBus);

	const UnsignedS1D dataS1D(1); // Array size of 1.
	UnsignedS count (1);
	const SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT busSetup(SYSTEM_BUS_READ_WORD_TASK, BusType, BusInstance, Address, dataS1D, count);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_BUS_NO_PIN_IO_SETUP, busSetup);
	UnsignedS1D result(1);
	UnsignedS1D simulatedS1D(1,SimulatedData);
	SystemPropertyManager->ReadProperty(SYSTEM_PR_BUS_NO_PIN_READ_DATA, result, simulatedS1D);
	Data = result[0];
}

void UTL_SYSTEM::ReadDUTBus (const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const UnsignedS& Address, const UnsignedS& Count, UnsignedS1D &Data, const UnsignedS1D &SimulatedData)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DUTBus) == false)
        UTL_GenInstanceContextError("SYS.ReadDUTBus", OwnershipResource::DUTBus);

	UnsignedS1D dataArray((int)unsigned(Count));
	const SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT busSetup(SYSTEM_BUS_READ_ARRAY_TASK, BusType, BusInstance, Address, dataArray, Count);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_BUS_NO_PIN_IO_SETUP, busSetup);
	UnsignedS1D result((int)unsigned(Count));
	SystemPropertyManager->ReadProperty(SYSTEM_PR_BUS_NO_PIN_READ_DATA, result, SimulatedData);
	Data = result;
}

void UTL_SYSTEM::ReadDUTBus (const PinM& Pin, const UnsignedS& Address, UnsignedM &Data, const UnsignedM &SimulatedData)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DUTBus) == false)
        UTL_GenInstanceContextError("SYS.ReadDUTBus", OwnershipResource::DUTBus);

    const UnsignedM1D dataArray(1);
    const UnsignedS count(1); // The reference is saved and then used in the ReadProperty
    const SYSTEM_BUS_IO_SETUP_STRUCT busSetup(SYSTEM_BUS_READ_WORD_TASK, Address, dataArray, count);
    const PinML pins(Pin);
    SystemPropertyManager->WriteProperty(SYSTEM_PR_BUS_IO_SETUP, pins, busSetup);
    UnsignedM1D result(1);
    UnsignedM1D simData(1, SimulatedData);
    SystemPropertyManager->ReadProperty(SYSTEM_PR_BUS_READ_DATA, pins, result, simData);
    Data = result[0];
}

void UTL_SYSTEM::ReadDUTBus (const PinM& Pin, const UnsignedS& Address, const UnsignedS& Count,
                             UnsignedM1D &Data, const UnsignedM1D &SimulatedData)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DUTBus) == false)
        UTL_GenInstanceContextError("SYS.ReadDUTBus", OwnershipResource::DUTBus);

    if (!Data.Valid())
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Data parameter", NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}
	if (unsigned(Data.GetSize()) < Count.GetScalarValue())
	{
		UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA, "Data size mismatch", NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}
	const UnsignedM1D dataArray((int)unsigned(Count));
	const SYSTEM_BUS_IO_SETUP_STRUCT busSetup(SYSTEM_BUS_READ_ARRAY_TASK, Address, dataArray, Count);
	const PinML pins(Pin);
	SystemPropertyManager->WriteProperty(SYSTEM_PR_BUS_IO_SETUP, pins, busSetup);
	UnsignedM1D result((int)unsigned(Count));
	SystemPropertyManager->ReadProperty(SYSTEM_PR_BUS_READ_DATA, pins, result, SimulatedData);
	Data = result;
}

// Calibration and Analog Buses API

void UTL_SYSTEM::Connect(const PinML& Pins1, const SYSConnectPathS& Path1, const SYSConnectModeS& Mode1,
                         const PinML& Pins2, const SYSConnectPathS& Path2, const SYSConnectModeS& Mode2,
                         const PinML& RefPins)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::AnalogCalBus) == false)
        UTL_GenInstanceContextError("SYS.Connect", OwnershipResource::AnalogCalBus);

    SYSTEM_CONNECT_PIN_SETUP_STRUCT connectStruct(SYSTEM_CONNECT_PIN_TASK, Pins1, Pins2, Path1, Path2, Mode1, Mode2, RefPins);
    SystemPropertyManager->WriteProperty(SYSTEM_PR_CONNECT_PIN_SETUP, connectStruct);
}

void UTL_SYSTEM::Disconnect(const PinML &Pins1, const PinML &Pins2)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::AnalogCalBus) == false)
        UTL_GenInstanceContextError("SYS.Disconnect", OwnershipResource::AnalogCalBus);

    SYSTEM_CONNECT_PIN_SETUP_STRUCT connectStruct(SYSTEM_DISCONNECT_PIN_TASK, Pins1, Pins2);
    SystemPropertyManager->WriteProperty(SYSTEM_PR_CONNECT_PIN_SETUP, connectStruct);
}

void UTL_SYSTEM::DisconnectAll()
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::AnalogCalBus) == false)
        UTL_GenInstanceContextError("SYS.DisconnectAll", OwnershipResource::AnalogCalBus);

    SYSTEM_CONNECT_PIN_SETUP_STRUCT connectStruct(SYSTEM_DISCONNECT_ALL_TASK, UTL_VOID, UTL_VOID);
    SystemPropertyManager->WriteProperty(SYSTEM_PR_CONNECT_PIN_SETUP, connectStruct);
}

ConnectStateM1D UTL_SYSTEM::GetConnectState(const PinML& Pins)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::AnalogCalBus) == false)
        UTL_GenInstanceContextError("SYS.GetConnectState", OwnershipResource::AnalogCalBus);

    return (UTL_SYS_CONNECTION_MANAGER::GetInstance())->GetConnectState(Pins);
}

ConnectStateM UTL_SYSTEM::GetConnectState(const PinM& Pins)
{
    return GetConnectState(PinML(Pins))[0];
}

IntS UTL_SYSTEM::Command(const StringS &cmd)
{
    struct SaveSigChildHandler
    {
        SaveSigChildHandler()
        {
            sigaction(SIGCHLD, NULL, &oldAct);
            signal(SIGCHLD, SIG_DFL);
        }
        ~SaveSigChildHandler()
        {
            sigaction(SIGCHLD, &oldAct, NULL);
        }
        private:
            struct sigaction oldAct;
    };

    IntS ret;
    SaveSigChildHandler saveIt;    

    if(cmd == "")
        ret = system( NULL );
    else
        ret = system( (const char *)cmd );

    // The status returned by system() contains child termination reason
    // and exit code.
    // The exit code extracted by WEXITSTATUS macros

    return WEXITSTATUS(ret);
}

//################################################################################
//
// Sequencer
//
//################################################################################
void UTL_SEQUENCER::BeginRecording(const StringS& Name)
{
	IDRIVER_TRACE();

	SystemPropertyManager->WriteProperty(SYSTEM_PR_SEQ_SETUP, SYSTEM_SEQ_SETUP_STRUCT(SYSTEM_SEQ_BEGIN_RECORDING_TASK, Name));
}

void UTL_SEQUENCER::EndRecording()
{
	IDRIVER_TRACE();

	SystemPropertyManager->WriteProperty(SYSTEM_PR_SEQ_SETUP, SYSTEM_SEQ_SETUP_STRUCT(SYSTEM_SEQ_END_RECORDING_TASK, UTL_VOID));
}

void UTL_SEQUENCER::Delete(const StringS& Name)
{
	IDRIVER_TRACE();

	SystemPropertyManager->WriteProperty(SYSTEM_PR_SEQ_SETUP, SYSTEM_SEQ_SETUP_STRUCT(SYSTEM_SEQ_DELETE_TASK, Name));
}

void UTL_SEQUENCER::DeleteAll()
{
	IDRIVER_TRACE();

	SystemPropertyManager->WriteProperty(SYSTEM_PR_SEQ_SETUP, SYSTEM_SEQ_SETUP_STRUCT(SYSTEM_SEQ_DELETE_ALL_TASK, UTL_VOID));
}

void UTL_SEQUENCER::Start(const StringS& Name)
{
	IDRIVER_TRACE();

	SystemPropertyManager->WriteProperty(SYSTEM_PR_SEQ_SETUP, SYSTEM_SEQ_SETUP_STRUCT(SYSTEM_SEQ_START_TASK, Name));
}

void UTL_SEQUENCER::Stop()
{
	IDRIVER_TRACE();

	SystemPropertyManager->WriteProperty(SYSTEM_PR_SEQ_SETUP, SYSTEM_SEQ_SETUP_STRUCT(SYSTEM_SEQ_STOP_TASK, UTL_VOID));
}

void UTL_SEQUENCER::SetTimeout(const FloatS& Time)
{
	IDRIVER_TRACE();

	SystemPropertyManager->WriteProperty(SYSTEM_PR_SEQ_TIMEOUT, Time);
}

FloatS UTL_SEQUENCER::GetTimeout()
{
	IDRIVER_TRACE();

	FloatS result(0);
	SystemPropertyManager->GetProperty(SYSTEM_PR_SEQ_TIMEOUT, result);
	return result;
}

void UTL_SEQUENCER::QueueDelay(const StringS& DelayName, const FloatS& Time)
{
	IDRIVER_TRACE();
	SystemPropertyManager->WriteProperty(SYSTEM_PR_SEQ_DELAY_SETUP, SYSTEM_SEQ_DELAY_SETUP_STRUCT(SYSTEM_SEQ_QUEUE_DELAY_TASK, DelayName, Time));
}

BoolS UTL_SEQUENCER::Wait()
{
	IDRIVER_TRACE();
        UTL_MEASURE_WAIT_TIME();

	BoolS result(false);
	SystemPropertyManager->GetProperty(SYSTEM_PR_SEQ_WAIT, result);
	return result;
}

void UTL_SEQUENCER::Wait(const StringS& DelayName)
{
	IDRIVER_TRACE();
	UTL_MEASURE_WAIT_TIME();
	SystemPropertyManager->WriteProperty(SYSTEM_PR_SEQ_DELAY_SETUP, SYSTEM_SEQ_DELAY_SETUP_STRUCT(SYSTEM_SEQ_WAIT_QUEUED_DELAY_TASK, DelayName, UTL_VOID));
}

void UTL_SEQUENCER::Wait(const FloatS& Time)
{
	IDRIVER_TRACE();
	UTL_MEASURE_WAIT_TIME();
	SystemPropertyManager->WriteProperty(SYSTEM_PR_SEQ_DELAY_SETUP, SYSTEM_SEQ_DELAY_SETUP_STRUCT(SYSTEM_SEQ_WAIT_DELAY_TASK, UTL_VOID, Time));
}

void UTL_SEQUENCER::WaitForTrigger(const PinM &Pin)
{
	IDRIVER_TRACE();
        UTL_MEASURE_WAIT_TIME();
	SystemPropertyManager->WriteProperty(SYSTEM_PR_SEQ_TRIGGER_SETUP, PinML(Pin),  SYSTEM_SEQ_TRIGGER_SETUP_STRUCT(SYSTEM_SEQ_WAIT_TRIGGER_TASK, UTL_VOID));
}

StringS1D UTL_SEQUENCER::GetSequenceNames()
{
	IDRIVER_TRACE();

	StringS1D seqNames;
	
	// UTL_VOID as simData; driver should hold valid data even in simulator
	SystemPropertyManager->ReadProperty(SYSTEM_PR_SEQ_NAMES, seqNames, UTL_VOID);
	
	return seqNames;
}

#if 0
UnsignedS UTL_SEQUENCER::GetSequencerMemSize()
{
	IDRIVER_TRACE();

	UnsignedS seqMemSize;
	
	// UTL_VOID as simData; driver should hold valid data even in simulator
	SystemPropertyManager->ReadProperty(SYSTEM_PR_SEQ_MEM_SIZE, seqMemSize, UTL_VOID);
	
	return seqMemSize;
}
#endif



//################################################################################
//  SPR 148444:  DMM API functions have moved to the DMM generic driver.
//################################################################################
//
//  SYSTEM GPIB
//
//################################################################################
//################################################################################

static StiGpib     gpib;

int          SaveEosMode[GPIB_MAX_ADDRESS+1];
unsigned int SaveEosChar[GPIB_MAX_ADDRESS+1];
unsigned int SavePoll[GPIB_MAX_ADDRESS+1];
double       SaveTimeout[GPIB_MAX_ADDRESS+1];
int          SaveRemoteEnable;
string       SaveListen[GPIB_MAX_ADDRESS+1];
string       SaveTalk[GPIB_MAX_ADDRESS+1];
unsigned int SaveAddr;

STISTATUS result;

namespace
    {
    const std::string _niType("GPIB");
    const std::string _prologixType("USBGPIB");
    LTXC::ExtItf::ExternalBusInterface &ebi(LTXC::ExtItf::ExternalBusInterface::getInstance());
	std::array<const LTXC::ExtItf::ExternalInstrument *, GPIB_MAX_ADDRESS+1> extInstr ={ &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr(),
										       &LTXC::ExtItf::ExternalInstrument::getNullExtInstr() };
    LTXC::ExtItf::InstrumentIdQuery idq("", "");
    void initialize(const UnsignedS& Address, const UnsignedS& EOSData, const UnsignedS& EOSChar, bool force = false) {
        if(!force && extInstr[Address]->isValid())
            return;
        IDRIVER_TRACE();

        if (Address > 30)
            {
            UTL_ErrorValueList values;
            values.push_back( UTL_ErrorValueInfo("Address", Address));
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                            NO_SITES, values, __FILE__, __LINE__);
            return;
            }
        
        // Save for GDT Display
        SaveAddr = Address;
        
        LTXC::ExtItf::BusInfo niBusInfo(_niType, Address), prologixBusInfo(_prologixType, Address);
        extInstr[Address] = &ebi.probeInstr(niBusInfo, idq);
        if (!extInstr[Address] || !extInstr[Address]->isValid())
            extInstr[Address] = &ebi.probeInstr(prologixBusInfo, idq);

        if (extInstr[Address]->isValid()) {
            LTXC::ExtItf::BusAccess &busAccess(extInstr[Address]->getBusAccess());
            LTXC::ExtItf::BusConfigList configList(busAccess.getBusConfigList());
            auto eItr = configList.end();
            for (auto itr = configList.begin(); itr != eItr; ++itr)
            {
                //look for IbcEOSrd, IbcEOSwrt, IbcEOScmp, IbcEOSchar
                if ((*itr).setting.compare("EOS Read") == 0) // USB-GPIB
                    {
                    (*itr).value = (EOSData & LTXC::ExtItf::GPIBBusAccess::getEOSrdBit()) ? std::to_string(EOSChar) : (*itr).value;
                    }
                else if ((*itr).setting.compare("eoi") == 0) // USB-GPIB
                    {
                    (*itr).value = (EOSData & LTXC::ExtItf::GPIBBusAccess::getEOSwrtBit()) ? "1" : "0";
                    }
                else if ((*itr).setting.compare("IbcEOSchar") == 0) // NI for USB-GPIB covered in "EOS Read" case
                    {
                    (*itr).value = std::to_string(EOSChar & 0xFF);
                    }
                
            }
            try
                {
                busAccess.setBusConfig(configList);
                }
            catch (std::exception &e)
                {
                cout<<e.what()<<endl;
                };
        }

        SaveEosMode[Address] = EOSData;
        SaveEosChar[Address] = EOSChar;
        }
    }
    
UTL_GPIB::UTL_GPIB()
{
	SaveRemoteEnable = 1;
	SaveAddr = 0;
	for (int i = 0 ; i < (GPIB_MAX_ADDRESS+1) ; i++)
	{
		SaveEosMode[i] = GPIB_EOS_DEFAULT;
		SaveEosChar[i] = GPIB_EOS_NEWLINE;
		SavePoll[i] = 0;
		SaveTimeout[i] = 0.0;
		SaveListen[i] = "";
		SaveTalk[i] = "";
	}
}

void UTL_GPIB::Initialize(const UnsignedS& Address, const UnsignedS& EOSData,
        const UnsignedS& EOSChar)
{
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.Initialize", OwnershipResource::GPIB);

    initialize(Address, EOSData, EOSChar, true);
}

UnsignedS UTL_GPIB::GetEosMode(const UnsignedS& Address)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.GetEosMode", OwnershipResource::GPIB);

    if (Address > 30) {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return (UnsignedS (0));
    }

    // Save for GDT Display
    SaveAddr = Address;
    
    return (SaveEosMode[Address]);
}

UnsignedS UTL_GPIB::GetEosChar(const UnsignedS& Address)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.GetEosMode", OwnershipResource::GPIB);
	
    UnsignedS Mode;
    if (Address > 30) {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return (UnsignedS (0));
    }

    // Save for GDT Display
    SaveAddr = Address;
    
    return (SaveEosChar[Address]);
}

BoolS UTL_GPIB::Detect(const UnsignedS& Address)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.Detect", OwnershipResource::GPIB);

    BoolS present;
    if (Address > 30) {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return false;
    }

    initialize(Address, (GPIB_EOS_TERMINATE + GPIB_EOS_8BIT), GPIB_EOS_NEWLINE);
    // Save for GDT Display
    SaveAddr = Address;
    LTXC::ExtItf::DataAccess &dataAccess(extInstr[Address]->getDataAccess());
    dataAccess.poll('d', false);
    if ((result = (dataAccess.getError() ? STISTATUS_ERROR : STISTATUS_OK)) == STISTATUS_ERROR) present = false;
    else present = true;
    
    return (present);
}

void UTL_GPIB::SetTimeout(const UnsignedS& Address, const FloatS& Timeout)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.SetTimeout", OwnershipResource::GPIB);

    if (Address > 30) {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return;
    }
    initialize(Address, (GPIB_EOS_TERMINATE + GPIB_EOS_8BIT), GPIB_EOS_NEWLINE);
    // Save for GDT Display
    SaveAddr = Address;

    int timeout(0);
    LTXC::ExtItf::BusAccess &busAccess(extInstr[Address]->getBusAccess());
    const std::string &type(busAccess.getType());
    if (type.compare(_niType) == 0)
        timeout = LTXC::ExtItf::GPIBBusAccess::msToNiTimeIndex(Timeout);
    else timeout = Timeout;

    LTXC::ExtItf::BusConfigList configList(busAccess.getBusConfigList());
    auto eItr = configList.end();
    for (auto itr = configList.begin(); itr != eItr; ++itr)
        {
        if (((*itr).setting.compare("Timeout") == 0) || ((*itr).setting.compare("IbcTMO") == 0))
            {
            (*itr).value = std::to_string(timeout);
            break;
            }
        }
    
    try
        {
        busAccess.setBusConfig(configList);
        }
    catch (std::exception &e)
        {
        cout<<e.what()<<endl;
        };

    SaveTimeout[Address] = Timeout;
}

FloatS UTL_GPIB::GetTimeout(const UnsignedS& Address)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.GetTimeout", OwnershipResource::GPIB);

	
    FloatS timeout;
    if (Address > 30) {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return (FloatS (0));
    }

    // Save for GDT Display
    SaveAddr = Address;

    return(SaveTimeout[Address]);
}

void UTL_GPIB::SetRemoteMode(const BoolS& Mode)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.SetRemoteMode", OwnershipResource::GPIB);

    SaveRemoteEnable = (Mode) ? 1: 0;
    //TODO only available on NI
    for (int addr(0); addr < GPIB_MAX_ADDRESS+1; ++addr) {
        if (!extInstr[addr] || !extInstr[addr]->isValid()) initialize(addr, (GPIB_EOS_TERMINATE + GPIB_EOS_8BIT), GPIB_EOS_NEWLINE);
        if (!extInstr[addr]->isValid()) continue;
        LTXC::ExtItf::BusAccess &busAccess(extInstr[addr]->getBusAccess());
        const std::string &type(busAccess.getType());
        if (type.compare(_niType) == 0) {
            static_cast<LTXC::ExtItf::GPIBBusAccess &>(busAccess).remoteEnable(Mode);
            break;
        }
    }
}

BoolS UTL_GPIB::GetRemoteMode()
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.GetRemoteMode", OwnershipResource::GPIB);

    return (SaveRemoteEnable == 1);
}

void UTL_GPIB::Talk(const UnsignedS& Address, const StringS& Message)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.Talk", OwnershipResource::GPIB);

    const char * data = Message;

    if (Address > 30) {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return;
    }

    initialize(Address, (GPIB_EOS_TERMINATE + GPIB_EOS_8BIT), GPIB_EOS_NEWLINE);
    // Save for GDT Display
    SaveAddr = Address;
    SaveTalk[Address] = Message;


    LTXC::ExtItf::DataAccess &dataAccess(extInstr[Address]->getDataAccess());
    dataAccess.write(data);
}

void UTL_GPIB::Talk(const UnsignedS& Address, const UnsignedS1D& Data)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.Talk", OwnershipResource::GPIB);

    const unsigned *array_from, *array_to, *array_init, *array_ptr;
    int asize = Data.GetSize() * sizeof (unsigned);  

    if (Address > 30) {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return;
    }

    initialize(Address, (GPIB_EOS_TERMINATE + GPIB_EOS_8BIT), GPIB_EOS_NEWLINE);
    // Save for GDT Display
    SaveAddr = Address;

    LTXC::ExtItf::BusAccess &busAccess(extInstr[Address]->getBusAccess());
    LTXC::ExtItf::DataAccess &dataAccess(extInstr[Address]->getDataAccess());
    const std::string &type(busAccess.getType());

    Data.GetPointers(array_from, array_to);
    if (array_from != NULL)
        {
        if (SaveEosMode[Address] & GPIB_EOS_END)
            {
            dataAccess.write((const char *)array_from);
            }
        else
            {
            std::string oldValue("");
            std::string settingToChange("");
            if (type.compare(_niType) == 0)
                {
                settingToChange = "IbcEOT";
                }
            else if (type.compare(_prologixType) == 0)
                {
                settingToChange = "eoi";
                }
            {
            LTXC::ExtItf::BusConfigList configList(busAccess.getBusConfigList());
            auto eItr = configList.end();
            for (auto itr = configList.begin(); itr != eItr; ++itr)
                {
                if ((*itr).setting.compare(settingToChange) == 0)
                    {
                    oldValue = (*itr).value;
                    (*itr).value = "0";
                    break;
                    }
                }

            if (oldValue.compare("0") != 0)
                {
                try
                    {
                    busAccess.setBusConfig(configList);
                    }
                catch (std::exception &e)
                    {
                    cout<<e.what()<<endl;
                    };
                }
            }
            dataAccess.write((const char *)array_from);
            {
            LTXC::ExtItf::BusConfigList revertConfigList(busAccess.getBusConfigList());
            auto eItr = revertConfigList.end();
            for (auto itr = revertConfigList.begin(); itr != eItr; ++itr)
                {
                if ((*itr).setting.compare(settingToChange) == 0)
                    {
                    (*itr).value = "1";
                    break;
                    }
                }
            try
                {
                busAccess.setBusConfig(revertConfigList);
                }
            catch (std::exception &e)
                {
                cout<<e.what()<<endl;
                };
            }
            }
        }
    
}

union bits_32
{
    char c[4];
    unsigned int b32;
};
union bits_dbl
{
    char c[8];
    double b64;
};



StringS UTL_GPIB::Listen(const UnsignedS& Address)
{
    return (Listen(Address, 254));
}

StringS UTL_GPIB::Listen(const UnsignedS& Address, const UnsignedS& NumBytes)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.Listen", OwnershipResource::GPIB);

    STISTATUS result;
    int const bytes(NumBytes);
    char data[bytes+1];
    StringS ret_data;

    if (Address > 30) {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return (StringS(""));
    }

    initialize(Address, (GPIB_EOS_TERMINATE + GPIB_EOS_8BIT), GPIB_EOS_NEWLINE);
    // Save for GDT Display
    SaveAddr = Address;

    LTXC::ExtItf::DataAccess &dataAccess(extInstr[Address]->getDataAccess());
    std::string retStr(dataAccess.read());
    retStr.resize(NumBytes);
    ret_data = StringS(retStr.c_str());
    SaveListen[Address] = ret_data;
    return ret_data;
}

IntS1D UTL_GPIB::ListenInt(const UnsignedS& Address)
{
    return (ListenInt (Address, 1, NO));
}

IntS1D UTL_GPIB::ListenInt(const UnsignedS& Address, const UnsignedS& Size)
{
    return (ListenInt (Address, Size, NO));
}

IntS1D UTL_GPIB::ListenInt(const UnsignedS& Address, const BoolS LittleEndian)
{
    return (ListenInt (Address, 1, LittleEndian));
}

IntS1D UTL_GPIB::ListenInt(const UnsignedS& Address, const UnsignedS& Size, const BoolS LittleEndian)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.ListenInt", OwnershipResource::GPIB);

    IntS1D idata(Size+1);
    STISTATUS result;
    const int *idata_from, *idata_to;
    union bits_32 BE,LE;

    int const bytes = Size * sizeof(int);

    if (Address > 30)
        {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return (IntS1D (Size, 0));
        }

    initialize(Address, (GPIB_EOS_TERMINATE + GPIB_EOS_8BIT), GPIB_EOS_NEWLINE);
    // Save for GDT Display
    SaveAddr = Address;


    LTXC::ExtItf::DataAccess &dataAccess(extInstr[Address]->getDataAccess());
    idata.GetPointers(idata_from, idata_to);
    std::string retStr("");
    if (idata_from != NULL)
        {
        char data[bytes+1];
        retStr = dataAccess.read();
        memcpy((char *)idata_from, retStr.c_str(), bytes);
        idata.Resize(Size);
        }
    
    if (!LittleEndian) // Need to convert from Big Endian to little
        {
        for (int index = 0, cntr = Size; index < cntr; ++index)
            {
            BE.b32 = (unsigned int)idata[index];
            LE.c[0]=BE.c[3];
            LE.c[1]=BE.c[2];
            LE.c[2]=BE.c[1];
            LE.c[3]=BE.c[0];
            idata[index] = (int)LE.b32;
            }
        }
    return (idata);
}

UnsignedS1D UTL_GPIB::ListenUnsigned(const UnsignedS& Address)
{
    return ListenUnsigned (Address, 1, NO);
}

UnsignedS1D UTL_GPIB::ListenUnsigned(const UnsignedS& Address, const UnsignedS& Size)
{
    return ListenUnsigned (Address, Size, NO);
}

UnsignedS1D UTL_GPIB::ListenUnsigned(const UnsignedS& Address, const BoolS LittleEndian)
{
    return ListenUnsigned (Address, 1, LittleEndian);
}

UnsignedS1D UTL_GPIB::ListenUnsigned(const UnsignedS& Address, const UnsignedS& Size, const BoolS LittleEndian)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.ListenUnsigned", OwnershipResource::GPIB);

    UnsignedS1D udata(Size+1);
    STISTATUS result;
    const unsigned *udata_from, *udata_to;
    union bits_32 BE,LE;

    int const bytes = Size * sizeof(unsigned);

    if (Address > 30)
        {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return (UnsignedS1D (Size, 0));
        }

    initialize(Address, (GPIB_EOS_TERMINATE + GPIB_EOS_8BIT), GPIB_EOS_NEWLINE);
    // Save for GDT Display
    SaveAddr = Address;

    LTXC::ExtItf::DataAccess &dataAccess(extInstr[Address]->getDataAccess());
    udata.GetPointers(udata_from, udata_to);
    std::string retStr("");
    if (udata_from != NULL)
        {
        char data[bytes+1];
        retStr = dataAccess.read();
        memcpy((char *)udata_from, retStr.c_str(), bytes);
        udata.Resize(Size);
        }
    if (!LittleEndian) // Need to convert from Big Endian to little
        {
        for (int index = 0, cntr = Size; index < cntr; ++index)
            {
            BE.b32 = (unsigned int)udata[index];
            LE.c[0]=BE.c[3];
            LE.c[1]=BE.c[2];
            LE.c[2]=BE.c[1];
            LE.c[3]=BE.c[0];
            udata[index] = (unsigned)LE.b32;
            }
        }
    return (udata);
}

FloatS1D UTL_GPIB::ListenFloat(const UnsignedS& Address)
{
    return ListenFloat (Address, 1, NO);
}

FloatS1D UTL_GPIB::ListenFloat(const UnsignedS& Address, const UnsignedS& Size)
{
    return ListenFloat (Address, Size, NO);
}

FloatS1D UTL_GPIB::ListenFloat(const UnsignedS& Address, const BoolS LittleEndian)
{
    return ListenFloat (Address, 1, LittleEndian);
}

FloatS1D UTL_GPIB::ListenFloat(const UnsignedS& Address, const UnsignedS& Size, const BoolS LittleEndian)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.ListenFloat", OwnershipResource::GPIB);

    FloatS1D fdata(Size+1);
    STISTATUS result;
    const double *fdata_from, *fdata_to;
    union bits_dbl DBE,DLE;

    int const bytes = Size * sizeof(double);

    if (Address > 30)
        {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return (FloatS1D (Size, 0));
        }

    initialize(Address, (GPIB_EOS_TERMINATE + GPIB_EOS_8BIT), GPIB_EOS_NEWLINE);
    // Save for GDT Display
    SaveAddr = Address;

    LTXC::ExtItf::DataAccess &dataAccess(extInstr[Address]->getDataAccess());
    fdata.GetPointers(fdata_from, fdata_to);
    std::string retStr("");
    if (fdata_from != NULL)
        {
        char data[bytes+1];
        retStr = dataAccess.read();
        memcpy((char *)fdata_from, retStr.c_str(), bytes);
        fdata.Resize(Size);
        }
    if (!LittleEndian)  // Need to convert from Big Endian to little
        {
        for (int index = 0, cntr = Size; index < cntr; ++index)
            {
            DBE.b64 = fdata[index];
            DLE.c[0]=DBE.c[7];
            DLE.c[1]=DBE.c[6];
            DLE.c[2]=DBE.c[5];
            DLE.c[3]=DBE.c[4];
            DLE.c[4]=DBE.c[3];
            DLE.c[5]=DBE.c[2];
            DLE.c[6]=DBE.c[1];
            DLE.c[7]=DBE.c[0];
            fdata[index] = (double)DLE.b64;
            }
        }

    return (fdata);
}

void UTL_GPIB::UntalkUnlisten()
{
    IDRIVER_TRACE();
}

void UTL_GPIB::DeviceClear(const UnsignedS& Address)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.DeviceClear", OwnershipResource::GPIB);

    if (Address ==0xFF) {// No address was specified, so all of them
        bool seenNi(false), seenPrologix(false);
        for (int ndx(0); ndx < GPIB_MAX_ADDRESS+1; ++ndx) 
        {
            if (!extInstr[ndx]->isValid()) initialize(ndx, (GPIB_EOS_TERMINATE + GPIB_EOS_8BIT), GPIB_EOS_NEWLINE);
            if (!extInstr[ndx]->isValid()) continue;
            LTXC::ExtItf::BusAccess &busAccess(extInstr[ndx]->getBusAccess()); 
            const std::string &type(busAccess.getType());
            if (type.compare(_niType) == 0)
            {
                if (seenNi) continue;
                seenNi = true;
                static_cast<LTXC::ExtItf::GPIBBusAccess &>(busAccess).clearBoard();
            }
            else if (type.compare(_prologixType) == 0)
            {
                if (seenPrologix) continue;
                seenPrologix = true;
                static_cast<LTXC::ExtItf::PrologixBusAccess &>(busAccess).deviceClear(true);
            }
        }
    }
    else
    {
        if (Address > 30)
        {
            UTL_ErrorValueList values;
            values.push_back( UTL_ErrorValueInfo("Address", Address));
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                            NO_SITES, values, __FILE__, __LINE__);
            return;
        }

        // Save for GDT Display
        SaveAddr = Address;
        LTXC::ExtItf::BusAccess &busAccess(extInstr[Address]->getBusAccess());
        const std::string &type(busAccess.getType());
        if (type.compare(_niType) == 0) {
            static_cast<LTXC::ExtItf::GPIBBusAccess &>(busAccess).deviceClear();
        } else if (type.compare(_prologixType) == 0) {
           static_cast<LTXC::ExtItf::PrologixBusAccess &>(busAccess).deviceClear(false);
        }
    }
        
}

void UTL_GPIB::Trigger(const UnsignedS& Address)
    {
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.Trigger", OwnershipResource::GPIB);

    if (Address > 30)
        {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return;
        }

    initialize(Address, (GPIB_EOS_TERMINATE + GPIB_EOS_8BIT), GPIB_EOS_NEWLINE);
    // Save for GDT Display
    SaveAddr = Address;
    
    const LTXC::ExtItf::BusAccess &busAccess(extInstr[Address]->getBusAccess());
    const LTXC::ExtItf::DataAccess &dataAccess(extInstr[Address]->getDataAccess());
    const std::string &type(busAccess.getType());
    if (type.compare(_niType) == 0) static_cast<const LTXC::ExtItf::GPIBDataAccess &>(dataAccess).trigger();
    else if (type.compare(_prologixType) == 0) static_cast<const LTXC::ExtItf::PrologixDataAccess &>(dataAccess).trigger();
    }

UnsignedS UTL_GPIB::Poll(const UnsignedS& Address)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::GPIB) == false)
        UTL_GenInstanceContextError("GPIB.Poll", OwnershipResource::GPIB);
	
    char  gpib_data[1];
    UnsignedS present;
    if (Address > 30)
        {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Address", Address));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid GPIB address", UTL_VOID,
                        NO_SITES, values, __FILE__, __LINE__);
        return (UnsignedS(0));
        }

    initialize(Address, (GPIB_EOS_TERMINATE + GPIB_EOS_8BIT), GPIB_EOS_NEWLINE);
    // Save for GDT Display
    SaveAddr = Address;
    LTXC::ExtItf::DataAccess &dataAccess(extInstr[Address]->getDataAccess());
    gpib_data[0] = dataAccess.poll('d', false);

    
    if (gpib_data[0] ==STISTATUS_OK)
        present = 1;
    else
        present = 0;

    SavePoll[Address] = present;
    
    return (present);
}

// This is Profiler support to output the Test Head Type to the Profiler info file when the system library is available:

#include "include/Profiler/ProfilerControl.hxx"

void OutputTestHeadTypeSystemInfo(EV_RefString & str)
{
   UTL::StringS type;
   if( SystemPropertyManager )
      SystemPropertyManager->GetProperty(SYSTEM_PR_HEAD_TYPE, type);
   if( type.Length() )
   {
      const char * typeStr = type;
      str.concatSprintf( "   Head Type: %s\n", typeStr );
   }
}

// Add/remove from the map when libsystem is loaded or unloaded.
struct SetupHeadTypeSystemInfoAppend
{
    SetupHeadTypeSystemInfoAppend()
    {
        ProfilerControl::SystemInfoAppendList()["HeadType"] = OutputTestHeadTypeSystemInfo;
    }
    ~SetupHeadTypeSystemInfoAppend()
    {
        ProfilerControl::SystemInfoAppendList().erase("HeadType");
    }
};

static SetupHeadTypeSystemInfoAppend setupHeadTypeAppendInstance;

