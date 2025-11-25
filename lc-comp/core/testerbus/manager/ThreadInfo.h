#ifndef _CORE_TESTERBUS_THREADINFO_H_
#define _CORE_TESTERBUS_THREADINFO_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *   Per-thread TesterBus data.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "testerbus/hwaccess/HWContext.h"

//----------------------------------------------------------------------------
namespace LTXC
{
	namespace Core {
		class EventFolder;

		namespace TesterBus {

			class ThreadInfo {
			public:
				pthread_t                  getId() const { return _threadId; }

				const Cosmos::BitMask     &getSites() const { return _sites; }
				const Cosmos::BitMask &getSiteRsrcs() const { return _siteRsrcList; }
				unsigned int          getSiteUpdCnt() const { return _siteUpdCount; }
				HWContext             &getHWContext()       { return _threadHWC; }
				Cosmos::MicroSecDelay   &getHwDelay()       { return _threadHWC.usDelay(); }

				//---------------------------------------------------------------
				// The _activeEvent(Folder)s are only valid during an active
				//   test execution environment.  Folders can accumulate 
				//   with various register/release cycles.
				//  Empty entries may exist in the table.
				typedef std::vector<const EventFolder*> ActiveEvents;
				const ActiveEvents &getActiveEvents() const { return _activeEvents; }
				const EventFolder *findEventFolder(const std::string&) const;

				unsigned int    getActivityCount() const { return _activityCount; }
				// Updated from the regBus driver to indicate thread is Hw active.
				void bumpActivityCount() { ++_activityCount; }

			private:
				friend class BusManager;
				ThreadInfo(pthread_t tid);
				~ThreadInfo();

				void accumEventFolder(const EventFolder&, bool add);
				void setSiteMask(const Cosmos::BitMask &siteMask, 
								 const Cosmos::BitMask &rsrcList);

				//---------------------------------------------------------------
				const pthread_t _threadId; // ThreadId at point of creation.
				//---------------------------------------------------------------
				// Last programmed site setup for this thread.
				Cosmos::BitMask _sites;
				Cosmos::BitMask _siteRsrcList;
				unsigned int    _siteUpdCount;

				//---------------------------------------------------------------
				// The default Thread HWC, for usage as needed.
				//  It contains the built up "global" delay for this thread.
				HWContext _threadHWC;

				unsigned int _activityCount;

				ActiveEvents _activeEvents;

				//---------------------------------------------------------------
				// Disallow copying of any type.
				ThreadInfo(const ThreadInfo&);
				ThreadInfo &operator=(const ThreadInfo&);
			};
		}
	}
}
#endif // _CORE_TESTERBUS_THREADINFO_H_
