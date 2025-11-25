/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CapRoute::Interceptor interface, for CapFactory callback routines, 
 *  to CapImpl::Callbacks, however intercept methods recieve a variable
 *  token for all registered tokens lower in the token parse tree.
 *  A token must be valid for the standard CapCallback processing
 *   for the interceptor to be invoked.
*/
/*
Acknowledgments: Derived from the XTOS ITA::TokenInterceptor implementation.
*/

#pragma once

#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/thread_support/AtomicCounter.h"
#include "cosmlib/token/Token.h"
#include <map>
#include <iostream>

namespace LTXC 
{
	namespace Cosmos { 
		class CapContext;
		class CapFactory;

		namespace CapRoute {
			class Node;

			class InterceptToken {

				CapFactory &_myFactory;
				mutable AtomicCounter _refCount;
			
			protected:
				InterceptToken(CapFactory &fac): _myFactory(fac) {};
				
			public:
				virtual ~InterceptToken() {};
				
				int  getRefCount() const { return _refCount.get(); }
				void incRefCount() const { _refCount.inc(); }
				void destroy()           { if (_refCount.dec()) delete this; }
				
				//-----------------------------------------------------------------------------------------
				//-----------------------------------------------------------------------------------------
				CapFactory &getFactory() const { return _myFactory; }
				//-----------------------------------------------------------------------------------------
				typedef enum { Handled, PassOn, NotHandled, Error } Status;
				//-----------------------------------------------------------------------------------------
				virtual Status setArea(const Token&, CapContext &value, CapContext&)=0;
				virtual const CapRoute::Node *getArea(const Token&, CapContext &value, CapContext&, Status&) =0;
				//-----------------------------------------------------------------------------------------
				// The callBack actionable methods.
				virtual Status invoke (const Token&, CapContext&)=0;
				//-----------------------------------------------------------------------------------------
				// The callBack set methods.
				virtual Status setI (const Token&,    int, CapContext&)=0;
				virtual Status setLL(const Token&, long64, CapContext&)=0;
				virtual Status setD (const Token&, double, CapContext&)=0;
				virtual Status setB (const Token&,   bool, CapContext&)=0;
				virtual Status setO (const Token&,   char, CapContext&)=0;
				virtual Status setS (const Token&, const std::string&, CapContext&)=0;
				virtual Status setBA(const Token&, const ConstBitArray&, CapContext&)=0;
				virtual Status setIarray (const Token&, const ConstArrayOfInt     &, int idx, int len, CapContext&)=0;
				virtual Status setLLarray(const Token&, const ConstArrayOfLongLong&, int idx, int len, CapContext&)=0;
				virtual Status setDarray (const Token&, const ConstArrayOfDouble  &, int idx, int len, CapContext&)=0;
				virtual Status setBarray (const Token&, const ConstArrayOfBool    &, int idx, int len, CapContext&)=0;
				virtual Status setOarray (const Token&, const ConstArrayOfOctet   &, int idx, int len, CapContext&)=0;
				virtual Status setSarray (const Token&, const ConstArrayOfString  &, int idx, int len, CapContext&)=0;
				virtual Status setBAarray(const Token&, const ConstArrayOfBitArray&, int idx, int len, CapContext&)=0;
				//-----------------------------------------------------------------------------------------
				// The callBack get methods.
				virtual Status getI (const Token&,    int&, CapContext&)=0;
				virtual Status getLL(const Token&, long64&, CapContext&)=0;
				virtual Status getD (const Token&, double&, CapContext&)=0;
				virtual Status getB (const Token&,   bool&, CapContext&)=0;
				virtual Status getO (const Token&,   char&, CapContext&)=0;
				virtual Status getS (const Token&, std::string&, CapContext&)=0;
				virtual Status getBA(const Token&, BitArray&, CapContext&)=0;
				virtual Status getIarray (const Token&, ArrayOfInt     &, int idx, int len, CapContext&)=0;
				virtual Status getLLarray(const Token&, ArrayOfLongLong&, int idx, int len, CapContext&)=0;
				virtual Status getDarray (const Token&, ArrayOfDouble  &, int idx, int len, CapContext&)=0;
				virtual Status getBarray (const Token&, ArrayOfBool    &, int idx, int len, CapContext&)=0;
				virtual Status getOarray (const Token&, ArrayOfOctet   &, int idx, int len, CapContext&)=0;
				virtual Status getSarray (const Token&, ArrayOfString  &, int idx, int len, CapContext&)=0;
				virtual Status getBAarray(const Token&, ArrayOfBitArray&, int idx, int len, CapContext&)=0;
				//-----------------------------------------------------------------------------------------
				// The callBack validate methods.
				virtual Status validateI (const Token&,    int, CapContext&)=0;
				virtual Status validateLL(const Token&, long64, CapContext&)=0;
				virtual Status validateD (const Token&, double, CapContext&)=0;
				virtual Status validateB (const Token&,   bool, CapContext&)=0;
				virtual Status validateO (const Token&,   char, CapContext&)=0;
				virtual Status validateS (const Token&, const std::string&, CapContext&)=0;
				virtual Status validateBA(const Token&, const ConstBitArray&, CapContext&)=0;	
				virtual Status validateIarray (const Token&, const ConstArrayOfInt     &, int idx, int len, CapContext&)=0;
				virtual Status validateLLarray(const Token&, const ConstArrayOfLongLong&, int idx, int len, CapContext&)=0;
				virtual Status validateDarray (const Token&, const ConstArrayOfDouble  &, int idx, int len, CapContext&)=0;
				virtual Status validateBarray (const Token&, const ConstArrayOfBool    &, int idx, int len, CapContext&)=0;
				virtual Status validateOarray (const Token&, const ConstArrayOfOctet   &, int idx, int len, CapContext&)=0;
				virtual Status validateSarray (const Token&, const ConstArrayOfString  &, int idx, int len, CapContext&)=0;
				virtual Status validateBAarray(const Token&, const ConstArrayOfBitArray&, int idx, int len, CapContext&)=0;
				//-----------------------------------------------------------------------------------------
				
			private: // Disallow copies of any kind.
				InterceptToken(const InterceptToken&);
				InterceptToken &operator=(const InterceptToken&);
			};

			//-----------------------------------------------------------------------------
			// CapRoute::Interceptor interface, 
			//-----------------------------------------------------------------------------
			//----------------------------------------------------------------------------------------------
			template<class CLASS> class TokenInterceptor : public InterceptToken {
			public:
				//----------------Signature of callback routine.------------------------------
				//typedef InterceptMethod *(CLASS::*ParseMd)(Token&, RouteNode*, CapContext*);
				//-----------------------------------------------------------------------------
				TokenInterceptor(CLASS *c): InterceptToken(*c) {}
				virtual ~TokenInterceptor() {}

			protected:
				CLASS  *_class;

			private: // Disallow any copies.
				TokenInterceptor(const TokenInterceptor&);
				TokenInterceptor &operator=(const TokenInterceptor&);
			};
		}
	}
}

