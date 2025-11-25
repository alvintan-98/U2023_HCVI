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
        struct AllBinData : public BaseDataType
        {
            int32_t HwBin;
            int32_t SwBin;
            int32_t Count;
            int32_t MaxCount;
            bool BinType; ///< true=Pass, false=Fail
            bool OverFlow; ///< true=Bypass, false=Stop
            int32_t ColorMapIndex;

            AllBinData();
            AllBinData(const AllBinData&);
            AllBinData(int32_t HwBin, int32_t SwBin, int32_t Count, int32_t MaxCount, bool BinType, bool OverFlow, int32_t ColorMapIndex);
            AllBinData& operator=(const AllBinData&);
        };

        class UBIBin : public UBIBaseSymbol
        {
        public:
            UBIBin();
            UBIBin(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBIBin(const LTXC::Uipc::Object &obj);
            UBIBin &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBIBin();

            static const uint32_t uipcClassId = 2934387139U;

            LTXC::UBI::AllBinData GetData(const LTXC::UBI::GetDataContext &context); 
            void SetComment(const std::string &Comment); 
            /**
            Set hard bin number
            */
            void SetHwBin(int32_t BinNum); 
            /**
            Set soft bin number
            */
            void SetSwBin(int32_t BinNum); 
            /**
            Set max bin count
            */
            void SetMaxCount(int32_t Count); 
            /**
            Set bin type: true=Pass, false=Fail
            */
            void SetBinType(bool IsPass); 
            /**
            Set overflow action: true=Bypass, false=Stop
            */
            void SetOverFlow(bool IsByPass); 
            /**
            Set index to the color map
            */
            void SetColorMapIndex(int32_t Index); 
        };

        class UBIBinServant : virtual public UBIBaseSymbolServant
        {
        public:
            UBIBinServant();
            virtual ~UBIBinServant();

            static const uint32_t uipcClassId = 2934387139U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual LTXC::UBI::AllBinData GetData(LTXC::UBI::GetDataContext &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetComment(std::string &&/* Comment*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Set hard bin number
            */
            virtual void SetHwBin(int32_t /* BinNum*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Set soft bin number
            */
            virtual void SetSwBin(int32_t /* BinNum*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Set max bin count
            */
            virtual void SetMaxCount(int32_t /* Count*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Set bin type: true=Pass, false=Fail
            */
            virtual void SetBinType(bool /* IsPass*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Set overflow action: true=Bypass, false=Stop
            */
            virtual void SetOverFlow(bool /* IsByPass*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Set index to the color map
            */
            virtual void SetColorMapIndex(int32_t /* Index*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBIBinServant(const UBIBinServant &) = delete;
            UBIBinServant &operator=(const UBIBinServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllBinData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllBinData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllBinData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllBinData";
            static const size_t numElements = 7;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllBinData & obj, Func && func)
            {
                func("HwBin", obj.HwBin);
                func("SwBin", obj.SwBin);
                func("Count", obj.Count);
                func("MaxCount", obj.MaxCount);
                func("BinType", obj.BinType);
                func("OverFlow", obj.OverFlow);
                func("ColorMapIndex", obj.ColorMapIndex);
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
        template <> struct traits< ::LTXC::UBI::UBIBin> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIBin";
            static const size_t numElements = 8;
            static constexpr const char * names[8] = { "GetData", "SetComment", "SetHwBin", "SetSwBin", "SetMaxCount", "SetBinType", "SetOverFlow", "SetColorMapIndex", };
        };
    }
}
#endif

