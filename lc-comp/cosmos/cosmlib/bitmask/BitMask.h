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

/*!
 * @defgroup CosmLib LTXC C++ toolbox
 * @brief A collection of SW objects provided for various OS isolation and 
 *  SW concepts, which work together in multi-thread applications, 
 *  for usage in any process.
 *
 * @file
 * @brief Defines system fundamental BitMask object
 * @ingroup CosmLib
 *
 * @class LTXC::Cosmos::BitMask
 * @brief A dynamic BitMask providing a full set of bit manipulation and query operations.
 *
 * This class provides a bitMask object similar to the std::BitSet object, 
 * but with dynamic growth, data extraction capability, and size management.
 * It also includes the string support for input/output to be used as 
 * iLists on the prior generation ASAP product, in the diag/cal area.
 * NOTE:: Max size of BitMask is arbitrarily set to 8192, to provide some
 * upperlimit for error checking capability.
 *
 * ** NOT thread safe for modification across threads.
 *
 * This object is intended to be the fundemental building block of the
 * Cosmos::Urt::TesterBusManager and Diag/Cal resource status tracker.
 * It is applicable in most areas where std::bitset would be when dynamic
 * sizing is needed, since std::bitset requires size at compilation time.
 *
 * @par
 * <B>Example usage:</B>
 * @verbatim
 * BitMask site1Rsrcs     = "0, 2, 6, 10-19, 30,34..66, 71";
 * BitMask site2Rsrcs     = "1, 3, 7, 9, 20-29, 31,35..67";
 * BitMask allRsrcs       = site1Rsrcs | site2Rsrcs;
 * BitMask instSlot0Rsrcs = "0-15";
 * std::cout << "Site1 - Instr[Slot0] Rsrcs       = "
 *           << (site1Rsrcs & instSlot0Rsrcs) << std::endl;
 * std::cout << "Site1 - Instr[Slot0] PartRegData = "
 *           << (site1Rsrcs & instSlot0Rsrcs).extract(0) << std::endl;
 *
 * BitMask selectedRsrcs("384, 424, 490, 1200, 2000-2148");
 * BitMask testedRsrcs;
 * BitMask failRsrcs;
 * for (int i = -1; (i = testedRsrcs.next(i)) >= 0; testedRsrcs += i);
 * failRsrcs += 2082;
 * failRsrcs += 424;
 * std::cout   << "Tested Rsrcs = " << testedRsrcs << std::endl;
 * if (failRsrcs) {
 *   std::cout << "Fail   Rsrcs = " << failRsrcs   << std::endl;
 * }
 * @endverbatim
 *
 * @sa LTXC::Cosmos::BitMask::iterator
 * @{
 * @ingroup CosmLib 
*/
#include <string>
#include <iostream>

namespace LTXC
{
	namespace Cosmos {

		/** @class LTXC::Cosmos::BitMask */
		class BitMask {
			//! Print BitMask to a std::ostream, using BitMask.str() to format output.
			friend std::ostream &operator<<(std::ostream &str, BitMask const &bitmask);

		public:
			/**
			 ** @class LTXC::Cosmos::BitMask::iterator
			 ** @brief STL compatible iterator is used to retrieve bit values selected in a BitMask. 
			 **
			 ** A STL compatible bi-directional iterator for BitMask, 
			 ** supports all standard iterator comparison operations.
			 ** Includes optimized methods for iteration end and 
			 ** finding the next selected bit in a given BitMask.
			 **/
			class iterator {
			public:
				friend class BitMask;

				// STL types.
				typedef int value_type;
				typedef std::bidirectional_iterator_tag iterator_category;

				// Expected STL methods for a bidirectional iterator.

				//! Empty constructor.
				inline iterator();
				//! non-virtual destructor since not designed for extension.
				inline ~iterator();

				//! Expicit copy constructor.
				inline iterator(iterator const &rhs);
				//! Expicit assignment operator.
				inline iterator &operator=(iterator const &rhs);

				//! Dereference iterator to get currently select bitNumber.
				inline value_type operator*() const;

