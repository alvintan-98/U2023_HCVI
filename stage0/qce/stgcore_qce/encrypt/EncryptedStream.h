#pragma once
#include "EncryptedDevice.h"
#include <boost/iostreams/stream.hpp>

//-----------------------------------------------------------------------------
//
// This class implements an encrypted fstream.
//
//-----------------------------------------------------------------------------

namespace stgcore { namespace Encryption {
    // This stream type is always binary (uses ::open instead of ::fopen)
    class EncryptedStream : public boost::iostreams::stream<EncryptedDevice>
    {
        typedef boost::iostreams::stream<EncryptedDevice> base;

    public:
        /**
         * See these two constructors on EncryptedDevice for how to construct this class:
         *
         * EncryptedDevice(const std::string& path, std::ios::openmode mode = std::ios::in | std::ios::out | std::ios::binary);
         * EncryptedDevice(const std::string& path, EncryptMode encMode, std::ios::openmode mode = std::ios::in | std::ios::out | std::ios::binary);
         *
         */
        using base::base;

        // Get the file descriptor from the boost iostream
        int fd();

        // Make sure to seek to a valid location after truncating
        int truncate(off_t length);
    };
}}
