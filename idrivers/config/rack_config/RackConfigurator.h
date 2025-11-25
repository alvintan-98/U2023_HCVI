#pragma once
/*************************************************************************\
* (c) Copyright 2018      Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  External Rack module support configurator as a TesterBus::InstrConfigurator object.
 *    This is a support configurator, usable (in theory) on any system.
 *    The Configurator as two main responsibilities.
 *      1. Identify available RFe_xxxx devices and
 *          instantiate the associated Instruments.  (could be PCI/USB/GPIB based).
 *       + For un-initialized (non-programmed Id's) assist in
 *          identifying and providing default configuration.
 *
 *      2. Assists in system level management / oversight.
 *
*/
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "externalbus/BusInfo.h"
#include "testerbus/instrument/InstrConfigurator.h"
#include "externalbus/ExternalBusInterface.h"
#include "externalbus/InstrumentIdQuery.h"
#include "externalbus/ExternalInstrument.h"

namespace LTXC {
	namespace ExtRack {
		class RackConfigurator : public Core::TesterBus::InstrConfigurator {
		public:
			RackConfigurator(); // A singleton object, throws exception if created otherwise.
			~RackConfigurator();

			// RS232, USB and GPIB are generic thus base config sim mode only on RFe
			// system sim mode is based on other configurators
			bool inSimMode() {return true; } // 1st. busManager.busDetect()
			bool probe(bool simMode, const Core::TesterBusIf::InstrumentIDMap &simRef);  // 2nd. busManager.probeBus()
			void config(Core::InstrumentConfig::ConfigMode); // 3rd. busManager.configBus()
			void init(); // 4th. busManager.initBus()

			const Core::TesterBus::UserSystemTranslator &getUserSystemTranslator() const;

			void displayConfig(std::ostream&, Core::ConfigDisplay::Flags, const std::string &offs);
			const Cosmos::BitMask &getManagedSlots() const { return _managedInstrs; }

			// Driver identification for all possible instruments. (used for checking).
			void identifyInstrumentDrivers();

			const std::string &getSystemId() const;

		private:
			struct RackInstID {
				Core::InstrumentId const instrId;
				ExtItf::BusInfo const busInfo;
				ExtItf::InstrumentIdQuery const &idQ;
				RackInstID(Core::InstrumentId const &instrId, ExtItf::BusInfo const &busInfo = ExtItf::BusInfo(), ExtItf::InstrumentIdQuery const &id = ExtItf::InstrumentIdQuery("NoNameInstrument")) :
					instrId(instrId), busInfo(busInfo), idQ(id) {}
			};
			typedef std::map<int, RackInstID const> RackInstIDMap;
			RackInstIDMap rackInstIds;
			typedef std::multimap<int, RackInstID const> RackInstIDMMap;
			RackInstIDMMap rackInstIdsDefault; // default Ids to autoprobe

			int _rsFD;   // File descriptor for R&S driver.
			typedef std::map<std::string, Cosmos::BitMask> RackTypeUsedAddressTable;
			// Keeps track of used addresses device numbers on a per-type basis.
			// For example, this will be checked to see if another instrument has already been found at the same GPIB address
			// In the case of serial devices this will ensure only one instrument is registered to a given device number
			RackTypeUsedAddressTable usedAddresses;

			Cosmos::BitMask _managedInstrs;	// Instr slot#'s that we configured.
			CommonSys::PluginFinder _plugins;

			// Slot is Unison slot, not GPIB address
			Core::Instrument *_createInstr(RackInstID const &rinstrId, int slot);
			void probeRfe(int slot, RackInstID const &rinstrId);
			bool probeInstr(int slot, RackInstID const &rinstrId);
			void displayResp(const char *strResponse);
			void updateInstrumentTable(int slot, RackInstID const &rinstrId, const ExtItf::ExternalInstrument& = ExtItf::ExternalInstrument::getNullExtInstr());

			typedef std::map<int, const ExtItf::ExternalInstrument &> ExternalInstrumentTable;
			ExternalInstrumentTable extInstruments;

			// Disallowed copies of any type.
			RackConfigurator(const RackConfigurator&) = delete;
			RackConfigurator &operator=(const RackConfigurator&) = delete;
		};
	}
}
