/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "TokenSpec.h" // Assure can compile standalone.
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "cosmlib/token/TokenCodeSet.h"

using namespace LTXC;
using Cosmos::CapImpl::TokenSpec;

//-------------------------------------------------------------------------------------------
namespace {
	std::string specName(TokenSpec::SpecType t) {
		switch (t) {
		case TokenSpec::TCodeSet: return "TokenCodeSet";
		case TokenSpec::DMinMax:  return "DMinMax";
		case TokenSpec::LMinMax:  return "LMinMax";
		case TokenSpec::UMinMax:  return "UMinMax";
		default:                  return "Empty";
		}
	}
}

//-------------------------------------------------------------------------------------------
TokenSpec::~TokenSpec()
{
}

//-------------------------------------------------------------------------------------------
TokenSpec::TokenSpec(SpecType t):
	 _parent(0), _type(t)
{
	_L.min =0;
	_L.max =0;
	_L.lsb =0;
}

//-------------------------------------------------------------------------------------------
TokenSpec::TokenSpec():
	_parent(0), _type(Empty)
{
	_L.min =0;
	_L.max =0;
	_L.lsb =0;
}

//-------------------------------------------------------------------------------------------
TokenSpec::TokenSpec(const Cosmos::TokenCodeSet &tSet):
	_parent(0), _type(TCodeSet)
{
	_L.min =0;
	_L.max =0;
	_L.lsb =0;
	_tSet = &tSet;
}

//-------------------------------------------------------------------------------------------
TokenSpec::TokenSpec(double dmin, double dmax, double dlsb):
	_parent(0), _type(DMinMax)
{
	_D.min =dmin;
	_D.max =dmax;
	_D.lsb =dlsb;
}

//-------------------------------------------------------------------------------------------
TokenSpec::TokenSpec(Cosmos::long64 imin, Cosmos::long64 imax, Cosmos::long64 ilsb, bool us):
	_parent(0), _type(us?UMinMax:LMinMax)
{
	_L.min =imin;
	_L.max =imax;
	_L.lsb =ilsb;
}

//-------------------------------------------------------------------------------------------
TokenSpec::TokenSpec(const TokenSpec &rhs):
	_parent(isParent()?&rhs:0), _type(rhs._type)
{
	if (!_parent) {
		_L.min = rhs._L.min;
		_L.max = rhs._L.max;
		_L.lsb = rhs._L.lsb;
	}
	else {
		_L.min =0;
		_L.max =0;
		_L.lsb =0;
	}
}

//-------------------------------------------------------------------------------------------
const Cosmos::TokenCodeSet *TokenSpec::getTSet(Cosmos::CapContext *cxt) const {
	return (_parent ? _parent->getTSet(cxt) : (_type == TCodeSet) ? _tSet : 0); 
}

//-------------------------------------------------------------------------------------------
double TokenSpec::getDMin(Cosmos::CapContext &cxt) const {
	return (_parent ? _parent->getDMin(cxt) : (_type == DMinMax) ? _D.min : 0);
}

double TokenSpec::getDMax(Cosmos::CapContext &cxt) const {
	return (_parent ? _parent->getDMax(cxt) : (_type == DMinMax) ? _D.max : 0);
}

double TokenSpec::getDLsb(Cosmos::CapContext &cxt) const {
	return (_parent ? _parent->getDLsb(cxt) : (_type == DMinMax) ? _D.lsb : 0);
}

//-------------------------------------------------------------------------------------------
Cosmos::long64 TokenSpec::getLMin(Cosmos::CapContext &cxt) const {
	return (_parent ? _parent->getLMin(cxt) : 
			((_type == LMinMax) || (_type == UMinMax)) ? _L.min : 0);
}

Cosmos::long64 TokenSpec::getLMax(Cosmos::CapContext &cxt) const {
	return (_parent ? _parent->getLMax(cxt) :
			((_type == LMinMax) || (_type == UMinMax)) ? _L.max : 0);
}

Cosmos::long64 TokenSpec::getLLsb(Cosmos::CapContext &cxt) const {
	return (_parent ? _parent->getLMax(cxt) :
			((_type == LMinMax) || (_type == UMinMax)) ? _L.lsb : 0);
}

