#include "FileStream.h"

#include <sstream>

using namespace stgcore::Encryption;
namespace stgcore { namespace FileAPI {
    std::unique_ptr<std::istream> IFileStream(std::string const& file, stgcore::Encryption::StreamKey key)
    {
        return CreateIStream(file, key);
    }

    std::unique_ptr<std::ostream> OFileStream(std::string const& file, stgcore::Encryption::StreamKey key)
    {
        return CreateOStream(file, key, true);
    }

    std::string ReadWholeFile(std::string const& file, stgcore::Encryption::StreamKey key)
    {
        std::string ret;
        auto        strm = IFileStream(file, key);
        if (!strm || !*strm)
            throw std::runtime_error("Failed to open file: " + file);
        std::stringstream ostrm;
        ostrm << strm->rdbuf();
        ret = ostrm.str();
        return ret;
    }

    void WriteWholeFile(std::string const& file, std::string const& content, stgcore::Encryption::StreamKey key)
    {
        auto strm = OFileStream(file, key);
        if (!strm || !*strm)
            throw std::runtime_error("Failed to create file: " + file);

        *strm << content;
    }
}}
