#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  PMVIx specialized Phoenix CPIn implementation of the Instrument Bus / StatusMonitor interface
 *
*/
#include "config/infrastructures/PhxInfrastruc/databus/CPInativeModule.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiJTagPort.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CPInEvents.h"
#include "instrument_generic/jtag/JTagMaster.h"

namespace LTXC {
    namespace Phoenix {
        class PMVIxBusSM : public CPInativeModule {
        public:
            PMVIxBusSM(Core::InstrumentInfo const &, InstrumentPciFabric &);
            virtual ~PMVIxBusSM();

            //---------------------------------------------------------------
            //  All public methods operate on an individual/per-slot/instance.
            //---------------------------------------------------------------
            CpiEventLink &getEventLink() { return _eventLink; }

            // Instanciation support. Issue exceptions once set/allocated.
            void finalizeConstruction(Core::JTagDevice *);

            // Begin of HwProbe, validate JTag chains, will determine Hw existence.
            void validateJTag(Core::HWContext &);

            void displayExtra(Core::HWContext &, std::ostream &str, Core::ConfigDisplay::Flags, const std::string&) const;

        private:
            CPInEvents _eventLink; // Event Link control for slot.

            Core::JTagMaster _jtagMaster1;
            CpiJTagPort      _jtagPort1A;
            CpiJTagPort      _jtagPort1B;

            Cosmos::Mutex _serialMutexS2;
            Core::JTagMaster _jtagMaster2;
            CpiJTagPort      _jtagPort2A;
            CpiJTagPort      _jtagPort2B;

        private: // Disallow copies of any kind.
            PMVIxBusSM(PMVIxBusSM const &);
            PMVIxBusSM &operator=(PMVIxBusSM const &);
        };
    }
}
