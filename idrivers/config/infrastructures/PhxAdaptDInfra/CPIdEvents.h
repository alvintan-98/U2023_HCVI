#ifndef _PHOENIX_CPID_EVENT_LINK_H_
#define _PHOENIX_CPID_EVENT_LINK_H_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CPId_Event_Link represent the event connection to the Diamond instrument
 *   from the Phoenix IMA fabric.  It provides the mapping interface between
 *   the Phoenix and Diamond HW capabilities.
 *    
*/
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"
#include "testerbus/hwaccess/HWContext.h"

namespace LTXC
{
	namespace Phoenix {

		class CPIdEvents : public CpiEventLink {
		public:
			CPIdEvents(const Core::InstrumentInfo&, Phoenix::InstrumentPciFabric &instrPci, Core::RegisterBus&, Core::RegisterBus&);
			~CPIdEvents();

			bool localAlign(Core::HWContext&, bool, std::ostream*);
			void defaultSetup(Core::HWContext&);

		private: // Disallow copies of any kind.
			CPIdEvents(const CPIdEvents&);
			CPIdEvents &operator=(const CPIdEvents&);
		};
	}
}
#endif //_PHOENIX_CPID_EVENT_LINK_H_