				//! Pre-increment iterator.  No object duplication.
				inline iterator &operator++();
				//! Pre-decrement iterator.  No object duplication.
				inline iterator &operator--();
				//! Create/return copy of current position, then increment self by n selected bits.
				inline iterator  operator++(int);
				//! Create/return copy of current position, then decrement self by n selected bits.
				inline iterator  operator--(int);

				inline bool operator==(iterator const &rhs) const;
				inline bool operator!=(iterator const &rhs) const;
				inline bool operator< (iterator const &rhs) const;
				inline bool operator> (iterator const &rhs) const;
				inline bool operator<=(iterator const &rhs) const;
				inline bool operator>=(iterator const &rhs) const;

				// Extra methods for various indexing / counting with iterators.
				//! Set iterator to requestedBitNum or next larger selected bit, in the current BitMask
				iterator &operator=(int requestedBitNum);
				//! Constructor with position set to requestedStartBit (or next higher selected item).
				inline iterator(const BitMask &mask, int bitNum);

				//! Increment iterator by n selected bits.  No object duplication.
				inline iterator &operator+=(int);
				//! Decrement iterator by n selected bits.  No object duplication.
				inline iterator &operator-=(int);
				//! Create/return copy of current position +n selected bits.
				inline iterator  operator+(int) const;
				//! Create/return copy of current position -n selected bits.
				inline iterator  operator-(int) const;

				//! Delta between two iterators, in selected bits of referenced BitMask.  0 if either side is empty.
				inline int operator -(iterator const &rhs) const;

				//! Optimized iterator test for end.
				inline bool atEnd() const;

			private:
				// Constructor for begin/end iterators, for us by the Parent bitMask.
				inline iterator(int index, const BitMask &bitMask);

				inline unsigned int _iPerEntry() const { return _bitMask->_itemsPerEntry; }
				inline unsigned int _iEntryMsk() const { return ~(_iPerEntry()-1); }
				iterator &_next(int delta);
				iterator &_prev(int delta);
				int _delta(iterator const &rhs) const;

				int _current;
				BitMask const *_bitMask;
			};

			///@cond DoNotProcess
			// Simple creation counter to help with performance evaluation tests.
			//  Counter is typically disabled and returns 0.
			//  It can only be enabled by compile switches for debug.
			static unsigned int getCreationCount();
			///@endcond

			/** Universal empty mask, allowing others to re-use rather than instanciate there own copies.
			 ** IS USABLE FOR defaulting method parameters where needed. */
			static const BitMask &emptyMask();

			typedef unsigned long long RawBitVal;

			// Doc self assignment compaction first to make prominent.
			//! Copy assigment. Self assignment triggers memory compaction.
			BitMask &operator=(BitMask const &rhs);

			//! Default empty constructor.
			BitMask();
			//! non-virtual destructor.  BitMask is fundamental object not designed for extension.
			~BitMask();

			//! Expicit copy constructor.
			BitMask(BitMask const &rhs);

			// String in / out support.
			//! Construct from parsed string contents.  See BitMask Detailed Description for syntax.
			BitMask(std::string const &str);

			//! String initialization, built from +=(str) operator routine.
			inline BitMask &operator=(std::string const &str);

			//! OR assignment operator, growing size as needed.
			BitMask &operator|=(BitMask const &rhs);
			//! AND assignment operator, reducing selection without size change.
			BitMask &operator&=(BitMask const &rhs);
			//! XOR assignment operator, growing size as needed.
			BitMask &operator^=(BitMask const &rhs);
			//! SUBTRACTION assignment operator, reducing selection without size change.
			BitMask &operator-=(BitMask const &rhs);
			//! ADDITION assignment operator, growing size as needed, reusing |= operator.
			inline BitMask &operator+=(BitMask const &rhs);
			//! ADDITION assignment from parsed string BitMask representation, growing memory size when needed.
			BitMask &operator+=(std::string const &str);

			//! OR operator returning new BitMask with result.
			inline BitMask operator|(BitMask const &rhs) const;
			//! AND operator returning new BitMask with result.
			inline BitMask operator&(BitMask const &rhs) const;
			//! XOR operator returning new BitMask with result.
			inline BitMask operator^(BitMask const &rhs) const;
			//! Subtraction operator returning new BitMask with result.
			inline BitMask operator-(BitMask const &rhs) const;
			//! Addition operator returning new BitMask with result.
			inline BitMask operator+(BitMask const &rhs) const;

