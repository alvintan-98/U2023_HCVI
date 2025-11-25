/*************************************************************************\    
* (c) Copyright 2002-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CapRoute::Tree interface,
 *   A helper object used in the CapContext to contain the 
 *    current position in the CapRouteTree.
*/
/*
Acknowledgments: Derived from the XTOS ITA::RouteTree implementation.
*/

#pragma once

#include <map>
#include <iostream>
#include "cap/worker/driver/CallBack.h"
#include "RouteInterceptor.h"
#include "RouteParser.h"

namespace LTXC 
{
	namespace Cosmos {
		class CapContext;
		class CapFactory;

		namespace CapRoute {
			class Node;

			class Capability {
				friend std::ostream &operator<<(std::ostream&, const Capability&);
			public:
				Capability();
				Capability(const Capability &rhs);
				Capability &operator=(const Capability &rhs);
				~Capability();

				CapImpl::CallBack *getCB() const;
				bool isMultiValue() const;

				bool anyCB() const { return _cBack.valid(); }

			private:
				friend class Node; // CapRoute::Node has access to update and create.
				void setCB (CapImpl::CallBack *);
				void removeCB (CapImpl::CallBack *);

				ManagedObjectPointer<CapImpl::CallBack> _cBack;
			};

			//--------------------------------------------------------------------
			class Item {
			public:
				Item(const KeyToken &t, Node *parent);
				Item(const Item &rhs);
				Item &operator=(const Item &rhs);
				~Item();

				Token::KeyType         key() const { return _key; }
				const std::string &getName() const { return _token->getName(); }
				const KeyToken   &getToken() const { return *_token; }
				const Capability   &getCap() const { return _cap; }
				Node                 *node() const { return _node.get(); }
				Node               *parent() const { return _parNode; }
				std::string        getPath() const;
				const std::string &parentPath() const;

				Capability &cap() { return _cap; }
				Node &createNode();

			private:
				Token::KeyType   _key;
				const KeyToken  *_token;
				// Parent reference is not managed since it is 
				//  the object this item is a physical member of.
				Node *_parNode;
				ManagedObjectPointer<Node> _node;
				Capability      _cap;
			};

			class Node {
				~Node(); // Only deletable by destroy method.
			public:
				Node(const std::string &, Node *parent = 0);

				int  getRefCount() const { return _refCount.get(); }
				void incRefCount() const { _refCount.inc(); }
				void destroy()           { if (_refCount.dec()) delete this; }

				//---------------------------------------------------------------------
				static void Initialize(); // Startup initialization to assure correct order.
				//---------------------------------------------------------------------
				// System Instanciation methods used to build the Ita tree.
				Node &createNode (const Token&);
				void accumNode   (const Token&, const Node*);
				void addCB       (const Token&, CapImpl::CallBack*);
				void addCB       (CapImpl::CallBack*);

				void removeCB    (const Token&, CapImpl::CallBack*);

				void registerParserCB  (ParseToken*);
				void deregisterParserCB(ParseToken*);

				void registerInterceptCB  (InterceptToken*);
				void deregisterInterceptCB(InterceptToken*);

				//---------------------------------------------------------------------
				// Runtime working methods. No modification to tree.
				//--------------------------------------------------
				static Node &getRootNode();
				static Node &getCommonNode();

				const Node       &getNode          (const Token&, CapContext *c=0) const;
				const Node       *findNode         (const Token&, CapContext *c=0) const;
				const Node       *routeToNode      (const Token&, CapContext *c=0) const;
				const Capability &routeToCapability(const Token&, CapContext *c=0) const;

				const std::string &getPath()     const { return _rootPath; }
				ParseToken     *getParser()      const { return _parser.get(); }
				InterceptToken *getInterceptor() const { return _interceptor.get(); }
				const Location &getLocation() const { return _location; }

				typedef std::set<std::string> StringSet;
				void listItems  (StringSet&) const;
				void listNodes  (StringSet&, bool goDeep=false) const;

				typedef std::map<std::string, const Capability*> CapMap;
				void listCapabilities(CapMap&, bool goDeep=false, const std::string &path="") const;

				void displayNode(std::ostream&, const std::string &offs) const;
				void displayTree(std::ostream&, const std::string &offs) const;

				const Item   *findItem(const Token&, bool chkCom, CapContext*) const;
				const Item *lookupItem(const Token&) const;
				//--------------------------------------------------------------------
				//--------------------------------------------------------------------
			private:
				//--------------------------------------------------------------------
				Node(const Node &rhs);
				Node &operator=(const Node &rhs);

				//--------------------------------------------------------------------
				bool _findItemIndex(const Token&, int &idx) const;
				Item &_createItem(const Token&);
				Item &_getItem(const Token&);
				Item *_routeToItem(const Token&);

				void _accumNode(const Node &);

				//--------------------------------------------------------------------
				const std::string _rootPath;
				Location _location; // Token path from tree root to this node.
				ManagedObjectPointer<Node> _parent;
				mutable AtomicCounter _refCount;

				typedef std::vector<Item> RouteTable;
				RouteTable _routeTbl;

				// Special routing support callbacks.
				ManagedObjectPointer<ParseToken>     _parser;      // Handle unknown token at this node.
				ManagedObjectPointer<InterceptToken> _interceptor; // (Pre) process all ITA calls going thru this node.
			};
		}
	}
}
