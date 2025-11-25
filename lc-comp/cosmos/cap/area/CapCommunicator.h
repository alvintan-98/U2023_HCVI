/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * LTXC::Cosmos:: CapCommunication interface,
 *   Providing Cap interface to a remote (network/process) CapWorker.
 *
 *   CapCommunicator is designed as a leaf class.  
 *    It only has private data/interfaces.  All functionality 
 *    is achieved through the CapArea interface it implements.
 *
 *   CapCommunicator talks to a CapServant through a CapCommunicator::Socket.
 *    The CapServant contains a CapWorker. There is a 1 to 1 matching of 
 *         CapCommunicator <--Socket--> CapServant ( CapWorker )
 *
 *   For each established CapFactory::connection there is a CapCommunicator::Socket
 *    shared across all CapCommunicators created on that connection.
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwArea implementation.
*/
#pragma once

#include "cosmlib/thread_support/Mutex.h"
#include "cap/area/CapArea.h"

namespace LTXC
{
	namespace Cosmos {
		// CAP commError exception, to be used for all CAP communication handshake/protocol issues.
		COSMOS_DEFINE_EXCEPTION(CommError, Cosmos::RuntimeError)

		class CapCommunicator : public CapArea {
		public:
			//----------------------------------------------------------------------
			// ** No public methods only some helper classes for handling the socket.

			//----------------------------------------------------------------------
			// Revision of link. Expected syntax x.y[.z], 
			// Current revisions are: 1.0 initial
			//  1.1 : Sends client name / revision to server on socket create.
			static const std::string &buildRevision();

			//------------------------
			// Supported transactions:
			//  C = CapCommunicator (Process using this Comminicator class.
			//  S = Servant         (Process which contains the worker).
			//  W = Worker            The Worker Object.
			//------------------------
			// Sequence time:
			// 1:  S->C  <NAM>serverName</NAM>  CapServer Name saved in Socket class.
			//
			// 2:  C->S  <SYC>syncCnt</SYC>
			//     S->C  <SYC>echoCnt</SYC>
			//
			// 3:  C->S  <TRA>0<NEW>areaName parentId</NEW></TRA>  Create new worker.
			//     W->C  <TRA>workerId<ARE>actualPath</ARE></TRA>
			//
			// 4:  C->W  <TRA>workerId<ARE>requstPath</ARE></TRA>
			//     W->C  <TRA>workerId<ARE>actualPath</ARE></TRA>
			//
			// 5:  C->W  <TRA>workerId
			//              <xxx>...data...</xxx>
			//           </TRA>
			//     W->C  <TRA>workerId
			//              <xxx>...results...</xxx>
			//           </TRA>
			//
			// 5:  C->W  <TRA>workerId
			//              <xxx>...data...</xxx>
			//           </TRA>
			//     W->C  <TRA>workerId
			//              <xxx>...results...</xxx>
			//           </TRA>
			//
			// x:  C->S  <TRA>workerId<DEL/><TRA/>   Communicator going away, Delete worker.
			//
			//
			// z:  S->C  <BYE/>  Shutdown, socket is being deleted, either direction.
			//     C->S
			//
			// Exception:  
			//     S->C  <EXC>workerId
			//              <EXD>...ExceptionData...</EXD>
			//           </EXC>
			//
			//------------------------
			// NOTE: Standalone format tags <DEC/> <HEX/> can be processed 
			//        at any point a tag is expected without corruption.
			//        They must be sent once for each transaction, since 
			//         various CapCommunicators share the same socket.
			//------------------------
			// NOTE: Sending <SYC> transaction is a reset command and assures
			//  prior transaction is closed in case of an error recovery condition.
			//-------------------------------------------------------------------
			// Tag types.  Bits 0xff are defined for the dataType enum'd in the
			//  CapArea::TransactionData class.
			enum { 
				CloseMask      = 0x8000,
				CmdTypeMask    = 0x7F00,
				AnyOpenCmd     = 0x7F00,

				UnknownTag     = 0xFF00,

				// Open / Close tags: Open= <xxx>  Close= </xxx>
				// Typical working tags.
				TransactOpen   = 0x4000,  // TRA= Communicator to Servant/Worker (request)
				TransactClose  = 0xC000,  //      Servant/Worker to Communicator (result)

