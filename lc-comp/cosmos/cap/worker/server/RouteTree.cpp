/*************************************************************************\    
* (c) Copyright 2002-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RouteTree.h" // Assure can compile standalone.
#include "cosmlib/bitmask/BitMask.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "cap/worker/driver/CapFactory.h"
#include <iomanip>

using namespace LTXC;
using Cosmos::CapRoute::Node;
using Cosmos::CapRoute::Item;
using Cosmos::CapRoute::Capability;
using Cosmos::CapRoute::Location;

//--------------------------------------------------------------------------------------
namespace {
	// Assure a key token is created with the Common tree root name.
	const Cosmos::KeyToken &commRootKey(Cosmos::KeyToken::get("Common",true));

	Cosmos::CapRoute::Capability nullRouteCap;
	Cosmos::Token rootAlias1("CAP");

	inline bool checkRootAliases(const Cosmos::Token &t) {
		return (t == rootAlias1);
	}
}

//-------------------------------------------------------------------------------------------
void Node::Initialize()
{
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
Node::Node(const std::string &n, Node *par):
	_rootPath(n), _location(n), _parent(par)
{
}

//--------------------------------------------------------------------------------------
Node::~Node()
{
}

//--------------------------------------------------------------------------------------
Node &Node::getRootNode() {
	// The root of the Router tree. 
	static Node *root(new Node("")); // Compiler assures thread-safe initialization.
	return *root;
}

Node &Node::getCommonNode() {
	// The root of the common tree.   The common tree is used for common mode controls.
	static Node *common(new Node(Cosmos::KeyToken::get("Common",true).getName()));
	return *common;
}

//--------------------------------------------------------------------------------------
bool Node::_findItemIndex(const Cosmos::Token &t, int &idx) const
{								// Return insertion (prior) or found position 
	int max = _routeTbl.size()-1;
	int min = 0;
	if ((max < 0) ||
		(t.key() <  _routeTbl[0].key()))  { idx =  0;    return false; }
	if  (t.key() == _routeTbl[0].key())   { idx =  0;    return  true; }
	if  (t.key() >  _routeTbl[max].key()) { idx = max+1; return false; }
	if  (t.key() == _routeTbl[max].key()) { idx = max;   return  true; }
	while (1) {
		idx = (min + max)/2;
		if (idx == min)                   { idx = max;   return false; }
		if (t.key() == _routeTbl[idx].key()) return true;
		if (t.key() <  _routeTbl[idx].key()) max = idx;
		else                                 min = idx;
	}
}

//--------------------------------------------------------------------------------------
Item &Node::_createItem(const Cosmos::Token &t)
{
	int idx;
	if (!_findItemIndex(t, idx)) { // Create new entry if needed.
		if (idx == (int)_routeTbl.size())
			_routeTbl.push_back (Item(KeyToken::get(t,false), this));
		else {
			RouteTable::iterator itr(_routeTbl.begin()+idx);
			_routeTbl.insert(itr,Item(KeyToken::get(t,false), this));
		}
	}
	else {
		std::string tname, kname;
		t.lowerName(tname);
		_routeTbl[idx].getToken().lowerName(kname);
		if (kname != tname)
			COSMOS_THROW(RuntimeError, 
						 ("CapRoute: matching keys for non-unique token name detected"),
						 (kname+" != "+tname));
	}
	return _routeTbl[idx];
}

//--------------------------------------------------------------------------------------
Item &Node::_getItem(const Cosmos::Token &tok)
{
	Node *node = this;		// Use local loop versus stack recursion.
	Token t(tok);
	for(; t.more(); t.next()) { // Traverse to leaf item.
		// Recurse to bottom branch, creating branches as needed.
		node = &node->_createItem(t).createNode();
	}
	return node->_createItem(t); // Return leaf, creating one if needed.
}

//--------------------------------------------------------------------------------------
Item *Node::_routeToItem(const Cosmos::Token &tok)
{
	int idx;
	Node *node = this; // Use local loop versus stack recursion.
	for(Token t(tok); !t.atEnd(); t.next()) { // Traverse to leaf item.
		Item *item = 0;
		if (node->_findItemIndex(t, idx)) item = &node->_routeTbl[idx];
		if (!item) return 0;
		if (!t.more()) return item;
		node = item->node();	// Loop to next level if available.
		if (!node) return 0;
	}
	return 0;
}

//--------------------------------------------------------------------------------------
const Item *Node::lookupItem(const Cosmos::Token &t) const
{
	int idx;
	if (!t.atEnd())
		if (_findItemIndex(t, idx))
			return &_routeTbl[idx];
	return 0;
}

//--------------------------------------------------------------------------------------
const Item *Node::findItem(const Cosmos::Token &tok, bool chkCom, Cosmos::CapContext *cxt) const
{
	int rdepth ((cxt) ? cxt->getRouteLocation().getDepth() : 0);
	int idx;
	const Node *node = this; // Use local loop versus stack recursion.
	for(Token t(tok); !t.atEnd(); t.next()) { // Traverse to leaf item.
		const Item *item = 0;
		if (node->_findItemIndex(t, idx))
			item = &node->_routeTbl[idx];
		else if ((chkCom) &&	// Check for common if requested.
				 (getCommonNode()._findItemIndex(t, idx))) {
			item = &getCommonNode()._routeTbl[idx];
			if (item && cxt) // Trigger full-path restart.
				cxt->getRouteLocation().push(&getCommonNode());
		}
		chkCom = false;			// Only check common interface on 1st level.

		if (item) {
			if (cxt) cxt->getRouteLocation().push(item);
		}
		else {					// If there is a parser registered, let it try.
			if (node->_parser.valid()) item = node->_parser->findItem(t, *node, cxt);
			if (item && cxt) cxt->getRouteLocation().push(t);
		}

		if (item) {
			if (!t.more()) return item;
			node = item->node();	// Loop to next level if available.
		}
		else node = 0;
		if (!node) break;
	}
	if (cxt) cxt->getRouteLocation().unwind(rdepth);
	return 0;
}

//--------------------------------------------------------------------------------------
void Node::_accumNode(const Node &iTree)
{
	// Accumulate input node info to current Node tree.
	//  We cannot affect the given RouteNode tree, as it 
	//   may be linked into multiple places in the root tree.

	for (RouteTable::const_iterator itr = iTree._routeTbl.begin(),
			 end = iTree._routeTbl.end(); (itr != end); ++itr) {

		Item &item(_createItem(itr->getName().c_str()));
		Capability &myCap(item.cap());
		myCap.setCB(itr->getCap().getCB());

		if (itr->node()) item.createNode()._accumNode(*itr->node());
	}
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
void Node::accumNode(const Cosmos::Token &t, const Node *node)
{
	if (!node) return;			// No node, nothing to do.
	if (t.atEnd()) 
		_accumNode(*node);		// Update self if no token.
	else 
		_getItem(t).createNode()._accumNode(*node);
}

//--------------------------------------------------------------------------------------
Node &Node::createNode(const Cosmos::Token &t)
{
	Node *node = this;		// Update self if no Token.
	if (!t.atEnd()) node = &_getItem(t).createNode();
	return *node;
}

//--------------------------------------------------------------------------------------
void Node::registerParserCB(Cosmos::CapRoute::ParseToken *p)
{
	if (!p || (_parser.get() == p)) return; // No / Same Parser, nothing to do.
	if (_parser.valid()) {
		//?? Issue error  / freeup something ???  Interceptor is changing.
		std::cout << "CapRoute: "<<_rootPath<<"::TokenParser changed, was/is: 0x"
				  <<std::hex<<_parser.get()<<" / 0x"<<p<<std::dec<<std::endl;
	}
	_parser = p;
}

//--------------------------------------------------------------------------------------
void Node::deregisterParserCB(Cosmos::CapRoute::ParseToken *p)
{
	if (!_parser.valid()) return;
	if (_parser.get() != p) {
		//?? Issue error  / freeup something ???  Parser is changing.
		std::cout << "CapRoute: "<<_rootPath<<"::TokenParser non-matching request to be de-registered"<<std::endl;
	}
	_parser = 0;
}

//--------------------------------------------------------------------------------------
void Node::registerInterceptCB(Cosmos::CapRoute::InterceptToken *t)
{
	if (!t || (_interceptor.get() == t)) return; // No / Same Parser, nothing to do.
	if (_interceptor.valid()) {
		//?? Issue error  / freeup something ???  Interceptor is changing.
		std::cout << "CapRoute: "<<_rootPath<<"::TokenInterceptor changed, was/is: 0x"
				  <<std::hex<<_interceptor.get()<<" / 0x"<<t<<std::dec<<std::endl;
	}
	_interceptor = t;
}

//--------------------------------------------------------------------------------------
void Node::deregisterInterceptCB(Cosmos::CapRoute::InterceptToken *t)
{
	if (!_interceptor.valid()) return;
	if (_interceptor.get() != t) {
		//?? Issue error  / freeup something ???  Parser is changing.
		std::cout << "CapRoute: "<<_rootPath<<"::TokenInterceptor non-matching request to be de-registered"<<std::endl;
	}
	_interceptor = 0;
}

//--------------------------------------------------------------------------------------
void Node::addCB(const Cosmos::Token &t, Cosmos::CapImpl::CallBack *cb)
{
	if (!cb) return;			// No CallBack, nothing to do.
	if (!t.atEnd()) _getItem(t).cap().setCB(cb);
	else
		COSMOS_THROW(RuntimeError, "CapRoute: addAreaCB: no token defined.", "");
}

//--------------------------------------------------------------------------------------
void Node::addCB(Cosmos::CapImpl::CallBack *cb)
{
	if (!cb) return;			// No CallBack, nothing to do.
	addCB(cb->getLeaf().head(), cb);
}

//--------------------------------------------------------------------------------------
void Node::removeCB(const Cosmos::Token &t, Cosmos::CapImpl::CallBack *cb)
{
	if (!cb) return;			// No CallBack, nothing to do.
	if (!t.atEnd()) {
		Item *item(_routeToItem(t));
		if (!item) return;
		item->cap().removeCB(cb);
	}
}

//--------------------------------------------------------------------------------------
const Node *Node::routeToNode(const Cosmos::Token &t, Cosmos::CapContext *cxt) const
{
	if (t.atEnd()) return this; // No token, self is selected.

	const Item *item(findItem(t,false,cxt));
	if (item) return item->node();
	return 0;
}

//--------------------------------------------------------------------------------------
const Node *Node::findNode(const Cosmos::Token &t, Cosmos::CapContext *cxt) const
{
	if (t.atEnd()) return this; // No token, self is selected.

	bool atRoot = (this == &getRootNode());
	Token tmp(t);			// Make copy for modification.
	if (atRoot && checkRootAliases(tmp)) tmp.next();

	if (tmp.atEnd()) return this; // No token, self is selected.

	int rdepth((cxt) ? cxt->getRouteLocation().getDepth() : 0);
	const Item *item(findItem(tmp,true,cxt));
	const Node *node = 0;
	if (item) {
		node = item->node();
		if (node != 0) return node;
	}
	if (!atRoot) {
		// Not found from relative position, try based from root.
		node = &getRootNode();
		if (cxt) {
			cxt->getRouteLocation().unwind(rdepth);
			cxt->getRouteLocation().push(node);
		}
		if (checkRootAliases(tmp)) {
			tmp.next();
			if (tmp.atEnd()) return node;
		}
		item = node->findItem(tmp,false,cxt);
		if (item) {
			node = item->node();
			if (node != 0) return node;
		}
	}
	if (cxt) cxt->getRouteLocation().unwind(rdepth); // Make sure we restore origin context.
	return 0;
}

const Node &Node::getNode(const Cosmos::Token &t, Cosmos::CapContext *cxt) const
{
	const Node *node(findNode(t, cxt));
	if (node != 0) return *node;

	std::string parentPath("CAP");
	if (!_rootPath.empty()) {
		parentPath += '.';
		parentPath += _rootPath;
	}
	std::string tName;
    Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
        <<1<<"CapRouteError, unknown area:"<<tName<<std::endl;

	COSMOS_THROW(RuntimeError, "CapRoute unknown area",
				 (parentPath+".getArea: "+t.extractRemaining(tName)));
}

//--------------------------------------------------------------------------------------
const Capability &Node::routeToCapability(const Cosmos::Token &t, Cosmos::CapContext *cxt) const
{
	const Item *item(findItem(t,true,cxt));
	if (!item && checkRootAliases(t)) {
		Token tmp(t);
		tmp.next();
		item = getRootNode().findItem(tmp,false,cxt);
	}
	if (item) return item->getCap();
	return nullRouteCap;
}

//--------------------------------------------------------------------------------------
void Node::listItems(StringSet &list) const
{
	for (RouteTable::const_iterator itr = _routeTbl.begin(); (itr != _routeTbl.end()); ++itr)
		list.insert(itr->getName());
}

//--------------------------------------------------------------------------------------
void Node::listNodes(StringSet &caps, bool goDeep) const
{
	for (RouteTable::const_iterator itr = _routeTbl.begin(); (itr != _routeTbl.end()); ++itr)
		if (itr->node()) {
			caps.insert(itr->node()->getPath());
			if (goDeep) itr->node()->listNodes(caps, true);
		}
}

//--------------------------------------------------------------------------------------
void Node::listCapabilities(CapMap &caps, bool goDeep, const std::string &path) const
{
	for (RouteTable::const_iterator itr = _routeTbl.begin(); (itr != _routeTbl.end()); ++itr) {
		std::string myPath = path;
		if (!path.empty()) myPath += '.';
		myPath += itr->getName();
		if (itr->getCap().anyCB()) caps[myPath] = &itr->getCap();
		if (goDeep && itr->node()) itr->node()->listCapabilities(caps, true, myPath);
	}
}

//--------------------------------------------------------------------------------------
void Node::displayNode(std::ostream &ostr, const std::string &offs) const
{
	for (RouteTable::const_iterator itr = _routeTbl.begin(); (itr != _routeTbl.end()); ++itr) {
		ostr << offs << _rootPath << '.' << itr->getName() 
			 << "   Key: "<<std::hex<<itr->key()
			 <<std::dec<<std::endl;
	}
}

//--------------------------------------------------------------------------------------
void Node::displayTree(std::ostream &ostr, const std::string &offs) const
{
	Cosmos::BitMask bm;
	std::string path(offs + "CAP");
	if (!_rootPath.empty()) path += "." + _rootPath;
	ostr << path << "  ";
	ostr<<std::endl;

	// Put into map indexed by strings, so list comes out in alpha order.
	std::map<std::string,const Item*> sortMap;
	for (RouteTable::const_iterator itr = _routeTbl.begin(); (itr != _routeTbl.end()); ++itr) 
		sortMap[itr->getName()]=&(*itr);

	for (std::map<std::string,const Item*>::iterator itr = sortMap.begin(); itr!=sortMap.end(); ++itr) {
		const Item *my = itr->second;
		if (my->getCap().anyCB()) {
			ostr <<path<<'.'<<itr->first<<"  "<<my->getCap()<<std::endl;
			if (my->node())
				my->node()->displayTree(ostr,offs);
		}
		else if (my->node())
			my->node()->displayTree(ostr,offs);
		else 
			ostr <<path<<'.'<<itr->first<<std::endl;
	}
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
Item::Item(const Cosmos::KeyToken &t, Node *par):
	_key(t.key()), _token(&t), _parNode(par)
{
}

//--------------------------------------------------------------------------------------
Item::Item(const Item &rhs):
	_key(rhs._key), _token(rhs._token), _parNode(rhs._parNode), 
	_node(rhs._node), _cap(rhs._cap)
{
}

//--------------------------------------------------------------------------------------
Item::~Item()
{
}

//--------------------------------------------------------------------------------------
Item &Item::operator=(const Item &rhs)
{
	if (&rhs != this) {
		_key     = rhs._key, 
		_token   = rhs._token;
		_parNode = rhs._parNode;
		_node    = rhs._node;
		_cap     = rhs._cap;
	}
	return *this;
}

//--------------------------------------------------------------------------------------
std::string Item::getPath() const
{
	if (_parNode->getPath().length() <= 0) return getName();
	return std::string(_parNode->getPath()+'.'+getName());
}

//--------------------------------------------------------------------------------------
const std::string &Item::parentPath() const
{
	return _parNode->getPath();
}

//--------------------------------------------------------------------------------------
Node &Item::createNode()
{
	if (!_node.valid()) _node = new Node(getPath(), _parNode);
	return *_node.get();
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
Capability::Capability()
{
}

//--------------------------------------------------------------------------------------
Capability::Capability(const Capability &rhs):
	_cBack(rhs._cBack)
{
}

//--------------------------------------------------------------------------------------
Capability &Capability::operator=(const Capability &rhs)
{
	if (&rhs != this) {
		_cBack = rhs._cBack;
	}
	return *this;
}

//--------------------------------------------------------------------------------------
Capability::~Capability()
{
}

//--------------------------------------------------------------------------------------
void Capability::setCB(Cosmos::CapImpl::CallBack *cb)
{
	if (!cb) return;			// Empty cap, nothing to do.

	if (!_cBack.valid()) _cBack = cb;
	else if (_cBack.get() != cb) {
		//?? Issue error ??  Cap is changing.
		std::string tmp;
		std::cout << "CapRoute: callBack changed, was/is: 0x"
				  <<std::hex<<_cBack.get()<<" / 0x"<<cb<<std::dec<<",  "
				  <<_cBack->getFactory().getName()<<'.'
				  <<_cBack->getLeaf().head().extractRemaining(tmp)<<"  /  "
				  <<cb->getFactory().getName()<<'.'
				  <<cb->getLeaf().head().extractRemaining(tmp)<<std::endl;

		_cBack = cb;
	}
}

//--------------------------------------------------------------------------------------
void Capability::removeCB(Cosmos::CapImpl::CallBack *cb)
{
	if (!cb) return;			// Empty cap, nothing to do.
	if (_cBack.get() == cb)
		_cBack = 0;
}

//--------------------------------------------------------------------------------------
Cosmos::CapImpl::CallBack *Capability::getCB() const
{
	return _cBack.get();
}

//--------------------------------------------------------------------------------------
bool Capability::isMultiValue() const
{
	if (_cBack.valid() && _cBack->isMultiValue()) return true;
	return false;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
Location::Location(Node *node)
{
	_stack.reserve(64);
	push(node);
}

Location::Location(const std::string &path)
{
	_stack.reserve(64);
	for(Token tok(path.c_str()); !tok.atEnd(); tok.next())
		_stack.push_back(&KeyToken::get(tok, false));
}

void Location::push(const Node *node)
{
	if (!node) return;

	if (_stack.size() > 0)		// Put in marker if we are restarting at a node.
		_stack.push_back(0);

	const Location &rhs(node->getLocation());
	for(unsigned int i(0), end(rhs._stack.size()); i < end; ++i)
		_stack.push_back(rhs._stack[i]);
}

void Location::push(const Item *item)
{
	_stack.push_back(&item->getToken());
}

void Location::push(const Cosmos::Token &tok)
{
	_stack.push_back(&KeyToken::get(tok, false));
}

void Location::unwind(unsigned int prevDepth)
{
	while (_stack.size() > prevDepth) 
		_stack.pop_back();
}

int Location::getDepth() const
{
	return _stack.size();
}

//--------------------------------------------------------------------------------------
std::string Location::getPath(bool fromStart) const
{
	int i = -1;
	if (!fromStart) // Find first null spot, defining current section route-path start.
		for(i = _stack.size(); --i >= 0; )
			if (_stack[i] == 0) break;

	std::string path;
	bool root(true);
	while (++i < (int)_stack.size()) {
		const KeyToken *tok(_stack[i]);
		if (tok) {
			if (!root) path += '.';
			path += tok->getName();
			root = false;
		}
		else if (!path.empty()) {
			path += ';';
			root = true;
		}
	}
	return path;
}

const Cosmos::Token &Location::getToken(int endOffs) const 
{
	int idx = _stack.size()-1;
	if (endOffs > 0) idx -= endOffs;
	else               idx += endOffs; 
	const KeyToken *tok(0); 
	if (idx >= 0) tok = _stack[idx];
	if (tok) return *tok;
	return Token::emptyToken();
}

int Location::match(const Location &rhs, int endOffs) const
{
	int rdx = rhs._stack.size()-1;
	int idx=_stack.size()-1;
	if (endOffs > 0) idx -= endOffs;
	else             idx += endOffs; 
	int count(0);
	for(; idx >= 0 && rdx >= 0; --idx, --rdx, ++count)
		if (!_stack[idx] || !rhs._stack[rdx] || // Termination condition detected
			_stack[idx] != rhs._stack[rdx]) break;
	return count;
}

void Location::extract(Location &lhs, int strOffs, int endOffs) const
{
	int idx = _stack.size(); // Find first null spot, defining current section route-path start.
	int end = idx;
	while (--idx >= 0)
		if (_stack[idx] == 0) break;

	++idx;
	if (endOffs > 0) end -= endOffs;
	else             end += endOffs; 
	if (strOffs > 0) idx += strOffs;
	else             idx -= strOffs; 
	
	while (lhs._stack.size() > 0)
		lhs._stack.pop_back(); // Assure lhs is empty with memory clear

	for(; idx < end; ++idx)
		lhs._stack.push_back(_stack[idx]);
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
namespace LTXC { namespace Cosmos { namespace CapRoute {
std::ostream &operator<<(std::ostream &str, const Capability &rhs)
{
	BitMask cBm;
	str << "CapRoute::Cap's:";
	if (!rhs._cBack.valid()) str << "<null>";
	return str;
}

std::ostream &operator<<(std::ostream &str, const Location &rhs)
{
	str << "CapRoute::Location= "<<rhs.getPath(true);
	return str;
}
}}}
//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
