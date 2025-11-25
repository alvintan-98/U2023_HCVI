/*************************************************************************\
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/* 
 Dll initializer providing an orderly initialization of this 
  DLL's code prior to live code running.
  For any dependent libraries, add your initialization and shutdown 
  calls to the methods:
     DoDllLoadInit(): called at DllLoad time.
        Runs after all static initializers are called for 
        the Dll's contained object files

     CleanupOnExit(): called at Process shutdown time.
        Runs before the static destructors are called for 
        the Dll's contained object files

  ** The way this is controlled is through the 
     Dll linking process by the makefile.  For the g++ linker this
     means this object needs to be the FIRST in the Dll link list.

  ** To verify, add the following StaticIniter to any file 
     to see the construction/destruction order.

    class StaticInit {
	    const std::string _name;
    public:
	    StaticInit(const std::string &n=""):_name(n) { std::cout<<"Dll construct: "<<_name<<std::endl; }
	    ~StaticInit() { std::cout<<"Dll destruct: "<<_name<<std::endl; }
	};
	StaticInit _printIt(__FILE__);

*/
#include "cap/worker/capconnect/AllCommands.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include "cap/worker/capconnect/BusyTrackCap.h"
#include "cap/worker/server/CapServer.h"
#include "cap/worker/server/CapWorker.h"
#include "cosmos/cap/worker/server/RouteTree.h"

namespace {						// Local (static) private data.
	bool _initialized(false);

	LTXC::Cosmos::CpuTickTime::RawTickVal _endTag(0);

	void doDllLoadInit() {
		if (_initialized) return;
		_initialized = true;

		LTXC::Cosmos::CapRoute::Node::Initialize();
		LTXC::Cosmos::CapImpl::CapAreaCmdsInitialize();
		LTXC::Cosmos::CapImpl::CapHelpCmdsInitialize();
		LTXC::Cosmos::CapImpl::CapDebugCmdsInitialize();
		LTXC::Cosmos::CapImpl::CapConfigCmdsInitialize();
		LTXC::Cosmos::CapConnect::RootNavigator::Initialize();
		LTXC::Cosmos::CapConnect::BusyTrackerCap::Initialize();
		LTXC::Cosmos::CapServer::Initialize();

		_endTag = LTXC::Cosmos::CpuTickTime::readCpuClockCount();
	}

	void doDllCleanupOnExit()
	{
		if (!_initialized) return;
		_initialized = false;

		// At first known shutdown point, terminate CAP services.
		LTXC::Cosmos::CapWorker::TerminateServices();

		// Add special cleanup here.
		LTXC::Cosmos::BusyTracker::shutdown();
		LTXC::Cosmos::CapConnect::RootNavigator::GoodBye();
		LTXC::Cosmos::CapServer::ShutDown();
	}
}

// Dll initialization endTime access.
//   ** start time is available from matching method:
// 	  dllTimeTag_CapWorkerStart(); in zzdllstart/TagTime.cpp
namespace LTXC { namespace Cosmos {
	CpuTickTime::RawTickVal dllTimeTag_CapWorkerEnd() {
		return _endTag;
	}
}}

namespace {
	//-------------------------------------------------
	class DllInitializer {
	public:
		DllInitializer() {
			doDllLoadInit();
		}

		~DllInitializer() {
			doDllCleanupOnExit();
		}
	private:
		DllInitializer(const DllInitializer&);
		DllInitializer &operator=(const DllInitializer&);
	};
	DllInitializer _libInit; // Static creation causes execution.  
}
