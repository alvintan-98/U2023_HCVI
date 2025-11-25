/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*
 * @file CatchSignalExceptions:
 * @brief Catch system CPU error (SegV,Bus,Fpe,Ill), Abort Signals and convert to exceptions.
 *     This is done in the executing thread.
 *  The mechanism also installs a global std::terminate handler 
 *   (if not already established)  This assures all signals / errors are 
 *   properly caught and displayed / log for the process.
 *
 */
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "Exceptions.h"

#include <iomanip>
#include <iostream>

#include <mcheck.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

using namespace LTXC;
using Cosmos::ThreadTagger;

namespace {

	COSMOS_DEFINE_EXCEPTION(DetectedSigSegV,  Cosmos::RuntimeError);
	COSMOS_DEFINE_EXCEPTION(DetectedSigBus,   Cosmos::RuntimeError);
	COSMOS_DEFINE_EXCEPTION(DetectedSigFPE,   Cosmos::RuntimeError);
	COSMOS_DEFINE_EXCEPTION(DetectedSigILL,   Cosmos::RuntimeError);
	COSMOS_DEFINE_EXCEPTION(DetectedMemCheck, Cosmos::RuntimeError);
	struct sigaction _priorSegv;
	struct sigaction _priorBus;
	struct sigaction _priorFpe;
	struct sigaction _priorIll;
	struct sigaction _priorAbrt;
	std::terminate_handler _priorTHdlr;

	/* xxxxx
	void displaySigSetup(int sig, const char *name) {
		struct sigaction curr;
		int sErr(sigaction(sig, NULL, &curr));
		std::cout<<name<<" Curr Sig["<<sig<<"] setup="
				 <<(void*)curr.sa_handler<<" / "<<(void*)curr.sa_sigaction
				 <<std::hex<<" flgs:"<<curr.sa_flags<<std::dec<<std::endl;
	} */
	//-----------------------------------------------------------------
	int freezeSegVHere(0);

	void cosmosSegVHandler(int val) {
		while(freezeSegVHere) 
			sleep(1);

		std::stringstream detail;
		Cosmos::ErrorData::getStackTrace(detail);
		Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
			<<1<<"SegV detected: "<<detail.str()<<std::endl;

		if (_priorSegv.sa_handler != SIG_DFL) _priorSegv.sa_handler(val);
		else
			COSMOS_THROW(DetectedSigSegV, "SegV detected", detail.str());
    }
	void cosmosSegVAction(int val, siginfo_t *sInfo, void *ucxt) {
		while(freezeSegVHere) 
			sleep(1);

		void *segAddr(0);
		if (sInfo) segAddr = (void*) sInfo->si_addr;
		std::stringstream detail;
		detail<<"Addr="<<segAddr;
		Cosmos::ErrorData::getStackTrace(detail, ", ");
		Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
			<<1<<"SegV detected: "<<detail.str()<<std::endl;

		if ((_priorSegv.sa_flags & SA_SIGINFO) && (_priorSegv.sa_sigaction != 0))
			_priorSegv.sa_sigaction(val, sInfo, ucxt);
		else if (_priorSegv.sa_handler != SIG_DFL) _priorSegv.sa_handler(val);
		else
			COSMOS_THROW(DetectedSigSegV, "SegV detected", detail.str());
    }

	//----------------------------------
	void cosmosSigBusHandler(int val) {
		std::stringstream detail;
		Cosmos::ErrorData::getStackTrace(detail, ", ");
		Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
			<<1<<"SigBus detected: "<<detail.str()<<std::endl;

		if (_priorBus.sa_handler != SIG_DFL) _priorBus.sa_handler(val);
		else
			COSMOS_THROW(DetectedSigBus, "SigBus detected.", detail.str());
    }
	void cosmosSigBusAction(int val, siginfo_t *sInfo, void *ucxt) {
		void *segAddr(0);
		if (sInfo) segAddr = (void*) sInfo->si_addr;
		std::stringstream detail;
		detail<<"Addr="<<segAddr;
		Cosmos::ErrorData::getStackTrace(detail, ", ");
		Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
			<<1<<"SigBus detected: "<<detail.str()<<std::endl;

		if ((_priorBus.sa_flags & SA_SIGINFO) && (_priorBus.sa_sigaction != 0))
			_priorBus.sa_sigaction(val, sInfo, ucxt);
		else if (_priorBus.sa_handler != SIG_DFL) _priorBus.sa_handler(val);
		else
			COSMOS_THROW(DetectedSigBus, "SigFPE detected", detail.str());
    }

