/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmlib/string_util/OStreamFlags.h"
#include "ItaFactory.h"

using namespace LTXC;
using Core::TesterBus::ItaCallBack;

//-------------------------------------------------------------------------------------------
namespace {
	void accumTName(const std::string &base, const std::string &arr, unsigned int mask, std::string &tname) {
		if (mask & Cosmos::CapImpl::CallBack::IType)  tname += (tname.empty()?"":",")+base+"I"+arr;
		if (mask & Cosmos::CapImpl::CallBack::LLType) tname += (tname.empty()?"":",")+base+"LL"+arr;
		if (mask & Cosmos::CapImpl::CallBack::DType)  tname += (tname.empty()?"":",")+base+"D"+arr;
		if (mask & Cosmos::CapImpl::CallBack::BType)  tname += (tname.empty()?"":",")+base+"B"+arr;
		if (mask & Cosmos::CapImpl::CallBack::OType)  tname += (tname.empty()?"":",")+base+"O"+arr;
		if (mask & Cosmos::CapImpl::CallBack::SType)  tname += (tname.empty()?"":",")+base+"S"+arr;
		if (mask & Cosmos::CapImpl::CallBack::BAType) tname += (tname.empty()?"":",")+base+"BA"+arr;
	}
	std::string getTNameList(unsigned int mask) {
		if (mask == Cosmos::CapImpl::CallBack::NoType)      return "NoCallback";
		std::string tname;
		if (mask & Cosmos::CapImpl::CallBack::InvokeType)   tname += "invoke";
		if (mask & Cosmos::CapImpl::CallBack::SetAreaType)  tname += (tname.empty()?"":",")+std::string("setArea");
		if (mask & Cosmos::CapImpl::CallBack::GetAreaType)  tname += (tname.empty()?"":",")+std::string("getArea");
		accumTName("set", "",      (mask & Cosmos::CapImpl::CallBack::SetSMask), tname);
		accumTName("set", "array", (mask & Cosmos::CapImpl::CallBack::SetAMask), tname);
		accumTName("get", "",      (mask & Cosmos::CapImpl::CallBack::GetSMask), tname);
		accumTName("get", "array", (mask & Cosmos::CapImpl::CallBack::GetAMask), tname);
		return tname;
	}
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
ItaCallBack::ItaCallBack(const Cosmos::CapImpl::CallbackToken &n, Core::ItaFactory *fac):
	_myToken(n), _myId(Cosmos::KeyToken::get(n,false)), _myFactory(fac), _methodMask(0)
{
	if (!fac) {
		std::string tstr;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getLeaf().head().extractFull(tstr)+": No factory given for callback routines."), "");
	}
}

//-------------------------------------------------------------------------------------------
void ItaCallBack::describe(Cosmos::CapImpl::CallBack::CDescFlags flgs, std::ostream &str, 
						   const std::string &offs, Core::ItaContext &cxt)
{
	if (Cosmos::OStreamFlags::isXml(str)) {
		str <<"<ItaCallBack>"
			<< "<Factory>"<<getFactory().getName()<<"</Factory>"
			<< "<Token>"<<getLeaf().str()<<"</Token>"
			<< "<MethodType>"<<getTNameList(methodType())<<"</MethodType>"
			<< "<Description>"<<getDesc()<<"</Description>";
		_myToken.getSpec().describe(str,"",cxt.getCapContext());
		str <<"</ItaCallBack>";
	}
	else {
		str << offs << _myToken.getDesc() << " :: " << getTypeName();
		if (Cosmos::OStreamFlags::isXml(str) ||
			(_myToken.getSpec().getType() != Cosmos::CapImpl::TokenSpec::Empty)) {
			str << ", ";
			_myToken.getSpec().describe(str, offs+"  ", cxt.getCapContext());
		}
	}
}

//-------------------------------------------------------------------------------------------
namespace LTXC { namespace Core { namespace TesterBus {
	std::ostream &operator<<(std::ostream &str, const ItaCallBack &rhs)
	{
		if (Cosmos::OStreamFlags::isXml(str)) {
			str << "<ItaCallBack>"
				<< "<Factory>"<<rhs.getFactory().getName()<<"</Factory>"
				<< "<Token>"<<rhs.getLeaf().str()<<"</Token>"
				<< "<MethodType>"<<getTNameList(rhs.methodType())<<"</MethodType>"
				<< "</ItaCallBack>";
		}
		else str << '['<<rhs.getFactory().getName()<<"] "<<rhs.getLeaf().str()<<" = "<<rhs.getTypeName();
		return str;
	}
}}}
//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
void ItaCallBack::accessErr(int aType, unsigned int aMask, Core::ItaContext &cxt, bool validate)
{
	int mask = aType & aMask;
	if (!mask && aType && aMask) { // Need to figure out the caller mask type.
		while ((aType & 0x7f) == 0) aType >>= 8;
		for (int i = 0; ((i < 4) && ((mask = aType & aMask) == 0)); ++i) aType <<= 8;
	}
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (cxt.getAreaName()+'.'+Cosmos::CapImpl::CallBack::getTypeName(mask,validate)+": is not available."),
				 ("This token supports: "+getTypeName()));
}

