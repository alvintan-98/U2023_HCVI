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
 *  CPIq_Event_Link represent the event connection to the Phoenix instrument
 *   from the CPIq interface.  It provides the mapping interface from the
 *   CPIq to the dynamically configured instrument capabilities.
 *    
*/
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"
#include "testerbus/hwaccess/HWContext.h"

namespace LTXC {
	namespace Phoenix {
		class CPIqEvents : public CpiEventLink {
			bool _segAlign(Core::HWContext&, int, std::ostream*);
		public:
			CPIqEvents(const Core::InstrumentInfo&, Phoenix::InstrumentPciFabric &, Core::RegisterBus&, Core::RegisterBus&, Core::RegisterBus&, Core::RegisterBus&, Core::RegisterBus&);
			~CPIqEvents();

			bool localAlign(Core::HWContext&, bool, std::ostream*);
			void defaultSetup(Core::HWContext&);

		private: // Disallow copies of any kind.
			CPIqEvents(CPIqEvents const &);
			CPIqEvents &operator=(CPIqEvents const &);
		};
	}
}
