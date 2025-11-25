#include "BaseSymbolLookupImpl.h"
#include "BaseSymbolImpl.h"
#include "symtab.hxx"

using namespace LTXC::UBI;
using namespace std;

UBIBaseSymbolLookupImpl& UBIBaseSymbolLookupImpl::instance()
{
    static UBIBaseSymbolLookupImpl* m_instance = NULL;
    if (!m_instance)
    {
        m_instance = new UBIBaseSymbolLookupImpl();
    }
    return *m_instance;
}


UBIBaseSymbolLookupImpl::UBIBaseSymbolLookupImpl()
{
}

UBIBaseSymbolLookupImpl::~UBIBaseSymbolLookupImpl()
{
}

/// Get the list of available types.
std::vector<uint32_t> UBIBaseSymbolLookupImpl::GetBaseSymbolTypes()
{
    std::vector<uint32_t> rval;
    for (auto iter = evTypeToBaseSymbolNameMap.begin(); iter != evTypeToBaseSymbolNameMap.end(); ++iter)
        rval.push_back(iter->first);
    return rval;
}

/// Get the description string for the given classId type.
std::string UBIBaseSymbolLookupImpl::GetBaseSymbolTypeName(uint32_t classId)
{
    return getFactory(classId).GetName();
}

// Get the complete list of object for this type
std::vector<LTXC::UBI::UBIReference> UBIBaseSymbolLookupImpl::GetBaseSymbolList(uint32_t classId)
{
    SharedMemory::lock shmLock;

    std::vector<LTXC::UBI::UBIReference> rval;

    ev_type                  type       = getFactory(classId).GetEvType();
    std::vector<BaseSymbol*> symbolList = EV_GetObjectPtrVector(type);
    for (auto symbolListIter = symbolList.begin(); symbolListIter != symbolList.end(); symbolListIter++)
        rval.push_back(UBIBaseSymbolLookupImpl::instance().getBaseSymbolReference(*symbolListIter));

    return (rval);
}

// This function is specifically meant to not require either the semaphore or a mutex.
// It is called by the event handler from other tools that will be holding the mutex
// Requiring a mutex in this function can cause lockups.
UBIBaseSymbol UBIBaseSymbolLookupImpl::LookupBaseSymbol(std::string&& Name, uint32_t classId)
{
    return lookupBaseSymbolInternal(std::move(Name), classId);
}

UBIBaseSymbol UBIBaseSymbolLookupImpl::lookupBaseSymbolInternal(const std::string& Name, uint32_t classId)
{
    pair<std::string, uint32_t> nameTypePair = make_pair(Name, classId);

    // Check the cache to see whether the UIPC implementation object already exists
    std::map<pair<std::string, uint32_t>, LTXC::Uipc::Object>::const_iterator uipcObjectCacheLB = uipcObjectCache.lower_bound(nameTypePair);

    // If we already have this object cached, just return it
    if (uipcObjectCacheLB != uipcObjectCache.end() && uipcObjectCacheLB->first == nameTypePair)
        return uipcObjectCacheLB->second;

    return UBIBaseSymbol();
}

UBIBaseSymbol UBIBaseSymbolLookupImpl::GetBaseSymbol(std::string&& Name, uint32_t classId)
{
    UBIBaseSymbol rval = LookupBaseSymbol(std::move(Name), classId);
    if (!rval)
    {
        pair<std::string, uint32_t> nameTypePair = make_pair(Name, classId);

        // check for a callback for this classId
        {
            UBIBaseSymbolFactory& factory = getFactory(classId);
            ev_type               type    = (ev_type)factory.GetEvType();

            SharedMemory::lock shmLock;

            // Use the callback function to create the implementation object and store it in the cache
            BaseSymbol* sym = TR_FindSymbol(Name.c_str(), type);
            if (!sym)
                throw runtime_error("BaseSymbol not found.");

            std::shared_ptr<LTXC::Uipc::Servant> servant = factory.CreateImplClass(sym);
            uipcGetServer()->serve(servant);
            rval = *servant;
            {
                lock_guard<mutex> m(uipcObjectCacheMutex);
                uipcObjectCache[nameTypePair] = rval;
            }
        }
    }

    // Now return the cached object
    return rval;
}

