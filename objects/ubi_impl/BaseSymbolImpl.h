#pragma once
#include "ubi/BaseSymbolInterface.h"
#include "BaseSymbolLookupImpl.h"
#include "mtplib/ev_type.h"

class BaseSymbol;

namespace LTXC
{
namespace UBI
{
//
// This class is an abstract interface for UBIBaseSymbolLookupImpl into the Uipc server implementations
class UBIBaseSymbolFactory
{
public:
    UBIBaseSymbolFactory(const std::string& name, ev_type evType, uint32_t uipcClassId)
        : name(name)
        , evType(evType)
        , uipcClassId(uipcClassId)
    {
        // Register with UBIBaseSymbolLookupImpl
        UBIBaseSymbolLookupImpl::instance().registerFactory(*this);
    }
    ~UBIBaseSymbolFactory() {}
    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateImplClass(BaseSymbol* /*symbol*/) { return NULL; }
    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateBaseSymbol(const std::string& /*name*/, const std::string& /*existingName*/) { return NULL; }
    virtual std::string                          GetName() { return name; }               ///< Name of the BaseSymbol type, e.g. Bin
    virtual ev_type                              GetEvType() { return evType; }           ///< ev_type of the BaseSymbol
    virtual uint32_t                             GetUipcClassId() { return uipcClassId; } ///< uipc class ID for the associated Uipc client/server objects

    virtual void CreatedEvent() {}
    virtual void DeletedEvent(const std::string& /*name*/, uint64_t /*transaction_count*/) {}
    virtual void RenamedEvent(const std::string& /*name*/, uint64_t /*transaction_count*/) {}
    virtual void ChangedEvent(const std::string& /*name*/, uint64_t /*transaction_count*/) {}
    virtual void ChangedExprEvent(const std::string& /*name*/, uint64_t /*transaction_count*/) {}

private:
    std::string name;        ///< Name of the BaseSymbol type, e.g. Bin
    ev_type     evType;      ///< ev_type of the BaseSymbol, e.g. EV_BIN
    uint32_t    uipcClassId; ///< uipc class ID for the associated Uipc client/server objects
};

/// UBIBaseSymbol - common base class for UBIBaseSymbol interfaces
class UBIBaseSymbolImpl : virtual public UBIBaseSymbolServant
{
public:
    UBIBaseSymbolImpl(BaseSymbol* ptr);
    virtual ~UBIBaseSymbolImpl();

    virtual void        Destruct() override; ///< invoke BaseSymbol::Destruct()
    virtual int32_t     GetType() override;  ///< call GetType on the BaseSymbol
    virtual std::string GetName() override;  ///< call GetName on the BaseSymbol
    virtual std::string GetComment() override;
    virtual void        SetComment(std::string&& Comment) override;
    virtual void        Rename(std::string&& Name) override; ///< call Rename on the BaseSymbol
    BaseSymbol*         getPtr();                            ///< for derived obects to get the BaseSymbol ptr
    void                getBaseData(BaseDataType& baseData) const;
    static void         getBaseData(const BaseSymbol* ptr, BaseDataType& baseData);

private:
    BaseSymbol* m_ptr;
};
}
}
