#pragma once
#include <array>
#include <string>
#include <fstream>
#include <string.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

namespace stgcore { namespace Encryption {
    constexpr size_t                                AESHeaderSize = 16;
    constexpr const std::array<char, AESHeaderSize> AESHeader_V2 {0x0b, 0x64, 0x71, 0x5a, ' ', 'U', 'n', 'i', 's', 'o', 'n', ' ', 'V', '2', 0, 0};
    constexpr const std::array<char, AESHeaderSize> AESHeader_V1_Unsupported {'A', '6', 'C', '8', ' ', '5', '0', '2', '6', '7', '8', '8', '0', '7', '4', '2'};
    constexpr size_t                                IVHeaderSize         = 16; // IV Header is 16 bytes
    constexpr size_t                                EncryptionHeaderSize = AESHeaderSize + IVHeaderSize;

    inline bool IsEncryptedHeader(const char* buffer, size_t len, std::string const& filename = "")
    {
        if (!buffer || len < AESHeaderSize)
            return false;

        if (::memcmp(buffer, AESHeader_V1_Unsupported.data(), AESHeader_V1_Unsupported.size()) == 0)
        {
            // Error if we try to read a legacy encrypted file & provide filename context if available
            std::string error = "Failed to read file - unsupported encryption version";
            if (!filename.empty())
                error += " while reading file " + filename;
            throw std::runtime_error(error);
        }

        return ::memcmp(buffer, AESHeader_V2.data(), AESHeader_V2.size()) == 0;
    }

    inline bool IsEncryptedFile(std::iostream& strm, std::string const& filename = "")
    {
        auto savedPosition = strm.tellg();
        strm.seekg(0);
        char buffer[AESHeaderSize];
        strm.read(buffer, AESHeaderSize);
        strm.seekg(savedPosition);
        return IsEncryptedHeader(buffer, strm.gcount(), filename);
    }

    inline bool IsEncryptedFile(const std::string& fullPath)
    {
        std::fstream fileStream(fullPath, std::ios::binary | std::ios::in);
        if (!fileStream.is_open())
            return false;
        return IsEncryptedFile(fileStream, fullPath);
    }

    inline std::uintmax_t ActualFileSize(const std::string& fullPath)
    {
        std::fstream fileStream(fullPath, std::ios::binary | std::ios::in);
        if (!fileStream.is_open())
            return -1;

        struct stat stbuf
        {
        };
        if (stat(fullPath.c_str(), &stbuf) < 0)
            return -1;

        if (IsEncryptedFile(fileStream, fullPath))
            return (stbuf.st_size - EncryptionHeaderSize);
        else
            return (stbuf.st_size);
    }
}}
