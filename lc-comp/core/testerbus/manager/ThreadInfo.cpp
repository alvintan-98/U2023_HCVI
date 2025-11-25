/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ThreadInfo.h" // 1st include to assure can build standalone
#include "testerbus/eventbus/EventFolder.h"

using namespace LTXC;
using Core::TesterBus::ThreadInfo;

//-----------------------------------------------------------------------------
ThreadInfo::ThreadInfo(pthread_t tid):
	_threadId(tid), _siteUpdCount(0), _activityCount(0)
{
}

//-----------------------------------------------------------------------------
ThreadInfo::~ThreadInfo()
{
}

//-----------------------------------------------------------------------------
void ThreadInfo::accumEventFolder(const Core::EventFolder &events, bool add)
{
	int i(_activeEvents.size()), j(-1);
	while (--i >= 0)			// Find index in table if it exists.
		if (_activeEvents[i] == &events) break;
		else if ((j < 0) && (_activeEvents[i] == 0)) j = i;

	if (add) {
		if (i >= 0) return;		// Already in table, done.

		if (j >= 0) _activeEvents[j] = &events;
		else { // Pre-alloc 16 spots to keep from thrashing on initial startup.
			if (_activeEvents.empty()) _activeEvents.reserve(16);
			_activeEvents.push_back(&events);
		}
	}
	else if (i >= 0)
		_activeEvents[i] = 0; // Eliminate reference but do not release table storage.
}

const Core::EventFolder *ThreadInfo::findEventFolder(const std::string &name) const
{
	for(int i(_activeEvents.size()); --i >= 0; ) {
		const Core::EventFolder *ef(_activeEvents[i]);
		if ((ef != 0) && (ef->getName() == name))
			return ef;
	}
	return 0;					// Folder not in active list.
}

//-----------------------------------------------------------------------------
void ThreadInfo::setSiteMask(const Cosmos::BitMask &siteMask, 
							 const Cosmos::BitMask &rsrcList)
{
	if ((_sites        != siteMask) ||
		(_siteRsrcList != rsrcList)) {
		_siteUpdCount++; // Set new info and updatecount.
		_sites        = siteMask; // Set new site mask
		_siteRsrcList = rsrcList; // and new RsrcList
	}
}

//-----------------------------------------------------------------------------
