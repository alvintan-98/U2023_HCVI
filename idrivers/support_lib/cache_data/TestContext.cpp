/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "TestContext.h" // First include to assure compilation

using namespace UTL;
using namespace LTXC;

namespace {
    class TestCxtRoot {
        TestContext::CacheVector _nullCacheVector;
        IDriver::HwStateVector   _nullHwStateVector;
        TestCxtRoot() {}
        ~TestCxtRoot() {}
    public:
        static TestCxtRoot &get() {
            static TestCxtRoot *self(new TestCxtRoot); // Compiler assure one time threadsafe instantiation.
            return *self;
        }

        const TestContext::CacheVector &getNullCacheVector()   { return _nullCacheVector; }
        const IDriver::HwStateVector   &getNullHwStateVector() { return _nullHwStateVector; }
    };
}

//----------------------------------------------------------------------------------
TestContext::TestContext():
    _updateCount(0)
{
    std::cout<<"TestContext:instantiate:"<<this<<std::endl;
}

TestContext::~TestContext()
{
    std::cout<<"TestContext:destruct:"<<this<<std::endl;
    std::cout<<" CacheData:"<<std::endl;    
    for(auto const &cacheElem : _cacheDataTable)
        for(auto cache : cacheElem.second) 
            if (cache) {
                std::cout<<"  cache:"<<*cache<<std::endl;
                for(auto hwState : cache->getHwStateTable()) 
                    std::cout<<"  cache-hwState:"<<*hwState<<std::endl;
            }
    for(auto const &hwElem : _hwStateTable)
        for(auto hwState : hwElem.second) 
            std::cout<<" TC-hwState:"<<*hwState<<std::endl;

    clearHwState();
    clearCacheData();
}

//----------------------------------------------------------------------------------
const TestContext::CacheVector &TestContext::_getCacheVector(const LTXC::Cosmos::KeyNameToken &key)
{
    auto fitr(_cacheDataTable.find(key.key()));
    if (fitr != _cacheDataTable.end())
        return fitr->second;
    return TestCxtRoot::get().getNullCacheVector();
}

IDriver::CacheData *TestContext::_getCacheData(const LTXC::Cosmos::KeyNameToken &key)
{
    auto fitr(_cacheDataTable.find(key.key()));
    if (fitr != _cacheDataTable.end())
        return fitr->second.front();
    return 0;
}

IDriver::CacheData *TestContext::_getCacheData(const IDriver::CacheData *obj)
{
    if (!obj) return 0;
    auto fitr(_cacheDataTable.find(obj->getKey()));
    if (fitr != _cacheDataTable.end())
        for(auto x : fitr->second)
            if (x == obj)
                return x;
    return 0;
}

void TestContext::clearCacheData()
{
    // First de-reference all CacheData objects.
    for(auto &line : _cacheDataTable)
        for(auto cache : line.second) {
            cache->clearHwStateTable();
            cache->destroy();  // Dereference object;
        }
    _cacheDataTable.clear();
    _updateCount++;
}

void TestContext::clearCacheData(const LTXC::Cosmos::KeyNameToken &key)
{
    auto fitr(_cacheDataTable.find(key.key()));
    if (fitr != _cacheDataTable.end()) {
        for(auto cache : fitr->second) {
            cache->clearHwStateTable();
            cache->destroy();  // Dereference object;
        }
        _cacheDataTable.erase(fitr);
        _updateCount++;
    }
}

void TestContext::clearCache(IDriver::CacheData *obj)
{
    if (!obj) return;
    bool changed(false);
    auto fitr(_cacheDataTable.find(obj->getKey()));
    if (fitr != _cacheDataTable.end())
        for(auto itr(fitr->second.begin()); itr != fitr->second.end(); ) {
            if ((*itr) == obj) {
                obj->clearHwStateTable();
                obj->destroy(); // Dereference object;
                itr = fitr->second.erase(itr);
                changed = true;
            }
            else ++itr;
        }
    if (changed) _updateCount++;
}

