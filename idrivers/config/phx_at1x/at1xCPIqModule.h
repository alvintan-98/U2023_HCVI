#pragma once
/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 * AT1x customization for Phoenix CPIq implementation of the Instrument Bus / StatusMonitor interface
 *
 * NOTE: We are replacing CPIq to get to the RegisterBus to overload the SetResource() interface.
 *
*/
#include "config/infrastructures/PhxInfrastruc/databus/CPInativeModule.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiJTagPort.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CPIqEvents.h"
#include "instrument_generic/jtag/JTagMaster.h"

namespace LTXC {
    namespace Phoenix {
        class AT1xCPIqModule : public CPInativeModule {
        public:
            AT1xCPIqModule(Core::InstrumentInfo const &, InstrumentPciFabric &);
            virtual ~AT1xCPIqModule();

            //---------------------------------------------------------------
            //  All public methods operate on an individual/per-slot/instance.
            //---------------------------------------------------------------
            CpiEventLink &getEventLink() { return _eventLink; }

            // Instanciation support. Issue exceptions once set/allocated.
            void finalizeConstruction(Core::JTagDevice*);

            // Begin of HwProbe, validate JTag chains, will determine Hw existence.
            void validateJTag(Core::HWContext&);

            void displayExtra(Core::HWContext&, std::ostream &str,
                              Core::ConfigDisplay::Flags, const std::string&) const;

        private:
            CPIqEvents _eventLink; // Event Link control for slot.

            Core::JTagMaster _jtagMaster1;
            CpiJTagPort      _jtagPort1A;
            CpiJTagPort      _jtagPort1B;

            Cosmos::Mutex _serialMutexS2;
            Core::JTagMaster _jtagMaster2;
            CpiJTagPort      _jtagPort2A;
            CpiJTagPort      _jtagPort2B;

            Cosmos::Mutex _serialMutexS3;
            Core::JTagMaster _jtagMaster3;
            CpiJTagPort      _jtagPort3A;
            CpiJTagPort      _jtagPort3B;

            Cosmos::Mutex _serialMutexS4;
            Core::JTagMaster _jtagMaster4;
            CpiJTagPort      _jtagPort4A;
            CpiJTagPort      _jtagPort4B;

        private: // Disallow copies of any kind.
            AT1xCPIqModule(AT1xCPIqModule const &);
            AT1xCPIqModule &operator=(AT1xCPIqModule const &);
        };
    }
}
