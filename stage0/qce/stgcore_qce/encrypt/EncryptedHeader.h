#pragma once
#include <string>

namespace stgcore { namespace Encryption {
    size_t HeaderSize();
    bool   IsEncryptedHeader(const char* buffer, size_t len);
    bool   IsEncryptedFile(std::string const&);
}}
