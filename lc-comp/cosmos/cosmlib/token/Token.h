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
--------------------------------------------------------------------------
 Token is a stack space object, which will take a char* / wchar* string 
 of the form "token1.token2.token3. xxxx".  It provides an efficient 
 interface for parsing and comparing without memory copying of the 
 given string. 

  Several variants ot token exist:
    Token     = after instanciation references the First token in the supplied string.
    LeafToken = after instanciation references the Last  token in the supplied string.
    TokenParser    = Provides general parsing with user defined separators.
                      Ignores WS in token string.
   **** These assume the (w)char* string they are referencing, is operating
        in the same context as Token for life expectancy.  It is up to 
        the user to assure this is true.

    OwnerToken     = makes copy of string for persistent storage.
    OwnerLeafToken = makes copy of string for persistent storage.
    KeyToken       = Puts token into a singleton name-list. 
                      Token string refers to const-static name-list string.

 Main operators: 
    next() moves to the next token in the string.
    more() indicates there are more tokens to parse.
   atEnd() indicates the end has been reach, the token
             key is invalid in this condition.
    Head() returns a Token referencing the first token in the original string.

  The Token produces a 64bit key-code from the given token.  The code 
  is optimized for case-less Ascii tokens.  Each character in the supplied
  token is converted to a 5bit-value, shifted and anded with the prior 
  character values.  Using the defined method guarentees unique key''s for
  alpha character tokens up to 12 characters long (12*5 = 60), strings
  longer than this will probably remain unique as the encoding scheme
  uses prime number encoding which assures strings less than 64 characters
  (320/5=64) do not start repeating bit alignment.

  ** Strings with alpha and digits mixed may not have the same uniqueness.
  
  The 5bit coding supports 31 unique values, for characters "a-z01234"
  The coding for digits 5,6,7,8,9 overlap the least-frequently used alpha
  characters.  Digit 4 overlaps all non-alpha/numeric characters.
  A frequency table is used to determine the actual character coding.
  The default frequency table can be over-ridden using:
     set COSMOS_Token_CharFreq=fileName
     the expected file format = #,#,...,#; with 26 values for chars a-z.
  Changing the frequency table will affect the code for the alpha characters
  and which characters share code assignment with digits 5,6,7,8,9.
  Code 0 is reserved for no-character, as if assigned to a true character
  will cause the encription to fail the uniqueness test for a token made of
  the most common repeating character.
    
--------------------------------------------------------------------------
 Debug control flags, controlled by getenv("COSMOS_TokenDebug"), which
  is a fileName to log debug info to.  
  If not defined, or COSMOS_TokenDebug=0, debugLogging is disabled.
  If COSMOS_TokenDebug=#, debugLogging is to std::cout.
  If COSMOS_TokenDebug="fileName", debugLogging is to file.
  If Debug is enabled, all tokens are put in the key/name Map table for recording.
 Debug info at startup is the freq / code table values.
 Most Debug info comes at shutdown time, and will only be visible if the 
  logging it to a file.  This includes the token nameMap and frequency usage.
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <string>
#include <vector>
#include <set>

namespace LTXC
{
	namespace Cosmos {

		class Token {
		public:
			friend std::ostream &operator<<(std::ostream &, const Token &);
			typedef unsigned long long KeyType;

			// Universal empty Token, allowing others to re-use rather than instanciate there own copies.
			//  ** IS USABLE FOR defaulting method parameters where wanted.
			static const Token &emptyToken();

			Token(): _key(0), _head(0), _begin(0), _length(0), _more(0), _wide(0) {
			};
			Token(const char *b): _key(0), _head(b), 
				_begin(0), _length(0), _more(0), _wide(0) {
				if (b) _setupC(b);
			};
			Token(const wchar_t *b): _key(0), _head((const char *)b), 
				_begin(0), _length(0), _more(0), _wide(1) {
				if (b) _setupW(b);
			};
			Token(const Token &rhs):
				_key(rhs._key), _head(rhs._head), _begin(rhs._begin), 
				_length(rhs._length), _more(rhs._more), _wide(rhs._wide) {
			};
			Token &operator=(const Token &rhs) {
				if (&rhs != this) {
					_key   =rhs._key;
					_head  =rhs._head;
					_begin =rhs._begin;
					_length=rhs._length;
					_more  =rhs._more;
					_wide  =rhs._wide;
				}
				return *this;
			};
			virtual ~Token() { 
			};
			
