#pragma once

#include "Encryption_AES256CTR.h"
#include "EncryptionKeyContext.h"
#include <iosfwd>
#include <boost/iostreams/device/file_descriptor.hpp>

namespace stgcore { namespace Encryption {
    enum class EncryptMode
    {
        On,
        Off
    };
    class EncryptedDevice : public boost::iostreams::file_descriptor
    {
    public:
        typedef boost::iostreams::file_descriptor base;

        EncryptedDevice(const std::string& path, std::ios::openmode mode = std::ios::in | std::ios::out | std::ios::binary);
        EncryptedDevice(const std::string& path, EncryptMode encMode, std::ios::openmode mode = std::ios::in | std::ios::out | std::ios::binary);

        void init(EncryptMode encMode, std::ios::openmode mode);
        void readHeader();
        void writeHeader();

        struct BlockData
        {
            size_t index;  // index of the block
            size_t offset; // offset into the block
        };

        BlockData getCurrentBlock() const;

        boost::iostreams::stream_offset getHeaderSize() const;

        std::streamsize                 read(char* s, std::streamsize n);
        std::streamsize                 write(const char* s, std::streamsize n);
        boost::iostreams::stream_offset seek(boost::iostreams::stream_offset off, std::ios_base::seekdir way);

    private:
        boost::iostreams::stream_offset currentPos;
        boost::iostreams::stream_offset headerSize;
        Encryption_AES256CTR            enc;
    };

    void EncryptBufferCallback(
        std::function<std::streamsize(char* s, std::streamsize n)> const& readFunc,
        std::function<void(const char* s, std::streamsize n)> const&      writeFunc);
}}
