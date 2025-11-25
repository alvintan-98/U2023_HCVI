#pragma once

#include <string_view>
#include <source_location>

#include "comm_utils/TraceLog.h"

namespace stgcore::RestrictedFileAccessFuse {

    inline void error(std::string_view msg, std::source_location location = std::source_location::current())
    {
        stgcore::CommUtils::TraceLog::error(location.function_name()) << location.file_name() << ':' << location.line() << ": " << msg << std::endl;
    }

    inline void warning(std::string_view msg, std::source_location location = std::source_location::current())
    {
        stgcore::CommUtils::TraceLog::warning(location.function_name()) << location.file_name() << ':' << location.line() << ": " << msg << std::endl;
    }

    inline void info(std::string_view msg, std::source_location location = std::source_location::current())
    {
        stgcore::CommUtils::TraceLog::info(location.function_name()) << location.file_name() << ':' << location.line() << ": " << msg << std::endl;
    }

    inline void debug(std::string_view msg, std::source_location location = std::source_location::current())
    {
        // Avoid doing anything if debug isn't enabled, otherwise it gets spammy / might impact performance
        static const bool enabled = getenv("STGCORE_FUSE_DEBUG") ? true : false;
        // To enable, use both STGCORE_FUSE_DEBUG=1 and LTXC_TRACELOG=STGCORE_FUSE
        // For example, for the unit test:
        // env LTXC_TRACELOG_DIR=$PWD/logs LTXC_TRACELOG=STGCORE_FUSE STGCORE_FUSE_DEBUG=1 ./x86_64_linux_5.14.0_64/fuseTest
        if (enabled)
            stgcore::CommUtils::TraceLog::debug("STGCORE_FUSE") << location.function_name() << ": " << location.file_name() << ':' << location.line() << ": " << msg << std::endl;
    }
}