			Token head() const { 
				if (_head == _begin) return Token(*this);
				if (_wide) return Token((const wchar_t *) _head);
				return Token(_head);
			}

			bool operator< (const Token &rhs) const { return _key <  rhs._key; }
			bool operator> (const Token &rhs) const { return _key >  rhs._key; }
			bool operator==(const Token &rhs) const { return _key == rhs._key; }
			bool operator>=(const Token &rhs) const { return _key >= rhs._key; }
			bool operator<=(const Token &rhs) const { return _key <= rhs._key; }
			bool operator!=(const Token &rhs) const { return _key != rhs._key; }
			
			int  length() const { return _length;      }
			int  offset() const { return (int)((_begin - _head)/(_wide?2:1)); }
			bool more()   const { return _more;        }
			bool isWide() const { return _wide;        }
			bool atEnd()  const { return _length == 0; }
			virtual bool empty()  const { return _length == 0; }
			KeyType key() const { return _key; }
			const void *orig() const { return _head; }
			
			virtual void next() {	// Move to next token in given char string.
				if     (!_more) _length = 0, _key=0;
				else if (_wide) _setupW(&((const wchar_t*)_begin)[_length+1]);
				else            _setupC(&_begin[_length+1]);
			}

			// Return c-str pointer to remaining token.
			//  Intended to be quick reference to access _begin but
			//   with safety to never return a null / bad pointer.
			//  For wide-strings, _cStr is used to create a copy of the current 
			//   wchar version of the _begin string.
			const char *c_str() const;
			
			// Return copy of self in original case, in user supplied string.
			// Only the current Referenced token is returned.
			std::wstring &extractName(std::wstring &) const;
			std::string  &extractName(std::string &) const;
			std::string  &lowerName  (std::string &) const;	// Return copy of self lower-cased string.

			// Return the multi-token string, remaining or full list.
			std::string  &extractRemaining(std::string &) const;
			std::string  &extractFull(std::string &) const;

			// Stream versions to stop copy operations.
			std::ostream &extractName(std::ostream &) const;
			std::ostream &extractRemaining(std::ostream&) const;
			std::ostream &extractFull(std::ostream&) const;

			// Return the token as a printable string, for usage in error messages.
			//  If currTokenOnly == True,  output=  dcl
			//  If bracketCurr   == True,  output=  levels. [ dcl ] .vih
			//  else                    ,  output=  levels.dcl.vih
			std::string str(bool currTokenOnly = false, bool bracketCurr = false) const;
			std::string getPrintable(bool currTokenOnly = false) const {
				return str(currTokenOnly, true); }

		protected:
			// Altered instanciation for subclasses needing to do there own
			//  setup, but still having the fast (non-duplicating) instanciation.
			Token(bool /*skip*/, const char *b): _key(0), _head(b), 
				_begin(0), _length(0), _more(0), _wide(0) { };
			Token(bool /*skip*/, const wchar_t *b): _key(0), _head((const char *)b), 
				_begin(0), _length(0), _more(0), _wide(1) { };

			KeyType     _key;
			const char *_head;	 // Head of original string.
			const char *_begin;  // Cur possition in string, resets to 0 at end.
			short       _length;
			bool        _more;
			bool        _wide;

			mutable std::string _cStr; // Used if wide-string and c_str() interface used.

			void _setupC(const char *b);
			void _setupW(const wchar_t *b);
		};

		//--------------------------------------------------------------------------
		//--------------------------------------------------------------------------
		// LeafToken, a specialized token for registration / runtime usage.
		//  o Route strings are defined as static const LeafTokens("mypath.level2.leafToken");
		//     the leafToken will instanciate itself pointing to the last token in the 
		//     supplied string.
		//  o The LeafToken can be used in token comparison of the routed Token at runtime.
		//  o The LeafToken.head() is used for registration of the capability / node.
		//
		// **** LeafToken assumes the (w)char* string it is referencing is operating
		//      in the same context as LeafToken for life expectancy.  It is up to 
		//      the user to assure this is true.
		//
		//--------------------------------------------------------------------------
		class LeafToken : public Token {
		public:
			LeafToken() {
			};
			LeafToken(const char *b): Token(b) {
				while (_more) next();
			};
			LeafToken(const wchar_t *b): Token(b) {
				while (_more) next();
			};
			LeafToken(const Token &rhs): Token(rhs) {
				while (_more) next();
			};
			LeafToken (const LeafToken &rhs): Token(rhs) {
				// Nothin extra to do.
			}
			LeafToken &operator=(const Token &rhs) {
				if (&rhs != this) {
					*((Token*)this) = rhs;
					while (_more) next();
				}
				return *this;
			};
			LeafToken &operator=(const LeafToken &rhs) {
				if (&rhs != this) *((Token*)this) = rhs;
				return *this;
			}
			virtual ~LeafToken() { 
			};
		};

