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
        enum class WaferTestState
        {
            WAFER_NOTEST,
            WAFER_PASS,
            WAFER_FAIL
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(WaferTestState lh,WaferTestState rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct AllWaferPointData : public BaseDataType
        {
            int32_t XCoord;
            int32_t YCoord;
            int32_t SwBin;
            int32_t HwBin;
            std::string SwBinName;
            uint32_t SerialN;
            LTXC::UBI::WaferTestState State;
            int32_t Site;
            bool RetestFlag;

            AllWaferPointData();
            AllWaferPointData(const AllWaferPointData&);
            AllWaferPointData(int32_t XCoord, int32_t YCoord, int32_t SwBin, int32_t HwBin, const std::string &SwBinName, uint32_t SerialN, LTXC::UBI::WaferTestState State, int32_t Site, bool RetestFlag);
            AllWaferPointData& operator=(const AllWaferPointData&);
        };

        enum class WaferDirection
        {
            UNDEFINED_DIRECTION,
            LEFT,
            RIGHT,
            TOP,
            BOTTOM
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(WaferDirection lh,WaferDirection rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class WaferIndicator
        {
            UNDEFINED_INDICATOR,
            FLAT,
            NOTCH
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(WaferIndicator lh,WaferIndicator rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class WaferDisplayMode
        {
            DISPLAY_HW_BIN,
            DISPLAY_SW_BIN,
            DISPLAY_SERIAL_NUM,
            DISPLAY_SITE_NUM
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(WaferDisplayMode lh,WaferDisplayMode rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct AllWaferDescriptorData : public BaseDataType
        {
            std::string SubstrateType; ///< string identifying substrate type
            LTXC::UBI::ExpressionValue NumXDie; ///< Used for strip/tray to identify rectangular size
            LTXC::UBI::ExpressionValue NumYDie; ///< Used for strip/tray to identify rectangular size
            std::string OriginLocation; ///< Used for strip/tray to identify Origin: LowerLeft, UpperLeft, LowerRight, UpperRight
            LTXC::UBI::ExpressionValue Diameter; ///< Wafer size in meters or inches
            LTXC::UBI::ExpressionValue DieXLength; ///< Used for wafer only: Die size
            LTXC::UBI::ExpressionValue DieYLength; ///< Used for wafer only: Die size
            LTXC::UBI::WaferDirection Orientation; ///< Where is the 'flat'
            /**
            WaferIndicator Indicator;         // 'Flat' or 'notch'
            */
            uint32_t NumberOfDie; ///< Max number of good die
            int32_t XCoord1stDie; ///< In user's coord system
            int32_t YCoord1stDie; ///< In user's coord system
            int32_t XPosition1stDie; ///< In Unison coord system
            int32_t YPosition1stDie; ///< In Unison coord system
            LTXC::UBI::WaferDirection IncXDirection; ///< In user's view - either Left or Right
            LTXC::UBI::WaferDirection IncYDirection; ///< In user's view - either Top or Bottom
            /**
            ?loadboardptr                    // Optional adapterboard that describes the die's bond-out
            */
            LTXC::UBI::WaferDisplayMode DisplayMode; ///< controls what data is displayed at points
            /**
            bool SiteSensitive;               // If TRUE, per site displays will also be done; Private, no way to get/set
            */
            bool IsWafer; ///< TRUE for Wafer, False for Strip/Tray
            std::string SaveDestination;
            LTXC::UBI::ExpressionValue AutoSaveEnable;
            int32_t NumPoints; ///< number of points in Points array
            int32_t NumTested; ///< Number tested
            std::vector<LTXC::UBI::AllWaferPointData> Points; ///< Data that is more results-oriented and thus 'runtime'
            std::vector<int32_t> RunPointIndex; ///< last die indices tested per site

            AllWaferDescriptorData();
            AllWaferDescriptorData(const AllWaferDescriptorData&);
            AllWaferDescriptorData(const std::string &SubstrateType, const LTXC::UBI::ExpressionValue &NumXDie, const LTXC::UBI::ExpressionValue &NumYDie, const std::string &OriginLocation, const LTXC::UBI::ExpressionValue &Diameter, const LTXC::UBI::ExpressionValue &DieXLength, const LTXC::UBI::ExpressionValue &DieYLength, LTXC::UBI::WaferDirection Orientation, uint32_t NumberOfDie, int32_t XCoord1stDie, int32_t YCoord1stDie, int32_t XPosition1stDie, int32_t YPosition1stDie, LTXC::UBI::WaferDirection IncXDirection, LTXC::UBI::WaferDirection IncYDirection, LTXC::UBI::WaferDisplayMode DisplayMode, bool IsWafer, const std::string &SaveDestination, const LTXC::UBI::ExpressionValue &AutoSaveEnable, int32_t NumPoints, int32_t NumTested, const std::vector<LTXC::UBI::AllWaferPointData> &Points, const std::vector<int32_t> &RunPointIndex);
            AllWaferDescriptorData& operator=(const AllWaferDescriptorData&);
        };

        class UBIWaferDescriptor : public UBIBaseSymbol
        {
        public:
            UBIWaferDescriptor();
            UBIWaferDescriptor(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBIWaferDescriptor(const LTXC::Uipc::Object &obj);
            UBIWaferDescriptor &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBIWaferDescriptor();

            static const uint32_t uipcClassId = 3944093236U;

            LTXC::UBI::AllWaferDescriptorData GetData(const LTXC::UBI::GetDataContext &context); 
            void SetPoint(int32_t swBin, bool isPass, int32_t hwBin, uint32_t serialNum, int32_t siteNum, const std::string &binName); 
        };

        class UBIWaferDescriptorServant : virtual public UBIBaseSymbolServant
        {
        public:
            UBIWaferDescriptorServant();
            virtual ~UBIWaferDescriptorServant();

            static const uint32_t uipcClassId = 3944093236U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            virtual LTXC::UBI::AllWaferDescriptorData GetData(LTXC::UBI::GetDataContext &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetPoint(int32_t /* swBin*/ , bool /* isPass*/ , int32_t /* hwBin*/ , uint32_t /* serialNum*/ , int32_t /* siteNum*/ , std::string &&/* binName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBIWaferDescriptorServant(const UBIWaferDescriptorServant &) = delete;
            UBIWaferDescriptorServant &operator=(const UBIWaferDescriptorServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferTestState arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferTestState &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::WaferTestState> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::WaferTestState";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "WAFER_NOTEST", "WAFER_PASS", "WAFER_FAIL", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllWaferPointData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllWaferPointData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllWaferPointData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllWaferPointData";
            static const size_t numElements = 9;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllWaferPointData & obj, Func && func)
            {
                func("XCoord", obj.XCoord);
                func("YCoord", obj.YCoord);
                func("SwBin", obj.SwBin);
                func("HwBin", obj.HwBin);
                func("SwBinName", obj.SwBinName);
                func("SerialN", obj.SerialN);
                func("State", obj.State);
                func("Site", obj.Site);
                func("RetestFlag", obj.RetestFlag);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferDirection arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferDirection &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::WaferDirection> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::WaferDirection";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "UNDEFINED_DIRECTION", "LEFT", "RIGHT", "TOP", "BOTTOM", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferIndicator arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferIndicator &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::WaferIndicator> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::WaferIndicator";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "UNDEFINED_INDICATOR", "FLAT", "NOTCH", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferDisplayMode arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferDisplayMode &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::WaferDisplayMode> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::WaferDisplayMode";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "DISPLAY_HW_BIN", "DISPLAY_SW_BIN", "DISPLAY_SERIAL_NUM", "DISPLAY_SITE_NUM", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllWaferDescriptorData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllWaferDescriptorData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllWaferDescriptorData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllWaferDescriptorData";
            static const size_t numElements = 23;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllWaferDescriptorData & obj, Func && func)
            {
                func("SubstrateType", obj.SubstrateType);
                func("NumXDie", obj.NumXDie);
                func("NumYDie", obj.NumYDie);
                func("OriginLocation", obj.OriginLocation);
                func("Diameter", obj.Diameter);
                func("DieXLength", obj.DieXLength);
                func("DieYLength", obj.DieYLength);
                func("Orientation", obj.Orientation);
                func("NumberOfDie", obj.NumberOfDie);
                func("XCoord1stDie", obj.XCoord1stDie);
                func("YCoord1stDie", obj.YCoord1stDie);
                func("XPosition1stDie", obj.XPosition1stDie);
                func("YPosition1stDie", obj.YPosition1stDie);
                func("IncXDirection", obj.IncXDirection);
                func("IncYDirection", obj.IncYDirection);
                func("DisplayMode", obj.DisplayMode);
                func("IsWafer", obj.IsWafer);
                func("SaveDestination", obj.SaveDestination);
                func("AutoSaveEnable", obj.AutoSaveEnable);
                func("NumPoints", obj.NumPoints);
                func("NumTested", obj.NumTested);
                func("Points", obj.Points);
                func("RunPointIndex", obj.RunPointIndex);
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
        template <> struct traits< ::LTXC::UBI::UBIWaferDescriptor> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIWaferDescriptor";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "GetData", "SetPoint", };
        };
    }
}
#endif

