/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "PooledString.h"
#include "StringPoolMem.h"

#include <iostream>
#include <sstream>

using LTXC::Cosmos::PooledString;
using LTXC::Cosmos::PooledStringOrDouble;

namespace
{
	//! The one and only pool containing all pooled strings
	LTXC::Cosmos::StringPoolMem _theStringPool;
	const char *pooledEmptyString = _theStringPool.PoolString("");
	const PooledString theNullStr;
}

//! The built in empty string access.
const PooledString &PooledString::nullStr() {
	return theNullStr;
}

void PooledString::displayPoolStats(std::ostream &ostr) {
	_theStringPool.displayInfo(ostr);
}

//-----------------------------------------------------------------------------
/*! Get the pooled version of a string.
*
* This method finds the entry for the given string in the pool and returns a pointer
* to it. If there is no entry, one is added.
*
* The returned pointer is a unique pointer to the pooled version of a string. It remains
* valid for the life of the process and is thread-safe to access. Normal string comparison
* methods like strcmp() can be used to compare the pooled string to another non-pooled string,
* and it is also possible to simply compare the pointer with another PooledString because
* they are unique for any given string.
*/
//-----------------------------------------------------------------------------
PooledString LTXC::Cosmos::PoolString(const char *str)
{
	return PooledString(str);
}

//-----------------------------------------------------------------------------
/*! Get the pooled version of a string.
*
* This method finds the entry for the given string in the pool and returns a pointer
* to it. If there is no entry, one is added.
*
* The returned pointer is a unique pointer to the pooled version of a string. It remains
* valid for the life of the process and is thread-safe to access. Normal string comparison
* methods like strcmp() can be used to compare the pooled string to another non-pooled string,
* and it is also possible to simply compare the pointer with another PooledString because
* they are unique for any given string.
*/
//-----------------------------------------------------------------------------
PooledString LTXC::Cosmos::PoolString(const std::string &str)
{
	return PooledString(str.c_str());
}

//-----------------------------------------------------------------------------
/*! Default constructor
*
* Sets the underlying pointer to the unique pooled version of an empty string.
*/
//-----------------------------------------------------------------------------
PooledString::PooledString()
{
	clear();
}

//-----------------------------------------------------------------------------
/*! Explicit constructor from a normal string
*
* Sets the underlying pointer to the unique pooled version of the given string.
*
* @param str the string to be pooled
*/
//-----------------------------------------------------------------------------
PooledString::PooledString(const char *str)
{
	_pooledString = _theStringPool.PoolString(str);
}

//-----------------------------------------------------------------------------
/*! Explicit constructor from a PooledStringOrDouble union
*
* Sets the underlying pointer to the unique pooled string pointer that was
* previously stored in the union.
*
* @param str the union to be reconstructed back into a PooledString
*/
//-----------------------------------------------------------------------------
PooledString::PooledString(const PooledStringOrDouble &psd)
{
	if (psd._type == PooledStringOrDouble::StringType)
		_pooledString = psd._u.sval;
	else
		clear();
}

//-----------------------------------------------------------------------------
/*! Copy constructor
*
* @param rhs the string to be copied
*/
//-----------------------------------------------------------------------------
PooledString::PooledString(const PooledString &rhs)
{
	_pooledString = rhs._pooledString;
}

//-----------------------------------------------------------------------------
/*! Assignment operator
*
* @param rhs the string to be assigned to this object
* @return the updated object
*/
//-----------------------------------------------------------------------------
PooledString &PooledString::operator=(const PooledString &rhs)
{
	_pooledString = rhs._pooledString;
	return *this;
}

//-----------------------------------------------------------------------------
/*! Equality operator with a normal string
*
* @param rhs the string to be compared to this object
* @return true if the strings are equal
*/
//-----------------------------------------------------------------------------
bool PooledString::operator==(const char *rhs) const
{
	return (strcmp(_pooledString, rhs) == 0);
}

//-----------------------------------------------------------------------------
/*! Inquality operator with a normal string
*
* @param rhs the string to be compared to this object
* @return true if the strings are not equal
*/
//-----------------------------------------------------------------------------
bool PooledString::operator!=(const char *rhs) const
{
	return (strcmp(_pooledString, rhs) != 0);
}

//-----------------------------------------------------------------------------
/*! Set to the empty string
*/
//-----------------------------------------------------------------------------
void PooledString::clear()
{
	_pooledString = pooledEmptyString;
}

//-----------------------------------------------------------------------------
/*! Caseless alpha compare.
*/
//-----------------------------------------------------------------------------
int PooledString::caselessCompare(const char* s1, const char *s2)
{
	if (s1 == s2) return 0;
	if (s1 == 0) return -1;
	if (s2 == 0) return  1;
	char c1, c2;
	do {
		c1 = tolower(*s1++), c2 = tolower(*s2++); 
	} while ((c1 != 0) && (c2 != 0) && (c1 == c2)); 
	return c1 - c2;
}
