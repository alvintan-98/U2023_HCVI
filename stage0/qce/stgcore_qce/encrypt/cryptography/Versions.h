#pragma once

#include "Common.h"
#include "Error.h"
#include "Obfuscate.h"

#include <boost/utility/string_view.hpp>

#include <vector>
#include <string>

namespace stgcore { namespace Cryptography { namespace details {

    struct VersionData
    {
        boost::string_view     name;
        Holder<32, 0x4a48742d> priKey;
        Holder<32, 0x1679bb0a> pubKey;
    };

    extern const VersionData DefaultVersion;
    expected<VersionData>    FindVersionByName(boost::string_view name);
}}}