			//! Add bit to contents, growing memory size when needed.
			BitMask &operator+=(int bit);
			//! Remove bit from contents, shrinking self without memory size change.
			BitMask &operator-=(int bit);

			//! Boolean check if bit is selected.
			bool operator[](int index) const;

			//! Boolean check for ANY data.
			inline bool any() const;
			//! Boolean check for no data.
			inline bool empty() const { return !any(); }
			//! Boolean check for a single bit entry.
			inline bool isSingle() const;
			//! Boolean check for a multiple entries. */
			inline bool isMulti() const;

			//! Return bit position of first set item. -1 it empty.
			inline int first() const;
			//! Return bit position of last set item. -1 if empty.
			inline int last()  const;

			//! Count number of selected bits.
			unsigned int numBits() const;
			//! Count number of selected bits, if any, between two bit-positions.
			int deltaBits(int bit1, int bit2) const;

			//! Boolean equality.
			bool operator==(BitMask const &rhs) const;
			//! Boolean inequality.
			inline bool operator!=(BitMask const &rhs) const;
			//! Boolean LT.  *** Allows usage as index in std::set / map objects.
			bool operator<(BitMask const &rhs) const;
			//! Boolean GT.
			bool operator>(BitMask const &rhs) const;
			//! Boolean LE, reuses !(A>B)
			bool operator<=(BitMask const &rhs) const { return !(*this > rhs); }
			//! Boolean GE, reuses !(A<B)
			bool operator>=(BitMask const &rhs) const { return !(*this < rhs); }

			//! Fast access interface to first bit in intersection. -1 if no intersect.
			int firstIntersect(BitMask const &rhs) const;

			//! Set manipulation style boolean operator. (A&B).any()
			bool        hasIntersect  (BitMask const &rhs) const;
			//! Set manipulation style boolean operator. (A^B).any()
			bool        hasConjunction(BitMask const &rhs) const;
			//! Set manipulation style boolean operator. (A|B).any()
			inline bool hasUnion      (BitMask const &rhs) const;
			//! Set manipulation style boolean operator. ((A|B) == A)
			/**  Self is fully contains RHS. */
			bool        isInclusive   (BitMask const &rhs) const;
			//! Set manipulation style boolean operator. (!A.empty() && (A&B).empty())
			/**  Self is not-Empty and no common items with rhs. */
			inline bool isExclusive   (BitMask const &rhs) const;

			//! Fast test for equality after and AND without modification.  
			/**  Allows short-circuiting & operations without copy creation to test result. */
			bool isAndChanged(BitMask const &rhs) const;

			//! Logic style boolean operator. (A&B).empty(), reusing !hasIntersect()
			inline bool isAndEmpty   (BitMask const &rhs) const { return !hasIntersect  (rhs); }
			//! Logic style boolean operator. (A^B).empty(), reusing !hasConjunction()
			inline bool isXorEmpty   (BitMask const &rhs) const { return !hasConjunction(rhs); }
			//! Logic style boolean operator. (A|B).empty(), reusing !hasUnion()
			inline bool isOrEmpty    (BitMask const &rhs) const { return !hasUnion      (rhs); }
			//! Logic style boolean operator. (A&B)==A, reusing isInclusive()
			inline bool fullyContains(BitMask const &rhs) const { return  isInclusive   (rhs); }

			//!Initialize bitMask to the 64bit mask, reference to 0 offset. 
			/**  BitMask=0 is equivalent to clear. BitMask=0x123 is equivalent to BitMask.insert(0x123,0) */
			BitMask &operator=(RawBitVal initValue);

			//! Extract raw 64bit mask relative to bitOffset.
			RawBitVal extract(int bitOffset) const;

			//! Initialize bitMask to raw 64bit mask relative to bitOffset.
			void insert(int bitOffset, RawBitVal initValue);

			//! Shift contents by bitOffset. + shifts higher, - shifts lower. */
			void shift(int bitOffset);

			//! Convert contents to a string, with range compaction.
			/**  Uses A-B, and C,D..E type notation compaction where possible. */
			std::string str()  const;

