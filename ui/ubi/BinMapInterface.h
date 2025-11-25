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
        struct BinMapData : public BaseDataType
        {
            std::vector<LTXC::UBI::UBIReference> bins;

            BinMapData();
            BinMapData(const BinMapData&);
            BinMapData(const std::vector<LTXC::UBI::UBIReference> &bins);
            BinMapData& operator=(const BinMapData&);
        };

        class UBIBinMap : public UBIBaseSymbol
        {
        public:
            UBIBinMap();
            UBIBinMap(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBIBinMap(const LTXC::Uipc::Object &obj);
            UBIBinMap &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBIBinMap();

            static const uint32_t uipcClassId = 3225072773U;

            LTXC::UBI::BinMapData GetData(const LTXC::UBI::GetDataContext &context); 
        };

        class UBIBinMapServant : virtual public UBIBaseSymbolServant
        {
        public:
            UBIBinMapServant();
            virtual ~UBIBinMapServant();

            static const uint32_t uipcClassId = 3225072773U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual LTXC::UBI::BinMapData GetData(LTXC::UBI::GetDataContext &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBIBinMapServant(const UBIBinMapServant &) = delete;
            UBIBinMapServant &operator=(const UBIBinMapServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::BinMapData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::BinMapData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::BinMapData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::BinMapData";
            static const size_t numElements = 1;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::BinMapData & obj, Func && func)
            {
                func("bins", obj.bins);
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
        template <> struct traits< ::LTXC::UBI::UBIBinMap> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIBinMap";
            static const size_t numElements = 1;
            static constexpr const char * names[1] = { "GetData", };
        };
    }
}
#endif

