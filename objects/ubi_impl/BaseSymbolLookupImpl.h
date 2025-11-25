#pragma once
#include "ubi/BaseSymbolLookupInterface.h"

class BaseSymbol;

/// \file
/// \brief Defines the UBIBaseSymbolLookupImpl implementation from the UBIBaseSymbol Uipc interface library
/// \ingroup UBIBaseSymbol
///
/// This file contains the following structures and interfaces:
/// UBIBaseSymbolLookupImpl - Get lists of instances of base symbols and lookup the base symbols by name and type
/// Note: the main documentation for remote users of this class is in BaseSymbolLookupInterface.idl
/// This Impl class contains additional helper functions for other BaseSymbolImpl implementation classes.
namespace LTXC
{
namespace UBI
{

class UBIBaseSymbolFactory;

/// \brief UBIBaseSymbolLookupImpl - Implementation of the UBIBaseSymbolLookup interface
///
/// This class implements the server side of the UBIBaseSymbolLookup interface. It also adds some
/// utilities for use by other UBIBaseSymbol implementation classes from within utlrt.
class UBIBaseSymbolLookupImpl : virtual public UBIBaseSymbolLookupServant
{
public:
    //
    // These are the implementations of the APIs in the interface
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Get the list of available types.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    virtual std::vector<uint32_t> GetBaseSymbolTypes() override;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Get the description string for the given classId type.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    virtual std::string GetBaseSymbolTypeName(uint32_t ClassId) override;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Get the complete list of objects for this type.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    virtual std::vector<LTXC::UBI::UBIReference> GetBaseSymbolList(uint32_t uipcClassId) override;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Get interface object for the base symbol, do not create the interface object if it doesn't exist yet
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    virtual UBIBaseSymbol LookupBaseSymbol(std::string&& Name, uint32_t uipcClassId) override;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Get interface object for the base symbol, create the interface object if it does not already exist
    /// This does require the semaphore
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    virtual UBIBaseSymbol GetBaseSymbol(std::string&& Name, uint32_t uipcClassId) override;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Create a new instance of the object
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    virtual UBIBaseSymbol CreateBaseSymbol(std::string&& Name, uint32_t uipcClassId) override;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Temporary objects are not saved to the una
    /// Further, temporary objects will not complain if the name is already in use
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    virtual UBIBaseSymbol CreateTemporaryBaseSymbol(std::string&& Name, uint32_t uipcClassId) override;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Will append to name if neccessary for successful object creation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    virtual UBIBaseSymbol CreateDuplicateBaseSymbol(std::string&& Name, std::string&& ExistingName, uint32_t uipcClassId) override;
    //
    // These functions are used from within utlrt
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    /// The interfaces derived from BaseSymbolInterface use these functions to register themselves with this
    /// lookup object. The function typedefs are in UBIBaseSymbolCommon.h
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    void registerTypeLookup(uint32_t uipcClassId, uint32_t evType, std::string typeName);
    void registerFactory(UBIBaseSymbolFactory& factory);

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Call this after a BaseSymbol deleted event to remove the Servant object from the cache.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    void removeObjectFromCache(const std::string& name, uint32_t uipcClassId);

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Lookup the uipcClassId given the ev_type
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    uint32_t getClassIdForEVType(uint32_t evType);

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    /// This is a helper function used by the interface servants to generate UBIReference objects from a BaseSymbol.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    UBIReference getBaseSymbolReference(const BaseSymbol* symbol);

    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    // Lookup base symbol by it's envision type. EV_SHARED_FLOWNODE and EV_SHARED_SUBFLOW will be mapped
    // onto the corresponding EV_FLOWNODE and EV_SUBFLOW objects, which is a 1 to many mapping.
    // This is used for notifications.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////
    UBIBaseSymbol                   lookupBaseSymbolInternal(const std::string& name, uint32_t uipcClassId);
    std::vector<LTXC::Uipc::Object> lookupBaseSymbolByEVType(const std::string& name, uint32_t ev_type);

    // Change notification events to be passed through the factory classes
    virtual void CreatedEvent(uint32_t /*type*/);
    virtual void DeletedEvent(const std::string& /*name*/, uint32_t /*type*/, uint64_t /*transaction_count*/);
    virtual void RenamedEvent(const std::string& /*name*/, uint32_t /*type*/, uint64_t /*transaction_count*/);
    virtual void ChangedEvent(const std::string& /*name*/, uint32_t /*type*/, uint64_t /*transaction_count*/);
    virtual void ChangedExprEvent(const std::string& /*name*/, uint32_t /*type*/, uint64_t /*transaction_count*/);

    static UBIBaseSymbolLookupImpl& instance(); /// singleton instance function

private:
    UBIBaseSymbolLookupImpl();
    virtual ~UBIBaseSymbolLookupImpl();

    UBIBaseSymbolFactory& getFactory(uint32_t classId);
    bool haveFactoryByEvType(uint32_t type);
    UBIBaseSymbolFactory& getFactoryByEvType(uint32_t type);

    // Common implementation function used by CreateBaseSymbol, CreateTemporaryBaseSymbol, CreateDuplicateBaseSymbol
    UBIBaseSymbol createBaseSymbol(const std::string& name, const std::string& existingName, uint32_t uipcClassId);

    // Lookups from the ev_type to functions that create instances of the type and it's interface servant
    std::map<uint32_t, std::string>           evTypeToBaseSymbolNameMap;
    std::map<uint32_t, uint32_t>              evTypeToClassIdMap;
    std::map<uint32_t, uint32_t>              classIdToEVTypeMap;
    std::map<uint32_t, UBIBaseSymbolFactory&> classIdToFactoryMap;

    // cache of servant objects that have already been instantiated
    std::map<std::pair<std::string, uint32_t>, LTXC::Uipc::Object> uipcObjectCache;
    std::mutex                                                     uipcObjectCacheMutex; // mutex to protect uipcObjectCache
};
}
}
