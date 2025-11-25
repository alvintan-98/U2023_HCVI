/*************************************************************************\
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "TokenCodeSet.h" // Assure can build standalone
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/string_util/OStreamFlags.h"

#include <map>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace LTXC;
using Cosmos::TokenCode;
using Cosmos::TokenCodeSet;

namespace {
	const TokenCodeSet eSet;
}

//-------------------------------------------------------------------------------------------
const TokenCodeSet &TokenCodeSet::emptySet()
{
	return eSet;
}

//-------------------------------------------------------------------------------------------
TokenCode::TokenCode(const char *nm, int cd):
	Token(nm), _code(cd) 
{
}

//-------------------------------------------------------------------------------------------
TokenCode::TokenCode(const char *n, int c, TokenCodeSet &s, const char *d):
	Token(n), _desc(d!=0?d:""), _code(c)
{ 
	s.add(*this);
}

//-------------------------------------------------------------------------------------------
TokenCode::TokenCode(TokenCodeSet &s, int existCode, int aliasCode):
	Token(*s.find(existCode,true)), _code(aliasCode)
{
	s.alias(existCode, aliasCode);
}

//-------------------------------------------------------------------------------------------
TokenCode::~TokenCode()
{
}

//-------------------------------------------------------------------------------------------
const char *TokenCode::name() const
{
	return static_cast<const char*>(orig());
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
TokenCodeSet::TokenCodeSet(bool codesMustBeUnique):
	_mode(codesMustBeUnique?empty:allowCommon)
{
}

//-------------------------------------------------------------------------------------------
TokenCodeSet::TokenCodeSet(const TokenCodeSet &rhs): 
	_tokenMap(rhs._tokenMap), _codeMap(rhs._codeMap), _order(rhs._order), _mode(rhs._mode)
{
}

//-------------------------------------------------------------------------------------------
TokenCodeSet::TokenCodeSet(const TokenCodeSet &rhs, const TokenCodeSet &s2, const TokenCodeSet &s3, 
						   const TokenCodeSet &s4, const TokenCodeSet &s5, const TokenCodeSet &s6):
	_tokenMap(rhs._tokenMap), _codeMap(rhs._codeMap), _order(rhs._order), _mode(rhs._mode)
{
	for(unsigned int i(0); i < s2._order.size(); ++i) add(*s2._order[i]);
	for(unsigned int i(0); i < s3._order.size(); ++i) add(*s3._order[i]);
	for(unsigned int i(0); i < s4._order.size(); ++i) add(*s4._order[i]);
	for(unsigned int i(0); i < s5._order.size(); ++i) add(*s5._order[i]);
	for(unsigned int i(0); i < s6._order.size(); ++i) add(*s6._order[i]);
}

//-------------------------------------------------------------------------------------------
TokenCodeSet::~TokenCodeSet()
{
}

//-------------------------------------------------------------------------------------------
void TokenCodeSet::add(const TokenCode &t)
{
	if (_tokenMap.find(t.key()) != _tokenMap.end()) {
		std::stringstream detail;
		detail<<"key uniqueness error: token= "<<t;
		COSMOS_THROW(RuntimeError, 
					 "TokenCodeSet:add() non-unique value.token pair", detail.str());
	}

	if (_codeMap.find(t.code()) != _codeMap.end()) {
		if (_mode & allowCommon) _mode |= hasCommon;
		else {
			std::stringstream detail;
			detail<<"code uniqueness error: token= "<<t;
			COSMOS_THROW(RuntimeError, 
						 "TokenCodeSet:add() non-unique value.token pair", detail.str());
		}
	}
	_tokenMap[t.key()] = &t;
	_codeMap[t.code()].push_back(&t);
	_order.push_back(&t);
}

//-------------------------------------------------------------------------------------------
void TokenCodeSet::alias(unsigned int existCode, unsigned int aliasCode)
{
	if ((_codeMap.find(existCode) == _codeMap.end()) ||
		(_codeMap.find(aliasCode) != _codeMap.end())) {
		std::stringstream detail;
		if (_codeMap.find(existCode) == _codeMap.end())
			detail<<", existing code: "<<existCode<<" does not exist";
		if (_codeMap.find(aliasCode) != _codeMap.end())
			detail<<", alias code: "<<aliasCode<<" already exists";
		COSMOS_THROW(RuntimeError, 
					 "TokenCodeSet:alias() improper alias definition", detail.str());
	}
	_codeMap[aliasCode] = _codeMap[existCode];
}

//-------------------------------------------------------------------------------------------
const TokenCode *TokenCodeSet::find(const Cosmos::Token &t, bool mustExist) const
{
	TokenMap::const_iterator itr(_tokenMap.find(t.key()));
	if (itr != _tokenMap.end()) return itr->second;
	if (mustExist) {
		std::stringstream detail;
		detail<<" token = "<<t;
		COSMOS_THROW(RuntimeError, 
					 "TokenCodeSet:find() unknown token value", detail.str());
	}
	return 0;
}

//-------------------------------------------------------------------------------------------
const TokenCode *TokenCodeSet::find(int code, bool mustExist) const
{
	CodeMap::const_iterator itr(_codeMap.find(code));
	if (itr != _codeMap.end()) return itr->second.front();
	if (mustExist) {
		std::stringstream detail;
		detail<<" code = "<<code;
		COSMOS_THROW(RuntimeError, 
					 "TokenCodeSet:find() unknown code value", detail.str());
	}
	return 0;
}

//-------------------------------------------------------------------------------------------
std::string TokenCodeSet::name(int code) const
{
	CodeMap::const_iterator itr(_codeMap.find(code));
	if (itr != _codeMap.end()) return itr->second.front()->str();

	std::stringstream str;
	str<<"*Unknown(0x"<<std::hex<<code<<std::dec<<")*";
	return str.str();
}

//-------------------------------------------------------------------------------------------
std::string TokenCodeSet::list(const std::string &base, bool addDescription) const
{
	std::string str(base);
	for(unsigned int i(0), m(_order.size()); i<m; ++i) {
		if (i > 0) str+=',';
		const TokenCode *t(_order[i]);
		str+=t->str();
		if (addDescription && t->hasDescription()) { str+=' '; str+=t->description(); }
	}
	return str;
}

//-------------------------------------------------------------------------------------------
const TokenCodeSet::SortedMap TokenCodeSet::getTokenMap() const
{
	SortedMap tmap;
	for(TokenMap::const_iterator itr(_tokenMap.begin()); itr != _tokenMap.end(); ++itr)
		tmap[itr->second->str()] = itr->second;
	return tmap;

}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
namespace LTXC { namespace Cosmos {
	std::ostream &operator<<(std::ostream &str, const TokenCode &rhs)
	{
		if (OStreamFlags::isXml(str)) {
			str << "<TokenCode>"
				<< "<Name>"<<rhs.str()<<"</Name>"
				<< "<Code>"<<rhs.code()<<"</Code>"
				<< "<Desc>"<<rhs.description()<<"</Desc>"
				<< "</TokenCode>";
		}
		else {
			str << rhs.str();
			if (rhs.hasDescription()) str << "\t= "<< rhs.description();
		}
		return str;
	}
}}

//-------------------------------------------------------------------------------------------
