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
 *  Phoenix CPIn implementation of the Instrument Bus / StatusMonitor interface
 *
*/
#include "CPInativeModule.h"
#include "CpiJTagPort.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CPInEvents.h"
#include "instrument_generic/jtag/JTagMaster.h"

namespace LTXC {
	namespace Phoenix {
		class CPInModule : public CPInativeModule {
		public:
			CPInModule(Core::InstrumentInfo const &, InstrumentPciFabric &, std::string const &name = "CPIn");
			virtual ~CPInModule();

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
			CPInEvents _eventLink; // Event Link control for slot.

			Core::JTagMaster _jtagMaster1;
			CpiJTagPort      _jtagPort1A;
			CpiJTagPort      _jtagPort1B;

			Cosmos::Mutex _serialMutexS2;
			Core::JTagMaster _jtagMaster2;
			CpiJTagPort      _jtagPort2A;
			CpiJTagPort      _jtagPort2B;

		private: // Disallow copies of any kind.
			CPInModule(CPInModule const &);
			CPInModule &operator=(CPInModule const &);
		};
	}
}
