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
 * A simple wrapper around an array of const boolean bits. The
 * array memory is automatically freed when the object goes out
 * of scope.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "BitArray.h"

namespace LTXC
{
	namespace Cosmos {

		// Wrap a BitArray (privately so all interfaces become const.
		class ConstBitArray : public BitArrayData {
		public:
			//! Default (empty) constructor.
			ConstBitArray(): BitArrayData() {
			}

			//! Use an existing C++ array for storage.
			ConstBitArray(int *array, int nBits, bool rflg = true)
				: BitArrayData(array, nBits, rflg) {
			}

			//! Makes a copy of another array.
			ConstBitArray(BitArray const &rhs): BitArrayData() {
				copy(rhs);
			}
			ConstBitArray(ConstBitArray const &rhs): BitArrayData() {
				copy(rhs);
			}

			//! Copy the other array.
			ConstBitArray &operator=(BitArray const &rhs) {
				copy(rhs);
				return *this;
			}
			ConstBitArray &operator=(ConstBitArray const &rhs) {
				copy(rhs);
				return *this;
			}

			//! Frees the underlying C++ array if we own it.
			~ConstBitArray() {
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
			const int *getBuffer(int take = false) {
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
		};
	}
}

