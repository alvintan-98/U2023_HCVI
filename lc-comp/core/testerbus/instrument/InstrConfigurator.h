#ifndef _CORE_TESTERBUS_INSTRCONFIGURATOR_H_
#define _CORE_TESTERBUS_INSTRCONFIGURATOR_H_
/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  InstrConfigurator / BusManager by bus type.
 *    A silo based object which configures Instruments.
 *    Allows various instrument classes to be supported,
 *    each having there own configurator object.
 *
 *    Processing procedes as:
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
 *
 *         for active/available configurators, 
 *           perform any non-InstrumentTable related bus initialization needed 
 *
 *         for active/available configurators, 
 *           report any non-InstrumentTable related communication errors.
 * 
 *  example::
 *     Phoenix configurator checks for any PCI detected 
 *       CPIn/CPUd/CPIx instrument.
 *       We could have separate x/d/n configurators, but no reason to.
 *
*/
#include "testerbus/manager/TesterBusIf.h"
#include "cosmlib/silo/SiloFactoryInterface.h"
#include <string>

namespace LTXC
{
	namespace Cosmos { class Silo; }
	namespace Core {
		class InstrumentModule;	// To support unconfigured modules.

		namespace TesterBus {
			class EventHandler;
			class ErrorStatus;

			class InstrConfigurator : public Cosmos::SiloFactoryInterface {
				const std::string _strName; 
			public:
				InstrConfigurator(const Cosmos::PooledString &name, const Cosmos::PooledString &cName);
				virtual ~InstrConfigurator();

				static Cosmos::Silo &getSilo();

				virtual bool inSimMode()         =0; // 1st. busManager.busDetect()
				virtual bool probe(bool simMode, TesterBusIf::InstrumentIDMap const &simInstrIDs) =0; // 2nd. busManager.probeBus()
				virtual void config(Core::InstrumentConfig::ConfigMode) =0; // 3rd. busManager.configBus()
				virtual void   init()            =0; // 4th. busManager.initBus()
				virtual void setupRegisterBroadcast() {} // 5th. At end of ResourceSetup setupBroadcast capability.

				//  SystemConfigurator: Can only be 1 for any given system.
				//    System configurator is required to create the event handler.
				virtual bool isSystem() const { return false; }
				virtual EventHandler *createEventHandler() { return 0; } 

				//----------------------------------------------------------------
				// If the system/hw supports powerOn reset.  Should be followed by CAP.Config.Reset=SystemInitialize.
				//  Settling delay from the reset is returned in the HWContext so configurators
				//  do not have to wait on one-another.  BusManager will wait once for all to complete.
				virtual void powerOnReset(HWContext&) {}

				// Check and report (then clear) any communication errors that
				//  will not be handled by the instruments themselves.
				virtual bool checkAndClearStatus(ErrorStatus&) { return false; }

				//--------------------------------------------------------
				virtual double getMasterClockFreq() { return -1; } // required on system Config, even if fixed.
				virtual int64_t getMasterClockTicks() { return 0; } // required on system Config, even if fixed.
				virtual double establishSystemClockFreq(double reqFreq) { return -1; } // required on system Config.
				virtual void setMasterClockFreq(double freq, int64_t ticks) { } // Called with established value.
				virtual void setupSiteMapping(const Cosmos::BitMask &allSites) { }
				virtual void setProcessingMode(ProcessingMode) { }

				//--------------------------------------------------------
				virtual void displayConfig(std::ostream&, Core::ConfigDisplay::Flags, 
										   const std::string &offs) {}

				virtual const Cosmos::BitMask &getManagedSlots() const =0;
				// Configurators are default as valid, though they many not have any content.
				virtual bool isValid() const { return true; }

				virtual const UserSystemTranslator &getUserSystemTranslator() const {
					return getDefaultUserSystemTranslator(); }

				static const UserSystemTranslator &getDefaultUserSystemTranslator();

				typedef std::map<int, InstrumentModule*> ModuleMap;
				virtual const ModuleMap &getUnconfiguredModules() const;

				const std::string &name() const { return _strName; }
				virtual const std::string &getSystemTypeName() const { return _strName; }

				virtual const std::string &getSystemId() const = 0;

				// Interface to have the configurator identify the associated user-level drivers.
				//  Calls the underlying instrumentFactory identifyDriver interface.
				//  Usage model is to identify all system driver information to support possible
				//   cross system checking when making program changes and requesting full validation.
				virtual void identifyInstrumentDrivers() { }

			private: //< Disallowed copies of any type.
				InstrConfigurator(const InstrConfigurator&);
				InstrConfigurator &operator=(const InstrConfigurator&);
			};
		}
	}
}

#endif // _CORE_TESTERBUS_INSTRCONFIGURATOR_H_