UBIBaseSymbolFactory& UBIBaseSymbolLookupImpl::getFactory(uint32_t classId)
{
    // Check for a callback for this classId
    auto classIdToFactoryMapIter = classIdToFactoryMap.find(classId);
    if (classIdToFactoryMapIter == classIdToFactoryMap.end())
        throw runtime_error("classId is not known"); // internal only error

    return classIdToFactoryMapIter->second;
}

bool UBIBaseSymbolLookupImpl::haveFactoryByEvType(uint32_t type)
{
    return (evTypeToClassIdMap.find(type) != evTypeToClassIdMap.end());
}

UBIBaseSymbolFactory& UBIBaseSymbolLookupImpl::getFactoryByEvType(uint32_t type)
{
    // Check for a callback for this classId
    auto evTypeToClassIdMapIter = evTypeToClassIdMap.find(type);
    if (evTypeToClassIdMapIter == evTypeToClassIdMap.end())
        throw runtime_error("evType is not known");

    return getFactory(evTypeToClassIdMapIter->second);
}

UBIBaseSymbol UBIBaseSymbolLookupImpl::createBaseSymbol(const std::string& name, const std::string& existingName, uint32_t classId)
{
    SharedMemory::lock          shmLock;
    pair<std::string, uint32_t> nameTypePair = make_pair(name, classId);

    std::shared_ptr<LTXC::Uipc::Servant> servant = getFactory(classId).CreateBaseSymbol(name, existingName);
    uipcGetServer()->serve(servant);
    {
        lock_guard<mutex> m(uipcObjectCacheMutex);
        uipcObjectCache[nameTypePair] = LTXC::Uipc::Object(*servant);
    }

    // Now return the cached object
    return uipcObjectCache[nameTypePair];
}

UBIBaseSymbol UBIBaseSymbolLookupImpl::CreateBaseSymbol(std::string&& Name, uint32_t classId)
{
    return createBaseSymbol(Name, string(), classId);
}

UBIBaseSymbol UBIBaseSymbolLookupImpl::CreateTemporaryBaseSymbol(std::string&& Name, uint32_t classId)
{
    // TBD - make this create a temporary
    return createBaseSymbol(Name, string(), classId);
}

UBIBaseSymbol UBIBaseSymbolLookupImpl::CreateDuplicateBaseSymbol(std::string&& Name, std::string&& ExistingName, uint32_t classId)
{
    // TBD - make this create a duplicate
    return createBaseSymbol(Name, ExistingName, classId);
}

//
// Call this after a BaseSymbol deleted event
void UBIBaseSymbolLookupImpl::removeObjectFromCache(const std::string& name, uint32_t evType)
{
    auto evTypeToClassIdMapIter = evTypeToClassIdMap.find(evType);
    if (evTypeToClassIdMapIter == evTypeToClassIdMap.end())
        throw runtime_error("classId is not known"); // internal only error

    uint32_t                    classId         = evTypeToClassIdMapIter->second;
    pair<std::string, uint32_t> nameClassIdPair = make_pair(name, classId);

    // check the cache to see whether the UIPC implementation object exists
    std::map<pair<std::string, uint32_t>, LTXC::Uipc::Object>::iterator uipcObjectCacheIter = uipcObjectCache.find(nameClassIdPair);

    // If we have this object cached, remove it
    // This will automatically destroy the underlying implementation object.
    if (uipcObjectCacheIter->first == nameClassIdPair)
    {
        lock_guard<mutex> m(uipcObjectCacheMutex);
        uipcObjectCache.erase(uipcObjectCacheIter);
    }
}

//
// Lookup the classId given the ev_type
uint32_t UBIBaseSymbolLookupImpl::getClassIdForEVType(uint32_t evType)
{
    auto     evTypeToClassIdMapIter = evTypeToClassIdMap.find(evType);
    uint32_t classId                = (evTypeToClassIdMapIter != evTypeToClassIdMap.end()) ? evTypeToClassIdMapIter->second : EV_NOTHING;
    return classId;
}

