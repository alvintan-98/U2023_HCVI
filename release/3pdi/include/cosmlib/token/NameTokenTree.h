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

#include "NameToken.h"
#include <map>
#include <iostream>

namespace LTXC
{
	namespace Cosmos {

		//--------------------------------------------------------------------------
		//--------------------------------------------------------------------------
		// NameTokenTree a templated map-type object using the NameToken as the index mechanism.
		//------------------------------------------------------------------------
		template<typename T> class NameTokenTree {
			typedef NameTokenTree<T> MyTreeType;

			class Element {
				typedef std::map<std::string, Element> CollMap;
				typedef typename CollMap::const_iterator CMapConstItr;

				const KeyNameToken *_token;
				T                  *_value;
				CollMap            *_cmap;

			public:
				Element(): _token(0), _value(0), _cmap(0) {}
				Element(const Element &rhs): _token(rhs._token), _value(rhs._value), _cmap(rhs._cmap) {
				}
				Element &operator=(const Element &rhs) {
					if (this != &rhs) {
						_token = rhs._token;
						_value = rhs._value;
						_cmap  = rhs._cmap;
					}
					return *this;
				}
				~Element() { 
					delete _cmap;
				}
				void clean() {
					delete _cmap;
					_cmap = 0;
				}
				bool any() const {
					if (_value) return true;
					return false;
				}
				unsigned int size() const {
					unsigned int cnt = (_value)?1:0;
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
					path += _token->str();
					if (_value || (flgs & 2)) lst.push_back(path);
				}
				void setValue(T *v) { _value = v; }
				const KeyNameToken *token() const { return _token; }
				T                  *value() const { return _value; }

				const Element *find(const NameToken &t) const { 
					if (!_cmap) return this;
					// Token collision exists, find string match or fall out and return 0.
					std::string tName;
					t.extract(tName);
					if (token()->isMatch(tName)) return this;
					CMapConstItr itr(_cmap->find(tName));
					if (itr == _cmap->end()) return 0;
					return &itr->second;
				}

				// Check for collision, make new element if needed.
				Element *getElem(const NameToken &t) { 
					std::string tName;
					t.extract(tName);
					if (token()->isMatch(tName)) return this; // No collision.
					// Collision exists, insert new collision Element.
					if (!_cmap) _cmap = new CollMap;
					Element &n((*_cmap)[tName]);
					if (!n._token) n.setToken(KeyNameToken::get(t,true));
					return &n;
				}

				void setToken(const KeyNameToken &t) {
					_token = &t;
				}
			};
			typedef std::map<NameToken::KeyType, Element> ElemMap;
			typedef typename ElemMap::const_iterator EMapConstItr;
			ElemMap _map;

		public: // NameTokenTree public methods/iterator
			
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

			T *find(const NameToken &t) const {
				if (t.key()) {
					EMapConstItr itr(_map.find(t.key())); 
					if (itr == _map.end()) return 0;
					const Element *elem = itr->second.find(t);
					if (elem) return elem->value();
				}
				return 0;
			};

			// Used to see if a token is unique, with a check for collisions.
			//  Normal find does not check for collisions unless already inserted.
			//  Returns full match token if it exists.
			T *findUnique(const NameToken &t) const {
				if (t.key()) {
					EMapConstItr itr(_map.find(t.key())); 
					if (itr == _map.end()) return 0; // Undefined is unique
					const Element *elem = itr->second.find(t);
					if (!elem) return 0; // Undefined is unique
					if (!elem->token()->isMatch(t)) return 0; // Non matching element, is unique.
					return elem->value(); // No value at end, is unique.
				}
				return 0; // Undefined is unique
			};

			const KeyNameToken &insert(const NameToken &t, T *val) {
				if (t.key()) {
					Element *elem(&_map[t.key()]);
					if (!elem->token()) elem->setToken(KeyNameToken::get(t,true));
					else elem = elem->getElem(t); // Existing token, check for collision.
					elem->setValue(val);
					return *elem->token();
				}
				return KeyNameToken::get("",true);	// Empty token given, return null KeyNameToken.
			};

			void clear() {
				_map.clear();
			};

			NameTokenTree() {};
			virtual ~NameTokenTree() {
			};

		private: // Disallow copies of any kind.
			NameTokenTree(const NameTokenTree&);
			NameTokenTree &operator=(const NameTokenTree&);
		};
	}
}

