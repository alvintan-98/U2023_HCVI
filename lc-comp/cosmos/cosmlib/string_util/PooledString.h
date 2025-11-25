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
 *
 *! Strings in the Cosmos String Pool
 *
 *  The Cosmos String Pool stores a unique copy of individual character strings.
 *  It is designed to optimize memory use while still being fast. There is only
 *  one copy of any particular string in memory (the heap). All classes that
 *  need to reference this string do so with a PooledString object. This is
 *  essentially a pointer to the string. It can be cast to (char *) and generally
 *  used in the same way. It is completely thread-safe (without needing any
 *  locks) and the underlying pointer is valid for the life of the process.
 *
 *  In addition and most importantly, two PooledString objects can be compared
 *  with == or != (rather than strcmp). This is very fast as it is just a pointer
 *  comparison. For this reason strings for comparison should be declared as
 *  constant PooledStrings, for example:
 *
 *  static const PooledString HiLimitTag("HiLimit")
 *  ...
 *  const PooledString & tag = blockIterator.GetTag();
 *  if (tag == HiLimitTag) {
 *     ...
 *
 *  A PooledString is constant. The string it points to can not be modified.
 *
 *  The overall design intention is that most strings used in a test program
 *  should be "pooled" on entry to Cosmos: read from XML or other file, in CAP
 *  or ITA interface, etc. Currently this is done for strings used in blocks
 *  and equations and many other strings in the "sw" layer of Cosmos, but the
 *  string pool is not yet used throughout Cosmos and so it is currently necessary
 *  to convert back to char * or even std::string in various places.
 *
 *  The operation of "pooling" a string must be done explicitly, by constructing
 *  a PooledString or using the PoolString() method. There are no implicit
 *  conversions that do this operation, by design. Although "pooling" a string
 *  is reasonably fast it should still only be done when really necessary. It
 *  would be very inefficient to cast a pooled string to (char *) and then pool
 *  it again. Forcing the pooling operation to be done explicitly eliminates
 *  the possibility of writing code that does it "under the covers" without
 *  realizing that is is happening.
 *
 *  There are some strings that should NOT be pooled. By design (for efficiency)
 *  strings are never deleted from the string pool. Once a string has been
 *  "pooled" it will be in the pool for ever, even if there are currently no
 *  references to it. This is generally no problem as the overhead of a few
 *  unused strings in memory is small and in any case there is a high probability
 *  that the strings may be used again later in the Cosmos session. However there
 *  are a very few strings that it is better NOT to pool, for example a unique
 *  temporary ID for something. A test count in string form ("165388" or whatever)
 *  is ok to pool if it appears as an ignore count in a block, but not if some
 *  code is going to loop through ten million test counts constructing them as
 *  strings.
 *
 *  PooledString objects are small and fast to copy so they can be passed by
 *  value where necessary, for example they can be used as return values from
 *  functions. However it is still better to pass them by reference wherever
 *  possible, for example an input parameter to a method should be "const
 *  PooledString & inStr" rather than "PooledString inStr". (This is just the
 *  same guidance as for std::string of course).
 *
 *  PooledStrings can be used in containers such as std::list, std::set and
 *  std::map. However they are NOT sorted alphabetically by default. In many
 *  cases, where a map is just being used as a lookup dictionary, this is not
 *  important and this default behaviour should be used wherever possible as
 *  it is much faster. However a sorted set or map can be created if needed
 *  using AlphaCompare in this class:
 *
 *  std::set<PooledString>;             // fast but not sorted alphabetically
 *  std::set<PooledString, PooledString::AlphaCompare>; // sorted
 *                                      // alphabetically but slower
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <limits>
#include <ostream>

#include <cstring>

namespace LTXC
{
	namespace Cosmos {

		class PooledStringOrDouble; // forward reference

		//! A Pooled String.
		class PooledString {
			friend class PooledStringOrDouble;

		public:
			//! Default constructor: points to an empty string
			PooledString();

			//! Constructor that gets the pooled version of a normal string
			// NOTE: this is intentionally explicit to disallow implicit casts. It's
			// important to see where the string pooling is happening in the code.
			explicit PooledString(const char *str);

			//! Reconstruct a PooledString back from a PooledStringOrDouble (union)
			explicit PooledString (const PooledStringOrDouble &psd);

			//! Copy Constructor
			PooledString(const PooledString &rhs);

			//! Destructor
			~PooledString() {}

			//! Assignment operator
			PooledString &operator=(const PooledString &rhs);

			//! Get the raw string. This should be used rather than the type cast operator.
			const char *cString() const { return _pooledString; }
			//! Cast so it can be used where a normal C string is expected
			operator const char *() const { return _pooledString; }