void TestContext::appendCache(IDriver::CacheData *obj)
{
    if (!obj) return;
    _cacheDataTable[obj->getKey()].push_back(obj);
    obj->incRefCount();
    _updateCount++;
}

bool TestContext::swapCache(IDriver::CacheData *prev, IDriver::CacheData *obj)
{
    if (!obj) return false;
    if (!prev) {
        appendCache(obj);
        return true;
    }
    else if (obj->getKey() == prev->getKey()) {
        bool changed(false);
        auto fitr(_cacheDataTable.find(obj->getKey()));
        if (fitr != _cacheDataTable.end())
            for(auto &x : fitr->second)
                if (x == prev) {
                    prev->clearHwStateTable();
                    prev->destroy(); // Dereference object;
                    x = obj;
                    obj->incRefCount();
                    changed = true;
                }
        if (changed) _updateCount++;
        return changed;
    }
    return false; // Not same type, cannot swap
}

//----------------------------------------------------------------------------------
const IDriver::HwStateVector &TestContext::_getHwStateVector(const LTXC::Cosmos::KeyNameToken &key)
{
    auto fitr(_hwStateTable.find(key.key()));
    if (fitr != _hwStateTable.end())
        return fitr->second;
    return TestCxtRoot::get().getNullHwStateVector();
}

IDriver::HwState *TestContext::_getHwState(const LTXC::Cosmos::KeyNameToken &key)
{
    auto fitr(_hwStateTable.find(key.key()));
    if (fitr != _hwStateTable.end())
        return fitr->second.front();
    return 0;
}

IDriver::HwState *TestContext::_getHwState(const IDriver::HwState *obj)
{
    if (!obj) return 0;
    auto fitr(_hwStateTable.find(obj->getKey()));
    if (fitr != _hwStateTable.end())
        for(auto x : fitr->second)
            if (x == obj)
                return x;
    return 0;
}

void TestContext::clearHwState()
{
    // First de-reference all HwState objects.
    for(auto &line : _hwStateTable)
        for(auto x : line.second)
            x->destroy();  // Dereference object;
    _hwStateTable.clear();
    _updateCount++;
}

void TestContext::clearHwState(const LTXC::Cosmos::KeyNameToken &key)
{
    auto fitr(_hwStateTable.find(key.key()));
    if (fitr != _hwStateTable.end()) {
        for(auto x : fitr->second)
            x->destroy();  // Dereference object;

        _hwStateTable.erase(fitr);
        _updateCount++;
    }
}

void TestContext::clearHwState(IDriver::HwState *obj)
{
    if (!obj) return;
    bool changed(false);
    auto fitr(_hwStateTable.find(obj->getKey()));
    if (fitr != _hwStateTable.end())
        for(auto itr(fitr->second.begin()); itr != fitr->second.end(); ) {
            if ((*itr) == obj) {
                obj->destroy(); // Dereference object;
                itr = fitr->second.erase(itr);
                changed = true;
            }
            else ++itr;
        }
    if (changed) _updateCount++;
}

void TestContext::appendHwState(IDriver::HwState *obj)
{
    if (!obj) return;
    _hwStateTable[obj->getKey()].push_back(obj);
    obj->incRefCount();
    _updateCount++;
}

bool TestContext::swapHwState(IDriver::HwState *prev, IDriver::HwState *obj)
{
    if (!obj) return false;
    if (!prev) {
        appendHwState(obj);
        return true;
    }
    else if (obj->getKey() == prev->getKey()) {
        bool changed(false);
        auto fitr(_hwStateTable.find(obj->getKey()));
        if (fitr != _hwStateTable.end())
            for(auto &x : fitr->second)
                if (x == prev) {
                    prev->destroy(); // Dereference object;
                    x = obj;
                    obj->incRefCount();
                    changed = true;
                }
        if (changed) _updateCount++;
        return changed;
    }
    return false; // Not same type, cannot swap
}

//----------------------------------------------------------------------------------
