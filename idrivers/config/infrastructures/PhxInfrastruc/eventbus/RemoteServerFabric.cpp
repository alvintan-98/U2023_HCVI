/*************************************************************************\
* (c) Copyright 2010-2023, Cohu Inc, unpublished work.                    *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  All use, disclosure, and/or           *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.  All Rights Reserved.                                        *
\*************************************************************************/
#include "RemoteServerFabric.h" // Assure can compile standalone
#include "RemoteEventHandler.h"
#include "cosmlib/numeric/EngValue.h"
//#include "cap/worker/capconnect/RootNavigator.h"

using namespace LTXC;
using Phoenix::RemoteServerFabric;

//----------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _tMstrClk("MasterClock");
	const Cosmos::Token _tMstrTck("MasterTick");
}

//----------------------------------------------------------------------------------------------
RemoteServerFabric::RemoteServerFabric(ImaEventFabric &fab):
    ImaEventFabric(fab.getInstrInfo()), _lclFabric(fab)
{
    //Cosmos::CapConnect::RootNavigator::detectSessionLeader(); // FIXME should not be needed here.
    //_sysEventFab = Cosmos::CapConnect::RootNavigator::accessSessionLeader();
    //_sysEventFab->setAreaName("TesterBus");
}

RemoteServerFabric::~RemoteServerFabric()
{
}


void RemoteServerFabric::setPciFabric(PciFabric &fab)
{
    ImaEventFabric::setPciFabric(fab);
    _lclFabric.setPciFabric(fab);
}

void RemoteServerFabric::setClkRefFreq(double freq, int64_t ticks, bool)
{
    try {
        RemoteEventHandler::CapLocker().getCap().cacheLL(_tMstrTck, ticks);
        RemoteEventHandler::CapLocker().getCap().setD(_tMstrClk, freq);
    }
    catch(...) {
        COSMOS_THROW(Cosmos::RuntimeError,
                     "RemoteServerFabric::setClkRefFreq error setting frequency",
                     "Remote Server: cmiServer not responding");
    }
}

double RemoteServerFabric::getClkRefFreq()
{
    try {
        double freq;
        RemoteEventHandler::CapLocker().getCap().getD(_tMstrClk, freq);
        return freq;
    }
    catch(...) {
        COSMOS_THROW(Cosmos::RuntimeError,
                     "RemoteServerFabric::getClkRefFreq error getting frequency",
                     "Remote Server: cmiServer not responding");
    }
}

int64_t RemoteServerFabric::getClkRefTicks()
{
    try {
        LTXC::Cosmos::long64 ticks = 0;
        RemoteEventHandler::CapLocker().getCap().getLL(_tMstrTck, ticks);
        return static_cast<int64_t>(ticks);
    }
    catch(...) {
        COSMOS_THROW(Cosmos::RuntimeError,
                     "RemoteServerFabric::getClkRefTicks error getting frequency",
                     "Remote Server: cmiServer not responding");
    }
}

Core::TesterBus::EventHandler &RemoteServerFabric::getHandler()
{
    return RemoteEventHandler::getHandler();
}

//----------------------------------------------------------------------------------------------

double RemoteServerFabric::validateClkRefFreq(double reqFreq)
{
    return _lclFabric.validateClkRefFreq(reqFreq); // SW calc only, ok to do local.
}

bool RemoteServerFabric::checkAlignment(Core::HWContext &hwc, Core::ConfigDisplay::Flags flgs)
{
    // Checks alignment on local slots. 
    // NOTE:: Will have collision on shared slots if multiple processes execute checkAlignment at same time.
    // At time of RemoteServerFabric implementation, nothing uses this API other than the master clock programming
    // and system reset routines which should be running on the session leader anyway.  So no protection added.
    return _lclFabric.checkAlignment(hwc, flgs);
}

//----------------------------------------------------------------------------------------------
