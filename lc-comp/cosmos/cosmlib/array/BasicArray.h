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
 * @class LTXC::Cosmos::BasicArray
 * @brief A templated array definition supporting ownership and size management.
 *
 * A simple wrapper around a C++ array which permits ownership management, where it 
 * can reference pre-allocated memory or create its own (owned) memory.
 * For owned arrays (default on an empty BasicArray) it supports size management and 
 * automatic free'ing when the object goes out of scope.
 * For non-owned memory, resize triggers memory copy and ownership of new memory contents.
 * Using non-owned memory setup, BasicArray allows sub-sectioning larger memory structures 
 * so sections can be passed to around without the knowledge of the origin of the 
 * memory storage, the need to copy data.
 *
 * This class is useful for storing simple types. It may not be suitable for storing 
 * complex types because it does not make deep copies.
 *
 * @sa LTXC::Cosmos::ConstBasicArray
 * @{
 * @ingroup CosmLib 
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <sstream>
#include "Traits.h"
#include "cosmlib/exception/Exceptions.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>


namespace LTXC
{
	namespace Cosmos {

		template <class T> void copyArray(T *dest, const T *src, int count) {
			// The compiler will optimize away this "if" statement and the
			// unused branch when instantiating the template for type <T>.

			if constexpr (TypeTraits<T>::useBitCopy)
				memcpy(dest, src, sizeof(T)*count);
			else
				for (int i = 0; i < count; ++i)
					dest[i] = src[i];
		}

		template <class T> void clearArray(T *dest, int count) {
			// This does not need to do anything for non built-in types
			// because they have a default constructor which will initialize
			// each array element for us. (Non built-in types must have a
			// default constructor or otherwise we would not be able to call
			// new[] on them.)

			if constexpr (TypeTraits<T>::useBitCopy)
				memset(dest, 0, sizeof(T)*count);
		}

		//-------------------------------------------------------------
		// Protected sub-class of the BasicArray and ConstBasicArray 
		//  separating data contents from the exposed array interface.
		template <class T> class BasicArrayData {
		public:
			int        size() const { return _size; }     //! How big is the array?
			bool ownsBuffer() const { return _release; } //! Do we own the array?

			//! Obtain access to the underlying C++ array.
			virtual const T *getBuffer() const =0;

			/// For unitary test only
			static void dump();

		private: // Our data is private.

			int  _size;		//!< The number of elements in the C++ array.
			bool _release;	//<! True if we own the C++ array.

		protected: // Construction is only from subclass types.
			BasicArrayData() : _size(0), _release(false) { }
			virtual ~BasicArrayData() { } 

			void setInfo(int s, bool r) {
				_size     = s;
				_release  = r;
			}

			void takeOwnership(BasicArrayData<T> &rhs) {
				_size    = rhs._size;
				_release = rhs._release;
				rhs.releaseOwnership();
			}

			void releaseOwnership() {
				_release = false;
			}

			bool checkFit(int newSize) {
				return (newSize <= _size);
			}

			//! Ensure the index is within the bounds of the array.
			void checkBounds(int idx) const {
				if (idx < 0 || idx >= _size) {
					std::ostringstream detail;
					detail << "index[" << idx << "] is invalid. Valid range is: [0.." << _size-1 << "]";
					COSMOS_THROW(OutOfBounds, "BasicArray index out of bounds", detail.str());
				}
			}
			
			T *allocate(int sz) {
				_size    = sz;
				_release = true;

				return new T[sz]; 
			}

		private: // Disallow copies of baseclass.
			BasicArrayData(const BasicArrayData&);
			BasicArrayData &operator=(const BasicArrayData&);
		};

		//--------------------------------------------------------------------
		//--------------------------------------------------------------------
		/** @class LTXC::Cosmos::BasicArray */
		template <class T> class BasicArray : public BasicArrayData<T> {
			typedef BasicArrayData<T> MyDType;
			T   *_array;	//!< Underlying C++ array.
		public:
			//! Default (empty) constructor.
			BasicArray(): 
				MyDType(), _array(0) {
			}

			//! Preallocate an array of the specified size.
			BasicArray(int sz): 
				MyDType(), _array(MyDType::allocate(sz)) {
				clearArray(_array, MyDType::size());
			}

			//! Use an existing C++ array for storage.
			BasicArray(T *array, int sz, bool rflg = true):
				MyDType(), _array(array) {
				MyDType::setInfo(sz, rflg);
			}

			//! Take ownership of another similar DataType array.
			/** Exception if RHS does not own array. */
			BasicArray(BasicArray<T> &rhs, bool tflg): 
				MyDType(), _array(0) {
				if (tflg) take(rhs);
				else if (rhs.size() > 0) {
					_array = MyDType::allocate(rhs.size());
					copyArray(_array, rhs.getBuffer(), MyDType::size());
				}
			}

			//! Makes a copy of another similar DataType array.
			BasicArray(const MyDType &rhs): 
				MyDType(), _array(0) {
				if (rhs.size() > 0) {
					_array = MyDType::allocate(rhs.size());
					copyArray(_array, rhs.getBuffer(), MyDType::size());
				}
			}

			//! Makes a copy of another array.
			BasicArray(const BasicArray<T> &rhs): 
				MyDType(), _array(0) {
				if (rhs.size() > 0) {
					_array = MyDType::allocate(rhs.size());
					copyArray(_array, rhs.getBuffer(), MyDType::size());
				}
			}

			//! Release contents if we have ownership.
			~BasicArray() { 
				if (MyDType::ownsBuffer()) 
					delete[] _array;
			}

			//! Makes a copy of another similar DataType array.
			BasicArray<T> &operator=(const MyDType &rhs) {
				if (this != &rhs) {
					clear();
					if (rhs.size() > 0) {
						_array = MyDType::allocate(rhs.size());
						copyArray(_array, rhs.getBuffer(), MyDType::size());
					}
				}
				return *this;
			}

			//! Copy the other array.
			BasicArray<T> &operator=(const BasicArray<T> &rhs) {
				if (this != &rhs) {
					clear();
					if (rhs.size() > 0) {
						_array = MyDType::allocate(rhs.size());
						copyArray(_array, rhs.getBuffer(), MyDType::size());
					}
				}
				return *this;
			}

			//! Take ownership of another similar DataType array.
			/** Exception if already has content or RHS does not own array. */
			void take(BasicArray<T> &rhs) {
				if (!rhs.ownsBuffer())
					COSMOS_THROW(IllegalState, "BasicArray::take() ownership error", "");
				if (_array)
					COSMOS_THROW(IllegalState, "BasicArray::take() already allocated buffer", "");

				if (this == &rhs) return;
				_array = rhs._array;
				takeOwnership(rhs);
			}

			//! Empty the array.
			void clear() {
				if (MyDType::ownsBuffer()) 
					delete[] _array;

				MyDType::setInfo(0,false);
				_array = 0;
			}

			//! Set the initial size of the array.
			/** Exception if already has content. */
			void alloc(int sz) {
				if (_array)
					COSMOS_THROW(IllegalState, "BasicArray::alloc() already allocated buffer", "");

				_array = MyDType::allocate(sz);
				clearArray(_array, MyDType::size());
			}

			//! Changes the size of the array, making copy and ownership if growth needed.
			void resize(int sz) {
				if (MyDType::checkFit(sz)) return; // Fits with no change needed.
				else if (!_array) {
					_array = MyDType::allocate(sz);
					clearArray(_array, MyDType::size());
				}
				else {
					T *prevArr = _array;
					int prevSz = MyDType::size();
					bool ownsP = MyDType::ownsBuffer();

					_array  = MyDType::allocate(sz);
					copyArray(_array, prevArr, prevSz);
					clearArray(&_array[prevSz], MyDType::size() - prevSz);

					if (ownsP) { // Free prior buffer memory if we own it.
						delete[] prevArr;
					}
				}
			}

			//! Obtain access to the underlying C++ array.
			const T *getBuffer() const { 
				return _array; 
			}

			//! Obtain access to the underlying C++ array and optionally take ownership.
			T *getBuffer(int tflg = false) {
				if (tflg && _array) {
					if (!MyDType::ownsBuffer())
						COSMOS_THROW(IllegalState, "BasicArray::getBuffer() ownership error", "");

					MyDType::releaseOwnership();
				}
				return _array;
			}

			//! Use the specified C++ array.
			void setBuffer(T *array, int sz, bool rflg) {
				if (_array && (_array != array))
					COSMOS_THROW(IllegalState, "BasicArray::setBuffer() already allocated buffer", "");

				_array = array;
				MyDType::setInfo(sz, rflg);
			}

			//! Access a particular element in the array.
			const T &operator[](int idx) const {
#ifdef DEBUG
				MyDType::checkBounds(idx);
#endif // DEBUG
				return _array[idx];
			}

			//! Access a particular element in the array.
			T &operator [](int idx) {
#ifdef DEBUG
				MyDType::checkBounds(idx);
#endif // DEBUG
				return _array[idx];
			}
		};
	}
}
/** @} */
