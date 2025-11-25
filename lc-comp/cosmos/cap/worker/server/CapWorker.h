/*************************************************************************\    
* (c) Copyright 2002-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CAP::CapArea::CapWorker interface,
 *   Implements the worker element of a Cap interface.
 *
 *   CapWorker is designed as a leaf class.  
 *    It only has private data/interfaces.  All functionality 
 *    is achieved through the CapArea interface it implements.
 *
 *   The CapWorker is access directly for inprocess cap users and
 *   remotely thru the CapServer/Servant interface for remote clients.
 *
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwArea implementation.
*/

#pragma once

#include "cap/area/CapArea.h"
#include "cosmlib/autolog/AutoLog.h"
#include "CapContext.h"

namespace LTXC
{
	namespace Cosmos {
		namespace CapRoute { class Node; }
		class CapServant;

		class CapWorker : public CapArea {
			//----------------------------------------------------------------

			CapContext _context;
			const CapRoute::Node *_router;
			int _rdMode;
			bool _traceEnabled;
			ManagedObjectPointer<AutoLog::LogFile> _traceLog;

			//--------------------------------------------------------
			// Holds the current transaction requested data.
			class RequestedData : public TransactionData {
				CapArea::RequestID _seqId;
				OwnerToken _token;
				int _reqType;
				int _offset;
				int _length;

				void _okToStuff(int checkType);

			public:
				~RequestedData();
				RequestedData(int, const Token&, CapArea::RequestID, int offs=0, int len=0);
				RequestedData(const RequestedData&);
				RequestedData &operator=(const RequestedData&);
				//-------------------------------------------------------------
				// Allows usage in ordered std:: objects like std::set<>
				bool operator<(const RequestedData &rhs) {
					// Based on sequence ID so first request is early in list.
					return _seqId < rhs._seqId;
				}
				//------------------------------------------------------------
				CapArea::RequestID requestID() const { return _seqId; }
				const Token   &token() const { return _token; }
				int        offset() const { return _offset; }
				int        length() const { return _length; }
				int requestedType() const { return _reqType; }
				//------------------------------------------------------------
				bool validate(int checkType) const; // Exception if mis-match, true/false = data available.
				// Allow access to fill in the given data, once called
				//  the given data is assumed to be valid till taken.
				//  Only valid on an empty object.

				// Copy makes a local copy of data.
				void copyI (int);
				void copyLL(long64);
				void copyD (double);
				void copyB (bool);
				void copyO (unsigned char);
				void copyS (const std::string&);
				void copyBA(const ConstBitArray&);
				void copyIarray (const ConstArrayOfInt&);
				void copyLLarray(const ConstArrayOfLongLong&);
				void copyDarray (const ConstArrayOfDouble&);
				void copyBarray (const ConstArrayOfBool&);
				void copyOarray (const ConstArrayOfOctet&);
				void copySarray (const ConstArrayOfString&);
				void copyBAarray(const ConstArrayOfBitArray&);

				// Stuff takes ownership of underlying array data where possible.
				void stuffI (int);
				void stuffLL(long64);
				void stuffD (double);
				void stuffB (bool);
				void stuffO (unsigned char);
				void stuffS (const std::string&);
				void stuffBA(BitArray&);
				void stuffIarray (ArrayOfInt&);
				void stuffLLarray(ArrayOfLongLong&);
				void stuffDarray (ArrayOfDouble&);
				void stuffBarray (ArrayOfBool&);
				void stuffOarray (ArrayOfOctet&);
				void stuffSarray (ArrayOfString&);
				void stuffBAarray(ArrayOfBitArray&);
			};
			//-------------------------------------------------

			CapArea::RequestID _reqCount; // Current result request count.
			CapArea::RequestID _requestBase;
			std::vector<RequestedData> _requestData;

			//----------------------------------------------------------------
			CapArea::RequestID allocateRequestID();
			RequestedData &getResult(CapArea::RequestID);
			//----------------------------------------------------------------------
			friend class CapServant; // Only CapServant and ourself can create a new worker.
			CapWorker(const CapRoute::Node&, CapContext*, const std::string&);
			CapWorker *makeArea(const Token&);
			~CapWorker(); // Only deletable by baseclass destroy method.
			//----------------------------------------------------------------------
			// Used from the by the rootArea call for the local server environment.
			CapArea::Pointer newWorker(const Token&);
			//----------------------------------------------------------------------
		public:
			//----------------------------------------------------------------------
			// Beginning of CapArea pure-virtual method implementations.
			//   All access to these interfaces are thru the 
			//   HwArea baseClass to assure consistent usage.
			//----------------------------------------------------------------------
			unsigned int  getWorkerId() const { return _context.getUid(); }
			//----------------------------------------------------------------------
			void setArea(const Token&, CapArea::Pointer);
			CapArea::Pointer getArea(const Token&);
			//----------------------------------------------------------------------
			void setAreaName(const Token&);
			const std::string &getAreaName() const;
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
			void clearRequests();
			//----------------------------------------------------------------------

		public: // Management access to the worker object itself.
			//----------------------------------------------------------------------
			const CapRoute::Node &getRouter() const { return *_router;  }
			CapContext          &getContext()       { return  _context; }
			//----------------------------------------------------------------------
			// These are for Cap Sw debug information, 
			//  available thru the cap.getArea("Debug","") area;
			static unsigned int getNumAreas(bool existing);
 			static void displayAreas(std::ostream&);
			//----------------------------------------------------------------------
			// Internal usage methods for thread checking of the CapArea usage.
			void openActivity();
			void closeActivity();
			class ActiveSession {
				CapWorker &_parent;
			public:
				ActiveSession(CapWorker &p): _parent(p) { 
					_parent.openActivity(); }
				~ActiveSession() {
					_parent.closeActivity(); }
			private:
				ActiveSession(const ActiveSession&);
				ActiveSession &operator=(const ActiveSession&);
			};
			//----------------------------------------------------------------------
			// CapArea read mode for the following getX call, set by user, 
			//  resets to ReadModeANY after each getX call.
			//  Applied to context._readMode in for all getX calls. 
			//  There is a seperation between the CapArea value, set by user,
			//  and the context (active call version) because 
			//  some getX types have default mode other than ANY.
			void setReadMode(int rdMode) { _rdMode = rdMode; }
			int  getReadMode()     const { return _rdMode;   }

			//----------------------------------------------------------------------
			// Local CapArea tracing control, set by user.
			AutoLog::LogFile &getTraceLog() const;
			bool getTraceState() const;
			void setTraceEnable(bool onFlg);
			void setTraceFile(const std::string &fname);
			const std::string &getTraceFileName();
			void closeTraceFile();
				
			//----------------------------------------------------------------------
			// Process shutdown control.
			// Called at earliest known shutdown point.  Stops CapServer / CapServant processing actions.
			static void TerminateServices();
			static bool inShutdown();         // System is in shutdown mode. (set by TerminateServices)

			//----------------------------------------------------------------------
		private: // Disallow copies of any kind.
			CapWorker(const CapWorker&);
			CapWorker &operator=(const CapWorker&);
		};
	}
}
