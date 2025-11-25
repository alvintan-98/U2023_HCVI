/*************************************************************************\    
* (c) Copyright 2002-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CapFactory.h" // Assure can compile standalone.
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "cap/worker/server/RouteTree.h"

using namespace LTXC;
using Cosmos::CapFactory;
using Cosmos::CommonCapFactory;

namespace {
	// Bit0 = log creation.
	// Bit4 = Log add registration.
	int logflag = Cosmos::EnvAccess::getInt("COSMOS_CAP_REGISTRATION");

	Cosmos::CapFactory::Factories capFactories;
}

//-------------------------------------------------------------------------------------------
CapFactory::CapFactory(const std::string &n, bool dbgLog): 
	_name(n), _nToken(_name.c_str())
{
	if (dbgLog && (logflag & 1))
		std::cout<<" create Cosmos::CapFactory 0x"<<this<<" :: "<<getName()<<std::endl;

	capFactories.insert(this);
}

CapFactory::~CapFactory() 
{
	if (logflag & 1)
		std::cout<<" delete Cosmos::CapFactory 0x"<<this<<std::endl;

	capFactories.erase(this);
}

const CapFactory::Factories &CapFactory::getRegisteredFactories()
{
	return capFactories;
}

//-------------------------------------------------------------------------------------------
Cosmos::CapDriver::CapDriver(CapFactory &par):
	_parent(par)
{
}

Cosmos::CapDriver::~CapDriver()
{
}

const std::string &Cosmos::CapDriver::getName() const 
{
	return getParent().getName(); 
}

//-------------------------------------------------------------------------------------------
CapFactory::DocItem::DocItem(const std::string &s, Cosmos::CapImpl::CallBack *c): 
	_cb(c), _str(s) 
{
}

CapFactory::DocItem::DocItem(const CapFactory::DocItem &rhs): 
	_cb(rhs._cb), _str(rhs._str), _aliases(rhs._aliases) 
{
}

CapFactory::DocItem &CapFactory::DocItem::operator=(const CapFactory::DocItem &rhs)
{
	if (this != &rhs) {
		_cb      = rhs._cb;
		_str     = rhs._str;
		_aliases = rhs._aliases;
	}
	return *this;
}

void CapFactory::DocItem::addAlias(const std::string &s)
{
	_aliases.insert(s);
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
void CapFactory::getFactoryCBs(DriverCBs &dCbs) const
{
	dCbs.clear(); // Must be old style driver.
	for(DocOrder::const_iterator itr(_docTable.begin()); itr != _docTable.end(); ++itr)
		if (!itr->isNote()) dCbs.insert(itr->cb());
}

std::string CapFactory::_relativePath(Cosmos::Token pPath, Cosmos::Token tPath) const
{
	std::string path;
	while(!pPath.atEnd() && !tPath.atEnd() && pPath == tPath) pPath.next(), tPath.next();
	if (pPath.atEnd()) tPath.extractRemaining(path);
	return path;
}

void CapFactory::describe(std::ostream &ostr, Cosmos::CapContext &cxt, DriverCBs *dCbs) const
{
	const Cosmos::Token currPath(cxt.getRouteLocation().getPath().c_str());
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
				itr->cb()->describe(CapImpl::CallBack::TAll, ostr, "", cxt);
			}
			else {
				ostr << _relativePath(currPath, itr->str().c_str()) << " : ";
				itr->cb()->describe(CapImpl::CallBack::TAll, ostr, "  ", cxt);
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
void CapFactory::_add(const Cosmos::Token &area, const Cosmos::Token &token, 
					  Cosmos::CapImpl::CallBack *cb)
{
	CapRoute::Node::getRootNode().createNode(area).addCB(token, cb);
}

void CapFactory::_remove(const Cosmos::Token &token)
{
	CapRoute::Node::getRootNode().removeCB(token, _getCB(token));
}

void CapFactory::_cleanUp()
{
	std::vector<std::string> list;
	_cbTree.list(list);
	for (std::vector<std::string>::iterator itr = list.begin(); itr != list.end(); ++itr) {
		const Cosmos::Token t(itr->c_str());
		_remove(t);
	}
}

//--------------------------------------------------------------------------------------------
void CapFactory::_addCB(const Cosmos::Token &area, const Cosmos::Token &token, Cosmos::CapImpl::CallBack *cb)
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
		std::cout<<"   add  CAP::Factory 0x"<<this<<" :: "<<getName()<<" :: "
				 <<" adding CB 0x"<<cb<<"::"<<regName<<std::endl;
	}

	_cbTree.createTree(area).insert(token, cb);
	_add(area, token, cb);
}

//--------------------------------------------------------------------------------------------
Cosmos::CapImpl::CallBack *CapFactory::_getCB(const Cosmos::Token &area) const
{
	return _cbTree.find(area);
}

//--------------------------------------------------------------------------------------------
const CapFactory::CallTree *CapFactory::_getCTree(const Cosmos::Token &area) const
{
	if (area.key() == 0) return &_cbTree;
	return _cbTree.subTree(area);
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
void CapFactory::add(Cosmos::CapImpl::CallBack *cb)
{
	_addCB(getNameToken(), cb->getLeaf().head(), cb);
}

void CapFactory::add(const Cosmos::Token &area, Cosmos::CapImpl::CallBack *cb)
{
	_addCB(area, cb->getLeaf().head(), cb);
}

void CapFactory::docNote(const std::string &note)
{
	_docTable.push_back(DocItem(note));
}

//--------------------------------------------------------------------------------------------
void CapFactory::alias(const Cosmos::Token &newToken, const Cosmos::CapImpl::CallbackToken &token)
{
	const CallTree *sub(_cbTree.subTree(getNameToken()));
	CapImpl::CallBack *cb(0);
	if (sub) cb = sub->find(token.head());
	if (!cb)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("Cap."+getName()+", aliased token not found"),
					 ("Token: "+token.getPrintable()+" alias: "+newToken.getPrintable()));

	_addCB(getNameToken(), newToken, cb);
}

namespace {
	bool deepMatch(Cosmos::Token lhs, Cosmos::Token rhs) {
		for( ; (lhs.key()  == rhs.key() && 
				lhs.more() == rhs.more()); lhs.next(), rhs.next())
			if (lhs.atEnd()) return true; // Matched token deep to get here.
		return false;
	}
}

//--------------------------------------------------------------------------------------------
void CapFactory::alias(const Cosmos::Token &newArea, const Cosmos::Token &area)
{
	if (newArea == getNameToken() && deepMatch(newArea, getNameToken())) {
		// Merging another area into our area.
		const CapRoute::Node *node(CapRoute::Node::getRootNode().routeToNode(area));
		if (!node)
			COSMOS_THROW(Cosmos::RuntimeError, 
						 ("Cap."+getName()+", merge area not found"),
						 ("Area="+area.getPrintable()));
		
		std::set<std::string> list;
		node->listItems(list);
		for (std::set<std::string>::iterator itr(list.begin()), etr(list.end()); itr != etr; ++itr) {
			const Token t(itr->c_str());
			const CapRoute::Capability &cap(node->routeToCapability(t));
			if (cap.anyCB())
				_addCB(newArea, t, cap.getCB());
		}
		return;
	}
	
	const CallTree *sub(_cbTree.subTree(area));
	if (!sub)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("Cap."+getName()+", aliased subarea not found"),
					 (area.getPrintable()+" alias: "+newArea.getPrintable()));

	std::vector<std::string> list;
	sub->list(list);
	for (std::vector<std::string>::iterator itr = list.begin(); itr != list.end(); ++itr) {
		const Cosmos::Token t(itr->c_str());
		_addCB(newArea, t, sub->find(t));
	}
}

//--------------------------------------------------------------------------------------------
void CapFactory::alias(const Cosmos::Token &newArea, const Cosmos::Token &area, 
					   const Cosmos::CapImpl::CallbackToken &token)
{
	const CallTree *sub(_cbTree.subTree(area));
	CapImpl::CallBack *cb(0);
	if (sub) cb = sub->find(token.head());
	if (!cb)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("Cap."+getName()+", aliased subarea/token not found"),
					 (area.getPrintable()+"  token: "+token.getPrintable()+
					  "  alias: "+newArea.getPrintable()));

	_addCB(newArea, cb->getLeaf().head(), cb);
}

//--------------------------------------------------------------------------------------------
void CapFactory::alias(const Cosmos::Token &newArea, const Cosmos::Token &newToken, 
					   const Cosmos::Token &area, const Cosmos::CapImpl::CallbackToken &token)
{
	const CallTree *sub(_cbTree.subTree(area));
	CapImpl::CallBack *cb(0);
	if (sub) cb = sub->find(token.head());
	if (!cb)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("Cap."+getName()+", aliased subarea/token not found"),
					 (area.getPrintable()+"  token: "+token.getPrintable()+
					  "  alias: "+newArea.getPrintable()+" / "+newToken.getPrintable()));

	_addCB(newArea, newToken, cb);
}

//--------------------------------------------------------------------------------------------
const Cosmos::CapRoute::Node *CapFactory::getRouteNode(const Cosmos::Token &area, Cosmos::CapContext &cxt)
{
	return CapRoute::Node::getRootNode().routeToNode(area,&cxt);
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
CommonCapFactory::CommonCapFactory(const std::string &name)
	: CapFactory(name, false) 
{
	if (logflag & 1)
		std::cout<<" create Cosmos::CommonCapFactory 0x"<<this<<" :: "<<getName()<<std::endl;
}

CommonCapFactory::~CommonCapFactory() {
	_cleanUp(); 
}

void CommonCapFactory::_add(const Cosmos::Token &area, const Cosmos::Token &token, 
							Cosmos::CapImpl::CallBack *cb) {
	CapRoute::Node::getCommonNode().addCB(token, cb);
}

void CommonCapFactory::_remove(const Cosmos::Token &token) {
	CapRoute::Node::getCommonNode().removeCB(token, _getCB(token));
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
Cosmos::CapImpl::CallBack *CapFactory::findCB(const Cosmos::Token &token)
{
	Cosmos::Token head(token.head());
	CapImpl::CallBack *cb(_cbTree.find(head));
	if (cb) return cb;
	const CallTree *sub(_cbTree.subTree(getNameToken()));
	if (sub) return (sub->find(head));
	return 0;
}

namespace {
	void throwErr(const std::string &dName, const char* mName, const Cosmos::Token &token) {
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("Cap."+dName+'.'+mName+'('+token.getPrintable()+") token not found "), "");
	}
}

//--------------------------------------------------------------------------------------------
void CapFactory::invoke(const Cosmos::Token &token, Cosmos::CapContext &cxt)
{
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->invoke(cxt);
	else throwErr(getName(),"invoke",token);
}

void CapFactory::setArea(const Cosmos::Token &token, Cosmos::CapContext &value, Cosmos::CapContext &cxt)
{
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setArea(value,cxt);
	else throwErr(getName(),"setArea",token);
}

const Cosmos::CapRoute::Node *CapFactory::getArea(const Cosmos::Token &token, Cosmos::CapContext &value, Cosmos::CapContext &cxt)
{
	CapImpl::CallBack *cb(findCB(token));
	if (cb) return cb->getArea(value,cxt);
	return getRouteNode(token, cxt); // If no token simply get the routenode (or error).
}

//-----------------------------------------------------------------------------------------
void CapFactory::setI(const Cosmos::Token &token, int val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setI(val, cxt);
	else throwErr(getName(),"setI",token);
}

void CapFactory::setLL(const Cosmos::Token &token, Cosmos::long64 val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setLL(val, cxt);
	else throwErr(getName(),"setLL",token);
}

void CapFactory::setD(const Cosmos::Token &token, double val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setD(val, cxt);
	else throwErr(getName(),"setD",token);
}

void CapFactory::setB(const Cosmos::Token &token,   bool val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setB(val, cxt);
	else throwErr(getName(),"setB",token);
}

void CapFactory::setO(const Cosmos::Token &token, unsigned char val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setO(val, cxt);
	else throwErr(getName(),"setO",token);
}

void CapFactory::setS(const Cosmos::Token &token, const std::string &val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setS(val, cxt);
	else throwErr(getName(),"setS",token);
}

void CapFactory::setBA(const Cosmos::Token &token, const Cosmos::ConstBitArray &val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setBA(val, cxt);
	else throwErr(getName(),"setBA",token);
}

void CapFactory::setIarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfInt &val,
						   int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setIarray(val, idx, len, cxt);
	else throwErr(getName(),"setIarray",token);
}

void CapFactory::setLLarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfLongLong &val,
							int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setLLarray(val, idx, len, cxt);
	else throwErr(getName(),"setLLarray",token);
}

void CapFactory::setDarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfDouble &val,
						   int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setDarray(val, idx, len, cxt);
	else throwErr(getName(),"setDarray",token);
}

void CapFactory::setBarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfBool &val,
						   int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setBarray(val, idx, len, cxt);
	else throwErr(getName(),"setBarray",token);
}

void CapFactory::setOarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfOctet &val,
						   int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setOarray(val, idx, len, cxt);
	else throwErr(getName(),"setOarray",token);
}

void CapFactory::setSarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfString &val,
						   int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setSarray(val, idx, len, cxt);
	else throwErr(getName(),"setSarray",token);
}

void CapFactory::setBAarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfBitArray &val,
							int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->setBAarray(val, idx, len, cxt);
	else throwErr(getName(),"setBAarray",token);
}

//-----------------------------------------------------------------------------------------
void CapFactory::getI(const Cosmos::Token &token, int &val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getI(val, cxt);
	else throwErr(getName(),"getI",token);
}

void CapFactory::getLL(const Cosmos::Token &token, Cosmos::long64 &val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getLL(val, cxt);
	else throwErr(getName(),"getLL",token);
}

void CapFactory::getD(const Cosmos::Token &token, double &val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getD(val, cxt);
	else throwErr(getName(),"getD",token);
}

void CapFactory::getB(const Cosmos::Token &token,   bool &val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getB(val, cxt);
	else throwErr(getName(),"getB",token);
}

void CapFactory::getO(const Cosmos::Token &token, unsigned char &val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getO(val, cxt);
	else throwErr(getName(),"getO",token);
}

void CapFactory::getS(const Cosmos::Token &token, std::string &val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getS(val, cxt);
	else throwErr(getName(),"getS",token);
}

void CapFactory::getBA(const Cosmos::Token &token, Cosmos::BitArray &val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getBA(val, cxt);
	else throwErr(getName(),"getBA",token);
}

void CapFactory::getIarray(const Cosmos::Token &token, Cosmos::ArrayOfInt &val,
						   int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getIarray(val, idx, len, cxt);
	else throwErr(getName(),"getIarray",token);
}

void CapFactory::getLLarray(const Cosmos::Token &token, Cosmos::ArrayOfLongLong &val,
							int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getLLarray(val, idx, len, cxt);
	else throwErr(getName(),"getLLarray",token);
}

void CapFactory::getDarray(const Cosmos::Token &token, Cosmos::ArrayOfDouble &val,
						   int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getDarray(val, idx, len, cxt);
	else throwErr(getName(),"getDarray",token);
}

void CapFactory::getBarray(const Cosmos::Token &token, Cosmos::ArrayOfBool &val,
						   int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getBarray(val, idx, len, cxt);
	else throwErr(getName(),"getBarray",token);
}

void CapFactory::getOarray(const Cosmos::Token &token, Cosmos::ArrayOfOctet &val,
						   int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getOarray(val, idx, len, cxt);
	else throwErr(getName(),"getOarray",token);
}

void CapFactory::getSarray(const Cosmos::Token &token, Cosmos::ArrayOfString &val,
						   int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getSarray(val, idx, len, cxt);
	else throwErr(getName(),"getSarray",token);
}

void CapFactory::getBAarray(const Cosmos::Token &token, Cosmos::ArrayOfBitArray &val,
							int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->getBAarray(val, idx, len, cxt);
	else throwErr(getName(),"getBAarray",token);
}

//-----------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------
void CapFactory::validateI(const Cosmos::Token &token, int val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateI(val, cxt);
	else throwErr(getName(),"validateI",token);
}

void CapFactory::validateLL(const Cosmos::Token &token, Cosmos::long64 val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateLL(val, cxt);
	else throwErr(getName(),"validateLL",token);
}

void CapFactory::validateD(const Cosmos::Token &token, double val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateD(val, cxt);
	else throwErr(getName(),"validateD",token);
}

void CapFactory::validateB(const Cosmos::Token &token,   bool val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateB(val, cxt);
	else throwErr(getName(),"validateB",token);
}

void CapFactory::validateO(const Cosmos::Token &token, unsigned char val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateO(val, cxt);
	else throwErr(getName(),"validateO",token);
}

void CapFactory::validateS(const Cosmos::Token &token, const std::string &val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateS(val, cxt);
	else throwErr(getName(),"validateS",token);
}

void CapFactory::validateBA(const Cosmos::Token &token, const Cosmos::ConstBitArray &val, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateBA(val, cxt);
	else throwErr(getName(),"validateBA",token);
}

void CapFactory::validateIarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfInt &val,
								int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateIarray(val, idx, len, cxt);
	else throwErr(getName(),"validateIarray",token);
}

void CapFactory::validateLLarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfLongLong &val,
								 int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateLLarray(val, idx, len, cxt);
	else throwErr(getName(),"validateLLarray",token);
}

void CapFactory::validateDarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfDouble &val,
								int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateDarray(val, idx, len, cxt);
	else throwErr(getName(),"validateDarray",token);
}

void CapFactory::validateBarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfBool &val,
								int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateBarray(val, idx, len, cxt);
	else throwErr(getName(),"validateBarray",token);
}

void CapFactory::validateOarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfOctet &val,
								int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateOarray(val, idx, len, cxt);
	else throwErr(getName(),"validateOarray",token);
}

void CapFactory::validateSarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfString &val,
								int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateSarray(val, idx, len, cxt);
	else throwErr(getName(),"validateSarray",token);
}

void CapFactory::validateBAarray(const Cosmos::Token &token, const Cosmos::ConstArrayOfBitArray &val,
								 int idx, int len, Cosmos::CapContext &cxt) {
	CapImpl::CallBack *cb(findCB(token));
	if (cb) cb->validateBAarray(val, idx, len, cxt);
	else throwErr(getName(),"validateBAarray",token);
}

//-----------------------------------------------------------------------------------------
