/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "TokenDesc.h" // Assure can compile standalone.

using namespace LTXC;
using Cosmos::CapImpl::TokenDesc;

//-------------------------------------------------------------------------------------------
TokenDesc::~TokenDesc()
{
}

TokenDesc::TokenDesc() 
{
}

TokenDesc::TokenDesc(const char *n):
	_myDesc(n) 
{
}
//-------------------------------------------------------------------------------------------
void TokenDesc::updateDesc(const std::string &s) 
{
	_myDesc = s;
}

const std::string &TokenDesc::getDesc() const
{
	return _myDesc;
}

//--------------------------------------------------------------------------------------------
namespace LTXC { namespace Cosmos { namespace CapImpl {
	std::ostream &operator<<(std::ostream &str, const TokenDesc &rhs)
	{
		str << rhs.getDesc();
		return str;
	}
}}}

//--------------------------------------------------------------------------------------------