		//--------------------------------------------------------------------------
		//--------------------------------------------------------------------------
		// OwnerToken,     a      token that makes a owned copy of the input string.  
		// OwnerLeafToken, a leaf-token that makes a owned copy of the input string.  
		//  The copy is made in 8-bit format.
		//--------------------------------------------------------------------------
		class OwnerToken : public Token {
		protected:
			std::string _str;
		public:
			OwnerToken() {
			};
			OwnerToken(const Token &rhs): Token(rhs) {
				extractFull(_str);	// Extract to storage space in 8-bit mode.
				_head  =  _str.c_str();
				_begin = &_str.c_str()[rhs.offset()];
				_wide  = 0;	// Reset to 8-bit mode.
			};
			OwnerToken &operator=(const Token &rhs) {
				if (&rhs != this) {
					(Token&)*this=rhs;
					extractFull(_str); // Extract to storage space in 8-bit mode.
					_head  =  _str.c_str();
					_begin = &_str.c_str()[rhs.offset()];
					_wide  = 0;	// Reset to 8-bit mode.
				}
				return *this;
			};
			OwnerToken(const OwnerToken &rhs): Token(rhs), _str(rhs._str) {
				_head  =  _str.c_str();	// Point to our string space.
				_begin = &_str.c_str()[offset()];
			};
			OwnerToken &operator=(const OwnerToken &rhs) {
				if (&rhs != this) {
					(Token&)*this=rhs;
					_str   = rhs._str;
					_head  =  _str.c_str();
					_begin = &_str.c_str()[offset()];
				}
				return *this;
			};
			virtual ~OwnerToken() { 
			};
		};
		//--------------------------------------------------------------------------
		class OwnerLeafToken : public LeafToken {
		protected:
			std::string _str;
		public:
			OwnerLeafToken() {
			};
			OwnerLeafToken(const Token &rhs): LeafToken(rhs) {
				extractFull(_str);	// Extract to storage space in 8-bit mode.
				_begin = &_str.c_str()[offset()]; // Must do first.
				_head  =  _str.c_str();
				_wide  = 0;	// Reset to 8-bit mode.
			};
			OwnerLeafToken &operator=(const Token &rhs) {
				if (&rhs != this) {
					extractFull(_str);	// Extract to storage space in 8-bit mode.
					_begin = &_str.c_str()[offset()]; // Must do first.
					_head  =  _str.c_str();
					_wide  = 0;	// Reset to 8-bit mode.
				}
				return *this;
			};
			OwnerLeafToken(const OwnerLeafToken &rhs): LeafToken(rhs), _str(rhs._str) {
				_begin = &_str.c_str()[offset()];
				_head  =  _str.c_str();
			};
			OwnerLeafToken &operator=(const OwnerLeafToken &rhs) {
				if (&rhs != this) {
					(LeafToken&)*this=rhs;
					_str   = rhs._str;
					_begin = &_str.c_str()[offset()];
					_head  =  _str.c_str();
				}
				return *this;
			};
			virtual ~OwnerLeafToken() { 
			};
		};

		//--------------------------------------------------------------------------
		//--------------------------------------------------------------------------
		// KeyToken, a specialized token for a general purpose Map/Comparison Key.
		//  o Values are save in a global name-space table, where the token then
		//      references this string as it's string.
		//  o Token is truncated to single element, IE. more() == false
		//  o The contained token is truncated to an Ansii string in original case,
		//      however the key is computed as caseless.
		//--------------------------------------------------------------------------
		class KeyToken : public Token {

			// Only getKeyToken can create tokens.
			KeyToken(const Token &t, const std::string &);
			~KeyToken() {
			};

			const std::string &_myName;
			bool _isUnique;

		public:
			typedef std::vector<const KeyToken*> KeyList;

			static const KeyToken &get(const Token &, bool noCollisionMsg);

