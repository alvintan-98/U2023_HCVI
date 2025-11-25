/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "BusyMonitor.h" // 1st include to assure can build standalone
#include "RootNavigator.h"
#include <iostream>

using namespace LTXC;
using Cosmos::BusyMonitor;

namespace { // Full path tokens so work regardless of current capPath.
	const Cosmos::Token tBsySum("CAP.Core.BusyTracker.Summary");
	const Cosmos::Token tBsySes("CAP.Core.BusyTracker.BusySession");
	const Cosmos::Token tBsyTracker("Core.BusyTracker");
}

//-----------------------------------------------------------------------------
BusyMonitor::BusyMonitor(const std::string &name, double pPrd):
	_tMon(0)
{
	_tMon = new TMonitor(*this, name, pPrd);
}

BusyMonitor::~BusyMonitor()
{
	shutdown();
	if (_tMon) delete _tMon;
}

void BusyMonitor::startup() // Called after sub-class objects fully initialize.
{
	CapConnect::RootNavigator::detectSessionLeader();
	_tMon->startMon();
}

void BusyMonitor::shutdown()
{
	_tMon->disconnect(); // Disconnect thread reference. 
}

//-----------------------------------------------------------------------------
// Runs in thread.
void BusyMonitor::reportStatus(const Cosmos::ConstArrayOfString &servers) 
{
	bool wasLogged(false);
	for(int i(0); i < servers.size(); ++i) {
		BusyStatus &bstat(_priorStatus[servers[i]]);
		if (!bstat.first.valid())
			bstat.first = CapArea::rootArea(tBsyTracker, servers[i], false);

		if (bstat.first.valid()) {
			std::string bsum;
			bstat.first->getS(tBsySum, bsum);
			bool changed(bsum != bstat.second);
			bstat.second = bsum;
			reportStatus(bstat.second, changed, bstat.first);
			wasLogged = true;
		}
	}

	if (!wasLogged) {
		if (servers.size() == 0) {
			reportStatus("", false, CapArea::Pointer());
		}
		else
			reportStatus(("Nonactive CapServer="+servers[0]), true, CapArea::Pointer());
	}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
BusyMonitor::TMonitor::TMonitor(BusyMonitor &par, const std::string &name, double pPrd):
	BasicThread(name),
	_quitMonitor(__FILE__),
	_parent(&par),
	_pollMs((int)(pPrd*1e-3)), // Convert to millseconds
	_wasBusy(false)
{
	if (_pollMs < 100) _pollMs = 500; // Default to 0.5 sec.
}

BusyMonitor::TMonitor::~TMonitor()
{
	shutdown(); // Assure shutdown here before our object data is disposed.
}

void BusyMonitor::TMonitor::startMon() // Called after parent objects are fully initialize.
{
	if (_parent != 0)
		startup();
}

void BusyMonitor::TMonitor::disconnect()
{
	if (isRunning() && (_parent != 0)) {
		Mutex::Lock qlock(_quitMonitor);
		_parent = 0; // Parent only gets cleared in a lock.
		_quitMonitor.signal();
	}
	waitForDone(10);
}

void BusyMonitor::TMonitor::Exec()
{
	_busyCap = CapConnect::RootNavigator::accessSessionLeader(true);

	bool isFirst(true);
	while (isSystemRunning() && (_parent != 0) && _busyCap.valid()) {
		ArrayOfString serverNames;
		_busyCap->getSarray(tBsySes, serverNames, 0,0);

		if ((serverNames.size() > 0) || (_wasBusy) || (isFirst)) {
			Mutex::Lock qlock(_quitMonitor);
			if (isSystemRunning() && (_parent != 0))
				_parent->reportStatus(serverNames);
		}
		_wasBusy = (serverNames.size() > 0);

		MicroSecDelay pollDly(_pollMs*1000);
		Mutex::Lock qlock(_quitMonitor);
		while (isSystemRunning() && (_parent != 0) && !pollDly.isDone())
			_quitMonitor.wait(pollDly);
	}
}

//-----------------------------------------------------------------------------
