#ifndef _PHOENIX_CPIX_EVENT_LINK_H_
#define _PHOENIX_CPIX_EVENT_LINK_H_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CPIx_Event_Link represent the event connection to the XSeries instrument
 *   from the Phoenix IMA fabric.  It provides the mapping interface between
 *   the Phoenix and Xseries HW capabilities.
 *    
*/
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"
#include "core/testerbus/hwaccess/HWContext.h"

namespace LTXC
{
	namespace Phoenix {

		class CPIxEvents : public CpiEventLink {
		public:
			CPIxEvents(const Core::InstrumentInfo&, Phoenix::InstrumentPciFabric &, Core::RegisterBus&, Core::RegisterBus&);
			~CPIxEvents();

			bool localAlign(Core::HWContext&, bool, std::ostream*);
			void defaultSetup(Core::HWContext&);

		private: // Disallow copies of any kind.
			CPIxEvents(const CPIxEvents&);
			CPIxEvents &operator=(const CPIxEvents&);
		};
	}
}
#endif //_PHOENIX_CPIX_EVENT_LINK_H_
