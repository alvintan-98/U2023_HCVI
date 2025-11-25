/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CAP interface:  CAP== Common Access Port
 *  See wiki: for full documentation.
 * 
 * Synopsis:
 *  CAP area is used for communication between SW layers. 
 *    This can be local or remote. 
 *      Remote = separate process, across network or same CPU.
 *      Local = Within same process.
 *
 *    CapAreas derive to either:
 *      CapCommunicator: for talking across process boundary.
 *      CapWorker: the worker actually handling the token transaction.
 *
 *    When getArea routes to a local area, a CapWorker is returned.
 *     The calls then route directly to the registered cap driver
 *     and are handled by the calling thread for minimal overhead.
 *
 *    When getArea routes to a remote area, a CapCommunicator is returned.
 *     For each thread in the local process requesting an area, a remote
 *     thread handler is created.  This remote handler contains the CapWorker
 *     which performs the requested actions.
 *
 *   Access is by Token / value.
 *    A token is a dot separated list, such as:
 *      UTRT.Block.Timing.
 *      UTRT.Tester.SlotTable.
 *      EVTC.Tester.SlotTable.
 *      EVTC.Tester.SlotTable.
 *    The Top-level token indicates which process the token is intended for.
 *
 *    Token access in an area is relative current area position, as establish
 *    when created.  This can be changed by setAreaName but cannot be changed 
 *    across process boundary. 
 *    To move relativelly, .. can be used to move Up from the current position
 *    however like in linux with soft-link paths this is relative to the hard
 *    location (registered position) of the current node and not relative to 
 *    the aliased path.
 *
 *    All interfaces throw exceptions which carry the exception data across 
 *    process boundary.  This includes into the Python interface which is also
 *    supported by this mechanism.
 *
 * -------
 *   Area operations:
 *     Immediate action transactions: full-handshake, triggering queued data send
 *       void Invoke   (token);          Worker to execute command
 *       void Set      (token, value);   Set value to   worker
 *       void Get      (token, value&);  Get value from worker
 *       void Validate (token, value);   Worker to validate value with no effect
 *
 *     Cache transactions:
 *       void      Cache    (token, value);  Queue data for transmission to worker.
 *       RequestID Request  (token);         Queue request for worker.
 *       Retrieve (requestID, value);        Retrieve requested data
 *
 *     Interactive / Cached transactions interactions:
 *       Queued transactions are transfered to worker when,
 *         an interactive or retrieve command is recieved.
 *       Data is maintained until retrieved, with ownership pasted to retriever.
 *       Look at wiki for detail or use interactive help interface.
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwArea implementation.
*/
#pragma once

#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include "cosmlib/thread_support/AtomicCounter.h"
#include "cosmlib/token/Token.h"
#include <map>
#include <iostream>
#include <string>

namespace LTXC
{
	namespace Cosmos {
		class CapServer;
		//---------------------------------------------------------
		// BaseClass for CAP::CapArea.
		//  Derives to either:  CapCommunicator or CapWorker
		class CapArea {
			mutable AtomicCounter _refCount;
		public:
			//---------------------------------------------------------
			// Managed object interface.
			int  getRefCount() const { return _refCount.get(); }
			void incRefCount() const { _refCount.inc(); }
			void destroy()           { if (_refCount.dec()) delete this; }
			//--------------------------------------------------------
			// Our Managed pointer, the only access point to a CapArea.
			typedef ManagedObjectPointer<CapArea> Pointer;

