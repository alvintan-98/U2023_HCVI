/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ItaFactory.h" // Assure can compile standalone.
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "cap/worker/server/RouteTree.h"
#include "CapItaWorker.h"

using namespace LTXC;
using Core::ItaFactory;

namespace {
	// Bit0 = log creation.
	// Bit4 = Log add registration.
	int logflag = Cosmos::EnvAccess::getInt("COSMOS_CAP_REGISTRATION");

	Core::ItaFactory::Factories itaFactories;

	std::string makeName(const std::string &n, const Core::InstrumentTypeInfo &t) {
		std::stringstream sstr;
		sstr<<n<<"["<<t.getFactoryName()<<"]";
		return sstr.str();
	}
}

//-------------------------------------------------------------------------------------------
ItaFactory::ItaFactory(const std::string &n, Core::InstrumentTypeInfo &tInfo, bool dbgLog): 
	_tInfo(tInfo), _name(makeName(n,tInfo)), _aName(n), _nToken(_aName.c_str())
{
	if (dbgLog && (logflag & 1))
		std::cout<<" create Core::ItaFactory 0x"<<this<<" :: "<<getName()<<std::endl;

	tInfo.addFactory(*this);
	itaFactories.insert(this);
}

ItaFactory::~ItaFactory() 
{
	if (logflag & 1)
		std::cout<<" delete Core::ItaFactory 0x"<<this<<std::endl;

	itaFactories.erase(this);
}

const ItaFactory::Factories &ItaFactory::getRegisteredFactories()
{
	return itaFactories;
}

//-------------------------------------------------------------------------------------------
Core::ItaDriver::ItaDriver(ItaFactory &par):
	_parent(par)
{
}

Core::ItaDriver::~ItaDriver()
{
}

const std::string &Core::ItaDriver::getName() const 
{
	return getParent().getName(); 
}

//-------------------------------------------------------------------------------------------
ItaFactory::DocItem::DocItem(const std::string &s, Core::TesterBus::ItaCallBack *c): 
	_cb(c), _str(s) 
{
}

ItaFactory::DocItem::DocItem(const ItaFactory::DocItem &rhs): 
	_cb(rhs._cb), _str(rhs._str), _aliases(rhs._aliases) 
{
}

ItaFactory::DocItem &ItaFactory::DocItem::operator=(const ItaFactory::DocItem &rhs)
{
	if (this != &rhs) {
		_cb      = rhs._cb;
		_str     = rhs._str;
		_aliases = rhs._aliases;
	}
	return *this;
}

