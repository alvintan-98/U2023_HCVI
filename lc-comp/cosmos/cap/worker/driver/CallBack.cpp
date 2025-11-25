/*************************************************************************\    
* (c) Copyright 2002-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmlib/token/TokenCodeSet.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "CapFactory.h"

using namespace LTXC;
using Cosmos::CapImpl::CallBack;

//-------------------------------------------------------------------------------------------
namespace {
	// Various spellings for the translateStringToBool method
	//   Define in order the doc list is wanted.
	Cosmos::TokenCodeSet boolCodes;
	const Cosmos::TokenCode _tTrue   ("true",   0x011, boolCodes);
	const Cosmos::TokenCode _tFalse  ("false",  0x010, boolCodes);
	const Cosmos::TokenCode _tOn     ("on",     0x021, boolCodes);
	const Cosmos::TokenCode _tOff    ("off",    0x020, boolCodes);
	const Cosmos::TokenCode _tYes    ("yes",    0x041, boolCodes);
	const Cosmos::TokenCode _tNo     ("no",     0x040, boolCodes);
	const Cosmos::TokenCode _tEnable ("enable", 0x081, boolCodes);
	const Cosmos::TokenCode _tDisable("disable",0x080, boolCodes);
	const Cosmos::TokenCode _tOne    ("one",    0x101, boolCodes);
	const Cosmos::TokenCode _tZero   ("zero",   0x100, boolCodes);

	//-------------------------------------------------------------------------------------------
	void accumTName(const std::string &base, const std::string &arr, unsigned int mask, std::string &tname) {
		if (mask & CallBack::IType)  tname += (tname.empty()?"":",")+base+"I"+arr;
		if (mask & CallBack::LLType) tname += (tname.empty()?"":",")+base+"LL"+arr;
		if (mask & CallBack::DType)  tname += (tname.empty()?"":",")+base+"D"+arr;
		if (mask & CallBack::BType)  tname += (tname.empty()?"":",")+base+"B"+arr;
		if (mask & CallBack::OType)  tname += (tname.empty()?"":",")+base+"O"+arr;
		if (mask & CallBack::SType)  tname += (tname.empty()?"":",")+base+"S"+arr;
		if (mask & CallBack::BAType) tname += (tname.empty()?"":",")+base+"BA"+arr;
	}
	std::string getTNameList(unsigned int mask) {
		if (mask == CallBack::NoType)      return "NoCallback";
		std::string tname;
		if (mask & CallBack::InvokeType)   tname += "invoke";
		if (mask & CallBack::SetAreaType)  tname += (tname.empty()?"":",")+std::string("setArea");
		if (mask & CallBack::GetAreaType)  tname += (tname.empty()?"":",")+std::string("getArea");
		accumTName("set", "",      (mask & CallBack::SetSMask), tname);
		accumTName("set", "array", (mask & CallBack::SetAMask), tname);
		accumTName("get", "",      (mask & CallBack::GetSMask), tname);
		accumTName("get", "array", (mask & CallBack::GetAMask), tname);
		return tname;
	}
	//-------------------------------------------------------------------------------------------
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CallBack::CallBack(const Cosmos::CapImpl::CallbackToken &n, Cosmos::CapFactory *fac):
	_myToken(n), _myId(Cosmos::KeyToken::get(n,false)), _myFactory(fac), _methodMask(0)
{
	if (!fac) {
		std::string tstr;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getLeaf().head().extractFull(tstr)+": No factory given for callback routines."), "");
	}
}

//-------------------------------------------------------------------------------------------
void CallBack::describe(CDescFlags flgs, std::ostream &str, const std::string &offs, Cosmos::CapContext &cxt)
{
	if (Cosmos::OStreamFlags::isXml(str)) {
		str <<"<CapCallBack>"
			<< "<Factory>"<<getFactory().getName()<<"</Factory>"
			<< "<Token>"<<getLeaf().str()<<"</Token>"
			<< "<MethodType>"<<getTNameList(methodType())<<"</MethodType>"
			<< "<Description>"<<getDesc()<<"</Description>";
		getSpec().describe(str,"",cxt);
		str <<"</CapCallBack>";
	}
	else {
		str << offs << getDesc() << " :: " << getTypeName();
		if (Cosmos::OStreamFlags::isXml(str) ||
			(getSpec().getType() != TokenSpec::Empty)) {
			str << ", ";
			getSpec().describe(str, offs+"  ", cxt);
		}
	}
}

//-------------------------------------------------------------------------------------------
namespace LTXC { namespace Cosmos { namespace CapImpl {
	std::ostream &operator<<(std::ostream &str, const CallBack &rhs)
	{
		if (Cosmos::OStreamFlags::isXml(str)) {
			str << "<CapCallBack>"
				<< "<Factory>"<<rhs.getFactory().getName()<<"</Factory>"
				<< "<Token>"<<rhs.getLeaf().str()<<"</Token>"
				<< "<MethodType>"<<getTNameList(rhs.methodType())<<"</MethodType>"
				<< "</CapCallBack>";
		}
		else str << '['<<rhs.getFactory().getName()<<"] "<<rhs.getLeaf().str()<<" = "<<rhs.getTypeName();
		return str;
	}
}}}
//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
void CallBack::accessErr(int aType, unsigned int aMask, Cosmos::CapContext &cxt, bool validate)
{
	int mask = aType & aMask;
	if (!mask && aType && aMask) { // Need to figure out the caller mask type.
		while ((aType & 0x7f) == 0) aType >>= 8;
		for (int i = 0; ((i < 4) && ((mask = aType & aMask) == 0)); ++i) aType <<= 8;
	}
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (cxt.getAreaName()+'.'+getTypeName(mask,validate)+": is not available."),
				 ("This token supports: "+getTypeName()));
}

//-------------------------------------------------------------------------------------------
const Cosmos::TokenCodeSet &CallBack::defaultBoolTranslateSet() {
	return boolCodes;
}
const Cosmos::TokenCodeSet &CallBack::getBoolTranslateSet() const {
	return boolCodes;
}

//-------------------------------------------------------------------------------------------
bool CallBack::translateStoB(const std::string &val, Cosmos::CapContext &cxt) const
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
const char *CallBack::defaultTranslateBtoS(bool val)
{
	return val ? _tTrue.name() : _tFalse.name();
}

const char *CallBack::translateBtoS(bool val, Cosmos::CapContext &cxt) const
{
	return defaultTranslateBtoS(val);
}

//-------------------------------------------------------------------------------------------
bool CallBack::isMultiValue(unsigned int m) const
{
	if (!m) m = methodType();
	return (m & (SetAMask|GetAMask)) != 0;
}

//-------------------------------------------------------------------------------------------
std::string CallBack::getTypeName() const
{
	return getTypeName(methodType(),false);
}

//-------------------------------------------------------------------------------------------
std::string CallBack::getTokenName() const
{
	std::string tstr;
	return getCBToken().extractName(tstr);
}

//-------------------------------------------------------------------------------------------
std::string CallBack::getTypeName(unsigned int mask, bool validate)
{
	if (mask == NoType)      return "NoCallback";
	if (mask == InvokeType)  return "invoke";
	if (mask == SetAreaType) return "setArea";
	if (mask == GetAreaType) return "getArea";

	std::string tname;
	if ((mask & InvokeType)  != 0) tname += "invoke+";
	if ((mask & SetAreaType) != 0) tname += "setArea+";
	if ((mask & GetAreaType) != 0) tname += "getArea+";
	if (validate) tname+="validate";
	else {
		bool m = ((mask & (SetSMask|SetAMask))!=0);
		if (m) tname+="set";
		if (mask & (GetSMask|GetAMask)) {
			if (m) tname += '/';
			tname+="get";
		}
	}
	int n = 0;
	if (mask & IType)  n++;
	if (mask & LLType) n++;
	if (mask & DType)  n++;
	if (mask & BType)  n++;
	if (mask & OType)  n++;
	if (mask & SType)  n++;
	if (mask & BAType) n++;
	if (n > 1) tname += '[', n++;
	if (mask & IType)  { tname += 'I';  if (--n > 1) tname += '|'; }
	if (mask & LLType) { tname += "LL"; if (--n > 1) tname += '|'; }
	if (mask & DType)  { tname += 'D';  if (--n > 1) tname += '|'; }
	if (mask & BType)  { tname += 'B';  if (--n > 1) tname += '|'; }
	if (mask & OType)  { tname += 'O';  if (--n > 1) tname += '|'; }
	if (mask & SType)  { tname += 'S';  if (--n > 1) tname += '|'; }
	if (mask & BAType) { tname += "BA"; --n; }
	if (n) tname += ']';
	if (mask & (SetAMask|GetAMask)) {
		if (mask & (SetSMask|GetSMask)) tname += '[';
		tname += "array";
		if (mask & (SetSMask|GetSMask)) tname += ']';
	}
	return tname;
}

//-------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------
// Real method last-chance - error routines, invoke method
//-------------------------------------------------------------------------------------------
void CallBack::invoke(Cosmos::CapContext &ctxt) 
{
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (ctxt.getAreaName()+".invoke: is not available"),
				 ("This token supports: "+getTypeName()));
}

const Cosmos::CapRoute::Node *CallBack::getArea(Cosmos::CapContext&, Cosmos::CapContext &ctxt) 
{
	return 0; // For getArea, system will do default if callback does not exist.
}

void CallBack::setArea(Cosmos::CapContext&, Cosmos::CapContext &ctxt) 
{
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (ctxt.getAreaName()+".setArea: is not available"),
				 ("This token supports: "+getTypeName()));
}

//-----------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
// Final methods - produce error routines, set methods
void CallBack::setI (    int,                      Cosmos::CapContext &cxt) { accessErr( IType, SetSMask, cxt); }
void CallBack::setLL(Cosmos::long64,               Cosmos::CapContext &cxt) { accessErr(LLType, SetSMask, cxt); }
void CallBack::setD ( double,                      Cosmos::CapContext &cxt) { accessErr( DType, SetSMask, cxt); }
void CallBack::setB (   bool,                      Cosmos::CapContext &cxt) { accessErr( BType, SetSMask, cxt); }
void CallBack::setO ( unsigned char,               Cosmos::CapContext &cxt) { accessErr( OType, SetSMask, cxt); }
void CallBack::setS (const std::string&,           Cosmos::CapContext &cxt) { accessErr( SType, SetSMask, cxt); }
void CallBack::setBA(const Cosmos::ConstBitArray&, Cosmos::CapContext &cxt) { accessErr(BAType, SetSMask, cxt); }
void CallBack::setIarray (const Cosmos::ConstArrayOfInt     &,int,int, Cosmos::CapContext &cxt) { accessErr( IType, SetAMask, cxt); }
void CallBack::setLLarray(const Cosmos::ConstArrayOfLongLong&,int,int, Cosmos::CapContext &cxt) { accessErr(LLType, SetAMask, cxt); }
void CallBack::setDarray (const Cosmos::ConstArrayOfDouble  &,int,int, Cosmos::CapContext &cxt) { accessErr( DType, SetAMask, cxt); }
void CallBack::setBarray (const Cosmos::ConstArrayOfBool    &,int,int, Cosmos::CapContext &cxt) { accessErr( BType, SetAMask, cxt); }
void CallBack::setOarray (const Cosmos::ConstArrayOfOctet   &,int,int, Cosmos::CapContext &cxt) { accessErr( OType, SetAMask, cxt); }
void CallBack::setSarray (const Cosmos::ConstArrayOfString  &,int,int, Cosmos::CapContext &cxt) {	accessErr( SType, SetAMask, cxt); }
void CallBack::setBAarray(const Cosmos::ConstArrayOfBitArray&,int,int, Cosmos::CapContext &cxt) {	accessErr(BAType, SetAMask, cxt); }
//-------------------------------------------------------------------------------------------
// Final methods - produce error routines, get methods
void CallBack::getI (    int&,          Cosmos::CapContext &cxt) { accessErr( IType, GetSMask, cxt); }
void CallBack::getLL(Cosmos::long64&,   Cosmos::CapContext &cxt) { accessErr(LLType, GetSMask, cxt); }
void CallBack::getD ( double&,          Cosmos::CapContext &cxt) { accessErr( DType, GetSMask, cxt); }
void CallBack::getB (   bool&,          Cosmos::CapContext &cxt) { accessErr( BType, GetSMask, cxt); }
void CallBack::getO (unsigned char&,    Cosmos::CapContext &cxt) { accessErr( OType, GetSMask, cxt); }
void CallBack::getS ( std::string&,     Cosmos::CapContext &cxt) { accessErr( SType, GetSMask, cxt); }
void CallBack::getBA(Cosmos::BitArray&, Cosmos::CapContext &cxt) { accessErr(BAType, GetSMask, cxt); }
void CallBack::getIarray (Cosmos::ArrayOfInt     &,int,int, Cosmos::CapContext &cxt) { accessErr( IType, SetAMask, cxt); }
void CallBack::getLLarray(Cosmos::ArrayOfLongLong&,int,int, Cosmos::CapContext &cxt) { accessErr(LLType, SetAMask, cxt); }
void CallBack::getDarray (Cosmos::ArrayOfDouble  &,int,int, Cosmos::CapContext &cxt) { accessErr( DType, SetAMask, cxt); }
void CallBack::getBarray (Cosmos::ArrayOfBool    &,int,int, Cosmos::CapContext &cxt) { accessErr( BType, SetAMask, cxt); }
void CallBack::getOarray (Cosmos::ArrayOfOctet   &,int,int, Cosmos::CapContext &cxt) { accessErr( OType, SetAMask, cxt); }
void CallBack::getSarray (Cosmos::ArrayOfString  &,int,int, Cosmos::CapContext &cxt) { accessErr( SType, SetAMask, cxt); }
void CallBack::getBAarray(Cosmos::ArrayOfBitArray&,int,int, Cosmos::CapContext &cxt) { accessErr(BAType, SetAMask, cxt); }
//-------------------------------------------------------------------------------------------
// Final methods - produce error routines, validate methods
void CallBack::validateI (    int,                      Cosmos::CapContext &cxt) { accessErr( IType, SetSMask, cxt, true); }
void CallBack::validateLL(Cosmos::long64,               Cosmos::CapContext &cxt) { accessErr(LLType, SetSMask, cxt, true); }
void CallBack::validateD ( double,                      Cosmos::CapContext &cxt) { accessErr( DType, SetSMask, cxt, true); }
void CallBack::validateB (   bool,                      Cosmos::CapContext &cxt) { accessErr( BType, SetSMask, cxt, true); }
void CallBack::validateO ( unsigned char,               Cosmos::CapContext &cxt) { accessErr( OType, SetSMask, cxt, true); }
void CallBack::validateS (const std::string &,          Cosmos::CapContext &cxt) { accessErr( SType, SetSMask, cxt, true); }
void CallBack::validateBA(const Cosmos::ConstBitArray&, Cosmos::CapContext &cxt) { accessErr(BAType, SetSMask, cxt, true); }
void CallBack::validateIarray (const Cosmos::ConstArrayOfInt     &,int,int, Cosmos::CapContext &cxt) { accessErr( IType, SetAMask, cxt, true); }
void CallBack::validateLLarray(const Cosmos::ConstArrayOfLongLong&,int,int, Cosmos::CapContext &cxt) { accessErr(LLType, SetAMask, cxt, true); }
void CallBack::validateDarray (const Cosmos::ConstArrayOfDouble  &,int,int, Cosmos::CapContext &cxt) { accessErr( DType, SetAMask, cxt, true); }
void CallBack::validateBarray (const Cosmos::ConstArrayOfBool    &,int,int, Cosmos::CapContext &cxt) { accessErr( BType, SetAMask, cxt, true); }
void CallBack::validateOarray (const Cosmos::ConstArrayOfOctet   &,int,int, Cosmos::CapContext &cxt) { accessErr( OType, SetAMask, cxt, true); }
void CallBack::validateSarray (const Cosmos::ConstArrayOfString  &,int,int, Cosmos::CapContext &cxt) { accessErr( SType, SetAMask, cxt, true); }
void CallBack::validateBAarray(const Cosmos::ConstArrayOfBitArray&,int,int, Cosmos::CapContext &cxt) { accessErr(BAType, SetAMask, cxt, true); }
//-------------------------------------------------------------------------------------------
