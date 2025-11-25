/*************************************************************************\    
* (c) Copyright 2003-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
** This template class is a special associative container where the key for insertion/retrieval is a BitMask object
** It acts as if it stored its data on a per-bit basis but allows to retrieve very easilly all the bits that share 
** the same value.
**
** @code
** BitMaskMemory<int> bmm;
** BitMask primeBm = "2,3,5,7,11,13,17,19,23,29,31,37,41,43,47"; // prime bit# < 50
** bmm.assign (primeBm, 3);
** for (BitMaskMemory<int>::iterator it = bmm.iterate();
**      !it.atEnd();
**      ++it) {
**		std::cout << "bit: " << it.bit() << " value: " << it.data() << std::endl;
** }
** BitMask lookupBm = "10-40"; // this defines a subset that we will lookup on
** for (BitMaskMemory<int>::iterator it = bmm.find(lookupBm);
**      !it.atEnd();
**      ++it) {
**		std::cout << "bit: " << it.bit() << " value: " << it.data() << std::endl;
** }
** @endcode
**
** @see <b>/sapphire/lib/bitmask/test/BitMaskMemoryTest.cpp</b>
** @see BitMask BitMaskMemory::iterator
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include <vector>
#include <iostream>
#include "BitMask.h"

namespace LTXC
{
	namespace Cosmos {

		template<typename T> class BitMaskMemory {
		private:
			//! the internal entry type
			class _EntryType {
				BitMask _bMsk; //!< the bitmask for which the 'data' is set
				T       _data; //!< the value associated with the bitmask
			public:
				~_EntryType() {
				}
				_EntryType(const BitMask &m, const T &d): _bMsk(m), _data(d) {
				}
				_EntryType(const _EntryType &rhs): 
					_bMsk(rhs._bMsk), _data(rhs._data) {
				}
				_EntryType &operator=(const _EntryType &rhs) {
					if (this != &rhs) {
						_bMsk = rhs._bMsk; 
						_data = rhs._data;
					}
					return *this;
				}
				void setData(T &d) { _data = d; }
				void clrBMsk()                 { _bMsk  = 0; }
				void setBMsk(const BitMask &m) { _bMsk  = m; }
				void subBMsk(const BitMask &m) { _bMsk -= m; }
				void addBMsk(const BitMask &m) { _bMsk += m; }
				const BitMask &getBMsk() const { return _bMsk; }
				const T       &getData() const { return _data; }
			};
 			typedef std::vector<_EntryType *> Storage; //!< the storage area type
			typedef typename Storage::const_iterator StoreConstItr; 
			typedef typename Storage::iterator StoreItr; 
			Storage _store; //!< the storage area itself

		public:
			/** This iterator is used to retrieve all (or some) of the data of the BitMaskMemory
			 ** @see BitMaskMemory::iterator BitMaskMemory::iterate BitMaskMemory::find
			 **/
			class iterator {
				friend class BitMaskMemory<T>; //!< declared friend to access private c'tors
				const BitMaskMemory<T> &_myBMM; //!< the BitMaskMemory we are iterating on
				const BitMask       *_lkupBMsk; //!< if non-0, the bitmask we are doing the 'find' on

				bool    _iPerVal; //!< true if the iterator was got using the *PerValue() methods
				StoreConstItr _it; //!< our internal iterator on the vector container
				BitMask _curBMsk; //!< the intersection with the find-bitmask and the current location of _it
				BitMask::iterator _curBMItr; //!< our internal iterator on the current bitmask

				//! constructor used by find()
				iterator(BitMaskMemory<T> const &myBMM, BitMask const &lookupMask, bool perValueIterator) 
					: _myBMM(myBMM), _lkupBMsk(&lookupMask), _iPerVal(perValueIterator), _it(_myBMM._store.begin()) {
					const StoreConstItr end(_myBMM._store.end());
					while (_it != end) {
						if (_lkupBMsk->hasIntersect((*_it)->getBMsk())) {
							_curBMsk  = *_lkupBMsk;
							_curBMsk &= (*_it)->getBMsk();
							break;
						}
						++_it;
					}
					if (_it != end)
						_curBMItr = _curBMsk.begin();
				}
				//! constructor used by iterate()
				iterator(BitMaskMemory<T> const &myBMM,  bool perValueIterator)
					: _myBMM(myBMM), _lkupBMsk(0), _iPerVal(perValueIterator), _it(_myBMM._store.begin()) {
					const StoreConstItr end(_myBMM._store.end());
					while (_it != end && !((*_it)->getBMsk().any())) {
						++_it;
					}
					if (!_iPerVal && _it != end)
						_curBMItr = (*_it)->getBMsk().begin();
				}
				iterator &operator=(iterator const &); //!< disallow
			public:
				//! copy c'tor
				iterator(iterator const &rhs):
					_myBMM(rhs._myBMM), _lkupBMsk(rhs._lkupBMsk), _it(rhs._it), 
					_curBMsk(rhs._curBMsk), _curBMItr(rhs._curBMItr) {
				}
				~iterator() {
				} //! Destructor

				//! Pre increment operator (post increment is not provided because it's slower)
				iterator &operator++() {
					const StoreConstItr end(_myBMM._store.end());
					if (_it != end) {
						if (_iPerVal || (++_curBMItr).atEnd()) {
							// reached the end of curr BitMask... get next one
							for (++_it; _it != end; ++_it) {
								if (_lkupBMsk) {
									if (_lkupBMsk->hasIntersect((*_it)->getBMsk())) {
										_curBMsk  = *_lkupBMsk;
										_curBMsk &= (*_it)->getBMsk();
										break;
									}
								}
								else if ((*_it)->getBMsk().any()) 
									break;
							}
							if (!_iPerVal && _it != end)
								_curBMItr = ((_lkupBMsk) ? _curBMsk : (*_it)->getBMsk()).begin();
						}
					}
					return *this;
				}
				//! returns the current bit# of the iterator 
				//! @warning not to use with findPerValue and findPerValue (returns -1 in these cases)
				int bit() const { 
					return (_iPerVal) ? -1 : *_curBMItr; }
				//! returns the current data of the iterator
				const T &data() { 
					return (*_it)->getData(); }
				//! returns the BitMask of all the bits that share the same value (to use with findPerValue and findPerValue)
				const BitMask &bitMask() { 
					return (_lkupBMsk) ? _curBMsk : (*_it)->getBMsk(); }
				//! returns true when iterator is at the end (works better than comparing to .end()!
				bool atEnd() { 
					return _it == _myBMM._store.end(); }
			};

			//! returns an iterator that will iterate per bit set in the intersection of the lookupBitMask the BitMaskMemory
			iterator find(BitMask const &lookupBitMask) { return  iterator(*this, lookupBitMask, false); }
			//! returns an iterator that will iterate per different values on the intersection of the lookupBitMask and BitMaskMemory
			iterator findPerValue(BitMask const &lookupBitMask) { return  iterator(*this, lookupBitMask, true); }
			//! returns an iterator that will iterate on all the bits set in the BitMaskMemory
			iterator iterate() { return  iterator(*this, false); }
			//! returns an iterator that will iterate on all the different values in the BitMaskMemory
			iterator iteratePerValue() { return  iterator(*this, true); }
			//! assigns the same value to all bits set in bitMask
			void assign(BitMask const &bMask, T value) {
				const StoreItr itrEnd(_store.end());
				for(StoreItr itr(_store.begin()); itr != itrEnd; ++itr) {
					_EntryType *entry(*itr);
					if (bMask.fullyContains(entry->getBMsk())) { // Replace entry.
						entry->setBMsk(bMask);
						entry->setData(value);
					}
					else if (entry->getData() == value) entry->addBMsk(bMask); // Same data, accumulate bitMask.
					else { // Not found, subtract bitmask and continue to next element.
						// NOTE:: BitMask Intersection checking versus subtraction is same cost.
						//   However if check is true, the subtraction is done, for 2X the time.
						//   Skip the check and do the subtraction. It is non-destructive if no overlap.
						entry->subBMsk(bMask);
						continue;
					}
					// Found element, see if any remaining elements can be merged into this one.
					//  This can leave empty entries, but they will be reused on next assign.
					//  It is much cheaper to allow this rather than entry deletion.
					while (++itr != itrEnd) 
						if ((*itr)->getBMsk().any()) {
							if ((*itr)->getData() == value) {
								entry->addBMsk((*itr)->getBMsk());
								(*itr)->clrBMsk();
							}
							else (*itr)->subBMsk(bMask);
						}
					return;
				}
				_store.push_back(new _EntryType(bMask, value));
			}
			//! clears the BitMaskMemory structure
			//! @warning will NOT DELETE the stored type T (in case T is a pointer)
			void clear() {
				const StoreConstItr itrEnd(_store.end());
				for(StoreConstItr itr(_store.begin()); itr != itrEnd; ++itr)
					delete *itr; // delete the _EntryType object
				_store.clear();
			}
			//! erase an entry in the BitMaskMemory structure
			void clear(T value) {
				const StoreConstItr itrEnd(_store.end());
				for(StoreConstItr itr(_store.begin()); itr != itrEnd; ++itr)
					if ((*itr)->getData() == value) {
						(*itr)->clrBMsk(); // clear the bitMask.
						return;
					}
			}
			//! erase all entries but do not delete memory.
			void erase() {
				const StoreConstItr itrEnd(_store.end());
				for(StoreConstItr itr(_store.begin()); itr != itrEnd; ++itr)
					(*itr)->clrBMsk(); // clear the bitMask.
			}

			void print(std::ostream &ostr) const {
				int i = 0;
				const StoreConstItr itrEnd(_store.end());
				for (StoreConstItr itr(_store.begin()); itr != itrEnd; ++itr, ++i) {
					ostr << "Elem[" << i << "]:" << (*itr)->getBMsk() << std::endl; 
					if ((*itr)->getBMsk().any()) ostr << "  Data:" << (*itr)->getData() << std::endl;
				}
			}
			BitMaskMemory() {
			}
			virtual ~BitMaskMemory () { 
				clear(); }
			BitMaskMemory(const BitMaskMemory &rhs) {
				const StoreConstItr itrEnd(rhs._store.end());
				for(StoreConstItr itr(rhs._store.begin()); itr != itrEnd; ++itr) 
					if ((*itr)->getBMsk().any())
						_store.push_back(new _EntryType(*(*itr)));
			} 
			BitMaskMemory &operator=(const BitMaskMemory &rhs) {
				if (this != &rhs) {
					erase();
					const StoreConstItr itrEnd(rhs._store.end());
					for(StoreConstItr itr(rhs._store.begin()); itr != itrEnd; ++itr)
						if ((*itr)->getBMsk().any())
							assign((*itr)->getBMsk(), (*itr)->getData());
				}
				return *this;
			} 
		};
	}
}

