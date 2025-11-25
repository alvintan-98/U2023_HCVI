#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

/*! @file
 *
 *  Xseries system Configurator as a TesterBus::InstrConfigurator object.
 *    The Configurator has two main responsibilities.
 *      1. Identify available Xseries::HSS devices and 
 *          instantiate the associated Xseries Instruments.
 *       + For un-initialized (non-programmed Id's) assist in 
 *          identifying and providing default configuration.
 *
 *    For the Xseries system the physical HSS hardware is 
 *     contained on the SBI board.
 *
 *   For the initial configuration, processing proceeds as:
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
#include "XseriesRegisterBus.h"
#include "XseriesHugeBus.h"
#include "XseriesEventHandler.h"

namespace LTXC
{
	namespace Xseries {

		class XseriesConfigurator : public Core::TesterBus::InstrConfigurator {
			std::string _systemTypeName; // CX, EX, etc

            void hwDetect();
		public:
			XseriesConfigurator();  // A singleton object, throws exception if created otherwise.
			~XseriesConfigurator();

			const Core::TesterBus::UserSystemTranslator &getUserSystemTranslator() const;
			const std::string &getSystemTypeName() const;

			bool isSystem() const; // Return true if we have a valid system config.
			bool inSimMode() { return !_realHW; }          // 1st. busManager.busDetect()
			bool probe(bool simMode, const Core::TesterBusIf::InstrumentIDMap &simIds);  // 2nd. busManager.probeBus()
			void config(Core::InstrumentConfig::ConfigMode); // 3rd. busManager.configBus()
			void init(); // 4th. busManager.initBus()
			void powerOnReset(Core::HWContext&);

			// Used by CMI interface to update unprogrammed instrument IdEeproms.
			const ModuleMap &getUnconfiguredModules() const { return _unConfiguredModules; };

			void displayConfig(std::ostream &, Core::ConfigDisplay::Flags, std::string const &offs);
			const Cosmos::BitMask &getManagedSlots() const { return _managedInstrs; }
			bool isValid() const;

			// Driver identification for all possible instruments. (used for checking).
			void identifyInstrumentDrivers();

			const std::string & getSystemId() const {return _sysId;}
			Core::TesterBus::EventHandler *createEventHandler(); // Create / return the system eventHandler (singleton).

		private:
			bool         _realHW;
			bool         _validConfig;
			unsigned int _backplaneCount;

			// _DetectedSlots responded to a write/read/restore of a single bit in a single register.
			// (created before reading the eeproms)
			Cosmos::BitMask _DetectedSlots;

			// _recognizedMap contains the board names,
			// after reading the eeproms and looking up the part numbers.
			typedef std::map<int, std::string> RecognizedMap;
			RecognizedMap _recognizedMap;

			// The purpose of these maps is to maintain pointers to each
			// allocated bus object, so unused bus objects are not treated as
			// memory leaks.
			std::map<int, XseriesRegisterBus *> bigBusMap;
            XseriesHugeBus    *_rawHugeBus;
            Core::RegisterBus *_systemHugeBus;
			// _unConfiguredModules contains the InstrumentID information,
			// for boards with unrecognized (future) part numbers,
			// or boards with unprogrammed EEprom's.
			ModuleMap _unConfiguredModules; // A table of un-handled modules.  
			Cosmos::BitMask _managedInstrs; // Instr slot#'s that we manage the bus for.
			CommonSys::PluginFinder _plugins;

			typedef std::map<int, Core::InstrumentId> SimIdTable; // SimIdTable[slot] = instrID;
			void _installXseriesInstr(int slot, const SimIdTable);
			Core::Instrument *_createInstrument(Core::InstrumentModule&, Core::RegisterBus&, Core::RegisterBus&, const Core::InstrumentId*);

			std::string _sysId; // the serial number of BACKPLANE on slot 0
			LTXC::Xseries::XseriesEventHandler *_eventHandler;

			//< Disallowed copies of any type.
			XseriesConfigurator(XseriesConfigurator const &);
			XseriesConfigurator &operator=(XseriesConfigurator const &);
		};
	}
}