			//! Equality operator with another pooled string (very fast)
			bool operator==(const PooledString &rhs) const { return _pooledString == rhs._pooledString; }
			//! Inequality operator with another pooled string (very fast)
			bool operator!=(const PooledString &rhs) const { return _pooledString != rhs._pooledString; }
			//! Less operator to allows usage of PooledString as key for STL containers like map
			// This just compares pointers for speed so it does NOT provide a sensible sort order
			bool operator<(const PooledString &rhs) const { return _pooledString < rhs._pooledString; }
			//! Equality operator with a normal C string
			bool operator==(const char *rhs) const ;
			//! Inquality operator with a normal C string
			bool operator!=(const char *rhs) const;

			//! Set to the empty string("")
			void clear();
			//! Test if the string is empty ("")
			bool empty() const { return _pooledString[0] == '\0'; }

			//! Print the string onto an output stream
			friend std::ostream &operator<<(std::ostream &out, PooledString const & rhs) { return out << rhs._pooledString; }

		public:
			//! An empty string, useful for default parameters in function calls among other things
			static const PooledString &nullStr();
			static void displayPoolStats(std::ostream&);

			//! Function object class for comparing PooledStrings keys
			//  This can be used to create a std::set or std::map of PooledStrings that is
			//  sorted alphabetically. The default comparison function (using the < operator)
			//  is much faster as it just compares pointers, but does not provide meaningful
			//  sorting when iterating through the container.
			class AlphaCompare {
			public:
				bool operator() (const PooledString & s1, const PooledString & s2) const {
					return (strcmp(s1._pooledString, s2._pooledString) < 0);
				}
			};

			static int caselessCompare(const char*, const char*);
			// Like AlphaCompare but also caseless.
			class CaselessCompare {
			public:
				bool operator() (const PooledString & s1, const PooledString & s2) const {
					return caselessCompare(s1._pooledString, s2._pooledString) < 0;
				}
			};

		private:
			//! The pointer to the unique char* in the string pool
			const char * _pooledString;
		};

		//! Get the pooled version of a string, add to the pool if not already there.
		// The returned object contains a unique pointer to the pooled version of a string. It remains
		// valid for the life of the process and is thread-safe to access. Normal string comparison
		// methods like strcmp() can be used to compare the pooled string to another non-pooled string,
		// and it is also possible to simply compare the pointer with another PooledString because
		// they are unique for any given string.
		PooledString PoolString(const char *str);
		PooledString PoolString(const std::string &str);

		//-----------------------------------------------------------------------------
		//! A memory-space-saving union of string or double
		/*!
		*  A PooledString cannot be put into a C++ union as it has a constructor.
		*  However the underlying character pointer can be. This class acts like a
		*  discriminated union of a pooled string and a double. It can also be "empty".
		*/
		//-----------------------------------------------------------------------------
		class PooledStringOrDouble {
			friend class PooledString;
		public:
			//! Contents of the union
			typedef enum {
				NoType,
				DoubleType,
				StringType
			} ContentType;

			//! Default constructor
			PooledStringOrDouble() : _type(NoType), _data(NULL) { _u.sval = NULL; }
			//! Constructor from a Double
			PooledStringOrDouble(double dval) : _type(DoubleType), _data(NULL) { _u.dval = dval; }
			//! Constructor from a PooledString
			PooledStringOrDouble(const PooledString &sval) : _type(StringType), _data(NULL) { _u.sval = sval._pooledString; }
			//! Copy Constructor
			PooledStringOrDouble(const PooledStringOrDouble &rhs) : _u(rhs._u), _type(rhs._type), _data(rhs._data) {}
			//! Assignment operator
			PooledStringOrDouble &operator=(const PooledStringOrDouble &rhs) { _type = rhs._type; _data = rhs._data; _u = rhs._u; return *this; }
			//! Get the type
			ContentType getType() const { return _type; }
			//! Set to a double value
			void setDouble(double dval) { _type = DoubleType; _u.dval = dval; }
			//! Set to a string value
			void setString(const PooledString &sval) { _type = StringType; _u.sval = sval._pooledString; }
			//! Force the union to be empty (no contents)
			void setEmpty() { _type = NoType; _u.sval = NULL; }
			//! Get the double value
			double getDouble() const { return (_type == DoubleType) ? _u.dval : std::numeric_limits<double>::quiet_NaN(); }
			//! Get the string value
			PooledString getString() const { return (_type == StringType) ? PooledString(*this) : PooledString::nullStr(); }
			//! Set the client data
			void setData(void *data) { _data = data; }
			//! Get the client data
			void *getData() const { return _data; }

		private:
			union {
				//! A double value
				double dval;
				//! A *POOLED* string pointer (this MUST be private and only seen as a PooledString object externally)
				const char * sval;
			} _u;
			//! What is in the union
			ContentType _type;
			//! Arbitrary data stored by user of this class
			//  (this is a kludge to make use of the extra 4 bytes space that would otherwise be padded
			//   for alignment by the compiler; it can be used to save a bit of memory space)
			void *_data;
		};
	}
}

