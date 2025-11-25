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

/**
UBIBaseSymbol - common base class implementation for BaseSymbol interfaces
*/
namespace LTXC
{
    namespace UBI
    {
        /**
        be returned as part of the returned data for various Get methods
        */
        struct BaseDataType
        {
            uint64_t TransactionId; ///< BaseSymbol transaction count
            std::string Name; ///< BaseSymbol name
            std::string DisplayName; ///< BaseSymbol displayName
            std::string Comment; ///< BaseSymbol comment

            BaseDataType();
            BaseDataType(const BaseDataType&);
            BaseDataType(uint64_t TransactionId, const std::string &Name, const std::string &DisplayName, const std::string &Comment);
            BaseDataType& operator=(const BaseDataType&);
        };

        /**
        UBIBaseSymbol interfaces should inherit from this interface
        */
        class UBIBaseSymbol : public LTXC::Uipc::Client
        {
        public:
            UBIBaseSymbol();
            UBIBaseSymbol(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBIBaseSymbol(const LTXC::Uipc::Object &obj);
            UBIBaseSymbol &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBIBaseSymbol();

            static const uint32_t uipcClassId = 1202818133U;

            void Destruct(); 
            int32_t GetType(); 
            std::string GetName(); 
            std::string GetComment(); 
            void SetComment(const std::string &comment); 
            void Rename(const std::string &name); 
        };

        /**
        UBIBaseSymbol interfaces should inherit from this interface
        */
        class UBIBaseSymbolServant : virtual public LTXC::Uipc::Servant
        {
        public:
            UBIBaseSymbolServant();
            virtual ~UBIBaseSymbolServant();

            static const uint32_t uipcClassId = 1202818133U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual void Destruct() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual int32_t GetType() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual std::string GetName() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual std::string GetComment() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetComment(std::string &&/* comment*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void Rename(std::string &&/* name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBIBaseSymbolServant(const UBIBaseSymbolServant &) = delete;
            UBIBaseSymbolServant &operator=(const UBIBaseSymbolServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::BaseDataType &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::BaseDataType &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::BaseDataType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::BaseDataType";
            static const size_t numElements = 4;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::BaseDataType & obj, Func && func)
            {
                func("TransactionId", obj.TransactionId);
                func("Name", obj.Name);
                func("DisplayName", obj.DisplayName);
                func("Comment", obj.Comment);
            }
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::UBIBaseSymbol> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIBaseSymbol";
            static const size_t numElements = 6;
            static constexpr const char * names[6] = { "Destruct", "GetType", "GetName", "GetComment", "SetComment", "Rename", };
        };
    }
}
#endif

