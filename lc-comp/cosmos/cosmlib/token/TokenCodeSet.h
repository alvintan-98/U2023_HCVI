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
 Value token helper object, for usage with ITA/CAP string values
  which are converted to integer type flags(HwBits / Enums) for 
  driver/controller usage.
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <string>
#include <vector>
#include <map>
#include <iostream>
#include "Token.h"

namespace LTXC
{
	namespace Cosmos {

		class TokenCodeSet;
		class TokenCode : public Token {
			friend std::ostream &operator<<(std::ostream&, const TokenCode&);

			const std::string _desc;
			const int _code;

		public:
			TokenCode(const char *name, int code);
			TokenCode(const char *name, int code, TokenCodeSet &set, const char *description=0);
			TokenCode(TokenCodeSet &set, int existCode, int aliasCode); // Special aliasing code.
			~TokenCode();

			const char               *name() const;
			int                       code() const { return _code; }
			const std::string &description() const { return _desc; }
			bool            hasDescription() const { return !_desc.empty(); }

		private: // Disallow copies of any kind.
			TokenCode(const TokenCode&);
			TokenCode &operator=(const TokenCode&);
		};

		class TokenCodeSet {
			typedef std::map<Token::KeyType, const TokenCode*> TokenMap;
			typedef std::vector<const TokenCode*> Order;
			typedef std::map<int, Order> CodeMap;
			TokenMap _tokenMap;
			CodeMap  _codeMap;
			Order    _order; // Used for display/list order output.
			enum { empty = 0, allowCommon = 1, hasCommon = 2 };
			int _mode;

		public:
			TokenCodeSet(bool codesMustBeUnique=true);
			TokenCodeSet(const TokenCodeSet &rhs);
			~TokenCodeSet();

			// Universal empty TokenCodeSet, allowing others to re-use rather than instanciate there own copies.
			//  ** IS USABLE FOR defaulting method parameters where wanted.
			static const TokenCodeSet &emptySet();

			// Simple way to accumulate several tokenCodeSets into one.  
			//  If more are needed use sum1 as a member of sum2, and so on.
			TokenCodeSet(const TokenCodeSet&, const TokenCodeSet&,
						 const TokenCodeSet &s3=emptySet(),
						 const TokenCodeSet &s4=emptySet(),
						 const TokenCodeSet &s5=emptySet(),
						 const TokenCodeSet &s6=emptySet());

			void add(const TokenCode &t);
			void alias(unsigned int existCode, unsigned int aliasCode);

			const TokenCode *find(const Token &t, bool mustExist=false) const;
			const TokenCode *find(int       code, bool mustExist=false) const;

			std::string name(int code) const;
			std::string list(const std::string &str="", bool addDescription=false) const;
			const std::vector<const TokenCode*> &orderTable() const { return _order; }

			friend std::ostream &operator<<(std::ostream&, const TokenCode&);
			typedef std::map<std::string, const TokenCode*> SortedMap;
			const SortedMap getTokenMap() const; // Used for description.
			
		private: // Disallow direct copies.
			TokenCodeSet &operator=(const TokenCodeSet&);
		};
	}
}