				NewCmdOpen     = 0x0100,  // NEW= Communicator to Worker with ParentId.
				NewCmdClose    = 0x8100,
				AreaNameOpen   = 0x0200,  // ARN= Communicator to Worker.
				AreaNameClose  = 0x8200,  //      Worker to Communicator (result)
				InvokeCmdOpen  = 0x0300,  // INV= Communicator to Worker.
				InvokeCmdClose = 0x8300,

				SetCmdOpen     = 0x0400,  // Sxx= Communicator to Worker.
				SetCmdClose    = 0x8400,
				CacheCmdOpen   = 0x0500,  // Cxx= Communicator to Worker.
				CacheCmdClose  = 0x8500,
				ValidateOpen   = 0x0600,  // Vxx= Communicator to Worker.
				ValidateClose  = 0x8600,
				ReadCmdOpen    = 0x0700,  // Rxx= Communicator to Worker (request)
				ReadCmdClose   = 0x8700,  //      Worker to Communicator (result)

				HelpCmdOpen    = 0x0800,  // HLP= Communicator to Worker.
				HelpCmdClose   = 0x8800,  //      Worker to Communicator (result)
				AreaSetOpen    = 0x0900,  // ARS= Communicator to Worker.
				AreaSetClose   = 0x8900,

				ExceptionOpen  = 0x1100,  // EXC= Servant to Communicator
				ExceptionClose = 0x9100,
				ExcepDataOpen  = 0x1200,  // EXD= Servant to Communicator
				ExcepDataClose = 0x9200,

				ServrNameOpen  = 0x4100,  // NAM= Server to Factory (Socket creation ONLY).
				ServrNameClose = 0xC100,
				LinkRevOpen    = 0x4200,  // REV= Revision handshake of link.
				LinkRevClose   = 0xC200,

				// Standalone tags <xxx/>
				GoodByeTag     = 0xFFBE,  // BYE= Socket closing.
				DeleteCmdTag   = 0x9800,  // DEL= Delete worker.
				SyncCmdTag     = 0x9900   // SYN= SyncCommand ComToServer, ServerToCom
			};
			enum { // Exception type enums for transfering exception across interface.
				NoException   = 0,
				CapCommExcept = 3,
				// Abort defined in CosmLib/abort_check/BaseAbort.h
				UtlBaseAbort       = 0x0f,
				// Exception types defined in CosmLib/exception_handling/exceptions.h
				UtlBaseExcept      = 0x10,
				UtlOutOfMemExcept  = 0x11,
				UtlHwErrExcept     = 0x12,
				UtlRuntErrExcept   = 0x13,
				UtlValidateExcept  = 0x14,
				UtlAbortExcept     = 0x15,
				UtlDpsAlarmExcept  = 0x16,
				UtlSysMAlarmExcept = 0x17,
				UtlAssertExcept    = 0x20,
				UtlNullPtrExcept   = 0x21,
				UtlOutOfBndExcept  = 0x22,
				UtlValSyntaxExcept = 0x23,
				UtlIllStateExcept  = 0x24,
				UtlAllocExecpt     = 0x25,
				UtlAllocL2Execpt   = 0x26               
			};

			static const std::string &encodeTag(int tagType);
			static int decodeTag(const std::string&);

