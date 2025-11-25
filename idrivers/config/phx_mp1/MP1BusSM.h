#pragma once
/*************************************************************************\
* (c) Copyright 2002-2013 Ltx-Credence Inc, unpublished work.             *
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
#include "config/infrastructures/PhxInfrastruc/databus/CPInativeModule.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiJTagPort.h"
#include "MP1Events.h"
#include "instrument_generic/jtag/JTagMaster.h"

namespace LTXC {
	namespace Phoenix {
		class MP1BusSM : public CPInativeModule {
		public:
			MP1BusSM(Core::InstrumentInfo const &, InstrumentPciFabric &);
			virtual ~MP1BusSM();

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
			MP1Events _eventLink; // Event Link control for slot.

			Core::JTagMaster _jtagMaster1;
			CpiJTagPort      _jtagPort1A;
			CpiJTagPort      _jtagPort1B;

			Cosmos::Mutex _serialMutexS2;
			Core::JTagMaster _jtagMaster2;
			CpiJTagPort      _jtagPort2A;
			CpiJTagPort      _jtagPort2B;

		private: // Disallow copies of any kind.
			MP1BusSM(MP1BusSM const &);
			MP1BusSM &operator=(MP1BusSM const &);
		};
	}
}
