#pragma once
#include <string>

namespace stgcore { namespace DebugLog {
    enum class IndentionLevel
    {
        Indent0 = 0, // no indent
        Indent1 = 1, // 4 space indent
        Indent2 = 2, // 8 space indent
        Indent3 = 3, // etc....
        Indent4 = 4,
        Indent5 = 5,
        Indent6 = 6
    };

    bool WriteDebugLog(std::string const& message, IndentionLevel indent = IndentionLevel::Indent0);
}};

