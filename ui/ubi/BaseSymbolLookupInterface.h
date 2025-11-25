#include "uipc/UipcClient.h"
#include "uipc/UipcException.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcTraits.h"
#include <string>
#include <vector>

#pragma once

#ifndef SUPPORTS_OVERRIDE_AND_CONSTEXPR
#if __linux__ && !defined(__clang__)
#define SUPPORTS_OVERRIDE_AND_CONSTEXPR ((__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__) > 40600)
#else
#define SUPPORTS_OVERRIDE_AND_CONSTEXPR 1
#endif
#endif
#ifndef CLASS_MEMBER_OVERRIDE
#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
#define CLASS_MEMBER_OVERRIDE override
#else
#define CLASS_MEMBER_OVERRIDE
#endif
#endif

#include "BaseSymbolInterface.h"
#include "CommonInterface.h"
/**
UBIBaseSymbolLookup - Get lists of instances of base symbols and lookup the base symbols by name and type
*/
namespace LTXC
{
    namespace UBI
    {
        /**
        as create a new object of a given class type.
        */
        class UBIBaseSymbolLookup : public LTXC::Uipc::Client
        {
        public:
            UBIBaseSymbolLookup();
            UBIBaseSymbolLookup(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBIBaseSymbolLookup(const LTXC::Uipc::Object &obj);
            UBIBaseSymbolLookup &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBIBaseSymbolLookup();

            static const uint32_t uipcClassId = 268354142U;

            std::vector<uint32_t> GetBaseSymbolTypes(); 
            std::string GetBaseSymbolTypeName(uint32_t ClassId); 
            std::vector<LTXC::UBI::UBIReference> GetBaseSymbolList(uint32_t ClassId); 
            LTXC::UBI::UBIBaseSymbol LookupBaseSymbol(const std::string &Name, uint32_t ClassId /**uipc classId of the object*/); 
            LTXC::UBI::UBIBaseSymbol GetBaseSymbol(const std::string &Name, uint32_t ClassId /**uipc classId of the object*/); 
            LTXC::UBI::UBIBaseSymbol CreateBaseSymbol(const std::string &Name, uint32_t ClassId /**uipc classId of the object*/); 
            LTXC::UBI::UBIBaseSymbol CreateTemporaryBaseSymbol(const std::string &Name, uint32_t ClassId /**uipc classId of the object*/); 
            LTXC::UBI::UBIBaseSymbol CreateDuplicateBaseSymbol(const std::string &Name, const std::string &ExistingName, uint32_t ClassId /**uipc classId of the object */); 
        };

        /**
        as create a new object of a given class type.
        */
        class UBIBaseSymbolLookupServant : virtual public LTXC::Uipc::Servant
        {
        public:
            UBIBaseSymbolLookupServant();
            virtual ~UBIBaseSymbolLookupServant();

            static const uint32_t uipcClassId = 268354142U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual std::vector<uint32_t> GetBaseSymbolTypes() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual std::string GetBaseSymbolTypeName(uint32_t /* ClassId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual std::vector<LTXC::UBI::UBIReference> GetBaseSymbolList(uint32_t /* ClassId*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::UBI::UBIBaseSymbol LookupBaseSymbol(std::string &&/* Name*/ , uint32_t /* ClassId*/  /**uipc classId of the object*/) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::UBI::UBIBaseSymbol GetBaseSymbol(std::string &&/* Name*/ , uint32_t /* ClassId*/  /**uipc classId of the object*/) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::UBI::UBIBaseSymbol CreateBaseSymbol(std::string &&/* Name*/ , uint32_t /* ClassId*/  /**uipc classId of the object*/) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::UBI::UBIBaseSymbol CreateTemporaryBaseSymbol(std::string &&/* Name*/ , uint32_t /* ClassId*/  /**uipc classId of the object*/) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::UBI::UBIBaseSymbol CreateDuplicateBaseSymbol(std::string &&/* Name*/ , std::string &&/* ExistingName*/ , uint32_t /* ClassId*/  /**uipc classId of the object */) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBIBaseSymbolLookupServant(const UBIBaseSymbolLookupServant &) = delete;
            UBIBaseSymbolLookupServant &operator=(const UBIBaseSymbolLookupServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::UBIBaseSymbolLookup> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIBaseSymbolLookup";
            static const size_t numElements = 8;
            static constexpr const char * names[8] = { "GetBaseSymbolTypes", "GetBaseSymbolTypeName", "GetBaseSymbolList", "LookupBaseSymbol", "GetBaseSymbol", "CreateBaseSymbol", "CreateTemporaryBaseSymbol", "CreateDuplicateBaseSymbol", };
        };
    }
}
#endif

