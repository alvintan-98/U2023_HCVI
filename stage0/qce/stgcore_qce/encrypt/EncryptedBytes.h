#include <string>
#include <boost/utility/string_view.hpp>
//-----------------------------------------------------------------------------
//
// This class implements a way to encrypt/decrypt a small string of bytes.
// (For whole file data, use EncryptedStream.)
//
//-----------------------------------------------------------------------------

namespace stgcore { namespace Encryption {
    std::string ToBase64(boost::string_view);
    std::string FromBase64(boost::string_view);
}}
