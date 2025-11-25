/*************************************************************************\    
* (c) Copyright 2002-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CapServant interface,
 *   The CapServant lives in the process with the CapWorker.
 *   It provides the Socket interface to CapWorker.
 *   There is one Servant per CapSocket.  Each Servant lives in its own thread.
 *
 *   The CapSocket assures there is only 1 transaction occuring at a time 
 *    over the socket, so the relationship is maintained without access issues:
 *      CapCommunicator[n]  <--Socket--> CapServant ( CapWorker[n] )
 *
 *    The CapServer (a singleton) which lives in the worker Process
 *    manages the socket connections and creates a Servant for each socket.
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwArea implementation.
*/

#pragma once

#include "cap/area/CapCommunicator.h"
#include "cosmlib/thread_support/BasicThread.h"

namespace LTXC
{
	namespace Cosmos {
		COSMOS_DEFINE_EXCEPTION(ServantCommError, CommError)

		class CapServer;
		class CapWorker;

		class CapServant : public BasicThread {
			//--------------------------------------------------------
			// Send buffer for the Servant end of the socket.
			class SocketBuffer : public std::streambuf {
				enum { BufSize=CapCommunicator::CommBufSize };
				char _buf[BufSize];
				CapCommunicator::Socket &_socket;
				// All methods are called via the base std::streambuf class.
				int sync(); // Sends data.
				int_type overflow(int_type c = traits_type::eof());
			public:
				SocketBuffer(CapCommunicator::Socket&);
				~SocketBuffer();
				void disposeData();
			private: // Disallow copies of any kind.
				SocketBuffer(const SocketBuffer&);
				SocketBuffer &operator=(const SocketBuffer&);
			};
			//--------------------------------------------------------
			// Helper class for tracking results to return from the worker.
			class ReturnResult {
				unsigned int _tag;
				CapArea::RequestID _comRId;
				CapArea::RequestID _wrkRId;
				OwnerToken _helpToken;
			public:
				~ReturnResult();
				ReturnResult(unsigned int t, CapArea::RequestID c=0, CapArea::RequestID w=0);
				ReturnResult(unsigned int t, CapArea::RequestID, const Token&);
				ReturnResult(const ReturnResult &rhs);
				ReturnResult &operator=(const ReturnResult &rhs);
				void appendResult(std::ostream&, CapArea*);
			};
			//--------------------------------------------------------
			// Cleanup helper, using object destructor so handled properly in shutdown processing.
			class ExitHelper {
				CapServant &_parent;
			public:
				ExitHelper(CapServant &p): _parent(p) {}
				~ExitHelper();
			private:
				ExitHelper(const ExitHelper&);
				ExitHelper &operator=(const ExitHelper&);
			};
			//--------------------------------------------------------
            const std::string _myId; // CapServant id#.
			ManagedObjectMap<unsigned int, CapWorker> _workerMap;

			CapCommunicator::SocketPtr _socket; // The socket we are a servant to.

			// Built up list of results to send back to the current CapCommunicator.
			SocketBuffer _sendBuff; 
			std::ostream _sendStream; 
			enum { Waiting   = 0, 
				   Syncing   = 1,
				   ParseWait = 4,
				   Parsing   = 5,
				   Processing= 6, 
				   Collecting= 7 };
			int  _state;

			//----------------------------------------------------------------
			bool consumeTag(int expectTag, bool issueException=false);
			void processTransaction();

			CapArea *createNewWorker(unsigned int, const Token&);
			void processSetCommand     (unsigned int, CapArea*, const Token&);
			void processCacheCommand   (unsigned int, CapArea*, const Token&);
			void processValidateCommand(unsigned int, CapArea*, const Token&);
			CapArea::RequestID processReadRequest(unsigned int, CapArea*, const Token&);

			void cleanupState(CapArea*);
			void recoverConnection(int exceptType, BaseException&, 
								   CapArea*, const std::string &curToken);

			//----------------------------------------------------------------------
			void Exec();		// main loop from BasicThread.
			//----------------------------------------------------------------------

		public:
			// Debug display from the server debug registered interface objects.
			void debugDisplay(std::ostream&); // Display area info.
            const std::string getSrvId() const { return _myId; }
			//----------------------------------------------------------------------
			// For CapServer to manage the servants lifetime.
			CapServant(int fd, const std::string &n);
			~CapServant(); // Only deletable from managed object interface.

			//----------------------------------------------------------------------
			// Make a worker for the CapServer to register to the local CapFactory.
			static CapArea::Pointer createRootWorker();
			
		private: // Disallow copies of any kind.
			CapServant(const CapServant&);
			CapServant &operator=(const CapServant&);
		};
	}
}