void ItaFactory::DocItem::addAlias(const std::string &s)
{
	_aliases.insert(s);
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
void ItaFactory::getFactoryCBs(DriverCBs &dCbs) const
{
	dCbs.clear(); // Must be old style driver.
	for(DocOrder::const_iterator itr(_docTable.begin()); itr != _docTable.end(); ++itr)
		if (!itr->isNote()) dCbs.insert(itr->cb());
}

std::string ItaFactory::_relativePath(Cosmos::Token pPath, Cosmos::Token tPath) const
{
	std::string path;
	while(!pPath.atEnd() && !tPath.atEnd() && pPath == tPath) pPath.next(), tPath.next();
	if (pPath.atEnd()) tPath.extractRemaining(path);
	std::stringstream sstr;
	sstr<<path<<"["<<_tInfo.getFactoryName()<<"]";
	return sstr.str();
}

void ItaFactory::describe(std::ostream &ostr, Core::ItaContext &cxt, DriverCBs *dCbs) const
{
	const Cosmos::Token currPath(cxt.getCapContext().getRouteLocation().getPath().c_str());
	if (dCbs) dCbs->clear();
	//ostr << getDescription() << std::endl;
	for(DocOrder::const_iterator itr(_docTable.begin()); itr != _docTable.end(); ++itr) {
		if (itr->isNote()) {
			if (Cosmos::OStreamFlags::isXml(ostr))
				ostr << "<Note>"<<itr->str()<<"</Note>"<<std::endl;
			else 
				ostr << itr->str() << std::endl;
		}
		else {
			if (dCbs) dCbs->insert(itr->cb());
			const CBAliases &aliases(itr->aliases());
			if (Cosmos::OStreamFlags::isXml(ostr)) {
				ostr << "<Capability>"<<std::endl
					 << "<RoutePath>"<<itr->str()<<"</RoutePath>"<<std::endl;
				if (!aliases.empty()) {
					ostr << "<Aliases>"<<std::endl;
					for(CBAliases::const_iterator citr(aliases.begin()); citr != aliases.end(); ++citr)
						ostr <<"<RoutePath>"<<(*citr)<<"</RoutePath>"<<std::endl;
					ostr << "</Aliases>"<<std::endl;
				}
				itr->cb()->describe(Cosmos::CapImpl::CallBack::TAll, ostr, "", cxt);
			}
			else {
				ostr << _relativePath(currPath, itr->str().c_str()) << " : ";
				itr->cb()->describe(Cosmos::CapImpl::CallBack::TAll, ostr, "  ", cxt);
				if (!aliases.empty()) {
					for(CBAliases::const_iterator aitr(aliases.begin()); aitr != aliases.end(); ++aitr) {
						std::string apath(_relativePath(currPath, aitr->c_str()));
						if (!apath.empty()) 
							ostr <<"  Alias: "<<apath<<std::endl;
					}
				}
			}
		}
	}
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
void ItaFactory::_addCB(const Cosmos::Token &area, const Cosmos::Token &token, Core::TesterBus::ItaCallBack *cb)
{
	std::string regName(area.str()+'.'+token.str());
	if (!cb) return;
	if (_docMap.find(cb) == _docMap.end()) {
		_docMap[cb] = _docTable.size();
		_docTable.push_back(DocItem(regName, cb));
	}
	else {
		DocItem &dItem(_docTable[_docMap[cb]]);
		if (regName != dItem.str()) dItem.addAlias(regName);
	}
	if (logflag & 0x10) {
		std::cout<<"   add  ITA::Factory 0x"<<this<<" :: "<<getName()<<" :: "
				 <<" adding HwCB 0x"<<cb<<"::"<<regName<<std::endl;
	}

	_cbTree.createTree(area).insert(token, cb);
	TesterBus::CapItaWorker::addCB(area, token, cb);
}

//--------------------------------------------------------------------------------------------
Core::TesterBus::ItaCallBack *ItaFactory::_getCB(const Cosmos::Token &area) const
{
	return _cbTree.find(area);
}

//--------------------------------------------------------------------------------------------
const ItaFactory::CallTree *ItaFactory::_getCTree(const Cosmos::Token &area) const
{
	if (area.key() == 0) return &_cbTree;
	return _cbTree.subTree(area);
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
void ItaFactory::add(Core::TesterBus::ItaCallBack *cb)
{
	_addCB(getNameToken(), cb->getLeaf().head(), cb);
}

void ItaFactory::add(const Cosmos::Token &area, Core::TesterBus::ItaCallBack *cb)
{
	_addCB(area, cb->getLeaf().head(), cb);
}

void ItaFactory::docNote(const std::string &note)
{
	_docTable.push_back(DocItem(note));
}

//--------------------------------------------------------------------------------------------
void ItaFactory::alias(const Cosmos::Token &newToken, const Cosmos::CapImpl::CallbackToken &token)
{
	const CallTree *sub(_cbTree.subTree(getNameToken()));
	TesterBus::ItaCallBack *cb(0);
	if (sub) cb = sub->find(token.head());
	if (!cb)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("Ita."+getName()+", aliased token not found"),
					 ("Token: "+token.getPrintable()+" alias: "+newToken.getPrintable()));

	_addCB(getNameToken(), newToken, cb);
}

//--------------------------------------------------------------------------------------------
void ItaFactory::alias(const Cosmos::Token &newArea, const Cosmos::Token &area)
{
	const CallTree *sub(_cbTree.subTree(area));
	if (!sub)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("Ita."+getName()+", aliased subarea not found"),
					 (area.getPrintable()+" alias: "+newArea.getPrintable()));

	std::vector<std::string> list;
	sub->list(list);
	for (std::vector<std::string>::iterator itr = list.begin(); itr != list.end(); ++itr) {
		const Cosmos::Token t(itr->c_str());
		_addCB(newArea, t, sub->find(t));
	}
}

//--------------------------------------------------------------------------------------------
void ItaFactory::alias(const Cosmos::Token &newArea, const Cosmos::Token &area, 
					   const Cosmos::CapImpl::CallbackToken &token)
{
	const CallTree *sub(_cbTree.subTree(area));
	TesterBus::ItaCallBack *cb(0);
	if (sub) cb = sub->find(token.head());
	if (!cb)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("Ita."+getName()+", aliased subarea/token not found"),
					 (area.getPrintable()+"  token: "+token.getPrintable()+
					  "  alias: "+newArea.getPrintable()));

	_addCB(newArea, cb->getLeaf().head(), cb);
}

//--------------------------------------------------------------------------------------------
void ItaFactory::alias(const Cosmos::Token &newArea, const Cosmos::Token &newToken, 
					   const Cosmos::Token &area, const Cosmos::CapImpl::CallbackToken &token)
{
	const CallTree *sub(_cbTree.subTree(area));
	TesterBus::ItaCallBack *cb(0);
	if (sub) cb = sub->find(token.head());
	if (!cb)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("Ita."+getName()+", aliased subarea/token not found"),
					 (area.getPrintable()+"  token: "+token.getPrintable()+
					  "  alias: "+newArea.getPrintable()+" / "+newToken.getPrintable()));

	_addCB(newArea, newToken, cb);
}

