/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CallbackToken.h" // Assure can compile standalone.
#include "cosmlib/token/TokenCodeSet.h"

using namespace LTXC;
using Cosmos::CapImpl::CallbackToken;

//-------------------------------------------------------------------------------------------
namespace {
	std::string constructDescription(const char *d, const Cosmos::CapImpl::TokenSpec &s) 
	{
		const Cosmos::TokenCodeSet *tset(s.getTSet(0));
		std::string desc;
		if      (!tset && !d) desc = "description unavailable";
		else if (!tset)       desc = d;
		else if (!d)          desc = "Tokenvalues: " + tset->list();
		else {
			desc = d;
			desc += ": ";
			desc += tset->list();
		}
		return desc;
	}
}

//-------------------------------------------------------------------------------------------
CallbackToken::CallbackToken(const char *t, const char *d):
	OwnerLeafToken(t), _myDesc(d?d:"description unavailable")
{
}

CallbackToken::CallbackToken(const Cosmos::LeafToken &t, const char *d):
	OwnerLeafToken((const Cosmos::Token&)t), _myDesc(d?d:"description unavailable")
{
}

CallbackToken::CallbackToken(const char *t, const char *d, const Cosmos::CapImpl::TokenSpec &s):
	OwnerLeafToken(t), _myDesc(constructDescription(d,s).c_str()), _mySpec(s)
{
}

CallbackToken::CallbackToken(const Cosmos::LeafToken &t, const char *d, const Cosmos::CapImpl::TokenSpec &s):
	OwnerLeafToken((const Cosmos::Token&)t), _myDesc(constructDescription(d,s).c_str()), _mySpec(s)
{
}

CallbackToken::~CallbackToken()
{
}

const Cosmos::CapImpl::TokenSpec &CallbackToken::getSpec() const
{
	return _mySpec;
}

const Cosmos::CapImpl::TokenDesc &CallbackToken::getDesc() const
{
	return _myDesc;
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------		
