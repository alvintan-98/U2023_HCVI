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
        /**
        interface FunctionCall;
        */
        enum class flow_entry_point
        {
            ON_START,
            ON_RESTART,
            ON_LOAD,
            ON_UNLOAD,
            ON_RESET,
            ON_RUNTIME_ERROR,
            ON_HALT,
            ON_FAULT,
            ON_POWERDOWN,
            ON_BEGIN_LOT,
            ON_END_LOT,
            ON_DEBUG,
            ON_GPIB_SRQ,
            ON_INIT_FLOW,
            ON_AFTER_BIN,
            START_OF_WAFER,
            END_OF_WAFER,
            BIN_OVERFLOW,
            SUSPEND,
            RESUME,
            USR_CAL,
            ON_END_OF_SITE,
            USR_DEF_0,
            USR_DEF_1,
            USR_DEF_2,
            USR_DEF_3,
            USR_DEF_4,
            USR_DEF_5,
            USR_DEF_6,
            USR_DEF_7,
            USR_DEF_8,
            USR_DEF_9,
            LAST_EVENT
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(flow_entry_point lh,flow_entry_point rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct AllFlowData : public BaseDataType
        {
            std::vector<LTXC::UBI::UBIReference> EntrySubFlows;
            LTXC::UBI::UBIReference ProgramConfig;

            AllFlowData();
            AllFlowData(const AllFlowData&);
            AllFlowData(const std::vector<LTXC::UBI::UBIReference> &EntrySubFlows, const LTXC::UBI::UBIReference &ProgramConfig);
            AllFlowData& operator=(const AllFlowData&);
        };

        class UBIFlow : public UBIBaseSymbol
        {
        public:
            UBIFlow();
            UBIFlow(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBIFlow(const LTXC::Uipc::Object &obj);
            UBIFlow &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBIFlow();

            static const uint32_t uipcClassId = 2383551444U;

            LTXC::UBI::AllFlowData GetData(const LTXC::UBI::GetDataContext &context); 
            /**
            Set SubFlow of the entryPoint. Clear if subflow is empty string.
            */
            void PutStringEntryPoint(LTXC::UBI::flow_entry_point entryPoint, const std::string &subflow); 
            void PutObjectEntryPoint(LTXC::UBI::flow_entry_point entryPoint, const LTXC::Uipc::Object &subflow); 
            /**
            Set program config. Clear if funcCall is empty string.
            */
            void SetProgramConfig(const std::string &funcCall); 
        };

        class UBIFlowServant : virtual public UBIBaseSymbolServant
        {
        public:
            UBIFlowServant();
            virtual ~UBIFlowServant();

            static const uint32_t uipcClassId = 2383551444U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual LTXC::UBI::AllFlowData GetData(LTXC::UBI::GetDataContext &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Set SubFlow of the entryPoint. Clear if subflow is empty string.
            */
            virtual void PutStringEntryPoint(LTXC::UBI::flow_entry_point /* entryPoint*/ , std::string &&/* subflow*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void PutObjectEntryPoint(LTXC::UBI::flow_entry_point /* entryPoint*/ , const LTXC::Uipc::Object &/* subflow*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Set program config. Clear if funcCall is empty string.
            */
            virtual void SetProgramConfig(std::string &&/* funcCall*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBIFlowServant(const UBIFlowServant &) = delete;
            UBIFlowServant &operator=(const UBIFlowServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::flow_entry_point arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::flow_entry_point &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::flow_entry_point> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::flow_entry_point";
            static const size_t numElements = 33;
            static constexpr const char * names[33] = { "ON_START", "ON_RESTART", "ON_LOAD", "ON_UNLOAD", "ON_RESET", "ON_RUNTIME_ERROR", "ON_HALT", "ON_FAULT", "ON_POWERDOWN", "ON_BEGIN_LOT", "ON_END_LOT", "ON_DEBUG", "ON_GPIB_SRQ", "ON_INIT_FLOW", "ON_AFTER_BIN", "START_OF_WAFER", "END_OF_WAFER", "BIN_OVERFLOW", "SUSPEND", "RESUME", "USR_CAL", "ON_END_OF_SITE", "USR_DEF_0", "USR_DEF_1", "USR_DEF_2", "USR_DEF_3", "USR_DEF_4", "USR_DEF_5", "USR_DEF_6", "USR_DEF_7", "USR_DEF_8", "USR_DEF_9", "LAST_EVENT", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllFlowData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllFlowData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllFlowData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllFlowData";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllFlowData & obj, Func && func)
            {
                func("EntrySubFlows", obj.EntrySubFlows);
                func("ProgramConfig", obj.ProgramConfig);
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
        template <> struct traits< ::LTXC::UBI::UBIFlow> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIFlow";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "GetData", "PutStringEntryPoint", "PutObjectEntryPoint", "SetProgramConfig", };
        };
    }
}
#endif

