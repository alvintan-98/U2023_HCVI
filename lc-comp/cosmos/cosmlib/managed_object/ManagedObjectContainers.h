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
#ifndef MANAGEDOBJECTCONTAINER_H  // solve the duplicate define problem when file got copied to /vobs/release...
#define MANAGEDOBJECTCONTAINER_H

/*! @file
This file contains a a set of Managed Object Containers:
 Managed object containers:

  A collection of containers used for explicit instance management of
  heap-memory created objects.  Existing examples of managed objects are:
   hw/ita/src/context/ContextMemory.h and derived objects
   hw/ita/src/driver/HwDriver.h       and derived objects
   hw/tester_bus/src/hwstate/HwCache.h             and derived objects

   Containers currently supported:  ** Add more as needed.
     ManagedObjectMap<key class, object class>   based on std::map
     ManagedObjectVector<object class>           based on std::vector
     ManagedObjectSet<object class>              based on std::set
     ManagedObjectPointer<object class>          a simple pointer object

   There are 2 public method requirements for a managed object.
    1=  obj->incRefCount() = increment object reference count.
    2=  obj->destroy()     = decrement object reference count and 
                             delete object if refCount <= 0

   NOTE:: It is recommended that the object destruction method be 
    private so that the object can only be deleted by the destroy method.
    This has an added benifit of:
      . The object can NOT be used in a smart-pointer which would result 
         in conflicts of ownership anyway.
      . The object can only be heap created, assuring consistent 
         usage of the data management.

   There are NO base-class requirements for the managed object, the 
    containers simply use these methods on the defined object class.

   An example structure of a managed object is:
     class myObj {
       private:
         int _refCount;
         ~myObj() {};  // Only deletable by destroy method.
       public:
         myObj(): _refCount(0) {}
         void incRefCount() { ++_refCount; }
         void destroy()     { if (--_refCount <=0) delete this; }
         int getRefCount() const { return _refCount; } // Not required.
     };

*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <set>
#include <map>
#include <vector>

namespace LTXC
{
	namespace Cosmos {

		template<typename K, typename T> class ManagedObjectMap {
		protected: // Allow insert / delete methods to be subclassed.
			typedef std::map<K,T*> ElemMap;
			typedef typename ElemMap::iterator iterator;
			ElemMap _map;
		public:
			typedef typename ElemMap::const_reverse_iterator const_reverse_iterator;
			typedef typename ElemMap::const_iterator const_iterator;
			typedef typename ElemMap::value_type     value_type;
			bool           empty() const { return  _map.empty(); };
			bool             any() const { return !_map.empty(); };
			unsigned int    size() const { return  _map.size(); };
			const_iterator begin() const { return  _map.begin(); };
			const_iterator   end() const { return  _map.end(); };
			const_reverse_iterator rbegin() const { return _map.rbegin(); };
			const_reverse_iterator   rend() const { return _map.rend(); };

			T *operator[](const K &key) const { return find(key); };
			bool    valid(const K &key) const { return find(key) != 0; }
			T *find(const K &key) const {
				const_iterator it(_map.find(key));
				if (it == _map.end()) return 0;
				return it->second;
			};

			virtual void insert(const K &key, T *rhs) {
				iterator it(_map.find(key));
				if (it == _map.end()) {
					if (rhs) rhs->incRefCount();
					_map[key] = rhs;
				}
				else if (rhs != it->second) {
					if (it->second != 0) it->second->destroy();
					if (rhs) rhs->incRefCount();
					it->second = rhs;
				}
			};
			virtual void erase(const K &key) {
				iterator it(_map.find(key));
				if (it != _map.end()) {
					if (it->second != 0) it->second->destroy();
					_map.erase(it);
				}
			};
			virtual void clear() {
				for(iterator it(_map.begin()); it != _map.end(); ++it)
					if (it->second != 0) it->second->destroy();
				_map.clear();
			};

			ManagedObjectMap() {};
			virtual ~ManagedObjectMap() { clear(); };

		private: // Disallow copies of any kind.
			ManagedObjectMap(const ManagedObjectMap&);
			ManagedObjectMap &operator=(const ManagedObjectMap&);
		};

		//-----------------------------------------------------------------------
		//-----------------------------------------------------------------------
		template<typename T> class ManagedObjectVector {
		protected: // Allow insert / delete methods to be subclassed.
			typedef std::vector<T*> ElemVec;
			typedef typename ElemVec::iterator iterator;
			ElemVec _vec;
		public:
			typedef typename ElemVec::const_reverse_iterator const_reverse_iterator;
			typedef typename ElemVec::const_iterator const_iterator;
			typedef typename ElemVec::value_type     value_type;
			bool           empty() const { return  _vec.empty(); };
			bool             any() const { return !_vec.empty(); };
			unsigned int    size() const { return  _vec.size(); };
			unsigned int capacity() const { return _vec.capacity(); };
			void reserve(unsigned int num) { _vec.reserve(num); };
			const_iterator begin() const { return  _vec.begin(); };
			const_iterator   end() const { return  _vec.end(); };
			const_reverse_iterator rbegin() const { return _vec.rbegin(); };
			const_reverse_iterator   rend() const { return _vec.rend(); };

			T* back()  const { return _vec.empty()?0:_vec.back();  };
			T* front() const { return _vec.empty()?0:_vec.front(); };
			T* operator[](unsigned int key) const { return find(key); }
			bool    valid(unsigned int key) const { return find(key) != 0; }
			T* find(unsigned int key) const { 
				return (_vec.size() <= key) ? 0 : _vec[key]; }

			virtual void push_back(T *rhs) {
				if (rhs) rhs->incRefCount();
				_vec.push_back(rhs);
			};
			virtual void pop_back() {
				if (!_vec.empty()) {
					T *obj(_vec.back());
					if (obj) obj->destroy();
					_vec.pop_back();
				}
			};
			virtual void insert(unsigned int key, T *rhs) {
				update(key,rhs); // Use update which fills with 0's.
			};
			virtual void erase(unsigned int key) {
				if (key < _vec.size()) {
					T *obj(_vec[key]); 
					if (obj) obj->destroy();
					_vec.erase(_vec.begin()+key);
				}
			};
			virtual void clear() { // Clear all contents, with table memory deletion.
				for(iterator it(_vec.begin()); it!=_vec.end(); ++it)
					if (*it) (*it)->destroy();
				_vec.clear();
			};
			virtual void erase() { // Clear all contents, without table memory deletion.
				while(!_vec.empty()) {
					_vec.back()->destroy();
					_vec.pop_back();
				}
			};

			// Non-standard grow and replace existing item.
			//  For insertions into fixed (ID) indexing lookup tables of managed 
			//   objects, like the ITA::InstrumentFactory HwDriver lookup tables.
			virtual void update(unsigned int key, T *rhs) { 
				for(unsigned int i(_vec.size()); i<=key; ++i) _vec.push_back(0);
				T *obj(_vec[key]);
				if (obj != rhs) {
					if (obj) obj->destroy();
					if (rhs) rhs->incRefCount();
					_vec[key] = rhs;
				}
			};

			ManagedObjectVector() {};
			virtual ~ManagedObjectVector() { clear(); }

			ManagedObjectVector(const ManagedObjectVector &rhs) {
				for(int i(0), mnum(rhs.size()); i<mnum; ++i)
					insert(i,rhs[i]);
			}

		private: // Disallow assignment copies.
			ManagedObjectVector &operator=(const ManagedObjectVector&);
		};

		//-----------------------------------------------------------------------
		//-----------------------------------------------------------------------
		template<typename T> class ManagedObjectSet {
		protected: // Allow insert / delete methods to be subclassed.
			typedef std::set<T*> ElemSet;
			typedef typename ElemSet::iterator iterator;
			ElemSet _set;
		public:
			typedef typename ElemSet::const_reverse_iterator const_reverse_iterator;
			typedef typename ElemSet::const_iterator const_iterator;
			bool           empty() const { return  _set.empty(); };
			bool             any() const { return !_set.empty(); };
			unsigned int    size() const { return  _set.size(); };
			const_iterator begin() const { return  _set.begin(); };
			const_iterator   end() const { return  _set.end(); };
			const_reverse_iterator rbegin() const { return _set.rbegin(); };
			const_reverse_iterator   rend() const { return _set.rend(); };

			bool find(T *rhs) const {
				return _set.find(rhs) != _set.end();
			};
			virtual void insert(T *rhs) {
				if (rhs) {
					iterator it(_set.find(rhs));
					if (it == _set.end()) {
						_set.insert(rhs);
						rhs->incRefCount();
					}
				}
			};
			virtual void erase(T *rhs) {
				if (rhs) {
					iterator it(_set.find(rhs));
					if (it != _set.end()) {
						_set.erase(rhs);
						rhs->destroy();
					}
				}
			};
			void clear() {
				for(iterator it(_set.begin()); it != _set.end(); ++it)
					(*it)->destroy();
				_set.clear();
			};

			ManagedObjectSet() {};
			virtual ~ManagedObjectSet() { clear(); };

		private: // Disallow copies of any kind.
			ManagedObjectSet(const ManagedObjectSet&);
			ManagedObjectSet &operator=(const ManagedObjectSet&);
		};

		//-----------------------------------------------------------------------
		//-----------------------------------------------------------------------
		template<typename T> class ManagedObjectPointer {
		protected:
			T *_ptr;
		public:
			ManagedObjectPointer(): _ptr(0) { }
			ManagedObjectPointer(T *t): _ptr(t) {
				if (_ptr) _ptr->incRefCount(); }
			ManagedObjectPointer(const ManagedObjectPointer &rhs): _ptr(rhs._ptr) {
				if (_ptr) _ptr->incRefCount(); }
			virtual ~ManagedObjectPointer() { 
				if (_ptr) _ptr->destroy(); }

			ManagedObjectPointer &operator=(T *t) { 
				if (_ptr != t) {
					if (_ptr) _ptr->destroy();
					_ptr = t;
					if (_ptr) _ptr->incRefCount(); 
				}
				return *this;
			}
			ManagedObjectPointer &operator=(const ManagedObjectPointer &rhs) { 
				if ((this != &rhs) && (_ptr != rhs._ptr)) {
					if (_ptr) _ptr->destroy();
					_ptr = rhs._ptr;
					if (_ptr) _ptr->incRefCount(); 
				}
				return *this;
			}

			// Allows usage in set/map.
			bool operator< (const ManagedObjectPointer &rhs) const { return _ptr <  rhs._ptr; }
			// Allows usage in <BitMask/Signal/Resource>Memory objects.
			bool operator==(const ManagedObjectPointer &rhs) const { return _ptr == rhs._ptr; }
			bool operator==(const T *rhs) const { return _ptr == rhs; }

			bool valid()    const { return (_ptr != 0); }
			operator T*()   const { return  _ptr; }
			T *get()        const { return  _ptr; }
			T *operator->() const { return  _ptr; }
			T &operator*()  const { return *_ptr; }
		};
		//-----------------------------------------------------------------------
		//-----------------------------------------------------------------------
	}
}
#endif // MANAGEDOBJECTCONTAINER_H