//--------------------------------------------------------------------------------------------
const Cosmos::CapRoute::Node *ItaFactory::getRouteNode(const Cosmos::Token &area, Core::ItaContext &cxt)
{
	return Cosmos::CapRoute::Node::getRootNode().routeToNode(area,&cxt.getCapContext());
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
Core::TesterBus::ItaCallBack *ItaFactory::findCB(const Cosmos::Token &token)
{
	Cosmos::Token head(token.head());
	TesterBus::ItaCallBack *cb(_cbTree.find(head));
	if (cb) return cb;
	const CallTree *sub(_cbTree.subTree(getNameToken()));
	if (sub) return (sub->find(head));
	return 0;
}

namespace {
	void throwErr(const std::string &dName, const char* mName, const Cosmos::Token &token) {
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("Ita."+dName+'.'+mName+'('+token.getPrintable()+") token not found "), "");
	}
}

//--------------------------------------------------------------------------------------------
void ItaFactory::invoke(const Cosmos::Token &token, Core::ItaContext &cxt)
{
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->invoke(cxt);
	else throwErr(getName(),"invoke",token);
}

void ItaFactory::setArea(const Cosmos::Token &token, Core::ItaContext &value, Core::ItaContext &cxt)
{
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setArea(value,cxt);
	else throwErr(getName(),"setArea",token);
}

const Cosmos::CapRoute::Node *ItaFactory::getArea(const Cosmos::Token &token, Core::ItaContext &value, Core::ItaContext &cxt)
{
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) return cb->getArea(value,cxt);
	return getRouteNode(token, cxt); // If no token simply get the routenode (or error).
}

//-----------------------------------------------------------------------------------------
void ItaFactory::setI(const Cosmos::Token &token, int val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setI(val, cxt, 0);
	else throwErr(getName(),"setI",token);
}

void ItaFactory::setLL(const Cosmos::Token &token, Cosmos::long64 val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setLL(val, cxt, 0);
	else throwErr(getName(),"setLL",token);
}

void ItaFactory::setD(const Cosmos::Token &token, double val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setD(val, cxt, 0);
	else throwErr(getName(),"setD",token);
}

void ItaFactory::setB(const Cosmos::Token &token,   bool val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setB(val, cxt, 0);
	else throwErr(getName(),"setB",token);
}

void ItaFactory::setO(const Cosmos::Token &token, unsigned char val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setO(val, cxt, 0);
	else throwErr(getName(),"setO",token);
}

void ItaFactory::setS(const Cosmos::Token &token, const std::string &val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setS(val, cxt, 0);
	else throwErr(getName(),"setS",token);
}

void ItaFactory::setBA(const Cosmos::Token &token, const Cosmos::ConstBitArray &val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setBA(val, cxt, 0);
	else throwErr(getName(),"setBA",token);
}

void ItaFactory::setIarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfInt &val,
						   int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setIarray(val, idx, len, cxt, 0);
	else throwErr(getName(),"setIarray",token);
}

void ItaFactory::setLLarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfLongLong &val,
							int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setLLarray(val, idx, len, cxt, 0);
	else throwErr(getName(),"setLLarray",token);
}

void ItaFactory::setDarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfDouble &val,
						   int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setDarray(val, idx, len, cxt, 0);
	else throwErr(getName(),"setDarray",token);
}

void ItaFactory::setBarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfBool &val,
						   int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setBarray(val, idx, len, cxt, 0);
	else throwErr(getName(),"setBarray",token);
}

void ItaFactory::setOarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfOctet &val,
						   int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setOarray(val, idx, len, cxt, 0);
	else throwErr(getName(),"setOarray",token);
}

void ItaFactory::setSarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfString &val,
						   int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setSarray(val, idx, len, cxt, 0);
	else throwErr(getName(),"setSarray",token);
}

void ItaFactory::setBAarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfBitArray &val,
							int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setBAarray(val, idx, len, cxt, 0);
	else throwErr(getName(),"setBAarray",token);
}

//-----------------------------------------------------------------------------------------
void ItaFactory::getI(const Cosmos::Token &token, int &val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getI(val, cxt);
	else throwErr(getName(),"getI",token);
}

void ItaFactory::getLL(const Cosmos::Token &token, Cosmos::long64 &val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getLL(val, cxt);
	else throwErr(getName(),"getLL",token);
}

void ItaFactory::getD(const Cosmos::Token &token, double &val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getD(val, cxt);
	else throwErr(getName(),"getD",token);
}