		protected:
			//---------------------------------------------------------
			virtual ~CapArea(); // Only deletable by baseclass destroy method.
			CapArea(); // Only createable by sub-class object.
			//---------------------------------------------------------
			friend class CapServer; // Only the CapServer can register the root local worker.
			static void registerRootArea(CapArea::Pointer localWorker);
			virtual CapArea::Pointer newWorker(const Token&) { return 0; }
		public:
			//For Process shutdown support.
			static void processInShutdown(); // Process is in shutdown.
			static bool inShutdown(); // Process is in shutdown.
			//------------------------------------------------------------
			typedef unsigned int RequestID;
			//---------------------------------------------------------
			// Unique ID for assigned CapWorker process space.
			virtual unsigned int getWorkerId() const =0;
			//----------------------------------------------------------------------
			// Initial creation point.
			static std::string constructAddress(const std::string &hostAddr, int listenPort=0);
			static CapArea::Pointer rootArea(const Token&, const std::string &addr="", bool mustExist=true);
			// Used by root navigator resync for trying multiple ports at once, pair is port# and CapCommunicator socket
			static std::vector<std::pair<int, CapArea::Pointer>> rootAreas(const Token&, const std::string &addr, std::vector<int> const& ports);
			//----------------------------------------------------------------------
			virtual void setArea(const Token&, CapArea::Pointer) =0;
			virtual CapArea::Pointer getArea(const Token&) =0;
			//----------------------------------------------------------------------
			virtual void setAreaName(const Token&) =0;
			virtual const std::string &getAreaName()  const =0;
			//----------------------------------------------------------------------
			virtual std::string help(const Token&) =0;
			//----------------------------------------------------------------------
			// The actionable methods.
			virtual void invoke(const Token&) =0;
			//----------------------------------------------------------------------
			// The single element methods.
			//----------------------------
			//  The set methods.
			virtual void setI (const Token&, int) =0;
			virtual void setLL(const Token&, long64) =0;
			virtual void setD (const Token&, double) =0;
			virtual void setB (const Token&, bool) =0;
			virtual void setO (const Token&, unsigned char) =0;
			virtual void setS (const Token&, const std::string&) =0;
			virtual void setBA(const Token&, const ConstBitArray&) =0;
			//----------------------------
			//  The get methods.
			virtual void getI (const Token&, int&) =0;
			virtual void getLL(const Token&, long64&) =0;
			virtual void getD (const Token&, double&) =0;
			virtual void getB (const Token&, bool&) =0;
			virtual void getO (const Token&, unsigned char&) =0;
			virtual void getS (const Token&, std::string&) =0;
			virtual void getBA(const Token&, BitArray&) =0;
			//----------------------------
			//  The validate methods.
			virtual void validateI (const Token&, int) =0;
			virtual void validateLL(const Token&, long64) =0;
			virtual void validateD (const Token&, double) =0;
			virtual void validateB (const Token&, bool) =0;
			virtual void validateO (const Token&, unsigned char) =0;
			virtual void validateS (const Token&, const std::string&) =0;
			virtual void validateBA(const Token&, const ConstBitArray&) =0;
			//----------------------------
			//  The cache methods, 
			virtual void cacheI (const Token&, int) =0;
			virtual void cacheLL(const Token&, long64) =0;
			virtual void cacheD (const Token&, double) =0;
			virtual void cacheB (const Token&, bool) =0;
			virtual void cacheO (const Token&, unsigned char) =0;
			virtual void cacheS (const Token&, const std::string&) =0;
			virtual void cacheBA(const Token&, const ConstBitArray&) =0;
			//----------------------------
			//  The request methods.
			virtual RequestID requestI (const Token&) =0;
			virtual RequestID requestLL(const Token&) =0;
			virtual RequestID requestD (const Token&) =0;
			virtual RequestID requestB (const Token&) =0;
			virtual RequestID requestO (const Token&) =0;
			virtual RequestID requestS (const Token&) =0;
			virtual RequestID requestBA(const Token&) =0;
			//----------------------------
			//  The retrieve methods.
			virtual void retrieveI (RequestID, int&) =0;
			virtual void retrieveLL(RequestID, long64&) =0;
			virtual void retrieveD (RequestID, double&) =0;
			virtual void retrieveB (RequestID, bool&) =0;
			virtual void retrieveO (RequestID, unsigned char&) =0;
			virtual void retrieveS (RequestID, std::string&) =0;
			virtual void retrieveBA(RequestID, BitArray&) =0;
			//----------------------------------------------------------------------
			//----------------------------------------------------------------------
			// The array methods.
			//----------------------------
			//  The set methods.
			virtual void setIarray (const Token&, int offset, const ConstArrayOfInt&) =0;
			virtual void setLLarray(const Token&, int offset, const ConstArrayOfLongLong&) =0;
			virtual void setDarray (const Token&, int offset, const ConstArrayOfDouble&) =0;
			virtual void setBarray (const Token&, int offset, const ConstArrayOfBool&) =0;
			virtual void setOarray (const Token&, int offset, const ConstArrayOfOctet&) =0;
			virtual void setSarray (const Token&, int offset, const ConstArrayOfString&) =0;
			virtual void setBAarray(const Token&, int offset, const ConstArrayOfBitArray&) =0;
			//----------------------------
			//  The get methods.
			virtual void getIarray (const Token&, ArrayOfInt&,      int offset, int length) =0;
			virtual void getLLarray(const Token&, ArrayOfLongLong&, int offset, int length) =0;
			virtual void getDarray (const Token&, ArrayOfDouble&,   int offset, int length) =0;
			virtual void getBarray (const Token&, ArrayOfBool&,     int offset, int length) =0;
			virtual void getOarray (const Token&, ArrayOfOctet&,    int offset, int length) =0;
			virtual void getSarray (const Token&, ArrayOfString&,   int offset, int length) =0;
			virtual void getBAarray(const Token&, ArrayOfBitArray&, int offset, int length) =0;
			//----------------------------
			//  The validate methods.
			virtual void validateIarray (const Token&, int offset, const ConstArrayOfInt&) =0;
			virtual void validateLLarray(const Token&, int offset, const ConstArrayOfLongLong&) =0;
			virtual void validateDarray (const Token&, int offset, const ConstArrayOfDouble&) =0;
			virtual void validateBarray (const Token&, int offset, const ConstArrayOfBool&) =0;
			virtual void validateOarray (const Token&, int offset, const ConstArrayOfOctet&) =0;
			virtual void validateSarray (const Token&, int offset, const ConstArrayOfString&) =0;
			virtual void validateBAarray(const Token&, int offset, const ConstArrayOfBitArray&) =0;
			//----------------------------
			//  The cache methods.
			virtual void cacheIarray (const Token&, int offset, const ConstArrayOfInt&) =0;
			virtual void cacheLLarray(const Token&, int offset, const ConstArrayOfLongLong&) =0;
			virtual void cacheDarray (const Token&, int offset, const ConstArrayOfDouble&) =0;
			virtual void cacheBarray (const Token&, int offset, const ConstArrayOfBool&) =0;
			virtual void cacheOarray (const Token&, int offset, const ConstArrayOfOctet&) =0;
			virtual void cacheSarray (const Token&, int offset, const ConstArrayOfString&) =0;
			virtual void cacheBAarray(const Token&, int offset, const ConstArrayOfBitArray&) =0;
			//----------------------------
			//  The request methods.
			virtual RequestID requestIarray (const Token&, int offset, int length) =0;
			virtual RequestID requestLLarray(const Token&, int offset, int length) =0;
			virtual RequestID requestDarray (const Token&, int offset, int length) =0;
			virtual RequestID requestBarray (const Token&, int offset, int length) =0;
			virtual RequestID requestOarray (const Token&, int offset, int length) =0;
			virtual RequestID requestSarray (const Token&, int offset, int length) =0;
			virtual RequestID requestBAarray(const Token&, int offset, int length) =0;
			//----------------------------
			//  The retrieve methods.
			virtual void retrieveIarray (RequestID, ArrayOfInt&) =0;
			virtual void retrieveLLarray(RequestID, ArrayOfLongLong&) =0;
			virtual void retrieveDarray (RequestID, ArrayOfDouble&) =0;
			virtual void retrieveBarray (RequestID, ArrayOfBool&) =0;
			virtual void retrieveOarray (RequestID, ArrayOfOctet&) =0;
			virtual void retrieveSarray (RequestID, ArrayOfString&) =0;
			virtual void retrieveBAarray(RequestID, ArrayOfBitArray&) =0;
			//----------------------------------------------------------------------
			//----------------------------------------------------------------------
			virtual void clearRequests() =0; // Clear any unconsumed requests.