			//---------------------------------------------------------
			enum { // Common enum for communication.
				CommBufSize = 4096  // Basic communication buffer size.
			};
			//---------------------------------------------------------
			// Socket wrapper.
			class Socket {
				AtomicCounter _refCount;
				MicroSecDelay _timeOut;
				std::string _serverName; // CapServer we are connected to.
				std::string _linkRev; // CapLink revision.
				Mutex _mutex; // Lock for transaction isolation.
				int _sockFd;	// Linux socket fd.
				int _sockErr;   // errno encountered to cause socket error.
				char _readBuf[CommBufSize];
				char *_curPtr;	// curr index into readbuf.
				char *_endPtr;  // end of legal data in readbuf.
				std::string _garbage; // Garbage detected infront of current tag.
				std::string _currTag; // Current tag, & id
				int _currTagId;
				bool _activeTimeout; // Servant has no timeout waiting for transaction open.
				bool _replayTag; // Allows tag to be pushed back.
				int _errCount; 	// Num of times err has occured.
				int _syncCount;	// Num of times socket has been sync'd.
				~Socket(); // Only deletable by destroy.
			public:
				// Socket serverName must have value on server side, must be empty on client side.
				Socket(int fd, const std::string &n="");
				void incRefCount() { _refCount.inc(); }
				void destroy()     { if (_refCount.dec()) delete this; }
				Mutex &mutex() { return _mutex; }
				const std::string &serverName()  const { return _serverName; }
				const std::string    &linkRev()  const { return _linkRev; }
				const std::string &garbageText() const { return _garbage; }
				const std::string     &tagText() const { return _currTag; }
				int getTagId()     const { return _currTagId; }
				int getSockErr()   const { return _errCount;  }
				int getErrCount()  const { return _errCount;  }
				int getSyncCount() const { return _syncCount; }
				bool isAlive()     const { return _sockFd >= 0; }
				//---------------------------------------------------
				void setClientRev(const std::string&);
				void establishTimeout(unsigned int uSecTimeOut);
				void replayTag()     { _replayTag = true; }
				void incErrCount()   { ++_errCount; }
				void incSyncCount()  { ++_syncCount; }
				//---------------------------------------------------
				// Reader interfaces operating with-out exception,
				//  allowing usage in cleanup routines.
				bool hasData(bool wait, bool blockWait=false);
				void unget();
				char getC(bool wait=true); // Returns 0 when timeout is exceeded.
				bool consumeC(char expectC); // Consumes and returns true if expected
				bool readTag(bool wait=true); // Returns true if a valid XML tag was read.
				//---------------------------------------------------
				int    readI (char expTrailer);
				long64 readLL(char expTrailer, bool allowL=true);
				double readD (char expTrailer);
				std::string &readToken(std::string&); // Read token string.
				//-----------------------------------------
				void sendBuf(const char*, unsigned int);
				//-----------------------------------------
				void initStream(std::ostream&);  // actual send routine.
				void flushStream(std::ostream&); // actual send routine.
				void clearInput(); // Dump all input data.
				void shutdown(); // Shutdown prior to full destruction.
				//-----------------------------------------
			private: // Disallow copies of any kind.
				Socket(const Socket&);
				Socket &operator=(const Socket&);
			};
			typedef ManagedObjectPointer<Socket> SocketPtr;
			//--------------------------------------------------------
			//--------------------------------------------------------
			// Reads and stuffs the TransactionData from the Socket
			class SocketData : public TransactionData {
			public:
				SocketData();
				virtual ~SocketData();
				//-------------------------------------------------------------
				// Should used for on empty rhs, since it makes complete copy. 
				//  If done on an empty object is basically a no-op.
				SocketData(const SocketData&);
				SocketData &operator=(const SocketData&);
				//-------------------------------------------------------------
				// Readers match the print format into the socket stream in a char basis.
				void readData(int stateType, Socket&);

				static ErrorData readExceptionData(Socket&);
				//-------------------
				// Matching writers.
				static void writeToken(std::ostream&, const Cosmos::Token&, char tchar=0);
				static void writeI  (std::ostream&, int, char tchar=0);
				static void writeLL (std::ostream&, long64);
				static void writeD  (std::ostream&, double);
				static void writeB  (std::ostream&, bool);
				static void writeO  (std::ostream&, unsigned char);
				static void writeS  (std::ostream&, const std::string&);
				static void writeBA (std::ostream&, const BitArray&);
				static void writeABA(std::ostream&, const ArrayOfBitArray&);
				static void writeBA (std::ostream&, const ConstBitArray&);
				static void writeAI (std::ostream&, const ConstArrayOfInt&);
				static void writeALL(std::ostream&, const ConstArrayOfLongLong&);
				static void writeAD (std::ostream&, const ConstArrayOfDouble&);
				static void writeAB (std::ostream&, const ConstArrayOfBool&);
				static void writeAO (std::ostream&, const ConstArrayOfOctet&);
				static void writeAS (std::ostream&, const ConstArrayOfString&);
				static void writeABA(std::ostream&, const ConstArrayOfBitArray&);
				static void writeExceptionData(std::ostream&, const ErrorData&);
			};
			//----------------------------------------------------------------
			//----------------------------------------------------------------
		private: // ***********************************************************
			// CapCommunicator guts.
			//--------------------------------------------------------
			// Accumulation buffer for the Communicator end of the socket.
			//  Accumulates all data to be sent one locked transaction.
			class AccumulationBuffer : public std::streambuf {
				class ComBuf {
					AtomicCounter _refCount;
					char _buf[CommBufSize];
					~ComBuf() {} // Only deletable by destroy method.
				public:
					void incRefCount() { _refCount.inc(); }
					void destroy()     { if (_refCount.dec()) delete this; }
					ComBuf() {}
					char *getBuf() { return _buf; }
					unsigned int bufSize() const { return CommBufSize; }
				private: // Disallow copies of any kind.
					ComBuf(const ComBuf&);
					ComBuf &operator=(const ComBuf&);
				};
				ManagedObjectVector<ComBuf> _usedTable;
				ManagedObjectVector<ComBuf> _freeTable;
				Socket &_socket;
				// All methods are called via the base std::streambuf class.
				int sync(); // Sends data and re-freshes the buffer list.
				int_type overflow(int_type c = traits_type::eof());
			public:
				AccumulationBuffer(Socket&);
				~AccumulationBuffer();
				void disposeData(); // Clears data without sending, used at error recovery and shutdown times.
			private: // Disallow copies of any kind.
				AccumulationBuffer(const AccumulationBuffer&);
				AccumulationBuffer &operator=(const AccumulationBuffer&);
			};
			//--------------------------------------------------------

