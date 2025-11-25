#include "OpenSSLErrors.h"

#include <openssl/err.h>

namespace stgcore { namespace Cryptography { namespace Algorithms {

    Error SSLError(Error::Type type, size_t line, int result, std::string const& str)
    {
        // This can be improved with other OpenSSL error info if necessary to debug
        // See https://www.openssl.org/docs/man3.1/man3/ERR_get_error.html for details
        // We don't want to do this normally though as we don't want to give away too much information about how the encryption works
        return Error(type, line, ERR_get_error(), str); // LCOV_EXCL_LINE
    }

}}}