//-------------------------------------------------------------------------------------------
const Cosmos::TokenCodeSet &ItaCallBack::getBoolTranslateSet() const
{
	return Cosmos::CapImpl::CallBack::defaultBoolTranslateSet();
}

const char *ItaCallBack::translateBtoS(bool val, Core::ItaContext &cxt) const
{
	return Cosmos::CapImpl::CallBack::defaultTranslateBtoS(val);
}

bool ItaCallBack::translateStoB(const std::string &val, Core::ItaContext &cxt) const
{
	if ((val.size() == 1) && isdigit(val[0])) return (val[0] != '0');
	const Cosmos::TokenCodeSet &decoder(getBoolTranslateSet());
	const Cosmos::TokenCode *tcode(decoder.find(val.c_str()));
	if (tcode) return (tcode->code() & 1);
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (cxt.getAreaName()+".setS: invalid selection."),
				 ("Val="+val+", valid choices: "+decoder.list()));
}

//-------------------------------------------------------------------------------------------
bool ItaCallBack::isMultiValue(unsigned int m) const
{
	if (!m) m = _methodMask;
	return (m & (Cosmos::CapImpl::CallBack::SetAMask | Cosmos::CapImpl::CallBack::GetAMask)) != 0;
}

//-------------------------------------------------------------------------------------------
std::string ItaCallBack::getTypeName() const
{
	return Cosmos::CapImpl::CallBack::getTypeName(_methodMask,false);
}

//-------------------------------------------------------------------------------------------
std::string ItaCallBack::getTokenName() const
{
	std::string tstr;
	return _myToken.extractName(tstr);
}

std::string ItaCallBack::getFullPath() const
{
	std::stringstream sstr;
	sstr<<_myFactory->getAreaName()<<"."<<_myToken.str()<<std::endl;
	return sstr.str();
}

//-------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------
// Real method last-chance - error routines, invoke method
//-------------------------------------------------------------------------------------------
void ItaCallBack::invoke(Core::ItaContext &ctxt) 
{
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (ctxt.getAreaName()+".invoke: is not available"),
				 ("This token supports: "+getTypeName()));
}

const Cosmos::CapRoute::Node *ItaCallBack::getArea(Core::ItaContext&, Core::ItaContext &ctxt) 
{
	return 0; // For getArea, system will do default if callback does not exist.
}

void ItaCallBack::setArea(Core::ItaContext&, Core::ItaContext &ctxt) 
{
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (ctxt.getAreaName()+".setArea: is not available"),
				 ("This token supports: "+getTypeName()));
}

//-----------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
// Final methods - produce error routines, set methods
void ItaCallBack::setI (    int,                      Core::ItaContext &cxt, bool vf) {
	accessErr( Cosmos::CapImpl::CallBack::IType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vf); }
void ItaCallBack::setLL(Cosmos::long64,               Core::ItaContext &cxt, bool vf) {
	accessErr(Cosmos::CapImpl::CallBack::LLType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vf); }
void ItaCallBack::setD ( double,                      Core::ItaContext &cxt, bool vf) {
	accessErr( Cosmos::CapImpl::CallBack::DType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vf); }
void ItaCallBack::setB (   bool,                      Core::ItaContext &cxt, bool vf) {
	accessErr( Cosmos::CapImpl::CallBack::BType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vf); }
void ItaCallBack::setO ( unsigned char,               Core::ItaContext &cxt, bool vf) {
	accessErr( Cosmos::CapImpl::CallBack::OType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vf); }
void ItaCallBack::setS (const std::string&,           Core::ItaContext &cxt, bool vf) {
	accessErr( Cosmos::CapImpl::CallBack::SType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vf); }
void ItaCallBack::setBA(const Cosmos::ConstBitArray&, Core::ItaContext &cxt, bool vf) {
	accessErr(Cosmos::CapImpl::CallBack::BAType, Cosmos::CapImpl::CallBack::SetSMask, cxt, vf); }
void ItaCallBack::setIarray (const Cosmos::ConstArrayOfInt     &,int,int, Core::ItaContext &cxt, bool vf) {
	accessErr( Cosmos::CapImpl::CallBack::IType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vf); }
void ItaCallBack::setLLarray(const Cosmos::ConstArrayOfLongLong&,int,int, Core::ItaContext &cxt, bool vf) {
	accessErr(Cosmos::CapImpl::CallBack::LLType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vf); }
