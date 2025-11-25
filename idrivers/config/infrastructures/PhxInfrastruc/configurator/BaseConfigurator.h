#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix system Configurator as a TesterBus::InstrConfigurator object.
 *    The Configurator as two main responsibilities.
 *      1. Identify available Phoenix::PCI devices and 
 *          instantiate the associated Phoenix Instruments.
 *       + For un-initialized (non-programmed Id's) assist in 
 *          identifying and providing default configuration.
 *
 *      2. Assists in system level Pci management / oversight.
 *       + this includes IMA Sima / Mima corrodination 
 *          between multiple system modules.
 *
 *    For the Phoenix system the physical PCI hardware is 
 *     contained on the THCTL instrument in a PciFabric module.
 *
 *     The PciFabric module provided to the THCTL from the 
 *     PciConfigurator, allowing the PciConfigurator the ability
 *     directly create and manage the PciFabric with minimal impact
 *     on the standard instrument capabilities of the THCTL itself.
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
 *           + check for any PCI detected CPIn/CPUd/CPIx instrument.
 *
 *         for active/available configurators, 
 *           configurate available instrument in sim/real mode.
 *
 *         for active/available configurators, 
 *           perform any non-InstrumentTable related bus initialization needed 
 *
 *         for active/available configurators, 
 *           report any non-InstrumentTable related communication errors.
*/
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "testerbus/instrument/InstrConfigurator.h"
#include "config/infrastructures/PhxInfrastruc/configurator/CpiDevTree.h"
#include "config/infrastructures/PhxInfrastruc/configurator/PciFabric.h"

namespace LTXC
{
	namespace Phoenix {
		class InstrumentPciFabric;
		class PciFabric;
		class ImaEventFabric;

		class BaseConfigurator : public Core::TesterBus::InstrConfigurator {
		public:
		    enum { MaxLogicalSlotsPerCage = Phoenix::PciFabric::IMA_BucketSlotSize };

		    // Phoenix translator
		    class PhoenixTranslator : public Core::TesterBus::UserSystemTranslator {
                const int _maxPhysicalSlotsPerCage;
		    public:
                PhoenixTranslator(int maxPhysSlot);
                ~PhoenixTranslator();

                int user2systemSlot(int slotu) const { return slotu; }
                int system2userSlot(int slots, bool allowLoadBoard = false) const {
                    // return -1 for UTL unsupported boards such as backplane, and conditionally loadboard
                    return ((slots % MaxLogicalSlotsPerCage) == 31 ||
                            (!allowLoadBoard && (slots >= 240 && slots <= 255))) ? -1 : slots;
                }
                int systemSlot2physicalCageSlot(int slots, int &cage) const {
                    cage = slots / MaxLogicalSlotsPerCage;
                    // SPR167159:  do not translate Phx slots in virtual cage 6 and 7.
                    if (slots >= 192) return slots;
                    else return slots % MaxLogicalSlotsPerCage;
                }
                int physicalCageSlot2systemSlot(int cage, int slotp) const { return cage * MaxLogicalSlotsPerCage + slotp; }
                int getMaxPhysicalCages() const;
                int getMaxPhysicalSlots() const { return getMaxPhysicalCages() * getMaxPhysicalSlotsPerCage(); }
                int getMaxPhysicalSlotsPerCage() const { return _maxPhysicalSlotsPerCage; }
                int getMaxLogicalSlotsPerCage() const { return MaxLogicalSlotsPerCage; }
		      
                PhoenixTranslator(const PhoenixTranslator&) = delete; // No copies.
                PhoenixTranslator &operator=(const PhoenixTranslator&) = delete; // No assignment.
		    };

            // A singleton object, throws exception if created otherwise.
		    BaseConfigurator(Cosmos::PooledString &cfgName1, Cosmos::PooledString &cfgName2, const std::string &sysName);
		    virtual ~BaseConfigurator();

		    bool isSystem() const; // Return true if we have a valid system config.
		    bool inSimMode(); // 1st. busManager.busDetect()
		    virtual bool probe(bool simMode, const Core::TesterBusIf::InstrumentIDMap &simIDs);  // 2nd. busManager.probeBus()
		    void config(Core::InstrumentConfig::ConfigMode); // 3rd. busManager.configBus()
		    void init(); // 4th. busManager.initBus()
            void setupRegisterBroadcast(); // 5th. At end of ResourceSetup setupBroadcast capability.
		    void powerOnReset(Core::HWContext&);

		    virtual const Core::TesterBus::UserSystemTranslator &getUserSystemTranslator() const = 0;

			// Used by CMI interface to update unprogrammed instrument IdEeproms.
		    const ModuleMap &getUnconfiguredModules() const { return _unConfiguredModules; };

		    void displayConfig(std::ostream&, Core::ConfigDisplay::Flags, const std::string &offs);
			const Cosmos::BitMask &getManagedSlots() const { return _managedInstrs; }
		    bool isValid() const;

			// Timing / execution support interfaces required for a System Configurator.
			Core::TesterBus::EventHandler *createEventHandler(); // Create / return the system eventHandler (singleton).
			double getMasterClockFreq();              // Return the current programmed frequency.
			int64_t getMasterClockTicks();              // Return the current programmed frequency in terms of #ticks away from 20nS.
			double establishSystemClockFreq(double reqFreq); // Validate / normalize the request frequency.
			void setMasterClockFreq(double freq, int64_t ticks);     // Program the established frequency.

			// Driver identification for all possible instruments. (used for checking).
			void identifyInstrumentDrivers();

			const std::string & getSystemId() const {return _sysId;}
			const std::string &getSystemTypeName() const { return _sysName; }

		    BaseConfigurator(const BaseConfigurator&) = delete; // No copies
		    BaseConfigurator &operator=(const BaseConfigurator&) = delete; // No assignment

		protected:
			virtual void stuffSimSystemInfo(const CpiDevTree::SimIDTable&, const Cosmos::BitMask& imaMap) = 0;
			virtual bool hasSimFabric(const CpiDevTree::SimIDTable&, const Cosmos::BitMask& imaMap) = 0;
			virtual bool hasFabricDevice(const ClaimablePciDevice::PciMap&) = 0;
			virtual PciFabric *newFabric() = 0;

            // Allow subclass to add unclaimed handlers.
			virtual bool registerUnclaimedPciDevice(ClaimablePciDevice&, Core::InstrumentModule *m=0);

		private:
			ImaEventFabric &_getEventFabric();
			bool _registerUnprogrammedCpi(PciFabric&, int imaSlot);
			Core::Instrument *_installImaInstr(PciFabric&, int imaSlot, const CpiDevTree::SimIDTable&,
							   const std::string&);
			Core::Instrument *_installTestInstr(ClaimablePciDevice&, const Core::InstrumentId*);
			Core::Instrument *_createInstrument(Core::InstrumentModule&, InstrumentPciFabric&, 
							    const Core::InstrumentId*);

			Cosmos::BitMask _managedInstrs;	// Instr slot#'s that we manage the bus for.
			std::vector<PciFabric*> _imaTable;
			bool _validConfig;
			const ClaimablePciDevice::PciMap *_deviceMap;
			ImaEventFabric *_eventFabric;
			CommonSys::PluginFinder _plugins;
			std::string _sysName; // the system type name (DMDx or Osprey)
			bool _dmdx; // True if valid DMDx IMA switch found
			ModuleMap _unConfiguredModules; // A table of un-handled modules.
			std::string _sysId; // the serial number of BACKPLANE on slot 31
		};
	}
}