//
// This is a helper function used by the interface servants to generate UBIReference objects from a BaseSymbol.
UBIReference UBIBaseSymbolLookupImpl::getBaseSymbolReference(const BaseSymbol* symbol)
{
    UBIReference rval;

    rval.Name   = "";
    rval.Object = UBIBaseSymbol();

    // If symbol is null or BaseSymbol name is empty (anonymous object)
    if (symbol)
    {
        ev_type type = symbol->GetType();

        auto evTypeToClassIdMapIter = evTypeToClassIdMap.find(type);
        if (evTypeToClassIdMapIter != evTypeToClassIdMap.end())
        {
            uint32_t classId = evTypeToClassIdMapIter->second;
            if (classIdToFactoryMap.count(classId))
            {
                rval.Name        = symbol->GetName() ?: "";
                rval.DisplayName = symbol->GetDisplayName() ?: "";
                if (rval.DisplayName.empty())
                    rval.DisplayName = rval.Name;
                rval.Object = GetBaseSymbol(string(rval.Name), classId);
            }
        }
    }
    return rval;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
// Lookup base symbol by it's envision type. EV_SHARED_FLOWNODE and EV_SHARED_SUBFLOW will be mapped
// onto the corresponding EV_FLOWNODE and EV_SUBFLOW objects, which is a 1 to many mapping.
// This is used for notifications.
///////////////////////////////////////////////////////////////////////////////////////////////////////
std::vector<LTXC::Uipc::Object> UBIBaseSymbolLookupImpl::lookupBaseSymbolByEVType(const std::string& name, uint32_t evType)
{
    std::vector<LTXC::Uipc::Object> rval;

    // shared flownode and shared subflow objects are mapped onto corresponding flownode and subflow instances.
    if (evType == EV_SHARED_FLOWNODE || evType == EV_SHARED_SUBFLOW)
    {
        uint32_t ev_instanceType = (evType == EV_SHARED_FLOWNODE) ? EV_FLOWNODE : EV_SUBFLOW;
        uint32_t classId         = getClassIdForEVType(ev_instanceType);
        for (auto iter = uipcObjectCache.begin(); iter != uipcObjectCache.end(); ++iter)
            if (iter->first.second == classId)
            {
                // the instances are named sharedPart__XX, so search for names that match that pattern.
                // a more direct method than string pattern matching would be preferable, but I don't want
                // to do anything that would require the semaphore in this function.
                const std::string& instanceName = iter->first.first;
                std::string        sharedName   = instanceName.substr(0, instanceName.rfind("__"));
                if (sharedName == name)
                    rval.push_back(iter->second);
            }
    }
    else
    {
        uint32_t                  classId = getClassIdForEVType(evType);
        const LTXC::Uipc::Object& object  = lookupBaseSymbolInternal(name, classId);
        if (object)
            rval.push_back(object);
    }
    return rval;
}

// Change notification events to be passed through the factory classes
void UBIBaseSymbolLookupImpl::CreatedEvent(uint32_t type)
{
    try
    {
        if (haveFactoryByEvType(type))
            getFactoryByEvType(type).CreatedEvent();
    }
    catch (runtime_error&)
    {
    }
}

void UBIBaseSymbolLookupImpl::DeletedEvent(const std::string& name, uint32_t type, uint64_t transaction_count)
{
    try
    {
        if (haveFactoryByEvType(type))
            getFactoryByEvType(type).DeletedEvent(name, transaction_count);
    }
    catch (runtime_error&)
    {
    }
}

void UBIBaseSymbolLookupImpl::RenamedEvent(const std::string& name, uint32_t type, uint64_t transaction_count)
{
    try
    {
        if (haveFactoryByEvType(type))
            getFactoryByEvType(type).RenamedEvent(name, transaction_count);
    }
    catch (runtime_error&)
    {
    }
}

void UBIBaseSymbolLookupImpl::ChangedEvent(const std::string& name, uint32_t type, uint64_t transaction_count)
{
    try
    {
        if (haveFactoryByEvType(type))
            getFactoryByEvType(type).ChangedEvent(name, transaction_count);
    }
    catch (runtime_error&)
    {
    }
}

void UBIBaseSymbolLookupImpl::ChangedExprEvent(const std::string& name, uint32_t type, uint64_t transaction_count)
{
    try
    {
        if (haveFactoryByEvType(type))
            getFactoryByEvType(type).ChangedExprEvent(name, transaction_count);
    }
    catch (runtime_error&)
    {
    }
}

void UBIBaseSymbolLookupImpl::registerFactory(UBIBaseSymbolFactory& factory)
{
    classIdToFactoryMap.insert(std::pair<int32_t, UBIBaseSymbolFactory&>(factory.GetUipcClassId(), factory));
    evTypeToClassIdMap[factory.GetEvType()]             = factory.GetUipcClassId();
    classIdToEVTypeMap[factory.GetUipcClassId()]        = factory.GetEvType();
    evTypeToBaseSymbolNameMap[factory.GetUipcClassId()] = factory.GetName();
}
