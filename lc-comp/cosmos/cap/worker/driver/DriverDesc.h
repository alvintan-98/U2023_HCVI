/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CapImpl::DriverDesc
 *  Driver descrition object for Cap callback documentation.
 *
*/
/*
Acknowledgments: Derived from the XTOS ITA::DriverDesc implementation.
*/

#pragma once

#include <string>

namespace LTXC
{
	namespace Cosmos {
		namespace CapImpl {

			class DriverDesc {
			public:
				DriverDesc() {};
				DriverDesc(const std::string&) {};
				virtual ~DriverDesc() {};
				
			private: // Disallow copies.
				DriverDesc(const DriverDesc&);
				DriverDesc &operator=(const DriverDesc&);
			};
		}
	}
}