void ItaCallBack::setDarray (const Cosmos::ConstArrayOfDouble  &,int,int, Core::ItaContext &cxt, bool vf) {
	accessErr( Cosmos::CapImpl::CallBack::DType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vf); }
void ItaCallBack::setBarray (const Cosmos::ConstArrayOfBool    &,int,int, Core::ItaContext &cxt, bool vf) {
	accessErr( Cosmos::CapImpl::CallBack::BType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vf); }
void ItaCallBack::setOarray (const Cosmos::ConstArrayOfOctet   &,int,int, Core::ItaContext &cxt, bool vf) {
	accessErr( Cosmos::CapImpl::CallBack::OType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vf); }
void ItaCallBack::setSarray (const Cosmos::ConstArrayOfString  &,int,int, Core::ItaContext &cxt, bool vf) {
	accessErr( Cosmos::CapImpl::CallBack::SType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vf); }
void ItaCallBack::setBAarray(const Cosmos::ConstArrayOfBitArray&,int,int, Core::ItaContext &cxt, bool vf) {
	accessErr(Cosmos::CapImpl::CallBack::BAType, Cosmos::CapImpl::CallBack::SetAMask, cxt, vf); }
//-------------------------------------------------------------------------------------------
// Final methods - produce error routines, get methods
void ItaCallBack::getI (    int&,          Core::ItaContext &cxt) {
	accessErr( Cosmos::CapImpl::CallBack::IType, Cosmos::CapImpl::CallBack::GetSMask, cxt); }
void ItaCallBack::getLL(Cosmos::long64&,   Core::ItaContext &cxt) {
	accessErr(Cosmos::CapImpl::CallBack::LLType, Cosmos::CapImpl::CallBack::GetSMask, cxt); }
void ItaCallBack::getD ( double&,          Core::ItaContext &cxt) {
	accessErr( Cosmos::CapImpl::CallBack::DType, Cosmos::CapImpl::CallBack::GetSMask, cxt); }
void ItaCallBack::getB (   bool&,          Core::ItaContext &cxt) {
	accessErr( Cosmos::CapImpl::CallBack::BType, Cosmos::CapImpl::CallBack::GetSMask, cxt); }
void ItaCallBack::getO (unsigned char&,    Core::ItaContext &cxt) {
	accessErr( Cosmos::CapImpl::CallBack::OType, Cosmos::CapImpl::CallBack::GetSMask, cxt); }
void ItaCallBack::getS ( std::string&,     Core::ItaContext &cxt) {
	accessErr( Cosmos::CapImpl::CallBack::SType, Cosmos::CapImpl::CallBack::GetSMask, cxt); }
void ItaCallBack::getBA(Cosmos::BitArray&, Core::ItaContext &cxt) {
	accessErr(Cosmos::CapImpl::CallBack::BAType, Cosmos::CapImpl::CallBack::GetSMask, cxt); }
void ItaCallBack::getIarray (Cosmos::ArrayOfInt     &,int,int, Core::ItaContext &cxt) {
	accessErr( Cosmos::CapImpl::CallBack::IType, Cosmos::CapImpl::CallBack::SetAMask, cxt); }
void ItaCallBack::getLLarray(Cosmos::ArrayOfLongLong&,int,int, Core::ItaContext &cxt) {
	accessErr(Cosmos::CapImpl::CallBack::LLType, Cosmos::CapImpl::CallBack::SetAMask, cxt); }
void ItaCallBack::getDarray (Cosmos::ArrayOfDouble  &,int,int, Core::ItaContext &cxt) {
	accessErr( Cosmos::CapImpl::CallBack::DType, Cosmos::CapImpl::CallBack::SetAMask, cxt); }
void ItaCallBack::getBarray (Cosmos::ArrayOfBool    &,int,int, Core::ItaContext &cxt) {
	accessErr( Cosmos::CapImpl::CallBack::BType, Cosmos::CapImpl::CallBack::SetAMask, cxt); }
void ItaCallBack::getOarray (Cosmos::ArrayOfOctet   &,int,int, Core::ItaContext &cxt) {
	accessErr( Cosmos::CapImpl::CallBack::OType, Cosmos::CapImpl::CallBack::SetAMask, cxt); }
void ItaCallBack::getSarray (Cosmos::ArrayOfString  &,int,int, Core::ItaContext &cxt) {
	accessErr( Cosmos::CapImpl::CallBack::SType, Cosmos::CapImpl::CallBack::SetAMask, cxt); }
void ItaCallBack::getBAarray(Cosmos::ArrayOfBitArray&,int,int, Core::ItaContext &cxt) {
	accessErr(Cosmos::CapImpl::CallBack::BAType, Cosmos::CapImpl::CallBack::SetAMask, cxt); }
//-------------------------------------------------------------------------------------------
