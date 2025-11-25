#pragma once
#include "Flags.h"
#include "encryption/EncryptionInterface.h"
#include <string>
#include <iostream>
#include <memory>

#pragma GCC visibility push(default)
namespace stgcore { namespace FileAPI {
    // Flags are used for Encrypt only, default is to not encrypt
    // The stream only supports input OR output, can not do input and output in the same stream
    // General usage:
    /*
        auto strmPtr = OFileStream("unencrypted.txt");
        auto & strm = *strmPtr;
        strm << "Test";

        auto strmPtr = IFileStream("unencrypted.txt");
        auto & strm = *strmPtr;
        std::string tmp;
        strm >> tmp;

        auto strmPtr = OFileStream("encrypted.txt", Flags::Encrypt);
        auto & strm = *strmPtr;
        strm << "Test";

        auto strmPtr = IFileStream("encrypted.txt");
        auto & strm = *strmPtr;
        std::string tmp;
        strm >> tmp;
    */
    // Other iostream API work as well, such as read(), rdbuf(), etc.
    // The "mode" will always contain the flags shown as defaults below.
    // The purpose of this argument is to allow the use of the "ate" flag to seek to the end of the file on open.
    // The "binary" flag is always implied as the internal stream uses ::open and not ::fopen.
    std::unique_ptr<std::istream> IFileStream(std::string const& file, stgcore::Encryption::StreamKey key = stgcore::Encryption::StreamKey::Program);
    std::unique_ptr<std::ostream> OFileStream(std::string const& file, stgcore::Encryption::StreamKey key = stgcore::Encryption::StreamKey::Program);

    // Will read the entire file and return it as a std::string
    // If the file was encrypted, this will unencrypt it
    // The returned string will be a byte per byte copy of the file contents (after unencryption)
    std::string ReadWholeFile(std::string const& file, stgcore::Encryption::StreamKey key = stgcore::Encryption::StreamKey::Program);

    // Takes a std::string and writes it to the file
    // Pass Flags::Encrypt for the flags to encrypt it
    void WriteWholeFile(std::string const& file, std::string const& content, stgcore::Encryption::StreamKey key = stgcore::Encryption::StreamKey::Program);
}}
#pragma GCC visibility pop
