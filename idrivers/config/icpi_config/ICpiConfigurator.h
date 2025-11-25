#ifndef _ICPISUPPORT_CONFIGURATORS_ICPICONFIGURATOR_H_
#define _ICPISUPPORT_CONFIGURATORS_ICPICONFIGURATOR_H_
/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  ICpiSupport::Independent CPI Configurator:
 *    This is a support configurator, usable (in theory) on any system.
 *    The Configurator as two main responsibilities.
 *      1. Identify independent Phoenix::CPI devices and 
 *          instantiate the associated Instruments.
 *       + For un-initialized (non-programmed Id's) assist in 
 *          identifying and providing default configuration.
 *
 *      2. Assists in system level Pci management / oversight.
 *
*/
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "core/testerbus/instrument/InstrConfigurator.h"
#include "config/infrastructures/PhxInfrastruc/configurator/CpiDevTree.h"

namespace LTXC
{
	namespace ICpiSupport {

		class ICpiConfigurator : public Core::TesterBus::InstrConfigurator {
		public:
		    ICpiConfigurator();  // A singleton object, throws exception if created otherwise.
		    ~ICpiConfigurator();

		    bool inSimMode(); // 1st. busManager.busDetect()
		    bool probe(bool simMode, const Core::TesterBusIf::InstrumentIDMap &simIDs);  // 2nd. busManager.probeBus()
		    void config(Core::InstrumentConfig::ConfigMode); // 3rd. busManager.configBus()
		    void init(); // 4th. busManager.initBus()
			void powerOnReset(Core::HWContext&);

			const Core::TesterBus::UserSystemTranslator &getUserSystemTranslator() const;

			// Used by CMI interface to update unprogrammed instrument IdEeproms.
		    const ModuleMap &getUnconfiguredModules() const { return _unConfiguredModules; };

		    void displayConfig(std::ostream&, Core::ConfigDisplay::Flags, const std::string &offs);
			const Cosmos::BitMask &getManagedSlots() const { return _managedInstrs; }
		    bool isValid() const;

			// Driver identification for all possible instruments. (used for checking).
			void identifyInstrumentDrivers();

			const std::string &getSystemId() const;

		private:
			bool _validConfig;
			const Phoenix::ClaimablePciDevice::PciMap *_deviceMap;
		    ModuleMap _unConfiguredModules; // A table of un-handled modules.
			Cosmos::BitMask _managedInstrs;	// Instr slot#'s that we manage the bus for.
			CommonSys::PluginFinder _plugins;

			bool _installInstr(Phoenix::ClaimablePciDevice&, const Phoenix::CpiDevTree::SimIDTable&);

		private: //< Disallowed copies of any type.
		    ICpiConfigurator(const ICpiConfigurator&);
		    ICpiConfigurator &operator=(const ICpiConfigurator&);
		};
	}
}

#endif // _ICPISUPPORT_CONFIGURATORS_ICPICONFIGURATOR_H_
