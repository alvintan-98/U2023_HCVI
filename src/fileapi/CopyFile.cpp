#include "CopyFile.h"
#include <unistd.h>
#include <fstream>

#include <boost/filesystem.hpp>

namespace bfs = boost::filesystem;

namespace stgcore { namespace FileAPI {
    void CopyFile(std::string const& from, std::string const& to, Encryption::StreamKey key, Flags flags)
    {
        // Can only use encrypt or decrypt, not both
        if (TestFlag(flags, Flags::Encrypt | Flags::Decrypt))
            throw std::runtime_error("Copy file failed. Invalid flags.");

        boost::system::error_code ec;

        if (!bfs::exists(from, ec))
            throw std::runtime_error("Copy file failed. Could not find input file: " + from);

        if (::access(from.c_str(), R_OK) != 0)
            throw std::runtime_error("Copy file failed. Could not access input file: " + from);

        if (bfs::exists(to, ec))
        {
            if (!TestFlag(flags, Flags::Overwrite))
                throw std::runtime_error("Copy file failed. File already exists: " + to);

            if (!bfs::remove(to, ec))
                throw std::runtime_error("Copy file failed. Could not overwrite file: " + to);
        }

        try
        {
            if (TestFlag(flags, Flags::Decrypt))
            {
                // EncryptedStream will automatically decrypt if it sees an encrypted file
                auto          src = Encryption::CreateIStream(from, key);
                std::ofstream dst(to, std::ios::binary);
                dst << src->rdbuf();
            }
            else
            {
                std::ifstream src(from, std::ios::binary);
                if (TestFlag(flags, Flags::Encrypt))
                {
                    auto dst = Encryption::CreateOStream(to, key, true);
                    *dst << src.rdbuf();
                }
                else
                {
                    std::ofstream dst(to, std::ios::binary);
                    dst << src.rdbuf();
                }
            }

            // Copy file permissions from the source to the destination
            auto status = bfs::status(from, ec);
            // If these operations fail, don't fail.
            // The copy happened but the permissions were not copied.
            if (ec != boost::system::error_code())
                return;
            auto perms = status.permissions();
            // Again, don't fail if setting the permissions doesn't work
            // Passing ec here prevents the need to ignore exceptions
            bfs::permissions(to, perms, ec);

            // Copy file modified time
            auto modTime = bfs::last_write_time(from, ec);
            if (ec == boost::system::error_code())
                bfs::last_write_time(to, modTime, ec);
        }
        catch (std::exception& ex)
        {
            throw std::runtime_error("Copy file failed. Could not write to file: " + to);
        }
    }
}}
