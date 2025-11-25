/*************************************************************************\
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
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
#include "cosmlib/time/CpuTickTime.h" 

namespace {						// Local (static) private data.
	bool _initialized(false);

	LTXC::Cosmos::CpuTickTime::RawTickVal _endTag(0);

	void doDllLoadInit() {
		if (_initialized) return;
		_initialized = true;

		// Put your initialize code here in order:
		//A
		//B
		//...

		_endTag = LTXC::Cosmos::CpuTickTime::readCpuClockCount();
	}

	void doDllCleanupOnExit()
	{
		if (!_initialized) return;
		_initialized = false;

		// Put your cleanup code here in order:
		//A
		//B
		//...
	}
}

// Dll initialization endTime access.
//   ** start time is available from matching method:
// 	  dllTimeTag_InstrGenericStart(); in zzdllstart/TagTime.cpp
namespace LTXC { namespace Core {
	Cosmos::CpuTickTime::RawTickVal dllTimeTag_InstrGenericEnd() {
		return _endTag;
	}
}}

#ifdef _WINDOWS
#include <windows.h>

BOOL WINAPI DllMain(HINSTANCE, DWORD reason, void *)
{
	switch (reason) {
	case DLL_PROCESS_ATTACH:
		doDllLoadInit();
		break;

	case DLL_PROCESS_DETACH:
		doDllCleanupOnExit();
		break;
	}

	return (TRUE);
}
#else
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
#endif

