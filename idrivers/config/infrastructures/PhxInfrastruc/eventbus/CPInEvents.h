#ifndef _PHOENIX_CPIN_EVENT_LINK_H_
#define _PHOENIX_CPIN_EVENT_LINK_H_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CPIn_Event_Link represent the event connection to the Phoenix instrument
 *   from the CPIn interface.  It provides the mapping interface from the
 *   CPIn to the dynamically configured instrument capabilities.
 *    
*/
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/ImaEvent.h"
#include "testerbus/hwaccess/HWContext.h"

namespace LTXC
{
	namespace Phoenix {

		class CPInEvents : public CpiEventLink {
		protected:
			virtual bool _segAlign(Core::HWContext&, int, std::ostream*);
		public:
			CPInEvents(const Core::InstrumentInfo&, Phoenix::InstrumentPciFabric&, Core::RegisterBus&, Core::RegisterBus&, Core::RegisterBus&);
			~CPInEvents();

			bool localAlign(Core::HWContext&, bool, std::ostream*);
			void defaultSetup(Core::HWContext&);

		private: // Disallow copies of any kind.
			CPInEvents(const CPInEvents&);
			CPInEvents &operator=(const CPInEvents&);
		};
	}
}
#endif //_PHOENIX_CPIN_EVENT_LINK_H_