void ItaFactory::getB(const Cosmos::Token &token,   bool &val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getB(val, cxt);
	else throwErr(getName(),"getB",token);
}

void ItaFactory::getO(const Cosmos::Token &token, unsigned char &val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getO(val, cxt);
	else throwErr(getName(),"getO",token);
}

void ItaFactory::getS(const Cosmos::Token &token, std::string &val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getS(val, cxt);
	else throwErr(getName(),"getS",token);
}

void ItaFactory::getBA(const Cosmos::Token &token, Cosmos::BitArray &val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getBA(val, cxt);
	else throwErr(getName(),"getBA",token);
}

void ItaFactory::getIarray(const Cosmos::Token &token, Cosmos::ArrayOfInt &val,
						   int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getIarray(val, idx, len, cxt);
	else throwErr(getName(),"getIarray",token);
}

void ItaFactory::getLLarray(const Cosmos::Token &token, Cosmos::ArrayOfLongLong &val,
							int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getLLarray(val, idx, len, cxt);
	else throwErr(getName(),"getLLarray",token);
}

void ItaFactory::getDarray(const Cosmos::Token &token, Cosmos::ArrayOfDouble &val,
						   int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getDarray(val, idx, len, cxt);
	else throwErr(getName(),"getDarray",token);
}

void ItaFactory::getBarray(const Cosmos::Token &token, Cosmos::ArrayOfBool &val,
						   int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getBarray(val, idx, len, cxt);
	else throwErr(getName(),"getBarray",token);
}

void ItaFactory::getOarray(const Cosmos::Token &token, Cosmos::ArrayOfOctet &val,
						   int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getOarray(val, idx, len, cxt);
	else throwErr(getName(),"getOarray",token);
}

void ItaFactory::getSarray(const Cosmos::Token &token, Cosmos::ArrayOfString &val,
						   int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getSarray(val, idx, len, cxt);
	else throwErr(getName(),"getSarray",token);
}

void ItaFactory::getBAarray(const Cosmos::Token &token, Cosmos::ArrayOfBitArray &val,
							int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->getBAarray(val, idx, len, cxt);
	else throwErr(getName(),"getBAarray",token);
}

//-----------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------
void ItaFactory::validateI(const Cosmos::Token &token, int val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setI(val, cxt, 1);
	else throwErr(getName(),"validateI",token);
}

void ItaFactory::validateLL(const Cosmos::Token &token, Cosmos::long64 val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setLL(val, cxt, 1);
	else throwErr(getName(),"validateLL",token);
}

void ItaFactory::validateD(const Cosmos::Token &token, double val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setD(val, cxt, 1);
	else throwErr(getName(),"validateD",token);
}

void ItaFactory::validateB(const Cosmos::Token &token,   bool val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setB(val, cxt, 1);
	else throwErr(getName(),"validateB",token);
}

void ItaFactory::validateO(const Cosmos::Token &token, unsigned char val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setO(val, cxt, 1);
	else throwErr(getName(),"validateO",token);
}

void ItaFactory::validateS(const Cosmos::Token &token, const std::string &val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setS(val, cxt, 1);
	else throwErr(getName(),"validateS",token);
}

void ItaFactory::validateBA(const Cosmos::Token &token, const Cosmos::ConstBitArray &val, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setBA(val, cxt, 1);
	else throwErr(getName(),"validateBA",token);
}

void ItaFactory::validateIarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfInt &val,
								int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setIarray(val, idx, len, cxt, 1);
	else throwErr(getName(),"validateIarray",token);
}

void ItaFactory::validateLLarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfLongLong &val,
								 int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setLLarray(val, idx, len, cxt, 1);
	else throwErr(getName(),"validateLLarray",token);
}

void ItaFactory::validateDarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfDouble &val,
								int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setDarray(val, idx, len, cxt, 1);
	else throwErr(getName(),"validateDarray",token);
}

void ItaFactory::validateBarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfBool &val,
								int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setBarray(val, idx, len, cxt, 1);
	else throwErr(getName(),"validateBarray",token);
}

void ItaFactory::validateOarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfOctet &val,
								int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setOarray(val, idx, len, cxt, 1);
	else throwErr(getName(),"validateOarray",token);
}

void ItaFactory::validateSarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfString &val,
								int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setSarray(val, idx, len, cxt, 1);
	else throwErr(getName(),"validateSarray",token);
}

void ItaFactory::validateBAarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfBitArray &val,
								 int idx, int len, Core::ItaContext &cxt) {
	TesterBus::ItaCallBack *cb(findCB(token));
	if (cb) cb->setBAarray(val, idx, len, cxt, 1);
	else throwErr(getName(),"validateBAarray",token);
}

//-----------------------------------------------------------------------------------------
