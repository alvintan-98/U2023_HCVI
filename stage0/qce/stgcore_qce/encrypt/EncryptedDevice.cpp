#include "EncryptedDevice.h"
#include "EncryptedHeader.h"
#include <fstream>
#include <iostream>
#include <iomanip>

#include "cryptography/Common.h"
#include "Encryption_AES256CTR.h"
#include <iosfwd>
#include <boost/iostreams/device/file_descriptor.hpp>

#include <valgrind/memcheck.h>

namespace stgcore { namespace Encryption {
    // NOTE: Updating the header here also needs to be updated in /vobs/src/encryption/IsEncryptedFile.h
    namespace {
        constexpr const size_t BLOCK_SIZE        = 1 << 13; // 8192
        constexpr const size_t AES_IV_BLOCK_SIZE = 16;      // IV increments every 16 bytes

        union IVecUnion {
            std::array<char, Encryption_AES256CTR::aes_iv_size> bytes;
            Encryption_AES256CTR::aes_iv_type                   value;
        };
        static_assert(sizeof(IVecUnion) == Encryption_AES256CTR::aes_iv_size, "IVecUnion not the right size");

        constexpr const size_t                          AESHeaderSize = 16;
        constexpr const std::array<char, AESHeaderSize> AESHeader_V2 {0x0b, 0x64, 0x71, 0x5a, ' ', 'U', 'n', 'i', 's', 'o', 'n', ' ', 'V', '2', 0, 0};
        constexpr const std::array<char, AESHeaderSize> AESHeader_V1_Unsupported {'A', '6', 'C', '8', ' ', '5', '0', '2', '6', '7', '8', '8', '0', '7', '4', '2'};
    }

    size_t HeaderSize()
    {
        return AESHeaderSize + Encryption_AES256CTR::aes_iv_size;
    }

    bool IsEncryptedHeader(const char* buffer, size_t len)
    {
        if (!buffer || len < HeaderSize())
            return false;
        boost::string_view bufferBytes {buffer, AESHeaderSize};

        // If the file starts with the Arxan header, throw:
        boost::string_view AESHeader_V1_Unsupported_Bytes {AESHeader_V1_Unsupported.data(), AESHeader_V1_Unsupported.size()};
        if (bufferBytes == AESHeader_V1_Unsupported_Bytes)
            throw std::runtime_error("Failed to read file - unsupported encryption version");

        boost::string_view AESHeader_V2_Bytes {AESHeader_V2.data(), AESHeader_V2.size()};
        return bufferBytes == AESHeader_V2_Bytes;
    }

    bool IsEncryptedFile(std::string const& fullPath)
    {
        std::ifstream fileStream;
        fileStream.open(fullPath, std::ifstream::binary);
        if (!fileStream.is_open())
            throw std::runtime_error("Failed to open file: " + fullPath);

        const size_t headerSize = HeaderSize();
        char         buffer[headerSize];
        fileStream.read(buffer, headerSize);
        return IsEncryptedHeader(buffer, fileStream.gcount());
    }

    EncryptedDevice::EncryptedDevice(const std::string& path, std::ios::openmode mode)
        : base(path, mode)
        , currentPos(0)
        , headerSize(0)
        , enc(EncryptionKeyContext::CurrentThreadContext())
    {
        init(EncryptMode::On, mode);
    }

    EncryptedDevice::EncryptedDevice(const std::string& path, EncryptMode encMode, std::ios::openmode mode)
        : base(path, mode)
        , currentPos(0)
        , headerSize(0)
        , enc(EncryptionKeyContext::CurrentThreadContext())
    {
        init(encMode, mode);
    }

