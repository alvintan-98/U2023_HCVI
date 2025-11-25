//////////////////////////////////////////////////////////////////////
//             Copyright 2004, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// thread_exception.hxx  --  
//
// define different types of exceptions to be used in evtc process thread
// related operation.
//////////////////////////////////////////////////////////////////////

#ifndef THREAD_EXCEPTION_HXX
#define THREAD_EXCEPTION_HXX

#include "cosmlib/exception/BaseException.h"
#include <sstream>

namespace LTXC
{
	namespace Exception
	{
		// The various exception classes.

		class ResetExecution : public LTXC::Cosmos::BaseException {
		public:
			ResetExecution(): 
				BaseException(false, "","","ResetExecution","",0) {
			}
			ResetExecution(bool internal, const std::string &summary,
						   const std::string &detail, const char *exceptionName, 
						   const char *fileName, unsigned int lineNum):
				BaseException(internal, summary, detail, exceptionName, fileName, lineNum) { 
			}
			ResetExecution(const ResetExecution &rhs): 
				BaseException(rhs) { 
			}
			virtual ~ResetExecution() throw() { 
			} 
			virtual ResetExecution *duplicate() {
				return new ResetExecution(*this);
			}
			virtual void reThrow() {
				startException();
				throw *this;
			}

		private: // Disallow assignment.  Looses class knowledge.
			ResetExecution &operator=(const ResetExecution&);
		};

		class UnknownException : public ResetExecution {
		public:
			UnknownException(const std::string &msg):
				ResetExecution(true, "Unknown exception occurred", 
							   msg, "UnknownException", "",0) {
			}
			UnknownException(const UnknownException &rhs):
				ResetExecution(rhs) {
			}
			virtual ~UnknownException() throw() {
			} 
			virtual ResetExecution *duplicate() {
				return new UnknownException(*this);
			}
			virtual void reThrow() {
				startException();
				throw *this;
			}

		private: // Disallow assignment.  Looses class knowledge.
			UnknownException &operator=(const UnknownException&);
		};

		class CaughtSignal : public ResetExecution {
		public:
			CaughtSignal(int sig);
            CaughtSignal(int sig, bool execThread);
			CaughtSignal(const CaughtSignal &rhs);

			virtual ~CaughtSignal() throw() { 
			}
			virtual ResetExecution *duplicate() {
				return new CaughtSignal(*this);
			}
			virtual void reThrow() {
				startException();
				throw *this;
			}

			void DumpStackTrace(int fd) const;
            void CheckForUserLibError();

		private:
			enum { maxTrace = 200 };	 // There is no particular reason for 200.
			void *traceBuffer[maxTrace];
			int traceLen; // Length of active elements.
            std::string demangledUserStack;

			// Disallow assignment.  Looses class knowledge.
			CaughtSignal &operator=(const CaughtSignal&);
		};

		extern void ThrowExceptionOnReset();
	}
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

