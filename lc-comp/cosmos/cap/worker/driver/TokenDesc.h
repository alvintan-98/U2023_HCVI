/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CapImpl::TokenDesc
 *  Token descrition object for Cap callback documentation.
 *
 * ** Object is constructed so it will be auto-created on the call 
 *  stack and the CallBackToken will copy the contents into itself.
*/
/*
Acknowledgments: Derived from the XTOS ITA::TokenDesc implementation.
*/

#pragma once

#include <string>

namespace LTXC
{
	namespace Cosmos {
		namespace CapImpl {

			class TokenDesc {
				friend std::ostream &operator<<(std::ostream&, const TokenDesc&);
				std::string _myDesc;

			public:
				TokenDesc();
				TokenDesc(const char *n);
				virtual ~TokenDesc();
				
				void updateDesc(const std::string&);

				const std::string &getDesc() const;

			private: // Disallow copies.
				TokenDesc(const TokenDesc&);
				TokenDesc &operator=(const TokenDesc&);
			};
		}
	}
}

