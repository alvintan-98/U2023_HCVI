/*************************************************************************\    
* (c) Copyright 2013-2013 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ThreadedCOut.h" // Assure can build standalone
#include "ThreadTagger.h"
#include "cosmlib/exception/Exceptions.h"
#include <iostream>
#include <errno.h>
#include <signal.h>
#include <time.h>

using namespace LTXC;
using Cosmos::ThreadedCOut;

namespace {
	Cosmos::Mutex _coutMutex;
	pthread_t _shutdownId(0);

	class ThreadCOutStream {
		class OBuffer : public std::streambuf {
			enum {BUFFER_SIZE = 1024};
			char         _pbuffer[BUFFER_SIZE];
			pthread_t    _tid;
		public:
			OBuffer(pthread_t t): _tid(t) { setp(_pbuffer, &_pbuffer[BUFFER_SIZE]); }
			~OBuffer() { }

			bool checkId() {
				pthread_t cid(pthread_self());
				if (cid == _tid)      return true; // normal processing.
				if (_shutdownId != 0) return _shutdownId == cid; // shutdown processing.

				std::stringstream detail;
				detail<<"Assigned to thread: "<<std::hex<<_tid<<" used by thread: "<<cid<<std::dec;
				Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
					<<1<<"ThreadedCOut: illegal usage detected: "<<detail.str()<<std::endl;

				COSMOS_THROW(Cosmos::RuntimeError,
							 "ThreadedCOut: illegal usage detected", detail.str());
			}

			int overflow(int c) {
				if (!checkId()) return c;
				{
					// Assume cout.write is atomic. IE ThreadSafe.
					//Cosmos::Mutex::Lock csLock(_coutMutex);
					std::cout.write(_pbuffer,BUFFER_SIZE); // Output to the standard output
					std::cout.flush();
				}
				if (c != std::char_traits<char>::eof()) {
					// Reset the buffer and insert the character at the start
					// (hence call setp with &_pbuffer[1] not &_pbuffer[0].
					_pbuffer[0] = c;
					setp(&_pbuffer[1], &_pbuffer[BUFFER_SIZE]);
				}
				return c;
			}

			int sync() {
				if (!checkId()) return 0;
				int len = pptr() - _pbuffer;
				if (len > 0) { // Make sure we have something to flush out.
					// Assume cout.write is atomic. IE ThreadSafe.
					//Cosmos::Mutex::Lock csLock(_coutMutex);
					std::cout.write(_pbuffer,len);
					std::cout.flush();
				}
				// Reset the buffer back to the start.
				setp(_pbuffer, &_pbuffer[BUFFER_SIZE]);
				return 0;
			}

		private: // Disallow copies of any kind.
			OBuffer(const OBuffer&);
			OBuffer &operator=(const OBuffer&);
		};
		OBuffer _obuf;
		std::ostream _ostr; // The threads cout stream is never deleted once created.

	public:
		ThreadCOutStream(pthread_t id): _obuf(id), _ostr(&_obuf) {}
		~ThreadCOutStream() { }

		std::ostream &getCOut() { return _ostr; }  // Get reference to thread cout stream.

	private: // Disallow copies of any kind.
		ThreadCOutStream(const ThreadCOutStream&);
		ThreadCOutStream &operator=(const ThreadCOutStream&);
	};
	typedef std::map<pthread_t, ThreadCOutStream*> BufTable;
	BufTable *_bufTbl(0);

	class TableFlusher {
	public:
		TableFlusher() {} // Nothing on startup.
		~TableFlusher() { // Called when DLL goes away, flush hanging process data.
			_shutdownId=pthread_self();
			if (_bufTbl) {
				for(BufTable::iterator itr(_bufTbl->begin()); itr != _bufTbl->end(); ++itr)
					itr->second->getCOut().flush();
			}
		}
	private: // Disallow copies of any kind.
		TableFlusher(const TableFlusher&);
		TableFlusher &operator=(const TableFlusher&);
	};
	TableFlusher _doOnExitFlush;
}

//-----------------------------------------------------------------------
std::ostream &ThreadedCOut::get()
{
	if (_shutdownId) return std::cout; // For shutdown safety, skip new object creation.

	pthread_t id(pthread_self());

	Cosmos::Mutex::Lock lock(_coutMutex);
	if (!_bufTbl) _bufTbl = new BufTable; // Required to support abritrary startup.
	BufTable::iterator itr(_bufTbl->find(id));
	if (itr == _bufTbl->end())
		itr = _bufTbl->insert(BufTable::value_type(id, new ThreadCOutStream(id))).first;

	return itr->second->getCOut();
}

//-----------------------------------------------------------------------