//-------------------------------------------------------------------------------------------
void TokenSpec::describe(std::ostream &str, const std::string &offs, Cosmos::CapContext &cxt) const
{
	if (OStreamFlags::isXml(str)) {
		str << "<Spec>"
			<< "<Type>"<<specName(getType())<<"</Type>";
		if (_parent) str << "<ParentSpec/>";
		if (getType() == DMinMax) {
			str << "<Double>"
				<< "<Min>"<<RealValue(getDMin(cxt))<<"</Min>"
				<< "<Max>"<<RealValue(getDMax(cxt))<<"</Max>";
			double lsb = getDLsb(cxt);
			if (!RealValue(lsb).isZero()) str << "<Lsb>"<<RealValue(lsb)<<"</Lsb>";
			str << "</Double>";
		}
		else if (getType() == LMinMax) {
			str << "<Signed>"
				<< "<Min>"<<getLMin(cxt)<<"</Min>"
				<< "<Max>"<<getLMax(cxt)<<"</Max>";
			long64 lsb = getLLsb(cxt);
			if (lsb != 0) str << "<Lsb>"<<lsb<<"</Lsb>";
			str << "</Signed>";
		}
		else if (getType() == UMinMax) {
			str << "<Unsigned>"<<std::hex
				<< "<Min>0x"<<getLMin(cxt)<<"</Min>"
				<< "<Max>0x"<<getLMax(cxt)<<"</Max>";
			long64 lsb = getLLsb(cxt);
			if (lsb != 0) str << "<Lsb>0x"<<lsb<<"</Lsb>";
			str << "</UnSigned>"<<std::dec;
		}
		else if (getType() == TCodeSet) {
			str << "<CodeSet>";
			const TokenCodeSet::SortedMap &cmap(getTSet(&cxt)->getTokenMap());
			for(TokenCodeSet::SortedMap::const_iterator itr(cmap.begin()); itr != cmap.end(); ++itr)
				str << *(itr->second) << std::endl;
			str << "</CodeSet>";
		}
		str << "</Spec>";
	}
	else if (getType() == DMinMax) {
		str << "Min/Max= "<<RealValue(getDMin(cxt))<<"/"<<RealValue(getDMax(cxt));
		double lsb = getDLsb(cxt);
		if (!RealValue(lsb).isZero()) str << ", Lsb= "<<RealValue(lsb);
	}
	else if (getType() == LMinMax) {
		str << "Min/Max= " <<getLMin(cxt)<<"/"<<getLMax(cxt);
		long64 lsb = getLLsb(cxt);
		if (lsb != 0) str << ", Lsb= "<<lsb;
	}
	else if (getType() == UMinMax) {
		str << "Min/Max= 0x"<<std::hex<<getLMin(cxt)<<"/0x"<<getLMax(cxt);
		long64 lsb = getLLsb(cxt);
		if (lsb != 0) str << ", Lsb= 0x"<<lsb;
		str << std::dec;
	}
	else if (getType() == TCodeSet) {
		const TokenCodeSet *tset(getTSet(&cxt));
		const TokenCodeSet::SortedMap &cmap(tset->getTokenMap());
		if (!cmap.empty()) {
			TokenCodeSet::SortedMap::const_iterator itr(cmap.begin()); 
			if (itr->second->hasDescription()) {
				for(; itr != cmap.end(); ++itr)
					str << std::endl << offs << *(itr->second);
			}
			else str << "Codes: "<<tset->list();
		}
	}
}

//--------------------------------------------------------------------------------------------
namespace LTXC { namespace Cosmos { namespace CapImpl {
	std::ostream &operator<<(std::ostream &str, const TokenSpec &rhs)
	{ // Print debug type of info.
		if (OStreamFlags::isXml(str)) {
			str << "<Spec>"
				<< "<Type>"<<specName(rhs.getType())<<"</Type>";
			if (rhs._parent) str << "<ParentSpec/>";
			str << "</Spec>";
		}
		else {
			str << "Spec: "<<specName(rhs.getType());
			if (rhs._parent) str << ", hasParent";
		}
		return str;
	}
}}}

//--------------------------------------------------------------------------------------------
