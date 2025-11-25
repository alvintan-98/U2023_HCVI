#pragma once
/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// TestContext:
//  Top level runtime container required for each and every Test implementation.
//   Is intended to live for the life of the testprogram.
//  
#include "testerbus/hwaccess/HWContext.h"
#include "CacheData.h"
#include "HwState.h"

namespace UTL 
{
    class ExecuteEngine;
    class TestContext {
    public:
        typedef std::vector<IDriver::CacheData*> CacheVector;

    private:
        std::string _flowContext;
        unsigned _updateCount;

        friend ExecuteEngine; // executeEngine needs to access the cache and hwState tables.
        typedef std::map<LTXC::Cosmos::NameToken::KeyType, CacheVector> CacheMap;
        CacheMap    _cacheDataTable;

        typedef std::map<LTXC::Cosmos::NameToken::KeyType, IDriver::HwStateVector> HwStateMap;
        HwStateMap  _hwStateTable;

        const CacheVector &_getCacheVector(const LTXC::Cosmos::KeyNameToken&);
        IDriver::CacheData *_getCacheData(const LTXC::Cosmos::KeyNameToken&);
        IDriver::CacheData *_getCacheData(const IDriver::CacheData*);

        const IDriver::HwStateVector &_getHwStateVector(const LTXC::Cosmos::KeyNameToken&);
        IDriver::HwState *_getHwState(const LTXC::Cosmos::KeyNameToken&);
        IDriver::HwState *_getHwState(const IDriver::HwState*);

    public:
        TestContext();
        ~TestContext();

        const std::string &getFlowContext() const { return _flowContext; } // Use as TestContext UniqueId 
        unsigned           getUpdateCount() const { return _updateCount; } // Updates when objects added/removed/swapped.

        void clearCacheData(); // Clears all CacheData from testContext.
        void clearCacheData(const LTXC::Cosmos::KeyNameToken&);
        void clearCache(IDriver::CacheData*);
        void appendCache(IDriver::CacheData*);
        bool swapCache(IDriver::CacheData *prevObj, IDriver::CacheData *newObj); // Returns false if no swap.

        void clearHwState(); // Clears all HwState data from testContext.
        void clearHwState(const LTXC::Cosmos::KeyNameToken&);
        void clearHwState(IDriver::HwState*);
        void appendHwState(IDriver::HwState*);
        bool swapHwState(IDriver::HwState *prevObj, IDriver::HwState *newObj);

        //------------------------------------------------------
        // Main access methods for getting state/storage items.
        template <class T> T *findCacheData() {
            return static_cast<T*>(_getCacheData(T::getLookupKey()));
        }
        template <class T> T *findCacheData(const T *ptr) {
            return static_cast<T*>(_getCacheData(ptr));
        }
        template <class T> std::vector<T*> findAllCacheData() {
            std::vector<T*> vecT;
            for(auto x : _getCacheVector(T::getLookupKey()))
                vecT.push_back(static_cast<T*>(x));
            return vecT;
        }

        template <class T> T *findHwState() {
            return static_cast<T*>(_getHwState(T::getLookupKey()));
        }
        template <class T> T *findHwState(const T *ptr) {
            return static_cast<T*>(_getHwState(ptr));
        }
        template <class T> std::vector<T*> findAllHwState() {
            std::vector<T*> vecT;
            for(auto x : _getHwStateVector(T::getLookupKey()))
                vecT.push_back(static_cast<T*>(x));
            return vecT;
        }

        TestContext(const TestContext&) = delete; // No copies.
        TestContext &operator=(const TestContext&) = delete; // No assignment.
    };
}
