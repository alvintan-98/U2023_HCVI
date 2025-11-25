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
		// TokenTable a templated vector-type object using the Token as the index mechanism.
		//------------------------------------------------------------------------
		template<typename T> class TokenTable {

			class Element {
				typedef std::vector<Element> ElemTbl;
				typedef typename ElemTbl::const_iterator ETblConstItr;
				typedef typename ElemTbl::iterator ETblItr;
				typedef std::map<std::string, Element, KeyToken::caseLessStrComp> CollMap;
				typedef typename CollMap::const_iterator CMapConstItr;
				typedef typename CollMap::iterator CMapItr;

				Token::KeyType  _key;
				const KeyToken *_token;
				T              *_value;
				ElemTbl        *_tbl;
				CollMap        *_cmap; // Collision list of Elements

			public:
				Element(): _key(0), _token(0), _value(0), _tbl(0), _cmap(0) {}
				Element(const KeyToken &t): _key(t.key()), _token(&t), _value(0), _tbl(0), _cmap(0) {}
				Element(const Element &rhs): _key(rhs._key), _token(rhs._token), 
					_value(rhs._value), _tbl(rhs._tbl), _cmap(rhs._cmap) {
				}
				Element &operator=(const Element &rhs) {
					if (this != &rhs) {
						_key   = rhs._key;
						_token = rhs._token;
						_value = rhs._value;
						_tbl   = rhs._tbl;
						_cmap  = rhs._cmap;
					}
					return *this;
				}
				~Element() { 
				}
				void clean() {
					if (_tbl) {
						for(ETblItr itr(_tbl->begin()); (itr != _tbl->end()); ++itr)
							itr->clean();
						delete _tbl;
						_tbl = 0;
					}
					if (_cmap) {
						for(CMapItr itr(_cmap->begin()); (itr != _cmap->end()); ++itr)
							itr->second.clean();
						delete _cmap;
						_cmap = 0;
					}
				}
				bool any() const {
					if (_token) return true;
					if (_tbl)
						for(ETblConstItr itr(_tbl->begin()); (itr != _tbl->end()); ++itr)
							if (itr->any()) return true;
					return false;
				}
				unsigned int size() const {
					unsigned int cnt = (_token&&_value)?1:0;
					if (_tbl)
						for(ETblConstItr itr(_tbl->begin()); (itr != _tbl->end()); ++itr)
							cnt += itr->size();
					if (_cmap)
						for(CMapConstItr itr(_cmap->begin()); (itr != _cmap->end()); ++itr)
							cnt += itr->second.size();
					return cnt;
				}
				void list(std::string path, std::vector<std::string> &list, int flgs) const {
					if (_cmap) {
						if (flgs & 4) path = "collision: " + path;
						for(CMapConstItr itr(_cmap->begin()); (itr != _cmap->end()); ++itr)
							itr->second.list(path,list,flgs);
					}
					if (_token) {
						if (flgs & 1) path += '.';
						flgs |= 1;
						path += _token->getPrintable(true);
						if (_value || (flgs & 2)) list.push_back(path);
					}
					if (_tbl)
						for(ETblConstItr itr(_tbl->begin()); (itr != _tbl->end()); ++itr)
							itr->list(path,list,flgs);
				}
				void setValue(T *v) { _value = v; }
				const KeyToken &token() const { return *_token; }
				T              *value() const { return _value; }
				Token::KeyType    key() const { return _key; }

				Element *getElem(const Token &t) { 
					if(!_tbl) _tbl = new ElemTbl;
					ElemTbl &tbl = *_tbl;
					int max = tbl.size()-1;
					if (max < 0) return _insert(t,0);
					int min = 0;
					Element *e(&tbl[0]);
					if (t.key() == e->key()) return e->_get(t);
					if (t.key() <  e->key()) return _insert(t,0);
					e = &tbl[max];
					if (t.key() == e->key()) return e->_get(t);
					if (t.key() >  e->key()) return _insert(t,max+1);
					while (1) {
						int idx = (min + max)/2;
						if (idx == min) return _insert(t,max);
						e = &tbl[idx];
						if (t.key() == e->key()) return e->_get(t);
						if (t.key() <  e->key()) max = idx;
						else                     min = idx;
					}
				}

				const Element *findElem(const Token &t) const { 
					if (!_tbl) return 0;
					const ElemTbl &tbl = *_tbl;
					int max = tbl.size();
					int min = 0;
					while (min < max) {
						int idx = (min + max)/2;
						const Element *e(&tbl[idx]);
						if (t.key() == e->key()) return e->_find(t);
						if (t.key() <  e->key()) max = idx;
						else                     min = idx+1;
					}
					return 0;
				}

			private:
				Element *_insert(const Token &t, int idx) {
					// New Element needed, create and insert it.
					ETblItr itr(_tbl->begin()+idx);
					return &(*_tbl->insert(itr, Element(KeyToken::get(t,true))));
				}

				// Token collision handling is private to the Element.
				Element *_get(const Token &t) { 
					std::string tName;
					t.lowerName(tName);
					if (token().isMatch(tName)) return this; // No collision.
					// Collision exists, insert new collision Element.
					if (!_cmap) _cmap = new CollMap;
					Element &n((*_cmap)[tName]);
					if (!n._token) n._setToken(KeyToken::get(t,true));
					return &n;
				}

				const Element *_find(const Token &t) const { 
					if (!_cmap) return this;
					// Token collision exists, find string match or fall out and return 0.
					std::string tName;
					t.lowerName(tName);
					if (token().isMatch(tName)) return this;
					CMapConstItr itr(_cmap->find(tName));
					if (itr != _cmap->end()) return &itr->second;
					return 0;
				}

				void _setToken(const KeyToken &t) {
					_key   = t.key();
					_token = &t;
				}
			};
			Element _root;

		public: // TokenTree public methods/iterator
			
			bool empty() const {
				return !_root.any(); 
			}
			unsigned int size() const {
				return _root.size(); 
			}

			void list(std::vector<std::string> &list, 
					  bool flagCollisions = true, bool listInternalNodes = false) const {
				list.clear();
				int flgs = ((flagCollisions?4:0) | (listInternalNodes?2:0));
				_root.list("",list,flgs);
			}

			T *find(Token t) const {
				const Element *n(&_root);
				for(; !t.atEnd(); t.next()) 
					if ((n = n->findElem(t)) == 0) return 0;
				return n->value();
			};

			// Used to see if a token is unique, with a check for collisions.
			//  Normal find does not check for collisions unless already inserted.
			//  Returns full match token if it exists.
			T *findUnique(Token t) const {
				const Element *n(&_root);
				for(; !t.atEnd(); t.next()) {
					n = n->findElem(t);
					if (!n) return 0; // undefined is unique.
					if (!n->token().isMatch(t)) return 0; // Non matching element, is unique.
				}
				return n->value(); // No value at end, is unique.
			};

			bool route(Token t, T *&val, Token &rem) const {
				Token prev(t);
				const Element *n(&_root);
				for(; !t.atEnd(); t.next()) {
					if ((n = n->findElem(t)) == 0) break;
					prev = t;
				}
				if (n) {
					rem = t;
					val = n->value();
					return true;
				}
				rem = prev;
				val = 0;
				return false;
			};
			
			const KeyToken &insert(Token t, T *val) {
				Element *n(&_root);
				for(; !t.atEnd(); t.next()) 
					n = n->getElem(t);
				n->setValue(val);
				return n->token();
			};

			void clear() {
				_root.clean();
			};

			TokenTable() {};
			virtual ~TokenTable() {
				clear();
			};

		private: // Disallow copies of any kind.
			TokenTable(const TokenTable&);
			TokenTable &operator=(const TokenTable&);
		};
	}
}