    void EncryptedDevice::init(EncryptMode encMode, std::ios::openmode mode)
    {
        // If encrypt is on and we are not trunc, we need std::ios::in
        if (encMode == EncryptMode::On && !(mode & (std::ios::in | std::ios::trunc)))
            throw std::runtime_error("Unexpected file open mode");

        auto length = base::seek(0, std::ios::end);
        base::seek(0, std::ios::beg);

        // If we can read the file, see if it has an encryption header
        if (mode & std::ios::in && length)
            readHeader();

        if (encMode == EncryptMode::On && mode & std::ios::out && length == 0)
            writeHeader();

        // Workaround a boost bug
        if (mode & std::ios::ate)
            base::seek(0, std::ios::end);

        // Update currentPos
        seek(0, std::ios::cur);
    }

    void EncryptedDevice::readHeader()
    {
        // Boost fixes the ATE bug in a future version, so we need to seek to the start
        // when we update our version. May as well do it now anyway.
        base::seek(0, std::ios::beg);

        std::array<char, AESHeaderSize> header;
        IVecUnion                       ivec;

        // Read the first 32 bytes and check if it's an encrypted file
        auto headerBytes = base::read(header.data(), AESHeaderSize);
        auto ivecBytes   = base::read(ivec.bytes.data(), ivec.bytes.size());
        if (headerBytes == AESHeaderSize && ivecBytes == Encryption_AES256CTR::aes_iv_size)
        {
            if (header == AESHeader_V1_Unsupported)
            {
                // Treat the file as unencrypted and throw an error
                base::seek(0, std::ios::beg);
                headerSize = 0;
                throw std::runtime_error("Failed to read file - unsupported encryption version");
            }

            if (header == AESHeader_V2)
            {
                enc.setIV(ivec.value);
                headerSize = AESHeaderSize + Encryption_AES256CTR::aes_iv_size;
                return;
            }
        }

        // Header was not there, so this is not an encrypted file
        // Go back to the start of the file
        base::seek(0, std::ios::beg);
        headerSize = 0;
    }

    void EncryptedDevice::writeHeader()
    {
        // Init the IV with a randomly generated one
        enc.setIV();
        // Get the IV from the encryption library
        // It comes through as an unsigned __int128 so we need to convert that to a char[]
        IVecUnion ivec;
        ivec.value = enc.getIV();

        if ((base::write(AESHeader_V2.data(), AESHeaderSize) != AESHeaderSize)
            || (base::write(ivec.bytes.data(), ivec.bytes.size()) != Encryption_AES256CTR::aes_iv_size))
            throw std::runtime_error("Could not write file header"); // LCOV_EXCL_LINE - We can't hit this line in coverage, so ignore it (at least for gcovr and lcov)

        headerSize = AESHeaderSize + Encryption_AES256CTR::aes_iv_size;
    }

    std::streamsize EncryptedDevice::read(char* s, std::streamsize n)
    {
        // Unencrypted read:
        if (headerSize == 0)
            return base::read(s, n);

        // We'll use a block sized buffer, though we might only use a part of it
        // The idea is we'll read in the piece of the block that was asked for
        // and the rest of the buffer is unimportant as we won't read it.
        char buffer[BLOCK_SIZE];
        VALGRIND_MAKE_MEM_DEFINED(buffer, BLOCK_SIZE);

        std::streamsize totalRead  = 0;
        std::streamsize leftToRead = n;
        while (leftToRead)
        {
            // Get the current block index and offset into that block
            // that we're currently seeked to.
            auto block = getCurrentBlock();

            // Figure out how much more of the block we have available
            // As a note, this'll never be 0. If you seek to BLOCK_SIZE-1, it'll have 1 remaining
            // If you seek to BLOCK_SIZE, it'll go to the next block and have BLOCK_SIZE remaining.
            std::streamsize restOfBlock = BLOCK_SIZE - block.offset;
            auto            toRead      = std::min(leftToRead, restOfBlock);

            // Keep track of our position in the buffer while reading
            char* bufferReadPtr = buffer + block.offset;

            // Read up to the end of N or the end of the current block
            auto            tmp       = toRead;
            bool            hitEOF    = false;
            std::streamsize byteCount = 0;
            while (tmp)
            {
                // Use the iostreams file_descriptor class to do the read
                auto read = base::read(bufferReadPtr, toRead);

                // If we hit EOF, break
                if (read == -1)
                {
                    hitEOF = true;
                    break;
                }

                // Update everything that needs to be tracked:
                bufferReadPtr += read;
                tmp -= read;
                currentPos += read;
                totalRead += read;
                byteCount += read;
            }

            if (hitEOF && totalRead == 0)
                return -1;

            // Decrypt the block
            enc.seekIV(block.index);
            enc.processOut(buffer, BLOCK_SIZE, buffer);

            // Copy the block to the return buffer
            bufferReadPtr = buffer + block.offset;
            std::copy(bufferReadPtr, bufferReadPtr + byteCount, s);

            if (hitEOF)
                break;

            // and update the return buffer ptr if there is more to read
            s += toRead;

            // Update what's left to read
            leftToRead -= toRead;
        }
        return totalRead;
    }

