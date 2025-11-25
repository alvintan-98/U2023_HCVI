/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CapRoute::TokenParser interface, used by CapFactory's to parse 
 *  context specific tokens, such as user defined block / item names.
 *  This routine is only called when the token is unknown at a specific 
 *  point in the route-tree. When called this routine is given a 
 *  reference to the current routeNode and the token.  The parser 
 *  is responsible to return the appropriate next route-node and
 *  update the token for further processing.  If no match is found
 *  a <Null> route-node is to be returned.
 *
 * NOTE:: A NULL CapContext will be passed to this routine in many cases.
 *  However for the real CAP call usage, the CapContext will always be valid
 *  and should be used to pass any token derived data on to the lower level
 *  routines further down the token-parsing sequence.
*/
/*
Acknowledgments: Derived from the XTOS ITA::TokenParser implementation.
*/

#pragma once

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
			class Item; 
			class Node;

			class ParseToken {
				CapFactory *_myFactory;
				mutable AtomicCounter _refCount;
			
			protected:
				ParseToken(CapFactory *fac): _myFactory(fac) {};

			public:
				virtual ~ParseToken() {};
				
				int  getRefCount() const { return _refCount.get(); }
				void incRefCount() const { _refCount.inc(); }
				void destroy()           { if (_refCount.dec()) delete this; }
				
				// The worker method.
				virtual const Item *findItem(Token&, const Node&, CapContext*)= 0;
				
			private: // Disallow copies of any kind.
				ParseToken(const ParseToken&);
				ParseToken &operator=(const ParseToken&);
			};

			//----------------------------------------------------------------------------------------------
			//----------------------------------------------------------------------------------------------
			template<class CLASS> class TokenParser : public ParseToken {
			public:
				//----------------Signature of callback routine.------------------------------
				typedef const Item *(CLASS::*ParseMd)(Token&, const Node&, CapContext*);
				//-----------------------------------------------------------------------------
				TokenParser(CLASS *c, ParseMd p): ParseToken(c), _class(c), _parseMd(p) {}
				virtual ~TokenParser() {}

				const Item *findItem(Token &curT, const Node &curN, CapContext *cxt) {
					return (_class->*_parseMd)(curT, curN, cxt); 
				}

			protected:
				CLASS  *_class;
				ParseMd _parseMd;

			private: // Disallow any copies.
				TokenParser(const TokenParser&);
				TokenParser &operator=(const TokenParser&);
			};
		}
	}
}