			//----------------------------------------------------------------------
			//----------------------------------------------------------------------
			// Helper object used for holding the transaction data for 
			//  both data caching and request/retrieval operations.
			//  In a remote mode it is used for all transaction types.
			class TransactionData {
			protected:
				union {
					int           valI;
					long64        valLL;
					double        valD;
					bool          valB;
					unsigned char valO;
					struct {
						union {
							int           *ptrAI;
							long64        *ptrALL;
							double        *ptrAD;
							bool          *ptrAB;
							unsigned char *ptrAO;
							std::string   *ptrAS;
							BitArray *ptrABA;
						};
						int size;
					} arr;
				} _theData;
				std::string _valS; // Strings cannot transfer ownership so treat it seperately.
				int _state;

				void handleError(int state) const;
				void clearOwnership();

			public:
				TransactionData();
				virtual ~TransactionData();
				//------------------------------------------------------------
				// Should used for on empty rhs, since it makes complete copy. 
				//  If done on an empty object is basically a no-op.
				virtual void copy(const TransactionData&);
				//------------------------------------------------------------

				enum { Empty=0x0, 
					   SingleI=0x01, SingleLL=0x02, SingleD=0x03, SingleB=0x04, SingleO=0x05, SingleS=0x06, SingleBA=0x07, 
					   ArrayI =0x11,  ArrayLL=0x12,  ArrayD=0x13,  ArrayB=0x14,  ArrayO=0x15,  ArrayS=0x16,  ArrayBA=0x17,
					   ArrayMask =0x10, DataTypeMask =0xFF };

				const char* stateName(int) const;
				int state() const { return _state; }

				// These take the held data, once called the object is empty.
				virtual void take(TransactionData&);
				//-------------------
				void takeI (int &);
				void takeLL(long64 &);
				void takeD (double &);
				void takeB (bool &);
				void takeO (unsigned char&);
				void takeS (std::string&);
				void takeBA(BitArray&);
				void takeIarray (ArrayOfInt&);
				void takeLLarray(ArrayOfLongLong&);
				void takeDarray (ArrayOfDouble&);
				void takeBarray (ArrayOfBool&);
				void takeOarray (ArrayOfOctet&);
				void takeSarray (ArrayOfString&);
				void takeBAarray(ArrayOfBitArray&);

				// These allow viewing of the held data.
				int           valI () const;
				long64        valLL() const;
				double        valD () const;
				bool          valB () const;
				unsigned char valO () const;
				const std::string &valS () const;
				ConstBitArray        valBA() const;
				ConstArrayOfInt      valIarray()  const;
				ConstArrayOfLongLong valLLarray() const;
				ConstArrayOfDouble   valDarray()  const;
				ConstArrayOfBool     valBarray()  const;
				ConstArrayOfOctet    valOarray()  const;
				ConstArrayOfString   valSarray()  const;
				ConstArrayOfBitArray valBAarray() const;

			private: // Force non-const copies so ownership changes.
				TransactionData(const TransactionData&);
				TransactionData &operator=(const TransactionData&);
			};

			//----------------------------------------------------------------------
		private: // Disallow copies of any kind.
			CapArea(const CapArea&);
			CapArea &operator=(const CapArea&);
		};
	}
}