			SocketPtr _socket;		// Socket to the worker side CapServant.
			unsigned int _workerId;	// ID of our remote worker in the Servant.

			// Built up list of commands to send. Interactives go here also.
			enum { Empty, Open } _state;
			AccumulationBuffer _sendBuff; 
			std::ostream       _sendStream; 

			// Recieved data, ordered by request ID.
			std::vector<SocketData> _recievedData;
			CapArea::RequestID _reqCount; // Current result request count.
			CapArea::RequestID _recievedBase;

			std::string _currPosition;

			//----------------------------------------------------------------
			int openStreamTag(int tagId); // Send-data helpers
			void closeTag(int tagId);

			void performTransaction(); // Main transaction control.
			void checkForUnexpectedInput();
			void processResults(unsigned int&, ErrorDataList&);
			bool consumeTag(int, bool issueException=true);

			void readException(unsigned int&, ErrorDataList&);
			void rethrowWorkerException(unsigned int, ErrorDataList&);
			void stuffAndThrow(BaseException&, ErrorDataList&);
			void resyncConnection(BaseException&);

			CapArea::RequestID allocateRequestID();
			TransactionData &getResult(CapArea::RequestID);

			//----------------------------------------------------------------------
		public:
			// Main instantiation from CapArea::rootArea interface.
			CapCommunicator(SocketPtr, CapCommunicator *parent, const Token&);

