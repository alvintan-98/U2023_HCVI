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
 * A simple wrapper around an array of boolean bits which permits
 * us to resize the array if required. The array memory is
 * automatically freed when the object goes out of scope.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <limits>
#include "BasicArray.h"

namespace LTXC
{
	namespace Cosmos {

		class BitArrayData {
			// BitArrayData separates data from BitArray and ConstBitArray
			//  Allows a const BitArray to be morph'd into a ConstBitArray without issue.
		protected: // Only exists as sub-classed object.
			BitArrayData() : _numBits(0) {
			}

			//! Preallocate an array of the specified size.
			BitArrayData(int nBits):
				_array(bitsToInt(nBits)), _numBits(nBits) {
			}

			//! Use an existing C++ array for storage.
			BitArrayData(int *array, int nBits, bool rflg = true)
				: _array(array, bitsToInt(nBits), rflg), _numBits(nBits) {
			}

			// Make copy
			void copy(BitArrayData const &rhs) {
				if (this == &rhs) return;
				_array   = rhs._array;
				_numBits = rhs._numBits;
			}

			//! Frees the underlying C++ array if we own it.
			virtual ~BitArrayData() {
			}

		public: // Only our const methods are public.

			//! How big is the array?
			int size() const {
				return _array.size();
			}

			//! How many bits are in the array?
			int numBits() const {
				return _numBits;
			}

			//! Does this class own the underlying C++ array?
			bool ownsBuffer() const {
				return _array.ownsBuffer();
			}

			//! Get a particular bit from the array.
			bool getBit(int idx) const {
#ifdef DEBUG
				_checkBitBounds(idx);
#endif
				int word = _array[idx/bitsPerInt];
				int mask = 1 << (idx % bitsPerInt);

				return ((word & mask) ? true : false);
			}

		protected:
#ifdef DEBUG
			//! Ensure the index is within the bounds of the array.
			void _checkBitBounds(int idx) const {
				if (idx < 0 || idx >= _numBits) {
					std::ostringstream detail;
					detail << "index[" << idx << "] is invalid. Valid range is: [0.." << _numBits-1 << "]";
					COSMOS_THROW(OutOfBounds, "BitArray index out of bounds", detail.str());
				}
			}
#endif

			//! Calculates how many ints are needed to store the specified number of boolean bits.
			static int bitsToInt(int nBits) {
				return ((nBits + bitsPerInt-1) / bitsPerInt);
			}

			//! Don't use magic numbers.
			enum { bitsPerInt = std::numeric_limits<unsigned int>::digits };

			/**
			* The underlying storage array.
			* Why do we wrap the BasicArray<int> class with this BitArray
			* class instead of just inheriting from the BasicArray class? One
			* reason is that the BitArray class wants to count the number
			* of bits, not the number of words to store the bits. E.g: the
			* argument to the resize() method is a number of bits whereas the
			* argument to BasicArray<int>::resize() is the number of words.
			* To accomplish this with inheritance we would have to make the
			* resize method virtual. This could have an unwelcome performance
			* impact. The most important reason however for not inheriting from
			* the BasicArray class is that this is just an implementation
			* detail which could change if a better storage method is created.
			* The users of this BitArray class do not need to know how the
			* bits are stored.
			**/
			BasicArray<int> _array;
			int _numBits;	//!< The number of bits in the array.

		private: // Disallow copies at base level
			BitArrayData(const BitArrayData&);
			BitArrayData &operator=(const BitArrayData&);
		};

		//---------------------------------------------------------------------------
		//---------------------------------------------------------------------------
		class BitArray : public BitArrayData {
		public:
			//! Default (empty) constructor.
			BitArray(): BitArrayData() {
			}

			//! Preallocate an array of the specified size.
			BitArray(int nBits): BitArrayData(nBits) {
			}

			//! Use an existing C++ array for storage.
			BitArray (int *array, int nBits, bool rflg = true)
				: BitArrayData(array, nBits, rflg) {
			}

			//! Makes a copy of another array.
			BitArray(BitArray const &rhs): BitArrayData() {
				copy(rhs);
			}
			BitArray(BitArrayData const &rhs): BitArrayData() {
				copy(rhs);
			}

			//! Copy the other array.
			BitArray &operator=(BitArray const &rhs) {
				copy(rhs);
				return *this;
			}
			BitArray &operator=(BitArrayData const &rhs) {
				copy(rhs);
				return *this;
			}

			//! Frees the underlying C++ array if we own it.
			virtual ~BitArray() {
			}

			//! Set the initial size of the array.
			void alloc(int nBits) {
				_array.alloc(bitsToInt(nBits));
				_numBits = nBits;
			}

			//! Changes the size of the array.
			void resize(int nBits) {
				_array.resize(bitsToInt(nBits));
				_numBits = nBits;
			}

			//! Empty the array.
			void clear() {
				_array.clear();
				_numBits = 0;
			}

			//! Obtain access to the underlying C++ array.
			const int *getBuffer() const {
				return _array.getBuffer();
			}

			//! Obtain access to the underlying C++ array and optionally take ownership.
			int *getBuffer(int take = false) {
				return _array.getBuffer(take);
			}

			//! Use the specified C++ array.
			void setBuffer(int *array, int nBits, bool rflg) {
				_array.setBuffer(array, bitsToInt(nBits), rflg);
				_numBits = nBits;
			}

			//! Access a particular element in the array.
			const int &operator[](int idx) const {
				return _array[idx];
			}

			//! Access a particular element in the array.
			int &operator[](int idx) {
				return _array[idx];
			}

			//! Set or clear a particular bit in the array.
			void setBit(int idx, bool bit) {
#ifdef DEBUG
				_checkBitBounds(idx);
#endif
				int &word = _array[idx/bitsPerInt];
				int  mask = 1 << (idx % bitsPerInt);

				word = (word & ~mask);
				if (bit)
					word |= mask;
			}
		};
	}
}

