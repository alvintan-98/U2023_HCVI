#pragma once
/*************************************************************************\
* (c) Copyright 2014-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Msync support.  Enumerate the different Msync events that the Phoenix
 *  infrastructure supports.  See Register EMSYNC_OP in the CPIN functional
 *  spec for descriptions.
 *    
*/

namespace LTXC
{
	namespace Phoenix {
		enum {
			RTCreset      = 0x000,
			ERTCreset     = 0x001,
			MoonAlign     = 0x004,
			MSYNC_OP_DATA = MoonAlign,
			FifoReset     = 0x080,
			ImaLoadEn     = 0x400,
			ImaFifoReset  = 0x800,
		};
	}
}

