/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CapImpl::TokenSpec 
 *  Token specification object for Cap callback documentation.
 *
 * ** Object is constructed so it will be auto-created on the call 
 *  stack and the CallBackToken will copy the contents into itself.
 *
 *  If dynamic spec handling is needed, a sub-classed 'Parent' 
 *  TokenSpec class must be implemented with a const static 
 *  instance passed in to the CallBackToken.
*/
/*
Acknowledgments: Derived from the XTOS ITA::TokenSpec implementation.
*/

#pragma once

#include "cosmlib/array/ArrayDefinitions.h"
#include <iostream>

namespace LTXC
{
	namespace Cosmos {
		class CapContext;   // from cosmos/cap/area/CapContext.h
		class TokenCodeSet; // from cosmos/cosmlib/token/TokenCodeSet.h

		namespace CapImpl {

			class TokenSpec {
				friend std::ostream &operator<<(std::ostream&, const TokenSpec&);
			public:
				virtual ~TokenSpec();

				TokenSpec();
				TokenSpec(const TokenSpec &rhs);

				// Given tokenCodeSet must be static object for life of process.
				//  if Dynamic, sub-class the TokenSpec to handle this explicitly.
				TokenSpec(const TokenCodeSet &tSet);

				// Given MinMax values must static, if Dynamic ranging needed,
				//   sub-class the TokenSpec as a parentTSpec to handle this explicitly.
				TokenSpec(double dmin, double dmax, double dlsb);
				TokenSpec(long64 imin, long64 imax, long64 ilsb=0, bool unSig=true);

				typedef enum { Empty, TCodeSet, DMinMax, LMinMax, UMinMax } SpecType;
				SpecType getType() const { return _type; }

				virtual const TokenCodeSet *getTSet(CapContext *cxt) const;
				virtual double getDMin(CapContext &cxt) const;
				virtual double getDMax(CapContext &cxt) const;
				virtual double getDLsb(CapContext &cxt) const;
				virtual long64 getLMin(CapContext &cxt) const;
				virtual long64 getLMax(CapContext &cxt) const;
				virtual long64 getLLsb(CapContext &cxt) const;

				virtual void describe(std::ostream &str, const std::string &offs, CapContext &cxt) const;

			protected:
				// Special constructor for subClassing methods.
				//  isParent must return true when subClassing method used.
				TokenSpec(SpecType t);
				virtual bool isParent() const { return false; }

				union {
					const TokenCodeSet *_tSet;
					struct { double min, max, lsb; } _D;
					struct { long64 min, max, lsb; } _L; // Used for signed/unsigned L,LL,O
				};

			private:
				const TokenSpec *_parent;
				const SpecType   _type;

			private: // Disallow copy construction.
				TokenSpec &operator=(const TokenSpec&);
			};
		}
	}
}
