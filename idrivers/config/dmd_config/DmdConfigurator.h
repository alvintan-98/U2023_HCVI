#ifndef _DIAMOND_CONFIGURATORS_DMDCONFIGURATOR_H_
#define _DIAMOND_CONFIGURATORS_DMDCONFIGURATOR_H_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Diamond system Configurator as a TesterBus::InstrConfigurator object.
 *    The Configurator as two main responsibilities.
 *      1. Identify available Diamond::PCI devices and 
 *          instantiate the associated Diamond Instruments.
 *       + For un-initialized (non-programmed Id's) assist in 
 *          identifying and providing default configuration.
 *
 *      2. Assists in system level Pci management / oversight.
 *       + this includes IMA coordination between multiple system modules.
 *
 *    For the Diamond system the physical PCI hardware is 
 *     contained on the BPM.
 *
 *   For the initial configuration, processing procedes as:
 *     TesterBus::BusManager::busDetect()
 *       if first call:
 *         load all configurator .DLL/.SO libaries
 *         for each configurator, see if in SIM mode.
 *           if ANY Configurator is REAL, system is in REAL mode.
 *
 *         for each configurator, 
 *           probe to see if active / available (in system Mode(sim/real))
 *
 *         for active/available configurators, 
 *           configurate available instrument in sim/real mode.
*/
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "testerbus/instrument/InstrConfigurator.h"
#include "config/infrastructures/DmdInfrastruc/databus/DmdPciDevice.h"
#include "DmdEventHandler.h"
#include "cosmos/cosmlib/thread_support/BasicThread.h"
#include "core/testerbus/eventbus/EventMessage.h"
#include "cosmos/cosmlib/thread_support/AsyncFifo.h"
#include "cosmos/cosmlib/exception/Exceptions.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "cosmos/cosmlib/managed_object/ManagedObjectContainers.h"
#include "core/testerbus/eventbus/EventFolder.h"
#include "cosmos/cosmlib/string_util/PooledString.h"

namespace LTXC
{
	namespace Diamond {

		class DmdConfigurator : public Core::TesterBus::InstrConfigurator {
		public:
			DmdConfigurator();  // A singleton object, throws exception if created otherwise.
			~DmdConfigurator();

			bool isSystem() const { return _validConfig || _realHW; } // Return true if we have a valid system config.
			bool inSimMode() { return !_realHW; }          // 1st. busManager.busDetect()
			bool probe(bool simMode, const Core::TesterBusIf::InstrumentIDMap &simIds);  // 2nd. busManager.probeBus()
			void config(Core::InstrumentConfig::ConfigMode); // 3rd. busManager.configBus()
			void init(); // 4th. busManager.initBus()
			void powerOnReset(Core::HWContext&);

			const Core::TesterBus::UserSystemTranslator &getUserSystemTranslator() const;

			// Used by CMI interface to update unprogrammed instrument IdEeproms.
		    const ModuleMap &getUnconfiguredModules() const { return _unConfiguredModules; };

			void displayConfig(std::ostream &, Core::ConfigDisplay::Flags, std::string const &offs);
			const Cosmos::BitMask &getManagedSlots() const { return _managedInstrs; }
			bool isValid() const;

			// Driver identification for all possible instruments. (used for checking).
			void identifyInstrumentDrivers();

			const std::string & getSystemId() const {return _sysId;}
			const std::string &getSystemTypeName() const;

			Core::TesterBus::EventHandler *createEventHandler(); // Create / return the system eventHandler (singleton).

		private:
			typedef std::vector<DmdPciDevice::PciInfo> PciTable;
			PciTable _pciInfo;
                        LTXC::Diamond::DmdEventHandler *_eventHandler;

			// The raw pci devices wrapped with a claimable device, sorted by bus/slot#/func#.
			typedef std::map<int, DmdPciDevice *> DeviceMap;
			DeviceMap _deviceMap;
			bool _realHW;
			bool _validConfig;

			ModuleMap _unConfiguredModules; // A table of un-handled modules.
			Cosmos::BitMask _managedInstrs; // Instr slot#'s that we manage the bus for.
			CommonSys::PluginFinder _plugins;

			typedef std::map<int, const Core::InstrumentId*> SimIdTable;
			void _installDmdInstr(DmdPciDevice&, const SimIdTable);
			Core::Instrument *_createInstrument(Core::InstrumentModule&, DmdPciDevice&, const Core::InstrumentId*);

			int		imaSlotOffset;

			std::string _sysId; // the serial number of DIBU on slot 9

			//< Disallowed copies of any type.
			DmdConfigurator(DmdConfigurator const &);
			DmdConfigurator &operator=(DmdConfigurator const &);
		};
	}
}
#endif // _DIAMOND_CONFIGURATORS_DMDCONFIGURATOR_H_
