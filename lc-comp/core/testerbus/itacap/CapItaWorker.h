#ifndef _CORE_TESTERBUS_CAPITAWORKER_H_
#define _CORE_TESTERBUS_CAPITAWORKER_H_
/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Core TesterBus::CapItaWorker  subclass from Cosmos::CapImpl::CallBack
 *   The worker object that handles the conversion to a 
 *    Resourced ItaCallBack for the selected instruments.
 *
 *   From an overall perspective, the CapWorker handles the top-level token
 *   based routing to the associated CapToItaWorker.
 *   This worker then handles the Instrument type-iteration based on 
 *   the current resource.  For reads, the CapContext read mode is used
 *   to determine the proper multi-resource base read needed.
*/
/*
Acknowledgments: Derived from the XTOS ITA::ItaWorker implementation.
*/
#include "ItaCallBack.h"

namespace LTXC
{
	namespace Core {
		class InstrumentTypeInfo;

		namespace TesterBus {

			class CapItaWorker : public Cosmos::CapImpl::CallBack {
			public: // Only one public registration method.

				static void addCB(const Cosmos::Token &area, const Cosmos::Token &token, ItaCallBack *cb);
				static void removeCB(const Cosmos::Token &area, const Cosmos::Token &token,
									 const Core::InstrumentTypeInfo&);

				typedef Cosmos::ManagedObjectVector<ItaCallBack> ITypeCBTable;
				const ITypeCBTable &getCBs() const { return _instrCBs; } // Access for our execHelper.

				unsigned int methodType() const;

			private: // All other interfaces are private and final.

				Cosmos::CapImpl::CallbackToken *_myCBT;
				ITypeCBTable _instrCBs; // Per instrument type callback table.

				CapItaWorker(Cosmos::CapImpl::CallbackToken*);
				~CapItaWorker(); // Only deletable by destroy method.

				//---------------------------------------
				// Returns callback token of first resourced item, or self if no rsrc item.
				const Cosmos::CapImpl::CallbackToken &getCBToken() const; // 

				void addTraceInfo(std::ostream&, Cosmos::CapContext&) const;

				//const Cosmos::TokenCodeSet &getBoolTranslateSet() const; // used for Str->Bool 
				//bool translateStoB(const std::string&, Cosmos::CapContext&) const;
				//const char *translateBtoS(bool, Cosmos::CapContext&) const;
				//void describe(Cosmos::CapImpl::CallBack::CDescFlags, std::ostream&, 
				//const std::string &offs, Cosmos::CapContext&);

				//-----------------------------------------------------------------------------------------
				void setArea(Cosmos::CapContext &value, Cosmos::CapContext&); 
				const Cosmos::CapRoute::Node *getArea(Cosmos::CapContext &value, Cosmos::CapContext&);
				//---------------------------------------
				void invoke(Cosmos::CapContext&);
				//---------------------------------------
				void setI (    int, Cosmos::CapContext&);
				void setLL(Cosmos::long64, Cosmos::CapContext&);
				void setD ( double, Cosmos::CapContext&);
				void setB (   bool, Cosmos::CapContext&);
				void setO (unsigned char, Cosmos::CapContext&);
				void setS (const std::string&, Cosmos::CapContext&);
				void setBA(const Cosmos::ConstBitArray&, Cosmos::CapContext&);
				void setIarray (const Cosmos::ConstArrayOfInt     &, int idx, int len, Cosmos::CapContext&);
				void setLLarray(const Cosmos::ConstArrayOfLongLong&, int idx, int len, Cosmos::CapContext&);
				void setDarray (const Cosmos::ConstArrayOfDouble  &, int idx, int len, Cosmos::CapContext&);
				void setBarray (const Cosmos::ConstArrayOfBool    &, int idx, int len, Cosmos::CapContext&);
				void setOarray (const Cosmos::ConstArrayOfOctet   &, int idx, int len, Cosmos::CapContext&);
				void setSarray (const Cosmos::ConstArrayOfString  &, int idx, int len, Cosmos::CapContext&);
				void setBAarray(const Cosmos::ConstArrayOfBitArray&, int idx, int len, Cosmos::CapContext&);
				//-----------------------------------------------------------------------------------------
				void getI (    int&, Cosmos::CapContext&);
				void getLL(Cosmos::long64&, Cosmos::CapContext&);
				void getD ( double&, Cosmos::CapContext&);
				void getB (   bool&, Cosmos::CapContext&);
				void getO (unsigned char&, Cosmos::CapContext&);
				void getS (  std::string&, Cosmos::CapContext&);
				void getBA(Cosmos::BitArray&, Cosmos::CapContext&);
				void getIarray (Cosmos::ArrayOfInt     &, int idx, int len, Cosmos::CapContext&);
				void getLLarray(Cosmos::ArrayOfLongLong&, int idx, int len, Cosmos::CapContext&);
				void getDarray (Cosmos::ArrayOfDouble  &, int idx, int len, Cosmos::CapContext&);
				void getBarray (Cosmos::ArrayOfBool    &, int idx, int len, Cosmos::CapContext&);
				void getOarray (Cosmos::ArrayOfOctet   &, int idx, int len, Cosmos::CapContext&);
				void getSarray (Cosmos::ArrayOfString  &, int idx, int len, Cosmos::CapContext&);
				void getBAarray(Cosmos::ArrayOfBitArray&, int idx, int len, Cosmos::CapContext&);
				//-----------------------------------------------------------------------------------------
				void validateI (    int, Cosmos::CapContext&);
				void validateLL(Cosmos::long64, Cosmos::CapContext&);
				void validateD ( double, Cosmos::CapContext&);
				void validateB (   bool, Cosmos::CapContext&);
				void validateO (unsigned char, Cosmos::CapContext&);
				void validateS (const std::string&, Cosmos::CapContext&);
				void validateBA(const Cosmos::ConstBitArray&, Cosmos::CapContext&);	
				void validateIarray (const Cosmos::ConstArrayOfInt    &,  int idx, int len, Cosmos::CapContext&);
				void validateLLarray(const Cosmos::ConstArrayOfLongLong&, int idx, int len, Cosmos::CapContext&);
				void validateDarray (const Cosmos::ConstArrayOfDouble  &, int idx, int len, Cosmos::CapContext&);
				void validateBarray (const Cosmos::ConstArrayOfBool    &, int idx, int len, Cosmos::CapContext&);
				void validateOarray (const Cosmos::ConstArrayOfOctet   &, int idx, int len, Cosmos::CapContext&);
				void validateSarray (const Cosmos::ConstArrayOfString  &, int idx, int len, Cosmos::CapContext&);
				void validateBAarray(const Cosmos::ConstArrayOfBitArray&, int idx, int len, Cosmos::CapContext&);
				//-----------------------------------------------------------------------------------------
				
			private: // Disallow copies of any kind.
				CapItaWorker(const CapItaWorker&);
				CapItaWorker &operator=(const CapItaWorker&);
			};
		}
	}
}
#endif //_CORE_TESTERBUS_CAPITAWORKER_H_
