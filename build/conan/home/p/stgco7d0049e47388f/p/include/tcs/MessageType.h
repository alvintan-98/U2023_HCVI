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

namespace Tcs
{
    /**
    essageTypes that are supported by TEMS
    */
    enum class MessageType
    {
        Initialization,
        Configuration,
        HostOs,
        TesterOs,
        ProgramLoad,
        LotStart,
        RunStart,
        RunEnd,
        RunStatus,
        StartOfTest,
        EndOfTest,
        TestData,
        Halt,
        Shutdown,
        MStatus, ///< X11 defines 'Status' as 'int' unfortunately
        Maintenance,
        TestDataSetup,
        TestCellControlSetup,
        External,
        Peripheral,
        Generic,
        LogError,
        LogInfo,
        LogWarn,
        File,
        InternalBusy,
        InternalIdle,
        EmptyType ///< EmptyType must stay as last value
    };
    #if !defined(_MSC_VER) || _MSC_VER > 1900
    inline bool operator<(MessageType lh,MessageType rh)
    {
        return static_cast<size_t>(lh) < static_cast<size_t>(rh);
    }
    #endif

}

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, Tcs::MessageType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, Tcs::MessageType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::Tcs::MessageType> : std::true_type
        {
        public:
            static constexpr const char * name = "Tcs::MessageType";
            static const size_t numElements = 28;
            static constexpr const char * names[28] = { "Initialization", "Configuration", "HostOs", "TesterOs", "ProgramLoad", "LotStart", "RunStart", "RunEnd", "RunStatus", "StartOfTest", "EndOfTest", "TestData", "Halt", "Shutdown", "MStatus", "Maintenance", "TestDataSetup", "TestCellControlSetup", "External", "Peripheral", "Generic", "LogError", "LogInfo", "LogWarn", "File", "InternalBusy", "InternalIdle", "EmptyType", };
        };
    }
}
#endif

