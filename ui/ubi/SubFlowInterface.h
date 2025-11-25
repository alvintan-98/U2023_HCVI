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

#include "CommonInterface.h"
#include "BaseSymbolInterface.h"
namespace LTXC
{
    namespace UBI
    {
        struct AllSubFlowData : public BaseDataType
        {
            std::vector<LTXC::UBI::UBIReference> Nodes;
            LTXC::UBI::UBIReference StartNode;

            AllSubFlowData();
            AllSubFlowData(const AllSubFlowData&);
            AllSubFlowData(const std::vector<LTXC::UBI::UBIReference> &Nodes, const LTXC::UBI::UBIReference &StartNode);
            AllSubFlowData& operator=(const AllSubFlowData&);
        };

        class UBISubFlow : public UBIBaseSymbol
        {
        public:
            UBISubFlow();
            UBISubFlow(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBISubFlow(const LTXC::Uipc::Object &obj);
            UBISubFlow &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBISubFlow();

            static const uint32_t uipcClassId = 3821003870U;

            LTXC::UBI::AllSubFlowData GetData(const LTXC::UBI::GetDataContext &context); 
        };

        class UBISubFlowServant : virtual public UBIBaseSymbolServant
        {
        public:
            UBISubFlowServant();
            virtual ~UBISubFlowServant();

            static const uint32_t uipcClassId = 3821003870U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual LTXC::UBI::AllSubFlowData GetData(LTXC::UBI::GetDataContext &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBISubFlowServant(const UBISubFlowServant &) = delete;
            UBISubFlowServant &operator=(const UBISubFlowServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllSubFlowData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllSubFlowData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllSubFlowData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllSubFlowData";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllSubFlowData & obj, Func && func)
            {
                func("Nodes", obj.Nodes);
                func("StartNode", obj.StartNode);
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
        template <> struct traits< ::LTXC::UBI::UBISubFlow> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBISubFlow";
            static const size_t numElements = 1;
            static constexpr const char * names[1] = { "GetData", };
        };
    }
}
#endif