    EncryptedDevice::BlockData EncryptedDevice::getCurrentBlock() const
    {
        return {
            (currentPos / AES_IV_BLOCK_SIZE),
            currentPos % AES_IV_BLOCK_SIZE};
    }

    std::streamsize EncryptedDevice::write(const char* s, std::streamsize n)
    {
        if (headerSize == 0)
            return base::write(s, n);

        // This is going to be very similar to the read, but working in the opposite direction
        char buffer[BLOCK_SIZE];
        VALGRIND_MAKE_MEM_DEFINED(buffer, BLOCK_SIZE);

        std::streamsize leftToWrite = n;
        while (leftToWrite)
        {
            // Get the current block index and offset into that block
            // that we're currently seeked to.
            auto block = getCurrentBlock();

            // Figure out how much more of the block we have available
            // As a note, this'll never be 0. If you seek to BLOCK_SIZE-1, it'll have 1 remaining
            // If you seek to BLOCK_SIZE, it'll go to the next block and have BLOCK_SIZE remaining.
            std::streamsize restOfBlock = BLOCK_SIZE - block.offset;
            auto            toWrite     = std::min(leftToWrite, restOfBlock);

            // Copy from the source to the buffer
            std::copy(s, s + toWrite, buffer + block.offset);

            // Encrypt the block
            enc.seekIV(block.index);
            enc.processIn(buffer, BLOCK_SIZE, buffer);

            // Write the buffer out to the file
            auto written = base::write(buffer + block.offset, toWrite);

            // Update position in source
            s += written;
            currentPos += written;

            // Update what's left to write
            leftToWrite -= written;
        }

        return n;
    }

    boost::iostreams::stream_offset EncryptedDevice::seek(boost::iostreams::stream_offset off, std::ios_base::seekdir way)
    {
        if (way == std::ios_base::beg)
            off += headerSize;

        currentPos = base::seek(off, way) - headerSize;
        return currentPos;
    }

    boost::iostreams::stream_offset EncryptedDevice::getHeaderSize() const
    {
        return headerSize;
    }

    void EncryptBufferCallback(
        std::function<std::streamsize(char* s, std::streamsize n)> const& readFunc,
        std::function<void(const char* s, std::streamsize n)> const&      writeFunc)
    {
        Encryption_AES256CTR enc(EncryptionKeyContext::CurrentThreadContext());
        enc.setIV();

        IVecUnion ivec;
        ivec.value = enc.getIV();

        writeFunc(AESHeader_V2.data(), AESHeaderSize);
        writeFunc(ivec.bytes.data(), ivec.bytes.size());

        std::array<char, BLOCK_SIZE> buffer;
        VALGRIND_MAKE_MEM_DEFINED(buffer.data(), BLOCK_SIZE);

        std::streamsize bytes;
        while ((bytes = readFunc(buffer.data(), BLOCK_SIZE)) > 0)
        {
            enc.processIn(buffer.data(), bytes, buffer.data());
            writeFunc(buffer.data(), bytes);
        }
    }
}}
