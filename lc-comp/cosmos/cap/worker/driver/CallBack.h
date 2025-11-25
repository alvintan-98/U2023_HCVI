/*************************************************************************\    
* (c) Copyright 2002-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CapImpl::CallBack
 *   The base-class object used for callback functionality for all
 *   Cap registered capabilities.
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwCallback implementation.
*/

#pragma once

#include "CallbackToken.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/thread_support/AtomicCounter.h"
#include "cap/worker/server/CapContext.h"

namespace LTXC
{
	namespace Cosmos {
		class TokenCodeSet;
		class CapContext;
		class CapFactory;

		namespace CapImpl {

			class CallBack {
				friend std::ostream &operator<<(std::ostream&, const CallBack&);

				mutable AtomicCounter _refCount;
				const CallbackToken &_myToken;
				const KeyToken &_myId;
				CapFactory *_myFactory;

			public:
				typedef enum { NoType=0, // Coding allows support of any type in "ANY" interface.
							   IType=0x01010101, LLType=0x02020202, DType =0x04040404, BType=0x08080808,
							   OType=0x10101010, SType =0x20202020, BAType=0x40404040, 
							   SetSMask=0x0000007f,  GetSMask=0x00007f00,
							   SetAMask =0x007f0000, GetAMask =0x7f000000,
							   SpecialType=0x80808080, // Codes for special types. (4 possible)
							   SetAreaType=0x00000080,
							   GetAreaType=0x00008000,
							   InvokeType =0x00800000 } MethodType;

				// Generic translator for methodType mask to a printable string.
				static std::string getTypeName(unsigned int mask, bool validate =false);

			protected:
				unsigned int _methodMask;

				CallBack(const CallbackToken &n, CapFactory *fac);
				virtual ~CallBack() {}; // Only deletable by destroy method.
				
				// Extension to the bool <--> string decoding is modified by overloading these methods.
				virtual const TokenCodeSet &getBoolTranslateSet() const; // used for Str->Bool 

			public:
				int  getRefCount() const { return _refCount.get(); }
				void incRefCount() const { _refCount.inc(); }
				void destroy()           { if (_refCount.dec()) delete this; }
				
				//--------------------------------------------------------
				static const TokenCodeSet &defaultBoolTranslateSet();
				static const char *defaultTranslateBtoS(bool);
				//--------------------------------------------------------
				const KeyToken           &getId() const { return  _myId; }
				CapFactory          &getFactory() const { return *_myFactory; }
				virtual unsigned int methodType() const { return _methodMask; }

				virtual const CallbackToken &getCBToken() const { return _myToken; }
				virtual const LeafToken        &getLeaf() const { return  getCBToken(); }
				virtual const TokenSpec        &getSpec() const { return  getCBToken().getSpec(); }
				virtual const TokenDesc        &getDesc() const { return  getCBToken().getDesc(); }

				void accessErr(int aType, unsigned int aMask, CapContext&, bool validate =false);
				
				bool isMultiValue(unsigned int m= 0) const;
				std::string getTypeName() const;
				std::string getTokenName() const;

				// Add any autoLog trace info (Ita adds RsrcName).
				virtual void addTraceInfo(std::ostream&, Cosmos::CapContext&) const { }

				virtual bool translateStoB(const std::string&, CapContext&) const;
				virtual const char *translateBtoS(bool, CapContext&) const;

				typedef enum { TDesc=0x01, TType=0x02, TSpec=0x04, TAll=0x07 } CDescFlags;
				virtual void describe(CDescFlags, std::ostream&, const std::string &offs, CapContext&);

				//-----------------------------------------------------------------------------------------
				// The area relation methods.
				virtual void setArea(CapContext &value, CapContext&); // Extract area info from the value context.
				virtual const CapRoute::Node *getArea(CapContext &value, CapContext&); // Stuff area information into value context.
				//---------------------------------------
				// The callBack actionable methods.
				virtual void invoke(CapContext&);
				//---------------------------------------
				// The callBack set methods.
				virtual void setI (    int, CapContext&);
				virtual void setLL( long64, CapContext&);
				virtual void setD ( double, CapContext&);
				virtual void setB (   bool, CapContext&);
				virtual void setO (unsigned char, CapContext&);
				virtual void setS (const std::string&, CapContext&);
				virtual void setBA(const ConstBitArray&, CapContext&);
				virtual void setIarray (const ConstArrayOfInt     &, int idx, int len, CapContext&);
				virtual void setLLarray(const ConstArrayOfLongLong&, int idx, int len, CapContext&);
				virtual void setDarray (const ConstArrayOfDouble  &, int idx, int len, CapContext&);
				virtual void setBarray (const ConstArrayOfBool    &, int idx, int len, CapContext&);
				virtual void setOarray (const ConstArrayOfOctet   &, int idx, int len, CapContext&);
				virtual void setSarray (const ConstArrayOfString  &, int idx, int len, CapContext&);
				virtual void setBAarray(const ConstArrayOfBitArray&, int idx, int len, CapContext&);
				//-----------------------------------------------------------------------------------------
				// The callBack get methods.
				virtual void getI (    int&, CapContext&);
				virtual void getLL( long64&, CapContext&);
				virtual void getD ( double&, CapContext&);
				virtual void getB (   bool&, CapContext&);
				virtual void getO (unsigned char&, CapContext&);
				virtual void getS (  std::string&, CapContext&);
				virtual void getBA(BitArray&, CapContext&);
				virtual void getIarray (ArrayOfInt     &, int idx, int len, CapContext&);
				virtual void getLLarray(ArrayOfLongLong&, int idx, int len, CapContext&);
				virtual void getDarray (ArrayOfDouble  &, int idx, int len, CapContext&);
				virtual void getBarray (ArrayOfBool    &, int idx, int len, CapContext&);
				virtual void getOarray (ArrayOfOctet   &, int idx, int len, CapContext&);
				virtual void getSarray (ArrayOfString  &, int idx, int len, CapContext&);
				virtual void getBAarray(ArrayOfBitArray&, int idx, int len, CapContext&);
				//-----------------------------------------------------------------------------------------
				// The callBack validate methods.
				virtual void validateI (    int, CapContext&);
				virtual void validateLL( long64, CapContext&);
				virtual void validateD ( double, CapContext&);
				virtual void validateB (   bool, CapContext&);
				virtual void validateO (unsigned char, CapContext&);
				virtual void validateS (const std::string&, CapContext&);
				virtual void validateBA(const ConstBitArray&, CapContext&);	
				virtual void validateIarray (const ConstArrayOfInt    &,  int idx, int len, CapContext&);
				virtual void validateLLarray(const ConstArrayOfLongLong&, int idx, int len, CapContext&);
				virtual void validateDarray (const ConstArrayOfDouble  &, int idx, int len, CapContext&);
				virtual void validateBarray (const ConstArrayOfBool    &, int idx, int len, CapContext&);
				virtual void validateOarray (const ConstArrayOfOctet   &, int idx, int len, CapContext&);
				virtual void validateSarray (const ConstArrayOfString  &, int idx, int len, CapContext&);
				virtual void validateBAarray(const ConstArrayOfBitArray&, int idx, int len, CapContext&);
				//-----------------------------------------------------------------------------------------
				
			private: // Disallow copies of any kind.
				CallBack(const CallBack &);
				CallBack &operator=(const CallBack &);
			};
		}
	}
}
