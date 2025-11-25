/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "Token.h"
#include <map>
#include <iostream>

namespace LTXC
{
	namespace Cosmos {

		//--------------------------------------------------------------------------
		//--------------------------------------------------------------------------
		// TokenTree a templated map-type object using the Token as the index mechanism.
		//------------------------------------------------------------------------
		template<typename T> class TokenTree {
			typedef TokenTree<T> MyTreeType;
			
			class Element {
				typedef std::map<std::string, Element, KeyToken::caseLessStrComp> CollMap;
				typedef typename CollMap::const_iterator CMapConstItr;

				const KeyToken *_token;
				T              *_value;
				MyTreeType     *_tree;
				CollMap        *_cmap;

			public:
				Element(): _token(0), _value(0), _tree(0), _cmap(0) {}
				Element(const Element &rhs): _token(rhs._token), _value(rhs._value), _tree(rhs._tree), _cmap(rhs._cmap) {
				}
				Element &operator=(const Element &rhs) {
					if (this != &rhs) {
						_token = rhs._token;
						_value = rhs._value;
						_tree  = rhs._tree;
						_cmap  = rhs._cmap;
					}
					return *this;
				}
				~Element() { 
					delete _tree;
					delete _cmap;
				}
				void clean() {
					delete _tree;
					delete _cmap;
					_tree = 0;
					_cmap = 0;
				}
				bool any() const {
					if (_value) return true;
					if (_tree)  return _tree->any();
					return false;
				}
				unsigned int size() const {
					unsigned int cnt = (_value)?1:0;
					if (_tree) cnt += _tree->size();
					if (_cmap)
						for(CMapConstItr itr(_cmap->begin()); (itr != _cmap->end()); ++itr)
							cnt += itr->second.size();
					return cnt;
				}
				void list(std::vector<std::string> &lst, int flgs, std::string path) const {
					if (_cmap) {
						if (flgs & 4) path = "collision: " + path;
						for(CMapConstItr itr(_cmap->begin()); (itr != _cmap->end()); ++itr)
							itr->second.list(lst,flgs,path);
					}
					if (flgs & 1) path += '.';
					flgs |= 1;
					path += _token->getPrintable(true);
					if (_value || (flgs & 2)) lst.push_back(path);
					if (_tree) _tree->list(lst,flgs,path);
				}
				void setValue(T *v) { _value = v; }
				const KeyToken *token() const { return _token; }
				T              *value() const { return _value; }
				MyTreeType      *tree() const { return _tree; }
				bool          hasDups() const { return (_cmap != 0); }

				const Element *find(const Token &t) const { 
					if (!_cmap) return this;
					// Token collision exists, find string match or fall out and return 0.
					std::string tName;
					t.lowerName(tName);
					if (token()->isMatch(tName)) return this;
					CMapConstItr itr(_cmap->find(tName));
					if (itr == _cmap->end()) return 0;
					return &itr->second;
				}

				// Check for collision, make new element if needed.
				Element *getElem(const Token &t) { 
					std::string tName;
					t.lowerName(tName);
					if (token()->isMatch(tName)) return this; // No collision.
					// Collision exists, insert new collision Element.
					if (!_cmap) _cmap = new CollMap;
					Element &n((*_cmap)[tName]);
					if (!n._token) n.setToken(KeyToken::get(t,true));
					return &n;
				}

				void setTree(MyTreeType *tr) {
					_tree = tr;
				}
				void setToken(const KeyToken &t) {
					_token = &t;
				}
			};
			typedef std::map<Token::KeyType, Element> ElemMap;
			typedef typename ElemMap::const_iterator EMapConstItr;
			ElemMap _map;

		public: // TokenTree public methods/iterator
			
			class iterator { // A simple iterator for walking the tree from beginning to end 
				class BranchItr { // stopping at the points where there is a value.
					EMapConstItr _cur; // Note collisions are not fully iterated.
					EMapConstItr _end;
				public:
					~BranchItr() {};
					BranchItr() {};
					BranchItr(const ElemMap &map): _cur(map.begin()), _end(map.end()) {};
					BranchItr(const BranchItr &rhs): _cur(rhs._cur), _end(rhs._end) {};
					BranchItr &operator++() { ++_cur; return *this; };
					const Element *operator*() const { return &_cur->second; };
					bool atEnd()     const { return _cur == _end; };
				};
				typedef std::vector<BranchItr> ItrStack;
				typedef typename ItrStack::const_iterator IStackConstItr;
				ItrStack _itrStack;

				bool _findFirst(const MyTreeType &tree) {
					if (tree._map.empty()) return false;
					_itrStack.push_back(BranchItr(tree._map));
					while (!_itrStack.back().atEnd()) {
						const Element *elem = *_itrStack.back();
						if (elem->value()) return true;
						if (elem->tree() && 
							_findFirst(*elem->tree())) return true;
						++_itrStack.back();
					}
					_itrStack.pop_back();
					return false;
				};

			public:
				~iterator() {};
				iterator() {};
				iterator(iterator const &rhs): _itrStack(rhs._itrStack) {};
				iterator(const MyTreeType &tree) { _findFirst(tree); };
				iterator &operator=(iterator const &rhs) {
					if (this != &rhs) { _itrStack = rhs._itrStack; }
					return *this;
				}
				T *operator*() const {
					if (_itrStack.empty()) return 0;
					return (*_itrStack.back())->value();
				}
				std::string path() const {
					if (_itrStack.empty()) return "";
					std::string p;
					for(IStackConstItr itr(_itrStack.begin()); itr != _itrStack.end(); ++itr) {
						if (!p.empty()) p += '.';
						p += (*(*itr))->token()->getPrintable(true);
					}
					return p;
				}
				bool hasDups() const {
					if (_itrStack.empty()) return false;
					for(IStackConstItr itr(_itrStack.begin()); itr != _itrStack.end(); ++itr)
						if ((*(*itr))->hasDups()) return true;
					return false;
				}
				iterator &operator++() {
					while (!_itrStack.empty()) {
						const Element *elem = *_itrStack.back();
						if (elem->tree() && 
							_findFirst(*elem->tree())) break;
						++_itrStack.back();
						while (_itrStack.back().atEnd()) {
							_itrStack.pop_back();
							if (_itrStack.empty()) return *this; 
							++_itrStack.back();
						}
						if ((*_itrStack.back())->value()) break;
					}
					return *this;
				};
				bool atEnd() const { return _itrStack.empty(); }; // No stack indicates atEnd;
			};

		    iterator begin() const {
				return iterator(*this);
			}

			bool any() const {
				for(EMapConstItr itr(_map.begin()); itr!=_map.end(); ++itr)
					if (itr->second.any()) return true;
				return false;
			}
			bool empty() const {
				return !any();
			}
			unsigned int size() const {
				unsigned int cnt = 0;
				for(EMapConstItr itr(_map.begin()); itr!=_map.end(); ++itr)
					cnt += itr->second.size();
				return cnt;
			}

			void list(std::vector<std::string> &lst, 
					  bool flagCollisions = true, bool listInternalNodes = false) const {
				lst.clear();
				int flgs = ((flagCollisions?4:0) | (listInternalNodes?2:0));
				for(EMapConstItr itr(_map.begin()); itr!=_map.end(); ++itr)
					itr->second.list(lst,flgs,"");
			}
			void list(std::vector<std::string> &lst, int flgs, const std::string &path) const { 
				for(EMapConstItr itr(_map.begin()); itr!=_map.end(); ++itr)
					itr->second.list(lst,flgs,path);
			}

			const MyTreeType *subTree(Token t) const {
				const MyTreeType *tree(this);
				for(; (tree && !t.atEnd()); t.next()) {
					EMapConstItr itr(tree->_map.find(t.key())); 
					if (itr == tree->_map.end()) return 0;
					const Element *elem = itr->second.find(t);
					if (!elem) return 0;
					tree = elem->tree();
				}
				return tree;
			};

			T *find(Token t) const {
				for(const ElemMap *map(&_map); !t.atEnd(); t.next()) {
					EMapConstItr itr(map->find(t.key())); 
					if (itr == map->end()) return 0;
					const Element *elem = itr->second.find(t);
					if (!elem) return 0;
					if (t.more()) {
						MyTreeType *tree = elem->tree();
						if (!tree) return 0;
						map = &tree->_map;
					}
					else 		// At leaf token, return value.
						return elem->value();
				}
				return 0;
			};

			// Used to see if a token is unique, with a check for collisions.
			//  Normal find does not check for collisions unless already inserted.
			//  Returns full match token if it exists.
			T *findUnique(Token t) const {
				for(const ElemMap *map(&_map); !t.atEnd(); t.next()) {
					EMapConstItr itr(map->find(t.key())); 
					if (itr == map->end()) return 0; // Undefined is unique
					const Element *elem = itr->second.find(t);
					if (!elem) return 0; // Undefined is unique
					if (t.more()) {
						MyTreeType *tree = elem->tree();
						if (!tree) return 0; // Undefined is unique
						map = &tree->_map;
					}
					else {		// At leaf token.
						if (!elem->token()->isMatch(t)) return 0; // Non matching element, is unique.
						return elem->value(); // No value at end, is unique.
					}
				}
				return 0; // Undefined is unique
			};

			bool route(Token t, T *&val, Token &rem) const {
				const Element *elem(0);
				Token prev(t);
				for(const ElemMap *map(&_map); !t.atEnd(); t.next()) {
					EMapConstItr itr(map->find(t.key())); 
					if (itr == map->end()) break;
					elem = itr->second.find(t);
					if (!elem) break;
					if (t.more()) {
						MyTreeType *tree = elem->tree();
						if (!tree) break;
						map = &tree->_map;
					}
					prev = t;
				}
				if (elem) {
					rem = t;
					val = elem->value();
					return true;
				}
				rem = prev;
				val = 0;
				return false;
			};
			
			const KeyToken &insert(Token t, T *val) {
				for(ElemMap *map(&_map); !t.atEnd(); t.next()) {
					Element *elem(&(*map)[t.key()]);
					if (!elem->token()) elem->setToken(KeyToken::get(t,true));
					else elem = elem->getElem(t); // Existing token, check for collision.
					if (t.more()) {
						MyTreeType *tree = elem->tree();
						if (!tree) elem->setTree(tree = new MyTreeType);
						map = &tree->_map;
					}
					else {		// At leaf token, insert given value.
						elem->setValue(val);
						return *elem->token();
					}
				}
				return KeyToken::get("",true);	// Empty token given, return null KeyToken.
			};

			MyTreeType &createTree(Token t) {
				MyTreeType *tree(this);
				for(; !t.atEnd(); t.next()) {
					Element *elem(&tree->_map[t.key()]);
					if (!elem->token()) elem->setToken(KeyToken::get(t,true));
					else elem = elem->getElem(t); // Existing token, check for collision.
					tree = elem->tree();
					if (!tree) elem->setTree(tree = new MyTreeType);
				}
				return *tree;
			};

			void clear() {
				_map.clear();
			};

			TokenTree() {};
			virtual ~TokenTree() {
			};

		private: // Disallow copies of any kind.
			TokenTree(const TokenTree&);
			TokenTree &operator=(const TokenTree&);
		};
	}
}

