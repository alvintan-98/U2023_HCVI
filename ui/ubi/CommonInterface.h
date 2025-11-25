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
GetDataContext - contains a context used when getting data
*/
namespace LTXC
{
    namespace Uipc
    {
    }

    namespace UBI
    {
        /**
        This will be returned as part of various get methods.
        */
        struct UBIReference
        {
            LTXC::Uipc::Object Object; ///< UBI client object for the interface
            std::string Name; ///< name of the BaseSymbol being referenced
            std::string DisplayName; ///< display name of the BaseSymbol being referenced, if applicable

            UBIReference();
            UBIReference(const UBIReference&);
            UBIReference(const LTXC::Uipc::Object &Object, const std::string &Name, const std::string &DisplayName);
            UBIReference& operator=(const UBIReference&);
        };

        /**
        This will be returned as part of various get methods.
        */
        struct ExpressionValue
        {
            bool Valid; ///< true if this is a valid expresion
            std::string Name; ///< name of the expression
            std::string Expr; ///< expression formula
            std::string Units; ///< units for expression value
            std::string Range; ///< string representing numberic value, or range for multisite values

            ExpressionValue();
            ExpressionValue(const ExpressionValue&);
            ExpressionValue(bool Valid, const std::string &Name, const std::string &Expr, const std::string &Units, const std::string &Range);
            ExpressionValue& operator=(const ExpressionValue&);
        };

        /**
        The GetDataContext struct sets a context for Get methods.
        */
        struct GetDataContext
        {
            std::vector<uint64_t> sites; ///< Sites to include in ExpressionValue. Empty implies ActiveSites.

            GetDataContext();
            GetDataContext(const GetDataContext&);
            GetDataContext(const std::vector<uint64_t> &sites);
            GetDataContext& operator=(const GetDataContext&);
        };

    }

}

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::UBIReference &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::UBIReference &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::UBIReference> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIReference";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::UBIReference & obj, Func && func)
            {
                func("Object", obj.Object);
                func("Name", obj.Name);
                func("DisplayName", obj.DisplayName);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::ExpressionValue &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::ExpressionValue &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::ExpressionValue> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::ExpressionValue";
            static const size_t numElements = 5;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::ExpressionValue & obj, Func && func)
            {
                func("Valid", obj.Valid);
                func("Name", obj.Name);
                func("Expr", obj.Expr);
                func("Units", obj.Units);
                func("Range", obj.Range);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::GetDataContext &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::GetDataContext &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::GetDataContext> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::GetDataContext";
            static const size_t numElements = 1;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::GetDataContext & obj, Func && func)
            {
                func("sites", obj.sites);
            }
        };
    }
}
#endif

