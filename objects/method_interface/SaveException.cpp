////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "SaveException.h"
#include <string>
#include "thread_exception.hxx"
#include "cosmlib/thread_support/Mutex.h"

using namespace LTXC;

// local variables
namespace {
	class StdCapture : public std::exception {
		std::string capturedWhat;
	public:
		StdCapture(const std::string &s): capturedWhat(s)  { }
		StdCapture(const std::exception &e): capturedWhat(e.what())  {}
		StdCapture(const StdCapture &rhs): capturedWhat(rhs.capturedWhat) {}
		virtual ~StdCapture() throw() {}
		virtual const char *what() const throw(){ return capturedWhat.c_str(); }
		void reThrow() { 
			// Momentariallly create a Cosmos Exception to trigger the start of an exception sequence.
			Cosmos::BaseException(false,"","","","",0); 
			throw *this; 
		}
	private: // Disallow assignment.  Looses class info.
		StdCapture &operator=(const StdCapture&);
	};

	Cosmos::Mutex _myMutex(__FILE__);
	Cosmos::BaseException *caughtLtxc(0);
	StdCapture *caughtStd(0);
}

//------------------------------------------------------------------------------
void SaveException::store(std::exception &e)
{
	Cosmos::Mutex::Lock lock(_myMutex);
	if (!caughtLtxc && !caughtStd) { // Only keep first exception.  It could trigger many more.
		Cosmos::BaseException *bExp(dynamic_cast<Cosmos::BaseException*>(&e));
		if (bExp)
			caughtLtxc = bExp->duplicate(); // Duplicated exception type/data for re-throw.
		else 
			caughtStd = new StdCapture(e); // Capture std::exception:what() info for re-throw.
	}
}

void SaveException::store(const std::string &msg)
{
	Cosmos::Mutex::Lock lock(_myMutex);
	if (!caughtLtxc && !caughtStd) // Only keep first exception.  It could trigger many more.
		caughtStd = new StdCapture("Unknown exception occurred "+msg+".");
}

//------------------------------------------------------------------------------
void SaveException::clear()
{
	Cosmos::Mutex::Lock lock(_myMutex);
	if (caughtLtxc) delete caughtLtxc;
	if (caughtStd) delete caughtStd;
	caughtLtxc = 0;
	caughtStd = 0;
}

//------------------------------------------------------------------------------
void SaveException::checkAndThrow()
{
	Cosmos::Mutex::Lock lock(_myMutex);
	if (caughtLtxc) caughtLtxc->reThrow();
	if (caughtStd) caughtStd->reThrow();
}
