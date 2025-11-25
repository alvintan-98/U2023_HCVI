#include "Versions.h"

#include "Error.h"
#include "Obfuscate.h"

#include <array>

#include "GlobalKeys.h"

namespace stgcore { namespace Cryptography { namespace details {

    namespace {
        const std::array<VersionData, 1> versions {
            VersionData {"V2", UnisonVersion_V2_PR, UnisonVersion_V2_PU},
        };
    }

    const VersionData DefaultVersion = versions[0];

    expected<VersionData> FindVersionByName(boost::string_view name)
    {
        auto it = std::find_if(versions.begin(), versions.end(), [name](VersionData const& ot) {
            return ot.name == name;
        });
        if (it != versions.end())
            return *it;

        return error(Error::Type::USER, __LINE__, -1, NoStringTable("Unsupported encryption version"));
    }

}}}