			//! Clear contents, releasing memory storage.
			void clear();
			//! Reserve numBits of memory storage, maintaning current content.
			void reserve(int numBits);

			//! Iteration begin, returns an iterator referencing the first item in the BitMask.
			inline iterator const begin() const;
			//! Iteration end, returns an iterator referencing the last item+1 in the BitMask.
			inline iterator const end()   const;

		private:
			typedef unsigned int EntryType;

			enum { 
				_bytesPerEntry = sizeof(EntryType),
				_itemsPerEntry = (_bytesPerEntry*8),
				_growInc       = 256 / _itemsPerEntry, // Grow in 256 bit steps.
				_numEntryPer64 =  64 / _itemsPerEntry,
				_itemsEntryMsk = ~(_itemsPerEntry-1)
			};
			typedef union {
				RawBitVal ui64[2];
				unsigned int   ui32[4];
				unsigned short ui16[8];
				unsigned char  ubyte[16];
				EntryType et[2 * _numEntryPer64];
			} Split128; 

			void _updateLimits();
			void _unionExpand(BitMask const &rhs);
			void _normalizeMask(int needStart, int needEnd);

			unsigned short _size;	// Size in EntryType counts.
			unsigned short _base;	// First item offset, rounded to EntryType.
			short _first; // First set item, without _base*itemPerEntry offset.
			short _last; // Last  set item, without _base*64 offset.
			union MaskData {
				EntryType mask;	//!< immediate mask storage, when _size <= 1
				EntryType *ptr;	//!< pointer to allocated mask storage, when size > 1
				//! Get a pointer to the mask storage
				inline EntryType *getTable(unsigned short size) { return (size <= 1) ? &mask : ptr; }
				inline const EntryType *getTable(unsigned short size) const { return (size <= 1) ? &mask : ptr; }
			} _maskData;

			//! Allocate space for mask storage
			EntryType *_allocateTable(MaskData & maskData, unsigned short size);
			//! Release space for mask storage
			void _releaseTable();
		};

		//--------------------------------------------------------------------------
		//--------------------------------------------------------------------------
		inline BitMask BitMask::operator|(BitMask const &rhs) const {
			return BitMask(*this) |= rhs; }

		inline BitMask BitMask::operator&(BitMask const &rhs) const {
			return (BitMask(*this) &= rhs); }

		inline BitMask BitMask::operator^(BitMask const &rhs) const {
			return (BitMask(*this) ^= rhs); }

		inline BitMask BitMask::operator+(BitMask const &rhs) const {
			return (BitMask(*this) |= rhs); }

		inline BitMask BitMask::operator-(BitMask const &rhs) const {
			return (BitMask(*this) -= rhs); }

		//--------------------------------------------------------------------------
		inline BitMask &BitMask::operator+=(BitMask const &rhs) {
			return (*this |= rhs); }

		inline bool BitMask::operator!=(BitMask const &rhs) const {
			return(!(*this == rhs)); }

		//--------------------------------------------------------------------------
		inline bool BitMask::any() const {
			return (_first >= 0); }

		inline bool BitMask::isSingle() const {
			return ((_first >= 0) && (_first == _last)); }

		inline bool BitMask::isMulti() const {
			return ((_first >= 0) && (_first != _last)); }

		//--------------------------------------------------------------------------
		inline bool BitMask::hasUnion(BitMask const &rhs) const {
			return((_first >= 0) || (rhs._first >= 0)); }

		inline bool BitMask::isExclusive(BitMask const &rhs) const {
			return((!empty()) && (isAndEmpty(rhs))); }

		inline BitMask &BitMask::operator=(std::string const &s) {
			*this = 0;  return (*this += s); }

		//--------------------------------------------------------------------------
		inline int BitMask::first() const {
			return (int)(_first + (_base * _itemsPerEntry)); }

		inline int BitMask::last() const {
			return (int)(_last + (_base * _itemsPerEntry)); }

		inline const BitMask::iterator BitMask::begin() const {
			return (BitMask::iterator(_first, *this)); }

		inline const BitMask::iterator BitMask::end() const {
			return (BitMask::iterator(_last+1, *this)); }