	//----------------------------------
	void cosmosSigFpeHandler(int val) {
		std::stringstream detail;
		Cosmos::ErrorData::getStackTrace(detail);
		Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
			<<1<<"SigFpe detected: "<<detail.str()<<std::endl;

		if (_priorFpe.sa_handler != SIG_DFL) _priorFpe.sa_handler(val);
		else
			COSMOS_THROW(DetectedSigFPE, "SigFpe detected.", detail.str());
    }
	void cosmosSigFpeAction(int val, siginfo_t *sInfo, void *ucxt) {
		void *segAddr(0);
		if (sInfo) segAddr = (void*) sInfo->si_addr;
		std::stringstream detail;
		detail<<"Addr="<<segAddr;
		Cosmos::ErrorData::getStackTrace(detail, ", ");
		Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
			<<1<<"SigFpe detected: "<<detail.str()<<std::endl;

		if ((_priorFpe.sa_flags & SA_SIGINFO) && (_priorFpe.sa_sigaction != 0))
			_priorFpe.sa_sigaction(val, sInfo, ucxt);
		else if (_priorFpe.sa_handler != SIG_DFL) _priorFpe.sa_handler(val);
		else
			COSMOS_THROW(DetectedSigFPE, "SigFPE detected", detail.str());
    }

	//----------------------------------
	void cosmosSigIllHandler(int val) {
		std::stringstream detail;
		Cosmos::ErrorData::getStackTrace(detail);
		Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
			<<1<<"SigILL detected: "<<detail.str()<<std::endl;

		if (_priorIll.sa_handler != SIG_DFL) _priorIll.sa_handler(val);
		else
			COSMOS_THROW(DetectedSigILL, "SigILL detected.", detail.str());
    }
	void cosmosSigIllAction(int val, siginfo_t *sInfo, void *ucxt) {
		void *segAddr(0);
		if (sInfo) segAddr = (void*) sInfo->si_addr;
		std::stringstream detail;
		detail<<"Addr="<<segAddr;
		Cosmos::ErrorData::getStackTrace(detail, ", ");
		Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
			<<1<<"SigILL detected: "<<detail.str()<<std::endl;

		if ((_priorIll.sa_flags & SA_SIGINFO) && (_priorIll.sa_sigaction != 0))
			_priorIll.sa_sigaction(val, sInfo, ucxt);
		else if (_priorIll.sa_handler != SIG_DFL) _priorIll.sa_handler(val);
		else
			COSMOS_THROW(DetectedSigILL, "SigILL detected", detail.str());
    }

	//----------------------------------
	void cosmosAbortHandler(int val) {
		{
			Cosmos::ThreadTagger tagger(Cosmos::ThreadTagger::getProcessTagFile());
			if (tagger) {
				std::stringstream detail;
				Cosmos::ErrorData::getStackTrace(detail);
				tagger <<1<<"Abort detected: "<<detail.str()<<std::endl;
			}
		}
		/* xxxxx
		std::stringstream detail;
		Cosmos::ErrorData::getStackTrace(detail, "");
		std::cout<<"**** Process:"<<Cosmos::FileUtil::getProcessName()
				 <<" "<<Cosmos::BasicThread::getThreadName()
				 <<", Abort detected: "<<detail.str()<<std::endl;
		*/
		Cosmos::BasicThread::signalThreadAbort();

		if (_priorAbrt.sa_handler == SIG_IGN) return;
		if (_priorAbrt.sa_handler != SIG_DFL) _priorAbrt.sa_handler(val);
		// Abort must return.  An exception will trigger an infinite recursion.
    }

	//----------------------------------
	void cosmosMemCheckHandler(mcheck_status ecode) {
		int tStackLocator;
		std::stringstream detail;
		switch(ecode) {
		case MCHECK_DISABLED: detail<<"Mcheck disabled";
		case MCHECK_OK:       detail<<"Mcheck OK";
		case MCHECK_HEAD:     detail<<"Block head error (data before modified)";
		case MCHECK_TAIL:     detail<<"Block tail error (data after modified)";
		case MCHECK_FREE:     detail<<"Block free error (already free'd)";
		}
		detail<<", code="<<ecode;
		{
			Cosmos::ThreadTagger tagger(Cosmos::ThreadTagger::getProcessTagFile());
			if (tagger) {
				tagger <<1<<"MemCheck error detected, stack:"<<&tStackLocator<<", "<<detail.str()<<std::endl;
				std::cout <<"MemCheck error detected, ProcessId="
						  <<Cosmos::ProcessInfo::getProcessId()<<", "<<detail.str()<<std::endl;
			}
		}
		COSMOS_THROW(DetectedMemCheck, "MemCheck error detected", detail.str());
    }