		private: // ***********************************************************
			//----------------------------------------------------------------------
			// Beginning of CapArea pure-virtual method implementations.
			//  all private since access is only allowed via CapArea base-class
			//  and CapCommunicator is not sub-classable to extra levels.
			//----------------------------------------------------------------------
			~CapCommunicator(); // Only deletable by baseclass destroy method.
			//----------------------------------------------------------------------
			unsigned int       getWorkerId() const { return _workerId; }
			//----------------------------------------------------------------------
			void setArea(const Token&, CapArea::Pointer);
			CapArea::Pointer getArea(const Token&);
			//----------------------------------------------------------------------
			void setAreaName(const Token&);
			const std::string &getAreaName() const { return _currPosition; }
			//----------------------------------------------------------------------
			std::string help(const Token&);
			//----------------------------------------------------------------------
			void invoke(const Token&);
			//----------------------------------------------------------------------
			void setI (const Token&, int);
			void setLL(const Token&, long64);
			void setD (const Token&, double);
			void setB (const Token&, bool);
			void setO (const Token&, unsigned char);
			void setS (const Token&, const std::string&);
			void setBA(const Token&, const ConstBitArray&);
			//----------------------------
			void getI (const Token&, int&);
			void getLL(const Token&, long64&);
			void getD (const Token&, double&);
			void getB (const Token&, bool&);
			void getO (const Token&, unsigned char&);
			void getS (const Token&, std::string&);
			void getBA(const Token&, BitArray&);
			//----------------------------
			void validateI (const Token&, int);
			void validateLL(const Token&, long64);
			void validateD (const Token&, double);
			void validateB (const Token&, bool);
			void validateO (const Token&, unsigned char);
			void validateS (const Token&, const std::string&);
			void validateBA(const Token&, const ConstBitArray&);
			//----------------------------
			void cacheI (const Token&, int);
			void cacheLL(const Token&, long64);
			void cacheD (const Token&, double);
			void cacheB (const Token&, bool);
			void cacheO (const Token&, unsigned char);
			void cacheS (const Token&, const std::string&);
			void cacheBA(const Token&, const ConstBitArray&);
			//----------------------------
			CapArea::RequestID requestI (const Token&);
			CapArea::RequestID requestLL(const Token&);
			CapArea::RequestID requestD (const Token&);
			CapArea::RequestID requestB (const Token&);
			CapArea::RequestID requestO (const Token&);
			CapArea::RequestID requestS (const Token&);
			CapArea::RequestID requestBA(const Token&);
			//----------------------------
			void retrieveI (CapArea::RequestID, int&);
			void retrieveLL(CapArea::RequestID, long64&);
			void retrieveD (CapArea::RequestID, double&);
			void retrieveB (CapArea::RequestID, bool&);
			void retrieveO (CapArea::RequestID, unsigned char&);
			void retrieveS (CapArea::RequestID, std::string&);
			void retrieveBA(CapArea::RequestID, BitArray&);
			//-----------------------------------------------------------------------------------------
			//-----------------------------------------------------------------------------------------
			void setIarray (const Token&, int offset, const ConstArrayOfInt&);
			void setLLarray(const Token&, int offset, const ConstArrayOfLongLong&);
			void setDarray (const Token&, int offset, const ConstArrayOfDouble&);
			void setBarray (const Token&, int offset, const ConstArrayOfBool&);
			void setOarray (const Token&, int offset, const ConstArrayOfOctet&);
			void setSarray (const Token&, int offset, const ConstArrayOfString&);
			void setBAarray(const Token&, int offset, const ConstArrayOfBitArray&);
			//----------------------------
			void getIarray (const Token&, ArrayOfInt&,      int offset, int length);
			void getLLarray(const Token&, ArrayOfLongLong&, int offset, int length);
			void getDarray (const Token&, ArrayOfDouble&,   int offset, int length);
			void getBarray (const Token&, ArrayOfBool&,     int offset, int length);
			void getOarray (const Token&, ArrayOfOctet&,    int offset, int length);
			void getSarray (const Token&, ArrayOfString&,   int offset, int length);
			void getBAarray(const Token&, ArrayOfBitArray&, int offset, int length);
			//----------------------------
			void validateIarray (const Token&, int offset, const ConstArrayOfInt&);
			void validateLLarray(const Token&, int offset, const ConstArrayOfLongLong&);
			void validateDarray (const Token&, int offset, const ConstArrayOfDouble&);
			void validateBarray (const Token&, int offset, const ConstArrayOfBool&);
			void validateOarray (const Token&, int offset, const ConstArrayOfOctet&);
			void validateSarray (const Token&, int offset, const ConstArrayOfString&);
			void validateBAarray(const Token&, int offset, const ConstArrayOfBitArray&);
			//----------------------------
			void cacheIarray (const Token&, int offset, const ConstArrayOfInt&);
			void cacheLLarray(const Token&, int offset, const ConstArrayOfLongLong&);
			void cacheDarray (const Token&, int offset, const ConstArrayOfDouble&);
			void cacheBarray (const Token&, int offset, const ConstArrayOfBool&);
			void cacheOarray (const Token&, int offset, const ConstArrayOfOctet&);
			void cacheSarray (const Token&, int offset, const ConstArrayOfString&);
			void cacheBAarray(const Token&, int offset, const ConstArrayOfBitArray&);
			//----------------------------
			CapArea::RequestID requestIarray (const Token&, int offset, int length);
			CapArea::RequestID requestLLarray(const Token&, int offset, int length);
			CapArea::RequestID requestDarray (const Token&, int offset, int length);
			CapArea::RequestID requestBarray (const Token&, int offset, int length);
			CapArea::RequestID requestOarray (const Token&, int offset, int length);
			CapArea::RequestID requestSarray (const Token&, int offset, int length);
			CapArea::RequestID requestBAarray(const Token&, int offset, int length);
			//----------------------------
			void retrieveIarray (CapArea::RequestID, ArrayOfInt&);
			void retrieveLLarray(CapArea::RequestID, ArrayOfLongLong&);
			void retrieveDarray (CapArea::RequestID, ArrayOfDouble&);
			void retrieveBarray (CapArea::RequestID, ArrayOfBool&);
			void retrieveOarray (CapArea::RequestID, ArrayOfOctet&);
			void retrieveSarray (CapArea::RequestID, ArrayOfString&);
			void retrieveBAarray(CapArea::RequestID, ArrayOfBitArray&);
			//----------------------------------------------------------------------
			void clearRequests(); // Clear any unconsumed requests.
			//----------------------------------------------------------------------

		private: // Disallow copies of any kind.
			CapCommunicator(const CapCommunicator&);
			CapCommunicator &operator=(const CapCommunicator&);
		};
	}
}
