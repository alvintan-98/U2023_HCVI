/*************************************************************************\
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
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
#include "cosmlib/autolog/AutoLog.h" 
#include "cosmlib/exception/BaseAbort.h" 
#include "cosmlib/string_util/EnvAccess.h" 
#include "cosmlib/thread_support/FutureData.h" 
#include "cosmlib/token/NameToken.h"

namespace {						// Local (static) private data.
	bool _initialized(false);

	void doDllLoadInit() {
		if (_initialized) return;
		_initialized = true;

        // Everything auto initializes on first usage.
	}

	void doDllCleanupOnExit()
	{
		if (!_initialized) return;
		_initialized = false;
		
		LTXC::Cosmos::ThreadTagger(LTXC::Cosmos::ThreadTagger::getProcessTagFile())<<1<<" DllMain: start shutdown"<<std::endl;
		LTXC::Cosmos::FutureData::ThreadPool::shutdown();
		LTXC::Cosmos::BasicThread::ProcessShutdown();
		LTXC::Cosmos::BaseAbort::ProcessShutdown();
		LTXC::Cosmos::KeyToken::shutdown();
		LTXC::Cosmos::KeyNameToken::shutdown();
		LTXC::Cosmos::ThreadTagger(LTXC::Cosmos::ThreadTagger::getProcessTagFile())<<4<<" DllMain: shutdown complete"<<std::endl;
	}
}


namespace {
	//-------------------------------------------------
	class DllInitializer {
	public:
		DllInitializer() {
			//std::cout<<pthread_self()<<" / "<<getpid()<<" :Doing CosmLib DllInitialization: " <<std::endl;
			doDllLoadInit();
			//std::cout<<pthread_self()<<" / "<<getpid()<<" --done with init: "<<std::endl;
		}

		~DllInitializer() {
			//std::cout<<pthread_self()<<" / "<<getpid()<<" :Doing CosmLib DllCleanup: "<<std::endl;
			doDllCleanupOnExit();
			//std::cout<<pthread_self()<<" / "<<getpid()<<" --done with cleanup: "<<std::endl;
		}
	private:
		DllInitializer(const DllInitializer&);
		DllInitializer &operator=(const DllInitializer&);
	};
	DllInitializer _libInit; // Static creation causes execution.  
}