			const std::string &getName() const { return _myName; }

			// Used when collisions exist.
			bool isMatch(const std::string &rhs) const;
			bool isMatch(const Token &rhs) const;

			bool isUnique() const { return _isUnique; }
			const KeyList getCollisionList() const;

			//-------------------------------------------------------------------
			class Index { // Simple wrapper to allow efficent usage as a std::map index.
				const Token *_token; // Forces KeyToken to be created for Map elements.
			protected:
				Index(const Token &t): _token(&t) {}
			public:
				virtual ~Index() {};
				Index();
				Index(const Index &rhs): _token(rhs._token) {}
				Index(const KeyToken &k): _token(&k) {}
				Index(const char *c): _token(&KeyToken::get(c,false)) {}
				Index &operator=(const Index &rhs) {
					if (this != &rhs) _token = rhs._token;
					return *this;
				}
				const Token &get() const { return *_token; }
				bool operator<(const Index rhs) const { return get() < rhs.get(); }

				static bool alphaTok(const Index &lhs, const Index &rhs);
				struct AlphaSort : public std::binary_function<Index, Index, void> {
				public: 
                    bool operator()(const Index &lhs, const Index &rhs) const {
						return alphaTok(lhs, rhs);
					}
				};
			};
			class SearchIndex : public Index { // Index extension for token search usage.
			public:				// Only valid in stack context usage with the given token.
				~SearchIndex() {}
				SearchIndex(const Token &t): Index(t) {}
				SearchIndex(const SearchIndex &rhs): Index(rhs) {}
			private: // Disallow copies
				SearchIndex &operator=(const SearchIndex&);
			};

			//-------------------------------------------------------------------
			// common caseless comparison for std<map> usage by anyone.
			static bool noCaseLT(const std::string &lhs, const std::string &rhs);
			struct caseLessStrComp : public std::binary_function<std::string, std::string, void> {
			public: 
                bool operator()(std::string const &lhs, std::string const &rhs) const {
					return noCaseLT(lhs, rhs);
				}
			};

			//-------------------------------------------------------------------
			// Token space must be initialized before usage.  Done by Dll loader.
			static void initialize();
			// Called at process shutdown time, by Dll loader. Outputs debug info
			//  on token usage if debug mode was enabled at initialize time.
			static void shutdown();

		private: // ---- Disallow copies of any kind. ----
			KeyToken(const KeyToken &rhs);
			KeyToken &operator=(const KeyToken &rhs);
		};

		//--------------------------------------------------------------------------
		//--------------------------------------------------------------------------
		// TokenParser, a simple string parsing routine.  It overloads the standard
		//  token parsing interface with an simple parser that handles a char* string 
		//  of tokens, where White-space (WS) and the separators are handled.  
		//  The normal token interface follows the strict rules for XTOS tokens
		//  as in A.B.C.D where the only separator is . and WS is not ignored.
		//--------------------------------------------------------------------------
		class TokenParser : public Token {
		public:
			TokenParser(const char *tStr, const char *separators);
			virtual ~TokenParser() {
			};

			virtual void next() {	// Move to next token in given char string.
				if (!_more) _length = 0, _key=0;
				else _parse(&_begin[_length+1]);
			}

			struct CLStrComp : public std::binary_function<std::string, std::string, void> {
			public:
				//! Less than operator for comparing FileName keys.
				bool operator()(std::string const &lhs, std::string const &rhs) const {
					return TokenParser::less(lhs,rhs);
				}
			};
			typedef std::set<std::string, CLStrComp> StringSet;
			static bool less(std::string const &lhs, std::string const &rhs);

			// Process the given string extract to an internal set of Tokens.
			// This is provided because all the Tokens still reference the
			//  string given on the creation of this object.
			bool tokenize(); // Returns true if there are some tokens in the set.
			bool contains(const Token &rhs) const;

			bool matchAny() const { return _matchAny; }
			bool empty() const { return _head == 0 || *_head == 0; }
			
		protected:
			std::set<Token> _tokenSet;
			char      _parseTbl[256];
			bool      _matchAny;
			bool      _isWild;
			StringSet _wildCards;
			void _parse(const char*);
			bool _wildMatch(const char*, const Token &rhs) const;

		private: // Disallow copies of any kind.
			TokenParser (const TokenParser &);
			TokenParser & operator = (const TokenParser &);
		};
	}
}

