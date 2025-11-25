#pragma once
#include "Flags.h"
#include "encryption/EncryptionInterface.h"
#include <string>

#pragma GCC visibility push(default)
namespace stgcore { namespace FileAPI {
    // Usage:
    // CopyFile("a", "b") // no encrypt, overwrite true
    // CopyFile("a", "b", CopyFileFlags::Default | CopyFileFlags::Encrypt); // encrypt and overwrite
    // Throws various exceptions
    void CopyFile(std::string const& from, std::string const& to, Encryption::StreamKey key, Flags flags = Flags::Default);
}}
#pragma GCC visibility pop
