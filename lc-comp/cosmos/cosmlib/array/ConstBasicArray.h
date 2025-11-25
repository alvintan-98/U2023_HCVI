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
 * @class LTXC::Cosmos::ConstBasicArray
 * @brief An extension of BasicArray providing a matching const array template definition.
 *
 * Similar to the BasicArray except that only performs data copies when explicitly requested. 
 * The ConstArray can be automatically wrap a BasicArray, on the call-stack, taking non-ownership 
 * reference of the parent data.
 *
 * Intent for ConstBasicArray is that the data itself is const, not necessarily the array.
 * The array becomes const (cannot be resized) if the object itself is a 'const' object.
 *
 * This class is useful for storing simple types. It may not be suitable for storing 
 * complex types because it does not make deep copies.
 *
 * @sa LTXC::Cosmos::BasicArray
 * @{
 * @ingroup CosmLib 
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "BasicArray.h"

namespace LTXC
{
	namespace Cosmos {

		/** @class LTXC::Cosmos::ConstBasicArray */
		template <class T> class ConstBasicArray : public BasicArrayData<T> {
			typedef BasicArrayData<T> MyDType;
			const T *_array;	//!< Underlying C++ array.
		public:
			//! Default (empty) constructor.
			ConstBasicArray(): 
				MyDType(), _array(0) {
			}

			//! Use an existing C++ array for storage.
			ConstBasicArray(const T *array, int sz, bool rflg = true):
				MyDType(), _array(array) {
				MyDType::setInfo(sz, rflg);
			}

			//! Reference / Copy / Take ownership of another similar DataType array.
            enum CreateType { Copy, Take, Reference };
		    ConstBasicArray(ConstBasicArray<T> &rhs, enum CreateType tflg = Reference):
				MyDType(), _array(0) {
				if (tflg==Take) take(rhs);
				else if (tflg==Reference) setBuffer(rhs.getBuffer(), rhs.size(), false);
				else if (rhs.size() > 0) {
					_array = MyDType::allocate(rhs.size());
					copyArray(_array, rhs.getBuffer(), MyDType::size());
				}
			}

			//! Wrap a non-const array.
			ConstBasicArray(const BasicArray<T> &rhs):
				MyDType(), _array(rhs.getBuffer()) {
				MyDType::setInfo(rhs.size(), false);
			}

			//! Reference / copy another array.
		    ConstBasicArray(const ConstBasicArray<T> &rhs, bool rflg=true):
				MyDType(), _array(0) {
				if (rflg) setBuffer(rhs.getBuffer(), rhs.size(), false);
				else if (rhs.size() > 0) {
					T *ptr(MyDType::allocate(rhs.size()));
					copyArray(ptr, rhs.getBuffer(), MyDType::size());
					_array = ptr;
				}
			}

			~ConstBasicArray() {
				if (MyDType::ownsBuffer()) 
					delete[] _array;
			}

			//! Makes a copy of another similar DataType array.
			ConstBasicArray<T> &operator=(const MyDType &rhs) {
				if (this != &rhs) {
					clear();
					if (rhs.size() > 0) {
						T *ptr(MyDType::allocate(rhs.size()));
						copyArray(ptr, rhs.getBuffer(), MyDType::size());
						_array = ptr;
					}
				}
				return *this;
			}

			//! Copy the other array.
			ConstBasicArray<T>& operator=(const ConstBasicArray<T> &rhs) {
				if (this != &rhs) {
					clear();
					if (rhs.size() > 0) {
						T *ptr(MyDType::allocate(rhs.size()));
						copyArray(ptr, rhs.getBuffer(), MyDType::size());
						_array = ptr;
					}
				}
				return *this;
			}

			void take(ConstBasicArray<T> &rhs) {
				if (!rhs.ownsBuffer())
					COSMOS_THROW(IllegalState, "ConstBasicArray::take() ownership error", "");

				if (this == &rhs) return;
				_array = rhs._array;
				MyDType::takeOwnership(rhs);
			}

			void take(BasicArray<T> &rhs) {
				if (!rhs.ownsBuffer())
					COSMOS_THROW(IllegalState, "ConstBasicArray::take(nonConst) ownership error", "");

				_array = rhs.getBuffer();
				MyDType::takeOwnership(rhs);
			}

			//! Empty the array.
			void clear() {
				if (MyDType::ownsBuffer()) 
					delete[] _array;

				MyDType::setInfo(0,false);
				_array = 0;
			}

			//! Obtain access to the underlying C++ array.
			const T *getBuffer() const {
				return _array;
			}

			//! Obtain access to the underlying C++ array and optionally own it.
			const T *getBuffer(int tflg = false) {
				if (tflg && _array) {
					if (!MyDType::ownsBuffer())
						COSMOS_THROW(IllegalState, "ConstBasicArray::getBuffer() ownership error", "");

					MyDType::releaseOwnership();
				}
				return _array;
			}

			//! Use the specified C++ array.
			void setBuffer(const T *array, int sz, bool rflg) {
				if (_array && (_array != array))
					COSMOS_THROW(IllegalState, "ConstBasicArray::setBuffer() already allocated buffer", "");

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
		};
	}
}
/** @} */
