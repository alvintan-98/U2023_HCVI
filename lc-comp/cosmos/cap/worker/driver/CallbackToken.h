/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CapImpl::CallbackToken
 *  Token object used for registering Cap callback methods.
 *
 * Intended to be created as a static object used for callback registration.
 *  Using TokenSpec and TokenDesc capability provides self documentation 
 *   to the system.
 *
*/
/*
Acknowledgments: Derived from the XTOS ITA::CallbackToken implementation.
*/

#pragma once

#include "cosmlib/token/Token.h"
#include <map>
#include <iostream>
#include "TokenSpec.h"
#include "TokenDesc.h"

namespace LTXC
{
	namespace Cosmos {
		namespace CapImpl {

			class CallbackToken : public Cosmos::OwnerLeafToken {

				TokenDesc       _myDesc;
				TokenSpec       _mySpec;

			public:
				// CallbackToken's only creatable explicitly.
				//  It must be a STATIC object, references to the contained LeafToken / Spec / Desc 
				//  are used by the Cap routing system and must remain is scope for life of system.
				explicit CallbackToken(const char *token, const char *desc=0);
				explicit CallbackToken(const LeafToken &token, const char *desc=0);
				explicit CallbackToken(const char *token, const char *desc, const TokenSpec&);
				explicit CallbackToken(const LeafToken &token, const char *desc, const TokenSpec&);
				~CallbackToken();

				const TokenSpec &getSpec() const;
				const TokenDesc &getDesc() const;

			private: // Disallow any copies.
				CallbackToken(CallbackToken const &);
				CallbackToken &operator=(CallbackToken const &);
			};
		}
	}
}