	//----------------------------------

	void cosmosTermHandler() {
		std::stringstream detail;
		Cosmos::ErrorData::getStackTrace(detail);
		std::cout<<"**** Process:"<<Cosmos::ProcessInfo::getProcessName()
				 <<" "<<Cosmos::BasicThread::getThreadName()
				 <<", No active exception: "<<detail.str()<<std::endl;
		abort();
	}

	//---------------------------------------------------------------------------
    class InitSigExceptions { // Special class to initialize the handlers at Dll load time.
    public:
	    InitSigExceptions() { // Initialize on dll load.
			memset(&_priorSegv, 0, sizeof(_priorSegv));
			memset(&_priorBus,  0, sizeof(_priorBus));
			memset(&_priorFpe,  0, sizeof(_priorFpe));
			memset(&_priorIll,  0, sizeof(_priorIll));
			memset(&_priorAbrt, 0, sizeof(_priorAbrt));
			struct sigaction newSegv;
			struct sigaction newBus;
			struct sigaction newFpe;
			struct sigaction newIll;
			struct sigaction newAbrt;
			memset(&newSegv, 0, sizeof(newSegv));
			memset(&newBus,  0, sizeof(newBus));
			memset(&newFpe,  0, sizeof(newFpe));
			memset(&newIll,  0, sizeof(newIll));
			memset(&newAbrt, 0, sizeof(newAbrt));

			newSegv.sa_handler   = cosmosSegVHandler;
			newSegv.sa_sigaction = cosmosSegVAction;
			sigemptyset(&newSegv.sa_mask);
			newSegv.sa_flags = SA_SIGINFO | SA_NODEFER;

			newBus .sa_handler   = cosmosSigBusHandler;
			newBus .sa_sigaction = cosmosSigBusAction;
			sigemptyset(&newBus.sa_mask);
			newBus.sa_flags = SA_SIGINFO | SA_NODEFER;

			newFpe .sa_handler   = cosmosSigFpeHandler;
			newFpe .sa_sigaction = cosmosSigFpeAction;
			sigemptyset(&newFpe.sa_mask);
			newFpe.sa_flags = SA_SIGINFO | SA_NODEFER;

			newIll .sa_handler   = cosmosSigIllHandler;
			newIll .sa_sigaction = cosmosSigIllAction;
			sigemptyset(&newIll.sa_mask);
			newIll.sa_flags = SA_SIGINFO | SA_NODEFER;

			newAbrt.sa_handler   = cosmosAbortHandler;
			sigemptyset(&newAbrt.sa_mask);
			newAbrt.sa_flags = SA_NODEFER;

			sigaction(SIGSEGV, &newSegv, &_priorSegv); // Put a segV capture/tag/exception to help debug.
			sigaction(SIGBUS,  &newBus,  &_priorBus);  // Put a buserr capture/tag/exception to help debug.
			sigaction(SIGFPE,  &newFpe,  &_priorFpe);  // Put a Fpe capture/tag/exception to help debug.
			sigaction(SIGILL,  &newIll,  &_priorIll);  // Put a Ill capture/tag/exception to help debug.
			sigaction(SIGABRT, &newAbrt, &_priorAbrt); // Put a abort capture/tag/exception to help debug.
			mcheck(cosmosMemCheckHandler); // Put a memChecker capture/tag/exception to help debug.

			_priorTHdlr = std::set_terminate(cosmosTermHandler);
		}
	    ~InitSigExceptions() { // Going away, restore system default handlers.
			sigaction(SIGSEGV, &_priorSegv, NULL);
			sigaction(SIGBUS,  &_priorBus,  NULL);
			sigaction(SIGFPE,  &_priorFpe,  NULL);
			sigaction(SIGILL,  &_priorIll,  NULL);
			sigaction(SIGABRT, &_priorAbrt, NULL);
			std::set_terminate(_priorTHdlr);
		}
	private: // Disallow copies of any kind.
	    InitSigExceptions(const InitSigExceptions&);
	    InitSigExceptions &operator=(const InitSigExceptions&);
	};
	InitSigExceptions _initExceptions;
}
//-----------------------------------------------------------------------
