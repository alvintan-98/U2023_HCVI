/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CapRoute::Location interface,
 *   A helper object used in the CapContext to contain the 
 *    current position in the RouteTree.
*/
/*
Acknowledgments: Derived from the XTOS ITA::RouteLocation implementation.
*/

#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "cosmlib/token/Token.h"
#include <map>

namespace LTXC
{
	namespace Cosmos {
		namespace CapRoute {
			class Node;
			class Item;

			class Location {
				friend std::ostream &operator<<(std::ostream&, const Location&);
				std::vector<const KeyToken*> _stack;
			public:
				Location(Node *position=0);
				Location(const std::string&);
				~Location() {};

				// Used by Node to create current position in RouteTree.
				void push(const Node*);
				void push(const Item*);
				void push(const Token&);

				int  getDepth() const;
				void unwind(unsigned int prevDepth);

				std::string getPath(bool fromStart=false) const;
				const Token &getToken(int endOffs) const;

				// Returns # locations matching starting at offset in this object.
				//  Stops at first non-matching condition or nil detect.
				int match(const Location&, int endOffs) const;

				void extract(Location&, int startOffs, int endOffs) const;

			private: // Disallow copies of any kind.
				Location(const Location&);
				Location &operator=(const Location&);
			};
		}
	}
}

