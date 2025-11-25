#pragma once
#include <string>
#include <functional>
#include "encryption/EncryptionInterface.h"

#pragma GCC visibility push(default)
namespace stgcore { namespace TestProgram {
    struct EncryptContext
    {
        std::function<std::string(std::string const&, Encryption::StreamKey)> toBase64, fromBase64;
    };

    void SetEncryptContext(EncryptContext&& ctx);

// For internal use only
#pragma GCC visibility push(hidden)
        EncryptContext const& GetEncryptContext();
#pragma GCC visibility pop
}}
#pragma GCC visibility pop
