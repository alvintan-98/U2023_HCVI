#include "Error.h"

#include <iomanip>
#include <sstream>
#include "Obfuscate.h"

namespace stgcore { namespace Cryptography {

    using namespace details;

    Error::Error(Type type, size_t line, int result, std::string const& str)
        : std::runtime_error(format(type, line, result, str))
        , line(line)
        , type(type)
        , result(result)
        , userFriendly(str)
    {
    }

    Error::~Error()
    {
    }

    std::string Error::format(Type type, size_t line, int result, std::string const& str)
    {
        std::string ret = str;
        if (!ret.empty())
            return ret;
        std::stringstream strm;
        strm << NoStringTable("Encryption error - type: ") << static_cast<unsigned>(type) << ", code: " << result << '-' << std::setw(4) << std::setfill('0') << (line ^ 0x04bc);
        ret = strm.str();
        return ret;
    }

}}