		//--------------------------------------------------------------------------
		inline bool BitMask::iterator::atEnd() const {
			return ((_bitMask == 0) || (_bitMask->_first < 0) || (_current > _bitMask->_last)); }

		inline BitMask::iterator::iterator(BitMask const &mask, int requestStartBit) : _bitMask(&mask) { 
			if (_bitMask) *this = requestStartBit; }

		//--------------------------------------------------------------------------
		//--------------------------------------------------------------------------
		// Private Constructor for begin/end iterators, for use by the Parent bitMask.
		inline BitMask::iterator::iterator(int index, BitMask const &bitMask) : _current(-1), _bitMask(&bitMask) {
			if (_bitMask->_first >= 0) _current = index; }

		inline BitMask::iterator::iterator() : _current(-1), _bitMask(0) {
		}

		inline BitMask::iterator::~iterator() {
		}

		inline BitMask::iterator &BitMask::iterator::operator=(iterator const &rhs) {
			if ( this == &rhs) return *this;
			_current = rhs._current; 
			_bitMask = rhs._bitMask; 
			return (*this); }

		inline BitMask::iterator::iterator (iterator const &rhs) {
			_current = rhs._current; _bitMask = rhs._bitMask; }

		//--------------------------------------------------------------------------
		inline BitMask::iterator::value_type BitMask::iterator::operator*() const {
			if ((!_bitMask) || (_current < _bitMask->_first))
				return -1;
			return (BitMask::iterator::value_type)((_bitMask->_base*_bitMask->_itemsPerEntry) +
                                                   ((_current <= _bitMask->_last) ? _current : _bitMask->_last+1));
		}

		//--------------------------------------------------------------------------
		inline BitMask::iterator &BitMask::iterator::operator++() { 
			return _next(1); }

		inline BitMask::iterator &BitMask::iterator::operator--() {
			return _prev(1); }

		//--------------------------------------------------------------------------
		inline BitMask::iterator BitMask::iterator::operator++(int) {
			iterator _tmp = *this; _next(1); return (_tmp); }

		inline BitMask::iterator BitMask::iterator::operator--(int) {
			iterator _tmp = *this; _prev(1); return (_tmp); }

		//--------------------------------------------------------------------------
		inline BitMask::iterator &BitMask::iterator::operator+=(int offs) {
			return ((offs == 0) ? *this : (offs > 0) ? _next(offs) : _prev(-offs)); }

		inline BitMask::iterator &BitMask::iterator::operator-=(int offs) {
			return ((offs == 0) ? *this : (offs > 0) ? _prev(offs) : _next(-offs)); }

		inline BitMask::iterator BitMask::iterator::operator+(int offs) const {
			BitMask::iterator _tmp = *this; _tmp+=offs; return _tmp; }

		inline BitMask::iterator BitMask::iterator::operator-(int offs) const {
			BitMask::iterator _tmp = *this; _tmp-=offs; return _tmp; }

		inline int BitMask::iterator::operator-(const BitMask::iterator &rhs) const {
			return _delta(rhs);
		}

		//--------------------------------------------------------------------------
		inline bool BitMask::iterator::operator==(iterator const &rhs) const { 
			return (((_bitMask == rhs._bitMask) || (*_bitMask == *(rhs._bitMask))) && (_current == rhs._current)); }

		inline bool BitMask::iterator::operator!=(iterator const &rhs) const {
			return (!(*this == rhs)); }

		inline bool BitMask::iterator::operator<(iterator const &rhs) const {
			return (((_bitMask == rhs._bitMask) || (*_bitMask == *(rhs._bitMask))) && (_current < rhs._current)); }

		inline bool BitMask::iterator::operator>(iterator const &rhs) const {
			return (((_bitMask == rhs._bitMask) || (*_bitMask == *(rhs._bitMask))) && (_current > rhs._current)); }

		inline bool BitMask::iterator::operator<=(iterator const &rhs) const
		{ return (((_bitMask == rhs._bitMask) || (*_bitMask == *(rhs._bitMask))) && (_current <= rhs._current)); }

		inline bool BitMask::iterator::operator>=(iterator const &rhs) const {
			return (((_bitMask == rhs._bitMask) || (*_bitMask == *(rhs._bitMask))) && (_current >= rhs._current)); }
	}
}
/** @} */
