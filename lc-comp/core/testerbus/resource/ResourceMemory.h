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

#include <vector>
#include <iostream>
#include "ResourceCache.h"
#include "RsrcItemIter.h"
#include "SitelessHwResource.h"

namespace LTXC
{
	namespace Core {
		/**
		 * This template class is a special associative container where the key for insertion/retrieval is a Resource
		 * It acts as if it stored its data on a per-resource basis but allows to retrieve very easilly all the resources
		 * that share the same value.  This is a copy/rebuild of the BitMaskMemory object.
		 *
		 * @code
		 * ResourceMemory<int> rom;
		 * BitMask primeBm = "2,3,5,7,11,13,17,19,23,29,31,37,41,43,47"; // prime bit# < 50
		 * ResourceGroup primeGroup = ResourceManager::Reference().createGroup("PrimeRsrcs", primeBm);
		 * Resource primeRsrcs(primeGroup);
		 * rom.assign (primeRsrcs, 3);
		 * for (ResourceMemory<int>::iterator it = rom.iterate();
		 *      !it.over();
		 *      ++it) {
		 *		std::cout << "Resource: " << it.bit() << " value: " << it.data() << std::endl;
		 * }
		 * BitMask lookupBm = "10-40"; // this defines a subset that we will lookup on
		 * ResourceGroup lookupGroup = ResourceManager::Reference().createGroup("LookUpGroup", lookupBm);
		 * Resource lookupRsrcs(lookupGroup);
		 * for (ResourceMemory<int>::iterator it = rom.find(lookupRsrcs);
		 *      !it.over();
		 *      ++it) {
		 *		std::cout << "Resource: " << it.bit() << " value: " << it.data() << std::endl;
		 * }
		 * @endcode
		 *
		 * @see <b>/sapphire/hw/resource/test/ResourceMemoryTest.cpp</b>
		 * @see Resource ResourceMemory::iterator
		 */
		template <class T, class R> class ResourceMemBase {
		private:
			/** the internal entry type **/
			class _EntryType {
				R _rsrc; //!< the Resource storage type for which the 'data' is set
				T _data; //!< the value associated with the Resource
			public:
				~_EntryType() {
				}
				_EntryType(const Resource &r, const T &d): _rsrc(r), _data(d) {
				}
				_EntryType(const _EntryType &rhs): 
					_rsrc(rhs._rsrc), _data(rhs._data) {
				}
				_EntryType &operator=(const _EntryType &rhs) {
					if (this != &rhs) {
						_rsrc = rhs._rsrc; 
						_data = rhs._data;
					}
					return *this;
				}
				void setData(const T &d) { _data = d; }
				void clrRsrc()                  { _rsrc.clear(); }
				void setRsrc(const Resource &r) { _rsrc  = r; }
				void subRsrc(const Resource &r) { _rsrc -= r; }
				void addRsrc(const Resource &r) { _rsrc += r; }
				const Resource &getRsrc() const { return _rsrc; }
				const T        &getData() const { return _data; }
			};
			typedef std::vector<_EntryType *> Storage; //!< the storage area type
			typedef typename Storage::const_iterator StoreConstItr; 
			typedef typename Storage::iterator StoreItr; 
			Storage _storage; //!< the storage area itself

		public:

			/** This iterator is used to retrieve all (or some) of the data of the RsrcMaskMemory
			 ** @see RsrcMaskMemory::iterator RsrcMaskMemory::iterate RsrcMaskMemory::find
			 **/
			class iterator {
				friend class ResourceMemBase<T,R>; //< declared friend to access private c'tors
				friend class ResourceMemBase<T,R>::AttributePusher;
				const ResourceMemBase<T,R> & _myROM; //< the ResourceMemory we are iterating on
				const Resource          * _lkupRsrc; //< if non-0, the Resource we are doing the 'find' on

				bool _iPerVal;	//< Iteration type.
				StoreConstItr _it; //< our internal iterator on the vector container
				R             _currRsrc; //< the current iteration rsrc
				RsrcItemIter  _currRItr; //< our internal per-Rsrc iterator on the current Resource

				// constructor used by find()
			iterator(const ResourceMemBase<T,R> &myROM, const Resource &r, bool perValItr)
					: _myROM(myROM), _lkupRsrc(&r), _iPerVal(perValItr), _currRItr(_currRsrc) {
					const StoreConstItr end(_myROM._storage.end());
					for(_it = _myROM._storage.begin(); _it != end; ++_it) {
						_currRsrc = (*_it)->getRsrc(); // Get the current elemRsrc 
						if (_currRsrc.hasIntersect(*_lkupRsrc)) {
							_currRsrc &= *_lkupRsrc;
							break;
						}
					}
					if (!_iPerVal && (_it != end))
						_currRItr = RsrcItemIter(_currRsrc);
				}

				// constructor used by iterate()
			iterator(const ResourceMemBase<T,R> & myROM, bool perValItr)
					: _myROM(myROM), _lkupRsrc(0), _iPerVal(perValItr), _currRItr(_currRsrc) {
					const StoreConstItr end(_myROM._storage.end());
					for(_it = _myROM._storage.begin(); _it != end; ++_it) {
						_currRsrc = (*_it)->getRsrc(); // Get the elemRsrc adjusted for current siteMask
						if (_currRsrc.any()) break;
					}
					if (!_iPerVal && (_it != end))
						_currRItr = RsrcItemIter(_currRsrc);
				}
				iterator &operator=(iterator const &rhs); //!< disallow

			public:
				// copy c'tor
				iterator (const iterator &rhs):
					_myROM(rhs._myROM), _lkupRsrc(rhs._lkupRsrc), _iPerVal(rhs._iPerVal),
					_it(rhs._it), _currRsrc(rhs._currRsrc), _currRItr(rhs._currRItr) {
				}
				~iterator() {
				}
				// Pre increment operator (post increment is not provided because it's slower)
				iterator &operator++() {
					const StoreConstItr end(_myROM._storage.end());
					if (_it != end) 
						if (_iPerVal || (++_currRItr).atEnd()) {
							// reached the end of curr Rsrc... get next one
							for (++_it; _it != end; ++_it) {
								_currRsrc = (*_it)->getRsrc(); // Get the elemRsrc adjusted for current siteMask
								if (_currRsrc.any()) {
									if (!_lkupRsrc) break;
									else if (_currRsrc.hasIntersect(*_lkupRsrc)) {
										_currRsrc &= *_lkupRsrc;
										break;
									}
								}
							}
							if (!_iPerVal && (_it != end))
								_currRItr = RsrcItemIter(_currRsrc);
						}
					return *this;
				}
				// returns the Resource of the current iteration, 
				//  For perPinIteration,   this is a   Resource of the individual Resource.
				//  For perValueIteration, this is the Resource of the intersection
				const Resource &getResource() { 
					if (!_iPerVal) return *_currRItr;
					return _currRsrc;
				}
				// returns the current data of the iterator
				const T &data() { 
					return (*_it)->getData(); 
				}
				// returns true when iterator is at the end (works better than comparing to .end()!
				bool atEnd() { 
					return _it == _myROM._storage.end(); 
				}
			};

			// returns an iterator that will iterate per RsrcItem set in the intersection of the lookupRsrc and ResourceMemory
			iterator find(Resource const &lkupRsrc) const { return iterator(*this, lkupRsrc, false); }
			// returns an iterator that will iterate per different values on the intersection of the lookupRsrc and ResourceMemory
			iterator findPerValue(Resource const &lkupRsrc) const { return iterator(*this, lkupRsrc, true); }
			// returns an iterator that will iterate on all the RsrcItems in the ResourceMemory
			iterator iterate() const { return iterator(*this, false); }
			// returns an iterator that will iterate on all the different values in the ResourceMemory
			iterator iteratePerValue() const { return iterator(*this, true); }
			// assigns the same value to all Rsrcs
			void assign (const Resource &rsrc, const T &value) {
				R rsrcStore(rsrc); // make sure that we take only currently active items
				const StoreItr itrEnd(_storage.end());
				for(StoreItr itr(_storage.begin()); itr != itrEnd; ++itr) {
					_EntryType *entry(*itr);
					if (rsrcStore.fullyContains(entry->getRsrc())) {
						entry->setData(value); // New data fully encompasses existing entry, replace it.
						entry->setRsrc(rsrcStore); 
					}
					else if (entry->getData() == value) {
						entry->addRsrc(rsrcStore); // Same data, accumulate rsrc.
					}
					else { // Not found, subtract resource and continue to next element.
						// NOTE:: BitMask Intersection checking versus subtraction is same cost.
						//   However if check is true, the subtraction is done, for 2X the time.
						//   Skip the check and do the subtraction. It is non-destructive if no overlap.
						entry->subRsrc(rsrcStore);
						continue;
					}
					// Found element, see if any remaining elements can be merged into this one.
					//  This can leave empty entries, but they will be reused on next assign.
					//  It is much cheaper to allow this rather than entry deletion.
					while (++itr != itrEnd) 
						if ((*itr)->getRsrc().any()) {
							if ((*itr)->getData() == value) {
								entry->addRsrc((*itr)->getRsrc()); // Merge values.
								(*itr)->clrRsrc();
							}
							else (*itr)->subRsrc(rsrcStore);
						}
					return;
				}
				// New element needed. Add it.
				_storage.push_back(new _EntryType(rsrcStore, value));
			}
			// clears the ResourceMemory structure
			// @warning will NOT DELETE the stored type T (in case T is a pointer)
			void clear() {
				const StoreConstItr itrEnd(_storage.end());
				for(StoreConstItr itr(_storage.begin()); itr != itrEnd; ++itr)
					delete (*itr); // delete the _EntryType 
				_storage.clear();
			}
			//! erase entry but do not delete memory.
			void clear(const T &value) {
				const StoreConstItr itrEnd(_storage.end());
				for(StoreConstItr itr(_storage.begin()); itr != itrEnd; ++itr)
					if ((*itr)->getData() == value) {
						(*itr)->clrRsrc();
						return;
					}
			}
			//! erase entry but do not delete memory.
			void clear(const Resource &rsrc) {
				R rsrcStore(rsrc); // make sure that we take only currently active items
				const StoreConstItr itrEnd(_storage.end());
				for(StoreConstItr itr(_storage.begin()); itr != itrEnd; ++itr)
					(*itr)->subRsrc(rsrcStore);	// Subtract is optimized with short circuit support.
			}
			//! erase all entries but do not delete memory.
			void erase() {
				const StoreConstItr itrEnd(_storage.end());
				for(StoreConstItr itr(_storage.begin()); itr != itrEnd; ++itr)
					(*itr)->clrRsrc(); // clear the bitMask.
			}
			//------------------------------------------------------------------
			//------------------------------------------------------------------
			// Validation helper methods, 
			// Subrtact all contained resources, any value.
			void subtractContents(R &rsrcStore) const {
				const StoreConstItr itrEnd(_storage.end());
				for(StoreConstItr itr(_storage.begin()); rsrcStore.any() && itr != itrEnd; ++itr)
					rsrcStore -= (*itr)->getRsrc();
			}
			// See if we have values for all resources, any value.
			bool fullyContains(R rsrcStore) const { // Take copy on stack for local modification.
				subtractContents(rsrcStore);
				return rsrcStore.empty(); // Nothing left, we full contain (have values for) the given resource.
			}
			//------------------------------------------------------------------
			// Subrtact all contained resources, specific value.
			void subtractContents(R &rsrcStore, const T &value) const {
				const StoreConstItr itrEnd(_storage.end());
				for(StoreConstItr itr(_storage.begin()); rsrcStore.any() && itr != itrEnd; ++itr)
					if ((*itr)->getData() == value)
						rsrcStore -= (*itr)->getRsrc();
			}
			// See if we have values for all resources
			bool fullyContains(R rsrcStore, const T &value) const { // Take copy on stack for local modification.
				subtractContents(rsrcStore, value);
				return rsrcStore.empty(); // Nothing left, we full contain (have values for) the given resource.
			}
			// See if we have any data
			bool empty() const {
				if (_storage.empty()) return true;
				const StoreConstItr itrEnd(_storage.end());
				for(StoreConstItr itr(_storage.begin()); itr != itrEnd; ++itr)
					if ((*itr)->getRsrc().any()) return false;
				return true;
			}
			//------------------------------------------------------------------
			//------------------------------------------------------------------
			void print(std::ostream &ostr) const {
				int i = 0;
				const StoreConstItr itrEnd(_storage.end());
				for(StoreConstItr itr(_storage.begin()); itr != itrEnd; ++itr, ++i) {
					ostr << "Elem[" << i << "]:" << (*itr)->getRsrc() << std::endl; 
					if ((*itr)->getRsrc().any()) ostr << "  Data:" << (*itr)->getData() << std::endl;
				}
			}
			ResourceMemBase(){}
			virtual ~ResourceMemBase() { 
				clear(); 
			}
			ResourceMemBase(const ResourceMemBase &rhs) {
				const StoreConstItr itrEnd(rhs._storage.end());
				for(StoreConstItr itr(rhs._storage.begin()); itr != itrEnd; ++itr) 
					if ((*itr)->getRsrc().any())
						_storage.push_back(new _EntryType(*(*itr)));
			}
			ResourceMemBase &operator=(const ResourceMemBase &rhs) {
				if (this != &rhs) {
					erase();
					const StoreConstItr itrEnd(rhs._storage.end());
					unsigned int i(0);
					for(StoreConstItr itr(rhs._storage.begin()); itr != itrEnd; ++itr, ++i)
						if ((*itr)->getRsrc().any()) {
							if (i < _storage.size()) *(_storage[i]) = *(*itr);
							else _storage.push_back(new _EntryType(*(*itr)));
						}
				}
				return *this;
			}

			typedef std::map<std::string, std::set<std::string> > AttributeMap;
			class AttributePusher {
				const AttributeMap *_saved; // Map saved on push.
				iterator &_itr; // Our itr to restore on pop.
			public:
				AttributePusher(iterator &itr, const AttributeMap &atMap): 
					_itr(itr), _saved(itr._currRsrc.pushAttributeMap(&atMap)) {}
				~AttributePusher() { 
					_itr._currRsrc.pushAttributeMap(_saved);
				}
			private: // Disallow copies of any kind and assure only used on the stack.
				void *operator new(size_t);
				void operator delete(void *);
				AttributePusher(AttributePusher const &);
				AttributePusher &operator=(AttributePusher const &);
			};
		};

		template <class T> class ResourceMemory         : public ResourceMemBase<T, ResourceCache> { 
		public:
			ResourceMemory(){ }
			virtual ~ResourceMemory() { }
		};

		template <class T> class SitelessResourceMemory : public ResourceMemBase<T, SitelessHwResource> { 
		public:
			SitelessResourceMemory(){ }
			virtual ~SitelessResourceMemory() { }
		};
	}
}
