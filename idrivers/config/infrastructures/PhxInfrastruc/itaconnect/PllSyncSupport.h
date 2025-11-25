#pragma once
/*************************************************************************\
* (c) Copyright 2024-2024, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  ITA generic driver definition for Instrument PllSync support
 *   Proviudes PllSync support for whole system, needed generically for instancing setups.
 *
 *   Instruments needing PllSync support for PllReset and MoonAlignment will need
 *    to subclass this object and register it during the instrument Config process.
 *
 *   The ITA interface will catch the Cap call and interate across all current Cap Context resources.
 *     It will serially call the associated capCall for each registered instrument type.
 *     If threading is expected, the underlying implementations will need to provide this for each cap call.
 *      NOTE: For driver(object) setting calls, threading should not be performed 
 *            as the setting call should be on the order on nano-seconds.  
 *     Threading adds atleast 10-15us per threaded item so only action functions should be threaded.
 *
*/
#include "testerbus/itacap/ItaFactory.h"

namespace LTXC
{
	namespace Phoenix {
		namespace ItaConnect {
			//-----------------------------------------------------------------------
			// PllSyncSupport Ita driver
			class PllSyncSupport : public Core::ItaDriver {
			public:
				virtual void invokePllReset(const Cosmos::Token&, Core::ItaContext&) { }
                virtual void getPllCheck(const Cosmos::Token&, bool &, Core::ItaContext&) { }

				class Factory : public Core::ItaFactory {
				protected:
					virtual ~Factory();
					Factory(Core::InstrumentTypeInfo&);

				public:
					virtual const Cosmos::CapImpl::DriverDesc &getDescription() const;
					virtual PllSyncSupport *driverTokenHandler(Core::ItaContext&, Core::TesterBus::ItaCallBack*) =0;
					virtual void doInit(Core::ItaContext&);
					virtual void doReset(Core::ItaContext&);

					void initPll(Core::HWContext&); // Helper class to allow direct usage from instrument.

					Factory(const Factory&) = delete; // No copies
					Factory &operator=(const Factory&) = delete; // No assignment.
				};
				PllSyncSupport(const PllSyncSupport&) = delete;
				PllSyncSupport &operator=(const PllSyncSupport&) = delete;

			protected:
				virtual ~PllSyncSupport(); // Only deletable by baseClass destroy method.
				PllSyncSupport(Factory&);
			};
		}
	}
}
