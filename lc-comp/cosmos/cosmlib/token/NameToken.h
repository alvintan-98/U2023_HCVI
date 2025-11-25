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

/*! @file
 NOTE:: See Token.h for full documentation.  
  NameToken is a case sensitive version of a token using a 
   fixed 6bit character coding scheme like Token.  It processes
   the whole given string, identifying the location of the first '.'

   Several variants ot token exist:
    NameToken      = after instanciation contains the code of the whole string.
    OwnerNameToken = makes copy of string for persistent storage.
    KeyNameToken   = Puts token into a singleton name-list. 
                      Token string refers to const-static name-list string.

  Main operators: 
    hasDot() indicates the string has an inbedded dot.
    getSub() returns a NameToken referencing the subString at the next Dot location.
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <string>
#include <vector>

namespace LTXC
{
	namespace Cosmos {

		class NameToken {
		public:
			friend std::ostream &operator<<(std::ostream&, const NameToken&);
			typedef unsigned long long KeyType;

			// Universal empty Token, allowing others to re-use rather than instanciate there own copies.
			//  ** IS USABLE FOR defaulting method parameters where wanted.
			static const NameToken &emptyToken();

			NameToken(): _key(0), _head(0), _dot(0), _length(0), _index(-1), _wide(0) {
			};
			NameToken(const char *b): _key(0), _head(b), 
				_dot(0), _length(0), _index(-1), _wide(0) {
				if (b) _setupC(b,0);
			};
			NameToken(const wchar_t *b): _key(0), _head((const char *)b), 
				_dot(0), _length(0), _index(-1), _wide(1) {
				if (b) _setupW(b,0);
			};
			NameToken(const NameToken &rhs):
				_key(rhs._key), _head(rhs._head), _dot(rhs._dot), 
				_length(rhs._length), _index(rhs._index), _wide(rhs._wide) {
			};
			NameToken &operator=(const NameToken &rhs) {
				if (&rhs != this) {
					_key   =rhs._key;
					_head  =rhs._head;
					_dot   =rhs._dot;
					_index =rhs._index;
					_length=rhs._length;
					_wide  =rhs._wide;
				}
				return *this;
			};
			virtual ~NameToken() { 
			};
			
			NameToken dotToken() const { 
				if (!_dot) return NameToken();
				if (_wide) return NameToken(&((const wchar_t *)_head)[_dot]);
				return NameToken(&_head[_dot]);
			}
			NameToken indexToken() const { 
				if (_index<0) return NameToken();
				if (_wide) {
					NameToken tToken(1, (const wchar_t*)_head);
					tToken._setupW((const wchar_t*)_head, 1);
					return tToken;
				}
				else {
					NameToken tToken(1, _head);
					tToken._setupC(_head, 1);
					return tToken;
				}
			}

			bool operator< (const NameToken &rhs) const { return _key <  rhs._key; }
			bool operator> (const NameToken &rhs) const { return _key >  rhs._key; }
			bool operator==(const NameToken &rhs) const { return _key == rhs._key; }
			bool operator>=(const NameToken &rhs) const { return _key >= rhs._key; }
			bool operator<=(const NameToken &rhs) const { return _key <= rhs._key; }
			bool operator!=(const NameToken &rhs) const { return _key != rhs._key; }
			
			int  length() const { return _length;      }
			bool hasDot() const { return _dot != 0;    }
			bool isWide() const { return _wide;        }
			bool empty()  const { return _length == 0; }
			KeyType key() const { return _key; }
			const void *orig() const { return _head; }
			bool hasIndex() const { return _index >= 0;    }
			short   index() const { return _index; }
			
			// Return copy of self in original case, in user supplied string.
			// Only the current Referenced token is returned.
			std::wstring &extract(std::wstring &) const;
			std::string  &extract(std::string &) const;
			std::string str() const;

		protected:
			// Altered instanciation for subclasses needing to do there own
			//  setup, but still having the fast (non-duplicating) instanciation.
			NameToken(bool /*skip*/, const char *b): _key(0), 
				_head(b), _dot(0), _length(0), _index(-1), _wide(0) {};
			NameToken(bool /*skip*/, const wchar_t *b): _key(0), 
				_head((const char *)b), _dot(0), _length(0), _index(-1), _wide(1) {};

			KeyType     _key;
			const char *_head;	// Head of original string.
			short       _dot;	// Position of first '.' in string.
			short       _length;
			short       _index;	// Name includes an Index.
			bool        _wide;

			void _setupC(const char *b, bool iToken);
			void _setupW(const wchar_t *b, bool iToken);
		};

		//--------------------------------------------------------------------------
		//--------------------------------------------------------------------------
		// OwnerNameToken, a      token that makes a owned copy of the input string.  
		//  The copy is made in 8-bit format.
		//--------------------------------------------------------------------------
		class OwnerNameToken : public NameToken {
		protected:
			std::string _str;
		public:
			OwnerNameToken() {
			};
			OwnerNameToken(const NameToken &rhs): NameToken(rhs) {
				extract(_str);	// Extract to storage space in 8-bit mode.
				_head = _str.c_str();
				_wide = 0;	// Reset to 8-bit mode.
			};
			OwnerNameToken &operator=(const NameToken &rhs) {
				if (&rhs != this) {
					extract(_str);	// Extract to storage space in 8-bit mode.
					_head = _str.c_str();
					_wide = 0;	// Reset to 8-bit mode.
				}
				return *this;
			};
			virtual ~OwnerNameToken() { 
			};
		private: // Disallow copies of any kind.
			OwnerNameToken (const OwnerNameToken&);
			OwnerNameToken &operator=(const OwnerNameToken&);
		};

		//--------------------------------------------------------------------------
		//--------------------------------------------------------------------------
		// KeyNameToken, a specialized token for a general purpose Map/Comparison Key.
		//  o Values are save in a global name-space table, where the token then
		//      references this string as it's string.
		//  o The contained token is truncated to an Ansii string in original case,
		//--------------------------------------------------------------------------
		class KeyNameToken : public NameToken {

			// Only getKeyToken can create tokens.
			KeyNameToken(const NameToken &t, const std::string&);
			~KeyNameToken() {
			};

			const std::string &_myName;
			bool _isUnique;

		public:
			typedef std::vector<const KeyNameToken*> KeyList;

			static const KeyNameToken &get(const NameToken &, bool noCollisionMsg);
			static std::string getName(NameToken::KeyType);

			const std::string &getName() const { return _myName; }

			// Used when collisions exist.
			bool isMatch(const std::string &rhs) const;
			bool isMatch(const NameToken &rhs) const;

			bool isUnique() const { return _isUnique; }
			const KeyList getCollisionList() const;

			//-------------------------------------------------------------------
			class Index { // Simple wrapper to allow efficent usage as a std::map index.
				const NameToken *_token; // Forces KeyToken to be created for Map elements.
			protected:
				Index(const NameToken &t): _token(&t) {}
			public:
				virtual ~Index() {};
				Index();
				Index(const Index &rhs): _token(rhs._token) {}
				Index(const KeyNameToken &k): _token(&k) {}
				Index &operator=(const Index &rhs) {
					if (this != &rhs) _token = rhs._token;
					return *this;
				}
				const NameToken &get() const { return *_token; }
				bool operator<(const Index rhs) const { return get() < rhs.get(); }
			};
			class SearchIndex : public Index { // Index extension for token search usage.
			public:				// Only valid in stack context usage with the given token.
				~SearchIndex() {}
				SearchIndex(const NameToken &t): Index(t) {}
				SearchIndex(const SearchIndex &rhs): Index(rhs) {}
			private: // Disallow copies
				SearchIndex &operator=(const SearchIndex&);
			};

			//-------------------------------------------------------------------
			// Token space must be initialized before usage.  Done by Dll loader.
			static void initialize();
			// Called at process shutdown time, by Dll loader. Outputs debug info
			//  on token usage if debug mode was enabled at initialize time.
			static void shutdown();

		private: // ---- Disallow copies of any kind. ----
			KeyNameToken(const KeyNameToken &rhs);
			KeyNameToken &operator=(const KeyNameToken &rhs);
		};
	}
}

