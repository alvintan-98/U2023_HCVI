#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
/*! @file
 *
 *  External PXI module support configurator as a TesterBus::InstrConfigurator object.
 *    This is a support configurator, usable (in theory) on any system.
 *    The Configurator as two main responsibilities.
 *      1. Identify available PXI_xxxx devices and
 *          instantiate the associated Instruments.
 *      2. Assists in system level management / oversight.
 *
 */
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "testerbus/instrument/InstrConfigurator.h"
#include <tuple>
#include <map>

namespace LTXC
{
    namespace PxiRack
    {
        class PxiConfigurator: public Core::TesterBus::InstrConfigurator
        {
        public:
            PxiConfigurator();  // A singleton object, throws exception if created otherwise.
            virtual ~PxiConfigurator();

            virtual bool inSimMode() // 1st. busManager.busDetect()
            {
                return simMode;
            }
            virtual bool probe(bool simMode, const Core::TesterBusIf::InstrumentIDMap &simRef);  // 2nd. busManager.probeBus()
            virtual void config(Core::InstrumentConfig::ConfigMode);  // 3rd. busManager.configBus()
            virtual void init();  // 4th. busManager.initBus()

            const Core::TesterBus::UserSystemTranslator &getUserSystemTranslator() const;

            virtual void displayConfig(std::ostream&, Core::ConfigDisplay::Flags, const std::string &offs);
            virtual const Cosmos::BitMask &getManagedSlots() const
            {
                return managedSlots;
            }

            // Driver identification for all possible instruments. (used for checking).
            virtual void identifyInstrumentDrivers();

            virtual const std::string &getSystemId() const;

        private:

            std::string errorString;
            std::tuple<int, std::string, int, int> parseUrl(const std::string& url);
            int probeInstrumentId(int slotNo, LTXC::Core::InstrumentId& instrumentId);

            void dump(LTXC::Core::InstrumentId const & instrumentId) const;
            void dump(LTXC::Core::InstrumentIDMap& instrumentIdMap) const;

            bool probeServers();
            void scan(LTXC::Core::InstrumentIDMap& instrumentIdMap);

            bool simMode;
            std::map<std::string, std::tuple<std::string, std::string, std::string> > knownInstruments;
            std::vector<std::tuple<std::string, int> > knownRacks;
            Cosmos::BitMask managedSlots;    // Instr slot#'s that we configured.
            CommonSys::PluginFinder plugins;

            Core::Instrument *createInstrument(LTXC::Core::InstrumentId const &instrumentId);

            // Disallowed copies of any type.
            PxiConfigurator(const PxiConfigurator&);
            PxiConfigurator &operator=(const PxiConfigurator&);
        };
    }
}
