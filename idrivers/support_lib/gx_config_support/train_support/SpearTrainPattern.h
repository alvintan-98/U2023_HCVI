/*************************************************************************\
* (c) Copyright 2014, XCerra Corporation                                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of XCerra.  Unless otherwise agreed to in       *
*   writing by XCerra, you have no license to use or exploit this         *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of XCerra.                 *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "cosmlib/string_util/EnvAccess.h"

namespace {
	const int _vecData[128]={
		0x10101010, 0x10101010, static_cast<int>(0xefefefef), static_cast<int>(0xefefefef), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), 0xc00000, 0xc00017, 
		0x0, 0x0, static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), 0x0, 0x0, 
		0x10101010, 0x10101010, static_cast<int>(0xefefefef), static_cast<int>(0xefefefef), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), 0x0, 0xd00000, 
		0x0, 0x0, static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), 0x0, 0x0, 
		0x0, 0x0, static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), 0x20, 0x0, 
		0x10101010, 0x10101010, static_cast<int>(0xefefefef), static_cast<int>(0xefefefef), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), 0x20, 0xc00017, 
		0x0, 0x0, static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), 0x20, 0x0, 
		0x10101010, 0x10101010, static_cast<int>(0xefefefef), static_cast<int>(0xefefefef), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), 0x20, 0xd00000, 
		0x0, 0x0, static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), 0x20, 0x0, 
		0x0, 0x0, static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), 0x20, 0x0, 
		0x0, 0x0, static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), static_cast<int>(0xffffffff), 0x0, 0x500000, 
		0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 
		0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 
		0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 
		0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 
		0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0
	};
	LTXC::Cosmos::ConstArrayOfInt vecData(_vecData,128,false);
	const int pat_begin0(0x0);
	const int pat_end0(0xa);
}
