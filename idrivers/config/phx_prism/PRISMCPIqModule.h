#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 * PRISM customization for Phoenix CPIq implementation of the Instrument Bus / StatusMonitor interface
 *
 * NOTE: We are replacing CPIq to get to the RegisterBus to overload the SetResource() interface.
 *
*/
#include "config/infrastructures/PhxInfrastruc/databus/CPInativeModule.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiJTagPort.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CPIqEvents.h"
#include "core/instrument_generic/jtag/JTagMaster.h"

namespace LTXC {
    namespace PHX_PRISM {
        class PRISMCPIqModule : public Phoenix::CPInativeModule {
        public:
            PRISMCPIqModule(Core::InstrumentInfo const &, Phoenix::InstrumentPciFabric &);
            virtual ~PRISMCPIqModule();

            //---------------------------------------------------------------
            //  All public methods operate on an individual/per-slot/instance.
            //---------------------------------------------------------------
            Phoenix::CpiEventLink &getEventLink() { return _eventLink; }

            // Instanciation support. Issue exceptions once set/allocated.
            void finalizeConstruction(Core::JTagDevice*);

            // Begin of HwProbe, validate JTag chains, will determine Hw existence.
            void validateJTag(Core::HWContext&);

            void displayExtra(Core::HWContext&, std::ostream &str,
                              Core::ConfigDisplay::Flags, const std::string&) const;

            static const XDB::RegisterTable &seg0Regs();
            static const XDB::RegisterTable &seg1Regs();
            static const XDB::RegisterTable &seg2Regs();
            static const XDB::RegisterTable &seg3Regs();
            static const XDB::RegisterTable &seg4Regs();
            static const XDB::RegisterTable &cpldRegs();

        private:
            Phoenix::CPIqEvents _eventLink; // Event Link control for slot.

            Core::JTagMaster _jtagMaster1;
            Phoenix::CpiJTagPort _jtagPort1A;
            Phoenix::CpiJTagPort _jtagPort1B;

            Cosmos::Mutex _serialMutexS2;
            Core::JTagMaster _jtagMaster2;
            Phoenix::CpiJTagPort _jtagPort2A;
            Phoenix::CpiJTagPort _jtagPort2B;

            Cosmos::Mutex _serialMutexS3;
            Core::JTagMaster _jtagMaster3;
            Phoenix::CpiJTagPort _jtagPort3A;
            Phoenix::CpiJTagPort _jtagPort3B;

            Cosmos::Mutex _serialMutexS4;
            Core::JTagMaster _jtagMaster4;
            Phoenix::CpiJTagPort _jtagPort4A;
            Phoenix::CpiJTagPort _jtagPort4B;

        private: // Disallow copies of any kind.
            PRISMCPIqModule(PRISMCPIqModule const &) = delete;
            PRISMCPIqModule &operator=(PRISMCPIqModule const &) = delete;
        };
    }
}
