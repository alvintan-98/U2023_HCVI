#include "WatermarkFile.h"
#include <fstream>
#include <ios>
#include <boost/filesystem.hpp>
#include <boost/crc.hpp>
#include <sstream>

#include "EncryptContext.h"

namespace fs = boost::filesystem;

namespace {
    // Always append the delimiter after adding a suffix field! It is consumed by the tokenize, though,
    // so don't check for it.
    const char  suffixFieldDelimiter = ',';
    const char* shouldExistSuffix    = "  oK";
    const char* shouldNotExistSuffix = "NoPe";

    void tokenize(std::string const& in, const char delim, std::vector<std::string>& out)
    {
        std::stringstream ss(in);
        std::string       s;
        while (std::getline(ss, s, delim))
            out.push_back(s);
    }
}

namespace stgcore { namespace TestProgram {
    WatermarkFile::WatermarkFile()
        : exists(false)
        , shouldExist(false)
        , crcCalculated(false)
        , directory("")
    {
        crc.value = 0;
    }

    WatermarkFile::WatermarkFile(const std::string& unaDirectory)
        : exists(false)
        , shouldExist(false)
        , crcCalculated(false)
        , directory(unaDirectory)
    {
        crc.value = 0;
        SetDirectory(unaDirectory);
    }

    void WatermarkFile::SetDirectory(const std::string& unaDirectory)
    {
        // basically a re-initialize
        crc.value     = 0;
        crcCalculated = false;
        shouldExist   = false;
        directory     = unaDirectory;
        fs::path fp(directory + "/" + GetFilename());
        exists = fs::exists(fp);
    }

    void WatermarkFile::CalculateCRC()
    {
        if (exists)
        {
            fs::path           fp(directory + "/" + GetFilename());
            boost::crc_32_type crcResult;
            std::ifstream      ifs(fp.c_str(), std::ios_base::binary);
            if (!ifs)
            {
                std::stringstream ss;
                ss << "File " << fp.c_str() << " cannot be read.";
                throw std::runtime_error(ss.str());
            }
            do
            {
                char buffer[4096];
                ifs.read(buffer, 4096);
                crcResult.process_bytes(buffer, ifs.gcount());
            } while (ifs);

            crc.value     = crcResult.checksum();
            crcCalculated = true;
        }
    }

    std::string WatermarkFile::GetWatermarkIdText(bool exportFile)
    {
        if (!crcCalculated)
            CalculateCRC();

        std::string ret;

        if (!GetEncryptContext().toBase64)
            return ret;

        std::string data(crc.bytes.data(), crc.bytes.size());
        data += exportFile ? shouldExistSuffix : shouldNotExistSuffix;
        data += suffixFieldDelimiter;
        ret = GetEncryptContext().toBase64(data, Encryption::StreamKey::Program);
        return ret;
    }

    bool WatermarkFile::WatermarkIdMatches(const std::string& watermarkId)
    {
        if (watermarkId.empty())
            return false;

        if (!GetEncryptContext().fromBase64)
            return false;

        CRC32ToBytes idCrc;
        try
        {
            std::string data = GetEncryptContext().fromBase64(watermarkId, Encryption::StreamKey::Program);
            std::copy(data.begin(), data.begin() + idCrc.bytes.size(), idCrc.bytes.begin());
            std::string decryptedSuffix(data.begin() + idCrc.bytes.size(), data.end());

            std::vector<std::string> splitSuffix;
            tokenize(decryptedSuffix, suffixFieldDelimiter, splitSuffix);

            if (splitSuffix.size() < 1)
                return false; // have to have should exist

            if ((splitSuffix[0] != shouldNotExistSuffix) && (splitSuffix[0] != shouldExistSuffix))
                return false;
            // When not exporting a file, if suffix says we shouldn't care about the file, we will skip loading it in tools.
            // However, when exporting an existing file, we can't just say an existing ID read from an old manifest matched
            // because the old key was set to not export the file.
            if (splitSuffix[0] == shouldNotExistSuffix)
            {
                shouldExist = false; // we don't care about the file
                return true;
            }

            // The file should exist if we got through everything above
            shouldExist = true;
            if (!exists)
                return false; // it should exist
        }
        catch (std::exception& e) // if id isn't long enough, an exception is thrown
        {
            return false;
        }

        // want the calculateCRC outside the try/catch so that if the error is just a file permissions
        // error, then it's easy for the user to fix if we let them know what's up.
        if (!crcCalculated)
            CalculateCRC();
        return idCrc.value == crc.value;
    }
}
}